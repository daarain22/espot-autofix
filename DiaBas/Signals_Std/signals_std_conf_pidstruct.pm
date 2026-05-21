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
####################################################################################################
# package signals_std_conf_pidstruct
#   Package for handling of I15031 configuration. It reads and parses the I15031 configuration and
#   provides access functions to the configuration
####################################################################################################
package signals_std_conf_pidstruct;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# New
# Creates a new pid list object
# $_[0] package name
# $_[1] Pointer to configuration hash
# Returns a new object
####################################################################################################
sub New
{
  my  ($invocant, $data) = @_;
  my  $class = ref($invocant) || $invocant;
  my  $self = bless({
                      versioninfo =>  $data->{ISO15031_VERSIONINFO},
                      pidlist     =>  {},
                     }, $class);
  ##################################################################################################
  # Check the version info, replace missing info by default values
  ##################################################################################################
  my  $versionInfo =
  {
    ISO15031_VERSIONINFO_SPECTYPE               =>  "Unknown",
    ISO15031_VERSIONINFO_REVISION               =>  "Unknown",
    ISO15031_VERSIONINFO_MODELYEAR              =>  "Unknown",
    ISO15031_VERSIONINFO_COMBUSTIONTYPES        =>  "Unknown",
    ISO15031_VERSIONINFO_COMBUSTIONTYPE_CHOSEN  =>  "Unknown",
  };
  foreach my $key (keys(%{$versionInfo}))
  {
    if(!defined($self->{versioninfo}{$key}{content}))
    {
      $self->{versioninfo}{$key}{content} = $versionInfo->{$key};
      conf_process::Log("Missing element " . $key . " in version info of OBD norm. " .
                        "Using default value.")
    }
  }
  ##################################################################################################
  #Loop all contained PIDs and store them in a PID indicated list
  ##################################################################################################
  foreach my $confPid (@{$data->{ISO15031_PID}})
  {
    #Make the ConfData PID a new element
    bless($confPid, "signals_std_conf_pid");
    $confPid->{supportinfo} = 0;
    $confPid->{supportstart} = undef;
    $confPid->{supportend} = undef;
    $confPid->{elmbystartbit} = {};

    #Loop and analyse all elements within the PID
    foreach my $confElm (@{$confPid->{PID_ELEMENTS}{PID_ELEMENT}})
    {
      #Make the ConfData Value a new element
      bless($confElm, "signals_std_conf_pidelement");
      #HMN2FE: Temporary clean until the iso converter works properly
      $confElm->CleanElement();

      #Calculate the absolute startbit and the endbit of this element
      #This means, that each element will be addressed with an absolute bitposition in the total
      #PID. I.e. the element that starts at bit 42 in the PID is located at bit 1 of byte F
      # ByteA:  0...7
      # ByteB:  8...15
      # ByteD: 16...23
      # ByteE: 24...31
      # ByteF: 32...39
      # ByteG: 40...47
      # ByteH: 48...55
      # ...
      my  @tmpByte  = split(/,/, $confElm->GetStartByte()); #Fetch the occupied Bytes as a least
      my  @tmpBit   = split(/-/, $confElm->GetOccBits());   #Fetch all occupied bits
      my  $startBit = $tmpBit[0];                           #Fetch the start bit from the occ. bits
      #Add the offset within the startbyte to the bitposition of the startbyte itself
      $startBit += signals_std_pidctrl_common::ConvertDataByte2Position($tmpByte[0]) * 8;
      
      if($confPid->IsPidOverLong() == 1)
      {
         $startBit = $confElm->{PID_ELEMENT_ABSOLUTEBITPOSINPID}->{content};
        
      }
      #Store the endbit by calculating it from startposition and length
      my  $endBit = $startBit + $confElm->GetLength() - 1;
      #Store the position
      $confElm->{absolutebitpositioninpid} =
      {
        startbit  => $startBit,
        endbit    => $endBit,
      };

      #Check if there is a support element in this PID
      if($confElm->IsSupport() == 1)
      {
        #Support element found. Store relevant information directly in the PID
        $confPid->{supportinfo}   = 1;
        #Init if not defined yet
        $confPid->{supportstart}  = $confElm->GetStartBitInPID() if(!defined($confPid->{supportstart}));
        $confPid->{supportend}    = $confElm->GetEndBitInPID() if(!defined($confPid->{supportend}));
        #Store the start and end bit
        $confPid->{supportstart}  = signals_common::Min($confPid->{supportstart}, $confElm->GetStartBitInPID());
        $confPid->{supportend}    = signals_common::Max($confPid->{supportend}, $confElm->GetEndBitInPID());
      }



      #Store the element also with it's absolute bit position in the PID for easier reference
      #This way, it can be addressed in a better way later
      $confPid->{elmbystartbit}{$confElm->{absolutebitpositioninpid}{startbit}} = $confElm;
    }
    #Store the PID in the PID list
    $self->{pidlist}{$confPid->GetPIDNumDec()} = $confPid;
  }
  #Return the iso configuration itself
  return $self;
}

####################################################################################################
# GetSpecType
# Returns the type of obd specification
# $_[0] Pointer to signals_std_conf_pidstruct object
# Returns:
#   SAE
#   ISO
####################################################################################################
sub GetSpecType
{
  my  ($self) = @_;
  return $self->{versioninfo}{ISO15031_VERSIONINFO_SPECTYPE}{content};

}

####################################################################################################
# GetVersionDate
# Returns the date of the obd norm
# $_[0] Pointer to signals_std_conf_pidstruct object
# Returns the date of the obd norm
####################################################################################################
sub GetVersionDate
{
  my  ($self) = @_;
  return $self->{versioninfo}{ISO15031_VERSIONINFO_REVISION}{content};

}

####################################################################################################
# GetModelYear
# Returns the model year of the obd norm
# $_[0] Pointer to signals_std_conf_pidstruct object
# Returns the model year of the obd norm
####################################################################################################
sub GetModelYear
{
  my  ($self) = @_;
  return $self->{versioninfo}{ISO15031_VERSIONINFO_MODELYEAR}{content};
}

####################################################################################################
# GetSuppCombTypes
# Returns the supported combustion types of the obd norm
# $_[0] Pointer to signals_std_conf_pidstruct object
# Returns the supported combustion types of the obd norm
####################################################################################################
sub GetSuppCombTypes
{
  my  ($self) = @_;
  return $self->{versioninfo}{ISO15031_VERSIONINFO_COMBUSTIONTYPES}{content};
}

####################################################################################################
# GetCombTypesProject
# Returns the combustion type chosen in the project
# $_[0] Pointer to signals_std_conf_pidstruct object
# Returns the combustion type chosen in the project
####################################################################################################
sub GetCombTypesProject
{
  my  ($self) = @_;
  return $self->{versioninfo}{ISO15031_VERSIONINFO_COMBUSTIONTYPE_CHOSEN}{content};
}


####################################################################################################
# ExistsPID
# Returns if a given PID exists
# $_[0] Pointer to signals_std_conf_pidstruct object
# $_[1] PID number as decimal value
# Returns:
#   0:  PID does not exist
#   1:  PID does exist
####################################################################################################
sub ExistsPID
{
  my  ($self, $pidNum)  = @_;
  if(defined($self->{pidlist}{$pidNum}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetPID
# Returns the pointer to a PID, identified by it's PID number
# $_[0] Pointer to signals_std_conf_pidstruct object
# $_[1] PID number as decimal value
# Returns the pointer to a PID, identified by it's PID number
####################################################################################################
sub GetPID
{
  my  ($self, $pidNum)  = @_;
  if(defined($self->{pidlist}{$pidNum}))
  {
    return $self->{pidlist}{$pidNum};
  }
  else
  {
    return undef;
  }
}

####################################################################################################
# GetListPIDs
# Returns the list of all PIDs in the ISO structure
# $_[0] Pointer to signals_std_conf_pidstruct object
# Returns the list of all PIDs in the ISO structure as an array
####################################################################################################
sub GetListPIDs
{
  my  ($self) = @_;
  my  @retAr  = ();
  foreach my $pid (sort({$a <=> $b} keys(%{$self->{pidlist}})))
  {
    push @retAr, $pid;
  }
  return @retAr;
}

####################################################################################################
# Package signals_std_conf_pid handles one PID and it's attributes
####################################################################################################
package signals_std_conf_pid;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# GetFillSigsForGap
# Returns a list of Fillsignals to be added into an existing gap in a PID
# $_[0] Pointer to pid object
# $_[1] Absolute startbit of gap in PID
# $_[2] Absolute endbit of gap in PID
# Returns a list of Fillsignals to be added into an existing gap in a PID as an array of bitlengths
####################################################################################################
sub GetFillSigsForGap
{
  my  ($self, $startBit, $endBit) = @_;
  my  $firstElm = $self->GetElementIDForBitPos($startBit);
  my  $lastElm  = $self->GetElementIDForBitPos($endBit);
  my  @retAr  = ();

  if($firstElm == $lastElm)
  {
    #The gap is within one element, PID structure does not dictate the fill signal structure,
    #search for appropriate Fillsignals
    @retAr = $self->GetFillSigsFromBitLength($endBit - $startBit + 1);
  }
  else
  {
    #Gap covers more than one element. That is being to be a bit more complicated...
    #Three steps need to be done:
    #1: Calculate remaining length in Bits within first element
    #2: Calculate remaining length in Bits within last element
    #3: Calculate remaining elements within first and last element and return fillsignals according
    #   to those remaining elements
    my  $firstElmObj = $self->GetElement($firstElm);
    my  $lastElmObj = $self->GetElement($lastElm);

    my  $length1  = $firstElmObj->GetEndBitInPID() - $startBit + 1;
    my  $length2  = $endBit - $lastElmObj->GetStartBitInPID() + 1;

    #Temporary fill signal list for each steps
    my  @lstFS1 = $self->GetFillSigsFromBitLength($length1);
    my  @lstFS2 = $self->GetFillSigsFromBitLength($length2);
    my  @lstFS3 = ();

    if(($lastElm - $firstElm) > 1)
    {
      #There are remaining elements
      for (my $elm = $firstElm + 1; $elm < $lastElm; $elm++)
      {
        push @lstFS3, $self->GetElement($elm)->GetLength();
      }
    }
    push @retAr, @lstFS1, @lstFS3, @lstFS2;

  }
  return @retAr;
}

####################################################################################################
# GetFillSigsFromBitLength
#
#
#
####################################################################################################
sub GetFillSigsFromBitLength
{
  my  ($self, $length)  = @_;
  my  @retAr  = ();
  my  $idx = 0;
  my  @lstFSL = reverse(sort({$a <=> $b} signals_std_defaultconf::GetLstFilLSigLength()));
  #search appropriate fill signal lengths for the given gap
  while ($length > 0)
  {
    if($length >= $lstFSL[$idx])
    {
      #Fill Signal fits, add it's length to the return list, reduce length and keep on searching...
      push @retAr, $lstFSL[$idx];
      $length -= $lstFSL[$idx];
    }
    else
    {
    $idx++;
    }
  }
  return @retAr;
}


####################################################################################################
# Signal2ElementRange
# Converts a given Signal position within this PID to a list of all elements that overlap with the
# Signal
# $_[0] Pointer to pid object
# $_[1] Startbyte of the Signal
# $_[2] Startbit within the startbyte
# $_[3] Length in Bits of the Signal
# Returns:
#   Array that contains all element indices, i.e. (2,3) if the second and third element cover the
#   Signal.
####################################################################################################
sub Signal2ElementRange
{
  my  ($self, $startByte, $startBit, $sigLength) = @_;
  my  @retAr  = ();
  #Calculate the absolute start and end bits of the Signal within the PID
  my  $startPos = (signals_std_pidctrl_common::ConvertDataByte2Position($startByte) * 8) + $startBit;
  my  $endPos   = $startPos + $sigLength - 1;

  #Get the element that is at the startposition of the Signal
  my  $firstIdx = $self->GetElementStartBitForBitPos($startPos);
  #Get the element that is at the endposition of the Signal
  my  $lastIdx = $self->GetElementStartBitForBitPos($endPos);

  #Build the list of all elements in this range
  if($firstIdx != -1 and $lastIdx != -1)
  {
    @retAr = ($firstIdx...$lastIdx);
  }

  return @retAr;
}

####################################################################################################
# GetElementStartBitForBitPos
# Returns the startbit of the element which occupies the given bit
# $_[0] Pointer to pid object
# $_[1] Bitposition
# Returns the startbit of the element which occupies the given bit
####################################################################################################
sub GetElementStartBitForBitPos
{
  my  ($self, $bit) = @_;
  #Loop all elements of the PID in ascending order and search the one whose end bit is greater or
  #equal the searched bit
  foreach my $startBit (sort({$a <=> $b} keys(%{$self->{elmbystartbit}})))
  {
    my  $elm = $self->{elmbystartbit}{$startBit};
    if($elm->GetEndBitInPID() >= $bit)
    {
      return $startBit;
    }
  }
  return -1;
}

####################################################################################################
# GetElementIDForBitPos
# Returns the index of the element which occupies the given bit
# $_[0] Pointer to pid object
# $_[1] Bitposition
# Returns the index of the element which occupies the given bit
####################################################################################################
sub GetElementIDForBitPos
{
  my  ($self, $bit) = @_;
  #Loop all elements of the PID in ascending order and search the one whose end bit is greater or
  #equal the searched bit
  for(my $idx = 0; $idx < scalar(@{$self->{PID_ELEMENTS}{PID_ELEMENT}}); $idx ++)
  {
    my  $elm = ${$self->{PID_ELEMENTS}{PID_ELEMENT}}[$idx];
    if($elm->GetEndBitInPID() >= $bit)
    {
      return $idx;
    }
  }
  return -1;
}

####################################################################################################
# NumberOfElementsInIndex
#   Returns the number of PID elements present in ISOSPEC for the configured signal
# $_[0] Pointer to pid object
# $_[1] startbit of the index
# $_[2] endbit of the index
# Returns:
# Number of PID elements in the ISOSPEC for the configured signal
####################################################################################################
sub NumberOfElementsInIndex
{
  my  ($self,$startbit,$endbit)  = @_;
  my $cnt = 0;
  for(my $idx = 0; $idx < scalar(@{$self->{PID_ELEMENTS}{PID_ELEMENT}}); $idx ++)
  {
    my  $elm = ${$self->{PID_ELEMENTS}{PID_ELEMENT}}[$idx];
    if(($elm->GetStartBitInPID() >= $startbit) and ($elm->GetEndBitInPID() <= $endbit))
    {
       $cnt++;
    }
    
  }
  return $cnt;

}                                                            


####################################################################################################
# HasSupportInfo
# Returns whether the PID has support (a) byte(s)
# $_[0] Pointer to pid object
# Returns:
#   0:  No support info for this PID
#   1:  Support info is present for this PID
####################################################################################################
sub HasSupportInfo
{
  my  ($self) = @_;
  if(defined($self->{supportinfo}))
  {
    return $self->{supportinfo};
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# GetSupportRange
#   Returns an array containing the start and end bit of the support element
# $_[0] Pointer to pid object
#   Returns an array containing the start and end bit of the support element
####################################################################################################
sub GetSupportRange
{
  my  ($self) = @_;
  if($self->HasSupportInfo())
  {
    return ($self->{supportstart}, $self->{supportend});
  }
  else
  {
    return undef;
  }
}

####################################################################################################
# GetPIDNumHex
#   Returns the PID number as a hexadecimal value
# $_[0] Pointer to pid object
#   Returns the PID number as a hexadecimal value
####################################################################################################
sub GetPIDNumHex
{
  my  ($self)  = @_;
  return "0x" . $self->{PIDNUM}{content};
}

####################################################################################################
# GetPIDNumDec
#   Returns the PID number as a decimal value
# $_[0] Pointer to pid object
#   Returns the PID number as a decimal value
#####################################################################################################
sub GetPIDNumDec
{
  my  ($self)  = @_;
  return signals_common::Hex2Dez($self->GetPIDNumHex());

}
####################################################################################################
# GetDesc
#   Returns the description of the PID
# $_[0] Pointer to pid object
#   Returns the description of the PID
####################################################################################################
sub GetDesc
{
  my  ($self)  = @_;
  return $self->{PIDSHORTDESC}{content};
}

####################################################################################################
# GetLength
#   Returns the length in Bits
# $_[0] Pointer to pid object
#   Returns the length in Bits
####################################################################################################
sub GetLength
{
  my  ($self)  = @_;
  return $self->{LENGTH}{content};
}

####################################################################################################
# GetNumElements
#   Returns the number of elements in the PID
# $_[0] Pointer to pid object
#   Returns the number of elements in the PID
####################################################################################################
sub GetNumElements
{
  my  ($self) = @_;
  return scalar(@{$self->{PID_ELEMENTS}{PID_ELEMENT}});
}
####################################################################################################
# GetListElements
#   Returns the list of elements
# $_[0] Pointer to pid object
#   Returns the list of elements as pointer to an array
####################################################################################################
sub GetListElements
{
  my  ($self) = @_;
  return $self->{PID_ELEMENTS}{PID_ELEMENT};
}
####################################################################################################
# GetElement
#   Returns a value identified by it's index
# $_[0] Pointer to pid object
# $_[1] Index
#   Returns a value identified by it's index
####################################################################################################
sub GetElement
{
  my  ($self, $index) = @_;
  if(defined(${$self->{PID_ELEMENTS}{PID_ELEMENT}}[$index]))
  {
    return ${$self->{PID_ELEMENTS}{PID_ELEMENT}}[$index];
  }
  else
  {
    return undef;
  }
}

####################################################################################################
# GetReport
# Returns the report of one PID as table hash for signals_report_gen
# $_[0] Pointer to pid object
# Returns the report of one PID as table hash for signals_report_gen
####################################################################################################
sub GetReport
{
  my  ($self) = @_;
  my  $table  =
  {
    type      =>  "TABLE",
    title     =>  "PID\$" . $self->GetPIDNumHex(),
    header    =>  ["DataByte(s)", "Bit(s) in Byte", "Bit(s) absolute", "Desc"],
    colwidths =>  [20, 20,20,40],
    border    =>  1,
    content   =>  [],
  };
  foreach my $elm (@{$self->GetListElements()})
  {
    push @{$table->{content}},  [
                                  $elm->GetStartByte(),
                                  $elm->GetOccBits(),
                                  "[" . $elm->GetStartBitInPID() . "..." .
                                  $elm->GetEndBitInPID() . "]",
                                  $elm->GetDesc(),
                                ];
  }

  return $table;
}



####################################################################################################
# IsPidOverLong
#   Returns wheather the PID is a overlong PID
# $_[0] Pointer to PID object
#   Returns the overlong information
#   0 is the default return value
####################################################################################################
sub IsPidOverLong
{
	my  ($self) = @_;
	if ($self ne "")
	{
		if (defined($self->{PID_OVERLONG}{content}))
		{
			return $self->{PID_OVERLONG}{content};
		}
		else
		{
			return 0;
		}
	}
	else
	{
		return 0;
	}	
}




####################################################################################################
# Package signals_std_conf_pidelement handles one value/element within a PID
####################################################################################################
package signals_std_conf_pidelement;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# GetStartByte
#   Returns the first byte to be occupied by this element
# $_[0] Pointer to PID element
#   Returns the first byte to be occupied by this element
####################################################################################################
sub GetStartByte
{
  my  ($self) = @_;
  return $self->{PID_ELEMENT_OCCUPIEDBYTES}{content};
}

####################################################################################################
# GetOccBits
#   Returns the occupied bits within a byte of this element
# $_[0] Pointer to PID element
#   Returns the occupied bits within a byte of this element
####################################################################################################
sub GetOccBits
{
  my  ($self) = @_;
  if(defined($self->{PID_ELEMENT_OCCUPIEDBITS}))
  {
    #Bitwise element, occupied Bits are given explicitely
    return $self->{PID_ELEMENT_OCCUPIEDBITS}{content};
  }
  else
  {
    #Byte element - occupied Bits are given implicitely
    return "0-7";
  }
}

####################################################################################################
# GetStartBitInPID
#   Returns the absolute start bit of the element within the PID
# $_[0] Pointer to PID element
#   Returns the absolute start bit of the element within the PID
####################################################################################################
sub GetStartBitInPID
{
  my  ($self) = @_;
  return $self->{absolutebitpositioninpid}{startbit};
}

####################################################################################################
# GetEndBitInPID
#   Returns the absolute end bit of the element within the PID
# $_[0] Pointer to PID element
#   Returns the absolute end bit of the element within the PID
####################################################################################################
sub GetEndBitInPID
{
  my  ($self) = @_;
  return $self->{absolutebitpositioninpid}{endbit};
}

####################################################################################################
# IsSupport
#   Returns whether the element is a support element or not
# $_[0] Pointer to PID element
# Returns:
#   0:  No support element
#   1:  Is support element
####################################################################################################
sub IsSupport
{
  my  ($self) = @_;
  return $self->{PID_ELEMENT_ISSUPPORT}{content};
}

####################################################################################################
# IsReserved
#   Returns whether the element is reserved by ISO/SAE
# $_[0] Pointer to PID element
# Returns:
#   0:  Not reserved
#   1:  Reserved
####################################################################################################
sub IsReserved
{
  my  ($self) = @_;
  return $self->{PID_ELEMENT_ISRESERVED}{content};
}


####################################################################################################
# GetDesc
#   Returns the description of the element
# $_[0] Pointer to PID element
#   Returns the description of the element
####################################################################################################
sub GetDesc
{
  my  ($self) = @_;
  return $self->{PID_ELEMENT_SHORTDESC}{content};
}

####################################################################################################
# GetLength
#   Returns the length in Bits of the element
# $_[0] Pointer to PID element
#   Returns the length in Bits of the element
####################################################################################################
sub GetLength
{
  my  ($self) = @_;
  return $self->{PID_ELEMENT_LENGTH}{content};
}

####################################################################################################
# HMN2FE
# Temporary function for cleaning the content of a PID element as the ISO converter does not seem
# to work properly...
# HMN2FE
####################################################################################################
sub CleanElement
{
  my  ($self) = @_;

  foreach my $key (keys(%{$self}))
  {
    if (($key ne "FileRef")&&($key ne "Module")&&($key ne "content"))
    {
      $self->{$key}{content} = signals_common::Clean($self->{$key}{content});
    }
  }
}

{1;}
