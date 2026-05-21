#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH,  STUTTGART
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

package signals_report;

#- pragmas and packages
use strict;
use Exporter;
#use Data::Dumper;
my $tempH;

####################################################################################################
# CreateReport
#   Creates the report file for this configuration run
# $_[0] Pointer to config hash
# $_[1] Pointer ro report hash
# $_[2] Module name
####################################################################################################
sub CreateReport
{
  my  $PtConf   = $_[0];
  my  $PtReport = $_[1];
  my  $WhoAmI   = $_[2];
  my  $sigName;
  my  $signal;
  my  $virtSigString;
  my  $conv;
  my  $loop;
  my  $loop1;
  my  $tempString;
  my  $pid;
  my  $pidHash;
  my  $pidIdx;
  my  $extsignum;
  my  $implStr    = "";
  my  $noImplStr  = "";
  my  $errString  = "";
  my  $warn;
  my  $message;
  my  $list;
  my  $messName;
  my  $ctChapter  = 1;
  my  $signals;
  my  $compu;
  my  $chapter;
  my  $chapter1;
  my  $report;
  my  $temp;
  my  $temp1;
  my  $CMUnused;
  my  $cmList     = [];
  my  $loopCM;
  my  $found;
  my  $uIDFaulty;
  my  $warnings       = [];
  my  $SigNumExtText  = "";
  my  $SigNumExt      = "";
  my  $SigNumPID      = "";
  my  $SigNumPIDIdx   = "";
  my  $title          = "";
  my  $var            = "";
  my  $numOverwrittenImpl = 0;
  my  $numOverwrittenMess = 0;

  #Variables for PID list generation
  my  $Content        = ();
  my  $lengthPID      = 33;
  my  $lengthPIDVerb  = 0;
  my  $lengthPIDVal   = 0;
  my  $lengthNum      = 43;
  my  $lengthNumVerb  = 0;
  my  $lengthNumVal   = 0;
  my  $verbalInt      = "";
  my  $freezeConfig   = $PtConf->GetFreezeConf();


  $report = signals_report_gen->New(
                                      module => 'Signals (version ' .
                                                signals_std_process::GetVersion() . ')',
                                   );
  ##################################################################################################
  #Build chapter for global information
  ##################################################################################################
  $chapter  = {
                title   =>  "Quick info",
                id      =>  "QuickInfo",
                content =>  [],
              };
  $temp     = {
                type      =>  "TABLE",
                colwidths =>  [48,76],
                nobreak   =>  [0,1],
                border    =>  0,
                separator =>  ":",
                content   =>  [],
              };
  #Display number of correct configured Signals
  push  @{$temp->{content}},  ["Number of correct configured Signals",
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_NORMAL)  +
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_ARRAY)   +
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_VIRTUAL) +
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_MCSP)    +
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_FID)
                              ];
  
  push  @{$temp->{content}},  ["  Number of standard Signals",
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_NORMAL)." (".$PtConf->signals_std_ctrl_sub_allsignal::GetNumFloatSignals().
                                            " float signals are configured in the project. Please check chapter ####ref:FloatInformation#### for more information)"
                              ];
  push  @{$temp->{content}},  ["  Number of bit combiner Signals",
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_MCSP)
                              ];
  if($PtConf->GetInvalidVirtualSignalLengthCount())
  {
      $var = " (". $PtConf->GetInvalidVirtualSignalLengthCount().
              " signals with incorrect length configured, check signals' warnings)";
  }
  else
  {
      $var = "";
  }                            
  push  @{$temp->{content}},  ["  Number of virtual Signals",
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_VIRTUAL).
                               $var
                              ];
  push  @{$temp->{content}},  ["  Number of Array Signals",
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_ARRAY)
                              ];
  push  @{$temp->{content}},  ["  Number of FId Signals",
                               $PtConf->CS_GetNumSignalsByType(signals_constants->SIGNALS_TYPE_FID)
                              ];
  if($PtConf->GetSupportPrio())
  {
    push  @{$temp->{content}},  [
                                  "Number of overwritten Implementations",
                                  "<NUMOVERWRITTENIMP>"
                                ];
    push  @{$temp->{content}},  [
                                  "Number of overwritten Messages",
                                  "<NUMOVERWRITTENMESS>"
                                ];
  }
  #Display number of Signals that were ommited due to the project usecase
  if($freezeConfig->ExistsFreezeConfig())
  {
    if($freezeConfig->GetProjectUsecase() eq "OEM")
    {
      push  @{$temp->{content}},  [ "Signal ommited for project usecase \"OEM\"",
                                    $freezeConfig->GetNumberSignalNamesUnusedInProject()],
    }
  }
  #Display number of faulty Signals
  push  @{$temp->{content}},  ["Faulty (and therefore unused) Signals",
                                (
                                  scalar(@{$PtConf->GetSignalsUnused}) +
                                  scalar(@{$PtConf->CTRL_ImplGetUnused}) +
                                  scalar(@{$PtConf->GetBCSignalsUnused()}) +
                                  scalar(@{$PtConf->GetVirtualSignalsUnused()}) +
                                  scalar(@{$PtConf->GetArraySignalsUnused()})+
                                  scalar(@{$PtConf->GetFidSignalsUnused()})
                                ) .
                                " (See chapter ####ref_title:ErrorList####)",

                              ];
  push @{$chapter->{content}}, $temp;
  $report->AddChapter($chapter);

  ##################################################################################################
  # Build chapter for general informations
  ##################################################################################################
  $chapter  = {
                title   =>  "General settings",
                id      =>  "general",
                content =>  [],
              };
  $temp     = {
                type    =>  "TABLE",
                colwidths =>  [38,58],
                nobreak   =>  [0,1],
                border    =>  0,
                separator =>  ":",
                content   =>  [],
              };
  push @{$chapter->{content}},
  {
    type    =>  "PARA",
    content =>  "This chapter lists all general settings that are done to support certain " .
                "features in Signals",
  };
  #Add all necessary content
  push @{$temp->{content}},
  [
    "Support of prio mechanism",
    signals_constants->SIGNALS_MAP_NO_YES->{$PtConf->GetSupportPrio()}
  ];
  push @{$temp->{content}},
  [
    "Support for Prio Filter Mechanism",
    signals_constants->SIGNALS_MAP_NO_YES->{$PtConf->GetPrioFilter()}
  ];
  push @{$temp->{content}},
  [
    "Support of relative PID addressing",
    signals_constants->SIGNALS_MAP_NO_YES->{$PtConf->OBDConfig_GetSupportRelativeAddressing()}
  ];
  #Add information about switched off Signals
  push  @{$temp->{content}},  [
                                "Switch off configuration is used",
                                signals_constants->SIGNALS_MAP_NO_YES->{$PtConf->SwitchOff_GetUsage()}
                              ];
  if($PtConf->SwitchOff_GetUsage() == 1)
  {
    push  @{$temp->{content}},  [
                                  "  Number of switched off Signals:",
                                  $PtConf->SwitchOff_GetNumSwitchedOff() .
                                  " (See chapter ####ref:SoList####)"

                                ];
  }
  push  @{$temp->{content}},
  [
    "Freeze configuration is used",
    signals_constants->SIGNALS_MAP_NO_YES->{$freezeConfig->ExistsFreezeConfig()}
  ];
  if($freezeConfig->ExistsFreezeConfig())
  {
    push  @{$temp->{content}},
    [
      "  Project usecase",
      $freezeConfig->GetProjectUsecase()
    ];
  }

  if($PtConf->GetForceConvCalcMethodStd() == 0)
  {
    #Usage of new conversion calculation method
    push  @{$temp->{content}},
    [
      "Conversion calculation method",
      "New, optimised rounding algorithm",
    ];
  }
  else
  {
    #Usage of old conversion calculation method
    push  @{$temp->{content}},
    [
      "Conversion calculation method",
      "Conventional",
    ];
  }
  if($PtConf->{UID}->{USEUID})
  {
     push  @{$temp->{content}},  [
                                    "Usage of UID mechanism","YES"
                                 ];
  }
  else
  {
     push  @{$temp->{content}},  [
                                     "Usage of UID mechanism","NO"
                                 ];
  }

  push @{$chapter->{content}}, $temp;
  $report->AddChapter($chapter);

  ##################################################################################################
  #Build list of implemented signals
  ##################################################################################################
  my  $chapSignals  = {
                        title   =>  "List of all properly configured Signals",
                        type    =>  "CHAPTER",
                        id      =>  "allcorrectsignals",
                        content =>  [],
                      };
  $chapter  = {
                type    =>  "CHAPTER",
                title   =>  'All std. signals that are configured properly (' .
                            scalar(@{$PtConf->GetSigNamesBySigNumInt}) . ' Signal(s))',
                id      =>  'CorrectSignals',
                content =>  [],
              };
  $SigNumExtText = "External signal number";

  foreach $sigName (@{$PtConf->GetSigNamesBySigNumInt})
  {
    my  $pidContent = [];
    my  $uid_value;
    #Get the signal according to the signal name
    $signal     = $PtConf->GetSignal($sigName);
    $verbalInt  = $signal->GetVerbalInt("C");

    $SigNumExt = $signal->GetSigNumExt();
    if($SigNumExt == -1)
    {
      $SigNumExt = "---";
    }
    if($PtConf->UID_IsUsed() == 1)
    {
       if($signal->GetName() eq "Signals_Default")
       {
          $uid_value = 0;
       }
       else
       {
          $uid_value = $PtConf->UID_GetUID($signal->GetName);
       }
    }
    else
    {
       $uid_value = -1;
    }
    #Create a new table for each Signal
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [43,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content   =>  [
                                  ["Signal name", $signal->GetName()],
                                  ["Description", $signal->GetDesc()],
                                  ["Assigned message", $signal->GetDatatype() . "  " . $signal->GetLabel],
                                  ["Assigned internal signal number", $signal->GetSigNum()],
								  ["External Representation of Signal(DIA)",$signal->GetRawExternType("DIA")],
								  ["External Representation of Signal(CAN)",$signal->GetRawExternType("CAN")],
                                  ["Verbal conversion in C-Code", $verbalInt->{NAME}],
                                  ["Verbal conversion in INCA", $signal->GetVerbalInt("INCA")],
                                  ["Assigned UID number", $uid_value],
                                  [$SigNumExtText, $SigNumExt],
                                ],
                };

    #Old PID handling

    if($PtConf->CS_IsFillSig($signal->GetName()) || $PtConf->CS_IsFillSig_NZ($signal->GetName()))
    {
      #Special treatment for fill Signals as they might be assigned to several PIDs
      push @{$temp->{content}},   ["OBD configuration", ""],
                                  ["  Assigned PID", "Fill Signal is possibly assigned to ".
                                   "more than one PID, check chapter ####ref:PIDChapter#### ".
                                   "for details"
                                  ];
    }
    else
    {
      $SigNumPID    = $signal->GetPID();
      if($SigNumPID == -1)
      {
        #Create the content to be written into the report
        push @{$temp->{content}},   ["OBD configuration", "No OBD relevance"];
      }
      else
      {
        #Create the content to be written into the report
        push @{$temp->{content}},   ["OBD configuration", ""],
                                    ["  Assigned PID", $SigNumPID],
                                    ["  Assigned databyte(s) in PID", $signal->GetPIDDatabyte()],
                                    ["  Type of PID configuration", $signal->GetPIDImplementationReport()];
      }
    }
    push @{$temp->{content}}, ["Index of assigned conversion for DIA", $signal->GetConvIdx("DIA")],
                              ["Length in Bits for DIA", $signal->GetLength("DIA")],
                              ["Index of assigned conversion for CAN", $signal->GetConvIdx("CAN")],
                              ["Length in Bits for CAN", $signal->GetLength("CAN")],
                              ["Configuration file of message", $signal->GetFileMess],
                              ["Module Ref",$signal->GetModuleRef()],
                              ["Configuration file of implementation", $signal->GetFileImpl],
                              ["Support of signed values", signals_constants->SIGNALS_MAP_TRUE_FALSE->{$signal->GetSupportSigned}],
                              ["DIAP switch", $signal->GetDiapSwitch()];
	if($signal->GetLimitTesterValue("DIA") == 1)
	{
		push @{$temp->{content}}, ["Min Allowed External Value(DIA)",$signal->GetExtFloatMin("DIA")],
								  ["Max Allowed External Value (DIA)",$signal->GetExtFloatMax("DIA")];
	}
	if($signal->GetUnitConvFlag("DIA") == 1)
	{
		push @{$temp->{content}}, ["Factor for Unit Conversion(DIA)",$signal->GetUnitFactor("DIA")],
								  ["Offset for Unit Conversion(DIA)",$signal->GetUnitOffset("DIA")];
	}
	if($signal->GetLimitTesterValue("CAN") == 1)
	{
		push @{$temp->{content}}, ["Min Allowed External Value(CAN)",$signal->GetExtFloatMin("CAN")],
								  ["Max Allowed External Value(CAN)",$signal->GetExtFloatMax("CAN")];
	}
	if($signal->GetUnitConvFlag("CAN") == 1)
	{
		push @{$temp->{content}}, ["Factor for Unit Conversion(CAN)",$signal->GetUnitFactor("CAN")],
								  ["Offset for Unit Conversion(CAN)",$signal->GetUnitOffset("CAN")];
	}	
    if($PtConf->GetFreezeConf()->ExistsFreezeConfig())
    {
      ################################################################################################
      #Add freeze configuration content, if present
      ################################################################################################
      push @{$temp->{content}}, ["Freeze configuration", signals_constants->SIGNALS_MAP_NO_YES->{$signal->IsFreezeConfig()}];
      if($signal->IsFreezeConfig())
      {
        push @{$temp->{content}}, ["Overwritten parameters", join("\n", $signal->GetFreezeConfigParams())];
        push @{$temp->{content}}, ["Number of freeze special data", $freezeConfig->getFreezeSdNum($signal->GetName() )];
      }
    }

    #Add warnings
    $tempString = "";
    if(scalar(@{$signal->GetWarnings()}) > 0)
    {
        $tempString .= join("\n", @{$signal->GetWarnings()});
    }
    if($PtConf->CTRL_ImplGetNumber($signal->GetName()) > 0)
    {
      #More than one configuration was found for this signal. Display that
      $tempString .=  "More than one implementation configurations were found for this signal." .
                      "The one found in the file above had the highest priority.\n";
    }
    if($tempString eq "")
    {
      $tempString = "No warnings";
    }
    push @{$temp->{content}}, ["List of warnings", $tempString];

    #Add hints (if present)
    if(scalar(@{$signal->GetHints()}) > 0)
    {
      push @{$temp->{content}}, ["Hints", join("\n", @{$signal->GetHints()})];
    }
    #Add the Signal table to the chapter
    push @{$chapter->{content}}, $temp;
  }
  push @{$chapSignals->{content}}, $chapter;

  ##################################################################################################
  #Build list of Bit Combiner  signals
  ##################################################################################################
  my  @lstBCSignals = $PtConf->GetListBCSignals();
  my  $bcChapter  = {
                      type    =>  "CHAPTER",
                      title   =>  'All Bit Combiner signals that are configured properly (' .
                                  scalar(@lstBCSignals) . " Signal(s))",
                      id      =>  'BCSignals',
                      content =>  [],
                    };
  if(scalar(@lstBCSignals) == 0)
  {
    push @{$bcChapter->{content}}, {
                                    type    =>  "PARA",
                                    content =>  "No Bit Combiner Signals were configured",
                                 };
  }
  else
  {
    foreach my $sigName (@lstBCSignals)
    {
      my  $bcSignal = $PtConf->GetBCSignal($sigName);
      foreach my $bcSigReport (@{$bcSignal->GetReport()})
      {
        push @{$bcChapter->{content}}, $bcSigReport;
      }
    }
  }
  #Add the BC chapter to the main Signal chapter
  push @{$chapSignals->{content}}, $bcChapter;

  my  $lstOBDSrcSignals = $PtConf->GetSrcSignals();
  if(scalar(keys(%{$lstOBDSrcSignals})) > 0)
  {
    $chapter  = {
                type    =>  "CHAPTER",
                  title   =>  'OBD Signals that lead to Bit Combiner Signals',
                  id      =>  'OBD_SRC_BCSignals',
                  content =>
                  [
                    {
                      type    =>  "PARA",
                      linebreak=> 1,
                      width   =>  100,
                      content =>  "OBD Signals that are bit sampled will be used to create bit ".
                                  "combiner Signals. After this creation, the source Signals ".
                                  "will be ommited. See the list of source Signals and the ".
                                  "related bit combiner Signals that were created by them",
                    },
                  ],
                };
    foreach my $sigName (sort(keys(%{$lstOBDSrcSignals})))
    {
      my  $sig = $lstOBDSrcSignals->{$sigName};
      my  $table =  {
                      type      =>  "TABLE",
                      colwidths =>  [38,58],
                      nobreak   =>  [0,1],
                      border    =>  0,
                      separator =>  ":",
                      header    =>  ["Source Signal", $sig->{source}],
                      content   =>  [],

                    };
      push @{$table->{content}},  ["Source Signal name", $sig->{source}],
                                  ["Description", $sig->{sourcedesc}],
                                  ["Configured in files", $sig->{filerefmess} . "\n" . $sig->{filerefimpl}],
                                  ["Resulting Bit combiner Signal", $sig->{destination}];
      push @{$chapter->{content}}, $table;
    }
    push @{$chapSignals->{content}}, $chapter;
  }

  ##################################################################################################
  #Build list of virtual signals
  ##################################################################################################
  $chapter  = {
                type    =>  "CHAPTER",
                title   =>  'All virtual signals that are configured properly (' .
                            scalar(@{$PtConf->GetVirtualSigNamesBySigNumInt()}) . " Signal(s))",
                id      =>  'VirtualSignals',
                content =>  [],
              };

  if(scalar @{$PtConf->GetVirtualSigNamesBySigNumInt()} == 0)
  {
    $temp = {
              type    =>  "PARA",
              content =>  "No virtual signals",
            };
    push @{$chapter->{content}}, $temp;
    push @{$chapSignals->{content}}, $chapter;
  }
  else
  {

    foreach $sigName (@{$PtConf->GetVirtualSigNamesBySigNumInt()})
    {
      #Get the signal according to the signal name
      $signal = $PtConf->GetVirtualSignal($sigName);

      $virtSigString = "uint32 " . $signal->GetFunc . "(sint32 param_s32)";
      if($signal->GetFctAdvanced eq "TRUE")
      {
        $virtSigString = "uint8 " . $signal->GetFunc . "(uint8* Buffer, uint32* Length, uint32 Maxlength)"; 
      }

      $temp    = {
                    type      =>  "TABLE",
                    colwidths =>  [38,76],
                    nobreak   =>  [0,1],
                    border    =>  0,
                    separator =>  ":",
                    content      =>  [
                                    ["Signal name", $signal->GetName],
                                    ["Description", $signal->GetDesc],
                                    ["Assigned internal signal number",
                                      $signal->GetSigNum()
                                    ],
                                    ["Assigned function", $virtSigString],
                                    ["Length of the Virtual Signal", $signal->GetLength],
                                    ["Module Ref",signals_element::GetModuleRef($signal)],
                                    ["Configuration file", $signal->GetFile],
                                    ["Warnings", $signal->GetWarnings()],
                                    ["External signal number", $signal->GetSigNumExt()]
                                  ],
                  };
      push @{$chapter->{content}}, $temp;
    }
    push @{$chapSignals->{content}}, $chapter;
  }

  ##################################################################################################
  #Build list of Array signals
  ##################################################################################################
  $chapter  = {
                type    =>  "CHAPTER",
                title   =>  'All Array signals that are configured properly (' .
                            scalar(@{$PtConf->GetArraySigNamesBySigNumInt()}) . " Signal(s))",
                id      =>  'ArraySignals',
                content =>  []
              };

  if(scalar @{$PtConf->GetArraySigNamesBySigNumInt()} == 0)
  {
    $temp = {
              type    =>  "PARA",
              content =>  "No Array signals",
            };
    push @{$chapter->{content}}, $temp;
    push @{$chapSignals->{content}}, $chapter;
  }
  else
  {

    foreach $sigName ($PtConf->GetArraySignals())
    {
        #Get the signal according to the signal name
        $signal = $PtConf->GetArraySignal($sigName);
        my $verbalIntC = $signal->GetVerbal("C");
        my $verbalIntINCA = $signal->GetVerbal("INCA");

        $temp    = {
                    type      =>  "TABLE",
                    colwidths =>  [38,58],
                    nobreak   =>  [0,1],
                    border    =>  0,
                    separator =>  ":",
                    content      =>  [
                                    ["Signal name", $signal->GetName],
                                    ["Description", $signal->GetDesc],
                                    ["Assigned message",$signal->GetArrayDataType . "  " . $signal->GetMessName],
                                    ["Assigned internal signal number",
                                      $signal->GetSigNum
                                    ],
                                    ["Length of array",$signal->GetLength],
                                    ["Array type",$signal->GetArrayType],
                                    ["Verbal conversion in C-Code", $verbalIntC->{"NAME"}],
                                    ["Verbal conversion in INCA", $verbalIntINCA],
                                    ["External signal number", $signal->GetSigNumExt],
                                    ["OBD configuration","No OBD relevance"],
                                    ["Module Ref",$signal->signals_element::GetModuleRef()],
                                    ["Configuration file", $signal->GetFile],
                                    ["List of Warnings", $signal->GetWarnings]
                                  ],
                    };
        push @{$chapter->{content}}, $temp;
    }
    push @{$chapSignals->{content}}, $chapter;
  }
  ##################################################################################################
  #Build list of Fid signals
  ##################################################################################################
    $chapter  = {
                type    =>  "CHAPTER",
                title   =>  'All Fid signals that are available in Project',
                id      =>  'FidSignals',
                content =>  []
              };
    
    foreach $sigName ($PtConf->GetFIDSignals())
    {
        $signal = $PtConf->GetFidSignal($sigName);
        $temp    = {
                    type      =>  "TABLE",
                    colwidths =>  [38,58],
                    nobreak   =>  [0,1],
                    border    =>  0,
                    separator =>  ":",
                    content      =>  [
                                      ["Signal Name",$sigName],
                                      ["Internal signal number",$signal->GetSigNum],
                                      ["Associated FId",$signal->GetFidName],
                                      ["Desc",$signal->signals_element::GetDesc],
                                      ["File Ref",$signal->GetFile],
                                      ["Module Ref",$signal->{COMPNAME}],
									  ["Warnings", $signal->GetWarnings()],
									  ["External signal number", $signal->GetSigNumExt]
                                     ],
                    };
        push @{$chapter->{content}}, $temp;
        
    }
    push @{$chapSignals->{content}}, $chapter;    
  ##################################################################################################
  #Build list of not implemented signals
  ##################################################################################################
  if(scalar(@{$PtConf->CTRL_MessGetUnused}) == 0)
  {
    $chapter  = {
                type    =>  "CHAPTER",
                  title   =>  'All messages that are not implemented (' .
                                scalar(@{$PtConf->CTRL_MessGetUnused}) . " message(s))",
                  id      =>  'NoImplementedMessages',
                  content =>  [
                                {
                                  type    =>  "PARA",
                                  width   =>  98,
                                  content =>  "All messages are configured correctly and used " .
                                              "in this project",
                                },
                              ]
                };
  }
  else
  {
  $chapter  = {
                type    =>  "CHAPTER",
                title   =>  'All messages that are not implemented (' .
                                scalar(@{$PtConf->CTRL_MessGetUnused}) . " message(s))",
                id      =>  'NoImplementedMessages',
                content =>  [],
              };

    foreach $message (@{$PtConf->CTRL_MessGetUnused})
    {
      if(defined(signals_constants->SIGNALS_MAPTEXT->{$message->{REASON}}))
      {
        $temp = signals_constants->SIGNALS_MAPTEXT->{$message->{REASON}};
      }
      else
      {
        $temp = "Undefined reason";
      }
      $temp    = {
                    type      =>  "TABLE",
                    colwidths =>  [38,58],
                    nobreak   =>  [0,1],
                    border    =>  0,
                    separator =>  ":",
                    content      =>  [
                                    ["Name of Signal", $message->{SIGNAME}],
                                    ["  Name of assigned Message", $message->{LABEL}],
                                    ["  Configured in file", $message->{FILE}],
                                    ["  Reason for not using this message",  $temp]
                                  ],
                  };
      push @{$chapter->{content}}, $temp;
    }
  }
  push @{$chapSignals->{content}}, $chapter;
  $report->AddChapter($chapSignals);
  ##################################################################################################
  # Add linear conversion formulae
  ##################################################################################################
  $chapter  = {
                title   =>  "Conversion formulae",
                id      =>  'ConvLin',
                content =>  [],
              };

  my  $subChap  = {
                    title   =>  "Linear conversion formulae (" .
                                ($PtConf->GetMaxConvIndLin() + 1) . " CM)",
                    type    =>  "CHAPTER",
                    id      =>  'ConvLin',
                    content =>  [],
                  };
  $temp  = {
              type      =>  "TABLE",
              title     =>  "Linear conversion formulae(used as external = internal * " .
                            "(Factor >> Norm) + Offset",
              colwidths =>  [38,58],
              border    =>  0,
              nobreak   =>  [0,1],
              separator =>  ":",
              content   =>  [],
            };
  for($loop = 0; $loop <= $PtConf->GetMaxConvIndLin; $loop++)
  {
    $conv = $PtConf->GetConvByIndex($loop);
    push @{$temp->{content}},
          ["Index", $conv->GetIndex()],
          ["  Offset", $conv->GetOffset()],
          ["  Factor", $conv->GetFactor()],
          ["  Normalization of factor", $conv->GetNorm()],
          ["   Resolution of factor", sprintf("%.10f", 1 / (2 ** $conv->GetNorm()))],
          ["   Real factor", sprintf("%.10f", $conv->GetRealFactor())],
          ["   Calculated factor", sprintf("%.10f", ($conv->GetFactor() / (2 ** $conv->GetNorm())))],
          ["","\n"];
  }
  push @{$subChap->{content}}, $temp;
  push @{$chapter->{content}}, $subChap;
  ##################################################################################################
  # Linear Conversion for signals either reading float message or having external representation in 
  # Float
  #################################################################################################
  $subChap  = {
                    title   =>  "Linear conversion formulae for float Signals (" .
                                ($PtConf->GetMaxConvIndLinF() + 1) . " CM)",
                    type    =>  "CHAPTER",
                    id      =>  'ConvLin',
                    content =>  [],
                  };
  $temp  = {
              type      =>  "TABLE",
              title     =>  "Linear conversion formulae(used as external = internal * " .
                            "(Real Factor) + Real Offset",
              colwidths =>  [38,58],
              border    =>  0,
              nobreak   =>  [0,1],
              separator =>  ":",
              content   =>  [],
            };
  for($loop = $PtConf->GetMaxConvIndLin + 1; $loop <= $PtConf->GetMaxConvIndLinF; $loop++)
  {
    $conv = $PtConf->GetConvByIndex($loop);
    push @{$temp->{content}},
          ["Index", $conv->GetIndex()],
          ["  Offset", $conv->GetOffset()],
          ["  Real factor", sprintf("%.10f", $conv->GetRealFactor())],
          ["","\n"];
  }
  push @{$subChap->{content}}, $temp;
  push @{$chapter->{content}}, $subChap;
  ##################################################################################################
  # Add binary conversion formulae
  ##################################################################################################
  $subChap  = {
                  title   =>  "Binary conversion formulae (" .
                              ($PtConf->GetMaxConvIndBin() - $PtConf->GetMaxConvIndLinF()) .
                              " CM)",
                  type    =>  "CHAPTER",
                  id      =>  'ConvLin',
                  content =>  [],
                };
  $temp  = {
              type      =>  "TABLE",
                id      =>  'ConvBin',
              title     =>  "Binary conversion formulae",
              colwidths =>  [38,58],
              border    =>  0,
              nobreak   =>  [0,1],
              separator =>  ":",
              content      =>  [],
            };
  for($loop = $PtConf->GetMaxConvIndLinF + 1; $loop <= $PtConf->GetMaxConvIndBin; $loop++)
  {
    $conv = $PtConf->GetConvByIndex($loop);
    push @{$temp->{content}},
              ["Index", $conv->GetIndex()],
              ["  First Bit", $conv->GetStartPos()],
              ["  Length", $conv->GetLength()],
              ["","\n"];
  }
  push @{$subChap->{content}}, $temp;
  push @{$chapter->{content}}, $subChap;

  ##################################################################################################
  # Add applicable linear conversion formulae
  ##################################################################################################
  $subChap  = {
                  title   =>  "Applicable linear conversion formulae (".
                              ($PtConf->GetMaxConvIndLinAppl() - $PtConf->GetMaxConvIndBin()) .
                              " CM)",
                  type    =>  "CHAPTER",
                  id      =>  'ConvLin',
                  content =>  [],
                };
  $temp  = {
              type      =>  "TABLE",
              title     =>  "Applicable linear conversion formulae(used as external = internal * " .
                            "(Factor >> Norm) + Offset",
              colwidths =>  [38,58],
              border    =>  0,
              nobreak   =>  [0,1],
              separator =>  ":",
              content   =>  [],
            };
  if($PtConf->GetMaxConvIndLinAppl() == $PtConf->GetMaxConvIndBin())
  {
      $temp->{colwidths}  = [100];
      $temp->{nobreak}    = [1];
      push @{$temp->{content}}, ["No linear applicable conversions were configured"]
  }
  else
  {
    for($loop = $PtConf->GetMaxConvIndBin() + 1; $loop <= $PtConf->GetMaxConvIndLinAppl(); $loop++)
    {
      $conv = $PtConf->GetConvByIndex($loop);
      push @{$temp->{content}},
            ["Index", $conv->GetIndex()],
            ["Name in INCA", $conv->GetINCAName()],
            ["  Offset", $conv->GetOffset()],
            ["  Factor", $conv->GetFactor()],
            ["  Normalization of factor", $conv->GetNorm()],
            ["   Resolution of factor", sprintf("%.6f", 1 / (2 ** $conv->GetNorm()))],
            ["   Real factor", sprintf("%.6f", $conv->GetRealFactor())],
            ["   Calculated factor", sprintf("%.6f", ($conv->GetFactor() / (2 ** $conv->GetNorm())))],
            ["","\n"];
    }
  }
  push @{$subChap->{content}}, $temp;
  push @{$chapter->{content}}, $subChap;

  ##################################################################################################
  # Add applicable binary conversion formulae
  ##################################################################################################
  $subChap  = {
                  title   =>  "Applicable binary conversion formulae (" .
                              ($PtConf->GetMaxConvIndBinAppl() - $PtConf->GetMaxConvIndLinAppl()) .
                              " CM)",
                  type    =>  "CHAPTER",
                  id      =>  'ConvLin',
                  content =>  [],
                };
  $temp  = {
              type      =>  "TABLE",
              title     =>  "Applicable binary conversion formulae",
              colwidths =>  [38,58],
              border    =>  0,
              nobreak   =>  [0,1],
              separator =>  ":",
              content   =>  [],
            };
  if($PtConf->GetMaxConvIndLinAppl() == $PtConf->GetMaxConvIndBinAppl())
  {
      $temp->{colwidths}  = [100];
      $temp->{nobreak}    = [1];
      push @{$temp->{content}}, ["No binary applicable conversions were configured"]
  }
  else
  {
    for($loop = $PtConf->GetMaxConvIndLinAppl() + 1;
        $loop <= $PtConf->GetMaxConvIndBinAppl(); $loop++)
    {
      $conv = $PtConf->GetConvByIndex($loop);
      push @{$temp->{content}},
                ["Index", $conv->GetIndex()],
                ["Name in INCA", $conv->GetINCAName()],
                ["  First Bit", $conv->GetStartPos()],
                ["  Length", $conv->GetLength()],
                ["","\n"];
    }
  }
  push @{$subChap->{content}}, $temp;
  push @{$chapter->{content}}, $subChap;

  $report->AddChapter($chapter);

  ##################################################################################################
  # Create PID chapter
  ##################################################################################################
  my  $isoConf  = $PtConf->GetISOConf();
  $chapter  = {
                title   =>  "Carb Services PID list in INCA",
                id      =>  'PIDChapter',
                content =>  [],
              };
  #Subchapter for the PID list
  my  $pidListChapter = {
                          type    =>  "CHAPTER",
                          title   =>  "Overview of PID configuration",
                          id      =>  'PIDList',
                          content =>  [],
                        };
  my  $pidGenChapter =  {
                          type    =>  "CHAPTER",
                          title   =>  "General information",
                          id      =>  'PIDgen',
                          content =>  [],
                        };
  my  $pidWarnChapter =  {
                          type    =>  "CHAPTER",
                          title   =>  "Warnings",
                          id      =>  'PIDWarn',
                          content =>  [],
                        };
  my  $pidSuppChapter =  {
                          type    =>  "CHAPTER",
                          title   =>  "List of Signals configured on support elements",
                          id      =>  'PIDSupp',
                          content =>  [],
                        };
  ##################################################################################################
  #Create list of general information
  ##################################################################################################
  my  $req = $PtConf->GetPIDArrayRequest();
  my  $tmpPara  = "Resulting size of the Mode\$01 calibration array: " .
                  $PtConf->PIDArrayGetLength() .
                  "\n(i.e. " .
                  signals_constants->SIGNALS_MODE1PIDARRAY . " and " .
                  signals_constants->SIGNALS_MODE1SIGNUMARRAY . " are of this size)\n";

  #Add appropriate info in case the project configuration adjusted the mode$01 array size
  if($PtConf->PIDArrayIsAdjByConf() != 0)
  {
    $tmpPara  .=  "\nArray size was changed by project configuration.\n- Calculated length was: " .
                  $PtConf->PIDArrayGetLengthByCalc() . "\n";
    #Different explanation for absolute and relative configuration
    if($req->GetType() eq "ABSOLUTE")
    {
      $tmpPara  .=  "- Type of project configuration: Absolute\n" .
                    " - Configured size: " . $PtConf->PIDArrayGetLengthByConf();
    }
    else
    {
      $tmpPara  .=  "- Type of project configuration: Relative\n" .
                    " - Number of added elements: " .
                    $req->GetValue() . "\n" .
                    " - Resulting length: " . $PtConf->PIDArrayGetLengthByConf();
    }
    $tmpPara .= "\nLocation of project configuration: ". $req->GetFileRef();
  }

  $list = {
            type    =>  "LIST",
            listtype=>  "UNNUMBERED",
            width   =>  98,
            nobreak =>  0,
            content =>  [
                          $tmpPara,
                        ],
          };
  # Create information whether the ISO configuration is present
  if($PtConf->GetISOConfPresence() == 0)
  {
    #required only for new concept
#    push @{$list->{content}}, "OBD ISO/SAE configuration is not present in this project, some checks".
#                              " for correctness of the OBD configuration have not been ".
#                              "executed.";
#    push @{$pidGenChapter->{content}}, $list;
  }
  else
  {
    my  $isoConf = $PtConf->GetISOConf();
    push @{$list->{content}}, "OBD " . $isoConf->GetSpecType() .
                              " configuration is present in this project, all configured ".
                              "PIDs are checked to the OBD definition and corrected if " .
                              "necessary.";
    push @{$pidGenChapter->{content}}, $list;
    my $saeChapter =
    {
      type    =>  "CHAPTER",
      title   =>  "Version info of OBD specification",
      id      =>  "sae_overview",
      content =>
      [
        {
          type        =>  "TABLE",
          colwidths   =>  [35,30],
          border      =>  1,
          content     =>
          [
            ["Used specification", $isoConf->GetSpecType()],
            ["Revision", $isoConf->GetVersionDate()],
            ["Model year", $isoConf->GetModelYear()],
            ["Supported combustion types", $isoConf->GetSuppCombTypes()],
            ["Combustion type of project: ", $isoConf->GetCombTypesProject()],
          ],
        },
      ],
    };
    push @{$pidGenChapter->{content}}, $saeChapter;
  }
  push @{$chapter->{content}}, $pidGenChapter;

  ##################################################################################################
  #Check for warnings in PID configuration
  ##################################################################################################
  #Note: At the moment warnings regarding PID configuration are stored in two different manners.
  #This will be fixed in future but for the moment it is necessary to fetch all warnings at two
  #locations.
  my  $numWarn =  $PtConf->PIDArrayGetNumberOfWarnings() +
                  scalar(@{$req->GetWarnings()});

  if($numWarn > 0)
  {
    #Build the list of all warnings
    my  $lstWarn = $PtConf->PIDArrayGetWarnings();
    foreach my $warn (@{$req->GetWarnings()})
    {
      my  $tmp;
      if($warn->GetType() eq "hint")
      {
        $tmp = "(Hint only) ";
      }
      $tmp .= $warn->GetMessage() . "\nIn file: " . $warn->GetFileRef();
      push @{$lstWarn}, $tmp;
    }

    if($numWarn == 1)
    {
      $title .= "There is one warning:";
    }
    else
    {
      $title .= "There are " . $numWarn . "warnings:";
    }
    #Create a list with all warnings
    push @{$pidWarnChapter->{content}},
    {
      type          =>  "LIST",
      listtype      =>  "UNNUMBERED",
      bullet        =>  "-",
      content       =>  $lstWarn,    #$PtConf->PIDArrayGetWarnings(),
      title         =>  $title,
      nobreak       =>  0,
      width         =>  98,
    };
    push @{$chapter->{content}}, $pidWarnChapter;
  }

  ##################################################################################################
  # Build the list of all Signals that were configured on an support element
  ##################################################################################################
  my  @lstSuppSig = sort(@{$PtConf->PID_GetListSupportSignals()});
  if(scalar(@lstSuppSig) > 0)
  {
    push @{$pidSuppChapter->{content}},
    {
      type      =>  "PARA",
      width     =>  100,
      linebreak =>  1,
      content =>  "This chapter lists all Signals that were " .
                  "configured to be on a support byte of a " .
                  "bitmapped PID. Providing the support info " .
                  "of a PID is no longer needed as this info " .
                  "is dynamically calculated by I15031. " .
                  "Therefore the PID info on below Signals ".
                  "has been removed. (But the Signal(s) remain).".
                  "\nNote: This feature is only present if an ".
                  "OBD specification is part of the configuration.",
    };
    push @{$pidSuppChapter->{content}}, {
                                          type    =>  "LIST",
                                          listtype=>  "UNNUMBERED",
                                          title   =>  "All Signals that are concerned:",
                                          bullet  =>  "-",
                                          width   =>  98,
                                          content =>  \@lstSuppSig,
                                        };
    push @{$chapter->{content}}, $pidSuppChapter;
  }

  ##################################################################################################
  #Build the table that shows the overall PID configuration
  ##################################################################################################
  if($PtConf->PIDArrayIsAdjByConf() != 0)
  {
    #Add zero PIDs in case, the PID array is configured longer than the number of PID signals
    if($PtConf->PIDArrayGetLengthByConf() > $PtConf->PIDArrayGetLengthByCalc())
    {
      for(
          my $loop = 0;
          $loop < ($PtConf->PIDArrayGetLengthByConf() - $PtConf->PIDArrayGetLengthByCalc());
          $loop++
         )
      {
        push @{$temp->{content}}, ["reserved", "reserved", "reserved"];
      }
    }
  }

  if($PtConf->PIDArrayIsAdjByConf() != 0)
  {
    push @{$pidListChapter->{content}},
    {
      type      =>  "PARA",
      width     =>  100,
      linebreak =>  1,
      content   =>  "(Please note that empty elements that were added due to project configuration ".
                    "(Array size adjustment) are not listed here for better overview.)",
    };
  }

  foreach $pid (sort {$a <=> $b} keys %{$PtConf->GetPIDs()})
  {
    my  $pidHash =  $PtConf->GetPID($pid);
    #Create a new table for each PID
    # Change in the header for overlong pid .
    if($pidHash->{IS_OVERLONG} eq 'YES')
    {
        $temp     = {
                  type        =>  "TABLE",
                  title       =>  "PID " . $pidHash->{PID_HEX_REPORT} . " (decimal: " . $pid . ")\n".
                                  "Warnings: " . $PtConf->signals_std_ctrl_sub_pid::GetPIDWarning($pid),
                  colwidths   =>  [36, 46, 84],
                  border      =>  1,
                  header      =>  ["Databyte(s)", "BitPos in PID", "Signal name"],
                  content     =>  [],
                  align       =>  ["center", "center", "center", "center"],
                };
    }
    else
    {
        $temp     = {
                  type        =>  "TABLE",
                  title       =>  "PID " . $pidHash->{PID_HEX_REPORT} . " (decimal: " . $pid . ")\n".
                                  "Warnings: " . $PtConf->signals_std_ctrl_sub_pid::GetPIDWarning($pid),
                  colwidths   =>  [36, 46, 84],
                  border      =>  1,
                  header      =>  ["Databyte(s)", "Bits", "Signal name"],
                  content     =>  [],
                  align       =>  ["center", "center", "center", "center"],
                };
    }
    # For all the overlong PIDs , Calculate the Databytes of the Fill signals .
    if($pidHash->{IS_OVERLONG} eq 'YES')
    {
        $tempH = $pidHash;
        my $i;
        my $prevdt;
        my $prevst = -1;my $prevsig;
        foreach my  $startBit (sort {$b <=> $a} keys %{$tempH->{INDICES}})
        {
            
            my  $element = $pidHash->{INDICES}->{$startBit};
            #Get signal that belongs to this PID
            $signal = $PtConf->CS_GetSignalBySigName($element->{SIGNAME});
            
            my $dt = $signal->{'NUMBERS'}->{'PID_DATABYTE'};
            
            if($PtConf->CS_IsFillSig_NZ($element->{SIGNAME}))
            {
                my $prev = substr($prevdt,0,2);
 
                my $length = $tempH->{INDICES}->{$startBit}->{LENGTH} ;
 
                my $len_byte= $length/8;
 
                my $alpha = substr($prev,0,1);
 
                my $n = substr($prev,1,1);
 
                my $temp_n;
                if($n eq '')
                {
                    $temp_n=1;$n=1;
                }
                else
                {
                    $temp_n= $n;
                }

                my $flag =0;
                # Calculate the starting byte of the Fill signal
                for($i=1;$i <= $len_byte;$i++)
                {
                    $temp_n=$temp_n - 1;
                    if($temp_n==0)
                    {
                        $flag--;
                        $temp_n=4 ;
                    }
        
                }
                my $dest = "";
                # From the start byte , calculate the rest of the bytes using signal length
                for($i=$len_byte;$i>0;$i--)
                {
                      if(chr(ord($alpha)+$flag) eq 'A')
                      {
                            $dest .= chr(ord($alpha)+$flag).",";
                      }
                      else
                      {
                            $dest .= chr(ord($alpha)+$flag).$temp_n.",";
                      }
                    if($temp_n == 4)
                    {
                        $flag++;$temp_n =0;
                    }
                    $temp_n++;
                }
                chop($dest);
                $tempH->{INDICES}->{$startBit}->{DATABYTE} =$dest;
                $dt=$dest;
            }
            else
            {
                my $l = $tempH->{INDICES}->{$startBit}->{LENGTH} / 8 ;
                my @tempdt = split(",",$dt);
                #Check if the length configured is equal to the length it should actually have
                if($l eq @tempdt)
                {
                    $tempH->{INDICES}->{$startBit}->{DATABYTE} = $dt;
                }
                else
                {
                    # Remove the databytes , which comes under fill signals as length is shorter than 
                    #actually what it should have
                    my $subdt = "";
                    for(my $i=0;$i<$l;$i++)
                    {
                        $subdt .= $tempdt[$i].",";
                    }
                    chop($subdt);
                    $tempH->{INDICES}->{$startBit}->{DATABYTE} = $subdt;
                    if($prevst ne -1)
                    {
                           # Add the removed databyte in the block to the fill signal .
                            my $temp_dt = $tempH->{INDICES}->{$prevst}->{DATABYTE};
                            my $temp_l = $l;
                            my @sub_tempdt = split(",",$temp_dt);
                            for(my $i=0;$i<(@tempdt-$l);$i++)
                            {
                                $sub_tempdt[$i] = $tempdt[$temp_l++];
                            }
                            my $prev_l = $tempH->{INDICES}->{$prevst}->{LENGTH} / 8 ;
                            my $updated_databyte;
                            for(my $i=0;$i<$prev_l;$i++)
                            {
                                $updated_databyte .= $sub_tempdt[$i].",";
                            }
                            chop($updated_databyte);
                            $tempH->{INDICES}->{$prevst}->{DATABYTE} = $updated_databyte;
                    }  
            }
            }
            $prevdt = $dt;
            $prevst = $startBit;
            $prevsig = $element->{SIGNAME};
        }
    }

    if(($PtConf->GetISOConfPresence() == 1) and ($isoConf->GetPID($pid)->HasSupportInfo()))
    {
      #Add the support info generic
      my  @suppRange  = $isoConf->GetPID($pid)->GetSupportRange();
      push @{$temp->{content}},
      [
        "A",
        "[" . signals_std_pidctrl_common::GetDataByteByBitPosAbs($suppRange[0]) . $suppRange[0] .
        "..." . signals_std_pidctrl_common::GetDataByteByBitPosAbs($suppRange[1]) . $suppRange[1] . "]",
        "== No Signal assigned, is support info, calculated by I15031 ==",
      ];
    }

    if($pidHash->{IS_OVERLONG} eq 'YES')
    {
      foreach my  $startBit (sort {$a <=> $b} keys %{$tempH->{INDICES}})
      {
        my  $element = $tempH->{INDICES}->{$startBit};
        #Get signal that belongs to this PID
        $signal = $PtConf->CS_GetSignalBySigName($element->{SIGNAME});
        my $dt = $tempH->{INDICES}->{$startBit}->{DATABYTE};
        push @{$temp->{content}},
        [
        $dt,
        "[ ".$startBit.
        " ... " . $element->{ENDBIT}
        . "]",
        $signal->GetName(),   #GetVerbalInt("INCA")
        ];
      }
    }
    else
    {
    foreach my  $startBit (sort {$a <=> $b} keys %{$pidHash->{INDICES}})
    {
      my  $databytes  = "";
      my  $element = $pidHash->{INDICES}->{$startBit};
      #Get signal that belongs to this PID
      $signal = $PtConf->CS_GetSignalBySigName($element->{SIGNAME});

      $databytes = signals_std_pidctrl_common::GetDataByteByBitRange($startBit, $element->{ENDBIT});

      push @{$temp->{content}},
      [
        $databytes,
        "[" . signals_std_pidctrl_common::GetDataByteByBitPosAbs($startBit) . signals_std_pidctrl_common::ConvertBitPosABS2BitPosInDatabyte($startBit) .
        "..." . signals_std_pidctrl_common::GetDataByteByBitPosAbs($element->{ENDBIT}) . signals_std_pidctrl_common::ConvertBitPosABS2BitPosInDatabyte($element->{ENDBIT})
        . "]",
        $signal->GetName(),   #GetVerbalInt("INCA")
      ];
    }
    }

    push @{$pidListChapter->{content}}, $temp;
  }
  #Add all content, subchapters and main chapters...
  push @{$chapter->{content}}, $pidListChapter;
  $report->AddChapter($chapter);

  ##################################################################################################
  # Add error list, i.e. signals that have an implementation but no software variable, e.g. message
  ##################################################################################################
  #PID errors
  $chapter  = {
                title   =>  "Error list",
                id      =>  'ErrorList',
                content =>  [],
              };
  ##################################################################################################
  #Faulty configured and therefore unused signals
  ##################################################################################################
  if($#{$PtConf->GetSignalsUnused} == -1 and $#{$PtConf->CTRL_ImplGetUnused} == -1)
  {
    #Nothing faulty was configured...
  }
  else
  {
    my  $subChap  = {
                      type    =>  "CHAPTER",
                      title   =>  "Faulty configured standard signals (" .
                                  (scalar(@{$PtConf->GetSignalsUnused}) +
                                  scalar(@{$PtConf->CTRL_ImplGetUnused})) . " Signal(s))",
                      id      =>  "errfaultystdsignals",
                      content =>  [],
                    };

    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38, 58],
                  border    =>  0,
                  nobreak   =>  [0,1],
                  separator =>  ":",
                  content      =>  [],
                };
    foreach $signal (@{$PtConf->GetSignalsUnused})
    {
      #Add signal to list of not implemented  signals
      push @{$temp->{content}}, ["Signal name", $signal->{SIGNAME}],
                              ["Reason", $signal->{REASON}],
                              ["Module Ref", signals_element::GetModuleRef($signal)],
                              ["File", $signal->{FILE}],
                              [" "," "];
    }
    foreach $signal (@{$PtConf->CTRL_ImplGetUnused})
    {
      #Add signal to list of not implemented  signals
      push @{$temp->{content}}, ["Signal name", $signal->{SIGNAME}],
                              ["Reason", signals_constants->SIGNALS_MAPTEXT->{$signal->{REASON}}],
                              ["Module Ref", signals_element::GetModuleRef($signal)],
                              ["File", $signal->{FILE}],
                              ["",""];
    }
    push @{$subChap->{content}}, $temp;
    push @{$chapter->{content}}, $subChap;
  }

  ##################################################################################################
  # Faulty configured Bit Combiner signals
  ##################################################################################################
  if(scalar @{$PtConf->GetBCSignalsUnused()} != 0)
  {
    my  $subChap  = {
                      type    =>  "CHAPTER",
                      title   =>  "Faulty configured Bit combiner Signals",
                      id      =>  "errfaultybcsignals",
                      content =>  [],
                    };
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content   =>  [
                                ],
                };
    foreach $signal (@{$PtConf->GetBCSignalsUnused()})
    {
      if($signal->{SIGNAME} =~ /HASH/)
      {
          push  @{$temp->{content}},  ["Signal name",                       $signal->{SIGNAME}->{SIGNAME}],
                                      ["Module Ref",                        signals_element::GetModuleRef($signal)],
                                      ["Configuration file",                $signal->{FILEREF}],
                                      ["Reason for discarding the signal",  $signal->{REASON}],
       }
       else
       {
          push  @{$temp->{content}},  ["Signal name",                       $signal->{SIGNAME}],
                                      ["Module Ref",                        signals_element::GetModuleRef($signal)],
                                      ["Configuration file",                $signal->{FILEREF}],
                                      ["Reason for discarding the signal",  $signal->{REASON}],
       }

    }
    
      push @{$subChap->{content}}, $temp;
      push @{$chapter->{content}}, $subChap;
  }
  ##################################################################################################
  # Faulty configured virtual signals
  ##################################################################################################
  if(scalar @{$PtConf->GetVirtualSignalsUnused()} != 0)
  {
    my  $subChap  = {
                      type    =>  "CHAPTER",
                      title   =>  "Faulty configured virtual Signals",
                      id      =>  "errfaultyvirtsignals",
                      content =>  [],
                    };
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content   =>  [
                                ],
                };
    foreach $signal (@{$PtConf->GetVirtualSignalsUnused()})
    {
      push  @{$temp->{content}},  ["Signal name", $signal->{SIGNAME}],
                                  ["Module Ref", signals_element::GetModuleRef($signal)],
                                  ["Configuration file", $signal->{FILEREF}],
                                  ["Reason for discarding the signal",
                                   signals_constants->SIGNALS_MAPTEXT_VIRTSIG->{$signal->{REASON}}],

    }
      push @{$subChap->{content}}, $temp;
      push @{$chapter->{content}}, $subChap;
  }

  ##################################################################################################
  # Faulty configured array signals
  ##################################################################################################
  if(scalar @{$PtConf->GetArraySignalsUnused()} != 0)
  {
    my  $subChap  = {
                      type    =>  "CHAPTER",
                      title   =>  "Faulty configured array Signals",
                      id      =>  "errfaultyarraysignals",
                      content =>  [],
                    };
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content   =>  [
                                ],
                };
    foreach $signal (@{$PtConf->GetArraySignalsUnused()})
    {
      push  @{$temp->{content}},  ["Signal name", $signal->{SIGNAME}],
                                  ["Module Ref", signals_element::GetModuleRef($signal)],
                                  ["Configuration file", $signal->{FILEREF}],
                                  ["Reason for discarding the signal",
                                   signals_constants->SIGNALS_MAPTEXT_ARRSIG->{$signal->{REASON}}],

    }
      push @{$subChap->{content}}, $temp;
      push @{$chapter->{content}}, $subChap;
  }
  ##################################################################################################
  # Faulty configured Fid signals
  ##################################################################################################
  if(scalar @{$PtConf->GetFidSignalsUnused()} != 0)
  {
    my  $subChap  = {
                      type    =>  "CHAPTER",
                      title   =>  "Faulty configured FId Status Signals",
                      id      =>  "errfaultyfidsignals",
                      content =>  [],
                    };
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content   =>  [
                                ],
                };
    foreach $signal (@{$PtConf->GetFidSignalsUnused()})
    {
      push  @{$temp->{content}},  ["Signal name", $signal->{SIGNAME}],
                                  ["Module Ref", signals_element::GetModuleRef($signal)],
                                  ["Configuration file", $signal->{FILEREF}],
                                  ["Reason for discarding the signal",$signal->{REASON}],

    }
      push @{$subChap->{content}}, $temp;
      push @{$chapter->{content}}, $subChap;
  }

  ##################################################################################################
  # Unused compu methods
  ##################################################################################################
  $CMUnused = $PtConf->GetConvUnused();

  if($#{$CMUnused} > -1)
  {
    my  $subChap  = {
                      type    =>  "CHAPTER",
                     title    =>  "List of faulty compu methods",
                      id      =>  "errfaultycm",
                      content =>  [],
                    };
    $temp  = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  border    =>  0,
                  nobreak   =>  [0,1],
                  separator =>  ":",
                  content      =>  [],
                };
    foreach $loop (@{$CMUnused})
    {
      if($loop->{REASON} eq signals_constants->SIGNALS_CMFAIL_MULTI)
      {
        push @{$temp->{content}}, ["Name", $loop->{NAME}],
                                  ["Reason", signals_constants->SIGNALS_MAPTEXT->{$loop->{REASON}}],
                                  ["Already in file", $loop->{FILE_EXIST}],
                                  ["",""];
      }
      else
      {
        push @{$temp->{content}}, ["Name", $loop->{NAME}],
                                  ["Reason", signals_constants->SIGNALS_MAPTEXT->{$loop->{REASON}}],
                                  ["",""];
      }
    }
    push @{$subChap->{content}}, $temp;
    push @{$chapter->{content}}, $subChap;
  }

  ##################################################################################################
  # PID error list
  ##################################################################################################
  #Old PID handling
  if($#{$PtConf->GetPIDsNotUsed} >= 0)
  {
    my  $subChap  = {
                      type    =>  "CHAPTER",
                      title   =>  "Signals that have PIDs which are already assigned (" .
                                  (scalar(@{$PtConf->GetPIDsNotUsed()})) . " Signal(s))",
                      id      =>  "errfaultypid",
                      content =>  [],
                    };
    $temp  = {
              type      =>  "TABLE",
              colwidths =>  [38,58],
              border    =>  0,
              nobreak   =>  [0,1],
              separator =>  ":",
              content      =>  [],
            };

    foreach $loop (@{$PtConf->GetPIDsNotUsed})
    {
      push @{$temp->{content}}, ["Signal name", $loop->{SIGNAME}],
                                ["  Intended PID", $loop->{PID}],
                                ["  PID assigned to ", $loop->{SIGNAL2}],
                                ["<hr>"];


    }
    push @{$subChap->{content}}, $temp;
    push @{$chapter->{content}}, $subChap;
  }
  ##################################################################################################
  #Unused uIDs
  ##################################################################################################
  $uIDFaulty = $PtConf->UID_GetFaulty();
  if(scalar(keys %{$uIDFaulty}) > 0)
  {
    my  $subChap  = {
                      type    =>  "CHAPTER",
                      title   =>  "List of faulty configured unique Identifiers",
                      id      =>  "errfaultyuid",
                      content =>  [],
                    };
    $temp  = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  border    =>  0,
                  nobreak   =>  [0,1],
                  separator =>  ":",
                  content   =>  [],
                };
#    push @{$temp->{content}}, ["File of uID configuration", $PtConf->UID_GetFile()];
    foreach $loop (keys %{$uIDFaulty})
    {
      $signal = $uIDFaulty->{$loop};
      push @{$temp->{content}}, ["Name of Signal", $signal->{NAME}],
                                ["Assigned uID", $signal->{UID}],
                                ["Reason for discarding", signals_constants->SIGNALS_MAPTEXT->{$signal->{REASON}}];
    }
    push @{$subChap->{content}}, $temp;
    push @{$chapter->{content}}, $subChap;
  }

  $report->AddChapter($chapter);

  ##################################################################################################
  # Common information, like  Signals that were configured but overwritten by a higher prior
  # configuration, info where the general configuration was made
  ##################################################################################################
  $chapter  = {
                title   =>  "Common information",
                id      =>  'CommonInfo',
                content =>  [],
              };
  $temp    = {
                type      =>  "TABLE",
                colwidths =>  [38,58],
                border    =>  0,
                nobreak   =>  [0,1],
                separator =>  ":",
                content      =>  [],
              };
  $found = 0;
  if($PtConf->GetSupportPrio() != 0)
  {
    foreach $sigName (keys %{$PtConf->CTRL_ImplGetSigNames()})
    {
      $signals  = $PtConf->CTRL_ImplGetLowPrio($sigName);
      if(scalar @{$signals} != 0)
      {
        $found = 1;
        foreach $loop (@{$signals})
        {
          push @{$temp->{content}}, ["Name", $sigName],
                                  ["Configured in file", $loop->{FileRef}];
        }
      }
    }
    #Store number of overwritten implementations
    $numOverwrittenImpl = $found;
    my  $subChap  = {
                      title     =>  "Configured, but overwritten Implementations (" .
                                    ($numOverwrittenImpl) . " impl)",
                      type      =>  "CHAPTER",
                      id        =>  "ci_overwrittenimpl",
                      content   =>  [],
                    };

    if($found == 0)
    {
      push  @{$temp->{content}}, ["", "No overwritten Implementations"];
    }
    push @{$subChap->{content}}, $temp;
    push @{$chapter->{content}}, $subChap;
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  border    =>  0,
                  nobreak   =>  [0,1],
                  separator =>  ":",
                  content      =>  [],
                };
    $found = 0;
    foreach $messName (keys %{$PtConf->CTRL_MessGetSigNames()})
    {
      $list  = $PtConf->CTRL_MessGetLowPrio($messName);
      if(scalar @{$list} != 0)
      {
        $found = 1;
        push @{$temp->{content}}, ["Name", $messName];
        foreach $loop (@{$list})
        {
          push @{$temp->{content}}, ["  Configured in file", $loop];
        }
      }
    }
    #Store number of overwritten messages
    $numOverwrittenMess = $found;
    $subChap  = {
                    title     =>  "Configured, but overwritten ECU-variables (" .
                                  ($numOverwrittenMess) . " mess)",
                    type      =>  "CHAPTER",
                    id        =>  "ci_overwrittenecuvar",
                    content   =>  [],
                  };

    if($found == 0)
    {
      push  @{$temp->{content}}, ["", "No overwritten ECU- variables"];
    }

    push @{$subChap->{content}}, $temp;
    push @{$chapter->{content}}, $subChap;
  }
  #Number and list of all overwritten external compu methods
  my  $numExtCMOverwritten  = 0;
  my  @ExtCMOverall = ();
  my  @lstCMMulti = $PtConf->GetListMultiCM();
  my  $subChapMulti = {
                        title     =>  "List of multiple configured compu methods (" .
                                      scalar(@lstCMMulti) . ")",
                        type      =>  "CHAPTER",
                        id        =>  "ci_extcmmulti",
                        content   =>  [
                                        {
                                          type      =>  "PARA",
                                          width     =>  100,
                                          linebreak => 1,
                                          content =>
                                          "This chapter lists all external compu" .
                                          "methods that were configured multiple " .
                                          "times but have identical content.\n" .
                                          "Even if multiple configuration of compu ".
                                          "methods is not allowed, the exception is ".
                                          "made if they are identical as it doesn't interfere in ".
                                          "this case.\nYou'll find a list of all ".
                                          "concerned compu methods stating the " .
                                          "configuration file where the compu method ".
                                          "is taken from and the files where the " .
                                          "compu method was present also, but was " .
                                          "not considered.",
                                        },
                                      ],
                      };

  $subChap  = {
                  title     =>  "\"External\" declared compu methods (" .
                                (scalar keys %{$PtConf->GetListOfExtCM()}) . " CM)",
                  type      =>  "CHAPTER",
                  id        =>  "ci_extcm",
                  content   =>  [],
                };

  $temp  = {
                type      =>  "TABLE",
                colwidths =>  [38,58],
                border    =>  0,
                nobreak   =>  [0,1],
                separator =>  ":",
                content      =>  [],
              };

  if(scalar keys %{$PtConf->GetListOfExtCM()} == 0)
  {
    push @{$temp->{content}}, ["","No external compumethods found"];
  }
  else
  {
    foreach $loop (keys %{$PtConf->GetListOfExtCM()})
    {

      $compu = $PtConf->GetConv($loop);
      push @{$temp->{content}},   ["Name",            $loop],
                                ["  Description",   $compu->GetDesc()],
                                ["  Type",          signals_constants->SIGNALS_MAPTEXT_COMPU->{$compu->GetType()}],
                                ["  Prio", $compu->GetPrio()],
                                ["  Data",          ""];

      if($compu->GetType() eq signals_constants->SIGNALS_CONVTYPE_LINPHYS)
      {
        push @{$temp->{content}},
                  [
                    "      Value B",
                    $compu->{VAL_B},
                  ],
                  [
                    "      Value C",
                    $compu->{VAL_C},
                  ],
                  [
                    "      Value E",
                    $compu->{VAL_E},
                  ],
                  [
                    "      Value F",
                    $compu->{VAL_F},
                  ];
      }
      elsif($compu->GetType() eq signals_constants->SIGNALS_CONVTYPE_BIN)
      {
        push @{$temp->{content}},
                  [
                    "      Startposition of bitfield",
                    $compu->GetStartPos(),
                  ],
                  [
                    "      Length of bitfield",
                    $compu->GetLength(),
                  ];
      }
      elsif($compu->GetType() eq signals_constants->SIGNALS_CONVTYPE_LIN)
      {
        push @{$temp->{content}},
                  [
                    "      Factor value",
                    $compu->GetRealFactor(),
                  ],
                  [
                    "      Offset",
                    $compu->GetOffset(),
                  ];
      }
	  elsif($compu->GetType() eq signals_constants->SIGNALS_CONVTYPE_REAL_LIN)
      {
        push @{$temp->{content}},
                  [
                    "      Factor value",
                    $compu->GetRealFactor(),
                  ],
                  [
                    "      Offset",
                    $compu->GetOffset(),
                  ];
      }
      push @{$temp->{content}}, ["  Configured in Module", $compu->signals_element::GetModuleRef()];
      push @{$temp->{content}}, ["  Configured in file", $compu->GetFile()];
      push @{$temp->{content}}, ["  Warnings", $compu->signals_conversion::GetWarningFromConv()];
      if($PtConf->IsMultiCM($loop) == 1)
      {
        push @{$temp->{content}}, [
                                    "  Note",
                                    "Compu method was configured multiple times, please " .
                                    "see chapter ####ref:ci_extcmmulti#### for details.",
                                  ];
      }

      #Check whether this compumethod was configured more than once...
      $cmList = $PtConf->GetConvLowPrio($loop);
      if(scalar @{$cmList} > 0)
      {
        $numExtCMOverwritten++;
        push @ExtCMOverall, $loop;
        foreach $loop (@{$cmList})
        {
          push @{$temp->{content}}, ["    Overwritten configuration", $loop];
        }
      }
      push @{$temp->{content}}, ["","\n"];
    }

    if(scalar(@lstCMMulti) > 0)
    {
      #Add all compumethods that were configured multiple times but still accepted as the content
      #was the same
      foreach my $cmName (@lstCMMulti)
      {
        #Get the list of all files
        my  @lstFiles = $PtConf->GetFileInfoMultiCM($cmName);
        #Fetch the first file which is the one that was used
        my  $fileUsed = shift(@lstFiles);
        #Build the report
        my  $tmpTable =
        {
          type      =>  "TABLE",
          colwidths =>  [38,58],
          border    =>  0,
          nobreak   =>  [0,1],
          separator =>  ":",
          title     =>  "Name of compu method: " . $cmName,
          content   =>  [
                          ["Compumethod taken from file", $fileUsed],
                          ["<hr>"],
                          ["Other configuration files which weren't considered",
                           join("\n", @lstFiles)],
                        ],
        };
        push @{$subChapMulti->{content}}, $tmpTable;
      }
    }

  }
  if($numExtCMOverwritten > 0)
  {
    if($numExtCMOverwritten > 1)
    {
      push @{$subChap->{content}},
      {
        type    =>  "PARA",
        content =>  "There are " . $numExtCMOverwritten . " compumethods that were overwritten by " .
                    "configurations having higher priority. Those are:\n"
      };
      push @{$subChap->{content}},
      {
        type    =>  "LIST",
        listtype  =>  "UNNUMBERED",
        bullet    =>  "*",
        content   =>  \@ExtCMOverall,
      }
    }
    else
    {
      push @{$subChap->{content}},
      {
        type    =>  "PARA",
        content =>  "There is 1 compumethod that has been overwritten by " .
                    "a configuration having higher priority. It is:\n"
      };
      push @{$subChap->{content}},
      {
        type    =>  "LIST",
        listtype  =>  "UNNUMBERED",
        bullet    =>  "*",
        content   =>  \@ExtCMOverall,
      }
    }
  }
  push @{$subChap->{content}}, $temp;
  push @{$chapter->{content}}, $subChap;
  push @{$chapter->{content}}, $subChapMulti if(scalar(@lstCMMulti) > 0);

  if($PtConf->GetSwitch_SigNumConv_Int2Ext or $PtConf->GetSwitch_SigNumConv_Ext2Int)
  {
    $subChap  = {
                  title     =>  "Conversion routines for signal numbers",
                  type      =>  "CHAPTER",
                  id        =>  "ci_convroutine",
                  content   =>  [],
                  };
    $temp  = {
                type      =>  "TABLE",
                colwidths =>  [98],
                border    =>  0,
                nobreak   =>  [0],
                separator =>  "",
                content      =>  [],
              };
    if($PtConf->GetSwitch_SigNumConv_Int2Ext)
    {
      push @{$temp->{content}}, ["Conversion from internal to external signal numbers is used"];
    }
    if($PtConf->GetSwitch_SigNumConv_Ext2Int)
    {
      push @{$temp->{content}}, ["Conversion from external to internal signal numbers is used\n"];
    }
    push @{$subChap->{content}}, $temp;
    push @{$chapter->{content}}, $subChap;
  }
  $report->AddChapter($chapter);



  ##################################################################################################
  # Add a chapter for the switch off report
  ##################################################################################################
  $chapter  = {
                title   =>  "Switch off information",
                id      =>  'SoList',
                content =>  [],
              };
  if($PtConf->SwitchOff_GetUsage()  == 0)
  {
    $chapter  = {
                  title   =>  "Switch off information (unused)",
                  id      =>  'SoList',
                  content =>  [],
                };
    push @{$chapter->{content}},  {
                                    type    =>  "PARA",
                                    width   =>  100,
                                    content =>  "Switch Off mechanism wasn't used",
                                  };
  }
  else
  {
    $chapter  = {
                  title   =>  "Switch off information (" .
                              (scalar(keys %{$PtConf->SwitchOff_GetList(signals_constants->SWITCHOFF_ISSWITCHEDOFF)})) . " Signal(s))",
                  id      =>  'SoList',
                  content =>  [],
                };
    push @{$chapter->{content}},  {
                                    type    =>  "PARA",
                                    width   =>  100,
                                    content =>  "Configuration file of switched off Signals: \n" .
                                                $PtConf->SwitchOff_GetConfFile(),
                                  };
    $temp = {
              title     =>  "All Signals that were switched off",
              type      =>  "LIST",
              listtype  =>  "UNNUMBERED",
              bullet    =>  "*",
              content   =>  [],
            };
    foreach $loop (sort keys %{$PtConf->SwitchOff_GetList(signals_constants->SWITCHOFF_ISSWITCHEDOFF)})
    {
      push @{$temp->{content}}, $loop;
    }
    push @{$chapter->{content}}, $temp;

    $temp = {
              title     =>  "All Signals that were meant to be switched off but weren\'t available",
              type      =>  "LIST",
              listtype  =>  "UNNUMBERED",
              bullet    =>  "*",
              content   =>  [],
            };
    foreach $loop (sort keys %{$PtConf->SwitchOff_GetList(signals_constants->SWITCHOFF_TOBESWITCHEDOFF)})
    {
      push @{$temp->{content}}, $loop;
    }
    push @{$chapter->{content}}, $temp;
  }
  #Check if warnings exist
  $warnings = $PtConf->SwitchOff_GetWarnings();
  if(scalar @{$warnings} > 0)
  {
    $temp = {
              title     =>  "Warnings",
              type      =>  "LIST",
              listtype  =>  "UNUMBERED",
              bullet    =>  "-",
              content   =>  [],
            };
    foreach $loop (@{$warnings})
    {
      push @{$temp->{content}}, signals_constants->SIGNALS_MAPTEXT->{$loop};
    }
    push @{$chapter->{content}}, $temp;
  }

  $report->AddChapter($chapter);

  ##################################################################################################
  # Add report for freeze configuration
  ##################################################################################################
  $chapter  = {
                title   =>  "Freeze configuration",
                id      =>  "freezeconfig",
                content =>  [],
              };
  #Fetch freeze configuration and check if there is any content
  if($freezeConfig->ExistsFreezeConfig())
  {
    #Report project usecase
    push @{$chapter->{content}},
    {
      type    =>  "PARA",
      content =>  "Configured project usecase is: " . $freezeConfig->GetProjectUsecase(),
    };
    if($freezeConfig->GetProjectUsecase() eq "OEM")
    {
      push @{$chapter->{content}},
      {
        type    =>  "PARA",
        linebreak=> 1,
        width   =>  100,
        content =>  "Watch out - as the project usecase is \"OEM\", this means that some Signals ".
                    "might be switched off due to the fact that they aren't supported via freeze ".
                    " configuration. Please check chapter ####ref:freezesigsdiscard####) " .
                    "below that lists all of them.",
      };

    }
    my  $table  = {
                    type        =>  "TABLE",
                    border      =>  0,
                    separator   =>  ":",
                    colwidths   =>  [25,72],
                    nobreak     =>  [0,1],
                    content     =>  []
                  };
    my  $sigCount = 0;
    #List all properls transfered Signals
    foreach $sigName (@{$PtConf->GetSigNamesBySigNumInt()})
    {
      #Get the signal according to the signal name
      $signal     = $PtConf->GetSignal($sigName);
      if(scalar($signal->GetFreezeConfigParams()) > 0)
      {
        $sigCount++;
        if($signal->IsFreezeConfig())
        {
          push @{$table->{content}},  ["Signal name", $sigName],
                                      ["List of changes", join("\n", $signal->GetFreezeConfigParams("REPORT"))],
                                      ["Configuration file", $freezeConfig->GetFreezeSignal($sigName)->GetFileRef()],
                                      #[" ", ""];
                                      ["<hr>"];
        }
      }
    }
    my  $subChap1 = {
                      type  =>  "CHAPTER",
                      title =>  "Signals that were changed by freeze configuration (" .
                                ($sigCount) . " Signal(s))",
                      id    =>  "freezesigs",
                      content =>  [],
                    };
    push @{$subChap1->{content}}, $table;
    push @{$chapter->{content}}, $subChap1;

    #List all faulty transfered Signals
    if($freezeConfig->GetNumberFaultyTransfer() > 0)
    {
      my  $subChap2 = {
                        type    =>  "CHAPTER",
                        title   =>  "Signals meant to be changed by freeze config, " .
                                    "but something failed",
                        id      =>  "freezesigsfail",
                        content =>  [],
                      };
      my  $table  = {
                      type        =>  "TABLE",
                      border      =>  0,
                      separator   =>  ":",
                      colwidths   =>  [20,78],
                      nobreak     =>  [0,1],
                      content     =>  []
                    };
      foreach my $sigName ($freezeConfig->GetListFaultyTransfer())
      {
        my $list  = $freezeConfig->GetFaultyTransferReasonPerSignal($sigName);
        push @{$table->{content}},  ["Signal name", $sigName],
                                    ["  Configuration file", $freezeConfig->GetFreezeSignal($sigName)->GetFileRef()],
                                    ["  Failure reason", join("\n", @{$list})],
                                    ["<hr>"];
      }
      push @{$subChap2->{content}}, $table;
      push @{$chapter->{content}}, $subChap2;
    }


    #Add the list of Signals that were ommited because they aren't supported in the usecase OEM
    if($freezeConfig->GetNumberSignalNamesUnusedInProject() > 0)
    {
      my  $subChap3 = {
                        type    =>  "CHAPTER",
                        title   =>  "All Signals that weren't supported in the freeze " .
                                    "configuration for usecase \"OEM\" (" .
                                    ($freezeConfig->GetNumberSignalNamesUnusedInProject()) .
                                    " Signal(s))",
                        id      =>  "freezesigsdiscard",
                        content =>  [],
                      };
      my $table = {
                    type        =>  "TABLE",
                    border      =>  1,
                    #separator   =>  ":",
                    colwidths   =>  [35,70],
                    nobreak     =>  [1,1],
                    content     =>  []
                  };
      foreach my $sigName ($freezeConfig->GetListSignalNamesUnusedInProject())
      {
        my $signal = $freezeConfig->GetSignalUnusedInProject($sigName);
        push @{$table->{content}},  ["Signal name", $sigName],
                                    ["  Configuration file", $signal->{fileref}],
                                    ["<hr>"];
      }
      push @{$subChap3->{content}}, $table;
      push @{$chapter->{content}}, $subChap3;
    }
  }
  else
  {
    $chapter->{content} = [
                            {
                              type    =>  "PARA",
                              content =>  "No freeze configuration at all",
                            }
                          ];
  }

  ##################################################################################################
  # Freeze Configuration SD Groups
  ##################################################################################################
  my $subChap4 =
  {
      type    =>  "CHAPTER",
      title   =>  "Freeze Configuration: Assigned freeze special data groups",
      id      =>  "freezeSdsOk",
      content =>  [],
    };

  my $table1 = {
                  type        =>  "TABLE",
                  border      =>  0,
                  separator   =>  ":",
                  colwidths   =>  [35,70],
                  nobreak     =>  [1,1],
                  content     =>  []
                };
  if(scalar($freezeConfig->GetListFreezeSDSignals_Transfered()) > 0)
  {
    foreach my $sig ($freezeConfig->GetListFreezeSDSignals_Transfered())
    {
        push @{$table1->{content}},  ["$sig", $freezeConfig->GetFreezeSignal($sig)->GetFileRef()];
    }

    push @{$subChap4->{content}}, $table1;
    push @{$chapter->{content}}, $subChap4;
  }

$report->AddChapter($chapter);

  ##################################################################################################
  # Add report of different compu methods
  ##################################################################################################

  if($PtConf->GetForceConvCalcMethodStd() == 0)
  {
    my  $chapterCM  =  {
                          title   =>  "Compumethods that are different using the old and new "  .
                                      "calculation mechanism (" .
                                      scalar(@{$PtConf->Report_GetDiffConvMethods()}) . " CM)",
                          id      =>  "CMDIFF",
                          content =>  [
                                        {
                                          type      =>  "PARA",
                                          linebreak =>  1,
                                          width     =>  100,
                                          content   =>  "This chapter will give you an overview, " .
                                                        "which compumethods have changed in your " .
                                                        "project due to the calculation optimization".
                                                        " in the latest Signal version.\nI'll list " .
                                                        "all compumethods that are concerned and " .
                                                        "what the impact is. (Usually the scale " .
                                                        "factor has changed by one Bit)",
                                        },
                                      ],
                        };
    foreach my $cm (sort({$a->{name} <=> $b->{name}}@{$PtConf->Report_GetDiffConvMethods()}))
    {

      my  $table  = {
                      type        =>  "TABLE",
                      title       =>  "Compumethod index: " . $cm->{name},
                      colwidths   =>  [20,20,20,20],
                      border      =>  1,
                      nobreak     =>  [0,0,0,0],
                      separator   =>  "",
                      header      =>  ["New factor", "New norm", "Old factor", "New norm"],
                      content     =>  [
                                        [
                                          $cm->{new}{fac},
                                          $cm->{new}{norm},
                                          $cm->{old}{fac},
                                          $cm->{old}{norm},
                                        ]
                                      ],
                    };
      push  @{$chapterCM->{content}}, $table;
    }
    $report->AddChapter($chapterCM);
  }
  ##################################################################################################
  # Add information about interfaces for float signals
  ##################################################################################################
  
  $chapter  = {
                title   =>  "Information on float signals in the project ",
                id      =>  "FloatInformation",
                content =>  [],
              };
  if( $PtConf->GetSysConstValue("DIABAS_IFFLOATSIG_SC") != 1 )
  {
    my @array_externalReal;
    my @array_internalReal;
    push @{$chapter->{content}},
    {
        type    =>  "PARA",
        linebreak=> 1,
        width   =>  100,
        content =>  "The project does not have the new buffer based Signals interfaces active. The legacy interfaces have limited support for float Signals.",
    };

    # Now get the names of the signals which have a float configuration
    foreach $sigName (@{$PtConf->GetSigNamesBySigNumInt})
    {
        $signal = $PtConf->GetSignal($sigName);
        if ($signal->GetRawExternType("DIA") eq "FLOAT" or $signal->GetRawExternType("CAN") eq "FLOAT")
        {
            #This signal has an external type of FLOAT in DIA or CAN.
            push (@array_externalReal, $signal->GetName());
        }
        if ($signal->GetDatatype() eq "real32")
        {
            #This signal has the internal message type as real32
            push (@array_internalReal, $signal->GetName());
        }
    }
    if (@array_internalReal > 0)
    {
        #Print all the warnings here.
        my $subChap1 =
        {
            type    =>  "CHAPTER",
            title   =>  "Signals with internal message as float (internal representation in float):",
            id      =>  "SigIntFloat",
            content =>  [],
        };
        my $element_name = "Limitation: The internal value of the signal is 0 when read via Signals_GetInt().\n".
                                         "The external value of the signal cannot be converted to its internal value via Signals_CnvToInt(). It is always 0.\n".
                                         "The signals are:\n";
        foreach my $element_name_temp (@array_internalReal)
        {
            $element_name .= $element_name_temp."\n";
        }
        push @{$subChap1->{content}},
        {
            type    =>  "PARA",
            linebreak=> 0,
            width   =>  150,
            content =>  "$element_name",
        };
        push @{$chapter->{content}}, $subChap1;
    }
    if (@array_externalReal > 0)
    {
        #Print all the warnings here.
        my $subChap2 =
        {
            type    =>  "CHAPTER",
            title   =>  "Signals with external representation as float:",
            id      =>  "SigExtFloat",
            content =>  [],
        };
        my $element_name = "Limitation: The external value of the signal is 0 when read via Signals_Get().\n".
                                         "The external value of the signal cannot be converted to its internal value via Signals_CnvToInt(). It is always 0.\n".
                                         "The signals are:\n";
        foreach my $element_name_temp (@array_externalReal)
        {
            $element_name .= $element_name_temp."\n";
        }
        push @{$subChap2->{content}},
        {
            type    =>  "PARA",
            linebreak=> 0,
            width   =>  150,
            content =>  "$element_name",
        };
        push @{$chapter->{content}}, $subChap2;
    }
  }
  else
  {
    #The buffer based float interfaces is supported here 
    push @{$chapter->{content}},
    {
        type    =>  "PARA",
        linebreak=> 1,
        width   =>  164,
        content =>  "The project has the new buffer based Signals interfaces active which fully support float Signals. Please ensure that only these interfaces are used in the project.\n".
                    "Signals_CnvToIntAdvanced() is used instead of Signals_CnvToInt().\n".
                    "Signals_GetIntAdvanced() is used instead of Signals_GetInt().\n".
                    "Signals_GetAdvanced() is used instead of Signals_GetInt().\n",
    };
  }

  $report->AddChapter($chapter);

  #Copy report into report hash
  $PtReport->{report}->{content} = $report->GetReport();

  #Insert the number of overwritten messages and implementations
  $PtReport->{report}->{content} =~ s/<NUMOVERWRITTENIMP>/$numOverwrittenImpl/;
  $PtReport->{report}->{content} =~ s/<NUMOVERWRITTENMESS>/$numOverwrittenMess/;
}

####################################################################################################
# Underline
#   Creates line underneath an string.
####################################################################################################
sub Underline
{
  my  $org    = $_[0];
  $org =~ /[^\s]/;
  return $org . "\n" . " " x (length($`) ) . "-" x (length($') + 1) . "\n";
}

####################################################################################################
# CreatePIDTable
# Creates an overview of all configured PIDs together with defined attribitues from SAE specification
#
# Returns nothing, content will be written into report hash
####################################################################################################
sub CreatePIDTable
{
 my  ($PtConf, $PtReport, $WhoAmI) = @_;
 my $ErrSigInfo="";
 if($PtConf->GetSignalsFeature('SIGNALS_AUTOPIDTABLE_SUPPORTED') eq 'YES')
 {
  my  $isoConf  = $PtConf->GetISOConf();
  my  $pidtableRep =
    {

      'admindata' =>
      {
         'support' => signals_std_process::GetAdminData(),
         'version' => signals_std_process::GetVersion(),
         'compname' => 'Signals_OBD'
      },
      'settings' =>
      {
        'formattype'      => 'msr',
        'formattype_sub'  => 'msr_fs',
      },
      'contents'  =>[],
    };
    my  $pidtablechapter =
    {
      type        =>  "CHAPTER",
      id          =>  'obd_pid',
      caption_en  =>  'OBD PID overview',
      contents    =>  [],
    };
    my $temp    = {
                    type        =>  "TABLE",
                    colwidths =>  ["5%", "8%", "25%", "18%", "18%", "8%", "8%", "10%"],
                    caption_de  =>  "Unterstützte Carb Mode 1 und 2 PIDs",
                    caption_en  =>  "Supported Carb Mode 1 and 2 PIDs",
                    contents    =>
                    [
                      {
                        type  =>  "TR",
                        contents  =>
                        [
                          {
                            type    =>  "TH",
                            text_en =>  "PID (hex)",
                          },
                          {
                            type    =>  "TH",
                            text_en =>  "Databyte (s)",
                          },
                          {
                            type    =>  "TH",
                             text_en =>  "Description",
                           },
                          {
                            type    =>  "TH",
                            text_en =>  "Message name",
                          },
                          {
                            type    =>  "TH",
                            text_en =>  "Signal name",
                          },
                          {
                            type    =>  "TH",
                            text_en =>  "Min",
                          },
                          {
                            type    =>  "TH",
                            text_en =>  "Max",
                          },
                          {
                            type    =>  "TH",
                            text_en =>  "Component name",    
                          },
                        ],
                      },
                    ],
                    align       =>  "center",
                  };
    foreach my $pid (sort {$a <=> $b} keys %{$PtConf->GetPIDs()})
    {
      my  $pidHex = "\$". uc(sprintf("%02x", $pid));
      my  $pidHash =  $PtConf->GetPID($pid);
      my  $length = 0;    
      #Create a new table for each PID

      foreach my  $startBit (sort {$a <=> $b} keys %{$pidHash->{INDICES}})
      {
        my  $pidH = $isoConf->GetPID($pid);
        my  $element = $pidHash->{INDICES}->{$startBit};
        #This 'if' condition is a work around to avoid the build crash for emptyhash mapped to indices in the pidhash.
        if(defined($pidH))
        {
            if(keys %{$element})
            {
                my  $min;
                my  $max;
                #Get signal that belongs to this PID 
                my $signal = $PtConf->GetSignal($element->{SIGNAME});
                my  $id   = $pidH->GetElementIDForBitPos($startBit);
                my  $elm  = $pidH->GetElement($id);
                my  $phys_unit;
                my  $databytes  = "";
                my  $desc = $signal->{DESC}; 
                my $endBit = $element->{ENDBIT} ;
                if($pidHash->{IS_OVERLONG} eq 'YES')
                {
                    $databytes = $tempH->{INDICES}->{$startBit}->{DATABYTE}
                }
                else
                {
                    $databytes = signals_std_pidctrl_common::GetDataByteByBitRange($startBit,$endBit);
                }
                $length = $signal->{CONVERSIONS}->{DIA}->{LENGTH};
      
                if(($element->{SIGNAME}) !~ /fillsig/i)
                {
                   if($elm->IsSupport == 1)
                   {
                     $min = "-";
                     $max = "-";
                     $phys_unit = "";
                     $desc = "support byte";
                   } 
                   elsif(($pidH->NumberOfElementsInIndex($startBit,$element->{ENDBIT})) >1)
                   {
                     $min = 0;
                     $max = uc(signals_common::Dez2Hex((2**$length)-1));
                     $phys_unit = "";
                   }
                   else
                   {
                     $min = $elm->{PID_ELEMENT_RANGE}{PID_ELEMENT_RANGE_MINVALUE}{content};
                     $max = $elm->{PID_ELEMENT_RANGE}{PID_ELEMENT_RANGE_MAXVALUE}{content};
                     $phys_unit = $elm->{PID_ELEMENT_PHYSUNIT}{content};
                   }
                }
                else
                {
                   if($pidH->IsPidOverLong() == 1)
                   {
                     $min = 0xFFFFFFFF;
                     $max = 0xFFFFFFFF;
                     $phys_unit = "";
                   }
                   else
                   {
                     $min = 0;
                     $max = 0;
                     $phys_unit = "";
                   }
                }
          

                push @{$temp->{contents}},
                {
                  type    =>  "TR",
                  contents=>
                  [
                    {
                      type    =>  "TD",
                      text_en =>  $pidHex,
                    },
                    {
                      type    =>  "TD",
                      text_en =>  $databytes,
                    },
                    {
                      type    =>  "TD",
                      text_en =>  $desc,
                    },
                    {
                      type    =>  "TD",
                      text_en =>  $signal->GetLabel(),
                    },
                    {
                      type    =>  "TD",
                      text_en =>  $signal->GetName(),
                    },
                    {
                        type    =>  "TD",
                        text_en =>  $min . " " . $phys_unit,
                    },
                    {
                       type    =>  "TD",
                       text_en =>  $max . " " . $phys_unit,
                    },
                    {
                      type    =>  "TD",
                      text_en =>  $signal->signals_element::GetCompName(),
                    }
                  ] 
                };
            }
        }
        else
        {
            my $signal = $PtConf->GetSignal($element->{SIGNAME});
            if(!($PtConf->CS_IsFillSig($signal->{'SIGNAME'}) || $PtConf->CS_IsFillSig_NZ($signal->{'SIGNAME'})))
            {
                $ErrSigInfo .= "Signal: ".$signal->{'SIGNAME'}." configured in  ".$signal->{'FILEREF'}{'IMPLEMENTATION'}." \n\n";
            }
        }
      }
    }
    if($ErrSigInfo ne "")
    {
        my $note = "All the signals mentioned below contain PID configurations which are NOT present in i15031_spec_confdata.xml. Please check the configuration!!\n\n";
        $ErrSigInfo = $note . $ErrSigInfo;
        signals_std_process::Exit($ErrSigInfo);
    }
    push @{$pidtablechapter->{contents}}, $temp;
    
  
  
    push @{$pidtableRep->{contents}}, $pidtablechapter;
    $PtReport->{pidtable}{content} = signals_std_conf_repgen::GetReport($pidtableRep);
  }
 
}
####################################################################################################
# CreateEmptyPIDTable
# Creates the file content for signals_std_pidtable_fs.xml when SIGNALS_AUTOPIDTABLE_SUPPORTED is NO
# Returns nothing, content will be written into report hash
####################################################################################################
sub CreateEmptyPIDTable
{
    my  ($PtConf, $PtReport, $WhoAmI) = @_;
    my  $retString;
    $retString  = '<?xml version="1.0" encoding="iso-8859-1"?>' . "\n".
                 '<!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN" "msrsw_v222_rb17.xml.dtd">' . "\n".
                 "  <MSRSW>\n".
                 "    <CATEGORY>Fs</CATEGORY>\n".
                 "    <SW-SYSTEMS>\n".
                 "      <SW-SYSTEM>\n".
                 "        <LONG-NAME>EDC/ME(D)</LONG-NAME>\n".
                 "        <SHORT-NAME>MEDC17</SHORT-NAME>\n".
                 "        <SW-COMPONENT-SPEC>\n".
                 "          <SW-COMPONENTS>\n".
                 "          </SW-COMPONENTS>\n".
                 "        </SW-COMPONENT-SPEC>\n".
                 "      </SW-SYSTEM>\n".
                 "    </SW-SYSTEMS>\n".
                 "  </MSRSW>\n";
    
    $PtReport->{pidtable}{content} = $retString;
}
#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}
