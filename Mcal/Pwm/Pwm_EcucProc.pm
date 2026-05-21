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
# Script used to generate configuration files for MCAL Pwm module:
# - Pwm_Cfg.h
# - Pwm_PBCfg.c
# - Pwm_Cbk.h
# - Pwm_Lcfg.c
#
# The script checks if the configuration is valid and forwards signal information to rba_Gtm.
#
#
# Author: CDG-SMT/ESS2 - Teckenburg
####################################################################################################

package Pwm_EcucProc;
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
    my $nameAction_s = 'Pwm_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('Pwm');

    # Check if Pwm configuration is available
    if(defined $ecuc_ph)
    {
        my %GtmInfo_h;
        # Get config set information from ECUC values
        my $ecucConfig_ph = $ecuc_ph->{PwmChannelConfigSet};

        # calculate %ChanSortStruct_h and %GtmInfo_h by $ecucConfig_ph,
        my %ChanSortStruct_h = ();  # dummy here
        CalcGtmInfoAndChanSortStruct($ecucConfig_ph, \%GtmInfo_h, \%ChanSortStruct_h);

        conf_process::Push("Pwm",
                           ["rba_Gtm"],
                           \%GtmInfo_h,
                            '/RB/RBA/rba_Gtm/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("No Pwm (MCAL) configuration present.\nNothing forwarded.\n");
    }

    # Create final log entry
    conf_process::Log("Pwm Forward finished");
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
        foreach my $Channel_h (@{$PbCfg_s->{PwmChannel}}) # get each array element [0], [1], ...
        {
            if ((exists $Channel_h->{PwmChannelId}->{content}))
            {
                $ErrorString_s .= "ERROR: PwmChannelId will be calculated automatically, please remove ! \n".
                                  "Location: $PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
            }
            if (!(exists $Channel_h->{PwmChannelClass}->{content}))
            {
                $ErrorString_s .= "ERROR: PwmChannelClass missing for ".
                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                $Channel_h->{PwmChannelClass}->{content} = '';
            }
            if (!(exists $Channel_h->{PwmDutycycleDefault}->{content}))
            {
                $ErrorString_s .= "ERROR: PwmDutycycleDefault missing for ".
                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                $Channel_h->{PwmDutycycleDefault}->{content} = '';
            }
            if (!(exists $Channel_h->{PwmIdleState}->{content}))
            {
                $ErrorString_s .= "ERROR: PwmIdleState missing for ".
                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                $Channel_h->{PwmIdleState}->{content} = '';
            }
            if (!(exists $Channel_h->{PwmNotification}->{content}))
            {
                # optional PwmNotification / Callback
                $Channel_h->{PwmNotification}->{content} = '';
            }
            if (!(exists $Channel_h->{PwmPeriodDefault}->{content}))
            {
                $ErrorString_s .= "ERROR: PwmPeriodDefault missing for ".
                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                $Channel_h->{PwmPeriodDefault}->{content} = '';
            }
            if (!(exists $Channel_h->{PwmPolarity}->{content}))
            {
                $ErrorString_s .= "ERROR: PwmPolarity missing for ".
                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                $Channel_h->{PwmPolarity}->{content} = '';
            }
            if (!(exists $Channel_h->{PwmRbMaxPeriod}->{content}))
            {
                # No MaxPeriod Configuration, set MaxPeriod = PeriodDefault if valid float format
                if ($Channel_h->{PwmPeriodDefault}->{content} !~ m/^[0-9]+(\.[0-9]*)?([eE]([+\-]?)[0-9]+)?$/)
                {
                    # Allowed strings are 0.0001 or 1.0E-6 or 2
                    $ErrorString_s .= "ERROR: Invalid float format for PwmPeriodDefault (".
                                       $Channel_h->{PwmPeriodDefault}->{content}.
                                      ")[s] for $PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}{content}\n".
                                      "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                    $Channel_h->{PwmRbMaxPeriod}->{content} = 6.0;
                }
                else
                {
                    $Channel_h->{PwmRbMaxPeriod}->{content} = $Channel_h->{PwmPeriodDefault}->{content};
                }
                $ErrorString_s .= "INFO: PwmRbMaxPeriod missing for ".
                                    "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                    "in file: $Channel_h->{FileRef} \n".
                                    "Setting to PwmPeriodDefault $Channel_h->{PwmPeriodDefault}->{content}(s) \n-----------------------------------------\n";
            }
            if (!(exists $Channel_h->{PwmRbMinPeriod}->{content}))
            {
                # No MinPeriod Configuration, set MinPeriod = PeriodDefault if valid float format
                if ($Channel_h->{PwmPeriodDefault}->{content} !~ m/^[0-9]+(\.[0-9]*)?([eE]([+\-]?)[0-9]+)?$/)
                {
                    # Allowed strings are 0.0001 or 1.0E-6 or 2
                    $ErrorString_s .= "ERROR: Invalid float format for PwmPeriodDefault (".
                                       $Channel_h->{PwmPeriodDefault}{content}.
                                      ")[s] for $PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}{content}\n".
                                      "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                    $Channel_h->{PwmRbMinPeriod}->{content} = 6.0;
                }
                else
                {
                    $Channel_h->{PwmRbMinPeriod}->{content} = $Channel_h->{PwmPeriodDefault}->{content};
                }
                $ErrorString_s .= "INFO: PwmRbMinPeriod missing for ".
                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n".
                                  "Setting to PwmPeriodDefault $Channel_h->{PwmPeriodDefault}->{content}(s) \n-----------------------------------------\n";
            }
            if (!(exists $Channel_h->{PwmRbTimebase}->{content}))
            {
                $ErrorString_s .= "INFO: PwmRbTimebase missing for ".
                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n".
                                  "Setting to Default PWM_TIME \n-----------------------------------------\n";
                $Channel_h->{PwmRbTimebase}->{content} = 'PWM_TIME';
            }
            else
            {
                if (uc($Channel_h->{PwmRbTimebase}->{content}) ne 'PWM_TIME')
                {
                    $ErrorString_s .= "ERROR: PwmRbTimebase = PWM_ANGLE is not supported yet !\n".
                                      "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                      "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";
                }

            }
            if (!(exists $Channel_h->{PwmRbTimerUnit}->{content}))
            {
                $ErrorString_s .= "INFO: PwmRbTimerUnit missing for ".
                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content}, signal $Channel_h->{PwmChannel__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n".
                                  "Setting to DUMMY,   GTM_XTOM_UNUSED \n-----------------------------------------\n";
                $Channel_h->{PwmRbTimerUnit}->{content} = 'GTM_XTOM_UNUSED';
            }
            if (($Channel_h->{PwmChannelClass}->{content} eq "PWM_FIXED_PERIOD_SHIFTED"))
            {
                #  check for Shift Container
                if (!(exists $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftMasterChannel}->{content}))
                {
                    $ErrorString_s .= "ERROR: Configuration Container PwmRbShiftContainer missing\n".
                                      "Your signal $Channel_h->{PwmChannel__KEY}->{content} has channel class $Channel_h->{PwmChannelClass}->{content} \n".
                                      "in $PbCfg_s->{PwmChannelConfigSet__KEY}->{content} in file $Channel_h->{FileRef} \n".
                                      "This channel class is enabled now e.g. for shifted ADC trigger but needs additional information (offset, master channel, etc)\n".
                                      "Please configure this container or set channel class to PWM_FIXED_PERIOD if your signal is a normal Pwm out\n".
                                      "-----------------------------------------\n";
                    $Channel_h->{PwmChannelClass}->{content} = "PWM_FIXED_PERIOD_SHIFTED";
                }
                else
                {
                    if (!(exists $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftIndependentApi}->{content}))
                    {
                        $ErrorString_s .= "INFO: PwmRbShiftIndependentApi is missing in Configuration Container PwmRbShiftContainer\n".
                                          "Your signal $Channel_h->{PwmChannel__KEY}->{content} has channel class $Channel_h->{PwmChannelClass}->{content} in ".
                                          "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content} in file: $Channel_h->{FileRef} \n".
                                          "Setting to FALSE as default value\n".
                                          "-----------------------------------------\n";
                        $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftIndependentApi}->{content} = 'FALSE';
                    }
                    if (!(exists $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftManualStart}->{content}))
                    {
                        $ErrorString_s .= "INFO: PwmRbShiftManualStart is missing in Configuration Container PwmRbShiftContainer\n".
                                          "Your signal $Channel_h->{PwmChannel__KEY}->{content} has channel class $Channel_h->{PwmChannelClass}->{content} in ".
                                          "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content} in file: $Channel_h->{FileRef} \n".
                                          "Setting to FALSE as default value\n".
                                          "-----------------------------------------\n";
                        $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftManualStart}->{content} = 'FALSE';
                    }
                    if (!(exists $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftSigGroupAlignment}->{content}))
                    {
                        $ErrorString_s .= "INFO: PwmRbShiftSigGroupAlignment is missing in Configuration Container PwmRbShiftContainer\n".
                                          "Your signal $Channel_h->{PwmChannel__KEY}->{content} has channel class $Channel_h->{PwmChannelClass}->{content} in ".
                                          "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content} in file: $Channel_h->{FileRef} \n".
                                          "This channel is set to default Pwm behaviour: PWM_LEFT_ALIGNED\n".
                                          "-----------------------------------------\n";
                        $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftSigGroupAlignment}->{content} = 'PWM_LEFT_ALIGNED';

                        if (!(exists $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftOffset}->{content}))
                        {
                            $ErrorString_s .= "ERROR: PwmRbShiftOffset is missing in Configuration Container PwmRbShiftContainer\n".
                                              "Your signal $Channel_h->{PwmChannel__KEY}->{content} has channel class $Channel_h->{PwmChannelClass}->{content} in ".
                                              "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content} in file: $Channel_h->{FileRef} \n".
                                              "This channel class is enabled now e.g. for shifted ADC trigger but needs additional information PwmRbShiftOffset\n".
                                              "if not configured as PWM_CENTER_ALIGNED\n".
                                              "-----------------------------------------\n";
                        }
                    }
                    else
                    {
                        if ($Channel_h->{PwmRbShiftContainer}->{PwmRbShiftSigGroupAlignment}->{content} eq "PWM_LEFT_ALIGNED")
                        {
                            if (!(exists $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftOffset}->{content}))
                            {
                                $ErrorString_s .= "ERROR: PwmRbShiftOffset is missing in Configuration Container PwmRbShiftContainer\n".
                                                  "Your signal $Channel_h->{PwmChannel__KEY}->{content} has channel class $Channel_h->{PwmChannelClass}->{content} in ".
                                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content} in file: $Channel_h->{FileRef} \n".
                                                  "This channel class is enabled now e.g. for shifted ADC trigger but needs additional information PwmRbShiftOffset\n".
                                                  "if configured as PWM_LEFT_ALIGNED\n".
                                                  "-----------------------------------------\n";
                            }
                        }
                        else
                        {
                            # PWM_CENTER_ALIGNED
                            if (exists $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftOffset}->{content})
                            {
                                $ErrorString_s .= "INFO: PwmRbShiftOffset makes no sense for PWM_CENTER_ALIGNED and will be ignored, Configuration Container PwmRbShiftContainer\n".
                                                  "Your signal $Channel_h->{PwmChannel__KEY}->{content} has channel class $Channel_h->{PwmChannelClass}->{content} in ".
                                                  "$PbCfg_s->{PwmChannelConfigSet__KEY}->{content} in file: $Channel_h->{FileRef} \n".
                                                  "-----------------------------------------\n";
                                $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftOffset}->{content} = 0;
                            }

                        }

                    }
                    #if ($Channel_h->{PwmRbShiftContainer}->{PwmRbShiftMasterChannel}->{content} gt $Channel_h->{PwmChannel__KEY}->{content})
                    #{
                    #    $ErrorString_s .= "INFO: Wrong alphabetical order for Shifted Channel feature: ".
                    #                      "$Channel_h->{PwmChannel__KEY}->{content} < $Channel_h->{PwmRbShiftContainer}->{PwmRbShiftMasterChannel}->{content}\n".
                    #                      "Change your Shifted Channel name $Channel_h->{PwmChannel__KEY}->{content} ".
                    #                      "into something that is sorted alphabetically after Master channel ".
                    #                      "$Channel_h->{PwmRbShiftContainer}->{PwmRbShiftMasterChannel}->{content}\n".
                    #                      "-----------------------------------------\n";
                    #}

                }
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
                                      "channel_buffer", '',
                                      "config_table", '' );
    my %ExternDecForPBContainer_h = ( "callback", '',
                                      "isr_proc", '',
                                      "configtype", '' );

    conf_process::Log("Start " . WhoAmI() . " script");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("Pwm");

    # Debug output of PWM HASH
    # print Dumper( \$ecuc_ph );

    # Check if there is Pwm configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        %ecucGeneral_h = GetGeneralAndApi($ecuc_ph);

        # Get config set information from ECUC values
        my $ecucConfig_ph = $ecuc_ph->{PwmChannelConfigSet}; # array of configsets

        # calculate %ChanSortStruct_h and %GtmInfo_h by $ecucConfig_ph,
        my %GtmInfo_h = (); # dummy here
        CalcGtmInfoAndChanSortStruct($ecucConfig_ph, \%GtmInfo_h, \%ChanSortStruct_h);
    }
    else
    {
        # output artefacts are given in bamf, so they must be generated (empty),
        # otherwise confprocess aborts with error message
        conf_process::Log("No Pwm (MCAL) configuration present, but BAMF is executed.\nTherefor dummy cfg files are generated.\n");

        my %dummy_h = ();
        %ecucGeneral_h = GetGeneralAndApi(\%dummy_h);
    }

    my $SignalDefine_s = GenerateConfigData(\%ChanSortStruct_h, \%PostBuildConfigContainer_h, \%ExternDecForPBContainer_h);

    # Invoke the actual generator methods
    GenerateCfgH($path_scripts_s, $path_headers_s, \%ecucGeneral_h, $SignalDefine_s, \%ExternDecForPBContainer_h);
    GenerateCfgC($path_scripts_s, $path_csources_s, \%PostBuildConfigContainer_h);

    conf_process::Log("File generation finished.");
    #conf_process::CreateDumpFile("$path_Reports_s/global_hash_Pwmgenerate.txt");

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
    my $PostBuildChannelConfig_s    = '';
    my $PostBuildIsrPart_s          = '';
    my $PostBuildShiftChannels_s    = '';
    my $SignalDefineIdx_s = 0;
    my $AllSignalCount    = 0;
    my $GtmSignalCount    = 0;
    my %StartOffsetHash_h = ();
    my %SlaveShiftHash_h = ();
    my $ShiftChanString='';
    my $ShiftChanDefines='';
    my @PbNames_a;
    my $PbReDefs_s = "";
    my $ShiftGroupCenterAligned_s = 0;  # default alignment configuration for API SetGroup() is set to PWM_LEFT_ALIGNED

    $PostBuildConfigContainer_ph->{channel_buffer} = "#if (PWM_CFG_PB_NUMBER_OF_LOGIC_GTM_PWM_CHANNELS > 0)\n"
                                    . "// init values of runtime buffer depend on postbuild config and will be filled during init\n"
                                    . "Pwm_ChannelBufferType_tst Pwm_PBcfg_ChannelBuffer_ast[PWM_CFG_PB_NUMBER_OF_LOGIC_GTM_PWM_CHANNELS] =\n"
                                    . "{ // period, pulse, per_old, pul_old, next_per, tb0, offset, notification,      master, notif_enable, stop, immediate\n";

    # Create signal #define
    foreach my $Signal_s (sort(keys(%$ecucConfig_ph)))
    {
        $SignalDefine_s .= CreateDefine("PwmConf_PwmChannel_" . $Signal_s, "$ecucConfig_ph->{$Signal_s}[0]->{PwmChannelId}");
        $AllSignalCount += 1;
#        $GtmSignalCount += 1 if ($ecucConfig_ph->{$Signal_s}[0]->{PwmChannelId} eq "GTM_????");  # implement if other timer modules are used
        $PostBuildConfigContainer_ph->{channel_buffer} .= "   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 },\n"
    }

    $PostBuildConfigContainer_ph->{channel_buffer} =~ s/,$//;  # remove last comma from string
    $PostBuildConfigContainer_ph->{channel_buffer} .= "};\n"
                                    . "#else\n"
                                    . "Pwm_ChannelBufferType_tst Pwm_PBcfg_ChannelBuffer_ast[1] =\n"
                                    . "{{ 0, 0, 0, 0, 0, 0, 0, PWM_RB_INVALID_EDGE, 0, FALSE, FALSE, 0 }};\n"
                                    . "#endif\n\n";

    $GtmSignalCount = $AllSignalCount;  # temporary if no other timer modules are used
    $SignalDefine_s .= "\n".CreateDefine("PWM_CFG_PB_NUMBER_OF_LOGIC_PWM_CHANNELS", $AllSignalCount);
    $SignalDefine_s .= CreateDefine("PWM_CFG_PB_NUMBER_OF_LOGIC_GTM_PWM_CHANNELS", $GtmSignalCount);
    $SignalDefine_s .= "\n/* Bit coded channel enable for StartOffset feature */";

    $PostBuildIsrPart_s .= "// As a preparation all signals with a configured notification function get their OS routine here\n"
                         . "// Implicit naming convention for interrupt service routine: Pwm_<shortname>_Isr_Proc\n";

    # Get all postbuild config names
    @PbNames_a = @{GetPbCfgNames($ecucConfig_ph)};

    # Create external declaration and the PostBuildConfigContainer
    foreach my $PbName_s (@PbNames_a)
    {
        my $StartOffsetDefine_s = '';
        $PbName_s =~ m/^PwmChannelConfigSet(.*)$/;
        my $PbVarName_s = $1;

        $PostBuildConfigContainer_ph->{config_table} .= "static const Pwm_Prv_ChannelConfig_tst Pwm_Cfg_PbChannelConfig${PbVarName_s}_cast[PWM_CFG_PB_NUMBER_OF_LOGIC_PWM_CHANNELS] =\n"
                                      .  "{\n"
                                      .  "    //  Notification function pointer\n"
                                      .  "    //  HW peripheral  HW peripheral  Channel used/  Default/init    Default/init DC  Polarity              Idle state            Channel class        Shift information\n"
                                      .  "    //                 channel index     active?     period [ticks]  pulse [ticks]\n";


        $PostBuildChannelConfig_s .= "static const Pwm_Prv_GtmChannelConfig_tst Pwm_Cfg_GtmPbChannelConfig${PbVarName_s}_cast[PWM_CFG_PB_NUMBER_OF_LOGIC_PWM_CHANNELS] =\n"
                                      .  "{\n"
                                      .  "   // Timer,           rba_Gtm_ChanId,                                ClockRes\n";

        $SignalDefine_s .= "\n#define PWM_CFG_PB_STARTOFFSET_CHANNEL_ENABLE". uc($PbVarName_s) ."   ";

        foreach my $Signal_s (sort(keys(%$ecucConfig_ph)))
        {
            my $SignalInPbVar_s='FALSE';

            # get signal structs of all PBVars
            foreach my $SignalList_s (@{$ecucConfig_ph->{$Signal_s}})
            {
                # check signals of current PBVar only and configured as GTM_TOM / GTM_ATOM
                if ( ($SignalList_s->{PostBuildCfg} eq $PbName_s) )
                {
                    # signal configured in current PostBuildCfg
                    my $ExternDeclaration_s = "";
                    my $SearchString_s = "";
                    my $GtmTimerUnit_s;

                    $SignalInPbVar_s = 'TRUE';
                    if ( ($SignalList_s->{PwmTimerUnit}))
                    {
                        $GtmTimerUnit_s = $SignalList_s->{PwmTimerUnit};
                    }
                    else
                    {
                        $GtmTimerUnit_s = 'GTM_XTOM_UNUSED';
                    }

                    if ( (defined $SignalList_s->{PwmNotification}) && ($SignalList_s->{PwmNotification} ne '') )
                    {
                       if (uc($SignalList_s->{PwmNotification}) ne 'NULL_PTR')
                       {

                          $PostBuildConfigContainer_ph->{config_table} .= "    {\n"
                                              .  "#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)\n"
                                              .  "        &"."$SignalList_s->{PwmNotification},\n"
                                              .  "#endif\n";

                          $ExternDeclaration_s = "extern void "."$SignalList_s->{PwmNotification}"."(void);";
                          $SearchString_s = quotemeta $ExternDeclaration_s;

                          if ($ExternDecForPBContainer_ph->{callback} !~ m/$SearchString_s/)
                          {
                              $ExternDecForPBContainer_ph->{callback} .= "$ExternDeclaration_s\n";
                          }
                       }
                       else
                       {
                          $PostBuildConfigContainer_ph->{config_table} .= "    {\n"
                                              .  "#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)\n"
                                              .  "        NULL_PTR,\n"
                                              .  "#endif\n";
                       }

                       $ExternDeclaration_s = "extern void Pwm_${Signal_s}_Isr_Proc(void);";
                       $SearchString_s = quotemeta $ExternDeclaration_s;

                       if ($ExternDecForPBContainer_ph->{isr_proc} !~ m/$SearchString_s/)
                       {
                           $ExternDecForPBContainer_ph->{isr_proc} .= "$ExternDeclaration_s\n";
                           $PostBuildIsrPart_s .= "void Pwm_${Signal_s}_Isr_Proc(void)\n{\n"
                               . "    Pwm_Generic_Isr(PwmConf_PwmChannel_${Signal_s});\n}\n\n";
                       }
                    }
                    else
                    {
                        $PostBuildConfigContainer_ph->{config_table}.= "    {\n"
                                            .  "#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)\n"
                                            .  "        NULL_PTR,\n"
                                            .  "#endif\n";
                    }

                    if (($GtmTimerUnit_s eq "GTM_TOM") || ($GtmTimerUnit_s eq "GTM_ATOM"))
                    {
                        my $PwmShiftContainer = 'NULL_PTR';
                        if ((exists ($SignalList_s->{PwmIsShiftMaster})) && ($SignalList_s->{PwmIsShiftMaster} eq 'yes'))
                        {
                            $PwmShiftContainer = "&Pwm_Cfg_ShiftContainer_${Signal_s}${PbVarName_s}_cst";
                            $PostBuildShiftChannels_s .= "static const Pwm_ShiftConfig_tst Pwm_Cfg_ShiftContainer_${Signal_s}${PbVarName_s}_cst =\n"
                                                      . "{ Pwm_Cfg_SlaveChans_${Signal_s}${PbVarName_s}_cast, "
                                                      . "PWM_CFG_PB_NUM_SLAVESHIFTCHANS_${Signal_s}${PbVarName_s} };\n\n";
                        }
                        $PostBuildConfigContainer_ph->{config_table}.= "        Pwm_Prv_HwGtm_e,    "
                                                    .  sprintf( "%-12s", "$SignalList_s->{PwmChannelId},")
                                                    .  sprintf( "%-13s", "TRUE,")
                                                    .  sprintf( "%8s", "$SignalList_s->{PwmPeriodDefaultTicks},")
                                                    .  sprintf( "%18s", "$SignalList_s->{PwmPulseDefaultTicks},")
                                                    .  sprintf( "   %-21s ", "$SignalList_s->{PwmPolarity},")
                                                    .  sprintf( "%-21s", "$SignalList_s->{PwmIdleState},")
                                                    .  sprintf( "%-20s", "$SignalList_s->{PwmChannelClass},")
                                                    .  sprintf( "  %-10s", "$PwmShiftContainer")
                                                    .  " },  // $Signal_s\n";
                        if ($GtmTimerUnit_s eq "GTM_TOM")
                        {
                            $PostBuildChannelConfig_s .= sprintf("    { %-16s %-45s %8s },\n","${GtmTimerUnit_s},",  "{(uint32)rba_Gtm_Tom_$Signal_s},", "$SignalList_s->{PwmClockResolution}");
                        }
                        elsif ($GtmTimerUnit_s eq "GTM_ATOM")
                        {
                            $PostBuildChannelConfig_s .= sprintf("    { %-16s %-45s %8s },\n","${GtmTimerUnit_s},",  "{(uint32)rba_Gtm_Atom_$Signal_s},", "$SignalList_s->{PwmClockResolution}");
                        }
                        if (defined $SignalList_s->{PwmStartOffset})
	                    {
	                        my $StartOffsetValueNs_s;
	                        $StartOffsetDefine_s .= sprintf("%-47s %s %52s","(1 << PwmConf_PwmChannel_${Signal_s})" , "|   \\\n", "");
	                        if ($SignalList_s->{PwmStartOffset} > 0)
	                        {
                                # normal calculation
                                $StartOffsetValueNs_s = $SignalList_s->{PwmPeriodStartValue} * $SignalList_s->{PwmClockResolution};
	                        }
	                        else
	                        {
	                            # a period start value 1 was set for signals with offset 0 as workaround
	                            # ( immediate event at CN0++ to start a new period output with active pulse)
	                            # so report 0ns offset value
	                            $StartOffsetValueNs_s = 0;
	                        }
	                        # collect all signals and their offset time in a hash and sort  by offset time later
	                        $StartOffsetHash_h{${PbVarName_s}}{"PWM_STARTOFFSET_${Signal_s}${PbVarName_s}"} = $StartOffsetValueNs_s;
	                    }
	                    else
	                    {
	                        # PwmStartOffset = undef
	                    }

                        if (defined $SignalList_s->{PwmShiftMasterChan})
                        {
                            # This is a Shifted channel, collect master information in a hash for later loop
                            # Shift channel name and offset are important.
                            # key is given as <master_name>_<Pbvar>
	                        $SlaveShiftHash_h{"$SignalList_s->{PwmShiftMasterChan}${PbVarName_s}"}{$Signal_s}{offset}       = $SignalList_s->{PwmShiftOffset};
	                        $SlaveShiftHash_h{"$SignalList_s->{PwmShiftMasterChan}${PbVarName_s}"}{$Signal_s}{manual_start} = $SignalList_s->{PwmShiftManualStart};
	                        # prepare for PB but not supported yet
	                        $SlaveShiftHash_h{"$SignalList_s->{PwmShiftMasterChan}${PbVarName_s}"}{$Signal_s}{alignment}    = $SignalList_s->{PwmShiftAlignment};
                        }
                    }
                    else
                    {
                        # signal configured as inofficial dummy by GTM_XTOM_UNUSED or unknown string
                        $PostBuildConfigContainer_ph->{config_table}.= "        Pwm_Prv_HwGtm_e,    "
                                                    .  sprintf( "%-12s", "@{$ecucConfig_ph->{$Signal_s}}[0]->{PwmChannelId},")
                                                    .  sprintf( "%-13s", "FALSE,")
                                                    .  sprintf( "%8s", "0,")
                                                    .  sprintf( "%18s", "0,")
                                                    .  sprintf( "   %-21s ", "PWM_RB_INVALID_STATE,")
                                                    .  sprintf( "%-21s", "PWM_RB_INVALID_STATE,")
                                                    .  sprintf( "%-20s", "PWM_RB_INVALID_CLASS,")
                                                    .  sprintf( "%-20s", "NULL_PTR")
                                                    .  " },  // $Signal_s\n";
                        $PostBuildChannelConfig_s .= sprintf("    { %-16s %-45s %8s },\n","GTM_XTOM_UNUSED,",  "{(uint32)RBA_GTM_TOM_INVALID_E},", "0");
                    }
                }
                else
                {
                    # signal not found in PbVar, fill container below
                }
            }

            if ($SignalInPbVar_s eq 'FALSE')
            {
                # signal not configured for current PostBuildCfg, implement dummy entries
                $PostBuildConfigContainer_ph->{config_table} .= "    {\n"
                                    .  "#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)\n"
                                    .  "        NULL_PTR,\n"
                                    .  "#endif\n";
                $PostBuildConfigContainer_ph->{config_table} .= "        Pwm_Prv_HwGtm_e,    "
                                    .  sprintf( "%-12s ", "@{$ecucConfig_ph->{$Signal_s}}[0]->{PwmChannelId},")
                                    .  sprintf( "%-13s ", "FALSE,")
                                    .  sprintf( "%8s ", "0,")
                                    .  sprintf( "%18s ", "0,")
                                    .  sprintf( "   %-21s ", "PWM_RB_INVALID_STATE,")
                                    .  sprintf( "%-21s ", "PWM_RB_INVALID_STATE,")
                                    .  sprintf( "%-20s", "PWM_RB_INVALID_CLASS,")
                                    .  sprintf( "%-20s", "NULL_PTR")
                                    .  " },  // $Signal_s\n";

                $PostBuildChannelConfig_s .= sprintf("    { %-16s %-45s %8s },\n","GTM_XTOM_UNUSED,",  "{(uint32)RBA_GTM_TOM_INVALID_E},", "0");
            }
        }
        $PostBuildChannelConfig_s  =~ s/,$//;  # remove last comma from string, TODO: beware // rba_Gtm_xxx_$Signal_s unknown
        $PostBuildChannelConfig_s .= "};\n\n\n\n";

        $PostBuildConfigContainer_ph->{config_table}  =~ s/,$//;  # remove last comma from string, TODO: beware // Signal_s
        $PostBuildConfigContainer_ph->{config_table} .= "};\n\n\n\n";

        # create redefinition macro required for PostBuildSelectable configuration approach according to AR4.2.1
        if (scalar(@PbNames_a) > 1)
        {
            $PbReDefs_s .= CreateDefine("Pwm_Config" . $PbVarName_s, $PbName_s);
        }
        else
        {
            # special treatment in case only one PB variant is present
            $PbReDefs_s .= CreateDefine("Pwm_Config", $PbName_s);
        }

        $ExternDecForPBContainer_ph->{configtype} .= "extern const Pwm_ConfigType PwmChannelConfigSet${PbVarName_s};\n";

        $PostBuildChannelConfig_s .= "const Pwm_ConfigType PwmChannelConfigSet${PbVarName_s} =\n"
                                      ."{\n"
                                      ."    PWM_CFG_PB_NUMBER_OF_LOGIC_PWM_CHANNELS,\n"
                                      ."    Pwm_Cfg_PbChannelConfig${PbVarName_s}_cast,\n"
                                      ."    Pwm_Cfg_GtmPbChannelConfig${PbVarName_s}_cast,\n"
                                      ."    PWM_CFG_PB_STARTOFFSET_CHANNEL_ENABLE". uc($PbVarName_s) ."\n"
                                      ."};\n\n";

        # Any signal in this PbVar used start offset ?
        if ($StartOffsetDefine_s ne '')
        {
        	# yes, take over into SignalDefine_s
            $StartOffsetDefine_s =~ s/ *\| *\\\n *$/\n/;  # remove last |  \ from string
            $SignalDefine_s .= $StartOffsetDefine_s;
        }
        else
        {
        	# no, set SignalDefine_s to 0
            $SignalDefine_s .= "0\n";
        }
#        $PostBuildShiftChannels_s .= "\n//- structures for PWM_FIXED_PERIOD_SHIFTED , Config $PbVarName_s------------------------------------\n\n";

    }

    $ExternDecForPBContainer_ph->{configtype} = "\n" . $PbReDefs_s . "\n" . $ExternDecForPBContainer_ph->{configtype};

    # print all signals with their offset value as define,
    # just as a report, unused in code
    $SignalDefine_s .= "\n/* Offset value [ns] of channels with StartOffset=enabled */\n";

    foreach my $PbVar_s (sort(keys(%StartOffsetHash_h)))
    {
	    # get the signal hash per sorted PbVar
	    my $PbVarStartOffset_ph = $StartOffsetHash_h{$PbVar_s};
        # get the list of signals (keys) sorted by offset time (value)
	    my @StartOffsetSignals_a = sort { $$PbVarStartOffset_ph{$a} <=> $$PbVarStartOffset_ph{$b} } keys %$PbVarStartOffset_ph;

        # create a define for each signal
        foreach my $StartOffsetSignal_s ( @StartOffsetSignals_a )
        {
            # print defines ( they are sorted by PbVar and time values)
        	$SignalDefine_s .= sprintf( "#define %-45s %10s\n", $StartOffsetSignal_s, $$PbVarStartOffset_ph{$StartOffsetSignal_s} );
        }
        # blank line between PbVars
        $SignalDefine_s .= "\n";
    }

    foreach my $MasterSignal_s (sort(keys(%SlaveShiftHash_h)))
    {
        $ShiftChanString .= "static const Pwm_ShiftChanInfo_tst Pwm_Cfg_SlaveChans_${MasterSignal_s}_cast[PWM_CFG_PB_NUM_SLAVESHIFTCHANS_${MasterSignal_s}]=\n"
                     . sprintf("{ %-35s %-12s %1s \n","/* slave chan id", "offset_ticks", "  manual_start */");
#                     . "{ /* slave chan id,                offset_ticks  manual_start */\n";
        # get the signal hash per sorted PbVar
        my $SlaveSignals_ph = $SlaveShiftHash_h{$MasterSignal_s};
        # get the list of signals (keys) sorted by offset time (value)

        my $numSlaveSignal_s = 0;
        # create a define for each signal
        foreach my $SlaveSignal_s  (sort(keys(%{$SlaveSignals_ph})))
        {
            # print defines ( they are sorted by PbVar and time values)
            $ShiftChanString .= sprintf("    { %-35s %-12s %1s },\n","PwmConf_PwmChannel_${SlaveSignal_s},", "$$SlaveSignals_ph{$SlaveSignal_s}{offset},", "$$SlaveSignals_ph{$SlaveSignal_s}{manual_start} ");
            # $ShiftChanString .= "  { PwmConf_PwmChannel_${SlaveSignal_s}, $$SlaveSignals_ph{$SlaveSignal_s}{offset},     $$SlaveSignals_ph{$SlaveSignal_s}{manual_start} },\n";
            $numSlaveSignal_s += 1;
            # check alignment configuration. If one PWM_CENTER_ALIGNED is found, API SetGroup() is set to PWM_CENTER_ALIGNED
            if ($$SlaveSignals_ph{$SlaveSignal_s}{alignment} eq "PWM_CENTER_ALIGNED")
            {
                $ShiftGroupCenterAligned_s = 1;
            }
        }
        #
        $ShiftChanDefines .= "#define PWM_CFG_PB_NUM_SLAVESHIFTCHANS_${MasterSignal_s}  ${numSlaveSignal_s}\n";
        $ShiftChanString =~ s/,\n$//; # remove last comma
        $ShiftChanString .= "\n};\n\n";
    }

    $SignalDefine_s .= "\n/* If one PWM_CENTER_ALIGNED is found, API SetGroup() is set to PWM_CENTER_ALIGNED */\n";
    $SignalDefine_s .= "#define PWM_CFG_SETGROUP_CENTER_ALIGNED $ShiftGroupCenterAligned_s\n";
    $ShiftChanString = $ShiftChanDefines . "\n" . $ShiftChanString;

    $PostBuildShiftChannels_s = "//- structures for PWM_FIXED_PERIOD_SHIFTED ------------------------------------\n\n"
                              . $ShiftChanString . $PostBuildShiftChannels_s
                              . "//------------------------------------- structures for PWM_FIXED_PERIOD_SHIFTED \n\n";

    $PostBuildConfigContainer_ph->{config_table} = $PostBuildShiftChannels_s . $PostBuildConfigContainer_ph->{config_table};
    $PostBuildConfigContainer_ph->{isr_proc} = $PostBuildIsrPart_s;
    $PostBuildConfigContainer_ph->{config_table} .= $PostBuildChannelConfig_s;

    #print("SignalDefine_s =\n$SignalDefine_s\n");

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
    my $nameTemplateFile_s          = 'Pwm_PBCfg.ct';
    my $nameGenFile_s               = 'Pwm_PBCfg.c';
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
    $contentsGenFile_s =~ s/<\/PWM_POSTBUILD_ISR_PROC\/>/$PostBuildConfigContainer_ph->{isr_proc}/;
    $contentsGenFile_s =~ s/<\/PWM_POSTBUILD_CHANNEL_BUFFER\/>/$PostBuildConfigContainer_ph->{channel_buffer}/;
    $contentsGenFile_s =~ s/<\/PWM_POSTBUILD_CONFIG_TABLE\/>/$PostBuildConfigContainer_ph->{config_table}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirCFiles_s . $nameGenFile_s, $contentsGenFile_s);


    ########  Second file Pwm_Lcfg.ct
    # Load the template file
    conf_process::Log("Loading template file Pwm_Lcfg.ct");

    open(TEMPLATE, '<' . $dirSource_s . "Pwm_Lcfg.ct") or conf_process::Exit("ERROR ($nameAction_s): Template file Pwm_Lcfg.ct not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);


    # Write the filled out template to the output file
    conf_process::Log("Writing generated file Pwm_Lcfg.c");
    conf_process::GenerateFile($dirCFiles_s . "Pwm_Lcfg.c", $contentsGenFile_s);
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
    my $nameTemplateFileH_s        = 'Pwm_Cfg.ht';
    my $nameGenFileH_s             = 'Pwm_Cfg.h';
    my $nameTemplateFileHpriv_s    = 'Pwm_Cbk.ht';
    my $nameGenFileHpriv_s         = 'Pwm_Cbk.h';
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

    # Fill out the Pwm_General setting
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_DEV_ERROR_DETECT", (($ecucGeneral_ph->{PwmDevErrorDetect} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_DUTYCYCLE_UPDATED_ENDPERIOD", (($ecucGeneral_ph->{PwmDutycycleUpdatedEndperiod} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_PERIOD_UPDATED_ENDPERIOD", (($ecucGeneral_ph->{PwmPeriodUpdatedEndperiod} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_NOTIFICATION_SUPPORTED", (($ecucGeneral_ph->{PwmNotificationSupported} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_VERSION_INFO_API", (($ecucGeneral_ph->{PwmVersionInfoApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_DE_INIT_API", (($ecucGeneral_ph->{PwmDeInitApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_SET_DUTY_CYCLE_API", (($ecucGeneral_ph->{PwmSetDutyCycleApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_SET_PERIOD_AND_DUTY_API", (($ecucGeneral_ph->{PwmSetPeriodAndDutyApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_SET_OUTPUT_TO_IDLE_API", (($ecucGeneral_ph->{PwmSetOutputToIdleApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_CFG_GET_OUTPUT_STATE_API", (($ecucGeneral_ph->{PwmGetOutputStateApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $GeneralDefines_s .= CreateDefine( "PWM_RB_CFG_ENABLE_MEDC17_LEGACY", (($ecucGeneral_ph->{PwmRbMedc17LegacyApi} != 0) ? '(STD_ON)' : '(STD_OFF)'));

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/PWM_GENERAL_CONFIG\/>/$GeneralDefines_s/;
    $contentsGenFile_s =~ s/<\/PWM_SIGNAL_DEFINES\/>/$SignalDefine_s/;
    $contentsGenFile_s =~ s/<\/PWM_EXT_DEC\/>/$ExternDecForPBContainer_ph->{configtype}/;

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
    $contentsGenFile_s =~ s/<\/PWM_EXT_EDGE_NOTIF\/>/$ExternDecForPBContainer_ph->{callback}/;
    $contentsGenFile_s =~ s/<\/PWM_ISR_PROC\/>/$ExternDecForPBContainer_ph->{isr_proc}/;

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
    my $ecucGeneral_ph = $ecuc_ph->{PwmGeneral};
    if (!defined($ecucGeneral_ph))
    {
        conf_process::Log(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#   No PwmGeneral section found in ECU configuration parameters!\n" .
            "#   Assuming empty configuration, General settings to STD_OFF.\n" .
            "#\n");

        %result_h = ( PwmDevErrorDetect => '0',
                      PwmDutycycleUpdatedEndperiod => '0',
                      PwmNotificationSupported => '0',
                      PwmPeriodUpdatedEndperiod => '0'
                    );
    }
    else
    {
        # Validate and store the PwmDevErrorDetect switch
        my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{PwmDevErrorDetect};
        if (!defined($ecucDevErrorDetect_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmGeneral->PwmDevErrorDetect setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmDevErrorDetect} = conf_process::GetBoolean($ecucDevErrorDetect_ph->{content}, 'PwmDevErrorDetect', 'PwmGeneral');
        }

        # Validate and store the PwmDutycycleUpdatedEndperiod switch
        my $ecucDutycycleUpdatedEndperiod_ph = $ecucGeneral_ph->{PwmDutycycleUpdatedEndperiod};
        if (!defined($ecucDutycycleUpdatedEndperiod_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmGeneral->PwmDutycycleUpdatedEndperiod setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmDutycycleUpdatedEndperiod} = conf_process::GetBoolean($ecucDutycycleUpdatedEndperiod_ph->{content}, 'PwmDutycycleUpdatedEndperiod', 'PwmGeneral');
        }

        # Validate and store the PwmNotificationSupported switch
        my $ecucNotificationSupported_ph = $ecucGeneral_ph->{PwmNotificationSupported};
        if (!defined($ecucNotificationSupported_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmGeneral->PwmNotificationSupported setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmNotificationSupported} = conf_process::GetBoolean($ecucNotificationSupported_ph->{content}, 'PwmNotificationSupported', 'PwmGeneral');
        }

        # Validate and store the PwmPeriodUpdatedEndperiod switch
        my $ecucPeriodUpdatedEndperiod_ph = $ecucGeneral_ph->{PwmPeriodUpdatedEndperiod};
        if (!defined($ecucPeriodUpdatedEndperiod_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmGeneral->PwmPeriodUpdatedEndperiod setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmPeriodUpdatedEndperiod} = conf_process::GetBoolean($ecucPeriodUpdatedEndperiod_ph->{content}, 'PwmPeriodUpdatedEndperiod', 'PwmGeneral');
        }
    }

    my $ecucApiServices_ph = $ecuc_ph->{PwmOptionalApi};
    if (!defined($ecucApiServices_ph))
    {
        conf_process::Log(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#   No PwmOptionalApi section found in ECU configuration parameters!\n" .
            "#   Assuming empty configuration, OptionalApis to STD_OFF.\n" .
            "#\n");

        $result_h{PwmDeInitApi} = '0';
        $result_h{PwmGetOutputStateApi} = '0';
        $result_h{PwmSetDutyCycleApi} = '0';
        $result_h{PwmSetOutputToIdleApi} = '0';
        $result_h{PwmSetPeriodAndDutyApi} = '0';
        $result_h{PwmVersionInfoApi} = '0';
        $result_h{PwmRbMedc17LegacyApi} = '0';
    }
    else
    {
        # Validate and store the PwmDeInitApi switch
        my $ecucPwmDeInitApi_ph = $ecucApiServices_ph->{PwmDeInitApi};
        if (!defined($ecucPwmDeInitApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmOptionalApi->PwmDeInitApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmDeInitApi} = conf_process::GetBoolean($ecucPwmDeInitApi_ph->{content}, 'PwmDeInitApi', 'PwmOptionalApi');
        }

        # Validate and store the PwmGetOutputStateApi switch
        my $ecucPwmGetOutputStateApi_ph = $ecucApiServices_ph->{PwmGetOutputStateApi};
        if (!defined($ecucPwmGetOutputStateApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmOptionalApi->PwmGetOutputStateApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmGetOutputStateApi} = conf_process::GetBoolean($ecucPwmGetOutputStateApi_ph->{content}, 'PwmGetOutputStateApi', 'PwmOptionalApi');
        }

        # Validate and store the PwmSetDutyCycleApi switch
        my $ecucPwmSetDutyCycleApi_ph = $ecucApiServices_ph->{PwmSetDutyCycleApi};
        if (!defined($ecucPwmSetDutyCycleApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmOptionalApi->PwmSetDutyCycleApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmSetDutyCycleApi} = conf_process::GetBoolean($ecucPwmSetDutyCycleApi_ph->{content}, 'PwmSetDutyCycleApi', 'PwmOptionalApi');
        }

        # Validate and store the PwmSetOutputToIdleApi switch
        my $ecucPwmSetOutputToIdleApi_ph = $ecucApiServices_ph->{PwmSetOutputToIdleApi};
        if (!defined($ecucPwmSetOutputToIdleApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmOptionalApi->PwmSetOutputToIdleApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmSetOutputToIdleApi} = conf_process::GetBoolean($ecucPwmSetOutputToIdleApi_ph->{content}, 'PwmSetOutputToIdleApi', 'PwmOptionalApi');
        }

        # Validate and store the PwmSetPeriodAndDutyApi switch
        my $ecucPwmSetPeriodAndDutyApi_ph = $ecucApiServices_ph->{PwmSetPeriodAndDutyApi};
        if (!defined($ecucPwmSetPeriodAndDutyApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmOptionalApi->PwmSetPeriodAndDutyApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmSetPeriodAndDutyApi} = conf_process::GetBoolean($ecucPwmSetPeriodAndDutyApi_ph->{content}, 'PwmSetPeriodAndDutyApi', 'PwmOptionalApi');
        }

        # Validate and store the PwmVersionInfoApi switch
        my $ecucPwmVersionInfoApi_ph = $ecucApiServices_ph->{PwmVersionInfoApi};
        if (!defined($ecucPwmVersionInfoApi_ph))
        {
            $ReturnError =
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#   No PwmOptionalApi->PwmVersionInfoApi setting found!\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
        }
        else
        {
            $result_h{PwmVersionInfoApi} = conf_process::GetBoolean($ecucPwmVersionInfoApi_ph->{content}, 'PwmVersionInfoApi', 'PwmOptionalApi');
        }

        # Validate and store the PwmRbMedc17LegacyApi switch
        my $ecucPwmRbMedc17LegacyApi_ph = $ecucApiServices_ph->{PwmRbMedc17LegacyApi};
        if (!defined($ecucPwmRbMedc17LegacyApi_ph))
        {
            $result_h{PwmRbMedc17LegacyApi} = 0;
        }
        else
        {
            $result_h{PwmRbMedc17LegacyApi} = conf_process::GetBoolean($ecucPwmRbMedc17LegacyApi_ph->{content}, 'PwmRbMedc17LegacyApi', 'PwmOptionalApi');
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
        my @PwmTomList;
        my $PbVarName_s = $ecucPostBuildConfig_ph->{PwmChannelConfigSet__KEY}{content};
        my $StartOffsetPeriodBaseSec=6.0;  # for all start offset channels store the smallest period [s]
        my $StartOffsetMaxNumber = 1;  # denominator for maximum offset value, must not be 0 for calculation

        $PbVarName_s =~ m/^PwmChannelConfigSet(.*)$/;
        $PbVarName_s = $1;


        # first loop over all available Pwm channel configurations to get some max values
        foreach my $ecucPwmChannel_ph (@{$ecucPostBuildConfig_ph->{PwmChannel}}) # array of channel information
        {
            # tag PwmRbStartOffset is optional, "not exists" can happen for Generate action
            if (exists ($ecucPwmChannel_ph->{PwmRbStartOffset}->{content}) && ($ecucPwmChannel_ph->{PwmRbStartOffset}->{content} ne ''))
            {
              if ($StartOffsetMaxNumber < ($ecucPwmChannel_ph->{PwmRbStartOffset}->{content} + 1))
              {
                $StartOffsetMaxNumber = ($ecucPwmChannel_ph->{PwmRbStartOffset}->{content} + 1);
              }

              if ($ecucPwmChannel_ph->{PwmPeriodDefault}->{content} !~ m/^[0-9]+(\.[0-9]*)?([eE]([+\-]?)[0-9]+)?$/)
              {
                  # Allowed strings are 0.0001 or 1.0E-6 or 2
                  $ReturnError .= "ERROR: Invalid float format for PwmPeriodDefault ("
                               . $ecucPwmChannel_ph->{PwmPeriodDefault}{content}
                               . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content} \n-----------------------------------------\n";
                  $ecucPwmChannel_ph->{PwmPeriodDefault}->{content} = 6.0;
              }

              if ($StartOffsetPeriodBaseSec > $ecucPwmChannel_ph->{PwmPeriodDefault}->{content})
              {
                $StartOffsetPeriodBaseSec = $ecucPwmChannel_ph->{PwmPeriodDefault}->{content};
              }
            }
        }

        #print("StartOffsetMaxNumber = $StartOffsetMaxNumber, StartOffsetPeriodBaseSec = $StartOffsetPeriodBaseSec\n");
        #conf_process::Log("StartOffsetMaxNumber = $StartOffsetMaxNumber, StartOffsetPeriodBaseSec = $StartOffsetPeriodBaseSec\n");

        # Loop over all available channel configurations
        foreach my $ecucPwmChannel_ph (@{$ecucPostBuildConfig_ph->{PwmChannel}}) # array of channel information
        {
            my $clock_number;
            my $clock_resolution;
            my $gtm_ctrl_reg = 0;
            my $baseTimeOrAngle = 'PWM_TIME';
            my $MaxPeriod;
            my $PeriodDefaultTicks;
            my $PulseDefaultTicks;
            my $PeriodStartValue;
            my $PulseShadowValue;
            my $irq_name = "Pwm_".$ecucPwmChannel_ph->{PwmChannel__KEY}{content}."_Isr_Proc";
            my $irq_key = "$ecucPwmChannel_ph->{PwmChannel__KEY}{content}_IRQ";
            my $timer_module;
            my $start_offset;
            my $PwmShiftMasterChan = undef;
            my $PwmShiftOffset = undef;
            my $PwmShiftAlignment = undef;
            my $PwmShiftManualStart = undef;

            # check content of mandatory tags
            if ($ecucPwmChannel_ph->{PwmPeriodDefault}->{content} !~ m/^[0-9]+(\.[0-9]*)?([eE]([+\-]?)[0-9]+)?$/)
            {
                # Allowed strings are 0.0001 or 1.0E-6 or 2
                $ReturnError .= "ERROR: Invalid float format for PwmPeriodDefault ("
                             . $ecucPwmChannel_ph->{PwmPeriodDefault}{content}
                             . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content} \n-----------------------------------------\n";
                # do not create sequence errors by $ecucPwmChannel_ph->{PwmPeriodDefault}->{content} = 6.0;
            }

            if ($ecucPwmChannel_ph->{PwmPeriodDefault}->{content} < 0.000000025)
            {
                # period = 0 or 1 clock-tick makes no sense
                $ReturnError .= "ERROR: What do you mean physically by PwmPeriodDefault ("
                             . $ecucPwmChannel_ph->{PwmPeriodDefault}{content}
                             . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content} ?\n"
                             . "If you want to achieve a static level use duty=0 but give a meaningful period value. \n-----------------------------------------\n";
                $ecucPwmChannel_ph->{PwmPeriodDefault}->{content} = 1.0;   # Avoid division by zero in former calculation
            }

            if ( (exists $ecucPwmChannel_ph->{PwmRbMaxPeriod}->{content}) && ($ecucPwmChannel_ph->{PwmPeriodDefault}->{content} > $ecucPwmChannel_ph->{PwmRbMaxPeriod}->{content}) )
            {
                # period > MaxPeriod makes no sense
                $ReturnError .= "ERROR: What do you mean physically by PwmPeriodDefault ("
                             . $ecucPwmChannel_ph->{PwmPeriodDefault}{content}
                             . ")[s] > PwmRbMaxPeriod ("
                             . $ecucPwmChannel_ph->{PwmRbMaxPeriod}{content}
                             . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content} ?\n"
                             . "These two configuration parameters do not fit together. \n-----------------------------------------\n";
                # do not create sequence errors by $ecucPwmChannel_ph->{PwmPeriodDefault}->{content} = 6.0;
            }

            # tag PwmRbTimerUnit is mandatory, "not exists" can happen for Generate action
            if (!(exists $ecucPwmChannel_ph->{PwmRbTimerUnit}->{content}))
            {
                $timer_module = 'GTM_XTOM_UNUSED';
            }
            else
            {
                $timer_module = uc($ecucPwmChannel_ph->{PwmRbTimerUnit}{content});
                if (($timer_module ne 'GTM_ATOM') && ($timer_module ne 'GTM_TOM') && ($timer_module ne 'GTM_XTOM_UNUSED'))
                {
                    $ReturnError .= "ERROR: Unknown TimerUnit ("
                                 . $ecucPwmChannel_ph->{PwmRbTimerUnit}{content}
                                 . ") for $ecucPwmChannel_ph->{PwmChannel__KEY}{content} \n-----------------------------------------\n";
                    $timer_module = 'GTM_XTOM_UNUSED';
                }
            }

            # tag PwmRbTimebase is optional, "not exists" can happen for Generate action
            if (!(exists $ecucPwmChannel_ph->{PwmRbTimebase}->{content}))
            {
                $ecucPwmChannel_ph->{PwmRbTimebase}->{content} = 'PWM_TIME';
            }
            else
            {
                $baseTimeOrAngle = uc($ecucPwmChannel_ph->{PwmRbTimebase}{content});
                if (($baseTimeOrAngle ne 'PWM_TIME') && ($baseTimeOrAngle ne 'PWM_ANGLE'))
                {
                    $ReturnError .= "ERROR: Unknown Timebase ("
                                 . $ecucPwmChannel_ph->{PwmRbTimebase}{content}
                                 . ") for $ecucPwmChannel_ph->{PwmChannel__KEY}{content} \n-----------------------------------------\n";
                    $baseTimeOrAngle = 'PWM_TIME';
                }
            }

            # tag PwmRbMaxPeriod is optional, "not exists" can happen for Generate action
            if (!(exists $ecucPwmChannel_ph->{PwmRbMaxPeriod}->{content}))
            {
                $MaxPeriod = ($ecucPwmChannel_ph->{PwmPeriodDefault}->{content});
            }
            else
            {
                $MaxPeriod = ($ecucPwmChannel_ph->{PwmRbMaxPeriod}{content});
            }
            if ($MaxPeriod !~ m/^[0-9]+(\.[0-9]*)?([eE]([+\-]?)[0-9]+)?$/)
            {
                # Allowed strings are 0.0001 or 1.0E-6 or 2
                $ReturnError .= "ERROR: Invalid float format for MaxPeriod ("
                             . $MaxPeriod
                             . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content} \n-----------------------------------------\n";
                $MaxPeriod = 6.0;
            }

            if ($MaxPeriod < 0.000000025)
            {
                # period = 0 or 1 clock-tick makes no sense
                $ReturnError .= "ERROR: What do you mean physically by PwmRbMaxPeriod ("
                             . $MaxPeriod
                             . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content} ?\n"
                             . "If you want to achieve a static level use duty=0 but give a meaningful period value. \n-----------------------------------------\n";
                # do not create sequence errors by $MaxPeriod = 6.0;
            }

            if (uc($ecucPwmChannel_ph->{PwmPolarity}{content}) eq 'PWM_HIGH')
            {
                # equidistant start pulse is given as high active
                if (uc($ecucPwmChannel_ph->{PwmRbTimebase}->{content}) eq 'PWM_TIME')
                {
                    # SL=1, this is the meaning of SL bit in SOMP (PWM)
                    $gtm_ctrl_reg += 0x800; # SL=1
                }
                else
                {
                    # SL bit in SOMC (angle) means 'initial level', SL=0 for high active pulse
                }
            }
            elsif (uc($ecucPwmChannel_ph->{PwmPolarity}{content}) eq 'PWM_LOW')
            {
                # equidistant start pulse is given as low active
                if (uc($ecucPwmChannel_ph->{PwmRbTimebase}->{content}) eq 'PWM_ANGLE')
                {
                    # SL bit in SOMC (angle) means 'initial level', SL=1 for low active pulse
                    $gtm_ctrl_reg += 0x800; # SL=1
                }
                else
                {
                    # SL=0, this is the meaning of SL bit in SOMP (PWM)
                }
            }

            if ($ecucPwmChannel_ph->{PwmChannelClass}{content} ne "PWM_FIXED_PERIOD_SHIFTED")
			{
				$gtm_ctrl_reg += 0x1000000; # TRIGOUT = 1 (TRIG_CCU0)
			}
			else
			{
				$gtm_ctrl_reg += 0x100000;  # RST_CCU0 = 1
			}

			if ($timer_module =~ m/^GTM_ATOM$/)
            {
               if ($baseTimeOrAngle eq 'PWM_TIME')
               {
                  $gtm_ctrl_reg += 2; # ATOM Mode PWM (SOMP)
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
                                       . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content}\n"
                                       . "cannot be achieved at run time\n"
                                       . "because GTM ATOMS are limited to 6.71s \n-----------------------------------------\n";
                      }
                  }
               }
               else
               {
                  $gtm_ctrl_reg += 1; # ATOM Mode SOMC
                  $gtm_ctrl_reg += 0x150; # ACB = 10101 Serve Last TBU_TS1 + toggle
                  #$gtm_ctrl_reg += 0x120; # ACB = 10010 Serve Last TBU_TS0 + toggle
                  $gtm_ctrl_reg += 0x8; # ARU_EN = 1
                  $gtm_ctrl_reg += 0x8000000; # ABM = 1
                  #$gtm_ctrl_reg += 0x0000000; # SLA = 0
                  $clock_number = 7;  # 720° = 0x8000 ticks; 1 tick = 0.02197°CrS
                  $clock_resolution = 219.7265625;  # [°CrS/10000ticks] (7200[0.1°CrS] / 0x8000[ticks]) * 1000
                  #$clock_number = 0;
                  #$clock_resolution = 25;

                  if ( ($ecucPwmChannel_ph->{PwmChannelClass}{content} eq "PWM_FIXED_PERIOD")
                    || ($ecucPwmChannel_ph->{PwmChannelClass}{content} eq "PWM_VARIABLE_PERIOD") )
                  {
                    $ecucPwmChannel_ph->{PwmChannelClass}{content} = "PWM_RB_PERIOD_ANGLE";
                  }
                  else
                  {
                    # not supported
                    $ecucPwmChannel_ph->{PwmChannelClass}{content} = "PWM_RB_INVALID_CLASS";
                  }
               }
            }
            elsif ($timer_module =~ m/^GTM_TOM$/)
            {
                $clock_number = 0;
                $clock_resolution = 25;
                # $gtm_ctrl_reg no change, TOM Mode is always PWM

                if ($baseTimeOrAngle eq 'PWM_ANGLE')
                {
                      $ReturnError .= "ERROR: GTM TOM cannot be used for ANGLE synchronous signals,"
                                    . "use a GTM ATOM instead \n-----------------------------------------\n";
                }
                if ($MaxPeriod > 0.001638)   # greater ?
                {
                    $clock_number = 1;
                    $clock_resolution = 400;
                    if ($MaxPeriod > 0.02621)   # greater ?
                    {
                        $clock_number = 2;
                        $clock_resolution = 6400;
                        if ($MaxPeriod > 0.41943)   # greater ?
                        {
                            $clock_number = 3;
                            $clock_resolution = 102400;
                            if ($MaxPeriod > 6.71)   # greater ?
                            {
                                $clock_number = 4;
                                $clock_resolution = 1638400;
                                if ($MaxPeriod > 107.374)   # greater 107.374s ?
                                {
                                    $ReturnError .= "ERROR: Maximum period configured ("
                                                 . $MaxPeriod
                                                 . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content}\n"
                                                 . "cannot be achieved at run time\n"
                                                 . "because GTM TOMS are limited to 107.374s \n-----------------------------------------\n";
                                }
                            }
                        }
                    }
                }
            }
            else # GTM_XTOM_UNUSED
            {
                $clock_number = 0;
                $clock_resolution = 25;
                $ecucPwmChannel_ph->{PwmPeriodDefault}{content} = 0.001638;
            }

            $gtm_ctrl_reg += ($clock_number) * 4096 ; # add clock_number to gtm_ctrl at bit position

            # calculate seconds to time-ticks, angle signal-ticks correction is done below
            $PeriodDefaultTicks = int(($ecucPwmChannel_ph->{PwmPeriodDefault}{content} * 1000000000 ) / $clock_resolution);

            if ($timer_module =~ m/^GTM_ATOM$/)
            {
                if ($baseTimeOrAngle eq 'PWM_TIME')
                {
                    # reserve value 0xFFFFFF for non-reachable shift-slave pulse end event (= 0%)
                    if ($PeriodDefaultTicks > 0xFFFFFE)   # greater 24bit ?
                    {
                      $ReturnError .= "ERROR: Default period configured ("
                                     . $ecucPwmChannel_ph->{PwmPeriodDefault}{content}
                                     . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content}\n"
                                     ."cannot be achieved at run time\n"
                                     . "because GTM ATOM on Clock$clock_number is limited to "
                                     . eval(0xFFFFFE * $clock_resolution / 1000000). "ms \n"
                                     . "And your MaxPeriod is configured to $MaxPeriod \n-----------------------------------------\n";
                      $PeriodDefaultTicks = 0xFFFFFE;
                    }
                }
                elsif ($baseTimeOrAngle eq 'PWM_ANGLE')
                {
                    my $PeriodDefault = $ecucPwmChannel_ph->{PwmPeriodDefault}{content};
                    # $PeriodDefault [0.1 degree], 7200 = 720 degree
                    # re-quantization to angle clock [0x8000/720 degree]
                    if (int($PeriodDefault) != 0)
                    {
                        $PeriodDefaultTicks = int(($PeriodDefault << 15) / 7200);
                    }
                    else
                    {
                        $PeriodDefaultTicks = int((1 << 15) / 7200); # to avoid division by zero below
                        $ReturnError .= "INFO: ANGLE synchronous signal $ecucPwmChannel_ph->{PwmChannel__KEY}{content}"
                                      . " contains an invalid period value: $PeriodDefault [0.1°CrS] treated as 0 \n-----------------------------------------\n";
                    }

                    #print("PeriodDefaultTicks: $PeriodDefaultTicks \n");
                    if (($PeriodDefaultTicks > 32768))
                    {
                        # check matching 720° boundary (0x8000)
                        my $PeriodAngle = $ecucPwmChannel_ph->{PwmPeriodDefault}{content};
                        $ReturnError .= "INFO: ANGLE synchronous signal $ecucPwmChannel_ph->{PwmChannel__KEY}{content}"
                                      . " contains an invalid period value: $PeriodDefault [0.1°CrS]\n"
                                      . " > 7200 (720°CrS) !\n"
                                      . "Or perl script has a rounding problem, "
                                      . "calculated PeriodAngleTicks: $PeriodDefaultTicks (720°= 32768 ticks) \n-----------------------------------------\n";
                    }

                    # correct deviation of 720 degree repetitive
                }
            }
            elsif ($timer_module =~ m/^GTM_TOM$/)
            {
                # reserve value 0xFFFF for non-reachable shift-slave pulse end event (= 0%)
                if ($PeriodDefaultTicks > 0xFFFE)   # greater 16bit ?
                {
                  $ReturnError .= "ERROR: Default period configured ("
                                 . $ecucPwmChannel_ph->{PwmPeriodDefault}{content}
                                 . ")[s] for $ecucPwmChannel_ph->{PwmChannel__KEY}{content}\n"
                                 ."cannot be achieved at run time\n"
                                 . "because GTM TOM on FX_Clock$clock_number is limited to "
                                 . eval(0xFFFE * $clock_resolution / 1000000)."ms \n"
                                 . "And your MaxPeriod is configured to $MaxPeriod \n-----------------------------------------\n";
                  $PeriodDefaultTicks = 0xFFFE;
                }
            }
            elsif ($timer_module =~ m/^GTM_XTOM_UNUSED$/)
            {
                # no check for dummy signals
            }

            # print("$ecucPwmChannel_ph->{PwmChannel__KEY}{content}\n");

            # 0xFFFF to 65535
            $PeriodDefaultTicks = int($PeriodDefaultTicks);
            # 219.7265 to 219 for angle base  [°CrS/10000ticks]
            $clock_resolution = int($clock_resolution);

            if ($ecucPwmChannel_ph->{PwmDutycycleDefault}{content} =~ m/^(0x)?[0-9]+$/) # valid 0-0x8000 ?
            {
               # pulse = duty * period / 100%,  100%=0x8000
               $PulseDefaultTicks  = int(($ecucPwmChannel_ph->{PwmDutycycleDefault}{content} * $PeriodDefaultTicks) / 32768);
               if ($PulseDefaultTicks > $PeriodDefaultTicks)
               {
                    # ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
                    # workaround: set pulse = period for 100%
                    # generates both pulse and period event/ISR on period boundary
                    $ReturnError .= "ERROR: PwmDutycycleDefault is greater than 100% ("
                                 . $ecucPwmChannel_ph->{PwmDutycycleDefault}{content}
                                 . ") for $ecucPwmChannel_ph->{PwmChannel__KEY}{content}\n"
                                 . "It is limited to (0 - 32768); 100% = 0x8000 \n-----------------------------------------\n";
                    $PulseDefaultTicks = $PeriodDefaultTicks;
               }
            }
            else
            {
                $ReturnError .= "ERROR: Invalid value for PwmDutycycleDefault ("
                             . $ecucPwmChannel_ph->{PwmDutycycleDefault}{content}
                             . ") for $ecucPwmChannel_ph->{PwmChannel__KEY}{content}\n"
                             . "It is limited to (0 - 32768); 100% = 0x8000 \n-----------------------------------------\n";
                $PulseDefaultTicks = 0;
            }

            # if channel is not configured for start offset, set start CN0 to 0.
            # That means the first period output is done with passive output level only (Gtm feature),
            # without active pulse,
            # report this by setting the start CM1 to 0 and only SR1 to $PulseDefaultTicks.

            # if CN0=0 the first period output for TOMs is always with clockbase FX_CLK0 [25ns]
            # and for ATOMs with clockbase F_GTM [10ns].
            # The configured clockbase is taken over at next period event if UPEN=true
            # (default by Gtm_Init).
            # This results in an implicit start offset for all channels not using FX_CLK0

            # do not use implicit [10ns] or [25ns] clock for offset, range may be not sufficient.
            # use a ForceUpdate to take over CLK_SRC configuration and start with CM0=SR0=offset value

            # tag PwmRbStartOffset is optional, "not exists" can happen for Generate action
            if ((exists $ecucPwmChannel_ph->{PwmRbStartOffset}->{content})
                  && ($ecucPwmChannel_ph->{PwmRbStartOffset}->{content} =~ m/^\d+$/)) # only integer ?
            {
              $start_offset = $ecucPwmChannel_ph->{PwmRbStartOffset}->{content};
              # start with first period = StartOffset and pulse = 0,
              # CLK_SRC, CM0, CM1 are updated in Ini by a ForceUpdate-trigger,
              # therefor SR0, SR1 must contain startoffset values and cannot be used to store
              # configured values. These are re-written in Ini after ForceUpdate.
              # With CN0=0 the first CM0 output is always passive level without pulse
              if ($start_offset == 0)
              {
                # If StartOffset==0 then a pulse output can only be done by an immediate period event
                # set either (CN0=period-1) or (CM0=1) -- use CM0 handling here
                $PeriodStartValue = 1;
                $PulseShadowValue  = 0; # no pulse for first period output
              }
              else
              {
                  # set CM0, SR0 of channel as StartOffset, configured SRx values are written in Ini before channel enable
                  # PeriodStartValue [ticks] = StartOffset * StartOffsetPeriodBaseTicks / StartOffsetMaxNumber
                  # PeriodStartValue [ticks] = StartOffset * ($StartOffsetPeriodBaseSec * 1000000000) / $clock_resolution) / StartOffsetMaxNumber

                  $PeriodStartValue = int(($start_offset * ($StartOffsetPeriodBaseSec * 1000000000) ) / ($clock_resolution * $StartOffsetMaxNumber) );
                  $PulseShadowValue  = 0; # no pulse for first period output
              }
              # configuration parameter Pwm_Cfg_StartOffsetEnable_u32 is 32bit and can handle channel ids 0-31.
              # It is no problem to have more than 32 signals configured generally
              # but startoffset must not be enabled for these signals (id>31)
              # check in Generate only, because PwmChannelId is empty in Forward, will be calculated and pushed later
              if ((exists $ecucPwmChannel_ph->{PwmChannelId}{content}) && ($ecucPwmChannel_ph->{PwmChannelId}{content} > 31))
              {
       	          $ReturnError .= "ERROR: StartOffset feature can only be enabled for signal numbers 0 - 31 (32bit variable limitation),\n"
                               . "but your signal $ecucPwmChannel_ph->{PwmChannel__KEY}{content} has number $ecucPwmChannel_ph->{PwmChannelId}{content} (alphabetical order) \n-----------------------------------------\n";
              }
              #print("\nStartOffsetPeriodBaseSec = $StartOffsetPeriodBaseSec\nclock_resolution = $clock_resolution\nPeriodStartValue = $PeriodStartValue\n");
              #print("\n$ecucPwmChannel_ph->{PwmChannel__KEY}{content}  $ecucPwmChannel_ph->{PwmChannelId}{content}\n"); ##############################
            }
            else
            {
              $start_offset     = undef;
              $PeriodStartValue = $PeriodDefaultTicks;
              $PulseShadowValue = $PulseDefaultTicks;
            }

            my $PeriodShadowValue = $PeriodStartValue;
            my $PulseStartValue = 0;  # With CN0=0 start the first period output is always passive level, regardless of CM1

            # Normal Pwm meaning of registers
            # SR0, CM0 = period time = PeriodXxxValue
            # SR1, CM1 = pulse time  = PulseXxxValue (end edge of active pulse, start is always on CN0=0)

            if ($ecucPwmChannel_ph->{PwmChannelClass}{content} eq "PWM_FIXED_PERIOD_SHIFTED")
            {
                # New meaning of registers for shifted channels
                # SR0, CM0 = Start of active pulse = PeriodXxxValue
                # SR1, CM1 = End of active pulse   = PulseXxxValue
                # CN0 reset by master sync channel (master SR0, CM0 = period , SR1, CM1 = pulse, meaning as normal)

                # print("\n$ecucPwmChannel_ph->{PwmChannel__KEY}{content}  $ecucPwmChannel_ph->{PwmChannelId}{content}\n"); ##############################
                #print("offset = $ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftOffset}{content}\nManualStart = $ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftManualStart}{content}\n");
                # microseconds to ticks
                my $OffsetTicks = int(($ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftOffset}{content} * 1000 ) / $clock_resolution);

                if ($OffsetTicks < 2)
                {
                    # workaround for GTM errata regarding CM0 = 0 or 1
                    $OffsetTicks = 2;
                }

                # offset makes no sense for PWM_CENTER_ALIGNED, ignore configuration and set to workaround value
                if ( (exists $ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftSigGroupAlignment}{content})
                    && ($ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftSigGroupAlignment}{content} eq "PWM_CENTER_ALIGNED") )
                {
                    $PwmShiftAlignment = "PWM_CENTER_ALIGNED";
                    $OffsetTicks = 2;
                }
                else
                {
                    $PwmShiftAlignment = "PWM_LEFT_ALIGNED";
                    # offset regulary taken from above
                }

                $PwmShiftMasterChan = $ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftMasterChannel}{content};
                $PwmShiftOffset = $OffsetTicks;

                if (!exists($$ChanSortStruct_ph{$PwmShiftMasterChan}))
                {
                    # Shift channel configured before Master channel, write new list entry for master with master flag
                    # further tags must be written later but WITHOUT push,
                    # otherwise you get a second list entry for the same PBvar
                    push(   @{$$ChanSortStruct_ph{$PwmShiftMasterChan}},
                            {
                            'PostBuildCfg'          => $ecucPostBuildConfig_ph->{PwmChannelConfigSet__KEY}{content},
                            'PwmIsShiftMaster'        => 'yes'
                            }
                        );
                }
                else
                {
                    # Shift channel configured after Master channel, master list element still exists
                    # so write master flag into right list element WITHOUT push,
                    # otherwise you get a second list entry for the same PBvar
                    foreach my $PbVarEntry_h (@{$$ChanSortStruct_ph{$PwmShiftMasterChan}})
                    {
                        if (($PbVarEntry_h->{PostBuildCfg} eq $ecucPostBuildConfig_ph->{PwmChannelConfigSet__KEY}{content}))
                        {
                            $PbVarEntry_h->{PwmIsShiftMaster} = 'yes'; # (over)write master flag, multiple shift channel writes are allowed
                        }
                    }
                }

                if ( (exists $ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftManualStart}{content})
                    && (conf_process::GetBoolean($ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftManualStart}{content}, 'PwmRbShiftManualStart') == 1) )
                {
                    # Manual Start, wait for function call to start output, passive level instead
                    if ($timer_module =~ m/^GTM_ATOM$/)
                    {
                        $PeriodStartValue  = 0xFFFFFF;  # CM0 > period, so active edge is never reached
                        $PeriodShadowValue = 0xFFFFFF;  # SR0 > period, so active edge is never reached
                        $PulseStartValue   = 0xFFFFFF;  # CM1 > period, so passive edge is never reached
                        $PulseShadowValue  = 0xFFFFFF;  # SR1 > period, so passive edge is never reached
                    }
                    elsif ($timer_module =~ m/^GTM_TOM$/)
                    {
                        $PeriodStartValue  = 0xFFFF;  # CM0 > period, so active edge is never reached
                        $PeriodShadowValue = 0xFFFF;  # SR0 > period, so active edge is never reached
                        $PulseStartValue   = 0xFFFF;  # CM1 > period, so passive edge is never reached
                        $PulseShadowValue  = 0xFFFF;  # SR1 > period, so passive edge is never reached
                    }
                    $PwmShiftManualStart = 'TRUE';
                }
                else
                {
                    # Automated Start after Ini
                    if ($timer_module =~ m/^GTM_ATOM$/)
                    {
                        $PeriodStartValue  = 0xFFFFFF; # passive level for first period output
                        # CM0 > period, so active edge is never reached
                    }
                    elsif ($timer_module =~ m/^GTM_TOM$/)
                    {
                        $PeriodStartValue  = 0xFFFF; # passive level for first period output
                        # CM0 > period, so active edge is never reached
                    }

                    if ($PwmShiftAlignment eq "PWM_CENTER_ALIGNED")
                    {
                        # PWM_CENTER_ALIGNED
                        # pulse start = period/2 - pulse/2  (SR0 = $PeriodShadowValue)
                        # pulse end = pulse start + pulse   (SR1 = $PulseShadowValue)
                        $PeriodShadowValue = int(($PeriodDefaultTicks - $PulseDefaultTicks) / 2);
                        if ($PeriodShadowValue < 2)
                        {
                            # take care about GTM errata regarding CM0 = 0 or 1, min_value = 2 ticks
                            $PeriodShadowValue = 2;
                        }
                        $PulseStartValue   = $PeriodShadowValue + $PulseDefaultTicks;
                        $PulseShadowValue  = $PeriodShadowValue + $PulseDefaultTicks;
                    }
                    else
                    {
                        # PWM_LEFT_ALIGNED
                        $PeriodShadowValue = $OffsetTicks;            # offset
                        $PulseStartValue   = $OffsetTicks + $PulseDefaultTicks;
                        $PulseShadowValue  = $OffsetTicks + $PulseDefaultTicks;
                    }
                    # for duty = 100% the PulseXxxValue is always greater than $PeriodDefaultTicks,
                    # passive Xx1 event not reached, always active by Xx0 event

                    # for duty = 0% the $PeriodShadowValue (SR0) must be set to greater than $PeriodDefaultTicks,
                    # active Xx0 event not reached, always passive by Xx1 event
                    if ($PulseDefaultTicks == 0)
                    {
                        $PeriodShadowValue = $PeriodDefaultTicks + 1;
                        # Max ($PeriodDefaultTicks) is 0xxxFFe from above , Max ($PeriodShadowValue) is 0xxxFFF
                    }
                    if ($PulseStartValue > $PeriodStartValue) # check for greater MAX_UINT16 or MAX_UINT24
                    {
                        $PulseStartValue = $PeriodStartValue;
                    }
                    if ($PulseShadowValue > $PeriodStartValue) # check for greater MAX_UINT16 or MAX_UINT24
                    {
                        $PulseShadowValue = $PeriodStartValue;
                    }
                    $PwmShiftManualStart = 'FALSE';
                }

                if ( (exists $ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftIndependentApi}{content})
                    && (conf_process::GetBoolean($ecucPwmChannel_ph->{PwmRbShiftContainer}->{PwmRbShiftIndependentApi}{content}, 'PwmRbShiftIndependentApi') == 1) )
                {
                    $ecucPwmChannel_ph->{PwmChannelClass}{content} = "PWM_RB_SHIFTED_INDEPENDENT_API"
                }
                else
                {
                    $ecucPwmChannel_ph->{PwmChannelClass}{content} = "PWM_RB_SHIFTED_MASTER_FOLLOWER"
                }
                $PeriodDefaultTicks = $OffsetTicks; # for further handling CM0 = offset (start edge) value

            }

            my $ecucPwmChannel_ShortName_s = $ecucPwmChannel_ph->{PwmChannel__KEY}{content};

            # print("$ecucPwmChannel_ShortName_s : PeriodStartValue = $PeriodStartValue\n");
            # conf_process::Log("$ecucPwmChannel_ShortName_s : CounterStartValue = $PeriodStartValue\n");

            if ($timer_module ne "GTM_XTOM_UNUSED")
            {
               if ( (exists $ecucPwmChannel_ph->{PwmNotification})
                 && ($ecucPwmChannel_ph->{PwmNotification}{content} ne '')
                 && ($ecucPwmChannel_ph->{PwmNotification}{content} ne 'NULL_PTR'))
               {
                  # notification present, push IRQ container
                  push (@PwmTomList,
                  {
                          'rba_Gtm_Tom__KEY'    => {'content' => $ecucPwmChannel_ShortName_s},
                          'rba_Gtm_Tom_4a_Ctrl' => {'content' => $gtm_ctrl_reg},
                          'rba_Gtm_Tom_4b_Cn0'  => {'content' => "0"},
                          'rba_Gtm_Tom_4c_Cm0'  => {'content' => $PeriodStartValue},
                          'rba_Gtm_Tom_4d_Sr0'  => {'content' => $PeriodShadowValue},
                          # With CN0=0 the first CM0 output is always passive level, regardless of CM1
                          'rba_Gtm_Tom_4e_Cm1'  => {'content' => $PulseStartValue},
                          'rba_Gtm_Tom_4f_Sr1'  => {'content' => $PulseShadowValue},
                          'rba_Gtm_Tom_1_Irq'   => {
                              'rba_Gtm_Tom_1_Irq__KEY' => {'content' => 'rba_Gtm_Tom_1_Irq'},
                              'rba_Gtm_Tom_IrqId'      => {'content' => $irq_name},
                              'rba_Gtm_Tom_IrqType'    => {'content' => 'yes'}
                           }
                  });
               }
               else
               {
                  # no notification, dont push IRQ container
                  push (@PwmTomList,
                  {
                          'rba_Gtm_Tom__KEY'    => {'content' => $ecucPwmChannel_ShortName_s},
                          'rba_Gtm_Tom_4a_Ctrl' => {'content' => $gtm_ctrl_reg},
                          'rba_Gtm_Tom_4b_Cn0'  => {'content' => "0"},
                          'rba_Gtm_Tom_4c_Cm0'  => {'content' => $PeriodStartValue},
                          'rba_Gtm_Tom_4d_Sr0'  => {'content' => $PeriodShadowValue},
                          # With CN0=0 the first CM0 output is always passive level, regardless of CM1
                          'rba_Gtm_Tom_4e_Cm1'  => {'content' => $PulseStartValue},
                          'rba_Gtm_Tom_4f_Sr1'  => {'content' => $PulseShadowValue}
                  });
               }
            }

            my $PbVarEntryFound_s = 'no';
            if (exists($$ChanSortStruct_ph{$ecucPwmChannel_ShortName_s}))
            {
                foreach my $PbVarEntry_h (@{$$ChanSortStruct_ph{$ecucPwmChannel_ShortName_s}})
                {
                    # special handling for master / slave signals used by PWM_FIXED_PERIOD_SHIFTED
                    # depending on order of occurrance a minimum channel entry exists ('PwmIsShiftMaster'        => 'yes')
                    # further tags must be written but WITHOUT push,
                    # otherwise you get a second list entry for the same PBvar
                    if (($PbVarEntry_h->{PostBuildCfg} eq $ecucPostBuildConfig_ph->{PwmChannelConfigSet__KEY}{content}))
                    {
                        # minimum channel entry exists, write the remainder
                        $PbVarEntryFound_s = 'yes';
                        $PbVarEntry_h->{PwmChannelId} = $ecucPwmChannel_ph->{PwmChannelId}{content};
                        $PbVarEntry_h->{PbCfg_Module} = $ecucPwmChannel_ph->{Module};
                        $PbVarEntry_h->{PbCfg_FileRef} = $ecucPwmChannel_ph->{FileRef};
                        $PbVarEntry_h->{PwmChannelClass} = $ecucPwmChannel_ph->{PwmChannelClass}{content};
                        $PbVarEntry_h->{PwmPeriodDefaultTicks} = $PeriodDefaultTicks;
                        $PbVarEntry_h->{PwmPulseDefaultTicks} = $PulseDefaultTicks;
                        $PbVarEntry_h->{PwmClockNumber} = $clock_number;
                        $PbVarEntry_h->{PwmClockResolution} = $clock_resolution;
                        $PbVarEntry_h->{PwmIdleState} = $ecucPwmChannel_ph->{PwmIdleState}{content};
                        $PbVarEntry_h->{PwmNotification} = $ecucPwmChannel_ph->{PwmNotification}{content};
                        $PbVarEntry_h->{PwmPolarity} = $ecucPwmChannel_ph->{PwmPolarity}{content};
                        $PbVarEntry_h->{PwmTimebase} = $ecucPwmChannel_ph->{PwmRbTimebase}{content};
                        $PbVarEntry_h->{PwmTimerUnit} = $timer_module;
                        $PbVarEntry_h->{PwmStartOffset} = $start_offset;
                        $PbVarEntry_h->{PwmPeriodStartValue} = $PeriodShadowValue;
                        $PbVarEntry_h->{PwmShiftMasterChan} = $PwmShiftMasterChan;
                        $PbVarEntry_h->{PwmShiftOffset} = $PwmShiftOffset;
                        $PbVarEntry_h->{PwmShiftAlignment} = $PwmShiftAlignment;
                        $PbVarEntry_h->{PwmShiftManualStart} = $PwmShiftManualStart;
                    }
                }
            }
            if ($PbVarEntryFound_s eq 'no')
            {
                push(   @{$$ChanSortStruct_ph{$ecucPwmChannel_ShortName_s}},
                    {
                    'PwmChannelId'          => $ecucPwmChannel_ph->{PwmChannelId}{content},
                    'PostBuildCfg'          => $ecucPostBuildConfig_ph->{PwmChannelConfigSet__KEY}{content},
                    'PbCfg_Module'          => $ecucPwmChannel_ph->{Module},
                    'PbCfg_FileRef'         => $ecucPwmChannel_ph->{FileRef},
                    'PwmChannelClass'       => $ecucPwmChannel_ph->{PwmChannelClass}{content},
                    'PwmPeriodDefaultTicks' => $PeriodDefaultTicks,
                    'PwmPulseDefaultTicks'  => $PulseDefaultTicks,
                    'PwmClockNumber'        => $clock_number,
                    'PwmClockResolution'    => $clock_resolution,
                    'PwmIdleState'          => $ecucPwmChannel_ph->{PwmIdleState}{content},
                    'PwmNotification'       => $ecucPwmChannel_ph->{PwmNotification}{content},
                    'PwmPolarity'           => $ecucPwmChannel_ph->{PwmPolarity}{content},
                    'PwmTimebase'           => $ecucPwmChannel_ph->{PwmRbTimebase}{content},
                    'PwmTimerUnit'          => $timer_module,
                    'PwmStartOffset'        => $start_offset,
                    'PwmPeriodStartValue'   => $PeriodShadowValue,
                    'PwmShiftMasterChan'    => $PwmShiftMasterChan,
                    'PwmShiftOffset'        => $PwmShiftOffset,
                    'PwmShiftAlignment'     => $PwmShiftAlignment,
                    'PwmShiftManualStart'   => $PwmShiftManualStart
                    }
                );
            }

        } # loop PwmChannel

        $$GtmInfo_ph{rba_Gtm_Config}[$PbVar_count_s]->{rba_Gtm_Config__KEY}{content} = "rba_Gtm_Config$PbVarName_s";

        push (@{$$GtmInfo_ph{rba_Gtm_Config}[$PbVar_count_s]->{rba_Gtm_Tom}}, @PwmTomList);

        $PbVar_count_s +=1;
    } # loop PostBuildConfig_ph

    if ($ReturnError)
    {
        if($ReturnError =~ m/ERROR:/)
        {
            conf_process::Exit("PWM Errors present \n $ReturnError");
        }
        else
        {
            conf_process::Log("PWM Default Settings present \n $ReturnError");
        }
    }
}

#-----------------------------------------------------------------------------------------------------------------------
# Prepare AUTOSAR configuration (add IDs)
#-----------------------------------------------------------------------------------------------------------------------
sub Prepare
{
    my $path_Reports_s  = $_[1][6];

    # Create initial log entry
    my $nameAction_s = 'Pwm_Prepare';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('Pwm');

    # Check if Pwm configuration is available
    if(defined $ecuc_ph)
    {
        my %ChanSortStruct_h  = ();
        my $ChanSortStruct_ph = \%ChanSortStruct_h;

        # Get config set information from ECUC values
        my $ecucConfig_ph = $ecuc_ph->{PwmChannelConfigSet};
        my $ReturnError = CheckChannelConfigData($ecucConfig_ph);

        if ($ReturnError)
        {
            if($ReturnError =~ m/ERROR:/)
            {
                conf_process::Exit("PWM Errors present \n $ReturnError");
            }
            else
            {
                conf_process::Log("PWM Default Settings present \n $ReturnError");
            }
        }


        # Loop over all available PostBuild configurations, means each array index and collect channels
        foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
        {
            # Loop over all available channel configurations
            foreach my $ecucPwmChannel_ph (@{$ecucPostBuildConfig_ph->{PwmChannel}}) # array of channel information
            {
                push(   @{$$ChanSortStruct_ph{$ecucPwmChannel_ph->{PwmChannel__KEY}{content}}},
                        {
                        'PwmChannelId'          => undef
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
                $PbVarEntry_h->{PwmChannelId} = $ChanIdCalculated; # next number
            }
            $ChanIdCalculated += 1;
        }

        my @PwmChannelConfigSet;
        my %PwmPushBody_h =
        (
            'Pwm__KEY'      => {'content' => 'Pwm'},
            'PwmChannelConfigSet'      => \@PwmChannelConfigSet,     # first the reference, then fill the content
        );

        foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
        {
            my @ChanListPush;
            foreach my $ecucPwmChannel_ph (@{$ecucPostBuildConfig_ph->{PwmChannel}})
            {
                # if a channel is configured in minimum one configset, it is available in array element [0]
                $ecucPwmChannel_ph->{PwmChannelId}{content} = (@{$ChanSortStruct_h{$ecucPwmChannel_ph->{PwmChannel__KEY}{content}}}[0]->{PwmChannelId});

                push (@ChanListPush,
                {
                    'PwmChannel__KEY'  => {'content' => $ecucPwmChannel_ph->{PwmChannel__KEY}{content}},
                    'PwmChannelId'     => {'content' => $ecucPwmChannel_ph->{PwmChannelId}{content}}
                });
            }
            push (@PwmChannelConfigSet,
            {
                'PwmChannelConfigSet__KEY'     => {'content' => $ecucPostBuildConfig_ph->{PwmChannelConfigSet__KEY}{content}},
                'PwmChannel'     => \@ChanListPush
            });
        }

        #conf_process::CreateDumpFile("$path_Reports_s/global_hash_Pwmprepare.txt");
        #conf_process::CreateDumpFile("$path_Reports_s/Pwm_Dump.txt", "Pwm");

        # push channel ids into BCT config sets
        conf_process::Push(
          "Pwm",
          ["Pwm"],
           \%PwmPushBody_h,
          '/AUTOSAR_Pwm/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("No Pwm (MCAL) configuration present.\nNothing prepared.\n");
    }

    # Create final log entry
    conf_process::Log("Pwm Prepare finished");
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}

