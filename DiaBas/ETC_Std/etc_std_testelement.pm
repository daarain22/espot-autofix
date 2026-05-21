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

package etc_testelement;

#- pragmas and packages
use strict;
use Data::Dumper;

#use conf_process;

####################################################################################################
# Global variables
####################################################################################################
my @AllFunctionTypes = ("START", "STOP", "GETSTATUS", "ABORTREASON");
my @AllMessageTypes = ("START", "GETSTATUS", "ABORTREASON");


my $SelfStoreDir;


####################################################################################################
# Initialization of "etc_testelement".
#
# $_[0] Name of test
# $_[1] Description of test
# $_[2] ID of test
# $_[3] Locking list
# $_[4] Actuator hash
# $_[5] Standard test hash
# $_[6] Environment condition
####################################################################################################
sub New
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                  TYPE             =>  etc_constants->ETC_USE_CASE_LEGACY,
                  NAME            =>  undef,
                  DESC            =>  undef,
                  ID              =>  undef,
                  LOCKLIST        =>  {},
                  ENVCOND         =>  {
                                        SIGNALNAME  =>  undef,
                                        LOWERLIMVAL =>  undef,
                                        UPPERLIMVAL =>  undef,
                                        LOWERLIMMES =>  undef,
                                        UPPERLIMMES =>  undef,
                                      },
                  ACTUATOR        =>  undef,
                  FILE            =>  undef,
                  MODULE        =>  undef,
                  VERBAL          =>  {
                                        CODE  =>  undef,
                                        INCA  =>  undef,
                                      },
                  STANDARD        =>  {
                  						COM_BRKNTST =>  undef,
                                        NUMARG      =>  undef,
                                        NUMRETVAL   =>  undef,
                                        RETVALSIZE  =>  undef,
                                        SUPP_ABORT  =>  undef,
                                        FUNCTIONS   =>  {
                                                          START     =>  undef,
                                                          STOP      =>  undef,
                                                          GETSTATUS =>  undef,
                                                          ABORTREASON=> undef,
                                                        },
                                        MESSAGES   =>  {
                                                         START     =>  undef,
                                                          STOP      =>  undef,
                                                          GETSTATUS =>  undef,
                                                          ABORTREASON=> undef,
                                                        },
                                        EXTERNAL    =>  {
                                                          START     =>  undef,
                                                          STOP      =>  undef,
                                                          GETSTATUS =>  undef,
                                                          ABORTREASON=> undef,
                                                        },
                                        POINTERS    =>  {
                                                          START     =>  undef,
                                                          STOP      =>  undef,
                                                          GETSTATUS =>  undef,
                                                          ABORTREASON=> undef,
                                                        },
                                        PARAMS      =>  {
                                                          BYNAME    =>  {},
                                                          BYINDEX   =>  {},
                                                        },
                                        SIGNALS     =>  [],
                                        RETVALS     =>  {
                                                          BYINDEX =>  {},
                                                          MAXINDEX=>  0,
                                                        },
                                      },
                  VERBAL          =>  {
                                        CODE    =>  undef,
                                        INCA    =>  undef,
                                      },
                  ABORTREASONS    =>  {
                                        VALUES  =>  {},
                                        BITS    =>  {},
                                        FAULTY  =>
                                        {
                                          BITS  =>  [],
                                          VALUES=>  [],
                                        }
                                      },
                  WARNINGS          =>  [],
                  @_,
               };
    return bless $self, $class;
}
####################################################################################################
# SetFreezeConfig
# sets the freeze config information tag ETC_FREEZE_PRMS of an engine test
####################################################################################################



####################################################################################################
# GetFreezeConfig
# reads and sets the configuration information tag ETC_FREEZE_PRMS of an engine test
####################################################################################################


####################################################################################################
# SetTstComBrkn
# reads and sets the configuration information tag ETC_TSTCOMBRKN of an engine test
####################################################################################################

sub SetTstComBrkn{

	my ($self, $tstcombrkn) = @_;
	$self->{COM_BRKNTST} = $tstcombrkn;
   
}

####################################################################################################
# GetTstComBrkn
# is used to get the value of the configuration tag ETC_TSTCOMBRKN of an engine test 
# validation and default value is done here 
# return the value content of the tag ETC_TSTCOMBRKN
####################################################################################################

sub GetTstComBrkn{

  my  ($self) = @_;
  if(defined($self->{COM_BRKNTST}))
  {
	#what if the user misconfigures a value other than 0,1,2 , is the validation required ?
    return $self->{COM_BRKNTST};
  }
  else
  {
	#by default if no tag is available test should be stopped
    return "1";
  }

}


####################################################################################################
# Abort reason handling
####################################################################################################

  ##################################################################################################
  # AddAbortReasonValue
  # Adds a value coded abort reason
  # For each value coded abort reason, only the name of the reason is stored within the test.
  # The data for the abort reason is stored within the ctrl hash as this is global data
  # $_[0] Pointer to test object
  # $_[1] Name of abort reason
  # Returns 1 if the abort reason exists already, else 0
  ##################################################################################################
  sub AddAbortReasonValue
  {
    my  ($self, $name) = @_;

    if(defined($self->{ABORTREASONS}->{VALUES}->{$name}))
    {
      return 1;
    }
    else
    {
      $self->{ABORTREASONS}->{VALUES}->{$name}  = "";
      return 0;
    }
  }

  ##################################################################################################
  # GetListOfValueAbortReasons
  # Returns the list of value coded abort reasons
  # $_[0] Pointer to test object
  # Returns a pointer to an array carrying all names of abort reasons for this test
  ##################################################################################################
  sub GetListOfValueAbortReasons
  {
    my  ($self) = @_;
    my  $loop;
    my  $retAr  = [];

    foreach $loop (sort keys %{$self->{ABORTREASONS}->{VALUES}})
    {
      push @{$retAr}, $loop;
    }

    return $retAr;
  }

  ##################################################################################################
  # AddAbortReasonValueFaulty
  # Adds a faulty abort reason to the "faulty" list
  # $_[0] Pointer to test object
  # $_[1] Pointer to abort reason hash
  # Returns nothing
  ##################################################################################################
  sub AddAbortReasonValueFaulty
  {
    my  ($self, $abortReason) = @_;
    push @{$self->{ABORTREASONS}{FAULTY}{VALUES}},
    {
      SHORTNAME =>  $abortReason->{SHORTNAME},
      REASON    =>  $abortReason->{REASON},
    };
  }
  ####################################################################################################
  # GetListOfAbortReasonValueFaulty
  # Returns the pointer to an array containing all faulty abort reasons
  # $_[0] Pointer to test object
  # Returns the pointer to an array containing all faulty abort reasons
  ####################################################################################################
  sub GetListOfAbortReasonValueFaulty
  {
    my  ($self) = @_;
    return $self->{ABORTREASONS}{FAULTY}{VALUES};
  }

  ##################################################################################################
  # AddAbortReasonBit
  # Adds a bit coded abort reason
  # Counterwise to the value coded abort reasons, each bit coded reason is stored with all
  # information in the test itself, because this data is valid only for this test.
  # $_[0] Pointer to test object
  # $_[1] Bitposition
  # $_[2] Description
  # List of returns values:
  # 0 ->  everything went fine
  # 1 ->  This abort reason was configured already with a different meaning
  # 2 ->  BitPos > 14
  ##################################################################################################
  sub AddAbortReasonBit
  {
    my  ($self, $bitPos, $desc) = @_;

    if($bitPos > 14)
    {
      push @{$self->{ABORTREASONS}->{FAULTY}->{BITS}},
      {
        BITPOS  =>  $bitPos,
        FILE    =>  $self->GetFileRef(),
        DESC    =>  $desc,
        REASON  =>  "The size of the abortreason is only 16Bits, whereby you can't use the MSB " .
                    "for abort reasons. (MSB is reserved) You've chosen the bit position " .
                    $bitPos .
                    " which isn't allowed " .
                    "therefore.\n".
                    "Please check and correct your configuration!\n",
      };
      return 2;
    }

    if(defined($self->{ABORTREASONS}->{BITS}->{$bitPos}) and
       $self->{ABORTREASONS}->{BITS}->{$bitPos} ne $desc)
    {
      push @{$self->{ABORTREASONS}->{FAULTY}->{BITS}},
      {
        BITPOS  =>  $bitPos,
        FILE    =>  $self->GetFileRef(),
        DESC    =>  $desc,
        REASON  =>  "Test " . $self->GetName() . " has already a bit coded abort reasons assigned ".
                    "at this bit position. Double configuration is not allowed!!\n",
      };
      return 1;
    }

    #Store the abort reason
    $self->{ABORTREASONS}->{BITS}->{$bitPos} =  $desc;
    return 0;
  }

  ####################################################################################################
  # GetListOfBitAbortReasonsError
  # Returns an array containing all faulty bit coded error reasons
  # $_[0] Pointer to test object
  # Returns an array containing all faulty bit coded error reasons
  ####################################################################################################
  sub GetListOfBitAbortReasonsError
  {
    my  ($self) = @_;
    return $self->{ABORTREASONS}->{FAULTY}->{BITS};
  }

  ##################################################################################################
  # GetListOfBitAbortReasons
  # Returns a list of bit coded abort reasons
  # $_[0] Pointer to test object
  # Returns a list of bit coded abort reasons
  ##################################################################################################
  sub GetListOfBitAbortReasons
  {
    my  ($self) = @_;
    my  $loop;
    my  $retAr  = [];

    foreach $loop (sort {$a <=> $b} keys %{$self->{ABORTREASONS}->{BITS}})
    {
      push @{$retAr}, $loop;
    }
    return $retAr;
  }

  ##################################################################################################
  # GetBitAbortReasonDescByBitPos
  # Returns the description of a bit coded abort reason by it's bit pos.
  #
  # $_[0] Pointer to test object
  # $_[1] Bitpos
  # Returns the description of a bit coded abort reason by it's bit pos.
  ##################################################################################################
  sub GetBitAbortReasonDescByBitPos
  {
    my  ($self, $bitPos)  = @_;
    if(defined($self->{ABORTREASONS}->{BITS}->{$bitPos}))
    {
      return $self->{ABORTREASONS}->{BITS}->{$bitPos};
    }
    else
    {
      return "";
    }
  }

####################################################################################################
# End of abort reason handling
####################################################################################################

####################################################################################################
# AddRetVal
#   Adds a return value to the list of all parameters
# Adds a result value
# $_[0] Pointer to test object
# $_[1] Description of the result value
# $_[2] Index of the result value in the result buffer
# $_[3] Name of the message that will be set to the result value
# $_[4] Number of test run that the result value belongs to
# $_[5] Lower limit
# $_[6] Upper limit
# Returns 1 if the result value exists already, else 0
####################################################################################################
sub AddRetVal
{
  my  ($self, $desc, $index, $message, $run, $lowLim, $upLim) = @_;

  if(exists($self->{STANDARD}->{RETVALS}->{BYINDEX}->{$index}))
  {
    return 1;
  }
  else
  {
    $desc       = "" if(!defined($desc));
    $index      = -1 if(!defined($index));
    $message    = "" if(!defined($message));
    $run        = "" if(!defined($run));
    $lowLim     = "" if(!defined($lowLim));
    $upLim      = "" if(!defined($upLim));

    #Store the result
    $self->{STANDARD}->{RETVALS}->{BYINDEX}->{$index} =
    {
      DESC    =>  $desc,
      INDEX   =>  $index,
      MESSAGE =>  $message,
      RUN     =>  $run,
      LIMITS  =>
      {
        LOWER =>  $lowLim,
        UPPER =>  $upLim,
      },
    };
    #Store the maximum index
    if($index > $self->{STANDARD}->{RETVALS}->{MAXINDEX})
    {
      $self->{STANDARD}->{RETVALS}->{MAXINDEX} = $index;
    }
    return 0;
  }
}

####################################################################################################
# GetRetVal
# Returns a return value identified by it's index in the return value buffer
# $_[0] Pointer to test object
# $_[1] Index
# Returns a return value identified by it's index in the return value buffer
####################################################################################################
sub GetRetVal
{
  my  ($self, $index) = @_;
  if(defined($self->{STANDARD}->{RETVALS}->{BYINDEX}->{$index}))
  {
    return $self->{STANDARD}->{RETVALS}->{BYINDEX}->{$index};
  }
  else
  {
    return {};
  }
}


####################################################################################################
# GetAllRetVals
#   Returns an arrays that contains all return values
# $_[0] Test object
#   Returns an arrays that contains all return values
####################################################################################################
sub GetAllRetVals
{
  my  ($self) = @_;
  my  $loop;
  my  $retAr  = [];

  if(defined($self->{STANDARD}->{RETVALS}->{BYINDEX}))
  {
  foreach $loop (sort {$a <=> $b} keys %{$self->{STANDARD}->{RETVALS}->{BYINDEX}})
  {
      push @{$retAr}, $self->{STANDARD}->{RETVALS}->{BYINDEX}->{$loop};
  }
  }
  return $retAr;
}

####################################################################################################
# GetRetValMaximumIndex
# Returns the largest index
# $_[0] Pointer to test object
# Returns the largest index
####################################################################################################
sub GetRetValMaximumIndex
{
  my  ($self) = @_;
  if(defined($self->{STANDARD}->{RETVALS}->{MAXINDEX}))
  {
    return $self->{STANDARD}->{RETVALS}->{MAXINDEX};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# AddParam
# Adds a start argument
# $_[0] Pointer to test object
# $_[1] Name of the argument
# $_[2] Index in the argument list
# $_[3] Assigned message or label
# $_[4] type of par[3]
# $_[5] Lower limit
# $_[6] Upper limit
# $_[7] Required, possible values: YES|NO
# Returns 1 if the argument exists already, else 0
####################################################################################################
sub AddParam
{
  my  ($self, $name, $index, $var, $type, $lowLim, $upLim, $req)  = @_;

  if(defined($name))
  {
    $name = Clean($name);
  }
  else
  {
    return 1;
  }

  if(
      exists($self->{STANDARD}->{PARAMS}->{BYNAME}->{$name}) or
      exists($self->{STANDARD}->{PARAMS}->{BYINDEX}->{$index})
    )
  {
    return 1;
  }
  else
  {

    $lowLim = "" if(!defined($lowLim));
    $upLim  = "" if(!defined($upLim));


    #Store the argument
    $self->{STANDARD}->{PARAMS}->{BYNAME}->{$name} =
    {
      NAME    =>  $name,
      INDEX   =>  $index,
      ASSIGNED=>  $var,
      TYPE    =>  $type,
      LIMITS  =>
      {
        LOWER =>  $lowLim,
        UPPER =>  $upLim,
      },
      REQUIRED=>  $req,
    };
    #Store the argument also sorted per index
    $self->{STANDARD}->{PARAMS}->{BYINDEX}->{$index} = $self->{STANDARD}->{PARAMS}->{BYNAME}->{$name};

    return 0;
  }
}

####################################################################################################
# GetAllParams
#   Returns an arrays that contains the names of all parameters
# $_[0] Test object
#   Returns an arrays that contains the names of all parameters
#   Use GetParamByName to fetch the parameters itself
####################################################################################################
sub GetAllParams
{
  my  ($self) = @_;
  my  $loop;
  my  $retAr = [];


  foreach $loop (sort {$a <=> $b} keys %{$self->{STANDARD}->{PARAMS}->{BYINDEX}})
  {
    push @{$retAr}, $self->{STANDARD}->{PARAMS}->{BYINDEX}->{$loop}->{NAME};
  }
  return $retAr;
}

####################################################################################################
# GetParamByName
# Returns a parameter, identified per name
# $_[0] Pointer to test object
# $_[1] Name of the argument
# Returns a parameter, identified per name
####################################################################################################
sub GetParamByName
{
  my  ($self, $name)  = @_;

  if(defined($self->{STANDARD}->{PARAMS}->{BYNAME}->{$name}))
  {
    return $self->{STANDARD}->{PARAMS}->{BYNAME}->{$name};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# GetParamByIndex
# Returns a parameter, identified per index
# $_[0] Pointer to test object
# $_[1] Name of the parameter
# Returns a parameter, identified per index
####################################################################################################
sub GetParamByIndex
{
  my  ($self, $name)  = @_;
  if(defined($self->{STANDARD}->{PARAMS}->{BYINDEX}->{$name}))
  {
    return $self->{STANDARD}->{PARAMS}->{BYINDEX}->{$name};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# AddSignal
#   Adds a signal to the list of used signals for this test
# $_[0] Test object
# $_[1] Signal name, used as reference
#   Returns nothing
####################################################################################################
sub AddSignal
{
  my  ($self, $name)  = @_;
  push @{$self->{STANDARD}->{SIGNALS}}, {REF => $name};
}


####################################################################################################
# GetAllSignals
#   Returns an arrays that contains all signals
# $_[0] Test object
#   Returns an arrays that contains all signals
####################################################################################################
sub GetAllSignals
{
  my  ($self) = @_;
  if(defined($self->{STANDARD}->{SIGNALS}))
  {
    return $self->{STANDARD}->{SIGNALS};
  }
  else
  {
    return [];
  }
}

####################################################################################################
# SetModule
#   Sets the module name of the signal
# $_[0] Test object
# $_[1] Module name
#   Returns nothing
####################################################################################################
sub SetModule
{
  my  ($self, $module)  = @_;
  if(defined($module))
  {
    #Replace newlines
    $module= Clean($module);
  }
  #Set module name
  $self->{MODULE} = $module;
}

####################################################################################################
# GetModule
#   Returns the module namethat the test was configured in
####################################################################################################
sub GetModule
{
  my  ($self) = @_;
  if(defined($self->{MODULE}))
  {
    return $self->{MODULE};
  }
  else
  {
    return "";
  }
}


####################################################################################################
# SetFileRef
#   Sets the file reference of the signal
# $_[0] Test object
# $_[1] Filename
#   Returns nothing
####################################################################################################
sub SetFileRef
{
  my  ($self, $file)  = @_;
  if(defined($file))
  {
    #Replace newlines
    $file= Clean($file);
  }
  #Set filename
  $self->{FILE} = $file;
}

####################################################################################################
# GetFileRef
#   Returns the file that the test was configured in
####################################################################################################
sub GetFileRef
{
  my  ($self) = @_;
  if(defined($self->{FILE}))
  {
    return $self->{FILE};
  }
  else
  {
    return "No file specified";
  }
}


####################################################################################################
# SetExtDeclOfFct
#   Sets the external declaration of the component function given by type
# $_[0] Test object
# $_[1] Type of function:
#       - START
#       - STOP
#       - GETSTATUS
#       - ABORTREASON
# $_[2] String for external declaration
####################################################################################################
sub SetExtDeclOfFct
{
  my  ($self, $type, $extDecl) = @_;
  $self->{STANDARD}->{EXTERNAL}->{$type} = $extDecl;
}

####################################################################################################
# GetExtDeclOfFct
#   Returns the external declaration of the component function given by type
# $_[0] Test object
# $_[1] Type of function:
#       - START
#       - STOP
#       - GETSTATUS
#       - ABORTREASON
####################################################################################################
sub GetExtDeclOfFct
{
  my  ($self, $type) = @_;

  if(defined($self->{STANDARD}->{EXTERNAL}->{$type}))
  {
    return $self->{STANDARD}->{EXTERNAL}->{$type};
  }
  else
  {
    return "-1";
  }
}

####################################################################################################
# SetExtDeclOfMsg
#   Sets the external declaration of the component message given by type
# $_[0] Test object
# $_[1] Type of function:
#       - START
#       - GETSTATUS
#       - ABORTREASON
# $_[2] String for external declaration
####################################################################################################
sub SetExtDeclOfMsg
{
  my  ($self, $type, $extDecl) = @_;
  $self->{STANDARD}->{EXTERNAL}->{$type} = $extDecl;
}

####################################################################################################
# GetExtDeclOfMsg
#   Returns the external declaration of the component message given by type
# $_[0] Test object
# $_[1] Type of function:
#       - START
#       - GETSTATUS
#       - ABORTREASON
####################################################################################################
sub GetExtDeclOfMsg
{
  my  ($self, $type) = @_;

  if(defined($self->{STANDARD}->{EXTERNAL}->{$type}))
  {
    return $self->{STANDARD}->{EXTERNAL}->{$type};
  }
  else
  {
    return "-1";
  }
}

####################################################################################################
# SetPtrToFct
#   Sets the pointer to the component function given by type
# $_[0] Test object
# $_[1] Type of function:
#       - START
#       - STOP
#       - GETSTATUS
#       - ABORTREASON
# $_[2] String for pointer definition
####################################################################################################
sub SetPtrToFct
{
  my  ($self, $type, $name) = @_;
  if(defined($name))
  {
    #replace newlines
    $name= Clean($name);
  }
  $self->{STANDARD}->{POINTERS}->{$type} = $name;
}

####################################################################################################
# GetPtrToFct
#   Returns the external declaration of the component function given by type
# $_[0] Test object
# $_[1] Type of function:
#       - START
#       - STOP
#       - GETSTATUS
#       - ABORTREASON
####################################################################################################
sub GetPtrToFct
{
  my  ($self, $type) = @_;

  if(defined($self->{STANDARD}->{POINTERS}->{$type}))
  {
    return $self->{STANDARD}->{POINTERS}->{$type};
  }
  else
  {
    return "-1";
  }
}

####################################################################################################
# SetPtrToMsg
#   Sets the pointer to the component function given by type
# $_[0] Test object
# $_[1] Type of message:
#       - START
#       - GETSTATUS
#       - ABORTREASON
# $_[2] String for pointer definition
####################################################################################################
sub SetPtrToMsg
{
  my  ($self, $type, $name) = @_;
  if(defined($name))
  {
    #replace newlines
    $name= Clean($name);
  }
  $self->{STANDARD}->{POINTERS}->{$type} = $name;
}

####################################################################################################
# GetPtrToMsg
#   Returns the external declaration of the component function given by type
# $_[0] Test object
# $_[1] Type of function:
#       - START
#       - GETSTATUS
#       - ABORTREASON
####################################################################################################
sub GetPtrToMsg
{
  my  ($self, $type) = @_;

  if(defined($self->{STANDARD}->{POINTERS}->{$type}))
  {
    return $self->{STANDARD}->{POINTERS}->{$type};
  }
  else
  {
    return "-1";
  }
}


####################################################################################################
# SetTrashReason
#   Adds the reason for binning this test
# $_[0] Test object
# $_[1] Reason as text
####################################################################################################
sub SetTrashReason
{
  my  ($self, $reason)  = @_;
  if(defined($reason))
  {
    #Replace newlines
    $reason= Clean($reason);
  }

  $self->{TRASHREASON} = $reason;
}

####################################################################################################
# GetTrashReason
#   Returns the reason for binning this test
# $_[0] Test object
####################################################################################################
sub GetTrashReason
{
  my  ($self) = @_;
  if(defined($self->{TRASHREASON}))
  {
    return  $self->{TRASHREASON};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# IsStd
#   Returns whether a test is a standard test or not
# $_[0] Test object
# Return:
#  -1 in case this test is defined as std. AND actuator test -> fault case!!!
#   0 in case this test is no std. test but an actuator test
#   1 in case this test is defined as a std. test
####################################################################################################
sub IsStd
{
  my  ($self) = @_;
  if(defined($self->{ACTUATOR}) and defined($self->{STANDARD}))
  {
    return -1;
  }
  if(defined($self->{ACTUATOR}) and !defined($self->{STANDARD}))
  {
    return 0;
  }
  if(!defined($self->{ACTUATOR}) and defined($self->{STANDARD}))
  {
    return 1;
  }
}


####################################################################################################
# SetVerbal_C
#   Sets the verbal  conversion in C code
# $_[0] Test object
# $_[1] Verbal conversion
####################################################################################################
sub SetVerbal_C
{
  my  ($self, $verbal) = @_;
  $self->{VERBAL}->{CODE} = $verbal;
}


####################################################################################################
# GetVerbal_C
#   Returns the verbal  conversion in C code
# $_[0] Test object
####################################################################################################
sub GetVerbal_C
{
  my  ($self) = @_;
  if(defined($self->{VERBAL}->{CODE}))
  {
    return $self->{VERBAL}->{CODE};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetVerbal_Inca
#   Sets the verbal  conversion in INCA
# $_[0] Test object
# $_[1] Verbal conversion
####################################################################################################
sub SetVerbal_Inca
{
  my  ($self, $verbal) = @_;
  $self->{VERBAL}->{INCA} = $verbal;
}


####################################################################################################
# GetVerbal_Inca
#   Returns the verbal  conversion in INCA
# $_[0] Test object
####################################################################################################
sub GetVerbal_Inca
{
  my  ($self) = @_;
  if(defined($self->{VERBAL}->{INCA}))
  {
    return $self->{VERBAL}->{INCA};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetName
#   Sets the name of a test
# $_[0] Test object
# $_[1] Name
#   Returns 0 if everything was fine. If an error occured, the following results will be returned:
#   1:  Name was undefined
#   2:  Name was empty
#   3:  Name was longer than 25 characters
#   4:  Name includes illegal characters
####################################################################################################
sub SetName
{
  my  ($self, $name)  = @_;

  if(defined($name))
  {
    #Replace newlines
    $name = Clean($name);
    if($name eq "")
    {
      #Name was empty...
      return 2;
    }
    elsif($name eq "LOCK_ALL_ENGINETEST")
    {
      #Reserved key word to lock all engine tests against one particular test
      return 5;
    }
    else
    {
      if(length($name) <= 25)
      {
        my $Msg =   "";
        if ( (etc_std_process::CheckANSI($name, \$Msg, "DEFINE")) == 0 )
        {
          # Name includes illegal characters
          # Store illegal name for reporting
          $self->{NAME} = $name;
          return 4
        }
        else
        {
          #Set name
          $self->{NAME} = $name;
          return 0;
        }
      }
      else
      {
        #Name was too long... Store name anyway for reporting...
        $self->{NAME} = $name;
        return 3;
      }
    }
  }
  else
  {
    #Name was empty or undefined.
    return 1;
  }
}


####################################################################################################
# GetName
# Returns the name of a test
# $_[0] Test object
####################################################################################################
sub GetName
{
  my  $self = shift;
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
# SetDesc
#   Sets the description of a test
# $_[0] Test object
# $_[1] Name
#   Returns nothing
####################################################################################################
sub SetDesc
{
  my  ($self, $desc)  = @_;

  $self->{DESC} = $desc;
}

####################################################################################################
# GetDesc
# Returns the description of a test
# $_[0] Test object
####################################################################################################
sub GetDesc
{
  my  $self = shift;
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
# GetID
# Returns the ID of a test
# $_[0] Test object
####################################################################################################
sub GetID
{
  my  $self = shift;
  if(defined($self->{ID}))
  {
    return $self->{ID};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetID
#   Sets the ID of a test
# $_[0] Test object
# $_[1] ID
####################################################################################################
sub SetID
{
  my  ($self, $id)  = @_;
  $self->{ID} = $id;
}


####################################################################################################
# GetActID
# Returns the actuator ID that is referenced to the test
# $_[0] Test object
####################################################################################################
sub GetActID
{
  my  $self = shift;
  if(defined($self->{ACTUATOR}->{ID}))
  {
    return $self->{ACTUATOR}->{ID};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetNumArg
# Returns the number of arguments of a test
# $_[0] Test object
# $_[1] Value
####################################################################################################
sub SetNumArg
{
  my  ($self, $val) = @_;
  if(defined($val))
  {
    #Replace newlines
    $val = Clean($val)
  }
  $self->{STANDARD}->{NUMARG} = $val;
}


####################################################################################################
# GetNumArg
# Returns the number of arguments of a test
# $_[0] Test object
####################################################################################################
sub GetNumArg
{
  my  $self = shift;
  if(defined($self->{STANDARD}->{NUMARG}))
  {
    return $self->{STANDARD}->{NUMARG};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetNumRetVal
#   Sets the number of return values
# $_[0] Test object
# $_[1] Number of return values
####################################################################################################
sub SetNumRetVal
{
  my  ($self, $num) = @_;
  if(defined($num))
  {
    #Replace newlines
    $num = Clean($num)

  }
  $self->{STANDARD}->{NUMRETVAL} = $num;
}


####################################################################################################
# GetNumRetVal
# Returns the number of bytes in a return data set of a test
# $_[0] Test object
####################################################################################################
sub GetNumRetVal
{
  my  $self = shift;
  if(defined($self->{STANDARD}->{NUMRETVAL}))
  {
    return $self->{STANDARD}->{NUMRETVAL};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetSizeRetVal
#   Sets the size of the return value buffer
# $_[0] Test object
# $_[1] Number
####################################################################################################
sub SetSizeRetVal
{
  my  ($self, $num) = @_;
  if(defined($num))
  {
    #Replace newlines
    $num = Clean($num)
  }
  $self->{STANDARD}->{RETVALSIZE} = $num;
}


####################################################################################################
# GetSizeRetVal
# Returns the number of data sets in the data buffer of a test
# $_[0] Test object
####################################################################################################
sub GetSizeRetVal
{
  my  $self = shift;
  if(defined($self->{STANDARD}->{RETVALSIZE}))
  {
    return $self->{STANDARD}->{RETVALSIZE};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# GetAbort
# Returns whether this test supports the AbortReason function
# $_[0] Test object
####################################################################################################
sub GetAbort
{
  my  $self = shift;
  if(defined($self->{STANDARD}->{SUPP_ABORT}))
  {
    return $self->{STANDARD}->{SUPP_ABORT};
  }
  else
  {
    return "-1";
  }
}

####################################################################################################
# SetFunctionName
#   Sets the name of the component function given by type
# $_[0] Test object
# $_[1] Type of function:
#       - START
#       - STOP
#       - GETSTATUS
#       - ABORTREASON
# $_[2] Name of the function
####################################################################################################
sub SetFunctionName
{
  my  ($self, $type, $name) = @_;
  if(defined($name))
  {
    #Replace newlines, leading and trailing spaces...
    $name = Clean($name)
  }
  $self->{STANDARD}->{FUNCTIONS}->{$type} = $name;
}

####################################################################################################
# GetFunctionName
#   Returns  the name of the component function given by type
# $_[0] Test object
# $_[1] Type of function:
#       - START
#       - STOP
#       - GETSTATUS
#       - ABORTREASON
####################################################################################################
sub GetFunctionName
{
  my  ($self, $type, ) = @_;

  if(defined($self->{STANDARD}->{FUNCTIONS}->{$type}))
  {
    return $self->{STANDARD}->{FUNCTIONS}->{$type};
  }
  else
  {
    return "-1";
  }
}

####################################################################################################
# SetMessageName
#   Sets the name of the component message given by type
# $_[0] Test object
# $_[1] Type of message:
#       - START
#       - STOP
#       - GETSTATUS
#       - ABORTREASON
# $_[2] Name of the message
####################################################################################################
sub SetMessageName
{
  my  ($self, $type) = @_;
  my  $name = $self->GetName();


  if($type eq "START")
  {
      $self->{STANDARD}->{MESSAGES}->{$type} = $self->GetModule() . "_" . "st".$name."_StrtPermMsg";
  }
  elsif ($type eq "GETSTATUS")
  {
      $self->{STANDARD}->{MESSAGES}->{$type} = $self->GetModule() . "_" . "st".$name."_StMsg";
  }
  elsif ($type eq "ABORTREASON")
  {
      $self->{STANDARD}->{MESSAGES}->{$type} = $self->GetModule() . "_" . "st".$name."_AbrtReasonMsg";
  }
}


####################################################################################################
# GetMessageName
#   Returns  the name of the component message given by type
# $_[0] Test object
# $_[1] Type of message:
#       - START
#       - GETSTATUS
#       - ABORTREASON
####################################################################################################
sub GetMessageName
{
  my  ($self, $type, ) = @_;

  if(defined($self->{STANDARD}->{MESSAGES}->{$type}))
  {
    return $self->{STANDARD}->{MESSAGES}->{$type};
  }
  else
  {
    return "-1";
  }
}

####################################################################################################
# GetSignalName
# Returns name of the signal that will be checked for environmental conditions
# $_[0] Test object
####################################################################################################
sub GetSignalName
{
  my  $self = shift;
  if(defined($self->{ENVCOND}->{SIGNALNAME}))
  {
    return $self->{ENVCOND}->{SIGNALNAME};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetEnvLowerLimVal
#   Sets the lower limit for the environment condition of the test as a explicit value
# $_[0] Test object
####################################################################################################
sub SetEnvLowerLimVal
{
  my  ($self, $val) = @_;
  if(defined($val))
  {
    #Replace newlines
    $val = Clean($val)
  }
  $self->{ENVCOND}->{LOWERLIMVAL} = $val;
}

####################################################################################################
# SetEnvLowerLimMes
#   Sets the lower limit for the environment condition of the test as a explicit value
# $_[0] Test object
####################################################################################################
sub SetEnvLowerLimMes
{
  my  ($self, $val) = @_;
  if(defined($val))
  {
    #Replace newlines
    $val = Clean($val)
  }
  $self->{ENVCOND}->{LOWERLIMMES} = $val;
}


####################################################################################################
# GetEnvLowerLim
# Returns the lower limit value for checking of environmental conditions
# $_[0] Test object
####################################################################################################
sub GetEnvLowerLim
{
  my  $self = shift;
  if(defined($self->{ENVCOND}->{LOWERLIMVAL}))
  {
    return $self->{ENVCOND}->{LOWERLIMVAL};
  }
  elsif(defined($self->{ENVCOND}->{LOWERLIMMES}))
  {
    return $self->{ENVCOND}->{LOWERLIMMES};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetEnvUpperLimVal
#   Sets the upper limit for the environment condition of the test
# $_[0] Test object
# $_[1] Value
####################################################################################################
sub SetEnvUpperLimVal
{
  my  ($self, $val) = @_;
  if(defined($val))
  {
    #Replace newlines
    $val = Clean($val)
  }
  $self->{ENVCOND}->{UPPERLIMVAL} = $val;
}

####################################################################################################
# SetEnvUpperLimMes
#   Sets the upper limit for the environment condition of the test
# $_[0] Test object
# $_[1] Value
####################################################################################################
sub SetEnvUpperLimMes
{
  my  ($self, $val) = @_;
  if(defined($val))
  {
    #Replace newlines
    $val = Clean($val)
  }
  $self->{ENVCOND}->{UPPERLIMMES} = $val;
}


####################################################################################################
# GetEnvUpperLim
# Returns the upper limit value for checking of environmental conditions
# $_[0] Test object
####################################################################################################
sub GetEnvUpperLim
{
  my  $self = shift;
  if(defined($self->{ENVCOND}->{UPPERLIMVAL}))
  {
    return $self->{ENVCOND}->{UPPERLIMVAL};
  }
  elsif(defined($self->{ENVCOND}->{UPPERLIMMES}))
  {
    return $self->{ENVCOND}->{UPPERLIMMES};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# GetLowerLimType
#   Returns the type of the liwer limit value -> Value or Message
# $_[0] Test object
# Returnvalue:
#   -1 if there is no limit value defined at all
#    0 if the limit value is refered to a message
#    1 if the limit value is of type explicit value
####################################################################################################
sub GetLowerLimType
{
  my  ($self) = @_;
  if(defined($self->{ENVCOND}->{LOWERLIMVAL}))
  {
    return 1;
  }
  elsif(defined($self->{ENVCOND}->{LOWERLIMMES}))
  {
    return 0;
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# GetUpperLimType
#   Returns the type of the liwer limit value -> Value or Message
# $_[0] Test object
# Returnvalue:
#   -1 if there is no limit value defined at all
#    0 if the limit value is refered to a message
#    1 if the limit value is of type explicit value
####################################################################################################
sub GetUpperLimType
{
  my  ($self) = @_;
  if(defined($self->{ENVCOND}->{UPPERLIMVAL}))
  {
    return 1;
  }
  elsif(defined($self->{ENVCOND}->{UPPERLIMMES}))
  {
    return 0;
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# AddLock
# Adds the name of a test that shall be locked to the calling test
# $_[0] Test object
# $_[1] Name of test to be locked
# Returns 0 if everything went fine, i.e. the locked test isn't available already.
# Else - if the test is already in the locking list - return value will be 1
####################################################################################################
sub AddLock
{
  my  ($self, $name)  = @_;
  if(defined($self->{LOCKLIST}->{$name}))
  {
    return 1;
  }
  else
  {
    $self->{LOCKLIST}->{$name} = '';
    return 0;
  }
}

####################################################################################################
# ExistsLock
# Checks whether a test is already in the locking list
# $_[0] Test object
# $_[1] Name of test that shall be checked
# Return 1 if the test is in the locking list, else 0
####################################################################################################
sub ExistsLock
{
  my  ($self, $name)  = @_;
  if(defined($self->{LOCKLIST}->{$name}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetLockList
# Returns the locking list for this test
# $_[0] Test object
####################################################################################################
sub GetLockList
{
  my  $self = shift;
  if(defined($self->{LOCKLIST}))
  {
    return $self->{LOCKLIST};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetSelfStoreDir
#   Sets an internal variable that carries the actual directory, so that module etc_generator can
#   access all methods of ctrl and test objects
# $_[0] Actual directory
####################################################################################################
sub SetSelfStoreDir
{
  my  ($dir)  = @_;
  $SelfStoreDir = $dir;
}


####################################################################################################
# GetFunctionTypes
#   Returns the array that contains all function types
# $_[0] Test object
####################################################################################################
sub GetFunctionTypes
{
  return \@AllFunctionTypes;
}

####################################################################################################
# GetMessageTypes
#   Returns the array that contains all message types
# $_[0] Test object
####################################################################################################
sub GetMessageTypes
{
  return \@AllMessageTypes;
}

####################################################################################################
# Clean
#   Cleans a string of leading and trailing spaces, newlines
# $_[0] String
#   Returns the clean string
####################################################################################################
sub Clean
{
  my  ($str)  = @_;
  $str =~ s/^ *//g;
  $str =~ s/ *$//g;
  $str =~ s/ *\n *//g;
  return $str;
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
  if(exists($self->{WARNINGS}))
  {
    push @{$self->{WARNINGS}}, $message . "\n";
  }
#   else
#   {
#     $self->{WARNINGS} = [];
#     push @{$self->{WARNINGS}}, $message;
#   }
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
# CheckWarnings
# Checks everything that wans't checked beforehand for any chances on warnings
# $_[0] Pointer to etc_testelment object
# Returns nothing
####################################################################################################
sub CheckWarnings
{
  my  ($self) = @_;
  my  $numReasons = scalar(@{$self->GetListOfValueAbortReasons()});

  ##################################################################################################
  # Check inconsisteny in abort reasons
  ##################################################################################################
  #Value coded
  if(
      ($numReasons > 0) and
      ($self->GetPtrToFct("ABORTREASON") eq "NULL")
    )
  {
    $self->Warning
    (
      "There are/is " . $numReasons . " value coded abort reason(s) and no \"GetAbortReason\" " .
      "function is configured for this test. Are you sure that this configuration is correct??\n",
    );
  }
  #Bit coded
  $numReasons = scalar(@{$self->GetListOfBitAbortReasonsError()});
  if(
      ($numReasons > 0) and
      ($self->GetPtrToFct("ABORTREASON") eq "NULL")
    )
  {
    $self->Warning
    (
      "There are/is " . $numReasons . " bit coded abort reason(s) and no \"GetAbortReason\" " .
      "function is configured for this test. Are you sure that this configuration is correct??\n",
    );
  }

}


####################################################################################################
# GetType
# Returns the type of an engine test
# $_[0] Engine test object
# Returns the Type of an engine test
# default Type is "Legacy"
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
    return etc_constants->ETC_USE_CASE_LEGACY;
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
  if(defined($Type) && (($Type eq etc_constants->ETC_USE_CASE_NORMAL) || ($Type eq etc_constants->ETC_USE_CASE_LEGACY)))
  {
    $self->{TYPE} = $Type;
  }
  else
  {
    $self->{TYPE} = etc_constants->ETC_USE_CASE_LEGACY;
  }


}




#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}
