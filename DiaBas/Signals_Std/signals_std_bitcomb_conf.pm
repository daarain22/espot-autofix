####################################################################################################
# signals_bitcomb_conf
# This package is used for handling the Signals bit combiner input data in form of a confdata hash.
# It checks all bitcombiner Signals found in the configuration hash and creates real bit combiner
# Signals from it.
####################################################################################################
package signals_bitcomb_conf;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;

####################################################################################################
# ReadConfig
# Checks the Bit Combiner Signals configuration input, the following checks will be executed:
#   Check if each BC Signal is valid
#   Check if no BC Signal occurs twice (no matter if as another BC, or std. or virtual Signal)
# $_[0] Pointer to configuration input (from key SIGNALS_BITCOMBINER_SIGNALS on)
# $_[1] Pointer to ctrl hash
# Returns nothing
####################################################################################################
sub ReadConfig
{
  my  ($ptConf, $ptCtrl)  = @_;
  my  $error  = "";
  my  %sigTmp = ();                 #Hash for storing all BC Signals with their file reference
  my  $freezeConfig = $ptCtrl->GetFreezeConf();
  signals_std_process::Debug("signals_bitcomb_conf::ReadConfig");

  if( defined($ptConf->{SIGNALS_BITCOMBINER_SIGNAL}) and
      ref($ptConf->{SIGNALS_BITCOMBINER_SIGNAL}) eq "ARRAY"
    )
  {
    #First of all, check for double occurance
    #All BC Signals will be looped once, and each of them will be stored in an array within the
    #hash %sigTmp{Name of the Signal}. Each entry that has more than one file reference means a
    #double configured BC Signal
    foreach my $bcSignal (@{$ptConf->{SIGNALS_BITCOMBINER_SIGNAL}})
    {
      my  $bcSigName = signals_common::Clean($bcSignal->{SIGNALS_BITCOMBINER_SIGNAL_NAME}{content});
      #Check the Signal name, this needs to be done as very first, to ensure, that two Signals
      #will possible have the same name after cleaning AFTER this double occurance check
      if(signals_common::CheckANSI($bcSigName, \$error, "DEFINE"))
      {
        #Valid Signal name
        if(!defined($sigTmp{$bcSigName}))
        {
          #Not yet in $sigTmp - create an empty array
          $sigTmp{$bcSigName} = {
                                  discarded =>  0,
                                  fileref   =>  [],
                                };
        }
        #Store the Signal together with it's file reference
        push @{$sigTmp{$bcSigName}{fileref}}, $bcSignal->{FileRef},
      }
    }
    #After this check, SigTmp shall contain a list of all BC Signals, if one Signal name occured
    #more than once, it'll have more than one entry in the array
    #Signals with invalid names aren't not stored, those will be ommited anyway, later.
    #%sigTmp will loook like this in the end:
    # %sigTmp =
    # (
    #   signalname1 =>  {
    #                     discarded => 0,
    #                     fileref => [fileref1],             - Single occurance
    #                   },
    #   signalname2 =>  {
    #                     discarded => 0,
    #                     fileref => [fileref2],             - Single occurance
    #                   },
    #   signalname1 =>  {
    #                     discarded => 0,
    #                     fileref => [fileref3,fileref4],    - Double occurance
    #                   },
    # );

    #Hash for storing the information
    #Check each bit combiner Signal for validity
    foreach my $bcSignal (@{$ptConf->{SIGNALS_BITCOMBINER_SIGNAL}})
    {
      #Fetch and clean the Signalname
      my  $bcSigName = signals_common::Clean($bcSignal->{SIGNALS_BITCOMBINER_SIGNAL_NAME}{content});
      my  $report;
      my  $error  = 0;
      my  $sigOK  = 1;
      my  $reportFailure  = "Error(s) when adding the referenced Messages to the " .
                            "Bit Combiner Signal:\n";


      #Check if the freeze configuration supports the Signals and store it (or not)
      if($freezeConfig->IsDiscardSignal($bcSigName))
      {
        #Store the Signal in the list of not used due to project usecase OEM and not being
        #present in the freeze configuration
        $freezeConfig->AddSignalUnusedInProject($bcSigName, $bcSignal->{FileRef});
      }
      else
      {

        if(CheckBitCombSignal($bcSignal, $ptCtrl, \$report))
        {

          ############################################################################################
          #First of all, check if the configured BC Signals exists already...
          ############################################################################################
          if(scalar(@{$sigTmp{$bcSigName}{fileref}}) > 1)
          {
            #The Signal is configured multiple times, time to dicard it...
            if($sigTmp{$bcSigName}{discarded} == 0)
            {
              #Configured BC Signal already exists as a BC Signal - omit
              $ptCtrl->AddBCSignalUnused( $bcSigName, $bcSignal->{Module},$bcSignal->{FileRef},
                                          "Signal is not unique. It was configured in the following " .
                                          "files:\n" . join("\n", @{$sigTmp{$bcSigName}{fileref}}));
              #Set the marker, that this Signal was discarded already
              $sigTmp{$bcSigName}{discarded}= 1;
            }
            else
            {
              #Signal is already discarded - no action needed
            }
          }
          elsif($ptCtrl->ExistsSignal($bcSigName))
          {
            ##########################################################################################
            #Configured BC Signal already exists as a std. Signal - discard
            ##########################################################################################
            $ptCtrl->AddBCSignalUnused( $bcSigName,$bcSignal->{Module}, $bcSignal->{FileRef},
                                        "Signal already exists as a standard Signal");
          }
          elsif($ptCtrl->ExistsVirtualSignal($bcSigName))
          {
            ##########################################################################################
            #Configured BC Signal already exists as a virtual Signal - discard
            ##########################################################################################
            $ptCtrl->AddBCSignalUnused( $bcSigName,$bcSignal->{Module}, $bcSignal->{FileRef},
                                         "Signal already exists as a virtual Signal");
          }
          else
          {
            #Signal is valid - create a new bitcombine Signal
            my  $newSig = signals_std_mcspsignal->New();
            #Set std. attributes
            $newSig->SetName($bcSigName);
            $newSig->SetDesc($bcSignal->{SIGNALS_BITCOMBINER_SIGNAL_DESC}{content});
            $newSig->SetFile($bcSignal->{FileRef});
			$newSig->SetModuleRef($bcSignal->{Module});

            {
              #Signal is not being discarded by the freeze configuration, go on with processing
              #Check if an external Signal number exists and if it's valid
              if(signals_conf_basetypes::IsValid
                  ("VI",
                    $bcSignal->{SIGNALS_BITCOMBINER_SIGNUM_EXT},
                    {
                      limlow => 0,
                      limhigh => 65535
                    }
                  )
                )
              {
                #Set in case it's valid
                $newSig->SetSigNumExt($bcSignal->{SIGNALS_BITCOMBINER_SIGNUM_EXT}{content});
              }

              #Fetch list of referenced Signals and build the list of bitfields
              my  $sigList  = $bcSignal->{SIGNALS_BITCOMBINER_SIGNALLIST};

              #Add all referenced Signals in this list, loop them all in order of destination bit
              foreach my $sigRef
                (sort {
                        $a->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}{content}
                        <=>
                        $b->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}{content}
                      }
                      @{$sigList->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL}}
                )
              {
                #Fetch referenced Signal and compumethod
                my  $sigName  = $sigRef->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME}{content};
                my  $signal   = $ptCtrl->GetSignal($sigName);
                my  $cm       = $ptCtrl->GetConv($signal->GetCMRef("DIA"));

                #Check if the signal has a float message, if yes, abort the build!
                my $sig_dt = $signal->GetDatatype();
                if($sig_dt eq "real32")
                {
                    signals_std_process::Exit
                        (
                            "Float Signals are not allowed to be included in BitCombiner Signals configuration.\n".
                            "The Bit combiner feature is not applicable to Signals of type float.\n".
                            "Please check the configuration of " . $sigName. "\n"
                        );
                }
                #Add Signal and conversion as new bitfield
                my  $tmp =  $newSig->AddBitField
                            (
                              signals_std_mcspsignal_bitfield->New
                              (
                                destinationbit  =>  $sigRef->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}{content},
                                sourcesignal    =>  $sigName,
                                sourcestartbit  =>  $cm->GetStartPos(),
                                sourcelength    =>  $cm->GetLength(),
                                sourcemessage   =>  $signal->GetLabel(),
                                sourcedatatype  =>  $signal->GetDatatype(),
                              ),
                              \$report
                            );
                #Check if adding the bitfield was successfull
                if(!$tmp)
                {
                  #Something went wrong, set an error marker and store the error report.
                  $sigOK = 0;
                  $reportFailure .= " - Signal: " . $sigName . ", error: " . $report . "\n";
                }
              }
              # Check for a defined the configure length of the BitCombiner Signal 
              if(defined($bcSignal->{SIGNALS_BITCOMBINER_LENGTH}{content}))
              {    
                # $Siglen is length of the BitCombiner signal, which is calculated internally 
                my $Siglen = $newSig->GetLength();
                if(($bcSignal->{SIGNALS_BITCOMBINER_LENGTH}{content}) < $Siglen)
                {
                    signals_std_process::Exit("\nLength of the configured BitCombiner signal ". $bcSigName . " is "
                    .$bcSignal->{SIGNALS_BITCOMBINER_LENGTH}->{content}.", which is lesser than the internally "
                    ."calculated signal length of ".$Siglen."\n".
                    "So please check the configuration of BitCombiner signal ".$bcSigName." in file ".$bcSignal->{FileRef}."\n");
                }
                elsif(($bcSignal->{SIGNALS_BITCOMBINER_LENGTH}{content})> 32)
                {
                    signals_std_process::Exit("\nConfigured length of BitCombiner signal ".$bcSigName.
                    " is exceeding the maximum limit of 32.\n".
                    "So please check the configuration of BitCombiner signal ".$bcSigName. "in file".$bcSignal->{FileRef}."\n");
                }
                else
                {
                    #Set the BitCombiner length
                    $newSig->SetLength($bcSignal->{SIGNALS_BITCOMBINER_LENGTH}{content});
                }
              }
              #If the Signal is fine after adding all bitfields - store it
              if($sigOK)
              {
                #No error happened when inserting the bitfield
                #Store the BC Signal in the Ctrl hash
                $ptCtrl->AddBCSignal($newSig);
              }
              else
              {
                #Store the BC Signal in the unused section of Ctrl hash
                $ptCtrl->AddBCSignalUnused($newSig->GetName(),$bcSignal->{Module}, $bcSignal->{FileRef}, $reportFailure);
              }
            }
          }
        }
        else
        {
          signals_common::Warn( "Bit Combiner Signal <<" .
                                $bcSignal->{SIGNALS_BITCOMBINER_SIGNAL_NAME}{content} .
                                ">> is invalid. Cause: " . $report);
          #Store the BC Signal in the unused section of Ctrl hash
          $ptCtrl->AddBCSignalUnused( $bcSignal->{SIGNALS_BITCOMBINER_SIGNAL_NAME}{content},$bcSignal->{Module},
                                      $bcSignal->{FileRef}, $report);
        }
      }
    }
  }
}
####################################################################################################
# CheckBitCombSignal
# Checks one Bit combiner Signal from the configuration and returns whether it is valid or not
# $_[0] Pointer to Bit combiner Signal hash
# $_[1] Pointer to report string
# Checks one Bit combiner Signal from the configuration and returns whether it is valid or not
# Returns:
#   0:  Invalid Signal, cause will be returned in report string
#   1:  Valid Signal
####################################################################################################
sub CheckBitCombSignal
{
  my  ($ptConf, $ptCtrl, $ptError) = @_;
  my  $retVal = 1;
  #Check for correct Signalname
  if(!signals_common::CheckANSI(signals_common::Clean($ptConf->{SIGNALS_BITCOMBINER_SIGNAL_NAME}{content}),
                                $ptError, "DEFINE"))
  {
    $retVal = 0;
  }
  #Check all referenced Signals
  my  $sigList  = $ptConf->{SIGNALS_BITCOMBINER_SIGNALLIST};
  my  $startBit = -1;

  my  $errorRef    = 0;
  my  $errorCM     = 0;
  my  $errorBF     = 0;
  my  $errorLZ     = 0;
  my  $reportGen= "Error in Bit Combiner Signal \"" .
                    $ptConf->{SIGNALS_BITCOMBINER_SIGNAL_NAME}{content} . "\"\n";
  my  $reportRef= "* Referenced Signals are not present:\n";
  my  $reportCM = "* Compumethod of referenced Signals is not of type \"binary\":\n";
  my  $reportBF = "* Interference of bitfields in the destination bitfield\n";
  my  $reportLZ = "* Referenced Signal has a length o zero Bits\n";


  #Loop all referenced Signals and check if they are present and if the bitfields are correct
  foreach my $sigRef (sort {
                              $a->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}{content}
                              <=>
                              $b->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}{content}
                            } @{$sigList->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL}})
  {
    my  $sigName = $sigRef->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME}{content};

    #Check if the referenced Signal exists
    if(!$ptCtrl->ExistsSignal($sigName))
    {
      $errorRef = 1;
      $reportRef .=  "  - " . $sigName . "\n";
    }
    else
    {
      #Fetch Signal and compumethod
      my  $signal = $ptCtrl->GetSignal($sigName);
      my  $cm     = $ptCtrl->GetConv($signal->GetCMRef("DIA"));

      #Check if the referenced Signal uses a binary conversion
      if($cm->GetType() ne "BINARY")
      {
        $errorCM  = 1;
        $reportCM .= "  - " . $sigName . "\n";
      }

      #Check if the referenced Signal uses a binary conversion of length 0 Bitd
      if($cm->GetLength() == 0)
      {
        $errorLZ  = 1;
        $reportLZ .= "  - " . $sigName . "\n";
      }

      #No error occured so far, so we continue checking the bitfield
      if(!$errorRef and !$errorCM and !$errorBF and !$errorLZ)
      {
        if($startBit == -1)
        {
          #Initial fetch of the destination position
          $startBit = $sigRef->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}{content} +
                      ($cm->GetLength());
        }
        else
        {
          #Check if the desired destination bit does not interfere with the latest startbit
          if($sigRef->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}{content} < $startBit)
          {
            #Next required destination bit is smaller then the next free bit - error
            $errorBF  = 1;
            $reportBF .= "  - " . $sigName . " is meant to be positioned at bit " .
                          $sigRef->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}{content} .
                          " but the next free bitposition is at " . $startBit . " \n";
          }

          #Increment the startbit for the next bitfield to be added
          $startBit = $sigRef->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}{content} +
                      ($cm->GetLength());



        }
      }
    }
  }

  #In case, an error has occured, store the error report and set the return value
  if($errorRef or $errorCM or $errorBF or $errorLZ)
  {
    $retVal = 0;
    $$ptError .= $reportGen . "\n";
    $$ptError .= $reportRef . "\n" if($errorRef);
    $$ptError .= $reportCM  . "\n" if($errorCM);
    $$ptError .= $reportBF  . "\n" if($errorBF);
    $$ptError .= $reportLZ  . "\n" if($reportLZ);

  }
  return $retVal;
}




{1;}
