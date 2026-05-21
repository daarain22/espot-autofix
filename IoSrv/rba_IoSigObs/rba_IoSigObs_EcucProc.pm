#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#

package rba_IoSigObs_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to forward configuration data
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
    # Create initial log entry
    my $nameAction_s = 'rba_IoSigObs_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoSigObs');
    my $config_ph;
    
    # Check if configuration is available
    if(defined $ecuc_ph)
    {
          $config_ph->{'Devices'} = GetDevices( $nameAction_s, $ecuc_ph );
        ( $config_ph->{'ConfigSet'},
          $config_ph->{'SignalIDs'} ) = GetConfigSet( $nameAction_s, $ecuc_ph);
        
        # Forward data
        ForwardToDevices($nameAction_s, $config_ph->{'Devices'}, $config_ph->{'ConfigSet'});
        
        conf_process::Log("Forwarding finished.");
    }
    else
    {
        conf_process::Log("Found empty module configuration -> suppressing forwarding");
    }
    
    # Create final log entry
    conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToDevices: Pushes configuration data to the registered device modules
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: Reference to the configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToDevices
{
    my $nameAction_s = $_[0];
    my $devices_ph   = $_[1];
    my $configSet_ph = $_[2];

    my $deviceCompName_s;

    # Check if configuration is available
    if((defined $devices_ph) && (defined $configSet_ph))
    {
        # Loop over all postbuild datasets
        foreach my $nameConfigSet_s (sort(keys(%{$configSet_ph})))
        {
            # Get the post build dataset's ID
            my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $nameConfigSet_s);
            
            # Extract the hash containing the signals for this postbuild dataset
            my $signals_ph = $configSet_ph->{$nameConfigSet_s}{'rba_IoSigObs_Signals'};
            
            # Loop over all signals
            foreach my $nameSignal_s (sort(keys(%{$signals_ph})))
            {
                # Extract the hash containing one signal
                my $signal_ph = $signals_ph->{$nameSignal_s};
                
                my $connectedTo_s = $signal_ph->{'rba_IoSigObs_ConnectedTo'};
                
                my $nameDevice_s = GetDeviceType($nameAction_s,
                                                 $connectedTo_s);
                                                 
                my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                          $devices_ph, 
                                                          $nameDevice_s,
                                                          'rba_IoSigObs_DeviceCompName');
                
                my $signalPhysUnit_s   = $signal_ph->{'rba_IoSigObs_PhysUnit'};
                my $signalQuant_s      = $signal_ph->{'rba_IoSigObs_Quantization'};
                
                # Create hash for mandatory elements of the configuration data
                my %pushData_h = (
                    $deviceCompName_s.'__KEY'      => {'content' => $deviceCompName_s},
                    $deviceCompName_s.'_ConfigSet' =>
                    {
                        $deviceCompName_s.'_ConfigSet__KEY' => {'content' => $deviceCompName_s.'_ConfigSet'.$postBuildCfgID_s},
                        $deviceCompName_s.'_SignalObs'      =>
                        {
                            $deviceCompName_s.'_SignalObs__KEY' => {'content' => $nameSignal_s},
                            $deviceCompName_s.'_Connector'      => {'content' => $connectedTo_s},
                            $deviceCompName_s.'_PhysUnit'       => {'content' => $signalPhysUnit_s},
                            $deviceCompName_s.'_Quantization'   => {'content' => $signalQuant_s}
                        },
                    },
                );
                
                # Cust spec. name (optional parameter)
                if (defined ($signal_ph->{'rba_IoSigObs_CustSpecName'}))
                {
                    $pushData_h{$deviceCompName_s.'_ConfigSet'}
                               {$deviceCompName_s.'_SignalObs'}
                               {$deviceCompName_s.'_CustSpecName'} = {'content' => $signal_ph->{'rba_IoSigObs_CustSpecName'}};
                }
                
                # Push the configuration data to the module of the registered device
                conf_process::Push(
                    'rba_IoSigObs',
                    [$deviceCompName_s],
                    \%pushData_h,
                    "/RB/RBA/".$deviceCompName_s."/EcucModuleDefs"
                );
            }
        }
    }

}

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{
    #..................................................................................................................
    # Store supplied information
    my $dirSources_s = $_[1][0];
    my $dirHeaders_s = $_[1][1];
    my $dirScripts_s = $_[2];

    #..................................................................................................................
    # Create initial log entry
    my $nameAction_s = 'rba_IoSigObs_Generate';
    conf_process::Log("Starting action \"$nameAction_s\".");

    #..................................................................................................................
    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoSigObs');
    
    #..................................................................................................................
    # get list with unique config-sets an reduce input hash to unique config-sets
    my $ecucUniqueList_ph = conf_process::GetPbDataSetUniqueList( $ecuc_ph->{rba_IoSigObs_ConfigSet} );
    my $ecucReduced_ph    = ShrinkHash($ecuc_ph, "rba_IoSigObs_ConfigSet", $ecucUniqueList_ph );

    #..................................................................................................................
    # dump input hash and unique list of data config sets
    my $hashStr_s    = "# ". "-" x 100 ."\n" ;
    $hashStr_s      .= "\$configHash_h{\'" . 'rba_IoSigObs' ."\'} =\n";
    my $dump_s      .= Dumper( $ecuc_ph );
    $dump_s          =~ s/\$VAR\d+.* =.* \{/{/;
    $dump_s          =~ s/[ ]*\}\;/\}\;/;
    $hashStr_s      .= $dump_s;
    $hashStr_s      .= "\n\n";
  
    my $uniqueList_s = "# ". "-" x 100 ."\n" ;
    $uniqueList_s   .= Dumper( $ecucUniqueList_ph );
    $uniqueList_s    =~ s/\$VAR\d+/\$ecucUniqueList_ph/;
    $uniqueList_s    =~ s/[ ]*\}\;/\}\;/;
    
    my $hashStrReduced_s    = "# ". "-" x 100 ."\n" ;
    $hashStrReduced_s      .= "\$reducedConfigHash_h{\'" . 'rba_IoSigObs' ."\'} =\n";
    my $dumpReduced_s      .= Dumper( $ecucReduced_ph );
    $dumpReduced_s          =~ s/\$VAR\d+.* =.* \{/{/;
    $dumpReduced_s          =~ s/[ ]*\}\;/\}\;/;
    $hashStrReduced_s      .= $dumpReduced_s;
    $hashStrReduced_s      .= "\n\n";
  
    conf_process::GenerateFile( $dirSources_s."rba_IoSigObs_InputHash.txt", 
                                $hashStr_s.$uniqueList_s.$hashStrReduced_s );
   
    #..................................................................................................................
    # Check if there are configuration values available
    my $config_ph;
    if (defined $ecucReduced_ph)
    {
        # Get the ECUC values for this module
          $config_ph->{'General'} = GetGeneral( $nameAction_s, $ecucReduced_ph );
          $config_ph->{'Devices'} = GetDevices( $nameAction_s, $ecucReduced_ph );
        ( $config_ph->{'ConfigSet'},
          $config_ph->{'SignalIDs'} ) = GetConfigSet( $nameAction_s, $ecucReduced_ph );
    }
    
    #..................................................................................................................
    # Invoke the actual generator methods
    GenerateCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $config_ph);
    GeneratePBcfgH($nameAction_s, $dirScripts_s, $dirSources_s, $config_ph, $ecucUniqueList_ph);
    GeneratePBcfgC($nameAction_s, $dirScripts_s, $dirSources_s, $config_ph);
    
    conf_process::Log("File generation finished.");
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information   
    my $nameAction_s       = $_[0];
    my $dirSource_s        = $_[1];
    my $dirDestination_s   = $_[2];
    my $config_ph          = $_[3];
    my $nameTemplateFile_s = 'rba_IoSigObs_Cfg.ht';
    my $nameGenFile_s      = 'rba_IoSigObs_Cfg.h';
    
    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigObs', $dirSource_s . $nameTemplateFile_s); 
    
    # Check if the integrator has cleared the module configuration
    if ( !defined $config_ph )
    {
        # Fill out the RBA_IOSIGOBS_GENERAL_CONFIG setting
        my $generalDefines_s = CreateDefine( "RBA_IOSIGOBS_CFG_MODULE_ACTIVE", 'STD_OFF' )."\n";
         # Insert the general configuration into template
        $contentsGenFile_s   =~ s/<\/RBA_IOSIGOBS_GENERAL_CONFIG\/>\n/$generalDefines_s/;
        
        # Fill out the RBA_IOSIGOBS_SIGNAL_CONFIG setting
        my $signalDefines_s  = '/* no signal defines, because component is not active */'."\n";
        # Insert the signal configuration into template
        $contentsGenFile_s   =~ s/<\/RBA_IOSIGOBS_SIGNAL_CONFIG\/>\n/$signalDefines_s/;
    }
    else # There is configuration data
    {
        my $generalDefines_s = '';
        my $general_ph       = $config_ph->{'General'};
        my $signalIDs_ph     = $config_ph->{'SignalIDs'};
        
        # Fill out the RBA_IOSIGOBS_GENERAL_CONFIG setting
        $generalDefines_s .= CreateDefine( "RBA_IOSIGOBS_CFG_MODULE_ACTIVE",
                                           'STD_ON' );
        $generalDefines_s .= CreateDefine( "RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT",
                                          (($general_ph->{'rba_IoSigObs_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));
        $generalDefines_s .= CreateDefine( "RBA_IOSIGOBS_CFG_VERSION_INFO_API",
                                          (($general_ph->{'rba_IoSigObs_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
        
        # Insert the general configuration into template
        $contentsGenFile_s =~ s/<\/RBA_IOSIGOBS_GENERAL_CONFIG\/>\n/$generalDefines_s/;
        
        # Fill out the RBA_IOSIGOBS_SIGNAL_CONFIG setting
        my $signalDefines_s   = '';
        
        # Calculate number of signals (based on the number of signal IDs)
        my $numberOfSignals_s = keys(%{$signalIDs_ph});
        
        if($numberOfSignals_s > 0)
        {
            # Create signal IDs for signals
            $signalDefines_s  = "\n".
                                "// Signal IDs\n";
            
            # Loop over all signal IDs
            foreach my $nameSignal_s (sort{$signalIDs_ph->{$a} cmp $signalIDs_ph->{$b}}keys(%{$signalIDs_ph}))
            {
                # Create the define that represents the signal's ID
                $signalDefines_s .= sprintf("#define %-70s 0x%02X\n",
                                            'rba_IoSigObsConf_rba_IoSigObs_Signal_'.$nameSignal_s,
                                            $signalIDs_ph->{$nameSignal_s});
            }
        }
        $signalDefines_s .= "\n".
                             CreateDefine( "RBA_IOSIGOBS_NUM_SIGNALS", $numberOfSignals_s);
        
        # Insert the signal configuration into template
        $contentsGenFile_s =~ s/<\/RBA_IOSIGOBS_SIGNAL_CONFIG\/>\n/$signalDefines_s/;
    }
    
    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgH: Generates the post-build time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgH
{
    # Store supplied information   
    my $nameAction_s       = $_[0];
    my $dirSource_s        = $_[1];
    my $dirDestination_s   = $_[2];
    my $config_ph          = $_[3];
    my $uniqueList_ph      = $_[4];

    my $nameTemplateFile_s = 'rba_IoSigObs_PBcfg.ht';
    my $nameGenFile_s      = 'rba_IoSigObs_PBcfg.h';
    
    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigObs', $dirSource_s.$nameTemplateFile_s); 
    
    # Check if the integrator has cleared the module configuration
    if ( !defined $config_ph )
    {
        # generate an empty C-Header
        $contentsGenFile_s = GetEmptyCHeaderTemplate();
        my $includeGuard_s = "RBA_IOSIGOBS_PBCFG_H";
        $contentsGenFile_s =~ s/<\/RBA_IOSIGOBS_HEADER_DEFINE\/>/$includeGuard_s/g;
    }
    else # There is configuration data
    {
        my $codeDataSets_s = '';
        my $configSetIndexMapping_s  = '';
        my $configSetIndexArV421_s   = '';
        
        my $configSets_ph  = $config_ph->{'ConfigSet'};
        
        # Fill out the RBA_IOSIGOBS_CFG_DATA_SETS setting
        my $postBuildCfgID_s = '';
        my $numbOfConfigSets_s = 0;
        foreach my $nameConfigSet_s (sort(keys(%{$configSets_ph})))
        {
            # Get the post build dataset's ID
            $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $nameConfigSet_s);
            
            # Create the extern declarations for the different post-build datasets
            my $configSetVarName_s  = "rba_IoSigObs_ConfigSet" . $postBuildCfgID_s;
            $configSetIndexArV421_s .= CreateDefine( "rba_IoSigObs_Config".$postBuildCfgID_s , $configSetVarName_s );
            $codeDataSets_s .= "extern const rba_IoSigObs_ConfigType ".$configSetVarName_s.";\n";
            
            # create C-defines for duplicate config-sets for mapping
            if(exists $uniqueList_ph ->{$nameConfigSet_s})
            {
                foreach my $currSubSet_s (@{$uniqueList_ph ->{$nameConfigSet_s}})
                {
                  $configSetIndexMapping_s  .= CreateDefine( ${currSubSet_s}, $configSetVarName_s  );
                  my $postBuildCfgIDSubSet_s = GetPostBuildConfigSetID( $nameAction_s, ${currSubSet_s} );
                  $configSetIndexArV421_s   .= CreateDefine( "rba_IoSigObs_Config".$postBuildCfgIDSubSet_s , $configSetVarName_s );
                }
            }
            $numbOfConfigSets_s++;
        }
        
        if( ( length( $configSetIndexMapping_s ) == 0 ) && ( $numbOfConfigSets_s == 1 ) )
        {
          # special handling if only one config set is present
          my $configSetVarName_s  = "rba_IoSigObs_ConfigSet" . $postBuildCfgID_s;
          $configSetIndexArV421_s = CreateDefine( "rba_IoSigObs_Config" , $configSetVarName_s );
        }

        if( length( $configSetIndexMapping_s ) == 0 )
        {
          $configSetIndexMapping_s  = "// --> no duplicate config-sets\n";
        }
    
        # Insert generated declarations into template
        $contentsGenFile_s =~ s/<\/RBA_IOSIGOBS_CFG_INDEX_MAP_FOR_DUPLICATE_CFGS\/>\n/$configSetIndexMapping_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOSIGOBS_CFG_INDEX_AUTOSAR_V_4_2_1\/>\n/$configSetIndexArV421_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOSIGOBS_CFG_DATA_SETS\/>\n/$codeDataSets_s/;
    }
    
    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgC: Generates the post-build time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgC
{
    # Store supplied information
    my $nameAction_s         = $_[0];
    my $dirSource_s          = $_[1];
    my $dirDestination_s     = $_[2];
    my $config_ph            = $_[3];
    my $nameTemplateFile_s   = 'rba_IoSigObs_PBcfg.ct';
    my $nameGenFile_s        = 'rba_IoSigObs_PBcfg.c';
    
    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigObs', $dirSource_s . $nameTemplateFile_s); 
    
    # Check if the integrator has cleared the module configuration
    if ( !defined $config_ph )
    {
        # Make sure the generated file is empty
        $contentsGenFile_s = "\n";
    }
    else # There is configuration data
    {
        my $includes_s    = '';
        my $devices_ph    = $config_ph->{'Devices'};
        my $configSets_ph = $config_ph->{'ConfigSet'};
        
        # Fill out the RBA_IOSIGOBS_NEEDED_INCLUDES section
        foreach my $nameDevice_s (sort(keys(%{$devices_ph})))
        {
            # Get the name of the device driver module
            my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                          $devices_ph, 
                                                          $nameDevice_s,
                                                          'rba_IoSigObs_DeviceCompName');
            
            # Get the name of the device driver module header
            my $nameHeaderFile_s = GetDeviceParameter($nameAction_s,
                                                      $devices_ph, 
                                                      $nameDevice_s,
                                                      'rba_IoSigObs_DeviceHeader');
            
            # Get the C-code for header include and version check
            $includes_s .= CreateInclude($nameHeaderFile_s, $deviceCompName_s);
        }
        
        # Insert the generated includes into template
        $contentsGenFile_s =~ s/<\/RBA_IOSIGOBS_NEEDED_INCLUDES\/>\n/$includes_s/;
        
        my $nameSignalArray_s    = 'NULL_PTR';
        my $deviceDescriptor_s   = 'NULL_PTR';
        my $codeSignalLists_s    = '';
        my $codePBcfg_s          = '';
        
        # Fill out the RBA_IOSIGOBS_CFG_DATA_SETS and RBA_IOSIGOBS_CFG_SIGNAL_LISTS section
        foreach my $nameConfigSet_s (sort(keys(%{$configSets_ph})))
        {
            # Get the post build dataset's ID
            my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                           $nameConfigSet_s);
                                                           
            # Extract the hash containing the parameters of this post-build configuration
            my $configSet_ph = $configSets_ph->{$nameConfigSet_s};
            
            # Extract the hash containing the signals
            my $signals_ph = $configSet_ph->{'rba_IoSigObs_Signals'};
            
            # Check if this post-build configuration actually contains any signals
            if ( keys(%{$signals_ph}) == 0 )
            {
                # Replace the name of the signal array with the null pointer and skip the creation of the signal array
                # Note: This special handling is needed because some compilers have issues with arrays of the size 0!
                $nameSignalArray_s = "NULL_PTR";
            }
            else
            {
                # Build the name of the signal array
                $nameSignalArray_s = "rba_IoSigObs_ConfigSet" . $postBuildCfgID_s . "_SignalDescs_acst";
                
                # Build the C code for the signal array
                $codeSignalLists_s .= "// Array of descriptors for all signals used in data set \"$nameConfigSet_s\"\n" .
                                      "static const rba_IoSigObs_SignalConfig_tst ".$nameSignalArray_s."[RBA_IOSIGOBS_NUM_SIGNALS] =\n".
                                      "{\n";
                
                # Loop over all signals in this post-build configuration
                foreach my $nameSignal_s (sort(keys(%{$signals_ph})))
                {
                    my $deviceType_s    = GetDeviceType($nameAction_s,
                                                        $signals_ph->{$nameSignal_s}->{'rba_IoSigObs_ConnectedTo'});
                    
                    $deviceDescriptor_s = "&" . GetDeviceParameter($nameAction_s,
                                                                   $devices_ph, 
                                                                   $deviceType_s,
                                                                   'rba_IoSigObs_DeviceDescName');
                    
                    my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                              $devices_ph, 
                                                              $deviceType_s,
                                                              'rba_IoSigObs_DeviceCompName');
                    
                    my $signalTypeConf_s = $signals_ph->{$nameSignal_s} ->{'rba_IoSigObs_PhysUnit'};
                    my $signalType_s = 'rba_IoSigObs_Temp_e' if ($signalTypeConf_s eq "Temp");
                       $signalType_s = 'rba_IoSigObs_Pres_e' if ($signalTypeConf_s eq "Pres");
                    
                    # ToDo Rework quantization handling
                    my $signalQuantization_s = 'rba_IoSigObs_OneToOne_e';
                    
                    #Create the name of the define that provides this signal's ID
                    my $nameSignalId = $deviceCompName_s.'Conf_'.$deviceCompName_s.'_SignalObs_'.$nameSignal_s;
                    
                    $codeSignalLists_s .= "    {\n" .
                                          "        // Signal " . $nameSignal_s . "\n" .
                                          "        " . $deviceDescriptor_s . ",\n" .
                                          "        " . $signalType_s . ",\n" .
                                          "        " . $signalQuantization_s . ",\n" .
                                          "        " . $nameSignalId . "\n" .
                                          "    },\n";
                }
                $codeSignalLists_s =~ s/,$//; # Delete last comma
                $codeSignalLists_s .= "};\n" .
                                      "\n";
            }
            
            # Build the C code for the post-build config set
            $codePBcfg_s .= "// Configuration for data set \"$nameConfigSet_s\"\n" .
                            "const rba_IoSigObs_ConfigType rba_IoSigObs_ConfigSet" . $postBuildCfgID_s . " =\n" .
                            "{\n" .
                            "    " . $nameSignalArray_s ."\n" .
                            "};\n";
        }
        
        # Insert the generated signal lists into template
        $contentsGenFile_s =~ s/<\/RBA_IOSIGOBS_CFG_SIGNAL_LISTS\/>\n/$codeSignalLists_s/;
        
        # Insert the generated post-build structures into template
        $contentsGenFile_s =~ s/<\/RBA_IOSIGOBS_CFG_DATA_SETS\/>\n/$codePBcfg_s/;
    }
    
    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;
    
    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigObs_General'};
    if (!defined($ecucGeneral_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
    }
    
    # Validate and store the development error detection switch
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoSigObs_DevErrorDetect'};
    if (!defined($ecucDevErrorDetect_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
    }
    $result_h{'rba_IoSigObs_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );
    
    # Validate and store the version info API switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoSigObs_VersionInfoApi'};
    if (!defined($ecucVersionInfoApi_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
    }
    $result_h{'rba_IoSigObs_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );
    
    return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
#
#  Function  ShrinkHash
#  This function Shrink a config hash.
#  The input parameter config hash is shrinked to necessary data sets only
#  Identical data sets are deleted and a list of data set names with same content is generated as return value
#  
#  Function is a reuse without any modification from rba_IoExtCj135_Library.pm
#  (SHA1: 9da92db4546b7d4bea58190fc0f9b4c54fa9a642)
#
# Parameters:
# $_[0]: config hash reference (used as modified return value also)
# $_[1]: config set name
# $_[2]: unique Data set names List
#
# return value: shrinked config hash
#
#----------------------------------------------------------------------------------------------------------------------

sub ShrinkHash
{
  my $ecuc_s        = $_[0];  # config hash reference
  my $configSet_s   = $_[1];  # config set name
  my $uniqueList_s  = $_[2];  # sub set list
  my $retVal_s      = ();
  my $ecucMerged_s  = ();     # merged config hash (return value)

  # pre-fill hash with global values like the General-Section
  foreach my $currentConfigHash_s (keys %{$ecuc_s})
  {
    # check if current config hash key is a global key
    if($currentConfigHash_s ne $configSet_s)
    {
      if(ref $ecuc_s->{$currentConfigHash_s} eq 'HASH')
      {
        # add this global key to the merged hash copy
        $ecucMerged_s->{$currentConfigHash_s} = \%{$ecuc_s->{$currentConfigHash_s}};
      }
      else
      {
        # if ref is no HASH than it has to be an ARRAY
        # add this global key to the merged hash copy
        $ecucMerged_s->{$currentConfigHash_s} = \@{$ecuc_s->{$currentConfigHash_s}};
      }
    }
  }

  # loop over config set and copy the hash values based on merged data set naming list
  foreach my $currentConfigSet_s (@{$ecuc_s->{$configSet_s}})
  {
    # check if data set name is in merged list
    if(exists($uniqueList_s->{$currentConfigSet_s->{$configSet_s."__KEY"}{content}}))
    {
      # push data set to new Perl hash reference
      push(@{$ecucMerged_s->{$configSet_s}},$currentConfigSet_s);
    }
  }
  return $ecucMerged_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfigSet: Checks the validity of the configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
# Returns:
# - Hash containing all configured signals
# - Hash containing the signal IDs
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigSet
{
    # Store supplied information
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %resultSignalIDs_h;
    my %result_h;
    
    # Get post-build datasets from ECUC values
    my $ecucConfigSet_pa = $ecuc_ph->{'rba_IoSigObs_ConfigSet'};
    
    # Check if at least on post-build configuration is defined
    if (!defined($ecucConfigSet_pa))
    {
        conf_process::Exit("ERROR ($nameAction_s): No post-build configuration found in ECU configuration parameters!");
    }
    
    # Loop over all available PostBuild configurations (in alphabetic order of their short names)
    foreach my $ecucPostBuildConfig_ph (sort{ $a->{'rba_IoSigObs_ConfigSet__KEY'}{'content'}
                                              cmp
                                              $b->{'rba_IoSigObs_ConfigSet__KEY'}{'content'}
                                            }(@{$ecucConfigSet_pa}))
    {
        my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_IoSigObs_ConfigSet__KEY'}{'content'};
        
        my %signals_h;
        # Check if this PostBuild configuration contains any signals
        if(defined($ecucPostBuildConfig_ph->{'rba_IoSigObs_Signal'}))
        {
            # Loop over all available signal configurations
            # Note: The sort is in place for the sake of good coding style
            foreach my $ecucSignal_ph (sort(@{$ecucPostBuildConfig_ph->{'rba_IoSigObs_Signal'}}))
            {
                # Extract the mandatory parameters from the signal configuration
                my $ecucSignal_ShortName_s    = $ecucSignal_ph->{'rba_IoSigObs_Signal__KEY'}{'content'};
                my $ecucSignal_ConnectedTo_s  = $ecucSignal_ph->{'rba_IoSigObs_ConnectedTo'}{'content'};
                # Validate the ConnectedTo parameter by extracting the device type from it.
                my $deviceType_s = GetDeviceType($nameAction_s, $ecucSignal_ConnectedTo_s);
                # Extract and validate the physical unit parameter
                my $ecucSignal_PhysUnit_s     = $ecucSignal_ph->{'rba_IoSigObs_PhysUnit'}{'content'};
                if (($ecucSignal_PhysUnit_s ne 'Pres') &&
                    ($ecucSignal_PhysUnit_s ne 'Temp'))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The configured physical unit \"$ecucSignal_PhysUnit_s\" ".
                                       "for signal \"$ecucSignal_ShortName_s\" ".
                                       "in ConfigSet \"$ecucPbCfg_ShortName_s\" is not supported.");
                }
                # ToDo Rework quantization handling
                my $ecucSignal_Quantization_s = $ecucSignal_ph->{'rba_IoSigObs_Quantization'}{'content'};
                
                # Add mandatory parameters to the signal hash
                $signals_h{$ecucSignal_ShortName_s} =
                {
                    'rba_IoSigObs_ConnectedTo'  => $ecucSignal_ConnectedTo_s,
                    'rba_IoSigObs_PhysUnit'     => $ecucSignal_PhysUnit_s,
                    'rba_IoSigObs_Quantization' => $ecucSignal_Quantization_s,
                };
                
                # Extract the optional parameters from the signal configuration
                my $ecucSignal_CustSpecName_ph = $ecucSignal_ph->{'rba_IoSigObs_CustSpecName'};
                if (defined($ecucSignal_CustSpecName_ph))
                {
                    my $ecucSignal_CustSpecName_s = $ecucSignal_CustSpecName_ph->{'content'};
                    if ((length($ecucSignal_CustSpecName_s) == 0) || ($ecucSignal_CustSpecName_s !~ /[A-Za-z0-9_]/))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "The customer-specific name of signal \"$ecucSignal_ShortName_s\" ".
                                           "defined in data set \"$ecucPbCfg_ShortName_s\" ".
                                           "contains invalid characters or is empty!");
                    }
                    else
                    {
                        $signals_h{$ecucSignal_ShortName_s}{'rba_IoSigObs_CustSpecName'} = $ecucSignal_CustSpecName_s;
                    }
                }
            }
            
            # Calculate the signal's ID
            foreach my $nameSignal_s (sort(keys(%signals_h)))
            {
                # Note: If a signal exists in multiple PostBuild configurations it shall always have the same signal ID.
                #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
                if (!exists($resultSignalIDs_h{$nameSignal_s}))
                {
                    # Add the signal to the hash of signal IDs and assign the highest possible signal ID to it.
                    $resultSignalIDs_h{$nameSignal_s} = keys(%resultSignalIDs_h);
                }
            }
        }
        
        # Add all signals for this PostBuild configuration to the result hash.
        $result_h{$ecucPbCfg_ShortName_s}{'rba_IoSigObs_Signals'} = \%signals_h;
    };
    
    # Get signal requests from ECUC values
    my $ecucSignalRequests_pa = $ecuc_ph->{'rba_IoSigObs_SignalRequest'};
    if (defined($ecucSignalRequests_pa))
    {
        # Test if any signals are configured
        if (keys(%resultSignalIDs_h) == 0)
        {
            conf_process::Exit("ERROR ($nameAction_s): Signals are missing although signal requests are configured!");
        }
        
        my %signalRequests_h;
        # Loop over all available signal requests
        foreach my $ecucSignalRequest_ph (sort(@{$ecucSignalRequests_pa}))
        {
            # Extract the mandatory parameters from the signal request configuration
            my $ecucSignalReq_ShortName_s = $ecucSignalRequest_ph->{'rba_IoSigObs_SignalRequest__KEY'}{'content'};
            
            # Add mandatory parameters to the signal request hash
            $signalRequests_h{$ecucSignalReq_ShortName_s} = ();
            
            # Extract the optional parameters from the signal request configuration
            my $ecucSignalReq_PhysUnit_ph = $ecucSignalRequest_ph->{'rba_IoSigObs_PhysUnit'};
            if (defined($ecucSignalReq_PhysUnit_ph))
            {
                my $ecucSignalReq_PhysUnit_s = $ecucSignalReq_PhysUnit_ph->{'content'};
                $signalRequests_h{$ecucSignalReq_ShortName_s}{'rba_IoSigObs_PhysUnit'} = $ecucSignalReq_PhysUnit_s;
            }
            
            my $ecucSignalReq_Quantization_ph = $ecucSignalRequest_ph->{'rba_IoSigObs_Quantization'};
            if (defined($ecucSignalReq_Quantization_ph))
            {
                my $ecucSignalReq_Quantization_s = $ecucSignalReq_Quantization_ph->{'content'};
                $signalRequests_h{$ecucSignalReq_ShortName_s}{'rba_IoSigObs_Quantization'} = $ecucSignalReq_Quantization_s;
            }
        }
        
        # Validate signal requests (moved into separate subroutine to keep this subroutine readable)
        ValidateSignalRequests($nameAction_s, \%signalRequests_h, \%result_h);
    }
    else
    {
        # Test if any signals are configured
        if (keys(%resultSignalIDs_h) > 0)
        {
            conf_process::Exit("ERROR ($nameAction_s): Signal requests are missing although signals are configured!");
        }
    }
    
    return (\%result_h, \%resultSignalIDs_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GetDevices: Checks the validity of the device list and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetDevices
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;
    
    # Get device information from ECUC values and store them in normalized form
    my $ecucDevices_pa = $ecuc_ph->{'rba_IoSigObs_Device'};
    if (!defined($ecucDevices_pa))
    {
        conf_process::Exit("ERROR ($nameAction_s): No device information found in ECU configuration parameters!");
    }
    
    # Add all devices to the result hash
    foreach my $ecucDevice_ph (sort(@{$ecucDevices_pa}))
    {
        # Validate device short name
        my $ecucDeviceName_ph = $ecucDevice_ph->{'rba_IoSigObs_Device__KEY'};
        if (!defined($ecucDeviceName_ph))
        {
            conf_process::Exit("ERROR ($nameAction_s): No short name found for the device!");
        }
        my $ecucDeviceName_s = $ecucDeviceName_ph->{'content'};
        if ((length($ecucDeviceName_s) == 0) || ($ecucDeviceName_s =~ /[^A-Za-z0-9_]/))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The device name \"$ecucDeviceName_s\" contains invalid characters or is empty!");
        }
        
        # Validate and store device driver's component name
        my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoSigObs_DeviceCompName'};
        if (!defined($ecucDeviceCompName_ph))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "No driver component name found for device \"$ecucDeviceName_s\"!");
        }
        my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
        if ((length($ecucDeviceCompName_s) == 0) || ($ecucDeviceCompName_s =~ /[^A-Za-z0-9_]/))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The driver component name for device \"$ecucDeviceName_s\" ".
                               "contains invalid characters or is empty!");
        }
        $result_h{$ecucDeviceName_s}{'rba_IoSigObs_DeviceCompName'} = $ecucDeviceCompName_s;
        
        # Validate and store device descriptor name
        my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoSigObs_DeviceDescName'};
        if (!defined($ecucDeviceDescName_ph))
        {
            conf_process::Exit("ERROR ($nameAction_s): No descriptor name found for device \"$ecucDeviceName_s\"!");
        }
        my $ecucDeviceDescName_s = $ecucDeviceDescName_ph->{'content'};
        if ((length($ecucDeviceDescName_s) == 0) || ($ecucDeviceDescName_s =~ /[^A-Za-z0-9_]/))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The descriptor name for device \"$ecucDeviceName_s\" ".
                               "contains invalid characters or is empty!");
        }
        $result_h{$ecucDeviceName_s}{'rba_IoSigObs_DeviceDescName'} = $ecucDeviceDescName_s;
        
        # Validate and store device header file name
        my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoSigObs_DeviceHeader'};
        if (!defined($ecucDeviceHeader_ph))
        {
            conf_process::Exit("ERROR ($nameAction_s): No header file name found for device \"$ecucDeviceName_s\"!");
        }
        my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
        if ((length($ecucDeviceHeader_s) == 0) || ($ecucDeviceHeader_s !~ /^[A-Za-z][A-Za-z0-9_]*\.h/))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The header file name for device \"$ecucDeviceName_s\" ".
                               "doesn't match to the expected format or is empty!");
        }
        $result_h{$ecucDeviceName_s}{'rba_IoSigObs_DeviceHeader'} = $ecucDeviceHeader_s;
        
    }
    
    return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceParameter: Takes the hash of registered devices and searches for the device with the
#                     given device type. Returns the requested parameter of that device.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: DeviceType string [IN]
# $_[3]: Parameter string [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceParameter
{
    my $nameAction_s = $_[0];
    my $devices_ph   = $_[1];
    my $deviceType_s = $_[2];
    my $nameParam_s  = $_[3];
    my $result_s     = '';
    
    # Find the registered device that is associated to the given device type.
    my $device_h = $devices_ph->{$deviceType_s};
    
    # Check if a registered device exists
    if (defined $device_h)
    {
        $result_s = $device_h->{$nameParam_s};
    }
    else
    {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "Device type \"$deviceType_s\" has no registered devices associated to it!");
    }
    
    return $result_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceType: Extracts the device type from a given ConnectedTo string.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: ConnectedTo string [IN]
#
# Example:
# Input:   "SMP480_01"
# Returns: "SMP480"
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceType
{
    my $nameAction_s   = $_[0];
    my $connectedTo_s  = $_[1];
    
    $connectedTo_s =~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/;
    
    if(!defined $1)
    {
        conf_process::Exit("ERROR ($nameAction_s): \"$connectedTo_s\" is not a valid device type string!");
    }
    
    return $1;
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#----------------------------------------------------------------------------------------------------------------------
sub CreateDefine {
    my $name_s  = $_[0];
    my $value_s = $_[1];
    
    return sprintf( "#define %-35s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# CreateInclude: Returns a string for header inclusion with AR version check.
#
# Parameters:
# $_[0]: Name of the header [IN]
# $_[1]: Name of the foreign component [IN]
#
# Returns: Include string
#----------------------------------------------------------------------------------------------------------------------
sub CreateInclude
{
  my $nameHeaderFile_s = $_[0];
  my $nameComp_s       = $_[1];
  my $include_s        = '';

  $include_s .= "#include \"".$nameHeaderFile_s."\"\n".
                "#if (!defined(".uc($nameComp_s)."_AR_RELEASE_MAJOR_VERSION) || \\\n".
                "             (".uc($nameComp_s)."_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION))\n".
                "# error \"AUTOSAR major version undefined or mismatched\"\n".
                "#endif\n".
                "#if (!defined(".uc($nameComp_s)."_AR_RELEASE_MINOR_VERSION) || \\\n".
                "             (".uc($nameComp_s)."_AR_RELEASE_MINOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION))\n".
                "# error \"AUTOSAR minor version undefined or mismatched\"\n".
                "#endif\n".
                "\n";

  return $include_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the individual ID from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
#
# Example:
# Input:   "IoSigObs_ConfigSet_4cyl"
# Returns: "4cyl"
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
    my $nameAction_s      = $_[0];
    my $nameConfigSet_s   = $_[1];
    my $nameConfigSetID_s = undef;
    
    if($nameConfigSet_s =~ /^rba_IoSigObs_ConfigSet$/)
    {
      $nameConfigSetID_s = '';
    }
    elsif($nameConfigSet_s =~ /^rba_IoSigObs_ConfigSet(_.+)$/)
    {
      $nameConfigSetID_s = $1;
    }
    else
    {
    conf_process::Exit("ERROR ($nameAction_s): \"$nameConfigSet_s\" is not a valid post-build configuration name!\n".
                       "       Valid names are: rba_IoSigObs_ConfigSet or rba_IoSigObs_ConfigSet_<PostbuildName>" );
    }
    
    return $nameConfigSetID_s;
}

#----------------------------------------------------------------------------------------------------------------------
# ValidateSignalRequests: Validates signal requests against signal configurations
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to (already prepared) signal requests [IN]
# $_[2]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------

sub ValidateSignalRequests
{
    # Store supplied information
    my $nameAction_s      = $_[0];
    my $signalRequests_ph = $_[1];
    my $config_ph         = $_[2];

    foreach my $nameConfigSet_s (sort(keys(%{$config_ph})))
    {
        # Extract the hash containing the signals
        my $signals_ph = $config_ph->{$nameConfigSet_s}{'rba_IoSigObs_Signals'};
        
        # Check if each requested signal is configured in this post-build data set
        foreach my $nameSignalRequest_s (sort(keys(%{$signalRequests_ph})))
        {
            if (!exists($signals_ph->{$nameSignalRequest_s}))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "Signal \"$nameSignalRequest_s\" has been requested but is not configured ".
                                   "in the post-build data set \"$nameConfigSet_s\"!");
            }
            
            # Get the signal request
            my $signalRequest_ph = $signalRequests_ph->{$nameSignalRequest_s};
            # Get the signal in this post-build data set
            my $signal_ph = $signals_ph->{$nameSignalRequest_s};
            
            # Validate Physical unit parameter (optional parameter)
            ValidateSignalRequestParameter($nameAction_s,
                                           $nameConfigSet_s,
                                           $nameSignalRequest_s,
                                           'rba_IoSigObs_PhysUnit',
                                           $signalRequest_ph,
                                           $signal_ph);
            
            # Validate Quantization parameter (optional parameter)
            ValidateSignalRequestParameter($nameAction_s,
                                           $nameConfigSet_s,
                                           $nameSignalRequest_s,
                                           'rba_IoSigObs_Quantization',
                                           $signalRequest_ph,
                                           $signal_ph);
        }
        
        # Check if each configured signal in this post-build data set is requested
        foreach my $nameSignal_s (sort(keys(%{$signals_ph})))
        {
            if (!exists($signalRequests_ph->{$nameSignal_s}))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "Signal \"$nameSignal_s\" has been configured in the post-build data set ".
                                   "\"$nameConfigSet_s\" but the signal request is missing!");
            }
        }
    }
}

#----------------------------------------------------------------------------------------------------------------------
# ValidateSignalRequestParameter: Validates one signal request parameter against the coresponding signal parameter
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Name of the post-build ConfigSet [IN]
# $_[2]: Name of the signal request[IN]
# $_[3]: Name of the signal parameter [IN]
# $_[4]: Reference to one signal request [IN]
# $_[5]: Reference to one signal [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ValidateSignalRequestParameter
{
    # Store supplied information
    my $nameAction_s        = $_[0];
    my $nameConfigSet_s     = $_[1];
    my $nameSignalRequest_s = $_[2];
    my $nameParameter_s     = $_[3];
    my $signalRequest_ph    = $_[4];
    my $signal_ph           = $_[5];

    # Validate one signal request parameter (optional parameter)
    if (exists($signalRequest_ph->{$nameParameter_s}))
    {
        my $signalRequestParam_s = $signalRequest_ph->{$nameParameter_s};
        my $signalParam_s        = $signal_ph->{$nameParameter_s};
        
        # Perform a string based comparison. Perl will convert numbers to strings during comparison.
        if ($signalRequestParam_s ne $signalParam_s)
        {
            conf_process::Exit("# ERROR ($nameAction_s):\n".
                               "#\n".
                               "# Missmatching parameter between signal request and configured signal!\n".
                               "#\n".
                               "# ConfigSet       : $nameConfigSet_s\n".
                               "# Signal          : $nameSignalRequest_s\n".
                               "# Parameter       : $nameParameter_s\n".
                               "# requested value : $signalRequestParam_s\n".
                               "# configured value: $signalParam_s\n");
        }
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GetEmptyCHeaderTemplate: returns a template of an empty C-Header-File
#
# Parameters: none
#
# Returns:
# - template of an empty C-Header-File
#----------------------------------------------------------------------------------------------------------------------
sub GetEmptyCHeaderTemplate
{
    #-----------------------------------------------------------------------------------------------------------------
    # template for empty C-Header-File
    my $templEmptyHeaderFile_s = <<TEMPLATE_EMPTY_H_FILE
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

#ifndef </RBA_IOSIGOBS_HEADER_DEFINE/>
#define </RBA_IOSIGOBS_HEADER_DEFINE/>

/* no C-Code inside this header, because COMP rba_IoSigObs is not configured */

#endif

/*
 **********************************************************************************************************************
 * End of header file:
 **********************************************************************************************************************
 */

TEMPLATE_EMPTY_H_FILE
;

    return $templEmptyHeaderFile_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}
