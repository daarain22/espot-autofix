####################################################################################################
# Package signals_std_modulepush is used to handle all data that is pushed to other CoreProc
# modules. It doesnt export, but provides the following subfunctions:
# - GetListOfPushModules:
#   Returns an array containing a list of all modules, Signals will push data to.
# - Push2Modules
#   Executes pushing all data to the other modules. Internally, it calls a subfunction for each
#   module, which then handles the data preparation and push to conf_process.
####################################################################################################
package signals_std_modulepush;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# Global variables
####################################################################################################
my  $lstPushModules =
{
  DSM           =>  \&PushDSM,
  ATS           =>  \&PushATS,
  DRIVE         =>  \&PushDRIVE,
  UACC          =>  \&PushUACC,
  I15031        =>  \&PushI15031,
  ComDia_Signals=>  \&PushComDia,
  MEMLAY        =>  \&PushMEMLAY,
};

####################################################################################################
# GetListOfPushModules
#   Returns an array containing a list of all modules, Signals will push data to.
####################################################################################################
sub GetListOfPushModules
{
  return keys(%{$lstPushModules});
}

sub PushComDia
{
  my $PtCtrl = shift;
  my $whoami = shift;

  if (conf_process::IsModuleExistent('ComDia_Signals'))
    {
        conf_process::Push( $whoami, ['ComDia_Signals', 'COMDIA_SIGNALS_ELEMENTS'], $PtCtrl->{comdia}->{COMDIA_SIGNALS_ELEMENTS} );
        conf_process::Push( $whoami, ['ComDia_Signals', 'COMDIA_BCSIGNALS_ELEMENTS'], $PtCtrl->{comdia}->{COMDIA_BCSIGNALS_ELEMENTS} );
    }
}

####################################################################################################
# Push2Modules
#   Pushes all necessary content to other modules
# $_[0] Pointer to ctrl hash
# $_[1] WhoAmI Info of caller (Signals), so it doesn't need to be called from
#       signals_process::WhoAmI() explicitely
# Returns nothing
####################################################################################################
sub Push2Modules
{
  my  ($PtCtrl, $whoAmI) = @_;
  #Loop all available modules
  foreach my $module (sort(GetListOfPushModules()))
  {
    #Check if the module is present
    if(conf_process::IsModuleExistent($module))
    {
      #Call subfunction that handles that module
      conf_process::Log("# >> Pushing information to " . $module);
      &{$lstPushModules->{$module}}($PtCtrl, $whoAmI);
      conf_process::Log("# ...done");
    }
    else
    {
      #Log an error message
      conf_process::Log("Module " . $module . " is not present. Not pushing anything");
    }
  }
}

####################################################################################################
# PushDSM
#   Handles the data preparation for the DSM
# $_[0] Pointer to ctrl hash
# $_[1] WhoAmI
# Returns nothing
####################################################################################################
sub PushDSM
{
  my  ($PtCtrl, $whoAmI) = @_;
  my  $DFC_Ctrl = {'SIGNALS' => []};      #Hash with control information for DSM/DFC

  #Pushing a list of all PID Signals to DSM
  conf_process::Log("# >> Pushing PID list to DFC...");
  foreach my $pid (sort {$a <=> $b} keys %{$PtCtrl->GetPIDs})
  {
    #Fetch PID information
    my $temp = $PtCtrl->GetPID($pid);
    foreach my  $idx (sort {$a <=> $b} keys %{$temp->{INDICES}})
    {
      if($temp->{INDICES}->{$idx}->{SIGTYPE} == signals_constants->SIGNALS_TYPE_NORMAL)
      {
        #Now push every signal with this PID to the DFC list
        my  $signal = $PtCtrl->GetSignal($temp->{INDICES}->{$idx}->{SIGNAME});
        push @{$DFC_Ctrl->{SIGNALS}}, {
                                        'SIGNAME'         => $signal->GetName(),
                                        'SIG_PID'         => {'content' => $signal->GetPID()},
                                        'SIG_PID_IDX'     => {'content' => $signal->GetPIDIdx()},
                                        'SIG_LENGTH_DIA'  => {'content' => $signal->GetLength("DIA")},
                                        'SIG_LENGTH_CAN'  => {'content' => $signal->GetLength("CAN")},
                                        'SIG_VERBAL'      => $signal->GetVerbalInt("INCA"),
                                      };
      }
      elsif($temp->{INDICES}->{$idx}->{SIGTYPE} == signals_constants->SIGNALS_TYPE_MCSP)
      {
        #Now push every signal with this PID to the DFC list
        my  $signal = $PtCtrl->GetBCSignal($temp->{INDICES}->{$idx}->{SIGNAME});
        push @{$DFC_Ctrl->{SIGNALS}}, {
                                        'SIGNAME'         => $signal->GetName(),
                                        'SIG_PID'         => {'content' => $signal->GetPID()},
                                        'SIG_PID_IDX'     => {'content' => $signal->GetPIDIdx()},
                                        'SIG_LENGTH_DIA'  => {'content' => $signal->GetLength("DIA")},
                                        'SIG_LENGTH_CAN'  => {'content' => $signal->GetLength("CAN")},
                                        'SIG_VERBAL'      => $signal->GetVerbalInt("INCA"),
                                      };
      }


    }
  }

  #Push information to DSM
  conf_process::Push( $whoAmI, ["DSM"], $DFC_Ctrl);
}

####################################################################################################
# PushATS
#   Handles the data preparation for the ATS
# $_[0] Pointer to ctrl hash
# $_[1] WhoAmI
# Returns nothing
####################################################################################################
sub PushATS
{
  my  ($PtCtrl, $whoAmI) = @_;

  #Pushing a list of all Signals to ATS
  conf_process::Log("# >> Pushing Signal list to ATS...");
  my  $Push_ATS    = {'SIGNALS' => []};
  foreach my $sigName (@{$PtCtrl->GetSigNamesBySigNumInt()})
  {
    push @{$Push_ATS->{SIGNALS}},  {
                          'SIGNAME' =>  $sigName,
                        };
  }
  #Push information to ATS
  conf_process::Push( $whoAmI, ["ATS"], $Push_ATS);
}

####################################################################################################
# PushDRIVE
#   Handles the data preparation for the DRIVE
# $_[0] Pointer to ctrl hash
# $_[1] WhoAmI
# Returns nothing
####################################################################################################
sub PushDRIVE
{
  my  ($PtCtrl, $whoAmI) = @_;

  #Pushing a list of all Signals to DRIVE
  conf_process::Log("# >> Pushing Signal list to DRIVE...");
  my  $Push_DRIVE    = {'SIGNALS' => []};
  my  $sigName;
  my  $signal;

  foreach $sigName (@{$PtCtrl->GetSigNamesBySigNumInt()})
  {
    #Fetch the signal
    $signal = $PtCtrl->GetSignal($sigName);
    #Add the signal with name and length
    push @{$Push_DRIVE->{SIGNALS}},   {
                                        'SIGNAME'   =>  {'content' => $sigName},
                                        'SIGLENGTH' =>  {'content' => $signal->GetLength("DIA")},
                                        'VERBAL'    =>  {'content' => $signal->GetVerbalInt("C")->{NAME}},
                                      };
  }
  #Push information to DRIVE
  conf_process::Push( $whoAmI, ["DRIVE","IMPORTED"], $Push_DRIVE);
}


####################################################################################################
# PushUACC
#   Handles the data preparation for the UACC
# $_[0] Pointer to ctrl hash
# $_[1] WhoAmI
# Returns nothing
####################################################################################################
sub PushUACC
{
  my  ($PtCtrl, $whoAmI) = @_;
  my @uacc_signals_data;
 

  #Push Information to UACC (if uID usage is switched on)
  if($PtCtrl->UID_IsUsed() == 1)
  {
    conf_process::Log("# Creating push information to UACC...");
    my  $pushUACC = {
                      UACC_UID_CONF =>  {
                                          UACC_SIGNALS  =>  [],
                                        },
                    };
    my  $pid      = -1;
    my  $pidList  = [];
    #Create a list of all available Signals
    foreach my $sigName (@{$PtCtrl->GetSigNamesBySigNumInt()})
    {
      #Fetch Signal
      my  $signal = $PtCtrl->GetSignal($sigName);
      my  $verbal = $signal->GetVerbalInt("C");

      $pid      = $signal->GetPID();
      $pidList  = [];

      #Add the UACC info
      push @{$pushUACC->{UACC_UID_CONF}{UACC_SIGNALS}},
      {
        UACC_SIGNALS_NAME     =>  {'content' => $sigName},
        UACC_SIGNALS_VERBAL   =>  {'content' => $verbal->{NAME}},
        UACC_SIGNALS_PID      =>  {'content' => $pid},
        UACC_SIGNALS_UID      =>  {'content' => $PtCtrl->UID_GetUID($sigName)},
        UACC_SIGNALS_PID_LIST =>  {'content' => $pidList},
      };
    }
    conf_process::Log("# ...done");
    #Push information to UACC
    conf_process::Push( $whoAmI, ["UACC"], $pushUACC);
  }

   if(exists($PtCtrl->{PUSH}->{UACC})) 
   {
      @uacc_signals_data = @{$PtCtrl->{PUSH}->{UACC}};
      conf_process::Log("# Phase 17: Pushing Signal list to UACC...");
      #Push information to UACC
      conf_process::Push( $whoAmI, ["UACC", "UACC_SIGNALS_DATA"],\@uacc_signals_data);
      conf_process::Log("# ...done");
    }

}


####################################################################################################
# PushI15031
#   Handles the data preparation to I15031
# $_[0] Pointer to ctrl hash
# $_[1] WhoAmI
# Returns nothing
####################################################################################################
sub PushI15031
{
  my  ($PtCtrl, $whoAmI) = @_;
  #Load the ISO configuration
  my  $isoConf  = $PtCtrl->GetISOConf();

  conf_process::Log("# Creating push information to I15031...");
  #Build the hash to be pushed
  my  $isoPush  =
  {
    I15031 =>
    {
      #PID structure as per ISO/SAE specification
      OBD_STRUCTURE =>
      {
        PIDLIST => [],
      },
      #PID structure as per project configuration
      PID_CONFIGURATION =>
      {
        PIDLIST => [],
      },
      FILLSIGNALS =>
      {
        FILLSIGBYID =>  {},
      }
    },
  };

  ##################################################################################################
  #Create the OBD ISO/SAE structure
  ##################################################################################################
  $isoPush->{I15031}{OBD_STRUCTURE}{ISOCONFPRESENCE} = $PtCtrl->GetISOConfPresence();
  if($PtCtrl->GetISOConfPresence() == 1)
  {

    $isoPush->{I15031}{OBD_STRUCTURE}{VERSIONINFO} =
    {
      SPECTYPE  =>  {'content' => $isoConf->GetSpecType()},
      DATE      =>  {'content' => $isoConf->GetVersionDate()},
    };

    foreach my $pidNum ($isoConf->GetListPIDs())
    {
      my  $pid  = $isoConf->GetPID($pidNum);
      #Create one PID hash
      my  $pidPush  = {
                        PIDNUM      =>  {'content' => $pidNum},
                        ELEMENTLIST =>  [],
                      };
      #Add all elements to the PID
      for(my $idx = 0; $idx < $pid->GetNumElements(); $idx++)
      {
        #Fetch element from ISO conf
        my  $elm = $pid->GetElement($idx);
        #Push element to the PID
        push @{$pidPush->{ELEMENTLIST}},
        {
          OCCUPIEDBYTES => {'content' => $elm->GetStartByte()},
          LENGTH        => {'content' => $elm->GetLength()},
          SUPPORT       => {'content' => $elm->IsSupport()},
          ISORESERVED   => {'content' => $elm->IsReserved()},
        };
      }
      #Store the PID in the ISO list
      push @{$isoPush->{I15031}{OBD_STRUCTURE}{PIDLIST}}, $pidPush;
    }
  }
  ##################################################################################################
  #Create the PID project configuration
  ##################################################################################################
  foreach my  $pid (sort {$a <=> $b} keys %{$PtCtrl->GetPIDs()})
  {
    #Fetch the configured PID from the CTRL hash
    my  $pidHash =  $PtCtrl->GetPID($pid);
    #Prepare the PID hash
    my  $pidPush  = {
                      PIDNUM      =>  {'content' => $pid},
                      SIGNALLIST  =>  [],
                    };
    foreach my  $startBit (sort {$a <=> $b} keys %{$pidHash->{INDICES}})
    {
      #Fetch the element
      my  $element  = $pidHash->{INDICES}->{$startBit};
      #Fetch the assigned Signal
      my  $sigName  = $element->{SIGNAME};
      my  $signal   = $PtCtrl->CS_GetSignalBySigName($sigName);
      my  $isfillsig= 0;
      if($PtCtrl->CS_IsFillSig($sigName) || $PtCtrl->CS_IsFillSig_NZ($sigName))
      {
          $isfillsig= 1;
      }
      #Add the Signal to the PID
      push @{$pidPush->{SIGNALLIST}},
      {
        SIGNALNAME    =>  {'content' => $sigName},
        SIGNALID      =>  {'content' => $signal->GetSigNum()},
        OCCUPIEDBYTES =>  {'content' => signals_std_pidctrl_common::GetDataByteByBitRange($startBit, $element->{ENDBIT})},
        SIGNALLENGTH  =>  {'content' => $signal->GetLength("DIA")},
        BITPOSITION   =>  {'content' => $startBit},
        ISFILLSIGNAL  =>  {'content' => $isfillsig},
      };
    }
    #Store the PIPD in the configured list
    push @{$isoPush->{I15031}{PID_CONFIGURATION}{PIDLIST}}, $pidPush;

  }
  #Create list of all fill signals
  foreach my $fillSigName ($PtCtrl->CS_GetListFillSignalNames())
  {
    my  $signal   = $PtCtrl->CS_GetSignalBySigName($fillSigName);
    $isoPush->{I15031}{FILLSIGNALS}{FILLSIGBYID}{$signal->GetSigNum()} =
    {
      SIGNALNAME    =>  {'content' => $fillSigName},
      SIGNALLENGTH  =>  {'content' => $signal->GetLength("DIA")},
    }
  }
    #Create list of all Non Zero Value fill signals
  foreach my $fillSigName ($PtCtrl->CS_GetListNonZeroFillSignalNames())
  {
    my  $signal   = $PtCtrl->CS_GetSignalBySigName($fillSigName);
    $isoPush->{I15031}{FILLSIGNALS}{FILLSIGBYID}{$signal->GetSigNum()} =
    {
      SIGNALNAME    =>  {'content' => $fillSigName},
      SIGNALLENGTH  =>  {'content' => $signal->GetLength("DIA")},
    }
  }
  conf_process::Log("# ...done");
  #Push information to I15031
  conf_process::Push( $whoAmI, ["I15031"], $isoPush);
}

####################################################################################################
# PushMEMLAY
#   Handles the push information to Memlay for checking of measurement point usage
# $_[0] Pointer to ctrl hash
# $_[1] WhoAmI
# Returns nothing
####################################################################################################
sub PushMEMLAY
{
  my  ($PtCtrl, $whoAmI) = @_;
  if($PtCtrl->GetPush2MemLay() == 1)
  {
    my  $pushData =
    {
      MEMLAY_CHECKLOC =>
      {
        MEMLAY_CHECKLOC_SIGNALS =>  [],
        FileRef                 =>  "Messagereferences created by " . $whoAmI,
      },
    };
    conf_process::Log("# Creating push information to MEMLAY...");
    #Loop all labels that are referenced, consider the ones for C-Code and PaVaSt imports
    foreach my $label ( $PtCtrl->GetListOfLabelyByGenerationType("C_CODE"),
                        $PtCtrl->GetListOfLabelyByGenerationType("PAVAST"))
    {
      #Remove possible array brackets...
      $label =~ s/\[.*\]//;
      #Put label into list
      push @{$pushData->{MEMLAY_CHECKLOC}{MEMLAY_CHECKLOC_SIGNALS}}, {content => $label};
    }

    #Push information to MEMLAY
    conf_process::Push( $whoAmI, ["MEMLAY"], $pushData);
    conf_process::Log("# ...done");
  }
  else
  {
    conf_process::Log("# Push feature for MemLay for measurement determination is switched off.");
  }
}

####################################################################################################
# PushI14229
#   Handles the push information to Memlay for checking of measurement point usage
# $_[0] Pointer to ctrl hash
# $_[1] WhoAmI
# Returns nothing
####################################################################################################
sub PushI14229
{
    my  ($PtCtrl, $whoAmI) = @_;

    my $hashRDBIConf =
	  		  {
				  'DESC'                  => {'content' => undef},
				  'I14229_RDBI_TABLENAME' => {'content' => undef},
				  'I14229_RDBI_RECORD'    => []
		 	  };
    if(conf_process::IsModuleExistent("I14229") && conf_process::IsModuleExistent("I14229_RDBI"))
    {
      
	  if(exists($PtCtrl->{PUSH}->{I14229_RDBI}))
	  {
	      conf_process::Log("# Phase 17: Pushing Signal list to I14229_RDBI...");
		  $hashRDBIConf =
			  {
				  'DESC'                  => {'content' => 'Auto generated list of RDBI records of type signals with external PID and protection mask'},
				  'I14229_RDBI_TABLENAME' => {'content' => 'I14229_Rdbi_Config_cs'},
				  'I14229_RDBI_RECORD'    => {'content' => \@{$PtCtrl->{PUSH}->{I14229_RDBI}}}
			  };
	      #Push information to I14229_RDBI
          conf_process::Push( $whoAmI, ["I14229", "I14229_RDBI", "I14229_RDBI_CONFIG"], [$hashRDBIConf]);
          conf_process::Log("# ...done");
      }
      else
	  {
	      conf_process::Log("# No Signal list available to push to I14229_RDBI...");
	  }
    }
    else
    {
      conf_process::Log("# ...push process to I14229_RDBI failed because there is no I14229_RDBI");
      $PtCtrl->AddMessage("Couldn\'t push signal information to I14229_RDBI because I14229_RDBI isn\'t available");
     }
  
}
####################################################################################################
# PushDcm
# Handles the push information to Dcm
# $_[0] Pointer to ctrl hash
# $_[1] WhoAmI
# Returns nothing
####################################################################################################
sub PushDcm
{
    my  ($PtCtrl, $whoAmI) = @_;
    my @DcmDspDid = ();
    my @DcmDspData = ();
    my @DcmDspDidSupp = ();
    my @DcmDspDataSupp = ();
    my @DcmDspDidInfo = ();
    my @DcmDspDidVerbCfg_Signals = ();
    my @DcmDspDidReadSessionRef = ();
    my $didAccessInfo = "";
    my $DcmDspDataUsePortUsed = "";
    
    #DcmDspDataPortused from the feature configuration
    if($PtCtrl->GetSignalsFeature('SIGNALS_DID_CONFIG_DATAPORT_USED') eq 'USE_DATA_SYNCH_CLIENT_SERVER')
    {
        $DcmDspDataUsePortUsed = "USE_DATA_SYNCH_CLIENT_SERVER";
    }
    else
    {
        $DcmDspDataUsePortUsed = "USE_DATA_SYNCH_FNC";
    }
    
    # DID access info defined by signals
    push @DcmDspDidInfo,
    {
        'DcmDspDidInfo__KEY'          => {'content' => "DcmDspDidInfo_Signals"},
        'DcmDspDidDynamicallyDefined' => {'content' => "False"},
        'DcmDspDidAccess' => { 
                                'DcmDspDidRead' => {
                                                        'DcmDspDidRead__KEY'        => {'content' => "DcmDspDidAccess"},
                                                        'DcmDspDidReadSessionRef'   => [
                                                                                            {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Dcm/DcmConfigSet/DcmDsp/DcmDspSession/" . "DEFAULT_SESSION"},
                                                                                            {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Dcm/DcmConfigSet/DcmDsp/DcmDspSession/"."EXTENDED_DIAGNOSTIC_SESSION"},
                                                                                        ],
                                                        
                                                    },
                            },  
       
    };
    
    # When WWHOBD is active in the project ,use the DID access info already defined by WWHOBD
    if($PtCtrl->GetSysConstValue("I27145_SC") == 1)
    {
        $didAccessInfo = "DcmDspDidInfo_i27145";
    }
    else
    {
        # DID access info defined by Signals
        $didAccessInfo = "DcmDspDidInfo_Signals";
    }
    
    #Get all the PIDs configured in the project to generate the DIDs for signals of these PIDs
    foreach my $pidNum (sort {$a <=> $b} keys %{$PtCtrl->GetPIDs()})
    {
        #Get the hash for this PID
        my $pid = $PtCtrl->GetPID($pidNum);
        #PID number in Hex
        my  $pidNumHex  =  (sprintf("%02x", $pidNum));
        #DID number for every PID
        my  $didNum = "f4". $pidNumHex;
        my  $didNumHex = "0x". $didNum;
        # DID number in decimal
        my $didNumDec = signals_common::Hex2Dez($didNumHex);
        #Count value needed when there are multiple signals in a single PID
        my $cnt = 1;
        my @DcmDspDidSignal = ();
        #Now sort the indices of this PID
        foreach my $pidIdx (sort {$a <=> $b} keys %{$pid->{INDICES}})
        {
            my $signallength = $PtCtrl->{CTRL}->{NUMBERS}->{PID}->{USED}->{$pidNum}->{INDICES}->{$pidIdx}->{LENGTH};
            # Collect the DID Signal Data for every index
            push @DcmDspDidSignal,
                                {
                                   'DcmDspDidSignal__KEY' => {'content' => "DcmDspDidSignal_". $cnt},
                                   'DcmDspDidDataPos'     => {'content' => $pidIdx},
                                   'DcmDspDidDataRef'     => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Dcm/DcmConfigSet/DcmDsp/" . "DcmDspData_".$didNum."_" .$cnt},     
                                };
            # Collect the DID Data for every signal
            push @DcmDspData,
                                {
                                    'DcmDspData__KEY'     => {'content' => "DcmDspData_".$didNum."_".$cnt},
                                    'DcmDspDataReadFnc'	  => {'content' => "DcmDspUDS_RDBI_ID_ReadData_0x".$didNum."_".$cnt},
                                    'DcmDspDataSize'	  => {'content' => $signallength},
                                    'DcmDspDataUsePort'   =>  {'content' => $DcmDspDataUsePortUsed},
                                    'DcmDspDataInfoRef'   => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Dcm/DcmConfigSet/DcmDsp/"."DcmDspDataInfo_FixedLength_True_signals"},    
                                };
            $cnt++;
        }
        #Collect the DIDs for all the PIDs
        push @DcmDspDid,
                            {
                                'DcmDspDid__KEY'      => {'content' => "DcmDspDid_".$didNum},
                                'DcmDspDidIdentifier' => {'content' => $didNumDec},
                                'DcmDspDidInfoRef'	  => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Dcm/DcmConfigSet/DcmDsp/" . $didAccessInfo},
                                'DcmDspDidSignal'     =>   \@DcmDspDidSignal
                               
                            };
        #Create the DID verbal compumethod for every DID                    
        push @DcmDspDidVerbCfg_Signals,
            {
                'DidVerbCfg__KEY'        => {'content' => "DidVerbCfg_".$didNum."_Signals"},
                'DidVerbDesc'	         => {'content' => "PID_0x".$pidNumHex."_DID"},
                'DidVerbDocuChapterRef'	 => {'content' => ""},
                'DidVerbDocuDesc'        => {'content' => "PID_0x".$pidNumHex."_DID"},
                'DcmDspDidRef'	         => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Dcm/DcmConfigSet/DcmDsp/" . "DcmDspDid_".$didNum},
               
            };
    }
    # Push the all the collected information of DIDs, DID Data, DIDInfo, DataInfo to Dcm configuration set
    conf_process::Push(
    "SIGNALS",
    ["Dcm"],
        {
            'Dcm__KEY'  => {'content' => 'Dcm'},
            'DcmConfigSet' =>{'DcmConfigSet__KEY'  => {'content' => 'DcmConfigSet'},  
                                'DcmDsp'=>{'DcmDsp__KEY' => {'content' => 'DcmDsp'},
                                                                'DcmDspDataInfo'=>{
                                                                                    'DcmDspDataInfo__KEY'      => {'content' => "DcmDspDataInfo_FixedLength_True_signals"},
                                                                                    'DcmDspDataFixedLength'	   => {'content' => "True"}
                                                                                 },
                                                                'DcmDspDidInfo' => \@DcmDspDidInfo,
                                                                'DcmDspDid'     => \@DcmDspDid,
                                                                'DcmDspData'    => \@DcmDspData
                                                        
                                                            },
                                                            
                            },                      
        },
        '/AUTOSAR_Dcm/EcucModuleDefs'
    );
    #Push all the collected information of DID verbal compumethod to rba_DcmDspUds_DID Dataset
    conf_process::Push(
    "SIGNALS",
    ["rba_DcmDspUDS_DID"],
        {
            'rba_DcmDspUDS_DID__KEY'  => {'content' => 'rba_DcmDspUDS_DID'},
            'rba_DcmDspUDS_DID_DataSet' => {'rba_DcmDspUDS_DID_DataSet__KEY'  => {'content' => 'rba_DcmDspUDS_DID_DataSet_0'},  
                                'DidVerbGenCfg'=> {'DidVerbGenCfg__KEY' => {'content' => 'DidVerbGenCfg'},
                                                                'DidVerbCfg'   => \@DcmDspDidVerbCfg_Signals
                                                            },
                                                            
                            },                      
        },
        '/RB/RBA/rba_DcmDspUDS_DID/EcucModuleDefs'
    );
    
    #Collect the DIDSignal data, DID Data and DIDs information for all the support Data PIDs
    foreach my $suppPIDNum (signals_constants->SupportDataPIDs)
    {   
        my @DcmDspDidSignalSupp = ();
        my $didNumSuppPID = "f4".$suppPIDNum;
        my $didNumSuppPIDHex = "0x".$didNumSuppPID;
        my $didNumSuppPIDDec = signals_common::Hex2Dez($didNumSuppPIDHex);
        push @DcmDspDidSignalSupp,
                            {
                               'DcmDspDidSignal__KEY' => {'content' => "DcmDspDidSignal_1"},
                               'DcmDspDidDataPos'     => {'content' => 0},
                               'DcmDspDidDataRef'     => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Dcm/DcmConfigSet/DcmDsp/"."DcmDspData_".$didNumSuppPID."_1"},     
                            };
        push @DcmDspDataSupp,
                        {
                            'DcmDspData__KEY'     => {'content' => "DcmDspData_".$didNumSuppPID."_1"},
                            'DcmDspDataReadFnc'	  => {'content' => "DcmDspUDS_RDBI_ID_ReadData_0x".$didNumSuppPID."_1"},
                            'DcmDspDataSize'	  => {'content' => 32},
                            'DcmDspDataUsePort'   => {'content' => "USE_DATA_SYNCH_FNC"},
                            'DcmDspDataInfoRef'   => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Dcm/DcmConfigSet/DcmDsp/"."DcmDspDataInfo_FixedLength_True_signals"},    
                        };

        push @DcmDspDidSupp,
                        {
                            'DcmDspDid__KEY'      => {'content' => "DcmDspDid_".$didNumSuppPID},
                            'DcmDspDidIdentifier' => {'content' => $didNumSuppPIDDec},
                            'DcmDspDidInfoRef'	  => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Dcm/DcmConfigSet/DcmDsp/".$didAccessInfo},
                            'DcmDspDidSignal'     => \@DcmDspDidSignalSupp
                           
                        };
    }
    
    #Push the collected information of Support data PIDs to Dcm Configuration dataset
    conf_process::Push(
    "SIGNALS",
    ["Dcm"],
        {
            'Dcm__KEY'  => {'content' => 'Dcm'},
            'DcmConfigSet' =>{'DcmConfigSet__KEY'  => {'content' => 'DcmConfigSet'},  
                                'DcmDsp'=>{'DcmDsp__KEY' => {'content' => 'DcmDsp'},
                                                                'DcmDspDid'     => \@DcmDspDidSupp,
                                                                'DcmDspData'    => \@DcmDspDataSupp
                                                            },
                                                            
                            },                      
        },
        '/AUTOSAR_Dcm/EcucModuleDefs'
    );
       
}



####################################################################################################
# Anonymous function
####################################################################################################
{
  1;
}
