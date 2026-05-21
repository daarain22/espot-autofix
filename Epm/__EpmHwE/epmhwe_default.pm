#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#

####################################################################################################
# Package for default handling of EpmHwe
# Put everything in here that shall handle default initialisation in a generic way.
#   Provided packages:
#   - epmhwe_default_dpll:  Handles all DPLL registers. It reads the default configuration file
#                           and creates a DPLL object storing all default values of all registers
#                           in this file.
####################################################################################################

####################################################################################################
# ToDo: Datenberechnung schlaegt noch fehl, Laenge der Register ist falsch
####################################################################################################

package epmhwe_default;
use strict;
use warnings;
use Data::Dumper;


####################################################################################################
# GetOsIsrList
#   Returns an array containing all expected Os ISR containers
####################################################################################################
sub GetOsIsrList
{
    return qw(
                OS_EpmHCaS1_ISR
				OS_EpmHCaS2_ISR
				OS_EpmHCaS3_ISR
				OS_EpmHCaS4_ISR
				OS_EpmHCrS_GapDet_ISR
				OS_EpmHCrS_Inc_ISR
				OS_EpmHCrS_TimeOut_ISR
				OS_EpmHCrS_dPllCor_ISR
				OS_Epm_ISR
            );
}




sub GetReport
{
  my  ($self) = @_;
  my  $report =
  {
    type    =>  "CHAPTER",
    title   =>  "DPLL initialisation",
    id      =>  "epmhwe_crs_dpllinit",
    content =>  [],
  };

  #Add the report of DPLL module
  foreach my $regName ($self->GetListRegister())
  {
    my  $reg = $self->GetRegister($regName);
    push @{$report->{content}}, $reg->GetReport();
  }

  return $report;
}


####################################################################################################
# GetListRegister
# $_[0] Pointer to epmdb_default_dpll object
# Returns an array of sorted register names
####################################################################################################
sub GetListRegister
{
  my  ($self) = @_;
  return sort(keys(%{$self->{registers}}));
}

####################################################################################################
# GetRegister
#   Returns a register identified by it's name
# $_[0] Pointer to epmdb_default_dpll object
# $_[1] Name of the register
# Returns:
#   - Pointer to register object if the passed name exists
#   - undef if not
####################################################################################################
sub GetRegister
{
  my  ($self, $regName) = @_;
  if(defined($self->{registers}{$regName}))
  {
    return $self->{registers}{$regName};
  }
  else
  {
    return undef;
  }
}


####################################################################################################
#
####################################################################################################
package register;
use strict;
use warnings;
use Data::Dumper;
our @ISA=qw(epmdb_base);

sub MapDataType
{
  my  ($bitLength)  = @_;
  my  $types =
  {
    0 =>  "uint8",
    1 =>  "uint16",
    2 =>  "uint32",
    3 =>  "uint32",
  };
  if($bitLength == 1)
  {
    return "uint8";		#Use uint8 until a proper bit datatype can be assigned
  }
  else
  {
    if($bitLength <= 32)
    {
      $types->{int(($bitLength - 1) / 8)};
    }
    else
    {
      return "#error ";
    }
  }
}

####################################################################################################
#
####################################################################################################
sub New
{
  my  ($ref, $name)  = @_;
  my  $class = ref($ref) || $ref;
  my  $self =
  {
    name      =>  $name,
    typename  =>  epmsrv::GetTypedefName("EpmHCrS", $name),
    parent    =>  undef,
  };


  bless $self, $class;
  return $self;
}
####################################################################################################
#
####################################################################################################
sub SetParent
{
  my  ($self, $parent) = @_;
  $self->{parent} = $parent,
}

####################################################################################################
#
####################################################################################################
sub GetCodeStructDef
{
  my  ($self) = @_;
  my  $retStr = "";
  my  @header = ("type", "name");
  my  @data = (["uint32", $self->Name()]);
  my  $comment = $self->{parent}{db}->GetCodeGen()->GetComment("Type definition for register " . $self->Name(), 0);

  foreach my $fieldName (reverse sort {$self->{byid}{$a}->{bitlength} <=> $self->{byid}{$b}{bitlength}} keys(%{$self->{byid}}))
  {
    my $field = $self->GetField($fieldName);
    push @data, [MapDataType($field->Length()), $field->Name()];
  }
  $retStr = $comment . conf_process::GetCStruct($self->TypeName(), \@header, \@data);
  return $retStr;
}


sub Add
{
  my  ($self, $id, $start, $len, $default, $longname) = @_;
  $id = epmsrv::Clean($id);

  my  $field = register_field->New($id, $start, $len, $default, $longname);
  $self->{byid}{$id} = $field;
  $self->{bybitpos}{$field->StartBit()} = $field;
}

sub GetData
{
  my  ($self, $varName) = @_;
  my  @header = ("dfefewfwefe");
  my  @data = ();
  my  $regCont = "";
  my  $codeGen  = $self->{parent}{db}->GetCodeGen();
  my  $comment  = $codeGen->GetComment("Initialisation of register " . $self->Name(), 0);

  my  $lineWidth  = $codeGen->CodeGen_LineWidth();
  my  $indent     = $codeGen->CodeGen_Indent();

  #Create list of all fields in the correct order
  my  @lstBitPos = sort {$self->{bybitpos}{$a}{startbit} <=> $self->{bybitpos}{$b}{startbit}} keys(%{$self->{bybitpos}});

  #Read first element
  my  $fieldLast = $self->GetFieldByStartBit(shift @lstBitPos);
  #Read default value
  my  $val = $fieldLast->Value() || 0;

  #Add empty Bits at the start in case the first element is not placed at bit 0
  $regCont = "0" x $fieldLast->StartBit() . "\n" if($fieldLast->StartBit != 0);

  #Put first element at begin of structure elements
  $regCont = epmsrv::WriteBit($val, $fieldLast->Length()) . $regCont;

  #Loop all register remaining fields
  foreach my $bitPos (@lstBitPos)
  {
    my  $fieldCurr  = $self->GetFieldByStartBit($bitPos);
    my  $start      = $fieldCurr->StartBit();
    my  $len        = $fieldCurr->Length();
    my  $diffBit    = $fieldCurr->StartBit() - $fieldLast->EndBit();
        $val        = $fieldCurr->Value() || 0;

    #Check if there is a gap between the current field and the last one. Fill in empty bits
    $regCont = "0" x ($diffBit - 1) . $regCont if($diffBit > 1);

    #Add the default value of the current field
    $regCont = epmsrv::WriteBit($val, $len) . $regCont;
    $fieldLast = $fieldCurr;
  }


  #If last bit does not end on a byte address, fill up with empty bits
  $regCont = "0" x (8 - (length($regCont) % 8)) . $regCont if((length($regCont) % 8) != 0);

  #Store complete register at first position - it's ensured that it'll always be in this position
  #First, convert the register value from binary to decimal
  my  $RegCompl = "0x" . sprintf('%X', oct("0b" . $regCont));
  push @data, [$RegCompl, $self->Name(), "Complete register - calculated from script"];

  my  $charMax = length($RegCompl);

  #Afterwards, loop all register fields and put their default value into the data array
  foreach my $fieldName (reverse sort {$self->{byid}{$a}->{bitlength} <=> $self->{byid}{$b}{bitlength}} keys(%{$self->{byid}}))
  {
    my  $field = $self->GetField($fieldName);
    my  $val = $field->Value() || 0;
    #Create a short comment containing the long name of the field and the data source
    my  $strTmp = $field->ReportSource();
    $strTmp = $field->LongName() . " - " . $strTmp if(defined($field->LongName()) and $field->LongName() ne "");

    push @data, [epmsrv_math::Dez2Hex($val), $fieldName, $strTmp];
    $charMax = length($val) if(length($val) > $charMax);
  }
  $charMax += 4;
  my   $ret = "";
  for (my $i = 0; $i <= $#data; $i++)
  {
    my  @d = @{$data[$i]};
    my  $line;
    if($i == $#data)
    {
      my  $val = " " x ($indent) . $d[0] . " " . " " x ($charMax - length($d[0]));
      $line  = $val . "/* " . $d[1];
    }
    else
    {
      my  $val = " " x ($indent) . $d[0] . "," . " " x ($charMax - length($d[0]));
      $line = $val . "/* " . $d[1];
    }
    #Add source comment of data in case not the default value is used
    $line .= " - " . $d[2] if($d[2] ne "");

    $line .= " " x ($lineWidth - 2 - length($line)) . "*/\n";
    $ret .= $line;
  }
  $ret = $comment . $self->TypeName() . " " . $varName . " =\n{\n" . $ret . "};\n";
}


sub TypeName{return $_[0]->{typename};}
sub Length{return $_[0]->{length};}

sub GetField
{
  my  ($self, $fieldName) = @_;
  return $self->{byid}{$fieldName} if(defined($self->{byid}{$fieldName}));
}

sub GetFieldByStartBit
{
  my  ($self, $startbit) = @_;
  return $self->{bybitpos}{$startbit} if(defined($self->{bybitpos}{$startbit}));
}

sub Exists
{
  my  ($self, $fieldName) = @_;
  return 1 if(defined($self->{$fieldName}));
  return 0;
}

sub GetReport
{
  my  ($self) = @_;
  my  $report =
  {
    type    =>  "CHAPTER",
    id      =>  "reg_conf_" . $self->Name(),
    title   =>  "Initialisation of register " . $self->Name(),
    content =>  [],
  };
  my  $table =
  {
    type      =>  "TABLE",
    align     =>  ["center", "left", "center", "center", "left"],
    colwidths =>  [15, 24, 15, 10, 50],
    content   =>  [],
    border    =>  1,
    header    =>  ["Field name", "Field desc.", "Bit pos/range", "Value", "Source of value"]
  };
  foreach my $bitPos (sort {$self->{bybitpos}{$a}{startbit} <=> $self->{bybitpos}{$b}{startbit}} keys(%{$self->{bybitpos}}))
  {
    my  $field = $self->GetFieldByStartBit($bitPos);
    my  $range;
    if($field->Length() > 1)
    {
      $range = "[" . $field->StartBit() . "..." . ($field->StartBit() + $field->Length() - 1) . "]",;
    }
    else
    {
      $range = $field->StartBit(),
    }
    push @{$table->{content}},
    [
      $field->Name(),
      $field->LongName(),
      $range,
      $field->Value(),
      $field->ReportSource()
    ];
  }
  push @{$report->{content}}, $table;
  return $report;
}
####################################################################################################
# package register_field
#   Handles one field in a register and stores it's bit position, length, identifier and default
#   value
####################################################################################################
package register_field;
use strict;
use warnings;
use Data::Dumper;
our @ISA=qw(epmdb_base);

####################################################################################################
# New
#   Creates a new field object and returns the pointer to it.
# $_[0] Reference to package
# $_[1] ID/Name of field
# $_[2] Startbit
# $_[3] Bitlength
# $_[4] Default value (as decimal value)
# Returns the pointer to the field object.
####################################################################################################
sub New
{
  my  ($ref, $id, $start, $len, $default, $longname)  = @_;
  my  $class = ref($ref) || $ref;
  $default = 0 if(defined($default) and $default eq "");
  $longname = "" if(!defined($longname));

  if(!defined($start) or !defined($len))
  {
    die("Element: " . $id . "\n");
  }
  my  $self =
  {
    startbit  =>  $start,
    bitlength =>  $len,
    endbit    =>  $start + $len - 1,
    default   =>  $default,
    value     =>  $default,
    usedefault=>  1,
    name      =>  $id,
    messsource=>  "Default value",
    longname  =>  $longname,
  };
  bless $self, $class;
  return $self;
}

sub SetValue
{
  my  ($self, $value, $strSource) = @_;
  if(defined($value))
  {
    $self->{value} = $value;
    $self->{usedefault} = 0;
    $self->{messsource} = $strSource;
    return 1;
  }
  return 0;
}

sub GetValue
{
  my  ($self) = @_;
  return $self->{value};
}

####################################################################################################
# Access functions for all properties of the field object
####################################################################################################
sub StartBit{return $_[0]->{startbit};}
sub EndBit{return $_[0]->{endbit};}
sub Length{return $_[0]->{bitlength};}
sub Default{return $_[0]->{default};}
sub UseDefault{return $_[0]->{usedefault};}
sub ReportSource{return $_[0]->{messsource};}
sub Value
{
  my  ($self) = @_;
  if($self->UseDefault())
  {
    return $self->Default();
  }
  return $self->{value};
}

1;



####################################################################################################
# hmn2fe: List of DPLL registers I currently don't know whether to implement
# DPLL_CTRL_2
# DPLL_CTRL_3
# DPLL_CTRL_4
# DPLL_CTRL_5
# DPLL_ACT_STA
# DPLL_AOSV_2
# DPLL_APT
# DPLL_APS
# DPLL_APT_2c
# DPLL_APS_1c3
# DPLL_NUTC
# DPLL_NUSC
# DPLL_NTI_CNT
# DPLL_IRQ_NOTIFY
# DPLL_IRQ_EN
# DPLL_IRQ_FORCINT
# DPLL_IRQ_MODE
# DPLL_EIRQ_EN
# DPLL_APT_sync
# DPLL_APS_sync
# DPLL_STATUS
# DPLL_ID_PMTR_0-313)
# DPLL_CTRL_0_shadow_TRIGGER
# DPLL_CTRL_0_shadow_STATE
# DPLL_CTRL_1_shadow_TRIGGER
# DPLL_CTRL_1_shadow_STATE
# DPLL_RAM_INI
####################################################################################################
