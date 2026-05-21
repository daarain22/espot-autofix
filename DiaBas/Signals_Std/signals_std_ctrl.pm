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

package signals_ctrl;
use strict;

# "Register" all submodules.
# All modules listed below were formerly included in signals_std_ctrl and have been transfered
# to new modules to reduce the size of signals_std_ctrl
# Externally, nothing changes as the interfaces of signals_std_ctrl remained the same
BEGIN
{
  our @ISA=qw(
              signals_std_ctrl_sub_allsignal
              signals_std_ctrl_sub_pid
              signals_std_ctrl_sub_stdsignal
              signals_std_ctrl_sub_bcsignal
              signals_std_ctrl_sub_switchoff
              signals_std_ctrl_sub_uid
              signals_std_ctrl_sub_virtual
              signals_std_ctrl_sub_array
              signals_std_ctrl_sub
              signals_std_ctrl_generalsettings
			  signals_std_ctrl_sub_fidsignal
             );
}


####################################################################################################
# Initialization of "signals_ctrl"
####################################################################################################
sub New
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                SETTINGS  =>
                {
                  SUPPORTPRIO     =>  0,
                  OBD             =>  {
                                        SUPPORTRELATIVEADDRESSING =>  0,
                                      },
                  FORCEPAVASTIMPORT =>  0,
                  USEOPTIMISEDCONV  =>  0,
                  CALIBRATIONMODE   =>  0,
                  PUSH2MEMLAY       =>  0,
                },
                FREEZECONFIG   =>   {
                                      OBJECT    =>  undef,
                                      ISFREEZE  =>  0,
                                    },
                ISOCONF         =>  {
                                      PRESENCE        =>  0,
                                      OBJECT          =>  undef,
                                      SUPPORTSIGNALS  =>  [],
                                    },
                UID       =>  {
                                SIGNALLIST  =>  {},
                                UIDLIST     =>  {},
                                FAULTY      =>  {},
                                MISSING     =>  {},
                                MINUID      =>  undef,
                                MAXUID      =>  undef,
                                USEUID      =>  undef,
                                FILENAME    =>  undef,
                              },

                CTRL      =>  {
                                PAVASTIMPORT    =>  [],
                                MESSAGES        =>  {
                                                      UNUSED    =>  [],
                                                      USED      =>  {},
                                                    },
                                IMPLEMENTATIONS =>  {
                                                      UNUSED    =>  [],
                                                      USED      =>  {},
                                                    },
                                NUMBERS         =>  {
                                                      SIGNUMEXT     =>  {
                                                                          USED    =>  {},
                                                                          UNUSED  =>  {},
                                                                          MAXUSED =>  -1,
                                                                        },
                                                      PID           =>  {
                                                                          USED          =>  {},
                                                                          UNUSED        =>  [],
                                                                          LENGTHBYCONF  =>  0,
                                                                          LENGTH        =>  0,
                                                                          LENGTHBYCALC  =>  0,
                                                                          ADJBYCONF     =>  0,
                                                                          WARNINGS      =>  [],
                                                                          DOREPORT      =>  0,
                                                                          CONFREQUEST   =>  undef,
                                                                        },
                                                      POSTFIXES     =>  {},
                                                    },
                                EXT_DECL        =>  [],
                                SWITCHES        =>  {
                                                      SIGNUMCONV  =>  {
                                                                        INT2EXT =>  undef,
                                                                        EXT2INT =>  undef,
                                                                      },
                                                    },
                                PRIOLIST        =>  undef,

                                COMMONMESSAGES  =>  [],
                                DATE            =>  undef,
                                TIME            =>  undef,
                                SWITCHOFF       =>  {
                                                      SIGNALLIST      =>  {},
                                                      SIGNALNOTFOUND  =>  {},
                                                      WARNINGS        =>  [],
                                                      USAGE           =>  undef,
                                                      CONFFILE        =>  undef,
                                                      NUMBERS         =>  {
                                                                            OFF =>  0,
                                                                          },
                                                    },
                              },
                  MCSPSIGNALS           =>  {
                                              SOURCES =>  {},
                                            },
                  FILLSIGNALS           =>  {
                                              BYNAME    =>  {},
                                              BYLENGTH  =>  {},
                                            },
                  SIGNALS               =>  {
                                              BYLABEL =>  {},
                                            },

                  CONVERSIONS           =>  {
                                              ALL             =>  undef,
                                              UNUSED          =>  [],
                                              INDICES         =>  {
                                                                    MAX         =>  -1,
                                                                    MAXLIN      =>  -1,
                                                                    MAXBIN      =>  -1,
                                                                    MAXLINAPPL  =>  -1,
                                                                    MAXBINAPPL  =>  -1,
                                                                  },
                                              CREATE          =>  {
                                                                    APPL      =>  {
                                                                                    LINEAR  =>  {},
                                                                                    BINARY  =>  {},
                                                                                  },
                                                                    NON_APPL  =>  {
                                                                                  LINEAR  =>  {},
                                                                                  BINARY  =>  {},
                                                                                  },
                                                                  },
                                              PHYS2INT        =>  undef,
                                              GENCOUNT        =>  0,
                                              LIST_EXT        =>  {},
                                              UNUSED          =>  [],
                                              INFOMULTI       =>  {},
                                            },
                  EXPORT                =>  undef,
                  DEBUG                 =>  undef,
                  ERRORS                =>  [],
                  REPORT                =>  {
                                              CM_DIFF =>  [],
                                            },
                  FIRING_ORDER	        =>  undef,
                @_,
               };
    return bless $self, $class;
}

####################################################################################################
# StoreFreezeConf
# Stores the freeze configuration
# $_[0] CTRL object
# $_[1] Pointer to freeze configuration
# Returns nothing
####################################################################################################
sub StoreFreezeConf
{
  my  ($self, $freezeConfig)  = @_;
  if(defined($freezeConfig))
  {
    $self->{FREEZECONFIG}{OBJECT}   = $freezeConfig;
    $self->{FREEZECONFIG}{ISFREEZE} = 1;
  }
  else
  {
    $self->{FREEZECONFIG}{ISFREEZE} = 0;
  }
}

####################################################################################################
# IsFreezeConf
# Returns if a freeze configuration is present
# $_[0] CTRL object
# Returns:
#   1:  Freeze configuration is present
#   0:  No freeze configuration
####################################################################################################
sub IsFreezeConf
{
  my  ($self)  = @_;
  return $self->{FREEZECONFIG}{ISFREEZE};
}

####################################################################################################
# GetFreezeConf
# Returns the freeze configuration
# $_[0] CTRL object
# Returns the freeze configuration
####################################################################################################
sub GetFreezeConf
{
  my  ($self)  = @_;
  if(defined($self->{FREEZECONFIG}{OBJECT}))
  {
    return $self->{FREEZECONFIG}{OBJECT};
  }
  else
  {
    return undef;
  }
}



####################################################################################################
# AddError
# Stores an error message for later error reporting
# $_[0] CTRL object
# $_[1] Error string
# Returns nothing
####################################################################################################
sub AddError
{
  my  ($self, $error) = @_;
  if(defined($error))
  {
    push @{$self->{ERRORS}}, $error;
  }
}
####################################################################################################
# GetErrorNumber
# Returns the number of stored errors
# $_[0] CTRL object
# Returns the number of stored errors
# Returns nothingd
####################################################################################################
sub GetErrorNumber
{
  my  ($self) = @_;
  if(defined($self->{ERRORS}))
  {
    return scalar(@{$self->{ERRORS}});
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# GetErrorList
# Returns the list of all error messages
# $_[0] CTRL object
#
# Returns the pointer to the array containing all error messages
####################################################################################################
sub GetErrorList
{
  my  ($self) = @_;
  if(defined($self->{ERRORS}))
  {
    return $self->{ERRORS};
  }
  else
  {
    return [];
  }
}



####################################################################################################
# CompressConv
# Compresses all conversions
# $_[0] CTRL object
# Returns nothing
####################################################################################################
sub CompressConv
{
  my  ($self) = @_;
  my  $loop;
  my  $loop1;
  my  $conv;
  my  $conv1;
  my  $newConv;
  my  $found;
  my  $fac;
  my  $norm;
  my  $ofs;
  my  $startpos;
  my  $length;
  my  $IdxCntLin      = 0;
  my  $IdxCntLin_F    = 0;
  my  $IdxCntBin      = 0;
  my  $IdxCntLinAppl  = 0;
  my  $IdxCntRealLinAppl  = 0;
  my  $IdxCntBinAppl  = 0;
  my  $genName;
  my  $indices;


  foreach $loop (sort keys %{$self->{CONVERSIONS}->{ALL}})
  {
    #conversion object is obtained
    $conv = $self->{CONVERSIONS}->{ALL}->{$loop};
    my  $compu_status = 0;
    my $used = $self->{CONVERSIONS}->{ALL}->{$loop}->{USED};

    if($conv->GetApplicable() == 1)
    {
        #To handle the compu method in the used signals
        foreach  my $sigName (sort keys %{$self->{ALLSIGNALS}->{USED}})
        {
            #signal object is obtained
            my $signal = $self->GetSignal($sigName);

           if(defined($self->{ALLSIGNALS}->{USED}->{$sigName}->{CONVERSIONS}))
            {

                if (($loop eq $signal->GetCMRef("DIA")) ||
                    ($loop eq $signal->GetCMRef("CAN")))
                    {
                        #used compu method found
                        $compu_status = 1;
                    }

            }
        }
    }

    if ($compu_status == 1)
    {
        $conv->SetApplicable("1");
    }
    else
    {
        $conv->SetApplicable("0");
    }


    if($conv->GetApplicable() == 1)
    {
      #Applicable conversion - just store it
      $conv->{REFEREDBY} = [$loop];
      $self->{CONVERSIONS}->{CREATE}->{APPL}->{$conv->GetType()}->{$loop} = $conv;
      if($conv->GetType() eq signals_constants->SIGNALS_CONVTYPE_LIN)
      {
        $self->{CONVERSIONS}->{CREATE}->{APPL}->{$conv->GetType()}->{$loop}->{INDEX} = $IdxCntLinAppl++;

      }
      else
      {
        $self->{CONVERSIONS}->{CREATE}->{APPL}->{$conv->GetType()}->{$loop}->{INDEX} = $IdxCntBinAppl++;
      }
    }
    else
    {
        # Non applicable conversion type
        # First check if this conversion type is used.
        if ($used == 1)
        {
            # The rest of the processing has to be done only if the compu method was used in the project
            if($conv->GetType() eq signals_constants->SIGNALS_CONVTYPE_LIN)
            {
              #Linear conversion
              $found = 0;
              foreach $loop1 (keys %{$self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR}})
              {
                    $conv1 = $self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR}->{$loop1};
                    if( $conv->GetFactor()==  $conv1->{FACTOR} and
                        $conv->GetNorm()  ==  $conv1->{NORM} and
                        $conv->GetOffset()==  $conv1->{OFFSET}
                      )
                    {
                      #Exactly the same conversion exists already... Store the reference
                      push @{$conv1->{REFEREDBY}}, $conv->GetName();
                      $found = 1;
                      last;
                    }
              }
              if($found == 0)
              {
                $genName = "SIGNALS_CM_GEN_" . $self->{CONVERSIONS}->{GENCOUNT}++;
                $newConv = signals_conversion->New(
                                                      FACTOR      =>  $conv->GetFactor(),
                                                      NORM        =>  $conv->GetNorm(),
                                                      OFFSET      =>  $conv->GetOffset(),
                                                      REALFACTOR  =>  $conv->GetRealFactor(),
                                                      INDEX       =>  $IdxCntLin++,
                                                      NAME        =>  $genName,
                                                      REFEREDBY   =>  [$conv->GetName()],
                                                      TYPE        =>  $conv->GetType(),
                                                      #Transfer the compatibility info...
                                                      COMPATIBILITY =>  $conv->{COMPATIBILITY},
                                                    );
                $self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR}->{$genName} = $newConv;
              }
            }
            elsif($conv->GetType() eq signals_constants->SIGNALS_CONVTYPE_REAL_LIN)
            {

              $found = 0;
              foreach $loop1 (keys %{$self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR_F}})
              {
                    $conv1 = $self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR_F}->{$loop1};
                    if( $conv->GetRealFactor()  ==  $conv1->{REALFACTOR} and
                        $conv->GetOffset()    ==  $conv1->{OFFSET}
                      )
                    {
                      #Exactly the same conversion exists already... Store the reference
                      push @{$conv1->{REFEREDBY}}, $conv->GetName();
                      $found = 1;
                      last;
                    }
              }
              if($found == 0)
              {
                $genName = "SIGNALS_CM_GEN_" . $self->{CONVERSIONS}->{GENCOUNT}++;
                $newConv = signals_conversion->New(
                                                      FACTOR      =>  $conv->GetFactor(),
                                                      NORM        =>  $conv->GetNorm(),
                                                      OFFSET      =>  $conv->GetOffset(),
                                                      REALFACTOR  =>  $conv->GetRealFactor(),
                                                      INDEX       =>  $IdxCntLin_F++,
                                                      NAME        =>  $genName,
                                                      REFEREDBY   =>  [$conv->GetName()],
                                                      TYPE        =>  $conv->GetType(),
                                                      #Transfer the compatibility info...
                                                      COMPATIBILITY =>  $conv->{COMPATIBILITY},
                                                  );
                $self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR_F}->{$genName} = $newConv;
              }
            }
            elsif($conv->GetType() eq signals_constants->SIGNALS_CONVTYPE_BIN)
            {
              #Binary conversion
              $found = 0;
              foreach $loop1 (keys %{$self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{BINARY}})
              {
                # the checks for used compu method is not done for Binary compu methods for now.
                $conv1 = $self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{BINARY}->{$loop1};
                if( $conv->GetStartPos()  ==  $conv1->{STARTPOS} and
                    $conv->GetLength()    ==  $conv1->{LENGTH}
                  )
                {
                  #Exactly the same conversion exists already... Store the reference
                  push @{$conv1->{REFEREDBY}}, $conv->GetName();
                  $found = 1;
                  last;
                }
              }
              if($found == 0)
              {
                $genName = "SIGNALS_CM_GEN_" . $self->{CONVERSIONS}->{GENCOUNT}++;
                $newConv = signals_conversion->New(
                                                    STARTPOS    =>  $conv->GetStartPos(),
                                                    LENGTH      =>  $conv->GetLength(),
                                                    INDEX       =>  $IdxCntBin++,
                                                    NAME        =>  $genName,
                                                    REFEREDBY   =>  [$conv->GetName()],
                                                    TYPE        =>  $conv->GetType(),
                                                  );
                $self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{BINARY}->{$genName} = $newConv;
              }
            }
            else
            {
              #Linear phys2int - no need to handle that one...
            }
        }
    }
  }
  #Store the maximum indices
  $indices = $self->{CONVERSIONS}->{INDICES};
  $indices->{MAXLIN}    = $IdxCntLin - 1;
  $indices->{MAXLIN_F}  = $indices->{MAXLIN} + $IdxCntLin_F;
  $indices->{MAXBIN}    = $indices->{MAXLIN_F} + $IdxCntBin;
  $indices->{MAXLINAPPL}= $indices->{MAXBIN} + $IdxCntLinAppl;
  $indices->{MAXBINAPPL}= $indices->{MAXLINAPPL} + $IdxCntBinAppl;
  $indices->{MAX}       = $indices->{MAXBINAPPL};
}



####################################################################################################
# SetDate
# Stores the actual date that is given per parameter
# $_[0] CTRL object
# $_[1] Date
# Returns nothing
####################################################################################################
sub SetDate
{
  my  ($self, $date)  = @_;
  if(defined($date))
  {
    $self->{CTRL}->{DATE} = $date;
  }
  else
  {
    $self->{CTRL}->{DATE} = "yy.mm.dd";
  }
}

####################################################################################################
# GetDate
# Return the date that is stored
# $_[0] CTRL object
# Return the date that is stored
####################################################################################################
sub GetDate
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{DATE}))
  {
    return $self->{CTRL}->{DATE};
  }
  else
  {
    return "yy.mm.dd";
  }
}

####################################################################################################
# SetTime
# Stores the actual Time that is given per parameter
# $_[0] CTRL object
# $_[1] Time
# Returns nothing
####################################################################################################
sub SetTime
{
  my  ($self, $Time)  = @_;
  if(defined($Time))
  {
    $self->{CTRL}->{TIME} = $Time;
  }
  else
  {
    $self->{CTRL}->{TIME} = "hh::mm::ss";
  }
}

####################################################################################################
# GetTime
# Return the Time that is stored
# $_[0] CTRL object
# Return the Time that is stored
####################################################################################################
sub GetTime
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{TIME}))
  {
    return $self->{CTRL}->{TIME};
  }
  else
  {
    return "hh::mm::ss";
  }
}

####################################################################################################
# SetDebug
# Sets the debug flag
# $_[0] CTRL object
# $_[1] Debug flag
# Returns nothing
####################################################################################################
sub SetDebug
{
  my  ($self, $debug) = @_;
  $self->{DEBUG}  = $debug;
}

####################################################################################################
# GetDebug
# Returns the debug flag
# $_[0] CTRL object
# Returns the debug flag or 0 if not defined
####################################################################################################
sub GetDebug
{
  my  ($self) = @_;
  if(defined($self->{DEBUG}))
  {
    return $self->{DEBUG};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetPrioFilter
# Sets the priofilter flag
# $_[0] CTRL object
# $_[1] MasterFiles flag
# Returns nothing
####################################################################################################
sub SetPrioFilter
{
  my  ($self, $prio_filter) = @_;
  $self->{PRIO_FILTER}  = $prio_filter;
}

####################################################################################################
# GetPrioFilter
# Returns the priofilter flag
# $_[0] CTRL object
# Returns the debug flag or 0 if not defined
####################################################################################################
sub GetPrioFilter
{
  my  ($self) = @_;
  if(defined($self->{PRIO_FILTER}))
  {
    return $self->{PRIO_FILTER};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# AddMessage
#   Adds a message to the ctrl list.
# $_[0] CTRL object
# $_[1] Message
#   Returns nothing
####################################################################################################
sub AddMessage
{
  my  ($self, $mess)  = @_;
  if(!exists($self->{CTRL}->{COMMONMESSAGES}))
  {
    $self->{CTRL}->{COMMONMESSAGES} = [];
  }
  push @{$self->{CTRL}->{COMMONMESSAGES}}, $mess;
}

####################################################################################################
# GetMessages
#   Returns the array that contains all messages
# $_[0] CTRL object
#   Returns the array that contains all messages  (or an empty array if not available)
####################################################################################################
sub GetMessages
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{COMMONMESSAGES}))
  {
    return $self->{CTRL}->{COMMONMESSAGES};
  }
  else
  {
    return [];
  }
}

####################################################################################################
# MapPrio
#   Maps verbal priorities to their numeric expressions
# $_[0] Priority
# Returns the numeric value of a verbal priority or the given value if the priority is
# already numeric
####################################################################################################
sub MapPrio
{
  my  ($prio) = @_;
  if(!exists(signals_constants->SIGNALS_PRIOMAP->{uc($prio)}))
  {
    return $prio;
  }
  else
  {
    return signals_constants->SIGNALS_PRIOMAP->{uc($prio)};
  }
}


####################################################################################################
# AddSysConstValue
# This sub function adds a system constant, its value and File reference in a hash
# $_[0] CTRL object
# $_[1] Pointer to hash with system constant information
#   Return values:
#   0 - Error
#   1 - Valid value
####################################################################################################
sub AddSysConstValue
{
    my  ($self, $systemConstHash)  = @_;

    #Check for validity of the system constant hash
    if(
        defined($systemConstHash->{SIGNALS_SYSCONST_NAME}->{content}) and
        $systemConstHash->{SIGNALS_SYSCONST_NAME}->{content} ne "" and
        defined($systemConstHash->{SIGNALS_SYSCONST_VALUE}->{content})
      )
    {
      $self->{CTRL}->{SYSTEM_CONSTANT_LIST}->{$systemConstHash->{SIGNALS_SYSCONST_NAME}->{content}} =
      {
        NAME    =>  $systemConstHash->{SIGNALS_SYSCONST_NAME}->{content},
        VALUE   =>  $systemConstHash->{SIGNALS_SYSCONST_VALUE}->{content},
        FILEREF =>  $systemConstHash->{FileRef}
      };
       return 1;
    }
    else
    {
       return 0;
    }
}

####################################################################################################
# SetSignalsFeature
# This sub function add the feature to the signals based on configuration
# $_[0] CTRL object
# $_[1] Name of the feature
# $_[2] Value

####################################################################################################

sub SetSignalsFeature
{
    my ($self,$featurename,$value,$desc) = @_;

    $self->{CTRL}->{SIGNALS_FEATURE_LIST}->{$featurename} =
      {
         DESC    =>  $desc,
         VALUE   =>  $value
      };
	 push @{$self->{CTRL}->{SIGNALS_FEATURE_LIST}->{FEATURE_LIST}},$featurename;
}
####################################################################################################
# GetSignalsFeature
# This sub function returns whether a feature is enabled or not .
# $_[0] CTRL object
# $_[1] Name of the feature
#   Return values:
#   0 - Feature is disabled
#   Valid value
####################################################################################################
sub GetSignalsFeature
{
  my  ($self,$SignalsFeature)  = @_;

  if(defined($self->{CTRL}->{SIGNALS_FEATURE_LIST}->{$SignalsFeature}))
  {
    return $self->{CTRL}->{SIGNALS_FEATURE_LIST}->{$SignalsFeature}->{VALUE};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetSignalsFeatureList
# This sub function returns a list of features configured .
# $_[0] CTRL object
#
#   Return values:
#   0 - Feature is disabled
#   List of features
####################################################################################################
sub GetSignalsFeatureList
{
  my  ($self)  = @_;

  if(defined($self->{CTRL}->{SIGNALS_FEATURE_LIST}))
  {
    return $self->{CTRL}->{SIGNALS_FEATURE_LIST}->{FEATURE_LIST};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetSignalsFeatureDesc
# This sub function returns description of a feature
# $_[0] CTRL object
# $_[1] Name of the feature
#   Return values:
#   0 - Feature is disabled
#   Valid Description of the feature
####################################################################################################
sub GetSignalsFeatureDesc
{
  my  ($self,$SignalsFeature)  = @_;

  if(defined($self->{CTRL}->{SIGNALS_FEATURE_LIST}->{$SignalsFeature}))
  {
    return $self->{CTRL}->{SIGNALS_FEATURE_LIST}->{$SignalsFeature}->{DESC};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetSysConstValue
# This sub function can be used to get the value of the system constant from the hash created by
# AddSysConstValue function
#
# $_[0] CTRL object
#
#
####################################################################################################

sub GetSysConstValue
{
  my  ($self,$SysConstName)  = @_;

  if(defined($self->{CTRL}->{SYSTEM_CONSTANT_LIST}->{$SysConstName}))
  {
    return $self->{CTRL}->{SYSTEM_CONSTANT_LIST}->{$SysConstName}->{VALUE};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# AddPrio
#   Adds priority of a file to a list
# $_[0] CTRL object
# $_[1] Pointer to hash with priority information
#   Return values:
#   0 - everything went fine
#   1 - Prio information for this file exists already
#   2 - There was no prio information given in the config hash
#   3 - Another file with the same priority exists already
####################################################################################################
sub AddPrio
{
  my  ($self, $prioHash)  = @_;
  my  $loop;
  my  $prio;
  my  $return = 0;


  if($self->GetSupportPrio() == 0)
  {
    #Manual override in case the prio mechanism isn't supported at all...
    $prioHash->{SIGNALS_PRIORITY_VALUE}->{content} = "LOW";
  }

  if(defined($self->{CTRL}->{PRIOLIST}->{$prioHash->{FileRef}}))
  {
    #Prio information for this file exists already, should actually not happen...
    return 1;
  }
  else
  {
    #Read prio value and check for valid ranges
    if(defined($prioHash->{SIGNALS_PRIORITY_VALUE}->{content}) and
               $prioHash->{SIGNALS_PRIORITY_VALUE}->{content}  ne "")
    {
      #Remove newlines
      $prioHash->{SIGNALS_PRIORITY_VALUE}->{content} =~ s/\n//g;

      $prio = MapPrio($prioHash->{SIGNALS_PRIORITY_VALUE}->{content});
      if($prio < signals_constants->SIGNALS_PRIODEFAULT)
      {
        $prio = signals_constants->SIGNALS_PRIODEFAULT;
      }
      elsif($prio > signals_constants->SIGNALS_PRIOMAXVALUE)
      {
        $prio = signals_constants->SIGNALS_PRIOMAXVALUE;
      }
    }
    else
    {
      $prio = signals_constants->SIGNALS_PRIODEFAULT;
      $return = 2;
    }
    #Now, handle prio assignment
    if($prio != signals_constants->SIGNALS_PRIODEFAULT)
    {
      #A higher prio than default was given, check if it wasn't configured already...
      foreach $loop (keys %{$self->{CTRL}->{PRIOLIST}})
      {
        if($self->{CTRL}->{PRIOLIST}->{$loop}->{PRIO} == $prio)
        {
          #Another file was already configured with this priority - this isn't allowed
          #Exit this subroutine and don't store the priority
          return 3;
        }
      }
      #Everything is fine, assign prio later and store return value
      $return = 0;
    }
    #Assign the prio value to the ctrl hash
    $self->{CTRL}->{PRIOLIST}->{$prioHash->{FileRef}} =
    {
      PRIO  =>  $prio,
    };
    return $return;
  }
}
####################################################################################################
# GetFileByPrio
#   Returns the filename where a given priority was configured
# $_[0] CTRL object
# $_[1] Priority
#   Returns the filename where a given priority was configured
####################################################################################################
sub GetFileByPrio
{
  my  ($self, $prio)  = @_;
  my  $loop;

  #In case, the priority is given as string, map it to a value
  $prio = signals_constants->SIGNALS_PRIOMAP->{$prio};

  foreach $loop (keys %{$self->{CTRL}->{PRIOLIST}})
  {
    if($self->{CTRL}->{PRIOLIST}->{$loop}->{PRIO} eq $prio)
    {
      return $loop;
    }
  }
  return "";
}

####################################################################################################
# GetPrio
#   Returns the priority of a file refered via file name
# $_[0] CTRL object
# $_[1] Filename
#   Returns the priority of a file refered via file name
####################################################################################################
sub GetPrio
{
  my  ($self, $name)  = @_;
  if(defined($self->{CTRL}->{PRIOLIST}->{$name}))
  {
    return $self->{CTRL}->{PRIOLIST}->{$name}->{PRIO};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# Handling of switches for signal number conversion
####################################################################################################

####################################################################################################
# SetSwitch_SigNumConv_Int2Ext
#   Sets the switch for signalnumber conversion from internal to external
# $_[0] CTRL object
# $_[1] Value of switch
#   Returns nothing
####################################################################################################
sub SetSwitch_SigNumConv_Int2Ext
{
  my  ($self, $val) = @_;
  $self->{CTRL}->{SWITCHES}->{SIGNUMCONV}->{INT2EXT} = $val;
}

####################################################################################################
# GetSwitch_SigNumConv_Int2Ext
#   Return the value of the switch for conversion of signal numbers internal to external
# $_[0] CTRL object
#   Returns the value of the switch for conversion of signal numbers internal to external
####################################################################################################
sub GetSwitch_SigNumConv_Int2Ext
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{SWITCHES}->{SIGNUMCONV}->{INT2EXT}))
  {
    return $self->{CTRL}->{SWITCHES}->{SIGNUMCONV}->{INT2EXT};
  }
  else
  {
    return  0;
  }
}

####################################################################################################
# SetSwitch_SigNumConv_Ext2Int
#   Sets the switch for signalnumber conversion from internal to external
# $_[0] CTRL object
# $_[1] Value of switch
#   Returns nothing
####################################################################################################
sub SetSwitch_SigNumConv_Ext2Int
{
  my  ($self, $val) = @_;
  $self->{CTRL}->{SWITCHES}->{SIGNUMCONV}->{EXT2INT} = $val;
}
####################################################################################################
# GetSwitch_SigNumConv_Ext2Int
#   Return the value of the switch for conversion of signal numbers internal to external
# $_[0] CTRL object
#   Returns the value of the switch for conversion of signal numbers internal to external
####################################################################################################
sub GetSwitch_SigNumConv_Ext2Int
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{SWITCHES}->{SIGNUMCONV}->{EXT2INT}))
  {
    return $self->{CTRL}->{SWITCHES}->{SIGNUMCONV}->{EXT2INT};
  }
  else
  {
    return  0;
  }
}


####################################################################################################
# End handling of switches for signal number conversion
####################################################################################################



####################################################################################################
# Handling of external declarations
####################################################################################################

####################################################################################################
# AddPaVaStImport
#   Adds an external declaration to the CTRL list
# $_[0] CTRL object
# $_[1] Text for external declaration
# Returns nothing
#  The PAVASTIMPORT is  for messages of BitCombiner Signals.
####################################################################################################
sub AddPaVaStImport
{
  my  ($self, $import) = @_;
  push @{$self->{CTRL}->{PAVASTIMPORT}}, $import;
}

####################################################################################################
# GetPaVaStImports
#   Return the array that contains all PaVaSt imports
# $_[0] CTRL object
#   Return the array that contains all PaVaSt imports  (or an empty array if not available
#   The PAVASTIMPORT is for messages of BitCombiner Signals.
####################################################################################################
sub GetPaVaStImports
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{PAVASTIMPORT}))
  {
    return @{$self->{CTRL}->{PAVASTIMPORT}};
  }
  else
  {
    return ();
  }
}

####################################################################################################
# GetsignamebyPID
# Get the signal name for the given PID and the index
# PID and index should passed as parameters
#  Returns the signal name if the PID is defined
####################################################################################################
sub GetsignamebyPID
{
  my  ($self,$PID,$INDEX) = @_;
  if(defined($self->{CTRL}->{ NUMBERS}->{PID}->{USED}->{$PID}))
  {
    return $self->{CTRL}->{ NUMBERS}->{PID}->{USED}->{$PID}->{INDICES}->{$INDEX}->{SIGNAME};
  }
  else
  {
    return "";
  }


}

####################################################################################################
# AddExtDecl
#   Adds an external declaration to the CTRL list
# $_[0] CTRL object
# $_[1] Text for external declaration
# Returns nothing
####################################################################################################
sub AddExtDecl
{
  my  ($self, $extDecl) = @_;
  push @{$self->{CTRL}->{EXT_DECL}}, $extDecl;
}

####################################################################################################
# GetExtDecl
#   Return the array that contains all external declarations
# $_[0] CTRL object
#   Return the array that contains all external declarations  (or an empty array if not available)
####################################################################################################
sub GetExtDecl
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{EXT_DECL}))
  {
    return $self->{CTRL}->{EXT_DECL};
  }
  else
  {
    return [];
  }
}

####################################################################################################
# AddLabel
#   Adds signals sorted by label name to the list
# $_[0] CTRL object
# $_[1] Pointer to signal
#   Returns nothing
####################################################################################################
sub AddLabel
{
  my  ($self, $signal)  = @_;
  my  $label  = $signal->{LABEL};

  #Remove index if label is part of an array
  $label =~ s/\[.*\]/\[\]/;

  if($self->GetForcePaVaStImport() == 1)
  {
    #PaVaSt Import is fored - store the GENTYPE as "PAVAST" for all messages
    $signal->{GENTYPE} = "PAVAST";
  }

  if(!defined($signal->{GENTYPE}) or $signal->{GENTYPE} eq "")
  {
    #change the default value of the code gen based on the feature
    if(($self->GetSignalsFeature('SIGNALS_FORCE_PAVAST_IMPORT_STANDARD_SUPPORTED') eq 'NO'))
    {
        $signal->{GENTYPE} = "C_CODE";
    }
    else
    {
        $signal->{GENTYPE} = "PAVASTSTD";
    }
  }

  if(!exists($self->{SIGNALS}->{BYLABEL}->{$label}))
  {
    #No entry for this signalage name so far -> create array
    $self->{SIGNALS}->{BYLABEL}->{$label} = [];
  }

  #Add info
  #if import of labels via pavast for std signals is active, do it only for std signals
  if ($signal->{GENTYPE} eq "PAVASTSTD")
  {
      push @{$self->{SIGNALS}->{BYLABEL}->{$label}},
            {
              TYPE    =>  $signal->{DATATYPE},
              EXTTYPE =>  {DIA => (($self->GetSignal($signal->{SIGNAME}))->GetRawExternType("DIA")),
                           CAN => (($self->GetSignal($signal->{SIGNAME}))->GetRawExternType("CAN"))},
              SIGNAL  =>  $signal->{SIGNAME},
              GENTYPE =>  $signal->{GENTYPE},
            };
  }
  #either import via pavast is off or skipping it for mcsp signals when it is active!
  else
  {
      push @{$self->{SIGNALS}->{BYLABEL}->{$label}},
            {
              TYPE    =>  $signal->{DATATYPE},
              SIGNAL  =>  $signal->{SIGNAME},
              GENTYPE =>  $signal->{GENTYPE},
            };
  }

  #Store the label info based on datatype and generate type
  $self->{CTRL}{LABELINFO}{$label}{DATATYPE}{$signal->{DATATYPE}} = $signal->{SIGNAME};
  $self->{CTRL}{LABELINFO}{$label}{GENTYPE}{BYSIGNAL}{$signal->{SIGNAME}} = $signal->{GENTYPE};
  #unless the resulting generation type is PaVaSt, store it. If it's already PaVaSt, then don't
  #overwritethis setting as this is of higher priority than others
  if(!defined($self->{CTRL}{LABELINFO}{$label}{GENTYPE}{RESULTING}) or
      $self->{CTRL}{LABELINFO}{$label}{GENTYPE}{RESULTING} ne "PAVAST")
  {
    $self->{CTRL}{LABELINFO}{$label}{GENTYPE}{RESULTING} = $signal->{GENTYPE};
  }
}

####################################################################################################
# IsLabelDatatypeUnique
# Returns whether there is only one datatype configuration for a requested label
# $_[0] CTRL object
# $_[1] label name
# Returns:
#   1:  Only one datatype is confogured for this pabel
#   0:   There is more than one datatype configured for this label
#  -1:  Label does not exist
####################################################################################################
sub IsLabelDatatypeUnique
{
  my  ($self, $labelName) = @_;
  if(defined($self->{CTRL}{LABELINFO}{$labelName}))
  {
    if(scalar($self->{CTRL}{LABELINFO}{$labelName}{DATATYPE}) == 1)
    {
      return 1;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# GetGenerationTypeBylabel
# Returns the resulting generation type of a label
# $_[0] CTRL object
# $_[1] label name
# Returns the resulting generation type of a label
####################################################################################################
sub GetGenerationTypeBylabel
{
  my  ($self, $labelName) = @_;
  if(defined($self->{CTRL}{LABELINFO}{$labelName}))
  {
    return $self->{CTRL}{LABELINFO}{$labelName}{GENTYPE}{RESULTING};
  }
  else
  {
    return "";
  }
}
####################################################################################################
# GetListOfLabelyByGenerationType
# Returns a list of labels by a given generation type
# $_[0] Pointer to CTRL hash
# $_[1] Generation type
# Returns a list of labels by a given generation type as an array
####################################################################################################
sub GetListOfLabelyByGenerationType
{
  my  ($self, $genType) = @_;
  my  @retAr  = ();
  foreach my $label (sort(keys(%{$self->{CTRL}{LABELINFO}})))
  {
    if($self->{CTRL}{LABELINFO}{$label}{GENTYPE}{RESULTING} eq $genType)
    {
      push @retAr, $label;
    }
  }
  return @retAr;
}

####################################################################################################
# GetLabels
#   Returns the hash that contains all labels
# $_[0] CTRL object
#   Returns the hash that contains all labels (or an empty hash if not available)
####################################################################################################
sub GetLabels
{
  my  ($self) = @_;
  if(defined($self->{SIGNALS}->{BYLABEL}))
  {
    return $self->{SIGNALS}->{BYLABEL};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# GetLabel
#   Gets the label information for a given labelname
# $_[0] CTRL object
# $_[1] Label name
# Returns the label information for a given labelname (or an empty hash if not available)
####################################################################################################
sub GetLabel
{
  my  ($self, $name)  = @_;

  #Remove index if label is part of an array
  $name =~ s/\[.*\]/\[\]/;

  if(defined($self->{SIGNALS}->{BYLABEL}->{$name}))
  {
    return $self->{SIGNALS}->{BYLABEL}->{$name};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# DelLabel
#   Deletes the label information for a given label name
# $_[0] CTLR object
# $_[1] label name
# Returns 0 if everything went fine, else 1
####################################################################################################
sub DelLabel
{
  my  ($self, $name)  = @_;
  #Remove index if label is part of an array
  $name =~ s/\[.*\]/\[\]/;

  if(defined($self->{SIGNALS}->{BYLABEL}->{$name}) and ($self->{CTRL}->{LABELINFO}->{$name}))
  {
    delete $self->{CTRL}->{LABELINFO}->{$name};
    delete $self->{SIGNALS}->{BYLABEL}->{$name};
    return 0
  }
  else
  {
    return 1;
  }
}


####################################################################################################
# Handling of external declarations
####################################################################################################


####################################################################################################
# Handling of signals that were created
####################################################################################################



####################################################################################################
# GetSigNumExt
#   Returns the hash that contains information about an used external signal number
# $_[0] CTRL object
# $_[1] External signal number
#   Returns the hash that contains information about an used external signal number
#   (or an empty hash if not available)
####################################################################################################
sub GetSigNumExt
{
  my  ($self, $sigNum)  = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{USED}->{$sigNum}))
  {
    return $self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{USED}->{$sigNum};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# GetSigNumsExt
#   Returns the hash that contains all used external signal numbers
# $_[0] CTRL object
#   Returns the hash that contains all used external signal numbers
#   (or an empty hash if not available)
####################################################################################################
sub GetSigNumsExt
{
  my  ($self) = @_;
  if(exists($self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{USED}))
  {
    return $self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{USED};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# AddSigNumExt
#   Adds an external signal number to the control hash
# $_[0] CTRL object
# $_[1] External signal number
# $_[2] name of signal that uses this number
# $_[3] Type of the Signal
#   Returns -1 if the external signal number did alreasy exist, 0 if everything went fine
####################################################################################################
sub AddSigNumExt
{
  my  ($self, $sigNum, $sigName, $type)  = @_;

  if(exists($self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{USED}->{$sigNum}))
  {
    return -1;
  }
  else
  {
    $self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{USED}->{$sigNum} =
    {
      SIGNAME =>  $sigName,
      TYPE    =>  $type,
    };
    if($sigNum > $self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{MAXUSED})
    {
      $self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{MAXUSED} = $sigNum;
    }
    return 0;
  }
}

####################################################################################################
# GetSigNumExtMax
# Returns the biggest external signal number
# $_[0] CTRL object
# Returns the biggest external signal number
####################################################################################################
sub GetSigNumExtMax
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{MAXUSED}))
  {
    return $self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{MAXUSED};
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# GetNum_SigNumExt
#   Returns the number of external signal numbers that are used
# $_[0] CTRL object
#   Returns the number of external signal numbers that are used or -1
####################################################################################################
sub GetNum_SigNumExt
{
  my  ($self) = @_;

  if(defined($self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{USED}))
  {
    return (scalar keys %{$self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{USED}});
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# GetExtSigNumNotUsed
#   Returns the hash that contains information about an used external signal number
# $_[0] CTRL object
# $_[1] External signal number
#   Returns the hash that contains information about an used external signal number
#   (or an empty hash if not available)
####################################################################################################
sub GetExtSigNumNotUsed
{
  my  ($self, $sigNum)  = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{UNUSED}->{$sigNum}))
  {
    return $self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{UNUSED}->{$sigNum};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# GetExtSigNumsNotUsed
#   Returns the hash that contains all used external signal numbers
# $_[0] CTRL object
#   Returns the hash that contains all used external signal numbers
#   (or an empty hash if not available)
####################################################################################################
sub GetExtSigNumsNotUsed
{
  my  ($self) = @_;
  if(exists($self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{UNUSED}))
  {
    return $self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{UNUSED};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# AddExtSigNumNotUsed
#   Adds an external signal number to the control hash
# $_[0] CTRL object
# $_[1] External signal number
# $_[2] name of signal that uses this number
# $_[3] Reason for not using this external signal number
#   Returns -1 if the external signal number did alreasy exist, 0 if everything went fine
####################################################################################################
sub AddExtSigNumNotUsed
{
  my  ($self, $sigNum, $sigName, $reason)  = @_;
  if(exists($self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{UNUSED}->{$sigNum}))
  {
    return -1;
  }
  else
  {
    $self->{CTRL}->{NUMBERS}->{SIGNUMEXT}->{UNUSED}->{$sigNum} =
    {
      SIGNAME =>  $sigName,
      REASON  =>  $reason,
    };
    return 0;
  }
}

####################################################################################################
# Handling of conversion formulae
####################################################################################################

  ##################################################################################################
  # AddListOfExtCM
  # Adds an external defined CM to a ctrl list
  # $_[0] CTRL object
  # $_[1] Name of external CM
  # Returns nothing
  ##################################################################################################
  sub AddListOfExtCM
  {
    my  ($self, $name)  = @_;
    $self->{CONVERSIONS}->{LIST_EXT}->{$name} = "";
  }

  ##################################################################################################
  # GetListOfExtCM
  # Returns a list of all external defined CMS
  # $_[0] CTRL object
  # Returns a list of all external defined CMS
  # (or an empty hash if not available)
  ##################################################################################################
  sub GetListOfExtCM
  {
    my  ($self) = @_;
    if(defined($self->{CONVERSIONS}->{LIST_EXT}))
    {
      return $self->{CONVERSIONS}->{LIST_EXT};
    }
    else
    {
      return {};
    }
  }

  ##################################################################################################
  # AddConv
  #   Adds a conversion formula
  # $_[0] CTRL object
  # $_[1] Pointer to conversion
  #   Returns the name of the compumethod for reference if something went wrong, else 0
  ##################################################################################################
  sub AddConv
  {
    my  ($self, $PtConv)  = @_;
    my  $loop;
    my  $temp;
    my  $loop1;
    my  $found;
    my  $appl = $PtConv->GetApplicable();
    my  $type = $PtConv->GetType();
    my  $name = $PtConv->GetName();
    #Special treatment for the Signals auto generated conversion for the fill signals
    if(
        $name eq "SIGNALS_COMPU_FILLSIG_ONE2ONE"
       and
        (!defined($PtConv->{SIGGEN}) or $PtConv->{SIGGEN} != 1)
       )
    {
      signals_std_process::Exit(
                            "Error when defining the standard conversion for fill signals.\n" .
                            "The conversion is meant to be \"SIGNALS_COMPU_FILLSIG_ONE2ONE\", " .
                            "but this was already defined by some other configuration.\n".
                            "This is an unwanted state, therefore the execution needs to be " .
                            "stopped at this point.\n"
                           );

    }


    if($name eq "" or !defined($name))
    {
      #The name was either undefined or empty...
      return signals_constants->SIGNALS_CONV_MISS_NONAME;
    }
    elsif($appl == -1)
    {
      #Key APPL must be defined - this is needed for decision whether the formula must only
      #exist once or might occur multiple
      #Store the conversion as unused with the fault reason
      $self->AddConvUnused($name, signals_constants->SIGNALS_CONV_MISS_NOAPPL);
      return signals_constants->SIGNALS_CONV_MISS_NOAPPL;
    }
    elsif($appl == 1 and $PtConv->GetType() eq signals_constants->SIGNALS_CONVTYPE_LINPHYS)
    {
      #An applicable linear phys2int is not allowed, as this conversion is only used
      #for creating a new int2ext conversion and will never be used in Signals again

      #Store the conversion as unused with the fault reason
      $self->AddConvUnused($name, signals_constants->SIGNALS_CONV_MISS_PHYS_APPL);

      return signals_constants->SIGNALS_CONV_MISS_PHYS_APPL;
    }
    else
    {
      #So far, everything is fine with this conversion. Now try to store it...
      if(exists($self->{CONVERSIONS}->{ALL}->{$name}))
      {
        $temp = $self->{CONVERSIONS}->{ALL}->{$name};
        #A conversion formula with this name exists already...
        if($PtConv->GetPrio() > $temp->GetPrio())
        {
          #New conversion has a higher priority, store the old file name in the lowpriolist
          $PtConv->AddLowPrio($self->{CONVERSIONS}->{ALL}->{$name}->{FILE});
          $self->{CONVERSIONS}->{ALL}->{$name} = $PtConv;
        }
        elsif($PtConv->GetPrio() == $temp->GetPrio())
        {
          my  $abort = 1;
          my  $errorMess = "";
          if(($PtConv->GetExt() == 1) and ($temp->GetExt() == 1))
          {
            #First check, if both conversion are possible equal (content wise)
            if(signals_conversion::IsEqual($PtConv, $temp, \$errorMess) == 1)
            {
              #Equal conversions...
              $abort = 0;
            }
            else
            {
              $abort = 1;
            }
          }
          else
          {
            $abort = 1;
          }

          if($abort == 1)
          {
            #The conversions aren't equal, no chance to handle this...
            $self->AddError
            (
              "Two centrally defined compumethods with the same name but different content.\n".
              "Can't resolve this problem.\n The compumethod in question is:\n".
              "  CM name: \"". $PtConv->GetName() . "\"\n".
              "  File 1:  \"" . $PtConv->GetFile() . "\"\n" .
              "  File 2:  \"" . $temp->GetFile() . "\"\n" .
              "\n\nDifference in content is:\n" .
              $errorMess
            );
          }
          else
          {
            #No action necessary, the previous instance of the compumethod was already stored...
            #Just store the info, that multiple occurences are present
            $self->StoreMultiCM(
                                $PtConv->GetName(),
                                $temp->GetFile(),
                                $PtConv->GetFile(),
                               );
          }
        }
        else
        {
          #Priority of new conversion is less than the old one - store only the information, that
          #the new one had a lower prio and is therefore ignored
          $temp->AddLowPrio($PtConv->GetFile());
          return 0;
        }
      }
      else
      {
        #Conversion is unique so far, just store it...
        $self->{CONVERSIONS}->{ALL}->{$name} = $PtConv;
      }
      #Add conversion to the list of external, if the ext flag is TRUE and
      #if it's the first entry in the array(All the following ones will be ignored as
      #the name is already in the list
      if($PtConv->GetExt() == 1)
      {
        $self->AddListOfExtCM($PtConv->GetName());
      }

    }
    return $name;
  }


  ##################################################################################################
  # AddConvUnused
  # Adds an unused conversion to the CTRL lilst
  # $_[0] CTRL object
  # $_[1] Name of the conversion
  # $_[2] Reason for not using it
  # Returns nothing
  ##################################################################################################
  sub AddConvUnused
  {
    my  ($self, $name, $reason) = @_;
    push @{$self->{CONVERSIONS}->{UNUSED}}, {
                                              NAME    =>  $name,
                                              REASON  =>  $reason,
                                            };
  }

  ##################################################################################################
  # GetConvLowPrio
  #   Returns an array of conversions that aren't used because of their low priority
  # $_[0] CTRL object
  # $_[1] Conversion name
  #   Returns an array of conversions that aren't used because of their low priority
  #   (or an empty hash if not available)
  ##################################################################################################
  sub GetConvLowPrio
  {
    my  ($self, $name) = @_;

    if(defined($self->{CONVERSIONS}->{ALL}->{$name}->{LOWPRIOLIST}))
    {
      return $self->{CONVERSIONS}->{ALL}->{$name}->{LOWPRIOLIST};
    }
    else
    {
      return [];
    }
  }

  ##################################################################################################
  # GetConv
  # Return a conversion formula by name
  # $_[0]  CTRL object
  # $_[1] Name of conversion formula
  # Return a conversion formula by name
  #   (or an empty hash if not available)
  ##################################################################################################
  sub GetConv
  {
    my  ($self, $name)  = @_;
    my  $temp;
    my  $loop;
    my  $prio = -1;
    my  $ret;

    if(exists($self->{CONVERSIONS}->{ALL}->{$name}))
    {
       return $self->{CONVERSIONS}->{ALL}->{$name};
    }
    else
    {
      return {};
    }
  }

  ##################################################################################################
  # AddConvToUsed
  # Makes a conversion method as used so that it can be processed later.
  # $_[0]  CTRL object
  # $_[1] Name of conversion formula
  # Adds a conversion formula to the used section
  #
  ##################################################################################################
  sub AddConvToUsed
  {
    my  ($self, $name)  = @_;

    if(exists($self->{CONVERSIONS}->{ALL}->{$name}->{USED}))
    {
       ($self->{CONVERSIONS}->{ALL}->{$name}->{USED}) = 1;
    }
    return;
  }

  ##################################################################################################
  # SetWarningToConv
  # Add a Warning to the CompuMethod
  # $_[0]  CTRL object
  # $_[1] Name of conversion formula
  # $_[2] Warning to be added
  # Other Function: GetWarningFromConv
  ##################################################################################################
  sub SetWarningToConv
  {
    my  ($self, $name, $warning)  = @_;

    if(exists($self->{CONVERSIONS}->{ALL}->{$name}->{WARNING}))
    {
       ($self->{CONVERSIONS}->{ALL}->{$name}->{WARNING}) .= $warning;
    }
    return;
  }

  ##################################################################################################
  # GetAllConvLin
  # Returns an array with all linear conversion formulae
  # $_[0] CTRL object
  # Returns an array with all linear conversion formulae
  ##################################################################################################
  sub GetAllConvLin
  {
    my  ($self) = @_;
    my  $loop;
    my  $retAr  = [];
    my  $linCtrl = $self->{CONVERSIONS}->{NON_APPL}->{LINEAR};

    foreach $loop (sort {$linCtrl->{$a}->{INDEX} <=> $linCtrl->{$b}->{INDEX}} keys %{$linCtrl})
    {
      push @{$retAr}, $loop;
    }

    return $retAr;
  }

  ##################################################################################################
  # GetAllConvLinAppl
  # Returns an array with all applicable linear conversion formulae
  # $_[0] CTRL object
  # Returns an array with all applicable linear conversion formulae
  ##################################################################################################
  sub GetAllConvLinAppl
  {
    my  ($self) = @_;
    my  $loop;
    my  $retAr  = [];
    my  $linCtrl = $self->{CONVERSIONS}->{APPL}->{LINEAR};

    foreach $loop (sort {$linCtrl->{$a}->{INDEX} <=> $linCtrl->{$b}->{INDEX}} keys %{$linCtrl})
    {
      push @{$retAr}, $loop;
    }

    return $retAr;
  }
  ##################################################################################################
  # GetAllConvBin
  # Returns an array with all binary conversion formulae
  # $_[0] CTRL object
  # Returns an array with all binary conversion formulae
  ##################################################################################################
  sub GetAllConvBin
  {
    my  ($self) = @_;
    my  $loop;
    my  $retAr  = [];
    my  $binCtrl = $self->{CONVERSIONS}->{NON_APPL}->{BINARY};

    foreach $loop (sort {$binCtrl->{$a}->{INDEX} <=> $binCtrl->{$b}->{INDEX}} keys %{$binCtrl})
    {
      push @{$retAr}, $loop;
    }

    return $retAr;
  }

  ##################################################################################################
  # GetAllConvBinAppl
  # Returns an array with all applicable binary conversion formulae
  # $_[0] CTRL object
  # Returns an array with all applicable inary conversion formulae
  ##################################################################################################
  sub GetAllConvBinAppl
  {
    my  ($self) = @_;
    my  $loop;
    my  $retAr  = [];
    my  $binCtrl = $self->{CONVERSIONS}->{APPL}->{BINARY};

    foreach $loop (sort {$binCtrl->{$a}->{INDEX} <=> $binCtrl->{$b}->{INDEX}} keys %{$binCtrl})
    {
      push @{$retAr}, $loop;
    }

    return $retAr;
  }
  ##################################################################################################
  # GetAllConv
  # Returns a list with all conversion formulae
  # $_[0] CTRL object
  # Returns a list with all conversion formulae
  # (or an empty hash if not available)
  ##################################################################################################
  sub GetAllConv
  {
    my  ($self, $type)  = @_;
    if(defined($self->{CONVERSIONS}->{ALL}))
    {
      return $self->{CONVERSIONS}->{ALL};
    }
    else
    {
      return {};
    }
  }

  ##################################################################################################
  # SetConvIndex
  # Stores the index of each conversion formula in the ctrl area
  #
  # Returns 0 if everything went fine, else 1
  ##################################################################################################
  sub SetConvIndex
  {
    my  ($self, $name, $ind)  = @_;
    if(exists($self->{CONVERSIONS}->{INDICES}->{$ind}))
    {
      return 1;
    }
    else
    {
      $self->{CONVERSIONS}->{INDICES}->{$ind} = $name;
      return 0;
    }
  }

  ##################################################################################################
  # GetAllConvByIndex
  # Returns all conversion formula (without the refering ones) sorted by index
  # $_[0] CTRL object
  # Returns all conversion formula (without the refering ones) sorted by index
  ##################################################################################################
  sub GetAllConvByIndex
  {
    my  ($self)  = @_;
    my  $retAr  = [];
    my  $loop;
    foreach $loop (sort {$a <=> $b} keys %{$self->{CONVERSIONS}->{INDICES}})
    {
      push @{$retAr}, $self->{CONVERSIONS}->{INDICES}->{$loop};
    }
    return $retAr;
  }

  ##################################################################################################
  # GetConvByIndex
  # Returns a CM by it's index
  # $_[0] CTRL object
  # $_[1] Index
  # Returns a CM by it's index
  # (or an empty hash if not available)
  ##################################################################################################
  sub GetConvByIndex
  {
    my  ($self, $ind) = @_;
    if(defined($self->{CONVERSIONS}->{INDICES}->{$ind}))
    {
      return $self->{CONVERSIONS}->{INDICES}->{$ind};
    }
    else
    {
      return {};
    }
  }
  ##################################################################################################
  # GetConvUnused
  # Returns a list with all unused conversion formuale
  # $_[0] CTRL object
  # Returns a list with all unused conversion formuale
  # (or an empty hash if not available)
  ##################################################################################################
  sub GetConvUnused
  {
    my  ($self) = @_;
      if(defined($self->{CONVERSIONS}->{UNUSED}))
      {
        $self->{CONVERSIONS}->{UNUSED}
      }
      else
      {
        return {};
      }
  }


  ##################################################################################################
  # SortConversionIdx
  #   Assigns the correct used conversion index for each signal
  # $_[0] CTRL object
  #   Returns nothing
  ##################################################################################################
  sub SortConversionIdx
  {
    my  ($self) = @_;
    my  $loop;
    my  $loop1;
    my  $conv;
    #No need to correct linear indices, as they start with zero anyway
    foreach $loop (keys %{$self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR}})
    {
      $conv = $self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR}->{$loop};
      #Store the conversion by it's index
      $self->{CONVERSIONS}->{INDICES}->{$conv->{INDEX}} = $conv;
      #Now assign this index to all conversions that refer to this one...
      foreach $loop1 (@{$conv->{REFEREDBY}})
      {
        $self->{CONVERSIONS}->{ALL}->{$loop1}->{INDEX} = $conv->{INDEX};
      }
      #Check if the conversion calculation using the old and new method differ
      if(defined($conv->{COMPATIBILITY}{DIFFERENT}) and $conv->{COMPATIBILITY}{DIFFERENT} == 1)
      {
        #Different conversions resulted, store a report info
        $self->Report_AddDiffConvMethod(
                                          $conv->GetIndex(),
                                          $conv->GetFactor(),
                                          $conv->GetNorm(),
                                          $conv->{COMPATIBILITY}{OLDFACTOR},
                                          $conv->{COMPATIBILITY}{OLDNORM}
                                        );
      }

    }
	 #Correct all all floating linear indices
    foreach $loop (keys %{$self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR_F}})
    {
      $conv = $self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{LINEAR_F}->{$loop};
      $conv->{INDEX} += $self->{CONVERSIONS}->{INDICES}->{MAXLIN} + 1;
      #Store the conversion by it's index
      $self->{CONVERSIONS}->{INDICES}->{$conv->{INDEX}} = $conv;
      #Now assign this index to all conversions that refer to this one...
      foreach $loop1 (@{$conv->{REFEREDBY}})
      {
        $self->{CONVERSIONS}->{ALL}->{$loop1}->{INDEX} = $conv->{INDEX};
      }
    }
    #Correct all all binary indices
    foreach $loop (keys %{$self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{BINARY}})
    {
      $conv = $self->{CONVERSIONS}->{CREATE}->{NON_APPL}->{BINARY}->{$loop};
      $conv->{INDEX} += $self->{CONVERSIONS}->{INDICES}->{MAXLIN_F} + 1;
      #Store the conversion by it's index
      $self->{CONVERSIONS}->{INDICES}->{$conv->{INDEX}} = $conv;
      #Now assign this index to all conversions that refer to this one...
      foreach $loop1 (@{$conv->{REFEREDBY}})
      {
        $self->{CONVERSIONS}->{ALL}->{$loop1}->{INDEX} = $conv->{INDEX};
      }
    }
    #Correct all all linear applicable indices
    foreach $loop (keys %{$self->{CONVERSIONS}->{CREATE}->{APPL}->{LINEAR}})
    {
      $conv = $self->{CONVERSIONS}->{CREATE}->{APPL}->{LINEAR}->{$loop};
      $conv->{INDEX} += $self->{CONVERSIONS}->{INDICES}->{MAXBIN} + 1;
      #Store the conversion by it's index
      $self->{CONVERSIONS}->{INDICES}->{$conv->{INDEX}} = $conv;
      #Now assign this index to all conversions that refer to this one...
      foreach $loop1 (@{$conv->{REFEREDBY}})
      {
        $self->{CONVERSIONS}->{ALL}->{$loop1}->{INDEX} = $conv->{INDEX};
      }
      #Check if the conversion calculation using the old and new method differ
      if((defined ($conv->{COMPATIBILITY}{DIFFERENT})) and ($conv->{COMPATIBILITY}{DIFFERENT} == 1))
      {
        #Different conversions resulted, store a report info
        $self->Report_AddDiffConvMethod(
                                          $conv->GetName(),
                                          $conv->GetFactor(),
                                          $conv->GetNorm(),
                                          $conv->{COMPATIBILITY}{OLDFACTOR},
                                          $conv->{COMPATIBILITY}{OLDNORM}
                                        );
      }
    }
    #Correct all all binary applicable indices
    foreach $loop (keys %{$self->{CONVERSIONS}->{CREATE}->{APPL}->{BINARY}})
    {
      $conv = $self->{CONVERSIONS}->{CREATE}->{APPL}->{BINARY}->{$loop};
      $conv->{INDEX} += $self->{CONVERSIONS}->{INDICES}->{MAXLINAPPL} + 1;
      #Store the conversion by it's index
      $self->{CONVERSIONS}->{INDICES}->{$conv->{INDEX}} = $conv;
      #Now assign this index to all conversions that refer to this one...
      foreach $loop1 (@{$conv->{REFEREDBY}})
      {
        $self->{CONVERSIONS}->{ALL}->{$loop1}->{INDEX} = $conv->{INDEX};
      }
    }
  }

  ##################################################################################################
  # AssignConversionIdx
  # Assigns the conversion index to each signal
  # $_[0] CTRL object
  # Returns nothing
  ##################################################################################################
  sub AssignConversionIdx
  {
    my  ($self) = @_;
    my  $sigName;
    my  $signal;
    my  $conv;
    my  $loop;
    my  $type;
    foreach $sigName ($self->GetSignals())
    {
      #Hint: No need to check for Signal type, as Signals returned by GetSignals
      #are always std. Signals
      $signal = $self->GetSignal($sigName);
      foreach $loop (("DIA", "CAN"))
      {
        $conv = $self->GetConv($signal->GetCMRef($loop));
        $signal->SetConvIdx($loop, $conv->GetIndex());
      }
    }
  }


  ##################################################################################################
  # SetMaxConvIndLin
  #   Sets the maximum conversion index for linear conversions
  # $_[0] CTRL object
  # $_[1] Index
  #   Returns 0
  ##################################################################################################
  sub SetMaxConvIndLin
  {
    my  ($self, $idx) = @_;
    if(defined($idx))
    {
      $self->{CONVERSIONS}->{INDICES}->{MAXLIN} = $idx;
    }
    return 0
  }

  ##################################################################################################
  # GetMaxConvIndLin
  #   Returns the maximum index for linear conversions
  #
  # $_[0] CTRL object
  #   Returns the maximum index for linear conversions
  #   Returns -1 in error case
  ##################################################################################################
  sub GetMaxConvIndLin
  {
    my  ($self) = @_;
    if(defined($self->{CONVERSIONS}->{INDICES}->{MAXLIN}))
    {
      return $self->{CONVERSIONS}->{INDICES}->{MAXLIN};
    }
    else
    {
      return -1;
    }
  }
  ##################################################################################################
  # GetMaxConvIndLinF
  #   Returns the maximum index for linear conversions with real factor,offset
  #
  # $_[0] CTRL object
  #   Returns the maximum index for linear conversions with real factor,offset
  #   Returns -1 in error case
  ##################################################################################################
  sub GetMaxConvIndLinF
  {
    my  ($self) = @_;
    if(defined($self->{CONVERSIONS}->{INDICES}->{MAXLIN_F}))
    {
      return $self->{CONVERSIONS}->{INDICES}->{MAXLIN_F};
    }
    else
    {
      return -1;
    }
  }

  ##################################################################################################
  # SetMaxConvIndBin
  #   Sets the maximum conversion index for linear conversions
  # $_[0] CTRL object
  # $_[1] Index
  #   Returns 0
  ##################################################################################################
  sub SetMaxConvIndBin
  {
    my  ($self, $idx) = @_;

    if(defined($idx))
    {
      $self->{CONVERSIONS}->{INDICES}->{MAXBIN} = $idx;
    }
    return 0
  }

  ##################################################################################################
  # GetMaxConvIndBin
  #   Returns the maximum index for linear conversions
  #
  # $_[0] CTRL object
  #   Returns the maximum index for linear conversions
  #   Returns -1 in error case
  ##################################################################################################
  sub GetMaxConvIndBin
  {
    my  ($self) = @_;
    if(defined($self->{CONVERSIONS}->{INDICES}->{MAXBIN}))
    {
      return $self->{CONVERSIONS}->{INDICES}->{MAXBIN};
    }
    else
    {
      return -1;
    }
  }


  ##################################################################################################
  # SetMaxConvIndLinAppl
  #   Sets the maximum conversion index for linear conversions
  # $_[0] CTRL object
  # $_[1] Index
  #   Returns 0
  ##################################################################################################
  sub SetMaxConvIndLinAppl
  {
    my  ($self, $idx) = @_;
    if(defined($idx))
    {
      $self->{CONVERSIONS}->{INDICES}->{MAXLINAPPL} = $idx;
    }
    return 0
  }

  ##################################################################################################
  # GetMaxConvIndLinAppl
  #   Returns the maximum index for linear conversions
  #
  # $_[0] CTRL object
  #   Returns the maximum index for linear conversions
  #   Returns -1 in error case
  ##################################################################################################
  sub GetMaxConvIndLinAppl
  {
    my  ($self) = @_;
    if(defined($self->{CONVERSIONS}->{INDICES}->{MAXLINAPPL}))
    {
      return $self->{CONVERSIONS}->{INDICES}->{MAXLINAPPL};
    }
    else
    {
      return -1;
    }
  }

  ##################################################################################################
  # SetMaxConvIndBinAppl
  #   Sets the maximum conversion index for linear conversions
  # $_[0] CTRL object
  # $_[1] Index
  #   Returns 0
  ##################################################################################################
  sub SetMaxConvIndBinAppl
  {
    my  ($self, $idx) = @_;
    if(defined($idx))
    {
      $self->{CONVERSIONS}->{INDICES}->{MAXBINAPPL} = $idx;
    }
    return 0
  }

  ##################################################################################################
  # GetMaxConvIndBinAppl
  #   Returns the maximum index for linear conversions
  #
  # $_[0] CTRL object
  #   Returns the maximum index for linear conversions
  #   Returns -1 in error case
  ##################################################################################################
  sub GetMaxConvIndBinAppl
  {
    my  ($self) = @_;
    if(defined($self->{CONVERSIONS}->{INDICES}->{MAXBINAPPL}))
    {
      return $self->{CONVERSIONS}->{INDICES}->{MAXBINAPPL};
    }
    else
    {
      return -1;
    }
  }



  ##################################################################################################
  # SetMaxConvInd
  #   Sets the maximum conversion index for linear conversions
  # $_[0] CTRL object
  # $_[1] Index
  #   Returns 0
  ##################################################################################################
  sub SetMaxConvInd
  {
    my  ($self, $idx) = @_;
    if(defined($idx))
    {
      $self->{CONVERSIONS}->{INDICES}->{MAX} = $idx;
    }
    return 0
  }

  ##################################################################################################
  # GetMaxConvInd
  #   Returns the maximum index for linear conversions
  #
  # $_[0] CTRL object
  #   Returns the maximum index for linear conversions
  #   Returns -1 in error case
  ##################################################################################################
  sub GetMaxConvInd
  {
    my  ($self) = @_;
    if(defined($self->{CONVERSIONS}->{INDICES}->{MAX}))
    {
      return $self->{CONVERSIONS}->{INDICES}->{MAX};
    }
    else
    {
      return -1;
    }
  }


  ##################################################################################################
  # StoreMultiCM
  # Stores the file info for compumethods that occured several times but had the same content
  # and did therefore not abort the SWB
  # $_[0] Pointer to ctrl object
  # $_[1] Name of compumethod
  # $_[2] Name of original file
  # $_[3] Name of file of successor instance
  # Returns nothing
  ##################################################################################################
  sub StoreMultiCM
  {
    my  ($self, $cmName, $firstFile, $follFile)  = @_;
    if(!defined($self->{CONVERSIONS}{INFOMULTI}{$cmName}))
    {
      $self->{CONVERSIONS}{INFOMULTI}{$cmName} =
      {
        first     =>  $firstFile,
        following =>  [],
      }
    }
    push @{$self->{CONVERSIONS}{INFOMULTI}{$cmName}{following}}, $follFile;
  }

  ##################################################################################################
  # GetListMultiCM
  # Returns the list of all multiple defined compumethods
  # $_[0] Pointer to ctrl object
  # Returns the list of all names as an array
  ##################################################################################################
  sub GetListMultiCM
  {
    my  ($self)  = @_;
    return sort(keys(%{$self->{CONVERSIONS}{INFOMULTI}}));
  }
  ####################################################################################################
  # IsMultiCM
  # Returns whether a compu method has multiple configurations
  # $_[0] Pointer to ctrl object
  # $_[1] Name of CM
  # Returns
  #   0:  CM name is not in list, i.e. no multiple configuration
  #   1:  CM name is in list, i.e was configured multiple times
  ####################################################################################################
  sub IsMultiCM
  {
    my  ($self, $cmName)  = @_;
    if(defined($self->{CONVERSIONS}{INFOMULTI}{$cmName}))
    {
      return 1;
    }
    else
    {
      return 0;
    }
  }

  ##################################################################################################
  # GetFileInfoMultiCM
  # Returns all file information for one certain (multiple configured) compumethod
  # $_[0] Pointer to ctrl object
  # $_[1] Name of CM
  # Returns all file information for one certain (multiple configured) compumethod as an array
  # Returns an empty array in case the CM name is not in the list
  ##################################################################################################
  sub GetFileInfoMultiCM
  {
    my  ($self, $cmName)  = @_;
    if(defined($self->{CONVERSIONS}{INFOMULTI}{$cmName}))
    {
      return (
              $self->{CONVERSIONS}{INFOMULTI}{$cmName}{first},
              @{$self->{CONVERSIONS}{INFOMULTI}{$cmName}{following}}
             );
    }
    else
    {
      return ();
    }
  }


####################################################################################################
# End handling of conversion formulae
####################################################################################################


####################################################################################################
# SetCSV
#   Adds the content of the CSV to the CTRL hash
# $_[0] CTRL object
# $_[1] Content of CSV
#   Returns nothing
####################################################################################################
sub SetCSV
{
  my  ($self, $csv) = @_;
  $self->{EXPORT}->{CSV} = $csv;
}

####################################################################################################
# GetCSV
#   Returns the CV content
# $_[0] CTRL object
#   Returns the CV content
####################################################################################################
sub GetCSV
{
  my  ($self) = @_;
  if(defined($self->{EXPORT}->{CSV}))
  {
    return $self->{EXPORT}->{CSV};
  }
  else
  {
    return "";
  }
}



####################################################################################################
# Reporting functions
####################################################################################################
####################################################################################################
# Report_AddDiffConvMethod
# Adds a compumethod to a report list for reporting all CMs that differ using old and new
# calculation methods
# $_[0] Pointer to CTRL object
# $_[1] Name of CM
# $_[2] New factor
# $_[3] New norm
# $_[4] Old factor
# $_[5] New factor
# Returns nothing
####################################################################################################
sub Report_AddDiffConvMethod
{
  my  ($self, $nameCM, $newFac, $newNorm, $oldFac, $oldNorm)  = @_;
  push @{$self->{REPORT}{CM_DIFF}},
  {
    name  =>  $nameCM,
    new   =>  {
                fac   =>  $newFac,
                norm  =>  $newNorm,
              },
    old   =>  {
                fac   =>  $oldFac,
                norm  =>  $oldNorm,
              },
  };
}

####################################################################################################
# Report_GetDiffConvMethods
# Returns the list of different comppu methods
# $_[0] Pointer to CTRL object
# Returns the list of different comppu methods as a pointer to an array
####################################################################################################
sub Report_GetDiffConvMethods
{
  my  ($self) = @_;
  return $self->{REPORT}{CM_DIFF};
}

####################################################################################################
# SetFiringOrder
#   Assigns the firing order to given signal
# $_[0] Signal object
# $_[1] firing order of a signal
####################################################################################################
sub SetFiringOrder
{
  my  ($self, $Val) = @_;
  if(defined($Val))
  {
    $self->{FIRING_ORDER} = $Val;
    return 0;
  }
  else
  {
    return 1;
  }
}
####################################################################################################
# GetFiringOrder
# Returns the firing order of a signal
# $_[0] Signal object
# Returns the firing order of a signal
####################################################################################################
sub GetFiringOrder
{
  my  ($self) = @_;
  if(defined($self->{FIRING_ORDER}))
  {
    return $self->{FIRING_ORDER};
  }
  else
  {
    return "-";
  }
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}
