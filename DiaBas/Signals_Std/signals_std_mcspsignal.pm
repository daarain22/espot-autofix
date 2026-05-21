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

package signals_std_mcspsignal;
#use Data::Dumper;

####################################################################################################
# Constants
####################################################################################################
use constant SIGNALS_BCSIGDATATABLETYPE =>  "Signals_BitCombine_Struct_t";
use constant SIGNALS_BCSIGDATATABLE     =>  "Signals_BitCombine_tab";
use constant SIGNALS_BCGETFUNCNAME      =>  "Signals_GetBitComb";
use constant SIGNALS_BCGETFUNCRETTYPE   =>  "uint32";
use constant SIGNALS_BGMAXSIGLENGTH     =>  31;
####################################################################################################
# Initialization of "signals_std_mcspsignal".
#
####################################################################################################
sub New
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                  TYPE              =>  signals_constants->SIGNALS_TYPE_MCSP,
                  SIGNAME           =>  undef,
                  DESC              =>  undef,
                  PIDIMPLEMENTATION =>  undef,
                  LENGTH            =>  undef,
                  BITFIELDS         =>  {},
                  HIGHESTBIT        =>  undef,
                  LOWESTBIT         =>  undef,
                  PHYSICAL          =>  {
                                          MINVAL            =>  0,
                                          MAXVAL            =>  undef,
                                        },
                  EXTERNAL          =>  {
                                          MINVAL            =>  0,
                                          MAXVAL            =>  undef,
                                        },
                  NUMBERS           =>  {
                                          SIGNUM_INT        =>  undef,
                                          SIGNUM_EXT        =>  undef,
                                          PID               =>  undef,
                                          PID_DATABYTE      =>  undef,
                                          PID_IDX           =>  undef,
                                          PID_HEX           =>  undef,
                                          SIGNUM_TEMP       =>  undef,
                                          SIGNUM_TEMP_DIAP  =>  undef,
                                          POSTFIX           =>  undef,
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
				  COMPNAME          =>  undef,
                  FILEREF           =>  undef,
                  @_,
               };
    bless $self, $class;
    return $self;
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
# GetCDataTableEntry
# Returns the entry for the BC Signal data table
# $_[0] Pointer to signals_std_mcspsignal object
# Returns the entry for the BC Signal data table as string
####################################################################################################
sub GetCDataTableEntry
{
  my  ($self) = @_;
  return $self->GetLength();
}

####################################################################################################
# GetCDataTableType
# Returns the C typedef for the data table type
# $_[0] Pointer to signals_std_mcspsignal object
# Returns the C typedef for the data table type as string
####################################################################################################
sub GetCDataTableType
{
  my  ($self) = @_;
  return "typedef uint8 " . SIGNALS_BCSIGDATATABLETYPE . ";";
}

####################################################################################################
# GetCAccessFunctions
# Returns all C Code functions that are needed for accessing Bit combiner Signals attributes
# $_[0] Pointer to signals_std_mcspsignal object
# Returns all C Code functions that are needed for accessing Bit combiner Signals attributes
####################################################################################################
sub GetCAccessFunctions
{
  my  ($self) = @_;
  my  $retStr = "";

  #Access macro for the length of a BC Signal
  $retStr .=  "#define Signals_GetBCLength(SigNum) " . SIGNALS_BCSIGDATATABLE .
              "[((SigNum) - SIGNALS_MAXUSEDSIGNUM_DNSC - 1)]";

  return $retStr;
}



####################################################################################################
# GetReport
# Returns the report for this MCSP Signal in form of a signals_std_report_gen chapter
# $_[0] Pointer to signals_std_mcspsignal object.
# $_[1] Control Hash
# Returns the report for this MCSP Signal in form of a signals_std_report_gen chapter
####################################################################################################
sub GetReport
{
  my  ($self) = @_;
  my  $warnings = "No warnings";

  if(scalar(@{$self->GetWarnings()}) > 0)
  {
    $warnings = join("", @{$self->GetWarnings()});
  }

  my  $chapter  = {
                    type    =>  "CHAPTER",
                    title   =>  "Reporting MCSP Signal ". $self->GetName(),
                    content =>  [
                                ],
                  };

  my  @SrcSignals = ();
  foreach my $bf ($self->GetListBitfields())
  {
    push @SrcSignals, "- " . $self->GetBitField($bf)->GetSourceSignalName();
  }

  #Create the main overview
  my  $tableGen  =  {
                      type      =>  "TABLE",
                      colwidths =>  [38,58],
                      nobreak   =>  [0,1],
                      border    =>  0,
                      separator =>  ":",
                      content   =>
                      [
                        ["Signal name",                     $self->GetName()],
                        ["Description",                     $self->GetDesc()],
                        ["Assigned internal signal number", $self->GetSigNum()],
                        ["Verbal conversion in C-Code",     $self->GetVerbalInt("C")->{NAME}],
                        ["Verbal conversion in INCA",       $self->GetVerbalInt("INCA")],
                        ["Conversion", "OneToOne"],
                        ["External signal number",          $self->GetSigNumExt("Report")],
                        ["Assigned PID",                    $self->GetPID("Report")],
                        ["Assigned databyte(s) in PID",     $self->GetPIDDatabyte("Report")],
                        ["Length in Bits",                  $self->GetLength()],
						["Module Ref",                      $self->signals_element::GetModuleRef()],
                        ["Configuration file",              $self->GetFileRef()],
                        ["Source Signals",                  join("\n", @SrcSignals)],
                        ["List of warnings",                $warnings],
                      ],
                    };

  #Create the table of bit fields
  my  $tableBit  = {
                      type      =>  "TABLE",
                      title     =>  "Composition of the bitfields for " . $self->GetName(),
                      header    =>  ["Destination bitfield", "Source message[bits]", "Source Signalname"],
                      colwidths =>  [25,35,35],
                      nobreak   =>  [0,0,0],
                      align     =>  ["center", "center", "center"],
                      border    =>  1,
                      content   =>  [],
                    };

  my  @lstBitFields = $self->GetListBitfields();

  if($lstBitFields[0] > 0)
  {
    #Create the first entry of unused bits
    push @{$tableBit->{content}}, [
                                    "0..." . ($lstBitFields[0]-1),
                                    "Unused",
                                    "Unused",
                                  ];
  }
  #foreach my $bitPos (@lstBitFields)
  for (my $idx = 0; $idx < scalar(@lstBitFields); $idx++)
  {
    my  $bitPos = $lstBitFields[$idx];
    my  $bitField = $self->GetBitField($bitPos);
    push @{$tableBit->{content}},  [
                                  $bitPos . "..." . $bitField->GetEndBitDestination(),
                                  $bitField->GetSourceMessage() . "[" .
                                  $bitField->GetSourceStartBit() . "..." . ($bitField->GetSourceStartBit() + $bitField->GetSourceLength() - 1) . "]",
                                  $bitField->GetSourceSignalName(),
                                ];
    #Add unused for gaps in the middle
    if (defined ($lstBitFields[$idx+1]))
    {
        if($lstBitFields[$idx+1] > ($bitField->GetEndBitDestination()+1))
        {
          push @{$tableBit->{content}},  [
                                          ($bitField->GetEndBitDestination()+1) . "..." . ($lstBitFields[$idx+1]-1),
                                          "Unused",
                                          "Unused",
                                        ];

        }
    }
  }
  if($self->GetBitField($lstBitFields[-1])->GetEndBitDestination() < ($self->GetLength() - 1))
  {
    #Create the first entry of unused bits
    push @{$tableBit->{content}}, [
                                    ($self->GetBitField($lstBitFields[-1])->GetEndBitDestination() + 1).
                                    "..." . ($self->GetLength() - 1),
                                    "Unused",
                                    "Unused",
                                  ];
  }

  return [$tableGen, $tableBit];
}





####################################################################################################
# GetExtDeclMessages
# Returns all external declarations for this MCSP Signal
# $_[0] Pointer to signals_std_mcspsignal object
# Returns all external declarations for this MCSP Signal
####################################################################################################
sub GetExtDeclMessages
{
  my  ($self) = @_;
  my  $retStr =   "/* External declarations for Bit Combiner Signal: " . $self->GetName() . "*/\n";
  foreach my $bitPos (sort(keys(%{$self->{BITFIELDS}})))
  {
    my  $bitField = $self->GetBitField($bitPos);

    $retStr .= $bitField->GetExtDeclMessage();
  }
  return $retStr . "\n";
}


####################################################################################################
# GetFuncCode
# Returns the function code to read the MCSP Signal
# $_[0] Pointer to signals_std_mcspsignal object
# Returns the function code to read the MCSP Signal
####################################################################################################
sub GetFuncCode
{
  my  ($self) = @_;
  my  $retStr =   "";
  foreach my $bitPos (sort(keys(%{$self->{BITFIELDS}})))
  {
    my  $bitField = $self->GetBitField($bitPos);
    $retStr .= $bitField->GetFuncCode() . " + ";
  }
  $retStr =~ s/ \+ $/;/;
  return $retStr;
}
####################################################################################################
# SetHighestBit
# Stores the highest bit used in this MCSP Signal
# $_[0] Pointer to signals_std_mcspsignal object
# $_[1] Highest Bit
# Returns nothing
####################################################################################################
sub SetHighestBit
{
  my  ($self, $bit) = @_;
  $self->{HIGHESTBIT} = $bit;
}

####################################################################################################
# GetHighestBit
# Returns the highest bit used in this MCSP Signal
# $_[0] Pointer to signals_std_mcspsignal object
# Returns the highest bit used in this MCSP Signal
####################################################################################################
sub GetHighestBit
{
  my  ($self) = @_;
  if(defined($self->{HIGHESTBIT}))
  {
    return $self->{HIGHESTBIT};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetLowestBit
# Stores the lowest bit used in this MCSP Signal
# $_[0] Pointer to signals_std_mcspsignal object
# $_[1] Lowest Bit
# Returns nothing
####################################################################################################
sub SetLowestBit
{
  my  ($self, $bit) = @_;
  $self->{LOWESTBIT} = $bit;
}

####################################################################################################
# GetLowestBit
# Returns the lowest bit used in this MCSP Signal
# $_[0] Pointer to signals_std_mcspsignal object
# Returns the lowest bit used in this MCSP Signal
####################################################################################################
sub GetLowestBit
{
  my  ($self) = @_;
  if(defined($self->{LOWESTBIT}))
  {
    return $self->{LOWESTBIT};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# AddBitField
# Adds a bitfield to the list of bitfields within this MCSP Signal.
# Watch out - the bitfields needs to be added in the correct order of destinationbits to ease the
# handling of this function!!
#
# $_[0] Pointer to signals_std_mcspsignal object
# $_[1] Pointer to signals_std_mcspsignal_bitfield object
# $_[2] Pointer to error string
# Returns whether adding the bitfield was successul
#   1:  Inserting was successfull
#   0:  Something went wrong - check error string
####################################################################################################
sub AddBitField
{
  my  ($self, $bitfield, $ptError)  = @_;
  if($bitfield->IsValid() == 0)
  {
    #BItfield is invalid
    $$ptError = "Bitfield which was required to be added is invalid, reason: " .
                $bitfield->GetInvalidityReason();
    return 0;
  }
  if($bitfield->GetEndBitDestination() > 31)
  {
    $$ptError =   $bitfield->{source}{signal} . ": can't add this bitfield as it exceeds the " .
                  "maximum of 32 Bits\n";
    return 0;
  }

  if(scalar(keys(%{$self->{BITFIELDS}})) == 0)
  {
    #In case, no bitfields have been added yet - simple put it in...
    $self->{BITFIELDS}{$bitfield->GetBitPosDestination()} = $bitfield;
    $self->SetLength($bitfield->GetEndBitDestination() + 1);
    $self->SetLowestBit($bitfield->GetBitPosDestination());
    $self->SetHighestBit($bitfield->GetEndBitDestination());
    return 1;
  }
  else
  {
    if($bitfield->GetBitPosDestination() > $self->GetHighestBit())
    {
      $self->{BITFIELDS}{$bitfield->GetBitPosDestination()} = $bitfield;
      $self->SetLength($bitfield->GetEndBitDestination() + 1);
      $self->SetHighestBit($bitfield->GetEndBitDestination());
      return 1;
    }
    else
    {
      $$ptError = "Destination bit of request bitfield is not at end of existing bitfields:\n" .
                  "Destination bit:    " . $bitfield->GetBitPosDestination() . "\n".
                  "Highest bit so far: " . $self->GetHighestBit();
      #"No place found to insert it...";
      return 0;
    }
  }
}


####################################################################################################
# GetBitField
# Returns the signals_std_mcspsignal_bitfield object that belongs to the passed bit position
# $_[0] Pointer to signals_std_mcspsignal object
# $_[1] Bitposition
# Returns the signals_std_mcspsignal_bitfield object that belongs to the passed bit position
####################################################################################################
sub GetBitField
{
  my  ($self, $bitPos)  = @_;
  if(defined($self->{BITFIELDS}{$bitPos}))
  {
    return $self->{BITFIELDS}{$bitPos};
  }
  else
  {
    return {};
  }
}

sub GetListBitfields
{
  my  ($self) = @_;
  my  @lst  = sort({$a <=> $b} keys(%{$self->{BITFIELDS}}));
  return @lst;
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
# SetFile
#   Sets the filerefs for the signal
# $_[0] Signal object
# $_[1] Name of file where the Signal configured in
####################################################################################################
sub SetFile
{
  my  ($self, $fileRef) = @_;
  $self->{FILEREF}         = signals_common::Clean($fileRef);
}

####################################################################################################
# GetFileRef
#   Returns the fileref
# $_[0] Signal object
#   Returns the fileref
####################################################################################################
sub GetFileRef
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
  if($verbalInt_C =~ s/\[|\]/__/g)
  {
    $self->Warning( "The SIGNAL-NAME did contain \"[\" or \"]\" - this isn't allowed in the " .
                    "verbal conversion for C-code and is automatically replaced with \"__\"");
  }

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
  if($self->GetPID() != -1)
  {
    if($self->GetPIDImplementation() == signals_constants->PIDIMPLTYPE_ABS )
    {
      #Absolute implementation
      $verbalPID_C    = {
                          NAME    =>  "SIGNALS_PID_" . $self->GetPID() . "_" .
                                      $self->GetPIDDatabyte(),
                          CONTENT =>  $verbalInt_C
                        };
      $verbalPID_INCA = "SIGNALS_PID_" . $self->GetPIDHex() . "_" . $self->GetPIDDatabyte();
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
                            NAME    =>  "SIGNALS_PID_" . $self->GetPID,
                            CONTENT =>  $verbalInt_C
                          };
        $verbalPID_INCA = "SIGNALS_PID_" . $self->GetPIDHex;
      }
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
  my  ($self, $usage) = @_;
  if(defined($self->{NUMBERS}->{SIGNUM_EXT}))
  {
    return $self->{NUMBERS}->{SIGNUM_EXT};
  }
  else
  {
    if((defined($usage)) and ($usage eq "Report"))
    {
      return "None applied",
    }
    else
    {
      return -1;
    }
  }
}


####################################################################################################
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

  $self->{NUMBERS}->{PID}     = $temp;                            #Store the decimal value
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
  my  ($self, $usage) = @_;
  if(defined($self->{NUMBERS}->{PID}))
  {
    return $self->{NUMBERS}->{PID};
  }
  else
  {
    if(defined($usage) and ($usage eq "Report"))
    {
      return "Not applicable";
    }
    else
    {
      return -1;
    }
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
# SetPIDDatabyte
#   Assigns a PID index number to  given signal
# $_[0] Signal object
# $_[1] PID databyte as a number
####################################################################################################
sub SetPIDDatabyte
{
  my  ($self, $pididx) = @_;
  $self->{NUMBERS}->{PID_DATABYTE} = signals_common::Clean($pididx);
}

####################################################################################################
# GetPIDDatabyte
# Returns the assigned PID index
# $_[0] Signal object
# Returns the assigned PID or - in error case: -1
####################################################################################################
sub GetPIDDatabyte
{
  my  ($self, $usage) = @_;

  if(defined($self->{NUMBERS}->{PID_DATABYTE}))
  {
    return $self->{NUMBERS}->{PID_DATABYTE};
  }
  else
  {
    if(defined($usage) and ($usage eq "Report"))
    {
      return "Not applicable";
    }
    else
    {
      return -1;
    }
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
# GetExtMin
#   Returns the minimum external value of this signal depending of the type
# $_[0] Signal object
####################################################################################################
sub GetExtMin
{
  my  ($self)  = @_;
  if(defined($self->{EXTERNAL}{MINVAL}))
  {
    return $self->{EXTERNAL}{MINVAL};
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
  my  ($self, $val)  = @_;
  $self->{EXTERNAL}{MINVAL} = signals_common::Clean($val);
}

####################################################################################################
# GetExtMax
#   Returns the minimum external value of this signal depending of the type
# $_[0] Signal object
####################################################################################################
sub GetExtMax
{
  my  ($self)  = @_;
  if(defined($self->{EXTERNAL}{MAXVAL}))
  {
    return $self->{EXTERNAL}{MAXVAL};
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
# $_[2] Value
####################################################################################################
sub SetExtMax
{
  my  ($self, $val)  = @_;
  $self->{EXTERNAL}{MAXVAL} = signals_common::Clean($val);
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
  my  ($self, $val)  = @_;
  $self->{LENGTH} = signals_common::Clean($val);

  $self->SetPhysMax((2 ** $val) - 1);
  $self->SetExtMax((2 ** $val) - 1);
}

####################################################################################################
# GetLength
#   Returns the output length of the signal depending on type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
####################################################################################################
sub GetLength
{
  my  ($self)  = @_;
  if(defined($self->{LENGTH}))
  {
    return $self->{LENGTH};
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
  my  $extRep           = "";   #String carrying the external representation
  my  $sigNums          = "";   #String carrying all numbers
  my  $loop;                    #Loop variable
  my  $conv;                    #Temporary variable for storing the DIA conversion of the signal
  my  $bitFieldExport   = "";   #Export of all included bit fields
  my  $description      = $self->GetDesc();

  #Convert XML entities
  signals_common::ReconvertPredefinedEntities(\$description);


  #Build list of all bit fields, i.e. source Signals
  foreach my $bitPos ($self->GetListBitfields())
  {
    my  $bitField = $self->GetBitField($bitPos);
    $bitFieldExport .=
    "        <CFGEXP_BCSIGNAL_BITFIELD>\n".
    "          <CFGEXP_BCSIGNAL_BITFIELD_BITPOS>" . $bitPos . "</CFGEXP_BCSIGNAL_BITFIELD_BITPOS>\n".
    "          <CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL>\n" .
    "            <CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_SIGNAME>" . $bitField->GetSourceSignalName() . "</CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_SIGNAME>\n".
    "            <CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_MESSAGENAME>" . $bitField->GetSourceMessage() . "</CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_MESSAGENAME>\n".
    "            <CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_STARTBIT>" . $bitField->GetSourceStartBit() . "</CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_STARTBIT>\n".
    "            <CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_LENGTH>" . $bitField->GetSourceLength() . "</CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_LENGTH>\n".
    "          </CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL>\n".
    "        </CFGEXP_BCSIGNAL_BITFIELD>\n";

  }


  #Create list of all used numbers
  $sigNums  =
              "          <CFGEXP_BCSIGNAL_NUMBER_INTERNAL>" .
                         $self->GetSigNum() .
              "</CFGEXP_BCSIGNAL_NUMBER_INTERNAL>\n" .
              "          <CFGEXP_BCSIGNAL_NUMBER_EXTERNAL>" .
                         $self->GetSigNumExt() .
              "</CFGEXP_BCSIGNAL_NUMBER_EXTERNAL>\n" .
              "          <CFGEXP_BCSIGNAL_NUMBER_PID>" .
                         $self->GetPID() .
              "</CFGEXP_BCSIGNAL_NUMBER_PID>\n" .
              "          <CFGEXP_BCSIGNAL_NUMBER_PID_DATABYTE>" .
                         $self->GetPIDDatabyte() .
              "</CFGEXP_BCSIGNAL_NUMBER_PID_DATABYTE>\n";



  if($PtCtrl->UID_IsUsed() == 1)
  {
    #Add the uID of this Signal
    $sigNums .=  "          <CFGEXP_BCSIGNAL_NUMBER_UID>" .
                            $self->GetSigNumExt() .
                  "</CFGEXP_BCSIGNAL_NUMBER_UID>\n";
  }
  else
  {
    #Add the default value as uIDs aren't used
    $sigNums .=  "          <CFGEXP_BCSIGNAL_NUMBER_UID>-1</CFGEXP_BCSIGNAL_NUMBER_UID>\n";
  }

  #Add a (possibly) available PID list
  $sigNums .= "          <CFGEXP_BCSIGNAL_NUMBER_PIDLIST>\n";
  #This list is always empty, as it generated for the "new PID configuration" only, which isn't
  #used any longer
  $sigNums .= "          </CFGEXP_BCSIGNAL_NUMBER_PIDLIST>\n";

  #Only add the external representation in case it was configured due to a physical conversion
  $extRep =
          "        <CFGEXP_BCSIGNAL_EXT>\n".
          "          <CFGEXP_BCSIGNAL_EXT_LIMIT_LOW>" .
          $self->GetExtMin() .
          "</CFGEXP_BCSIGNAL_EXT_LIMIT_LOW>\n".
          "          <CFGEXP_BCSIGNAL_EXT_LIMIT_HIGH>" .
          $self->GetExtMax() .
          "</CFGEXP_BCSIGNAL_EXT_LIMIT_HIGH>\n" .
          "        </CFGEXP_BCSIGNAL_EXT>\n";

  #Build export string
  $sigExp = "      <CFGEXP_BCSIGNAL>\n" .
            "        <CFGEXP_BCSIGNAL_NAME>" . $self->GetName() . "</CFGEXP_BCSIGNAL_NAME>\n" .
            "        <CFGEXP_BCSIGNAL_DESC>" . $description . "</CFGEXP_BCSIGNAL_DESC>\n" .
            "        <CFGEXP_BCSIGNAL_LENGTH>" . $self->GetLength() . "</CFGEXP_BCSIGNAL_LENGTH>\n" .
            "        <CFGEXP_BCSIGNAL_NUMBER>" . $self->GetSigNum() . "</CFGEXP_BCSIGNAL_NUMBER>\n" .
            "        <CFGEXP_BCSIGNAL_RATFUNC>\n" .
            "          <CFGEXP_BCSIGNAL_RATFUNC_COEFF1>0</CFGEXP_BCSIGNAL_RATFUNC_COEFF1>\n" .
            "          <CFGEXP_BCSIGNAL_RATFUNC_COEFF2>1</CFGEXP_BCSIGNAL_RATFUNC_COEFF2>\n" .
            "          <CFGEXP_BCSIGNAL_RATFUNC_COEFF3>0</CFGEXP_BCSIGNAL_RATFUNC_COEFF3>\n" .
            "          <CFGEXP_BCSIGNAL_RATFUNC_COEFF4>0</CFGEXP_BCSIGNAL_RATFUNC_COEFF4>\n" .
            "          <CFGEXP_BCSIGNAL_RATFUNC_COEFF5>0</CFGEXP_BCSIGNAL_RATFUNC_COEFF5>\n" .
            "          <CFGEXP_BCSIGNAL_RATFUNC_COEFF6>1</CFGEXP_BCSIGNAL_RATFUNC_COEFF6>\n" .
            "        </CFGEXP_BCSIGNAL_RATFUNC>\n" .
            "        <CFGEXP_BCSIGNAL_CNV_INT2EXT>\n" .
            "        <CFGEXP_BCSIGNAL_CNV_TYPE>Linear</CFGEXP_BCSIGNAL_CNV_TYPE>\n" .
            "          <CFGEXP_BCSIGNAL_CNV_LIN>\n" .
            "            <CFGEXP_BCSIGNAL_CNV_LIN_FACTOR>1</CFGEXP_BCSIGNAL_CNV_LIN_FACTOR>\n".
            "            <CFGEXP_BCSIGNAL_CNV_LIN_NORM>0</CFGEXP_BCSIGNAL_CNV_LIN_NORM>\n".
            "            <CFGEXP_BCSIGNAL_CNV_LIN_OFFSET>0</CFGEXP_BCSIGNAL_CNV_LIN_OFFSET>\n".
            "          </CFGEXP_BCSIGNAL_CNV_LIN>\n".
            "        </CFGEXP_BCSIGNAL_CNV_INT2EXT>\n" .
            "        <CFGEXP_BCSIGNAL_PHYS>\n" .
            "          <CFGEXP_BCSIGNAL_PHYS_LIMIT_LOW>" . $self->GetPhysMin() . "</CFGEXP_BCSIGNAL_PHYS_LIMIT_LOW>\n" .
            "          <CFGEXP_BCSIGNAL_PHYS_LIMIT_HIGH>" . $self->GetPhysMax() . "</CFGEXP_BCSIGNAL_PHYS_LIMIT_HIGH>\n" .
            "        </CFGEXP_BCSIGNAL_PHYS>\n" .
                      $extRep .
            "        <CFGEXP_BCSIGNAL_NUMBERS>\n".
                      $sigNums . "\n".
            "        </CFGEXP_BCSIGNAL_NUMBERS>\n" .
            "        <CFGEXP_BCSIGNAL_BITFIELDS>\n" .
            $bitFieldExport .
            "        </CFGEXP_BCSIGNAL_BITFIELDS>\n" .
            "        <CFGEXP_BCSIGNAL_FILEREF>" . $self->GetFileRef() . "</CFGEXP_BCSIGNAL_FILEREF>\n";

  #Close signal export
  $sigExp .=  "      </CFGEXP_BCSIGNAL>\n";

  return $sigExp;
}


####################################################################################################
# GetExport
# Returns the export of a Signal as a href
# $_[0] Signal object
# $_[1] Pointer to CTRL object
# Returns the export of a Signal as a href
####################################################################################################
sub GetExportHref
{
  my $self = shift;
  my $PtCtrl = shift;

  my  $sigExp           = {};   #Return href with all export information
  my  $extRep           = {};   #href carrying the external representation
  my  $sigNums          = {};   #href carrying all numbers
  my  $bitFieldExport   = {};   #Export of all included bit fields
  my  $description      = $self->GetDesc();

  #Build list of all bit fields, i.e. source Signals
  foreach my $bitPos ($self->GetListBitfields())
  {
    my  $bitField = $self->GetBitField($bitPos);
    $bitFieldExport->{CFGEXP_BCSIGNAL_BITFIELD}->{CFGEXP_BCSIGNAL_BITFIELD_BITPOS} = $bitPos;
    $bitFieldExport->{CFGEXP_BCSIGNAL_BITFIELD}->{CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL}->{CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_SIGNAME} = $bitField->GetSourceSignalName();
    $bitFieldExport->{CFGEXP_BCSIGNAL_BITFIELD}->{CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL}->{CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_MESSAGENAME} = $bitField->GetSourceMessage();
    $bitFieldExport->{CFGEXP_BCSIGNAL_BITFIELD}->{CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL}->{CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_STARTBIT} = $bitField->GetSourceStartBit();
    $bitFieldExport->{CFGEXP_BCSIGNAL_BITFIELD}->{CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL}->{CFGEXP_BCSIGNAL_BITFIELD_SRCSIGNAL_LENGTH} = $bitField->GetSourceLength();
  }


  #Create list of all used numbers
  $sigNums->{CFGEXP_BCSIGNAL_NUMBER_INTERNAL} = $self->GetSigNum();
  $sigNums->{CFGEXP_BCSIGNAL_NUMBER_EXTERNAL} = $self->GetSigNumExt();
  $sigNums->{CFGEXP_BCSIGNAL_NUMBER_PID} = $self->GetPID();
  $sigNums->{CFGEXP_BCSIGNAL_NUMBER_PID_DATABYTE} = $self->GetPIDDatabyte();

  $sigNums->{CFGEXP_BCSIGNAL_NUMBER_UID} = '-1';
  if($PtCtrl->UID_IsUsed() == 1)
  {
    #Add the uID of this Signal
    $sigNums->{CFGEXP_BCSIGNAL_NUMBER_UID} = $self->GetSigNumExt();
  }

  #Add a (possibly) available PID list
  #This list is always empty, as it generated for the "new PID configuration" only, which isn't
  #used any longer
  $sigNums->{CFGEXP_BCSIGNAL_NUMBER_PIDLIST} = {};

  #Only add the external representation in case it was configured due to a physical conversion
  $extRep->{CFGEXP_BCSIGNAL_EXT_LIMIT_LOW} = $self->GetExtMin();
  $extRep->{CFGEXP_BCSIGNAL_EXT_LIMIT_HIGH} = $self->GetExtMax();

    my $o = {};
    $o->{CFGEXP_BCSIGNAL_NAME} = $self->GetName();
    $o->{CFGEXP_BCSIGNAL_DESC} = $description;
    $o->{CFGEXP_BCSIGNAL_LENGTH} = $self->GetLength();
    $o->{CFGEXP_BCSIGNAL_NUMBER} = $self->GetSigNum();
    $o->{CFGEXP_BCSIGNAL_RATFUNC}->{CFGEXP_BCSIGNAL_RATFUNC_COEFF1} = '0';
    $o->{CFGEXP_BCSIGNAL_RATFUNC}->{CFGEXP_BCSIGNAL_RATFUNC_COEFF2} = '1';
    $o->{CFGEXP_BCSIGNAL_RATFUNC}->{CFGEXP_BCSIGNAL_RATFUNC_COEFF3} = '0';
    $o->{CFGEXP_BCSIGNAL_RATFUNC}->{CFGEXP_BCSIGNAL_RATFUNC_COEFF4} = '0';
    $o->{CFGEXP_BCSIGNAL_RATFUNC}->{CFGEXP_BCSIGNAL_RATFUNC_COEFF5} = '0';
    $o->{CFGEXP_BCSIGNAL_RATFUNC}->{CFGEXP_BCSIGNAL_RATFUNC_COEFF6} = '1';
    $o->{CFGEXP_BCSIGNAL_CNV_INT2EXT}->{CFGEXP_BCSIGNAL_CNV_TYPE} = 'Linear';
    $o->{CFGEXP_BCSIGNAL_CNV_INT2EXT}->{CFGEXP_BCSIGNAL_CNV_LIN}->{CFGEXP_BCSIGNAL_CNV_LIN_FACTOR} = '1';
    $o->{CFGEXP_BCSIGNAL_CNV_INT2EXT}->{CFGEXP_BCSIGNAL_CNV_LIN}->{CFGEXP_BCSIGNAL_CNV_LIN_NORM} = '0';
    $o->{CFGEXP_BCSIGNAL_CNV_INT2EXT}->{CFGEXP_BCSIGNAL_CNV_LIN}->{CFGEXP_BCSIGNAL_CNV_LIN_OFFSET} = '0';
    $o->{CFGEXP_BCSIGNAL_PHYS}->{CFGEXP_BCSIGNAL_PHYS_LIMIT_LOW} = $self->GetPhysMin();
    $o->{CFGEXP_BCSIGNAL_PHYS}->{CFGEXP_BCSIGNAL_PHYS_LIMIT_HIGH} = $self->GetPhysMax();
    $o->{CFGEXP_BCSIGNAL_EXT} = $extRep;
    $o->{CFGEXP_BCSIGNAL_NUMBERS} = $sigNums;
    $o->{CFGEXP_BCSIGNAL_BITFIELDS} = $bitFieldExport;
    $o->{CFGEXP_BCSIGNAL_FILEREF} = $self->GetFileRef();

  return $o;
}

package signals_std_mcspsignal_bitfield;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;

####################################################################################################
# Initialization of "signals_std_mcspsignal_bitfield".
#
####################################################################################################
sub New
{
  my  $invocant = shift;
  my  $class    = ref($invocant) || $invocant;
  my  %params = @_;
  my  $result = 0;
  my  $reason = "";
  my  $temp   = "";


  my $self =  {
                valid       =>    0,
                failure     =>    "",
                destination =>
                {
                  startbit    =>  undef,        #Destination bit position of bitfield
                  endbit      =>  undef,        #Endbit in the destination bitfield
                },
                source      =>
                {
                  signal      =>  undef,        #Origin Signal
                  message     =>  undef,        #Origin message
                  datatype    =>  undef,        #Datatype of origin message
                  startbit    =>  undef,        #Where the bitfield starts in the message
                  length      =>  undef,        #Length of the bitfield
                }
              };
  bless $self, $class;
  #Store parameters
  $result += $self->SetBitPosDestination( $params{destinationbit},
                                          signals_std_mcspsignal->SIGNALS_BGMAXSIGLENGTH,
                                          \$temp) if(defined($params{destinationbit}));
  $reason .= $temp . "\n" if($temp ne "");
  $temp = "";
  $result += $self->SetSourceDataType($params{sourcedatatype}, \$temp) if(defined($params{sourcedatatype}));
  $reason .= $temp . "\n" if($temp ne "");
  $temp = "";

  $result += $self->SetSourceSignalName($params{sourcesignal}) if(defined($params{sourcesignal}));
  $result += $self->SetSourceMessage($params{sourcemessage}) if(defined($params{sourcemessage}));
  $result += $self->SetSourceStartBit($params{sourcestartbit}) if(defined($params{sourcestartbit}));
  $result += $self->SetSourceLength($params{sourcelength}) if(defined($params{sourcelength}));
  if($self->GetSourceLength() == 0)
  {
    $result += $self->SetEndBitDestination($self->GetBitPosDestination() + $self->GetSourceLength());
  }
  else
  {
    $result += $self->SetEndBitDestination($self->GetBitPosDestination() + $self->GetSourceLength() - 1);
  }
  if($result == 7)
  {
    #All set functions were called correctly, set validity to true
    $self->{valid} = 1;
  }
  else
  {
    $self = {
              valid             => 0,
              invalidityreason  =>  $reason,
            };
    bless $self, $class;
  }

  return $self;
}

####################################################################################################
# GetInvalidityReason
# Returns the reason why a bitfield is invalid
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
#
# Returns the reason why a bitfield is invalid
####################################################################################################
sub GetInvalidityReason
{
  my  ($self)  = @_;
  return $self->{invalidityreason};
}


####################################################################################################
# IsValid
# Returns whether the bitfiels is valid
#
# Returns whether the bitfiels is valid
#   1:  Is valid
#   0:  Is invalid
####################################################################################################
sub IsValid
{
  my  ($self) = @_;
  return $self->{valid};
}

####################################################################################################
# SetEndBitDestination
# Sets the endbit of the source bitfield
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# $_[1] Endbit
####################################################################################################
sub SetEndBitDestination
{
  my  ($self, $endBit)  = @_;
  if(defined($endBit))
  {
    $self->{destination}{endbit} = $endBit;
    return 1;
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# GetEndBitDestination
# Returns the endbit of the source bitfield
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# Returns the endbit of the source bitfield
####################################################################################################
sub GetEndBitDestination
{
  my  ($self) = @_;
  if(defined($self->{destination}{endbit}))
  {
    return $self->{destination}{endbit};
  }
  else
  {
    return "";
  }
}


####################################################################################################
# GetExtDeclMessage
# Returns the external declaration of the used message
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# Returns the external declaration of the used message
####################################################################################################
sub GetExtDeclMessage
{
  my  ($self) = @_;
  return  "extern " . $self->GetSourceDataType() . " " . $self->GetSourceMessage() . ";\n";
}

####################################################################################################
# GetFuncCode
# Returns the function code to read the bitfield
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# Returns the function code to read the bitfield
####################################################################################################
sub GetFuncCode
{
  my  ($self)  = @_;
  return  "(SrvB_GetBitField(" . $self->GetSourceMessage() . ", " . $self->GetSourceStartBit() .
          ", " . $self->GetSourceLength() . ") << " . $self->GetBitPosDestination() . ")";
}

####################################################################################################
# SetSourceStartBit
# Sets the length of the source bitfield
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# $_[1] Datatype as string
####################################################################################################
sub SetSourceStartBit
{
  my  ($self, $startBit, $ptReason)  = @_;
  if(defined($startBit))
  {
    $self->{source}{startbit} = $startBit;
    return 1;
  }
  else
  {
    #In case the user has passed a pointer to store the reason - give it to him
    if(defined($ptReason))
    {
      $$ptReason = "Undefined value for the start bit position configured";
    }
    return 0;
  }
}
####################################################################################################
# GetSourceStartBit
# Returns the length of the source bitfield
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# Returns the length of the source bitfield
####################################################################################################
sub GetSourceStartBit
{
  my  ($self) = @_;
  if(defined($self->{source}{startbit}))
  {
    return $self->{source}{startbit};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetSourceLength
# Sets the length of the source bitfield
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# $_[1] Datatype as string
####################################################################################################
sub SetSourceLength
{
  my  ($self, $length)  = @_;
  if(defined($length))
  {
    $self->{source}{length} = $length;
    return 1;
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# GetSourceLength
# Returns the length of the source bitfield
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# Returns the length of the source bitfield
####################################################################################################
sub GetSourceLength
{
  my  ($self) = @_;
  if(defined($self->{source}{length}))
  {
    return $self->{source}{length};
  }
  else
  {
    return "";
  }
}



####################################################################################################
# SetSourceDataType
# Sets the datatype of the source message
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# $_[1] Datatype as string
# Returns whether the datatype was suitable
#   1:  The datatype was correct - set
#   0:  Incorrect datatype - not set
####################################################################################################
sub SetSourceDataType
{
  my  ($self, $type, $ptReason)  = @_;
  if($type eq "uint8" or $type eq "uint16" or $type eq "uint32")
  {
    $self->{source}{datatype} = $type;
    return 1;
  }
  else
  {
    #In case the user has passed a pointer to store the reason - give it to him
    if(defined($ptReason))
    {
      $$ptReason = "Datatype of the source message needs to be of type unsigned";
    }
    return 0;
  }
}
####################################################################################################
# GetSourceDataType
# Returns the datatype of the source Message
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# Returns the datatype of the source Message
####################################################################################################
sub GetSourceDataType
{
  my  ($self) = @_;
  if(defined($self->{source}{datatype}))
  {
    return $self->{source}{datatype};
  }
  else
  {
    return "";
  }
}



####################################################################################################
# SetSourceMessage
# Sets the name of the source message
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# $_[1] Name of the source Message
# Returns 1
####################################################################################################
sub SetSourceMessage
{
  my  ($self, $messName)  = @_;
  $self->{source}{message} = $messName;
  return 1;
}
####################################################################################################
# GetSourceMessage
# Returns the name of the source Message
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# Returns the name of the source Message
####################################################################################################
sub GetSourceMessage
{
  my  ($self) = @_;
  if(defined($self->{source}{message}))
  {
    return $self->{source}{message};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetSourceSignalName
# Sets the name of the source Signal
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# $_[1] Name of the source Signal
# Returns 1
####################################################################################################
sub SetSourceSignalName
{
  my  ($self, $sigName, $ptReason) = @_;
  $self->{source}{signal} = $sigName,
  return 1;
}
####################################################################################################
# GetSourceSignalName
# Returns the name of the source Signal
# $_[0] Pointer to signals_std_mcspsignal_bitfield object
# Returns the name of the source Signal
####################################################################################################
sub GetSourceSignalName
{
  my  ($self) = @_;
  if(defined($self->{source}{signal}))
  {
    return $self->{source}{signal};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# GetBitPosDestination
# Returns the destination bit position of the bit field in the MCSP Signal
# $_[0] signals_std_mcspsignal_bitfield object
# Returns the destination bit position of the bit field in the MCSP Signal
####################################################################################################
sub GetBitPosDestination
{
  my  ($self) = @_;
  if(defined($self->{destination}{startbit}))
  {
    return $self->{destination}{startbit};
  }
  else
  {
    return -1;
  }
}
####################################################################################################
# SetBitPosDestination
# Returns the destination bit position of the bit field in the MCSP Signal
# $_[0] signals_std_mcspsignal_bitfield object
# Returns whether setting the bit position was succesfull:
#   1:  Everything went fine
#   0:  faulty value
####################################################################################################
sub SetBitPosDestination
{
  my  ($self, $value, $parentlength, $ptReason) = @_;
  my  $tmp = {content => $value}; #VI_IsValid is is meant to work on ConfData content, therefore
                                  #we need to create a temporary hash of this structure
  if(signals_conf_basetypes::VI_IsValid($tmp, {limlow => 0, limhigh => $parentlength}))
  {
    #Valid bit position and in range - store it
    #Hint: VI_IsValid has already cleaned $tmp - so we use this instead of $value
    $self->{destination}{startbit} = $tmp->{content};
    return 1;
  }
  else
  {
    #In case the user has passed a pointer to store the reason - give it to him
    if(defined($ptReason))
    {
      $$ptReason =  "Destination bit position (" . $value . ") is out of range [0..." .
                    $parentlength . "]";
    }
    return 0;
  }
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}
