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

package rba_IoExtLib_TestedFlags;

#----------------------------------------------------------------------------------------------------------------------
# uses
#----------------------------------------------------------------------------------------------------------------------
use strict;
use warnings;

use Compress::Zlib; # used for compressing signals for automated testing

use conf_process;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# Static variables
#----------------------------------------------------------------------------------------------------------------------


######################################################################################################################
#
# ProcessTestedFlags
#
# This is the main routine
#
######################################################################################################################
sub ProcessTestedFlags
{  
    my $genfiles_ph = $_[0];
    my $ecuc_ph = $_[1];

    # Get and Check the ecuc values and store them in a local hash
    ( my $allCfgSetSigs_ph, my $deviceConfig_ph, my $tracingUtilityON_s ) 
        = ProcessTestedFlagsData( $ecuc_ph, $genfiles_ph );

    # Create the TestedFlags part in the .c and .h files
    GenerateCfg( $tracingUtilityON_s, $allCfgSetSigs_ph, $deviceConfig_ph, $genfiles_ph );
}


######################################################################################################################
#
# ProcessTestedFlagsData
#
# This routine process the configuration data and transfer it into a local hash
#
######################################################################################################################
sub ProcessTestedFlagsData
{
    my $ecuc_ph = $_[0];
    my $genfiles_ph = $_[1];
    
    #create report
    $genfiles_ph->{REPORT}{CONTENT} .=<<EOT;
########################################################################################################
#    TESTED FLAGS
########################################################################################################
EOT

    #==================================================================================================================
    # get optional configuration about activation of tracing utility from General-Section
    my $tracingUtilityON_s = 0; # tracing is OFF by default, if not configured
    $genfiles_ph->{REPORT}{CONTENT} .= "TestedFlags-Tracing:\n";
    if( exists $ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_TstdFlgsTracing'} )
    {
        $tracingUtilityON_s 
        = conf_process::GetBoolean($ecuc_ph->{'rba_IoExtLib_General'}{'rba_IoExtLib_TstdFlgsTracing'}{content});
    }

    if( $tracingUtilityON_s == 0 )
    {
        $genfiles_ph->{REPORT}{CONTENT} .= "    tracing utility is  n o t  activated\n\n";
    }
    else
    {
        $genfiles_ph->{REPORT}{CONTENT} .= "    tracing utility is activated\n\n";
    }
    
    #==================================================================================================================
    # get and check configuration of the config sets
    my %allCfgSetSigs_h = ();
    my %deviceConfig_h = ();
    $genfiles_ph->{REPORT}{CONTENT} .= "Config-Sets for TestedFlags-Handling:\n";
    foreach my $configset_s  ( @{$ecuc_ph->{'rba_IoExtLib_ConfigSet'}} )
    {
        my $cfgSet_s = $configset_s->{'rba_IoExtLib_ConfigSet__KEY'}{content};
        $genfiles_ph->{REPORT}{CONTENT} .= "    configSet= $cfgSet_s\n";
        if( exists $configset_s->{rba_IoExtLib_TstdFlgs} )
        {
            $genfiles_ph->{REPORT}{CONTENT} .= "    registered Devices and Signals for TestedFlags-Handling:\n";
            foreach my $testedFlags_s  ( @{$configset_s->{rba_IoExtLib_TstdFlgs}} ) #+=+=+ sortierung auf key-wert einbauen !!!!!
            {
                my $dev_s = $testedFlags_s->{'rba_IoExtLib_TstdFlgs__KEY'}{content};
                # remove postfix '_TSTDFLGS', needed to avoid BCT-Error "Non-unique shortname for element ..."
                $dev_s =~ s/_TSTDFLGS$//; 
                $genfiles_ph->{REPORT}{CONTENT} .= "        deviceName= $dev_s\n";

                # get header info
                if( exists $testedFlags_s->{'rba_IoExtLib_DeviceHeader'} )
                {
                    $deviceConfig_h{$dev_s}{header} = $testedFlags_s->{'rba_IoExtLib_DeviceHeader'}{content};
                }
                else
                {
                    conf_process::Exit
                    ( 
                        "# ERROR (rba_IoExtLib_TestedFlags.pm)                    \n".   
                        "#                                                        \n".   
                        "# TestedFlags-Configuration for device-type ".$dev_s.   "\n".
                        "# --> missing hedaer info                                \n".
                        "#     no config tag  \'rba_IoExtLib_DeviceHeader\'       \n"
                    ); 
                }
                
                # get dio and hbr interface descriptor (only necessary if device carries DIO- and/or HBR-Signals)
                if( exists $testedFlags_s->{'rba_IoExtLib_DeviceDioIfDescName'} )
                {
                    $deviceConfig_h{$dev_s}{dioIf}  = $testedFlags_s->{'rba_IoExtLib_DeviceDioIfDescName'}{content};
                }
                if( exists $testedFlags_s->{'rba_IoExtLib_DeviceHbrIfDescName'} )
                {
                    $deviceConfig_h{$dev_s}{hbrIf}  = $testedFlags_s->{'rba_IoExtLib_DeviceHbrIfDescName'}{content};
                }

                # usage detection
                my $dioUsage_s = 0;
                my $pwmUsage_s = 0;
                my $hbrUsage_s = 0;
                
                foreach my $device_s  ( @{$testedFlags_s->{rba_IoExtLib_TstdFlgsDev}} )
                {
                    my $devNumb_s = $device_s->{'rba_IoExtLib_TstdFlgsDev__KEY'}{content};
                    $genfiles_ph->{REPORT}{CONTENT} .= "            deviceNumber= $devNumb_s\n";
                    $genfiles_ph->{REPORT}{CONTENT} .= "                Signals:\n";
                    foreach my $signal_s ( @{$device_s->{rba_IoExtLib_TstdFlgsSignal}} )
                    {
                        #---------------------------------------------------------------------------------------------
                        # get general configuration values for all signal types
                        my $sigName_s      = $signal_s->{'rba_IoExtLib_TstdFlgsSignal__KEY'}{content};
                        my $sigType_s      = uc( $signal_s->{'rba_IoExtLib_TstdFlgsSigType'}{content} );
                        
                        # assign config values to signal-hash
                        $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{type} = $sigType_s;
                        #printf( "signal= %-20s type= %s     device= %-10s numb= %s\n", $sigName_s, $sigType_s, $dev_s, $devNumb_s ); # +=+=+ remove later

                        #---------------------------------------------------------------------------------------------
                        # get signal type specific configuration values
                        #.............................................................................................
                        if( $sigType_s eq "DIO" )
                        {
                            # get config values
                            my $flgsIdle_s       = getFlgsConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsBitsSigIdle' );
                            my $flgsActive_s     = getFlgsConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsBitsSigActive' );
                            my $durMinIdle_s     = getSigConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsDurMinSigIdle' );
                            my $durMinActive_s   = getSigConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsDurMinSigActive' );
                            
                            # assign config values to signal-hash
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsIdle}         = $flgsIdle_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsActive}       = $flgsActive_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsDurMinIdle}   = $durMinIdle_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsDurMinActive} = $durMinActive_s;

                            # update usage counter
                            $dioUsage_s++;
                        }
                        #.............................................................................................
                        elsif( $sigType_s eq "PWM" )
                        {
                            # get config values
                            my $flgsIdle_s       = getFlgsConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsBitsSigIdle' );
                            my $flgsActive_s     = getFlgsConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsBitsSigActive' );
                            my $durMinIdle_s     = getSigConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsDurMinSigIdle' );
                            my $durMinActive_s   = getSigConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsDurMinSigActive' );
                            my $sigLevelActive_s = uc( getSigConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsSigLevelActive' ) );
                            
                            # check config values if necessary
                            if( ( $sigLevelActive_s ne "HIGH" ) and ( $sigLevelActive_s ne "LOW" ) )
                                {
                                    conf_process::Exit
                                    ( 
                                        "# ERROR (rba_IoExtLib_TestedFlags.pm)".                                  "\n".   
                                        "#".                                                                      "\n".
                                        '# tag "rba_IoExtLib_TstdFlgsSigLevelActive" contains an unsupported value \n'.
                                        "#     Signal=           ".$sigName_s.                                    "\n".
                                        "#     Type=             ".$sigType_s.                                    "\n".
                                        "#     received value=   ".$sigLevelActive_s.                             "\n".
                                        '#     supported values= "HIGH" or "LOW"'.                                "\n"
                                    ); 
                                }

                            # assign config values to signal-hash
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsIdle}         = $flgsIdle_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsActive}       = $flgsActive_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsDurMinIdle}   = $durMinIdle_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsDurMinActive} = $durMinActive_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{sigLevelActive}       = $sigLevelActive_s;

                            # update usage counter
                            $pwmUsage_s++;
                        }

                        #.............................................................................................
                        elsif( $sigType_s eq "HBR" )
                        {
                            # get config values
                            my $flgsFwdIdle_s       = getFlgsConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsHbrBitsFwdIdle' );
                            my $flgsFwdActive_s     = getFlgsConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsHbrBitsFwdActive' );
                            my $flgsRevIdle_s       = getFlgsConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsHbrBitsRevIdle' );
                            my $flgsRevActive_s     = getFlgsConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsHbrBitsRevActive' );
                            
                            my $durMinFwdIdle_s     = getSigConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsHbrDurMinFwdIdle' );
                            my $durMinFwdActive_s   = getSigConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsHbrDurMinFwdActive' );
                            my $durMinRevIdle_s     = getSigConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsHbrDurMinRevIdle' );
                            my $durMinRevActive_s   = getSigConfValue( $signal_s, 'rba_IoExtLib_TstdFlgsHbrDurMinRevActive' );

                            # assign config values to signal-hash
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsFwdIdle}         = $flgsFwdIdle_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsFwdActive}       = $flgsFwdActive_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsRevIdle}         = $flgsRevIdle_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsRevActive}       = $flgsRevActive_s;

                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsFwdDurMinIdle}   = $durMinFwdIdle_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsFwdDurMinActive} = $durMinFwdActive_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsRevDurMinIdle}   = $durMinRevIdle_s;
                            $allCfgSetSigs_h{$cfgSet_s}{$dev_s}{$devNumb_s}{$sigName_s}{tstdFlgsRevDurMinActive} = $durMinRevActive_s;

                            # update usage counter
                            $hbrUsage_s++;
                        }
                        
                        #.............................................................................................
                        else
                        {
                            conf_process::Exit
                            ( 
                                "# ERROR (rba_IoExtLib_TestedFlags.pm)                                \n".   
                                "#                                                                    \n".   
                                '# tag "rba_IoExtLib_TstdFlgsSigType" contains an unsupported value'."\n".
                                "#     Signal=           ".$sigName_s.                               "\n".
                                "#     received value=   ".$sigType_s.                               "\n".
                                '#     supported values= "DIO", "PWM" or HBR'.                       "\n"
                            ); 
                        }
                        
                        #---------------------------------------------------------------------------------------------
                        # report
                        $genfiles_ph->{REPORT}{CONTENT} .= "                $sigName_s ($sigType_s)\n";
                    }
                }# foreach my $device_s  ( @{$testedFlags_s->{rba_IoExtLib_TstdFlgsDev}} )

                # check interface descriptor
                if( $dioUsage_s > 0 )
                {
                    if( not defined $deviceConfig_h{$dev_s}{dioIf} )
                    {
                        conf_process::Exit
                        ( 
                            "# ERROR (rba_IoExtLib_TestedFlags.pm)"                     ."\n".   
                            "#"                                                         ."\n".   
                            '# missing mandatory tag "rba_IoExtLib_DeviceDioIfDescName"'."\n".
                            '#         should contain interface-descriptor for'         ."\n".
                            '#         DIO-Signal(s) hosted on device '.$dev_s          ."\n".
                            "#\n"
                        ); 
                    }
                }
                if( $hbrUsage_s > 0 )
                {
                    if( not defined $deviceConfig_h{$dev_s}{hbrIf} )
                    {
                        conf_process::Exit
                        ( 
                            "# ERROR (rba_IoExtLib_TestedFlags.pm)"                     ."\n".   
                            "#"                                                         ."\n".   
                            '# missing mandatory tag "rba_IoExtLib_DeviceHbrIfDescName"'."\n".
                            '#         should contain interface-descriptor for'         ."\n".
                            '#         HBR-Signal(s) hosted on device '.$dev_s          ."\n".
                            "#\n"
                        ); 
                    }
                }
            }# foreach my $testedFlags_s  ( @{$configset_s->{rba_IoExtLib_TstdFlgs}} )
        }
        else
        {
            $genfiles_ph->{REPORT}{CONTENT} .= "    no Devices and Signals are registered for TestedFlags-Handling:\n";
        }
        
        $genfiles_ph->{REPORT}{CONTENT} .= "\n";
    }
    return ( \%allCfgSetSigs_h, \%deviceConfig_h, $tracingUtilityON_s );
}

######################################################################################################################
#
# GenerateCfg
#
# This routine generate the TestedFlags part in the config file 
#
######################################################################################################################
sub GenerateCfg
{
    my $tracingUtilityON_s    = $_[0];
    my $allCfgSetSigs_ph      = $_[1];
    my $deviceConfig_ph       = $_[2];
    my $genfiles_ph           = $_[3];
    my %allCfgSetSigs_h       = %$allCfgSetSigs_ph; # get hash out of reference for better handling
    my %deviceConfig_h        = %$deviceConfig_ph;  # get hash out of reference for better handling
    #$genfiles_ph->{REPORT}{CONTENT} .= Dumper( $allCfgSetSigs_ph );
    #print Dumper( $allCfgSetSigs_ph );
    
    #=================================================================================================================
    # tracing utility
    my $tracingUtilityONDefine_s  = "";
    if( 0 == $tracingUtilityON_s )
    {
        $tracingUtilityONDefine_s = '//tracing utility for debugging TetedFlags is  n o t  activated'."\n".
                                    '//#define RBA_IOEXTLIB_TESTEDFLAGS_TRACING'."\n";
    }
    else
    {
        $tracingUtilityONDefine_s = '//ATTENTION: tracing utility for debugging TetedFlags is activated'."\n".
                                    '//           --> additional RAM and runtime consumption!!!'."\n".
                                    '#define RBA_IOEXTLIB_TESTEDFLAGS_TRACING'."\n";
    }

    #=================================================================================================================
    # init
    my $cfgSetId_s            = 0;

    my $testedFlagsActive_s   = "// #define RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE  tested flags not active";
    my $dioUsage_s            = 0;
    my $pwmUsage_s            = 0;
    my $hbrUsage_s            = 0;
    
    my $hdefines_s            = ""; 
    my $hstring_const_sec_s   = "";
    my $hstring_var_sec_s     = "";

    my $cstring_const_sec_s   = "";
    my $cstring_var_sec_s     = "";
    my $cinclude_s            = "";
    
    my $seperatorLine_s       = "/*". "." x 116 . "*/\n";
    my $varName_s             = "";
    my $varDefStr_s           = "";
    
    my $hstringCgfSets_s      = "";
    my $hstringDevices_s      = "";
    my $hstringDevice_s       = "";

    my $hstringDeviceIds_s    = "";
    my $hstringSignalIds_s    = "";

    my $hstringDeviceSigs_s   = "";
    
    my $defineNumCgfSets_s    = "";
    my $defineNumDevices_s    = "";
    my $defineNumDevice_s     = "";
    my $defineNumSigIds_s     = "";

    my $cstringCgfSets_s      = "";
    my $cstringDevices_s      = "";
    my $cstringDevice_s       = "";

    my $hstringDevTypeMap_s   = "";
    my $cstringDevTypeMap_s   = "";

    my $hstringDevIdMap_s     = "";
    my $cstringDevIdMap_s     = "";

    my $hstringSigIdMap_s     = "";
    my $cstringSigIdMap_s     = "";

    my $cstringDeviceSigs_s   = "";
    
    #=================================================================================================================
    # generate root testedFlags-data
    $cstringCgfSets_s         .= $seperatorLine_s;
    $cstringCgfSets_s         .= "/* PCFG root data for testedFlags-Handling */\n";
    $cstringCgfSets_s         .= $seperatorLine_s;

    my $numbOfItems_s          = keys %allCfgSetSigs_h;
    my $numbDefine_s           = "RBA_IOEXTLIB_TSTDFLG__NUM_CFG_SETS";
    $defineNumCgfSets_s       .= GenerateDefine( $numbDefine_s, $numbOfItems_s);
    
    my $typeStr_s              = "const rba_IoExtLib_TstdFlg_Pb_tst  rba_IoExtLib_TstdFlg_Pb_cast".
                                 "[".$numbDefine_s."]";
    $hstringCgfSets_s         .= "extern ".$typeStr_s.";\n";
    $cstringCgfSets_s         .= $typeStr_s." = \n".
                                 "{\n";
    $cfgSetId_s = 0;
    foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
    {
        if( $cfgSetId_s > 0 )
        {
            $cstringCgfSets_s .= ",\n";
        }
        $cstringCgfSets_s     .= "    {/* [$cfgSetId_s] $cfgSet_s */\n";
        $cstringCgfSets_s     .= "        RBA_IOEXTLIB_".$cfgSetId_s."_TSTDFLG__NUM_DEVICE_TYPES,     ".
                                                                  "/* number of device types */ \n";
        $cstringCgfSets_s     .= "        &rba_IoExtLib_".$cfgSetId_s."_TstdFlg_deviceTypes_cast[0],  ".
                                                                  "/* ptr to device type array */\n";
        $cstringCgfSets_s     .= "        &rba_IoExtLib_".$cfgSetId_s."_TstdFlg_DevTypeMap_cast[0]    ".
                                                                  "/* ptr to array with device-id mapping */\n";
        $cstringCgfSets_s     .= "    }";

        $cfgSetId_s++;
    }
    $cstringCgfSets_s .= "\n";
    $cstringCgfSets_s .= "};\n\n";

    #=================================================================================================================
    # get all device-types of all config-sets
    my %allDeviceTypes_h = ();
    foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
    {
        my %deviceTypes_h = %{ $allCfgSetSigs_h{$cfgSet_s} };
        foreach my $devType_s ( sort keys %deviceTypes_h )
        {
            my %devices_h = %{ $deviceTypes_h{$devType_s} };
            foreach my $dev_s ( sort keys %devices_h )
            {
                $allDeviceTypes_h{$devType_s}{$dev_s} = $dev_s; #dummy assignment
            }
        }
    }
    
    #=================================================================================================================
    # generate device-type data
    $cstringDevices_s         .= $seperatorLine_s;
    $cstringDevices_s         .= "/* device-type data */\n";
    $cstringDevices_s         .= $seperatorLine_s;

    $cfgSetId_s = 0;
    foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
    {
        my %deviceTypes_h = %{ $allCfgSetSigs_h{$cfgSet_s} };
        my $numbOfItems_s          = keys %deviceTypes_h;
        my $numbDefine_s           = "RBA_IOEXTLIB_".$cfgSetId_s."_TSTDFLG__NUM_DEVICE_TYPES";
        $defineNumDevices_s   .= GenerateDefine( $numbDefine_s, $numbOfItems_s);
        
        my $typeStr_s          = "const rba_IoExtLib_TstdFlg_DeviceType_tst  rba_IoExtLib_".
                               $cfgSetId_s."_TstdFlg_deviceTypes_cast[".$numbDefine_s."]";
        $hstringDevices_s     .= "extern ".$typeStr_s.";\n";
        $cstringDevices_s     .= $typeStr_s." = \n".
                                 "{\n";

        my $devTypeId_s = 0;
        foreach my $devType_s ( sort keys %deviceTypes_h )
        {
            if( $devTypeId_s > 0 )
            {
                $cstringDevices_s .= ",\n";
            }
            $cstringDevices_s     .= "    { /*[$devTypeId_s] $devType_s */\n";
            $cstringDevices_s     .= "        RBA_IOEXTLIB_TSTDFLG__NUM_".uc($devType_s)."_DEVICES,        ".
                                                                       "/* number of device ids */\n";
            $cstringDevices_s     .= "        RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_".uc($devType_s).",        ".
                                                                       "/* number of signal ids */\n";
            $cstringDevices_s     .= "        &rba_IoExtLib_".$cfgSetId_s."_TstdFlg_".$devType_s."_devices_ast[0],   ".
                                                                       "/* ptr to device array */\n";
            $cstringDevices_s     .= "        &rba_IoExtLib_".$cfgSetId_s."_TstdFlg_DevIdMap_".$devType_s."_cast[0], ".
                                                                       "/* ptr to array with device-id mapping */\n";
            $cstringDevices_s     .= "        &rba_IoExtLib_".$cfgSetId_s."_TstdFlg_".$devType_s."_SigIdMap_cast[0]  ".
                                                                       "/* ptr to array with signal-id mapping */\n";
            $cstringDevices_s     .= "    }\n";
            $devTypeId_s++;
        }
        $cstringDevices_s .= "\n";
        $cstringDevices_s .= "};\n\n";
        $cfgSetId_s++;
    }

    #=================================================================================================================
    # generate Device-Ids
    $hstringDeviceIds_s          .= $seperatorLine_s;
    $hstringDeviceIds_s          .= "/* device-types */\n";
    $hstringDeviceIds_s          .= $seperatorLine_s;
    
    my $devTypeId_s = 0;
    foreach my $devType_s ( sort keys %allDeviceTypes_h )
    {
        my $deviceTypeStr_s       = "rba_IoExtLib_Dev_".$devType_s;
        $hstringDeviceIds_s      .= GenerateDefine( $deviceTypeStr_s, $devTypeId_s);

        $hstringDeviceIds_s      .= "/* devices */\n";
        my %devices_h = %{ $allDeviceTypes_h{$devType_s} };
        my $devId_s = 0;
        foreach my $dev_s ( sort keys %devices_h )
        {
            $hstringDeviceIds_s  .= GenerateDefine( "rba_IoExtLib_".$devType_s."__".$dev_s, $devId_s);
            $allDeviceTypes_h{$devType_s}{$dev_s} = $devId_s;
            $devId_s++;
        }
        $hstringDeviceIds_s      .= GenerateDefine( "RBA_IOEXTLIB_TSTDFLG__NUM_".uc($devType_s)."_DEVICES", $devId_s);
        $hstringDeviceIds_s      .= "\n";
        $devTypeId_s++;
    }
    my $numOfAllDevTypesStr_s     = "RBA_IOEXTLIB_TSTDFLG__NUM_DEV_TYPES";
    $hstringDeviceIds_s          .= GenerateDefine( $numOfAllDevTypesStr_s, $devTypeId_s);

    #=================================================================================================================
    # generate Device-Type-Map and Device-ID-Map
    $cstringDevTypeMap_s         .= $seperatorLine_s;
    $cstringDevTypeMap_s         .= "/* device-type-map (one per config-set) */\n";
    $cstringDevTypeMap_s         .= $seperatorLine_s;

    $cstringDevIdMap_s           .= $seperatorLine_s;
    $cstringDevIdMap_s           .= "/* device-id-map for device (one per config-set) */\n";
    $cstringDevIdMap_s           .= $seperatorLine_s;

    #------------------------------------------------------------------------------------------------------------------
    # handle all config sets
    $cfgSetId_s = 0;
    foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
    {
        my $typeStr_s       = "const rba_IoExtLib_TstdFlg_DevTypeMap_tst  rba_IoExtLib_".
                               $cfgSetId_s."_TstdFlg_DevTypeMap_cast[".$numOfAllDevTypesStr_s."]";
        $hstringDevTypeMap_s .= "extern ".$typeStr_s.";\n";
        $cstringDevTypeMap_s .= $typeStr_s." = \n".
                              "{\n";

        #..............................................................................................................
        # handle all device types
        my $devTypeId_s       = 0;
        my $cfgSetDevTypeId_s = 0;
        my %deviceTypes_h = %{ $allCfgSetSigs_h{$cfgSet_s} };
        foreach my $devType_s ( sort keys %allDeviceTypes_h )
        {
            if( $devTypeId_s > 0 )
            {
                $cstringDevTypeMap_s .= ",\n";
            }
            $cstringDevTypeMap_s     .= "    { /* [$devTypeId_s] $devType_s */\n";
            if( exists $deviceTypes_h{$devType_s} )
            {
                my $numOfAllDevIdsStr_s = "RBA_IOEXTLIB_TSTDFLG__NUM_".uc($devType_s)."_DEVICES";
                my $typeStr_s       = "const rba_IoExtLib_TstdFlg_DevIdMap_tst  rba_IoExtLib_".
                                       $cfgSetId_s."_TstdFlg_DevIdMap_".$devType_s."_cast[".$numOfAllDevIdsStr_s."]";
                $hstringDevIdMap_s .= "extern ".$typeStr_s.";\n";
                $cstringDevIdMap_s .= $typeStr_s." = \n".
                                      "{\n";
                # . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                # handle all device ids of one device type
                my $devId_s       = 0;
                my $cfgSetDevId_s = 0;
                my %devices_h = %{ $allDeviceTypes_h{$devType_s} };
                foreach my $dev_s ( sort keys %devices_h )
                {
                    if( $devId_s > 0 )
                    {
                        $cstringDevIdMap_s .= ",\n";
                    }
                    $cstringDevIdMap_s     .= "    { /* [$devId_s] $dev_s */\n";
                    if( exists $allCfgSetSigs_h{$cfgSet_s}{$devType_s}{$dev_s} )
                    {
                        $cstringDevIdMap_s .= "        $cfgSetDevId_s\n";
                        $cfgSetDevId_s++;
                    }
                    else
                    {
                        $cstringDevIdMap_s .= "        RBA_IOEXTLIB_TSTDFLGDEVIDMAP_T_NULL\n";
                    }
                    $cstringDevIdMap_s     .= "    }";
                    $devId_s++;
                }
                $cstringDevIdMap_s .= "\n";
                $cstringDevIdMap_s .= "};\n\n";
                
                $cstringDevTypeMap_s .= "        $cfgSetDevTypeId_s\n";
                $cfgSetDevTypeId_s++;
            }
            else
            {
                $cstringDevTypeMap_s .= "        RBA_IOEXTLIB_TSTDFLGDEVTYPEMAP_T_NULL\n";
            }
            $cstringDevTypeMap_s     .= "    }";
            $devTypeId_s++;
        }
        $cstringDevTypeMap_s .= "\n";
        $cstringDevTypeMap_s .= "};\n\n";
        $cfgSetId_s++;
    }

    #=================================================================================================================
    # generate device data
    $cstringDevice_s         .= $seperatorLine_s;
    $cstringDevice_s         .= "/* device data */\n";
    $cstringDevice_s         .= $seperatorLine_s;

    $cfgSetId_s = 0;
    foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
    {
        my %deviceTypes_h = %{ $allCfgSetSigs_h{$cfgSet_s} };
        foreach my $devType_s ( sort keys %deviceTypes_h )
        {
            my %devices_h = %{ $deviceTypes_h{$devType_s} };
            my $numbOfItems_s    = keys %devices_h;
            my $numbDefine_s     = "RBA_IOEXTLIB_".$cfgSetId_s."_TSTDFLG__NUM_DEVICES_".uc($devType_s);
            $defineNumDevice_s  .= GenerateDefine( $numbDefine_s, $numbOfItems_s);
            my $typeStr_s        = "rba_IoExtLib_TstdFlg_Device_tst  rba_IoExtLib_".
                                 $cfgSetId_s."_TstdFlg_".$devType_s."_devices_ast[".$numbDefine_s."]";
            $hstringDevice_s    .= "extern ".$typeStr_s.";\n";
            $cstringDevice_s    .= $typeStr_s." = \n".
                                   "{\n";

            my $devId_s       = 0;
            foreach my $dev_s ( sort keys %devices_h )
            {
                if( $devId_s > 0 )
                {
                    $cstringDevice_s .= ",\n";
                }
                $cstringDevice_s     .= "    { /*[$devId_s] */\n";
                $cstringDevice_s     .= "        ".sprintf("%-70s ", "RBA_IOEXTLIB_TSTDFLG_MEAS_INIT_E,").
                                                 "/* state of measurement */\n";
                $cstringDevice_s     .= "        ".sprintf("%-70s ", "RBA_IOEXTLIB_".$cfgSetId_s.
                                                                     "_TSTDFLG__NUM_SIGNALS_".
                                                                     uc($devType_s)."_".$devId_s.",").
                                                 "/* number of signals */\n";
                $cstringDevice_s     .= "        ".sprintf("%-70s ", "&rba_IoExtLib_".$cfgSetId_s."_TstdFlg_".
                                                                     $devType_s."_".$devId_s."_signals_ast[0]").
                                                 "/* ptr to signal array */\n";
                $cstringDevice_s     .= "    }\n";
                $devId_s++;
            }
            $cstringDevice_s .= "\n";
            $cstringDevice_s .= "};\n\n";
        }
        $cfgSetId_s++;
    }

    #=================================================================================================================
    # get all signals of each device-type of all config-sets and count usage of different signal types
    my %allSignalsOfDevice_h = ();
    foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
    {
        my %deviceTypes_h = %{ $allCfgSetSigs_h{$cfgSet_s} };
        foreach my $dev_s ( sort keys %deviceTypes_h )
        {
            my %devices_h = %{ $deviceTypes_h{$dev_s} };
            foreach my $devNumb_s ( sort keys %devices_h )
            {
                my %signals_h = %{ $devices_h{$devNumb_s} };
                foreach my $sigName_s ( sort keys %signals_h )
                {
                    # signal type is used inside GeneratePerlSigHash4AutomatedTesting
                    $allSignalsOfDevice_h{$dev_s}{$sigName_s} = $signals_h{$sigName_s}{type}; #dummy assignment
                    if( $signals_h{$sigName_s}{type} eq "DIO" )
                    {
                        $dioUsage_s++;
                    }
                    elsif( $signals_h{$sigName_s}{type} eq "PWM" )
                    {
                        $pwmUsage_s++;
                    }
                    elsif( $signals_h{$sigName_s}{type} eq "HBR" )
                    {
                        $hbrUsage_s++;
                    }
                    else
                    {
                        # can not happen, because check was done before
                    }
                }
            }
        }
    }
   
    #=================================================================================================================
    # generate Signal-Ids
    $hstringSignalIds_s         .= $seperatorLine_s;
    $hstringSignalIds_s         .= "/* signal-ids */\n";
    $hstringSignalIds_s         .= $seperatorLine_s;
    foreach my $dev_s ( sort keys %allSignalsOfDevice_h )
    {
        $hstringSignalIds_s     .= "/* signals of ".$dev_s." */\n";
        my %devSigs_h = %{ $allSignalsOfDevice_h{$dev_s} };
        my $sigId_s   = 0;
        foreach my $sigName_s ( sort keys %devSigs_h )
        {
            $hstringSignalIds_s .= GenerateDefine( "rba_IoExtLib_Sig_".$dev_s."__".$sigName_s, $sigId_s);
            $sigId_s++;
        }
        my $numOfAllSigIdsStr_s  = "RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_".uc($dev_s);
        $hstringSignalIds_s     .= GenerateDefine( $numOfAllSigIdsStr_s, $sigId_s);
        $hstringSignalIds_s     .= "\n";
        if( $sigId_s > 0 )
        {
            # we have seen at minimum one signal, lets activate testedFlags functionality
            $testedFlagsActive_s   = "#define RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE";
        }
    }

    #=================================================================================================================
    # generate Sig-ID-Map (one per device)
    $cstringSigIdMap_s         .= $seperatorLine_s;
    $cstringSigIdMap_s         .= "/* signal-id-map (one per device and config-set) */\n";
    $cstringSigIdMap_s         .= $seperatorLine_s;

    $cfgSetId_s = 0;
    foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
    {
        my $devId_s = 0;
        my %deviceTypes_h = %{ $allCfgSetSigs_h{$cfgSet_s} };
        foreach my $dev_s ( sort keys %allDeviceTypes_h )
        {
            my $numOfAllSigIdsStr_s  = "RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_".uc($dev_s);
            my $typeStr_s       = "const rba_IoExtLib_TstdFlg_SigIdMap_tst  rba_IoExtLib_".
                                   $cfgSetId_s."_TstdFlg_".$dev_s."_SigIdMap_cast[".$numOfAllSigIdsStr_s."]";
            $hstringSigIdMap_s .= "extern ".$typeStr_s.";\n";
            $cstringSigIdMap_s .= $typeStr_s." = \n".
                                  "{\n";

            my $sigId_s        = 0;
            my $cfgSetSigId_s  = 0;
            my %devNumbSigId_h = ();
            my %signals_h      = %{ $allSignalsOfDevice_h{$dev_s} };
            foreach my $sigName_s ( sort keys %signals_h )
            {
                if( $sigId_s > 0 )
                {
                    $cstringSigIdMap_s  .= ",\n";
                }
                $cstringSigIdMap_s      .= "    { /* [$sigId_s] $sigName_s */\n";
                
                my $devId_s = 0;
                my $found_s = 0;
                my %devices_h = ();
                if( defined $allCfgSetSigs_h{$cfgSet_s}{$dev_s} )
                {
                    %devices_h = %{ $allCfgSetSigs_h{$cfgSet_s}{$dev_s} };
                }
                foreach my $devNumb_s ( sort keys %devices_h )
                {
                    my %devSignals_h = %{ $devices_h{$devNumb_s} };
                    if( exists $devSignals_h{$sigName_s} )
                    {
                        if( exists $devNumbSigId_h{$devId_s} )
                        {
                            $devNumbSigId_h{$devId_s}++;
                        }
                        else
                        {
                            $devNumbSigId_h{$devId_s} = 0;
                        }
                        
                        $found_s = 1;
                        last;
                    }
                    $devId_s++;
                }               
                if( $found_s )
                {
                    my $devIdStr_s       = sprintf( "%2d", $devId_s );
                    my $cfgSetSigIdStr_s = sprintf( "%2d", $devNumbSigId_h{$devId_s} );
                    $cstringSigIdMap_s  .= "        $devIdStr_s, /* device id */\n";
                    $cstringSigIdMap_s  .= "        $cfgSetSigIdStr_s  /* signal id (device based) */\n";
                    $cfgSetSigId_s++;
                }
                else
                {
                    $cstringSigIdMap_s  .= "        RBA_IOEXTLIB_TSTDFLGSIGIDMAP_T_NULL\n";
                }
                $cstringSigIdMap_s      .= "    }";
                $sigId_s++;
            }
            $cstringSigIdMap_s .= "\n";
            $cstringSigIdMap_s .= "};\n\n";
        }
        $cfgSetId_s++;
    }

    #=================================================================================================================
    $cstringDeviceSigs_s   = "";
    $hstringDeviceSigs_s   = "";


    # generate signal data
    $cstringDeviceSigs_s         .= $seperatorLine_s;
    $cstringDeviceSigs_s         .= "/* signal data */\n";
    $cstringDeviceSigs_s         .= $seperatorLine_s;

    $cfgSetId_s = 0;
    foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
    {
        my %deviceTypes_h = %{ $allCfgSetSigs_h{$cfgSet_s} };
        foreach my $devType_s ( sort keys %deviceTypes_h )
        {
            my %devices_h = %{ $deviceTypes_h{$devType_s} };
            my $devId_s   = 0;
            foreach my $devNumb_s ( sort keys %devices_h )
            {
                my %signals_h = %{ $devices_h{$devNumb_s} };
                my $numbOfItems_s    = keys %signals_h;
                my $numbDefine_s     = "RBA_IOEXTLIB_".$cfgSetId_s."_TSTDFLG__NUM_SIGNALS_".uc($devType_s)."_".$devId_s;
                $defineNumSigIds_s  .= GenerateDefine( $numbDefine_s, $numbOfItems_s);
                my $typeStr_s        = "rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_".
                                     $cfgSetId_s."_TstdFlg_".$devType_s."_".$devId_s."_signals_ast[".$numbDefine_s."]";
                $hstringDeviceSigs_s .= "extern ".$typeStr_s.";\n";
                $cstringDeviceSigs_s .= $typeStr_s." = \n".
                                      "{\n";
                my $sigId = 0;
                foreach my $sigName_s ( sort keys %signals_h )
                {
                    #-------------------------------------------------------------------------------------------------
                    # get signal data
                    my %sig_h = %{ $signals_h{$sigName_s} };
                    
                    #-------------------------------------------------------------------------------------------------
                    

                    #-------------------------------------------------------------------------------------------------
                    # generate c-code for signal
                    #.................................................................................................
                    if( $sigId > 0 )
                    {
                        $cstringDeviceSigs_s .= ",\n";
                    }
                    $cstringDeviceSigs_s     .= "    { /*[$sigId] $sigName_s */\n";

                    #.................................................................................................
                    # general part
                    #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                    # retrieve and prepare data
                    my $extLibSigName_s = "rba_IoExtLib_Sig_".$devType_s."__".$sigName_s;

                    my $prefixSigId_s  = undef;
                    if( $sig_h{type} eq "DIO" )
                    {
                        $prefixSigId_s = "rba_IoExt".$devType_s."Conf_rba_IoExt".$devType_s."_SignalDio_";
                    }
                    if( $sig_h{type} eq "PWM" )
                    {
                        $prefixSigId_s = "rba_IoExt".$devType_s."Conf_rba_IoExt".$devType_s."_SignalPwm_";
                    }
                    if( $sig_h{type} eq "HBR" )
                    {
                        $prefixSigId_s  = "rba_IoExt".$devType_s."Conf_rba_IoExt".$devType_s."_SignalHbr_";
                    }

                    my $ddrvSigName_s  = $prefixSigId_s.$sigName_s;
                    
                    #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                    # generate code
                    # configured values
                    $cstringDeviceSigs_s     .= "        ".sprintf("%-70s ", $extLibSigName_s.",").
                                                         "/* device unique extLib signal-id */\n";
                    $cstringDeviceSigs_s     .= "        ".sprintf("%-70s ", $ddrvSigName_s.",").
                                                         "/* dio/pwm/hbr signal-id  */\n";
                    $cstringDeviceSigs_s     .= "        ".sprintf("%-70s ", "RBA_IOEXTLIB_TSTDFLG_SIGTYPE_".$sig_h{type}."_E,").
                                                                               "/* signal type  */\n";
                    #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                     # values filled up during runtime
                    $cstringDeviceSigs_s     .= "        ".sprintf("0,%-69s", " ").
                                                         "/* current status of testedFlags */\n";
                    $cstringDeviceSigs_s     .= "        ".sprintf("0,%-69s", " ").
                                                         "/* accumulated status of testedFlags since last reading */\n";
                    $cstringDeviceSigs_s     .= "        ".sprintf("0,%-69s", " ").
                                                         "/* time stamp of measurement start */\n";

                    #.................................................................................................
                    # DIO specific part
                    if( $sig_h{type} eq "DIO" )
                    {
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        my $dioIfFuncs_s   = "\&".$deviceConfig_h{$devType_s}{dioIf};
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        $cstringDeviceSigs_s .= "        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */\n";
                        $cstringDeviceSigs_s .= "        .sigType_un.dio_st=\n";
                        $cstringDeviceSigs_s .= "        {\n";
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        # configured values
                        $cstringDeviceSigs_s .= "            ".sprintf("%-66s ", $dioIfFuncs_s.",").
                                                             "/* Dio interface functions (usage of DioGet) */\n";

                        $cstringDeviceSigs_s .= "            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly ";
                        $cstringDeviceSigs_s .=              "in the union context. At this point no optional '{' is missing.*/\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("0x%02X, %-61s", $sig_h{tstdFlgsActive}, " ").
                                                             "/* TestedFalgs for Active Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("0x%02X, %-61s", $sig_h{tstdFlgsIdle}, " ").
                                                             "/* TestedFalgs for Idle Signal */\n";
                                                             
                        $cstringDeviceSigs_s .= "            ".sprintf("MCU_RB_US_TO_TICKS( %4d ),%-40s", $sig_h{tstdFlgsDurMinActive}, " ").
                                                             "/* minimum time for diag Active Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("MCU_RB_US_TO_TICKS( %4d ),%-40s", $sig_h{tstdFlgsDurMinIdle}, " ").
                                                             "/* minimum time for diag Idle Signal */\n";
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        # values filled up during runtime
                        $cstringDeviceSigs_s .= "            ".sprintf("rba_IoSigDio_stIdle_e %-45s", " ").
                                                             "/* previous Signal-State (Dio-Sgnals) */\n";
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        $cstringDeviceSigs_s .= "        }\n";
                    }

                    #.................................................................................................
                    # PWM specific part
                    elsif( $sig_h{type} eq "PWM" )
                    {
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        my $mcuPwmSigId_s  = "rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_".$sigName_s;
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        my $sigLevelActive_s = undef;
                        if( $sig_h{sigLevelActive} eq "LOW" )
                        {
                            $sigLevelActive_s = "0";
                        }
                        else
                        {
                            $sigLevelActive_s = "1";
                        }
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        $cstringDeviceSigs_s .= "        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */\n";
                        $cstringDeviceSigs_s .= "        .sigType_un.pwm_st=\n";
                        $cstringDeviceSigs_s .= "        {\n";
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        # configured values
                        $cstringDeviceSigs_s .= "            ".sprintf("0x%02X, %-61s", $sig_h{tstdFlgsActive}, " ").
                                                             "/* TestedFalgs for Active Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("0x%02X, %-61s", $sig_h{tstdFlgsIdle}, " ").
                                                             "/* TestedFalgs for Idle Signal */\n";
                        
                        $cstringDeviceSigs_s .= "            ".sprintf("%-66s ", $sigLevelActive_s.",").
                                                             "/* Level for Active Signal (only for PWM)*/\n";

                        $cstringDeviceSigs_s .= "            ".sprintf("MCU_RB_US_TO_TICKS( %4d ),%-40s", $sig_h{tstdFlgsDurMinActive}, " ").
                                                             "/* minimum time for diag Active Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("MCU_RB_US_TO_TICKS( %4d ),%-40s", $sig_h{tstdFlgsDurMinIdle}, " ").
                                                             "/* minimum time for diag Idle Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("%-66s ", $mcuPwmSigId_s).
                                                             "/* IoMcuPwm signal-id  */\n";
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        # values filled up during runtime
                        # none
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        $cstringDeviceSigs_s .= "        }\n";
                     }

                    #.................................................................................................
                    # HBR specific part
                    elsif( $sig_h{type} eq "HBR" )
                    {
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        my $hbrIfFuncs_s   = "\&".$deviceConfig_h{$devType_s}{hbrIf};
                        my $mcuPwmSigId_s  = "rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_".$sigName_s;
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        $cstringDeviceSigs_s .= "        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */\n";
                        $cstringDeviceSigs_s .= "        .sigType_un.hbr_st=\n";
                        $cstringDeviceSigs_s .= "        {\n";
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        # configured values
                        $cstringDeviceSigs_s .= "            ".sprintf("%-66s ", $hbrIfFuncs_s.",").
                                                             "/* Hbr interface functions (usage of GetHbrDisDirStatus) */\n";
                                                             
                        $cstringDeviceSigs_s .= "            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly ";
                        $cstringDeviceSigs_s .=              "in the union context. At this point no optional '{' is missing.*/\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("0x%02X, %-61s", $sig_h{tstdFlgsFwdActive}, " ").
                                                             "/* TestedFalgs for forward Active Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("0x%02X, %-61s", $sig_h{tstdFlgsFwdIdle}, " ").
                                                             "/* TestedFalgs for forward Idle Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("0x%02X, %-61s", $sig_h{tstdFlgsRevActive}, " ").
                                                             "/* TestedFalgs for reverse Active Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("0x%02X, %-61s", $sig_h{tstdFlgsRevIdle}, " ").
                                                             "/* TestedFalgs for reverse Idle Signal */\n";
                        
                        $cstringDeviceSigs_s .= "            ".sprintf("MCU_RB_US_TO_TICKS( %4d ),%-40s", $sig_h{tstdFlgsFwdDurMinActive}, " ").
                                                             "/* minimum time for diag fwd. Active Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("MCU_RB_US_TO_TICKS( %4d ),%-40s", $sig_h{tstdFlgsFwdDurMinIdle}, " ").
                                                             "/* minimum time for diag fwd. Idle Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("MCU_RB_US_TO_TICKS( %4d ),%-40s", $sig_h{tstdFlgsRevDurMinActive}, " ").
                                                             "/* minimum time for diag rev. Active Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("MCU_RB_US_TO_TICKS( %4d ),%-40s", $sig_h{tstdFlgsRevDurMinIdle}, " ").
                                                             "/* minimum time for diag rev. Idle Signal */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("%-66s ", $mcuPwmSigId_s.",").
                                                             "/* IoMcuPwm signal-id  */\n";
                                                             
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        # values filled up during runtime
                        $cstringDeviceSigs_s .= "            ".sprintf("rba_IoSigHbr_stHbrSigDirForward_e,%-33s", " ").
                                                             "/* previous state of Hbr-Signal-Direction */\n";
                        $cstringDeviceSigs_s .= "            ".sprintf("rba_IoSigHbr_stHbrEnabled_e %-39s", " ").
                                                             "/* previous state of Hbr-Disable */\n";
                        #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                        $cstringDeviceSigs_s .= "        }\n";
                     }

                    #.................................................................................................
                    # default should never be reached, because of previous check
                    #. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
                    else
                    {
                        conf_process::Exit
                        ( 
                            "# ERROR (rba_IoExtLib_TestedFlags.pm)                                \n".   
                            "#                                                                    \n".   
                            '# tag "rba_IoExtLib_TstdFlgsSigType" contains an unsupported value'."\n".
                            "#     Signal=           ".$sigName_s.                               "\n".
                            "#     received value=   ".$sig_h{type}.                             "\n".
                            '#     supported values= "DIO", "PWM" or HBR'.                       "\n"
                        ); 
                    }

                    $cstringDeviceSigs_s     .= "    }";
                    
                    #-------------------------------------------------------------------------------------------------
                    $sigId++;
                }
                $cstringDeviceSigs_s .= "\n";
                $cstringDeviceSigs_s .= "};\n\n";
                $devId_s++;
            }
        }
        $cfgSetId_s++;
    }

    #=================================================================================================================
    # collect generated stuff
    $hdefines_s           = $hstringDeviceIds_s    . "\n" .
                            $hstringSignalIds_s    .
                            $seperatorLine_s       . 
                            $defineNumCgfSets_s    . "\n" .
                            $seperatorLine_s       . 
                            $defineNumDevices_s    . "\n" .
                            $seperatorLine_s       . 
                            $defineNumDevice_s     . "\n" .
                            $seperatorLine_s       . 
                            $defineNumSigIds_s;

    $hstring_const_sec_s  = $hstring_const_sec_s   . "\n" .
                            $seperatorLine_s       . 
                            $hstringCgfSets_s      . "\n" .
                            $seperatorLine_s       . 
                            $hstringDevices_s      . "\n" .
                            $seperatorLine_s       . 
                            $hstringDevTypeMap_s   . "\n" .
                            $seperatorLine_s       . 
                            $hstringDevIdMap_s     . "\n" .
                            $seperatorLine_s       . 
                            $hstringSigIdMap_s;
                  
    $hstring_var_sec_s    = $hstring_var_sec_s     . "\n" .
                            $seperatorLine_s       . 
                            $hstringDevice_s       . "\n" .
                            $seperatorLine_s       . 
                            $hstringDeviceSigs_s;

    $cstring_const_sec_s  = $cstringCgfSets_s      . "\n" .
                            $cstringDevices_s      . "\n" .
                            $cstringDevTypeMap_s   . "\n" .
                            $cstringDevIdMap_s     . "\n" .
                            $cstringSigIdMap_s;

    $cstring_var_sec_s    = $cstringDevice_s       . "\n" .
                            $cstringDeviceSigs_s;

    #=================================================================================================================
    my $print2stdout = "OFF";
    if( $print2stdout eq "ON" )
    {
        print "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
        print "/*". "#" x 116 . "*/\n";
        print $hdefines_s . "\n";
        print "\n\n\n\n";
        print $hstring_const_sec_s . "\n";
        print "\n\n\n\n";
        print $hstring_var_sec_s . "\n";
        print "\n\n\n\n";
        print "/*". "#" x 116 . "*/\n";
        print $cinclude_s . "\n";
        print "\n\n\n\n";
        print "/*". "#" x 116 . "*/\n";
        print $cstring_const_sec_s . "\n";
        print "\n\n\n\n";
        print $cstring_var_sec_s . "\n";
    }
    
    #=================================================================================================================
    my $dioUsageDefine_s = "/* no DIO-Signals used */";
    if( $dioUsage_s > 0 )
    {
        $dioUsageDefine_s = '#define RBA_IOEXTLIB_TESTEDFLAGS_DIO';
    }
    
    my $pwmUsageDefine_s = "/* no PWM-Signals used */";
    if( $pwmUsage_s > 0 )
    {
        $pwmUsageDefine_s = '#define RBA_IOEXTLIB_TESTEDFLAGS_PWM';
    }
    
    my $hbrUsageDefine_s = "/* no H-Bridge-Signals used */";
    if( $hbrUsage_s > 0 )
    {
        $hbrUsageDefine_s = '#define RBA_IOEXTLIB_TESTEDFLAGS_HBR';
    }
    
    #=================================================================================================================
    # generate include statements for pwm services and the the different device types
    if( ( $pwmUsage_s > 0 ) or ( $hbrUsage_s > 0 ) )
    {
        $cinclude_s              .= '#include "rba_IoMcuPwm.h"  /* needed for all devices */'."\n\n";
    }
    
    foreach my $dev_s ( sort keys %allDeviceTypes_h )
    {
        $cinclude_s              .= '#include "'.$deviceConfig_h{$dev_s}{header}.'"'."\n";
    }

    #=================================================================================================================
    # Replace placeholders with content
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE\/>/$testedFlagsActive_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_TRACING\/>/$tracingUtilityONDefine_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_DIO\/>/$dioUsageDefine_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_PWM\/>/$pwmUsageDefine_s/g;
    $genfiles_ph->{CFG_H}{CONTENT}     =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_HBR\/>/$hbrUsageDefine_s/g;
    
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_DEFINES\/>/$hdefines_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_CONST_SEC\/>/$hstring_const_sec_s/g;
    $genfiles_ph->{PBCFG_H}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_VAR_SEC\/>/$hstring_var_sec_s/g;

    $genfiles_ph->{PBCFG_C}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_INCLUDES\/>/$cinclude_s/g;
    $genfiles_ph->{PBCFG_C}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_CONST_SEC\/>/$cstring_const_sec_s/g;
    $genfiles_ph->{PBCFG_C}{CONTENT}   =~ s/<\/RBA_IOEXTLIB_TESTEDFLAGS_VAR_SEC\/>/$cstring_var_sec_s/g;
    
    #=================================================================================================================
    GeneratePerlSigHash4AutomatedTesting( $genfiles_ph, \%allDeviceTypes_h, \%allSignalsOfDevice_h );
}


#######################################################################################################################
#
# GenerateCfg
#
# This routine generate the Timer part in the config file 
#
#######################################################################################################################
sub GenerateDefine
{
    my $defStr = $_[0];
    my $defVal = $_[1];
    return sprintf( "#define  %-75s  %3d\n", $defStr, $defVal ); 
}


#######################################################################################################################
#
# getSigConfValue
#
# get a single, mandatory raw EcuConf-Value
#
#######################################################################################################################
sub getSigConfValue
{
    #..................................................................................................................
    # get parameters
    my $config_ph   = $_[0];          # get pointer to config-hash
    my %config_h    = %$config_ph;    # get hash out of pointer to hash

    my $tagName_s   = $_[1];          # get name of the tag to parse

    #..................................................................................................................
    my $confValue_s = undef;
    if( exists $config_h{ $tagName_s } )
    {
        $confValue_s = $config_h{ $tagName_s }{content};
    }
    else
    {
        # missing mandatory parameter
        my $sigName_s = $config_h{'rba_IoExtLib_TstdFlgsSignal__KEY'}{content};
        my $sigType_s = uc( $config_h{'rba_IoExtLib_TstdFlgsSigType'}{content} );
        conf_process::Exit
        ( 
            "# ERROR (rba_IoExtLib_TestedFlags.pm)                                          \n".   
            "#                                                                              \n".   
            '# missing mandatory tag '.$tagName_s.' for '.$sigType_s.'-Signal'."\n".
            "#     Signal= ".$sigName_s.                                                   "\n"
        ); 
    }

    return $confValue_s;
}


#######################################################################################################################
#
# getFlgsConfValue
#
# get TestedFlags-Value in decimal notation
#
#######################################################################################################################
sub getFlgsConfValue
{
    #..................................................................................................................
    # get parameters
    my $config_ph   = $_[0];          # get pointer to config-hash
    my %config_h    = %$config_ph;    # get hash out of pointer to hash

    my $tagName_s   = $_[1];          # get name of the tag to parse

    #..................................................................................................................
    my $flagsString_s = getSigConfValue( $config_ph, $tagName_s );

    #..................................................................................................................
    my $flags_s    = undef;
    my $flagsStr_s = lc( $flagsString_s ); # hex-value has to be lowercase

    # get possible hex value
    if( $flagsStr_s =~ m/^0x([0-9a-f]{1,2})$/i )
    {
        $flags_s = hex($1);
    }
    # get decimal value
    elsif( $flagsStr_s =~ m/^(\d+)$/ )
    {
        $flags_s = $1;
    }
    else
    {
        my $sigName_s = $config_h{'rba_IoExtLib_TstdFlgsSignal__KEY'}{content};
        my $sigType_s = uc( $config_h{'rba_IoExtLib_TstdFlgsSigType'}{content} );
        conf_process::Exit
        ( 
            "# ERROR (rba_IoExtLib_TestedFlags.pm)".               "\n".   
            "#".                                                   "\n".   
            '# wrong value for tested-flags tag '.$tagName_s.      "\n".
            '#     Value=  '.$flagsString_s.                       "\n".
            "#     Signal= ".$sigName_s.                           "\n"
        ); 
    }
  
    # check if 8 bit range is exceeded
    if( $flags_s > 255 )
    {
        my $sigName_s = $config_h{'rba_IoExtLib_TstdFlgsSignal__KEY'}{content};
        my $sigType_s = uc( $config_h{'rba_IoExtLib_TstdFlgsSigType'}{content} );
        conf_process::Exit
        ( 
            "# ERROR (rba_IoExtLib_TestedFlags.pm)".                "\n".   
            "#".                                                    "\n".   
            '# value out of range for tested-flags tag '.$tagName_s."\n".
            '#     valid range 0 .. 255'.                           "\n".
            '#     Value=  '.$flagsString_s.                        "\n".
            "#     Signal= ".$sigName_s.                            "\n"
        ); 
    }
  
    return $flags_s;
}



#######################################################################################################################
#
# GeneratePerlSigHash4AutomatedTesting
#     Generates Perl-hash with all signals for automated testing
#
# Parameters:
# $_[0]: destination directory            [IN]
# $_[1]: array reference with all signals [IN]
#######################################################################################################################
sub GeneratePerlSigHash4AutomatedTesting
{
    #=================================================================================================================
    # get parameters
    my $genfiles_ph           = $_[0];
    my $allDeviceTypes_ph     = $_[1];
    my $allSignalsOfDevice_ph = $_[2];

    my %allDeviceTypes_h     = %$allDeviceTypes_ph;
    my %allSignalsOfDevice_h = %$allSignalsOfDevice_ph;

    #=================================================================================================================
    # Templates that will be filled out
    #-----------------------------------------------------------------------------------------------------------------
    # template for Perl-Hash
    my $templPerlHash_s = <<SIG_HASH_FOR_TESTING_TEMPLATE
%testedFlagsSigDefs_h =
(
<SIG_HASH_FOR_TESTING>
);
SIG_HASH_FOR_TESTING_TEMPLATE
;

    #-----------------------------------------------------------------------------------------------------------------
    # template for C-Header-File
    my $templHeaderFile_s = <<SIGNALS_4_TEST_TEMPLATE_H_FILE
/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */

#ifndef TESTCD_RBA_IOEXTLIB_CFG_H
#define TESTCD_RBA_IOEXTLIB_CFG_H

//=====================================================================================================================
// Compressed auto generated Perl-Hash with test-signals used for automated testing. 
// If the TestCd_rba_IoExtLib is not present the following define is used nowhere and does not consume any resources
//=====================================================================================================================
/**********************************
Perl-Hash with Signals for Testing:
-----------------------------------
<SIG_HASH_FOR_TESTING>**********************************/

//=====================================================================================================================
// compressed Perl-Hash
#define RBA_IOEXTLIB_TESTCD_PERL_TESTEDFLAG_SIGS <COMPRESSED_SIG_HASH>
//=====================================================================================================================

#endif
/*
 **********************************************************************************************************************
 * End of header file
 **********************************************************************************************************************
*/

SIGNALS_4_TEST_TEMPLATE_H_FILE
;

    #=================================================================================================================
    # generate Perl-Hash with the signals
    my $perlCode_s = "";
    my $devId_s = 0;
    foreach my $dev_s ( sort keys %allDeviceTypes_h )
    {
        $perlCode_s .= "    ".$dev_s." => {\n";
        $perlCode_s .= "        devTypeId => ".$devId_s.",\n";
        $perlCode_s .= "        sig       => {\n";

        my $sigId_s   = 0;
        my %devSigs_h = %{ $allSignalsOfDevice_h{$dev_s} };
        foreach my $sigName_s ( sort keys %devSigs_h )
        {
            $perlCode_s .= "            ".$sigName_s." => {\n";
            $perlCode_s .= "                sigId   => ".$sigId_s.",   # rba_IoExtLib_Sig_".$dev_s."__".$sigName_s."\n";
            $perlCode_s .= "                sigType => '".$devSigs_h{$sigName_s}."'\n";
            $perlCode_s .= "            },\n";
            $sigId_s++;
        }
        
        $perlCode_s .= "        }\n";
        $perlCode_s .= "    },\n";
        $devId_s++;
    }

    # Remove trailing newline
    $perlCode_s =~ s/,\n$//;

    #=================================================================================================================
    # Fill out Perl-Hash template
    my $perlHashCode_s = $templPerlHash_s;
    $perlHashCode_s =~ s/<SIG_HASH_FOR_TESTING>/$perlCode_s/;

    #=================================================================================================================
    # compress generated Perl-Hash
    # perform in-memory compression/uncompression of RFC 1950 data streams
    my $compressionLevel_s          = Z_BEST_COMPRESSION;
    my $perlHashCodeCompressed_s = compress( $perlHashCode_s, $compressionLevel_s );
    my @perlHashCodeCompressed_a = unpack( 'C*', $perlHashCodeCompressed_s );

    #=================================================================================================================
    # Generate C-define out of the compressed data
    my $CCode_s = "";
    my $cnt_s = 0;
    foreach my $byte_s ( @perlHashCodeCompressed_a )
    {
        $CCode_s .= ", "   if(   $cnt_s > 0 );
        $CCode_s .= "\\\n" if( ( $cnt_s%16  ) == 0 );
        $CCode_s .= "    " if( ( $cnt_s%8   ) == 0 );
        $CCode_s .= sprintf( "0x%02lX", $byte_s );
        $cnt_s++;
    }
    $CCode_s .= "\n//  size of data: ".$cnt_s." bytes";

    #=================================================================================================================
    # fill out C-Header-File template
    my $headerFile_s = $templHeaderFile_s;
    $headerFile_s    =~ s/<SIG_HASH_FOR_TESTING>/$perlHashCode_s/;
    $headerFile_s    =~ s/<COMPRESSED_SIG_HASH>/$CCode_s/;

    #=================================================================================================================
    # assign filled out template
    $genfiles_ph->{TEST_H}{CONTENT} = $headerFile_s;    
}
#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}
