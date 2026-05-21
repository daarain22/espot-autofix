#! /usr/bin/perl -w
#
#######################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#######################################################################################################################
#
####################################################################################################
# Script used to generate configuration files for MCAL Icu module:
# - Icu_Cfg.h
# - Icu_PBCfg.c
# - Icu_Cbk.h
# - Icu_Lcfg.c
#
# The script checks if the configuration is valid and forwards signal information to rba_Gtm.
#
#
# Author: CDG-SMT/ESS2 - Teckenburg
####################################################################################################

package Icu_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[1][0]: Path to C source files
# $_[1][1]: Path to C header files
# $_[1][2]: Assembler source files
# $_[1][3]: Documentation files
# $_[1][4]: MSR PaVaSt files (not to be used in AUTOSAR BSW)
# $_[1][5]: Log files
# $_[1][6]: Report files
# $_[1][7]: Dump files
# $_[1][8]: MSR PaCoIn files (not to be used in AUTOSAR BSW)
# $_[1][9]: Hex files
# $_[1][10]: Export files
# $_[1][11]: Message files (not to be used in AUTOSAR BSW)
# $_[1][12]: Scheduling files (only to be used by OS)
# $_[1][13]: Post-processing files (only to be used by OS)
# $_[1][14]: MSR PaVaSt variant files (not to be used in AUTOSAR BSW)
# $_[1][15]: MSR PaVaLa files (not to be used in AUTOSAR BSW)
# $_[1][16]: AUTOSAR SWC description files
# $_[1][17]: XDI data files (not to be used in AUTOSAR BSW)
# $_[1][18]: XDI documentation files (not to be used in AUTOSAR BSW)
# $_[1][19]: EPS files
# $_[1][20]: PDF files
# $_[1][21]: SVG files
# $_[1][22]: MSR FS files
# $_[1][23]: ADX files
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward {

    my $path_Reports_s  = $_[1][6];

    # Create initial log entry
    my $nameAction_s = 'Icu_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('Icu');

    # Check if Icu configuration is available
    if(defined $ecuc_ph)
    {
        my %GtmInfo_h;
        # Get config set information from ECUC values
        my $ecucConfig_ph = $ecuc_ph->{IcuConfigSet};

        # calculate %ChanSortStruct_h and %GtmInfo_h by $ecucConfig_ph,
        my %ChanSortStruct_h = ();  # dummy here
        CalcGtmInfoAndChanSortStruct($ecucConfig_ph, \%GtmInfo_h, \%ChanSortStruct_h);

        conf_process::Push("Icu",
                           ["rba_Gtm"],
                           \%GtmInfo_h,
                            '/RB/RBA/rba_Gtm/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("No Icu (MCAL) configuration present.\nNothing forwarded.\n");
    }

    # Create final log entry
    conf_process::Log("Icu Forward finished");
}


#----------------------------------------------------------------------------------------------------------------------
# CheckChannelConfigData: Check for present mandatory configuration data, but content validation is done later,
# set all optional elements to default values if needed, collect all error messages to report once at the end
#
# Parameters:
# $_[0]: Config Dataset with post build variants [IN, OUT], missing config tags will be filled here
#
#
# Example:
# Input:   "$ecucConfig_ph"
# Returns: "error string"
#----------------------------------------------------------------------------------------------------------------------
sub CheckChannelConfigData
{
    my $Config_ph     = $_[0];
    my $ErrorString_s ='';

    foreach my $PbCfg_s (@{$Config_ph}) # get each array element [0], [1], ...
    {
        if (exists $PbCfg_s->{IcuMaxChannel}->{content})
        {
            $ErrorString_s .= "ERROR: IcuMaxChannel will be calculated automatically, please remove ! \n".
                                  "Location: $PbCfg_s->{IcuConfigSet__KEY}->{content}\n".
                                  "in file: $PbCfg_s->{FileRef} \n-----------------------------------------\n";
        }

        foreach my $Channel_h (@{$PbCfg_s->{IcuChannel}}) # get each array element [0], [1], ...
        {
            if ((exists $Channel_h->{IcuChannelId}->{content}))
            {
                $ErrorString_s .= "ERROR: IcuChannelId will be calculated automatically, please remove ! \n".
                                  "Location: $PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
            }
            if (!(exists $Channel_h->{IcuDefaultStartEdge}->{content}))
            {
                $ErrorString_s .= "ERROR: IcuDefaultStartEdge missing for ".
                                  "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                $Channel_h->{IcuDefaultStartEdge}->{content} = 'ICU_RISING_EDGE';
            }
            if (!(exists $Channel_h->{IcuMeasurementMode}->{content}))
            {
                $ErrorString_s .= "ERROR: IcuMeasurementMode missing for ".
                                  "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                $Channel_h->{IcuMeasurementMode}->{content} = 'ICU_MODE_SIGNAL_MEASUREMENT';
            }
            else
            {
                if ($Channel_h->{IcuMeasurementMode}->{content} eq 'ICU_MODE_SIGNAL_EDGE_DETECT')
                {
                    if (!(exists $Channel_h->{IcuSignalEdgeDetection}->{IcuSignalNotification}->{content}))
                    {
                        $ErrorString_s .= "ERROR: IcuSignalNotification missing for IcuSignalEdgeDetection\n".
                                          "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                          "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                        $Channel_h->{IcuSignalEdgeDetection}->{IcuSignalNotification}->{content} = 'Icu_TestNotificationFunc';
                    }
                }
                elsif ($Channel_h->{IcuMeasurementMode}->{content} eq 'ICU_MODE_SIGNAL_MEASUREMENT')
                {
                    if (!(exists $Channel_h->{IcuSignalMeasurement}->{IcuSignalMeasurementProperty}->{content}))
                    {
                        $ErrorString_s .= "ERROR: IcuSignalMeasurementProperty missing for IcuSignalMeasurement\n".
                                          "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                          "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                        $Channel_h->{IcuSignalMeasurement}->{IcuSignalMeasurementProperty}->{content} = 'ICU_DUTY_CYCLE';
                    }
                }
                elsif ($Channel_h->{IcuMeasurementMode}->{content} eq 'ICU_MODE_TIMESTAMP')
                {
                    if (!(exists $Channel_h->{IcuTimestampMeasurement}->{IcuTimestampMeasurementProperty}->{content}))
                    {
                        $ErrorString_s .= "ERROR: IcuTimestampMeasurementProperty missing for IcuTimestampMeasurement\n".
                                          "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                          "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                        $Channel_h->{IcuTimestampMeasurement}->{IcuTimestampMeasurementProperty}->{content} = 'ICU_CIRCULAR_BUFFER';
                    }
                    if (!(exists $Channel_h->{IcuTimestampMeasurement}->{IcuTimestampNotification}->{content}))
                    {
                        $ErrorString_s .= "ERROR: IcuTimestampNotification missing for IcuTimestampMeasurement\n".
                                          "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                          "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                        $Channel_h->{IcuTimestampMeasurement}->{IcuTimestampNotification}->{content} = 'Icu_TestNotificationFunc';
                    }
                }
            }
            if (!(exists $Channel_h->{IcuRbMaxPeriod}->{content}))
            {
                $ErrorString_s .= "ERROR: IcuRbMaxPeriod missing for ".
                                  "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                $Channel_h->{IcuRbMaxPeriod}->{content} = '6.0'; # 6s
            }
            if (!(exists $Channel_h->{IcuRbMinPeriod}->{content}))
            {
                $ErrorString_s .= "INFO: IcuRbMinPeriod missing for ".
                                  "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n".
                                  "Setting to 0.000001s \n-----------------------------------------\n";
                $Channel_h->{IcuRbMinPeriod}->{content} = '0.000001'; # 1us
            }
            # IcuRbMinPeriod is mandatory Autosar but no further use
            # and no further checks (valid float format or less than maxperiod)

            if (!(exists $Channel_h->{IcuRbFilterTime}->{content}))
            {
                $ErrorString_s .= "ERROR: IcuRbFilterTime missing for ".
                                  "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                $Channel_h->{IcuRbFilterTime}->{content} = '5';  # 5us
            }
            if (!(exists $Channel_h->{IcuWakeupCapability}->{content}))
            {
                $ErrorString_s .= "INFO: IcuWakeupCapability missing for ".
                                  "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n".
                                  "Setting to FALSE \n-----------------------------------------\n";
                $Channel_h->{IcuWakeupCapability}->{content} = 'FALSE';
            }
            elsif (uc($Channel_h->{IcuWakeupCapability}->{content}) eq 'TRUE')
            {
                if (!(exists $Channel_h->{IcuWakeup}->{IcuChannelWakeupInfo}->{content}))
                {
                    $ErrorString_s .= "ERROR: IcuChannelWakeupInfo missing for IcuWakeupCapability\n".
                                      "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                      "in file: $Channel_h->{FileRef} \n".
                                      "Setting to FALSE \n-----------------------------------------\n";
                    $Channel_h->{IcuWakeup}->{IcuChannelWakeupInfo}->{content} = '0';
                }
            }
            if (!(exists $Channel_h->{IcuRbTimerUnit}->{content}))
            {
                $ErrorString_s .= "INFO: IcuRbTimerUnit missing for ".
                                  "$PbCfg_s->{IcuConfigSet__KEY}->{content}, signal $Channel_h->{IcuChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n".
                                  "Setting to DUMMY,  GTM_TIM_UNUSED \n-----------------------------------------\n";
                $Channel_h->{IcuRbTimerUnit}->{content} = 'GTM_TIM_UNUSED';
            }
        }
    }
    return $ErrorString_s;
}


#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#
# Return:  none
#----------------------------------------------------------------------------------------------------------------------
sub Generate {
    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_Reports_s  = $_[1][6];
    my $path_scripts_s  = $_[2];

    # Get current function name
    my $nameAction_s = (caller(0))[3];

    my %ecucGeneral_h = ();
    my %ChanSortStruct_h  = ();
    my %PostBuildConfigContainer_h = ("isr_proc", '',
                                      "measurement_structures", '',
                                      "channel_buffer", '',
                                      "config_table", '' );
    my %ExternDecForPBContainer_h = ( "callback", '',
                                      "isr_proc", '',
                                      "configtype", '' );

    conf_process::Log("Start " . WhoAmI() . " script");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("Icu");

    # Debug output of ICU HASH
    # print Dumper( \$ecuc_ph );

    # Check if there is Icu configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        %ecucGeneral_h = GetGeneralAndApi($ecuc_ph);

        # Get config set information from ECUC values
        my $ecucConfig_ph = $ecuc_ph->{IcuConfigSet}; # array of configsets

        # calculate %ChanSortStruct_h and %GtmInfo_h by $ecucConfig_ph,
        my %GtmInfo_h = (); # dummy here
        CalcGtmInfoAndChanSortStruct($ecucConfig_ph, \%GtmInfo_h, \%ChanSortStruct_h);
    }
    else
    {
        # output artefacts are given in bamf, so they must be generated (empty),
        # otherwise confprocess aborts with error message
        conf_process::Log("No Icu (MCAL) configuration present, but BAMF is executed.\nTherefor dummy cfg files are generated.\n");

        my %dummy_h = ();
        %ecucGeneral_h = GetGeneralAndApi(\%dummy_h);
    }

    my $SignalDefine_s = GenerateConfigData(\%ChanSortStruct_h, \%PostBuildConfigContainer_h, \%ExternDecForPBContainer_h);

    # Invoke the actual generator methods
    GenerateCfgH($path_scripts_s, $path_headers_s, \%ecucGeneral_h, $SignalDefine_s, \%ExternDecForPBContainer_h);
    GenerateCfgC($path_scripts_s, $path_csources_s, \%PostBuildConfigContainer_h);

    conf_process::Log("File generation finished.");
    #conf_process::CreateDumpFile("$path_Reports_s/global_hash_Icugenerate.txt");

}

#######################################################################################################################
##################################################  Generate methods ##################################################
#######################################################################################################################
sub GenerateConfigData
{
    my $ecucConfig_ph               = $_[0];
    my $PostBuildConfigContainer_ph = $_[1];
    my $ExternDecForPBContainer_ph  = $_[2];
    my $SignalDefine_s              = '';
    my $PostBuildChannelConfig_s         = '';
    my $PostBuildIsrPart_s               = '';
    my $PostBuildMeasurementStructures_s = '';
    my $SignalDefineIdx_s = 0;
    my $AllSignalCount    = 0;
    my $GtmSignalCount    = 0;
    my @PbNames_a;
    my $PbReDefs_s = "";

    $PostBuildConfigContainer_ph->{channel_buffer} = "#if (ICU_CFG_PB_NUMBER_OF_LOGIC_GTM_ICU_CHANNELS > 0)\n"
                                    . "// init values of runtime buffer depend on postbuild config and will be filled during init\n"
                                    . "Icu_ChannelBufferType_tst Icu_PBcfg_ChannelBuffer_ast[ICU_CFG_PB_NUMBER_OF_LOGIC_GTM_ICU_CHANNELS] =\n"
                                    . "{ // interval, index, buffer, ti_stamp, bufsize, meas_enable, notif_enable, active_edge,         state\n";

    # Create signal #define
    foreach my $Signal_s (sort(keys(%$ecucConfig_ph)))
    {
        $SignalDefine_s .= CreateDefine("IcuConf_IcuChannel_" . $Signal_s, "$ecucConfig_ph->{$Signal_s}[0]->{IcuChannelId}");
        $AllSignalCount += 1;
#        $GtmSignalCount += 1 if ($ecucConfig_ph->{$Signal_s}[0]->{IcuChannelId} eq "GTM_????");  # implement if other timer modules are used
        $PostBuildConfigContainer_ph->{channel_buffer} .= "   { 0,        0,    NULL_PTR,    0,       0,       FALSE,      FALSE,      ICU_RB_INVALID_EDGE, ICU_IDLE },\n"
    }

    $PostBuildConfigContainer_ph->{channel_buffer} =~ s/,$//;  # remove last comma from string
    $PostBuildConfigContainer_ph->{channel_buffer} .= "};\n"
                                    . "#else\n"
                                    . "Icu_ChannelBufferType_tst Icu_PBcfg_ChannelBuffer_ast[1] =\n"
                                    . "{ { 0, 0, NULL_PTR, 0, 0, FALSE, FALSE, ICU_RB_INVALID_EDGE, ICU_IDLE } };\n"
                                    . "#endif\n\n";

    $GtmSignalCount = $AllSignalCount;  # temporary if no other timer modules are used
    $SignalDefine_s .= "\n".CreateDefine("ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS", $AllSignalCount);
    $SignalDefine_s .= CreateDefine("ICU_CFG_PB_NUMBER_OF_LOGIC_GTM_ICU_CHANNELS", $GtmSignalCount);
    $SignalDefine_s .= "\n/* Configured signal filter time [us] */\n";

    $PostBuildIsrPart_s .= "// implicit naming convention for interrupt service routine Icu_<shortname>_Isr_Proc \n";

    # Get all postbuild config names
    @PbNames_a = @{GetPbCfgNames($ecucConfig_ph)};

    # Create external declaration and the PostBuildConfigContainer
    foreach my $PbName_s (@PbNames_a)
    {
        $PbName_s =~ m/^IcuConfigSet(.*)$/;
        my $PbVarName_s = $1;
        $PostBuildConfigContainer_ph->{config_table} .= "static const Icu_Prv_ChannelConfig_tst Icu_Cfg_PbChannelConfig${PbVarName_s}_cast[ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS] =\n"
                                      .  "{\n"
                                      .  "    //  HW peripheral   HW peripheral  Channel  Measurement                  Wakeup   WakeupStruct  EdgeDetectStruct  MeasurementStruct                     TimestampStruct                        MaxPeriod\n"
                                      .  "    //                  channel index  used     Mode                         Capable\n";


        $PostBuildChannelConfig_s .= "static const Icu_Prv_GtmChannelConfig_tst Icu_Cfg_GtmPbChannelConfig${PbVarName_s}_cast[ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS] =\n"
                                      .  "{\n"
                                      .  "   // Timer,          rba_Gtm_ChanId,                 ClockRes\n";

        # limitation of PB: same signal structure (e.g. timestamp) with different content
        # (linear or circular buffer) is not possible so far, because it is created only once
        $PostBuildMeasurementStructures_s .= "// Generated Timestamp / Measurement / Edgecount structures   $PbName_s \n\n";

        foreach my $Signal_s (sort(keys(%$ecucConfig_ph)))
        {
            my $SignalInPbVar_s='FALSE';

            # get signal structs of all PBVars
            foreach my $SignalList_s (@{$ecucConfig_ph->{$Signal_s}})
            {
                # check signals of current PBVar only and configured as GTM_TIM
                if ( ($SignalList_s->{PostBuildCfg} eq $PbName_s) )
                {
                    # signal configured in current PostBuildCfg
                    my $WakeupStruct_s = "NULL_PTR";
                    my $EdgeDetectStruct_s = "NULL_PTR";
                    my $MeasurementStruct_s = "NULL_PTR";
                    my $TimestampStruct_s = "NULL_PTR";
                    my $ExternDeclaration_s = "";
                    my $SearchString_s = "";
                    my $GtmTimerUnit_s;

                    $SignalInPbVar_s = 'TRUE';
                    if ( ($SignalList_s->{IcuTimerUnit}))
                    {
                      $GtmTimerUnit_s = $SignalList_s->{IcuTimerUnit};
                    }
                    else
                    {
                        $GtmTimerUnit_s = 'GTM_TIM_UNUSED';
                    }

                    $PostBuildConfigContainer_ph->{config_table} .= "    {\n";

                    if ($SignalList_s->{IcuMeasurementMode} eq "ICU_MODE_EDGE_COUNTER")
                    {
                    }
                    elsif ($SignalList_s->{IcuMeasurementMode} eq "ICU_MODE_SIGNAL_EDGE_DETECT")
                    {
                        $EdgeDetectStruct_s = "Icu_Cfg_Cont_${Signal_s}${PbVarName_s}_cst";
                        if (exists $SignalList_s->{IcuMeasurementStruct}->{IcuSignalNotification}->{content})
                        {
                           if (uc($SignalList_s->{IcuMeasurementStruct}->{IcuSignalNotification}->{content}) ne 'NULL_PTR')
                           {
                              $ExternDeclaration_s = "extern void "."$SignalList_s->{IcuMeasurementStruct}->{IcuSignalNotification}->{content}"."(void);";
                              $SearchString_s = quotemeta $ExternDeclaration_s;

                              if ($ExternDecForPBContainer_ph->{callback} !~ m/$SearchString_s/)
                              {
                                  $ExternDecForPBContainer_ph->{callback} .= "$ExternDeclaration_s\n";
                              }
                              $PostBuildMeasurementStructures_s .=
                              "static const Icu_SignalEdgeDetectionType $EdgeDetectStruct_s =\n{\n"
                                  . "       &"."$SignalList_s->{IcuMeasurementStruct}->{IcuSignalNotification}->{content}\n"
                                  . "};\n\n";
                           }
                           else
                           {
                              $PostBuildMeasurementStructures_s .=
                              "static const Icu_SignalEdgeDetectionType $EdgeDetectStruct_s =\n{\n"
                                  . "       NULL_PTR\n"
                                  . "};\n\n";
                           }
                        }
                        else
                        {
                            $PostBuildMeasurementStructures_s .=
                            "static const Icu_SignalEdgeDetectionType $EdgeDetectStruct_s =\n{\n"
                                . "       NULL_PTR\n"
                                . "};\n\n";
                        }
                        $EdgeDetectStruct_s = "&"."$EdgeDetectStruct_s";
                    }
                    elsif ($SignalList_s->{IcuMeasurementMode} eq "ICU_MODE_SIGNAL_MEASUREMENT")
                    {
                        $MeasurementStruct_s = "Icu_Cfg_Cont_${Signal_s}${PbVarName_s}_cst";
                        $PostBuildMeasurementStructures_s .=
                        "static const Icu_SignalMeasurementType $MeasurementStruct_s =\n{\n"
                            . "       $SignalList_s->{IcuMeasurementStruct}->{IcuSignalMeasurementProperty}->{content}\n"
                            . "};\n\n";
                        $MeasurementStruct_s = "&"."$MeasurementStruct_s";
                    }
                    elsif ($SignalList_s->{IcuMeasurementMode} eq "ICU_MODE_TIMESTAMP")
                    {
                        $TimestampStruct_s = "Icu_Cfg_Cont_${Signal_s}${PbVarName_s}_cst";
                        if (exists $SignalList_s->{IcuMeasurementStruct}->{IcuTimestampNotification}->{content})
                        {
                           if (uc($SignalList_s->{IcuMeasurementStruct}->{IcuTimestampNotification}->{content}) ne 'NULL_PTR')
                           {
                              $ExternDeclaration_s = "extern void "."$SignalList_s->{IcuMeasurementStruct}->{IcuTimestampNotification}->{content}"."(void);";
                              $SearchString_s = quotemeta $ExternDeclaration_s;
                              if ($ExternDecForPBContainer_ph->{callback} !~ m/$SearchString_s/)
                              {
                                  $ExternDecForPBContainer_ph->{callback} .= "$ExternDeclaration_s\n";
                              }
                              $PostBuildMeasurementStructures_s .=
                              "static const Icu_TimestampMeasurementType $TimestampStruct_s =\n{\n"
                                  . "       $SignalList_s->{IcuMeasurementStruct}->{IcuTimestampMeasurementProperty}->{content},"
                                  . "  &"."$SignalList_s->{IcuMeasurementStruct}->{IcuTimestampNotification}->{content}\n"
                                  . "};\n\n";
                           }
                           else
                           {
                              $PostBuildMeasurementStructures_s .=
                              "static const Icu_TimestampMeasurementType $TimestampStruct_s =\n{\n"
                                  . "       $SignalList_s->{IcuMeasurementStruct}->{IcuTimestampMeasurementProperty}->{content},"
                                  . "  NULL_PTR\n"
                                  . "};\n\n";
                           }
                           $SearchString_s = quotemeta "extern void Icu_${Signal_s}_Isr_Proc(void);";
                           if ($ExternDecForPBContainer_ph->{isr_proc} !~ m/$SearchString_s/)
                           {
                               $ExternDecForPBContainer_ph->{isr_proc} .= "extern void Icu_${Signal_s}_Isr_Proc(void);\n";
                               $PostBuildIsrPart_s .= "void Icu_${Signal_s}_Isr_Proc(void)\n{\n"
                                                   . "    Icu_Generic_Isr(IcuConf_IcuChannel_${Signal_s});\n}\n\n";
                           }
                        }
                        else
                        {
                            $PostBuildMeasurementStructures_s .=
                            "static const Icu_TimestampMeasurementType $TimestampStruct_s =\n{\n"
                                . "       $SignalList_s->{IcuMeasurementStruct}->{IcuTimestampMeasurementProperty}->{content},"
                                . "  NULL_PTR\n"
                                . "};\n\n";
                        }
                        $TimestampStruct_s = "&"."$TimestampStruct_s";
                    }
                    else
                    {
                        # unknown IcuMeasurementMode
                    }

                    if ($GtmTimerUnit_s eq "GTM_TIM")
                    {
                        $PostBuildConfigContainer_ph->{config_table} .= "        Icu_Prv_HwGtm_e,"
                                                    .  "     $SignalList_s->{IcuChannelId},        "
                                                    .  sprintf( "%-8s ", "TRUE,")
                                                    .  sprintf( "%-28s ", "$SignalList_s->{IcuMeasurementMode},")
                                                    .  sprintf( "%-8s ", "$SignalList_s->{IcuWakeupCapability},")
                                                    .  sprintf( "%-13s ", "$WakeupStruct_s,")
                                                    .  sprintf( "%-17s ", "$EdgeDetectStruct_s,")
                                                    .  sprintf( "%-37s ", "$MeasurementStruct_s,")
                                                    .  sprintf( "%-37s ", "$TimestampStruct_s,")
                                                    .  sprintf( "%9s ", "$SignalList_s->{IcuMaxPeriodTicks}")
                                                    .  " },  // $Signal_s\n";
                        $PostBuildChannelConfig_s .= sprintf("    { %-15s %-30s %8s },\n","${GtmTimerUnit_s},", "rba_Gtm_Tim_${Signal_s},", $SignalList_s->{IcuClockResolution});
                    }
                    else
                    {
                        # signal configured as inofficial dummy by GTM_TIM_UNUSED or unknown string
                        $PostBuildConfigContainer_ph->{config_table} .= "        Icu_Prv_HwGtm_e,"
                                                    .  "     @{$ecucConfig_ph->{$Signal_s}}[0]->{IcuChannelId},        "
                                                    .  sprintf( "%-8s ", "FALSE,")
                                                    .  sprintf( "%-28s ", "ICU_RB_INVALID_MODE,")
                                                    .  sprintf( "%-8s ", "FALSE,")
                                                    .  sprintf( "%-13s ", "NULL_PTR,")
                                                    .  sprintf( "%-17s ", "NULL_PTR,")
                                                    .  sprintf( "%-37s ", "NULL_PTR,")
                                                    .  sprintf( "%-37s ", "NULL_PTR,")
                                                    .  "    0"
                                                    .  " },  // $Signal_s\n";
                        $PostBuildChannelConfig_s .= sprintf("    { %-15s %-30s %8s },\n","GTM_TIM_UNUSED,",  "RBA_GTM_TIM_INVALID_E,", "0");
                    }
                    $SignalDefine_s .= CreateDefine("ICU_FILTER_${Signal_s}${PbVarName_s}", $SignalList_s->{IcuFilterTicks}/40);
                }
                else
                {
                    # signal not found in PbVar, fill container below
                }
            }

            if ($SignalInPbVar_s eq 'FALSE')
            {
                # signal not configured for current PostBuildCfg, implement dummy entries
                $PostBuildConfigContainer_ph->{config_table} .= "    {\n";

                $PostBuildConfigContainer_ph->{config_table} .= "        Icu_Prv_HwGtm_e,"
                                                .  "     @{$ecucConfig_ph->{$Signal_s}}[0]->{IcuChannelId},        "
                                                .  sprintf( "%-8s ", "FALSE,")
                                                .  sprintf( "%-28s ", "ICU_RB_INVALID_MODE,")
                                                .  sprintf( "%-8s ", "FALSE,")
                                                .  sprintf( "%-13s ", "NULL_PTR,")
                                                .  sprintf( "%-17s ", "NULL_PTR,")
                                                .  sprintf( "%-37s ", "NULL_PTR,")
                                                .  sprintf( "%-37s ", "NULL_PTR,")
                                                .  sprintf( "%9s ", "0")
                                                .  " },  // $Signal_s\n";

                $PostBuildChannelConfig_s .= sprintf("    { %-15s %-30s %8s },\n","GTM_TIM_UNUSED,",  "RBA_GTM_TIM_INVALID_E,", "0");
            }
        }
        $PostBuildChannelConfig_s =~ s/,$//;  # remove last comma from string, TODO: beware // rba_Gtm_xxx_$Signal_s unknown
        $PostBuildChannelConfig_s   .= "};\n\n\n\n";

        $PostBuildConfigContainer_ph->{config_table} =~ s/,$//;  # remove last comma from string, TODO: beware // Signal_s
        $PostBuildConfigContainer_ph->{config_table} .= "};\n\n\n\n";

        # create redefinition macro required for PostBuildSelectable configuration approach according to AR4.2.1
        if (scalar(@PbNames_a) > 1)
        {
            $PbReDefs_s .= CreateDefine("Icu_Config" . $PbVarName_s, $PbName_s);
        }
        else
        {
            # special treatment in case only one PB variant is present
            $PbReDefs_s .= CreateDefine("Icu_Config", $PbName_s);
        }

        $ExternDecForPBContainer_ph->{configtype} .= "extern const Icu_ConfigType IcuConfigSet${PbVarName_s};\n";

        $PostBuildChannelConfig_s .= "const Icu_ConfigType IcuConfigSet${PbVarName_s} =\n"
                                      ."{\n"
                                      ."    ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS,\n"
                                      ."    Icu_Cfg_PbChannelConfig${PbVarName_s}_cast,\n"
                                      ."    Icu_Cfg_GtmPbChannelConfig${PbVarName_s}_cast\n"
                                      ."};\n\n";
    }

    $ExternDecForPBContainer_ph->{configtype} = "\n" . $PbReDefs_s . "\n" . $ExternDecForPBContainer_ph->{configtype};

    $PostBuildConfigContainer_ph->{measurement_structures} = $PostBuildMeasurementStructures_s;
    $PostBuildConfigContainer_ph->{isr_proc} = $PostBuildIsrPart_s;
    $PostBuildConfigContainer_ph->{config_table} .= $PostBuildChannelConfig_s;

    return ($SignalDefine_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the post build configuration source file and linkage configuration source file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated c-file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#
# Return:  none
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
    my $dirSource_s                 = $_[0];
    my $dirCFiles_s                 = $_[1];
    my $PostBuildConfigContainer_ph = $_[2];
    my $nameTemplateFile_s          = 'Icu_PBCfg.ct';
    my $nameGenFile_s               = 'Icu_PBCfg.c';
    my $contentsGenFile_s           = '';
    my $nameAction_s                = (caller(1))[3] . "->" . (caller(0))[3];

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/ICU_POSTBUILD_ISR_PROC\/>/$PostBuildConfigContainer_ph->{isr_proc}/;
    $contentsGenFile_s =~ s/<\/ICU_POSTBUILD_CHANNEL_BUFFER\/>/$PostBuildConfigContainer_ph->{channel_buffer}/;
    $contentsGenFile_s =~ s/<\/ICU_POSTBUILD_CONFIG_TABLE\/>/$PostBuildConfigContainer_ph->{config_table}/;
    $contentsGenFile_s =~ s/<\/ICU_POSTBUILD_MEASUREMENT_STRUCTURES\/>/$PostBuildConfigContainer_ph->{measurement_structures}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirCFiles_s . $nameGenFile_s, $contentsGenFile_s);


    ########  Second file Icu_Lcfg.ct
    # Load the template file
    conf_process::Log("Loading template file Icu_Lcfg.ct");

    open(TEMPLATE, '<' . $dirSource_s . "Icu_Lcfg.ct") or conf_process::Exit("ERROR ($nameAction_s): Template file Icu_Lcfg.ct not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);


    # Write the filled out template to the output file
    conf_process::Log("Writing generated file Icu_Lcfg.c");
    conf_process::GenerateFile($dirCFiles_s . "Icu_Lcfg.c", $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GetPbCfgNames: Returns a sorted array of all known PostBuild names
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
#
# Return:  array of all short names of PB variants
#----------------------------------------------------------------------------------------------------------------------
sub GetPbCfgNames
{
    my $ecucConfig_ph = $_[0];
    my %FoundPbCfg;

    foreach my $ecucConfiguredSignals_s (keys(%{$ecucConfig_ph}))
    {
        foreach my $DataSetConfig_h (@{$ecucConfig_ph->{$ecucConfiguredSignals_s}})
        {
           $FoundPbCfg{$DataSetConfig_h->{PostBuildCfg}} = 1;
        }
    }

    return [sort(keys(%FoundPbCfg))];
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: string containing signal defines [IN]
# $_[4]: string containing external declarations [IN]
#
# Return:  none
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information
    my $dirSource_s                = $_[0];
    my $dirDestination_s           = $_[1];
    my $ecucGeneral_ph             = $_[2];
    my $SignalDefine_s             = $_[3];
    my $ExternDecForPBContainer_ph = $_[4];
    my $nameAction_s               = (caller(1))[3] . "->" . (caller(0))[3];
    my $nameTemplateFileH_s        = 'Icu_Cfg.ht';
    my $nameGenFileH_s             = 'Icu_Cfg.h';
    my $nameTemplateFileHpriv_s    = 'Icu_Cbk.ht';
    my $nameGenFileHpriv_s         = 'Icu_Cbk.h';
    my $contentsGenFile_s          = '';
    my $GeneralDefines_s           = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFileH_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFileH_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFileH_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Fill out the Icu_General setting
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_DEV_ERROR_DETECT", (($ecucGeneral_ph->{IcuDevErrorDetect} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_REPORT_WAKEUP_SOURCE", (($ecucGeneral_ph->{IcuReportWakeupSource} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_DE_INIT_API", (($ecucGeneral_ph->{IcuDeInitApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_DISABLE_WAKEUP_API", (($ecucGeneral_ph->{IcuDisableWakeupApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_EDGE_COUNT_API", (($ecucGeneral_ph->{IcuEdgeCountApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_EDGE_DETECT_API", (($ecucGeneral_ph->{IcuEdgeDetectApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_ENABLE_WAKEUP_API", (($ecucGeneral_ph->{IcuEnableWakeupApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_GET_DUTY_CYCLE_VALUES_API", (($ecucGeneral_ph->{IcuGetDutyCycleValuesApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_GET_INPUT_STATE_API", (($ecucGeneral_ph->{IcuGetInputStateApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_GET_TIME_ELAPSED_API", (($ecucGeneral_ph->{IcuGetTimeElapsedApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_SET_MODE_API", (($ecucGeneral_ph->{IcuSetModeApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_SIGNAL_MEASUREMENT_API", (($ecucGeneral_ph->{IcuSignalMeasurementApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_TIMESTAMP_API", (($ecucGeneral_ph->{IcuTimestampApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_GET_VERSION_INFO_API", (($ecucGeneral_ph->{IcuGetVersionInfoApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_WAKEUP_FUNCTIONALITY_API", (($ecucGeneral_ph->{IcuWakeupFunctionalityApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "ICU_CFG_INDEX", (($ecucGeneral_ph->{IcuIndex} != 0) ? $ecucGeneral_ph->{IcuIndex} : '0'));

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/ICU_GENERAL_CONFIG\/>/$GeneralDefines_s/;
    $contentsGenFile_s =~ s/<\/ICU_SIGNAL_DEFINES\/>/$SignalDefine_s/;
    $contentsGenFile_s =~ s/<\/ICU_EXT_DEC\/>/$ExternDecForPBContainer_ph->{configtype}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFileH_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFileH_s, $contentsGenFile_s);

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFileHpriv_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFileHpriv_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFileHpriv_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/ICU_EXT_EDGE_NOTIF\/>/$ExternDecForPBContainer_ph->{callback}/;
    $contentsGenFile_s =~ s/<\/ICU_ISR_PROC\/>/$ExternDecForPBContainer_ph->{isr_proc}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFileHpriv_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFileHpriv_s, $contentsGenFile_s);
}

#######################################################################################################################
##################################################  Validate methods ##################################################
#######################################################################################################################


#----------------------------------------------------------------------------------------------------------------------
# GetGeneralAndApi: Checks the validity of the general configuration data,
# Api data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#
# Return:  prepared hash of enabled or disabled Api and General config setups
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneralAndApi
{
    # Store supplied information and declare result hash
    my $ecuc_ph      = $_[0];
    my %result_h;
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];
    my $ReturnError = '';


    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{IcuGeneral};
    if (!defined($ecucGeneral_ph))
    {
        conf_process::Log(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#   No IcuGeneral section found in ECU configuration parameters!\n" .
            "#   Assuming empty configuration, General settings to STD_OFF.\n" .
            "#\n");

        %result_h = ( IcuDevErrorDetect => '0',
                      IcuIndex => '0',
                      IcuReportWakeupSource => '0'
                    );
    }
    else
    {
        # Validate and store the IcuDevErrorDetect switch
        my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{IcuDevErrorDetect};
        if (!defined($ecucDevErrorDetect_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuGeneral->IcuDevErrorDetect setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuDevErrorDetect} = conf_process::GetBoolean($ecucDevErrorDetect_ph->{content}, 'IcuDevErrorDetect', 'IcuGeneral');
        }

        # Validate and store the IcuIndex switch, not used so far
        my $ecucIcuIndex_ph = $ecucGeneral_ph->{IcuIndex};
        if (!defined($ecucIcuIndex_ph))
        {
            # No IcuGeneral->IcuIndex setting found, set to 0
            $result_h{IcuIndex} = 0;
        }
        else
        {
            $result_h{IcuIndex} = $ecucIcuIndex_ph->{content};
        }


        # Validate and store the IcuReportWakeupSource switch
        my $ecucIcuReportWakeupSource_ph = $ecucGeneral_ph->{IcuReportWakeupSource};
        if (!defined($ecucIcuReportWakeupSource_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuGeneral->IcuReportWakeupSource setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuReportWakeupSource} = conf_process::GetBoolean($ecucIcuReportWakeupSource_ph->{content}, 'IcuReportWakeupSource', 'IcuGeneral');
        }
    }

    my $ecucApiServices_ph = $ecuc_ph->{IcuOptionalApis};
    if (!defined($ecucApiServices_ph))
    {
        conf_process::Log(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#   No IcuOptionalApis section found in ECU configuration parameters!\n" .
            "#   Assuming empty configuration, OptionalApis to STD_OFF.\n" .
            "#\n");

        $result_h{IcuDeInitApi} = '0';
        $result_h{IcuDisableWakeupApi} = '0';
        $result_h{IcuEdgeCountApi} = '0';
        $result_h{IcuEdgeDetectApi} = '0';
        $result_h{IcuEnableWakeupApi} = '0';
        $result_h{IcuGetDutyCycleValuesApi} = '0';
        $result_h{IcuGetInputStateApi} = '0';
        $result_h{IcuGetTimeElapsedApi} = '0';
        $result_h{IcuSetModeApi} = '0';
        $result_h{IcuSignalMeasurementApi} = '0';
        $result_h{IcuTimestampApi} = '0';
        $result_h{IcuGetVersionInfoApi} = '0';
        $result_h{IcuWakeupFunctionalityApi} = '0';
    }
    else
    {
        # Validate and store the IcuDeInitApi switch
        my $ecucIcuDeInitApi_ph = $ecucApiServices_ph->{IcuDeInitApi};
        if (!defined($ecucIcuDeInitApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuDeInitApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuDeInitApi} = conf_process::GetBoolean($ecucIcuDeInitApi_ph->{content}, 'IcuDeInitApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuDisableWakeupApi switch
        my $ecucIcuDisableWakeupApi_ph = $ecucApiServices_ph->{IcuDisableWakeupApi};
        if (!defined($ecucIcuDisableWakeupApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuDisableWakeupApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuDisableWakeupApi} = conf_process::GetBoolean($ecucIcuDisableWakeupApi_ph->{content}, 'IcuDisableWakeupApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuEdgeCountApi switch
        my $ecucIcuEdgeCountApi_ph = $ecucApiServices_ph->{IcuEdgeCountApi};
        if (!defined($ecucIcuEdgeCountApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuEdgeCountApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuEdgeCountApi} = conf_process::GetBoolean($ecucIcuEdgeCountApi_ph->{content}, 'IcuEdgeCountApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuEdgeDetectApi switch
        my $ecucIcuEdgeDetectApi_ph = $ecucApiServices_ph->{IcuEdgeDetectApi};
        if (!defined($ecucIcuEdgeDetectApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuEdgeDetectApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuEdgeDetectApi} = conf_process::GetBoolean($ecucIcuEdgeDetectApi_ph->{content}, 'IcuEdgeDetectApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuEnableWakeupApi switch
        my $ecucIcuEnableWakeupApi_ph = $ecucApiServices_ph->{IcuEnableWakeupApi};
        if (!defined($ecucIcuEnableWakeupApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuEnableWakeupApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuEnableWakeupApi} = conf_process::GetBoolean($ecucIcuEnableWakeupApi_ph->{content}, 'IcuEnableWakeupApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuGetDutyCycleValuesApi switch
        my $ecucIcuGetDutyCycleValuesApi_ph = $ecucApiServices_ph->{IcuGetDutyCycleValuesApi};
        if (!defined($ecucIcuGetDutyCycleValuesApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuGetDutyCycleValuesApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuGetDutyCycleValuesApi} = conf_process::GetBoolean($ecucIcuGetDutyCycleValuesApi_ph->{content}, 'IcuGetDutyCycleValuesApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuGetInputStateApi switch
        my $ecucIcuGetInputStateApi_ph = $ecucApiServices_ph->{IcuGetInputStateApi};
        if (!defined($ecucIcuGetInputStateApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuGetInputStateApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuGetInputStateApi} = conf_process::GetBoolean($ecucIcuGetInputStateApi_ph->{content}, 'IcuGetInputStateApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuGetTimeElapsedApi switch
        my $ecucIcuGetTimeElapsedApi_ph = $ecucApiServices_ph->{IcuGetTimeElapsedApi};
        if (!defined($ecucIcuGetTimeElapsedApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuGetTimeElapsedApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{IcuGetTimeElapsedApi} = conf_process::GetBoolean($ecucIcuGetTimeElapsedApi_ph->{content}, 'IcuGetTimeElapsedApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuSetModeApi switch
        my $ecucIcuSetModeApi_ph = $ecucApiServices_ph->{IcuSetModeApi};
        if (!defined($ecucIcuSetModeApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuSetModeApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
          $result_h{IcuSetModeApi} = conf_process::GetBoolean($ecucIcuSetModeApi_ph->{content}, 'IcuSetModeApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuSignalMeasurementApi switch
        my $ecucIcuSignalMeasurementApi_ph = $ecucApiServices_ph->{IcuSignalMeasurementApi};
        if (!defined($ecucIcuSignalMeasurementApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuSignalMeasurementApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
          $result_h{IcuSignalMeasurementApi} = conf_process::GetBoolean($ecucIcuSignalMeasurementApi_ph->{content}, 'IcuSignalMeasurementApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuTimestampApi switch
        my $ecucIcuTimestampApi_ph = $ecucApiServices_ph->{IcuTimestampApi};
        if (!defined($ecucIcuTimestampApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuTimestampApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
          $result_h{IcuTimestampApi} = conf_process::GetBoolean($ecucIcuTimestampApi_ph->{content}, 'IcuTimestampApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuGetVersionInfoApi switch
        my $ecucIcuGetVersionInfoApi_ph = $ecucApiServices_ph->{IcuGetVersionInfoApi};
        if (!defined($ecucIcuGetVersionInfoApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuGetVersionInfoApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
          $result_h{IcuGetVersionInfoApi} = conf_process::GetBoolean($ecucIcuGetVersionInfoApi_ph->{content}, 'IcuGetVersionInfoApi', 'IcuOptionalApis');
        }

        # Validate and store the IcuWakeupFunctionalityApi switch
        my $ecucIcuWakeupFunctionalityApi_ph = $ecucApiServices_ph->{IcuWakeupFunctionalityApi};
        if (!defined($ecucIcuWakeupFunctionalityApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No IcuOptionalApis->IcuWakeupFunctionalityApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
          $result_h{IcuWakeupFunctionalityApi} = conf_process::GetBoolean($ecucIcuWakeupFunctionalityApi_ph->{content}, 'IcuWakeupFunctionalityApi', 'IcuOptionalApis');
        }

        # always ERRORs present, no INFO
        if ($ReturnError)
        {
            conf_process::Exit("$ReturnError");
        }
    }

    return %result_h;
}
#######################################################################################################################
##################################################  Helper methods ####################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # ToDo since BCT dos not print the path to file where the error occured it might be usefull to have the full path available here
    #use File::Basename;
    # return name of component file
    #return basename(__FILE__)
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

    return sprintf( "#define %-40s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# CalcGtmInfoAndChanSortStruct:
#
# Parameters:
# $_[0]: $ecucConfig_ph [IN]
# $_[1]: $GtmInfo_ph [IN, OUT] reference to hash of Gtm push structure that will be filled here
# $_[2]: $ChanSortStruct_ph [IN, OUT]: reference to hash  of all channels containing arrays of PBVar values
#----------------------------------------------------------------------------------------------------------------------
sub CalcGtmInfoAndChanSortStruct
{
    my $ecucConfig_ph     = $_[0];
    my $GtmInfo_ph        = $_[1];
    my $ChanSortStruct_ph = $_[2];
    my $PbVar_count_s = 0;
    my $ReturnError='';

    %$GtmInfo_ph = (
        'rba_Gtm__KEY'  => {'content' => 'rba_Gtm'},
    );

    # Loop over all available PostBuild configurations, means each array index
    foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
    {
        my @IcuTimList;
        my $PbVarName_s = $ecucPostBuildConfig_ph->{IcuConfigSet__KEY}{content};

        $PbVarName_s =~ m/^IcuConfigSet(.*)$/;
        $PbVarName_s = $1;

        # Loop over all available channel configurations
        foreach my $ecucIcuChannel_ph (@{$ecucPostBuildConfig_ph->{IcuChannel}}) # array of channel information
        {
            my $clock_number;
            my $clock_resolution;
            my $gtm_ctrl_reg = hex("0x510001"); # FLT deglitch up/down + enable, mode TPWM, TIM enable = 1,
            my $MaxPeriod;
            my $MaxPeriodTicks;
            my $irq_name = "Icu_".$ecucIcuChannel_ph->{IcuChannel__KEY}{content}."_Isr_Proc";
            my $timer_module;
            my $measurement_mode;
            my $measurement_struct_h;
            my $filter_time = $ecucIcuChannel_ph->{IcuRbFilterTime}{content};
            my $gtm_tdu_reg = 0;  # TDU disable, not valid for maxperiod detection, because counter is reset at both edges

            # check content of mandatory tags

            # tag IcuRbTimerUnit is mandatory, "not exists" can happen for Generate action
            if (!(exists $ecucIcuChannel_ph->{IcuRbTimerUnit}->{content}))
            {
                $timer_module = 'GTM_TIM_UNUSED';
            }
            else
            {
                $timer_module = uc($ecucIcuChannel_ph->{IcuRbTimerUnit}->{content});
                if (($timer_module ne 'GTM_TIM') && ($timer_module ne 'GTM_TIM_UNUSED'))
                {
                    $ReturnError .= "ERROR: Unknown TimerUnit ("
                                 . $ecucIcuChannel_ph->{IcuRbTimerUnit}{content}
                                 . ") for $ecucIcuChannel_ph->{IcuChannel__KEY}{content}\n";
                    $timer_module = 'GTM_TIM_UNUSED';
                }
            }

            if (!(exists $ecucIcuChannel_ph->{IcuWakeupCapability}->{content}))
            {
                $ecucIcuChannel_ph->{IcuWakeupCapability}->{content} = 'FALSE';
            }
            else
            {
                # false to FALSE if edit manually in text editor
                $ecucIcuChannel_ph->{IcuWakeupCapability}->{content} = uc($ecucIcuChannel_ph->{IcuWakeupCapability}->{content});
            }
            # mandatory parameter, detected in Icu_CheckChannelConfigData() if missing
            $measurement_mode = $ecucIcuChannel_ph->{IcuMeasurementMode}{content};
            # mandatory parameter, detected in Icu_CheckChannelConfigData() if missing
            $MaxPeriod = ($ecucIcuChannel_ph->{IcuRbMaxPeriod}{content});

            if ($MaxPeriod !~ m/^[0-9]+(\.[0-9]*)?([eE]([+\-]?)[0-9]+)?$/)
            {
                # Allowed strings are 0.0001 or 1.0E-6 or 2
                $ReturnError .= "ERROR: Invalid float format for MaxPeriod ("
                             . $MaxPeriod
                             . ")[s] for $ecucIcuChannel_ph->{IcuChannel__KEY}{content}\n";
                $MaxPeriod = 6.0;
            }

            if ($timer_module =~ m/^GTM_TIM$/)  # must not match TIM_UNUSED
            {
                $clock_number = 0;
                $clock_resolution = 25;
                if ($MaxPeriod > 0.419)   # greater [s] ?
                {
                    $clock_number = 2;
                    $clock_resolution = 400;
                    if ($MaxPeriod > 6.71)   # greater 6.71s ?
                    {
                      $ReturnError .= "ERROR: Maximum period configured ("
                                   . $MaxPeriod
                                   . ")[s] for $ecucIcuChannel_ph->{IcuChannel__KEY}{content}\n"
                                   . "cannot be achieved at run time\n"
                                   . "because GTM TIMs are limited to 6.71s \n";
                    }
                }
                #$gtm_ctrl_reg += 0; # TIM Mode TPWM=0
            }
            elsif ($timer_module =~ m/TIM_UNUSED/)
            {
                $clock_number = 0;
                $clock_resolution = 25;
                $MaxPeriod = 0.419;
            }

            if ($measurement_mode eq "ICU_MODE_TIMESTAMP")
            {
                # mode Timestamp means GPRx is fed by TBU_TS0 [400ns],
                # setup as clock_resolution for further ticks2us calculations
                # set CNT timing also to [400ns] = clock2, MaxPeriod does not matter
                $clock_number = 2;
                $clock_resolution = 400;

                # no need for a McuRbMachineSubType anymore, but present as example
                # leave bamf input data for further usage
                # my $xMcu_ph = conf_process::Pop("Mcu");
                # if ( $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content} ne "MCU_RB_IFX_UC1_DEV3_PRE" )

                # check for TIM0, bit7 setting means
                # 0 = Use TBU_TS0x(23..0) to store in TIM0_CH[x]_GPRx [50ns]
                # 1 = Use TBU_TS0x(26..3) to store in TIM0_CH[x]_GPRx [400ns]
                # For TIM1,2,3,4,5,6,7 TBU_TS0 is fixed [400ns], bit 7 is reserved, should be written as 0
                $gtm_ctrl_reg += hex("0x80"); # temporary set always bit7=1, also for TIM1,2,3,...
                                              # because TIM number is unknown here
                # errata GTM-IP-92 for IFX_DEV3_PRE
                # Bit 7 exists in TIMx_CH[0]_CTRL and is functional,
                # do not write bit7=1, because TBU_TS0(23..0) is setup to 400ns
            }
            $gtm_ctrl_reg += ($clock_number) * hex("0x1000000") ; # CLK_SEL = ctrl[26..24]

            # mandatory parameter, detected in Icu_CheckChannelConfigData() if missing
            if ($ecucIcuChannel_ph->{IcuDefaultStartEdge}{content} eq "ICU_BOTH_EDGES")
            {
                if ($measurement_mode eq "ICU_MODE_SIGNAL_MEASUREMENT")
                {
                    conf_process::Exit("For period measurement ICU_BOTH_EDGES is not allowed ");
                }
                else
                {   # only allowed for mode timestamp for now
                    $gtm_ctrl_reg += hex("0x4000"); # ISL = 1, DSL = d.c.
                }
            }
            elsif ($ecucIcuChannel_ph->{IcuDefaultStartEdge}{content} eq "ICU_RISING_EDGE")
            {
                $gtm_ctrl_reg += hex("0x2000");  # ISL=0, DSL=1
            }
            else
            {
                # ICU_FALLING_EDGE means DSL=0
            }

            if ($measurement_mode eq "ICU_MODE_SIGNAL_MEASUREMENT")
            {
                $gtm_ctrl_reg += hex("0xF00");   # GPR select (CNT(S))
                # $gtm_ctrl_reg += 0;    # mode TPWM
                $measurement_struct_h = $ecucIcuChannel_ph->{IcuSignalMeasurement}
            }
            elsif ($measurement_mode eq "ICU_MODE_TIMESTAMP")
            {
                # ICU_MODE_TIMESTAMP means GPR select = 0 (TBU_TS0)
                $gtm_ctrl_reg += 4;      # mode TIEM for TIMESTAMP
                $measurement_struct_h = $ecucIcuChannel_ph->{IcuTimestampMeasurement}
            }
            elsif ($measurement_mode eq "ICU_MODE_SIGNAL_EDGE_DETECT")
            {
                # ICU_MODE_SIGNAL_EDGE_DETECT means GPR select = 0 (TBU_TS0)
                $gtm_ctrl_reg += 4;      # mode TIEM for EDGE_DETECT
                $measurement_struct_h = $ecucIcuChannel_ph->{IcuSignalEdgeDetection}
            }

            $MaxPeriodTicks = int((($MaxPeriod * 1000000000 ) / $clock_resolution) + 0.5);

            # filter [us] to [clk0 ticks]
            # FLT_CNT_FRQ set always to 0, filter counts with CMU_CLK0 [25ns]
            $filter_time = ($filter_time * 40);

            my $ecucIcuChannel_ShortName_s = $ecucIcuChannel_ph->{IcuChannel__KEY}{content};

            if ($timer_module ne "GTM_TIM_UNUSED")
            {
                # TODO: push irq_name only, if timestamp or edge notification enabled ?
                push (@IcuTimList,
                {
                        'rba_Gtm_Tim__KEY'    => {'content' => $ecucIcuChannel_ShortName_s},
                        'rba_Gtm_Tim_4_Ctrl'  => {'content' => $gtm_ctrl_reg},
                        'rba_Gtm_Tim_6_Tdu'   => {'content' => $gtm_tdu_reg},
                        'rba_Gtm_Tim_7_FltRe' => {'content' => $filter_time},
                        'rba_Gtm_Tim_8_FltFe' => {'content' => $filter_time},
                        'rba_Gtm_Tim_9_Irq'   => {'content' => $irq_name}
                });

            }

            push(   @{$$ChanSortStruct_ph{$ecucIcuChannel_ShortName_s}},
                    {
                    'IcuChannelId'          => $ecucIcuChannel_ph->{IcuChannelId}{content},
                    'PostBuildCfg'          => $ecucPostBuildConfig_ph->{IcuConfigSet__KEY}{content},
                    'PbCfg_Module'          => $ecucIcuChannel_ph->{Module},
                    'PbCfg_FileRef'         => $ecucIcuChannel_ph->{FileRef},
                    'IcuMeasurementMode'    => $ecucIcuChannel_ph->{IcuMeasurementMode}{content},
                    'IcuMaxPeriodTicks'     => $MaxPeriodTicks,
                    'IcuClockNumber'        => $clock_number,
                    'IcuClockResolution'    => $clock_resolution,
                    'IcuDefaultStartEdge'   => $ecucIcuChannel_ph->{IcuDefaultStartEdge}{content},
                    'IcuTimerUnit'          => $timer_module,
                    'IcuWakeupCapability'   => $ecucIcuChannel_ph->{IcuWakeupCapability}{content},
                    'IcuMeasurementStruct'  => $measurement_struct_h,
                    'IcuFilterTicks'        => $filter_time,
                    'IcuGtmCtrl'            => $gtm_ctrl_reg
                    }
                );

        } # loop IcuChannel

        $$GtmInfo_ph{rba_Gtm_Config}[$PbVar_count_s]->{rba_Gtm_Config__KEY}{content} = "rba_Gtm_Config$PbVarName_s";

        push (@{$$GtmInfo_ph{rba_Gtm_Config}[$PbVar_count_s]->{rba_Gtm_Tim}}, @IcuTimList);

        $PbVar_count_s +=1;
    } # loop PostBuildConfig_ph

    if ($ReturnError)
    {
        conf_process::Exit("ICU Errors present \n $ReturnError");
    }
}

#-----------------------------------------------------------------------------------------------------------------------
# Prepare AUTOSAR configuration (add IDs)
#-----------------------------------------------------------------------------------------------------------------------
sub Prepare
{
    my $path_Reports_s  = $_[1][6];

    # Create initial log entry
    my $nameAction_s = 'Icu_Prepare';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('Icu');

    # Check if Icu configuration is available
    if(defined $ecuc_ph)
    {
        my %ChanSortStruct_h  = ();
        my $ChanSortStruct_ph = \%ChanSortStruct_h;

        # Get config set information from ECUC values
        my $ecucConfig_ph = $ecuc_ph->{IcuConfigSet};
        my $ReturnError = CheckChannelConfigData($ecucConfig_ph);

        if ($ReturnError)
        {
            if($ReturnError =~ m/ERROR:/)
            {
                conf_process::Exit("ICU Errors present \n $ReturnError");
            }
            else
            {
                conf_process::Log("ICU Default Settings present \n $ReturnError");
            }
        }


        # Loop over all available PostBuild configurations, means each array index and collect channels
        foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
        {
            # Loop over all available channel configurations
            foreach my $ecucIcuChannel_ph (@{$ecucPostBuildConfig_ph->{IcuChannel}}) # array of channel information
            {
                push(   @{$$ChanSortStruct_ph{$ecucIcuChannel_ph->{IcuChannel__KEY}{content}}},
                        {
                        'IcuChannelId'          => undef
                        }
                    );
            }
        }

        # take hash of signals, sort them by name, calculate and write a ChanId ( 0 ... maxsignals)
        my $ChanIdCalculated = 0;
        foreach my $SortedChan_h (sort(keys(%ChanSortStruct_h))) # get signal names sorted
        {
            foreach my $PbVarEntry_h (@{$ChanSortStruct_h{$SortedChan_h}})
            {
                $PbVarEntry_h->{IcuChannelId} = $ChanIdCalculated; # next number
            }
            $ChanIdCalculated += 1;
        }

        my @IcuConfigSet;
        my %IcuPushBody_h =
        (
            'Icu__KEY'      => {'content' => 'Icu'},
            'IcuConfigSet'      => \@IcuConfigSet,     # first the reference, then fill the content
        );

        foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
        {
            my @ChanListPush;
            foreach my $ecucIcuChannel_ph (@{$ecucPostBuildConfig_ph->{IcuChannel}})
            {
                # if a channel is configured in minimum one configset, it is available in array element [0]
                $ecucIcuChannel_ph->{IcuChannelId}{content} = (@{$ChanSortStruct_h{$ecucIcuChannel_ph->{IcuChannel__KEY}{content}}}[0]->{IcuChannelId});

                push (@ChanListPush,
                {
                    'IcuChannel__KEY'  => {'content' => $ecucIcuChannel_ph->{IcuChannel__KEY}{content}},
                    'IcuChannelId'     => {'content' => $ecucIcuChannel_ph->{IcuChannelId}{content}}
                });
            }
            push (@IcuConfigSet,
            {
                'IcuConfigSet__KEY'     => {'content' => $ecucPostBuildConfig_ph->{IcuConfigSet__KEY}{content}},
                'IcuChannel'     => \@ChanListPush,
                'IcuMaxChannel'     => {'content' => $ChanIdCalculated }
            });
        }

        #conf_process::CreateDumpFile("$path_Reports_s/global_hash_Icuprepare.txt");
        #conf_process::CreateDumpFile("$path_Reports_s/Icu_Dump.txt", "Icu");

        # push channel ids into BCT config sets
        conf_process::Push(
          "Icu",
          ["Icu"],
           \%IcuPushBody_h,
          '/AUTOSAR_Icu/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("No Icu (MCAL) configuration present.\nNothing prepared.\n");
    }

    # Create final log entry
    conf_process::Log("Icu Prepare finished");
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}

