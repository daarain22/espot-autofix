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

package rba_IoExtLib_KeepAlive;
use strict;
use warnings;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# Static variables
#----------------------------------------------------------------------------------------------------------------------

# Number max allowed KeepAlive Devices, a 32Bit varriable is used to set the status
my $maxKeepAliveDev_s = 32;

####################################################################################################
#
# ProcessKeepAlive
#
# This routine process the KeepAlive configuration
#
####################################################################################################
sub ProcessKeepAlive
{
    my $genfiles_ph = $_[0];
    my $ecuc_ph = $_[1];

    $genfiles_ph->{REPORT}{CONTENT} .= <<EOT;
####################################################################################################
#    KEEPALIVE
####################################################################################################\n\n
EOT

    if ( 1 == conf_process::GetBoolean($ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_KeepAliveActive'}{content}))
    {
        # Check the ecuc values and store them in a local hash
        my $keepalive_ph = ProcessKeepAliveData($ecuc_ph, $genfiles_ph);

        # Get max device and Config number
        my %configSetParam_h = GetDevAndConfigNumber($keepalive_ph);


        #if no KeepAlive device configured disable KeepAlive
        if( 0 == $configSetParam_h{maxDeviceNumber} )
        {
            $genfiles_ph->{REPORT}{CONTENT} .= "No KeepAlive devices configured.\n";
            GenerateEmptyCfg($genfiles_ph);
        }
        else
        {
            # Error if more devices are specified than allowed
            if( $configSetParam_h{maxDeviceNumber} > $maxKeepAliveDev_s)
            {
                conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                    "#                                                      \n". ### error
                                    "# More devices for KeepAlive configured than allowed   \n". ### error
                                    "# Max $maxKeepAliveDev_s devices are possible          \n"  ### error
                                  );
            }

            # Create the KeepAlive part in the .c and .h files
            GenerateCfg($keepalive_ph, \%configSetParam_h, $genfiles_ph);

        }
    }
    else
    {
        #disable KeepAlive
        GenerateEmptyCfg($genfiles_ph);
    }
}

####################################################################################################
#
# ProcessKeepAliveData
#
# This routine process the configuration data and transfer it in a local hash
#
####################################################################################################
sub ProcessKeepAliveData
{
    my $ecuc_ph = $_[0];
    my $genfiles_ph = $_[1];

    #-------------------------------------------------------------------------------------------
    # Read the data and place them into a intern hash
    #-------------------------------------------------------------------------------------------
    my $configHash_ph;
    my $cntDevice_s;


    #-------------------------------------------------------------------------------------------
    # Create define for activated/deactivated KeepAlive Reset
    #-------------------------------------------------------------------------------------------
    if(exists $ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_KeepAliveGenerateReset'})
    {
        my $isResetActivated_s = conf_process::GetBoolean($ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_KeepAliveGenerateReset'}{content});

        if( $isResetActivated_s != 0)
        {
        	# reset is activated
        	$configHash_ph->{'ActivateReset'} = "TRUE";
        }
        else
        {
        	# reset is disabled
        	$configHash_ph->{'ActivateReset'} = "FALSE";
        }
    }
    else
    {
    	# default: reset is activated
    	$configHash_ph->{'ActivateReset'} = "TRUE";
    }


    foreach my $configset_s (sort { $a->{rba_IoExtLib_ConfigSet__KEY}{content} cmp $b->{rba_IoExtLib_ConfigSet__KEY}{content} } @{$ecuc_ph->{'rba_IoExtLib_ConfigSet'}})
    {

        #-------------------------------------------------------------------------------------------
        # get name of config set and extension (e.g rba_IoExtLibConfigSet_4cyl and _4Cyl)
        #-------------------------------------------------------------------------------------------
        my $CfgName_s     = $configset_s->{rba_IoExtLib_ConfigSet__KEY}{content};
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

        $cntDevice_s = 0;

        if(exists $configset_s->{rba_IoExtLib_KeepAlive})
        {
            $genfiles_ph->{REPORT}{CONTENT} .= "\nConfig $configSetName_s include following KeepAlive devices:\n";

            foreach my $keepAliveSignals_s (sort { $a->{rba_IoExtLib_KeepAlive__KEY}{content} cmp $b->{rba_IoExtLib_KeepAlive__KEY}{content} } @{$configset_s->{rba_IoExtLib_KeepAlive}})
            {
                #-------------------------------------------------------------------------------------------
                # check KeepAlive DeviceName
                #-------------------------------------------------------------------------------------------
                if (!(exists $keepAliveSignals_s->{'rba_IoExtLib_KeepAlive__KEY'}{content}))
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# rba_IoExtLib_KeepAlive__KEY is missing in            \n". ### error
                                        "# rba_IoExtLib_KeepAlive in $configSetName_s           \n"  ### error
                                        );
                }
                if($keepAliveSignals_s->{'rba_IoExtLib_KeepAlive__KEY'}{content} eq "")
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# rba_IoExtLib_KeepAlive__KEY is empty                 \n". ### error
                                        "# in rba_IoExtLib_KeepAlive in $configSetName_s        \n"  ### error
                                        );
                }
                my $deviceName_s = uc($keepAliveSignals_s->{'rba_IoExtLib_KeepAlive__KEY'}{content});


                #-------------------------------------------------------------------------------------------
                # check KeepAlive DeviceNumber
                #-------------------------------------------------------------------------------------------
                if (!(exists $keepAliveSignals_s->{'rba_IoExtLib_DevNum'}))
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# rba_IoExtLib_DevNum is missing                       \n". ### error
                                        "# in $configSetName_s device: $deviceName_s            \n"  ### error
                                        );
                }

                if(! (@{$keepAliveSignals_s->{'rba_IoExtLib_DevNum'}} > 0))
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# rba_IoExtLib_DevNum Array has 0 entrys               \n". ### error
                                        "# in $configSetName_s device: $deviceName_s            \n"  ### error
                                        );
                }
                my @deviceNumber_a;
                push(@deviceNumber_a, @{$keepAliveSignals_s->{'rba_IoExtLib_DevNum'}} );

                #-------------------------------------------------------------------------------------------
                # check KeepAlive Drive Function
                #-------------------------------------------------------------------------------------------
                if (!(exists $keepAliveSignals_s->{'rba_IoExtLib_DrvFunc'}{content}))
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# rba_IoExtLib_DrvFunc is missing                      \n". ### error
                                        "# in $configSetName_s device: $deviceName_s            \n"  ### error
                                        );
                }

                if($keepAliveSignals_s->{'rba_IoExtLib_DrvFunc'}{content} eq "")
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# rba_IoExtLib_DrvFunc is empty                        \n". ### error
                                        "# in $configSetName_s device: $deviceName_s            \n"  ### error
                                        );
                }
                my $driveFunction_s = $keepAliveSignals_s->{'rba_IoExtLib_DrvFunc'}{content};

                #-------------------------------------------------------------------------------------------
                # check KeepAlive Drive Function
                #-------------------------------------------------------------------------------------------
                if (!(exists $keepAliveSignals_s->{'rba_IoExtLib_IniFunc'}{content}))
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# rba_IoExtLib_IniFunc is missing                      \n". ### error
                                        "# in $configSetName_s device: $deviceName_s            \n"  ### error
                                        );
                }

                if($keepAliveSignals_s->{'rba_IoExtLib_IniFunc'}{content} eq "")
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# rba_IoExtLib_IniFunc is empty                        \n". ### error
                                        "# in $configSetName_s device: $deviceName_s            \n"  ### error
                                        );
                }
                my $iniFunction_s = $keepAliveSignals_s->{'rba_IoExtLib_IniFunc'}{content};

                #-------------------------------------------------------------------------------------------
                # check KeepAlive include Header
                #-------------------------------------------------------------------------------------------
                if (!(exists $keepAliveSignals_s->{'rba_IoExtLib_IncludeHeader'}{content}))
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# ARXML-Tag rba_IoExtLib_IncludeHeader is missing      \n". ### error
                                        "# in $configSetName_s device: $deviceName_s            \n"  ### error
                                        );
                }

                if($keepAliveSignals_s->{'rba_IoExtLib_IncludeHeader'}{content} eq "")
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# ARXML-Tag rba_IoExtLib_IncludeHeader is empty        \n". ### error
                                        "# in $configSetName_s device: $deviceName_s            \n"  ### error
                                        );
                }
                my $includeHeader_s = $keepAliveSignals_s->{'rba_IoExtLib_IncludeHeader'}{content};

                $genfiles_ph->{REPORT}{CONTENT} .= "\n -$deviceName_s Drivefunction: $driveFunction_s    Initfunction: $iniFunction_s:\n";
                $genfiles_ph->{REPORT}{CONTENT} .= "  Number of devices:";
                foreach my $devNum_ph (@deviceNumber_a)
                {
                    $genfiles_ph->{REPORT}{CONTENT} .= "\n    $devNum_ph->{content}";
                }


                if ( ! exists $configHash_ph->{configSet}{$configSetName_s}{device}{$deviceName_s})
                {
                    #collect the device data in the config hash
                    $configHash_ph->{configSet}{$configSetName_s}{device}{$deviceName_s}{name} = $deviceName_s;
                    push(@{$configHash_ph->{configSet}{$configSetName_s}{device}{$deviceName_s}{number}}, @deviceNumber_a);
                    $configHash_ph->{configSet}{$configSetName_s}{device}{$deviceName_s}{drvfunc} = $driveFunction_s;
                    $configHash_ph->{configSet}{$configSetName_s}{device}{$deviceName_s}{inifunc} = $iniFunction_s;
                    $configHash_ph->{configSet}{$configSetName_s}{device}{$deviceName_s}{header} = $includeHeader_s;
                    $cntDevice_s++;
                }
                else
                {
                    conf_process::Exit( "# ERROR (rba_IoExtLib_KeepAlive.pm)                    \n". ### error
                                        "#                                                      \n". ### error
                                        "# A device with the name $deviceName_s is already      \n". ### error
                                        "# configured in the configset: $configSetName_s        \n". ### error
                                        "#                                                      \n"  ### error
                                        );
                }
            }
        }
        $configHash_ph->{configSet}{$configSetName_s}{cntDevice} = $cntDevice_s;

    }
    return $configHash_ph;
}

####################################################################################################
#
# GetDevAndConfigNumber
#
# This routine returns a hash with the count of the devices and the configs
#
####################################################################################################
sub GetDevAndConfigNumber
{
    my $configHash_ph = $_[0];

    # Get max device number and max Config number
    my $maxDeviceNumber_s = 0;
    my $deviceCounter_s = 0;
    my $maxConfigNumber_s = 0;
    foreach my $config_s  (keys %{$configHash_ph->{configSet}})
    {
        $deviceCounter_s = 0;
        foreach my $device_s (keys %{$configHash_ph->{configSet}{$config_s}{device}})
        {
            $deviceCounter_s += @{$configHash_ph->{configSet}{$config_s}{device}{$device_s}{number}};
        }
        $maxConfigNumber_s++;

        if($deviceCounter_s > $maxDeviceNumber_s)
        {
            $maxDeviceNumber_s = $deviceCounter_s;
        }
    }

    return ("maxDeviceNumber" => $maxDeviceNumber_s, "maxConfigNumber" => $maxConfigNumber_s);
}

####################################################################################################
#
# GenerateCfg
#
# This routine generate the KeepAlive part in the config file
#
####################################################################################################
sub GenerateCfg
{
    my $configHash_ph = $_[0];
    my $ConfigsetParam_ph = $_[1];
    my $genfiles_ph = $_[2];
    my $report_s;

    my $maxConfigSet_s = $ConfigsetParam_ph->{maxConfigNumber};
    my $maxDeviceSet_s = $ConfigsetParam_ph->{maxDeviceNumber};

    # Arrays with Ini and Drive functions
    my $iniFuncSet_s = "/* Collection of all Ini Functions of all Config Sets */\n";
    $iniFuncSet_s .="const rba_IoExtLib_KeepAliveFunc_tst rba_IoExtLib_iniFuncSet_cs[RBA_IOEXTLIB_CONFIGSETS][RBA_IOEXTLIB_KEEPALIVE_DEVICES]=\n";
    $iniFuncSet_s .= "{\n";

    my $drvFuncSet_s = "/* Collection of all Drive Functions of all Config Sets */\n";
    $drvFuncSet_s .= "const rba_IoExtLib_KeepAliveFunc_tst rba_IoExtLib_drvFuncSet_cs[RBA_IOEXTLIB_CONFIGSETS][RBA_IOEXTLIB_KEEPALIVE_DEVICES]=\n";
    $drvFuncSet_s .= "{\n";

    # Function definitions for the Ini and Drive function
    my $iniFuncDef_s = "/* Function definitions for the Ini Function */\n";
    my $drvFuncDef_s = "/* Function definitions for the Drive Function */\n";

    # Dummy function for empty Array entrys
    $iniFuncDef_s .= "\nuint8 rba_IoExtLib_IniFunc_Dummy(boolean *stKeepAlive_pb)\n";
    $iniFuncDef_s .= "{\n    *stKeepAlive_pb = FALSE;\n    return(E_OK);\n}";
    $drvFuncDef_s .= "\nuint8 rba_IoExtLib_DrvFunc_Dummy(boolean *stKeepAlive_pb)\n";
    $drvFuncDef_s .= "{\n    *stKeepAlive_pb = FALSE;\n    return(E_OK);\n}";

    my $FuncPtrArray_s = "extern const rba_IoExtLib_KeepAliveFunc_tst ";
    $FuncPtrArray_s .= "rba_IoExtLib_iniFuncSet_cs[RBA_IOEXTLIB_CONFIGSETS][RBA_IOEXTLIB_KEEPALIVE_DEVICES];\n";
    $FuncPtrArray_s .= "extern const rba_IoExtLib_KeepAliveFunc_tst ";
    $FuncPtrArray_s .= "rba_IoExtLib_drvFuncSet_cs[RBA_IOEXTLIB_CONFIGSETS][RBA_IOEXTLIB_KEEPALIVE_DEVICES];";

    my $headerIniFunc_s .= "extern uint8 rba_IoExtLib_IniFunc_Dummy(boolean *stKeepAlive_pb);\n";
    my $headerDrvFunc_s .= "extern uint8 rba_IoExtLib_DrvFunc_Dummy(boolean *stKeepAlive_pb);\n";

    my $entryCounter_s;
    my $cfgSetCounter_s = 0;
    my $headerCollector_ph;

    $report_s .= "**********************\n* DEM DEVICE TABLE\n**********************";
    $report_s .= "\nThe Variable rba_IoExtLib_KeepAliveIniErrPerm_u32 and rba_IoExtLib_KeepAliveDrvErrPerm_u32 hold the ";
    $report_s .= "\ncollection of the KeepAlive devices which have triggered an KeepAlive error during the ECU lifecycle.";
    $report_s .= "\nrba_IoExtLib_KeepAliveIniErrCyc_u32 and rba_IoExtLib_KeepAliveDrvErrCyc_u32 hold the KeepAlive errors";
    $report_s .= "\ndetected in the current drive cycle";
    $report_s .= "\nThese values can be used to indicate which device has an KeepAlive Error";
    $report_s .= "\nThe Bitposition denots which device had triggered the error\nDevice number in Bitposition";
    $report_s .= "\n _______________________________________________________________________________________________";
    $report_s .= "\n|31|30|29|28|27|26|25|24|23|22|21|20|19|18|17|16|15|14|13|12|11|10|09|08|07|06|05|04|03|02|01|00|";
    $report_s .= "\n\nDevice name of the positions";

    foreach my $config_s (sort (keys %{$configHash_ph->{configSet}}))
    {
        $iniFuncSet_s .= "    { /* [".$cfgSetCounter_s."] ".$config_s." */\n";
        $drvFuncSet_s .= "    { /* [".$cfgSetCounter_s."] ".$config_s." */\n";
        $entryCounter_s = 0;
        $cfgSetCounter_s++;
        $report_s .= "\n\nConfigset: $config_s";

        foreach my $device_s (sort keys %{$configHash_ph->{configSet}{$config_s}{device}})
        {
            foreach my $devNum_ph (sort { $a->{content} cmp $b->{content} } @{$configHash_ph->{configSet}{$config_s}{device}{$device_s}{number}})
            {
                my $deviceNumber_s = $devNum_ph->{content};

                $iniFuncSet_s .= "        {\n            &rba_IoExtLib_IniFunc"."$config_s";
                $iniFuncSet_s .= "_$configHash_ph->{configSet}{$config_s}{device}{$device_s}{name}_$deviceNumber_s";
                $iniFuncSet_s .= "        /* Device $configHash_ph->{configSet}{$config_s}{device}{$device_s}{name} Number $deviceNumber_s */\n        }";

                $headerIniFunc_s .= "extern Std_ReturnType rba_IoExtLib_IniFunc"."$config_s";
                $headerIniFunc_s .= "_$configHash_ph->{configSet}{$config_s}{device}{$device_s}{name}_$deviceNumber_s(boolean *stKeepAlive_pb);\n";

                $drvFuncSet_s .= "        {\n            &rba_IoExtLib_DrvFunc"."$config_s";
                $drvFuncSet_s .= "_$configHash_ph->{configSet}{$config_s}{device}{$device_s}{name}_$deviceNumber_s";
                $drvFuncSet_s .= "        /* Device $configHash_ph->{configSet}{$config_s}{device}{$device_s}{name} Number $deviceNumber_s */\n        }";

                $headerDrvFunc_s .= "extern Std_ReturnType rba_IoExtLib_DrvFunc"."$config_s";
                $headerDrvFunc_s .= "_$configHash_ph->{configSet}{$config_s}{device}{$device_s}{name}_$deviceNumber_s(boolean *stKeepAlive_pb);\n";

                if($entryCounter_s != $maxDeviceSet_s)
                {
                    $iniFuncSet_s .= ",\n";
                    $drvFuncSet_s .= ",\n";
                }

                $iniFuncDef_s .= "\n\nStd_ReturnType rba_IoExtLib_IniFunc"."$config_s";
                $iniFuncDef_s .= "_$configHash_ph->{configSet}{$config_s}{device}{$device_s}{name}_$deviceNumber_s(boolean *stKeepAlive_pb)";
                $iniFuncDef_s .= "\n{\n    return($configHash_ph->{configSet}{$config_s}{device}{$device_s}{inifunc}($deviceNumber_s, stKeepAlive_pb));\n}";

                $drvFuncDef_s .= "\n\nStd_ReturnType rba_IoExtLib_DrvFunc"."$config_s";
                $drvFuncDef_s .= "_$configHash_ph->{configSet}{$config_s}{device}{$device_s}{name}_$deviceNumber_s(boolean *stKeepAlive_pb)";
                $drvFuncDef_s .= "\n{\n    return($configHash_ph->{configSet}{$config_s}{device}{$device_s}{drvfunc}($deviceNumber_s, stKeepAlive_pb));\n}";

                $report_s .= "\nPos $entryCounter_s: $configHash_ph->{configSet}{$config_s}{device}{$device_s}{name} Num $deviceNumber_s";

                $entryCounter_s++;
            }

            if( ! exists $headerCollector_ph->{header}{"$configHash_ph->{configSet}{$config_s}{device}{$device_s}{header}"})
            {
                $headerCollector_ph->{header}{"$configHash_ph->{configSet}{$config_s}{device}{$device_s}{header}"} = "true";
            }
        }

        #check if there are empty entrys in the Array, fill them with dummy functionpointern
        my $numberEmptyInputs_s = $maxDeviceSet_s - $entryCounter_s;

        if($numberEmptyInputs_s > 0)
        {
            for (my $count_s = 0; $count_s < $numberEmptyInputs_s; $count_s++)
            {
                $iniFuncSet_s .= "        {\n            &rba_IoExtLib_IniFunc_Dummy    /* Dummy */\n        }";
                $drvFuncSet_s .= "        {\n            &rba_IoExtLib_DrvFunc_Dummy    /* Dummy */\n        }";

                $iniFuncSet_s .= ",\n";
                $drvFuncSet_s .= ",\n";

            }
        }

        $iniFuncSet_s =~ s/,$//;   #Delete last commata
        $drvFuncSet_s =~ s/,$//;   #Delete last commata

        $iniFuncSet_s .= "    },\n";
        $drvFuncSet_s .= "    },\n";
    }

    #remove last ','
    $iniFuncSet_s =~ s/,$//;
    $drvFuncSet_s =~ s/,$//;

    $iniFuncSet_s .= "};";
    $drvFuncSet_s .= "};";

    #-------------------------------------------------------------------------------------------
    # Generate include Header
    #-------------------------------------------------------------------------------------------
    my $headerfiles_s = "";
    foreach my $headerfile_s (sort keys %{$headerCollector_ph->{header}})
    {
        $headerfiles_s .= "#include \"$headerfile_s\"\n";
    }

    my $headerString_s = "\n$headerIniFunc_s\n$headerDrvFunc_s";
    my $funcset_s = "$iniFuncSet_s\n\n$drvFuncSet_s";
    my $funcdef_s = "$iniFuncDef_s\n\n$drvFuncDef_s";
    my $defineDevices_s = sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_KEEPALIVE_DEVICES',"$maxDeviceSet_s");

    #-------------------------------------------------------------------------------------------
    # Generate define for RBA_IOEXTLIB_KEEPALIVE_ACTIVE
    #-------------------------------------------------------------------------------------------
    $genfiles_ph->{REPORT}{CONTENT} .= "\n\nKeepAlive is switched ON.\n";
    $genfiles_ph->{REPORT}{CONTENT} .= $report_s;
    my $general_defines_s = sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_KEEPALIVE_ACTIVE','STD_ON');


    #-------------------------------------------------------------------------------------------
    # Generate define for RBA_IOEXTLIB_KEEPALIVEGENERATERESET_DEFINES
    #-------------------------------------------------------------------------------------------
    my $define_ActivateReset_s;
    if( $configHash_ph->{'ActivateReset'} eq "FALSE" )
    {
        $define_ActivateReset_s = sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_KEEPALIVE_GENERATE_RESET','STD_OFF');
    }
    else
    {
    	$define_ActivateReset_s = sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_KEEPALIVE_GENERATE_RESET','STD_ON');
    }


    #-------------------------------------------------------------------------------------------
    # Replace placeholders with content
    #-------------------------------------------------------------------------------------------
    $genfiles_ph->{PBCFG_C}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_FUNCSET\/>/$funcset_s/g;
    $genfiles_ph->{PBCFG_C}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_FUNCDEF\/>/$funcdef_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_DEFINES\/>/$headerString_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_FUNCPTRARRAY\/>/$FuncPtrArray_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_DEVICES_DEFINES\/>/$defineDevices_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_DEVICES_DEFINES\/>/$defineDevices_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_KEEPALIVEACTIVE_DEFINES\/>/$general_defines_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_KEEPALIVEGENERATERESET_DEFINES\/>/$define_ActivateReset_s/g;
    $genfiles_ph->{PBCFG_C}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_INCLUDES\/>/$headerfiles_s/g;
}

####################################################################################################
#
# GenerateEmptyCfg
#
# This routine creats a empty KeepAlive part in the cfg file
#
####################################################################################################
sub GenerateEmptyCfg
{
    my $genfiles_ph = $_[0];

    #-------------------------------------------------------------------------------------------
    # KeepAlive is inactive, generate define for RBA_IOEXTLIB_KEEPALIVE_ACTIVE
    #-------------------------------------------------------------------------------------------
    $genfiles_ph->{REPORT}{CONTENT} .= "KeepAlive is switched OFF.\n";
    my $general_defines_s = sprintf("#define %-50s %s\n",'RBA_IOEXTLIB_KEEPALIVE_ACTIVE','STD_OFF');

    my $emptyText_s = "";
    #-------------------------------------------------------------------------------------------
    # Replace placeholders with empty vontent
    #-------------------------------------------------------------------------------------------
    $genfiles_ph->{PBCFG_C}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_FUNCSET\/>/$emptyText_s/g;
    $genfiles_ph->{PBCFG_C}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_FUNCDEF\/>/$emptyText_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_DEFINES\/>/$emptyText_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_FUNCPTRARRAY\/>/$emptyText_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_CONFIGSET_DEFINES\/>/$emptyText_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_DEVICES_DEFINES\/>/$emptyText_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_DEVICES_DEFINES\/>/$emptyText_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVEACTIVE_DEFINES\/>/$general_defines_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_KEEPALIVEACTIVE_DEFINES\/>/$general_defines_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_KEEPALIVEGENERATERESET_DEFINES\/>/$emptyText_s/g;
    $genfiles_ph->{PBCFG_C}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_KEEPALIVE_INCLUDES\/>/$emptyText_s/g;
}


#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}
