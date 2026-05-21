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

package signals_conversion;
require Exporter;

####################################################################################################
# Creation of a new conversion formula
# This one is universal, it can be used for either a linear, binary or linear from phys to int
# conversion formula. The type is deciced on the key "TYPE"
####################################################################################################
sub New
{
  my $invocant = shift;
  my $class    = ref($invocant) || $invocant;
  my $self  =
         {
            TYPE        =>  undef,  #Either LINEAR_PHYS2INT, LINEAR or BINARY
            INDEX       =>  undef,  #undef at moment of creation
            NAME        =>  undef,
            APPL        =>  undef,
            REALFACTOR  =>  undef,
            FACTOR      =>  undef,
            NORM        =>  undef,
            OFFSET      =>  undef,
            STARTPOS    =>  undef,
            LENGTH      =>  undef,
            VAL_B       =>  undef,
            VAL_C       =>  undef,
            VAL_E       =>  undef,
            VAL_F       =>  undef,
            DESC        =>  undef,
            FILE        =>  undef,
            INCANAME    =>  undef,
            EXTERN      =>  undef,
            USED        =>  undef,
            PRIO        =>  undef,
            WARNING     =>  undef,
            LOWPRIOLIST =>  [],
            REFEREDBY   =>  [],
            @_,
         };
  if(defined($self->{APPL}) and uc($self->{APPL}) eq "YES")
  {
    $self->{APPL} = 1;
  }
  if($self->{NAME} =~ /^SIGNALS_/)
  {
    $self->{NAME} =~ s/SIGNALS_/SIGNALS_COMPU_/;
    $self->{INCANAME} = $self->{NAME} . "_CS";
  }
  else
  {
    $self->{INCANAME} = "SIGNALS_COMPU_" . $self->{NAME} . "_CS";
  }
  return bless $self, $class;
}

####################################################################################################
# Initialization of linear conversion formula
#
# $_[0] Index
# $_[1] Normalisation value
# $_[2] Offset
# $_[3] Factor
####################################################################################################
sub New_Lin
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                  TYPE      =>  'LINEAR',
                  INDEX     =>  undef,
                  NORM      =>  undef,
                  OFFSET    =>  undef,
                  FACTOR    =>  undef,
                  REALFACTOR=>  undef,
                  @_,
               };
    return bless $self, $class;
}

####################################################################################################
# Initialization of binary conversion formula
#
# $_[0] Index
# $_[1] Start position
# $_[2] Length of bitfield
####################################################################################################
sub New_Bin
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                  TYPE      =>  'BINARY',
                  INDEX     =>  undef,
                  STARTPOS  =>  undef,
                  LENGTH    =>  undef,
                  @_,
               };
    return bless $self, $class;
}

####################################################################################################
# AddLowPrio
# Adds the filename of a lower priorized configuration
# $_[0] Conversion object
# $_[1] Filename
# Returns nothing
####################################################################################################
sub AddLowPrio
{
  my  ($self, $file)  = @_;
  push @{$self->{LOWPRIOLIST}}, $file;
}

####################################################################################################
# GetLowPrioList
# Returns an array with filenames of lower priorized configurations
# $_[0] Conversion object
# Returns an array with filenames of lower priorized configurations
####################################################################################################
sub GetLowPrioList
{
  my  ($self) = @_;
  if(defined($self->{LOWPRIOLIST}))
  {
    return $self->{LOWPRIOLIST};
  }
  else
  {
    return [];
  }
}


####################################################################################################
# SetExt
# Sets the extern flag
# $_[0] Conversion object
# $_[1] Ext flag
# Returns nothing
####################################################################################################
sub SetExt
{
  my  ($self, $ext) = @_;
  if(defined($ext))
  {
    $self->{EXTERN} = $ext;
  }
  else
  {
    $self->{EXTERN} = 0;
  }
}

####################################################################################################
# GetExt
# Returns the extern flag
# $_[0] Conversion object
# Returns the extern flag
####################################################################################################
sub GetExt
{
  my  ($self) = @_;
  if(defined($self->{EXTERN}))
  {
    return $self->{EXTERN};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetPrio
# Sets the priority
# $_[0] Conversion object
# $_[1] Ext flag
# Returns nothing
####################################################################################################
sub SetPrio
{
  my  ($self, $prio) = @_;
  if(defined($prio))
  {
    $self->{PRIO} = $prio;
  }
  else
  {
    $self->{PRIO} = -1;
  }
}

####################################################################################################
# GetPrio
# Returns the priority
# $_[0] Conversion object
# Returns the extern flag
####################################################################################################
sub GetPrio
{
  my  ($self) = @_;
  if(defined($self->{PRIO}))
  {
    return $self->{PRIO};
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# SetDesc
# Sets the description of a conversion formula
# $_[0] Conversion object
# $_[1] Description
# Returns nothing
####################################################################################################
sub SetDesc
{
  my  ($self, $desc)  = @_;
  $self->{DESC} = Clean($desc);
}

####################################################################################################
# GetDesc
# Returns the description of a conversion formula
# $_[0] Conversion formula
# Returns the description of a conversion formula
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
# SetFile
# Sets the filename of a conversion formula
# $_[0] Conversion object
# $_[1] Filename
# Returns nothing
####################################################################################################
sub SetFile
{
  my  ($self, $file)  = @_;
  $self->{FILE} = $file;
}

####################################################################################################
# GetFile
# Returns the filename of a conversion formula
# $_[0] Conversion object
# Returns the filename of a conversion formula
####################################################################################################
sub GetFile
{
  my  ($self) = @_;
  if(defined($self->{FILE}))
  {
    return $self->{FILE};
  }
  else
  {
    return "";
  }
}


####################################################################################################
# GetName
# Returns the name of a conversion
# $_[0] Conversion object
# Returns the name of a conversion
####################################################################################################
sub GetName
{
  my  ($self) = @_;
  if(defined($self->{NAME}))
  {
    return $self->{NAME};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetName
# Sets the name of a conversion
# $_[0] Conversion object
# $_[1] Name
# Return nothing
####################################################################################################
sub SetName
{
  my  ($self, $name)  = @_;
  if(defined($name))
  {
    $self->{NAME} = $name;
  }
  else
  {
    $self->{NAME} = "";
  }
}

####################################################################################################
# GetINCAName
# Returns the name of a conversion
# $_[0] Conversion object
# Returns the name of a conversion
####################################################################################################
sub GetINCAName
{
  my  ($self) = @_;
  if(defined($self->{INCANAME}))
  {
    return $self->{INCANAME};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetINCAName
# Sets the name of a conversion
# $_[0] Conversion object
# $_[1] Name
# Return nothing
####################################################################################################
sub SetINCAName
{
  my  ($self, $name)  = @_;
  if(defined($name))
  {
    $self->{INCANAME} = $name;
  }
  else
  {
    $self->{INCANAME} = "";
  }
}


####################################################################################################
# GetType
# Returns the type of a conversion
# $_[0] Conversion object
# Returns the Type of a conversion
####################################################################################################
sub GetType
{
  my  ($self) = @_;
  if(defined($self->{TYPE}))
  {
    return $self->{TYPE};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetType
# Sets the Type of a conversion
# $_[0] Conversion object
# $_[1] Type
# Return nothing
####################################################################################################
sub SetType
{
  my  ($self, $Type)  = @_;
  if(defined($Type))
  {
    $self->{TYPE} = $Type;
  }
  else
  {
    $self->{TYPE} = "";
  }
}

####################################################################################################
# GetApplicable
# Returns whether the conversion formula is applicable or not
# $_[0] Conversion object
# Returns whether the conversion formula is applicable or not
####################################################################################################
sub GetApplicable
{
  my  ($self) = @_;
  if(defined($self->{APPL}))
  {
    return $self->{APPL};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetApplicable
# Sets the switch for applicable YES/NO
# $_[0] Conversion object
# $_[1] Switch value
# Returns nothing
####################################################################################################
sub SetApplicable
{
  my  ($self, $appl)  = @_;
  $self->{APPL} = $appl;
}




####################################################################################################
# SearchConversionLin
#       Checks wether the given linear conversion exists already in the conversion formula hash
# $_[0] Pointer to array with all conversion hashes
# $_[1] Pointer to conversion hash which will be searched for
#
#   Returns either the index of the conversion formula of -1 is the formula doesn't exist
#   already
####################################################################################################
sub SearchConversionLin
{
  my  $PtAllHashes    =   $_[0];
  my  $PtSearchHash   =   $_[1];
  my  $loop;

  my  $retVal         =   0;
  my  $found          =   0;

  foreach $loop (@{$PtAllHashes->{CONVERSIONS}->{CONVLIN}})
  {
    if(($PtSearchHash->{NORM} == $loop->{NORM}) and
       ($PtSearchHash->{FACTOR} == $loop->{FACTOR}) and
       ($PtSearchHash->{OFFSET} == $loop->{OFFSET}))
    {
      $found = 1;
      last;
    }
    $retVal++;
  }
  if($found == 0){ $retVal = -1; }
  return $retVal;
}

####################################################################################################
# SearchConversionBin
#       Checks wether the given binary conversion exists already in the conversion formula hash
# $_[0] Pointer to array with all conversion hashes
# $_[1] Pointer to conversion hash which will be searched for
#
#   Returns either the index of the conversion formula of -1 is the formula doesn't exist
#   already
####################################################################################################
sub SearchConversionBin
{
  my  $PtAllHashes    =   $_[0];
  my  $PtSearchHash   =   $_[1];
  my  $loop;

  my  $retVal         =   0;
  my  $found          =   0;

  foreach $loop (@{$PtAllHashes->{CONVERSIONS}->{CONVBIN}})
  {
    if( ($PtSearchHash->{STARTPOS} == $loop->{STARTPOS}) and
      ($PtSearchHash->{LENGTH} == $loop->{LENGTH}))
    {
      $found = 1;
      last;
    }
    $retVal++;
  }
  if($found == 0){ $retVal = -1; }
  return $retVal;
}

####################################################################################################
# AddConversionLin
#       Adds a conversion formula to the conf hash
# $_[0] Pointer to conf hash with all conversion formulae
# $_[1] Pointer to conversion formula hash
# Return value:
#   Returns the index of the added conversion formula
####################################################################################################
sub AddConversionLin
{
  my  $PtHash     =   $_[0];          #Pointer to conf hash
  my  $PtconvHash =   $_[1];          #Pointer to conversion formula hash

  #Add conversion formula
#   push(@{$PtHash->{CONVERSIONS}->{CONVLIN}}, {
#                       'NORM'   => $PtconvHash->{NORM},
#                       'OFFSET' => $PtconvHash->{OFFSET},
#                       'REALFACTOR' => $PtconvHash->{REALFACTOR},
#                       'FACTOR' => $PtconvHash->{FACTOR},
#                       'INDEX'  => $#{@{$PtHash->{CONVERSIONS}->{CONVLIN}}} + 1});

  #Assign latest index to conversion formula
  $PtconvHash->{INDEX} = $#{$PtHash->{CONVERSIONS}->{CONVLIN}} + 1;

  #Add conversion formula
  push @{$PtHash->{CONVERSIONS}->{CONVLIN}}, $PtconvHash;

  $PtHash->{CONVERSIONS}->{CONVIDXLIN_MAX} = $#{$PtHash->{CONVERSIONS}->{CONVLIN}};
  #return index
  return $#{$PtHash->{CONVERSIONS}->{CONVLIN}};
}

####################################################################################################
# AddConversionBin
#       Adds a conversion formula to the conf hash
# $_[0] Pointer to conf hash with all conversion formulae
# $_[1] Pointer to conversion formula hash
# Return value:
#   Returns the index of the added conversion formula
####################################################################################################
sub AddConversionBin
{
  my  $PtHash     =   $_[0];          #Pointer to conf hash
  my  $PtconvHash =   $_[1];          #Pointer to conversion formula hash

  #Add conversion formula
#   push(@{$PtHash->{CONVERSIONS}->{CONVBIN}}, {
#                       'STARTPOS' => $PtconvHash->{STARTPOS},
#                       'LENGTH'   => $PtconvHash->{LENGTH},
#                       'INDEX'    => $#{@{$PtHash->{CONVERSIONS}->{CONVBIN}}} + 1});

  #Assign latest index to conversion formula
  $PtconvHash->{INDEX} = $#{$PtHash->{CONVERSIONS}->{CONVBIN}} + 1;

  #Add conversion formula
  push @{$PtHash->{CONVERSIONS}->{CONVBIN}}, $PtconvHash;

  $PtHash->{CONVERSIONS}->{CONVIDXBIN_MAX} = $#{$PtHash->{CONVERSIONS}->{CONVBIN}};
  #return index
  return $#{$PtHash->{CONVERSIONS}->{CONVBIN}};
}


####################################################################################################
# CalcConversion
#       Calculates the parameters for a conversion formula
# $_[0] Minimal physical value
# $_[1] Maximal physical value
# $_[2] Minimal external value
# $_[3] Maximal external value
# $_[4] Parameter B of conversion formula phys <-> internal
# $_[5] Parameter C of conversion formula phys <-> internal
# $_[6] Parameter E of conversion formula phys <-> internal
# $_[7] Parameter F of conversion formula phys <-> internal
# $_[8] Pointer to parameter hash
#
# Return value: TRUE, if the calculation of the conversion parameters went fine, else FALSE
# Conversion parameters will be stored in the parameter hash
####################################################################################################
sub CalcConversion
{
  my  $physMin    =   $_[0];      #Minimal physical value
  my  $physMax    =   $_[1];      #Maximal physical value
  my  $extMin     =   $_[2];      #Minimal external value
  my  $extMax     =   $_[3];      #Maximal external value
  my  $parB       =   $_[4];      #Parameter B of conversion formula phys <-> internal
  my  $parC       =   $_[5];      #Parameter C of conversion formula phys <-> internal
  my  $parE       =   $_[6];      #Parameter E of conversion formula phys <-> internal
  my  $parF       =   $_[7];      #Parameter F of conversion formula phys <-> internal
  my  $PtRetHash  =   $_[8];      #Pointer to parameter hash
  my  $ptCtrl     =   $_[9];      #Pointer to ctrl hash
  my  $dt         =   $_[10];     #datatype of the message
  my  $ext        =   $_[11];     #External representation of the Signal
  my  $intMin;                    #Minimal internal value
  my  $intMax;                    #Maximal internal value

  my  $factor;                    #Factor parameter of conversion formula
  my  $offset;                    #Offset parameter of conversion formula
  my  $norm;                      #Quantisation parameter of conversion formula

  my  $denum;                     #Denumerator of conversion
  my  $retVal     =   "";         #retVal contains either nothing(when everything went right) or an
                                  #error string
  my  $temp;

  ################################################################################################
  #Calculation of conversion parameter for internal <-> external
  ################################################################################################
  #Calculate internal values
  $denum = ($parE * $physMin + $parF);
  #Safetycheck, if the denumerator is zero, the calculation went wrong
  if($denum == 0)
  {
    $retVal = "Denominator was zero when calculating the minimum internal value!!\n";
    $intMin = 0;
  }
  else
  {
    $intMin = ($parB * $physMin + $parC) / $denum;
  }

  $denum = ($parE * $physMax + $parF);
  #Safetycheck, if the denumerator is zero, the calculation went wrong
  if($denum == 0)
  {
    $retVal = "Denominator was zero when calculating the maximum internal value!!\n";
    $intMax = 0;
  }
  else
  {
    $intMax = ($parB * $physMax + $parC) / $denum;
  }

  #Calculate conversion parameter from internal and external maxima
  if($intMax - $intMin == 0)
  {
    $retVal = "The internal limits are the same, therefore the difference is zero!!\n";
  }
  else
  {
    ##################################################################################################
    # Before Calculating the Offset, first identify the type of the signal. If it is a floating point
    # signal, do not round it to integer
    ##################################################################################################
    $factor = ($extMax - $extMin) / ($intMax - $intMin);
	if(($dt eq 'real32') || ($ext eq 'FLOAT'))
	{
	   $offset = $extMin - ($intMin * $factor);
	}
	else
	{
       $offset = signals_common::Round($extMin - ($intMin * $factor));
	   # Limit the offset to it's datatype limits
	   $offset = Limit(-32768, $offset, 32767);
	}
  }


  

  ##################################################################################################
  #Calculation of the quantisation value
  #Factor is shifted one digit each loop until there are no digits left.
  #Norm factor is incremented each loop
  ##################################################################################################
  #Start with the smallest factor that norm allows
  $temp = $factor * (2 ** signals_constants->SIGNALS_NORMSTARTVAL);
  $norm = signals_constants->SIGNALS_NORMSTARTVAL;

  ##################################################################################################
  # Compatibility test:
  #   Do the same calculation the same way it was done before B_SIGNALS_STD.1.9.0 to report in
  #   case a conversion has changed
  #   First off all, store the values before calculation
  ##################################################################################################
  my  $tempComp   = $temp;
  my  $normComp   = $norm;
  my  $factorComp = $factor;



  #repeat multiplying the factor by two until the maximum normalization is reached or the factor is
  #exact enough
  while(    ($temp  ne signals_common::Round($temp))             #Stop if factor has no digits after decimal point left
        and ($norm   < signals_constants->SIGNALS_NORMSTOPVAL)   #Stop if the max norm value is reached
        and ($factor < signals_constants->SIGNALS_MAXFACTOR))    #Stop if the max factor is reached
  {
    $temp = $temp * 2;
    $norm ++;
  }
  #Round temp in case the while loop wasn't ended for ($temp != int($temp))
  $temp = signals_common::Round($temp);

  ##################################################################################################
  # Compatibility test:
  #   Do the same calculation the same way it was done before B_SIGNALS_STD.1.9.0 to report in
  #   case a conversion has changed
  ##################################################################################################
  #repeat multiplying the factor by two until the maximum normalization is reached or the factor is
  #exact enough
  while(    ($tempComp  ne int($tempComp))             #Stop if factor has no digits after decimal point left
        and ($normComp   < signals_constants->SIGNALS_NORMSTOPVAL)   #Stop if the max norm value is reached
        and ($factorComp < signals_constants->SIGNALS_MAXFACTOR))    #Stop if the max factor is reached
  {
    $tempComp = $tempComp * 2;
    $normComp ++;
  }
  #Round temp in case the while loop wasn't ended for ($temp != int($temp))
  $tempComp = int($tempComp);

  ################################################################################################
  #Assign calculated values to return hash
  ################################################################################################
  if($ptCtrl->GetForceConvCalcMethodStd() == 0)
  {
    $PtRetHash->{FACTOR}      = $temp;        #Store the calculated factor
    $PtRetHash->{NORM}        = $norm;        #Store the nomralization value
  }
  else
  {
    $PtRetHash->{FACTOR}      = $tempComp;    #Store the calculated factor
    $PtRetHash->{NORM}        = $normComp;    #Store the nomralization value
  }
  $PtRetHash->{REALFACTOR}  = $factor;      #Store the "real" factor
  $PtRetHash->{OFFSET}      = $offset;      #Store the offset
  if($ptCtrl->GetForceConvCalcMethodStd() == 0)
  {
    $PtRetHash->{COMPATIBILITY} = {
                                    OLDFACTOR =>  $tempComp,
                                    OLDNORM   =>  $normComp,
                                    DIFFERENT =>  ($temp != $tempComp),
                                  };
  }
  return $retVal;
}
####################################################################################################
# SetIndex
#   Sets the factor value
# $_[0] Conversion object
# $_[1] Index value
#   Return 0 if everything went fine, else -1
####################################################################################################
sub SetIndex
{
  my  ($self, $fac) = @_;

  $self->{INDEX} = $fac;
  return 0;
}


####################################################################################################
# GetIndex
#   Returns the index of a linear conversion formula
#
# $_[0] Conversion object
#   Returns the index of a linear conversion formula
####################################################################################################
sub GetIndex
{
  my  ($self) = @_;
  if(defined($self->{INDEX}))
  {
    return $self->{INDEX};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetFactor
#   Sets the factor value
# $_[0] Conversion object
# $_[1] Factor value
#   Return 0 if everything went fine, else -1
####################################################################################################
sub SetFactor
{
  my  ($self, $fac) = @_;
  if(exists($self->{FACTOR}))
  {
    $self->{FACTOR} = $fac;
    return 0;
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# SetRealFactor
#   Sets the real factor value
# $_[0] Conversion object
# $_[1] Factor value
#   Return 0 if everything went fine, else -1
####################################################################################################
sub SetRealFactor
{
  my  ($self, $fac) = @_;
  if(exists($self->{REALFACTOR}))
  {
    $self->{REALFACTOR} = $fac;
    return 0;
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# GetFactor
#   Returns the factor of a linear conversion
#
# $_[0] Conversion object
#   Returns the factor of a linear conversion
####################################################################################################
sub GetFactor
{
  my  ($self) = @_;
  if(defined($self->{FACTOR}))
  {
    return $self->{FACTOR};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetRealFactor
#   Returns the factor of a linear conversion
#
# $_[0] Conversion object
#   Returns the factor of a linear conversion
####################################################################################################
sub GetRealFactor
{
  my  ($self) = @_;
  if(defined($self->{REALFACTOR}))
  {
    return $self->{REALFACTOR};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetOffset
#   Sets the factor value
# $_[0] Conversion object
# $_[1] Offset value
#   Return 0 if everything went fine, else -1
####################################################################################################
sub SetOffset
{
  my  ($self, $fac) = @_;
  if(exists($self->{OFFSET}))
  {
    $self->{OFFSET} = $fac;
    return 0;
  }
  else
  {
    return -1;
  }
}
####################################################################################################
# GetOffset
#   Returns the offset of a linear conversion formula
#
# $_[0] Conversion object
#   Returns the offset of a linear conversion formula
####################################################################################################
sub GetOffset
{
  my  ($self) = @_;
  if(defined($self->{OFFSET}))
  {
    return $self->{OFFSET};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetNorm
#   Sets the factor value
# $_[0] Conversion object
# $_[1] Norm value
#   Return 0 if everything went fine, else -1
####################################################################################################
sub SetNorm
{
  my  ($self, $fac) = @_;
  if(exists($self->{NORM}))
  {
    $self->{NORM} = $fac;
    return 0;
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# GetNorm
#   Returns the normalization value of a linear conversion
#
# $_[0] Conversion object
#   Returns the normalization value of a linear conversion
####################################################################################################
sub GetNorm
{
  my  ($self) = @_;
  if(defined($self->{NORM}))
  {
    return $self->{NORM};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetStartPos
#   Sets the factor value
# $_[0] Conversion object
# $_[1] StartPos value
#   Return 0 if everything went fine, else -1
####################################################################################################
sub SetStartPos
{
  my  ($self, $fac) = @_;
  if(exists($self->{STARTPOS}))
  {
    $self->{STARTPOS} = $fac;
    return 0;
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# GetStartPos
#   Returns the start position of a binary conversion formula
#
# $_[0] Conversion object
#   Returns the start position of a binary conversion formula
####################################################################################################
sub GetStartPos
{
  my  ($self) = @_;
  if(defined($self->{STARTPOS}))
  {
    return $self->{STARTPOS};
  }
  else
  {
    return -1;
  }

}

####################################################################################################
# SetLength
#   Sets the factor value
# $_[0] Conversion object
# $_[1] Length value
#   Return 0 if everything went fine, else -1
####################################################################################################
sub SetLength
{
  my  ($self, $fac) = @_;
  if(exists($self->{LENGTH}))
  {
    $self->{LENGTH} = $fac;
    return 0;
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# GetLength
#   Returns the length in bits of a binary conversion formula
#
# $_[0] Conversion object
#   Returns the length in bits of a binary conversion formula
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
    return -1;
  }
}

####################################################################################################
# GetFacNorm
# Calculates the integer value and the normalization value of a given realfactor
# $_[0] Conversion object
# $_[1] Real factor
# Returns fac and norm as array, fac is the first value in the array
####################################################################################################
sub GetFacNorm
{
  my  ($self, $factor) = @_;
  my  $temp;
  my  $norm;
  my  @RetVal;

  #Calculation of the quantisation value
  #Factor is shifted one digit each loop until there are no digits left.
  #Norm factor is incremented each loop
  $temp = $factor * (2 ** signals_constants->SIGNALS_NORMSTARTVAL); #Start with the smallest factor that norm allows
  $norm = signals_constants->SIGNALS_NORMSTARTVAL;

  #repeat multiplying the factor by two until the maximum normalization is reached or the factor is
  #exact enough
  while(    ($temp  ne int($temp))            #Stop if factor has no digits after decimal point left
        and ($norm   < signals_constants->SIGNALS_NORMSTOPVAL)   #Stop if the maximum norm value is reached
        and ($factor < signals_constants->SIGNALS_MAXFACTOR))    #Stop if the maximum factor is reached
  {
    $temp = $temp * 2;
    $norm ++;
  }
  #Round temp in case the while loop wasn't ended for ($temp != int($temp))
  $temp = int($temp);
  push @RetVal, $temp;
  push @RetVal, $norm;

  return @RetVal;
}

####################################################################################################
# Limit
# Limits a value to given ranges
# $_[0] Min
# $_[1] Value
# $_[2] Max
# Returns the limited value
####################################################################################################
sub Limit
{
  my  ($min, $val, $max)  = @_;
  if($val > $max)
  {
    return $max;
  }
  elsif($val < $min)
  {
    return $min;
  }
  else
  {
    return $val;
  }
}

####################################################################################################
# IsEqual
#   Returns whether two compu methods are identical - content wise.
# $_[0] Pointer to compu method 1
# $_[1] Pointer to compu method 2
# $_[2] Pointer to string containing error message in case of differences
# Returns:
#   0:  Compu methods are different. Difference report will be found in passed parameter 2
#   1:  Compu methods are equal
####################################################################################################
sub IsEqual
{
  my  ($cm1, $cm2, $ptErrorMess)  = @_;
  my  $strTmp = "";
  my  $abort  = 0;

  #This text is used to create error messages in case of different compumethods for reporting.
  #Each element that is checked and compared will have a user-readable text message
  my  $mapReasonText =
  {
    VAL_B   =>  "Coefficient B",
    VAL_C   =>  "Coefficient C",
    VAL_E   =>  "Coefficient E",
    VAL_F   =>  "Coefficient F",
    FACTOR  =>  "Slope factor",
    OFFSET  =>  "Offset",
    NORM    =>  "Normalization value",
    STARTPOS=>  "Startposition of bitfield",
    LENGTH  =>  "Length of bitfield",
  };

  ##################################################################################################
  # The first check is to make sure that the conversion type is the same. If this is not true,
  # any further comparison is useless.
  ##################################################################################################
  if($cm1->GetType() ne $cm2->GetType())
  {
    #Different type, surely the are not equal...
    $$ptErrorMess = "  Different types of compumethod:\n".
                    "    CM in file 1 is of type " . $cm1->GetType(). "\n".
                    "    CM in file 2 is of type " . $cm2->GetType(). "\n";
    return  0;
  }
  else
  {
    ################################################################################################
    # Check if calibration is the same for both
    ################################################################################################
    if($cm1->GetApplicable() != $cm2->GetApplicable())
    {
      #Build the text string for each cm depending on the setting (i.e. "non cal." or "cal.")
      my  $cm1Appl = "calibrateable";
      my  $cm2Appl = "calibrateable";
      $cm1Appl = "non " . $cm1Appl if($cm1->GetApplicable());
      $cm2Appl = "non " . $cm2Appl if($cm2->GetApplicable());
      $$ptErrorMess = "  CM in file 1 is of type: \"" . $cm1Appl . "\"\n".
                      "  CM in file 2 is of type: \"" . $cm2Appl . "\"\n";
      return  0;
    }
    else
    {
      #At least the type is the same, we need to compare the content now
      if($cm1->GetType() eq "LINEAR_PHYS2INT")
      {
        ############################################################################################
        # Compare 2 physical compumethods
        ############################################################################################
        foreach my $key (qw(VAL_B VAL_C VAL_E VAL_F))
        {
          if($cm1->{$key} != $cm2->{$key})
          {
            $strTmp .=  "  Different value \"" . $mapReasonText->{$key}  . "\"\n".
                        "    Value in file 1: " . $cm1->{$key} . "\n".
                        "    Value in file 2: " . $cm2->{$key} . "\n";
            $abort = 1;
          }
        }
        #Check if we shall abort
        if($abort == 1)
        {
          #Differences found, return error string
          $$ptErrorMess = $strTmp;
          return 0;
        }
        else
        {
          #All values have been equal so far, must be the same conversions
          $$ptErrorMess = "";
          return 1;
        }
      }
      elsif($cm1->GetType() eq "LINEAR")
      {
        ############################################################################################
        # Compare 2 linear int2ext compumethods
        ############################################################################################
        foreach my $key (qw(FACTOR OFFSET NORM))
        {
          if($cm1->{$key} != $cm2->{$key})
          {
            $strTmp .=  "  Different value \"" . $mapReasonText->{$key}  . "\"\n".
                        "    Value in file 1: " . $cm1->{$key} . "\n".
                        "    Value in file 2: " . $cm2->{$key} . "\n";
            $abort = 1;
          }
        }
        #Check if we shall abort
        if($abort == 1)
        {
          #Differences found, return error string
          $$ptErrorMess = $strTmp;
          return 0;
        }
        else
        {
          #All values have been equal so far, must be the same conversions
          $$ptErrorMess = "";
          return 1;
        }
      }
      elsif($cm1->GetType() eq "BINARY")
      {
        ############################################################################################
        # Compare 2 binary conversions
        ############################################################################################
        foreach my $key (qw(STARTPOS LENGTH))
        {
          if($cm1->{$key} != $cm2->{$key})
          {
            $strTmp .=  "  Different value \"" . $mapReasonText->{$key}  . "\"\n".
                        "    Value in file 1: " . $cm1->{$key} . "\n".
                        "    Value in file 2: " . $cm2->{$key} . "\n";
            $abort = 1;
          }
        }
        #Check if we shall abort
        if($abort == 1)
        {
          #Differences found, return error string
          $$ptErrorMess = $strTmp;
          return 0;
        }
        else
        {
          #All values have been equal so far, must be the same conversions
          $$ptErrorMess = "";
          return 1;
        }
      }
      else
      {
        ############################################################################################
        #Unknown type, something failed...
        ############################################################################################
        $$ptErrorMess = "Unknown type of compumethod, " . $cm1->GetType() . " is not supported.";
        return  0;
      }

    }
  }

  #This point shouldn't be reached at all, but we return an error message anyway.
  $$ptErrorMess = "Undefined compumethods, not able to resolve this problem.";
  return 0;
}

##################################################################################################
# GetWarningFromConv
# Read a Warning from the CompuMethod
# $_[0]  Conversion method name
# Other function: SetWarningToConv
#   
##################################################################################################
sub GetWarningFromConv
{
    my  ($self)  = @_;

    if((defined($self->{WARNING})) and ($self->{WARNING} ne ""))
    {
       return ($self->{WARNING});
    }
    else
    {
        return "No Warnings";
    }
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}
