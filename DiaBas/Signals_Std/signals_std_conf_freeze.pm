####################################################################################################
# Package "signals_std_conf_freeze"
#   Handling of the complete freeze configuration of one project.
#   It stores the complete freeze configuration input.
#   This is:
#   - General settings like project usecase
#   - List of all Signals that were freeze configure in the project
####################################################################################################
package signals_std_conf_freeze;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# List of supported value for the configuration element <SIGNALS_PROJECTUSECASE>
####################################################################################################
my  $supportedUseCases  =
{
  DIAP  =>  "",
  OEM   =>  "",
};

####################################################################################################
# New
# Create a new freeze configuration object
# $_[0] Class type
# $_[1] Configuration data as reference
# Return the new freeze configuration object (as reference)
####################################################################################################
sub New
{
  my  ($invocant, $ptConfig)  = @_;
  my  $class    = ref($invocant) || $invocant;
  my  $abortList  = {
                      doubledefined =>  [],
                      invalid       =>  [],
                    };
  my  $self =
  bless
  (
    {
      freezepresent   =>  0,
      projectusecase  =>  "DIAP",     #Default usecase is DIAP, in case no configuration is done
      freezesignals   =>  {},         #List of all freeze Signals
      errorlist       =>              #List of all faults that occured whilst checking
      {
        obdsignals    =>  {},
        wrongsigtype  =>  {},
        transferfailed=>  {},
      },
      unusedsignals   =>  {},
    }, $class);
  #Check if some configuration content is passed and parse it, else do nothing.
  if(defined($ptConfig))
  {
    $self->{freezepresent} = 1;
    #Check and set the usecase
    if(signals_conf_basetypes::IsValid("VT", $ptConfig->{SIGNALS_PROJECTUSECASE}))
    {
      my  $useCase = uc($ptConfig->{SIGNALS_PROJECTUSECASE}{content});
      if(defined($supportedUseCases->{$useCase}))
      {
        $self->{projectusecase} = $useCase;
      }
      else
      {
        signals_std_process::Exit(  "Error in freeze configuration: given " .
                                    "usecase " . $ptConfig->{SIGNALS_PROJECTUSECASE}{content} .
                                    " is not allowed. Supported usecases are:\n* " .
                                    join("\n* ", sort(keys(%{$supportedUseCases}))) . "\n");
      }
    }
    #Loop all Signals
    foreach my $signal (@{$ptConfig->{SIGNALS_FREEZESIGNALS}{SIGNALS_FREEZESIGNAL}})
    {
      if(!defined($self->{freezesignals}{$signal->{SIGNALS_FREEZESIGNAL_NAME}{content}}))
      {
        bless($signal, "signals_std_conf_freezesignal");
        $self->{freezesignals}{$signal->{SIGNALS_FREEZESIGNAL_NAME}{content}} = $signal;
        if($signal->Validate() != 1)
        {
          push @{$abortList->{invalid}},  {
                                            signame =>  $signal->{SIGNALS_FREEZESIGNAL_NAME}{content},
                                            fileref =>  $signal->{FileRef},
                                            reason  =>  $signal->GetInvalidityReason(),
                                          },
        }

      }
      else
      {
        #Signal name is defined already
        push @{$abortList->{doubledefined}}, {
                                                signame =>  $signal->{SIGNALS_FREEZESIGNAL_NAME}{content},
                                                fileref =>  $signal->{FileRef},
                                             };
      }
    }
    #Check if there were some double defined Signals
    if( scalar(@{$abortList->{doubledefined}}) > 0 or
        scalar(@{$abortList->{invalid}}) > 0
      )
    {
      my  $exitStr  = "";
      if( scalar(@{$abortList->{doubledefined}}))
      {
        #There were double defined Signals...
        $exitStr .=  signals_std_process::WhoAmI() . " error: Found several Signals in the freeze configuration which ".
                    "were double defined!!\nThe signals in question were:\n";
        foreach my $sig (@{$abortList->{doubledefined}})
        {
          $exitStr .= "* " . $sig->{signame} . " in file " . $sig->{fileref} . "\n";
        }
        $exitStr .= "\n";
      }
      if(scalar(@{$abortList->{invalid}}) > 0)
      {
        $exitStr .= signals_std_process::WhoAmI() . " error: Found several Signals in the freeze configuration which ".
                    "were configured invalid!!\nThe signals in question were:\n";
        foreach my $sig (@{$abortList->{invalid}})
        {
          $exitStr .=   "* " . $sig->{signame} . " in file " . $sig->{fileref} . "\n" .
                        "  Reason for invalidity:\n" . $sig->{reason} . "\n";
        }
        $exitStr .= "\n";

      }
      signals_std_process::Exit($exitStr);
    }
  }
  return $self;
}
####################################################################################################
# IsDiscardSignal
# Returns whether a Signal will be discarded due to freeze configuration
#
# Returns:
#   0:  Signal shall not be discarded due to project usecase and not being in the freeze config.
#   1:  Signal shall be discarded due to project usecase and not being in the freeze configuration
####################################################################################################
sub IsDiscardSignal
{
  my  ($self, $sigName) = @_;

  if($self->GetProjectUsecase() eq "OEM" and !$self->ExistsFreezeSignal($sigName))
  {
    #Project usecase means that the Signal shall be discarded as not present in the freeze config
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetProjectUsecase
# Returns the configured project usecase
# $_[0] Pointer to freeze config object
# Returns the configured project usecase
####################################################################################################
sub GetProjectUsecase
{
  my  ($self) = @_;
  return $self->{projectusecase};
}


####################################################################################################
# ExistsFreezeConfig
# Returns whether there is a freeze configuration at all
# $_[0] Pointer to freeze config object
#
# Returns:
#   1:  Yes, freeze configuration is present
#   0:  No freeze configuration at all
####################################################################################################
sub ExistsFreezeConfig
{
  my  ($self) = @_;
  return $self->{freezepresent};
}


####################################################################################################
# GetListFreezeSignals
#   Returns a list of all freeze Signal names
# $_[0] Pointer to freeze config object
#   Returns a list of all freeze Signal names as an array
####################################################################################################
sub GetListFreezeSignals
{
  my  ($self) = @_;
  return sort(keys(%{$self->{freezesignals}}));
}

####################################################################################################
# GetListFreezeSignals_Transfered
#   Returns a list of all freeze Signal names that have been transfered
# $_[0] Pointer to freeze config object
#   Returns a list of all freeze Signal names as an array
####################################################################################################
sub GetListFreezeSignals_Transfered
{
  my  ($self) = @_;
  my  @retAr  = ();
  foreach my $sigName (sort(keys(%{$self->{freezesignals}})))
  {
    push @retAr, $sigName if($self->{freezesignals}{$sigName}{transfer});
  }

  return @retAr;
}
####################################################################################################
# GetListFreezeSDSignals_Transfered
# Returns a list of all freeze Signal names that have special data configured
# $_[0] Pointer to freeze config object
#   Returns a list of all freeze Signal names as an array
####################################################################################################
sub GetListFreezeSDSignals_Transfered
{
  my  ($self) = @_;
  my  @retAr  = ();
  foreach my $sigName (sort(keys(%{$self->{freezesignals}})))
  {
    push @retAr, $sigName if(($self->{freezesignals}{$sigName}{transfer_sd}) ==1 );
  }
   return @retAr;
}

####################################################################################################
# GetListFreezeSignals_NotTransfered
#   Returns a list of all freeze Signal names that have not been transfered
# $_[0] Pointer to freeze config object
#   Returns a list of all freeze Signal names as an array
####################################################################################################
sub GetListFreezeSignals_NotTransfered
{
  my  ($self) = @_;
  my  @retAr  = ();
  foreach my $sigName (sort(keys(%{$self->{freezesignals}})))
  {
    push @retAr, $sigName if(!$self->{freezesignals}{$sigName}{transfer});
  }
  return @retAr;
}

####################################################################################################
# getFreezeSdNum
# Get the number of SD groups
# params:
#   - freezeConfig
#   - name as string
# returns:
#   - number of SD groups
####################################################################################################
sub getFreezeSdNum
{
    my $self = shift;
    my $name = shift;
    
    my $num = 0;
      
    my $fr = $self->GetFreezeSignal($name);
        
    if(defined $fr and exists $fr->{SIGNALS_FREEZESIGNAL_SDS})
    {
        return scalar @{$fr->{SIGNALS_FREEZESIGNAL_SDS}->{SIGNALS_FREEZESIGNAL_SD}};
    }
       
    return 0;
}

####################################################################################################
# checkMissingFreezeName
#   check if ETC_FREEZE_ELEMENT_NAME exists and not empty for all freeze elements
# $_[0] href to freezeConfig
####################################################################################################
sub checkMissingFreezeName
{
    my $self = shift;
    
    foreach my $fr_name ($self->GetListFreezeSignals())
    {   
        if($fr_name eq q{})
        {
            my $frsig = $self->GetFreezeSignal($fr_name);
            conf_process::Exit("Signals : SIGNALS_FREEZESIGNAL_NAME is missing in $frsig->{FileRef}");
        }
    } 
    
}

####################################################################################################
# GetFreezeSignal
#   Returns one freeze Signal by it's name
# $_[0] Pointer to freeze config object
# $_[1] Name of the freeze Signal
# Returns the Signal object or an empty hash if the name is not present
####################################################################################################
sub GetFreezeSignal
{
  my  ($self, $sigName) = @_;
  if(defined($self->{freezesignals}{$sigName}))
  {
    return $self->{freezesignals}{$sigName};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# ExistsFreezeSignal
#   Returns if a freeze Signal name exists in the list
# $_[0] Pointer to freeze config object
# $_[1] Name of the freeze Signal
# Returns:
#   1:  Signal name exists
#   0:  Signal name does not exist
####################################################################################################
sub ExistsFreezeSignal
{
  my  ($self, $sigName) = @_;
  if(defined($self->{freezesignals}{$sigName}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# AddFaultyTransfer
# Adds a Signal where the freeze parameter transfer failed for some reason
# $_[0] Pointer to freeze config object
# $_[1] Name of the Signal
# $_[2] Pointer to report list
# Returns nothing
####################################################################################################
sub AddFaultyTransfer
{
  my  ($self, $sigName, $ptReport)  = @_;
  if(!defined($self->{errorlist}{transferfailed}{$sigName}))
  {
    $self->{errorlist}{transferfailed}{$sigName} = [];
  }
  foreach my $report (@{$ptReport})
  {
    push @{$self->{errorlist}{transferfailed}{$sigName}}, $report;
  }
}
####################################################################################################
# GetNumberFaultyTransfer
# Returns the number of Signal names that were transfered faulty
# $_[0] Pointer to freeze config object
# Returns the list of Signal names that were transfered faulty
####################################################################################################
sub GetNumberFaultyTransfer
{
  my  ($self) = @_;
  return scalar(keys(%{$self->{errorlist}{transferfailed}}));
}

####################################################################################################
# GetListFaultyTransfer
# Returns the list of Signal names that were transfered faulty
# $_[0] Pointer to freeze config object
# Returns the list of Signal names that were transfered faulty
####################################################################################################
sub GetListFaultyTransfer
{
  my  ($self) = @_;
  if(scalar(keys(%{$self->{errorlist}{transferfailed}})) == 0)
  {
    return ();
  }
  else
  {
    return sort(keys(%{$self->{errorlist}{transferfailed}}));
  }
}
####################################################################################################
# GetFaultyTransferReasonPerSignal
# Returns the list of faults for a Signal
# $_[0] Pointer to freeze config object
# $_[1] Name of the Signal
#
# Returns the list of faults for a Signal
####################################################################################################
sub GetFaultyTransferReasonPerSignal
{
  my  ($self, $sigName) = @_;
  if(defined($self->{errorlist}{transferfailed}{$sigName}))
  {
    return $self->{errorlist}{transferfailed}{$sigName};
  }
  else
  {
    return [];
  }
}

####################################################################################################
# AddSignalUnusedInProject
# Stores a Signal in the list of unsupported Signals due to project usecase "OEM"
# $_[0] Pointer to freeze config object
# $_[1] Pointer to Signal
# Returns nothing
####################################################################################################
sub AddSignalUnusedInProject
{
  my  ($self, $sigName, $fileRef)  = @_;
  $self->{unusedsignals}{$sigName} =
  {
    signame =>  $sigName,
    fileref =>  $fileRef,
  };
}

####################################################################################################
# GetListSignalNamesUnusedInProject
# Returns a list of unused Signal names in the project
# $_[0] Pointer to freeze config object
#
# Returns a list of unused Signal names in the project as an array
####################################################################################################
sub GetListSignalNamesUnusedInProject
{
  my  ($self) = @_;
  return sort(keys(%{$self->{unusedsignals}}));
}
####################################################################################################
# GetSignalUnusedInProject
# Returns an unused Signal in the project by it's name
# $_[0] Pointer to freeze config object
# $_[1] Signal name
# Returns an unused Signal in the project by it's name
####################################################################################################
sub GetSignalUnusedInProject
{
  my  ($self, $sigName) = @_;
  if(defined($self->{unusedsignals}{$sigName}))
  {
    return $self->{unusedsignals}{$sigName};
  }
  else
  {
    return bless({}, "signals_element");
  }
}
####################################################################################################
# GetNumberSignalNamesUnusedInProject
# Returns the number of unused Signal names in the project
# $_[0] Pointer to freeze config object
#
# Returns the number of unused Signal names in the project
####################################################################################################
sub GetNumberSignalNamesUnusedInProject
{
  my  ($self) = @_;
  return scalar(keys(%{$self->{unusedsignals}}));
}




{1;}
