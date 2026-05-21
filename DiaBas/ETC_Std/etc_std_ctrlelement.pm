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

package etc_ctrlelement;

#- pragmas and packages
use strict;
use Data::Dumper;
####################################################################################################
# Initialization of "etc_ctrlelement".
#
####################################################################################################
sub New
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                NUM_LEGACY => 0,
                NUM_NORMAL => 0,
				
                MISSING   =>  {
                                LOCKS         =>  [],
                                NUMARG        =>  [],
                                NUMRETVAL     =>  [],
                                RETVALSIZE    =>  [],
                                ENVCOND       =>  [],
                                ENVCONDUPLIM  =>  [],
                                ENVCONVLOWLIM =>  [],
                              },
                ERROR     =>  {
                                WRONG_LOCKREF =>  {},
                                DOUBLECONFIG  =>  [],
                NOTCONFIG     =>  [],
                              },
                RESOURCES =>  {
                                SIZE_ARGUMENTS  =>  undef,
                                SIZE_RETVAL     =>  undef,
                              },
                TRASH     =>  [],
                TESTLIST  =>  [],
                LOCKLIST  =>  {},
                CTRL      =>  {
                                NUMBERS       =>  {
                                                    TESTIDMAX =>  undef,
                                                    TESTBYID  =>  {},
                                                  },
                              },
                MASTER    =>  {
                                MAXRETVALSIZE =>  undef,
                                LOCKLIST      =>  {},
                                UNLOCKLIST    =>  {},
                                RESOURCECHECK =>  {},
                                FILE          =>  undef,
                              },
                REPORT    =>  [],
                ABORTREASONS  =>  {
                                    VALUE =>  {
                                                DEFAULTS=>
                                                [
{SHORTNAME => "CNCL_ID_NS_U8",  LONGNAME => "Answer if the ID is not supported",  VALUE => 0,},
{SHORTNAME => "REASON_DEFAULT_U8",  LONGNAME => "Dflt reason if the func. is not support.",  VALUE => 1,},
{SHORTNAME => "CLUTCH_U8",  LONGNAME => "Clutch was the abort reason",  VALUE => 2,},
{SHORTNAME => "SPEED_NEZ_U8",  LONGNAME => "Speed is not zero",  VALUE => 3,},
{SHORTNAME => "BRAKE_PRESS_U8",  LONGNAME => "Brake pedal was pressed",  VALUE => 4,},
{SHORTNAME => "THRPEDAL_PRESS_U8",  LONGNAME => "Throttle pedal was pressed",  VALUE => 5,},
{SHORTNAME => "ENG_COLD_U8",  LONGNAME => "Engine is not warmed up yet",  VALUE => 6,},
{SHORTNAME => "DYNTEST_U8",  LONGNAME => "Test ID is dynamical, fetch sub tests",  VALUE => 7,},
                                                ],
                                                LIST    =>  {
                                                              BYNAME  =>  {},
                                                              BYNUM   =>  {},
                                                              BYDESC  =>  {},
                                                            },
                                                ERROR   =>  {},
                                                WARNINGS=>  [],
                                                MAXNUM  =>  0,
                                              },
                                    BITS  =>  {
                                                LIST  =>  {
                                                            BYTEST  =>  {},
                                                          },
                                                ERROR =>  [],
                                              },
                                  },
                                  
                @_,
               };
    return bless $self, $class;
}


####################################################################################################
# Abort_GetErrorsBit
# Returns a list of all error messages for bit coded abortreasons
# $_[0] Pointer to CTRL object
# Returns a list of all error messages for bit coded abortreasons
####################################################################################################
sub Abort_GetErrorsBit
{
  my  ($self) = @_;

  return $self->{ABORTREASONS}->{BITS}->{ERROR};
}

####################################################################################################
# Abort_GetAllReasonsBitByTest
# Returns a list of all bit coded abort reasons sorted by number
# $_[0] Pointer to CTRL object
# $_[1] Name of test
# Returns a list of all bit coded abort reasons sorted by number
# The list is an array containing an anonymous hash for each reason. Content:
# {
#   BITPOS  =>  bit_position
#   DESC    =>  "Some description"
# }
####################################################################################################
sub Abort_GetAllReasonsBitByTest
{
  my  ($self, $name)  = @_;
  my  $loop;
  my  $test;
  my  $retAr          = [];

  if($name ne "")
  {
    $test = $self->GetTestByName($name);
    if(defined($test))
    {
      foreach $loop (@{$test->GetListOfBitAbortReasons()})
      {
        push @{$retAr},
        {
          BITPOS  =>  $loop,
          DESC    =>  $test->GetBitAbortReasonDescByBitPos($loop),
        };
      }
    }
  }
  return $retAr;
}


####################################################################################################
# Abort_GetWarningsValue
# Returns a list of all warnings for value coded abortreasons
# $_[0] Pointer to CTRL object
# Returns a list of all warnings for value coded abortreasons
####################################################################################################
sub Abort_GetWarningsValue
{
  my  ($self) = @_;
  if(defined($self->{ABORTREASONS}->{VALUE}->{WARNINGS}))
  {
    return $self->{ABORTREASONS}->{VALUE}->{WARNINGS};
  }
  else
  {
    return [];
  }
}

####################################################################################################
# Abort_GetListOfErrorsValue
# Returns the list of faulty value coded abort reasons
# $_[0] Pointer to CTRL object
# Returns the list of faulty value coded abort reasons
####################################################################################################
sub Abort_GetListOfErrorsValue
{
  my  ($self) = @_;
  my  $loop;
  my  $retAr  = [];

  foreach $loop (sort keys %{$self->{ABORTREASONS}->{VALUE}->{ERROR}})
  {
    push @{$retAr}, $self->{ABORTREASONS}->{VALUE}->{ERROR}->{$loop};
  }
  return $retAr;
}

####################################################################################################
# Abort_GetErrorValueByName
# Returns the error assigned to the given name of a value coded abort reason
# $_[0] Pointer to CTRL object
# $_[1] Name of abort reason
# Returns the error assigned to the given name of a value coded abort reason
####################################################################################################
sub Abort_GetErrorValueByName
{
  my  ($self, $short) = @_;
  if(defined($self->{ABORTREASONS}->{VALUE}->{ERROR}->{$short}))
  {
    return $self->{ABORTREASONS}->{VALUE}->{ERROR}->{$short};
  }
  else
  {
    return {};
  }
}


####################################################################################################
# Abort_GetNumberOfReasonsValue
# Returns the number of existing value coded abort reasons
# $_[0] Pointer to CTRL object
# Returns the number of existing value coded abort reasons
####################################################################################################
sub Abort_GetNumberOfReasonsValue
{
  my  ($self) = @_;
  if(exists($self->{ABORTREASONS}->{VALUE}->{MAXNUM}))
  {
    return $self->{ABORTREASONS}->{VALUE}->{MAXNUM};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# Abort_GetAllReasonsValue
# Returns a list of all value coded abort reasons sorted by number
# $_[0] Pointer to CTRL object
# Returns a list of all value coded abort reasons sorted by number
####################################################################################################
sub Abort_GetAllReasonsValue
{
  my  ($self) = @_;
  my  $retAr  = [];
  my  $loop;

  foreach $loop (sort keys %{$self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNUM}})
  {
    push @{$retAr}, $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNUM}->{$loop};
  }
  return $retAr;
}

####################################################################################################
# Abort_GetReasonValueByName
# Returns a hash containing an abort reason identified by it's shortname
# $_[0] Pointer to CTRL object
# $_[1] shortname of the reason
# Returns a hash containing an abort reason identified by it's shortname
####################################################################################################
sub Abort_GetReasonValueByName
{
  my  ($self, $short) = @_;

  if(exists($self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNAME}->{$short}))
  {
    return $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNAME}->{$short};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# Abort_GetReasonValueByNumber
# Returns a hash containing an abort reason identified by it's shortname
# $_[0] Pointer to CTRL object
# $_[1] shortname of the reason
# Returns a hash containing an abort reason identified by it's shortname
####################################################################################################
sub Abort_GetReasonValueByNumber
{
  my  ($self, $num) = @_;

  if(exists($self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNUM}->{$num}))
  {
    return $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNUM}->{$num};
  }
  else
  {
    return {};
  }
}


####################################################################################################
# Abort_AddReasonBit
# Adds a value coded abort reason, this is actually stored in the test itself
# $_[0] Pointer to CTRL object
# $_[1] Pointer to the test object where the abort reason if assigned to
# $_[2] Description of the abortreason
# $_[3] Bitposition of this abort reason
# List of returns values:
# 0 ->  everything went fine
# 1 ->  This abort reason was configured already with a different meaning
# 2 ->  BitPos > 14
####################################################################################################
sub Abort_AddReasonBit
{
  my  ($self, $test, $desc, $bitPos) = @_;
  my  $retVal = 0;

  #Assign the abort reason to the test and check if it's not double configured
  $retVal = $test->AddAbortReasonBit($bitPos, $desc);

  if($retVal == 2)
  {
    #Error - more than 15 Bits configured
    push @{$self->{ABORTREASONS}->{BITS}->{ERROR}},
    {
        BITPOS  =>  $bitPos,
        FILE    =>  $test->GetFileRef(),
        DESC    =>  $desc,
        TEST    =>  $test->GetName(),
        REASON  =>  "The size of the abortreason is only 16Bits, whereby you can't use the MSB " .
                    "for abort reasons. (MSB is reserved) You've chosen the bit position " .
                    $bitPos .
                    " which isn't allowed " .
                    "therefore.\n".
                    "Please check and correct your configuration!\n",

    };
  }
  elsif($retVal == 1)
  {
    #Error - more double configuration
    push @{$self->{ABORTREASONS}->{BITS}->{ERROR}},
    {
        BITPOS  =>  $bitPos,
        FILE    =>  $test->GetFileRef(),
        DESC    =>  $desc,
        TEST    =>  $test->GetName(),
        REASON  =>  "Test " . $test->GetName() . " has already a bit coded abort reasons assigned ".
                    "at this bit position. Double configuration is not allowed!!\n",

    };
  }

  return $retVal;
}


####################################################################################################
# Abort_AddReasonValue
# Adds a value coded abort reason
# $_[0] Pointer to CTRL object
# $_[1] Pointer to test
# $_[2] Shortname of the abortreason
# $_[3] Longname (description) of the abortreason
# $_[4] Filename where the abort reason was configured in
# Returns 0 if everything went fine, 1 if the abortreason was configured faulty
####################################################################################################
sub Abort_AddReasonValue
{
  my  ($self, $test, $short, $long) = @_;
  my  $retVal                       = 0;
  my  $file                         = "";
  my  $message                      = "";
  my  $reasonFaulty                 = {};

  #Fetch the file reference - if available
  $file = $test->GetFileRef() if(defined($test));

  ##################################################################################################
  # First of all, clean all content
  ##################################################################################################
  $short  = etc_std_process::Clean($short);
  $long   = etc_std_process::Clean($long);

  ##################################################################################################
  # Error handling
  ##################################################################################################
  #Check if the shortname is ANSI conform...
  if(etc_std_process::CheckANSI($short, \$message, "DEFINE") != 1)
  {
    #ANSI check failed for this shortname...
    $reasonFaulty =
    {
      SHORTNAME =>  $short,
      LONGNAME  =>  $long,
      FILE      =>  $file,
      REASON    =>  $message,
    };
    #Add to the global control list
    $self->{ABORTREASONS}->{VALUE}->{ERROR}->{$short} = $reasonFaulty;
    #Add to the test, where the abort reason belongs to
    $test->AddAbortReasonValueFaulty($reasonFaulty);
    return 3;
  }

  #Check if an abortreason with the same shortname exists already.
  if(exists($self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNAME}->{$short}))
  {
    #Abort reason with this shortname exists already, check if the longname of both reasons
    #is the same
    if($long ne $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNAME}->{$short}->{LONGNAME})
    {
      #Same shortname, different longname -> ERROR!!!
      #Store the abortreason that shall be stored now in the bad list.
      $reasonFaulty =
      {
        SHORTNAME =>  $short,
        LONGNAME  =>  $long,
        FILE      =>  $file,
        DEFINE    =>  "ETC_TST_ABORT_" . $short . "_U16",
        REASON    =>  "An abort reason with this shortname exists already, but with a different ".
                      "longname(description). This is an error, please check your configuration.",
      };
      $self->{ABORTREASONS}->{VALUE}->{ERROR}->{$short} = $reasonFaulty;
      #Add to the test, where the abort reason belongs to
      $test->AddAbortReasonValueFaulty($reasonFaulty);
      return 1;
    }
  }
  ##################################################################################################
  # End Error handling
  ##################################################################################################
  #Check if another reason with the same description exists, this will waste resources
  if(
      exists($self->{ABORTREASONS}->{VALUE}->{LIST}->{BYDESC}->{$long}) and
      $short ne $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYDESC}->{$long}->{SHORTNAME}
    )
  {
    #Another abortreason with exact the same description exists already -> time for a warning!
    push @{$self->{ABORTREASONS}->{VALUE}->{WARNINGS}},
    {
      REASON    =>
                  "There are two value coded abort reasons that have different names but the same " .
                  "description. Are you sure that this is correct? Possibly you can save " .
                  "resources.\n One reason was configured in file: " . $file . ",\n" .
                  "the other one in file: " .
                  $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYDESC}->{$long}->{FILE} . "\n",
      SHORTNAME => $short,
      FILE      => $file,
      DEFINE    =>  "ETC_TST_ABORT_" . $short . "_U16",
      LONGNAME  => $long,
    };
    $retVal = 2;
  }

  #Check if exact the same reason exists already, then we don't do anything...
  if(
      exists($self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNAME}->{$short}) and
      $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNAME}->{$short}->{LONGNAME} eq $long
    )
  {
    #No need to do anything...
    return 0;
  }

  #So far, everything is about fine, now add the reason
  $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNAME}->{$short}  =
  {
    SHORTNAME =>  $short,
    LONGNAME  =>  $long,
    FILE      =>  $file,
    DEFINE    =>  "ETC_TST_ABORT_" . $short . "_U16",
    VALUE     =>  $self->{ABORTREASONS}->{VALUE}->{MAXNUM},
  };
  #Store the abortreason in the list sorted by number
  $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNUM}->{$self->{ABORTREASONS}->{VALUE}->{MAXNUM}} =
  $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNAME}->{$short};

  #Increment the number of the last reason
  $self->{ABORTREASONS}->{VALUE}->{MAXNUM}++;

  #Store the abortreason under it's description
  $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYDESC}->{$long} =
  $self->{ABORTREASONS}->{VALUE}->{LIST}->{BYNAME}->{$short};

  #Store the name of the abortreason for the test
  if(defined($test))
  {
    $test->AddAbortReasonValue($short);
  }

  return $retVal;
}

####################################################################################################
# Abort_GetDefaultValueReasons
# Returns an array containing all default abort reasons
# $_[0] CTRL object
#
# Returns an array containing all default abort reasons
####################################################################################################
sub Abort_GetDefaultValueReasons
{
  my  ($self) = @_;
  return  $self->{ABORTREASONS}{VALUE}{DEFAULTS};
}



####################################################################################################
# AddReport
# Adds a report text to the report hash
# $_[0] CTRL object
# $_[1] Report text
# Returns nothing
####################################################################################################
sub AddReport
{
  my  ($self, $txt) = @_;

  if(!exists($self->{REPORT}))
  {
    $self->{REPORT} = ();
  }
  push @{$self->{REPORT}}, $txt;
}

####################################################################################################
# GetReport
# Returns the array with all report texts
# $_[0] CTRL object
# Returns the array with all report texts
####################################################################################################
sub GetReport
{
  my  ($self) = @_;
  if(defined($self->{REPORT}))
  {
    return $self->{REPORT};
  }
  else
  {
    return [];
  }
}

# Date of comment: 2004-11-22 12:05:21
# ####################################################################################################
# # Master_SetFile
# # Sets the file reference of the master configuration
# # $_[0] CTRL object
# # $_[1] File
# # Returns nothing
# ####################################################################################################
# sub Master_SetFile
# {
#   my  ($self, $file)  = @_;
#   $self->{MASTER}->{FILE} = $file;
# }
#
# ####################################################################################################
# # Master_GetFile
# # Returns the name of the file that carries the master configuration
# # $_[0] CTRL object
# # Returns the name of the file that carries the master configuration
# ####################################################################################################
# sub Master_GetFile
# {
#   my  ($self) = @_;
#   if(defined($self->{MASTER}->{FILE}))
#   {
#     return $self->{MASTER}->{FILE};
#   }
#   else
#   {
#     return "";
#   }
# }

####################################################################################################
# Master_SetRetValSize
# Sets the master return value buffer size
# $_[0] CTRL object
# $_[1] Size of buffer
# Returns nothing
####################################################################################################
sub Master_SetRetValSize
{
  my  ($self, $size)  = @_;
  $self->{MASTER}->{MAXRETVALSIZE} = $size;
}

####################################################################################################
# Master_GetRetValSize
# Returns the master return value buffer size
# $_[0] CTRL object
# Returns the master return value buffer size
####################################################################################################
sub Master_GetRetValSize
{
  my  ($self) = @_;
  if(defined($self->{MASTER}->{MAXRETVALSIZE}))
  {
    return $self->{MASTER}->{MAXRETVALSIZE};
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# SetSizeOfArgBuf
# Sets the size of the argument buffer
# $_[0] CTRL object
# $_[1] Size of buffer
# Returns nothing
####################################################################################################
sub SetSizeOfArgBuf
{
  my  ($self, $size)  = @_;

  if($size > 255)
  {
    $self->{RESOURCES}->{SIZE_ARGUMENTS} = 255;
    return 0;
  }
  else
  {
    $self->{RESOURCES}->{SIZE_ARGUMENTS} = $size;
    return 1;
  }
}

####################################################################################################
# GetSizeOfArgBuf
# Returns the size od the argument buffer
# $_[0] CTRL object
# Returns the size od the argument buffer
####################################################################################################
sub GetSizeOfArgBuf
{
  my  ($self) = @_;
  if(defined($self->{RESOURCES}->{SIZE_ARGUMENTS}))
  {
    return $self->{RESOURCES}->{SIZE_ARGUMENTS};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetSizeOfRetValBuf
# Sets the size of the return value buffer
# $_[0] CTRL object
# $_[1] Size of buffer
# Returns the folloqing results:
#   0 - Everything went fine
#   1 - Size was bigger than 255 Bytes, was limited automatically
####################################################################################################
sub SetSizeOfRetValBuf
{
  my  ($self, $size)  = @_;

  if($size > 255)
  {
    $self->{RESOURCES}->{SIZE_RETVAL} = 255;
    return 1;
  }
  else
  {
    $self->{RESOURCES}->{SIZE_RETVAL} = $size;
    return 0;
  }
}

####################################################################################################
# GetSizeOfRetValBuf
# Returns the size of the return value buffer
# $_[0] CTRL object
# Returns the size of the return value buffer
####################################################################################################
sub GetSizeOfRetValBuf
{
  my  ($self) = @_;
  if(defined($self->{RESOURCES}->{SIZE_RETVAL}))
  {
    return $self->{RESOURCES}->{SIZE_RETVAL};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# AddTestByID
# Adds a test by it's ID to the ctrl list
# $_[0] CTRL object
# $_[1] ID
# $_[2] Name of test
# Returns 0 if everything went fine, if the id exists already, 1 will be returned
####################################################################################################
sub AddTestByID
{
  my  ($self, $id, $name) = @_;
  if(defined($self->{CTLR}->{NUMBERS}->{TESTBYID}->{$id}))
  {
    return 1;
  }
  else
  {
    $self->{CTLR}->{NUMBERS}->{TESTBYID}->{$id} = $name;
    return 0;
  }
}

####################################################################################################
# GetTestByIDList
# Returns the list of all test by their ID
# $_[0] CTRL object
# Returns the list of all test by their ID
####################################################################################################
sub GetTestByIDList
{
  my  ($self) = @_;
  if(defined($self->{CTLR}->{NUMBERS}->{TESTBYID}))
  {
    return $self->{CTLR}->{NUMBERS}->{TESTBYID};
  }
  else
  {
    return {};
  }

}

####################################################################################################
# GetTestByID
# Returns the name of the test that accords to given ID
# $_[0] CTRL object
# $_[1] ID
# Returns the name of the test that accords to given ID
# Returns an empty string if the ID isn't found
####################################################################################################
# Date of comment: 2005-04-26 13:19:27
# sub GetTestByID
# {
#   my  ($self, $id)  = @_;
#   if(defined($self->{CTRL}->{NUMBERS}->{$id}))
#   {
#     return $self->{CTRL}->{NUMBERS}->{$id};
#   }
#   else
#   {
#     return "";
#   }
# }


####################################################################################################
# GetMaxID
# Returns the maximum test ID
# $_[0] CTRL object
# Returns the maximum test ID
####################################################################################################
sub GetMaxID
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{TESTIDMAX}))
  {
    return $self->{CTRL}->{NUMBERS}->{TESTIDMAX};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetMaxID
# Sets the maximum test ID
# $_[0] CTRL object
# $_[1] Number
# Returns nothing
####################################################################################################
sub SetMaxID
{
  my  ($self, $max) = @_;
  $self->{CTRL}->{NUMBERS}->{TESTIDMAX} = $max;
}

####################################################################################################
# IncMaxID
# Increments the maximum test ID
# $_[0] CTRL object
# Returns the maximum test ID, in error case -1
####################################################################################################
sub IncMaxID
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{TESTIDMAX}))
  {
    $self->{CTRL}->{NUMBERS}->{TESTIDMAX}++;
    return $self->{CTRL}->{NUMBERS}->{TESTIDMAX};
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# AddLock
# Given a certain test, one or many other test(s) will be added to it's locking list
# $_[0] CTRL object
# $_[1] Name of test that the others test will be adde to
# $_[2] Test that shall be locked for this test
# Returns 0 if everything went fine, else 1
####################################################################################################
sub AddLock
{
  my  ($self, $name, $lock) = @_;
  my  $loop;

  $self->{LOCKLIST}->{$name}->{$lock} = '';
  return 0;
}

####################################################################################################
# GetLockList
# Returns all keys of tests in the locking list
# $_[0] CTRL object
# Returns all keys of tests in the locking list
####################################################################################################
sub GetLockList
{
  my  ($self) = @_;
  if(defined($self->{LOCKLIST}))
  {
    return $self->{LOCKLIST};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# GetLocksForTest
# Returns all tests that are locked for a specific test
# $_[0] CTRL object
# $_[1] Name of the test that shall returns it's locks
# Returns all tests that are locked for a specific test
####################################################################################################
sub GetLocksForTest
{
  my  ($self, $name)  = @_;
  if(defined($self->{LOCKLIST}->{$name}))
  {
    return $self->{LOCKLIST}->{$name};
  }
  else
  {
    return {};
  }
}


####################################################################################################
# AddTestTrash
#   Add the test to the list of not configurable tests
# $_[0] CTRL object
# $_[1] Test to add
####################################################################################################
sub AddTestTrash
{
  my  ($self, $test)  = @_;
  push @{$self->{TRASH}}, $test;
}

####################################################################################################
# GetTrash
#   Returns the lists of all tests that aren't cofigurable properly
# $_[0] CTRL object
####################################################################################################
sub GetTrash
{
  my  ($self) = @_;
  if(defined($self->{TRASH}))
  {
    return $self->{TRASH};
  }
  else
  {
    return [];
  }
}

####################################################################################################
# CntTrash
#   Returns the number of tests that were not configured properly
# $_[0] CTRL object
####################################################################################################
sub CntTrash
{
  my  ($self)  = @_;
  if(defined($self->{TRASH}))
  {
    return scalar @{$self->{TRASH}};
  }
  else
  {
    return 0;
  }
}


####################################################################################################
# AddTest2DCfg
#   Adds a test to the list of tests that are configured twice or more
# $_[0] CTRL object
# $_[1] Name of test
####################################################################################################
sub AddTest2DCfg
{
  my  ($self, $test)  = @_;
  push @{$self->{ERROR}->{DOUBLECONFIG}}, $test;
}

####################################################################################################
# GetDCfg
# Returns the list of double configured tests
# $_[0] CTRL object
####################################################################################################
sub GetDCfg
{
  my  ($self) = @_;
  return $self->{ERROR}->{DOUBLECONFIG};
}

####################################################################################################
# CntDCfg
#   Returns the number of tests that were configured  multiple
# $_[0] CTRL object
####################################################################################################
sub CntDCfg
{
  my  ($self)  = @_;
  return $#{$self->{ERROR}->{DOUBLECONFIG}} + 1;
}


####################################################################################################
# AddTest
#   Adds a  test to the list of all lists
# $_[0] CTRL object
# $_[1] Test object
####################################################################################################
sub AddTest
{
  my  ($self, $test) = @_;
  push  @{$self->{TESTLIST}}, $test;
}

####################################################################################################
# GetTest
#   Returns the test with given index
# $_[0] CTRL object
# $_[1] index
####################################################################################################
sub GetTest
{
  my  ($self, $index) = @_;

  if($#{$self->{TESTLIST}} < 0)
  {
    return 0;
  }
  else
  {
    return @{$self->{TESTLIST}}[$index];
  }
}

####################################################################################################
# GetTestList
# $_[0] CTRL object
####################################################################################################
sub GetTestList
{
  my  ($self) = @_;
  return $self->{TESTLIST};
}

####################################################################################################
# GetNumTest
#   Returns the number of test in the TESTLIST, i.e. tests, that are configured properly
# $_[0] CTRL object
####################################################################################################
sub GetNumTest
{
  my  ($self) = @_;
#  return $#{$self->{TESTLIST}} + 1;
  return $#{$self->{TESTLIST}};  # minus one, because the default test must not be counted
}

####################################################################################################
# GetNumLegacyTest
#   Returns the number of test with use case "Legacy"
# $_[0] CTRL object
####################################################################################################
sub GetNumLegacyTest
{
  my  ($self) = @_;
  return $self->{NUM_LEGACY};
}

####################################################################################################
# GetNumNormalTest
#   Returns the number of test with use case "Normal"
# $_[0] CTRL object
####################################################################################################
sub GetNumNormalTest
{
  my  ($self) = @_;
  return $self->{NUM_NORMAL};
}


####################################################################################################
# GetTestByName
#   Searches for a test with the given name and returns it
# $_[0] CTRL object
# $_[1] Name
#
# Return values:
#   - Pointer to test hash if test was found
#   - 0 is there are no tests at all
#   - -1  if there are tests but the searched one was not found
####################################################################################################
sub GetTestByName
{
  my  ($self, $name)  = @_;
  my  $loop;

  if($#{$self->{TESTLIST}} >= 0)
  {
    foreach $loop (@{$self->{TESTLIST}})
    {
      if($loop->{NAME} eq $name)
      {
        return $loop;
      }
    }
  }
  return undef;
}

####################################################################################################
# GetTestByID
#   Searches for a test with the given ID and returns it
# $_[0] CTRL object
# $_[1] ID
#
# Return values:
#   - Pointer to test hash if test was found
#   - 0 is there are no tests at all
#   - -1  if there are tests but the searched one was not found
####################################################################################################
# Date of comment: 2005-04-26 13:19:41
# sub GetTestByID
# {
#   my  ($self, $name)  = @_;
#   my  $loop;
#   if($#{$self->{TESTLIST}} >= 0)
#   {
#     foreach $loop (@{$self->{TESTLIST}})
#     {
#       if($loop->{ID} eq $name)
#       {
#         return $loop;
#       }
#     }
#   }
#   return undef;
# }

####################################################################################################
# ExistsTestName
#   Checks whether a test with the given name  exists already
# $_[0] CTRL object
# $_[1] name
####################################################################################################
sub ExistsTestName
{
  my  ($self, $name)  = @_;
  my  $loop;

  if($#{$self->{TESTLIST}} >= 0)
  {
    foreach $loop (@{$self->{TESTLIST}})
    {
      if($loop->{NAME} eq $name)
      {
        return 1;
      }
    }
  }
  return 0;
}


####################################################################################################
# ExistsTestId
#   Checks whether a test with the given ID exists already
# $_[0] CTRL object
# $_[1] ID
####################################################################################################
sub ExistsTestId
{
  my  ($self, $id)  = @_;
  my  $loop;

  if($#{$self->{TESTLIST}} >= 0)
  {
    foreach $loop (@{$self->{TESTLIST}})
    {
      if($loop->{ID} eq $id)
      {
        return 1;
      }
    }
  }
  return 0;
}


####################################################################################################
# AddMissLck
#   Adds a missing lock to a test in the ctrl area
# $_[0] CTRL object
# $_[1] Name of the test that is missing a lock
# $_[2] Name of the test that should actually be locked
####################################################################################################
sub AddMissLck
{
  my  ($self, $test, $mislock) = @_;

  if(!exists($self->{MISSING}->{LOCKS}->{$test}))
  {
    $self->{MISSING}->{LOCKS}->{$test} = ();
  }
  push @{$self->{MISSING}->{LOCKS}->{$test}}, $mislock;
}

####################################################################################################
# GetMissLcks
#   Returns the list of Miss locks for a specific test
# $_[0] CTRL object
# $_[1] Name of the test that is Miss a lock
####################################################################################################
sub GetMissLcks
{
  my  ($self, $test) = @_;

  if(!exists($self->{MISSING}->{LOCKS}->{$test}))
  {
    return [];
  }
  else
  {
    return $self->{MISSING}->{LOCKS}->{$test};
  }
}

####################################################################################################
# CntMissLck
#   Returns the number of entries of missing locks for a specific test
# $_[0] CTRL object
# $_[1] Name of test
####################################################################################################
sub CntMissLck
{
  my  ($self, $test)  = @_;
  if(!exists($self->{MISSING}->{LOCKS}->{$test}))
  {
    return 0;
  }
  else
  {
    return $#{$self->{MISSING}->{LOCKS}->{$test}} + 1;
  }
}


####################################################################################################
# AddWrngLckRef
#   Adds a test to the error list, that has a faulty reffered lock test
# $_[0] CTRL object
# $_[1] Name of the test that has the faulty ref
# $_[2] Name of the test that was referenced
####################################################################################################
sub AddWrngLckRef
{
  my  ($self, $test, $mislock) = @_;

  if(!exists($self->{ERROR}->{WRONG_LOCKREF}->{$test}))
  {
    $self->{ERROR}->{WRONG_LOCKREF}->{$test} = ();
  }
  push @{$self->{ERROR}->{WRONG_LOCKREF}->{$test}}, $mislock;
}

####################################################################################################
# GetWrngLckRefs
#   Returns the list of Miss locks for a specific test
# $_[0] CTRL object
# $_[1] Name of the test that is Miss a lock
####################################################################################################
sub GetWrngLckRefs
{
  my  ($self, $test) = @_;

  if(!exists($self->{ERROR}->{WRONG_LOCKREF}->{$test}))
  {
    return [];
  }
  else
  {
    return $self->{ERROR}->{WRONG_LOCKREF}->{$test};
  }
}

####################################################################################################
# CntWrngLckRefs
#   Returns the number of entries of missing locks for a specific test
# $_[0] CTRL object
# $_[1] Name of test
####################################################################################################
sub CntWrngLckRefs
{
  my  ($self, $test)  = @_;
  if(!exists($self->{ERROR}->{WRONG_LOCKREF}->{$test}))
  {
    return 0;
  }
  else
  {
    return $#{$self->{ERROR}->{WRONG_LOCKREF}->{$test}} + 1;
  }
}




####################################################################################################
# AddMissNumArg
#   Adds a test to the list of tests that are missing the number of arguments
# $_[0] CTRL object
# $_[1] Name of the test that is missing the number
####################################################################################################
sub AddMissNumArg
{
  my  ($self, $test) = @_;

  push @{$self->{MISSING}->{NUMARG}}, $test;
}

####################################################################################################
# GetMissNumArgs
#   Returns the list of tests that are missing the number of arguments
# $_[0] CTRL object
####################################################################################################
sub GetMissNumArgs
{
  my  ($self) = @_;

  return $self->{MISSING}->{NUMARG};
}

####################################################################################################
# CntMissNumArg
#   Returns the number of tests that are missing the number of arguments
# $_[0] CTRL object
####################################################################################################
sub CntMissNumArg
{
  my  ($self)  = @_;
  return $#{$self->{MISSING}->{NUMARG}} + 1;
}

####################################################################################################
# AddMissNumRetVal
#   Adds a test to the list of tests that are missing the number of return values
# $_[0] CTRL object
# $_[1] Name of the test that is missing the number
####################################################################################################
sub AddMissNumRetVal
{
  my  ($self, $test) = @_;

  push @{$self->{MISSING}->{NUMRETVAL}}, $test;
}

####################################################################################################
# GetMissNumRetVals
#   Returns the list of tests that are missing the number of arguments
# $_[0] CTRL object
####################################################################################################
sub GetMissNumRetVals
{
  my  ($self) = @_;

  return $self->{MISSING}->{NUMRETVAL};
}

####################################################################################################
# CntMissNumRetVal
#   Returns the number of tests that are missing the number of return values
# $_[0] CTRL object
####################################################################################################
sub CntMissNumRetVal
{
  my  ($self)  = @_;
  return $#{$self->{MISSING}->{NUMRETVAL}} + 1;
}

####################################################################################################
# AddMissRetValSize
#   Adds a test to the list of tests that are missing the number of return values
# $_[0] CTRL object
# $_[1] Name of the test that is missing the number
####################################################################################################
sub AddMissRetValSize
{
  my  ($self, $test) = @_;

  push @{$self->{MISSING}->{RETVALSIZE}}, $test;
}

####################################################################################################
# GetMissRetValSize
#   Returns the list of tests that are missing the number of arguments
# $_[0] CTRL object
####################################################################################################
sub GetMissRetValSize
{
  my  ($self) = @_;

  return $self->{MISSING}->{RETVALSIZE};
}

####################################################################################################
# CntMissRetValSize
#   Returns the number of tests that are missing the number of return values
# $_[0] CTRL object
####################################################################################################
sub CntMissRetValSize
{
  my  ($self)  = @_;
  return $#{$self->{MISSING}->{RETVALSIZE}} + 1;
}



####################################################################################################
# AddMissEnvCond
#   Adds a test to the list of tests that are missing a environment condition
# $_[0] CTRL object
# $_[1] Name of the test that is missing the number
####################################################################################################
sub AddMissEnvCond
{
  my  ($self, $test) = @_;

  push @{$self->{MISSING}->{ENVCOND}}, $test;
}

####################################################################################################
# GetMissEnvConds
#   Returns the list of tests that are missing the environment condition
# $_[0] CTRL object
####################################################################################################
sub GetMissEnvConds
{
  my  ($self) = @_;

  return $self->{MISSING}->{ENVCOND};
}

####################################################################################################
# CntMissEnvCond
#   Returns the number of tests that are missing the number of return values
# $_[0] CTRL object
####################################################################################################
sub CntMissEnvCond
{
  my  ($self)  = @_;
  return $#{$self->{MISSING}->{ENVCOND}} + 1;
}







####################################################################################################
# AddMissEnvCondUpLim
#   Adds a test to the list of tests that are missing an upper limit for the environment condition
# $_[0] CTRL object
# $_[1] Name of the test that is missing the upper limit
####################################################################################################
sub AddMissEnvCondUpLim
{
  my  ($self, $test) = @_;

  push @{$self->{MISSING}->{ENVCONDUPLIM}}, $test->{NAME};
}

####################################################################################################
# GetMissEnvCondsUpLim
#   Returns the list of tests that are missing the environment condition
# $_[0] CTRL object
####################################################################################################
sub GetMissEnvCondsUpLim
{
  my  ($self) = @_;

  return $self->{MISSING}->{ENVCONDUPLIM};
}

####################################################################################################
# CntMissEnvCondUpLim
#   Returns the number of tests that are missing the number of return values
# $_[0] CTRL object
####################################################################################################
sub CntMissEnvCondUpLim
{
  my  ($self)  = @_;
  return $#{$self->{MISSING}->{ENVCONDUPLIM}} + 1;
}




####################################################################################################
# AddMissEnvCondLowLim
#   Adds a test to the list of tests that are missing an lower limit for the environment condition
# $_[0] CTRL object
# $_[1] Name of the test that is missing the lower limit
####################################################################################################
sub AddMissEnvCondLowLim
{
  my  ($self, $test) = @_;

  push @{$self->{MISSING}->{ENVCONDLOWLIM}}, $test->{NAME};
}

####################################################################################################
# GetMissEnvCondsLowLim
#   Returns the list of tests that are missing the environment condition
# $_[0] CTRL object
####################################################################################################
sub GetMissEnvCondsLowLim
{
  my  ($self) = @_;

  return $self->{MISSING}->{ENVCONDLOWLIM};
}

####################################################################################################
# CntMissEnvCondLowLim
#   Returns the number of tests that are missing the number of return values
# $_[0] CTRL object
####################################################################################################
sub CntMissEnvCondLowLim
{
  my  ($self)  = @_;
  return $#{$self->{MISSING}->{ENVCONDLOWLIM}} + 1;
}


####################################################################################################
# AddTest2NotCfg
#   Adds a test to the list of tests that are not configured
# $_[0] CTRL object
# $_[1] Name of test
####################################################################################################
sub AddTest2NotCfg
{
  my  ($self, $test)  = @_;
  push @{$self->{ERROR}->{NOTCONFIG}}, $test;
}

####################################################################################################
# GetNotCfg
# Returns the list of not configured tests
# $_[0] CTRL object
####################################################################################################
sub GetNotCfg
{
  my  ($self) = @_;
  return $self->{ERROR}->{NOTCONFIG};
}

####################################################################################################
# CntNotCfg
#   Returns the number of tests that were not configured
# $_[0] CTRL object
####################################################################################################
sub CntNotCfg
{
  my  ($self)  = @_;
  return $#{$self->{ERROR}->{NOTCONFIG}} + 1;
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}
