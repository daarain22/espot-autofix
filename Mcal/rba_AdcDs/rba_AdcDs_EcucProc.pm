#<RBHead>
#************************************************************************
#                                                                       *
#                      ROBERT BOSCH GMBH                                *
#                          STUTTGART                                    *
#                                                                       *
#          Alle Rechte vorbehalten - All rights reserved                *
#                                                                       *
#************************************************************************
#
#************************************************************************
#    Administrative Information (automatically filled in by eASEE)      *
#************************************************************************
#
# $Filename__:$
#
# $Author____:$
#
# $Function__:$
#
#************************************************************************
# $Domain____:$
# $User______:$
# $Date______:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
# $Type______:$
# $State_____:$
# $Generated_:$
#************************************************************************
#
# $UniqueName:$
# $Component_:$
#
#
#************************************************************************
#</RBHead>
package rba_AdcDs_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate {
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_Reports_s  = $_[1][6];
  my $path_scripts_s  = $_[2];

  # Get current function name
  my $nameAction_s = (caller(0))[3];

  conf_process::Log("Start " . WhoAmI() . " script");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop("rba_AdcDs");

  # Debug output of rba_AdcDs HASH
  # print Dumper( \$ecuc_ph );

  # get machine type name
  my $MachineSubType_s = GetMachineSubType();

  # get pointer to machine data
  my $MachineData_ph = GetMachineData($MachineSubType_s,$path_scripts_s);

  # read input clock and caluclate possible devider settings
  my $FrqIn_s = GetClockFrequency($MachineData_ph);
  CheckClockSetting($MachineData_ph,$FrqIn_s);

  # Check if there is rba_AdcDs configuration available
  if (   (defined $ecuc_ph)
      && (defined $ecuc_ph->{'rba_AdcDsConfigSet'}))
  {
    # Get the ECUC values for this module
    my %ecucFilter_h  = GetFilter($ecuc_ph,$MachineData_ph);
    my %ecucGeneral_h = GetGeneral($ecuc_ph,$MachineData_ph);
    my %ecucConfig_h  = GetConfig($ecuc_ph,$MachineData_ph);
    my %ecucBuffer_h  = GetBufferInfo(\%ecucConfig_h);

    my $AdcDs_GlobalConfig_s      = GenerateGlobalConfig(\%ecucGeneral_h,$MachineData_ph,$FrqIn_s);
    my $AdcDs_SignalList_s        = GenerateSignalList(\%ecucConfig_h);
    # Signal Reference Table not needed yet
    #my $AdcDs_SignalRefTable_s    = GenerateSignalReferenceTable(\%ecucConfig_h);
    my $AdcDs_SignalRefTable_s    = '';
    my $AdcDs_Filter_s            = GenerateFilterType(\%ecucFilter_h,$MachineData_ph);
    my %AdcDs_PostBuildCfg_h      = GenerateConfigData(\%ecucConfig_h, \%ecucGeneral_h, \%ecucFilter_h, $MachineData_ph);
    my $AdcDs_HwUnitList_s        = GenerateHwUnitList(\%ecucConfig_h);
    my $AdcDs_HwUnitRefList_s     = GenerateHwUnitReferenceList(\%ecucConfig_h);
    my $AdcDs_ConfigList_s        = rba_AdcDs_UcMachineSubTypeInfo::GenerateControllerDependentList(\%ecucConfig_h);
    my $AdcDs_IncludeList_s       = GenerateIncludeList(\%ecucBuffer_h);
    my $AdcDs_ResultBuffer_s      = GenerateResultBufferDeclaration(\%ecucBuffer_h,\%ecucConfig_h,$MachineData_ph);
    my $AdcDs_ResultBufferTable_s = GenerateResultBufferTable(\%ecucBuffer_h,\%ecucConfig_h);
    my $AdcDs_ResultBufferSizes_s = GenerateResultBufferSizes(\%ecucBuffer_h,\%ecucConfig_h);
    my $AdcDs_ResultBufferMaxSamples_s = GenerateResultBufferMaxSamples(\%ecucBuffer_h,\%ecucConfig_h);
    my $AdcDs_NotificationList_s  = GenerateCallbackList(\%ecucConfig_h);

    #define string for workaround
    my $AdcDs_WorkaroundTable_s = "";

    # create table for JDP cut1 workaround
    if (   ($MachineData_ph->{'Machine_Name'} eq 'JDP')
        && ($ecucGeneral_h{'rba_AdcDsWorkaroundJdpCut1Gating'} == 1))
    {
        $AdcDs_WorkaroundTable_s  = GenerateWorkaroundTable(\%ecucConfig_h, $MachineData_ph);
    }

    # add rba_AdcDs_Config_tst constants
    (my $AdcDs_ConfigTypeDeclaration_s,
     my $AdcDs_ConfigTypeDefinition_s) = GenerateAdcDsConfigType(\%ecucConfig_h, \%ecucFilter_h, $MachineData_ph, \%ecucGeneral_h);

    # Invoke the actual generator methods
    GenerateCfgH($path_scripts_s, $path_headers_s, \%ecucGeneral_h, \%ecucConfig_h,
           $MachineData_ph, $AdcDs_SignalList_s, $AdcDs_HwUnitList_s, $AdcDs_ConfigList_s,
           $AdcDs_ConfigTypeDeclaration_s, $FrqIn_s, $AdcDs_ResultBufferSizes_s, $AdcDs_ResultBufferMaxSamples_s);
    GenerateCfgC($path_scripts_s, $path_csources_s,
           $AdcDs_ConfigTypeDefinition_s, $AdcDs_GlobalConfig_s, \%AdcDs_PostBuildCfg_h, $AdcDs_IncludeList_s,
           $AdcDs_ResultBuffer_s, $AdcDs_ResultBufferTable_s, $AdcDs_HwUnitRefList_s, $AdcDs_Filter_s,
           $AdcDs_NotificationList_s, $AdcDs_SignalRefTable_s, $AdcDs_WorkaroundTable_s);

#    my $CollectDumpData_s = "%ecucGeneral_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucGeneral_h);
#    $CollectDumpData_s .= "\necucFilter_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucFilter_h);
#    $CollectDumpData_s .= "\necucBuffer_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucBuffer_h);
#    $CollectDumpData_s .= "\necucConfig_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucConfig_h);
#    conf_process::GenerateFile("$path_Reports_s/rba_AdcDs_Dump.txt", $CollectDumpData_s);

    # generate report file
    {
        my $strGenFile_s = "rba_AdcDs_Report.txt";
        my $strReport_s  = GenerateReport($ecuc_ph, $MachineData_ph);

        # write the output file
        conf_process::Log("Writing generated file \"$strGenFile_s\".");
        conf_process::GenerateFile($path_Reports_s . $strGenFile_s, $strReport_s);
    }

    conf_process::Log("File generation finished.");
  }
  else
  {
    conf_process::Log("No rba_AdcDs configuration present.");

    # Create empty source and header files
    GenerateCfgH($path_scripts_s, $path_headers_s, undef, undef,
           $MachineData_ph, '', '', '',
           '', $FrqIn_s, '', '');
    GenerateCfgC($path_scripts_s, $path_csources_s,
           '', '', undef, '',
           '', '', '', '',
           '', '', '');
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateASCIITable: Generates an ASCII matrix of each signal with each Postbuild config
#
# Parameters:
# $_[0]: Reference of table array [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateASCIITable
{
    my $TableData_pa = $_[0];
    my @ColWidthMax_a;
    my @SprintfVarString_s;
    my $SprintfString_s;
    my $SprintfFormatString_s = '';
    my $SprintfLineString_s   = '';
    my $ReturnStr_s           = '';

    # Get max width of all rows and store them seperatly
    foreach my $row_pa (@{$TableData_pa})
    {
        my $ColIdx_s = 0;
        foreach my $cell_s (@{$row_pa})
        {
            # Pre-init possibly undefined value
            $ColWidthMax_a[$ColIdx_s] = 0 if (!defined $ColWidthMax_a[$ColIdx_s]);
            if (length($cell_s) > $ColWidthMax_a[$ColIdx_s])
            {
                $ColWidthMax_a[$ColIdx_s] = length($cell_s);
            }
            $ColIdx_s++;
        }
    }

    # Generate width format string for sprintf
    foreach my $RowWidth (@ColWidthMax_a)
    {
        $SprintfFormatString_s .= "|%-${RowWidth}s";
        $SprintfLineString_s   .= "+%-${RowWidth}s";
    }
    # Add newline to both srings
    $SprintfFormatString_s .= "|\\n";
    $SprintfLineString_s   .= "+\\n";

    # Generate the whole ASCII table
    foreach my $row_pa (@{$TableData_pa})
    {
        # Create data part for sprintf
        foreach my $row_s (@{$row_pa})
        {
            push(@SprintfVarString_s, "\"$row_s\"");
        }

        # Genertate line delimiter
        $SprintfString_s = "sprintf(\"$SprintfLineString_s\", " . join(",", map {"\"-\" x $_"} @ColWidthMax_a) . ")";
        $ReturnStr_s .= eval $SprintfString_s;

        # Generate data line
        $SprintfString_s = "sprintf(\"$SprintfFormatString_s\", " . join(",", @SprintfVarString_s) . ")";
        $ReturnStr_s .= eval $SprintfString_s;

        # Delete array for next loop run
        @SprintfVarString_s = ();
    }

    # Genertate last line delimiter
    $SprintfString_s = "sprintf(\"$SprintfLineString_s\", " . join(",", map {"\"-\" x $_"} @ColWidthMax_a) . ")";

    $ReturnStr_s .= eval $SprintfString_s;
}

#-----------------------------------------------------------------------------------------------------------------------
# Report generation
#-----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
  my $ecuc_ph       = $_[0];
  my $machine_ph    = $_[1];
  my $strReport_s;
  my $temp_s;

  #---------------------------------------------------------------------------------------------------------------------
  # add header to report and sequence info file

  $strReport_s = "#" x 100 . "\n"
               . "#\n"
               . "# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART\n"
               . "#\n"
               . "#" x 100 . "\n"
               . "#\n"
               . "#    __   __   ___  __\n"
               . "#   /_ / /  / /__  /    /__/\n"
               . "#  /__/ /__/ __ / /__  /  /\n"
               . "#\n"
               . "#\n"
               . "#" x 100 . "\n\n\n";

  # build header for rba_AdcDs report file
  $strReport_s .= "\n\n"
                . "Report file for the rba_AdcDs driver\n"
                . "=" x 100 . "\n"
                . "(auto generated by configuration script rba_AdcDs_EcucProc.pm)\n\n\n\n";

  #---------------------------------------------------------------------------------------------------------------------
  # report general settings
  $strReport_s .= "+" . "-" x 99 . "\n"
                . "| General settings:\n"
                . "+" . "-" x 99 . "\n" . "|\n";

  if($ecuc_ph->{'rba_AdcDsGeneral'}{rba_AdcDsDevErrorDetect}{content} =~ m/true/)
  {
      $strReport_s .= "| Development error detection:            enabled";
  }
  else
  {
      $strReport_s .= "| Development error detection:            disabled";
  }
  $strReport_s .= "\n|\n";

  if($ecuc_ph->{'rba_AdcDsGeneral'}{rba_AdcDsVersionInfoApi}{content} =~ m/true/)
  {
      $strReport_s .= "| Version information API:                enabled";
  }
  else
  {
      $strReport_s .= "| Version information API:                disabled";
  }
  $strReport_s .= "\n|\n";

  if($machine_ph->{'Machine_Name'} =~ m/JDP/)
  {
      if (exists $ecuc_ph->{'rba_AdcDsGeneral'}{rba_AdcDsWorkaroundJdpCut1Gating}{content})
      {
          if($ecuc_ph->{'rba_AdcDsGeneral'}{rba_AdcDsWorkaroundJdpCut1Gating}{content} eq 'false')
          {
              $strReport_s .= "| JDP Cut1 Gating Workaround:             enabled";
          }
          else
          {
              $strReport_s .= "| JDP Cut1 Gating Workaround:             disabled (=> Cut2 workaround enabled)";
          }
      }
      else
      {
          $strReport_s .= "| JDP Cut1 Gating Workaround:             enabled";
      }
  }
  else
  {
      $strReport_s .= "| JDP Cut1 Gating Workaround:             non-applicable to IFX";
  }
  $strReport_s .= "\n|\n+" . "-" x 99 . "\n\n\n";

  #---------------------------------------------------------------------------------------------------------------------
  # report unit and signal settings, loop over all config sets
  foreach my $ecucUnitAndSignals_ph (@{$ecuc_ph->{'rba_AdcDsConfigSet'}})
  {
      # report general settings
      $strReport_s .= "+" . "=" x 99 . "\n"
                    . "| Signal and unit configuration set "
                    . $ecucUnitAndSignals_ph->{rba_AdcDsConfigSet__KEY}{content}
                    . ":\n"
                    . "+" . "=" x 99 . "\n";

      # now loop through all configured units
      foreach my $ecucUnit_ph (@{$ecucUnitAndSignals_ph->{'rba_AdcDsHwUnit'}})
      {
          my @TableData_a;

          # get HW unit
          $temp_s = $ecucUnit_ph->{rba_AdcDsHwUnitId}{content};
          $temp_s =~ s/AdcDs_//;
          push(@TableData_a,
            [
                "Hardware unit ", $temp_s]
            );

          # get short name
          $temp_s = $ecucUnit_ph->{rba_AdcDsHwUnit__KEY}{content};
          push(@TableData_a,
            [
                "Unit named as ", $temp_s]
            );

          # get calibration settings
          $temp_s = $ecucUnit_ph->{rba_AdcDsCalibrationMode}{content};
          if($temp_s =~ m/NONE/) {$temp_s = "no calibration"}
          elsif($temp_s =~ m/INIT/) {$temp_s = "start-up calibration"}
          elsif($temp_s =~ m/TRIGGERED/) {$temp_s = "triggered calibration"}
          elsif($temp_s =~ m/ALL/) {$temp_s = "start-up and triggered calibration"}
          else {}; # nothing, print out content
          push(@TableData_a,
            [
                "Calibration mode ", $temp_s]
            );

          # get sync start configuration information
          if (exists $ecucUnit_ph->{rba_AdcDsAutoSyncStart}{content})
          {
              $temp_s = $ecucUnit_ph->{rba_AdcDsAutoSyncStart}{content};
          }
          else
          {
              $temp_s = "false (not configured)";
          }
          push(@TableData_a,
            [
                "Synchronous start after start-up ", $temp_s]
            );

          # get input type
          $temp_s = $ecucUnit_ph->{rba_AdcDsInputType}{content};
          if($temp_s =~ m/(SINGLE.*POS)/) {$temp_s = "single-ended input 1/positive"}
          elsif($temp_s =~ m/(SINGLE.*NEG)/) {$temp_s = "single-ended input 2/negative"}
          elsif($temp_s =~ m/DIFFERENTIAL/) {$temp_s = "differential inputs"}
          else {}; # nothing, print out content
          push(@TableData_a,
            [
                "Input type set to ", $temp_s]
            );

          # get input reference settings
          $temp_s = $ecucUnit_ph->{rba_AdcDsInputReference}{content};
          if($temp_s =~ m/GND/) {$temp_s = "ground"}
          elsif($temp_s =~ m/VCM_2V0/) {$temp_s = "2.2V (IFX)"}
          elsif($temp_s =~ m/VCM/) {$temp_s = "2.5V (JDP)"}
          else {}; # nothing, print out content
          push(@TableData_a,
            [
                "Input reference set to ", $temp_s]
            );

          # get gate line configuration
          if (exists $ecucUnit_ph->{rba_AdcDsGateLine}{content})
          {
              $temp_s = $ecucUnit_ph->{rba_AdcDsGateLine}{content};
              if($temp_s =~ m/OFF/) {$temp_s = "not gated"}
              else
              {
                  $temp_s = "gated ";
                  if($machine_ph->{'Machine_Name'} =~ m/IFX/)
                  {
                      $temp_s .= "with ". $ecucUnit_ph->{rba_AdcDsGateLine}{content};
                  }
              }
          }
          else
          {
              $temp_s = "not gated";
          }
          push(@TableData_a,
            [
                "Gate line configuration ", $temp_s]
            );

          # get configured gain
          $temp_s = $ecucUnit_ph->{rba_AdcDsGainFactor}{content};
          $temp_s =~ s/GAIN_//;
          push(@TableData_a,
            [
                "Gain set to ", $temp_s]
            );

          # get configured output sample rate
          foreach my $ecucFilters_ph (@{$ecuc_ph->{'rba_AdcDsFilter'}})
          {
              if ($ecucFilters_ph->{rba_AdcDsFilter__KEY}{content} eq $ecucUnit_ph->{rba_AdcDsFilterSet}{content})
              {
                  if($machine_ph->{'Machine_Name'} =~ m/IFX/)
                  {
                      $temp_s = $ecucFilters_ph->{rba_AdcDsFilterJdp}{rba_AdcDsOutputSampleRate}{content};
                  }
                  else # JDP
                  {
                      $temp_s = $ecucFilters_ph->{rba_AdcDsFilterIfx}{rba_AdcDsOutputSampleRate}{content};
                  }
                  $temp_s =~ s/OSR_//;
                  $temp_s =~ s/_/./;
                  push(@TableData_a,
                    [
                        "Configured output sample rate ", $temp_s]
                    );
              }
          }

          # for IFX get gate level configuration
          if($machine_ph->{'Machine_Name'} =~ m/IFX/)
          {
              $temp_s = $ecucUnit_ph->{rba_AdcDsGateLevel}{content};
              if($temp_s =~ m/OFF/) {$temp_s = "not serviced"}
              elsif($temp_s =~ m/LOW/) {$temp_s = "serviced if low-level at gate input"}
              elsif($temp_s =~ m/HIGH/) {$temp_s = "serviced if high-level at gate input"}
              elsif($temp_s =~ m/CONTIN/) {$temp_s = "always serviced"}
              else {}; # nothing, print out content
              push(@TableData_a,
                [
                    "Gate level is set to ", $temp_s]
                );
          }

          # output mode report
          $temp_s = $ecucUnit_ph->{rba_AdcDsOutputMode}{content};
          if($temp_s =~ m/NONE/) {$temp_s = "no DMA transfer of conversion results"}
          elsif($temp_s =~ m/DMA/) {$temp_s = "DMA transfer of conversion results only"}
          elsif($temp_s =~ m/TRIGGER/) {$temp_s = "DMA transfer of conversion results and time/angle information"}
          else {}; # nothing, print out content
          push(@TableData_a,
            [
                "Output mode ", $temp_s]
            );

          # get conversion result transfer DMA configuration
          if (exists $ecucUnit_ph->{rba_AdcDsOutputDmaName}{content})
          {
              push(@TableData_a,
                [
                    "Conversion result data transfer ", ""]
                );
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputDmaName}{content};
              push(@TableData_a,
                [
                    "   Conversion result transfer DMA name ", $temp_s]
                );
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputVoltageResultBufferName}{content};
              push(@TableData_a,
                [
                    "   Result application buffer name ", $temp_s]
                );
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputVoltageResultBufferHeaderName}{content};
              if($temp_s =~ m/DoNotUse/) {$temp_s = "### default buffer of rba_AdcDs is used, check configuration"}
              push(@TableData_a,
                [
                    "   Header file with conversion result buffer declaration ", $temp_s]
                );
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputVoltageResultBufferLength}{content};
              if($temp_s =~ m/DoNotUse/) {$temp_s = "### default buffer of rba_AdcDs is used, check configuration"}
              push(@TableData_a,
                [
                    "   Buffer length ", $temp_s]
                );
          }

          # get time/angle transfer DMA configuration
          if (exists $ecucUnit_ph->{rba_AdcDsOutputGtmName}{content})
          {
              push(@TableData_a,
                [
                    "Time/angle data transfer ", ""]
                );
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputGtmName}{content};
              push(@TableData_a,
                [
                    "   Time/angle transfer DMA name ", $temp_s]
                );
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputGtmResultBufferName}{content};
              push(@TableData_a,
                [
                    "   Time/angle application buffer name ", $temp_s]
                );
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputGtmResultBufferHeaderName}{content};
              if($temp_s =~ m/DoNotUse/) {$temp_s = "### default buffer of rba_AdcDs is used, check configuration"}
              push(@TableData_a,
                [
                    "   Header file with time/angle buffer declaration ", $temp_s]
                );
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputGtmResultBufferLength}{content};
              push(@TableData_a,
                [
                    "   Buffer length ", $temp_s]
                );
          }

          # output buffer mode report
          $temp_s = $ecucUnit_ph->{rba_AdcDsResultBufferMode}{content};
          if($temp_s =~ m/LINEAR/) {$temp_s = "linear buffer"}
          elsif($temp_s =~ m/CIRCUL/) {$temp_s = "ring buffer"}
          else {}; # nothing, print out content
          push(@TableData_a,
            [
                "Output buffer configured as ", $temp_s]
            );

          # notification configuration
          if (exists $ecucUnit_ph->{rba_AdcDsOutputEventCount}{content})
          {
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputEventCount}{content};
              if ($temp_s eq "0") {$temp_s = "if DMA is used: after <length-of-buffer> transfers";}
              else {$temp_s = "after ".$temp_s." transfers";}
          }
          else
          {
              $temp_s = "if DMA is used: after <length-of-buffer> transfers";
          }
          push(@TableData_a,
            [
                "Notification/end of transfer ", $temp_s]
            );

          # callback configuration
          if (exists $ecucUnit_ph->{rba_AdcDsOutputNotification}{content})
          {
              $temp_s = $ecucUnit_ph->{rba_AdcDsOutputNotification}{content};
          }
          else
          {
              $temp_s = "no callback configured";
          }
          push(@TableData_a,
            [
                "Callback for notification event ", $temp_s]
            );

          # signal configuration for unit
          push(@TableData_a,
            [
                "Input signal configuration ", ""]
            );
          foreach my $ecucSignals_ph (@{$ecucUnitAndSignals_ph->{'rba_AdcDsSignal'}})
          {
              # loop through all connected signals
              if ($ecucSignals_ph->{rba_AdcDsUnitName}{content} eq $ecucUnit_ph->{rba_AdcDsHwUnit__KEY}{content})
              {
                  my $temp2_s;
                  # signal connected to the current processed unit
                  $temp_s = $ecucSignals_ph->{rba_AdcDsMuxChannelId}{content};
                  $temp_s =~ s/RBA_ADCDS_CHANNEL_//;
                  $temp2_s = "   Channel number " .$temp_s. " connected to signal ";
                  $temp_s = $ecucSignals_ph->{rba_AdcDsSignal__KEY}{content};

                  # for JDP: biasing can be configured
                  if($machine_ph->{'Machine_Name'} =~ m/JDP/)
                  {
                      push(@TableData_a,
                        [
                            $temp2_s, $temp_s]
                        );
                      if (exists $ecucSignals_ph->{rba_AdcDsBiasChannel}{content})
                      {
                          $temp_s = $ecucSignals_ph->{rba_AdcDsBiasChannel}{content};
                          if($temp_s =~ m/true/) {$temp_s = "enabled"}
                          else {$temp_s = "disabled"}
                      }
                      else
                      {
                          $temp_s = "disabled (not configured)";
                      }
                      push(@TableData_a,
                        [
                            "   Biasing of this channel", $temp_s]
                        );
                  }
                  else
                  {
                      push(@TableData_a,
                        [
                            $temp2_s, $temp_s]
                        );
                  }
              }
          }

           # initial signal
          if (exists $ecucUnit_ph->{rba_AdcDsInputSignal}{content})
          {
              $temp_s = $ecucUnit_ph->{rba_AdcDsInputSignal}{content};
          }
          else
          {
              $temp_s = "not configured";
          }
          push(@TableData_a,
            [
                "   Initial signal selection ", $temp_s]
            );

          $strReport_s .= GenerateASCIITable(\@TableData_a) . "\n\n\n";
      }
      $strReport_s .= "\n\n\n\n";
  }



  #---------------------------------------------------------------------------------------------------------------------
  # print out configuration hash
#  $strReport_s .= "\n\n"
#               . "General configuration hash:\n"
#               . "=" x 100 . "\n";
#  $strReport_s .= Dumper( \$ecuc_ph->{'rba_AdcDsGeneral'} ) . "\n\n";
#
#  $strReport_s .= "\n\n"
#               . "Unit and signal configuration hash:\n"
#               . "=" x 100 . "\n";
#  $strReport_s .= Dumper( \$ecuc_ph->{'rba_AdcDsConfigSet'} ) . "\n\n";
#
#  $strReport_s .= "\n\n"
#               . "Filter configuration hash:\n"
#               . "=" x 100 . "\n";
#  foreach my $ecucFilter_ph (@{$ecuc_ph->{'rba_AdcDsFilter'}})
#  {
#    $strReport_s .= Dumper( \$ecucFilter_ph ) . "\n\n";
#  }

  return($strReport_s);
}

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to check configuration
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
  my $strPathCSources_s = $_[1][0];
  my $strPathCHeaders_s = $_[1][1];
  my $path_Reports_s  = $_[1][6];
  my $path_scripts_s  = $_[2];

  my $strErrorLog_s = "";

  # Get current function name
  # my $nameAction_s = (caller(0))[3];

  conf_process::Log("Start " . WhoAmI() . " script");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop("rba_AdcDs");

  # Debug output of AdcDs HASH
  # print Dumper( \$ecuc_ph );

  # Check if there is AdcDs configuration available
  if (   (defined $ecuc_ph)
      && (defined $ecuc_ph->{'rba_AdcDsConfigSet'}))
  {
    # get machine type name
    my $MachineSubType_s = GetMachineSubType();

    # get pointer to machine data
    my $MachineData_ph = GetMachineData($MachineSubType_s,$path_scripts_s);

    #print "Machine data with Subtype Info:\n";
    #print Dumper( \$MachineData_ph );

    # read input clock and caluclate possible devider settings
    my $FrqIn_s = GetClockFrequency($MachineData_ph);
    CheckClockSetting($MachineData_ph,$FrqIn_s);

    # Get the ECUC values for this module
    my %ecucFilter_h = GetFilter($ecuc_ph,$MachineData_ph);
    my %ecucGeneral_h = GetGeneral($ecuc_ph,$MachineData_ph);
    my %ecucConfig_h  = GetConfig($ecuc_ph,$MachineData_ph);
    my %ecucBuffer_h  = GetBufferInfo(\%ecucConfig_h);

    CheckConfigData(\%ecucConfig_h,\%ecucFilter_h,\%ecucGeneral_h);
#    my $CollectDumpData_s = "%ecucGeneral_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucGeneral_h);
#    $CollectDumpData_s .= "\necucFilter_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucFilter_h);
#    $CollectDumpData_s .= "\necucBuffer_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucBuffer_h);
#    $CollectDumpData_s .= "\necucConfig_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucConfig_h);
#    conf_process::GenerateFile("$path_Reports_s/rba_AdcDs_Dump.txt", $CollectDumpData_s);

    #push information to port module
    Push2Port(\%ecucConfig_h,$MachineData_ph);
  }
  else
  {
    conf_process::Log("No rba_AdcDs configuration present.");
  }
}

#######################################################################################################################
##################################################  Generate methods ##################################################
#######################################################################################################################
sub GenerateConfigData
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucGeneral_ph                  = $_[1];
  my $ecucFilter_ph                   = $_[2];
  my $MachineData_ph                  = $_[3];
  my $AdcDs_GlobRegValues_s             = '';
  my %AdcDs_PostBuildCfg_h;
  my $FormatText='%-8s';

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
    # reset counter
    my $NumHwUnitUsed=0;

    # create parameters for HW Unit
    my $AdcDs_NumToUnit_s = "";

    # extract suffix from post build version for name build in configuration
    my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

    # loop over all HwUnits
    foreach my $AdcDs_HwUnitNumber_s (sort(keys(%{$ecucConfig_ph->{'HwUnitByNumber'}})))
    {
      #check if this HwUnit is available in this PbVar
      if (exists $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDs_HwUnitNumber_s}{$PbVar})
      {
        #get name
        my $AdcDs_HwUnitName_s =  $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDs_HwUnitNumber_s}{$PbVar}{'rba_AdcDsShortName'};
        #store number in list
        $AdcDs_NumToUnit_s .= sprintf ("    0x%lx,",$AdcDs_HwUnitNumber_s);
        $AdcDs_NumToUnit_s .= sprintf ("     /* $FormatText */ \n",$AdcDs_HwUnitName_s);

        #increment counter
        $NumHwUnitUsed++;
      }
    }

    #store max number for future use
    $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwUnitsUsed'} = $NumHwUnitUsed;

    $AdcDs_NumToUnit_s = "#define AdcDs_NumHwUnitUsed$PbVarSuffix_s ($NumHwUnitUsed)\n";

    $AdcDs_PostBuildCfg_h{$PbVar} .= "$AdcDs_NumToUnit_s\n";

    # add HwConfig constants
    $AdcDs_PostBuildCfg_h{$PbVar} .= GenerateHwConfType($ecucConfig_ph, $PbVar, $ecucFilter_ph, $MachineData_ph, $PbVarSuffix_s);

  }

  return (%AdcDs_PostBuildCfg_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateHwConfType: Creates a string with the AdcDs_Cfg_UnitConfigType constants
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Active post build variant [IN]
# $_[2]: filter definitions [IN]
# $_[3]: the machine type [IN]
# $_[4]: the suffix belonging to post build variant
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHwConfType
{
  my $ecucConfig_ph                   = $_[0];
  my $PbVar                           = $_[1];
  my $ecucFilter_ph                   = $_[2];
  my $MachineData_ph                  = $_[3];
  my $PbVarSuffix                     = $_[4];
  my $nameAction_s                    = (caller(1))[3] . "->" . (caller(0))[3];

  my $HwConfTypeName_s;
  my $AdcDs_HwConfType_s                = '';
  my $AdcDs_HwConfTypeSum_s             = '';


  #create Name for constant
  my $HwConfTypeSumName_s = "rba_AdcDs_Cfg_Unit" . "$PbVarSuffix" . "_ast";

  #add header line
  $AdcDs_HwConfTypeSum_s .= '#define RBA_ADCDS_START_SECTION_CONST_32' . "\n";
  $AdcDs_HwConfTypeSum_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";
  $AdcDs_HwConfTypeSum_s .= "static const rba_AdcDs_Cfg_Unit_tst " . "$HwConfTypeSumName_s" . "[] =\n\{\n";

  # loop over all HwUnits
  foreach my $AdcDs_HwUnitNumber_s (sort(keys(%{$ecucConfig_ph->{'HwUnitByNumber'}})))
  {
    my $AdcDs_NotificationExtDec_s ='';
    if (exists ($ecucConfig_ph->{'HwUnitByNumber'}{$AdcDs_HwUnitNumber_s}{$PbVar}))
    {
      #get name
      my $AdcDs_HwUnitName_s = $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDs_HwUnitNumber_s}{'rba_AdcDsShortName'};
      my $HwConfTypeNum = $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDs_HwUnitNumber_s}{$PbVar}{'rba_AdcDsConfigNumber'};

      #create Name for constant
      $HwConfTypeName_s = "rba_AdcDs_Cfg_Unit_" . "$AdcDs_HwUnitName_s" . "$PbVarSuffix" . "_st";

      #store name for future use
      $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'HwConfTypeName'} = $HwConfTypeName_s;

      #add header line
      $AdcDs_HwConfType_s .= "#define " . "$HwConfTypeName_s" . " \\\n\{ \\\n";

      # add HW unit ID
      my $HwNumPhys_s = GetHwUnitId($ecucConfig_ph, $AdcDs_HwUnitName_s, $PbVar);
      $AdcDs_HwConfType_s .= CreateLine(1, 'RBA_ADCDS_HW_UNIT_'.$HwNumPhys_s . ",", "HW unit ID" , " \\");

      # add Bit mask for channels
      my $AdcDs_MuxChannels_hex = sprintf ("0x%02x",$ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsMuxChannelsUsed'});
      $AdcDs_HwConfType_s .= CreateLine(1, $AdcDs_MuxChannels_hex . ",", "Bit mask of the used input channels for this unit" , " \\");

      # add Bit mask for bias
      my $AdcDs_BiasChannels_hex = sprintf ("0x%02x", $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsBiasChannels'});
      $AdcDs_HwConfType_s .= CreateLine(1, $AdcDs_BiasChannels_hex . ",", "Bit mask of the biased input channels for this unit" , " \\");

      # add input type
      $AdcDs_HwConfType_s .= CreateLine(1, $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsInputType'} . ",", "input type" , " \\");

      # add input reference
      my $AdcDs_RefVoltage_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsInputReference'};
      if ( ($AdcDs_RefVoltage_s eq 'RBA_ADCDS_REFERENCE_VCM_2V0') && ($MachineData_ph->{'Machine_Name'} eq 'JDP'))
      {
        conf_process::Exit(
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   Input reference setting of Unit $AdcDs_HwUnitName_s not vaild for JDP!!\n" .
          "#\n" .
          "#   Reference setting: $AdcDs_RefVoltage_s\n" .
          "#   PB-Var: $PbVar\n" .
          "#\n");
      }
      $AdcDs_HwConfType_s .= CreateLine(1, $AdcDs_RefVoltage_s . ",", "input reference for single ended signals" , " \\");

      # IFX: input reference (common mode voltage) must match between unit pairs
      if ($MachineData_ph->{'Machine_Name'} eq 'IFX')
      {
        my $checkUnit_s = (($HwNumPhys_s & 0x01) > 0) ? $HwNumPhys_s - 1 : $HwNumPhys_s + 1;
        if (exists $ecucConfig_ph->{'HwConf'}{'HwPhys2CoMoVo'}{$PbVar}{$checkUnit_s})
        {
          if (($AdcDs_RefVoltage_s eq 'RBA_ADCDS_REFERENCE_VCM') ||
              ($ecucConfig_ph->{'HwConf'}{'HwPhys2CoMoVo'}{$PbVar}{$checkUnit_s} eq 'RBA_ADCDS_REFERENCE_VCM'))
          {
            if ($ecucConfig_ph->{'HwConf'}{'HwPhys2CoMoVo'}{$PbVar}{$checkUnit_s} ne $AdcDs_RefVoltage_s)
            {
              conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Input reference setting (common mode voltage) of HW units must match by pairs\n" .
                "#   if one of the units is configured to 2.5V.\n" .
                "#\n" .
                "#   Reference setting AdcDs_$HwNumPhys_s: $AdcDs_RefVoltage_s\n" .
                "#   Reference setting AdcDs_$checkUnit_s: $ecucConfig_ph->{'HwConf'}{'HwPhys2CoMoVo'}{$PbVar}{$checkUnit_s}\n" .
                "#   PB-Var: $PbVar\n" .
                "#\n");
            }
          }
        }
        $ecucConfig_ph->{'HwConf'}{'HwPhys2CoMoVo'}{$PbVar}{$HwNumPhys_s} = $AdcDs_RefVoltage_s;
      }

      # add modulator clock divider
      my $AdcDs_Osr_s;
      my $AdcDs_FilterName_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsFilterSet'};
      if ($MachineData_ph->{'Machine_Name'} eq 'JDP')
      {
          $AdcDs_Osr_s = $ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'Ifx_OutputSampleRateSetting'};
      }
      else
      {
          $AdcDs_Osr_s = $ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'Ifx_OutputSampleRateSetting'};
      }
      my $AdcDs_ModClock_s = $MachineData_ph->{'OutputSampleRateSelect'}{$AdcDs_Osr_s}{'ModClk'};
      $AdcDs_HwConfType_s .= CreateLine(1, $AdcDs_ModClock_s . ",", "modulator clock divider" , " \\");

      # add automatic synchronous start
      my $AdcDs_AutoSyncStart_s;
      $AdcDs_AutoSyncStart_s = uc $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsAutoSyncStart'};
      # replace FALSE/TRUE with 0x00/0x01
      $AdcDs_AutoSyncStart_s =~ s/FALSE/0x00u/;
      $AdcDs_AutoSyncStart_s =~ s/TRUE/0x01u/;
      $AdcDs_HwConfType_s .= CreateLine(1, $AdcDs_AutoSyncStart_s . ",", "automatic synchronous start" , " \\");

      # add gain
      $AdcDs_HwConfType_s .= CreateLine(1, 'RBA_ADCDS_' . $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsGainFactor'} . ",", "gain" , " \\");

      # add default channel
      $AdcDs_HwConfType_s .= CreateLine(1, $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsDefaultChannel'} . ",", "default channel" , " \\");

      # add filter setting
      $AdcDs_HwConfType_s .= CreateLine(1, '&' . $ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'ConfigName'} . ",", "filter settings for the Comb/FIR filter" , " \\");

      # add buffer mode
      $AdcDs_HwConfType_s .= CreateLine(1, $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsVoltageResultBufferMode'} . ",", "buffer mode" , " \\");

      # add gate line
      $AdcDs_HwConfType_s .= CreateLine(1, $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsGateLine'} . ",", "gate line for generation of service requests" , " \\");

      # add gate level
      $AdcDs_HwConfType_s .= CreateLine(1, $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsGateLevel'} . ",", "gate level for generation of service requests" , " \\");

      # add number of counts
      $AdcDs_HwConfType_s .= CreateLine(1, $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsEventCount'} . ",", "number of counts between SRN event triggers" , " \\");

      # add output mode
      $AdcDs_HwConfType_s .= CreateLine(1, $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsOutputMode'} . ",", "trigger and DMA output mode" , " \\");

      # add Gtm Tim info
      my $AdcDs_GtmName_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsGtmName'};
      if(!defined $AdcDs_GtmName_s)
      {
          $AdcDs_GtmName_s = 'RBA_GTM_NUM_TIMIDS_E';
      }
      $AdcDs_HwConfType_s .= CreateLine(1, $AdcDs_GtmName_s . ",", "GTM TIM resource (unit & channel)" , " \\");

      # add Gtm DMA
      my $AdcDs_GtmDma_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsGtmDma'};
      if(!defined $AdcDs_GtmDma_s)
      {
          $AdcDs_GtmDma_s = 'RBA_DMA_NUM_IDS_E';
      }
      $AdcDs_HwConfType_s .= CreateLine(1, $AdcDs_GtmDma_s . ",", "DMA resource (unit & channel) for GTM result" , " \\");

      # add AdcDs DMA
      $AdcDs_HwConfType_s .= CreateLine(1, $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsDmaName'} . ",", "DMA resource (unit & channel) for Adc-DS result" , " \\");

      # add callback
      my $AdcDs_Callback_s =  $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsNotification'};
      if (defined $AdcDs_Callback_s)
      {
          $AdcDs_HwConfType_s .= CreateLine(1, '&' . "$AdcDs_Callback_s" . ",", "Callback function" , " \\");
      }
      else
      {
          $AdcDs_HwConfType_s .= CreateLine(1, 'NULL_PTR' . ",", "Callback function" , " \\");
      }
      # add calibration mode
      $AdcDs_HwConfType_s .= CreateLine(1, "$ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsCalibrationMode'},", "Calibration mode" , " \\");

      #add end line
      $AdcDs_HwConfType_s .= "\}\n";

      #add extern declaration for callback if necessary
      $AdcDs_HwConfType_s .= "$AdcDs_NotificationExtDec_s\n";

      # add name to sum string
      $AdcDs_HwConfTypeSum_s .= "    $HwConfTypeName_s" . ",\n";

      # store HWConfig according to physical Id to reference later
      $ecucConfig_ph->{'HwConf'}{'HwPhys2Conf'}{$PbVar}{$HwNumPhys_s} = $HwConfTypeNum;
      $ecucConfig_ph->{'HwConf'}{'HwPhys2Shortname'}{$PbVar}{$HwNumPhys_s} = $AdcDs_HwUnitName_s;
      $ecucConfig_ph->{'HwConf'}{'Shortname2Conf'}{$PbVar}{$AdcDs_HwUnitName_s} = $HwConfTypeNum;

    }
  }

  #store name for future use
  $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwConfTypeSumName'} = $HwConfTypeSumName_s;

  #add end line
  $AdcDs_HwConfTypeSum_s .= "\};\n";
  $AdcDs_HwConfTypeSum_s .= '#define RBA_ADCDS_STOP_SECTION_CONST_32' . "\n";
  $AdcDs_HwConfTypeSum_s .= '#include "rba_AdcDs_MemMap.h"' . "\n\n";

  $AdcDs_HwConfType_s .= "$AdcDs_HwConfTypeSum_s";

  return ($AdcDs_HwConfType_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateAdcDsConfigType: Creates a string with the AdcDs_ConfigType constants
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Reference to (already prepared) filter data [IN]
# $_[2]: Hash with machine specific data
# $_[3]: Reference to (already prepared) general settings [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateAdcDsConfigType
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucFilter_ph                   = $_[1];
  my $MachineData_ph                  = $_[2];
  my $ecucGeneral_ph                  = $_[3];

  # set start text
  my $AdcDs_ConfigTypeDefinition_s = join("\n",
                      '//***************************************************************************************************',
                      '//! \brief Definitions of rba_AdcDs_ConfigType for each post build variant',
                      '//***************************************************************************************************',
                      "\n");

  my $AdcDs_ConfigTypeDeclaration_s = join("\n",
                      '//***************************************************************************************************',
                      '//! \brief Declarations of rba_AdcDs_ConfigType for each post build variant',
                      '//***************************************************************************************************',
                      "\n");

  # get all postbuild variant names
  # -> the returned list of postbuild variant names is already sorted
  my @PbVarNames_a = @{GetPbCfgNames($ecucConfig_ph)};

  # create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
  if (scalar(@PbVarNames_a) > 1)
  {
    $AdcDs_ConfigTypeDeclaration_s .= join("", map(CreateDefine("rba_AdcDs_Config" . ExtractPostBuildName($_), $_), @PbVarNames_a)) . "\n";
  }
  else
  {
    # special treatment in case only one PB variant is present
    $AdcDs_ConfigTypeDeclaration_s .= CreateDefine("rba_AdcDs_Config", $PbVarNames_a[0]) . "\n";
  }

  $AdcDs_ConfigTypeDefinition_s .= '#define RBA_ADCDS_START_SECTION_CONST_32' . "\n";
  $AdcDs_ConfigTypeDefinition_s .= '#include "rba_AdcDs_MemMap.h"' . "\n\n";

  $AdcDs_ConfigTypeDeclaration_s .= '#define RBA_ADCDS_START_SECTION_CONST_32' . "\n";
  $AdcDs_ConfigTypeDeclaration_s .= '#include "rba_AdcDs_MemMap.h"' . "\n\n";

  # loop over all postbuild variants
  foreach my $PbVar (@PbVarNames_a)
  {
    # get number of HwUnits in this post build variant
    my $NumHwUnit_s = $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwUnitsUsed'};

    # add start line
    $AdcDs_ConfigTypeDefinition_s .= "const rba_AdcDs_ConfigType " . "$PbVar" . " =\n\{\n";

    # add global config pointer
    $AdcDs_ConfigTypeDefinition_s .= CreateLine(1, "&rba_AdcDs_Cfg_Global_st,", "global config" , "");

    # add pointer to Hw config
    $AdcDs_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwConfTypeSumName'},", "HW config" , "");

    # add pointer to result buffer table
    $AdcDs_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'ResultTableName'},", "result buffer table" , "");

    # add number of Hw configs
    $AdcDs_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'UsedHwUnits'}{$PbVar},", "number of used HW units" , "");

    # add index tables
    $AdcDs_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'UnitRefTableName'},", "index table" , "");

    # add workaround table for JDP
    if ($MachineData_ph->{'Machine_Name'} eq 'JDP')
    {
        if (   ($ecucConfig_ph->{'Gating'}{'used'} eq 'TRUE')
            && ($ecucGeneral_ph->{'rba_AdcDsWorkaroundJdpCut1Gating'} == 1))
        {
          $AdcDs_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'Gating'}{'Names'}{$PbVar},", "workaround table" , "");
        }
        else
        {
          $AdcDs_ConfigTypeDefinition_s .= CreateLine(1, "NULL_PTR,", "workaround table" , "");
        }
    }

    #add end line
    $AdcDs_ConfigTypeDefinition_s .= "\};\n\n";

    # create declaration string
    $AdcDs_ConfigTypeDeclaration_s .= "extern const rba_AdcDs_ConfigType " . "$PbVar".";\n";
  }

  $AdcDs_ConfigTypeDeclaration_s .= "\n// Filter settings\n";

  # loop over all filter settings
  foreach my $FilterName_s (sort(keys %{$ecucFilter_ph->{'Filters'}}))
  {
    $AdcDs_ConfigTypeDeclaration_s .= "extern const rba_AdcDs_FilterParameters_tst " . $ecucFilter_ph->{'Filters'}{$FilterName_s}{'ConfigName'} . ";\n";
  }

  $AdcDs_ConfigTypeDefinition_s .= "\n" . '#define RBA_ADCDS_STOP_SECTION_CONST_32' . "\n";
  $AdcDs_ConfigTypeDefinition_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";

  $AdcDs_ConfigTypeDeclaration_s .= "\n" . '#define RBA_ADCDS_STOP_SECTION_CONST_32' . "\n";
  $AdcDs_ConfigTypeDeclaration_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";

  return ($AdcDs_ConfigTypeDeclaration_s, $AdcDs_ConfigTypeDefinition_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCallbackList: Creates a string with the necessary extern declaration for the callback functions
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCallbackList
{
  my $ecucConfig_ph                   = $_[0];
  my $AdcDs_NotificationList_s = '';

  #set start text
  if (exists $ecucConfig_ph->{'Callbacks'})
  {
      $AdcDs_NotificationList_s = '/* Declaration of callback functions. */' . "\n";
      $AdcDs_NotificationList_s .= '/* MR12 RULE 8.5 VIOLATION: Callback functions declared for exclusive use inside this file. */' . "\n";

      # loop over all callback functions
      foreach my $CallbackName_s (sort(keys %{$ecucConfig_ph->{'Callbacks'}}))
      {
        $AdcDs_NotificationList_s .= 'extern void ' . "$CallbackName_s" . '(void);' . "\n";
      }
  }


  return ($AdcDs_NotificationList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateWorkaroundTable: Creates a table for the JDP cut1 workaround
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateWorkaroundTable
{
  my $ecucConfig_ph                   = $_[0];
  my $MachineData_ph                  = $_[1];
  my $AdcDs_WorkaroundTable_s = '';

  #set start text
  if ($ecucConfig_ph->{'Gating'}{'used'} eq 'TRUE')
  {
    $AdcDs_WorkaroundTable_s = '/* DMA reference list for JDP cut1 workaround */' . "\n";
    $AdcDs_WorkaroundTable_s .= '#define RBA_ADCDS_START_SECTION_CONST_8' . "\n";
    $AdcDs_WorkaroundTable_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";

    # loop over all postbuild variants
    foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
    {
        # create hash to store DMA values
        my %AdcDs_Workaround_h;

        # extract suffix from post build version for name build in configuration
        my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

        #create Name of workaround tables
        my $AdcDs_WorkaroundTableName_s = 'rba_AdcDsJdp_DmaForGating' . $PbVarSuffix_s . '_ast';

        #store name for future use
        $ecucConfig_ph->{'Gating'}{'Names'}{$PbVar} = $AdcDs_WorkaroundTableName_s;

        #set start string
        $AdcDs_WorkaroundTable_s .= 'static const rba_AdcDsJdp_DmaForGating_tst ' . $AdcDs_WorkaroundTableName_s . '[RBA_ADCDS_HW_UNIT_MAX] =' . "\n";
        $AdcDs_WorkaroundTable_s .= '{' . "\n";

        # loop over all HW units
        foreach my $AdcDs_HwUnitName_s (sort(keys(%{$ecucConfig_ph->{'HwUnits'}})))
        {
            #check if HwUnit is present in this PB var
            if (exists $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar})
            {

                #check if gate line is used
                if ($ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsGateLine'} ne 'RBA_ADCDS_GATE_OFF')
                {
                    # get Unit number
                    my $AdcDs_HwUnitNum_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsHwUnitId'};
                    $AdcDs_HwUnitNum_s =~s/AdcDs_(\d+)/$1/;

                    if (exists $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsDmaName'})
                    {
                        #get ^DMA Name
                        my $AdcDs_DmaName_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsDmaName'};

                        #store name in hash
                        $AdcDs_Workaround_h{$AdcDs_HwUnitNum_s} = $AdcDs_DmaName_s;
                    }
                }
            }
        }

        # create table for workarounds, one entry for each unit
        my $AdcDsNumHwUnits_s = $MachineData_ph->{'UnitNumber'};
        for (my $cnt=0; $cnt < $AdcDsNumHwUnits_s; $cnt++)
        {
            if (defined $AdcDs_Workaround_h{$cnt})
            {
                #create entry for DMA
                $AdcDs_WorkaroundTable_s .= sprintf"    {%35s,%35s,%35s}, /* HW-Unit" . "$cnt */\n", '(uint8)' . $AdcDs_Workaround_h{$cnt} . '_WA1', '(uint8)' . $AdcDs_Workaround_h{$cnt} . '_WA2', '(uint8)' . $AdcDs_Workaround_h{$cnt} . '_WA3';
            }
            else
            {
                #create empty line
                $AdcDs_WorkaroundTable_s .= sprintf"    {%35s,%35s,%35s}, /* HW-Unit" . "$cnt */\n",0,0,0;
            }
        }

        #set end string
        $AdcDs_WorkaroundTable_s .= '};' . "\n";
    }
    $AdcDs_WorkaroundTable_s .= '#define RBA_ADCDS_STOP_SECTION_CONST_8' . "\n";
    $AdcDs_WorkaroundTable_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";
  }
  return ($AdcDs_WorkaroundTable_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateSignalList: Create defines for signal names
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateSignalList
{
  my $ecucConfig_ph                   = $_[0];

  my $AdcDs_SignalList_s                = '';

  # set start string
  $AdcDs_SignalList_s = '// The enumerated name list of all signals.'. "\n";
  $AdcDs_SignalList_s .= 'typedef enum'. "\n";
  $AdcDs_SignalList_s .= '{'. "\n";

  #loop over all signals
  foreach my $AdcDs_Signal_s (sort(keys(%{$ecucConfig_ph->{'Signals'}})))
  {
    $AdcDs_SignalList_s .= "    rba_AdcDs_$AdcDs_Signal_s,\n";
  }
  $AdcDs_SignalList_s .= '    RBA_ADCDS_CFG_LAST_SIGNAL_NUMBER'. "\n";
  $AdcDs_SignalList_s .= '} AdcDs_Cfg_SignalNumber_ten;'. "\n";

  return ($AdcDs_SignalList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateSignalReferenceTable: Create hash with signal index to physical HwUnit and channel number
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateSignalReferenceTable
{
  my $ecucConfig_ph                   = $_[0];
  my $AdcDs_SignalRefTable_s          = '';

  # set start string
  $AdcDs_SignalRefTable_s = '// Resolve the unit and channel from the signal offset.' . "\n";

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
      #create and store name
      my $AdcDs_SignalRefTableName_s = "rba_AdcDs_SignalIndex_$PbVar" . "_pcst";
      $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'SignalRefTableName'} = $AdcDs_SignalRefTableName_s;

      $AdcDs_SignalRefTable_s .= "static const rba_AdcDs_Cfg_SignalEntry_tst $AdcDs_SignalRefTableName_s" . "[RBA_ADCDS_CFG_LAST_SIGNAL_NUMBER] =\n";
      $AdcDs_SignalRefTable_s .= "{\n";

      #loop over all signals
      foreach my $AdcDs_Signal_s (sort(keys(%{$ecucConfig_ph->{'Signals'}})))
      {
          if (exists  $ecucConfig_ph->{'Signals'}{$AdcDs_Signal_s}{$PbVar})
          {
              my $AdcDsHwUnitName_s = $ecucConfig_ph->{'Signals'}{$AdcDs_Signal_s}{$PbVar}{'rba_AdcDsSignal_UnitName'};
              my $AdcDsHwUnitNumber_s = GetHwUnitId($ecucConfig_ph, $AdcDsHwUnitName_s, $PbVar);
              my $AdcDsChannel_s = $ecucConfig_ph->{'Signals'}{$AdcDs_Signal_s}{$PbVar}{'rba_AdcDsSignal_MuxChannel'};

              $AdcDs_SignalRefTable_s .= sprintf"    {%35s,%35s}, /* $AdcDsHwUnitName_s / $AdcDs_Signal_s */\n",'RBA_ADCDS_HW_UNIT_'.$AdcDsHwUnitNumber_s,$AdcDsChannel_s;
          }
          else
          {
              #index not used in this postbuild variant
              $AdcDs_SignalRefTable_s .= sprintf"    {%35s,%35s}, /* unused - $AdcDs_Signal_s */\n",'RBA_ADCDS_HW_INVALID_UNIT','(rba_AdcDs_MuxChannel_ten)0xFF';
          }
      }
      #add end string
      $AdcDs_SignalRefTable_s .= "};\n";

  }

  return ($AdcDs_SignalRefTable_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateHwUnitList: Create hash with HwUnit number and HwUnit name
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHwUnitList
{
  my $ecucConfig_ph                   = $_[0];
  my $AdcDs_HwUnitList_s              = '';
  my $AdcDs_HwUnitListStartVal_s      = ' = 0';
  my $AdcDs_HwUnitListFirstUnit_s     = 'RBA_ADCDS_CFG_LAST_UNIT_NUMBER';

  # set start string
  $AdcDs_HwUnitList_s = '// The enumerated name list of all units.'. "\n";
  $AdcDs_HwUnitList_s .= 'typedef enum'. "\n";
  $AdcDs_HwUnitList_s .= '{'. "\n";

  #loop over all units
  foreach my $AdcDs_HwUnitNum_s (sort(keys(%{$ecucConfig_ph->{'HwUnitByNumber'}})))
  {
    my $AdcDs_HwUnit_s = $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDs_HwUnitNum_s}{'rba_AdcDsShortName'};
    my $AdcDs_NamingStyle_s = $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDs_HwUnitNum_s}{'rba_AdcDsUseAutosarName'};
    #check if old naming style shall be used
    if ( ($AdcDs_NamingStyle_s eq 'true') || ($AdcDs_NamingStyle_s eq '1') )
    {
        $AdcDs_HwUnitList_s .= "    rba_AdcDs_$AdcDs_HwUnit_s".$AdcDs_HwUnitListStartVal_s.",\n";
        if ($AdcDs_HwUnitListStartVal_s eq ' = 0')
        {
            $AdcDs_HwUnitListFirstUnit_s = "rba_AdcDs_$AdcDs_HwUnit_s";
        }
    }
    else
    {
        $AdcDs_HwUnitList_s .= "    $AdcDs_HwUnit_s".$AdcDs_HwUnitListStartVal_s.",\n";
        if ($AdcDs_HwUnitListStartVal_s eq ' = 0')
        {
            $AdcDs_HwUnitListFirstUnit_s = "$AdcDs_HwUnit_s";
        }
    }
    $AdcDs_HwUnitListStartVal_s = '';
  }
  $AdcDs_HwUnitList_s .= '    RBA_ADCDS_CFG_LAST_UNIT_NUMBER'.$AdcDs_HwUnitListStartVal_s."\n";
  $AdcDs_HwUnitList_s .= '} rba_AdcDs_Cfg_UnitNumber_ten;'. "\n";

  # create a define with configured first unit
  $AdcDs_HwUnitList_s .= CreateDefine("RBA_ADCDS_CFG_RBA_ADCDSHWUNIT_FIRST_UNIT", $AdcDs_HwUnitListFirstUnit_s);

  return ($AdcDs_HwUnitList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateResultBufferSizes: Create string with all buffer lengths for the result buffers
#
# Parameters:
# $_[0]: Reference to (already prepared) result buffer data [IN]
# $_[1]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateResultBufferSizes
{
  my $ecucBuffer_ph                  = $_[0];
  my $ecucConfig_ph                  = $_[1];
  my $AdcDs_ResultBufferSizeList_s;
  my %AdcDs_BufferSize_h;

  # set start string
  $AdcDs_ResultBufferSizeList_s  = '// The buffer sizes for all result buffers.' . "\n";

  #my $CollectDumpData_s = "$ecucBuffer_ph:\n";
  #$CollectDumpData_s .= Dumper(\$ecucBuffer_ph);
  #conf_process::GenerateFile("d:/tmp/rba_AdcDs_Dump.txt", $CollectDumpData_s);

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
    # loop over all buffer names
    foreach my $BufferName_s (sort(keys(%{$ecucBuffer_ph->{'BufferLength'}{'HWUnits'}})))
    {
      if (exists $AdcDs_BufferSize_h{$BufferName_s})
      {
        # Check if buffer exists
        unless (exists $ecucBuffer_ph->{'BufferLength'}{'HWUnits'}{$BufferName_s}{$PbVar})
        {
          conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() .":\n" .
            "#\n" .
            "# AdcDs buffer $BufferName_s must exist in every PB variant!\n" .
            "#\n" .
            "#   Buffer name: $BufferName_s\n" .
            "#   Missed in PB-Var: $PbVar\n" .
            "#\n");
        }

        # Check for equal size
        if ($AdcDs_BufferSize_h{$BufferName_s} != $ecucBuffer_ph->{'BufferLength'}{'HWUnits'}{$BufferName_s}{$PbVar})
        {
          conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() .":\n" .
            "#\n" .
            "# The DMA buffer length differs in different post build variants!\n" .
            "#\n" .
            "#   Buffer name: $BufferName_s\n" .
            "#   First detected length: $AdcDs_BufferSize_h{$BufferName_s}\n" .
            "#   Length in $PbVar: $ecucBuffer_ph->{'BufferLength'}{'HWUnits'}{$BufferName_s}{$PbVar}\n" .
            "#\n");
        }
      }
      else
      {
        $AdcDs_BufferSize_h{$BufferName_s} = $ecucBuffer_ph->{'BufferLength'}{'HWUnits'}{$BufferName_s}{$PbVar};
      }
    }
  }

  # write all names to definitions
  foreach my $AdcDsHwUnitName_s (sort(keys %AdcDs_BufferSize_h))
  {
    # generate entry in uppercase letters
    $AdcDs_ResultBufferSizeList_s .= CreateDefine("RBA_ADCDS_CFG_". uc $AdcDsHwUnitName_s . "_SIZE", $AdcDs_BufferSize_h{$AdcDsHwUnitName_s});
  }

  return ($AdcDs_ResultBufferSizeList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateResultBufferMaxSamples: Create string with maximum buffer samples for the result buffers
#
# Parameters:
# $_[0]: Reference to (already prepared) result buffer data [IN]
# $_[1]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateResultBufferMaxSamples
{
  my $ecucBuffer_ph                  = $_[0];
  my $ecucConfig_ph                  = $_[1];
  my $AdcDs_MaxEventCountList_s;
  my %AdcDs_EventCount_h;

  # set start string
  $AdcDs_MaxEventCountList_s  = '// The number of samples before callback activation.' . "\n";

  # loop over all buffer names
  foreach my $BufferName_s (sort(keys(%{$ecucBuffer_ph->{'EventCount'}{'HWUnits'}})))
  {
    # loop over all postbuild variants
    foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
    {
      my $eventCount_s = $ecucBuffer_ph->{'EventCount'}{'HWUnits'}{$BufferName_s}{$PbVar};
      my $bufferLength_s = $ecucBuffer_ph->{'BufferLength'}{'HWUnits'}{$BufferName_s}{$PbVar};

      if ((defined $eventCount_s) && ($eventCount_s > 0))
      {
        # check for correct size
        if ($ecucBuffer_ph->{'EventCount'}{'HWUnits'}{$BufferName_s}{$PbVar} > $ecucBuffer_ph->{'BufferLength'}{'HWUnits'}{$BufferName_s}{$PbVar})
        {
          conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() .":\n" .
            "#\n" .
            "# The number of conversions before callback must not exceed buffer size!\n" .
            "#\n" .
            "#   Buffer name: $BufferName_s\n" .
            "#   Number of conversions before callback: $ecucBuffer_ph->{'EventCount'}{'HWUnits'}{$BufferName_s}{$PbVar}\n" .
            "#   Length of result buffer: $ecucBuffer_ph->{'BufferLength'}{'HWUnits'}{$BufferName_s}{$PbVar}\n" .
            "#   PB-Var: $PbVar\n" .
            "#\n");
        }
        else
        {
          if ((!exists $AdcDs_EventCount_h{$BufferName_s}) || ($AdcDs_EventCount_h{$BufferName_s} < $eventCount_s))
          {
            $AdcDs_EventCount_h{$BufferName_s} = $eventCount_s;
          }
        }
      }
      elsif ((!exists $AdcDs_EventCount_h{$BufferName_s}) || ($AdcDs_EventCount_h{$BufferName_s} < $bufferLength_s))
      {
        $AdcDs_EventCount_h{$BufferName_s} = $bufferLength_s;
      }
    }
  }

  # write all names to definitions
  foreach my $AdcDsHwUnitName_s (sort(keys %AdcDs_EventCount_h))
  {
    # generate entry in uppercase letters
    $AdcDs_MaxEventCountList_s .= CreateDefine("RBA_ADCDS_CFG_". uc $AdcDsHwUnitName_s . "_SAMPLES", $AdcDs_EventCount_h{$AdcDsHwUnitName_s});
  }

  return ($AdcDs_MaxEventCountList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateHwUnitReferenceList: Create hash with HwUnit index to physical HwUnit number
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHwUnitReferenceList
{
  my $ecucConfig_ph                   = $_[0];
  my $AdcDs_HwUnitRefTable_s          = '';

  # set start string
  $AdcDs_HwUnitRefTable_s = '// Resolve the unit index from the name offset.' . "\n";
  $AdcDs_HwUnitRefTable_s .= '#define RBA_ADCDS_START_SECTION_CONST_8' . "\n";
  $AdcDs_HwUnitRefTable_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
      # extract suffix from post build version for name build in configuration
      my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

      #create and store name
      my $AdcDs_HwUnitRefTableName_s = "rba_AdcDs_UnitIndex$PbVarSuffix_s" . "_cu8";
      $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'UnitRefTableName'} = $AdcDs_HwUnitRefTableName_s;

      $AdcDs_HwUnitRefTable_s .= "static const uint8 $AdcDs_HwUnitRefTableName_s" . "[RBA_ADCDS_CFG_LAST_UNIT_NUMBER] =\n";
      $AdcDs_HwUnitRefTable_s .= "{\n";

      foreach my $AdcDs_HwUnitNum_s (sort(keys(%{$ecucConfig_ph->{'HwUnitByNumber'}})))
      {
          if (exists  $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDs_HwUnitNum_s}{$PbVar})
          {
              my $AdcDsHwUnitName_s = $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDs_HwUnitNum_s}{'rba_AdcDsShortName'};
              my $AdcDsHwUnitConfNum_s = $ecucConfig_ph->{'HwConf'}{'Shortname2Conf'}{$PbVar}{$AdcDsHwUnitName_s};

              $AdcDs_HwUnitRefTable_s .= sprintf"    %4s, /* $AdcDsHwUnitName_s */\n",$AdcDsHwUnitConfNum_s;
          }
          else
          {
              #index not used in this postbuild variant
              $AdcDs_HwUnitRefTable_s .= sprintf"    %4s, /* unused */\n",'0xFF';
          }
      }
      #add end string
      $AdcDs_HwUnitRefTable_s .= "};\n";
  }
  $AdcDs_HwUnitRefTable_s .= '#define RBA_ADCDS_STOP_SECTION_CONST_8' . "\n";
  $AdcDs_HwUnitRefTable_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";

  return ($AdcDs_HwUnitRefTable_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateIncludeList: Create string with all necessary header includes for the result buffers
#
# Parameters:
# $_[0]: Reference to (already prepared) buffer data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateIncludeList
{
  my $ecucBuffer_h                   = $_[0];

  # set start string
  my $AdcDs_IncludeList_s = "/* includes for result buffers */\n";
  my $DummyBufferNeeded_s = 'No';

  #loop over all units
  foreach my $AdcDs_HeaderName_s (sort(keys(%{$ecucBuffer_h->{'HeaderNames'}})))
  {
    #only create include if dummy memory is not used
    if ($AdcDs_HeaderName_s ne "DummyMemoryCreatedByRbaAdcDs_DoNotUse")
    {
        $AdcDs_IncludeList_s .= '#include "' . $AdcDs_HeaderName_s . '"' . "\n";
    }
    else
    {
        #set marker that dummy buffer declaration is needed
        $DummyBufferNeeded_s = 'Yes';
    }
  }

  if ($DummyBufferNeeded_s eq 'Yes')
  {
    #dummy buffer declaration needed -> MemLay macros required
    $AdcDs_IncludeList_s .= '#include "rba_MemLay.h"' . "\n";
  }
  return ($AdcDs_IncludeList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateResultBufferTable: Create string with all necessary header includes for the result buffers
#
# Parameters:
# $_[0]: Reference to (already prepared) buffer data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateResultBufferTable
{
  my $ecucBuffer_ph                  = $_[0];
  my $ecucConfig_ph                  = $_[1];
  my $AdcDs_ResultBufferTable_s;
  my $AdcDs_ResultBufferTable_Pb_s;

  # set start string
  $AdcDs_ResultBufferTable_s  = '// The overview to all result buffers.' . "\n";
  $AdcDs_ResultBufferTable_s .= '#define RBA_ADCDS_START_SECTION_CONST_32' . "\n";
  $AdcDs_ResultBufferTable_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";
  $AdcDs_ResultBufferTable_s .= sprintf"%9s, %15s, \{ %35s, %35s, \},\n",'// hwUnit','bufferSize_u32','adcValue_puo','gtmValue_puo';
  $AdcDs_ResultBufferTable_s .= '//------------------------------------------------------------------------------------------------------------------' . "\n";

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
    # Get number of Unit names
    my $AdcDs_NumUnits_s = $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwUnitsUsed'};

    # extract suffix from post build version for name build in configuration
    my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

    #set and store result buffer name
    my $AdcDs_ResultBufferTable_Name_s = 'rba_AdcDs_Cfg_ResultBufferTable' . "$PbVarSuffix_s" . "_ast";
    $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'ResultTableName'} = $AdcDs_ResultBufferTable_Name_s;
    $ecucBuffer_ph->{'ResultTableName'}{$PbVar} = $AdcDs_ResultBufferTable_Name_s;

    # set start string
    $AdcDs_ResultBufferTable_Pb_s = 'static const rba_AdcDs_ResultEntry_tst ' . $AdcDs_ResultBufferTable_Name_s ."[$AdcDs_NumUnits_s] =" . "\n" .
                                    '{' . "\n";

    # loop over all HwUnits
    foreach my $AdcDsHwUnitNumber_s (sort(keys(%{$ecucConfig_ph->{'HwUnitByNumber'}})))
    {
      if (exists $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDsHwUnitNumber_s}{$PbVar})
      {
          # get HwUnitName
          my $AdcDs_PhysHwUnit_s = $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDsHwUnitNumber_s}{$PbVar}{'rba_AdcDsHwUnitId'};
          $AdcDs_PhysHwUnit_s =~s/AdcDs_(\d+)/$1/;
          my $AdcDsHwUnitName_s = $ecucConfig_ph->{'HwUnitByNumber'}{$AdcDsHwUnitNumber_s}{'rba_AdcDsShortName'};
          my $AdcDs_BufferLength_s = $ecucBuffer_ph->{'BufferLength'}{'HWUnits'}{$AdcDsHwUnitName_s}{$PbVar};
          my $AdcDs_VoltBufferName_s = $ecucBuffer_ph->{'HWUnits'}{$AdcDsHwUnitName_s}{$PbVar}{'Volt'};

          #get GTM buffer name
          my $AdcDs_GtmBufferName_s = 'NULL_PTR';
          if (exists $ecucBuffer_ph->{'HWUnits'} {$AdcDsHwUnitName_s}{$PbVar}{'Gtm'})
          {
              $AdcDs_GtmBufferName_s = $ecucBuffer_ph->{'HWUnits'} {$AdcDsHwUnitName_s}{$PbVar}{'Gtm'};
          }

          #generate entry
          $AdcDs_ResultBufferTable_Pb_s .= sprintf"    {%4s, %15s, \{ %35s, %35s, \}, }, /* $AdcDsHwUnitName_s */\n",$AdcDs_PhysHwUnit_s,$AdcDs_BufferLength_s,$AdcDs_VoltBufferName_s,$AdcDs_GtmBufferName_s;
      }
    }
    $AdcDs_ResultBufferTable_Pb_s .= '};' . "\n";
    $AdcDs_ResultBufferTable_s .= $AdcDs_ResultBufferTable_Pb_s;
  }
  $AdcDs_ResultBufferTable_s .= '#define RBA_ADCDS_STOP_SECTION_CONST_32' . "\n";
  $AdcDs_ResultBufferTable_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";
  return ($AdcDs_ResultBufferTable_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateResultBufferDeclaration: Create string with declaration of dummy result buffers within AdcDs
#
# Parameters:
# $_[0]: Reference to (already prepared) buffer data [IN]
# $_[1]: Reference to (already prepared) configuration data [IN]
# $_[2]: Hash with machine specific data
#----------------------------------------------------------------------------------------------------------------------
sub GenerateResultBufferDeclaration
{
  my $ecucBuffer_ph                  = $_[0];
  my $ecucConfig_ph                  = $_[1];
  my $MachineData_ph                 = $_[2];
  my $AdcDs_ResultBuffer_s = '';
  my $MemLayArea_s = 'RBA_MEMLAY_USE_SYSRAM_A';

  # The memory allocation SYSRAM is not available for IFX (AMU is located there)
  if ($MachineData_ph->{'Machine_Name'} eq 'IFX')
  {
     $MemLayArea_s = 'RBA_MEMLAY_USE_RAM0_A';
  }

  #check if dummy buffer declaration is requested
  if (exists $ecucBuffer_ph->{'HeaderNames'}{'DummyMemoryCreatedByRbaAdcDs_DoNotUse'})
  {
    # set start string
    $AdcDs_ResultBuffer_s  = '// Dummy declaration for result buffers.' . "\n";
    $AdcDs_ResultBuffer_s  .= '// Do not use for series production!' . "\n";

    $AdcDs_ResultBuffer_s  .= '//#define RBA_ADCDS_START_SECTION_DMA_DESTINATION_BUFFER' . "\n";
    $AdcDs_ResultBuffer_s  .= '//#include "rba_AdcDs_MemMap.h"' . "\n";

    # loop over all buffer names
    foreach my $BufferName_s (sort(keys(%{$ecucBuffer_ph->{'HeaderNames'}{'DummyMemoryCreatedByRbaAdcDs_DoNotUse'}{'BufferNames'}})))
    {
      my $BufferLength_s;
      # loop over all postbuild variants
      foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
      {
          if (exists $ecucBuffer_ph->{'HeaderNames'}{'DummyMemoryCreatedByRbaAdcDs_DoNotUse'}{'BufferNames'}{$BufferName_s}{$PbVar})
          {
              #get buffer length
              if (!defined $BufferLength_s)
              { # buffer length not defined yet -> first pbvar using this buffer
                  $BufferLength_s = $ecucBuffer_ph->{'HeaderNames'}{'DummyMemoryCreatedByRbaAdcDs_DoNotUse'}{'BufferNames'}{$BufferName_s}{$PbVar};
              }
              elsif ($BufferLength_s ne $ecucBuffer_ph->{'HeaderNames'}{'DummyMemoryCreatedByRbaAdcDs_DoNotUse'}{'BufferNames'}{$BufferName_s}{$PbVar})
              {
                  conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() .":\n" .
                    "#\n" .
                    "# Must not have same buffer name with different length in different post build variants!!\n" .
                    "#\n" .
                    "#   Buffer name: $BufferName_s\n" .
                    "#   Lenghth1: $BufferLength_s\n" .
                    "#   Lenghth2: $ecucBuffer_ph->{'HeaderNames'}{'DummyMemoryCreatedByRbaAdcDs_DoNotUse'}{'BufferNames'}{$BufferName_s}{$PbVar}\n" .
                    "#\n");
              }

          }
      }
      if (defined $BufferLength_s)
      {
          #get buffer type
          my $BufferType_s = $ecucBuffer_ph->{'BufferNames'}{$BufferName_s}{'Type'};

          #create buffer declaration depending on type
          if ($BufferType_s eq 'Volt')
          {
              $AdcDs_ResultBuffer_s  .= $MemLayArea_s . 2 * $BufferLength_s .'(static rba_AdcDs_AdcValue_tuo, ' . $BufferName_s . '[' . $BufferLength_s . "]);\n";
          }
          else
          { # Gtm buffer
              $AdcDs_ResultBuffer_s  .= $MemLayArea_s . 4 * $BufferLength_s .'(static rba_AdcDs_GtmValue_tuo, ' . $BufferName_s . '[' . $BufferLength_s . "]);\n";
          }

      }
    }
    $AdcDs_ResultBuffer_s .= '//#define RBA_ADCDS_STOP_SECTION_DMA_DESTINATION_BUFFER' . "\n";
    $AdcDs_ResultBuffer_s .= '//#include "rba_AdcDs_MemMap.h"' . "\n";
    $AdcDs_ResultBuffer_s .= "\n";

  }
  return ($AdcDs_ResultBuffer_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateFilterType: Create string with all necessary filter definitions
#
# Parameters:
# $_[0]: Reference to (already prepared) buffer data [IN]
# $_[1]: the machine type [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateFilterType
{
  my $ecucFilter_ph                  = $_[0];
  my $MachineData_ph                 = $_[1];
  my $AdcDs_Filter_s;


  # set start string
  $AdcDs_Filter_s  = '// Filter data.' . "\n";
  $AdcDs_Filter_s .= '//------------------------------------------------------------------------------------------------------------------' . "\n";
  $AdcDs_Filter_s .= "#define RBA_ADCDS_START_SECTION_CONST_32\n";
  $AdcDs_Filter_s .= "#include \"rba_AdcDs_MemMap.h\"\n";

  # loop over all filters
  foreach my $AdcDs_FilterName_s (sort(keys(%{$ecucFilter_ph->{'Filters'}})))
  {
    #create name and store for future use
    my $AdcDsFilterParamName_s = 'rba_AdcDs_Filter_' . $AdcDs_FilterName_s. '_cst';
    $ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'ConfigName'} = $AdcDsFilterParamName_s;

    #add start string
    $AdcDs_Filter_s .= 'const rba_AdcDs_FilterParameters_tst ' . "$AdcDsFilterParamName_s =" . "\n";
    $AdcDs_Filter_s .= "{" . "\n";

    if ($MachineData_ph->{'Machine_Name'} eq 'IFX')
    {
        # add decimation/oversampling rate
        my $AdcDs_OsrReq_s = $ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'Ifx_OutputSampleRateSetting'};
        $AdcDs_Filter_s .= CreateLine(1, "$MachineData_ph->{'OutputSampleRateSelect'}{$AdcDs_OsrReq_s}{'DecRate'}" . ",", "decimation rate / oversampling rate" , "");

        # add FIR filter setting
        $AdcDs_Filter_s .= CreateLine(1, 'RBA_ADCDSIFX_FIR_' . "$ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'Ifx_FirFilterSetting'}" . ",", "FIR filter settings" , "");

        # add  COMB filter setting
        $AdcDs_Filter_s .= CreateLine(1, 'RBA_ADCDSIFX_COMB_' . "$ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'Ifx_CombFilterSetting'}" . ",", "COMB filter setting" , "");

        # add FIR shift setting
        $AdcDs_Filter_s .= CreateLine(1, "$ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'Ifx_FirDataShifter'}" . ",", "FIR shift setting" , "");

        # add COMB shift setting
        $AdcDs_Filter_s .= CreateLine(1, "$ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'Ifx_CombDataShifter'}" . ",", "COMB shift setting" , "");
    }
    else
    {
        # add decimation/oversampling rate
        my $AdcDs_OsrReq_s = $ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s}{'Jdp_OutputSampleRateSetting'};
        $AdcDs_Filter_s .= CreateLine(1, "$MachineData_ph->{'OutputSampleRateSelect'}{$AdcDs_OsrReq_s}{'DecRate'}" . ",", "decimation rate / oversampling rate" , "");

        # add FIR filter setting
        $AdcDs_Filter_s .= CreateLine(1, '0' . ",", "FIR filter settings" , "");

        # add  COMB filter setting
        $AdcDs_Filter_s .= CreateLine(1, '0' . ",", "COMB filter setting" , "");

        # add FIR shift setting
        $AdcDs_Filter_s .= CreateLine(1, '0' . ",", "FIR shift setting" , "");

        # add COMB shift setting
        $AdcDs_Filter_s .= CreateLine(1, '0' . ",", "COMB shift setting" , "");
    }

    $AdcDs_Filter_s .= "};" . "\n";
    $AdcDs_Filter_s .= "#define RBA_ADCDS_STOP_SECTION_CONST_32\n";
    $AdcDs_Filter_s .= "#include \"rba_AdcDs_MemMap.h\"\n";

  }
  return ($AdcDs_Filter_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GetBufferInfo: Create hash with the DMA buffer information
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetBufferInfo
{
  my $ecucConfig_ph                    = $_[0];
  my $nameAction_s                     = (caller(1))[3] . "->" . (caller(0))[3];
  my %AdcDsBuffer_h;

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
    # loop over all HwUnits
    foreach my $AdcDs_HwUnitName_s (sort(keys(%{$ecucConfig_ph->{'HwUnits'}})))
    {
        #check if this HwUnit is available in this PbVar
        if (exists $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar})
        {
            #get info for voltage buffer
            my $AdcDs_VoltageResultBuffer_s =  $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsVoltageResultBufferName'};
            my $AdcDs_VoltageResultBufferHeader_s =  $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsVoltageResultBufferHeaderName'};
            my $AdcDs_VoltageResultBufferLength_s =  $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsVoltageResultBufferLength'};
            my $AdcDs_VoltageResultEventCount_s =  $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsEventCount'};

            if (defined $AdcDs_VoltageResultBuffer_s)
            {
                if (!defined $AdcDs_VoltageResultBufferHeader_s)
                {
                    conf_process::Exit(
                      "#\n" .
                      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                      "#\n" .
                      "#   Buffer defined but according header is missing!!\n" .
                      "#\n" .
                      "#   Buffer name: $AdcDs_VoltageResultBuffer_s\n" .
                      "#   PB-Var: $PbVar\n" .
                      "#\n");
                }
                elsif (!defined $AdcDs_VoltageResultBufferLength_s)
                {
                    conf_process::Exit(
                      "#\n" .
                      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                      "#\n" .
                      "#   Buffer defined but according length is missing!!\n" .
                      "#\n" .
                      "#   Buffer name: $AdcDs_VoltageResultBuffer_s\n" .
                      "#   PB-Var: $PbVar\n" .
                      "#\n");
                }
                else
                {
                    #check if valid buffer is already used
                    if ($AdcDs_VoltageResultBuffer_s ne "NULL_PTR")
                    {
                        if (exists $AdcDsBuffer_h{'BufferNames'}{$AdcDs_VoltageResultBuffer_s}{'PbVar'}{$PbVar})
                        {
                          conf_process::Exit(
                            "#\n" .
                            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                            "#\n" .
                            "#   Buffer $AdcDs_VoltageResultBuffer_s already used!!\n" .
                            "#\n" .
                            "#   first use: $AdcDsBuffer_h{'BufferNames'}{$AdcDs_VoltageResultBuffer_s}{'PbVar'}{$PbVar}\n" .
                            "#   second use: $AdcDs_HwUnitName_s\n" .
                            "#   PB-Var: $PbVar\n" .
                            "#\n");
                        }
                    }

                    #check for maximum size
                    if ($ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsVoltageResultBufferMode'} eq 'RBA_ADCDS_BUFFER_MODE_CIRCULAR')
                    {
                        if ($AdcDs_VoltageResultBufferLength_s > 8192)
                        {
                          conf_process::Exit(
                            "#\n" .
                            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                            "#\n" .
                            "#   Maximum of buffer length exceeded!\n" .
                            "#\n" .
                            "#   Buffer name: $AdcDs_VoltageResultBuffer_s\n" .
                            "#   Length     : $AdcDs_VoltageResultBufferLength_s\n" .
                            "#   Max. length: 8192\n" .
                            "#   PB-Var     : $PbVar\n" .
                            "#\n");
                        }
                    }
                    else
                    {
                        if ($AdcDs_VoltageResultBufferLength_s > 16383)
                        {
                          conf_process::Exit(
                            "#\n" .
                            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                            "#\n" .
                            "#   Maximum of buffer length exceeded!\n" .
                            "#\n" .
                            "#   Buffer name: $AdcDs_VoltageResultBuffer_s\n" .
                            "#   Length     : $AdcDs_VoltageResultBufferLength_s\n" .
                            "#   Max. length: 16383\n" .
                            "#   PB-Var     : $PbVar\n" .
                            "#\n");
                        }
                    }

                    #store info
                    $AdcDsBuffer_h{'HWUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'Volt'} = $AdcDs_VoltageResultBuffer_s;
                    $AdcDsBuffer_h{'BufferNames'}{$AdcDs_VoltageResultBuffer_s}{'PbVar'}{$PbVar} = $AdcDs_HwUnitName_s;
                    $AdcDsBuffer_h{'BufferNames'}{$AdcDs_VoltageResultBuffer_s}{'Type'} = 'Volt';
                    $AdcDsBuffer_h{'HeaderNames'}{$AdcDs_VoltageResultBufferHeader_s}{'BufferNames'}{$AdcDs_VoltageResultBuffer_s}{$PbVar} = $AdcDs_VoltageResultBufferLength_s;
                    $AdcDsBuffer_h{'BufferLength'}{'HWUnits'}{$AdcDs_HwUnitName_s}{$PbVar} = $AdcDs_VoltageResultBufferLength_s;
                    $AdcDsBuffer_h{'EventCount'}{'HWUnits'}{$AdcDs_HwUnitName_s}{$PbVar} = $AdcDs_VoltageResultEventCount_s;
                }

                #get info for Gtm buffer
                my $AdcDs_GtmResultBuffer_s =  $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsGtmResultBufferName'};
                my $AdcDs_GtmResultBufferHeader_s =  $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsGtmResultBufferHeaderName'};
                my $AdcDs_GtmResultBufferLength_s =  $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsGtmResultBufferLength'};

                if (defined $AdcDs_GtmResultBuffer_s)
                {
                    if (!defined $AdcDs_GtmResultBufferHeader_s)
                    {
                        conf_process::Exit(
                          "#\n" .
                          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                          "#\n" .
                          "#   Buffer defined but according header is missing!!\n" .
                          "#\n" .
                          "#   Buffer name: $AdcDs_GtmResultBuffer_s\n" .
                          "#   PB-Var: $PbVar\n" .
                          "#\n");
                    }
                    elsif (!defined $AdcDs_GtmResultBufferLength_s)
                    {
                        conf_process::Exit(
                          "#\n" .
                          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                          "#\n" .
                          "#   Buffer defined but according lenghth is missing!!\n" .
                          "#\n" .
                          "#   Buffer name: $AdcDs_GtmResultBuffer_s\n" .
                          "#   PB-Var: $PbVar\n" .
                          "#\n");
                    }
                    else
                    {
                        #check if buffer is already used
                        if (exists $AdcDsBuffer_h{'BufferNames'}{$AdcDs_GtmResultBuffer_s}{'PbVar'}{$PbVar})
                        {
                            conf_process::Exit(
                              "#\n" .
                              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                              "#\n" .
                              "#   Buffer $AdcDs_GtmResultBuffer_s already used!!\n" .
                              "#\n" .
                              "#   first use: $AdcDsBuffer_h{'BufferNames'}{$AdcDs_GtmResultBuffer_s}{'PbVar'}{$PbVar}\n" .
                              "#   second use: $AdcDs_HwUnitName_s\n" .
                              "#   PB-Var: $PbVar\n" .
                              "#\n");
                        }

                        #check for maximum size
                        if ($ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsVoltageResultBufferMode'} eq 'RBA_ADCDS_BUFFER_MODE_CIRCULAR')
                        {
                            if ($AdcDs_GtmResultBufferLength_s > 256)
                            {
                              conf_process::Exit(
                                "#\n" .
                                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                "#\n" .
                                "#   Maximum of buffer length in conjunction with TIM capturing exceeded!\n" .
                                "#\n" .
                                "#   Buffer names: $AdcDs_GtmResultBuffer_s, $AdcDs_VoltageResultBuffer_s\n" .
                                "#   Length      : $AdcDs_GtmResultBufferLength_s\n" .
                                "#   Max. length : 256\n" .
                                "#   PB-Var      : $PbVar\n" .
                                "#\n");
                            }
                        }
                        else
                        {
                            if ($AdcDs_GtmResultBufferLength_s > 511)
                            {
                              conf_process::Exit(
                                "#\n" .
                                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                "#\n" .
                                "#   Maximum of buffer length in conjunction with TIM capturing exceeded!\n" .
                                "#\n" .
                                "#   Buffer names: $AdcDs_GtmResultBuffer_s, $AdcDs_VoltageResultBuffer_s\n" .
                                "#   Length      : $AdcDs_GtmResultBufferLength_s\n" .
                                "#   Max. length : 511\n" .
                                "#   PB-Var      : $PbVar\n" .
                                "#\n");
                            }
                        }

                        #store info
                        $AdcDsBuffer_h{'HWUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'Gtm'} = $AdcDs_GtmResultBuffer_s;
                        $AdcDsBuffer_h{'BufferNames'}{$AdcDs_GtmResultBuffer_s}{'PbVar'}{$PbVar} = $AdcDs_HwUnitName_s;
                        $AdcDsBuffer_h{'BufferNames'}{$AdcDs_GtmResultBuffer_s}{'Type'} = 'Gtm';
                        $AdcDsBuffer_h{'HeaderNames'}{$AdcDs_GtmResultBufferHeader_s}{'BufferNames'}{$AdcDs_GtmResultBuffer_s}{$PbVar} = $AdcDs_GtmResultBufferLength_s;

                        #check if buffer length is identical
                        if ($AdcDs_VoltageResultBufferLength_s ne $AdcDs_GtmResultBufferLength_s)
                        {
                            conf_process::Exit(
                              "#\n" .
                              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                              "#\n" .
                              "#   Buffer length for HwUnit $AdcDs_HwUnitName_s not identical!!\n" .
                              "#\n" .
                              "#   Voltage buffer: $AdcDs_VoltageResultBufferLength_s\n" .
                              "#   Gtm buffer: $AdcDs_GtmResultBufferLength_s\n" .
                              "#   PB-Var: $PbVar\n" .
                              "#\n");
                        }
                    }
                }
            }

        }
    }
  }
  return %AdcDsBuffer_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateGlobalConfig: Create the global config type
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateGlobalConfig
{
  my $ecucGeneral_ph                  = $_[0];
  my $MachineData_ph                  = $_[1];
  my $FrqIn_s                         = $_[2];

  my $AdcDs_GlobalConfig_s                = '';

  # set start string
  $AdcDs_GlobalConfig_s = join("\n",
              '// Global settings for all ADCDS.',
              '#define RBA_ADCDS_START_SECTION_CONST_32',
              '#include "rba_AdcDs_MemMap.h"',
              'static const rba_AdcDs_Cfg_Global_tst rba_AdcDs_Cfg_Global_st =',
              '{',
              '' # to get the last line feed
             );

  if ($MachineData_ph->{'Machine_Name'} eq 'IFX')
  {
    $AdcDs_GlobalConfig_s .= '    RBA_ADCDSIFX_CLOCK_FLEXRAY' . "\n";
  }
  else
  {
    $AdcDs_GlobalConfig_s .= "    ($MachineData_ph->{'FrequencytoClockSetting'}{$FrqIn_s}" . 'uL - 1uL)' . "\n";
  }

  # add end string
  $AdcDs_GlobalConfig_s .= '};' . "\n";
  $AdcDs_GlobalConfig_s .= '#define RBA_ADCDS_STOP_SECTION_CONST_32' . "\n";
  $AdcDs_GlobalConfig_s .= '#include "rba_AdcDs_MemMap.h"' . "\n";

  return ($AdcDs_GlobalConfig_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated c-file [IN]
# $_[2]: Destination directory for the generated h-file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgC
{
  my $dirSource_s                      = $_[0];
  my $dirCFiles_s                      = $_[1];
  my $AdcDs_ConfigTypeDefinition_s     = $_[2];
  my $AdcDs_GlobalConfig_s             = $_[3];
  my $AdcDs_PostBuildCfg_ph            = $_[4];
  my $AdcDs_IncludeList_s              = $_[5];
  my $AdcDs_ResultBuffer_s             = $_[6];
  my $AdcDs_ResultBufferTable_s        = $_[7];
  my $AdcDs_HwUnitRefList_s            = $_[8];
  my $AdcDs_Filter_s                   = $_[9];
  my $AdcDs_NotificationList_s         = $_[10];
  my $AdcDs_SignalRefTable_s           = $_[11];
  my $AdcDs_WorkaroundTable_s          = $_[12];
  my $nameTemplateFile_s               = 'rba_AdcDs_PBCfg.ct';
  my $nameGenFile_s                    = 'rba_AdcDs_PBCfg.c';
  my $contentsGenFile_s                = '';
  my $nameAction_s                     = (caller(1))[3] . "->" . (caller(0))[3];

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  #create single string out of different post build variants
  my $AdcDs_PostBuildCfg_s = "";

  if (defined $AdcDs_PostBuildCfg_ph)
  {
    foreach my $AdcDs_PostBuildVar_s (sort(keys(%{$AdcDs_PostBuildCfg_ph})))
    {
      $AdcDs_PostBuildCfg_s .= $AdcDs_PostBuildCfg_ph->{$AdcDs_PostBuildVar_s};
    }
  }

  open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
    # Read entire file at once
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);
  # Insert includes into template
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_INCLUDE\/>/$AdcDs_IncludeList_s/;

  # Insert extern declarations into template
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_NOTIFICATION\/>/$AdcDs_NotificationList_s/;

  # Insert the constants into template
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_FILTERS\/>/$AdcDs_Filter_s/;

  # Insert the global configuration into template
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_GLOBALS\/>/$AdcDs_GlobalConfig_s/;

  # Insert the result buffer table and dummy buffer declaration if necessary
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_BUFFER_TABLE\/>/$AdcDs_ResultBuffer_s$AdcDs_ResultBufferTable_s/;

  # Insert the signal reference table
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_SIGNAL_REF_TABLE\/>/$AdcDs_SignalRefTable_s/;

  # Insert the HW reference table
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_HW_REF_TABLE\/>/$AdcDs_HwUnitRefList_s/;

  # Insert the generated configuration into template
  #and add workaround table
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_POSTBUILD_ARRAYS\/>/$AdcDs_PostBuildCfg_s$AdcDs_WorkaroundTable_s/;

  $contentsGenFile_s =~ s/<\/RBA_ADCDS_PBCONFIG_CONTAINER\/>/$AdcDs_ConfigTypeDefinition_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirCFiles_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GetNumOfPbCfg: Returns the number of all configured PostBuild datasets
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetNumOfPbCfg
{
  my $ecucConfig_ph = $_[0];
  my $FoundPbCfg = $ecucConfig_ph->{'PostBuildNum'};

  return $FoundPbCfg;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPbCfgNames: Returns a sorted array of all known PostBuild names
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetPbCfgNames
{
  my $ecucConfig_ph = $_[0];

  return [sort(keys(%{$ecucConfig_ph->{'PostBuildNames'}}))];
}

#----------------------------------------------------------------------------------------------------------------------
# ExtractPostBuildName: Extracts the individual name from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: post build dataset name [IN]
#
# Example:
# Input:   "rba_AdcDsConfigSet_4cyl" or "rba_AdcDsConfigSet"
# Returns: The name suffix or "" if name is correct, otherwise conf process exits.
#----------------------------------------------------------------------------------------------------------------------
sub ExtractPostBuildName
{
  my $DataSetName_s  = $_[0];
  my $PBName;

  if ($DataSetName_s =~ /^rba_AdcDsConfigSet$/)
  {
      $PBName = "";
  }
  elsif ($DataSetName_s =~ /^rba_AdcDsConfigSet(_.+)$/)
  {
      $PBName = $1;
  }
  else
  {
      conf_process::Exit( "ERROR: $DataSetName_s is not a valid PostBuild configuration name!\n".
                          "Valid names are: rba_AdcDsConfigSet or rba_AdcDsConfigSet_<PostbuildName>");
  }

  return $PBName;
}

#----------------------------------------------------------------------------------------------------------------------
# GetHwUnitId: Returns the Id of a given HwUnit
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
# $_[1]: HwUnit name
# $_[2]: active post build variant
#----------------------------------------------------------------------------------------------------------------------
sub GetHwUnitId
{
  my $ecucConfig_ph         = $_[0];
  my $AdcDs_HwUnitName_s    = $_[1];
  my $ecucPbCfg_ShortName_s = $_[2];

  # get HwUnit Id
  my $AdcDs_HwUnitNum_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsHwUnitId'};
  $AdcDs_HwUnitNum_s =~ s/(\D+)_(\d+)/$2/; # extract number

  return $AdcDs_HwUnitNum_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
  # Store supplied information
  my $dirSource_s                    = $_[0];
  my $dirDestination_s               = $_[1];
  my $ecucGeneral_ph                 = $_[2];
  my $ecucConfig_ph                  = $_[3];
  my $MachineData_ph                 = $_[4];
  my $AdcDs_SignalList_s             = $_[5];
  my $AdcDs_HwUnitList_s             = $_[6];
  my $AdcDs_ConfigList_s             = $_[7];
  my $AdcDs_ConfigTypeDeclaration_s  = $_[8];
  my $FrqIn_s                        = $_[9];
  my $AdcDs_ResultBufferSizes_s      = $_[10];
  my $AdcDs_ResultBufferMaxSamples_s = $_[11];
  my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];
  my $nameTemplateFile_s             = 'rba_AdcDs_Cfg.ht';
  my $nameGenFile_s                  = 'rba_AdcDs_Cfg.h';
  my $contentsGenFile_s              = '';
  my $AdcDs_GeneralDefines_s         = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
  # Read entire file at once
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  # create file content if a configuration is present
  if (   (defined $ecucGeneral_ph)
      && (defined $ecucConfig_ph->{'PostBuildNum'})
      && ($ecucConfig_ph->{'PostBuildNum'} > 0))
  {
    # add Header
    $AdcDs_GeneralDefines_s = join("\n",
                '//***************************************************************************************************',
                '//! \brief rba_AdcDsGeneral',
                '//***************************************************************************************************',
                "\n",
                '' # to get the last line feed
                );
    # Fill out the rba_AdcDs_General setting
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_MODULE_ACTIVE", 'STD_ON');
    $AdcDs_GeneralDefines_s .= "\n";
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_CHECK_AUTOSAR_VERSION", 'STD_OFF');
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_DEV_ERROR_DETECT", (($ecucGeneral_ph->{'rba_AdcDsDevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_VERSION_INFO_API", (($ecucGeneral_ph->{'rba_AdcDsVersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT", ($ecucConfig_ph->{'StartupCalibration'}));
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_CALIBRATION_RUNTIME", ($ecucConfig_ph->{'OnlineCalibration'}));
    if ($MachineData_ph->{'Machine_Name'} eq 'JDP')
    {
        $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_GATING_ACTIVE", (($ecucConfig_ph->{'Gating'}{'used'} eq 'TRUE') ? 'STD_ON' : 'STD_OFF'));
    }
    $AdcDs_GeneralDefines_s .= "\n";
    $AdcDs_GeneralDefines_s .= '// Internal system clock' . "\n";
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ", "$FrqIn_s"."uL"." / 1000000uL");
    $AdcDs_GeneralDefines_s .= "\n";
    $AdcDs_GeneralDefines_s .= $AdcDs_ResultBufferSizes_s;
    $AdcDs_GeneralDefines_s .= "\n";
    $AdcDs_GeneralDefines_s .= $AdcDs_ResultBufferMaxSamples_s;
    $AdcDs_GeneralDefines_s .= "\n";

  }
  else
  {
    # add Header
    $AdcDs_GeneralDefines_s = join("\n",
                '//***************************************************************************************************',
                '//! \brief rba_AdcDsGeneral',
                '//***************************************************************************************************',
                "\n",
                '' # to get the last line feed
                );
    # Fill out the rba_AdcDs_General setting
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_MODULE_ACTIVE", 'STD_OFF');
    $AdcDs_GeneralDefines_s .= "\n";
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_CHECK_AUTOSAR_VERSION", 'STD_OFF');
    # Catch not allowed API calls in Det.
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_DEV_ERROR_DETECT", 'STD_OFF');
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_VERSION_INFO_API", 'STD_OFF');
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_CALIBRATION_AFTER_INIT", 'STD_OFF');
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_CALIBRATION_RUNTIME", 'STD_OFF');
    if ($MachineData_ph->{'Machine_Name'} eq 'JDP')
    {
        $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_GATING_ACTIVE", 'STD_OFF');
    }
    $AdcDs_GeneralDefines_s .= "\n";
    $AdcDs_GeneralDefines_s .= '// Internal system clock' . "\n";
    $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDS_CFG_SYSTEM_CLOCK_MHZ", "$FrqIn_s"."uL"." / 1000000uL");
    $AdcDs_GeneralDefines_s .= "\n";

    # Create empty lists
    $AdcDs_SignalList_s = join("\n",
              "// The enumerated name list for empty signals.",
              "typedef enum",
              "{",
              "    RBA_ADCDS_CFG_LAST_SIGNAL_NUMBER",
              "} AdcDs_Cfg_SignalNumber_ten;",
              "\n",
              '' # to get the last line feed
              );
    $AdcDs_HwUnitList_s = join("\n",
              "// The enumerated name list for empty units.",
              "typedef enum",
              "{",
              "    RBA_ADCDS_CFG_LAST_UNIT_NUMBER",
              "} rba_AdcDs_Cfg_UnitNumber_ten;",
              "\n",
              '' # to get the last line feed
              );
  }

  # Implement workaround for JDP
  if ($MachineData_ph->{'Machine_Name'} eq 'JDP')
  {
      $AdcDs_GeneralDefines_s .= '///////////////////////////////////////////////////////////////////////////////' . "\n";
      $AdcDs_GeneralDefines_s .= '// WORKAROUNDs for cut1/cut2 devices:' . "\n";
      $AdcDs_GeneralDefines_s .= '// If JDP cut1 compatible gating workaround is used this macro is STD_ON' . "\n";
      if (defined $ecucGeneral_ph->{'rba_AdcDsWorkaroundJdpCut1Gating'})
      {
          $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING", (($ecucGeneral_ph->{'rba_AdcDsWorkaroundJdpCut1Gating'} == 0) ? 'STD_OFF' : 'STD_ON'));
          $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDSJDP_CFG_NUM_INVALID_GATED_SAMPLES", (($ecucGeneral_ph->{'rba_AdcDsWorkaroundJdpCut1Gating'} == 0) ? '2' : '1'));
      }
      else
      {
          $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDSJDP_CFG_WORKAROUND_CUT1_GATING", 'STD_OFF');
          $AdcDs_GeneralDefines_s .= CreateDefine( "RBA_ADCDSJDP_CFG_NUM_INVALID_GATED_SAMPLES", '2');
      }
      $AdcDs_GeneralDefines_s .= '///////////////////////////////////////////////////////////////////////////////' . "\n";
  }

  # list of functions
  my $AdcDs_FunctionList_s = join("\n",
              '//***************************************************************************************************',
              '//! \brief Controller specific function mapping.',
              '//***************************************************************************************************',
              "\n",
              '' # to get the last line feed
              );
  $AdcDs_FunctionList_s .= '/* MR12 RULE 19.7 VIOLATION: Function like macros used for function mapping between different processor types. */' . "\n";
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_InitImpl(ConfigPtr)', ($MachineData_ph->{Init}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_DeInitImpl()', ($MachineData_ph->{DeInit}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_SetInputSignalImpl(Unit, Signal, Ref)', ($MachineData_ph->{SetInputSignal}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_SetModulatorClockDividerImpl(Unit, Divider)', ($MachineData_ph->{SetModulatorClockDivider}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_SetGainImpl(Unit, Gain)', ($MachineData_ph->{SetGain}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_SetMuxChannelImpl(Unit, Channel)', ($MachineData_ph->{SetMuxChannel}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_SetFilterParametersImpl(Unit, FilterPtr)', ($MachineData_ph->{SetFilterParameters}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_EnableUnitImpl(Unit)', ($MachineData_ph->{EnableUnit}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_DisableUnitImpl(Unit)', ($MachineData_ph->{DisableUnit}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_RestartUnitImpl(Unit)', ($MachineData_ph->{RestartUnit}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetDifferentialSignalPolarityImpl(Unit)', ($MachineData_ph->{GetDifferentialSignalPolarity}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetOutputSettlingDelayImpl(Unit)', ($MachineData_ph->{GetOutputSettlingDelay}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetOutputSampleTimeImpl(Unit)', ($MachineData_ph->{GetOutputSampleTime}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetAndResetLastErrorImpl(Unit)', ($MachineData_ph->{GetAndResetLastError}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetWritePointerOffsetImpl(Unit)', ($MachineData_ph->{GetWritePointerOffset}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_StartNewCycleImpl(Unit)', ($MachineData_ph->{StartNewCycle}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_FinalizeLastCycleImpl(Unit)', ($MachineData_ph->{FinalizeLastCycle}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_IsCycleCounterOverflowImpl(Unit)', ($MachineData_ph->{IsCycleCounterOverflow}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_ClearCycleCounterOverflowImpl(Unit)', ($MachineData_ph->{ClearCycleCounterOverflow}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_CalibrateGainAndOffsetImpl(Unit)', ($MachineData_ph->{CalibrateGainAndOffset}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetGainCorrectionFactorImpl(Unit)', ($MachineData_ph->{GetGainCorrectionFactor}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetImprovedGainCorrectionFactorImpl(Unit)', ($MachineData_ph->{GetImprovedGainCorrFactor}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetOffsetCorrectionImpl(Unit)', ($MachineData_ph->{GetOffsetCorrection}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetStateImpl(Unit)', ($MachineData_ph->{GetState}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_GetCalibrationStateImpl(Unit)', ($MachineData_ph->{GetCalibrationState}));
  $AdcDs_FunctionList_s .= CreateDefine( 'rba_AdcDs_InitCheckImpl(ConfigPtr)', ($MachineData_ph->{InitCheck}));

  # Insert the generated configuration into template
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_GENERAL_CONFIG\/>/$AdcDs_GeneralDefines_s/;
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_SIGNAL_DEFINES\/>/$AdcDs_SignalList_s/;
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_UNIT_DEFINES\/>/$AdcDs_HwUnitList_s/;
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_CONFIG_DEFINES\/>/$AdcDs_ConfigList_s/;
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_FUNCTION_DEFINES\/>/$AdcDs_FunctionList_s/;
  $contentsGenFile_s =~ s/<\/RBA_ADCDS_PBCONFIG_CONTAINER\/>/$AdcDs_ConfigTypeDeclaration_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#######################################################################################################################
##################################################  Validate methods ##################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the AdcDsConfigSet configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
  # Store supplied information and declare result hash
  my $ecuc_ph        = $_[0];
  my $MachineData_ph = $_[1];
  my %result_h;
  my $ecucPbCfg_Num_s       = 0;
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];
  my $StartupCalibRequest_s = 'STD_OFF';
  my $OnlineCalibRequest_s = 'STD_OFF';
  # Get config set information from ECUC values
  my $ecucConfigSet_ph = $ecuc_ph->{'rba_AdcDsConfigSet'};

  #set default gating use to false
  $result_h{'Gating'}{'used'} = 'FALSE';


  #Counter for logical number of HWUnit/Signal shortnames within all PbVar
  my $AdcDs_HwUnitNumber_global = 0;
  my $AdcDs_SignalNumber_global = 0;

  my %InputSortPb_h;
  # Loop over all available PostBuild configurations
  foreach my $ecucPostBuildConfig_ph (sort(@{$ecucConfigSet_ph}))
  {
    my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_AdcDsConfigSet__KEY'}{'content'};

    #create hash with name and hash reference to allow useful sort later
    $InputSortPb_h{$ecucPbCfg_ShortName_s} = $ecucPostBuildConfig_ph;
  }

  # Loop over all available PostBuild configurations
  foreach my $ecucPbCfg_ShortName_s (sort(keys(%InputSortPb_h)))
  {
    # get according hash reference
    my $ecucPostBuildConfig_ph = $InputSortPb_h{$ecucPbCfg_ShortName_s};

    # extract post build name
    my $ecucPbCfg_Suffix_s = ExtractPostBuildName($ecucPbCfg_ShortName_s);

    my $ecucPbCfg_FileRef_s   = $ecucPostBuildConfig_ph->{'FileRef'};

    #counter for number of used HwUnits
    my $AdcDs_HwUnitCnt_s=0;

    my %InputSortHwUnit_h;
    # Loop over all available AdcDsHwUnit configurations
    foreach my $ecucAdcDsHwUnit_ph (sort(@{$ecucPostBuildConfig_ph->{'rba_AdcDsHwUnit'}}))
    {
      my $ecucAdcDsHwUnit_ShortName_s = $ecucAdcDsHwUnit_ph->{'rba_AdcDsHwUnit__KEY'}{'content'};

      #create hash with name and hash reference to allow useful sort later
      $InputSortHwUnit_h{$ecucAdcDsHwUnit_ShortName_s} = $ecucAdcDsHwUnit_ph;
    }

    # Loop over all available AdcDsHwUnit configurations
    my $AdcDs_HwUnitNumber;
    foreach my $ecucAdcDsHwUnit_ShortName_s (sort(keys(%InputSortHwUnit_h)))
    {
      # get according hash reference
      my $ecucAdcDsHwUnit_ph = $InputSortHwUnit_h{$ecucAdcDsHwUnit_ShortName_s};

      my $ecucAdcDsHwUnit_Module_s                             = $ecucAdcDsHwUnit_ph->{'Module'};
      my $ecucAdcDsHwUnit_FileRef_s                            = $ecucAdcDsHwUnit_ph->{'FileRef'};
      my $ecucAdcDsHwUnit_AdcDsAutoSyncStart_s                 = $ecucAdcDsHwUnit_ph->{'rba_AdcDsAutoSyncStart'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsCalibrationMode_s               = $ecucAdcDsHwUnit_ph->{'rba_AdcDsCalibrationMode'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsGainFactor_s                    = $ecucAdcDsHwUnit_ph->{'rba_AdcDsGainFactor'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsGateLevel_s                     = $ecucAdcDsHwUnit_ph->{'rba_AdcDsGateLevel'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsGateLine_s                      = $ecucAdcDsHwUnit_ph->{'rba_AdcDsGateLine'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsHwUnitId_s                      = $ecucAdcDsHwUnit_ph->{'rba_AdcDsHwUnitId'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsInputReference_s                = $ecucAdcDsHwUnit_ph->{'rba_AdcDsInputReference'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsInputSignal_s                   = $ecucAdcDsHwUnit_ph->{'rba_AdcDsInputSignal'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsInputType_s                     = $ecucAdcDsHwUnit_ph->{'rba_AdcDsInputType'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsFilterSet_s                     = $ecucAdcDsHwUnit_ph->{'rba_AdcDsFilterSet'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsDmaName_s                       = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputDmaName'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsEventCount_s                    = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputEventCount'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsGtmDma_s                        = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputGtmDma'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsGtmName_s                       = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputGtmName'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsGtmResultBufferHeaderName_s     = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputGtmResultBufferHeaderName'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsGtmResultBufferLength_s         = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputGtmResultBufferLength'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsGtmResultBufferName_s           = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputGtmResultBufferName'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsNotification_s                  = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputNotification'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsOutputMode_s                    = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputMode'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsVoltageResultBufferHeaderName_s = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputVoltageResultBufferHeaderName'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsVoltageResultBufferLength_s     = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputVoltageResultBufferLength'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsVoltageResultBufferName_s       = $ecucAdcDsHwUnit_ph->{'rba_AdcDsOutputVoltageResultBufferName'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsResultBufferMode_s              = $ecucAdcDsHwUnit_ph->{'rba_AdcDsResultBufferMode'}{'content'};
      my $ecucAdcDsHwUnit_AdcDsUseAutosarName_s                = $ecucAdcDsHwUnit_ph->{'rba_AdcDsUseAutosarName'}{'content'};

      # check if Unit Id is already used
      if (exists $result_h{'HwUnitByPhysNum'}{$ecucAdcDsHwUnit_AdcDsHwUnitId_s}{$ecucPbCfg_ShortName_s})
      {
        conf_process::Exit(
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   HW-Unit referenced twice!\n" .
          "#\n" .
          "#   First use: $result_h{'HwUnitByPhysNum'}{$ecucAdcDsHwUnit_AdcDsHwUnitId_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsShortName'}\n" .
          "#   Second use: $ecucAdcDsHwUnit_ShortName_s\n" .
          "#\n");
      }

      #check if HwUnit has already a number assigned
      if (exists $result_h{'HwUnits'}{$ecucAdcDsHwUnit_ShortName_s})
      {
        #get existing number
        $AdcDs_HwUnitNumber = $result_h{'HwUnits'}{$ecucAdcDsHwUnit_ShortName_s}{'rba_AdcDsHwUnit_HwUnitNumber'};
      }
      else
      {
        #new HwUnit
        $AdcDs_HwUnitNumber = $AdcDs_HwUnitNumber_global;
        $AdcDs_HwUnitNumber_global++;

        #store number (post build independent)
        $result_h{'HwUnits'}{$ecucAdcDsHwUnit_ShortName_s}{'rba_AdcDsHwUnit_HwUnitNumber'} = $AdcDs_HwUnitNumber;
      }

      #check gate line
      ($ecucAdcDsHwUnit_AdcDsGateLine_s,
      my $ecucAdcDsHwUnit_AdcDsGateLinePortInfo_s) = CheckGateLine($ecucAdcDsHwUnit_AdcDsGateLine_s,
                                                                   $MachineData_ph,
                                                                   $ecucAdcDsHwUnit_ShortName_s);
      #check if any gate line is used
      if ($ecucAdcDsHwUnit_AdcDsGateLine_s ne 'OFF')
      {
          $result_h{'Gating'}{'used'} = 'TRUE';
      }

      #check if startup calibration is requested
      if ( ($ecucAdcDsHwUnit_AdcDsCalibrationMode_s eq 'RBA_ADCDS_CALIBRATION_INIT')
           || ($ecucAdcDsHwUnit_AdcDsCalibrationMode_s eq 'RBA_ADCDS_CALIBRATION_ALL') )
      {
          $StartupCalibRequest_s = 'STD_ON';
      }

      #check if online calibration is requested
      if ( ($ecucAdcDsHwUnit_AdcDsCalibrationMode_s eq 'RBA_ADCDS_CALIBRATION_TRIGGERED')
           || ($ecucAdcDsHwUnit_AdcDsCalibrationMode_s eq 'RBA_ADCDS_CALIBRATION_ALL') )
      {
          $OnlineCalibRequest_s = 'STD_ON';
      }

      # set number of convertions to default if not defined
      unless (defined $ecucAdcDsHwUnit_AdcDsEventCount_s)
      {
          $ecucAdcDsHwUnit_AdcDsEventCount_s = 0;
      }

      # set naming convertions to default if not defined
      unless (defined $ecucAdcDsHwUnit_AdcDsUseAutosarName_s)
      {
          $ecucAdcDsHwUnit_AdcDsUseAutosarName_s = 0;
      }

      unless (defined $ecucAdcDsHwUnit_AdcDsAutoSyncStart_s)
      {
          $ecucAdcDsHwUnit_AdcDsAutoSyncStart_s = 'false';
      }

      # Add AdcDsHwUnit ShortNames to result hash
      %{$result_h{'HwUnits'}{$ecucAdcDsHwUnit_ShortName_s}{$ecucPbCfg_ShortName_s}}=
      (
        'rba_AdcDsGainFactor'                    => $ecucAdcDsHwUnit_AdcDsGainFactor_s,
        'rba_AdcDsGateLevel'                     => $ecucAdcDsHwUnit_AdcDsGateLevel_s,
        'rba_AdcDsGateLine'                      => $ecucAdcDsHwUnit_AdcDsGateLine_s,
        'rba_AdcDsGateLinePortInfo'              => $ecucAdcDsHwUnit_AdcDsGateLinePortInfo_s,
        'rba_AdcDsHwUnitId'                      => $ecucAdcDsHwUnit_AdcDsHwUnitId_s,
        'rba_AdcDsHwUnitNumber'                  => $AdcDs_HwUnitNumber,
        'rba_AdcDsInputReference'                => $ecucAdcDsHwUnit_AdcDsInputReference_s,
        'rba_AdcDsInputSignal'                   => $ecucAdcDsHwUnit_AdcDsInputSignal_s,
        'rba_AdcDsInputType'                     => $ecucAdcDsHwUnit_AdcDsInputType_s,
        'rba_AdcDsFilterSet'                     => $ecucAdcDsHwUnit_AdcDsFilterSet_s,
        'rba_AdcDsDmaName'                       => $ecucAdcDsHwUnit_AdcDsDmaName_s,
        'rba_AdcDsEventCount'                    => $ecucAdcDsHwUnit_AdcDsEventCount_s,
        'rba_AdcDsGtmDma'                        => $ecucAdcDsHwUnit_AdcDsGtmDma_s,
        'rba_AdcDsGtmName'                       => $ecucAdcDsHwUnit_AdcDsGtmName_s,
        'rba_AdcDsGtmResultBufferHeaderName'     => $ecucAdcDsHwUnit_AdcDsGtmResultBufferHeaderName_s,
        'rba_AdcDsGtmResultBufferLength'         => $ecucAdcDsHwUnit_AdcDsGtmResultBufferLength_s,
        'rba_AdcDsGtmResultBufferName'           => $ecucAdcDsHwUnit_AdcDsGtmResultBufferName_s,
        'rba_AdcDsNotification'                  => $ecucAdcDsHwUnit_AdcDsNotification_s,
        'rba_AdcDsOutputMode'                    => $ecucAdcDsHwUnit_AdcDsOutputMode_s,
        'rba_AdcDsVoltageResultBufferHeaderName' => $ecucAdcDsHwUnit_AdcDsVoltageResultBufferHeaderName_s,
        'rba_AdcDsVoltageResultBufferLength'     => $ecucAdcDsHwUnit_AdcDsVoltageResultBufferLength_s,
        'rba_AdcDsVoltageResultBufferName'       => $ecucAdcDsHwUnit_AdcDsVoltageResultBufferName_s,
        'rba_AdcDsVoltageResultBufferMode'       => $ecucAdcDsHwUnit_AdcDsResultBufferMode_s,
        'rba_AdcDsUseAutosarName'                => $ecucAdcDsHwUnit_AdcDsUseAutosarName_s,
        'rba_AdcDsCalibrationMode'               => $ecucAdcDsHwUnit_AdcDsCalibrationMode_s,
        'rba_AdcDsAutoSyncStart'                 => $ecucAdcDsHwUnit_AdcDsAutoSyncStart_s,
        'PostBuildCfg'                           => $ecucPbCfg_ShortName_s,
        'PostBuildSuffix'                        => $ecucPbCfg_Suffix_s,
        'PbCfg_FileRef'                          => $ecucPbCfg_FileRef_s,
        'rba_AdcDsHwUnit_FileRef'                => $ecucAdcDsHwUnit_FileRef_s,
        'rba_AdcDsHwUnit_Module'                 => $ecucAdcDsHwUnit_Module_s,
        'rba_AdcDsConfigNumber'                  => $AdcDs_HwUnitCnt_s
      );

      # Store hash based on HW Id (physical HW number)
      %{$result_h{'HwUnitByPhysNum'}{$ecucAdcDsHwUnit_AdcDsHwUnitId_s}{$ecucPbCfg_ShortName_s}}=
      (
        'rba_AdcDsShortName'                     => $ecucAdcDsHwUnit_ShortName_s,
        'rba_AdcDsHwUnitNumber'                  => $AdcDs_HwUnitNumber,
        'PostBuildCfg'                           => $ecucPbCfg_ShortName_s,
        'PostBuildSuffix'                        => $ecucPbCfg_Suffix_s,
        'PbCfg_FileRef'                          => $ecucPbCfg_FileRef_s,
        'rba_AdcDsHwUnit_FileRef'                => $ecucAdcDsHwUnit_FileRef_s,
        'rba_AdcDsHwUnit_Module'                 => $ecucAdcDsHwUnit_Module_s,
        'rba_AdcDsConfigNumber'                  => $AdcDs_HwUnitCnt_s
      );

      # Store hash based on HW number (logical number)
      $result_h{'HwUnitByNumber'}{$AdcDs_HwUnitNumber}{'rba_AdcDsShortName'} = $ecucAdcDsHwUnit_ShortName_s;
      $result_h{'HwUnitByNumber'}{$AdcDs_HwUnitNumber}{'rba_AdcDsUseAutosarName'} = $ecucAdcDsHwUnit_AdcDsUseAutosarName_s;
      %{$result_h{'HwUnitByNumber'}{$AdcDs_HwUnitNumber}{$ecucPbCfg_ShortName_s}}=
      (
        'rba_AdcDsShortName'                     => $ecucAdcDsHwUnit_ShortName_s,
        'rba_AdcDsHwUnitId'                      => $ecucAdcDsHwUnit_AdcDsHwUnitId_s,
        'PostBuildCfg'                           => $ecucPbCfg_ShortName_s,
        'PostBuildSuffix'                        => $ecucPbCfg_Suffix_s,
        'PbCfg_FileRef'                          => $ecucPbCfg_FileRef_s,
        'rba_AdcDsHwUnit_FileRef'                => $ecucAdcDsHwUnit_FileRef_s,
        'rba_AdcDsHwUnit_Module'                 => $ecucAdcDsHwUnit_Module_s,
        'rba_AdcDsConfigNumber'                  => $AdcDs_HwUnitCnt_s
      );

      # Store callback functions
      if (defined $ecucAdcDsHwUnit_AdcDsNotification_s)
      {
          $result_h{'Callbacks'}{$ecucAdcDsHwUnit_AdcDsNotification_s}{$ecucPbCfg_ShortName_s} = $ecucAdcDsHwUnit_ShortName_s;
      }

      $AdcDs_HwUnitCnt_s++;
    }
    #store number of used HwUnits
    $result_h{'UsedHwUnits'}{$ecucPbCfg_ShortName_s} = $AdcDs_HwUnitCnt_s;

    my $AdcDs_MuxChannelUse_s = 0;

    my %InputSortSignal_h;
    # Loop over all available signal configurations
    foreach my $ecucAdcDsSignal_ph (sort(@{$ecucPostBuildConfig_ph->{'rba_AdcDsSignal'}}))
    {
      my $ecucAdcDsSignal_ShortName_s = $ecucAdcDsSignal_ph->{'rba_AdcDsSignal__KEY'}{'content'};

      #create hash with name and hash reference to allow useful sort later
      $InputSortSignal_h{$ecucAdcDsSignal_ShortName_s} = $ecucAdcDsSignal_ph;
    }

    # Loop over all available signal configurations
    my $AdcDs_SignalNumber;
    foreach my $ecucAdcDsSignal_ShortName_s (sort(keys(%InputSortSignal_h)))
    {
      # get according hash reference
      my $ecucAdcDsSignal_ph = $InputSortSignal_h{$ecucAdcDsSignal_ShortName_s};
      my $ecucAdcDsSignal_ShortName_s        = $ecucAdcDsSignal_ph->{'rba_AdcDsSignal__KEY'}{'content'};
      my $ecucAdcDsSignal_UnitName_s         = $ecucAdcDsSignal_ph->{'rba_AdcDsUnitName'}{'content'};
      my $ecucAdcDsSignal_MuxChannelId_s     = $ecucAdcDsSignal_ph->{'rba_AdcDsMuxChannelId'}{'content'};
      my $ecucAdcDsSignal_BiasChannel_s      = $ecucAdcDsSignal_ph->{'rba_AdcDsBiasChannel'}{'content'};
      my $ecucAdcDsSignal_FileRef_s          = $ecucAdcDsSignal_ph->{'FileRef'};

      #check if signal has already a number assigned
      if (exists $result_h{'Signals'}{$ecucAdcDsSignal_ShortName_s})
      {
        #get existing number
        $AdcDs_SignalNumber = $result_h{'Signals'}{$ecucAdcDsSignal_ShortName_s}{'rba_AdcDsSignal_SignalNumber'};
      }
      else
      {
        #new signal
        $AdcDs_SignalNumber = $AdcDs_SignalNumber_global;
        $AdcDs_SignalNumber_global++;

        #store number (post build independent)
        $result_h{'Signals'}{$ecucAdcDsSignal_ShortName_s}{'rba_AdcDsSignal_SignalNumber'} = $AdcDs_SignalNumber;
      }

      # Bias setting is optional and is not active per default. Do for JDP only, IFX does not allow bias setting.
      if ((!defined $ecucAdcDsSignal_BiasChannel_s) || ($MachineData_ph->{'Machine_Name'} eq 'IFX'))
      {
        $ecucAdcDsSignal_BiasChannel_s = 0;
      }
      else
      {
        $ecucAdcDsSignal_BiasChannel_s = GetBoolean($ecucAdcDsSignal_BiasChannel_s, 'rba_AdcDsBiasChannel', 'rba_AdcDsSignal');
      }

      #check if signal name not used in this post build variant
      unless (exists $result_h{'Signals'}{$ecucAdcDsSignal_ShortName_s}{$ecucPbCfg_ShortName_s})
      {
          # Add AdcDsSignal ShortNames to result hash
          %{$result_h{'Signals'}{$ecucAdcDsSignal_ShortName_s}{$ecucPbCfg_ShortName_s}}=
          (
            'rba_AdcDsSignal_UnitName'       => $ecucAdcDsSignal_UnitName_s,
            'rba_AdcDsSignal_MuxChannel'     => $ecucAdcDsSignal_MuxChannelId_s,
            'rba_AdcDsSignal_BiasChannel'    => $ecucAdcDsSignal_BiasChannel_s,
            'rba_AdcDsSignal_SignalNumber'   => $AdcDs_SignalNumber,
            'rba_AdcDsSignal_FileRef'        => $ecucAdcDsSignal_FileRef_s,
          );
      }
      else # signal name used twice in one post build variant
      {
        conf_process::Exit(
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   Signal $ecucAdcDsSignal_UnitName_s defined twice!\n" .
          "#\n" .
          "#   Unit-Shortname: $ecucAdcDsSignal_UnitName_s\n" .
          "#   PB-Var: $ecucPbCfg_ShortName_s\n" .
          "#\n");
      }

      #check if referenced HwUnit is available
      unless (exists $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s})
      {
        conf_process::Exit(
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   References HW-Unit in Signal $ecucAdcDsSignal_UnitName_s does not exist!\n" .
          "#\n" .
          "#   Unit-Shortname: $ecucAdcDsSignal_UnitName_s\n" .
          "#   PB-Var: $ecucPbCfg_ShortName_s\n" .
          "#\n");
      }

      #check if channel number is already used
      if (exists $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsChannels'}{$ecucAdcDsSignal_MuxChannelId_s})
      {
        conf_process::Exit(
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   Channel $ecucAdcDsSignal_MuxChannelId_s double defined in Unit $ecucAdcDsSignal_UnitName_s!\n" .
          "#\n" .
          "#   First signal: $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsChannels'}{$ecucAdcDsSignal_MuxChannelId_s}\n" .
          "#   Second signal: $ecucAdcDsSignal_ShortName_s\n" .
          "#   PB-Var: $ecucPbCfg_ShortName_s\n" .
          "#\n");
      }

      # Store channel number per HWUnit
      $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsChannels'}{$ecucAdcDsSignal_MuxChannelId_s} = $ecucAdcDsSignal_ShortName_s;

      # Store based on Signal Number
      $result_h{'SignalsByNumber'}{$AdcDs_SignalNumber}{'rba_AdcDsSignal_ShortName'} = $ecucAdcDsSignal_ShortName_s;
      %{$result_h{'SignalsByNumber'}{$AdcDs_SignalNumber}{$ecucPbCfg_ShortName_s}}=
      (
        'rba_AdcDsSignal_UnitName'       => $ecucAdcDsSignal_UnitName_s,
        'rba_AdcDsSignal_MuxChannel'     => $ecucAdcDsSignal_MuxChannelId_s,
        'rba_AdcDsSignal_BiasChannel'    => $ecucAdcDsSignal_BiasChannel_s,
        'rba_AdcDsSignal_ShortName'      => $ecucAdcDsSignal_ShortName_s,
        'rba_AdcDsSignal_FileRef'        => $ecucAdcDsSignal_FileRef_s,
      );

      #extract channel number
      my $AdcDsChannelNum = $ecucAdcDsSignal_MuxChannelId_s;
      $AdcDsChannelNum =~s /RBA_ADCDS_CHANNEL_(\d+)/$1/;

      # calculate bit value
      $AdcDs_MuxChannelUse_s = 2 ** $AdcDsChannelNum;

      # add to mask of used channels
      $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsMuxChannelsUsed'} += $AdcDs_MuxChannelUse_s;

      # add bias channel if selected
      if (!exists $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsBiasChannels'})
      {
        $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsBiasChannels'} = 0;
      }
      if ($ecucAdcDsSignal_BiasChannel_s == 1)
      {
        $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsBiasChannels'} += $AdcDs_MuxChannelUse_s;
      }

      # Add AdcDsSignal ShortNames to result hash of HwUnit
      $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsSignals'}{$ecucAdcDsSignal_ShortName_s} = "$AdcDs_SignalNumber";

      #check if start signal is given
      if(  (exists $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsInputSignal'})
        && (defined $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsInputSignal'}) )
      {
          my $AdcDsStartSignal = $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsInputSignal'};
          # signals added step by step, see if the correct start signal is already available
          if ($AdcDsStartSignal =~ $ecucAdcDsSignal_ShortName_s)
          {
              $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsDefaultChannel'} = $ecucAdcDsSignal_MuxChannelId_s;
          }
      }
      else
      {
          # default channel not set yet
          unless (exists $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsDefaultChannel'})
          {
              # get start mode
              my $AdcDs_InitMode_s = $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsInputType'};

              if ($AdcDs_InitMode_s eq 'RBA_ADCDS_SINGLE_ENDED_SIGNAL_POS')
              {
                  #check if channels is positiv input (resp. input1 for JDP)
                  if ($AdcDs_MuxChannelUse_s & 0x55)
                  {
                      $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsDefaultChannel'} = $ecucAdcDsSignal_MuxChannelId_s;
                  }
              }
              elsif ($AdcDs_InitMode_s eq 'RBA_ADCDS_SINGLE_ENDED_SIGNAL_NEG')
              {
                  #check if at least one negativ input  (resp. input2 for JDP) is used
                  if ($AdcDs_MuxChannelUse_s & 0xAA)
                  {
                      $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsDefaultChannel'} = $ecucAdcDsSignal_MuxChannelId_s;
                  }
              }
              else #differential mode
              {
                  #open: check for pair - currently only positive channel is checked
                  if ($AdcDs_MuxChannelUse_s & 0x55)
                  {
                      $result_h{'HwUnits'}{$ecucAdcDsSignal_UnitName_s}{$ecucPbCfg_ShortName_s}{'rba_AdcDsDefaultChannel'} = $ecucAdcDsSignal_MuxChannelId_s;
                  }
              }
          }
      }
    }

    # store names of post build variants
    $result_h{'PostBuildNames'}{$ecucPbCfg_ShortName_s}{'used'} = 1;

    # increase counter for post build variants
    $ecucPbCfg_Num_s++;
  }

  # store number of post build variants
  $result_h{'PostBuildNum'} = $ecucPbCfg_Num_s;

  # store if startup calibration is used
  $result_h{'StartupCalibration'} = $StartupCalibRequest_s;

  # store if online calibration is used
  $result_h{'OnlineCalibration'} = $OnlineCalibRequest_s;

  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetFilter: Checks the validity of the AdcDsConfigSet configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#
#----------------------------------------------------------------------------------------------------------------------
sub GetFilter
{
  # Store supplied information and declare result hash
  my $ecuc_ph        = $_[0];
  my $MachineData_ph = $_[1];
  my %result_h;
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  my %InputSortPb_h;
  # Loop over all available filter configurations
  foreach my $ecucFilter_ph (@{$ecuc_ph->{'rba_AdcDsFilter'}})
  {
    # extract filter name
    my $ecucFilter_ShortName_s = $ecucFilter_ph->{'rba_AdcDsFilter__KEY'}{'content'};

    #create hash with name and hash reference to allow useful sort later
    $InputSortPb_h{$ecucFilter_ShortName_s} = $ecucFilter_ph;
  }

  # Loop over all available filter configurations
  foreach my $ecucFilter_ShortName_s (sort(keys(%InputSortPb_h)))
  {
    # get according hash reference
    my $ecucFilter_ph = $InputSortPb_h{$ecucFilter_ShortName_s};

    my $ecucFilter_FileRef_s   = $ecucFilter_ph->{'FileRef'};

    # Read filter values
    my $ecucAdcDsFilter_Ifx_CombDataShifter_s       = $ecucFilter_ph->{'rba_AdcDsFilterIfx'}{'rba_AdcDsCombDataShifter'}{'content'};
    my $ecucAdcDsFilter_Ifx_CombFilterSetting_s     = $ecucFilter_ph->{'rba_AdcDsFilterIfx'}{'rba_AdcDsCombFilterSetting'}{'content'};
    my $ecucAdcDsFilter_Ifx_OutputSampleRate_s      = $ecucFilter_ph->{'rba_AdcDsFilterIfx'}{'rba_AdcDsOutputSampleRate'}{'content'};
    my $ecucAdcDsFilter_Ifx_FirDataShifter_s        = $ecucFilter_ph->{'rba_AdcDsFilterIfx'}{'rba_AdcDsFirDataShifter'}{'content'};
    my $ecucAdcDsFilter_Ifx_FirFilterSetting_s      = $ecucFilter_ph->{'rba_AdcDsFilterIfx'}{'rba_AdcDsFirFilterSetting'}{'content'};
    my $ecucAdcDsFilter_Jdp_OutputSampleRate_s      = $ecucFilter_ph->{'rba_AdcDsFilterJdp'}{'rba_AdcDsOutputSampleRate'}{'content'};

    # check if all values are given
    my $AdcDs_Error_s = '';
    $AdcDs_Error_s .= "#     IFX - CombDataShifter\n" unless (defined $ecucAdcDsFilter_Ifx_CombDataShifter_s);
    $AdcDs_Error_s .= "#     IFX - CombFilterSetting\n" unless (defined $ecucAdcDsFilter_Ifx_CombFilterSetting_s);
    $AdcDs_Error_s .= "#     IFX - OutputSampleRate\n" unless (defined $ecucAdcDsFilter_Ifx_OutputSampleRate_s);
    $AdcDs_Error_s .= "#     IFX - FirDataShifter\n" unless (defined $ecucAdcDsFilter_Ifx_FirDataShifter_s);
    $AdcDs_Error_s .= "#     IFX - FirFilterSetting\n" unless (defined $ecucAdcDsFilter_Ifx_FirFilterSetting_s);
    $AdcDs_Error_s .= "#     JDP - OutputSampleRate\n" unless (defined $ecucAdcDsFilter_Jdp_OutputSampleRate_s);

    if ($AdcDs_Error_s ne '')
    {
      conf_process::Exit(
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   Not all values present in filter set $ecucFilter_ShortName_s!!!\n" .
        "#\n" .
        "#   Missing:\n" .
        "$AdcDs_Error_s" .
        "#\n");
    }

    # Add AdcDsFilter ShortNames to result hash
    %{$result_h{'Filters'}{$ecucFilter_ShortName_s}}=
    (
      'Ifx_CombDataShifter'         => $ecucAdcDsFilter_Ifx_CombDataShifter_s,
      'Ifx_CombFilterSetting'       => $ecucAdcDsFilter_Ifx_CombFilterSetting_s,
      'Ifx_OutputSampleRateSetting' => $ecucAdcDsFilter_Ifx_OutputSampleRate_s,
      'Ifx_FirDataShifter'          => $ecucAdcDsFilter_Ifx_FirDataShifter_s,
      'Ifx_FirFilterSetting'        => $ecucAdcDsFilter_Ifx_FirFilterSetting_s,
      'Jdp_OutputSampleRateSetting' => $ecucAdcDsFilter_Jdp_OutputSampleRate_s,
      'Filter_FileRef'              => $ecucFilter_FileRef_s,
    );
  }

  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
  # Store supplied information and declare result hash
  my $ecuc_ph        = $_[0];
  my $MachineData_ph = $_[1];
  my %result_h;
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_AdcDsGeneral'};
  if (!defined($ecucGeneral_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcDsGeneral section found in ECU configuration parameters!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }

  # Validate and store the AdcDsDevErrorDetect switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_AdcDsDevErrorDetect'};
  if (!defined($ecucDevErrorDetect_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcDsGeneral->AdcDsDevErrorDetect setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'rba_AdcDsDevErrorDetect'} = GetBoolean($ecucDevErrorDetect_ph->{'content'}, 'rba_AdcDsDevErrorDetect', 'rba_AdcDsGeneral');

  # Validate and store the AdcDsVersionInfoApi switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_AdcDsVersionInfoApi'};
  if (!defined($ecucVersionInfoApi_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcDsGeneral->AdcDsVersionInfoApi setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'rba_AdcDsVersionInfoApi'} = GetBoolean($ecucVersionInfoApi_ph->{'content'}, 'rba_AdcDsVersionInfoApi', 'rba_AdcDsGeneral');

  if ($MachineData_ph->{'Machine_Name'} eq 'JDP')
  {
    # Validate and store the rba_AdcDsWorkaroundJdpCut1Gating switch. Note that this switch is TRUE if
    # cut1 workaround should be DISABLED.
    # Make item compatible to previous versions (workaround is used if setting is missed).
    my $ecucDisableWorkaroundJdpCut1Gating_ph = {'content' => 'false'};
    if (exists $ecucGeneral_ph->{'rba_AdcDsWorkaroundJdpCut1Gating'})
    {
      $ecucDisableWorkaroundJdpCut1Gating_ph = $ecucGeneral_ph->{'rba_AdcDsWorkaroundJdpCut1Gating'};
    }

    # If cut1 workaround should be used this entry is 1, otherwise 0.
    $result_h{'rba_AdcDsWorkaroundJdpCut1Gating'} = (GetBoolean($ecucDisableWorkaroundJdpCut1Gating_ph->{'content'}, 'rba_AdcDsWorkaroundJdpCut1Gating', 'rba_AdcDsGeneral') == 1) ? 0 : 1;
  }
  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# Push2Port: Subroutine to generate push to Port module
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: requested post build variant
#----------------------------------------------------------------------------------------------------------------------
sub Push2Port
{
  my $ecucConfig_ph    = $_[0];
  my $MachineData_ph   = $_[1];

  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];
  my $cntPb = 0;

  # Create hash for mandatory parameters of this signal
  my %pushPortData_h =
  (
    'Port__KEY' => {'content' => 'Port'},
  );

  # loop over all used postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
    my $cntContainer = 0;
    my $cntPin = 0;
    my %AdcDsPortPush_Processed_h;

    # extract suffix from post build version for name build in configuration
    my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

    # loop over all configured Signals
    foreach my $AdcDsSignalName_s (sort(keys(%{$ecucConfig_ph->{'Signals'}})))
    {
      #check if signal is configured in this post build variant
      if (exists $ecucConfig_ph->{'Signals'}{$AdcDsSignalName_s}{$PbVar})
      {
        # get requested HwUnit
        my $AdcDsUnitName_s = $ecucConfig_ph->{'Signals'}{$AdcDsSignalName_s}{$PbVar}{'rba_AdcDsSignal_UnitName'};
        my $AdcDsUnitNum_s = GetHwUnitId($ecucConfig_ph,$AdcDsUnitName_s,$PbVar);

        # get channel number
        my $AdcDsChannelNum_s = $ecucConfig_ph->{'Signals'}{$AdcDsSignalName_s}{$PbVar}{'rba_AdcDsSignal_MuxChannel'};
        $AdcDsChannelNum_s =~s /RBA_ADCDS_CHANNEL_(\d+)/$1/;

        # get port name for this channel
        my $AdcDs_IndexString_s = 'Unit' . "$AdcDsUnitNum_s" .'_Ch' . "$AdcDsChannelNum_s";

        my $AdcDs_PortName_s = $MachineData_ph->{'PortConnection'}{$AdcDs_IndexString_s};

        # requested Unit/Channel available in this device?
        unless (defined $AdcDs_PortName_s)
        {
          conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Requested Unit/Channel not available!\n" .
            "#\n" .
            "#   Hw-Unit: $AdcDsUnitName_s\n" .
            "#   Phys-Unit: $AdcDsUnitNum_s\n" .
            "#   Channel: $AdcDsChannelNum_s\n" .
            "#\n");
        }

        #check if port push is required
        if ($AdcDs_PortName_s =~ /^P.*/)
        {
            #check if pbvar already created
            unless (exists $AdcDsPortPush_Processed_h{$PbVar})
            {
              #create hash with basic information
              %{$pushPortData_h{'PortConfigSet'}[$cntPb]} =
              (
                'PortConfigSet__KEY' =>
                {
                    'content' => 'PortConfigSet'.$PbVarSuffix_s
                },
              );
              $AdcDsPortPush_Processed_h{$PbVar}{'Num'} = $cntPb;
              $cntPb++;
            }

            #extract used port
            $AdcDs_PortName_s =~ /P(.+)_(\d+)/;
            my $AdcDs_Port_s = $1;
            my $AdcDs_Pin_s = $2;

            #check if port connection was already processed (new port container)
            unless (exists $AdcDsPortPush_Processed_h{$PbVar}{'Port'}{$AdcDs_Port_s})
            {
              $AdcDsPortPush_Processed_h{$PbVar}{'Port'}{$AdcDs_Port_s} = $cntContainer;
              $cntContainer++;
              %{$pushPortData_h{'PortConfigSet'}[$AdcDsPortPush_Processed_h{$PbVar}{'Num'}]{'PortContainer'}[$AdcDsPortPush_Processed_h{$PbVar}{'Port'}{$AdcDs_Port_s}]} =
              (
                'PortContainer__KEY' =>
                {
                  'content' => 'Port_'.$AdcDs_Port_s
                }
              );
            }

            #check if pin connection was already processed
            unless (exists $AdcDsPortPush_Processed_h{$PbVar}{'Pin'}{$AdcDs_Port_s.$AdcDs_Pin_s})
            {
              $AdcDsPortPush_Processed_h{$PbVar}{'Pin'}{$AdcDs_Port_s.$AdcDs_Pin_s} = 'processed';

                my $InMode = 'PORT_PIN_MODE_INPUT_DSADC';

                # jdp special handling
                if (exists $MachineData_ph->{'MSCR'})
                {
                    #add MSCR/SSS information (always use SSS0 for GPIO)
                    $InMode .= '_MSCR' . "$MachineData_ph->{'MSCR'}{$AdcDs_PortName_s}" . '_SSS0'
                }

                $cntPin++;
                # Create pin container for each Pin
                push(@{$pushPortData_h{'PortConfigSet'}[$AdcDsPortPush_Processed_h{$PbVar}{'Num'}]{'PortContainer'}[$AdcDsPortPush_Processed_h{$PbVar}{'Port'}{$AdcDs_Port_s}]{'PortPin'}},
                {
                  'PortPinDirection' =>
                  {
                          'content' => 'PORT_PIN_DIRECTION_IN'
                  },
                  'PortPinDirectionChangeable' =>
                  {
                          'content' => 'false'
                  },
                  'PortPinInitialMode' =>
                  {
                          'content' => $InMode
                  },
                  'PortPinMode' =>
                  [
                    {
                      'content' => $InMode
                    }
                  ],
                  'PortPinModeChangeable' =>
                  {
                          'content' => 'false'
                  },
                  'PortPinRbCharacteristicInput' =>
                  {
                          'content' => 'PORT_PIN_CHARACTERISTIC_INPUT_NOPULL'
                  },
                  'PortPinRbHwConnector' =>
                  {
                         'content' => 'PORT_' . $AdcDs_Port_s . '_' . $AdcDs_Pin_s
                  },
                  'PortPin__KEY' =>
                  {
                          'content' => 'AdcDs_' . $AdcDsUnitNum_s . '_' . $AdcDsChannelNum_s
                  }
                });
              }
        }
      }
    }
  }

    conf_process::Push("rba_AdcDs",
                       ["Port"],
                       [\%pushPortData_h],
                       '/AUTOSAR_Port/EcucModuleDefs'
    );

}

#----------------------------------------------------------------------------------------------------------------------
# GetMachineSubType: Subroutine to read the machone type from the MCU
#
#----------------------------------------------------------------------------------------------------------------------
sub GetMachineSubType
{
  my $MachineSubType_ph;

  my $MachineSubType_s;

  my $ecucMcu_ph = conf_process::Pop("Mcu");

  if (   (exists($ecucMcu_ph->{McuRbCpuInformation}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content}))
      && (defined($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content})))
  {
    $MachineSubType_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of rba_AdcDs: CPU info (machine sub type) not found.");
  }

  return ($MachineSubType_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GetMachineData: Subroutine to get the hash with the machine specific data
#
#----------------------------------------------------------------------------------------------------------------------
sub GetMachineData
{
  my $MachineSubType_s   = $_[0];
  my $path_scripts_s     = $_[1];

  $MachineSubType_s =~ /^MCU_RB\_([A-Za-z0-9]+_UC1)([A-Za-z0-9_]+)$/;

  if( (!defined $1) && (!defined $2) )
  {
   conf_process::Exit("ERROR - Variant can not be extracted from MCU information! ($MachineSubType_s)");
  }

  my $MachineInfoFile_s = "rba_AdcDs_" . $1 . ".pm";
  my $MachineSubTypeInfoFile_s = "rba_AdcDs_" . $1 . $2 . ".pm";
#add check if according perl scipts are available

  require "$path_scripts_s/$MachineInfoFile_s";
  require "$path_scripts_s/$MachineSubTypeInfoFile_s";

  #Get machine data
  my $MachineData_ph = rba_AdcDs_UcMachineInfo::rba_AdcDs_Get_uCInfo();

  #add sub type data
  rba_AdcDs_UcMachineSubTypeInfo::rba_AdcDs_AddUcSubTypeInfo($MachineData_ph);

  return $MachineData_ph;
}

#----------------------------------------------------------------------------------------------------------------------
# GetClockFrequency: Subroutine to read the clock setting
#
#----------------------------------------------------------------------------------------------------------------------
sub GetClockFrequency
{
  my $MachineData_ph   = $_[0];

  my $ClockSearchString_s = $MachineData_ph->{'ClockShortName'};
  my $FrqIn_s;

  my $ecucMcu_ph = conf_process::Pop("Mcu");

  foreach my $ecucPbCfg_ph (sort(@{$ecucMcu_ph->{McuModuleConfiguration}}))
  {
    foreach my $ecucMcuClkCfg_ph (sort(@{$ecucPbCfg_ph->{McuClockSettingConfig}}))
    {
      foreach my $ecucMcuClkRefPnt_ph (sort(@{$ecucMcuClkCfg_ph->{McuClockReferencePoint}}))
      {
        if ($ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} eq $ClockSearchString_s)
        {
          if (defined($FrqIn_s)) #clock was found before, probably in different PbVar
          {
            if ($FrqIn_s != $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content})
            {
              conf_process::Exit("ERROR in configuration script of" . WhoAmI() . ":\n" .
                                 "\n" .
                                 "  Found differing configurations of $ClockSearchString_s in MCU clock settings configuration.\n" .
                                 "  ADC currently only supports one setting accross all PB variants.");
            }
          }
          else
          {
            $FrqIn_s = $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content};
          }
        }
      }
    }
  }

  if (!defined($FrqIn_s))
  {
    conf_process::Exit("ERROR in configuration script of" . WhoAmI() . ":\n" .
                       "\n" .
                       "  Could not find configuration of $ClockSearchString_s in MCU clock settings configuration.");
  }

  return ($FrqIn_s);
}


#----------------------------------------------------------------------------------------------------------------------
# CheckClockSetting: Subroutine to check input clock value
#
#----------------------------------------------------------------------------------------------------------------------
sub CheckClockSetting
{
  my $MachineData_ph   = $_[0];
  my $FrqIn_s          = $_[1];

  my %ClockSetting_h;

  if (  $MachineData_ph->{'Machine_Name'} eq 'JDP')
  {
    if (!defined $MachineData_ph->{'FrequencytoClockSetting'}{$FrqIn_s})
    {
      conf_process::Exit("ERROR in configuration script of" . WhoAmI() . ":\n" .
                           "\n" .
                           "  No supported clock setting found:\n" .
                           "  \tClock: $FrqIn_s");
    }
  }
  else
  {
      #IFX clock not limited to specific values
  }
}


#----------------------------------------------------------------------------------------------------------------------
# CheckGateLine: Checks if given value is valid and matches it to the correct setting
#
# Parameters:
# $_[0]: parameter value as stored in arxml file [IN]
# $_[1]: Hash with machine specific data
#----------------------------------------------------------------------------------------------------------------------
sub CheckGateLine
{
  # Store supplied information
  my $ecucGateLineValue_s    = $_[0];
  my $MachineData_ph         = $_[1];
  my $AdsDsHwUnit_s          = $_[2];

  # Validate supplied parameter value
  my $AdsDsGateLine_s = "";
  my $AdsDsGateLinePort_s = "";

  if ($MachineData_ph->{'Machine_Name'} eq 'IFX')
  {
      if ($ecucGateLineValue_s eq 'OFF')
      {
          $AdsDsGateLine_s = "RBA_ADCDS_GATE_OFF";
      }
      elsif ($ecucGateLineValue_s eq 'LINE0')
      {
          $AdsDsGateLine_s = "RBA_ADCDS_GATE_LINE_0";
      }
      elsif ($ecucGateLineValue_s eq 'LINE1')
      {
          $AdsDsGateLine_s = "RBA_ADCDS_GATE_LINE_1";
      }
      elsif ($ecucGateLineValue_s =~ /^EXT0_(P.._..)/)
      {
          $AdsDsGateLine_s = "RBA_ADCDS_GATE_EXT_0";
          $AdsDsGateLinePort_s = "$1";
      }
      elsif ($ecucGateLineValue_s =~ /^EXT1_(P.._..)/)
      {
          $AdsDsGateLine_s = "RBA_ADCDS_GATE_EXT_1";
          $AdsDsGateLinePort_s = "$1";
      }
      else
      {
          #no valid entry fould
          conf_process::Exit(
            "#\n" .
            "# ERROR in gate line configuration of Hw-Unit $AdsDsHwUnit_s:\n" .
            "#\n" .
            "#   Configured value: $ecucGateLineValue_s\n" .
            "#   Machine type: $MachineData_ph->{'Machine_Name'}\n" .
            "#\n");
      }
  }
  if ($MachineData_ph->{'Machine_Name'} eq 'JDP')
  {
       #currently
      if ($ecucGateLineValue_s eq 'OFF')
      {
          $AdsDsGateLine_s = "RBA_ADCDS_GATE_OFF";
      }
      elsif ($ecucGateLineValue_s eq 'ON')
      {
          $AdsDsGateLine_s = "RBA_ADCDS_GATE_LINE_0";
      }
      else
      {
          #no valid entry fould
          conf_process::Exit(
            "#\n" .
            "# ERROR in gate line configuration of Hw-Unit $AdsDsHwUnit_s:\n" .
            "#\n" .
            "#   Configured value: $ecucGateLineValue_s\n" .
            "#   Machine type: $MachineData_ph->{'Machine_Name'}\n" .
            "#\n");
      }
  }

  return ($AdsDsGateLine_s,$AdsDsGateLinePort_s);
}

#######################################################################################################################
##################################################  Helper methods ####################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
#    return "rba_AdcDs";
  return __FILE__;

}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#----------------------------------------------------------------------------------------------------------------------
sub CreateDefine {
  my $name_s  = shift();
  my $value_s = shift();

  return sprintf( "#define %-50s (%s)\n", $name_s, $value_s );
}
#----------------------------------------------------------------------------------------------------------------------
# Subroutine to create a line with an aligned comment at the end
#
# Parameters:
# $_[0]: Number of indentation (4 Spaces per indentation)
# $_[1]: String to be added
# $_[2]: Comment at the end
# $_[3]: End String (e.g. line extender)
#----------------------------------------------------------------------------------------------------------------------
sub CreateLine {
  my $indent  = shift();
  my $string_s = shift();
  my $comment_s = shift();
  my $EndString_s = shift();

  my $entry_s = "";
  for (my$cnt=0; $cnt<$indent; $cnt++)
  {
    $entry_s .= "    ";
  }

  return sprintf( "%-50s/* %s */%s\n", $entry_s.$string_s, $comment_s, $EndString_s);
}
#----------------------------------------------------------------------------------------------------------------------
# GetBoolean: Converts a boolean parameter value (as stored in the arxml file) into the corresponding numeric value
#
# Parameters:
# $_[0]: Boolean parameter value as stored in arxml file [IN]
# $_[1]: Variable name [IN]
# $_[2]: Variable group [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetBoolean
{
  # Store supplied information
  my $ecucBooleanValue_s    = $_[0];
  my $ecucBooleanVarName_s  = $_[1];
  my $ecucBooleanVarGroup_s = $_[2];

  my $caller_s             = (caller(1))[3];
  my $caller_filename_s    = (caller(1))[1];

  # Validate supplied parameter value and convert into numeric value
  my $result_s = 0;
  if (($ecucBooleanValue_s eq 'true') || ($ecucBooleanValue_s eq '1'))
  {
    $result_s = 1;
  }
  elsif (($ecucBooleanValue_s eq 'false') || ($ecucBooleanValue_s eq '0'))
  {
    $result_s = 0;
  }
  else
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of $caller_filename_s:\n" .
      "#\n" .
      "#   $caller_s: Invalid boolean value in\n" .
      "#   configuration of $ecucBooleanVarGroup_s->$ecucBooleanVarName_s!\n" .
      "#\n" .
      "#   Configured value: $ecucBooleanValue_s\n" .
      "#   Valid values    : 0, 1, true, false\n" .
      "#\n");
  }
  return $result_s;
}

#----------------------------------------------------------------------------------------------------------------------
# CheckEnumerator: Checks a given value to match a value of a given list
#
# Parameters:
# $_[0]: parameter value as stored in arxml file [IN]
# $_[1]: Variable name [IN]
# $_[2]: Variable group [IN]
# $_[3]: Array of valid values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CheckEnumerator
{
  # Store supplied information
  my $ecucEnumValue_s    = $_[0];
  my $ecucEnumVarName_s  = $_[1];
  my $ecucEnumVarGroup_s = $_[2];
  my @ecucListOfValidData_a = @{$_[3]};

  my $caller_s             = (caller(1))[3];
  my $caller_filename_s    = (caller(1))[1];

  # Validate supplied parameter value
  my $result_s = "";

  # loop over complete list
  for (@ecucListOfValidData_a)
  {
    if ($ecucEnumValue_s eq $_)
    {
      $result_s = $ecucEnumValue_s;
    }
  }

  #no valid entry fould
  if ($result_s eq '')
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of $caller_filename_s:\n" .
      "#\n" .
      "#   $caller_s: Invalid enumerator value in\n" .
      "#   configuration of $ecucEnumVarGroup_s->$ecucEnumVarName_s!\n" .
      "#\n" .
      "#   Configured value: $ecucEnumValue_s\n" .
      "#\n");
  }
  return $result_s;
}


#######################################################################################################################
####################################################### evaluation ####################################################
#######################################################################################################################
#----------------------------------------------------------------------------------------------------------------------
# CheckConfigData: Check the data in the Configuration
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
# $_[1]: Reference to (already prepared) filter data [IN]
# $_[2]: Reference to (already prepared) general data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CheckConfigData
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucFilter_ph                   = $_[1];
  my $ecucGeneral_ph                  = $_[2];
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
      #loop over all HW-Units
      foreach my $AdcDs_HwUnitName_s (sort(keys(%{$ecucConfig_ph->{'HwUnits'}})))
      {
          #check if Hw Unit is used in this post build variant
          if (exists $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar})
          {
              # *** check filter sets ***

              #get filter name
              my $AdcDs_FilterName_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsFilterSet'};

              #failure if filter set is not available
              unless (exists $ecucFilter_ph->{'Filters'}{$AdcDs_FilterName_s})
              {
                  conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   Filter set $AdcDs_FilterName_s used but not defined!\n" .
                    "#\n" .
                    "#   Pb-Var: $PbVar\n" .
                    "#   Hw-Unit: $AdcDs_HwUnitName_s\n" .
                    "#\n");
              }

              # *** check initial signal ***

              #if this is not existing a default setting is used
              if (defined $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsInputSignal'})
              {
                  #get filter name
                  my $AdcDs_InputSignal_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsInputSignal'};
                  unless (exists $ecucConfig_ph->{'Signals'}{$AdcDs_InputSignal_s})
                  {
                      conf_process::Exit(
                        "#\n" .
                        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Input signal $AdcDs_InputSignal_s used but not defined!\n" .
                        "#\n" .
                        "#   Pb-Var: $PbVar\n" .
                        "#   Hw-Unit: $AdcDs_HwUnitName_s\n" .
                        "#\n");
                  }
              }

              # *** check initial mode setting ***

              #get initial mode
              my $AdcDs_InitMode_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsInputType'};

              #get used channels
              my $AdcDs_ChannelsUsed_s = $ecucConfig_ph->{'HwUnits'}{$AdcDs_HwUnitName_s}{$PbVar}{'rba_AdcDsMuxChannelsUsed'};
              # create hex value
              my $AdcDs_Channels_hex = sprintf ("0x%02x",$AdcDs_ChannelsUsed_s);

              if ($AdcDs_InitMode_s eq 'RBA_ADCDS_SINGLE_ENDED_SIGNAL_POS')
              {
                  #check if at least one positiv input (resp. input1 for JDP) is used
                  unless ($AdcDs_ChannelsUsed_s & 0x55)
                  {
                      conf_process::Exit(
                        "#\n" .
                        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Initial mode not supported!\n" .
                        "#\n" .
                        "#   Initial mode: $AdcDs_InitMode_s\n" .
                        "#   Configured channels: $AdcDs_Channels_hex\n" .
                        "#   Pb-Var: $PbVar\n" .
                        "#   Hw-Unit: $AdcDs_HwUnitName_s\n" .
                        "#\n");
                  }
              }
              elsif ($AdcDs_InitMode_s eq 'RBA_ADCDS_SINGLE_ENDED_SIGNAL_NEG')
              {
                  #check if at least one negativ input  (resp. input2 for JDP) is used
                  unless ($AdcDs_ChannelsUsed_s & 0xAA)
                  {
                      conf_process::Exit(
                        "#\n" .
                        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Initial mode not supported!\n" .
                        "#\n" .
                        "#   Initial mode: $AdcDs_InitMode_s\n" .
                        "#   Configured channels: $AdcDs_Channels_hex\n" .
                        "#   Pb-Var: $PbVar\n" .
                        "#   Hw-Unit: $AdcDs_HwUnitName_s\n" .
                        "#\n");
                  }
              }
              else #differential mode
              {
                  #check if at least one input pair is used
                  unless (($AdcDs_ChannelsUsed_s & ($AdcDs_ChannelsUsed_s >> 1)) > 0)
                  {
                      conf_process::Exit(
                        "#\n" .
                        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Initial mode not supported!\n" .
                        "#\n" .
                        "#   Initial mode: $AdcDs_InitMode_s\n" .
                        "#   Configured channels: $AdcDs_Channels_hex\n" .
                        "#   Pb-Var: $PbVar\n" .
                        "#   Hw-Unit: $AdcDs_HwUnitName_s\n" .
                        "#\n");
                  }
              }
          }
      }
  }
}


#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}

#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
