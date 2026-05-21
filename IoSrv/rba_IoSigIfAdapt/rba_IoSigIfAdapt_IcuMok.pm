#/*<RBHead>
# *********************************************************************************************************************
# *                                                                                                                   *
# *                                             ROBERT BOSCH GMBH                                                     *
# *                                                 STUTTGART                                                         *
# *                                                                                                                   *
# *                                 Alle Rechte vorbehalten - All rights reserved                                     *
# *                                                                                                                   *
# *********************************************************************************************************************
# *
# *    __   __   ___  ___
# *   /_ / /  / /__  /    /__/
# *  /__/ /__/ __ / /__  /  /
# *
# *
# *********************************************************************************************************************
# *    Administrative Information (automatically filled in by eASEE)                                                  *
# *********************************************************************************************************************
# *
# * $Filename__:$
# *
# * $Author____:$
# *
# * $Function__:$
# *
# *********************************************************************************************************************
# * $Domain____:$
# * $User______:$
# * $Date______:$
# * $Class_____:$
# * $Name______:$
# * $Variant___:$
# * $Revision__:$
# * $Type______:$
# * $State_____:$
# *
# *********************************************************************************************************************
# * List Of Changes
# *
# * $History$
# *
# *
# *********************************************************************************************************************
#</RBHead>*/

package rba_IoSigIfAdapt_IcuMok;
use strict;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to forward data and generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{
  # Store supplied information
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_reports_s  = $_[1][6];
  my $path_dumps_s = $_[1][7];
  my $path_self_s  = $_[2];

  my $buffersProt_s = '';
  my $buffersDef_s = '';

  my $callbacksProt_s ='';
  my $callbacksDef_s = '';

  my $iniFunc_s = '';
  my $config_a = '';

  my $mokNum_s = '';
  my $mokSignalEnum_s = '';
  my $mokActive_s = '';

  my $ecuc_ph;        # Variable holding ecuc values for the module. If undefined a error occured.
  my %report_h;       # Variable for passing log entries from 'Forward' to 'Generate'

  my $self_s = 'rba_IoSigIfAdapt';

  my $reportInputConfig_s = '';
  my $reportInputFiles_s = '';
  my $reportLog_s = '';
  my $reportMapping_s = '';
  my $reportIcu_s = '';
  my $reportGtm_s = '';

  # Create initial log entry
  my $nameAction_s = 'rba_IoSigIfAdapt_IcuMok_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  $ecuc_ph = conf_process::Pop($self_s.'_IcuMok');

  if(defined $ecuc_ph)
  {

    # Dump the input hash as text to a file
    $reportInputConfig_s .= '| Found valid '.$self_s."_IcuMok_Signal configuration\n|";

    #$reportLog_s .= '| Wrote dump of input hash to file '.$self_s."_IcuMok_Input.txt\n";

    if(exists $ecuc_ph->{$self_s.'_IcuMok_Signal'})
    {
      my @ecucIcuSignalRequests_a;
      my @ecucDioSignalRequests_a;

      my %signalNames_h;

      $reportLog_s .= "| Found ".$self_s.'_IcuMok_Signal in configuration';

      foreach my $mokSignal_ph (@{$ecuc_ph->{$self_s.'_IcuMok_Signal'}})
      {
        # Check if short name exists
        if(exists $mokSignal_ph->{$self_s.'_IcuMok_Signal__KEY'} &&
           exists $mokSignal_ph->{$self_s.'_IcuMok_Signal__KEY'}{'content'} &&
           $mokSignal_ph->{$self_s.'_IcuMok_Signal__KEY'}{'content'} ne '')
        {
          my $shortName_s = $mokSignal_ph->{$self_s.'_IcuMok_Signal__KEY'}{'content'};
          $reportLog_s .= "\n| Found signal with shortname ".$shortName_s;

          # Checks for rba_IoSigIfAdapt_IcuMok_SignalName
          if(exists $mokSignal_ph->{$self_s.'_IcuMok_SignalName'} &&
             exists $mokSignal_ph->{$self_s.'_IcuMok_SignalName'}{'content'})
          {
            if($mokSignal_ph->{$self_s.'_IcuMok_SignalName'}{'content'} ne '')
            {
              if($mokSignal_ph->{$self_s.'_IcuMok_SignalName'}{'content'} =~ /[^A-Za-z0-9_]/)
              {
                conf_process::Exit("ERROR ($nameAction_s): The name of parameter '$self_s".
                                   "_IcuMok_SignalName' of signal $shortName_s contains invalid characters!");
              }
              else
              {
                my $signalName_s = $mokSignal_ph->{$self_s.'_IcuMok_SignalName'}{'content'};
                foreach my $procSignalName_s (sort keys %signalNames_h)
                {
                  if($signalName_s eq $procSignalName_s)
                  {
                    conf_process::Exit("ERROR ($nameAction_s): Signal $signalName_s undetermined".
                                       " - several definitions found!");
                  }
                }
                $signalNames_h{$signalName_s} = $signalName_s;
                $reportLog_s .= "\n| Signal name of ".$shortName_s.' valid ('.$signalName_s.')';
              }
            }
            else
            {
              conf_process::Exit("ERROR ($nameAction_s): The name of parameter '$self_s".
                                 "_IcuMok_SignalName' of signal $shortName_s is empty!");
            }
          }
          else
          {
            conf_process::Exit("ERROR ($nameAction_s): The multiplicity of parameter '$self_s".
                               "_IcuMok_SignalName' of signal $shortName_s must be 1!");
          }

          # Checks for rba_IoSigIfAdapt_IcuMok_SignalType
          if(exists $mokSignal_ph->{$self_s.'_IcuMok_SignalType'} &&
             exists $mokSignal_ph->{$self_s.'_IcuMok_SignalType'}{'content'})
          {
            if($mokSignal_ph->{$self_s.'_IcuMok_SignalType'}{'content'} ne '')
            {
              if(!($mokSignal_ph->{$self_s.'_IcuMok_SignalType'}{'content'} eq 'MOK_OPST' ||
                   $mokSignal_ph->{$self_s.'_IcuMok_SignalType'}{'content'} eq 'MOK_OENS' ||
                   $mokSignal_ph->{$self_s.'_IcuMok_SignalType'}{'content'} eq 'MOK_QLT' ||
                   $mokSignal_ph->{$self_s.'_IcuMok_SignalType'}{'content'} eq 'DUMMY'))
              {
                my $errorMsg_s = "The value of parameter '$self_s".
                                 "_IcuMok_SignalType' signal $shortName_s doesn't match a valid value!\n";
                $errorMsg_s .= "Valid values are: MOK_OPST, MOK_OENS, MOK_QLT or DUMMY";
                conf_process::Exit("ERROR ($nameAction_s): $errorMsg_s");
              }
              else
              {
                $reportLog_s .= "\n| Signal type of ".$shortName_s.
                                ' valid ('.$mokSignal_ph->{$self_s.'_IcuMok_SignalType'}{'content'}.')';
              }

            }
            else
            {
              conf_process::Exit("ERROR ($nameAction_s): The value of parameter '$self_s".
                                 "_IcuMok_SignalType' of signal $shortName_s is empty!");
            }
          }
          else
          {
            conf_process::Exit("ERROR ($nameAction_s): The multiplicity of parameter '$self_s".
                               "_IcuMok_SignalType' of signal $shortName_s must be 1!");
          }
        }
        else
        {
          conf_process::Exit("ERROR ($nameAction_s): No short name defined for a signal!");
        }

        # Collect information which should be forwarded to other modules
        my $signalName_s = $mokSignal_ph->{$self_s.'_IcuMok_SignalName'}{'content'};
        my $signalType_s = $mokSignal_ph->{$self_s.'_IcuMok_SignalType'}{'content'};

        my $filterTime_s;
        my $minPeriod_s;
        my $maxPeriod_s;

        my $startEdge_s;

        # Determine timings for configured signal type
        if($signalType_s eq "MOK_OPST")
        {
          $filterTime_s = 2;
          $minPeriod_s = 850000;
          $maxPeriod_s = 1150000;
        }
        elsif(($signalType_s eq "MOK_OENS") || ($signalType_s eq "MOK_QLT"))
        {
          $filterTime_s = 50;
          $minPeriod_s = 8400;
          $maxPeriod_s = 10000;
        }
        else
        {
          $filterTime_s = 2;
          $minPeriod_s = 0;
          $maxPeriod_s = 0;
        }

        if($signalType_s eq "MOK_QLT")
        {
          $startEdge_s = 'ICU_FALLING_EDGE';
        }
        else
        {
          $startEdge_s = 'ICU_RISING_EDGE';
        }

        # Prepare structure for push to rba_IoSigIcu
        my %ecucIcuSignalPushData_h = (
          'rba_IoSigIcu_SignalRequest__KEY'   => { 'content' => $signalName_s },
          'rba_IoSigIcu_DefaultStartEdge'     => { 'content' => $startEdge_s },
          'rba_IoSigIcu_FilterTime'           => { 'content' => $filterTime_s },
          'rba_IoSigIcu_MaxPeriod'            => { 'content' => $maxPeriod_s },
          'rba_IoSigIcu_MeasurementMode'      => { 'content' => 'ICU_MODE_TIMESTAMP' },
          'rba_IoSigIcu_MinPeriod'            => { 'content' => $minPeriod_s },
          'rba_IoSigIcu_Notification' 		  => { 'content' => $self_s.'_IcuMok_'.$signalName_s.'_Cbk' },
        );

        push(@ecucIcuSignalRequests_a, \%ecucIcuSignalPushData_h);

        # Add configuration hints to report file
        $reportGtm_s .= "|    +" . '-' x 102 . "+\n";
        $reportGtm_s .= sprintf("|    | %-101s|\n", $signalName_s);
        $reportGtm_s .= "|    +" . '-' x 102 . "+\n";
        $reportGtm_s .= sprintf("|    | ShortName: %-90s|\n", $signalName_s);
        $reportGtm_s .= "|    | Module: INSERT HERE GTM MODULE OF MOK SIGNAL e.g. TIM0 for I/O pin ICU_11_03     " .
                        "                    |\n";
        $reportGtm_s .= "|    | Channel: INSERT HERE GTM CHANNEL OF MOK SIGNAL e.g. CH7 for I/O pin ICU_11_03    " .
                        "                    |\n";
        $reportGtm_s .= "|    | Input connection: INSERT HERE PORT OF MOK SIGNAL e.g. P11_3 for I/O pin ICU_11_03" .
                        "                    |\n";
        $reportGtm_s .= "|    +" . '-' x 102 . "+\n|\n";

        $reportIcu_s .= "|    +" . '-' x 102 . "+\n";
        $reportIcu_s .= sprintf("|    | %-101s|\n", $signalName_s);
        $reportIcu_s .= "|    +" . '-' x 102 . "+\n";
        $reportIcu_s .= sprintf("|    | ShortName: %-90s|\n", $signalName_s);
        $reportIcu_s .= "|    | Connected to: INSERT HERE HARDWARE PIN OF MOK SIGNAL e.g. ICU_11_03" . ' ' x 34 . "|\n";
        $reportIcu_s .= sprintf("|    | Default start edge: %-81s|\n", $startEdge_s);
        $reportIcu_s .= sprintf("|    | Filter timer in us: %-81s|\n", $filterTime_s);
        $reportIcu_s .= "|    | Inversion: false" . ' ' x 85 . "|\n";
        $reportIcu_s .= sprintf("|    | Max Period: %-89s|\n", $maxPeriod_s);
        $reportIcu_s .= "|    | Measurement Mode: ICU_MODE_TIMESTAMP" . ' ' x 65 . "|\n";
        $reportIcu_s .= sprintf("|    | Min Period: %-89s|\n", $minPeriod_s);
        $reportIcu_s .= sprintf("|    | Notification : %-86s|\n", $self_s.'_IcuMok_'.$signalName_s.'_Cbk');
        $reportIcu_s .= "|    | Signal measurement property: Active Time" . ' ' x 61 . "|\n";
        $reportIcu_s .= "|    | Timestamp measurement property: Circular_Buffer" . ' ' x 54 . "|\n";
        $reportIcu_s .= "|    +" . '-' x 102 . "+\n|\n";
      }

      my %pushIcuData_h = (
        'rba_IoSigIcu__KEY'          => {'content' => 'rba_IoSigIcu'},
        'rba_IoSigIcu_SignalRequest' => \@ecucIcuSignalRequests_a
      );

      # Forward data to rba_IoSigIcu
      conf_process::Push(
        'rba_IoSigIfAdapt',
        ['rba_IoSigIcu'],
        [\%pushIcuData_h],
        '/RB/RBA/rba_IoSigIcu/EcucModuleDefs'
        );

    }


    # Hash entrys for internal communication between functions
    $report_h{REPORT_LOG} = $reportLog_s;
    $report_h{REPORT_ICU} = $reportIcu_s;
    $report_h{REPORT_GTM} = $reportGtm_s;
    $report_h{REPORT_INPUT} = $reportInputConfig_s;
  }
  else
  {
    conf_process::Log("WARNING ($nameAction_s): No IcuMok configuration values found!");
  }

  # Names, content and templates for files to generate
  my $genfiles_ph = {};
  $genfiles_ph->{CFG_H} = {CONTENT => "", PATH => $path_headers_s, FILENAME => $self_s.'_Cfg_IcuMok.h',
                           TEMPLATE => $self_s.'_Cfg_IcuMok.ht'};
  $genfiles_ph->{CFG_C} = {CONTENT => "", PATH => $path_csources_s, FILENAME => $self_s.'_Cfg_IcuMok.c',
                           TEMPLATE => $self_s.'_Cfg_IcuMok.ct'};
  $genfiles_ph->{REPORT} = {CONTENT => "", PATH => $path_reports_s, FILENAME => $self_s.'_IcuMok_Report.txt',
                           TEMPLATE => $self_s.'_IcuMok.rt'};

  if(defined $ecuc_ph)
  {
    # Prepare configuration array
    $config_a .= 'VAR('.$self_s.'_IcuMok_Cfg_tcst, RBA_IOSIGIFADAPT_CONFIG_DATA_UNSPECIFIED)'.$self_s.
                 "_IcuMok_CfgData_cast[RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK] =\n{\n";

    if((exists $ecuc_ph->{$self_s.'_IcuMok_Signal'}) && ((scalar @{$ecuc_ph->{$self_s.'_IcuMok_Signal'}}) > 0))
    {
      $mokSignalEnum_s .= "typedef enum\n{";

      $reportMapping_s .= "|\n";
      $reportMapping_s .= "| +" . '-' x 28 . "+-------+-------------+" . '-' x 54 . "+ \n";
      $reportMapping_s .= "| | Signal name to user        | Index | Signal type | Signal name to rba_IoSigIcu" .
                          ' ' x 26 . "| \n";
      $reportMapping_s .= "| +" . '-' x 28 . "+-------+-------------+" . '-' x 54 . "+   ";

      # Generate code for each signal
      my $signalCntr_s = 0;
      foreach my $mokSignal_ph (@{$ecuc_ph->{$self_s.'_IcuMok_Signal'}})
      {
        my $signalName_s = $mokSignal_ph->{$self_s.'_IcuMok_SignalName'}{'content'};
        my $signalType_s = $mokSignal_ph->{$self_s.'_IcuMok_SignalType'}{'content'};

        # Generate buffer for signal
        $buffersProt_s .= 'extern VAR('.$self_s.'_IcuMok_Buff_tst, RBA_IOSIGIFADAPT_VAR_CLEARED_UNSPECIFIED) '.$self_s.
                          '_IcuMok_'.$signalName_s."_Buffer_s;\n";
        $buffersDef_s .= 'VAR('.$self_s.'_IcuMok_Buff_tst, RBA_IOSIGIFADAPT_VAR_CLEARED_UNSPECIFIED) '.$self_s.'_IcuMok_'.$signalName_s."_Buffer_s;\n";
        $reportLog_s .= "\n| Generated buffer for signal ".$signalName_s;

        # Generate callback function for signal
        $callbacksProt_s .= 'extern FUNC(void, RBA_IOSIGIFADAPT_CALLOUT_CODE) '.$self_s.'_IcuMok_'.$signalName_s.
                            "_Cbk(void);\n";
        $callbacksDef_s .= 'FUNC(void, RBA_IOSIGIFADAPT_CALLOUT_CODE) '.$self_s.'_IcuMok_'.$signalName_s."_Cbk(void)\n";
        $callbacksDef_s .= "{\n";
        $callbacksDef_s .= "    /* Call central callback function with signal identifier" . ' ' x 53 . "*/";
        $callbacksDef_s .= "\n    $self_s"."_IcuMok_Cbk((uint16)$signalName_s);";
        $callbacksDef_s .= "\n}\n\n";
        $reportLog_s .= "\n| Generated callback function for signal ".$signalName_s;

        # Generate configuration array entry for signal
        $config_a .= '    {&'.$self_s.'_IcuMok_'.$signalName_s.'_Buffer_s, ';
        $config_a .= 'rba_IoSigIcuConf_rba_IoSigIcu_Signal_'.$signalName_s."},\n";
        $reportLog_s .= "\n| Generated configuration entry for signal ".$signalName_s;

        # Generate signal identifier
        $mokSignalEnum_s .= "\n    ".$signalName_s.',';
        $reportLog_s .= "\n| Generated identifier for signal ".$signalName_s;

        # Generate call of rba_IoSigIfAdapt_IcuMok_Enable in rba_IoSigIfAdapt_IcuMok_ProcIni
        if($signalType_s eq "MOK_OPST")
        {
          $iniFunc_s .= "\n    (void) ".$self_s.'_IcuMok_Enable((uint16)'.$signalName_s.', RBA_IOSIGIFADAPT_ICUMOK_OPST);';
        }
        elsif($signalType_s eq "MOK_OENS")
        {
          $iniFunc_s .= "\n    (void) ".$self_s.'_IcuMok_Enable((uint16)'.$signalName_s.', RBA_IOSIGIFADAPT_ICUMOK_OENS);';
        }
        elsif($signalType_s eq "MOK_QLT")
        {
           $iniFunc_s .= "\n    (void) ".$self_s.'_IcuMok_Enable((uint16)'.$signalName_s.', RBA_IOSIGIFADAPT_ICUMOK_QLT);';
        }
        else
        {
          $iniFunc_s .= "\n    (void) ".$self_s.'_IcuMok_Enable((uint16)'.$signalName_s.', RBA_IOSIGIFADAPT_ICUMOK_ZERO);';
        }

        $reportLog_s .= "\n| Generated call of function ".$self_s.'_IcuMok_Enable for signal '.$signalName_s;
        $reportMapping_s .= sprintf("\n| | %-27s| %-6s| %-12s| %-53s| ", $signalName_s, $signalCntr_s, $signalType_s,
                                    'rba_IoSigIcuConf_rba_IoSigIcu_Signal_'.$signalName_s);
        $signalCntr_s++;
      }

      $reportMapping_s .= "\n| +" . '-' x 28 . "+-------+-------------+" . '-' x 54 . "+ ";
      $reportMapping_s .= "\n|\n| Number of signals: $signalCntr_s";

      $mokSignalEnum_s .= "\n    RBA_IOSIGIFADAPT_ICUMOK_SIGNAL_MAX\n} rba_IoSigIfAdapt_IcuMok_Signals_ten;";

      $mokNum_s = '#define RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK                 ('.$signalCntr_s.')';

      $config_a =~ s/,\n$/\n};\n/;
    }
    else
    {
      $config_a .= "};\n";
      $mokNum_s = '#define RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK                 (0)';
      $mokSignalEnum_s .= "typedef enum\n{\n    RBA_IOSIGIFADAPT_ICUMOK_SIGNAL_MAX\n} rba_IoSigIfAdapt_IcuMok_Signals_ten;";
    }
    $mokActive_s = "#define RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE   STD_ON";
  }
  else
  {
    $mokActive_s = "#define RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE   STD_OFF";
    $reportInputConfig_s = '';
    $report_h{REPORT_ICU} = '';
    $report_h{REPORT_GTM} = '';
  }


  # Load the template files
  foreach my $fileType_s (sort keys %$genfiles_ph)
  {
    if($genfiles_ph->{$fileType_s}{TEMPLATE} ne '')
    {
      $genfiles_ph->{$fileType_s}{CONTENT} = conf_process::GetFileContent($self_s, $path_self_s .
      $genfiles_ph->{$fileType_s}{TEMPLATE});
      conf_process::Log("Loading template file \"$genfiles_ph->{$fileType_s}{TEMPLATE}\".");
      $reportInputFiles_s .= "\n| Template file ".$genfiles_ph->{$fileType_s}{TEMPLATE}.' of type '.$fileType_s;

      $reportLog_s .= "\n| Loaded template file ".$genfiles_ph->{$fileType_s}{TEMPLATE};
    }
  }

  # Replace placeholders with content
  $genfiles_ph->{CFG_C}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_CONFIG\/>/$config_a/g;
  $genfiles_ph->{CFG_C}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_BUF_C\/>/$buffersDef_s/g;
  $genfiles_ph->{CFG_C}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_CBK_C\/>/$callbacksDef_s/g;
  $genfiles_ph->{CFG_C}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_INI_C\/>/$iniFunc_s/g;
  $reportLog_s .= "\n| Generated function ".$self_s.'_IcuMok_Ini';

  $genfiles_ph->{CFG_H}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_BUF_H\/>/$buffersProt_s/g;
  $genfiles_ph->{CFG_H}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_CBK_H\/>/$callbacksProt_s/g;
  $genfiles_ph->{CFG_H}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_NUM_H\/>/$mokNum_s/g;
  $genfiles_ph->{CFG_H}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_SIGNALS_H\/>/$mokSignalEnum_s/g;
  $genfiles_ph->{CFG_H}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_ACTIVE_H\/>/$mokActive_s/g;

  $genfiles_ph->{REPORT}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_REPORT_INPUTCONFIG\/>/$reportInputConfig_s/g;
  $genfiles_ph->{REPORT}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_REPORT_INPUTFILES\/>/$reportInputFiles_s/g;
  $genfiles_ph->{REPORT}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_REPORT_MAPPING\/>/$reportMapping_s/g;
  $genfiles_ph->{REPORT}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_REPORT_ICU\/>/$report_h{REPORT_ICU}/g;
  $genfiles_ph->{REPORT}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_REPORT_GTM\/>/$report_h{REPORT_GTM}/g;
  $reportLog_s .= "\n| Replaced placeholders in templates with configuration dependent content";

  # Generate files
  foreach my $fileType_s (sort keys %$genfiles_ph)
  {
    if($fileType_s ne 'REPORT')
    {
      conf_process::GenerateFile($genfiles_ph->{$fileType_s}{PATH}.$genfiles_ph->{$fileType_s}{FILENAME},
                                 $genfiles_ph->{$fileType_s}{CONTENT});
      conf_process::Log("Writing generated file \"$genfiles_ph->{$fileType_s}{FILENAME}\".");
      $reportLog_s .= "\n| File ".$genfiles_ph->{$fileType_s}{FILENAME}.' written';
    }
  }

  # Log template is the last to replace and generate
  $genfiles_ph->{REPORT}{CONTENT} =~ s/<\/RBA_IOSIGIFADAPT_ICUMOK_REPORT_LOG\/>/$reportLog_s/g;
  conf_process::GenerateFile($genfiles_ph->{REPORT}{PATH}.$genfiles_ph->{REPORT}{FILENAME},
                             $genfiles_ph->{REPORT}{CONTENT});
  conf_process::Log("Writing generated file \"$genfiles_ph->{REPORT}{FILENAME}\".");

  # Create final log entry
  conf_process::Log("");
}


#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
  1;
}
