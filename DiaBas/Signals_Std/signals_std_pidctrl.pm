package signals_std_pidctrl_common;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;

####################################################################################################
# Common check subroutines
####################################################################################################

####################################################################################################
# isoverlong
#   Checks databyte passed is overlong or not
#
# $_[0] databyte configured to a Signal
#
####################################################################################################

sub isoverlong
{
   my ($str)=@_; 
   my @substr = split(",",$str);
 
   my $flag = 0;

    foreach my $elem (@substr)
    {
        if($elem =~ /[A-Z][1-9]/)
        {
            $flag =1;
        
        }
    }
    
    if($flag == 1)
    {
        return 1;
    }
}

####################################################################################################
# isvalidlengthforoverlongdatabyte
#   Checks length passed for a signal associated with overlong PID is valid  or not.
#
# $_[0] length configured to a Signal
#
####################################################################################################

sub isvalidlengthforoverlongdatabyte
{
    my ($str,$length,$sigName)=@_;
    my @substr = split(",",$str);
    my $calcLength = @substr;
    if($length > $calcLength*8)
    {
        conf_process::Exit("The databyte ".$str." has to hold only ".$calcLength." bytes. But the output length configured is ".$length." bits. Correct signal ".$sigName." configuration");
    }
}
####################################################################################################
# HandlePID
#   Checks PIDs for all exisiting signals
#   - Check whether a number was configured, if not assign a default value
#   - Check whether a signal was configured beforehand with this PID and this index
# $_[0] Pointer to CTRL object
#
####################################################################################################
sub HandlePID
{
  my  ($PtCtrl) = @_;
  my  $sigName;
  my  $signal;
  my  $tempPID;
  my  $tempPIDidx;
  my  $temp;
  my  %pidtable;
  my  %overlongpidtable;
  my  %overlongrelpidtable;
  my  $databyte;
  my  $result;
  my  $string;
  my  $lstPIDAbs  = {};
  my  $lstPIDRel  = {};
  my  $lstPIDAll  = {};
  my  $lstBCPIDs  = {};

  my  $lstPIDNew  = {};
  my  $errors = {};
  my  $errorsRange = {};
  my  $errorsSupport = {};
  my $i;
  my $j;
  my $prevdatabyte = 'A';
  my $prevendbit;
  my $startbitabs;
  my $endbitabs;
  my $length;
  signals_std_process::Debug("PID handling, sampling and parsing all PID configuration");
  ##################################################################################################
  # Step A)
  # First of all - loop all Signals, check if they have a PID and put them into two separate lists,
  # depending on the addressing method (relative/absolute) and collect the overlong pids
  ##################################################################################################
  foreach $sigName ($PtCtrl->GetSignals())
  {
      $signal = $PtCtrl->GetSignal($sigName);
      $tempPID = $signal->GetPID();
      if($tempPID != -1)
      {
		 my $ext_DIA = $signal->GetExternType("DIA");
		 my $ext_CAN = $signal->GetExternType("CAN");
		 if(($ext_DIA eq "0xE0") || ($ext_CAN eq "0xE0"))
		 {
		    signals_std_process::Exit
			       (
					"Signal \"" . $sigName ."\" was configured to be part of PID\$" . signals_common::Dez2Hex($tempPID).
					", but this has external value representation of type float which is not accepted. The external representation of OBD signals should be integers"
				   );
		 }
          $pidtable{$tempPID} = {};
      }
  }
  foreach $sigName ($PtCtrl->GetSignals())
  {
      $signal = $PtCtrl->GetSignal($sigName);
      $tempPID = $signal->GetPID();
	  $databyte = $signal->GetPIDDatabyte();
	  my $bitpos = $signal->{'NUMBERS'}->{'PID_BITPOS'};
      my $length = $signal->GetLength('DIA');
      my %tempH;
	  
      $tempH{$sigName} = $length;
      
      #Check if the PID is absolutely addressed(existence of databyte).
	  if($databyte ne -1)
	  {
	    #Check if the same databyte under the same PID is configured by other signal .
        if(exists($pidtable{$tempPID}->{$databyte})&& $bitpos eq 0)
          {
           my @existingSigName = keys(%{$pidtable{$tempPID}->{$databyte}});
           #conf_process::Exit(" The databyte ".$databyte." of the signal ".$sigName." is already configured by another signal".$existingSigName[0]." . Please correct it");
        
              conf_process::Exit(
                          "*" x (signals_constants->C_FILE_LINELENGTH) . "\n".
                          "Abortion of " . signals_std_process::WhoAmI() .
                          " due to the following reason:\n".
                          "  Signal \"" . $sigName . "\" does not fit at configured databyte as this is ".
                          "already occupied by another Signal.\n".
                          "  Aimed databyte for " . $sigName . ": " . $databyte .
                          "\n  Signal \"" . $existingSigName[0] .
                          "\" occupies the databyte(s): " .
                          $databyte.
                          " already.\n" .
                          "*" x (signals_constants->C_FILE_LINELENGTH)
                        );
        
            }
	    # check if B1 and B or similar to it are configured . as it  is double occurence . Crash the build
        if((defined($pidtable{$tempPID}->{substr($databyte,0,1)}))&& $bitpos eq 0 ) 
         {
           my @existingSigName = keys(%{$pidtable{$tempPID}->{substr($databyte,0,1)}});
           my $existingsignal = $PtCtrl->GetSignal($existingSigName[0]);
           my $existingdatabyte =$existingsignal->{'NUMBERS'}->{'PID_DATABYTE'};
           conf_process::Exit(" The databyte ".$databyte." of the signal ".$sigName." is an  identical databyte to ".$existingdatabyte." of signal".$existingSigName[0]." .Please correct it as it is considered as double occurence 
           of single databyte.");
         }
	    #check if B and B1 or similar to it are configured . as it  is double occurence . Crash the build 
        if((substr($databyte,1,1) eq '')) 
         {
            my $flag = 0;
            if((defined($pidtable{$tempPID}->{$databyte."1"})) or (defined($pidtable{$tempPID}->{$databyte."2"})) or (defined($pidtable{$tempPID}->{$databyte."3"})) or (defined($pidtable{$tempPID}->{$databyte."4"})))
            {
                if((defined($pidtable{$tempPID}->{$databyte."1"})) )
                {
                    $flag = 1;
                }
                if(defined($pidtable{$tempPID}->{$databyte."2"})) 
                {
                    $flag = 2;
                }
                if(defined($pidtable{$tempPID}->{$databyte."3"})) 
                {
                    $flag =3;
                }
                if(defined($pidtable{$tempPID}->{$databyte."4"}))
                {
                    $flag =4;
                }
                my @existingSigName = keys(%{$pidtable{$tempPID}->{$databyte.$flag}});
                my $existingsignal = $PtCtrl->GetSignal($existingSigName[0]);
                my $existingdatabyte =$existingsignal->{'NUMBERS'}->{'PID_DATABYTE'};
                conf_process::Exit(" The databyte ".$databyte." of the signal ".$sigName." is an identical databyte to ".$existingdatabyte." of signal".$existingSigName[0]." .Please correct it as it is considered as double occurence 
                of single databyte.");
            }
	    	# Check if B and B1,B2 or similar to it  are configured for two different signals
	    	if((defined($pidtable{$tempPID}->{$databyte."1,".$databyte."2"})) or (defined($pidtable{$tempPID}->{$databyte."2,".$databyte."3"})) or (defined($pidtable{$tempPID}->{$databyte."3,".$databyte."4"})) )
            {
                 if((defined($pidtable{$tempPID}->{$databyte."1,".$databyte."2"})) )
                {
                    $flag = $databyte."1,".$databyte."2";
                }
                if(defined($pidtable{$tempPID}->{$databyte."2,".$databyte."3"})) 
                {
                    $flag = $databyte."2,".$databyte."3";
                }
                if(defined($pidtable{$tempPID}->{$databyte."3,".$databyte."4"})) 
                {
                    $flag =$databyte."3,".$databyte."4";
                }
                my @existingSigName = keys(%{$pidtable{$tempPID}->{$flag}});
                my $existingsignal = $PtCtrl->GetSignal($existingSigName[0]);
                my $existingdatabyte =$existingsignal->{'NUMBERS'}->{'PID_DATABYTE'};
                conf_process::Exit(" The databyte ".$databyte." of the signal ".$sigName." is an identical databyte to ".$existingdatabyte." of signal".$existingSigName[0]." .Please correct it as it is considered as double occurence 
                of single databyte.");
            }
    		# Check if B and B1,B2,B3 or similar to it are configured for two different signals
            if((defined($pidtable{$tempPID}->{$databyte."1,".$databyte."2,".$databyte."3"})) or (defined($pidtable{$tempPID}->{$databyte."2,".$databyte."3,".$databyte."4"})) )
            {
                if((defined($pidtable{$tempPID}->{$databyte."1,".$databyte."2,".$databyte."3"})) )
                {
                    $flag =$databyte."1,".$databyte."2,".$databyte."3";
                }
                if(defined($pidtable{$tempPID}->{$databyte."2,".$databyte."3,".$databyte."4"})) 
                {
                    $flag = $databyte."2,".$databyte."3,".$databyte."4";
                }
                my @existingSigName = keys(%{$pidtable{$tempPID}->{$flag}});
                my $existingsignal = $PtCtrl->GetSignal($existingSigName[0]);
                my $existingdatabyte =$existingsignal->{'NUMBERS'}->{'PID_DATABYTE'};
                conf_process::Exit(" The databyte ".$databyte." of the signal ".$sigName." is an identical databyte to ".$existingdatabyte." of signal".$existingSigName[0]." .Please correct it as it is considered as double occurence 
                of single databyte.");
            }
		    # Check if B and B1,B2,B3,B4 or similar to it are configured for two different signals
            if((defined($pidtable{$tempPID}->{$databyte."1,".$databyte."2,".$databyte."3,".$databyte."4"})))
            {
                my @existingSigName = keys(%{$pidtable{$tempPID}->{$databyte."1,".$databyte."2,".$databyte."3,".$databyte."4"}});
                my $existingsignal = $PtCtrl->GetSignal($existingSigName[0]);
                my $existingdatabyte =$existingsignal->{'NUMBERS'}->{'PID_DATABYTE'};
                conf_process::Exit(" The databyte ".$databyte." of the signal ".$sigName." is an identical databyte to ".$existingdatabyte." of signal".$existingSigName[0]." .Please correct it as it is considered as double occurence 
                of single databyte.");
        
            }
         }
	}
     %{$pidtable{$tempPID}->{$databyte}} = %tempH;
     delete($tempH{$sigName});
  }
   # Create the overlong pid table which has the list of all PIDs which are considered as overlong .
   foreach $i (%pidtable)
   {
        foreach my $dt (keys(%{$pidtable{$i}}))
        {
            if(isoverlong($dt))
            {
                $overlongpidtable{$i} = $pidtable{$i};
                last;
            }
        }
        
   }
   # Assigning of bit offset positions for a normal PID
  foreach $sigName ($PtCtrl->GetSignals())
  {
    signals_std_process::Debug("Looping Signal: " . $sigName);
    #Fetch the Signal and it's PID
    $signal = $PtCtrl->GetSignal($sigName);
    $tempPID = $signal->GetPID();
    #Check if there is a PID assigned to the Signal
    if(!(defined($overlongpidtable{$tempPID})))
    {
       if($tempPID != -1)
       {
            #Create an empty PID entry for each PID in the resulting PID list
            $lstPIDAll->{$tempPID} = {};
            #Check the implementation type
            if($signal->GetPIDImplementation() eq signals_constants->PIDIMPLTYPE_ABS)
            {
    

                my  $endbitabs    = $signal->GetPIDEndBitAbsolute();
                my  $startbitabs  = $signal->GetPIDStartBitAbsolute();
                my  $impl         = $PtCtrl->CTRL_ImplGet($sigName);

        if($PtCtrl->GetISOConfPresence() == 1)
        {
          my  $isoConf  = $PtCtrl->GetISOConf();
          #Fetch PID object
          my  $pid  = $isoConf->GetPID($tempPID);

          if($PtCtrl->GetSupportByteRemoval() == 1 and $pid->HasSupportInfo())
          {
            #PID with support info, check for interference with Signal configuration
            my  @suppRange = $pid->GetSupportRange();
            #If the startbit of the Signal is within the support element, the Signal is at least part
            #of it....
            if(signals_common::InRange($startbitabs, $suppRange[0], $suppRange[1], 0) == 0)
            {
              signals_std_process::Debug("  Startbit is within support range");
              #Signal is within support element
              #Now check if it is completely within the support element or extends over it.
              if(signals_common::InRange($endbitabs, $suppRange[0], $suppRange[1], 0) == 0)
              {
                signals_std_process::Debug("  Endbit also, remove support info from Signal");
                #The Signal is completely within the support element, this is fine, the PID config
                #will simply be removed...
                $signal->SetPID(-1);
                $signal->SetPIDIdx(-1);
                $signal->SetPIDDatabyte("");
                $signal->AddHint(
                                  "Signal was part of the support info byte(s) of PID " . $tempPID .
                                  ". Providing the support info of a PID is no longer needed as " .
                                  "this info is dynamically calculated by I15031."
                                );
                #Store the Signal in the list of all that got the support info removed
                $PtCtrl->PID_AddSupportSignal($signal->GetName());

                #Fixed placeholder for support info - this prevents having a gap at the start of the
                #PID but will be ignored in the later process
                $lstPIDAbs->{$tempPID}{"Reserved for support Signal"} =
                {
                  startbyte   =>  "A",
                  startbit    =>  $suppRange[0],
                  length      =>  $suppRange[1] - $suppRange[0] + 1,
                  sigtype     =>  signals_constants->SIGNALS_TYPE_NORMAL,
                  endbitabs   =>  $suppRange[1],
                  startbitabs =>  $suppRange[0],
                  issupport   =>  1,
                };
                next;
              }
              else
              {
                signals_std_process::Debug("  Endbit outside support info - failure");
                #Store PID and Signal in the error list for later abortion of the SWB
                $errorsSupport->{$tempPID}{$sigName} =
                {
                  support =>
                  {
                    byte      =>  ConvertPosition2DataByte($suppRange[0]),
                    startbit  =>  $suppRange[0],
                    endbit    =>  $suppRange[1],
                  },
                  signal  =>
                  {
                    byte      =>  $signal->GetPIDDatabyte(),
                    startbit  =>  $signal->GetPIDBitPos(),
                    endbit    =>  ($signal->GetPIDBitPos() + $signal->GetLength("DIA") - 1),
                  },
                };
                next;
              }
            }
          }
		}
                #Check for BC signals
                if($signal->GetBCCandidate() == 1)
                {
                    #All Signals that carry a bit position, are stored in a separate hash
                    $lstBCPIDs->{$tempPID}{$signal->GetPIDDatabyte()}{$signal->GetPIDBitPos()} =
                    {
                        signame   =>  $sigName,
                        siglength =>  $signal->GetLength(signals_constants->SIGNALS_STANDARD_TYPE_DIA),
                    };
                }
                else
                {
                    signals_std_process::Debug("  Adding Signal to list of absolute addressed");
                    #If nothing failed so far, add the Signal to the list of absolute PIDs
                    $lstPIDAbs->{$tempPID}{$sigName} =
                    {
                    startbyte   =>  $signal->GetPIDDatabyte(),
                    startbit    =>  $signal->GetPIDBitPos(),
                    length      =>  $signal->GetLength(signals_constants->SIGNALS_STANDARD_TYPE_DIA),
                    sigtype     =>  $signal->GetClassType(),
                    endbitabs   =>  $endbitabs,
                    startbitabs =>  $startbitabs,
                    issupport   =>  0,
                    };

                }
            }
            else
            {
                #Check if ISO conf is present, support info removal is switched on and if the Signal is
                #placed on the support element of the PID
                if(
                    ($PtCtrl->GetISOConfPresence() == 1) and
                    ($PtCtrl->GetSupportByteRemoval() == 1) and
                    ($PtCtrl->GetISOConf()->GetPID($tempPID)->HasSupportInfo()) and
                    ($signal->GetPIDIdx() == 0)
                  )
                {
                    #Fetch the range of the support element
                    my  @suppRange = $PtCtrl->GetISOConf()->GetPID($tempPID)->GetSupportRange();
                    ##########################################################################################
                    # Check if the length of the Signal is less than the length of the support element
                    # hmn2fe: Note: this check is not fully sufficient in case a support element is not
                    #         placed in byte A and is not starting at bit position 0 in byte A. If that ever
                    #         happens, this check needs to be extended. For current SAE norms, this is fine.
                    #         Therefore we keep that simply check
                    ##########################################################################################
                    if($signal->GetLength("DIA") <= ($suppRange[1] - $suppRange[0] + 1))
                    {
                        #Relative Signal in bitmapped PID on index 0 - can be a support Signal, only - remove it
                        $signal->SetPID(-1);
                        $signal->SetPIDIdx(-1);
                        $signal->SetPIDDatabyte("");
                        $signal->AddHint(
                                        "Signal was part of the support info byte(s) of PID " . $tempPID .
                                        ". Providing the support info of a PID is no longer needed as " .
                                        "this info is dynamically calculated by I15031."
                                         );
                        #Store the Signal in the list of all that got the support info removed
                        $PtCtrl->PID_AddSupportSignal($signal->GetName());
                    }
                    else
                    {
                        #Signal is longer than the support range...
                        signals_std_process::Debug("  Endbit outside support info - failure");
                        #Store PID and Signal in the error list for later abortion of the SWB
                        $errorsSupport->{$tempPID}{$signal->GetName()} =
                        {
                        support =>
                        {
                            byte      =>  ConvertPosition2DataByte($suppRange[0]),
                            startbit  =>  $suppRange[0],
                            endbit    =>  $suppRange[1],
                        },
                        signal  =>
                        {
                            byte      =>  "A",
                            startbit  =>  0,
                            endbit    =>  ($signal->GetLength("DIA") - 1),
                        },
                        };
                    }
                }
                else
                {
                    signals_std_process::Debug("  Adding Signal to list of relative addressed");
                    #Relative adressing, no checking for those at this stage, simply store it
                    $lstPIDRel->{$tempPID}{$sigName} =
                    {
                        idx     =>  $signal->GetPIDIdx(),
                        length  =>  $signal->GetLength(signals_constants->SIGNALS_STANDARD_TYPE_DIA),
                        sigtype =>  $signal->GetClassType(),
                    };
                }
            }
        }
    }
  }
  # Create a Hash which contains Relative addressed PID with length greater than 26 bytes
  foreach my $pidnum (keys(%{$lstPIDRel}))
  {
        my $length =0 ;
        
        foreach my $signame (keys(%{$lstPIDRel->{$pidnum}}))
        {
                
                $length += $lstPIDRel->{$pidnum}{$signame}{length} ;
        }
        if($length > 208)
        {
                $overlongrelpidtable{$pidnum} = $lstPIDRel->{$pidnum};
        }
  }
#overlong table is created . Now based on the configured databytes sort them and assign bit positions in the PID 			
foreach my $pidnum (%overlongpidtable)
  {
     my $count =0 ;  # to verify that the script checks for databyte A only once.
     $prevendbit=0;
     $prevdatabyte = 'A';
     $startbitabs=0;

    foreach my $databyte (sort(keys(%{$overlongpidtable{$pidnum}})))
    {
            
       
        foreach my $sigName ((keys(%{$overlongpidtable{$pidnum}{$databyte}})))
        {
		    # Check if a PID has both Absolute and relative configurations in it.
            if($databyte eq -1) 
            {

            conf_process::Exit(	"*" x (signals_constants->C_FILE_LINELENGTH) . "\n".
                                    "For an overlong PID ".$pidnum." use either Relative Addressing or Absolute addressing to configure all Signals. The combination of both is not supported.
                                    For Signal ".$sigName.", the databyte is left unconfigured, while the other signals have databytes configured. 
                                    If the intention is to configure this Signal relatively, then all Signals associated with this PID have to be relatively addressed, or change this Signal's addressing to absolute.\nFileref:"
                                    .$signal->{FILEREF}->{IMPLEMENTATION}."\n". "*" x (signals_constants->C_FILE_LINELENGTH)
                              );
            }
			# Check if for any databyte in a overlong PID is bitsampled . 
            $signal = $PtCtrl->GetSignal($sigName);
           if($signal->GetBCCandidate() == 1)
           {
                        conf_process::Exit(	"*" x (signals_constants->C_FILE_LINELENGTH) . "\n".
                                    "The Signal ".$sigName.", corresponds to a PID which is considered to be Overlong .The MCSP concept of signals is not supported for overlong Pids . Remove SIGNALS_PID_BITSAMPLE_BITPOS from configuration.
                                    Fileref:"
                                    .$signal->{FILEREF}->{IMPLEMENTATION}."\n". "*" x (signals_constants->C_FILE_LINELENGTH)
                              );
           }
             $length = $overlongpidtable{$pidnum}{$databyte}{$sigName};
			 # Verify the length configured to the signal is valid or not
			 isvalidlengthforoverlongdatabyte($databyte,$length,$sigName);
            if($databyte eq 'A')
            {

                $startbitabs=0;
                $endbitabs=$startbitabs + $length-1;
                $lstPIDAbs->{$pidnum}{$sigName} ={
                                                    startbyte   =>  'A',
                                                    startbit    =>  0,
                                                    length      =>  $length,
                                                    sigtype     =>  0,
                                                    endbitabs   =>  $endbitabs,
                                                    startbitabs =>  $startbitabs,
                                                    issupport   =>  0,
                                                  };
                $count++;
                $prevendbit = $endbitabs;

            }
			# Check if this databyte is adjacent to the Previous databyte . Adjacent databytes are B,C,D etc
            elsif(ord(substr($databyte,0,1))-ord(substr($prevdatabyte,0,1)) == 1) 
            {
                if($count == 0)
                {

                    $startbitabs = 8;
                    $prevendbit = $startbitabs-1;
                    $count++;
                }
				# Check if the databyte is overlong or normal
                if(substr($databyte,0,2) =~ /[A-Z][1-4]/)
                {
                   my $num = substr($databyte,1,1);
                   if($num gt 1)
                   {
                   
                        $startbitabs = $prevendbit+1;
                        $endbitabs = $startbitabs+(8*($num-1))-1;
                        $startbitabs=$endbitabs+1;
                        $endbitabs=$startbitabs+$length-1;
                        $lstPIDAbs->{$pidnum}{$sigName} ={
                                                    startbyte   =>  $databyte,
                                                    startbit    =>  0,
                                                    length      =>  $length,
                                                    sigtype     =>  0,
                                                    endbitabs   =>  $endbitabs,
                                                    startbitabs =>  $startbitabs,
                                                    issupport   =>  0,
                                                  };
                    $prevendbit = $endbitabs;							  

                    }
                    else
                    {

                        $startbitabs=$prevendbit+1;
                        $endbitabs=$startbitabs+$length-1;
                        $lstPIDAbs->{$pidnum}{$sigName} ={
                                                    startbyte   =>  $databyte,
                                                    startbit    =>  0,
                                                    length      =>  $length,
                                                    sigtype     =>  0,
                                                    endbitabs   =>  $endbitabs,
                                                    startbitabs =>  $startbitabs,
                                                    issupport   =>  0,
                                                  };
                        $prevendbit = $endbitabs ;
            
                    }
                }
				# Normal Databyte !! Directly add the corresponding offset in the PID
                else
                {
                    $startbitabs=$prevendbit+1;
                        $endbitabs=$startbitabs+$length-1;
                        $lstPIDAbs->{$pidnum}{$sigName} ={
                                                    startbyte   =>  $databyte,
                                                    startbit    =>  0,
                                                    length      =>  $length,
                                                    sigtype     =>  0,
                                                    endbitabs   =>  $endbitabs,
                                                    startbitabs =>  $startbitabs,
                                                    issupport   =>  0,
                                                  };
                    $prevendbit = $endbitabs;
                }
                
            }
			# Check if the current databyte is not adjacent 
            elsif(ord(substr($databyte,0,1))-ord(substr($prevdatabyte,0,1)) != 1)
            {
			    if($count == 0)
                {

                    $startbitabs = 8;
                    $prevendbit = $startbitabs-1;
                    $count++;
                }
                # Check if the databyte and the previous databyte are with in the range of same alphabet 
                if(ord(substr($databyte,0,1))-ord(substr($prevdatabyte,0,1)) == 0)
                {
                    my $lastbyteprev = substr($prevdatabyte,-2,2); # returns last two characters of the string.
                    my $num = substr($databyte,1,1) - substr($lastbyteprev,1,1);
                    if($num gt 1)
                   {
                   
                        $startbitabs = $prevendbit+1;
                        $endbitabs = $startbitabs+(8*($num-1))-1;
                        $startbitabs=$endbitabs+1;
                        $endbitabs=$startbitabs+$length-1;
                        $lstPIDAbs->{$pidnum}{$sigName} ={
                                                    startbyte   =>  $databyte,
                                                    startbit    =>  0,
                                                    length      =>  $length,
                                                    sigtype     =>  0,
                                                    endbitabs   =>  $endbitabs,
                                                    startbitabs =>  $startbitabs,
                                                    issupport   =>  0,
                                                  };
                    $prevendbit = $endbitabs;							  

                    }
                    else
                    {

                        $startbitabs=$prevendbit+1;
                        $endbitabs=$startbitabs+$length-1;
                        $lstPIDAbs->{$pidnum}{$sigName} ={
                                                    startbyte   =>  $databyte,
                                                    startbit    =>  0,
                                                    length      =>  $length,
                                                    sigtype     =>  0,
                                                    endbitabs   =>  $endbitabs,
                                                    startbitabs =>  $startbitabs,
                                                    issupport   =>  0,
                                                  };
                        $prevendbit = $endbitabs ;
            
                    }
                }
				# Check if the databyte and previous databyte are not under same alphabet .
                else
                {
                    my $diff = ord(substr($databyte,0,1))-ord(substr($prevdatabyte,0,1))-1;
                    $startbitabs = $prevendbit+1;
                    $prevendbit = $startbitabs+(32*$diff)-1;

                    if(substr($databyte,0,2) =~ /[A-Z][1-4]/)
                    {
                       my $num = substr($databyte,1,1);
                       if($num gt 1)
                       {
                   
                          $startbitabs = $prevendbit+1;
                          $endbitabs = $startbitabs+(8*($num-1))-1;
                          $startbitabs=$endbitabs+1;
                          $endbitabs=$startbitabs+$length-1;
                          $lstPIDAbs->{$pidnum}{$sigName} ={
                                                    startbyte   =>  $databyte,
                                                    startbit    =>  0,
                                                    length      =>  $length,
                                                    sigtype     =>  0,
                                                    endbitabs   =>  $endbitabs,
                                                    startbitabs =>  $startbitabs,
                                                    issupport   =>  0,
                                                  };
                          $prevendbit = $endbitabs;							  

                        }
                        else
                        {

                            $startbitabs=$prevendbit+1;
                            $endbitabs=$startbitabs+$length-1;
                            $lstPIDAbs->{$pidnum}{$sigName} ={
                                                    startbyte   =>  $databyte,
                                                    startbit    =>  0,
                                                    length      =>  $length,
                                                    sigtype     =>  0,
                                                    endbitabs   =>  $endbitabs,
                                                    startbitabs =>  $startbitabs,
                                                    issupport   =>  0,
                                                  };
                            $prevendbit = $endbitabs ;
                
                        }
                    }
                    else
                    {

                        $startbitabs=$prevendbit+1;
                        $endbitabs=$startbitabs+$length-1;
                        $lstPIDAbs->{$pidnum}{$sigName} ={
                                                    startbyte   =>  $databyte,
                                                    startbit    =>  0,
                                                    length      =>  $length,
                                                    sigtype     =>  0,
                                                    endbitabs   =>  $endbitabs,
                                                    startbitabs =>  $startbitabs,
                                                    issupport   =>  0,
                                                  };
                        $prevendbit = $endbitabs ;
            
                    }
                }
                
            }
            # Increase the length of offset incase , the length configured is less than what it should actually hold . 
            if(length($databyte) > 2)
            {
                
                my @dt  = split(',' , $databyte);
                my $len = @dt;
        
                my $actuallength = $len * 8 ; 
                if ($length < $actuallength)
                {
                    my $diff = $actuallength - $length;
                    $prevendbit=$prevendbit + $diff ;
                }
            }
            $prevdatabyte = $databyte;
        }
    }
}
  ##################################################################################################
  # Step 0.5 - Add all BC Signals
  ##################################################################################################
  foreach my $pid (sort({$a <=> $b} keys(%{$lstBCPIDs})))
  {
    my  $failure = 0;
    my  $failureReport = "PID " . $pid . " was discarded for the following reason(s):\n";
    foreach my $dataByte (sort({$a cmp $b} keys(%{$lstBCPIDs->{$pid}})))
    {
      #Create a new Bit Combiner Signal for each databyte
      my  $newSig = signals_std_mcspsignal->New();
      my  $pidhex=sprintf("%02X",$pid);
      my  $desc = "This Bit combiner Signal is created from the bit sampled configuration of " .
                  "PID" . $pidhex."h ". ", databyte " . $dataByte;
	 
	  
      $newSig->SetName("PID".$pidhex . "h_" .$dataByte. "_"."BitCombineSignal");

      $newSig->SetFile( "Created from several files, please check the report details of below " .
                        "source Signals");
	  $newSig->SetModuleRef("Created from several modules, please check the report details of below " .
                        "source Signals");
      $newSig->SetPID($pid);
      $newSig->SetPIDDatabyte($dataByte);
      $newSig->SetPIDImplementation(signals_constants->PIDIMPLTYPE_ABS);
      #Add each bit position Signal
      foreach my $bitPos (sort({$a <=> $b} keys(%{$lstBCPIDs->{$pid}{$dataByte}})))
      {
        my  $sigName  = $lstBCPIDs->{$pid}{$dataByte}{$bitPos}{signame};
        my  $signal   = $PtCtrl->GetSignal($sigName);
        my  $cm       = $PtCtrl->GetConv($signal->GetCMRef("DIA"));

        #Remove all PID numbers for the source Signal
        $signal->SetPIDIdx(-1);
        $signal->SetPID(-1);

        if($cm->GetType() eq "BINARY")
        {
          my  $report = "";

          my  $temp = $newSig->AddBitField
          (
            signals_std_mcspsignal_bitfield->New
            (
              destinationbit  =>  $bitPos,
              sourcesignal    =>  $sigName,
              sourcestartbit  =>  $cm->GetStartPos(),
              sourcelength    =>  $cm->GetLength(),
              sourcemessage   =>  $signal->GetLabel(),
              sourcedatatype  =>  $signal->GetDatatype(),
            ),
            \$report
          );
          #Store the source Signal in a list for reporting later.
          $PtCtrl->BCAddSrcSignal($signal, $newSig, 1);

          #Delete the source Signal from the ctrl hash, this is not needed any longer
          $PtCtrl->DelSignal($sigName);

          if(!$temp)
          {
            #Adding the bitfield failed - we need to discard the whole PID
            $failure = 1;
            $failureReport .= "-" . $report . "\n";
          }

        }
        else
        {
          $failure  = 1;
          $failureReport .= "- Signal " . $sigName . " did not have a binary conversion " .
                            "for type \"DIA\"\n";
        }

      }

      #Set the description of the BC Signal - this will also contain a list of all source Signals
      $newSig->SetDesc($desc);
      if($failure)
      {
        #Creating the Bit Combiner Signal failed...
        $PtCtrl->AddBCSignalUnused($newSig, "","", $failureReport);

      }
      else
      {
        #In the end, the length of the Signal needs to be corrected to a multiple of 1Byte as for
        #OBD Signals, the length needs to be calculated in bytes
        if(($newSig->GetLength() % 8) != 0)
        {
          #Expand the length to the next byte length
          $newSig->SetLength((int($newSig->GetLength() / 8) + 1) * 8);
        }

        #Add the new Signal to the ctrl hash
        if($PtCtrl->AddBCSignal($newSig))
        {
          #Add the resulting Bit Combiner Signals to the PID list
          $lstPIDAbs->{$pid}{$newSig->GetName()} = {
                                                      startbyte   =>  $newSig->GetPIDDatabyte(),
                                                      startbit    =>  0,
                                                      length      =>  $newSig->GetLength(),
                                                      sigtype     =>  $newSig->GetClassType(),
                                                      endbitabs   =>  (ConvertDataByte2Position($newSig->GetPIDDatabyte())*8) + $newSig->GetLength() - 1,
                                                      startbitabs =>  (ConvertDataByte2Position($newSig->GetPIDDatabyte())*8),
                                                      issupport   =>  0,


                                                    };
        }
        else
        {
          #Adding the Signal failed - another Signal with the same name exists already
        }
      }

    }

  }
  ##################################################################################################
  # Step B
  # Check all absolute and relative PIDs for double occurance
  ##################################################################################################
  if($PtCtrl->GetISOConfPresence() == 1)
  {
    #Second, check absolute PIDs for Signals that are placed outside the PID length
    foreach my $pid (sort {$a <=> $b} keys %{$lstPIDAbs})
    {
      $errorsRange->{$pid} = CheckSigOutsidePID($lstPIDAbs->{$pid}, $pid, $PtCtrl->GetISOConf());
    }
    signals_std_process::Debug( "  Error list for absolute PIDs outside the PID length:" .
                                Dumper($errorsRange));
  }

  #Third, check double defined relative PIDs
  foreach my $pid (sort {$a <=> $b} keys %{$lstPIDRel})
  {
    CheckDoublePIDRel($lstPIDRel->{$pid}, $pid, $PtCtrl);
  }
  signals_std_process::Debug("  Error list for relative PIDs:" . Dumper($errors));
  ##################################################################################################
  # Handle errors found in the three steps above
  ##################################################################################################
  PIDErrorHandling($errors, $errorsRange, $errorsSupport, $PtCtrl);
  ##################################################################################################
  # Step C
  # Add all absolute PIDs to the final list
  ##################################################################################################
  foreach my $pid (sort {$a <=> $b} keys %{$lstPIDAbs})
  {

    $lstPIDAll->{$pid}  = CreatePIDList($lstPIDAbs->{$pid}, $pid, $PtCtrl,%overlongpidtable);
  }
  ##################################################################################################
  # Step D
  # Now, loop the all Signals list and try adding the relative ones into gaps or at the end
  ##################################################################################################
  foreach my $pid (sort {$a <=> $b} keys %{$lstPIDAll})
  {
    AddRelativeSignal($pid, $lstPIDRel->{$pid}, $lstPIDAll->{$pid}, $PtCtrl,%overlongpidtable);
  }
  ##################################################################################################
  # Step E
  # Check all PIDs against the OBD structure defined by SAE/ISO
  ##################################################################################################
  my  $errorPID2Long  = [];
  if($PtCtrl->GetISOConfPresence() == 1)
  {
    foreach my $pidNum (sort {$a <=> $b} keys %{$lstPIDAbs})
    {
      push @{$errorPID2Long}, $pidNum if(!CheckPIDStructure($pidNum, $lstPIDAll->{$pidNum}, $PtCtrl));
    }
  }
  ##################################################################################################
  # Step F
  # Now, the result is prepared, all PIDs and Signals now need to be stored in the CTRL hash
  # Loop all PIDs
  # Check for the length of the configured PIDs against that of the same PID as defined in OBD structure.
  ##################################################################################################
  foreach my $pid (sort {$a <=> $b} keys %{$lstPIDAll})
  {
    my  $numSignals = scalar(keys %{$lstPIDAll->{$pid}});
    #Loop all elements within the Normal PID
    if(!(exists($overlongpidtable{$pid})) and !exists($overlongrelpidtable{$pid}))
    {
        foreach my $startBit (sort {$a <=> $b} keys %{$lstPIDAll->{$pid}})
        {
          if(!defined($lstPIDAll->{$pid}{$startBit}{issupport}) or $lstPIDAll->{$pid}{$startBit}{issupport} == 0)
          {
            {
              #Fetch the Signal and store it in the CTRL hash together with the PID
              my  $signal = $PtCtrl->CS_GetSignalBySigName($lstPIDAll->{$pid}{$startBit}{signal});
              my  $isoverlong = 'NO';
              my  $result = $PtCtrl->AddPID($pid,
                                        $isoverlong,
                                        $startBit,
                                        $lstPIDAll->{$pid}{$startBit}{endbit},
                                        $lstPIDAll->{$pid}{$startBit}{length},
                                        $signal);

              #Regarding "$result" - the error message of AddPID can be ignored, as no error handling is
              #necessary with this version of HandlePID. All the checking is already done in steps A,B

              #Assign the PID and the index finally to the Signal. As beforehand some Signals did carry
              #the databyte and not (the resulting) index, this is done right now, as the PID
              #configuration is done. This is for backwards compatibility, only - will be removed in
              #future
              #Store the databyte
              unless($PtCtrl->CS_IsFillSig($signal->GetName()))
              {
                $signal->SetPID($pid);
                $signal->SetPIDDatabyte(ConvertPosition2DataByte($lstPIDAll->{$pid}{$startBit}{startbit} / 8));
              }
            }
          }
        }
    }
	#Loop all elements within the Overlong Relatively addresed PID
    elsif(exists($overlongrelpidtable{$pid}))
    {
        foreach my $startBit (sort {$a <=> $b} keys %{$lstPIDAll->{$pid}})
        {
            if(!defined($lstPIDAll->{$pid}{$startBit}{issupport}) or $lstPIDAll->{$pid}{$startBit}{issupport} == 0)
            {
            {
			    #Fetch the Signal and store it in the CTRL hash together with the PID
                my  $signal = $PtCtrl->CS_GetSignalBySigName($lstPIDAll->{$pid}{$startBit}{signal});
                my  $isoverlong = 'YES';
                my  $result = $PtCtrl->AddPID($pid,
                                        $isoverlong,
                                        $startBit,
                                        $lstPIDAll->{$pid}{$startBit}{endbit},
                                        $lstPIDAll->{$pid}{$startBit}{length},
                                        $signal);
			    # Calculate the corresponding overlong databyte of the relative position in the PID and add it to the CTRL hash .
                my $finaldatabyte  = CalculateDt($startBit,$lstPIDAll->{$pid}{$startBit}{length});
                $signal->SetPID($pid);
                $signal->SetPIDDatabyte($finaldatabyte);
                
            }
            }
        }
                
    }
	#Loop all elements within the Overlong Absolutely addresed PID
    else
    {
        foreach my $startBit (sort {$a <=> $b} keys %{$lstPIDAll->{$pid}})
        {
            if(!defined($lstPIDAll->{$pid}{$startBit}{issupport}) or $lstPIDAll->{$pid}{$startBit}{issupport} == 0)
            {
            {
                #Fetch the Signal and store it in the CTRL hash together with the PID
                my  $signal = $PtCtrl->CS_GetSignalBySigName($lstPIDAll->{$pid}{$startBit}{signal});
                my  $isoverlong = 'YES';
                my  $result = $PtCtrl->AddPID($pid,
                                        $isoverlong,
                                        $startBit,
                                        $lstPIDAll->{$pid}{$startBit}{endbit},
                                        $lstPIDAll->{$pid}{$startBit}{length},
                                        $signal);

                #Regarding "$result" - the error message of AddPID can be ignored, as no error handling is
                #necessary with this version of HandlePID. All the checking is already done in steps A,B

                #Assign the PID and the index finally to the Signal. As beforehand some Signals did carry
                #the databyte and not (the resulting) index, this is done right now, as the PID
                #configuration is done. This is for backwards compatibility, only - will be removed in
                #future
                #Store the databyte
                unless($PtCtrl->CS_IsFillSig_NZ($signal->GetName()))
                {
                    $signal->SetPID($pid);
                    $signal->SetPIDDatabyte($signal->{'NUMBERS'}->{'PID_DATABYTE'});
                }
            }
            }
        }	
    }
    #Check for the length of the configured PIDs with that of the same PID as defined in the OBD structure
    # if the ISO Configuration of PIDs is available from I15031
    if(defined($PtCtrl->GetISOConf()))
    {
        CheckPIDLength($pid, $lstPIDAll->{$pid}, $PtCtrl);
    }
  }
  ##################################################################################################
  # Check whether the PID array length was set by configuration and if the value was big enough
  ##################################################################################################
  if($PtCtrl->PIDArrayIsAdjByConf() != 0)
  {
    #Yes, length was given by configuration
    if($PtCtrl->PIDArrayGetLengthByConf() < $PtCtrl->PIDArrayGetLength())
    {
      $PtCtrl->PIDArrayAddWarning(
                                  "The length of the PID array was given by configuration, " .
                                  "but the given value was too small. Configured value was: " .
                                  $PtCtrl->PIDArrayGetLengthByConf() .
                                  ", but " . $PtCtrl->PIDArrayGetLength() .
                                  " PID signals are configured. Length of the PID array was " .
                                  "adjusted to the necessary size."
                                 );
    }
  }
}
##################################################################################################
# CalculateDT
#
#  Calculates the databyte based on the offset and the length for a relatively addressed 
#  overlong PID signal
#  $_[0] : Start bit in the PID.
#  $_[1] : Length of the Signal.
#  Returns :  Databyte string of the corresponding start bit 
#
##################################################################################################
sub CalculateDt
{
    my ($s,$l) = @_;
    my $letter;
    my $num;
    my $alphaval;
    $l = $l/8; 
    my $dest = "";
    if($s == 0)
    {
        $dest = "A,";
        $letter = "A";
        $num = 4;
        $alphaval=65;
    }
    else
    {	
	   # Calculate the first byte 
       $dest = ConvertPosition2OverlongDatabyte($s);
       $letter=substr($dest,0,1);
       $num =substr($dest,1,1);
       $alphaval = ord($letter);
    }
    # first byte is calculated , now calculate the rest of the databyte using the length
    for(my $i=1;$i<$l;$i++)
    {
        $num++;
        if($num == 5)
        {
            $num = 1;
            $alphaval++;
        }
        $dest .= chr($alphaval).$num.",";
    }
    chop($dest);
    return $dest;
}

####################################################################################################
#
# ConvertPosition2OverlongDatabyte
# 
#    Converts the bit position in a PID to Overlong Databyte
# Input:
#  $_[0] : Start bit in the PID.
# Returns:
#         The intial databyte for the corresponding index .
###################################################################################################
 
sub ConvertPosition2OverlongDatabyte
{
    my ($s) = @_;
    my $calc = 0;
    my $stdt = "";
    my $alpha = 66;
    my $num = 1;
    $s = $s/8;
	# From B1 as reference , calculate the byte corresponding to the start bit passed
    while()
    {	
        $calc=($alpha-66)*4 + $num ;
        if($s  == $calc)
        {
            last;
        }
        $num++;
        if($num == 5)
        {
            $num = 1;$alpha++;
        }
    }
    $stdt=chr($alpha).$num.",";
    return $stdt;
}
####################################################################################################
# IsValidDataByte
# Returns whether a passed Databyte (a single byte!!) is valid
#
# $_[0] Databyte
# Returns:
#   0:  Databyte is invalid, i.e. it's either a character being not [A-Z] or it's more than one
#       character
#   1:  Databyte is valid and a normal databyte
#   2:  Databyte is Overlong
####################################################################################################
sub IsValidDataByte
{
  my  ($databyte) = @_;
  my @byte = split(',',$databyte);
  
  #Check if the PID is absolutely addressed(existence of databyte).
  if($databyte ne "")
  {
    #Check if the databyte has configured an overlong "A"  
    if($databyte =~ /A[1-9]/)
     {
       conf_process::Exit("A cannot not be configured as an overlong databyte");
     }
  
    # Check if the first byte configured is an overlong databyte
    if($byte[0]=~/^[b-zB-Z][1-4]/)
    {
      my @alpha;
      my @num;
      my $i =0;
      my $subbyte;
      foreach $subbyte (@byte)
      {
       $alpha[$i]=substr ($subbyte, 0, 1);
       $num [$i]= substr ($subbyte, 1, 2);
       $i++;
      }  
      foreach my $n (@num)
      {
         if($n eq '')
         {
          conf_process::Exit("Probably a normal databyte is configured along with overlong databyte , Please correct the configuration to proceed");  
        
         }
	     if(($n eq 0) || ($n > 4))
         {
          conf_process::Exit("For an alphanumeric databyte , only numbers from [1-4] are allowed . Please correct the configuration");
         }
      }
 
     my $prevalpha= $alpha[0];
     for($i=1;$i<@alpha;$i++)
     {
       if($prevalpha ne $alpha[$i])
       { 
           conf_process::Exit("Wrong Configuration of a Overlong Databyte , Use same alphabet to configure entire overlong databyte. For examples , check the signal confrules");
        
       }
       $prevalpha= $alpha[$i];
     }
     my $prevnum = $num[0];
     for($i=1;$i<@num;$i++)
     {
       if($num[$i] ne $prevnum+1)
       { 
          conf_process::Exit("Wrong Configuration of a Overlong Databyte , Use increasing order of indexing for overlong databyte");
           
       }
       $prevnum= $num[$i];
     }
    return 2;
    }
 # Check if the starting databyte configured is normal byte 
    elsif($byte[0]=~/^[A-Z]/i)
    {  
      if(@byte gt 1)
      {
        foreach my $elem (@byte)
        {
            if($elem =~ /[A-Z][1-9]/i)
            {
                conf_process::Exit("Wrong Configuration of a Databyte . A overlong databyte is configuired along with normal databyte which is not allowed . Please correct the configuration");
            
            }
            else
            {
            # Configurations like B,C are not accepted . If you want to configure a normal databyte , configure only single byte like B with required length.
                return 0; 
            }
        }
      }
     else
     {
      return 1; # normal databyte
     }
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
# IsValidPID
# Checks if a given PID is valid
# $_[0] PID value
# Returns if the PID is valid:
#   0:  PID value is invalid, it's either on of the supported PIDs (0x0, 0x20, 0x40, 0x60, ...) or
#       it's outside the allowed range
#   1:  PID valus is valid
####################################################################################################
sub IsValidPID
{
  my  ($pid)  = @_;
  my  $retVal = 0;
  #First, convert possible hex values
  $pid = signals_common::Hex2Dez($pid);
  #Check if the value is within the allowed range
  if(signals_common::InRange( $pid,
                              signals_constants->PID_MINIMUM,
                              signals_constants->PID_MAXIMUM,
                              0
                            ) == 0)
  {
    #PID is in the allowed range, check for supported PIDs
    if($pid % 32 != 0)
    {
      $retVal = 1;
    }
  }
  return($retVal);
}



####################################################################################################
# AddRelativeSignal
#   Adds to a given list of Signals within one PID relative addressed Signals from another list.
#   For this, gaps in the PID list are searched and the Signals to be added are tried to inserted
#   in those gaps. If no gaps are left, the remaining Signals will be added at the end.
#   This function will always insert one Signal, remove this from the list and return.
#   Therefore, an encapsulation function needs to call AddRelativeSignal as long as there are
#   Signals in the list.
# $_[0] PID number (decimal)
# $_[1] Pointer to hash containing the list of relative addressed Signals.
#       Content:
#       {
#         signame1 =>  {idx => <databyte>, length => <length of Signal in Bits>},
#         signame2 =>  {idx => <databyte>, length => <length of Signal in Bits>},
#       }
# $_[1] Pointer to resulting PID hash
# $_[2] Pointer to ctrl hash
#   Returns the result of adding the Signals:
#   1:  Everything is fine
#   0:  Something went wrong
####################################################################################################
sub AddRelativeSignal
{
  my  ($pidNum, $pidRelHash, $pidResHash, $ptCtrl,%overlongpidtable) = @_;
  my  $found    = 1;                   #Marker if a Signal could be added to a gap

  #Check if there are gaps at all...
  if(PIDAbsHasGaps($pidResHash) != 0)
  {
    ##################################################################################################
    # Part 1, filling gaps in the resulting PID with Signals from relative list
    ##################################################################################################
    signals_std_process::Debug("PID " . $pidNum . "has gaps");
    #PID has gaps, try to fill in the relative Signals
    foreach my $bitPos (sort({$a <=> $b} keys(%{$pidResHash})))
    {
      my  $relLength  = 0;
      if($pidResHash->{$bitPos}{state} == signals_constants->PID_MERGE_STATE_MISSING)
      {
        signals_std_process::Debug("  Gap at bit position: " . $bitPos);
        my  $gapStartBit  = $pidResHash->{$bitPos}{startbit};
        my  $gapEndBit    = $pidResHash->{$bitPos}{nextstartbit} - 1;
        my  $gapLength    = $pidResHash->{$bitPos}{length};
        my  $bitPosRel    = $gapStartBit;
        signals_std_process::Debug("  Length of gap:       " . $gapLength);

        #Search all relative Signals that will fit into this gap
        my  @lstRelSig  = ();
        if(scalar(keys(%{$pidRelHash})) > 0)
        {
          ########################################################################################
          # Existing relative Signals, try to put them into the gap
          ########################################################################################
          foreach my $sigName (sort({$pidRelHash->{$a}{idx} <=> $pidRelHash->{$b}{idx}} keys(%{$pidRelHash})))
          {
            push @lstRelSig, $sigName;
            $relLength += $pidRelHash->{$sigName}{length};
            if($relLength == $gapLength)
            {
              #Exact filling of the gap...
              last;
            }
            if($relLength > $gapLength)
            {
              #Gap length was exceeded - remove the last Signal from the list and decrement the
              #resulting length by it's length.
              pop @lstRelSig;
              $relLength -= $pidRelHash->{$sigName}{length};
              last;
            }
          }
          signals_std_process::Debug("  List of relative Signals to be put into gaps\n" .
                                      Dumper(\@lstRelSig));

          #Check if any relative Signals are there for putting then into the gap
          if(scalar(@lstRelSig) > 0)
          {
            $bitPosRel =  $bitPos;
            foreach my $sigName (@lstRelSig)
            {
              signals_std_process::Debug("  Putting relative Signal " . $sigName . " into gap");
              #Fetch Signal and store in resulting list
              my  $signal = $ptCtrl->CS_GetSignalBySigName($sigName);
              my  $sigLength = $signal->GetLength("DIA");
              $pidResHash->{$bitPosRel} =
              {
                'startbit'      => $bitPosRel,
                'sigtype'       => $signal->GetClassType(),
                'state'         => signals_constants->PID_MERGE_STATE_OCCUPIED,
                'signal'        => $signal->GetName(),
                'length'        => $sigLength,
                'type'          => 'rel',
                'nextstartbit'  => $bitPosRel + $sigLength,
                'endbit'        => ($bitPosRel + $sigLength - 1),
              };
              $signal->SetPIDBitPos($bitPosRel);

              #Increment the start bit position
              $bitPosRel += $sigLength;
              #Remove the Signal from the relative list
              delete($pidRelHash->{$sigName});
            }
            #Decrement the length of the gap
            $gapLength -= $relLength;
          }
          signals_std_process::Debug("Remaining length after putting in the relative Signals: ".
                                      $gapLength);
        }

        ##########################################################################################
        # Still a gap remains - there were not enough relative Signals to be put into the gap
        ##########################################################################################
        if(($gapLength > 0))
        {
          my  @lstFS  = ();
          ##########################################################################################
          # If the ISO config is present, take the fill signals from that, if not simply add
          # fill Signals according the gap length
          ##########################################################################################
          if(($ptCtrl->GetISOConfPresence() == 1))
          {
            $gapStartBit  = $bitPosRel;

            #Gap remains, fill that with Fill Signals
            #Get list of fill signals
            my  $isoConf  = $ptCtrl->GetISOConf();
            my  $pid      = $isoConf->GetPID($pidNum);
            @lstFS = $pid->GetFillSigsForGap($gapStartBit, $gapEndBit);
            signals_std_process::Debug( "Putting in FillSignals according to OBD structure: \n" .
                                        Dumper(\@lstFS));
          }
          else
          {
            #No ISO config to fetch the fill signals structure from, all we can do at this stage
            #is to put in the fill signals as per the gap length...
            @lstFS = signals_std_conf_pid->GetFillSigsFromBitLength($gapLength);
            signals_std_process::Debug( "Putting in FillSignals: \n" . Dumper(\@lstFS));
          }
          ##########################################################################################
          #Add all Non-Zero Fillsignals that were searched in the previous section
          ##########################################################################################
          if (exists($overlongpidtable{$pidNum}))
          {
              foreach my $fsLength (@lstFS)
              {
                my  $fillSig = $ptCtrl->CS_GetNonZeroFillSignalbyLength($fsLength);
                $pidResHash->{$gapStartBit} =
                {
                  'startbit'      => $gapStartBit,
                  'sigtype'       => $fillSig->GetClassType(),
                  'state'         => signals_constants->PID_MERGE_STATE_OCCUPIED,
                  'signal'        => $fillSig->GetName(),
                  'length'        => $fsLength,
                  'type'          => 'abs',
                  'nextstartbit'  => $gapStartBit + $fsLength,
                  'comment'       =>  "Filled relatively",
                  'endbit'        => ($gapStartBit + $fsLength - 1),
                };
                $gapStartBit += $fsLength;
              }
          }
          else
          {	
             foreach my $fsLength (@lstFS)
             {
                  my  $fillSig = $ptCtrl->CS_GetFillSignalbyLength($fsLength);
                  $pidResHash->{$gapStartBit} =
                  {
                        'startbit'      => $gapStartBit,
                        'sigtype'       => $fillSig->GetClassType(),
                        'state'         => signals_constants->PID_MERGE_STATE_OCCUPIED,
                        'signal'        => $fillSig->GetName(),
                        'length'        => $fsLength,
                        'type'          => 'abs',
                        'nextstartbit'  => $gapStartBit + $fsLength,
                        'comment'       =>  "Filled relatively",
                        'endbit'        => ($gapStartBit + $fsLength - 1),
                   };
                  $gapStartBit += $fsLength;
             }
          }
        }
      }
    }
  }

  ##################################################################################################
  # Part 2, no gaps left, add all remaining relative Signals at the end of the PID
  ##################################################################################################
  #Check if there already some absolute Signals in the PID
  my  $nextBit  = 0;                      #Bit where to add the next Signal
  if(scalar(keys(%{$pidResHash})) == 0)
  {
    #There are no absolute Signals in the resulting PID, this means that the support is not yet
    #blocked (in case this PID needs support info at all) and needs to be added if necessary.
    #Check if the PID needs the support info
    if(
        ($ptCtrl->GetISOConfPresence() == 1) and
        ($ptCtrl->GetISOConf()->GetPID($pidNum)->HasSupportInfo() == 1)
      )
    {
      #PID has asupport element, check interference with the gap
      my  @suppRange = $ptCtrl->GetISOConf()->GetPID($pidNum)->GetSupportRange();
      #Add the support element
      $pidResHash->{0} =
      {
        signal        =>  "reserved for support info",
        length        =>  $suppRange[1] - $suppRange[0] + 1,
        nextstartbit  =>  $suppRange[1] + 1,
        endbit        =>  $suppRange[1],
        startbit      =>  $suppRange[0],
        state         =>  signals_constants->PID_MERGE_STATE_OCCUPIED,
        idxorig       =>  $suppRange[0],
        type          =>  "abs",
        sigtype       =>  signals_constants->SIGNALS_TYPE_NORMAL,
        issupport     =>  1,
      };
      $nextBit = $suppRange[1] + 1;
    }
  }

  if(scalar(keys(%{$pidRelHash})) > 0)
  {
    #First, search last bit in PID so far...
    my  @tmp = sort({$a <=> $b} keys(%{$pidResHash}));
    #If absolute addressed Signals have been found in the resulting hash, search the "end bit"
    $nextBit = $pidResHash->{$tmp[-1]}{nextstartbit} if(scalar(@tmp) > 0);

    #Loop all Signals and transfer them to the resulting list
    foreach my $sigName (sort(
                          {$pidRelHash->{$a}{idx} <=> $pidRelHash->{$b}{idx}}
                          keys(%{$pidRelHash})
                       ))
    {
      my  $signal = $pidRelHash->{$sigName};
      signals_std_process::Debug("Appending relative " . $sigName);
      $pidResHash->{$nextBit} =
      {
        signal        =>  $sigName,
        length        =>  $signal->{length},
        nextstartbit  =>  $nextBit + $signal->{length},
        startbit      =>  $nextBit,
        endbit        =>  $nextBit + $signal->{length} - 1,
        state         =>  signals_constants->PID_MERGE_STATE_OCCUPIED,
        idxorig       =>  $signal->{idx},
        type          =>  "rel",
        sigtype       =>  $signal->{sigtype},
      };
      my  $sig  = $ptCtrl->CS_GetSignalBySigName($sigName);
      $sig->SetPIDBitPos($nextBit);
      #Increment next bit
      $nextBit += $signal->{length};
    }
  }
  return $found;
}


####################################################################################################
# CheckPIDStructure
# Compares one configured PID to the same PID as defined in the OBD structure.
# $_[0] PID number
# $_[1] Pointer to PID hash
# $_[2] Pointer to ctrl hash
# Returns:
#   0:  PID is too long in comparison to SAE
#   1:  PID is fine
####################################################################################################
sub CheckPIDStructure
{
  my  ($pidNum, $pidConf, $ptCtrl)  = @_;
  my  $isoConf  = $ptCtrl->GetISOConf();
  my  $isoPID   = $isoConf->GetPID($pidNum);
  my  $retVal   = 1;
  #Calculate the resulting length of the configured PID
  my  @elms = sort({$a <=> $b} keys(%{$pidConf}));
  my  $lengthPIDConf  = $pidConf->{$elms[-1]}{endbit} + 1;
  my  $lengthPIDISO   = $isoPID->GetLength();

  #Now compare the length and decide what to do...
  if($lengthPIDConf > $lengthPIDISO)
  {
    #PID is configured too long...
    $retVal = 0;
  }
  elsif($lengthPIDISO > $lengthPIDConf)
  {
    my  $startBit = $lengthPIDConf;
    #PID is too short, add some fill Signals
    my @lstFS = $isoPID->GetFillSigsForGap($startBit, $lengthPIDISO - 1);
    signals_std_process::Debug("Putting in FillSignals: \n" . Dumper(\@lstFS));
    #Add all Fillsignals
    foreach my $fsLength (@lstFS)
    {
      my  $fillSig = $ptCtrl->CS_GetFillSignalbyLength($fsLength);
      $pidConf->{$startBit} =
      {
        'startbit'      => $startBit,
        'sigtype'       => $fillSig->GetClassType(),
        'state'         => signals_constants->PID_MERGE_STATE_OCCUPIED,
        'signal'        => $fillSig->GetName(),
        'length'        => $fsLength,
        'type'          => 'abs',
        'nextstartbit'  => $startBit + $fsLength,
        'endbit'        => ($startBit + $fsLength - 1),
        comment         =>  "Appended",
      };
      $startBit += $fsLength;
    }

  }
  return $retVal;
}

####################################################################################################
# CheckPIDLength
# Compares length of one configured PID to that of same PID as defined in the OBD structure.
# $_[0] PID number
# $_[1] Pointer to PID hash
# $_[2] Pointer to ctrl hash
# Returns Nothing
####################################################################################################
sub CheckPIDLength
{
    my  ($pidNum, $pidConf, $ptCtrl)  = @_;
    my  $isoConf  = $ptCtrl->GetISOConf();
    my  $isoPID   = $isoConf->GetPID($pidNum);
  
    #Calculate the resulting length of the configured PID
    my  @elms = sort({$a <=> $b} keys(%{$pidConf}));
    my  $lengthPIDConf  = $pidConf->{$elms[-1]}{endbit} + 1;
  
    #Length of the PID as defined in the OBD structure
    my  $lengthPIDISO   = $isoPID->GetLength();
    my  $pidNumHex  =  "\$" . uc(sprintf("%02x", $pidNum));

    #check if the PID configured is short when compared to the ISOSPEC length
    if($lengthPIDISO > $lengthPIDConf)
    {
        my  $warning =  "Length of the PID " .$pidNumHex. " from configuration is " .$lengthPIDConf.
                        " bits which is lesser than the specified length " .$lengthPIDISO. " bits for this PID as per SAE-J1979 Spec";
                        
        $ptCtrl->AddPIDWarning($pidNum,$warning);
    }
    #check if the PID configured is long when compared to the ISOSPEC length
    elsif($lengthPIDConf > $lengthPIDISO)
    {
        my  $warning =  "Length of the PID " .$pidNumHex. " from configuration is " .$lengthPIDConf.
                        " bits which is greater than the specified length " .$lengthPIDISO. " bits for this PID as per SAE-J1979 Spec";;

        $ptCtrl->AddPIDWarning($pidNum,$warning);
    }
    else
    {
        #Nothing to be done
    }
}
####################################################################################################
# CheckDoublePIDAbs
#   Checks the list of Signals per index for one PID for abolsute PIDs
# $_[0] Pointer to a hash carrying the list as above, see "CheckDoublePID" for detailled
#       instructions
####################################################################################################
sub CheckDoublePIDAbs
{
  my  ($hashIdx, $pid, $ptCtrl)  = @_;
  my  $hashIdxCtrl  = {};
  my  $error        = {};
  foreach my $sig (sort {$hashIdx->{$a}{startbyte} cmp $hashIdx->{$b}{startbyte}} keys %{$hashIdx})
  {
    #Check if the index is occupied by another Signal already
    if(defined($hashIdxCtrl->{$hashIdx->{$sig}{startbyte}. "_" . $hashIdx->{$sig}{startbit}}))
    {
      #Yes, that the case. Report the redundance and delete the Signal.
      $error->{$sig}= {
                        share => $hashIdxCtrl->{$hashIdx->{$sig}{startbyte}},
                        idx   => (ord($hashIdx->{$sig}{startbyte}) - 65),
                      };
      #Delete the second or following Signal(s) that occupy the same index twice.
      delete($hashIdx->{$sig});
    }
    else
    {
      #Index inoccupied, store Signal.
      $hashIdxCtrl->{$hashIdx->{$sig}{startbyte}. "_" . $hashIdx->{$sig}{startbit}} = $sig;
    }
  }
  return $error;
}
####################################################################################################
# CheckDoublePIDRel
#   Checks the list of Signals per index for one PID for relative PIDs
# $_[0] Pointer to a hash carrying the list as above, see "CheckDoublePID" for detailled
#       instructions
####################################################################################################
sub CheckDoublePIDRel
{
  my  ($hashIdx, $pid, $ptCtrl)  = @_;
  my  $hashIdxIdx       = {};
  my  $error            = {};

  foreach my $sig (sort {$hashIdx->{$a}{idx} <=> $hashIdx->{$b}{idx}} keys %{$hashIdx})
  {
    #Check if the index is occupied by another Signal already
    if(defined($hashIdxIdx->{$hashIdx->{$sig}{idx}}))
    {
      #Yes, that the case. Report the redundance and delete the Signal.
      #Store the unused info
      my $signal = $ptCtrl->GetSignal($sig);
      $ptCtrl->AddPIDNotUsed(
                              $pid,
                              $hashIdx->{$sig}{idx},
                              $sig,
                              $signal->GetLabel(),
                              $signal->GetPIDDatabyte(),
                              $hashIdxIdx->{$hashIdx->{$sig}{idx}}
                            );
      #Remove the PID from the Signal
      $signal->SetPID(-1);
      $signal->SetPIDIdx(-1);
      $signal->Warning(
                        "PID for this signal was cancelled, because " .
                        "this PID is used already by " .
                        $hashIdxIdx->{$hashIdx->{$sig}{idx}}
                      );

      #Delete the second or following Signal(s) that occupy the same index twice.
      delete($hashIdx->{$sig});
    }
    else
    {
      #Index inoccupied, store Signal.
      $hashIdxIdx->{$hashIdx->{$sig}{idx}} = $sig;
    }
  }
  return $error;
}

####################################################################################################
# CheckSigOutsidePID
# Checks if a given Signal is placed outside the assigned PID
# $_[0] Pointer to hash containing the PID info
# $_[1] Pointer to PID number
# $_[2] Pointer to ISO conf hash
# Returns a pointer to the error hash
####################################################################################################
sub CheckSigOutsidePID
{
  my  ($pidHash, $pidNum, $ptISO)  = @_;
  #Fetch PID and it's length
  my  $pid        = $ptISO->GetPID($pidNum);
  my  $pidLength  = $pid->GetLength();
  my  $retAr      = [];

  #Loop all Signals in the PID and check if it's placed within the PID length
  foreach my $sigName (sort(keys(%{$pidHash})))
  {
    if(
        ($pidHash->{$sigName}->{issupport} != 1) and
        ($pidHash->{$sigName}->{endbitabs} > $pidLength)
      )
    {
      #Signal endbit exceeds the PID - report
      push @{$retAr}, {
                        signame   =>  $sigName,
                        sigendbit =>  $pidHash->{$sigName}->{endbitabs},
                        pidlength =>  $pidLength,
                      };
    }
  }
  return $retAr;
}

####################################################################################################
# CreatePIDList
#   Creates an hash that contains all indices for a given PID and the Signals that are assigned
#   to the indices. If Signals are missing, they indices are "assumed" and assigned to a non
#   existing Signal. (Named: "missing")
# $_[0] Pointer to hash that contains all Signals together with their length and indices.
# Returns a pointer to the hash carrying the indices and the assigned Signals.
####################################################################################################
sub CreatePIDList
{
  my  ($lstSignals, $pidNum, $ptCtrl,%overlongpidtable)  = @_;
  my  $index  = 0;          #Start index is zero
  my  $result = {};         #Hash that contains all Signals of the PID, assign at their absolute
                            #bit positions
  my  $add = 0;             #Marker if a Signal has been added.
  my  $lastIndex  = 0;

  #Loop all signals in the PID list
  foreach my $sig (sort {$lstSignals->{$a}{startbitabs} <=> $lstSignals->{$b}{startbitabs}} keys %{$lstSignals})
  {
    #The index of the Signal is larger as the actual index to be inserted, therefore create an
    #empty entry, also known as "gap" before the Signal.
    if($lstSignals->{$sig}{startbitabs} > $index)
    {
      #Gap found - check if the gap colides with a support element
      if(
          ($ptCtrl->GetISOConfPresence() == 1) and
          ($ptCtrl->GetISOConf()->GetPID($pidNum)->HasSupportInfo() == 1)
        )
      {
        #PID has asupport element, check interference with the gap
        my  @suppRange = $ptCtrl->GetISOConf()->GetPID($pidNum)->GetSupportRange();
        #If the startbit of the Signal is within the support element, the Signal is at least part
        #of it....
        if(signals_common::InRange($index, $suppRange[0], $suppRange[1], 0) == 0)
        {
          #Gap it within the support element. Create the support element as it but also check if
          #the gap might be longer than this.

          #Check if the gap exceeds the support element, in this case, a new gap needs to be placed
          #after the support element
          if($suppRange[1] < ($lstSignals->{$sig}{startbitabs} - 1))
          {
            #Gap is after support element - add a gap
            $result->{$suppRange[1] + 1} =
            {
              signal        =>  "missing",
              length        =>  $lstSignals->{$sig}{startbitabs} - $suppRange[1] - 1,
              nextstartbit  =>  $lstSignals->{$sig}{startbitabs},
              endbit        =>  ($lstSignals->{$sig}{startbitabs} - 1),
              startbit      =>  $suppRange[1] + 1,
              #state is the gap indicator, that this element is "reserved" for a gap
              state         =>  signals_constants->PID_MERGE_STATE_MISSING,
              idxorig       =>  $suppRange[1] + 1,
              type          =>  "abs",
              sigtype       =>  signals_constants->SIGNALS_TYPE_NORMAL,
              issupport     =>  0,
            };
          }
          #Add the support element itself
          $result->{$suppRange[0]} =
          {
            signal        =>  "reserved for support info",
            length        =>  $suppRange[1] - $suppRange[0] + 1,
            nextstartbit  =>  $suppRange[1] + 1,
            endbit        =>  $suppRange[1],
            startbit      =>  $suppRange[0],
            state         =>  signals_constants->PID_MERGE_STATE_OCCUPIED,
            idxorig       =>  $suppRange[0],
            type          =>  "abs",
            sigtype       =>  signals_constants->SIGNALS_TYPE_NORMAL,
            issupport     =>  1,
          };

        }
      }
      else
      {
        #"Ordinary" gap, simply create a gap element
        $result->{$index} = {
                              signal        =>  "missing",
                              length        =>  ($lstSignals->{$sig}{startbitabs} - $index),
                              nextstartbit  =>  $lstSignals->{$sig}{startbitabs},
                              endbit        =>  ($lstSignals->{$sig}{startbitabs} - 1),
                              startbit      =>  $index,
                              #state is the gap indicator, that this element is "reserved" for a gap
                              state         =>  signals_constants->PID_MERGE_STATE_MISSING,
                              idxorig       =>  $lstSignals->{$sig}{startbitabs},
                              type          =>  "abs",
                              sigtype       =>  signals_constants->SIGNALS_TYPE_NORMAL,
                            };
      }
      #Store the next index to aim for
      $index = $lstSignals->{$sig}{startbitabs};
      #Store the info, that a Signal has been added.
      $add = 1;
    }
    elsif(($lstSignals->{$sig}{startbitabs} < $index) and !exists($overlongpidtable{$pidNum}))
    {

      #This Signal is ought to fit at a databyte which is occupied by another Signal already.
      $add = 0;
      #Create an error message.
      conf_process::Exit(
                          "*" x (signals_constants->C_FILE_LINELENGTH) . "\n".
                          "Abortion of " . signals_std_process::WhoAmI() .
                          " due to the following reason:\n".
                          "  Signal \"" . $sig . "\" does not fit at configured databyte as this is ".
                          "already occupied by another Signal.\n".
                          "  Aimed databyte for " . $sig . ": " . $lstSignals->{$sig}{startbyte} .
                          "\n  Signal \"" . $result->{$lastIndex}{signal} .
                          "\" occupies the databyte(s): " .
                          #The next line creates a list of databytes like A,B,C,D for a given length
                          #of a Signal...
                          join(",", map {chr($_ + 65 + ($lastIndex / 8))} (0 ... ($result->{$lastIndex}{length} / 8) - 1)).
                          " already.\n" .
                          "*" x (signals_constants->C_FILE_LINELENGTH)
                        );
    }
    else
    {
      #Signal fits, store this info
      $add = 1;
    }

    if($add == 1)
    {
      #Signal shall be added, do it right now.
      $result->{$index} = {
                            signal        =>  $sig,
                            nextstartbit  =>  $index + $lstSignals->{$sig}{length},
                            length        =>  $lstSignals->{$sig}{length},
                            startbit      =>  $index,
                            endbit        =>  $index + $lstSignals->{$sig}{length} - 1,
                            state         =>  signals_constants->PID_MERGE_STATE_OCCUPIED,
                            idxorig       =>  $lstSignals->{$sig}{startbitabs},
                            type          =>  "abs",
                            sigtype       =>  $lstSignals->{$sig}{sigtype},
                            issupport     =>  $lstSignals->{$sig}{issupport}

                          };
      #Marker was stored for reference of the index in the gap beforehand, add the info.
      $lastIndex = $index;
      #Increment the index to be aimed for the next Signal
      $index += $lstSignals->{$sig}{length};
      #Reset add info...
      $add = 0;
    }
  }
  return $result;
}


####################################################################################################
# PIDErrorHandling
#   Handles the error returned by the function CheckDoublePID.
#   If any errors did occure, those will be reported and the SWB ended.
#
# $_[0] Pointer to error hash
# $_[1] Pointer to array containing all Signals that were configured outside of the PID
# $_[2] Pointer to CTRL Hash
# Returns nothing
####################################################################################################
sub PIDErrorHandling
{
  my  ($errorList, $errorsRange, $errorsSupport, $ptCtrl)  = @_;

  ##################################################################################################
  # Check if there are any errors at all in the "double defined PID list"
  ##################################################################################################
  if(scalar(keys%{$errorList}) > 0)
  {
    foreach my $pid (sort(keys(%{$errorList})))
    {
      my $string =  "";
      if(scalar(keys%{$errorList->{$pid}}) > 0)
      {
        if(scalar(keys%{$errorList->{$pid}}) > 1)
        {
          #Several databytes were misconfigured
          $string .= "Double definition of several databytes in PID: ";
        }
        else
        {
          #Only one error for this PID
          $string .= "Double definition of one databyte in PID: ";
        }
        $string .= signals_common::Dez2Hex($pid) . "\n";

        #Loop all faulty Signals in the PID.
        foreach my $sig1 (sort {$a <=> $b} keys %{$errorList->{$pid}})
        {
          my  $sig2     = $errorList->{$pid}->{$sig1}{share};
          my  $sig1Obj  = $ptCtrl->GetSignal($sig1);
          my  $sig2Obj  = $ptCtrl->GetSignal($sig2);

          $string .=
          "  The Signals: \"" . $sig1 ."\" and \"" . $sig2 . "\"".
          "  are configured to be assigned to the same databyte \"" .
          chr($errorList->{$pid}->{$sig1}{idx} + 65) . "\" of this PID.\n".
          "  This is an error due to miss configuration in the following " .
          "configuration files: \n" .
          "  *" . $sig1 . ": " . $sig1Obj->GetFileImpl() . "\n".
          "  *" . $sig2 . ": " . $sig2Obj->GetFileImpl() . "\n\n";
        }
        #Store the error message in the ctrl hash
        $ptCtrl->AddError($string);
      }
    }
  }
  ##################################################################################################
  # Check for errors in the list of PIDs were the Signal(s) were placed outside of the PID
  ##################################################################################################
  if(scalar(keys(%{$errorsRange})) > 0 )
  {
    my  $found = 0;
    my  $string = "List of PIDs where Signals were placed outside the PID length: \n";
    foreach my $pid (sort({$a <=> $b} keys(%{$errorsRange})))
    {
      if(scalar(@{$errorsRange->{$pid}}) > 0)
      {
        $found = 1;
        $string .= "* PID: ". signals_common::Dez2Hex($pid) . "\n";
        foreach my $sig (@{$errorsRange->{$pid}})
        {
          my  $signal = $ptCtrl->CS_GetSignalBySigName($sig->{signame});
          $string .=  " * Signal: " . $sig->{signame} . "\n" .
                      "   Placed within databytes:   " . GetDataByteRange($signal->GetPIDDatabyte(), $signal->GetLength("DIA")) ."\n".
                      "   Reserved databytes of PID: " . GetDataByteRange("A", $sig->{pidlength}) . " (According to SAE spec)\n" .
                      "   Configuration of Signal in file: " . $signal->GetFileImpl() . "\n";
        }
      }
    }
    #Store the error message in the ctrl hash
    $ptCtrl->AddError($string) if($found == 1);
  }
  ##################################################################################################
  # Check if there are any error reported regarding Signals interfering with the support info of a
  #PID
  ##################################################################################################
  if(scalar(keys(%{$errorsSupport})) > 0)
  {
    my  $found = 0;
    my  $string =
                  "Signals that were partly within the support info byte(s) of a PID\n".
                  "(Hint: This error will be reported whenever a Signal is placed into the\n".
                  "support element of a PID (which is usually Byte A) but extends over this\n".
                  "support element.\n In this case, the PID configuration of the Signal can't\n".
                  "simply be removed but the configuration needs to be changed manually.)\n";
    foreach my $pidNum (sort({$a <=> $b} keys(%{$errorsSupport})))
    {
      if(scalar(keys(%{$errorsSupport->{$pidNum}})) > 0)
      {
        $found = 1;
        $string .= "* PID: ". signals_common::Dez2Hex($pidNum) . "\n";
        foreach my $sigName (sort({$a <=> $b} keys(%{$errorsSupport->{$pidNum}})))
        {
          $string .=  "  * " . $sigName . "\n" .
                      "     Range of support element: Startbyte " .
                      $errorsSupport->{$pidNum}{$sigName}{support}{byte} . ", Bits: [" .
                      $errorsSupport->{$pidNum}{$sigName}{support}{startbit} . "..." .
                      $errorsSupport->{$pidNum}{$sigName}{support}{endbit} . "]\n".
                      "     Position of Signal: Startbyte " .
                      $errorsSupport->{$pidNum}{$sigName}{signal}{byte} . ", Bits: [".
                      $errorsSupport->{$pidNum}{$sigName}{signal}{startbit} . "..." .
                      $errorsSupport->{$pidNum}{$sigName}{signal}{endbit} . "]\n";
        }
      }
    }
    #Store the error message in the ctrl hash
    $ptCtrl->AddError($string) if($found == 1);
  }
}


####################################################################################################
# Common library functions
####################################################################################################
  ##################################################################################################
  # ConvertDataByte2Position
  # Converts a databyte character to it's absolute position (i.e. conveting the ASCII character
  # "A" to the value 0
  # $_[0] Databyte
  # Returns the converted value
  ##################################################################################################
  sub ConvertDataByte2Position
  {
    my  ($byte) = @_;

    if($byte =~ /^[A-Z]$/)
    {
      return ord($byte) - 65;
    }
    else
    {
      return -1;
    }
  }
  ##################################################################################################
  # ConvertBitRangeABS2BitRangeInDatabyte
  # Converts a given absolute bit value to the bit value relatively to the databyte
  # $_[1] Bitposition
  # Converts a given absolute bit value to the bit value relatively to the databyte
  # Return the relative bit position
  ##################################################################################################
  sub ConvertBitPosABS2BitPosInDatabyte
  {
    my  ($bitPosAbs)  = @_;
    return $bitPosAbs % 8;
  }

  ##################################################################################################
  # ConvertPosition2DataByte
  # Returns vice versa to ConvertDataByte2Position
  # $_[0] Position
  # Returns the converted databyte
  ##################################################################################################
  sub ConvertPosition2DataByte
  {
    my  ($pos) = @_;
    if($pos >= 0 and $pos <= 25)
    {
      return chr($pos + 65);
    }
    else
    {
      return "";
    }
  }

  ##################################################################################################
  # GetDataByteRange
  # Returns the databyte range as a string based on the start databyte and bitlength
  # $_[0] Startdatabyte
  # $_[1] Bitlength
  # Returns the databyte range as a string based on the start databyte and bitlength
  ##################################################################################################
  sub GetDataByteRange
  {
    my  ($startbyte, $bitlength)  = @_;
    return $startbyte if($bitlength == 0);
    my  $startPos  = ConvertDataByte2Position($startbyte);
    my  $endPos =  $startPos + (($bitlength - 1) / 8);
    return join(",", map {chr($_ + 65)} ($startPos ... $endPos));

  }
  ##################################################################################################
  # GetDataByteByBitRange
  # Returns the databyte range as a string based on the start databyte and bitlength
  # $_[0] Startdatabyte
  # $_[1] Bitlength
  # Returns the databyte range as a string based on the start databyte and bitlength
  ##################################################################################################
  sub GetDataByteByBitRange
  {
    my  ($startBit, $endBit)  = @_;
    $startBit = $startBit / 8;
    $endBit = $endBit / 8;
    return join(",", map {chr($_ + 65)} ($startBit ... $endBit));

  }
  ##################################################################################################
  # GetDataByteByBitPosAbs
  # Returns the databyte for a given absolute bit position
  # $_[0] Bitposition
  # Returns the databyte for a given absolute bit position
  ##################################################################################################
  sub GetDataByteByBitPosAbs
  {
    my  ($bitPos)  = @_;
    return ConvertPosition2DataByte($bitPos / 8);

  }

  ####################################################################################################
  # PIDAbsHasGaps
  # Returns whether an absolute addressed PID from the overall list has gaps
  # $_[o] Pointer to PID hash
  # Returns:
  #   0:  No gaps
  #   1:  Gaps found
  ####################################################################################################
  sub PIDAbsHasGaps
  {
    my  ($pid)  = @_;
    foreach my $sig (keys(%{$pid}))
    {
      if(defined($pid->{$sig}{type}) and $pid->{$sig}{type} eq "abs")
      {
        if($pid->{$sig}{state} == signals_constants->PID_MERGE_STATE_MISSING)
        {
          return 1;
        }
      }
    }
    return 0;
  }


{1;}
