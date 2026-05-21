#! /usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2015. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtLib_Timer;
use strict;
use warnings;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# Static variables
#----------------------------------------------------------------------------------------------------------------------
# Timer Count
my $timerCount_s = 1;


sub ProcessTimer
{
    my $genfiles_ph = $_[0];
    my $ecuc_ph = $_[1];


    # Check the ecuc values and store them in a local hash
    my $signal_list_ph = ProcessTimerData($ecuc_ph, $genfiles_ph);

    # Create the Timer part in the .c and .h files
    GenerateCfg($signal_list_ph, $genfiles_ph);
}


####################################################################################################
#
# ProcessTimerDate
#
# This routine process the configuration data and transfer it in a local hash
#
####################################################################################################
sub ProcessTimerData
{
    my $ecuc_ph = $_[0];
    my $genfiles_ph = $_[1];

    #-------------------------------------------------------------------------------------------
    # Read the configuration and collect the data
    #-------------------------------------------------------------------------------------------

    my $signal_list_ph;

    #Without GPT functionality only one timer is possible

    $signal_list_ph->{Timer}{nrTimer} = 1;


    # Process the timer configuration
    my $devAll_cnt_s = 0;
    my $dev_cnt_s = 0;
    $signal_list_ph->{cntMaxSignalInConfig} = 0;

    foreach my $configs_ph (sort { $a->{rba_IoExtLib_ConfigSet__KEY}{content} cmp $b->{rba_IoExtLib_ConfigSet__KEY}{content} } @{$ecuc_ph->{rba_IoExtLib_ConfigSet}})
    {

        #-------------------------------------------------------------------------------------------
        # get name of config set and extension (e.g rba_IoExtLibConfigSet_4cyl and _4Cyl)
        #-------------------------------------------------------------------------------------------
        my $CfgName_s     = $configs_ph->{rba_IoExtLib_ConfigSet__KEY}{content};
        my $configSetName_s  = "";

        if($CfgName_s =~ /^rba_IoExtLib_ConfigSet$/)
        {
            $configSetName_s = "_ConfigSet";
        }
        elsif ( $CfgName_s =~ /^rba_IoExtLib_ConfigSet(_.+)$/ )
        {
            $configSetName_s = $1;
        }
        else
        {
            conf_process::Exit("# ERROR rba_IoExtLib : not a valid PostBuild configuration name\n".
                               "#                                                                   \n".
                               "# $CfgName_s is not a valid PostBuild configuration name!           \n".
                               "#                                                                   \n".
                               "# Valid names are: rba_IoExtLib_ConfigSet or                       \n".
                               "# rba_IoExtLib_ConfigSet_<PostbuildName>                           \n"
                               );
        }


        # check if timer configurations are available
        if((exists $configs_ph->{rba_IoExtLib_Timer}) && (scalar @{$configs_ph->{'rba_IoExtLib_Timer'}} != 0))
        {
            $dev_cnt_s = 0;
            foreach my $timer_s (sort { $a->{content} cmp $b->{content} } @{$configs_ph->{rba_IoExtLib_Timer}})
            {
                $dev_cnt_s++;

                #check if signal name is available
                my $signalName_s = "";
                if( exists($timer_s->{content}))
                {
                     $signalName_s = $timer_s->{content};
                }
                else
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_Timer.pm)    \n". ### error
                                        "#                                  \n". ### error
                                        "# rba_IoExtLib_Timer is missing \n"  ### error
                                        );
                }

                # check if already a entry with the same signal name exists
                if(!exists ($signal_list_ph->{configSet}{$configSetName_s}{signalName}{$signalName_s}))
                {
                    $signal_list_ph->{configSet}{$configSetName_s}{signalName}{$signalName_s} = 1;

                    # check if the device is already present in the global device list
                    if(!exists $signal_list_ph->{signalName}{$signalName_s})
                    {
                        $signal_list_ph->{signalName}{$signalName_s} = $devAll_cnt_s;
                        $signal_list_ph->{signalCnt}{$devAll_cnt_s} = $signalName_s;
                        $signal_list_ph->{configSet}{$configSetName_s}{Signals}{$devAll_cnt_s}{IndexPrio} = $dev_cnt_s;
                        $signal_list_ph->{configSet}{$configSetName_s}{Signals}{$devAll_cnt_s}{SignalName} = $signalName_s;
                        $devAll_cnt_s++;
                    }
                    else
                    {
                        $signal_list_ph->{configSet}{$configSetName_s}{Signals}{$signal_list_ph->{signalName}{$signalName_s}}{IndexPrio} = $dev_cnt_s;
                        $signal_list_ph->{configSet}{$configSetName_s}{Signals}{$signal_list_ph->{signalName}{$signalName_s}}{SignalName} = $signalName_s;
                    }
                }
                else
                {
                    # found a entry in the same config set with the same signal name, exit with an error
                    conf_process::Exit( "# ERROR (rba_IoExtLib_Timer.pm)              \n". ### error
                                        "#                                            \n". ### error
                                        "# ARXML-Tag Timer, name $signalName_s        \n". ### error
                                        "# is double configured in $configSetName_s   \n"  ### error
                                        );
                }
            }
            # Save signal count
            $signal_list_ph->{configSet}{$configSetName_s}{Signal_cnt} = $dev_cnt_s;
        }
        else
        {
            $genfiles_ph->{REPORT}{CONTENT} .= "WARNING:\nNo Timer signal configuration";
            $genfiles_ph->{REPORT}{CONTENT} .= "found in configuration set \"$configSetName_s\"\n";
            $signal_list_ph->{configSet}{$configSetName_s}{Signal_cnt} = 0;

        }

        # Generate max Signal count
        if($signal_list_ph->{cntMaxSignalInConfig} < $dev_cnt_s)
        {
            $signal_list_ph->{cntMaxSignalInConfig} = $dev_cnt_s;
        }
    }
    $signal_list_ph->{cntAllSignals} = $devAll_cnt_s;

    return $signal_list_ph;
}

####################################################################################################
#
# GenerateCfg
#
# This routine generate the Timer part in the config file
#
####################################################################################################
sub GenerateCfg
{
    my $signal_list_ph = $_[0];
    my $genfiles_ph = $_[1];

    #create timer section in report
    $genfiles_ph->{REPORT}{CONTENT} .=<<EOT;
\n\n####################################################################################################
#    TIMER
####################################################################################################\n\n
EOT


    #PB configuration
    my $pbConfigDeclaration_s = "const rba_IoExtLib_Pb_tst rba_IoExtLib_Pb_cas[RBA_IOEXTLIB_CONFIGSETS] =\n{";
    my $pbConfigDeclaration_extern_s = "extern const rba_IoExtLib_Pb_tst rba_IoExtLib_Pb_cas[RBA_IOEXTLIB_CONFIGSETS];";

    #-------------------------------------------------------------------------------------------
    # Process the collected data
    #-------------------------------------------------------------------------------------------

    # Timer parameter
    my $config_timer_s = "rba_IoExtLib_Timer_tst rba_IoExtLib_Timer_s[";
    $config_timer_s .= "$signal_list_ph->{Timer}{nrTimer}"."] =\n{\n";
    my $config_timer_extern_s = "extern rba_IoExtLib_Timer_tst rba_IoExtLib_Timer_s[";
    $config_timer_extern_s .= "$signal_list_ph->{Timer}{nrTimer}"."];\n";

    # Priority Table
    # Length of the prio Array is 1 bigger than RBA_IOEXTLIB_MAXSIGNALCNT, because index 0 of array is not used
    my $prioArrayLength = $signal_list_ph->{cntMaxSignalInConfig} + 1;
    my $priority_table_extern_s = "extern uint32 rba_IoExtLib_TimerPrio_au32[$prioArrayLength];";
    my $priority_table_s = "uint32 rba_IoExtLib_TimerPrio_au32[";
    $priority_table_s .= "$prioArrayLength];";
    my $config_defines_s = sprintf("#define %-70s %s\n","RBA_IOEXTLIB_TIMER_MAXSIGNALCNT","$signal_list_ph->{cntMaxSignalInConfig}");

    # Timer array initailisation
    for (my $count_s = 0; $count_s < $signal_list_ph->{Timer}{nrTimer}; $count_s++)
    {
        # Generate Timer priority Arrays
        $config_timer_s .= "    {\n        0,\n        0,\n        0,\n        NULL_PTR,\n    },\n";
    }
    $config_timer_s =~ s/,$//;   #Delete last commata in signal list
    $config_timer_s .= "\n};";

    # Generate define for max timer usage
    $config_defines_s .= sprintf("#define %-70s %s\n","RBA_IOEXTLIB_TIMERCNT","$signal_list_ph->{Timer}{nrTimer}");

    my $prioLookUpTable_s = "";
    my $prioLookUpTable_extern_s = "";
    my $config_cnt_s = 0;

    foreach my $actual_config_s (sort (keys %{$signal_list_ph->{configSet}}))
    {

        if(0 < $signal_list_ph->{configSet}{$actual_config_s}{Signal_cnt} )
        {
            # Gererate Timer and Signal count defines
            $config_defines_s .= sprintf("#define %-70s %s\n","RBA_IOEXTLIB_"."$config_cnt_s"."_SIGNALCNT",
                                  "$signal_list_ph->{configSet}{$actual_config_s}{Signal_cnt}");

            # Post Build declaration for the signals
            $prioLookUpTable_s .= "/* Config_"."$config_cnt_s"." Priority list $actual_config_s */\n";
            $prioLookUpTable_s .= "const uint32 rba_IoExtLib_"."$config_cnt_s";
            $prioLookUpTable_s .= "_Signal_s[$signal_list_ph->{cntAllSignals}] =\n{\n";
            $prioLookUpTable_s .= "    /* index prio list, $actual_config_s */";
            $prioLookUpTable_extern_s .= "extern const uint32 ";
            $prioLookUpTable_extern_s .= "rba_IoExtLib_"."$config_cnt_s"."_Signal_s[$signal_list_ph->{cntAllSignals}];\n";

            # create index prio list
            foreach my $actual_device_s (sort{$a<=>$b} (keys %{$signal_list_ph->{signalCnt}}))
            {
                if(exists ($signal_list_ph->{configSet}{$actual_config_s}{Signals}{$actual_device_s}))
                {
                    $prioLookUpTable_s .= "\n    ";
                    $prioLookUpTable_s .="$signal_list_ph->{configSet}{$actual_config_s}{Signals}{$actual_device_s}{IndexPrio},";
                    $prioLookUpTable_s .= "        ";
                    $prioLookUpTable_s .="/* $signal_list_ph->{configSet}{$actual_config_s}{Signals}{$actual_device_s}{SignalName} */";
                }
                else
                {
                    $prioLookUpTable_s .= "\n    0,        ";
                    $prioLookUpTable_s .= "/* $signal_list_ph->{signalCnt}{$actual_device_s} not configured */";
                }
            }
            $prioLookUpTable_s .= "\n};\n";

        }

        if($config_cnt_s != 0)
        {
            $pbConfigDeclaration_s .= ",";
        }


        if(0 < $signal_list_ph->{configSet}{$actual_config_s}{Signal_cnt})
        { #config set available

            # create PB configuration
            $pbConfigDeclaration_s .= "\n    { /* [$config_cnt_s] $actual_config_s */\n";
            $pbConfigDeclaration_s .= "        &rba_IoExtLib_Timer_s[0],\n";
            $pbConfigDeclaration_s .= "        &rba_IoExtLib_"."$config_cnt_s"."_Signal_s[0],\n";
            $pbConfigDeclaration_s .= "        &rba_IoExtLib_TimerPrio_au32[0],\n";
            $pbConfigDeclaration_s .= "        RBA_IOEXTLIB_TIMERCNT,\n";
            $pbConfigDeclaration_s .= "        RBA_IOEXTLIB_"."$config_cnt_s"."_SIGNALCNT\n    }";
        }
        else
        { #configset not available

            # create PB configuration
            $pbConfigDeclaration_s .= "\n    { /* No Timer configuration for $actual_config_s */\n";
            $pbConfigDeclaration_s .= "        &rba_IoExtLib_Timer_s[0],\n";
            $pbConfigDeclaration_s .= "        NULL_PTR,\n";
            $pbConfigDeclaration_s .= "        &rba_IoExtLib_TimerPrio_au32[0],\n";
            $pbConfigDeclaration_s .= "        0,\n";
            $pbConfigDeclaration_s .= "        0\n    }";
        }
        $config_cnt_s++;
    }
    $pbConfigDeclaration_s .= "\n};";

    my $signalDefines_s = "";
    foreach my $actual_deviceNum_s (sort keys %{$signal_list_ph->{signalCnt}})
    {
        $signalDefines_s .= sprintf("#define %-70s %s\n","rba_IoExtLibConf_rba_IoExtLibTimer_$signal_list_ph->{signalCnt}{$actual_deviceNum_s}","$actual_deviceNum_s");
    }
    $signalDefines_s .= "\n\n";

    # create max signal id, signal index starts by 0 -> - 1 is necessary
    my $maxSignalId_s = 0;
    if($signal_list_ph->{cntAllSignals} > 0)
    {
        $maxSignalId_s = $signal_list_ph->{cntAllSignals} - 1;
    }

    $signalDefines_s .= sprintf("#define %-70s %s\n","RBA_IOEXTLIB_TIMER_MAXSIGNALID","$maxSignalId_s");

    $genfiles_ph->{REPORT}{CONTENT} .= "Found $config_cnt_s configuration sets.\n\n";
    $genfiles_ph->{REPORT}{CONTENT} .= "Found $signal_list_ph->{cntAllSignals} different Timer device types.\n\n";

    # Generate defines for array limits
    my $general_defines_s .= sprintf("#define %-70s %s",'RBA_IOEXTLIB_TIMER_CFG_CNT',$config_cnt_s);

    # Replace placeholders with content
    $genfiles_ph->{PBCFG_C}{CONTENT} =~ s/<\/RBA_IOEXTLIB_PBTIMER\/>/$pbConfigDeclaration_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_EXTERN_PBTIMER\/>/$pbConfigDeclaration_extern_s/g;
    $genfiles_ph->{PBCFG_C}{CONTENT} =~ s/<\/RBA_IOEXTLIB_TIMERARRAY\/>/$config_timer_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_EXTERN_TIMERARRAY\/>/$config_timer_extern_s/g;
    $genfiles_ph->{PBCFG_C}{CONTENT} =~ s/<\/RBA_IOEXTLIB_PRIORITYTABLE\/>/$priority_table_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_EXTERN_PRIORITYTABLE\/>/$priority_table_extern_s/g;
    $genfiles_ph->{PBCFG_C}{CONTENT} =~ s/<\/RBA_IOEXTLIB_PRIORITYLOOKTABLE\/>/$prioLookUpTable_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_EXTERN_PRIORITYLOOKTABLE\/>/$prioLookUpTable_extern_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_SIGNAL_DEFINES\/>/$signalDefines_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_TIMER_CONFIG_DEFINES\/>/$config_defines_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT} =~ s/<\/RBA_IOEXTLIB_TIMER_GERERAL\/>/$general_defines_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_TIMER_GERERAL\/>/$general_defines_s/g;

}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}
