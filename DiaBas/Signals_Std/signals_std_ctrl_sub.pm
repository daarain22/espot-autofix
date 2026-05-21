package signals_std_ctrl_sub;

####################################################################################################
# CTRL_MessAssignPostfix
#   Creates and counts the postfixes for message names
# $_[0] CTRL object
# $_[1] Name of message
# $_[2] Name of signal that uses this message
#   Returns the number of signals that use this message
####################################################################################################
sub CTRL_MessAssignPostfix
{
  my  ($self, $nameMessage, $nameSignal)  = @_;
  if(!exists($self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$nameMessage}))
  {
    #Create an array
    $self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$nameMessage}->{POSTFIX}        = 0;
    $self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$nameMessage}->{POSTFIX_COUNT}  = 0;
    $self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$nameMessage}->{SIGNALS}        = [];
    push @{$self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$nameMessage}->{SIGNALS}}, $nameSignal;
  }
  else
  {
    #Push signal and increment postfix
    $self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$nameMessage}->{POSTFIX}++;
    push @{$self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$nameMessage}->{SIGNALS}}, $nameSignal;
  }
  return $self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$nameMessage}->{POSTFIX}
}
####################################################################################################
# CTRL_MessIncPostfixCount
#   Increments the postfix counter for a message
# $_[0] CTRL object
# $_[1] Label name
# Returns 0 if everything was fine, else 1
####################################################################################################
sub CTRL_MessIncPostfixCount
{
  my  ($self, $name)  = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$name}))
  {
    $self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$name}->{POSTFIX_COUNT}++;
    return 0;
  }
  else
  {
    return 1;
  }
}

####################################################################################################
# CTRL_MessGetPostFixCount
#   Returns the postfix counter for a message
# $_[0] CTRL object
# $_[1] Label name
#   Returns the postfix counter for a message or 0 if not available
####################################################################################################
sub CTRL_MessGetPostFixCount
{
  my  ($self, $name)  = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$name}))
  {
    return $self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$name}->{POSTFIX_COUNT};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# CTRL_MessGetPostFix
#   Returns the postfix for a given label
# $_[0] CTRL object
# $_[1] Label name
#   Returns the postfix for a given label.  (or an empty hash if not available)
####################################################################################################
sub CTRL_MessGetPostFix
{
  my  ($self, $messName)  = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$messName}))
  {
    return $self->{CTRL}->{NUMBERS}->{POSTFIXES}->{$messName};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# CTRL_MessGetPostFixes
#   Returns a list of all postfixes
# $_[0] CTRL object
#   Returns a list of all postfixes.  (or an empty hash if not available)
####################################################################################################
sub CTRL_MessGetPostFixes
{
  my  ($self)  = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{POSTFIXES}))
  {
    return $self->{CTRL}->{NUMBERS}->{POSTFIXES};
  }
  else
  {
    return {};
  }
}



####################################################################################################
# End of handling of signals that were created
####################################################################################################


####################################################################################################
# Handling of messages from configuration files
####################################################################################################

  ##################################################################################################
  # CTRL_MessAddUnused
  #   Adds a message that doesn't have any implementation to the according array
  # $_[0] CTRL object
  # $_[1] Pointer to message
  # $_[2] Reason for discarding the message
  #   Returns 0 if the message was added
  ##################################################################################################
  sub CTRL_MessAddUnused
  {
    my  ($self, $mess, $reas) = @_;

    push @{$self->{CTRL}->{MESSAGES}->{UNUSED}},
      {
        SIGNAME =>  $mess->{SIGNALS_SIGNAME}->{content},
        LABEL   =>  $mess->{SIGNALS_LABEL}->{content},
        REASON  =>  $reas,
        FILE    =>  $mess->{FileRef},
      };
    return 0;
  }

  ##################################################################################################
  # CTRL_MessGetUnused
  #   Returns an array with all messages that don't have an implementation
  # $_[0] CTRL object
  #   Returns an array with all messages that don't have an implementation
  # (or an empty array if not available)
  ##################################################################################################
  sub CTRL_MessGetUnused
  {
    my  ($self) = @_;
    if(defined($self->{CTRL}->{MESSAGES}->{UNUSED}))
    {
      return $self->{CTRL}->{MESSAGES}->{UNUSED};
    }
    else
    {
      return [];
    }
  }

  ##################################################################################################
  # CTRL_MessAdd
  #   Adds a configured message to the list of all configured messages by type
  # $_[0] CTRL object
  # $_[1] Pointer to message
  #   Returns 0 if the message did not exist already
  ##################################################################################################
  sub CTRL_MessAdd
  {
    my  ($self, $message)  = @_;
    my  $sigName  = $message->{SIGNALS_SIGNAME}->{content};

    my  $consdrSig = 0;    # Intially,don't consider the message. Include it, only after checking it.

    #Ignore signals with non high priority for customer specific variant
     if (( $self->GetPrioFilter( ) == 0 )||
        ( $message->{PRIO} != signals_constants->SIGNALS_PRIOMAP->{LOW} ))
     {
            $consdrSig = 1;     ## Consider this signal
     }


    ########## Handle only signals which has to be considered
    if($consdrSig == 1)
    {
        if(!exists($self->{CTRL}->{MESSAGES}->{USED}->{$sigName}))
        {
          #Message doesn't exist yet, create from sratch...
          $self->{CTRL}->{MESSAGES}->{USED}->{$sigName} = {
                                                            LOWPRIOLIST =>  [],
                                                            MESSAGE     =>  $message,
                                                            PRIO        =>  $message->{PRIO},
                                                          };
        }
        else
        {
          #A message with this name exists already, check for prio...
          if($self->{CTRL}->{MESSAGES}->{USED}->{$sigName}->{PRIO} > $message->{PRIO})
          {
            #Old message had the higher prio, just store the file info...
            push @{$self->{CTRL}->{MESSAGES}->{USED}->{$sigName}->{LOWPRIOLIST}}, $message->{FileRef};
          }
          else
          {
            #New message has the higher prio, store the new one and the file info of the old one
            push @{$self->{CTRL}->{MESSAGES}->{USED}->{$sigName}->{LOWPRIOLIST}},
                    $self->{CTRL}->{MESSAGES}->{USED}->{$sigName}->{MESSAGE}->{FileRef};
            #Store the new message
            $self->{CTRL}->{MESSAGES}->{USED}->{$sigName}->{MESSAGE} = $message;
          }

        }
    }
    return 0;
  }

  ####################################################################################################
  # CTRL_MessGet
  #   Returns a message identified via signal name
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Returns a message identified via signal name ans message name
  #   (or an empty hash if not available)
  ####################################################################################################
  sub CTRL_MessGet
  {
    my  ($self, $sigName)  = @_;
    if(defined($self->{CTRL}->{MESSAGES}->{USED}->{$sigName}))
    {
      return $self->{CTRL}->{MESSAGES}->{USED}->{$sigName}->{MESSAGE};
    }
    else
    {
      return {};
    }
  }

  ####################################################################################################
  # CTRL_MessGetLowPrio
  #   Returns the list of low prio messages
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Returns the list of low prio messages.  (or an empty array if not available)
  ####################################################################################################
  sub CTRL_MessGetLowPrio
  {
    my  ($self, $sigName)  = @_;
    if(defined($self->{CTRL}->{MESSAGES}->{USED}->{$sigName}->{LOWPRIOLIST}))
    {
      return $self->{CTRL}->{MESSAGES}->{USED}->{$sigName}->{LOWPRIOLIST};
    }
    else
    {
      return [];
    }
  }
  ##################################################################################################
  # CTRL_MessDel
  #   Deletes a message refered by signal name and message label
  # $_[0] CTRL object
  # $_[1] Signal name
  # $_[2] Message name
  #   Returns 1 if everything was successfull, else 0
  ##################################################################################################
  sub CTRL_MessDel
  {
    my  ($self, $sigName)  = @_;
    if(!defined($self->{CTRL}->{MESSAGES}->{USED}->{$sigName}))
    {
      return 0;
    }
    else
    {
      delete $self->{CTRL}->{MESSAGES}->{USED}->{$sigName};
      return 1;
    }
  }

  ##################################################################################################
  # CTRL_MessGetSigNames
  #   Return a hash that contains all signames that are used by messages
  #
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Return a hash that contains all signames that are used by messages
  #   (or an empty hash if not available)
  ##################################################################################################
  sub CTRL_MessGetSigNames
  {
    my  ($self, $sigName)  = @_;
    if(exists($self->{CTRL}->{MESSAGES}->{USED}))
    {
      return $self->{CTRL}->{MESSAGES}->{USED};
    }
    else
    {
      return {};
    }
  }

  ##################################################################################################
  # CTRL_MessExistsSigName
  #   Checks wether a given signal name exists
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Returns 1 if the signal name exists, else 0
  ##################################################################################################
  sub CTRL_MessExistsSigName
  {
    my  ($self, $sigName) = @_;
    if(exists($self->{CTRL}->{MESSAGES}->{USED}->{$sigName}))
    {
      return 1;
    }
    else
    {
      return 0;
    }
  }

  ##################################################################################################
  # CTRL_MessDelSigName
  #   Deletes a signal name
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Returns 0 if everything went fine, else -1
  ##################################################################################################
  sub CTRL_MessDelSigName
  {
    my  ($self, $sigName) = @_;
    if(defined($self->{CTRL}->{MESSAGES}->{USED}->{$sigName}))
    {
      delete $self->{CTRL}->{MESSAGES}->{USED}->{$sigName};
      return 0;
    }
    else
    {
      return -1;
    }
  }




####################################################################################################
# End handling of messages from configuration files
####################################################################################################


####################################################################################################
# Handling of implementations from configuration files
####################################################################################################

  ##################################################################################################
  # CTRL_ImplAddUnused
  #   Adds a implementation that doesn't have any implementation to the according array
  # $_[0] CTRL object
  # $_[1] Pointer to implementation
  # $_[2] Reason for discarding the implementation
  #   Returns 0 if the implementation was added
  ##################################################################################################
  sub CTRL_ImplAddUnused
  {
    my  ($self, $impl, $reas) = @_;

    push @{$self->{CTRL}->{IMPLEMENTATIONS}->{UNUSED}},
      {
        SIGNAME =>  $impl->{SIGNALS_SIGNAME}->{content},
        REASON  =>  $reas,
        FILE    =>  $impl->{FileRef},
      };

    return 0;
  }

  ##################################################################################################
  # CTRL_ImplGetUnused
  #   Returns an array with all implementations that aren't used
  # $_[0] CTRL object
  #   Returns an array with all implementations that aren't used
  #  (or an empty array if not available)
  ##################################################################################################
  sub CTRL_ImplGetUnused
  {
    my  ($self) = @_;
    if(defined($self->{CTRL}->{IMPLEMENTATIONS}->{UNUSED}))
    {
      return $self->{CTRL}->{IMPLEMENTATIONS}->{UNUSED};
    }
    else
    {
      return [];
    }
  }

  ##################################################################################################
  # CTRL_ImplExistsSigName
  #   Checks wether a given signal name exists in the implementation list
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Returns 1 if the signal name exists, else 0
  ##################################################################################################
  sub CTRL_ImplExistsSigName
  {
    my  ($self, $sigName) = @_;
    if(exists($self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}))
    {
      return 1;
    }
    else
    {
      return 0;
    }
  }


  ##################################################################################################
  # CTRL_ImplAdd
  #   Adds a configured implementation to the list of all configured implementations by type
  # $_[0] CTRL object
  # $_[1] Pointer to implementation
  #   Returns nothing
  ##################################################################################################
  sub CTRL_ImplAdd
  {
    my  ($self, $implementation)  = @_;
    my  $sigName  = $implementation->{SIGNALS_SIGNAME}->{content};
    my  $consdrSig = 0;    ## Set consider signal to FALSE

    #Ignore signals with non high priority
    if(
           ( $sigName eq "Signals_Default" )||
           ( $self->GetPrioFilter( ) == 0 ) ||
           ( $implementation->{PRIO} != signals_constants->SIGNALS_PRIOMAP->{LOW} )
       )
    {
            $consdrSig = 1; # Consider this Signal .
    }



    if($consdrSig == 1)
    {
        if(exists($self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}))
        {
          push @{$self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}}, $implementation;
        }
        else
        {
          $self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName} = [];
          push @{$self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}}, $implementation;
        }
    }
  }

  ##################################################################################################
  # CTRL_ImplGetSigNames
  #   Return a hash that contains all signames that are used by implementations
  #
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Return a hash that contains all signames that are used by implementations
  #   (or an empty hash if not available)
  ##################################################################################################
  sub CTRL_ImplGetSigNames
  {
    my  ($self, $sigName)  = @_;
    if(exists($self->{CTRL}->{IMPLEMENTATIONS}->{USED}))
    {
      return $self->{CTRL}->{IMPLEMENTATIONS}->{USED};
    }
    else
    {
      return {};
    }
  }
  ##################################################################################################
  # CTRL_ImplGet
  #   Returns the implementation with the highest priority
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Returns the implementation with the highest priority
  #   (or an empty hash if not available)
  ##################################################################################################
  sub CTRL_ImplGet
  {
    my  ($self, $sigName) = @_;
    my  $loop;
    my  $prio = -1;
    my  $ret  = {};

    if(defined($self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}))
    { 
      if($#{$self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}} == 0)
      {
        #There is only one implementation in the array - return this
        return $self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}->[0];
      }
      else
      {
        #There are several implementations in the array, return the one with the highest prio
        foreach $loop (@{$self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}})
        {
          if($loop->{PRIO} == $prio)
          {
            #Another implemenation with the same prio was found!!!!
            #Return an error
            $ret =  {
                      ERROR =>  "Several implementations with the same signal name and the same prio very found.\n".
                                "At least those two were found:\n".
                                $ret->{FileRef} . "\n".
                                $loop->{FileRef} . "\n",
                    };
            last;
          }
          if($loop->{PRIO} > $prio)
          {
            $ret = $loop;
            $prio = $loop->{PRIO};
          }
        }
        return $ret;
      }
    }
    else
    {
      return {};
    }
  }
  ##################################################################################################
  # CTRL_ImplGetLowPrio
  #   Returns an array of implementations that aren't used because of their low priority
  # $_[0] CTRL object
  # $_[1] Signals name
  #   Returns an array of implementations that aren't used because of their low priority
  #   (or an empty array if not available)
  ##################################################################################################
  sub CTRL_ImplGetLowPrio
  {
    my  ($self, $sigName) = @_;
    my  $loop;
    my  $prio = 0;
    my  $ret  = [];

    if(defined($self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}))
    {
      if($#{$self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}} == 0)
      {
        #There is only one implementation, this was used for configuration, therefore return an
        #empty array
        return [];
      }
      else
      {
        #Check for the lower prior implementations and push them into an array.
        #There are several implementations in the array, return the one with the highest prio
        foreach $loop (@{$self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}})
        {
          if($loop->{PRIO} > $prio)
          {
            #Implementation with high priority found, store it for later deleting
            $prio = $loop->{PRIO};
          }
        }
        #Okay, now the highest priority was found, copy all implementation with lower prio into
        #the return array
        foreach $loop (@{$self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}})
        {
          if($loop->{PRIO} < $prio)
          {
            #Impl with lower prio found, copy to return array
            push @{$ret}, $loop;
          }
        }
        return $ret;
      }
    }
    else
    {
      return [];
    }
  }

  ##################################################################################################
  # CTRL_ImplGetNumber
  #   Returns the number of implementations that configured with given signal name
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Returns the number of implementations that configured with given signal name
  #   or 0 if not available
  ##################################################################################################
  sub CTRL_ImplGetNumber
  {
    my  ($self, $sigName) = @_;
    if(defined($self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}))
    {
      return $#{$self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}};
    }
    else
    {
      return 0;
    }
  }

  ##################################################################################################
  # CTRL_ImplDel
  #   Deletes an implemenation
  # $_[0] CTRL object
  # $_[1] Signal name
  #   Returns 0 if the delete process went fine, else -1
  ##################################################################################################
  sub CTRL_ImplDel
  {
    my  ($self, $sigName) = @_;
    if(defined($self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName}))
    {
      delete $self->{CTRL}->{IMPLEMENTATIONS}->{USED}->{$sigName};
      return 0;
    }
    else
    {
      return -1;
    }
  }


{1;}
