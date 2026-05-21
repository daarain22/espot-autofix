package signals_std_ctrl_sub_allsignal;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;

####################################################################################################
# Handling of all types of signals
####################################################################################################
####################################################################################################
# CS_GetNumSignalsByClassType
# Returns the number of Signals for a given class type
# $_[0] Pointer to CTRL hash
# $_[1] Class type
# Returns the number of Signals for a given class type
####################################################################################################
sub CS_GetNumSignalsByClassType
{
  my  ($self, $classType) = @_;
  return scalar($self->CS_GetListSignamesByClassType($classType));
}

####################################################################################################
# CS_AddSignal
# Adds a Signal to the Signal list
# $_[0] Pointer to CTRL hash
# Returns whether adding the Signal was successfull
#   1:  Adding the Signal was successful
#   0:  Signal exists already
####################################################################################################
sub CS_AddSignal
{
  my  ($self, $signal)  = @_;
  my  $sigName = $signal->GetName();
  my  $classType = $signal->GetClassType();

  if($self->CS_ExistsSignalName($sigName))
  {
    #Signal exists already...
    return 0;
  }
  else
  {
    $self->{ALLSIGNALS}{USED}{$sigName} = $signal;
    $self->{ALLSIGNALS}{BYCLASSTYPE}{$classType}{$sigName} = $self->{ALLSIGNALS}{USED}{$sigName};
    if($classType == signals_constants->SIGNALS_TYPE_NORMAL)
    {
      #Assign the postfix for the used message
      $self->CTRL_MessAssignPostfix($signal->GetLabel(), $signal->GetName());

      #Add label name
      $self->AddLabel($signal);
    }

    if($classType == signals_constants->SIGNALS_TYPE_MCSP)
    {
      #Now, we need to add all label that are part of the BC Signal to the central label list
      #Loop all bitfields, fetch Signalname, Messagename and it's datatype and register them in the
      #Ctrl hash using AddLabel
      foreach my $bitPos ($signal->GetListBitfields())
      {
        my $bitField = $signal->GetBitField($bitPos);
        #Here, we manipulate the function call a bit. AddLabel actually expects a pointer to a
        #signals_std_element object. But as it doesn't uses the interface but accesses the elements
        #directly, we create a hash that looks like a std. Signal
        $self->AddLabel({
                          LABEL     =>  $bitField->GetSourceMessage(),
                          DATATYPE  =>  $bitField->GetSourceDataType(),
                          SIGNAME   =>  $bitField->GetSourceSignalName(),
                          GENTYPE   =>  "PAVAST",
                        });
      }
    }

    return 1;
  }
}

####################################################################################################
# CS_GetSignalBySigName
# Returns a Signal by it's Signal name
# $_[0] Pointer to CTRL hash
# $_[1] Signal name
# Returns a Signal by it's Signal name or an empty hash if the Signal name does not exist
####################################################################################################
sub CS_GetSignalBySigName
{
  my  ($self, $sigName) = @_;
  if($self->CS_ExistsSignalName($sigName))
  {
    return $self->{ALLSIGNALS}{USED}{$sigName};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# CS_GetListSignames
# Returns a list of all Signal names
# $_[0] Pointer to CTRL hash
# Returns an array containing a list of all Signal names
####################################################################################################
sub CS_GetListSignames
{
  my  ($self) = @_;
  return sort(keys(%{$self->{ALLSIGNALS}{USED}}));
}

####################################################################################################
# CS_GetListSignamesByClassType
# Returns a list of all Signal names by given class type
# $_[0] Pointer to CTRL hash
# $_[1] Class type
# Returns an array containing a list of all Signal names
####################################################################################################
sub CS_GetListSignamesByClassType
{
  my  ($self, $classType) = @_;
  if(defined($self->{ALLSIGNALS}{BYCLASSTYPE}{$classType}))
  {
    return sort(keys(%{$self->{ALLSIGNALS}{BYCLASSTYPE}{$classType}}));
  }
  else
  {
    return ();
  }
}

####################################################################################################
# CS_ExistsSignalName
# Returns whether a given Signal name exists
# $_[0] Pointer to CTRL hash
# $_[1] Signal name
# Returns whether a given Signal name exists
#   1:  Signal name exists
#   0:  Signal name does not exit
####################################################################################################
sub CS_ExistsSignalName
{
  my  ($self, $sigName) = @_;

  if(defined($self->{ALLSIGNALS}{USED}{$sigName}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# CS_DelSignal
# Deletes a Signal from the Signal list - identified by it's Signalname
#
# Returns whether deleting the Signal was successfull
#   1:  Deleting was successfull
#   0:  Signal name does not exist - no Signal to delete
####################################################################################################
sub CS_DelSignal
{
  my  ($self, $sigName) = @_;

  if($self->CS_ExistsSignalName($sigName))
  {
    my  $classType = $self->CS_GetSignalBySigName($sigName)->GetClassType();
    #Remove the entries in the class type and signal name list
    delete($self->{ALLSIGNALS}{BYCLASSTYPE}{$classType}{$sigName});
    delete($self->{ALLSIGNALS}{USED}{$sigName});
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# CS_AddSignalUnused
# Stores a Signal in the unused section
# $_[0] Pointer to CTRL object
# $_[1] Name of signal
# $_[2] Class type of signal
# $_[3] Used label
# $_[4] File reference
# $_[5] Reason for not using this signal
# Returns nothing
####################################################################################################
sub CS_AddSignalUnused
{
  my  ($self, $name, $classType, $label, $module, $file, $reason)  = @_;
  push @{$self->{ALLSIGNALS}->{UNUSED}},
  {
    SIGNAME =>  $name,
    SIGTYPE =>  $classType,
    LABEL   =>  $label,
    REASON  =>  $reason,
    COMPNAME  =>  $module,
    FILE    =>  $file,
    FILEREF =>  $file,
  };
}

####################################################################################################
# CS_GetSignalsUnused
#   Returns the complete Hash with all signals that were not configured properly
# $_[0] CTRL object
#  Returns the complete Hash with all signals that were not configured properly
#  (or an empty hash if not available)
####################################################################################################
sub CS_GetSignalsUnused
{
  my  ($self) = @_;

  if(defined($self->{ALLSIGNALS}->{UNUSED}))
  {
    return $self->{ALLSIGNALS}->{UNUSED};
  }
  else
  {
    return [];
  }
}

####################################################################################################
# CS_GetSignalsUnusedByClassType
#   Returns a complete list with all signals that were not configured properly by a given classtype
# $_[0] CTRL object
#  Returns the complete Hash with all signals that were not configured properly
#   Returns a complete list with all signals that were not configured properly by a given classtype
####################################################################################################
sub CS_GetSignalsUnusedByClassType
{
  my  ($self, $classType) = @_;
  my  $retAr  = [];
  if(defined($self->{ALLSIGNALS}->{UNUSED}))
  {
    #Build the return array from the complete list, but omit all other class types
    foreach my $sig (@{$self->CS_GetSignalsUnused()})
    {
      if($sig->{SIGTYPE} eq $classType)
      {
        push @{$retAr}, $sig;
      }
    }
    return $retAr;
  }
  else
  {
    return [];
  }
}

####################################################################################################
# CS_GetNumSignalsByType
# Returns the number of configured Signals by class type
# $_[0] Pointer to CTRL hash
# $_[1] Class type
# Returns the number of configured Signals by class type
####################################################################################################
sub CS_GetNumSignalsByType
{
  my  ($self, $classType) = @_;
  if(defined($self->{ALLSIGNALS}{BYCLASSTYPE}{$classType}))
  {
    return scalar(keys(%{$self->{ALLSIGNALS}{BYCLASSTYPE}{$classType}}));
  }
  else
  {
    return 0;
  }
}




####################################################################################################
# Handling of internal Signal numbers
####################################################################################################
####################################################################################################
# CS_AddSigNumInt
# Stores an intenal signal number together with the Signal name
# $_[0] Pointer to CTRL hash
# $_[1] Signal number
# $_[2] Signal name
# $_[3] Class type
# Returns whether the internal Signal number is already ocupied
#   0:  Signal number is already occupied
#   1:  Signal number was successfully stored
####################################################################################################
sub CS_AddSigNumInt
{
  my  ($self, $sigNum, $sigName, $classType)  = @_;
  if(defined($self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{USED}{$sigNum}))
  {
    return 0;
  }
  else
  {
    $self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{USED}{$sigNum} =
    {
      SIGNAME   =>  $sigName,
      CLASSTYPE =>  $classType,
    };
    #Also store the signal number by class type for quicker searching
    $self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{BYCLASSTYPE}{$classType}{$sigNum} = $sigName;
    return 0;
  }
}

####################################################################################################
# CS_GetListSigNamesBySigNumInt
#   Returns a list of all signal names sorted by signal numbers
#   That list is sorted by internal signal number
# $_[0] CTRL object
#   Returns a list of all signal names sorted by signal numbers (or an empty array if not available)
####################################################################################################
sub CS_GetListSigNamesBySigNumInt
{
  my  ($self) = @_;
  my  $retAr  = [];
  my  $sigNum;

  if(defined($self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{USED}))
  {
    foreach $sigNum (sort {$a <=> $b} keys %{$self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{USED}})
    {
      push @{$retAr}, $self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{USED}{$sigNum}{SIGNAME};
    }
    return $retAr;
  }
  else
  {
    return [];
  }
}

####################################################################################################
# CS_GetListSigNumIntByClassType
#   Returns a list of all Signal numbers by a given Class type
#   That list is sorted by internal signal number
# $_[0] CTRL object
# $_[1] Class type
#   Returns a list of all Signal numbers by a given Class type
####################################################################################################
sub CS_GetListSigNumIntByClassType
{
  my  ($self, $classType) = @_;

  if(defined($self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{BYCLASSTYPE}{$classType}))
  {
    return sort{$a <=> $b} keys(%{$self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{BYCLASSTYPE}{$classType}});
  }
  else
  {
    return ();
  }
}


####################################################################################################
# CS_GetListSigNamesBySigNumIntByClassType
#   Returns a list of all signal names sorted by signal numbers for a given class type
#   That list is sorted by internal signal number
# $_[0] CTRL object
#   Returns a list of all signal names sorted by signal numbers (or an empty array if not available)
####################################################################################################
sub CS_GetListSigNamesBySigNumIntByClassType
{
  my  ($self, $classType) = @_;
  my  $retAr  = [];
  my  $sigNum;

  if(defined($self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{BYCLASSTYPE}{$classType}))
  {
    foreach $sigNum (sort {$a <=> $b} keys %{$self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{BYCLASSTYPE}{$classType}})
    {
      push @{$retAr}, $self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{BYCLASSTYPE}{$classType}{$sigNum};
    }
    return $retAr;
  }
  else
  {
    return [];
  }
}

####################################################################################################
# CS_GetSigNameBySigNumInt
# Returns the corresponding Signal name to an internal Signal number
# $_[0] Pointer to CTRL hash
# $_[1] Internal Signal number
# Returns the corresponding Signal name to an internal Signal number
####################################################################################################
sub CS_GetSigNameBySigNumInt
{
  my  ($self, $sigNum) = @_;
  if(defined($self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{USED}{$sigNum}))
  {
    return $self->{CTRL}{ALLNUMBERS}{SIGNUMINT}{USED}{$sigNum}{SIGNAME};
  }
  else
  {
    return "";
  }
}
####################################################################################################
# CS_SetSigNumIntMaxByClassType
# Store the maximum internal Signal number based on the class type
# $_[0] Pointer to CTRL hash
# $_[1] Signal number
# $_[2] Class type
# Returns nothing
####################################################################################################
sub CS_SetSigNumIntMaxByClassType
{
  my  ($self, $sigNum, $classType)  = @_;
  $self->{CTRL}{ALLNUMBERS}{MAX}{BYCLASSTYPE}{$classType} = $sigNum;
}
####################################################################################################
# CS_GetSigNumIntMaxByClassType
# Returns the maximum internal Signal number based on the class type
# $_[0] Pointer to CTRL hash
# $_[1] Class type
# Returns nothing
####################################################################################################
sub CS_GetSigNumIntMaxByClassType
{
  my  ($self, $classType)  = @_;
  if(defined($self->{CTRL}{ALLNUMBERS}{MAX}{BYCLASSTYPE}{$classType}))
  {
    return $self->{CTRL}{ALLNUMBERS}{MAX}{BYCLASSTYPE}{$classType};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# CS_AddFillSignal
# Adds a fill signal
# $_[0] Pointer to CTRL hash
# $_[1] Pointer to Signal
# Returns
#   0:  Either the name or the lenght have been added in the past
#   1:  Fill signal added properly
####################################################################################################
sub CS_AddFillSignal
{
  my  ($self, $signal)  = @_;
  my  $name = $signal->GetName();
  my  $length = $signal->GetLength("DIA");

  if(defined($self->{FILLSIGNALS}{BYNAME}{$name}) or
    defined($self->{FILLSIGNALS}{BYLENGTH}{$length}))
  {
    return 0;
  }
  else
  {
    #Store the Signal in the fill signal section
    $self->{FILLSIGNALS}{BYNAME}{$name} = $signal;
    $self->{FILLSIGNALS}{BYLENGTH}{$length} = $signal;
    return 1;
  }
}

####################################################################################################
# CS_AddNonZeroFillSignal
# Adds a non zero fill signal
# $_[0] Pointer to CTRL hash
# $_[1] Pointer to Signal
# Returns
#   0:  Either the name or the lenght have been added in the past
#   1:  Fill signal added properly
####################################################################################################
sub CS_AddNonZeroFillSignal
{
  my  ($self, $signal)  = @_;
  my  $name = $signal->GetName();
  my  $length = $signal->GetLength("DIA");

  if(defined($self->{NONZEROFILLSIGNALS}{BYNAME}{$name}) or
    defined($self->{NONZEROFILLSIGNALS}{BYLENGTH}{$length}))
  {
    return 0;
  }
  else
  {
    #Store the Signal in the fill signal section
    $self->{NONZEROFILLSIGNALS}{BYNAME}{$name} = $signal;
    $self->{NONZEROFILLSIGNALS}{BYLENGTH}{$length} = $signal;
    return 1;
  }
}


####################################################################################################
# CS_GetFillSignalbyLength
# Returns a fill signal identified by the bit length
# $_[0] Pointer to CTRL hash
# $_[1] Required bitlength
# Returns a fill signal identified by the bit length
####################################################################################################
sub CS_GetFillSignalbyLength
{
  my  ($self, $length)  = @_;
  if(defined($self->{FILLSIGNALS}{BYLENGTH}{$length}))
  {
    return $self->{FILLSIGNALS}{BYLENGTH}{$length};
  }
  else
  {
    return undef;
  }
}

####################################################################################################
# CS_GetNonZeroFillSignalbyLength
# Returns a Non zero fill signal identified by the bit length
# $_[0] Pointer to CTRL hash
# $_[1] Required bitlength
# Returns a fill signal identified by the bit length
####################################################################################################
sub CS_GetNonZeroFillSignalbyLength
{
  my  ($self, $length)  = @_;
  if(defined($self->{NONZEROFILLSIGNALS}{BYLENGTH}{$length}))
  {
    return $self->{NONZEROFILLSIGNALS}{BYLENGTH}{$length};
  }
  else
  {
    return undef;
  }
}

####################################################################################################
# CS_GetListFillSignalNames
# Returns the list of all available fill signalnames
# $_[0] Pointer to CTRL hash
# Returns an array of all available fill signalnames
####################################################################################################
sub CS_GetListFillSignalNames
{
  my  ($self) = @_;
  if(defined($self->{FILLSIGNALS}{BYNAME}))
  {
    return keys(%{$self->{FILLSIGNALS}{BYNAME}});
  }
  else
  {
    return ();
  }
}

####################################################################################################
# CS_GetListNonZeroFillSignalNames
# Returns the list of all available fill signalnames
# $_[0] Pointer to CTRL hash
# Returns an array of all available fill signalnames
####################################################################################################
sub CS_GetListNonZeroFillSignalNames
{
  my  ($self) = @_;
  if(defined($self->{NONZEROFILLSIGNALS}{BYNAME}))
  {
    return keys(%{$self->{NONZEROFILLSIGNALS}{BYNAME}});
  }
  else
  {
    return ();
  }
}


####################################################################################################
# CS_IsFillSig
# Return whether a Signal is a fill signal
# $_[0] Pointer to CTRL hash
# $_[1] Signal name
# Returns
# 0:  No fill signal
# 1:  Is fill signal
####################################################################################################
sub CS_IsFillSig
{
  my  ($self, $sigName) = @_;
  if(defined($self->{FILLSIGNALS}{BYNAME}{$sigName}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}


####################################################################################################
# CS_IsFillSig_NZ
# Return whether a Signal is a Non-Zero fill signal
# $_[0] Pointer to CTRL hash
# $_[1] Signal name
# Returns
# 0:  Not a Non-Zero fill signal
# 1:  Is Non-Zero fill signal
####################################################################################################
sub CS_IsFillSig_NZ
{
  my  ($self, $sigName) = @_;
  if(defined($self->{NONZEROFILLSIGNALS}{BYNAME}{$sigName}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# CS_GetSignumExtCnt
# $_[0] Pointer to CTRL hash
# Returns the number of signals which have External Signal Number configured.
####################################################################################################
sub CS_GetSignumExtCnt
{
    my  ($self) = @_;
    my  $retvalue = "";
    my  $total_ext =0;

    my @array = (keys(%{$self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{USED}}));
    $total_ext= @array;
    return $total_ext;
}
####################################################################################################
# CS_GetSignumIntCnt
# $_[0] Pointer to CTRL hash
# Returns the total number of signals configured in the project.
####################################################################################################
sub CS_GetSignumIntCnt
{
    my  ($self) = @_;
    my  $retvalue = "";
    my  $total_Int =0;

    my @array = (keys(%{$self->{CTRL}->{ALLNUMBERS}->{SIGNUMINT}->{USED}}));
    $total_Int= @array;
    return $total_Int;
}
####################################################################################################
# CS_GetSigNamesBySigNumInt
# $_[0] CTRL object
# $_[1] Internal signal number
#   Returns hash information for the corresponding Internal Signal Number
#   (or an empty hash if not available)
####################################################################################################
sub CS_GetSigNamesBySigNumInt
{
  my  ($self, $sigNum)  = @_;

  if(defined($self->{CTRL}->{ALLNUMBERS}->{SIGNUMINT}->{USED}->{$sigNum}))
  {
    return $self->{CTRL}->{ALLNUMBERS}->{SIGNUMINT}->{USED}->{$sigNum};
  }
  else
  {
    return {};
  }
}
####################################################################################################
# GetTypeOfTheArrayInt2Ext
# $_[0] Pointer to CTRL hash
# Returns the type of the Array for Internal to External Mapping
####################################################################################################
sub GetTypeOfTheArrayInt2Ext
{
    my  ($self) = @_;
    my  $retvalue = "";
    my $numberSignumExt = $self->CS_GetSignumExtCnt();
    my $numberSignumInt = $self->CS_GetSignumIntCnt();
    if($self->GetSignalsFeature('SIGNALS_INT2EXT_2DARRAY_SUPPORTED') eq 'YES')
    {
        $retvalue = '2D';
    }
    elsif($self->GetSignalsFeature('SIGNALS_INT2EXT_2DARRAY_SUPPORTED') eq 'NO')
    {
        $retvalue = '1D';
    }
    else
    {
        if($numberSignumExt < ($numberSignumInt/2))
        {
            $retvalue = '2D';
        }
        else
        {
            $retvalue = '1D';
        }
    }
    return $retvalue;
}
####################################################################################################
# GetTypeOfTheArrayExt2Int
# $_[0] Pointer to CTRL hash
# Returns the type of the Array for Internal to External Mapping
####################################################################################################
sub GetTypeOfTheArrayExt2Int
{
    my  ($self) = @_;
    my  $retvalue = "";
    my $numberSignumExt = $self->CS_GetSignumExtCnt();
    my $numberSignumInt = $self->CS_GetSignumIntCnt();
    if($self->GetSignalsFeature('SIGNALS_EXT2INT_2DARRAY_SUPPORTED') eq 'YES')
    {
        $retvalue = '2D';
    }
    elsif($self->GetSignalsFeature('SIGNALS_EXT2INT_2DARRAY_SUPPORTED') eq 'NO')
    {
        $retvalue = '1D';
    }
    else
    {
        if($numberSignumExt < ($numberSignumInt/2))
        {
            $retvalue = '2D';
        }
        else
        {
            $retvalue = '1D';
        }
    }
    return $retvalue;
}


####################################################################################################
# GetNumFloatSignals
# $_[0] Pointer to CTRL hash
# Returns the number of float signals in the project
####################################################################################################
sub GetNumFloatSignals
{
    my $PtConf = $_[0];
    my $float_count = 0;
    foreach my $sigName (@{$PtConf->GetSigNamesBySigNumInt()})
    {
        my $signal = $PtConf->GetSignal($sigName);
        if (($signal->GetRawExternType("DIA") eq "FLOAT") or ($signal->GetRawExternType("CAN") eq "FLOAT") or ($signal->GetDatatype() eq "real32"))
        {
            $float_count++;
        }
    }
    return $float_count;
}



{1;}
