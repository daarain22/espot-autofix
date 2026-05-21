package rba_IoExtCj950_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;
#----------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Called by the configuration framework
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
# Pushes configuration data to the IoSigDio IoSigPwm and IoDiagPs modules.
#                 This routine is used to register the External Device module IoExtCj950
#                 with the IoSigDio, IoSigPwm,IoSigPwr and the IoDiagps modules.
#----------------------------------------------------------------------------------------------------------------------
sub ForwardDevInfo
{
    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_scripts_s  = $_[2];
    my %general_h;
    # Create initial log entry
    my $nameAction_s = 'rba_IoExtCj950_ForwardDevInfo';
    conf_process::Log("Starting action \"$nameAction_s\".");
    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop( 'rba_IoExtCj950');
    # Check if there are configuration values available
    if(defined $ecuc_ph)
    {
        # Get the general configuration settings for this module
        %general_h = GetGeneral( $nameAction_s, $ecuc_ph);
        # Check if Diag API is enabled
        if($general_h{'rba_IoExtCj950_DiagApi'} == 1)
        {
            conf_process::Push(
                "rba_IoExtCj950",
                ["rba_IoDiagPs"],
                {
                    'rba_IoDiagPs__KEY'   => {'content' => 'rba_IoDiagPs'},
                    'rba_IoDiagPs_Device' =>
                    {
                        'rba_IoDiagPs_Device__KEY'        => {'content' => 'CJ950'},
                        'rba_IoDiagPs_DeviceCompName'     => {'content' => 'rba_IoExtCj950'},
                         # structure containing the function pointer, which has Diag interfaces to DIO signal
                        'rba_IoDiagPs_DeviceDescNameDio'  => {'content' => 'rba_IoExtCj950_DioDiagInterface_cst'},
                         # structure containing the function pointer, which has Diag interfaces to PWM signal
                        'rba_IoDiagPs_DeviceDescNamePwm'  => {'content' => 'rba_IoExtCj950_PwmDiagInterface_cst'},
                        'rba_IoDiagPs_DeviceHeader'       => {'content' => 'rba_IoExtCj950.h'},
                     },
                 },
                    '/RB/RBA/rba_IoDiagPs/EcucModuleDefs'
                );
                conf_process::Log("Registered rba_IoExtCj950 as Diag device (Cj950) in rba_IoDiagPs.");
                conf_process::Log("");
        }
        # Check if Dio API is enabled
        if($general_h{'rba_IoExtCj950_DioApi'} == 1)
        {
            conf_process::Push(
                "rba_IoExtCj950",
                ["rba_IoSigDio"],
                {
                    'rba_IoSigDio__KEY'   => {'content' => 'rba_IoSigDio'},
                    'rba_IoSigDio_Device' =>
                    {
                        'rba_IoSigDio_Device__KEY'    => {'content' => 'CJ950'},
                        'rba_IoSigDio_DeviceCompName' => {'content' => 'rba_IoExtCj950'},
                         # structure containing the function pointer, which has DIO interfaces
                        'rba_IoSigDio_DeviceDescName' => {'content' => 'rba_IoExtCj950_DioInterface_cst'},
                        'rba_IoSigDio_DeviceHeader'   => {'content' => 'rba_IoExtCj950.h'},
                    },
                },
                '/RB/RBA/rba_IoSigDio/EcucModuleDefs'
            );

        conf_process::Log("Registered rba_IoExtCj950 as External device in rba_IoSigDio.");
        }
        # Check if the PWM API is enabled
        if($general_h{'rba_IoExtCj950_PwmApi'} == 1)
        {
            conf_process::Push(
                "rba_IoExtCj950",
                ["rba_IoSigPwm"],
                {
                    'rba_IoSigPwm__KEY'   => {'content' => 'rba_IoSigPwm'},
                    'rba_IoSigPwm_Device' =>
                    {
                        'rba_IoSigPwm_Device__KEY'    => {'content' => 'CJ950'},
                        'rba_IoSigPwm_DeviceCompName' => {'content' => 'rba_IoExtCj950'},
                         # structure containing the function pointer, which has Pwm interfaces
                        'rba_IoSigPwm_DeviceDescName' => {'content' => 'rba_IoExtCj950_PwmInterface_cst'},
                        'rba_IoSigPwm_DeviceHeader'   => {'content' => 'rba_IoExtCj950.h'},
                    },
                },
                '/RB/RBA/rba_IoSigPwm/EcucModuleDefs'
            );
            conf_process::Log("Registered rba_IoExtCj950 as External device in rba_IoSigPwm.");
        }
        #-----------------------------------------------------------------------------------------------
        # Check if Stm API is enabled
        #-----------------------------------------------------------------------------------------------
        if($general_h{'rba_IoExtCj950_StmApi'} == 1)
        {
            conf_process::Push(
                'rba_IoExtCj950',
                ["rba_IoSigStm"],
                {
                   'rba_IoSigStm__KEY'       => {'content' => 'rba_IoSigStm'},
                   'rba_IoSigStm_PsDevice' =>   {
                   'rba_IoSigStm_PsDevice__KEY' => {'content' =>  'rba_IoExtCj950'},
                   'rba_IoSigStm_DeviceCompName'  => {'content' => 'CJ950'},
                   'rba_IoSigStm_PsConnector'  => [{'content' => 15},{'content' => 16}]
                  },
                 },
                 '/RB/RBA/rba_IoSigStm/EcucModuleDefs'
                 );
            conf_process::Log("Registered rba_IoExtCj950 as External device in rba_IoSigStm.");
        }
        # Check if Pvmt API is enabled
        if($general_h{'rba_IoExtCj950_PvmtApi'} == 1)
        {
            conf_process::Push(
                               'rba_IoExtCj950',
                               ["rba_IoSigPwr"],
                               {
                                  'rba_IoSigPwr__KEY'       => { 'content' => 'rba_IoSigPwr' },
                                  'rba_IoSigPwr_DevicePvmt' => {
                                  'rba_IoSigPwr_DeviceAbeImpact' => {'content' => 'true'},
                                  'rba_IoSigPwr_DevicePvmt__KEY' => { 'content' => 'CJ950' },
                                  'rba_IoSigPwr_DeviceCompName'  => { 'content' => 'rba_IoExtCj950' },
                                  'rba_IoSigPwr_DeviceDescName' => { 'content' => 'rba_IoExtCj950_PvmtInterface_cst' },
                                  'rba_IoSigPwr_DeviceHeader'   => { 'content' => 'rba_IoExtCj950.h' },
                                  'rba_IoSigPwr_DevicePvmtSupported' => { 'content' => 'true'},
                                 },
                               },
                               '/RB/RBA/rba_IoSigPwr/EcucModuleDefs'
                               );
            conf_process::Log("Registered rba_IoExtCj950 as a PVMT device in rba_IoSigPwr.");
        }
    }
    conf_process::Log( " rba_IoExtCj950: ForwardDevInfo finished");
}
#----------------------------------------------------------------------------------------------------------------------
# ForwardToMcal: Called by the configuration framework to allow ECUC processors to forward information to Mcal layer
#
# Parameters:
#             $_[0] : Path of the C-Source FIles
#             $_[1] : Path of the Header files.
#             $_[2] : Path of the scripts and the template files.
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToMcal
{
    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_scripts_s  = $_[2];
    # Create initial log entry
    my $nameAction_s = 'rba_IoExtCj950_ForwardToMcal';
    conf_process::Log( "Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop( 'rba_IoExtCj950');

    if(defined ($ecuc_ph))
    {
        (my $config_ph, my $signalID_ph, my $numChips_ph) = GetConfig( $nameAction_s, $ecuc_ph);
        # Loop over all available PostBuild configurations
        foreach my $nameDataSet_s (sort(keys(%{$config_ph})))
        {
            my @DeviceList_a = ();
            my $strDev_s = 'CJ950';
            my $configSet_ph     = $config_ph->{$nameDataSet_s};
            # Get the post build dataset's ID
            my $postBuildCfgID_s  = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s);
            # Prepare MSC commands and MSC signals
            my $mscCommands_pa    = PrepareMscCommands($numChips_ph,$nameDataSet_s);
            my $mscSignals_pa     = PrepareMscSignals( $nameAction_s, $configSet_ph, $strDev_s);
            #Loop over the number of Chips in each Data-set
            for ( my $idx = 1; $idx <= ($numChips_ph->{$nameDataSet_s});$idx++)
            {
                push @DeviceList_a, {content => ($idx-1),};
                $strDev_s = 'CJ950_'.sprintf( "%02u",$idx);
                # Get the MSC upstream divider
                my $mscUpstreamDivider = $config_ph->{$nameDataSet_s}{'DeviceSpecific'}
                                                                    {sprintf( "%02u",$idx)}{'MscUpStreamDivider'};
                # Default value for not configured power stages.
                my $defaultInitValue_s = $config_ph->{$nameDataSet_s}{'DeviceSpecific'}
                                                                     {sprintf( "%02u",$idx)}{'DftInitvalue'};
                conf_process::Push(
                        "rba_IoExtCj950",
                        ["rba_Msc"],
                        {
                            'rba_Msc__KEY'      => {'content' => 'rba_Msc'},
                            'rba_Msc_ConfigSet' =>
                            [
                                {
                                    'rba_Msc_ConfigSet__KEY'        =>
                                                                  {'content' => 'rba_Msc_ConfigSet'.$postBuildCfgID_s},
                                    'rba_Msc_Dev'                   =>
                                    [
                                        {
                                            'rba_Msc_Dev__KEY'      => {'content' => $strDev_s},
                                            # Hard coded to not to forward the device info to startup block
                                            'rba_Msc_DevBootCtrlFwd' => {'content' => '0'},
                                            'rba_Msc_DevDftInit'    => {'content' => $defaultInitValue_s},
                                            'rba_Msc_DevLenCmd'     => {'content' => '16'},
                                            'rba_Msc_DevLenData'    => {'content' => '16'},
                                            'rba_Msc_DevLenUs'      => {'content' => '13'},
                                            'rba_Msc_DevUsDiv'      => {'content' => $mscUpstreamDivider},

                                        },
                                    ],
                                },
                            ]
                        },
                        '/RB/RBA/rba_Msc/EcucModuleDefs'
                    );
            }# for ( my $idx = 1; $idx <= ($numChips_ph->{$nameDataSet_s});$idx++)
            conf_process::Push(
            "rba_IoExtCj950",
            ["rba_Msc"],
            {
                'rba_Msc__KEY'      => {'content' => 'rba_Msc'},
                'rba_Msc_ConfigSet' =>
                [
                    {
                        'rba_Msc_ConfigSet__KEY'     => {'content' => 'rba_Msc_ConfigSet'.$postBuildCfgID_s},
                        'rba_Msc_Cmd'                => $mscCommands_pa,
                        'rba_Msc_Sig'                => $mscSignals_pa,
                    },
                ]
            },
           '/RB/RBA/rba_Msc/EcucModuleDefs'
            );
            conf_process::Log("Forwarded data to rba_Msc as Msc device for configset $nameDataSet_s");
            conf_process::Log("");

            conf_process::Push("rba_IoExtCj950",["rba_IoExtLib"],
                        {rba_IoExtLib__KEY      => {content => "rba_IoExtLib"},
                        rba_IoExtLib_ConfigSet => [{rba_IoExtLib_ConfigSet__KEY => {content =>
                                                                       "rba_IoExtLib_ConfigSet".$postBuildCfgID_s},
                                                    FileRef                     => "rba_IoExtCj950.pm",
                                                    Module                      => "rba_IoExtCj950",
                                                    rba_IoExtLib_Timer          => [{content => "CJ950"}]
                                                  }],
                        },
                       "/RB/RBA/rba_IoExtLib/EcucModuleDefs"
                        );

            # Push of keep alive info
            conf_process::Push
            ("rba_IoExtCj950",
            ["rba_IoExtLib"],
            {
                'rba_IoExtLib__KEY'      => {'content' => "rba_IoExtLib"},
                'rba_IoExtLib_ConfigSet' =>
                [
                    {'rba_IoExtLib_ConfigSet__KEY' => {'content' => "rba_IoExtLib_ConfigSet".$postBuildCfgID_s},
                        'rba_IoExtLib_KeepAlive' =>
                         [
                            {
                                'rba_IoExtLib_KeepAlive__KEY' => { 'content' => 'CJ950'},
                                'rba_IoExtLib_IncludeHeader'  => { 'content' => 'rba_IoExtCj950.h'},
                                'rba_IoExtLib_DevNum'         => \@DeviceList_a, #Devices configured for the configset
                                'rba_IoExtLib_DrvFunc'        => { 'content' => 'rba_IoExtCj950_KeepAliveErrorDrv'},
                                'rba_IoExtLib_IniFunc'        => { 'content' => 'rba_IoExtCj950_KeepAliveErrorIni'}
                            }
                         ]

                    }
                ],
            },
            "/RB/RBA/rba_IoExtLib/EcucModuleDefs"
            );
            # Push the Pwm signal Information to IoMcuPwm
            my $pwmSignal_ph = $configSet_ph->{'rba_IoExtCj950_PwmSignals'};
            foreach my $pwmSignalName (sort( keys( %{$pwmSignal_ph})))
            {
                my %pushData_h = (
                            'rba_IoMcuPwm_SignalPwm__KEY'    => {'content' => $pwmSignalName},
                            'rba_IoMcuPwm_Connector'         => {'content' => "NO_PORT_PIN"},
                            'rba_IoMcuPwm_ChannelClass'      => {'content' => $pwmSignal_ph->{$pwmSignalName}
                                                                               {'ChannelClass'}},
                            'rba_IoMcuPwm_ClockBase'         => {'content' => $pwmSignal_ph->{$pwmSignalName}
                                                                               {'ClockBase'}},
                            'rba_IoMcuPwm_IdleState'         => {'content' => $pwmSignal_ph->{$pwmSignalName}
                                                                               {'IdleState'}},
                            'rba_IoMcuPwm_InitDutyCycle'     => {'content' => $pwmSignal_ph->{$pwmSignalName}
                                                                               {'InitDutyCycle'}},
                            'rba_IoMcuPwm_InitPeriod'        => {'content' => $pwmSignal_ph->{$pwmSignalName}
                                                                               {'InitPeriod'}},
                            'rba_IoMcuPwm_MaxPeriod'         => {'content' => $pwmSignal_ph->{$pwmSignalName}
                                                                               {'MaxPeriod'}},
                            'rba_IoMcuPwm_MinPeriod'         => {'content' => $pwmSignal_ph->{$pwmSignalName}
                                                                               {'MinPeriod'}},
                            'rba_IoMcuPwm_Polarity'          => {'content' => $pwmSignal_ph->{$pwmSignalName}
                                                                               {'McuPwmPolarity'}},

                            );
                if (defined $pwmSignal_ph->{$pwmSignalName}{'CustSpecificName'})
                {
                    $pushData_h{rba_IoMcuPwm_CustSpecName}{'content'} = $pwmSignal_ph->{$pwmSignalName}
                                                                                    {'CustSpecificName'};
                }

                if ($pwmSignal_ph->{$pwmSignalName}{'NotificationCallBack'} ne 'NULL_PTR')
                {
                    $pushData_h{rba_IoMcuPwm_Notification}{'content'} = $pwmSignal_ph->{$pwmSignalName}
                                                                               {'NotificationCallBack'};
                }
                conf_process::Push(
                    "rba_IoExtCj950",
                    ["rba_IoMcuPwm"],
                    {
                      'rba_IoMcuPwm__KEY'      => {content => "rba_IoMcuPwm"},
                      'rba_IoMcuPwm_ConfigSet' => {
                        'rba_IoMcuPwm_ConfigSet__KEY' => {content => 'rba_IoMcuPwm_ConfigSet'.$postBuildCfgID_s},
                        'rba_IoMcuPwm_SignalPwm'      => [\%pushData_h],
                      },
                    },
                    "/RB/RBA/rba_IoMcuPwm/EcucModuleDefs"
                    );
                conf_process::Log( "Forwarded data to rba_IoMcuPwm as Pwm device for configset $nameDataSet_s");
                conf_process::Log( "");
            }# end of foreach my $pwmSignalName (sort( keys( %{$pwmSignal_ph})))
        }
        # push tested flag info to rba_IoExtLib
        PushToExtLib($config_ph,$signalID_ph);
    }
    conf_process::Log( " rba_IoExtCj950: ForwardToMcal is finished");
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
    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_scripts_s  = $_[2];

    my %general_h;
    my $config_ph;
    my $signalId_ph;
    my $numChips_ph;
    # Hash information after reducing
    my $ecucUniqueList_ph;
    my $ecucReduced_ph;
    my $configReduced_ph;
    my $signalIdReduced_ph;
    my $numChipsReduced_ph;
    my $isDioPushdExtLib_s;
    # Create initial log entry
    my $nameAction_s = 'rba_IoExtCj950_Generate';
    conf_process::Log( "Starting action \"$nameAction_s\"." );
    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop( 'rba_IoExtCj950' );

    #....................................................................................................................
    # For Post Build data reduction, need to use reduced data sets
    # Check if there are configuration values available
    if(defined $ecuc_ph)
    {
        # get list with unique config-sets
        $ecucUniqueList_ph = conf_process::GetPbDataSetUniqueList( $ecuc_ph->{rba_IoExtCj950_ConfigSet} );
        $ecucReduced_ph    = ShrinkHash($ecuc_ph, "rba_IoExtCj950_ConfigSet", $ecucUniqueList_ph );
        ($configReduced_ph,$signalIdReduced_ph,$numChipsReduced_ph) = GetConfig( $nameAction_s, $ecucReduced_ph);
    }

    #....................................................................................................................
    # dump input hash and unique list of data config sets
    my $dumper_s = Data::Dumper -> new([$ecuc_ph, $ecucUniqueList_ph, $ecucReduced_ph],
                           ["\$ecuc_ph{rba_IoExtCj950}",
                            "\$ecucUniqueList_ph",
                            "\$ecucReduced_ph{rba_IoExtCj950}"]);
    my $dumpString_s = $dumper_s -> Dump();
    my $separator_s = "# ". "-" x 100 ."\n" ;
    $dumpString_s =~ s/;(?=\n.*\w+)/;\n$separator_s/gm;

    # Dump all hashes into a text file
    conf_process::GenerateFile( $path_csources_s."rba_IoExtCj950_InputHash.txt",
                              $dumpString_s );

    # Check if there are configuration values available
    if(defined $ecuc_ph)
    {
        %general_h = GetGeneral( $nameAction_s, $ecuc_ph );
        ($config_ph,$signalId_ph,$numChips_ph,$isDioPushdExtLib_s) = GetConfig( $nameAction_s, $ecuc_ph);
    }
    # Invoke the actual generator methods
    GenerateCfgH($path_scripts_s,$path_headers_s,\%general_h, $signalId_ph,$config_ph,$numChips_ph,$isDioPushdExtLib_s);
    GeneratePBCfgH($path_scripts_s,$path_headers_s,$configReduced_ph,$numChipsReduced_ph,$ecucUniqueList_ph,$config_ph);
    GenerateCfgC($path_scripts_s,$path_csources_s,$config_ph,\%general_h,$numChips_ph);
    GeneratePBCfgC($path_scripts_s,$path_csources_s,$configReduced_ph,$signalIdReduced_ph,$numChipsReduced_ph);
    GenerateReportFile($nameAction_s,$path_scripts_s,$path_headers_s,\%general_h,$config_ph,$numChips_ph);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: Reference to (already prepared) signal IDs [IN]
# $_[4]: Reference to (already prepared) Configuration [IN]
# $_[5]: Reference to total chips configured in the data set [IN]
# $_[6]: Flag to indicate if the DIO Test pulse information is pushed to IoExtLib [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $general_ph                     = $_[2];
    my $signalIDs_ph                   = $_[3];
    my $config_ph                      = $_[4];
    my $numChips_ph                    = $_[5];
    my $isDioPushedToExtLib_s          = $_[6];
    my $dioSignalIDs_ph                = $signalIDs_ph->{'dioSignalIDs'};
    my $pwmSignalIDs_ph                = $signalIDs_ph->{'pwmSignalIDs'};
    my $cdrvSignalIDs_ph               = $signalIDs_ph->{'cdrvSignalIDs'};
    my $pvmtSignalIDs_ph               = $signalIDs_ph->{'pvmtSignalIDs'};
    my $maxSignalIDs_s                 = $signalIDs_ph->{'Maximum_SignalIDs'};
    my $maxDioSignalIDs_s              = $signalIDs_ph->{'Maximum_DioSignalIDs'};
    my $maxPwmSignalIDs_s              = $signalIDs_ph->{'Maximum_PwmSignalIDs'};
    my $maxCdrvSignalIDs_s             = $signalIDs_ph->{'Maximum_CdrvSignalIDs'};
    my $maxPvmtSignalIDs_s             = $signalIDs_ph->{'Maximum_PvmtSignalIDs'};
    my $nameTemplateFile_s             = 'rba_IoExtCj950_Cfg.ht';
    my $nameGenFile_s                  = 'rba_IoExtCj950_Cfg.h';
    my $contentsGenFile_s              = '';
    my $generalDefines_s               = '';
    my $defines_s                      = '';
    my $hfileDefine_s                  = '';
    my $dioDefines_s                   = '';
    my $pwmDefines_s                   = '';
    my $cdrvDefines_s                  = '';
    my $pvmtDefines_s                  = '';
    my $maxDefines_s                   = '';
    my $structDefines_s                = '';
    my $codeCallBack_s                 = '';
    my $MaxChipCfgd_s;
    my $DiagStage_ini_val_s            = '';
    my $dioExtLibDefine_s              = '';
    conf_process::Log( "Loading template file \"$nameTemplateFile_s\".");
    $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtCj950', $dirSource_s . $nameTemplateFile_s);

    if (!(defined ($config_ph)))
    {
        $generalDefines_s .= CreateDefine( "RBA_IOEXTCJ950_CFG_MODULE_ACTIVE",'STD_OFF');
    }
    else
    {
        # Fill out the General setting
        $generalDefines_s .= CreateDefine( "RBA_IOEXTCJ950_CFG_MODULE_ACTIVE",'STD_ON');
        $generalDefines_s .= CreateDefine( "RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT", (($general_ph->
                                                       {'rba_IoExtCj950_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));
        $generalDefines_s .= CreateDefine( "RBA_IOEXTCJ950_CFG_PVMT_API", (($general_ph->
                                                           {'rba_IoExtCj950_PvmtApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
        $generalDefines_s .= CreateDefine( "RBA_IOEXTCJ950_CFG_VERSION_INFO_API", (($general_ph->
                                                       {'rba_IoExtCj950_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
        $generalDefines_s .= CreateDefine( "RBA_IOEXTCJ950_CFG_DIAG_API", (($general_ph->
                                                              {'rba_IoExtCj950_DiagApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
        $generalDefines_s .= CreateDefine( "RBA_IOEXTCJ950_CFG_DIO_API", (($general_ph->
                                                              {'rba_IoExtCj950_DioApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
        $generalDefines_s .= CreateDefine( "RBA_IOEXTCJ950_CFG_PWM_API", (($general_ph->
                                                              {'rba_IoExtCj950_PwmApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
        $generalDefines_s .= "\n";
        # Check if DIO signal IDs are available
        if(defined $dioSignalIDs_ph)
        {
            # Create signal IDs for DIO signals
            $dioDefines_s .= "// DIO signal IDs\n";

            # Loop over all DIO signal IDs
            foreach my $nameDioSignal_s (sort(keys(%{$signalIDs_ph->{dioSignalIDs}})))
            {

              # Create the define that represents the DIO signal's ID
                $dioDefines_s .= sprintf("#define %-70s 0x%Xu\n",
                                        'rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_'.$nameDioSignal_s,
                                        $dioSignalIDs_ph->{$nameDioSignal_s});
            }
            $dioDefines_s .= "\n";
        }
        # Check if PWM signal IDs are available
        if(defined $pwmSignalIDs_ph)
        {
            # Create signal IDs for PWM signals
            $pwmDefines_s .= "// PWM signal IDs\n";

            # Loop over all PWM signal IDs
            foreach my $namePwmSignal_s (sort(keys(%{$pwmSignalIDs_ph})))
            {
                # Create the define that represents the PWM signal's ID
                $pwmDefines_s .= sprintf("#define %-70s 0x%Xu\n",
                                        'rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_'.$namePwmSignal_s,
                                        $pwmSignalIDs_ph->{$namePwmSignal_s});
            }
            $pwmDefines_s .= "\n";
        }
        # Check if CDRV signal IDs are available
        if(defined $cdrvSignalIDs_ph)
        {
            # Create signal IDs for CDRV signals
            $cdrvDefines_s .= "// CDRV signal IDs\n";

            # Loop over all CDRV signal IDs
            foreach my $nameCdrvSignal_s (sort(keys(%{$cdrvSignalIDs_ph})))
            {
                # Create the define that represents the CDRV signal's ID
                $cdrvDefines_s .= sprintf("#define %-70s 0x%Xu\n",
                                        'rba_IoExtCj950Conf_rba_IoExtCj950_SignalCdrv_'.$nameCdrvSignal_s,
                                        $cdrvSignalIDs_ph->{$nameCdrvSignal_s});
            }
            $cdrvDefines_s .= "\n";
        }
        # Check if PVMT signal IDs are available
        if(defined $pvmtSignalIDs_ph)
        {
            # Create signal IDs for PVMT signals
            $pvmtDefines_s .= "// PVMT signal IDs\n";
            # Loop over all Pvmt signal IDs
            foreach my $namePvmtSignal_s (sort(keys(%{$pvmtSignalIDs_ph})))
            {
                # Create the define that represents the PVMT signal's ID
                $pvmtDefines_s .= sprintf("#define %-70s 0x%Xu\n",
                                        'rba_IoExtCj950Conf_rba_IoExtCj950_SignalPvmt_'.$namePvmtSignal_s,
                                        $pvmtSignalIDs_ph->{$namePvmtSignal_s});
            }
            $pvmtDefines_s .= "\n";
        }
        #Check if DIO is pushed to Ext Lib and generate a macro
        if ($isDioPushedToExtLib_s eq 'Yes')
        {
            $dioExtLibDefine_s .= "//Macro Definition to indicate that DIO signals have been pushed to ExtLib\n";
            $dioExtLibDefine_s .= sprintf("#define %-70s","RBA_IOEXTCJ950_DIOEXTLIB_PUSHED\n");
        }
        if (defined $maxSignalIDs_s)
        {
            $maxDefines_s .= "//Maximum signals IDs defined\n";
            $maxDefines_s .= sprintf("#define %-50s 0x%Xu\n",
                                        'RBA_IOEXTCJ950_MAX_SIGNALS',$maxSignalIDs_s);
            $maxDefines_s .= "\n";
        }
        if (defined $maxDioSignalIDs_s)
        {
            $maxDefines_s .= "//Maximum Dio signals IDs defined\n";
            $maxDefines_s .= sprintf("#define %-50s 0x%Xu\n",
                                        'RBA_IOEXTCJ950_MAXDIO_SIGNALS',$maxDioSignalIDs_s);
            $maxDefines_s .= "\n";
        }
        if (defined $maxPwmSignalIDs_s)
        {
            $maxDefines_s .= "//Maximum PWM signals IDs defined\n";
            $maxDefines_s .= sprintf("#define %-50s 0x%Xu\n",
                                        'RBA_IOEXTCJ950_MAXPWM_SIGNALS',$maxPwmSignalIDs_s);
            $maxDefines_s .= "\n";
        }
        if (defined $maxCdrvSignalIDs_s)
        {
            $maxDefines_s .= "//Maximum CDRV signals IDs defined\n";
            $maxDefines_s .= sprintf("#define %-50s 0x%Xu\n",
                                        'RBA_IOEXTCJ950_MAXCDRV_SIGNALS',$maxCdrvSignalIDs_s);
            $maxDefines_s .= "\n";
        }
        if (defined $maxPvmtSignalIDs_s)
        {
            $maxDefines_s .= "//Maximum PVMT signals IDs defined\n";
            $maxDefines_s .= sprintf("#define %-50s 0x%Xu\n",
                                        'RBA_IOEXTCJ950_MAXPVMT_SIGNALS',$maxPvmtSignalIDs_s);
            $maxDefines_s .= "\n";
        }
        $MaxChipCfgd_s = GetMaxChipConfigured($config_ph,$numChips_ph);
        $maxDefines_s .= "//Maximum device configured\n";
        $maxDefines_s .= sprintf("#define %-50s 0x%Xu\n",
                                        'RBA_IOEXTCJ950_MAX_DEVICES',$MaxChipCfgd_s);
        $maxDefines_s .= "\n";
        # Code optimization logic to initialize rba_IoExtCj950_Prv_DiagStage_ast variable in rba_IoExtCj950_Diag.c file
        $maxDefines_s .= "//Init value for rba_IoExtCj950_Prv_DiagStage_ast structure array\n";
        my $TotalPowerStages_s = $MaxChipCfgd_s*18;
        $DiagStage_ini_val_s .= "#define RBA_IOEXTCJ950_DIAGSTAGE_GEN_INI_VAL ";
        $DiagStage_ini_val_s .= "       \\\n          {                                         \\\n";
        for(my $powerStageNumber_s = 1; $powerStageNumber_s < $TotalPowerStages_s; $powerStageNumber_s++)
        {
            $DiagStage_ini_val_s .= "             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \\\n";
        }
        $DiagStage_ini_val_s .= "             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL       \\\n          }";
        $DiagStage_ini_val_s .="\n";
        $maxDefines_s .= $DiagStage_ini_val_s;
        # End of Code optimization logic
        foreach my $postBuildConfig_s (sort(keys(%{$config_ph})))
        {
            my $postBuildPBCfgID_s = GetPostBuildConfigSetID('Generating CfgH',$postBuildConfig_s);
            my $CdrvSignals_ph = $config_ph->{$postBuildConfig_s}->{'rba_IoExtCj950_CdrvSignals'};
            foreach my $CdrvSignalname_s (sort(keys (%{$CdrvSignals_ph})))
            {
                my $headerfile_s = $CdrvSignals_ph->{$CdrvSignalname_s}->{'HeaderFile'};
                if (defined ($headerfile_s))
                {
                    if (!($hfileDefine_s =~ m/$headerfile_s/))
                    {
                        $hfileDefine_s.= "#include \"$headerfile_s\"\n";
                    }
                 }
            }

        } # end of foreach my $postBuildConfig_s (sort(keys(%{$config_ph})))
        if ( $MaxChipCfgd_s > 0 )
        {
            # Generate call back functions for Diagnosis sequence
            $codeCallBack_s.= "#define  RBA_IOEXTCJ950_START_SEC_CODE\n";
            $codeCallBack_s.= "#include RBA_IOEXTCJ950_MEMMAP_H\n";
            $codeCallBack_s.= '/* Declare call back functions */' . "\n";
            for (my $idx_s=1; $idx_s<=$MaxChipCfgd_s ; $idx_s++)
            {
                $codeCallBack_s.=
                    "extern void rba_IoExtCJ950_" . sprintf("%02u",$idx_s) . '_Cfg_ReadDiag_SeqCallBack(void);' . "\n";
                $codeCallBack_s.=
                    "extern void rba_IoExtCJ950_" . sprintf("%02u",$idx_s) .
                                                                   '_Cfg_WrConreg1516TstPls_SeqCallBack(void);' . "\n";
            }
            $codeCallBack_s.= "#define  RBA_IOEXTCJ950_STOP_SEC_CODE\n";
            $codeCallBack_s.= "#include RBA_IOEXTCJ950_MEMMAP_H\n";
        }

    }
    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_HFILEDEFINES\/>/$hfileDefine_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_GENERAL_CONFIG\/>/$generalDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_DIO_CONFIG\/>/$dioDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_PWM_CONFIG\/>/$pwmDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_CDRV_CONFIG\/>/$cdrvDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_PVMT_CONFIG\/>/$pvmtDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_DIOEXTLIB_DEFINE\/>/$dioExtLibDefine_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_MAXSIGNAL_DEFINES\/>/$maxDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_CALLBACK\/>/$codeCallBack_s/;
    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}
#----------------------------------------------------------------------------------------------------------------------
# GeneratePBCfgH: To generate the post build config.h file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to the reduced (already prepared) configuration data [IN]
# $_[3]: Reference to total chips configured in the data set [IN]
# $_[4]: Reference to unique config hash, used for duplicate config-sets index mapping [IN]
# $_[5]: Reference to the complete configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBCfgH
{
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $configReduced_ph               = $_[2];
    my $numChips_ph                    = $_[3];
    my $uniqueList_ph                  = $_[4];
    my $config_ph                      = $_[5];
    my $nameTemplateFile_s             = 'rba_IoExtCj950_PBcfg.ht';
    my $nameGenFile_s                  = 'rba_IoExtCj950_PBcfg.h';
    my $contentsGenFile_s              = "";
    my $totalConfigsets_s              = '';
    my $dataSetDeclares_s              = '';
    my $numChips_s                     = '';
    my $configSetIndexMapping_s        = '';
    my $pbvcvMacros_s                  = '';
    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtCj950',$dirSource_s.$nameTemplateFile_s);
    if (defined ($configReduced_ph))
    {
        my $indexMappingFound = 0;
        # Generate index mapping for duplicate config sets
        $configSetIndexMapping_s        = "// Index mapping for duplicate config-sets\n";
        # Generate number of data sets definition
        my $numConfigsets_s = keys(%{$configReduced_ph});
        $totalConfigsets_s = CreateDefine("RBA_IOEXTCJ950_NUM_DATASETS",sprintf("0x%Xu",$numConfigsets_s));
        # Loop over all configuration sets
        foreach my $postBuildConfig_s (sort(keys(%{$configReduced_ph})))
        {
             $dataSetDeclares_s .= "extern const uint32 " . $postBuildConfig_s . ";\n";
             my $postBuildPBCfgID_s =  GetPostBuildConfigSetID('Generating PBCfgH',$postBuildConfig_s);
             my $postBldPBCfgID_s =  uc $postBuildPBCfgID_s;
             $numChips_s .=
                        CreateDefine("RBA_IOEXTCJ950${postBldPBCfgID_s}_NUM_DEV",
                                                                sprintf("0x%Xu",$numChips_ph->{$postBuildConfig_s}));

            # create C-defines for duplicate config-sets for mapping
            if(exists $uniqueList_ph ->{$postBuildConfig_s})
            {
                foreach my $currSubSet_s (@{$uniqueList_ph ->{$postBuildConfig_s}})
                {
                    # Create mapping for duplicate config-sets
                    $configSetIndexMapping_s .= CreateDefine( $currSubSet_s, $postBuildConfig_s);
                    #Marking index mapping found
                    $indexMappingFound = 1;
                }

            }
        }
        # Create defines for naming pattern support when using post-build variant criterion configuration
        foreach my $postBuildConfig_s (sort(keys(%{$config_ph})))
        {
            my $pbCfgID_s =  GetPostBuildConfigSetID('Generating PBCfgH',$postBuildConfig_s);
            if(scalar(keys(%{$config_ph})) != 1)
            {
                $pbvcvMacros_s.= CreateDefine("rba_IoExtCj950_Config".$pbCfgID_s,"rba_IoExtCj950_ConfigSet".$pbCfgID_s);
            }
            else
            {
                $pbvcvMacros_s.= CreateDefine("rba_IoExtCj950_Config","rba_IoExtCj950_ConfigSet".$pbCfgID_s);
            }
        }

        # If no index mapping found
        if( $indexMappingFound == 0 )
        {
            $configSetIndexMapping_s  .= "// --> no duplicate config-sets\n";
        }

        # Insert the generated configuration into template
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_NUMBER_CONFIG_SETS\/>/$totalConfigsets_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_NUMCHIP_CONFIG_SETS\/>/$numChips_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_CFG_INDEX_MAP_FOR_DUPLICATE_CFGS\/>/$configSetIndexMapping_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_NAMING_PATTERN_SUPPORT_FOR_PREDEF_VARIANTS\/>\n/$pbvcvMacros_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_DECLARE_32BIT\/>/$dataSetDeclares_s/;
    }
    else
    {
        $contentsGenFile_s = "//Nothing is generated as module is not configured.";
    }
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

}
#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: This function generate the Cfg.c file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) configuration data [IN]
# $_[3]: Reference to (already prepared) general configuration
# $_[4]: Reference to max chip configured in each configuration set
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $config_ph                      = $_[2];
    my $general_ph                     = $_[3];
    my $numChips_ph                    = $_[4];
    my $nameTemplateFile_s             = 'rba_IoExtCj950_Cfg.ct';
    my $nameGenFile_s                  = 'rba_IoExtCj950_Cfg.c';
    my $MaxNumChips                    = 0;
    my $contentsGenFile_s              = "";
    my $codeCallBack_s                 ='';
    my $MscCmdDef_s = '';

    # Load the template file
    conf_process::Log( "Loading template file \"$nameTemplateFile_s\".");
    $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtCj950', $dirSource_s . $nameTemplateFile_s);

    if (defined ($config_ph))
    {
        $MaxNumChips = GetMaxChipConfigured($config_ph,$numChips_ph);
        if ($MaxNumChips > 0)
        {
         $MscCmdDef_s.="const rba_IoExtCj950_MscCmdCnt_tst rba_IoExtCj950_MscCmdCnt_cast[RBA_IOEXTCJ950_MAX_DEVICES]= ";
         $MscCmdDef_s .= "\n{";
        }
        for (my $index = 1; $index <= $MaxNumChips ; $index++)
        {
            my $strDev_s = 'CJ950_'.sprintf("%02u",$index);
            $MscCmdDef_s .= "\n    {";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_WR_CONREG1,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_WR_CONREG2,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_WR_CONREG3,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_WR_CONREG4,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_WR_CONREG4_ABE_IMPACT,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_WR_CONREG1516,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_WR_CONREG1516_TSTPLS,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_WR_RST,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_WR_START,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_RD_CONREGS,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_RD_DIAREGS,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_RD_CONFIG4,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_RD_PVMT_CONFIG,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_RD_PVMT,";
            $MscCmdDef_s .= "\n        rba_MscConf_rba_Msc_Cmd_"."rba_IoExt" . $strDev_s . "_RD_DIAREG67";
            $MscCmdDef_s .= "\n    },";
        }
        $MscCmdDef_s .= "\n};";
        if ($MaxNumChips > 0 )
        {
            for (my $idx_s = 1; $idx_s <= $MaxNumChips ; $idx_s++)
            {
                # Generate call back functions for diagnosis sequence
                $codeCallBack_s.= '/* Diagnosis Call back function definitions for all devices */' . "\n";
                $codeCallBack_s.="void rba_IoExtCJ950_" . sprintf("%02u",$idx_s) . '_Cfg_ReadDiag_SeqCallBack(void)'
                                                                                                                 . "\n";
                $codeCallBack_s.= "{\n";
                $codeCallBack_s.= "#ifdef rba_IoExtLib_Dev_Cj950\n";
                $codeCallBack_s.= "    rba_IoExtCj950_Prv_TstdFlag_MeasurementStart($idx_s);\n";
                $codeCallBack_s.= "#endif\n";
                $codeCallBack_s.= "}\n";

                # Generate call back functions for Out1516 test pulse sequence
                $codeCallBack_s.= '/* Out1516 Test Pulse Sequence Call back function for Device:' .$idx_s. "*/\n";
                $codeCallBack_s.="void rba_IoExtCJ950_" . sprintf("%02u",$idx_s) .
                                                                    "_Cfg_WrConreg1516TstPls_SeqCallBack(void)\n";
                $codeCallBack_s.= "{\n";
                $codeCallBack_s.= "#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)\n";
                $codeCallBack_s.= "    rba_IoExtCj950_Prv_Out1516_TpCallback();\n";
                $codeCallBack_s.= "#endif\n";
                $codeCallBack_s.= "}\n";
            }
        }
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_MSC_CMD_STRUCT\/>/$MscCmdDef_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_CALLBACK_FUNC\/>/$codeCallBack_s/;
    }
    else
    {
        $contentsGenFile_s = "//Nothing is generated as module is not configured.";
    }
    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}
#----------------------------------------------------------------------------------------------------------------------
# GeneratePBCfgC: To generate the post build config.c file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) configuration data [IN]
# $_[3]: Reference to (already prepared) general configuration
# $_[4]: Reference to total number of chips configured
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBCfgC
{
    my $dirScripts_s                   = $_[0];
    my $dirDestination_s               = $_[1];
    my $config_ph                      = $_[2];
    my $signalIDs_ph                   = $_[3];
    my $numChips_ph                    = $_[4];
    my $nameTemplateFile_s             = 'rba_IoExtCj950_PBcfg.ct';
    my $nameGenFile_s                  = 'rba_IoExtCj950_PBcfg.c';
    my $contentsGenFile_s              = '';
    my $regValIni_s                    = '';
    my $signalConfig_s                 = '';
    my $pvmtSignalConfig_s             = '';
    my $dioSignalPpty_s                = '';
    my $pwmSignalPpty_s                = '';
    my $cdrvSignalPpty_s               = '';
    my $postBuildStruct_s              = '';
    my $postBuildStructIndex_s         = '';
    my $extLibDeviceIdStructure_s        = '';
    # Load the template file
    conf_process::Log( "Loading template file \"$nameTemplateFile_s\".");
    $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtCj950',$dirScripts_s.$nameTemplateFile_s);
    if (defined ($config_ph))
    {
        $regValIni_s = GenerateConfigInitValueStruct($config_ph);
        ($signalConfig_s,$dioSignalPpty_s,$pwmSignalPpty_s,$cdrvSignalPpty_s) =
                                                              GenerateSignalConSigPptyStruct($config_ph,$signalIDs_ph);
        $pvmtSignalConfig_s = GeneratePvmtSignalStructure($config_ph,$signalIDs_ph);
        $extLibDeviceIdStructure_s = GenerateExtLibDeviceIdStructure($config_ph);
        ($postBuildStruct_s,$postBuildStructIndex_s)= GeneratePostBuildStructure($config_ph,$signalIDs_ph,$numChips_ph);
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_INIT_CONFIGREG\/>/$regValIni_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_SIGNALINFO\/>/$signalConfig_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_PVMTSIGNAL_INFO\/>/$pvmtSignalConfig_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_PWMSIGNALPPTY\/>/$pwmSignalPpty_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_DIOSIGNALPPTY\/>/$dioSignalPpty_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_CDRVSIGNALPPTY\/>/$cdrvSignalPpty_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_PB_CONFIGSTRUCT\/>/$postBuildStruct_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_PB_STRUCTINDEX\/>/$postBuildStructIndex_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_EXTLIB_DEVICEIDX\/>/$extLibDeviceIdStructure_s/;
    }
    else
    {
        $contentsGenFile_s = "//Nothing is generated as module is not configured.";
    }
    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateSignalConSigPptyStruct: To Generate signal config and Ppty structure
#
# Parameters:
# $_[0]: Hash containing the configuration set
# $_[1]: Hash containing the Signal Ids
# Returns post build signal and Ppty declarations
#-----------------------------------------------------------------------------------------------------------------------
sub GenerateSignalConSigPptyStruct
{
    my $config_ph  = $_[0];
    my $signalIDs_ph = $_[1];
    my $dioSignalIDs_ph                = $signalIDs_ph->{'dioSignalIDs'};
    my $pwmSignalIDs_ph                = $signalIDs_ph->{'pwmSignalIDs'};
    my $cdrvSignalIDs_ph               = $signalIDs_ph->{'cdrvSignalIDs'};
    my $signalConfig_s = "";
    my $dioSignalPpty_s = "";
    my $pwmSignalPpty_s = "";
    my $cdrvSignalPpty_s = "";
    my %allCfgSetSigs_h = ();
    # Check if configuration set exists
    if (defined ($config_ph))
    {
        # check whether we have signals (DIO,Pwm,CDRV )
        if ($signalIDs_ph->{'Maximum_SignalIDs'} > 0)
        {
            #loop around the parameters of the dataset
            foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
            {
                my $postBuildPBCfgID_s = GetPostBuildConfigSetID( 'Generating PBcfgC', $postBuildConfig_ph);
                # Generate the signal config structure
                $signalConfig_s .= "// The signal Configuration values for the $postBuildConfig_ph set \n";
                $signalConfig_s.= "static const rba_IoExtCj950_SignalConfig_tst rba_IoExtCj950_ConfigSet"
                            .$postBuildPBCfgID_s."_SignalCfg_cast[RBA_IOEXTCJ950_MAX_SIGNALS]"."="."\n";
                $signalConfig_s.= "{\n";
                # Check whether we have DIO signals
                if ($signalIDs_ph->{'Maximum_DioSignalIDs'} > 0)
                {
                    #loop around the DIO Signals in alphabetical order.
                    # Hint : This is to confirm that the order is same as the order in SignalIDs.
                    $dioSignalPpty_s .= "\nstatic rba_IoExtCj950_DioPpty_tst rba_IoExtCj950_ConfigSet"
                                        .$postBuildPBCfgID_s."_DioPpty_ast[RBA_IOEXTCJ950_MAXDIO_SIGNALS]=";
                    $dioSignalPpty_s .= "\n{\n";
                    my $diosigconf_ph = $config_ph->{$postBuildConfig_ph}->{'rba_IoExtCj950_DioSignals'};
                    #loop around the DIO Signals in alphabetical order.
                    foreach my $nameDioSignal_s (sort(keys(%{$signalIDs_ph->{dioSignalIDs}})))
                    {
                        my $found = 0;
                        foreach  my $diosignalsconf_s (sort(keys (%{$diosigconf_ph})))
                        {
                            if ($nameDioSignal_s eq $diosignalsconf_s)
                            {
                                my $connector_s= $diosigconf_ph->{$diosignalsconf_s}->{'Connector'}->[0];
                                my $powerStgNum_s = GetPowerStageNum ($connector_s);
                                my $chipNum_s = GetChipNum ($connector_s);
                                $signalConfig_s.="/* ---------------------- $diosignalsconf_s -------------------*/\n";
                                $signalConfig_s.="    {\n";
                                # Calculate parallel power stage info
                                my $parallelVal_s = 0;
                                foreach my $sigConnector_s (@{$diosigconf_ph->{$diosignalsconf_s}->
                                                                               {'Connector'}})
                                {
                                    my $Shftidx_s = GetPowerStageNum ($sigConnector_s);
                                    $parallelVal_s |= (1<< ($Shftidx_s - 1));
                                }
                                $signalConfig_s.= "        ".sprintf("%d",$parallelVal_s).",\n";
                                # Get the power stage info
                                my $powerStageNumber_ph = $config_ph->{$postBuildConfig_ph}
                                                                     {'PowerstageSpecific'}{$chipNum_s}{$powerStgNum_s};
                                #if Test Pulse tag is available
                                my $testpls_actv_s = "FALSE";
                                if ((exists ($powerStageNumber_ph->{'TestPulseActiveTime'})) and
                                       (exists ($powerStageNumber_ph->{'TestPulseIdleTime'})))
                                {
                                    if((defined ($powerStageNumber_ph->{'TestPulseActiveTime'})) and
                                      (defined ($powerStageNumber_ph->{'TestPulseIdleTime'})))
                                    {
                                        $signalConfig_s.="        ".$powerStageNumber_ph->{'TestPulseActiveTime'}.",\n";
                                        $signalConfig_s.="        ".$powerStageNumber_ph->{'TestPulseIdleTime'}.",\n";
                                        $testpls_actv_s = "TRUE";
                                        my $signalName = $powerStageNumber_ph->{'SignalName'};
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                                             {'SignalName'}}{type}   = 'DIO';
                                        # Tested flag for active and idle
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                       {'SignalName'}}{tstdFlgsIdle}   = (0x02 | 0x08 );
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                               {'SignalName'}}{tstdFlgsActive} = (0x01 | 0x04);
                                        # test pulse high and low time
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                        {'SignalName'}}{tstdFlgsDurMinIdle}=$powerStageNumber_ph->{'TestPulseIdleTime'};
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                        {'SignalName'}}{tstdFlgsDurMinActive}
                                                                     = $powerStageNumber_ph->{'TestPulseActiveTime'};
                                    }
                                    else
                                    {
                                        #Active time
                                        $signalConfig_s.="        ".'0x00'.",\n";
                                        #Idle time
                                        $signalConfig_s.="        ".'0x00'.",\n";
                                    }
                                }
                                else
                                {
                                    #Active time
                                    $signalConfig_s.="        ".'0x00'.",\n";
                                    #Idle time
                                    $signalConfig_s.="        ".'0x00'.",\n";
                                }
                                # update the msc signal index only for data frame controlled signals
                                if($diosigconf_ph->{$diosignalsconf_s}->{'ControlType'} eq 'DATA_FRAME')
                                {
                                   $signalConfig_s.="        rba_MscConf_rba_Msc_Sig_".$diosignalsconf_s.",\n";
                                }
                                else
                                {
                                   $signalConfig_s.="        0xFFFF,\n";
                                }
                                # update the ExtLibSignalIndex
                                if($testpls_actv_s eq "TRUE")
                                {
                                    $signalConfig_s.="        "."rba_IoExtLib_Sig_Cj950__".$nameDioSignal_s.",\n";
                                }
                                else
                                {
                                    $signalConfig_s.="        "."RBA_IOEXTLIB_UNDEFINED_SIGNAL,"."\n";
                                }
                                # update power stage number, chip number
                                # Get the power stage number
                                $signalConfig_s.= "        ".sprintf("%u",$chipNum_s).",\n";
                                $signalConfig_s.= "        ".sprintf("%u",$powerStgNum_s).",\n";
                                #Polarity
                                $signalConfig_s.="        "."RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/"."\n";
                                if($diosigconf_ph->{$diosignalsconf_s}{'OpenLoadDiagnosis'} eq 'Enabled')
                                {
                                  $signalConfig_s.="        FALSE        /* Ol diagnosis current is enabled */\n";
                                }
                                else
                                {
                                  $signalConfig_s.="        TRUE         /* Ol diagnosis current is disabled*/\n";
                                }
                                $signalConfig_s.= "    },\n";
                                # Set the signal found flag
                                $found = 1;


                                my $initState_s   = GetInitState($diosigconf_ph->{$diosignalsconf_s}->{'InitState'});
                                $dioSignalPpty_s .= "    {\n";
                                if($initState_s eq '1')
                                {
                                    $dioSignalPpty_s .= "        rba_IoSigDio_stIdle_e \n";
                                }
                                else
                                {
                                    $dioSignalPpty_s .= "        rba_IoSigDio_stActive_e \n";
                                }
                                $dioSignalPpty_s .= "    },\n";
                            }
                            else
                            {
                                #Do Nothing
                            }
                        } # end of foreach  my $diosignalsconf_s (sort(keys (%{$diosigconf_ph})))
                        #if signal from a different data set then stub the instance of the structure with zeros
                        if ($found == 0)
                        {
                            $signalConfig_s.="\n /* Unconfigured signal in Given DataSet*/\n";
                            $signalConfig_s.="    {\n";
                            $signalConfig_s.="        RBA_IOEXTCJ950_SIG_NO_CFG,\n";
                            $signalConfig_s.="    },\n";

                            $dioSignalPpty_s .= "    {\n";
                            $dioSignalPpty_s .= "        rba_IoSigDio_stIdle_e \n";
                            $dioSignalPpty_s .= "    },\n"
                        }
                    } # end of foreach my $nameDioSignal_s (sort(keys(%{$signalIDs_ph->{dioSignalIDs}})))
                    $dioSignalPpty_s  .= "\n};";
                }#end of if ($signalIDs_ph->{'Maximum_DioSignalIDs'} > 0)

                # Check whether we have PWM signals
                if ($signalIDs_ph->{'Maximum_PwmSignalIDs'} > 0)
                {
                    my $pwmsigconf_ph = $config_ph->{$postBuildConfig_ph}->{'rba_IoExtCj950_PwmSignals'};
                    $pwmSignalPpty_s .=
                    "\nstatic rba_IoExtCj950_PwmPpty_tst rba_IoExtCj950_ConfigSet".$postBuildPBCfgID_s
                                            ."_PwmPpty_ast[RBA_IOEXTCJ950_MAXPWM_SIGNALS]=";
                    $pwmSignalPpty_s .= "\n{\n";
                    #loop around the PWM Signals in ascending order of the Signal-IDs.
                    # Hint : This is to confirm that the order is same as the order in SignalIDs.
                    foreach my $namePwmSignal_s (sort(keys(%{$pwmSignalIDs_ph})))
                    {
                        my $found = 0;
                        # check if $namePwmSignal_s is configured in this configuration set
                        foreach  my $pwmsignalsconf_s (sort(keys (%{$pwmsigconf_ph})))
                        {
                            if ($namePwmSignal_s eq $pwmsignalsconf_s)
                            {
                                my $connector_s= $pwmsigconf_ph->{$pwmsignalsconf_s}->{'Connector'}->[0];
                                my $powerStgNum_s = GetPowerStageNum ($connector_s);
                                my $chipNum_s = GetChipNum ($connector_s);
                                $signalConfig_s.="/* ---------------------- $pwmsignalsconf_s -------------------*/\n";
                                $signalConfig_s.="    {\n";
                                # Calculate parallel power stage info
                                my $parallelVal_s = 0;
                                foreach my $sigConnector_s (@{$pwmsigconf_ph->{$pwmsignalsconf_s}->
                                                                               {'Connector'}})
                                {
                                    my $Shftidx_s = GetPowerStageNum ($sigConnector_s);
                                    $parallelVal_s |= (1<< ($Shftidx_s - 1));
                                }
                                $signalConfig_s.= "        ".sprintf("%d",$parallelVal_s).",\n";
                                 # Get the power stage info
                                my $powerStageNumber_ph = $config_ph->{$postBuildConfig_ph}
                                                                     {'PowerstageSpecific'}{$chipNum_s}{$powerStgNum_s};
                                #if Test Pulse tag is available
                                my $testpls_actv_s = "FALSE";
                                if ((exists ($powerStageNumber_ph->{'TestPulseActiveTime'})) and
                                       (exists ($powerStageNumber_ph->{'TestPulseIdleTime'})))
                                {
                                    if((defined ($powerStageNumber_ph->{'TestPulseActiveTime'})) and
                                      (defined ($powerStageNumber_ph->{'TestPulseIdleTime'})))
                                    {
                                        $signalConfig_s.="        ".$powerStageNumber_ph->{'TestPulseActiveTime'}.",\n";
                                        $signalConfig_s.="        ".$powerStageNumber_ph->{'TestPulseIdleTime'}.",\n";
                                        $testpls_actv_s = "TRUE";
                                        my $signalName = $powerStageNumber_ph->{'SignalName'};
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                                             {'SignalName'}}{type}   = 'PWM';
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                                       {'SignalName'}}{sigLevelActive} = "LOW";
                                       # Tested flag for active and idle
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                       {'SignalName'}}{tstdFlgsIdle}   = (0x02 | 0x08 );
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                               {'SignalName'}}{tstdFlgsActive} = (0x01 | 0x04);
                                         # test pulse high and low time
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                        {'SignalName'}}{tstdFlgsDurMinIdle}=$powerStageNumber_ph->{'TestPulseIdleTime'};
                                        $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                        {'SignalName'}}{tstdFlgsDurMinActive}
                                                                     = $powerStageNumber_ph->{'TestPulseActiveTime'};
                                    }
                                    else
                                    {
                                        #Active time
                                        $signalConfig_s.="        ".'0x00'.",\n";
                                        #Idle time
                                        $signalConfig_s.="        ".'0x00'.",\n";
                                    }
                                } # end of if ((exists ($powerStageNumber_ph->{'TestPulseActiveTime'}))
                                else
                                {
                                    #Active time
                                    $signalConfig_s.="        ".'0x00'.",\n";
                                    #Idle time
                                    $signalConfig_s.="        ".'0x00'.",\n";
                                }
                                # update the pwm signal index
                                $signalConfig_s.=
                                            "        rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_".$pwmsignalsconf_s.",\n";
                                # update the ExtLibSignalIndex
                                if($testpls_actv_s eq "TRUE")
                                {
                                    $signalConfig_s.="        "."rba_IoExtLib_Sig_Cj950__".$namePwmSignal_s.",\n";
                                }
                                else
                                {
                                    $signalConfig_s.="        "."RBA_IOEXTLIB_UNDEFINED_SIGNAL,"."\n";
                                }
                                # update power stage number, chip number
                                # Get the power stage number
                                $signalConfig_s.= "        ".sprintf("%u",$chipNum_s).",\n";
                                $signalConfig_s.= "        ".sprintf("%u",$powerStgNum_s).",\n";
                                #Polarity
                                if ($powerStageNumber_ph->{'Polarity'} eq 'PWM_LOW')
                                {
                                    $signalConfig_s.="        "."RBA_IOEXTCJ950_PWM_LOW,\n";
                                }
                                if ($powerStageNumber_ph->{'Polarity'} eq 'PWM_HIGH')
                                {
                                    $signalConfig_s.="        "."RBA_IOEXTCJ950_PWM_HIGH,\n";
                                }
                                if($pwmsigconf_ph->{$pwmsignalsconf_s}{'OpenLoadDiagnosis'} eq 'Enabled')
                                {
                                    $signalConfig_s.="        FALSE      /* Ol diagnosis current is enabled */ \n";
                                }
                                else
                                {
                                    $signalConfig_s.="        TRUE       /* Ol diagnosis current is disabled */\n";
                                }

                                $signalConfig_s.= "    "."},\n";
                                $found = 1;
                                my $initPeriod_s  = $pwmsigconf_ph->{$pwmsignalsconf_s}->{'InitPeriod'};
                                my $initDutyCycle_s  =
                                                 $pwmsigconf_ph->{$pwmsignalsconf_s}->{'InitDutyCycle'};
                                $pwmSignalPpty_s .= "    {\n";
                                $pwmSignalPpty_s .= "        $initPeriod_s,\n";
                                $pwmSignalPpty_s .= "        $initDutyCycle_s,\n";
                                $pwmSignalPpty_s .= "        FALSE\n";
                                $pwmSignalPpty_s .= "    },\n"
                            }
                        } # end of foreach  my $pwmsignalsconf_s (sort(keys (%{$pwmsigconf_ph})))
                        #if signal from a different data set then stub the instance of the structure with zeros
                        if ($found==0)
                        {
                            $signalConfig_s.="\n /* Unconfigured signal in Given DataSet*/\n";
                            $signalConfig_s.="    {\n";
                            $signalConfig_s.="        RBA_IOEXTCJ950_SIG_NO_CFG,\n";
                            $signalConfig_s.="    },\n";

                            $pwmSignalPpty_s .= "    {\n";
                            $pwmSignalPpty_s .= "        0,\n";
                            $pwmSignalPpty_s .= "        0,\n";
                            $pwmSignalPpty_s .= "        FALSE\n";
                            $pwmSignalPpty_s .= "    },\n"
                        }
                        $found=0;
                    } # end of foreach my $namePwmSignal_s (sort(keys(%{$pwmSignalIDs_ph})))
                    $pwmSignalPpty_s  .= "\n};";
                } # end of if ($signalIDs_ph->{'Maximum_PwmSignalIDs'} > 0)
                # Check whether we have Cdrv signals
                if ($signalIDs_ph->{'Maximum_CdrvSignalIDs'} > 0)
                {
                    my $cdrvsigconf_ph = $config_ph->{$postBuildConfig_ph}->{'rba_IoExtCj950_CdrvSignals'};
                    $cdrvSignalPpty_s .= "\nstatic const rba_IoExtCj950_CdrvPpty_tst rba_IoExtCj950_ConfigSet"
                                        .$postBuildPBCfgID_s."_CdrvPpty_ast[RBA_IOEXTCJ950_MAXCDRV_SIGNALS] = ";
                    $cdrvSignalPpty_s .= "\n{\n";
                    #loop around the CDRV Signals in ascending order of the Signal-IDs.
                    # Hint : This is to confirm that the order is same as the order in SignalIDs.
                    foreach my $nameCdrvSignal_s (sort(keys(%{$cdrvSignalIDs_ph})))
                    {
                        my $found = 0;
                        foreach  my $cdrvsignalsconf_s (sort(keys (%{$cdrvsigconf_ph})))
                        {
                            if ($nameCdrvSignal_s eq $cdrvsignalsconf_s)
                            {
                                my $connector_s= $cdrvsigconf_ph->{$cdrvsignalsconf_s}->{'Connector'}->[0];
                                my $powerStgNum_s = GetPowerStageNum ($connector_s);
                                my $chipNum_s = GetChipNum ($connector_s);
                                $signalConfig_s.="/* ---------------------- $cdrvsignalsconf_s -------------------*/\n";
                                $signalConfig_s.="    {\n";
                                # Calculate parallel power stage info
                                my $parallelVal_s = 0;
                                foreach my $sigConnector_s (@{$cdrvsigconf_ph->{$cdrvsignalsconf_s}->{'Connector'}})
                                {
                                    my $Shftidx_s = GetPowerStageNum ($sigConnector_s);
                                    $parallelVal_s |= (1<< ($Shftidx_s - 1));
                                }
                                $signalConfig_s.= "        ".sprintf("%d",$parallelVal_s).",\n";
                                 # Get the power stage info
                                my $powerStageNumber_ph = $config_ph->{$postBuildConfig_ph}
                                                                     {'PowerstageSpecific'}{$chipNum_s}{$powerStgNum_s};
                                # dummy Active time
                                $signalConfig_s.="        ".'0x00'.",\n";
                                # dummy Idle time
                                $signalConfig_s.="        ".'0x00'.",\n";
                                $signalConfig_s.="        0xFFFF, /*dummy signal id for cdrv signal    */ \n";
                                $signalConfig_s.="        "."RBA_IOEXTLIB_UNDEFINED_SIGNAL,"."\n";
                                # update power stage number, chip number
                                $signalConfig_s.= "        ".sprintf("%u",$chipNum_s).",\n";
                                $signalConfig_s.= "        ".sprintf("%u",$powerStgNum_s).",\n";
                                #Polarity
                                $signalConfig_s.="        "."RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/"."\n";

                                if($cdrvsigconf_ph->{$cdrvsignalsconf_s}{'OpenLoadDiagnosis'} eq 'Enabled')
                                {
                                    $signalConfig_s.="        FALSE      /* Ol diagnosis current is enabled */\n";
                                }
                                else
                                {
                                    $signalConfig_s.="        TRUE       /* Ol diagnosis current is disabled */ \n";
                                }


                                $signalConfig_s.= "    "."},\n";
                                $found = 1;
                                my $callBack_s   = $cdrvsigconf_ph->{$cdrvsignalsconf_s}->{'CallBackFunction'};
                                $cdrvSignalPpty_s .= "    {\n";
                                if (defined ($callBack_s))
                                {
                                    $cdrvSignalPpty_s .= "        &$callBack_s \n";
                                }
                                else
                                {
                                    $cdrvSignalPpty_s .= "        NULL_PTR \n";
                                }
                                $cdrvSignalPpty_s .= "    },\n"
                            }
                        }
                        #if signal from a different data set then stub the instance of the structure with zeros
                        if ($found == 0)
                        {
                            $signalConfig_s.="\n /* Unconfigured signal in Given DataSet*/\n";
                            $signalConfig_s.="    {\n";
                            $signalConfig_s.="        RBA_IOEXTCJ950_SIG_NO_CFG,\n";
                            $signalConfig_s.="    },\n";

                            $cdrvSignalPpty_s .= "    {\n";
                            $cdrvSignalPpty_s .= "        NULL_PTR,\n";
                            $cdrvSignalPpty_s .= "    },\n"
                        }
                        $found=0;
                    } # end of foreach my $nameCdrvSignal_s (sort(keys(%{$cdrvSignalIDs_ph})))
                    $cdrvSignalPpty_s  .= "\n};";
                } # end of if ($signalIDs_ph->{'Maximum_CdrvSignalIDs'} > 0)

                $signalConfig_s      .="\n"."};\n";
            } # end of foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
        }# end of if ($signalIDs_ph->{'Maximum_SignalIDs'} > 0)
    }
    my %deviceData_h = ();
    $deviceData_h{header4extLib}    = "rba_IoExtCj950.h";
    $deviceData_h{deviceDioIfDescr} = "rba_IoExtCj950_DioInterface_cst";
    return ($signalConfig_s,$dioSignalPpty_s,$pwmSignalPpty_s,$cdrvSignalPpty_s);
}
#----------------------------------------------------------------------------------------------------------------------
# GeneratePvmtSignalStructure: To Generate pvmt config structure
#
# Parameters:
# $_[0]: Hash containing the configuration set
# $_[1]: Hash containing the Signal Ids
# Returns post build pvmt signal definition
#-----------------------------------------------------------------------------------------------------------------------
sub GeneratePvmtSignalStructure
{
    my $config_ph  = $_[0];
    my $signalIDs_ph = $_[1];
    my $pvmtSignalIDs_ph               = $signalIDs_ph->{'pvmtSignalIDs'};
    my $pvmtSignalConfig_s = "";
    # Check if configuration set exists
    if (defined ($config_ph))
    {
        # check whether we have pvmt signal
        if ($signalIDs_ph->{'Maximum_PvmtSignalIDs'} > 0)
        {
            #loop around the parameters of the dataset
            foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
            {
                my $postBuildPBCfgID_s = GetPostBuildConfigSetID( 'Generating PBcfgC', $postBuildConfig_ph);
                # Generate Pvmt signal config structure
                $pvmtSignalConfig_s .= "// Pvmt signal Configuration values for the $postBuildConfig_ph set \n";
                $pvmtSignalConfig_s.= "static const rba_IoExtCj950_PvmtSignal_tst rba_IoExtCj950_ConfigSet"
                            .$postBuildPBCfgID_s."_PvmtCfg_cast[RBA_IOEXTCJ950_MAXPVMT_SIGNALS]"."="."\n";
                $pvmtSignalConfig_s.= "{\n";
                my $pvmtsigconf_ph = $config_ph->{$postBuildConfig_ph}->{'rba_IoExtCj950_PvmtSignals'};
                #loop around the PVMT Signals in ascending order of the Signal-IDs.
                foreach my $namePvmtSignal_s (sort(keys(%{$signalIDs_ph->{pvmtSignalIDs}})))
                {
                    my $found = 0;
                    foreach  my $pvmtsignalsconf_s (sort(keys (%{$pvmtsigconf_ph})))
                    {
                        if ($namePvmtSignal_s eq $pvmtsignalsconf_s)
                        {
                            my $connector_s= $pvmtsigconf_ph->{$pvmtsignalsconf_s}->{'Connector'};
                            my $chipNum_s = GetPvmtChipNum ($connector_s);
                            $pvmtSignalConfig_s.="/* ---------------------- $pvmtsignalsconf_s -------------------*/\n";
                            $pvmtSignalConfig_s.="    {\n";
                            $pvmtSignalConfig_s.= "        ".sprintf("%u",$chipNum_s)."\n";
                            $pvmtSignalConfig_s.= "    },\n";
                            $found = 1;

                        } # end of if ($namePvmtSignal_s eq $pvmtsignalsconf_s)

                    } # end of foreach  my $pvmtsignalsconf_s (sort(keys (%{$pvmtsigconf_ph})))
                    #if signal from a different data set then stub the instance of the structure with 0xff
                    if ($found == 0)
                    {
                        $pvmtSignalConfig_s.="\n /* Unconfigured signal in Given DataSet*/\n";
                        $pvmtSignalConfig_s.="    {\n";
                        $pvmtSignalConfig_s.="        0xFF,\n";
                        $pvmtSignalConfig_s.= "    },\n";
                    }

                } # end of foreach my $nameDioSignal_s (sort(keys(%{$signalIDs_ph->{pvmtSignalIDs}})))
                $pvmtSignalConfig_s      .="\n"."};\n";
            } # end of foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
        } # end of if ($signalIDs_ph->{'Maximum_PvmtSignalIDs'} > 0)
    } # end of if (defined ($config_ph))
    return $pvmtSignalConfig_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateExtLibDeviceIdStructure: To Generate ExtLib device index structure
#
# Parameters:
# $_[0]: Hash containing the configuration set
# Returns post build ExtLib device index structure definition
#-----------------------------------------------------------------------------------------------------------------------
sub GenerateExtLibDeviceIdStructure
{
    my $config_ph  = $_[0];
    my $extLibDeviceStructure_s = "";
    # Check if configuration set exists
    if (defined ($config_ph))
    {
        #loop around the parameters of the dataset
        foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
        {
            my $postBuildPBCfgID_s = GetPostBuildConfigSetID( 'Generating PBcfgC', $postBuildConfig_ph);
            my $postBldPBCfgID_s = uc $postBuildPBCfgID_s;
            # Generate ExtLib device Id structure
            $extLibDeviceStructure_s .= "// Ext Lib device index for the $postBuildConfig_ph set \n";
            $extLibDeviceStructure_s.= "static const rba_IoExtCj950_ExtLibDevId_tst rba_IoExtCj950_CfgSet"
                      .$postBuildPBCfgID_s."_ExtLibDevIdx_cast[RBA_IOEXTCJ950".$postBldPBCfgID_s."_NUM_DEV] = \n";
            $extLibDeviceStructure_s.= "{\n";
            my $deviceConfiguration_ph = $config_ph->{$postBuildConfig_ph}{'DeviceSpecific'};
            foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
            {
                if(defined $deviceConfiguration_ph->{$deviceNumber_s}{'PushToExtlib'})
                {
                   if($deviceConfiguration_ph->{$deviceNumber_s}{'PushToExtlib'} eq 'Yes')
                   {
                        $extLibDeviceStructure_s.= "    {\n";
                        $extLibDeviceStructure_s.= "        rba_IoExtLib_Cj950__DEV_".$deviceNumber_s."\n";
                        $extLibDeviceStructure_s.= "    },\n";
                   }
                   else
                   {
                        $extLibDeviceStructure_s.= "    {\n";
                        $extLibDeviceStructure_s.= "        RBA_IOEXTCJ950_NO_TSTDFLG_SIGNAL\n";
                        $extLibDeviceStructure_s.= "    },\n";
                   }
                }
                else
                {
                   $extLibDeviceStructure_s.= "    {\n";
                   $extLibDeviceStructure_s.= "        RBA_IOEXTCJ950_NO_TSTDFLG_SIGNAL\n";
                   $extLibDeviceStructure_s.= "    },\n";
                }
            } # end of foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
            $extLibDeviceStructure_s.= "};\n";
        } # end of foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
    } # end of if (defined ($config_ph))
    return $extLibDeviceStructure_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateConfigInitValueStruct: To Genereate the init values for the configuration register
#
# Parameters:
# $_[0]: Hash containing the configuration set
# $_[1]: Hash containing the number of chips configured in data sets
#
# Returns
# string containg the structure definition of the Init valus of the msc register
#-----------------------------------------------------------------------------------------------------------------------
sub GenerateConfigInitValueStruct
{
    my $config_ph  = $_[0];
    my $regValIni_s = "";
    if (defined ($config_ph))
    {
        #loop around the each configuration set
        foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
        {
            my $postBuildPBCfgID_s = GetPostBuildConfigSetID( 'Generating PBcfgC', $postBuildConfig_ph);
            my $postBldPBCfgID_s = uc $postBuildPBCfgID_s;
            # Get the total devices configured in this configuration set
            $regValIni_s .= "// The Configuration values for the $postBuildConfig_ph set \n";
            $regValIni_s .= "static const rba_IoExtCj950_ConfigReg_tst rba_IoExtCj950_ConfigSet".$postBuildPBCfgID_s.
                                         "_Config_cast[RBA_IOEXTCJ950".$postBldPBCfgID_s."_NUM_DEV] = \n";
            $regValIni_s .= "{\n";
            my $deviceConfiguration_ph = $config_ph->{$postBuildConfig_ph}{'DeviceSpecific'};
            foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
            {
                my $configReg1 = 0xFF;
                my $configReg2 = 0xFF;
                # open load diagnosis of OUT11 to OUT18 is enabled
                my $configReg3 = 0x7F;
                my $configReg4 = 0xF7;
                # OUT15 and OUT16 open load diagnosis current is enabled and OUT1516 are switched OFF
                my $configRegOUT1516 = 0xDD;
                my $keepStatOUT1516 = $configRegOUT1516;
                my $bitMaskOut15Ctrl = 0xFC;
                my $bitMaskOut16Ctrl = 0xCF;

                # MSC upstream divider (Bit2,3 of CONFIG_REG4)
                $configReg4 &= 0xF3;
                $configReg4 |= GenerateMSCUpstreamFreq($deviceConfiguration_ph->{$deviceNumber_s}
                                                                                {'MscUpStreamDivider'});
                # ABE impact configuration
                # Mask ABE impact (Bit 4 CONFIG_REG4)
                $configReg4 &= 0xEF;
                $configReg4 |= GenerateAbeImpactvalue($deviceConfiguration_ph->{$deviceNumber_s}{'AbeImpact'});
                # DelayIn configuration (Bit 0,1 of CONFIG_REG4)
                $configReg4 &= 0xFC;
                $configReg4 |= GenerateDelayInValue($deviceConfiguration_ph->{$deviceNumber_s}{'DelayIn'});
                # DelayIn glitch filter time configuration (Bit 6 of CONFIG_REG3)
                $configReg3 &= 0xBF;
                $configReg3 |= GenerateDelayInGlitchFilterValue($deviceConfiguration_ph->{$deviceNumber_s}
                                                                {'DelayInGlitchFilterTime'});
                # Extended SCB diagnosis (Bit 7 of CONFIG_REG3)
                $configReg3 &= 0x7F;
                if($deviceConfiguration_ph->{$deviceNumber_s}{'ExtScbDiag'} eq 'Enabled')
                {
                    $configReg3 |= 0x80;
                }
                my $Out15DelayResetEnabled_s = $deviceConfiguration_ph->{$deviceNumber_s}{'Out15DelayResetEnabled'};
                my $Out16DelayResetEnabled_s = $deviceConfiguration_ph->{$deviceNumber_s}{'Out16DelayResetEnabled'};
                # Generate the init values for power stage configuration
                if(defined ($config_ph->{$postBuildConfig_ph}{'PowerstageSpecific'}{$deviceNumber_s}))
                {
                    my $powerStageSpecific_ph = $config_ph->{$postBuildConfig_ph}{'PowerstageSpecific'}
                                                                               {$deviceNumber_s};
                    foreach my $powerStageNumber_s (sort(keys(%{$powerStageSpecific_ph})))
                    {
                        my $powerStageNumber_ph = $powerStageSpecific_ph->{$powerStageNumber_s};
                        my $ShiftIdx_s;
                        # check for outProtectStrategy configuration
                        if (defined $powerStageNumber_ph->{'OutProtectStrategy'})
                        {
                            # For the power stages 1 to 8 (CONFIG_REG1)
                            if(($powerStageNumber_s > 0) && ($powerStageNumber_s < 9))
                            {
                                my $ShiftIdx_s = $powerStageNumber_s - 1;
                                if($powerStageNumber_ph->{'OutProtectStrategy'} eq 'SwitchOff')
                                {
                                  $configReg1 = $configReg1 | (1 << $ShiftIdx_s);
                                }
                                else
                                {
                                    $configReg1 = $configReg1 & ~(1 << $ShiftIdx_s);
                                }

                            }
                            # For the power stages 9 to 14 (CONFIG_REG2)
                            elsif (($powerStageNumber_s >= 9) && ($powerStageNumber_s <= 14))
                            {
                                my $ShiftIdx_s = $powerStageNumber_s - 9;
                                if($powerStageNumber_ph->{'OutProtectStrategy'} eq 'SwitchOff')
                                {
                                    $configReg2 = $configReg2 | (1 << $ShiftIdx_s);
                                }
                                else
                                {
                                    $configReg2 = $configReg2 & ~(1 << $ShiftIdx_s);
                                }
                            }
                            # For the power stages 17 to 18 (CONFIG_REG2)
                            elsif (($powerStageNumber_s >= 17) && ($powerStageNumber_s <= 18))
                            {
                                my $ShiftIdx_s = $powerStageNumber_s - 11;
                                if($powerStageNumber_ph->{'OutProtectStrategy'} eq 'SwitchOff')
                                {
                                    $configReg2 = $configReg2 | (1 << $ShiftIdx_s);
                                }
                                else
                                {
                                    $configReg2 = $configReg2 & ~(1 << $ShiftIdx_s);
                                }
                            }
                            # For the power stages 15,16
                            elsif (($powerStageNumber_s == 15) || ($powerStageNumber_s == 16))
                            {
                                if($powerStageNumber_s == 15)
                                {
                                    if($powerStageNumber_ph->{'OutProtectStrategy'} eq 'SwitchOff')
                                    {
                                        $configRegOUT1516 = $configRegOUT1516 | 0x08;
                                        $keepStatOUT1516 = $keepStatOUT1516 | 0x08;
                                    }
                                    else
                                    {
                                         $configRegOUT1516 = $configRegOUT1516 & ~(0x08);
                                         $keepStatOUT1516 = $keepStatOUT1516 & ~(0x08);
                                    }
                                }
                                else
                                {
                                    if($powerStageNumber_ph->{'OutProtectStrategy'} eq 'SwitchOff')
                                    {
                                        $configRegOUT1516 = $configRegOUT1516 | 0x80;
                                        $keepStatOUT1516 = $keepStatOUT1516 | 0x80;
                                    }
                                    else
                                    {
                                        $configRegOUT1516 = $configRegOUT1516 & ~(0x80);
                                        $keepStatOUT1516 = $keepStatOUT1516 & ~(0x80);
                                    }
                                }
                            }
                        }

                        # Check for OutDiagCurrent Configuration
                        if(defined $powerStageNumber_ph->{'OutDiagnosisCurrent'})
                        {
                            if($powerStageNumber_ph->{'OutDiagnosisCurrent'} eq 'false')
                            {
                                # Check if Stage Level Configuration Param is set and is matching
                                if(defined $powerStageNumber_ph->{'OpenLoadDiagnosis'})
                                {
                                    if($powerStageNumber_ph->{'OpenLoadDiagnosis'} eq 'Enabled')
                                    {
                                        conf_process::Exit("# ERROR rba_IoExtCj950 :  Configuration Mismatch!      \n"
                                                ."# Powerstage CJ950_".$deviceNumber_s."_".$powerStageNumber_s.   "\n"
                                                ."# has open load diagnosis current enabled at stage level. But    \n"
                                                ."# the ".$powerStageNumber_ph->{'TypeOfSignal'}." signal          \n"
                                                ."# '".$powerStageNumber_ph->{'SignalName'}."', to which           \n"
                                                ."# this powerstage is connected, has open load diagnosis current  \n"
                                                ."# disabled.                                                      \n"
                                                ."# Configurations should match at both signal and stage level     \n"
                                                ."#                                                                \n"
                                                ."# Currently Parsing:                                             \n"
                                                ."# Config Set: ".$postBuildPBCfgID_s);
                                    }
                                }
                                # For Powerstages 11 to 14
                                if(($powerStageNumber_s >= 11) && ($powerStageNumber_s <= 14))
                                {
                                     my $ShiftIdx_s = $powerStageNumber_s - 11;
                                     $configReg3 &= ~(1 << $ShiftIdx_s);
                                }
                                # For Powerstages 17 and 18
                                elsif(($powerStageNumber_s == 17) || ($powerStageNumber_s == 18))
                                {
                                     my $ShiftIdx_s = $powerStageNumber_s - 13;
                                     $configReg3 &= ~(1 << $ShiftIdx_s);
                                }
                                # For powerstages 15 and 16
                                elsif(($powerStageNumber_s == 15) || ($powerStageNumber_s == 16))
                                {
                                    if($powerStageNumber_s == 15)
                                    {
                                        $configRegOUT1516 &= ~(0x04);
                                        $keepStatOUT1516 &= ~(0x04);
                                    }
                                    else
                                    {
                                        $configRegOUT1516 &= ~(0x40);
                                        $keepStatOUT1516 &= ~(0x40);
                                    }
                                }
                                # For all other invalid Powerstages
                                else
                                {
                                    conf_process::Exit("# ERROR rba_IoExtCj950 :  Invalid Powerstage!           \n"
                                                ."# Powerstage ". $powerStageNumber_s ." is either not a valid  \n"
                                                ."powerstage or cannot be disabled for output diagnostic current\n");
                                }

                                # Updating OpenLoadDiagnosis Tag for Signal corresponding to this stage if not defined
                                # at the stage level.
                                unless(defined $powerStageNumber_ph->{'OpenLoadDiagnosis'})
                                {
                                    my $signalName_s = $powerStageNumber_ph->{'SignalName'};
                                    my $signalType_s = $powerStageNumber_ph->{'TypeOfSignal'};
                                    if($signalType_s eq 'DIO_USED')
                                    {
                                        $config_ph->{$postBuildConfig_ph}{'rba_IoExtCj950_DioSignals'}
                                                                    {$signalName_s}{'OpenLoadDiagnosis'} = 'Disabled';
                                    }
                                    elsif($signalType_s eq 'PWM_USED')
                                    {
                                        $config_ph->{$postBuildConfig_ph}{'rba_IoExtCj950_PwmSignals'}
                                                                     {$signalName_s}{'OpenLoadDiagnosis'} = 'Disabled';
                                    }
                                    elsif($signalType_s eq 'CDRV_USED')
                                    {
                                        $config_ph->{$postBuildConfig_ph}{'rba_IoExtCj950_CdrvSignals'}
                                                                     {$signalName_s}{'OpenLoadDiagnosis'} = 'Disabled';
                                    }
                                }
                            }
                            # Check if Stage Level Configuration Param is set and is matching
                            else
                            {
                                if(defined $powerStageNumber_ph->{'OpenLoadDiagnosis'})
                                {
                                    if($powerStageNumber_ph->{'OpenLoadDiagnosis'} eq 'Disabled')
                                    {
                                        conf_process::Exit("# ERROR rba_IoExtCj950 :  Configuration Mismatch!      \n"
                                               ."# Powerstage CJ950_".$deviceNumber_s."_".$powerStageNumber_s.    "\n"
                                               ."# has open load diagnosis current disabled at stage level. But    \n"
                                               ."# the the".$powerStageNumber_ph->{'TypeOfSignal'}." signal        \n"
                                               ."# '".$powerStageNumber_ph->{'SignalName'}."', to which \n"
                                               ."# this powerstage is connected, has open load diagnosis current   \n"
                                               ."# enabled.                                                        \n"
                                               ."# Configurations should match at both signal and stage level      \n"
                                               ."#                                                                 \n"
                                               ."# Currently Parsing:                                              \n"
                                               ."# Config Set: ".$postBuildPBCfgID_s);
                                    }
                                }
                            }
                        }

                        # Generate the init values for OUT1516
                        if(($powerStageNumber_s == 15) || ($powerStageNumber_s == 16))
                        {
                            my $initState_s   = GetInitState($powerStageNumber_ph->{'InitState'});
                            # If the init state is Idle
                            if($initState_s eq '1')
                            {
                                if($powerStageNumber_s == 15)
                                {
                                    # Mask OUT15 ctrl bits (Bit0,1 of CONFIG_OUT1516)
                                    $configRegOUT1516 &= $bitMaskOut15Ctrl;
                                    $keepStatOUT1516 &= $bitMaskOut15Ctrl;
                                    if($Out15DelayResetEnabled_s eq 'Yes')
                                    {
                                        # enable the keep state feature
                                        $keepStatOUT1516 |= 0x03;
                                        # Switch OFF Out15 (Bit1,0 = 01)
                                        $configRegOUT1516 |= 0x01;
                                    }
                                    else
                                    {
                                        #Delayed reset is not enabled so disable the keep state
                                        # Switch OFF Out15 (Bit1,0 = 01)
                                        $keepStatOUT1516 |= 0x01;
                                        # Switch OFF Out15 (Bit1,0 = 01)
                                        $configRegOUT1516 |= 0x01;
                                    }
                                }
                                elsif($powerStageNumber_s == 16)
                                {
                                    # Mask OUT16 ctrl bits (Bit5,4 of CONFIG_OUT1516)
                                    $configRegOUT1516 &= $bitMaskOut16Ctrl;
                                    $keepStatOUT1516 &= $bitMaskOut16Ctrl;
                                    if($Out16DelayResetEnabled_s eq 'Yes')
                                    {
                                        # enable the keep state feature
                                        $keepStatOUT1516 |= 0x30;
                                        # Switch OFF Out16 (Bit5,4 = 01)
                                        $configRegOUT1516 |= 0x10;
                                    }
                                    else
                                    {
                                        #Delayed reset is not enabled so disable the keep state
                                        # Switch OFF Out16 (Bit5,4 = 01)
                                        $keepStatOUT1516 |= 0x10;
                                        # Switch OFF Out16 (Bit5,4 = 01)
                                        $configRegOUT1516 |= 0x10;
                                    }
                                }
                            }
                            # If init sate is active
                            else
                            {
                                if($powerStageNumber_s == 15)
                                {
                                    # Mask OUT15 ctrl bits (Bit0,1 of CONFIG_OUT1516)
                                    $configRegOUT1516 &= $bitMaskOut15Ctrl;
                                    $keepStatOUT1516 &= $bitMaskOut15Ctrl;
                                    if($Out15DelayResetEnabled_s eq 'Yes')
                                    {
                                        # enable the keep state feature
                                        $keepStatOUT1516 |= 0x03;
                                        # Switch ON with reset timer (Bit1,0 = 10)
                                        $configRegOUT1516 |= 0x02;
                                    }
                                    else
                                    {
                                        #Delayed reset is not enabled so disable the keep state
                                        # Switch ON, No delay
                                        $keepStatOUT1516 |= 0x00;
                                        # Switch ON Out15 No delay (Bit1,0 = 00)
                                        $configRegOUT1516 |= 0x00;
                                    }
                                }
                                elsif($powerStageNumber_s == 16)
                                {
                                    # Mask OUT15 ctrl bits (Bit4,5 of CONFIG_OUT1516)
                                    $configRegOUT1516 &= $bitMaskOut16Ctrl;
                                    $keepStatOUT1516 &= $bitMaskOut16Ctrl;
                                    if($Out16DelayResetEnabled_s eq 'Yes')
                                    {
                                        # enable the keep state feature
                                        $keepStatOUT1516 |= 0x30;
                                        # Switch ON with reset timer (Bit5,4 = 10)
                                        $configRegOUT1516 |= 0x20;
                                    }
                                    else
                                    {
                                        #Delayed reset is not enabled so disable the keep state
                                        # Switch ON, No delay
                                        $keepStatOUT1516 |= 0x00;
                                        # Switch OFF Out16 (Bit5,4 = 00)
                                        $configRegOUT1516 |= 0x00;
                                    }
                                }
                            }
                        }
                        # Generate init values for open load diagnosis current configuration
                        # open load diagnosis current can be configured only for PS 11..18
                        unless(defined $powerStageNumber_ph -> {'OutDiagnosisCurrent'})
                        {
                            if($powerStageNumber_s >= 11 && $powerStageNumber_s <=18)
                            {
                                # Check if open load diagnosis current is configured
                                if (defined $powerStageNumber_ph->{'OpenLoadDiagnosis'})
                                {
                                    if($powerStageNumber_s >= 11 && $powerStageNumber_s <= 14)
                                    {
                                        my $ShiftIdx_s = $powerStageNumber_s - 11;
                                        if($powerStageNumber_ph->{'OpenLoadDiagnosis'} eq 'Enabled')
                                        {
                                            $configReg3 = $configReg3 | (1 << $ShiftIdx_s);
                                        }
                                        else
                                        {
                                            $configReg3 = $configReg3 & ~(1 << $ShiftIdx_s);
                                        }
                                    }
                                    # For the power stage 15,16

                                    elsif($powerStageNumber_s == 15 || $powerStageNumber_s == 16)
                                    {
                                        if($powerStageNumber_s == 15)
                                        {
                                            # Bit 2 OUT1516 Reg
                                            if($powerStageNumber_ph->{'OpenLoadDiagnosis'} eq 'Enabled')
                                            {
                                                $configRegOUT1516 |= 0x04;
                                                $keepStatOUT1516 |= 0x04;
                                            }
                                            else
                                            {
                                                $configRegOUT1516 &= ~0x04;
                                                $keepStatOUT1516 &= ~0x04;
                                            }
                                        }
                                        else
                                        {
                                            # Bit 6 OUT1516 Reg
                                            if($powerStageNumber_ph->{'OpenLoadDiagnosis'} eq 'Enabled')
                                            {
                                                $configRegOUT1516 |= 0x40;
                                                $keepStatOUT1516 |= 0x40;
                                            }
                                            else
                                            {
                                                $configRegOUT1516 &= ~0x40;
                                                $keepStatOUT1516 &= ~0x40;
                                            }
                                        }
                                    }
                                    # For the power stage 17,18
                                    elsif($powerStageNumber_s == 17 || $powerStageNumber_s == 18)
                                    {
                                        my $ShiftIdx_s = $powerStageNumber_s - 13;
                                        if($powerStageNumber_ph->{'OpenLoadDiagnosis'} eq 'Enabled')
                                        {
                                            $configReg3 = $configReg3 | (1 << $ShiftIdx_s);
                                        }
                                        else
                                        {
                                            $configReg3 = $configReg3 & ~(1 << $ShiftIdx_s);
                                        }
                                    }
                                } # end of if (defined $powerStageNumber_ph->{'OpenLoadDiagnosis'})
                            } # end of if($powerStageNumber_s >= 11 && $powerStageNumber_s <=18)
                        } # end of unless(defined $powerStageNumber_ph -> {'OutDiagnosisCurrent'})
                    } # end of foreach my $powerStageNumber_s (sort(keys(%{$powerStageSpecific_ph})))
                }# end of if(defined ($config_ph->{$postBuildConfig_ph}{'PowerstageSpecific'}{$deviceNumber_s}))
                $regValIni_s .= "    {\n";
                $regValIni_s .= "        ".$configReg1.",           //Initialization values for configreg1\n";
                $regValIni_s .= "        ".$configReg2.",           //Initialization values for configreg2\n";
                $regValIni_s .= "        ".$configReg3.",           //Initialization values for configreg3\n";
                $regValIni_s .= "        ".$configReg4.",           //Initialization values for configreg4\n";
                $regValIni_s .= "        ".$configRegOUT1516.",         //Initialization values for OUT1516\n";
                $regValIni_s .= "        ".$keepStatOUT1516."          //Keep state values for OUT1516\n";
                $regValIni_s .= "    },\n";
            } # end of foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
            $regValIni_s .= "};\n";
        } # end of foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
    }
    return $regValIni_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GeneratePostBuildStructure: Generate post build structure
#
# Parameters:
# $_[0]: Hash containing the configuration set
# $_[1]: Hash containing the signal Id info
# $_[2]: Hash containing the number of chips configured in data sets
#
# Returns
# Post build struct declaration
#-----------------------------------------------------------------------------------------------------------------------
sub GeneratePostBuildStructure
{
    my $config_ph  = $_[0];
    my $signalIDs_ph = $_[1];
    my $numChips_ph = $_[2];
    my $postBuildStruct_s;
    my $codeDataSets_s;
    my $codeIndexDataSet_s   = "// Post-build data set index\n";
    if (defined ($config_ph))
    {
        # Prepare Data set index list
        $codeDataSets_s .=
        "const rba_IoExtCj950_PbConfig_tst rba_IoExtCj950_ConfigSets_acst[RBA_IOEXTCJ950_NUM_DATASETS] = \n" . "{\n";
        # Prepare Data set index list
        my $numberIndexDataSet_s = 0;
        foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
        {
            my $postBuildPBCfgID_s = GetPostBuildConfigSetID( 'Generating PBcfgC', $postBuildConfig_ph);
            my $numChips_s = $numChips_ph->{$postBuildConfig_ph};
            $codeDataSets_s.= "    {\n";
            $codeDataSets_s.= "        rba_IoExtCj950_ConfigSet".$postBuildPBCfgID_s."_Config_cast,"."\n";
            # Check if we have signal configuration
            if ($signalIDs_ph->{'Maximum_SignalIDs'} > 0)
            {
                $codeDataSets_s.= "        "."rba_IoExtCj950_ConfigSet".$postBuildPBCfgID_s."_SignalCfg_cast,"."\n";
                if ($signalIDs_ph->{'Maximum_DioSignalIDs'} > 0 )
                {
                    $codeDataSets_s.= "        "."rba_IoExtCj950_ConfigSet".$postBuildPBCfgID_s."_DioPpty_ast,"."\n";
                }
                else
                {
                    $codeDataSets_s.= "        "."NULL_PTR,"."\n";
                }
                if ( $signalIDs_ph->{'Maximum_PwmSignalIDs'} > 0)
                {
                    $codeDataSets_s.= "        "."rba_IoExtCj950_ConfigSet".$postBuildPBCfgID_s."_PwmPpty_ast,"."\n";
                }
                else
                {
                    $codeDataSets_s.= "        "."NULL_PTR,"."\n";
                }
                if ($signalIDs_ph->{'Maximum_CdrvSignalIDs'} > 0 )
                {
                    $codeDataSets_s.= "        "."rba_IoExtCj950_ConfigSet".$postBuildPBCfgID_s."_CdrvPpty_ast,"."\n";
                }
                else
                {
                    $codeDataSets_s.= "        "."NULL_PTR,"."\n";
                }
            }
            else
            {
                $codeDataSets_s.= "        "."NULL_PTR,"."\n";
                $codeDataSets_s.= "        "."NULL_PTR,"."\n";
                $codeDataSets_s.= "        "."NULL_PTR,"."\n";
                $codeDataSets_s.= "        "."NULL_PTR,"."\n";
            }# end of if ($signalIDs_ph->{'Maximum_SignalIDs'} > 0)
            if ($signalIDs_ph->{'Maximum_PvmtSignalIDs'} > 0 )
            {
                $codeDataSets_s.= "        "."rba_IoExtCj950_ConfigSet".$postBuildPBCfgID_s."_PvmtCfg_cast,"."\n";
            }
            else
            {
                $codeDataSets_s.= "        "."NULL_PTR,"."\n";
            }
            $codeDataSets_s.= "        "."rba_IoExtCj950_CfgSet".$postBuildPBCfgID_s."_ExtLibDevIdx_cast,"."\n";
            $codeDataSets_s.= "        "."rba_IoExtLibConf_rba_IoExtLibTimer_CJ950,\n";
            $codeDataSets_s.= "        $numChips_s\n";
            $codeDataSets_s.= "    },"."\n\n";
            $codeIndexDataSet_s .= "const uint32 " . $postBuildConfig_ph . " = " . $numberIndexDataSet_s . ";\n";
            $numberIndexDataSet_s++;
        } # end of foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
        $codeDataSets_s.= "};"."\n";
    } # end of if (defined ($config_ph))
    return $codeDataSets_s,$codeIndexDataSet_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
# Return Value :
# %result_h : Hash containing the values configured for the DIO, PWM, Diag,Pvmt,VersionInfo Api's
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;
    # Get general information from ECUC values
    my $general_ph = $ecuc_ph->{'rba_IoExtCj950_General'};
    if (!defined( $general_ph))
    {
        conf_process::Exit( "ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
    }
    # Validate and store the development error detection switch
    my $devErrorDetect_ph = $general_ph->{'rba_IoExtCj950_DevErrorDetect'};
    if (!defined($devErrorDetect_ph))
    {
        conf_process::Exit( "ERROR ($nameAction_s): No development error detection setting found!");
    }
    $result_h{'rba_IoExtCj950_DevErrorDetect'} = conf_process::GetBoolean( $devErrorDetect_ph->{'content'} );

    # Validate and store the version info API switch
    my $versionInfoApi_ph = $general_ph->{'rba_IoExtCj950_VersionInfoApi'};
    if (!defined( $versionInfoApi_ph))
    {
        conf_process::Exit( "ERROR ($nameAction_s): No version info API setting found!");
    }
    $result_h{'rba_IoExtCj950_VersionInfoApi'} = conf_process::GetBoolean( $versionInfoApi_ph->{'content'} );

    # Validate and store the Diagnosis API switch
    my $diagApi_ph = $general_ph->{'rba_IoExtCj950_DiagApi'};
    if (!defined( $diagApi_ph))
    {
        conf_process::Exit( "ERROR ($nameAction_s): No Diag API setting found!");
    }
    $result_h{'rba_IoExtCj950_DiagApi'} = conf_process::GetBoolean( $diagApi_ph->{'content'} );
    # Validate and store the Dio API switch
    my $dioApi_ph = $general_ph->{'rba_IoExtCj950_DioApi'};
    if (!defined( $dioApi_ph))
    {
        conf_process::Exit( "ERROR ($nameAction_s): No Dio API setting found!");
    }
    $result_h{'rba_IoExtCj950_DioApi'} = conf_process::GetBoolean( $dioApi_ph->{'content'} );
    # Validate and store the Pwm API switch
    my $pwmApi_ph = $general_ph->{'rba_IoExtCj950_PwmApi'};
    if (!defined( $pwmApi_ph))
    {
        conf_process::Exit( "ERROR ($nameAction_s): No Pwm API setting found!");
    }
    $result_h{'rba_IoExtCj950_PwmApi'} = conf_process::GetBoolean( $pwmApi_ph->{'content'} );
    # Validate the Stm API switch
    my $stmApi_ph = $general_ph->{'rba_IoExtCj950_StmApi'};
    if (!defined( $stmApi_ph))
    {
        conf_process::Exit( "ERROR ($nameAction_s): No Stm API setting found!");
    }
    $result_h{'rba_IoExtCj950_StmApi'} = conf_process::GetBoolean( $stmApi_ph->{'content'} );
    # Validate and store the Pvmt API switch
    my $pvmtApi_ph = $general_ph->{'rba_IoExtCj950_PvmtApi'};
    if ( !defined($pvmtApi_ph) )
    {
        conf_process::Exit( "ERROR ($nameAction_s): No Pvmt API setting found!");

    }
    $result_h{'rba_IoExtCj950_PvmtApi'} = conf_process::GetBoolean( $pvmtApi_ph->{'content'} );

    return %result_h;

}
#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
# Returns:
# - Hash containing all configured signals
# - Hash containing the signal IDs for the PVMT signals
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    # Pointer to device configuration array
    my $deviceConfiguration_pa;
    # Hash to hold the Number of chips configured in each configuration set.
    my %numDeviceConfigured_h;
    # Hash to hold the configuration
    my %configResult_h;
    # Array to hold the cdrv signal array
    my @cdrvSigCollect_a;
    # Array to hold the dio signals
    my @dioSigCollect_a;
    # Array to hold the configured Pvmt signals.
    my @pvmtSigCollect_a;
    # Array to hold the configured Pwm signals.
    my @pwmSigCollect_a;
    # Hash to store the Dio signal Ids
    my %dioSignalIds_h;
    # Hash to store the Pwm signal Ids
    my %pwmSignalIds_h;
    # Hash to store the Cdrv signal Ids
    my %cdrvSignalIds_h;
    # Hash to store the Pvmt signal Ids
    my %pvmtSignalIds_h;
    my %signalIDResult_h;
    # Store the power stage info
    my %pwrStageInfo =
    (
        '01'  =>   {POS_PARALLEL_WITH => [2,3,4,5,6,7,8,9,10,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                   },
        '02'  =>   {POS_PARALLEL_WITH => [1,3,4,5,6,7,8,9,10,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                   },
        '03'  =>   {POS_PARALLEL_WITH => [1,2,4,5,6,7,8,9,10,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                   },
        '04'  =>   {POS_PARALLEL_WITH => [1,2,3,5,6,7,8,9,10,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                   },
        '05'  =>   {POS_PARALLEL_WITH => [1,2,3,4,6,7,8,9,10,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                   },
        '06'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,7,8,9,10,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                   },
        '07'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,6,8,9,10,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                   },
        '08'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,6,7,9,10,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                },
        '09'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,6,7,8,10,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                   },
        '10'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,6,7,8,9,11,12,13,14,17,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'NOT_ALLOWED'
                   },
        '11'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,6,7,8,9,10,12,13,14,17,18],
                    CONTROL_TYPE   => 'DATA_FRAME',
                    OUT_DIAG_CURRENT_DISABLE => 'ALLOWED'
                   },
        '12'  =>   { POS_PARALLEL_WITH => [1,2,3,4,5,6,7,8,9,10,11,13,14,17,18],
                    CONTROL_TYPE   => 'DATA_FRAME',
                    OUT_DIAG_CURRENT_DISABLE => 'ALLOWED'
                   },
        '13'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,6,7,8,9,10,11,12,14,17,18],
                    CONTROL_TYPE   => 'DATA_FRAME',
                    OUT_DIAG_CURRENT_DISABLE => 'ALLOWED'
                   },
        '14'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,6,7,8,9,10,11,12,13,17,18],
                    CONTROL_TYPE   => 'DATA_FRAME',
                    OUT_DIAG_CURRENT_DISABLE => 'ALLOWED'
                   },
        '15'  =>   {POS_PARALLEL_WITH => [16],
                    CONTROL_TYPE   => 'CMD_FRAME',
                    OUT_DIAG_CURRENT_DISABLE => 'ALLOWED'
                   },
        '16'  =>   {POS_PARALLEL_WITH => [15],
                    CONTROL_TYPE   => 'CMD_FRAME',
                    OUT_DIAG_CURRENT_DISABLE => 'ALLOWED'
                   },

        '17'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,6,7,8,9,10,11,12,13,14,18],
                   CONTROL_TYPE   => 'DATA_FRAME',
                   OUT_DIAG_CURRENT_DISABLE => 'ALLOWED'
                   },
        '18'  =>   {POS_PARALLEL_WITH => [1,2,3,4,5,6,7,8,9,10,11,12,13,14,17],
                    CONTROL_TYPE   => 'DATA_FRAME',
                    OUT_DIAG_CURRENT_DISABLE => 'ALLOWED'
                   }
    );
    # Get PostBuild configuration from ECUC values
    my $config_ph = $ecuc_ph->{'rba_IoExtCj950_ConfigSet'};

    if(!(defined( $config_ph)))
    {
        conf_process::Exit("($nameAction_s): No configuration data set section found in ECU configuration parameters!");
    }
    # Flag for checking whether any DIO signal information is pushed to IoExtLib
    my $isDioPushedToExtLib_s = 'No';
    # Loop over all available PostBuild configurations
    foreach my $postBuildConfig_ph (sort(@{$config_ph}))
    {
        my $pbCfgShortName_s = $postBuildConfig_ph->{'rba_IoExtCj950_ConfigSet__KEY'}{'content'};
        my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $pbCfgShortName_s);
        # Flags for checking if the Delayed Reset Feature is configured for OUT15,16 at device level
        my %isOut15DelayedResetDefined_h;
        my %isOut16DelayedResetDefined_h;
        # Process the device configuration info
        if(defined($postBuildConfig_ph->{'rba_IoExtCj950_Device'}))
        {
            $deviceConfiguration_pa = $postBuildConfig_ph->{'rba_IoExtCj950_Device'};
            # Get the total number of devices configured for this post build configuration.
            $numDeviceConfigured_h{$pbCfgShortName_s} = @$deviceConfiguration_pa;
            # Loop over all available PWM signal configurations
            foreach my $device_ph (@{$postBuildConfig_ph->{'rba_IoExtCj950_Device'}})
            {
                # Get the device configuration short name.
                my $deviceShortName_s = $device_ph->{'rba_IoExtCj950_Device__KEY'}{'content'};
                # Check for the valid device short name
                if(($deviceShortName_s !~ /^(DEV(ICE)?|CJ950)_[0-9]{2}$/))
                {
                    conf_process::Exit(   "# ERROR rba_IoExtCj950 :  Invalid device short name                \n"
                                        . "#                                                                  \n"
                                        . "# Expected schema is as follows                                    \n"
                                        . "# For first device, short name could be in any of                  \n"
                                        . "# the following format  - DEVICE_01/DEV_01/CJ950_01                \n"
                                        . "# Configuration details :                                          \n"
                                        . "#  Config set Name : " . $pbCfgShortName_s . "                     \n"
                                        . "#  Device name : " . $deviceShortName_s . "                        \n"
                                      );
                }
                $deviceShortName_s =~ m/^(?:DEV(?:ICE)?|CJ950)_([0-9]+)$/;
                # Get the chip number
                my $deviceNum = $1;
                $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'ShortName'} = $deviceShortName_s;

                # Check for rba_IoExtCj950_AbeImpact configuration
                if(defined( $device_ph->{'rba_IoExtCj950_AbeImpact'}))
                {
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'AbeImpact'} =
                    $device_ph->{'rba_IoExtCj950_AbeImpact'}{'content'};
                }
                else
                {
                    # Load the default value
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'AbeImpact'} = 'DelayedOff';
                }
                # Check for rba_IoExtCj950_DelayIn configuration
                if(defined( $device_ph->{'rba_IoExtCj950_DelayIn'}))
                {
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'DelayIn'} =
                    $device_ph->{'rba_IoExtCj950_DelayIn'}{'content'};
                }
                else
                {
                    # Load the default value
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'DelayIn'} = 'LongDelay';
                }
                # Check for rba_IoExtCj950_DelayInGlitch configuration
                if(defined( $device_ph->{'rba_IoExtCj950_DelayInGlitch'}))
                {
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'DelayInGlitchFilterTime'} =
                    $device_ph->{'rba_IoExtCj950_DelayInGlitch'}{'content'};
                }
                else
                {
                    # Load the default value
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'DelayInGlitchFilterTime'}
                                                                                                    ='LongFilterTime';
                }
                # Check for rba_IoExtCj950_DelayedReset15 configuration
                if(defined( $device_ph->{'rba_IoExtCj950_DelayedReset15'}))
                {
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'Out15DelayResetEnabled'} =
                    $device_ph->{'rba_IoExtCj950_DelayedReset15'}{'content'};
                    $isOut15DelayedResetDefined_h{$deviceNum} = 'Yes';
                }
                else
                {
                    # Load the default value
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'Out15DelayResetEnabled'} = 'No';
                    $isOut15DelayedResetDefined_h{$deviceNum} = 'No';
                }
                # Check for rba_IoExtCj950_DelayedReset16 configuration
                if(defined( $device_ph->{'rba_IoExtCj950_DelayedReset16'}))
                {
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'Out16DelayResetEnabled'} =
                    $device_ph->{'rba_IoExtCj950_DelayedReset16'}{'content'};
                    $isOut16DelayedResetDefined_h{$deviceNum} = 'Yes';
                }
                else
                {
                    # Load the default value
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'Out16DelayResetEnabled'} = 'No';
                    $isOut16DelayedResetDefined_h{$deviceNum} = 'No';
                }
                # check for rba_IoExtCj950_DftInitValue configuration
                if(defined( $device_ph->{'rba_IoExtCj950_DftInitValue'}))
                {
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'DftInitvalue'} =
                    $device_ph->{'rba_IoExtCj950_DftInitValue'}{'content'};
                }
                else
                {
                    # Load the default value
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'DftInitvalue'} = '65535';
                }
                # Check for rba_IoExtCj950_ExtDiagScb configuration.
                if(defined( $device_ph->{'rba_IoExtCj950_ExtDiagScb'}))
                {
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'ExtScbDiag'} =
                    $device_ph->{'rba_IoExtCj950_ExtDiagScb'}{'content'};
                }
                else
                {
                    # Load the default value
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'ExtScbDiag'} ='Disabled';
                }
                # check for MSC upsrtream divider configuration
                if(defined( $device_ph->{'rba_IoExtCj950_UpstreamDivider'}))
                {
                    my $mscUsDiv = $device_ph->{'rba_IoExtCj950_UpstreamDivider'}{'content'};
                    $mscUsDiv =~ m/^(D(?:IVIDER|ivider)\_)?(\d+)/;
                    if ($2 == 16 || $2 == 32 || $2 ==64 ||$2 ==128)
                    {
                        $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'MscUpStreamDivider'} =$2;
                    }
                    else
                    {
                         conf_process::Exit( "# ERROR (rba_IoExtCj950_EcucProc.pm)                    \n"
                                              . "#                                                    \n"
                                              . "# MscUpStream Freq Divider Tag has invalid value     \n"
                                              . "# Allowed Values are Divider_16,Divider_32,Divider_64\n"
                                              . "# and Divider_128\n"
                                              . "# currently parsing :                                \n"
                                              . "# CfgSet    : " . $pbCfgShortName_s . "             \n"
                                           );
                    }
                }
                else
                {
                    # Configure the default value
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$deviceNum}{'MscUpStreamDivider'}='64';
                }
            }

        }
        else
        {
             conf_process::Exit( "# ERROR (rba_IoExtCj950_EcucProc.pm)                    \n"
                                  . "#                                                    \n"
                                  . "#        Device configuration is missing             \n "
                                  . "#                                                    \n"
                                  . "# currently parsing :                                \n"
                                  . "#  CfgSet    : " . $pbCfgShortName_s . "             \n"
                               );
        }
        my %cdrvSignals_h;
        # Check if this PostBuild configuration contains any CDRV signals
        if(defined( $postBuildConfig_ph->{'rba_IoExtCj950_SignalCdrv'}))
        {
            # Loop over all available Cdrv signal configurations
            foreach my $cdrvSignal_ph (@{$postBuildConfig_ph->{'rba_IoExtCj950_SignalCdrv'}})
            {
                my @signalConnector_a;
                my @powerStage_a;
                #---------------------------------------------------------------------------------------
                #  get name of the configuration source
                #---------------------------------------------------------------------------------------
                my $fileRef_s = "no_info";
                if ( exists $cdrvSignal_ph->{'FileRef'} )
                {
                    $fileRef_s = $cdrvSignal_ph->{'FileRef'};
                }
                # Extract the mandatory parameters from the signal configuration
                my $signalShortName_s = $cdrvSignal_ph->{'rba_IoExtCj950_SignalCdrv__KEY'}{'content'};
                # To Check for valid parallel connection
                my @Connector_a = @{$cdrvSignal_ph->{'rba_IoExtCj950_Connector'}};
                my $masterConnector_s = $Connector_a[0]->{'content'};
                my $masterChipNum_s = GetChipNum($masterConnector_s);
                my $masterPowerstage_s = GetPowerStageNum($masterConnector_s);
                # Loop over array of signal connector
                foreach my $signal_Connector_ph ( @{$cdrvSignal_ph->{'rba_IoExtCj950_Connector'}})
                {
                    my $signalConnector_s = $signal_Connector_ph->{'content'};
                    my $chipNum_s = GetChipNum( $signalConnector_s);
                    my $powerStageNumber_s = GetPowerStageNum($signalConnector_s);
                    if('false' eq CheckForValidChip($chipNum_s,$numDeviceConfigured_h{$pbCfgShortName_s}))
                    {
                          conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)           \n"
                                     . "#                                                      \n"
                                     . "# wrong content for -rba_IoExtCj950_Connector-         \n"
                                     . "#  - chip number is greater than total chip configured \n"
                                     . "#                                                      \n"
                                     . "# Signal : [CDRV] " . $signalShortName_s . "           \n"
                                     . "#                                                      \n"
                                     . "# connector:  ".$signalConnector_s."                   \n"
                                     . "#                                                      \n"
                                     . "# currently parsing :                                  \n"
                                     . "#  CfgSet    : " . $pbCfgShortName_s . "               \n"
                                     . "#  CfgFile   : " . $fileRef_s . "                      \n");
                    }
                    if('false' eq CheckForValidPowerStage($powerStageNumber_s))
                    {
                        conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)               \n"
                                       . "#                                                      \n"
                                       . "# Invalid power stage for -rba_IoExtCj950_Connector-   \n"
                                       . "#  - valid power stages are 1 to 18                    \n"
                                       . "#                                                      \n"
                                       . "# Signal : [CDRV] " . $signalShortName_s . "           \n"
                                       . "#                                                      \n"
                                       . "# connector:  ".$signalConnector_s."                   \n"
                                       . "#                                                      \n"
                                       . "# currently parsing :                                  \n"
                                       . "#  CfgSet    : " . $pbCfgShortName_s . "               \n"
                                      . "#  CfgFile   : " . $fileRef_s . "                       \n");

                    }
                    # OUT15 and OUT16 are not allowed to control through CDRV layer
                    if($pwrStageInfo{$powerStageNumber_s}{'CONTROL_TYPE'} eq'CMD_FRAME')
                    {
                        conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)               \n"
                                       . "#                                                      \n"
                                       . "# Invalid power stage for -rba_IoExtCj950_Connector-   \n"
                                       . "# This Power stage can be controlled only through DIO  \n"
                                       . "#                                                      \n"
                                       . "# Signal : [CDRV] " . $signalShortName_s . "           \n"
                                       . "#                                                      \n"
                                       . "# connector:  ".$signalConnector_s."                   \n"
                                       . "#                                                      \n"
                                       . "# currently parsing :                                  \n"
                                       . "#  CfgSet    : " . $pbCfgShortName_s . "               \n"
                                      . "#  CfgFile   : " . $fileRef_s . "                       \n");

                    }
                    push (@powerStage_a, $powerStageNumber_s);
                    push(@signalConnector_a, $signalConnector_s);
                    if($masterPowerstage_s != $powerStageNumber_s)
                    {
                        if('0' eq CheckParallelConnection($masterPowerstage_s,$powerStageNumber_s,\%pwrStageInfo))
                        {
                             conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                  \n"
                                       . "#                                                               \n"
                                       . "# Invalid parallel power stage for -rba_IoExtCj950_Connector-   \n"
                                       . "#                                                               \n"
                                       . "# Signal : [CDRV] " . $signalShortName_s . "                    \n"
                                       . "#                                                               \n"
                                       . "# connector:  ".$signalConnector_s."                            \n"
                                       . "#                                                               \n"
                                       . "# Master power stage:  ".$masterPowerstage_s."                  \n"
                                       . "#                                                               \n"
                                       . "# Slave power stage:  ".$powerStageNumber_s."                   \n"
                                       . "# currently parsing :                                           \n"
                                       . "#  CfgSet    : " . $pbCfgShortName_s . "                        \n"
                                       . "#  CfgFile   : " . $fileRef_s . "                               \n");
                        }
                    }
                    # Check if master and slave chip numbers are same
                    if($masterChipNum_s ne $chipNum_s)
                    {
                        conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                       \n"
                                       . "#                                                               \n"
                                       . "#    Chip number configured for slave power stage is not same as "
                                       . " Master power stage                                             \n"
                                       . "#                                                               \n"
                                       . "# Signal : [CDRV] " . $signalShortName_s . "                    \n"
                                       . "#                                                               \n"
                                       . "# connector:  ".$signalConnector_s."                            \n"
                                       . "#                                                               \n"
                                       . "# Master power stage:  ".$masterPowerstage_s."                  \n"
                                       . "#                                                               \n"
                                       . "# Slave power stage:  ".$powerStageNumber_s."                   \n"
                                       . "# currently parsing :                                           \n"
                                       . "#  CfgSet    : " . $pbCfgShortName_s . "                        \n"
                                       . "#  CfgFile   : " . $fileRef_s . "                               \n");
                    }
                } # end of foreach my $signal_Connector_ph ( @{$cdrvSignal_ph->{'rba_IoExtCj950_Connector'}})
                # Get out put protection strategy

                my $signalOutProtectStrategy_s = 'SwitchOff';
                if (defined ($cdrvSignal_ph->{'rba_IoExtCj950_OutProtectStrategy'}{'content'}))
                {
                   $signalOutProtectStrategy_s = $cdrvSignal_ph->{'rba_IoExtCj950_OutProtectStrategy'}{'content'};
                   if ($signalOutProtectStrategy_s eq 'NoProtect')
                   {
                        conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)                          \n"
                                       . "#                                                               \n"
                                       . "# CJ950 ASIC supports only Switch-Off or Current Limited Operation"
                                       . " incase of SCB. Thus it cannot be configured for 'NoProtect'.   \n"
                                       . "#                                                               \n"
                                       . "# Currently parsing :                                           \n"
                                       . "# Signal : [CDRV] " . $signalShortName_s . "                    \n"
                                       . "#  CfgSet    : " . $pbCfgShortName_s . "                        \n"
                                       . "#  CfgFile   : " . $fileRef_s . "                               \n");
                   }
                }
                my $signalCustSpecName_s  = CheckOptionalParameter(
                                  $cdrvSignal_ph->{'rba_IoExtCj950_CustSpecName'}{'content'});
                my $signalHeader_s = $cdrvSignal_ph->{'rba_IoExtCj950_NotificationHeader'}{'content'};
                my $signalCallBack_s = $cdrvSignal_ph->{'rba_IoExtCj950_NotificationBeginTx'}{'content'};

                my $signalOutDiagnosisCurrent_s;
                if (defined $cdrvSignal_ph->{'rba_IoExtCj950_OutDiagCurrent'}{'content'})
                {
                   $signalOutDiagnosisCurrent_s = GetBooleanString(
                                      $cdrvSignal_ph->{'rba_IoExtCj950_OutDiagCurrent'}{'content'});
                }
                if (exists $cdrvSignals_h{$signalShortName_s})
                {
                  conf_process::Exit( "ERROR ($nameAction_s):$signalShortName_s is not unique."
                            ." It is defined more than Once in CDRV");
                }
                if (defined $cdrvSignal_ph->{'rba_IoExtCj950_NotificationBeginTx'}{'content'})
                {
                    if (! (defined $cdrvSignal_ph->{'rba_IoExtCj950_NotificationHeader'}{'content'}) )
                    {
                        conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)                    \n".
                                  "#                                                       \n".
                                  "# The Tx begin notification callback function was found \n".
                                  "# but the module callback header file name is missing!  \n".
                                  "#                                                       \n".
                                  "# currently parsing :                                   \n".
                                  "#  Signal [CDRV]  : ".$signalShortName_s."              \n".
                                  "#  CfgSet    : ".$pbCfgShortName_s."                    \n".
                                  "#  CfgFile   : ".$fileRef_s."                           \n"
                                  );
                    }
                }
                # Add mandatory parameters to the signal hash
                $cdrvSignals_h{$signalShortName_s} =
                {
                  'Connector'  => \@signalConnector_a,
                  'OutProtectStrategy' => $signalOutProtectStrategy_s,
                  'HeaderFile' => $signalHeader_s,
                  'CallBackFunction'=> $signalCallBack_s,
                  'OpenLoadDiagnosis' => 'Enabled',
                  'CustSpecificName' => $signalCustSpecName_s,
                  'OutDiagnosisCurrent' => $signalOutDiagnosisCurrent_s
                };
                push(@cdrvSigCollect_a,$signalShortName_s);
                # Check for double use of power stage
                foreach my $signalConnector_ph ( @{ $cdrvSignal_ph->{'rba_IoExtCj950_Connector'}})
                {
                    my $signalConnector_s = $signalConnector_ph->{'content'};
                    my $powerStageNumber_s = GetPowerStageNum($signalConnector_s);
                    my $chipNum_s = GetChipNum( $signalConnector_s);
                    if (exists $configResult_h{$pbCfgShortName_s}
                             {'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}{'TypeOfSignal'})
                    {
                        my $SignalType_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                                                 {$powerStageNumber_s}{'TypeOfSignal'};
                        my $SignalName_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                                                {$powerStageNumber_s}{'SignalName'};
                        my $FileRef_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                                                {$powerStageNumber_s}{'FileRef'};
                        conf_process::Exit(   "# ERROR rba_IoExtCj950 :  double use of a powerstage       \n"
                              . "#                                                                  \n"
                              . "# Power stage configured for ".$signalShortName_s." is configured for"
                              . " the below signal \n"
                              . "#                                                                  \n"
                              . "# Signal details :                                                 \n"
                              . "# Config Set : ".$pbCfgShortName_s."                               \n"
                              . "#  Signal Name : " . $SignalName_s . "                             \n"
                              . "#  Signal type : " . $SignalType_s . "                             \n"
                              . "#  Stage Number : " . $powerStageNumber_s . "                      \n"
                              . "#  File Ref : " . $FileRef_s . "                                   \n"
                              );
                    }

                    # Check for powerstages not supporting the disabling of output diagnosis current
                    if(defined $signalOutDiagnosisCurrent_s)
                    {
                        if(($signalOutDiagnosisCurrent_s eq 'false') &&
                                     ($pwrStageInfo{$powerStageNumber_s}{'OUT_DIAG_CURRENT_DISABLE'} eq 'NOT_ALLOWED'))
                        {
                           conf_process::Exit("# ERROR rba_IoExtCj950 : Output Diagnosis Current cannot be disabled!\n"
                                         . "# Powerstage : ".$signalConnector_s.", configured under the CDRV signal\n"
                                         . "# ".$signalShortName_s.", cannot be disabled for diagnosis current.    \n"
                                         . "#                                                                      \n"
                                         . "# Signal [CDRV] : ".$signalShortName_s."                               \n"
                                         . "#                                                                      \n"
                                         . "# Connector : ".$signalConnector_s."                                   \n"
                                         . "#                                                                      \n"
                                         . "# Currently parsing :                                                  \n"
                                         . "#  CfgSet    : " . $pbCfgShortName_s . "                               \n"
                                         . "#  CfgFile   : " . $fileRef_s . "                                      \n");
                        }
                    }
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                                      {'Polarity'}= 'NO_PWM';
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                         {'OutProtectStrategy'}= $signalOutProtectStrategy_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                                   {'TypeOfSignal'}= 'CDRV_USED';
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                                {'SignalName'}= $signalShortName_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                         {'SignalConnector'}= \@signalConnector_a;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                                      {'FileRef'}= $fileRef_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                         {'OutDiagnosisCurrent'}= $signalOutDiagnosisCurrent_s;
                }

            } # end of foreach my $cdrvSignal_ph (@{$postBuildConfig_ph->{'rba_IoExtCj950_SignalCdrv'}})
        }# end of if(defined( $postBuildConfig_ph->{'rba_IoExtCj950_SignalCdrv'}))
        # Hash to hold Dio configuration
        my %dioSignals_h;
        # Check if this PostBuild configuration contains any DIO signals
        if(defined( $postBuildConfig_ph->{'rba_IoExtCj950_SignalDio'}))
        {
            # Loop over all available DIO signal configurations
            foreach my $dioSignal_ph ( @{$postBuildConfig_ph->{'rba_IoExtCj950_SignalDio'}})
            {
              my @signalConnector_a;
              my @powerStage_a;
              # Get the configuration source
              my $fileRef_s = "no_info";
              if ( exists $dioSignal_ph->{'FileRef'} )
              {
                $fileRef_s = $dioSignal_ph->{'FileRef'};
              }
              my $signalShortName_s = $dioSignal_ph->{'rba_IoExtCj950_SignalDio__KEY'}{'content'};
              my @Connector_a = @{$dioSignal_ph->{'rba_IoExtCj950_Connector'}};
              my $masterConnector_s = $Connector_a[0]->{'content'};
              my $masterChipNum_s = GetChipNum($masterConnector_s);
              my $masterPowerstage_s = GetPowerStageNum($masterConnector_s);
              # Flag to find out if the DIO signal has parallel Connected OUT15 and OUT16
              my $isParallelOut1516Defined_s = 'No';
              # Get the connector
              foreach my $signal_Connector_ph ( @{ $dioSignal_ph->{'rba_IoExtCj950_Connector'}})
              {
                my $signalConnector_s = $signal_Connector_ph->{'content'};
                my $chipNum_s = GetChipNum( $signalConnector_s);
                my $powerStageNumber_s = GetPowerStageNum($signalConnector_s);
                if('false' eq CheckForValidChip($chipNum_s,$numDeviceConfigured_h{$pbCfgShortName_s}))
                {
                   conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)           \n"
                              . "#                                                      \n"
                              . "# wrong content for -rba_IoExtCj950_Connector-         \n"
                              . "#  - chip number is greater than total chip configured \n"
                              . "#                                                      \n"
                              . "# Signal : [DIO] " . $signalShortName_s . "            \n"
                              . "#                                                      \n"
                              . "# connector:  ".$signalConnector_s."                   \n"
                              . "#                                                      \n"
                              . "# currently parsing :                                  \n"
                              . "#  CfgSet    : " . $pbCfgShortName_s . "               \n"
                              . "#  CfgFile   : " . $fileRef_s . "                      \n");
                }
                if('false' eq CheckForValidPowerStage($powerStageNumber_s))
                {
                    conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)          \n"
                              . "#                                                      \n"
                              . "# Invalid power sateg for -rba_IoExtCj950_Connector-   \n"
                              . "#  - valid power stages are 1 to 18                    \n"
                              . "#                                                      \n"
                              . "# Signal : [DIO] " . $signalShortName_s . "            \n"
                              . "#                                                      \n"
                              . "# connector:  ".$signalConnector_s."                   \n"
                              . "#                                                      \n"
                              . "# currently parsing :                                  \n"
                              . "#  CfgSet    : " . $pbCfgShortName_s . "               \n"
                              . "#  CfgFile   : " . $fileRef_s . "                      \n");

                }
                if($masterPowerstage_s != $powerStageNumber_s)
                {
                    if('0' eq CheckParallelConnection($masterPowerstage_s,$powerStageNumber_s,\%pwrStageInfo))
                    {
                      conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)         \n"
                       . "#                                                               \n"
                       . "# Invalid parallel power stage for -rba_IoExtCj950_Connector-   \n"
                       . "#                                                               \n"
                       . "# Signal : [DIO] " . $signalShortName_s . "                     \n"
                       . "#                                                               \n"
                       . "# connector:  ".$signalConnector_s."                            \n"
                       . "#                                                               \n"
                       . "# Master power stage:  ".$masterPowerstage_s."                  \n"
                       . "#                                                               \n"
                       . "# Slave power stage:  ".$powerStageNumber_s."                   \n"
                       . "# currently parsing :                                           \n"
                       . "#  CfgSet    : " . $pbCfgShortName_s . "                        \n"
                       . "#  CfgFile   : " . $fileRef_s . "                               \n");
                    }
                    # Valid only for OUT15,16 power stages.
                    if((($masterPowerstage_s == 15) || ($masterPowerstage_s == 16)) &&
                        (($powerStageNumber_s == 15) || ($powerStageNumber_s == 16)))
                    {
                        $isParallelOut1516Defined_s = 'Yes';
                        # Check if delayed reset configuration of OUT15,16 are same.
                        if($configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$chipNum_s}{'Out15DelayResetEnabled'}
                         ne $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$chipNum_s}{'Out16DelayResetEnabled'} )
                        {
                          conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                           \n"
                                           . "#                                                                \n"
                                           . "# OUT15 and 16 are connected in parallel but there is a conflict "
                                           . "in delayed reset configuration.                                  \n"
                                           . "#                                                                \n"
                                           . "# Signal : [DIO] " . $signalShortName_s . "                      \n"
                                           . "#                                                                \n"
                                           . "# connector:  ".$signalConnector_s."                             \n"
                                           . "#                                                                \n"
                                           . "# currently parsing :                                            \n"
                                           . "#  CfgSet    : " . $pbCfgShortName_s . "                         \n"
                                           . "#  CfgFile   : " . $fileRef_s . "                                \n");

                        }
                    }
                }
                # Check if master and slave chip numbers are same
                if($masterChipNum_s ne $chipNum_s)
                {
                    conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                               \n"
                                           . "#                                                               \n"
                                           . "#    Chip number configured for slave power stage is not same as "
                                           . " Master power stage                                             \n"
                                           . "# Signal : [DIO] " . $signalShortName_s . "                     \n"
                                           . "#                                                               \n"
                                           . "# connector:  ".$signalConnector_s."                            \n"
                                           . "#                                                               \n"
                                           . "# Master power stage:  ".$masterPowerstage_s."                  \n"
                                           . "#                                                               \n"
                                           . "# Slave power stage:  ".$powerStageNumber_s."                   \n"
                                           . "# currently parsing :                                           \n"
                                           . "#  CfgSet    : " . $pbCfgShortName_s . "                        \n"
                                           . "#  CfgFile   : " . $fileRef_s . "                               \n");
                }
                push (@powerStage_a, $powerStageNumber_s);
                push(@signalConnector_a, $signalConnector_s);
              }
              # Get the direction parameter
              my $signalDirection_s = $dioSignal_ph->{'rba_IoExtCj950_Direction'}{'content'};
              if (lc( $signalDirection_s) eq 'input')
              {
                conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)         \n"
                 . "#                                                        \n"
                 . "# rba_IoExtCj950_Direction contains wrong value          \n"
                 . "#                                                        \n"
                 . "# Wrong   : " . $signalDirection_s . "                   \n"
                 . "# Allowed : Output                                       \n"
                 . "#                                                        \n"
                 . "# currently parsing :                                    \n"
                 . "#                                                        \n"
                 . "#  Signal    : [DIO] " . $signalShortName_s .  "         \n"
                 . "#  CfgSet    : " . $pbCfgShortName_s . "                 \n"
                 . "#  CfgFile   : " . $fileRef_s . "                        \n");
              }
              my $signalDirectionChgable_s;
              if (defined ($dioSignal_ph->{'rba_IoExtCj950_DirectionChangeable'}{'content'}))
              {
                  $signalDirectionChgable_s = $dioSignal_ph->{'rba_IoExtCj950_DirectionChangeable'}{'content'};
              }
              else
              {
                  $signalDirectionChgable_s = '0';
              }
              if (1 == conf_process::GetBoolean( $signalDirectionChgable_s))
              {
                conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)              \n"
                . "#                                                         \n"
                . "# rba_IoExtCj950_DirectionChangeable contains wrong value \n"
                . "#                                                         \n"
                . "# Wrong   : " . $signalDirectionChgable_s . "             \n"
                . "# Allowed : False, 0                                      \n"
                . "#                                                         \n"
                . "# currently parsing :                                     \n"
                . "#                                                         \n"
                . "#  Signal    : [DIO] " . $signalShortName_s . "           \n"
                . "#  CfgSet    : " . $pbCfgShortName_s . "                  \n"
                . "#  CfgFile   : " . $fileRef_s . "                         \n");
              }
              my $signalTestPulseActive_s;
              if (defined ($dioSignal_ph->{'rba_IoExtCj950_DiagTestPulseDurActive'}{'content'}))
              {
                  $signalTestPulseActive_s = $dioSignal_ph->{'rba_IoExtCj950_DiagTestPulseDurActive'}{'content'};
              }
              my $signalTestPulseIdle_s;
              if (defined ($dioSignal_ph->{'rba_IoExtCj950_DiagTestPulseDurIdle'}{'content'}))
              {
                  $signalTestPulseIdle_s = $dioSignal_ph->{'rba_IoExtCj950_DiagTestPulseDurIdle'}{'content'};
              }
              if((defined $signalTestPulseActive_s) && (defined $signalTestPulseIdle_s))
              {
                 # If test pulse is active , this info will be pushed to IoExtLib and ExtLib will generate device Id
                 if(!defined $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$masterChipNum_s}{'PushToExtlib'})
                 {
                    $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$masterChipNum_s}{'PushToExtlib'} = 'Yes';
                    $isDioPushedToExtLib_s = 'Yes';
                 }
              }
              # Get the init state
              my $signalInitState_s = 'Idle';
              if (defined ($dioSignal_ph->{'rba_IoExtCj950_InitState'}{'content'}))
              {
                 $signalInitState_s = $dioSignal_ph->{'rba_IoExtCj950_InitState'}{'content'};
              }
              # Get out put protection strategy
              my $signalOutProtectStrategy_s = 'SwitchOff';
              if (defined ($dioSignal_ph->{'rba_IoExtCj950_OutProtectStrategy'}{'content'}))
              {
                 $signalOutProtectStrategy_s = $dioSignal_ph->{'rba_IoExtCj950_OutProtectStrategy'}{'content'};
                 if ($signalOutProtectStrategy_s eq 'NoProtect')
                 {
                    conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)                          \n"
                                   . "#                                                               \n"
                                   . "# CJ950 ASIC supports only Switch-Off or Current Limited Operation"
                                   . " incase of SCB. Thus it cannot be configured for 'NoProtect'.   \n"
                                   . "#                                                               \n"
                                   . "# Currently parsing :                                           \n"
                                   . "# Signal : [DIO] " . $signalShortName_s . "                     \n"
                                   . "#  CfgSet    : " . $pbCfgShortName_s . "                        \n"
                                   . "#  CfgFile   : " . $fileRef_s . "                               \n");
                 }
              }
              # Get Init Strategy
              my $signalInitStrategy_s = 'AnyReset';
              if(defined ($dioSignal_ph->{'rba_IoExtCj950_InitStrategy'}{'content'}))
              {
                 $signalInitStrategy_s = $dioSignal_ph->{'rba_IoExtCj950_InitStrategy'}{'content'};
                 unless(($masterPowerstage_s == 15) || ($masterPowerstage_s == 16))
                 {
                    if($signalInitStrategy_s eq 'PwrOnReset')
                    {
                           conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)                         \n"
                                          . "#                                                              \n"
                                          . "# Only powerstages OUT15 and OUT16 can be configured for Power-On"
                                          . " reset for Init Strategy. All other stages will initialize for \n"
                                          . "any kind of reset.                                             \n"
                                          . "# Currently parsing :                                          \n"
                                          . "# Signal : [DIO] " . $signalShortName_s . "                    \n"
                                          . "#  CfgSet    : " . $pbCfgShortName_s . "                       \n"
                                          . "#  CfgFile   : " . $fileRef_s . "                              \n");
                    }
                 }
                 else
                 {
                    my $chipSpecific_h = \%{$configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$masterChipNum_s}};
                    if($masterPowerstage_s == 15)
                    {
                       if($isOut15DelayedResetDefined_h{$masterChipNum_s} eq 'No')
                       {
                          if($signalInitStrategy_s eq 'PwrOnReset')
                          {
                             $chipSpecific_h->{'Out15DelayResetEnabled'} = 'Yes';
                             if($isParallelOut1516Defined_s eq 'Yes')
                             {
                                 $chipSpecific_h->{'Out16DelayResetEnabled'} = 'Yes';
                             }
                          }
                       }
                    }
                    if($masterPowerstage_s == 16)
                    {
                       if($isOut16DelayedResetDefined_h{$masterChipNum_s} eq 'No')
                       {
                          if($signalInitStrategy_s eq 'PwrOnReset')
                          {
                             $chipSpecific_h->{'Out16DelayResetEnabled'} = 'Yes';
                             if($isParallelOut1516Defined_s eq 'Yes')
                             {
                                 $chipSpecific_h->{'Out15DelayResetEnabled'} = 'Yes';
                             }
                          }
                       }
                    }
                 }
              }
              # Check for optional parameters.
              my $signalCustSpecName_s = CheckOptionalParameter(
                    $dioSignal_ph->{'rba_IoExtCj950_CustSpecName'}{'content'});

              my $signalOutDiagnosisCurrent_s;
              if (defined $dioSignal_ph->{'rba_IoExtCj950_OutDiagCurrent'}{'content'})
              {
                 $signalOutDiagnosisCurrent_s = GetBooleanString(
                                      $dioSignal_ph->{'rba_IoExtCj950_OutDiagCurrent'}{'content'});
              }
              # Add mandatory parameters to the signal hash
              $dioSignals_h{$signalShortName_s} =
              {
                'Connector' => \@signalConnector_a,
                'Direction' => $signalDirection_s,
                'InitState' => $signalInitState_s,
                'InitStrategy' => $signalInitStrategy_s,
                'OutProtectStrategy' => $signalOutProtectStrategy_s,
                'DirectionChangeable' => $signalDirectionChgable_s,
                'DiagTestPulseDurActive' => $signalTestPulseActive_s,
                'DiagTestPulseDurIdle' => $signalTestPulseIdle_s,
                'CustSpecificName' => $signalCustSpecName_s,
                'ControlType' => $pwrStageInfo{$masterPowerstage_s}{'CONTROL_TYPE'},
                'OpenLoadDiagnosis' => 'Enabled',
                'OutDiagnosisCurrent' => $signalOutDiagnosisCurrent_s
              };
              # store the Dio signal
              push(@dioSigCollect_a,$signalShortName_s);
              # Check for double use of power stage
              foreach my $signalConnector_ph ( @{ $dioSignal_ph->{'rba_IoExtCj950_Connector'}})
              {
                my $signalConnector_s = $signalConnector_ph->{'content'};
                my $powerStageNumber_s = GetPowerStageNum($signalConnector_s);
                my $chipNum_s = GetChipNum( $signalConnector_s);
                if (exists $configResult_h{$pbCfgShortName_s}
                   {'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}{'TypeOfSignal'})
                {
                    my $SignalType_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                           {$powerStageNumber_s}{'TypeOfSignal'};
                    my $SignalName_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                          {$powerStageNumber_s}{'SignalName'};
                    my $FileRef_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                          {$powerStageNumber_s}{'FileRef'};
                    conf_process::Exit(   "# ERROR rba_IoExtCj950 :  double use of a powerstage      \n"
                              . "#                                                                  \n"
                              . "# Power stage configured for ".$signalShortName_s." is configured for"
                              . " the below signal \n"
                              . "#                                                                  \n"
                              . "# Signal details :                                                 \n"
                              . "# Config Set : ".$pbCfgShortName_s."                               \n"
                              . "#  Signal Name : " . $SignalName_s . "                             \n"
                              . "#  Signal type : " . $SignalType_s . "                             \n"
                              . "#  Stage Number : " . $powerStageNumber_s . "                      \n"
                              . "#  File Ref : " . $FileRef_s . "                                   \n"
                              );
                }
                # Check for powerstages not supporting the disabling of output diagnosis current
                if(defined $signalOutDiagnosisCurrent_s)
                {
                    if(($signalOutDiagnosisCurrent_s eq 'false') &&
                                     ($pwrStageInfo{$powerStageNumber_s}{'OUT_DIAG_CURRENT_DISABLE'} eq 'NOT_ALLOWED'))
                    {
                        conf_process::Exit("# ERROR rba_IoExtCj950 : Output Diagnosis Current cannot be disabled! \n"
                                         . "# Powerstage : ".$signalConnector_s.", configured under the DIO signal\n"
                                         . "# ".$signalShortName_s.", cannot be disabled for diagnosis current.   \n"
                                         . "#                                                                     \n"
                                         . "# Signal [DIO] : ".$signalShortName_s."                               \n"
                                         . "#                                                                     \n"
                                         . "# Connector : ".$signalConnector_s."                                  \n"
                                         . "#                                                                     \n"
                                         . "# Currently parsing :                                                 \n"
                                         . "#  CfgSet    : " . $pbCfgShortName_s . "                              \n"
                                         . "#  CfgFile   : " . $fileRef_s . "                                     \n");
                    }
                }
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                        {'InitState'}= $signalInitState_s;
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                      {'TestPulseActiveTime'}= $signalTestPulseActive_s;
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                      {'TestPulseIdleTime'}= $signalTestPulseIdle_s;
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                         {'Polarity'}= 'NO_PWM';
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                      {'OutProtectStrategy'}= $signalOutProtectStrategy_s;
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                        {'TypeOfSignal'}= 'DIO_USED';
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                         {'SignalName'}= $signalShortName_s;
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                         {'SignalConnector'}= \@signalConnector_a;
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                         {'FileRef'}= $fileRef_s;
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                         {'OutDiagnosisCurrent'}= $signalOutDiagnosisCurrent_s;

              } # Check for double use of power stage

            } # end of foreach my $dioSignal_ph ( @{$postBuildConfig_ph->{'rba_IoExtCj950_SignalDio'}})
        } # end of if(defined( $postBuildConfig_ph->{'rba_IoExtCj950_SignalDio'}))
        # Check if this PostBuild configuration contains any Pvmt signals.
        my %pvmtSignals_h;
        if(defined( $postBuildConfig_ph->{'rba_IoExtCj950_SignalPvmt'}))
        {
            # Loop over all available Pvmt signal configurations
            foreach my $pvmtSignal_ph ( @{$postBuildConfig_ph->{'rba_IoExtCj950_SignalPvmt'}})
            {
                my $signalConnector_s;
                # Get the configuration source
                my $fileRef_s = "no_info";
                if ( exists $pvmtSignal_ph->{'FileRef'} )
                {
                  $fileRef_s = $pvmtSignal_ph->{'FileRef'};
                }
                # Extract the mandatory parameters from the signal configuration
                my $signalShortName_s = $pvmtSignal_ph->{'rba_IoExtCj950_SignalPvmt__KEY'}{'content'};
                $signalConnector_s = $pvmtSignal_ph->{'rba_IoExtCj950_Connector'}{'content'};
                # Get the chip number of Pvmt signal
                my $chipNum_s = GetPvmtChipNum($signalConnector_s);
                # Check If chip is valid
                if('false' eq CheckForValidChip($chipNum_s,$numDeviceConfigured_h{$pbCfgShortName_s}))
                {
                  conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)            \n"
                              . "#                                                      \n"
                              . "# wrong content for -rba_IoExtCj950_Connector-         \n"
                              . "#  - chip number is greater than total chip configured \n"
                              . "#                                                      \n"
                              . "# Signal : [Pvmt] " . $signalShortName_s . "           \n"
                              . "#                                                      \n"
                              . "# connector:  ".$signalConnector_s."                   \n"
                              . "#                                                      \n"
                              . "# currently parsing :                                  \n"
                              . "#  CfgSet    : " . $pbCfgShortName_s . "               \n"
                              . "#  CfgFile   : " . $fileRef_s . "                      \n");
                }
                # store the Pvmt signal
                push(@pvmtSigCollect_a,$signalShortName_s);
                if (exists $configResult_h{$pbCfgShortName_s}{'PvmtSpecific'}{$chipNum_s})
                {
                    my $SignalName_s = $configResult_h{$pbCfgShortName_s}{'PvmtSpecific'}{$chipNum_s}{'SignalName'};
                    my $FileRef_s = $configResult_h{$pbCfgShortName_s}{'PvmtSpecific'}{$chipNum_s}{'FileRef'};
                    conf_process::Exit(   "# ERROR rba_IoExtCj950 :  double use of a Pvmt configuration           \n"
                                        . "#                                                                      \n"
                                        . "# ".$chipNum_s." configured for the Pvmt signal ".$signalShortName_s." \n"
                                        . "# currently parsing :                                                  \n"
                                        . "#                                                                      \n"
                                        . "# Signal details :                                                     \n"
                                        . "# Config Set : ".$pbCfgShortName_s."                                   \n"
                                        . "#  Signal Name : " . $SignalName_s . "                                 \n"
                                        . "#  File Ref : " . $FileRef_s . "                                       \n"
                                         );
                }
                $configResult_h{$pbCfgShortName_s}{'PvmtSpecific'}{$chipNum_s}{'SignalName'} = $signalShortName_s;
                $configResult_h{$pbCfgShortName_s}{'PvmtSpecific'}{$chipNum_s}{'Connector'} = $signalConnector_s;
                # update the pvmt signal
                $pvmtSignals_h{$signalShortName_s} =
                {
                  'Connector'   => $signalConnector_s,
                };
            } # end of foreach my $pvmtSignal_ph ( @{$postBuildConfig_ph->{'rba_IoExtCj950_SignalPvmt'}})
        } # if(defined( $postBuildConfig_ph->{'rba_IoExtCj950_SignalPvmt'}))
        # Handel Pwm signals
        my %pwmSignals_h;
        # Check if this PostBuild configuration contains any PWM signals
        if(defined($postBuildConfig_ph->{'rba_IoExtCj950_SignalPwm'}))
        {
            # Loop over all available PWM signal configurations
            foreach my $pwmSignal_ph (@{$postBuildConfig_ph->{'rba_IoExtCj950_SignalPwm'}})
            {
                my @signalConnector_a;
                my @powerStage_a;
                #  get name of the configuration source
                my $fileRef_s = "no_info";
                if ( exists $pwmSignal_ph->{'FileRef'} )
                {
                   $fileRef_s = $pwmSignal_ph->{'FileRef'};
                }
                # Extract the mandatory parameters from the signal configuration
                my $signalShortName_s = $pwmSignal_ph->{'rba_IoExtCj950_SignalPwm__KEY'}{'content'};
                my @Connector_a = @{$pwmSignal_ph->{'rba_IoExtCj950_Connector'}};
                my $masterConnector_s = $Connector_a[0]->{'content'};
                my $masterChipNum_s = GetChipNum($masterConnector_s);
                my $masterPowerstage_s = GetPowerStageNum($masterConnector_s);
                foreach my $signal_Connector_ph ( @{ $pwmSignal_ph->{'rba_IoExtCj950_Connector'}})
                {
                    my $signalConnector_s = $signal_Connector_ph->{'content'};
                    my $chipNum_s = GetChipNum( $signalConnector_s);
                    my $powerStageNumber_s = GetPowerStageNum($signalConnector_s);
                    if('false' eq CheckForValidChip($chipNum_s,$numDeviceConfigured_h{$pbCfgShortName_s}))
                    {
                        conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)            \n"
                                    . "#                                                      \n"
                                    . "# wrong content for -rba_IoExtCj950_Connector-         \n"
                                    . "#  - chip number is greater than total chip configured \n"
                                    . "#                                                      \n"
                                    . "# Signal : [PWM] " . $signalShortName_s . "            \n"
                                    . "#                                                      \n"
                                    . "# connector:  ".$signalConnector_s."                   \n"
                                    . "#                                                      \n"
                                    . "# currently parsing :                                  \n"
                                    . "#  CfgSet    : " . $pbCfgShortName_s . "               \n"
                                    . "#  CfgFile   : " . $fileRef_s . "                      \n");
                    }
                    if('false' eq CheckForValidPowerStage($powerStageNumber_s))
                    {
                        conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)              \n"
                                      . "#                                                      \n"
                                      . "# Invalid power sateg for -rba_IoExtCj950_Connector-   \n"
                                      . "#  - valid power stages are 1 to 18                    \n"
                                      . "#                                                      \n"
                                      . "# Signal : [PWM] " . $signalShortName_s . "            \n"
                                      . "#                                                      \n"
                                      . "# connector:  ".$signalConnector_s."                   \n"
                                      . "#                                                      \n"
                                      . "# currently parsing :                                  \n"
                                      . "#  CfgSet    : " . $pbCfgShortName_s . "               \n"
                                      . "#  CfgFile   : " . $fileRef_s . "                      \n");

                    }
                    if($pwrStageInfo{$powerStageNumber_s}{'CONTROL_TYPE'} eq'CMD_FRAME')
                    {
                        conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)               \n"
                                       . "#                                                      \n"
                                       . "# Invalid power stage for -rba_IoExtCj950_Connector-   \n"
                                       . "# This Power stage can be controlled only through DIO  \n"
                                       . "#                                                      \n"
                                       . "# Signal : [PWM] " . $signalShortName_s . "           \n"
                                       . "#                                                      \n"
                                       . "# connector:  ".$signalConnector_s."                   \n"
                                       . "#                                                      \n"
                                       . "# currently parsing :                                  \n"
                                       . "#  CfgSet    : " . $pbCfgShortName_s . "               \n"
                                       . "#  CfgFile   : " . $fileRef_s . "                      \n");

                    }
                    if($masterPowerstage_s != $powerStageNumber_s)
                    {
                        if('0' eq CheckParallelConnection($masterPowerstage_s,$powerStageNumber_s,\%pwrStageInfo))
                        {
                              conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)           \n"
                                 . "#                                                               \n"
                                 . "# Invalid parallel power stage for -rba_IoExtCj950_Connector-   \n"
                                 . "#                                                               \n"
                                 . "# Signal : [PWM] " . $signalShortName_s . "                     \n"
                                 . "#                                                               \n"
                                 . "# connector:  ".$signalConnector_s."                            \n"
                                 . "#                                                               \n"
                                 . "# Master power stage:  ".$masterPowerstage_s."                  \n"
                                 . "#                                                               \n"
                                 . "# Slave power stage:  ".$powerStageNumber_s."                   \n"
                                 . "# currently parsing :                                           \n"
                                 . "#  CfgSet    : " . $pbCfgShortName_s . "                        \n"
                                 . "#  CfgFile   : " . $fileRef_s . "                               \n");
                        }
                    }
                    # Check if master and slave chip numbers are same
                    if($masterChipNum_s ne $chipNum_s)
                    {
                        conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                       \n"
                                       . "#                                                               \n"
                                       . "#    Chip number configured for slave power stage is not same as "
                                       . " Master power stage                                             \n"
                                       . "#                                                               \n"
                                       . "# Signal : [PWM] " . $signalShortName_s . "                     \n"
                                       . "#                                                               \n"
                                       . "# connector:  ".$signalConnector_s."                            \n"
                                       . "#                                                               \n"
                                       . "# Master power stage:  ".$masterPowerstage_s."                  \n"
                                       . "#                                                               \n"
                                       . "# Slave power stage:  ".$powerStageNumber_s."                   \n"
                                       . "# currently parsing :                                           \n"
                                       . "#  CfgSet    : " . $pbCfgShortName_s . "                        \n"
                                       . "#  CfgFile   : " . $fileRef_s . "                               \n");
                     }
                    push (@powerStage_a, $powerStageNumber_s);
                    push(@signalConnector_a, $signalConnector_s);

                } # end of foreach my $signal_Connector_ph ( @{ $pwmSignal_ph->{'rba_IoExtCj950_Connector'}})
                # Ignore rba_IoExtCj950_IdleState configuration :
                #  idleState PWM_HIGH default
                my $signalIdleState_s = 'PWM_HIGH';
                my $signalTestPulseActive_s;
                # Get the test pulse active time
                if (defined ($pwmSignal_ph->{'rba_IoExtCj950_DiagTestPulseDurActive'}{'content'}))
                {
                    $signalTestPulseActive_s = $pwmSignal_ph->{'rba_IoExtCj950_DiagTestPulseDurActive'}{'content'};
                }
                # Get the test pulse idle time
                my $signalTestPulseIdle_s;
                if (defined ($pwmSignal_ph->{'rba_IoExtCj950_DiagTestPulseDurIdle'}{'content'}))
                {
                    $signalTestPulseIdle_s = $pwmSignal_ph->{'rba_IoExtCj950_DiagTestPulseDurIdle'}{'content'};
                }
                if((defined $signalTestPulseActive_s) && (defined $signalTestPulseIdle_s))
                {
                    # If test pulse is active , this info will be pushed to IoExtLib and ExtLib will generate device Id
                    if(!defined $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$masterChipNum_s}{'PushToExtlib'})
                    {
                        $configResult_h{$pbCfgShortName_s}{'DeviceSpecific'}{$masterChipNum_s}{'PushToExtlib'} = 'Yes';
                    }
                }
                # Get pwm signal Maximum period
                my $signalMaxPeriod_s = 0;
                if (defined $pwmSignal_ph->{'rba_IoExtCj950_MaxPeriod'})
                {
                    $signalMaxPeriod_s = $pwmSignal_ph->{'rba_IoExtCj950_MaxPeriod'}{'content'};
                }
                # Get pwm signal Minimum period
                my $signalMinPeriod_s = 0;
                if (defined $pwmSignal_ph->{'rba_IoExtCj950_MinPeriod'})
                {
                     $signalMinPeriod_s = $pwmSignal_ph->{'rba_IoExtCj950_MinPeriod'}{'content'};
                }
                # Get the Init period
                my $signalInitPeriod_s;
                if(defined ($pwmSignal_ph->{'rba_IoExtCj950_InitPeriod'}{'content'}))
                {
                    $signalInitPeriod_s = $pwmSignal_ph->{'rba_IoExtCj950_InitPeriod'}{'content'};
                }
                else
                {
                    conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)           \n".
                                      "#                                              \n".
                                      "# missing tag  -rba_IoExtCj950_InitPeriod-     \n".
                                      "# inside the group rba_IoExtCj950_SignalPwm    \n".
                                      "#                                              \n".
                                      "# currently parsing :                          \n".
                                      "#  Signal    : ".$signalShortName_s."          \n".
                                      "#  CfgSet    : ".$pbCfgShortName_s."           \n".
                                      "#  CfgFile   : ".$fileRef_s."                  \n"
                                      );
                }

                # Get the Init duty cycle
                my $signalInitDutyCycle_s;

                if(defined ($pwmSignal_ph->{'rba_IoExtCj950_InitDutyCycle'}{'content'}))
                {
                    $signalInitDutyCycle_s = $pwmSignal_ph->{'rba_IoExtCj950_InitDutyCycle'}{'content'};
                }
                else
                {
                     conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)          \n".
                                      "#                                              \n".
                                      "# missing tag  -rba_IoExtCj950_InitDutyCycle-  \n".
                                      "# inside the group rba_IoExtCj950_SignalPwm    \n".
                                      "#                                              \n".
                                      "# currently parsing :                          \n".
                                      "#  Signal    : ".$signalShortName_s."          \n".
                                      "#  CfgSet    : ".$pbCfgShortName_s."           \n".
                                      "#  CfgFile   : ".$fileRef_s."                  \n"
                                      );
                }
                # Get signal Polarity of the pwm signal
                my $signalPolarity_s;
                my $mcuPwmPolarity_s;
                if(defined $pwmSignal_ph->{'rba_IoExtCj950_Polarity'})
                {
                    $signalPolarity_s = $pwmSignal_ph->{'rba_IoExtCj950_Polarity'}{'content'};
                }
                else
                {
                    conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)           \n".
                                      "#                                              \n".
                                      "# missing tag  -rba_IoExtCj950_Polarity-       \n".
                                      "# inside the group rba_IoExtCj950_SignalPwm    \n".
                                      "#                                              \n".
                                      "# currently parsing :                          \n".
                                      "#  Signal    : ".$signalShortName_s."          \n".
                                      "#  CfgSet    : ".$pbCfgShortName_s."           \n".
                                      "#  CfgFile   : ".$fileRef_s."                  \n"
                                      );
                }
                if($signalPolarity_s eq 'PWM_HIGH')
                {
                    $mcuPwmPolarity_s = 'PWM_LOW';
                }
                else
                {
                    $mcuPwmPolarity_s = 'PWM_HIGH';
                }

                # Get the signal channel class
                my $signalChannelClass_s;
                if(defined $pwmSignal_ph->{'rba_IoExtCj950_ChannelClass'})
                {
                    $signalChannelClass_s = $pwmSignal_ph->{'rba_IoExtCj950_ChannelClass'}{'content'};
                }
                else
                {
                     conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)          \n".
                                      "#                                              \n".
                                      "# missing tag  -rba_IoExtCj950_ChannelClass-   \n".
                                      "# inside the group rba_IoExtCj950_SignalPwm    \n".
                                      "#                                              \n".
                                      "# currently parsing :                          \n".
                                      "#  Signal    : ".$signalShortName_s."          \n".
                                      "#  CfgSet    : ".$pbCfgShortName_s."           \n".
                                      "#  CfgFile   : ".$fileRef_s."                  \n"
                                      );
                }
                # Get the clock base of the signal

                my $signalClockBase_s = 'PWM_TIME';

                if (defined $pwmSignal_ph->{'rba_IoExtCj950_ClockBase'})
                {
                  $signalClockBase_s = $pwmSignal_ph->{'rba_IoExtCj950_ClockBase'}{'content'};
                }

                # Get the customer name
                my $signalCustSpecName_s;
                if (defined $pwmSignal_ph->{'rba_IoExtCj950_CustSpecName'})
                {
                  $signalCustSpecName_s = $pwmSignal_ph->{'rba_IoExtCj950_CustSpecName'}{'content'};
                }

                # Get the pwm notification call back
                my $signalNotificationCallBack_s = 'NULL_PTR';
                if (defined $pwmSignal_ph->{'rba_IoExtCj950_Notification'})
                {
                    $signalNotificationCallBack_s = $pwmSignal_ph->{'rba_IoExtCj950_Notification'}{'content'};
                }
                my $signalOutProtectStrategy_s = 'SwitchOff';

                if (defined $pwmSignal_ph->{'rba_IoExtCj950_OutProtectStrategy'})
                {
                    $signalOutProtectStrategy_s = $pwmSignal_ph->{'rba_IoExtCj950_OutProtectStrategy'}{'content'};
                    if ($signalOutProtectStrategy_s eq 'NoProtect')
                    {
                         conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)                          \n"
                                        . "#                                                               \n"
                                        . "# CJ950 ASIC supports only Switch-Off or Current Limited Operation"
                                        . " incase of SCB. Thus it cannot be configured for 'NoProtect'.   \n"
                                        . "#                                                               \n"
                                        . "# Currently parsing :                                           \n"
                                        . "# Signal : [PWM] " . $signalShortName_s . "                     \n"
                                        . "#  CfgSet    : " . $pbCfgShortName_s . "                        \n"
                                        . "#  CfgFile   : " . $fileRef_s . "                               \n");
                    }
                }
                my $signalInitStrategy_s = CheckOptionalParameter(
                            $pwmSignal_ph->{'rba_IoExtCj950_InitStrategy'}{'content'});
                if(defined ($signalInitStrategy_s))
                {
                    if($signalInitStrategy_s eq 'PwrOnReset')
                    {
                         conf_process::Exit("# ERROR (rba_IoExtCj950_EcucProc.pm)                         \n"
                                        . "#                                                              \n"
                                        . "# No power stages that support PWM signals can be configured for "
                                        . " Power-On reset for Init Strategy. Only Any Reset is allowed.  \n"
                                        . "# Currently parsing :                                          \n"
                                        . "# Signal : [PWM] " . $signalShortName_s . "                    \n"
                                        . "#  CfgSet    : " . $pbCfgShortName_s . "                       \n"
                                        . "#  CfgFile   : " . $fileRef_s . "                              \n");
                    }
                }
                my $signalOutDiagnosisCurrent_s;
                if (defined $pwmSignal_ph->{'rba_IoExtCj950_OutDiagCurrent'}{'content'})
                {
                    $signalOutDiagnosisCurrent_s = GetBooleanString(
                                      $pwmSignal_ph->{'rba_IoExtCj950_OutDiagCurrent'}{'content'});
                }
                # Add mandatory parameters to the signal hash
                $pwmSignals_h{$signalShortName_s} =
                {
                    'Connector'                 => \@signalConnector_a,
                    'IdleState'                 => $signalIdleState_s,
                    'InitDutyCycle'             => $signalInitDutyCycle_s,
                    'InitPeriod'                => $signalInitPeriod_s,
                    'InitStrategy'              => $signalInitStrategy_s,
                    'OutProtectStrategy'        => $signalOutProtectStrategy_s,
                    'ChannelClass'              => $signalChannelClass_s,
                    'ClockBase'                 => $signalClockBase_s,
                    'NotificationCallBack'      => $signalNotificationCallBack_s,
                    'DiagTestPulseDurActive'    => $signalTestPulseActive_s,
                    'DiagTestPulseDurIdle'      => $signalTestPulseIdle_s,
                    'MaxPeriod'                 => $signalMaxPeriod_s,
                    'MinPeriod'                 => $signalMinPeriod_s,
                    'Polarity'                  => $signalPolarity_s,
                    'McuPwmPolarity'            => $mcuPwmPolarity_s,
                    'CustSpecificName'          => $signalCustSpecName_s,
                    'OpenLoadDiagnosis'         => 'Enabled',
                    'OutDiagnosisCurrent'       => $signalOutDiagnosisCurrent_s
                };
                # Store the Pwm signal
                push(@pwmSigCollect_a,$signalShortName_s);
                # Check for doubel use of power stage
                foreach my $signalConnector_ph ( @{ $pwmSignal_ph->{'rba_IoExtCj950_Connector'}})
                {
                    my $signalConnector_s = $signalConnector_ph->{'content'};
                    my $powerStageNumber_s = GetPowerStageNum($signalConnector_s);
                    my $chipNum_s = GetChipNum( $signalConnector_s);
                    if (exists $configResult_h{$pbCfgShortName_s}
                         {'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}{'TypeOfSignal'})
                    {
                      my $SignalType_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                                   {$powerStageNumber_s}{'TypeOfSignal'};
                      my $SignalName_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                                  {$powerStageNumber_s}{'SignalName'};
                      my $FileRef_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                                  {$powerStageNumber_s}{'FileRef'};
                      conf_process::Exit(   "# ERROR rba_IoExtCj950 :  double use of a powerstage       \n"
                                . "#                                                                  \n"
                                . "# Power stage configured for ".$signalShortName_s." is configured for"
                                . " the below signal \n"
                                . "#                                                                  \n"
                                . "# Signal details :                                                 \n"
                                . "# Config Set : ".$pbCfgShortName_s."                               \n"
                                . "#  Signal Name : " . $SignalName_s . "                             \n"
                                . "#  Signal type : " . $SignalType_s . "                             \n"
                                . "#  Stage Number : " . $powerStageNumber_s . "                      \n"
                                . "#  File Ref : " . $FileRef_s . "                                   \n"
                                );
                    }

                    # Check for powerstages not supporting the disabling of output diagnosis current
                    if(defined $signalOutDiagnosisCurrent_s)
                    {
                        if(($signalOutDiagnosisCurrent_s eq 'false') &&
                                     ($pwrStageInfo{$powerStageNumber_s}{'OUT_DIAG_CURRENT_DISABLE'} eq 'NOT_ALLOWED'))
                        {
                           conf_process::Exit("# ERROR rba_IoExtCj950 : Output Diagnosis Current cannot be disabled!\n"
                                         . "# Powerstage : ".$signalConnector_s.", configured under the PWM signal \n"
                                         . "# ".$signalShortName_s.", cannot be disabled for diagnosis current.    \n"
                                         . "#                                                                      \n"
                                         . "# Signal [PWM] : ".$signalShortName_s."                                \n"
                                         . "#                                                                      \n"
                                         . "# Connector : ".$signalConnector_s."                                   \n"
                                         . "#                                                                      \n"
                                         . "# Currently parsing :                                                  \n"
                                         . "#  CfgSet    : " . $pbCfgShortName_s . "                               \n"
                                         . "#  CfgFile   : " . $fileRef_s . "                                      \n");
                        }
                    }
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                {'TestPulseActiveTime'}= $signalTestPulseActive_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                {'TestPulseIdleTime'}= $signalTestPulseIdle_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                {'InitDutyCycle'}= $signalInitDutyCycle_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                {'InitPeriod'}= $signalInitPeriod_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                 {'Polarity'}= $signalPolarity_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                {'OutProtectStrategy'}= $signalOutProtectStrategy_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                    {'TypeOfSignal'}= 'PWM_USED';
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                     {'SignalName'}= $signalShortName_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                {'SignalConnector'}= \@signalConnector_a;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                       {'FileRef'}= $fileRef_s;
                    $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}{$powerStageNumber_s}
                                {'OutDiagnosisCurrent'}= $signalOutDiagnosisCurrent_s;
                } # Check for double use of power stage

            } # end of foreach my $pwmSignal_ph (@{$postBuildConfig_ph->{'rba_IoExtCj950_SignalPwm'}})
        }# end of if(defined($postBuildConfig_ph->{'rba_IoExtCj950_SignalPwm'}))

         # Check if this PostBuild configuration have stage specific configuration
        if(defined($postBuildConfig_ph->{'rba_IoExtCj950_StageSpecific'}))
        {
            # Loop over all available power stage specific configuration
            foreach my $stageSpecific_ph (@{$postBuildConfig_ph->{'rba_IoExtCj950_StageSpecific'}})
            {
                #Get the shortname of stage specific container
                my $stagelShortName_s = $stageSpecific_ph->{'rba_IoExtCj950_StageSpecific__KEY'}{'content'};
                # Check if short name is valid
                if($stagelShortName_s !~ /^STAGE_(\d+)_(\d+)$/)
                {
                    conf_process::Exit(   "# ERROR rba_IoExtCj950 :  Invalid device short name stage configuration \n"
                                        . "#                                                                       \n"
                                        . "#                                                                       \n"
                                        . "# Expected schema is as follows:                                        \n"
                                        . "# Eg. For power stage 11 and chip 1:STAGE_01_11                         \n"
                                        . "# Configuration details :                                               \n"
                                        . "#  Config set Name : " . $pbCfgShortName_s . "                          \n"
                                        . "#  Device name : " . $stagelShortName_s . "                             \n"
                                       );
                }
                $stagelShortName_s =~ m/^STAGE_(\d+)_(\d+)$/;
                # Get the chip number
                my $chipNum_s = sprintf($1);
                if('false' eq CheckForValidChip($chipNum_s,$numDeviceConfigured_h{$pbCfgShortName_s}))
                {
                    conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)            \n"
                                . "#                                                      \n"
                                . "# wrong content for -stage specific short name-        \n"
                                . "#  - chip number is greater than total chip configured \n"
                                . "#                                                      \n"
                                . "# stage short name :  " . $stagelShortName_s . "       \n"
                                . "#                                                      \n"
                                . "#                                                      \n"
                                . "# currently parsing :                                  \n"
                                . "#  CfgSet    : " . $pbCfgShortName_s . "               \n");
                }
                # Get the power stage number
                my $powerStageNum_s = sprintf($2);
                # open load diagnosis configuration is allowed for only  for 11..18 power stages
                if(!($powerStageNum_s >= 11) && ($powerStageNum_s <= 18))
                {
                    conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                           \n"
                                . "#                                                                     \n"
                                . "#    wrong content for -stage specific short name-                     \n"
                                . "#  - open load diagnosis current is allowed only for OUT11 to OUT18   \n"
                                . "#                                                                     \n"
                                . "# stage short name :  " . $stagelShortName_s . "                      \n"
                                . "#                                                                     \n"
                                . "#                                                                     \n"
                                . "# currently parsing :                                                 \n"
                                . "#  CfgSet    : " . $pbCfgShortName_s . "                              \n"
                                );
                }
                # Get the open load diagnosis current configuration
                my $openLoadDiagnosisCurrent_s;
                if(defined $stageSpecific_ph->{'rba_IoExtCj950_DiagCurrent'}{'content'})
                {
                   $openLoadDiagnosisCurrent_s = $stageSpecific_ph->{'rba_IoExtCj950_DiagCurrent'}{'content'};
                }
                else
                {
                    conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                           \n"
                                    . "#                                                                     \n"
                                    . "#    Open load diagnosis current configuration is missing             \n"
                                    . "#    for stage short name :  " . $stagelShortName_s . "               \n"
                                    . "#                                                                     \n"
                                    . "#                                                                     \n"
                                    . "# currently parsing :                                                 \n"
                                    . "#  CfgSet    : " . $pbCfgShortName_s . "                              \n"
                                    );
                }
                $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}{$chipNum_s}
                                                {$powerStageNum_s}{'OpenLoadDiagnosis'} = $openLoadDiagnosisCurrent_s;
            } # end of foreach my $stageSpecific_ph (@{$postBuildConfig_ph->{'rba_IoExtCj950_StageSpecific'}})
            # Loop over all available power stage specific configuration
            foreach my $stageSpecific_ph (@{$postBuildConfig_ph->{'rba_IoExtCj950_StageSpecific'}})
            {
                #Get the short name of stage specific container
                my $stageShortName_s = $stageSpecific_ph->{'rba_IoExtCj950_StageSpecific__KEY'}{'content'};
                $stageShortName_s =~ m/STAGE_(\d+)_(\d+)/;
                # Get the chip number
                my $chipNum_s = sprintf($1);
                # Get the power stage number
                my $powerStageNum_s = sprintf($2);
                # Get the open load diagnosis current configuration
                my $openLoadDiagnosisCurrent_s;
                if(defined $stageSpecific_ph->{'rba_IoExtCj950_DiagCurrent'}{'content'})
                {
                    $openLoadDiagnosisCurrent_s = $stageSpecific_ph->{'rba_IoExtCj950_DiagCurrent'}{'content'};
                }
                # check if any dio,pwm or cdrv signal is configured for this power stage
                if (defined $configResult_h{$pbCfgShortName_s}
                                                  {'PowerstageSpecific'}{$chipNum_s}{$powerStageNum_s}{'TypeOfSignal'})
                {
                    my $siganlType = $configResult_h{$pbCfgShortName_s}
                                                   {'PowerstageSpecific'}{$chipNum_s}{$powerStageNum_s}{'TypeOfSignal'};
                    validateOlDiagnosisCurrentConfiguration(\%configResult_h,$postBuildConfig_ph,$pbCfgShortName_s,
                                                              $stageShortName_s,$openLoadDiagnosisCurrent_s);
                    # Get the signal name
                    my $signalName_s = $configResult_h{$pbCfgShortName_s}{'PowerstageSpecific'}
                                        {$chipNum_s}{$powerStageNum_s}{'SignalName'};
                    if($siganlType eq 'DIO_USED')
                    {
                        $dioSignals_h{$signalName_s}{'OpenLoadDiagnosis'} = $openLoadDiagnosisCurrent_s;
                    }
                    elsif($siganlType eq 'PWM_USED')
                    {
                        $pwmSignals_h{$signalName_s}{'OpenLoadDiagnosis'} = $openLoadDiagnosisCurrent_s;
                    }
                    elsif($siganlType eq 'CDRV_USED')
                    {
                        $cdrvSignals_h{$signalName_s}{'OpenLoadDiagnosis'} = $openLoadDiagnosisCurrent_s;
                    }
                }
            } # end of foreach my $stageSpecific_ph (@{$postBuildConfig_ph->{'rba_IoExtCj950_StageSpecific'}})

        } # end of if(defined($postBuildConfig_ph->{'rba_IoExtCj950_StageSpecific'}))
        # Add all signals for this PostBuild configuration to the result hash.
        $configResult_h{$pbCfgShortName_s}{'rba_IoExtCj950_DioSignals'}  = \%dioSignals_h;
        $configResult_h{$pbCfgShortName_s}{'rba_IoExtCj950_PwmSignals'}  = \%pwmSignals_h;
        $configResult_h{$pbCfgShortName_s}{'rba_IoExtCj950_CdrvSignals'} = \%cdrvSignals_h;
        $configResult_h{$pbCfgShortName_s}{'rba_IoExtCj950_PvmtSignals'} = \%pvmtSignals_h;
    } # end of foreach my $postBuildConfig_ph (sort(@{$config_ph}))
    # Calculate the Dio signal's ID
    foreach my $dioSignal_s (sort @dioSigCollect_a)
    {
        # Note: If a Dio signal exists in multiple PostBuild configurations it shall always have the same signal ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if (!exists( $dioSignalIds_h{$dioSignal_s}))
        {
            # Add the dio signal to the hash of Pwm signal IDs and assign the highest possible signal ID to it.
            $dioSignalIds_h{$dioSignal_s} = keys( %dioSignalIds_h);
        }
    }

    # Calculate the PWM signal's ID
    foreach my $pwmSignal_s (sort @pwmSigCollect_a)
    {
        # Note: If a Pwm signal exists in multiple PostBuild configurations it shall always have the same signal ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if (!exists( $pwmSignalIds_h{$pwmSignal_s}))
        {
           # Add the PWM signal to the hash of Pwm signal IDs and assign the highest possible signal ID to it.
           $pwmSignalIds_h{$pwmSignal_s} = keys( %dioSignalIds_h) + keys( %pwmSignalIds_h);
        }
    }
    foreach my $cdrvSignal_s (sort @cdrvSigCollect_a)
    {
        # Note: If a Cdrv signal exists in multiple PostBuild configurations it shall always have the same signal ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if (!exists( $cdrvSignalIds_h{$cdrvSignal_s}))
        {
            # Add the CDRV signal to the hash of Cdrv signal IDs and assign the highest possible signal ID to it.
            $cdrvSignalIds_h{$cdrvSignal_s} = keys( %dioSignalIds_h)+keys( %pwmSignalIds_h)+keys( %cdrvSignalIds_h);
        }
    }
    # Calculate Pvmt signal Ids
    foreach my $pvmtSignal_s (sort @pvmtSigCollect_a)
    {
        # Note: If a Dio signal exists in multiple PostBuild configurations it shall always have the same signal ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if (!exists( $pvmtSignalIds_h{$pvmtSignal_s}))
        {
            # Add the dio signal to the hash of Pwm signal IDs and assign the highest possible signal ID to it.
            $pvmtSignalIds_h{$pvmtSignal_s} = keys( %pvmtSignalIds_h);
         }
    }
    $signalIDResult_h{'dioSignalIDs'}  = \%dioSignalIds_h;
    $signalIDResult_h{'pwmSignalIDs'}  = \%pwmSignalIds_h;
    $signalIDResult_h{'cdrvSignalIDs'} = \%cdrvSignalIds_h;
    $signalIDResult_h{'pvmtSignalIDs'} = \%pvmtSignalIds_h;
    $signalIDResult_h{'Maximum_SignalIDs'} = keys( %dioSignalIds_h) + keys( %pwmSignalIds_h)+  keys( %cdrvSignalIds_h);
    $signalIDResult_h{'Maximum_DioSignalIDs'} = keys( %dioSignalIds_h);
    $signalIDResult_h{'Maximum_PwmSignalIDs'} = keys( %pwmSignalIds_h);
    $signalIDResult_h{'Maximum_CdrvSignalIDs'}= keys( %cdrvSignalIds_h);
    $signalIDResult_h{'Maximum_PvmtSignalIDs'}= keys( %pvmtSignalIds_h);
    return (\%configResult_h,\%signalIDResult_h,\%numDeviceConfigured_h, $isDioPushedToExtLib_s);
}
#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the individual ID from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
#
# Example:
# Input:   "IoExtCj950_ConfigSet_4cyl"
# Returns: "_4cyl"
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
    my $nameAction_s          = $_[0];
    my $namePostBuildDataSet_s  = $_[1];


    # Store supplied information

    my $nameVariant_s;

    if ($namePostBuildDataSet_s =~ /^rba_IoExtCj950_ConfigSet$/)
    {
        $nameVariant_s = "";
    }
    elsif ($namePostBuildDataSet_s =~ /^rba_IoExtCj950_ConfigSet(_.+)$/)
    {
        $nameVariant_s = $1;
    }
    else
    {
        conf_process::Exit("ERROR ($nameAction_s): \"$namePostBuildDataSet_s\" ".
                           "is not a valid post-build configuration name!\n".
                           "Valid names are: rba_IoExtCj950_ConfigSet or rba_IoExtCj950_ConfigSet_<PostbuildName>.");
    }
    # Return the result
    return $nameVariant_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GetChipNum: Extracts the hardware port number from the 'Connector' tag of the signal
#
# Parameters:
# $_[0]: Connector string from the ECU configuration [IN]
#
# Returns the hardware IC number
# Example "Cj950_01_15" -> 01
#----------------------------------------------------------------------------------------------------------------------
sub GetChipNum
{
    my $connector_s = $_[0];
    if (defined $connector_s)
    {

        $connector_s =~ /^CJ950\_(\d\d)\_(\d\d)$/;

        if(defined $1)
        {
            return sprintf($1);
        }
        else
        {
           conf_process::Exit("# ERROR rba_IoExtCj950 :                               \n".
                           "#                                                           \n".
                           "# connector of power stage signal violates naming scheme    \n".
                           "# WRONG    value : $connector_s\n".
                           "#                                                           \n".
                           "# Expected schema is as follows                             \n".
                           "# For PS10 of chip 1 : CJ950_01_10                          \n".
                           "#                                                           \n"
                          );
        }
    }

}
#----------------------------------------------------------------------------------------------------------------------
# GetPvmtChipNum: Get the chip configured for the Pvmt signal
#
# Parameters:
# $_[0]: Connector string from the ECU configuration [IN]
#
# Returns the hardware IC number
# Example "Cj950_01" -> 01
#----------------------------------------------------------------------------------------------------------------------
sub GetPvmtChipNum
{
    my $connector_s = $_[0];
    if (defined $connector_s)
    {
        $connector_s =~ /^CJ950\_(\d\d)$/;
        if(defined $1)
        {
            return sprintf($1);
        }
        else
        {
          conf_process::Exit("# ERROR rba_IoExtCj950 :                                  \n".
                           "#                                                           \n".
                           "# connector of PVMT signal violates naming scheme           \n".
                           "# WRONG    value : $connector_s\n".
                           "#                                                           \n".
                           "# Expected scheme is as follows                             \n".
                           "# For first chip : CJ950_01                                 \n".
                           "#                                                           \n"
                          );
        }
    }
}
#----------------------------------------------------------------------------------------------------------------------
# GetPowerStageNum: Extracts the hardware pin number from the 'Connector' tag of the signal
#
# Parameters:
# $_[0]: Connector string from the ECU configuration [IN]
#
# Returns the hardware pin number of the choosen IC
# Example "Cj950_08_01" -> 01
#----------------------------------------------------------------------------------------------------------------------
sub GetPowerStageNum
{
    my $connector_s = uc $_[0];
    my $SigBit_s;
    $connector_s =~/^CJ950\_(\d\d)\_(\d\d)$/;
    if(defined $2)
    {
        $SigBit_s = $2;
    }
    else
    {
         conf_process::Exit("# ERROR rba_IoExtCj950 :                                   \n".
                           "#                                                           \n".
                           "# connector of power stage signal violates naming scheme    \n".
                           "# WRONG    value : $connector_s\n".
                           "#                                                           \n".
                           "# Expected scheme is as follows                             \n".
                           "# For PS10 of chip 1 : CJ950_01_10                          \n".
                           "#                                                           \n"
                          );
    }
    return ($SigBit_s)
}
#----------------------------------------------------------------------------------------------------------------------
# CheckForValidChip: To Check for valid chip in the signal container
#
# Parameters:
# $_[0]: Configured chip num
# $_[1]: Total number of devices configured in the configuration set.
# Returns 'true' - If chip is valid
#         'false' - If chip is invalid
#----------------------------------------------------------------------------------------------------------------------
sub CheckForValidChip
{
    my $chiNum_s = $_[0];
    my $numChipConfigured = $_[1];
    if(($chiNum_s > 0) && ($chiNum_s <= $numChipConfigured))
    {
        return 'true';
    }
    else
    {
        return 'false';
    }
}
#----------------------------------------------------------------------------------------------------------------------
# CheckForValidPowerStage: To Check for valid power stage
#
# Parameters:
# $_[0]: Configured power stage number
# Returns 'true' - If Power stage  is valid
#         'false' - If power stage is invalid
#----------------------------------------------------------------------------------------------------------------------
sub CheckForValidPowerStage
{
    my $powerStageNumber_s = $_[0];
    if(($powerStageNumber_s > 0) && ($powerStageNumber_s <= 18))
    {
        return 'true';
    }
    else
    {
        return 'false';
    }
}
#----------------------------------------------------------------------------------------------------------------------
#Check parameters ()
#  To check if the parameters defined as optional are present.
#
#  $_[0]: parameter to be checked
# return: value if parameter defined else return undef
#----------------------------------------------------------------------------------------------------------------------
sub CheckOptionalParameter
{
    my $result;
    if (exists($_[0]))
    {
        if (defined($_[0]))
        {
            $result = $_[0];
        }
    }
    return ($result)
}
#----------------------------------------------------------------------------------------------------------------------
# PrepareMscCommands: prepare hash with MSC commands
#
# Parameters:
# $_[0]: Hash containing the number of chips configured in data sets [IN]
# $_[0]: Post build configurationset name [IN]
#
# Returns:
# - Hash containing all supported MSC-commands
#
#   'rba_Msc_Cmd__KEY'                       =>
#   'rba_Msc_CommandDescription'             => optional parameter
#   'rba_Msc_CmdDev'                         => Cj950
#   'rba_Msc_CmdNrUsFrms'                    => depending on command
#   'rba_Msc_CmdNotif'                       => optional call back function name
#
#----------------------------------------------------------------------------------------------------------------------
sub PrepareMscCommands
{
    my $numChips_ph     = $_[0];
    my $nameDataSet_s = $_[1];
    my @arrOfMsc = ();
    my $rba_IoExtCj950_WR_CONFIGREG1_Init = 0x01;
    my $rba_IoExtCj950_WR_CONFIGREG2_Init = 0x02;
    my $rba_IoExtCj950_WR_CONFIGREG3_Init = 0x04;
    my $rba_IoExtCj950_WR_CONFIGREG4_Init = 0x0D;
    my $rba_IoExtCj950_WR_CONFIGREG1516_Init = 0x07;
    my $rba_IoExtCj950_WR_RST_Init = 0x08;
    my $rba_IoExtCj950_WR_START_Init = 0x0B;
    # Read CONFIG_REG1,REG2,REG3,REG4
    my $rba_IoExtCj950_RD_CFG_Init = 0x1E10;
    # Read DIAREG1..5
    my $rba_IoExtCj950_RD_DIAG_Init = 0x1F13;
    my $rba_IoExtCj950_RD_CFG4_Init = 0x210;
    #  Read DiagReg6,7
    my $rba_IoExtCj950_RD_PVMT_Init = 0xD3;
    # Prepare MSC commands for the available chips
    for (my $index = 1; $index <= ($numChips_ph->{$nameDataSet_s}) ; $index++)
    {
        my $strDev_s = 'CJ950_'.sprintf("%02u",$index);
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_WR_CONREG1"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "0"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_WR_CONFIGREG1_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_WR_CONREG2"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "0"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_WR_CONFIGREG2_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_WR_CONREG3"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "0"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_WR_CONFIGREG3_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_WR_CONREG4"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "0"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdPrio     => {content => "1"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_WR_CONFIGREG4_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_WR_CONREG4_ABE_IMPACT"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "0"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdPrio     => {content => "1"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_WR_CONFIGREG4_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_WR_CONREG1516"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "0"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdPrio     => {content => "1"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_WR_CONFIGREG1516_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_WR_CONREG1516_TSTPLS"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "0"},
                            rba_Msc_CmdNotif    => {content => "rba_IoExt" . $strDev_s .
                                                                           "_Cfg_WrConreg1516TstPls_SeqCallBack"},
                            rba_Msc_CmdPrio     => {content => "1"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_WR_CONFIGREG1516_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_WR_RST"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "0"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_WR_RST_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_WR_START"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "0"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_WR_START_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc,{
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_RD_CONREGS"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "4"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_RD_CFG_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_RD_DIAREGS"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "5"},
                            rba_Msc_CmdNotif    => {content => "rba_IoExt" . $strDev_s . "_Cfg_ReadDiag_SeqCallBack"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_RD_DIAG_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_RD_CONFIG4"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "1"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_RD_CFG4_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_RD_PVMT_CONFIG"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "1"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdPrio     => {content => "1"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_RD_CFG4_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_RD_PVMT"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "2"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdPrio     => {content => "1"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_RD_PVMT_Init},
                        };
        # Command request(s) to MSC
        push @arrOfMsc, {
                            rba_Msc_Cmd__KEY    => {content => "rba_IoExt" . $strDev_s . "_RD_DIAREG67"},
                            rba_Msc_CmdDev      => {content => $strDev_s},
                            rba_Msc_CmdNrUsFrms => {content => "2"},
                            rba_Msc_CmdNotif    => {content => "NULL_PTR"},
                            rba_Msc_CmdInit     => {content => $rba_IoExtCj950_RD_PVMT_Init},
                        };
       }
    return (\@arrOfMsc) ;
}
#----------------------------------------------------------------------------------------------------------------------
# PrepareMscSiganals: prepare hash with MSC commands
#  $_[0]: $nameAction_s
#  $_[1]: $ecucParameters_ph -> hash with signal parameters
#  $_[2]: Device name
#  return: hash with requested by MSC parameters
#  rba_Msc_Sig
#  rba_Msc_SigBits
#  rba_Msc_SigDev
#  rba_Msc_SigInit
#  rba_Msc_SigShOff
#  rba_Msc_SigSrc
#----------------------------------------------------------------------------------------------------------------------
sub PrepareMscSignals
{
    my $nameAction_s      = $_[0];
    my $configSet_ph      = $_[1];
    my $strDev_s          = $_[2];
    my @SigParam_a = ();
    # MSC control bit positions for the power stages.
    my %pwrStageInfo =
    (
        '01'  =>    { MSC_BITPOS        => 0},
        '02'  =>    { MSC_BITPOS        => 8},
        '03'  =>    { MSC_BITPOS        => 1},
        '04'  =>    { MSC_BITPOS        => 9},
        '05'  =>    { MSC_BITPOS        => 2},
        '06'  =>    { MSC_BITPOS        => 10},
        '07'  =>    { MSC_BITPOS        => 3},
        '08'  =>    { MSC_BITPOS        => 11},
        '09'  =>    { MSC_BITPOS        => 4},
        '10'  =>    { MSC_BITPOS        => 12},
        '11'  =>    { MSC_BITPOS        => 5},
        '12'  =>    { MSC_BITPOS        => 13},
        '13'  =>    { MSC_BITPOS        => 6},
        '14'  =>    { MSC_BITPOS        => 14},
        '17'  =>    { MSC_BITPOS        => 7},
        '18'  =>    { MSC_BITPOS        => 15}
    );
    # Check if this PostBuild configuration contains any DIO signals
    if (defined($configSet_ph->{'rba_IoExtCj950_DioSignals'}))
    {
        my $SigPowerStage_s;
        # Loop over all available Dio signal configurations
        foreach my $ecucDioSignal_s (sort(keys(%{$configSet_ph->{'rba_IoExtCj950_DioSignals'}})))
        {
            # Send only data frame controlled signals to MSC
            if($configSet_ph->{'rba_IoExtCj950_DioSignals'}{$ecucDioSignal_s}{'ControlType'} eq 'DATA_FRAME')
            {
                my @BitPosition_a;
                if (defined ($configSet_ph->{'rba_IoExtCj950_DioSignals'}{$ecucDioSignal_s}{'Connector'}))
                {
                    my @Connector_a = @{$configSet_ph->{'rba_IoExtCj950_DioSignals'}{$ecucDioSignal_s}
                                                                           {'Connector'}};
                    # Get the chip number of master power stage
                    my $chipNum_s = GetChipNum($Connector_a[0]);
                    foreach my $Connector_s (@Connector_a)
                    {
                        $SigPowerStage_s = GetPowerStageNum($Connector_s);
                        # Generate the bit position array
                        foreach my $Bitpos_Cnt_s (sort(keys(%pwrStageInfo)))
                        {
                            if ($SigPowerStage_s == $Bitpos_Cnt_s)
                            {
                                my $BitPosition = $pwrStageInfo{$Bitpos_Cnt_s}{'MSC_BITPOS'};
                                push (@BitPosition_a, {'content' => $BitPosition });
                            }
                        }
                     }
                     # Get the init state of Dio signal
                     my $InitState_s = GetInitState(($configSet_ph->{'rba_IoExtCj950_DioSignals'}{$ecucDioSignal_s}
                                                                                     {'InitState'}));
                     # Update the dio signal info to msc signal array
                     push @SigParam_a,{
                                          rba_Msc_Sig__KEY => {content => $ecucDioSignal_s},
                                          rba_Msc_SigBit => \@BitPosition_a,
                                          rba_Msc_SigDev => {content => $strDev_s."_".$chipNum_s},
                                          rba_Msc_SigInit => {content => $InitState_s},
                                          rba_Msc_SigShOff => {content => '1'},
                                          rba_Msc_SigSrc => {content => 'GPIO'},
                                       };
                }
            }
        } # end of foreach my $ecucDioSignal_s (sort(keys(%{$configSet_ph->{'rba_IoExtCj950_DioSignals'}})))
    }# end of if (defined($configSet_ph->{'rba_IoExtCj950_DioSignals'}))
    # Push the CDRV signal information.
    if (defined($configSet_ph->{'rba_IoExtCj950_CdrvSignals'}))
    {
        my $SigPowerStage_s;
        # Loop over all available Dio signal configurations
        foreach my $ecucCdrvSignal_s (sort(keys(%{$configSet_ph->{'rba_IoExtCj950_CdrvSignals'}})))
        {
            my @BitPosition_a;
            if (defined ($configSet_ph->{'rba_IoExtCj950_CdrvSignals'}{$ecucCdrvSignal_s}{'Connector'}))
            {
                my @Connector_a = @{$configSet_ph->{'rba_IoExtCj950_CdrvSignals'}{$ecucCdrvSignal_s}{'Connector'}};
                # Get the chip number of master power stage
                my $chipNum_s = GetChipNum($Connector_a[0]);
                foreach my $Connector_s (@Connector_a)
                {
                    $SigPowerStage_s = GetPowerStageNum($Connector_s);
                    # Generate the bit position array
                    foreach my $Bitpos_Cnt_s (sort(keys(%pwrStageInfo)))
                    {
                        if ($SigPowerStage_s == $Bitpos_Cnt_s)
                        {
                            my $BitPosition = $pwrStageInfo{$Bitpos_Cnt_s}{'MSC_BITPOS'};
                            push (@BitPosition_a, {'content' => $BitPosition });
                        }
                    }
                 }
                 # Update the cdrv signal info to msc signal array
                 push @SigParam_a, {
                                      rba_Msc_Sig__KEY => {content => $ecucCdrvSignal_s},
                                      rba_Msc_SigBit => \@BitPosition_a,
                                      rba_Msc_SigDev => {content => $strDev_s."_".$chipNum_s},
                                      rba_Msc_SigShOff => {content => '1'},
                                      rba_Msc_SigSrc => {content => 'PWMOUT'},
                                    };
            }
        } # end of foreach my $ecucDioSignal_s (sort(keys(%{$configSet_ph->{'rba_IoExtCj950_CdrvSignals'}})))
    }
    # Push the Pwm signal information.
    if (defined($configSet_ph->{'rba_IoExtCj950_PwmSignals'}))
    {
        my $SigPowerStage_s;
        # Loop over all available Pwm signal configurations
        foreach my $ecucPwmSignal_s (sort(keys(%{$configSet_ph->{'rba_IoExtCj950_PwmSignals'}})))
        {
            my @BitPosition_a;
            if (defined ($configSet_ph->{'rba_IoExtCj950_PwmSignals'}{$ecucPwmSignal_s}{'Connector'}))
            {
                my @Connector_a = @{$configSet_ph->{'rba_IoExtCj950_PwmSignals'}{$ecucPwmSignal_s}
                                                                       {'Connector'}};
                # Get the chip number of master power stage
                my $chipNum_s = GetChipNum($Connector_a[0]);
                # Generate the bit position array
                foreach my $Connector_s (@Connector_a)
                {
                    $SigPowerStage_s = GetPowerStageNum($Connector_s);
                    foreach my $Bitpos_Cnt_s (sort(keys(%pwrStageInfo)))
                    {
                        if ($SigPowerStage_s == $Bitpos_Cnt_s)
                        {
                            my $BitPosition = $pwrStageInfo{$Bitpos_Cnt_s}{'MSC_BITPOS'};
                            push (@BitPosition_a, {'content' => $BitPosition });
                        }
                    }
                 }
                 # Update the dio signal info to msc signal array
                 push @SigParam_a, {
                                        rba_Msc_Sig__KEY => {content => $ecucPwmSignal_s},
                                        rba_Msc_SigBit => \@BitPosition_a,
                                        rba_Msc_SigDev => {content => $strDev_s."_".$chipNum_s},
                                        # signals are always lowside and thus 1 = IDLE.
                                        rba_Msc_SigInit => {content => '1'},
                                        rba_Msc_SigShOff => {content => '1'},
                                        rba_Msc_SigSrc => {content => 'PWMOUT'},
                                    };
            }
        } # end of foreach my $ecucDioSignal_s (sort(keys(%{$configSet_ph->{'rba_IoExtCj950_PwmSignals'}})))
    }
    return (\@SigParam_a);
}
#----------------------------------------------------------------------------------------------------------------------
# CheckParallelConnection: Check for valid parallel power stage configuration
#
# Parameters:
# $_[0]: Master power stage
# $_[1]: Slave power stage
# Returns - 1 - If parallel connection is allowed
#           0 - If parallel connection is not allowed
#-----------------------------------------------------------------------------------------------------------------------
sub CheckParallelConnection
{
    my $masterPowerstage_s = $_[0];
    my $parallelWith_s = $_[1];
    my %pwrStageInfo = %{$_[2]};
    my $returnValue_s = '1';
    # Convert it into integer
    $parallelWith_s = $parallelWith_s + 0;
    my %posParallelConn_h = ();
    @posParallelConn_h{@{$pwrStageInfo{$masterPowerstage_s}{POS_PARALLEL_WITH}}} = ();
    # Check If parallel powerstage connection is valid
    if (!exists($posParallelConn_h{$parallelWith_s}))
    {
        $returnValue_s = '0';
    }
}
#----------------------------------------------------------------------------------------------------------------------
# GetInitState: To convert the initial defined state (in string) to a boolean expression.
#
# Parameters:
# $_[0]: Initial state as active or idle
#
# Returns
# 0: ACTIVE
# 1 : IDLE
#-----------------------------------------------------------------------------------------------------------------------
sub GetInitState
{
    my $InitVal_s = uc $_[0];
    my $retval_s = '0';
    if (defined $InitVal_s)
    {
        if ($InitVal_s eq 'ACTIVE')
        {
            $retval_s = '0';
        }
        else
        {
            $retval_s = '1';
        }
    }
    else
    {
        $retval_s = '1';
    }
    return ($retval_s)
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

    return sprintf( "#define %-35s %s\n", $name_s, $value_s );
}
#----------------------------------------------------------------------------------------------------------------------
# GetMaxChipConfigured : To find the ma number of chip configured in single configuration set
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Reference to (already prepared) for the max number of devices configured in each config set [IN]
# return : Maximum number of devices configured in a single data set
#----------------------------------------------------------------------------------------------------------------------
sub GetMaxChipConfigured {
  my $config_ph = $_[0];
  my $numChips_ph = $_[1];
  my $MaxChipCfgd = 0;
  #loop around the parameters of the dataset
  foreach my $postBuildDataSetName (sort( keys( %{$config_ph})))
  {
      if($MaxChipCfgd < $numChips_ph->{$postBuildDataSetName})
      {
         $MaxChipCfgd = $numChips_ph->{$postBuildDataSetName};
      }
  }
  return sprintf("%x",$MaxChipCfgd);
}
#======================================================================================================================
#+=+=+ new concept for tracing testing flags BEGIN
#======================================================================================================================
#----------------------------------------------------------------------------------------------------------------------
# pushSignalConfig4TestedFlags2IoExtLib:
#     Pushes the given Signal-Configuration towards the IoExtLib for the tested-flags functionality.
#     Parameter 3 points to the Signal-Configuration, which has to be stored inside a hash.
#     Expected Format of the hash:
#         %allCfgSetSigs_h =
#         (
#             'rba_IoExtCj950_ConfigSet_4Cyl' =>
#             {
#                 'DEV_01' =>
#                 {
#                     'Cj950_1_100hz' =>
#                     {
#                         'sigLevelActive' => 'LOW',
#                         'tstdFlgsActive' => 5,
#                         'tstdFlgsDurMinActive' => 250,
#                         'tstdFlgsDurMinIdle' => 250,
#                         'tstdFlgsIdle' => 10,
#                         'type' => 'PWM'
#                     },
#                     'Cj950_1_high' =>
#                     {
#                         'tstdFlgsActive' => 5,
#                         'tstdFlgsDurMinActive' => 250,
#                         'tstdFlgsDurMinIdle' => 250,
#                         'tstdFlgsIdle' => 10,
#                         'type' => 'DIO'
#                     },
#                     ...
#                 },
#                 'DEV_02' =>
#                 {
#                     ...
#                 },
#                 ....
#             },
#             'rba_IoExtCj950_ConfigSet_6Cyl' =>
#             {
#                 ....
#             },
#             ...
#         );
#
# Parameters:
# $_[0]: Name of the Device [IN]
# $_[1]: Name of the Device-Driver-Component [IN]
# $_[2]: Reference to the hash with the Signal-Config [IN]
# $_[3]: Reference to the hash with the Signal-Config [IN]
#----------------------------------------------------------------------------------------------------------------------
sub pushSignalConfig4TestedFlags2IoExtLib
{
  my $dev_s               = $_[0];
  my $compName_s          = $_[1];
  my $allCfgSetSigs_ph    = $_[2];
  my $deviceData_ph       = $_[3];
  my %allCfgSetSigs_h     = %$allCfgSetSigs_ph; # get hash out of reference for better handling
  my %deviceData_h        = %$deviceData_ph;    # get hash out of reference for better handling
  my $rbaDestModuleName_s = "rba_IoExtLib";
  my @tstdFlgs_a = ();
  foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
  {
    my @tstdFlgsDev_a  = ();
    my @tstdFlgsDevices_a  = ();
    my %devices_h = %{ $allCfgSetSigs_h{$cfgSet_s} };
    foreach my $devNumb_s ( sort keys %devices_h )
    {
      my @tstdFlgSignalConfigs_a = ();
      my %devSignals_h = %{ $devices_h{$devNumb_s} };
      foreach my $sigName_s ( sort keys %devSignals_h )
      {
        my %sigData_h       = %{ $devSignals_h{$sigName_s} };
        my %tstdFlgConfig_h = ();
        if( defined $sigData_h{sigLevelActive} )
        {
          %tstdFlgConfig_h =
          (
            Module                               => $compName_s,
            rba_IoExtLib_TstdFlgsSignal__KEY     => { content => $sigName_s },
            rba_IoExtLib_TstdFlgsSigType         => { content => $sigData_h{type} },
            rba_IoExtLib_TstdFlgsBitsSigActive   => { content => $sigData_h{tstdFlgsActive} },
            rba_IoExtLib_TstdFlgsBitsSigIdle     => { content => $sigData_h{tstdFlgsIdle} },
            rba_IoExtLib_TstdFlgsDurMinSigActive => { content => $sigData_h{tstdFlgsDurMinActive} },
            rba_IoExtLib_TstdFlgsDurMinSigIdle   => { content => $sigData_h{tstdFlgsDurMinIdle} },
            rba_IoExtLib_TstdFlgsSigLevelActive  => { content => $sigData_h{sigLevelActive} },
          );
        }
        else
        {
          %tstdFlgConfig_h =
          (
            Module                               => $compName_s,
            rba_IoExtLib_TstdFlgsSignal__KEY     => { content => $sigName_s },
            rba_IoExtLib_TstdFlgsSigType         => { content => $sigData_h{type} },
            rba_IoExtLib_TstdFlgsBitsSigActive   => { content => $sigData_h{tstdFlgsActive} },
            rba_IoExtLib_TstdFlgsBitsSigIdle     => { content => $sigData_h{tstdFlgsIdle} },
            rba_IoExtLib_TstdFlgsDurMinSigActive => { content => $sigData_h{tstdFlgsDurMinActive} },
            rba_IoExtLib_TstdFlgsDurMinSigIdle   => { content => $sigData_h{tstdFlgsDurMinIdle} },
          );
        }
        push( @tstdFlgSignalConfigs_a, \%tstdFlgConfig_h );
      }# foreach my $sigName_s ( sort keys %devSignals_h )
      my %tstdFlgsDevices_h =
      (
        Module                         => $compName_s,
        rba_IoExtLib_TstdFlgsDev__KEY  => { content =>"DEV_".$devNumb_s},
        rba_IoExtLib_TstdFlgsSignal    => \@tstdFlgSignalConfigs_a,
      );
      push( @tstdFlgsDevices_a, \%tstdFlgsDevices_h );
    }# foreach my $devNumb_s ( sort keys %devices_h )
    my %tstdFlgsDev_h =
    (
      Module                         => $compName_s,
      rba_IoExtLib_TstdFlgs__KEY     => { content => $dev_s."_TSTDFLGS"},# postfix needed to avoid BCT-Error
      rba_IoExtLib_DeviceHeader        => { content => $deviceData_h{header4extLib} },
      rba_IoExtLib_DeviceDioIfDescName => { content => $deviceData_h{deviceDioIfDescr} },
      rba_IoExtLib_TstdFlgsDev       => \@tstdFlgsDevices_a,
    );
    push( @tstdFlgsDev_a, \%tstdFlgsDev_h );
    my $cfgSetNameDest_s = $cfgSet_s;
    $cfgSetNameDest_s =~ s/$compName_s/$rbaDestModuleName_s/;
    my %cfgSet_h =
    (
      Module                          => $compName_s,
      rba_IoExtLib_ConfigSet__KEY     => {content => $cfgSetNameDest_s},
      rba_IoExtLib_TstdFlgs           => [ @tstdFlgsDev_a ],
    );
    push( @tstdFlgs_a, \%cfgSet_h );
  } # foreach my $cfgSet_s ( sort keys %allCfgSetSigs_h )
  conf_process::Push
  (
    $rbaDestModuleName_s,
    [$rbaDestModuleName_s],
    {
      (
      rba_IoExtLib__KEY           => { content => $rbaDestModuleName_s },
      rba_IoExtLib_ConfigSet      => \@tstdFlgs_a,
      )
    },
    "/RB/RBA/$rbaDestModuleName_s/EcucModuleDefs"
  );
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateAbeImpactvalue: used to generate the init value for ABE impact configuration
#
# Parameters:
# $_[0]: abe impact control (DelayedOff /ImmediateOff)
# returns 0x10 - Immediate switch off
#         0x00 - Switch OFF after delay
#----------------------------------------------------------------------------------------------------------------------
sub GenerateAbeImpactvalue
{
    my $abeImpactCtrl_s = $_[0];
    my $returnval = 0;
    if($abeImpactCtrl_s eq 'DelayedOff')
    {
        $returnval = 0x00;
    }
    elsif ($abeImpactCtrl_s eq 'ImmediateOff')
    {
        $returnval = 0x10;
    }
    else
    {
         conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                                  \n"
                                  . "#                                                               \n"
                                  . "# Incorrect configuration of ABE impact                         \n"
                                  . "# delay on ABE =  ". $abeImpactCtrl_s."                         \n"
                                  . "# Allowed values are DelayedOff or ImmediateOff                 \n");
    }
    return ($returnval)
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateDelayInValue: used to generate the init value for DelayIn configuration
#
# Parameters:
# $_[0]: Configured DelayIn value
# returns 0x00 - short delay
#         0x01 - medium long delay
#         0x02 - medium short delay
#         0x03 - long delay
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDelayInValue
{
    my $delayInCtrl_s = $_[0];
    my $returnval = 0;
    if($delayInCtrl_s eq 'LongDelay')
    {
        $returnval = 0x03;
    }
    elsif ($delayInCtrl_s eq 'MediumLongDelay')
    {
        $returnval = 0x01;
    }
    elsif ($delayInCtrl_s eq 'MediumShortDelay')
    {
        $returnval = 0x02;
    }
    elsif ($delayInCtrl_s eq 'ShortDelay')
    {
        $returnval = 0x00;
    }
    else
    {
         conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                                  \n"
                                  . "#                                                               \n"
                                  . "# Incorrect configuration of DelayIn                            \n"
                                  . "# DelayIn configuration =  ". $delayInCtrl_s."                  \n"
                                  . "# Allowed values are LongDelay,MediumLongDelay,                 \n"
                                  . "# MediumShortDelay or ShortDelay                                \n");
    }
    return ($returnval)
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateDelayInGlitchFilterValue: used to generate Delay In glitch filter time configuration
#
# Parameters:
# $_[0]: DelayInGlitch filter time configuration
# returns 0x40 - Long glitch filter time
#         0x00 - Short glitch filter time
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDelayInGlitchFilterValue
{
    my $delayInGlitchFiltTime_s = $_[0];
    my $returnval = 0;
    if($delayInGlitchFiltTime_s eq 'LongFilterTime')
    {
        $returnval = 0x40;
    }
    elsif ($delayInGlitchFiltTime_s eq 'ShortFilterTime')
    {
        $returnval = 0x00;
    }
    else
    {
         conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                                  \n"
                                  . "#                                                               \n"
                                  . "# Incorrect configuration of DelayIn Clitch filter time         \n"
                                  . "# DelayIn Clitch filter time =  ". $delayInGlitchFiltTime_s."   \n"
                                  . "# Allowed values are LongFilterTime or ShortFilterTime          \n");
    }
    return ($returnval)
}
#----------------------------------------------------------------------------------------------------------------------
# Subroutine to convert MSCUpstreamfrequency configuration into a two bit value.
#
# Parameters:
# $_[0]: Configured MSC Upstream value
#
# Return Value :
# 0x0C : If divider is 16
# 0x00 : If divider is 32
# 0x04 : If divider is 64
# 0x08 : If dividre is 128
#----------------------------------------------------------------------------------------------------------------------
sub GenerateMSCUpstreamFreq
{
    my $Upsreamfreqdivider = $_[0];
    my $returnval=0;
    if ($Upsreamfreqdivider == 16)
    {
        $returnval = 0x0C;
    }
    if ($Upsreamfreqdivider == 32)
    {
        $returnval = 0x00;
    }
    if ($Upsreamfreqdivider == 64)
    {
        $returnval = 0x04;
    }
    if ($Upsreamfreqdivider == 128)
    {
        $returnval = 0x08;
    }
    return ($returnval)
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateReportFile: To generate the re port file
#
# Parameters:
# $_[0]: name action
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration data [IN]
# $_[4]: Reference to (already prepared) general configuration
# $_[5]: Reference to total number of chips configured
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReportFile
{
    my $nameAction_s                   = $_[0];
    my $dirScripts_s                   = $_[1];
    my $dirDestination_s               = $_[2];
    my $general_ph                     = $_[3];
    my $config_ph                      = $_[4];
    my $numChips_ph                    = $_[5];
    my $nameTemplateFile_s             = 'rba_IoExtCj950_report.rt';
    my $nameGenFile_s                  = 'rba_IoExtCj950_Report.txt';
    my $generalReport_s = '';
    my $contentsGenFile_s = '';
    my $deviceConfigReport_s = '';
    my $stageInfoReport_s = '';
    my $dioSignalInfo_s = '';
    my $pwmSignalInfo_s = '';
    my $cdrvSignalInfo_s = '';
    my $pvmtSignalInfo_s = '';
    my $olDiagnosisCurrentInfo_s = '';
    my $devicePictReport_s = '';

    # Load the template file
    conf_process::Log( "Loading template file \"$nameTemplateFile_s\".");
    $contentsGenFile_s = conf_process::GetFileContent( $nameAction_s,$dirScripts_s.$nameTemplateFile_s);
    if (defined ($config_ph))
    {
        $generalReport_s = GenearateGeneralInfoReport($general_ph);
        $devicePictReport_s = GenerateDevicePicturereport($config_ph);
        $deviceConfigReport_s = GenerateDeviceConfigurationReport($config_ph,$numChips_ph);
        $stageInfoReport_s = GenerateStageInfoReport($config_ph);
        $dioSignalInfo_s = GenerateDioSignalInfoReport($config_ph);
        $pwmSignalInfo_s = GeneratePwmSignalInfoReport($config_ph);
        $cdrvSignalInfo_s = GenerateCdrvSignalInfoReport($config_ph);
        $pvmtSignalInfo_s = GeneratePvmtSignalInfoReport($config_ph);
        $olDiagnosisCurrentInfo_s = GenerateOpenLoadDiagnosisCurrentInfoReport($config_ph);
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_DEVICE_PICTURE\/>/$devicePictReport_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_GENERAL_CFG\/>/$generalReport_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_DEVICE_CFG\/>/$deviceConfigReport_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_STAGE_CFG\/>/$stageInfoReport_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_DIOSIG_CFG\/>/$dioSignalInfo_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_PWMSIG_CFG\/>/$pwmSignalInfo_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_CDRVSIG_CFG\/>/$cdrvSignalInfo_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_PVMTSIG_CFG\/>/$pvmtSignalInfo_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTCJ950_OLDIAGCURRENT_CFG\/>/$olDiagnosisCurrentInfo_s/;
    }
    else
    {
        $contentsGenFile_s = "Cj950 Module is deactivated in the project.\n";
    }
    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}
#----------------------------------------------------------------------------------------------------------------------
# GenearateGeneralInfoReport: To generate the report for General configuration
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# Returns
# String - containing generalReport info
#----------------------------------------------------------------------------------------------------------------------
sub GenearateGeneralInfoReport
{
    my $general_ph = $_[0];
    my $generalReport_s = '';
    my %generalInfo =
    (
        '0'        => 'Disabled',
        '1'        => 'Enabled',
    );
    $generalReport_s .= "General Settings Configuration:\n";
    $generalReport_s .= "    Device Error Detection (DET)-".
                                         $generalInfo{$general_ph->{'rba_IoExtCj950_DevErrorDetect'}}."\n";
    $generalReport_s .= "    Version Info API -".
                                          $generalInfo{$general_ph->{'rba_IoExtCj950_VersionInfoApi'}}."\n";
    $generalReport_s .= "    DIO APIs -".
                                          $generalInfo{$general_ph->{'rba_IoExtCj950_DioApi'}}."\n";
    $generalReport_s .= "    PWM APIs -".
                                          $generalInfo{$general_ph->{'rba_IoExtCj950_PwmApi'}}."\n";
    $generalReport_s .= "    DIAG (Dio,Pwm,Cdrv) APIs -".
                                          $generalInfo{$general_ph->{'rba_IoExtCj950_DiagApi'}}."\n";
    $generalReport_s .= "    STM SUPPORT  -".
                                          $generalInfo{$general_ph->{'rba_IoExtCj950_StmApi'}}."\n";
    $generalReport_s .= "    PVMT APIs -".
                                          $generalInfo{$general_ph->{'rba_IoExtCj950_PvmtApi'}}."\n";

    $generalReport_s .= "\n";
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateDeviceConfigurationReport: To generate the report for device
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# $_[1]: Reference to (already prepared) num chips configuration [IN]
# Returns
# String - containing device configuration info
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDeviceConfigurationReport
{
    my $config_ph = $_[0];
    my $numChips_ph = $_[1];
    my $deviceConfigReport_s = '';
    my %abeImpactInfo_h =
    (
        'DelayedOff'  => 'Delayed Off (ABE and VDD monitoring disables OUT1..18 with Delay)',
        'ImmediateOff'=> 'Immediate (ABE and VDD monitoring disables OUT1..18 Immediately)',
    );
    my %delayInInfo_h =
    (
        'LongDelay'  => 'Long Delay',
        'MediumLongDelay'=> 'Medium long delay',
        'MediumShortDelay'=> 'Medium short delay',
        'ShortDelay'=> 'Short delay',
    );
    my %delayInGlitchFilterTime_h =
    (
        'LongFilterTime'  => 'Long filter time',
        'ShortFilterTime'=> 'Short filter time',
    );
    my %delayedReset_h =
    (
        'Yes'  => 'Delayed reset feature is enabled',
        'No'=> 'Delayed reset feature is disabled',
    );
    #loop around each configuration set
    foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    {
         $deviceConfigReport_s .= "Device Configuration Info for ".$postBuildConfigName_s."  :\n";
         $deviceConfigReport_s .= "    Number of Devices Configured : ".$numChips_ph->{$postBuildConfigName_s}."\n";
         my $deviceConfiguration_ph = $config_ph->{$postBuildConfigName_s}{'DeviceSpecific'};
         foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
         {
            my $deviceShortName_s = $deviceConfiguration_ph->{$deviceNumber_s}{'ShortName'};
            $deviceConfigReport_s .= "    Device configuration for ".$deviceShortName_s." :\n";
            my $abeImpact_s = $deviceConfiguration_ph->{$deviceNumber_s}{'AbeImpact'};
            $deviceConfigReport_s .= "        ABE Impact -".$abeImpactInfo_h{$abeImpact_s}."\n";
            my $delayIn_s = $deviceConfiguration_ph->{$deviceNumber_s}{'DelayIn'};
            $deviceConfigReport_s .= "        DelayIn configuration -".$delayInInfo_h{$delayIn_s}."\n";
            my $delayInGlitchFiltrTime_s = $deviceConfiguration_ph->{$deviceNumber_s}{'DelayInGlitchFilterTime'};
            $deviceConfigReport_s .= "        DelayIn Glitch filter time -".
                                                            $delayInGlitchFilterTime_h{$delayInGlitchFiltrTime_s}."\n";
            my $Out15DelayResetEnabled_s = $deviceConfiguration_ph->{$deviceNumber_s}{'Out15DelayResetEnabled'};
            $deviceConfigReport_s .= "        OUT15 Delayed Reset -".
                                                            $delayedReset_h{$Out15DelayResetEnabled_s}."\n";
            my $Out16DelayResetEnabled_s = $deviceConfiguration_ph->{$deviceNumber_s}{'Out16DelayResetEnabled'};
            $deviceConfigReport_s .= "        OUT16 Delayed Reset -".
                                                            $delayedReset_h{$Out16DelayResetEnabled_s}."\n";
            my $defaultInitValue_s = $deviceConfiguration_ph->{$deviceNumber_s}{'DftInitvalue'};
            $deviceConfigReport_s .= "        Default Init values for not configured power stages -".
                                                            $defaultInitValue_s."\n";
            my $extScbDiag_s = $deviceConfiguration_ph->{$deviceNumber_s}{'ExtScbDiag'};
            $deviceConfigReport_s .= "        Extended SCB diagnosis -".$extScbDiag_s."\n";
            my $upStreamDivider_s = $deviceConfiguration_ph->{$deviceNumber_s}{'MscUpStreamDivider'};
            $deviceConfigReport_s .= "        MSC upstream divider - Divider_".$upStreamDivider_s."\n";
            $deviceConfigReport_s .= "\n";
         }
    } # end of foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    return $deviceConfigReport_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateStageInfoReport: To generate the stage info report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# Returns
# String - containing power stages configured for each devices in the configuration set
#----------------------------------------------------------------------------------------------------------------------
sub GenerateStageInfoReport
{
    my $config_ph = $_[0];
    my $stageInfo_s = '';
    #loop around each configuration set
    foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    {
        $stageInfo_s .= "Power stages configured for ".$postBuildConfigName_s." :\n";
        my $deviceConfiguration_ph = $config_ph->{$postBuildConfigName_s}{'DeviceSpecific'};
        foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
        {
            my $deviceShortName_s = $deviceConfiguration_ph->{$deviceNumber_s}{'ShortName'};
            $stageInfo_s .= "  Device -  ".$deviceShortName_s." :\n";
            # Check If power stages are configured
            if(defined ($config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}{$deviceNumber_s}))
            {
                my $powerStageSpecific_ph = $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}
                                                                               {$deviceNumber_s};
                foreach my $powerStageNumber_s (sort(keys(%{$powerStageSpecific_ph})))
                {
                    if(defined $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}{$deviceNumber_s}
                                                 {$powerStageNumber_s}{'TypeOfSignal'})
                    {
                        my $SignalType_s = $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}{$deviceNumber_s}
                                                 {$powerStageNumber_s}{'TypeOfSignal'};
                        my $SignalName_s = $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}{$deviceNumber_s}
                                                {$powerStageNumber_s}{'SignalName'};
                        $stageInfo_s .= "      Stage : [$powerStageNumber_s]  [$SignalType_s]  [$SignalName_s] \n";
                    }
                } # end of foreach my $powerStageNumber_s (sort(keys(%{$powerStageSpecific_ph})))
            }
            else
            {
                $stageInfo_s .= "      None -  \n";
            }
        } # end of foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
    } # end of foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    return $stageInfo_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateDioSignalInfoReport: To generate the dio signal info report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# Returns
# String - containing dio signal information for the configuration sets
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDioSignalInfoReport
{
    my $config_ph = $_[0];
    my $dioSignalInfo_s = '';
    foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    {
        $dioSignalInfo_s .= "Dio signals configured for ".$postBuildConfigName_s." :\n";
        my $diosigconf_ph = $config_ph->{$postBuildConfigName_s}->{'rba_IoExtCj950_DioSignals'};
        # Check if we have Dio signals
        if(defined $diosigconf_ph)
        {
            foreach my $nameDioSignal_s(sort(keys(%$diosigconf_ph)))
            {
                $dioSignalInfo_s .= " Signal Name - $nameDioSignal_s\n";
                my $masterConnector_s = $diosigconf_ph->{$nameDioSignal_s}->{'Connector'}[0];
                $dioSignalInfo_s .= "   Connected to : $masterConnector_s \n";
                foreach my $sigConnector_s (@{$diosigconf_ph->{$nameDioSignal_s}->{'Connector'}})
                {
                  if($masterConnector_s ne $sigConnector_s)
                  {
                      $dioSignalInfo_s .= "                  $sigConnector_s \n";
                  }

                }
                my $customerSpecificName_s = $diosigconf_ph->{$nameDioSignal_s}->{'CustSpecificName'};
                # Check if customer name is exists
                if(defined $customerSpecificName_s)
                {
                    $dioSignalInfo_s .= "   Customer Specific Name - $customerSpecificName_s\n";
                }
                my $direction_s = $diosigconf_ph->{$nameDioSignal_s}->{'Direction'};
                $dioSignalInfo_s .= "   Direction  - $direction_s\n";
                my $directionChangeable_s = $diosigconf_ph->{$nameDioSignal_s}->{'DirectionChangeable'};
                $dioSignalInfo_s .= "   Direction changeable  - $directionChangeable_s\n";
                my $initState_s = $diosigconf_ph->{$nameDioSignal_s}->{'InitState'};
                $dioSignalInfo_s .= "   Init State - $initState_s\n";
                my $initStrategy_s = $diosigconf_ph->{$nameDioSignal_s}->{'InitStrategy'};
                if($initStrategy_s eq "PwrOnReset")
                {
                    $dioSignalInfo_s .= "   Init Strategy(Not Effective if Out15/16 Delayed Reset is configured)"
                                                                                            ." - $initStrategy_s\n";
                }
                else
                {
                    $dioSignalInfo_s .= "   Init Strategy - $initStrategy_s\n";
                }
                my $outDiagnosisCurrent_s = $diosigconf_ph->{$nameDioSignal_s}->{'OutDiagnosisCurrent'};
                if(defined $outDiagnosisCurrent_s)
                {
                    $dioSignalInfo_s .="   Output diagnosis current - $outDiagnosisCurrent_s\n";
                }
                my $outProtectionStrategy_s = $diosigconf_ph->{$nameDioSignal_s}->{'OutProtectStrategy'};
                $dioSignalInfo_s .= "   Output protect strategy - $outProtectionStrategy_s\n";
                my $testPulseActiveTime_s = $diosigconf_ph->{$nameDioSignal_s}->{'DiagTestPulseDurActive'};
                my $testPulseIdleTime_s = $diosigconf_ph->{$nameDioSignal_s}->{'DiagTestPulseDurIdle'};
                if(defined $testPulseActiveTime_s)
                {
                  $dioSignalInfo_s .= "   Test pulse active time  - $testPulseActiveTime_s us\n";
                }
                if(defined $testPulseIdleTime_s)
                {
                  $dioSignalInfo_s .= "   Test pulse idle time  - $testPulseIdleTime_s us\n";
                }
                $dioSignalInfo_s .= "    \n";

            } # end of foreach my $nameDioSignal_s(sort(keys(%$diosigconf_ph)))
            $dioSignalInfo_s .= "    \n";
        }
        else
        {
            $dioSignalInfo_s .= "    None\n";
        }
    } # end of foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    return $dioSignalInfo_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GeneratePwmSignalInfoReport: To generate the Pwm signal info report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# Returns
# String - containing Pwm signal information for the configuration sets
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePwmSignalInfoReport
{
    my $config_ph = $_[0];
    my $pwmSignalInfo_s = '';
    foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    {
        $pwmSignalInfo_s .= "Pwm signals configured for ".$postBuildConfigName_s." :\n";
        my $pwmsigconf_ph = $config_ph->{$postBuildConfigName_s}->{'rba_IoExtCj950_PwmSignals'};
        # Check if we have Dio signals
        if(defined $pwmsigconf_ph)
        {
          foreach my $namePwmSignal_s(sort(keys(%$pwmsigconf_ph)))
          {
              $pwmSignalInfo_s .= " Signal Name - $namePwmSignal_s \n";
              my $masterConnector_s = $pwmsigconf_ph->{$namePwmSignal_s}->{'Connector'}[0];
              $pwmSignalInfo_s .= "   Connected to : $masterConnector_s \n";
              foreach my $sigConnector_s (@{$pwmsigconf_ph->{$namePwmSignal_s}->{'Connector'}})
              {
                   if($masterConnector_s ne $sigConnector_s)
                   {
                      $pwmSignalInfo_s .= "                  $sigConnector_s \n";
                   }
              } # end of foreach my $sigConnector_s (@{$pwmsigconf_ph->{$namePwmSignal_s}->{'Connector'}})
              my $customerSpecificName_s = $pwmsigconf_ph->{$namePwmSignal_s}{'CustSpecificName'};
              # Check if customer name is exists
              if(defined $customerSpecificName_s)
              {
                  $pwmSignalInfo_s .= "   Customer Specific Name - $customerSpecificName_s \n";
              }
              my $idleState_s = $pwmsigconf_ph->{$namePwmSignal_s}{'IdleState'};
              $pwmSignalInfo_s .= "   Idle state - $idleState_s \n";
              my $initPeriod_s = $pwmsigconf_ph->{$namePwmSignal_s}{'InitPeriod'};
              $pwmSignalInfo_s .= "   Init Period - $initPeriod_s us\n";
              my $initDutyCycle_s = $pwmsigconf_ph->{$namePwmSignal_s}{'InitDutyCycle'};
              $pwmSignalInfo_s .= "   Init duty cycle - $initDutyCycle_s\n";
              my $initStrategy_s = $pwmsigconf_ph->{$namePwmSignal_s}{'InitStrategy'};
              $pwmSignalInfo_s .= "   Init strategy - $initStrategy_s\n";
              my $maxPeriod_s = $pwmsigconf_ph->{$namePwmSignal_s}{'MaxPeriod'};
              $pwmSignalInfo_s .= "   Max period - $maxPeriod_s us\n";
              my $minPeriod_s = $pwmsigconf_ph->{$namePwmSignal_s}{'MinPeriod'};
              $pwmSignalInfo_s .= "   Min period - $minPeriod_s us\n";
              my $channelClass_s = $pwmsigconf_ph->{$namePwmSignal_s}{'ChannelClass'};
              $pwmSignalInfo_s .= "   Channel class - $channelClass_s \n";
              my $clockBase_s = $pwmsigconf_ph->{$namePwmSignal_s}{'ClockBase'};
              $pwmSignalInfo_s .= "   Clock Base - $clockBase_s \n";
              my $polarity_s = $pwmsigconf_ph->{$namePwmSignal_s}{'Polarity'};
              $pwmSignalInfo_s .= "   Polarity - $polarity_s  \n";
              my $testPulseActiveTime_s = $pwmsigconf_ph->{$namePwmSignal_s}{'DiagTestPulseDurActive'};
              my $testPulseIdleTime_s = $pwmsigconf_ph->{$namePwmSignal_s}{'DiagTestPulseDurIdle'};
              if(defined $testPulseActiveTime_s)
              {
                 $pwmSignalInfo_s .= "   Test pulse active time  - $testPulseActiveTime_s us\n";
              }
              if(defined $testPulseIdleTime_s)
              {
                 $pwmSignalInfo_s .= "   Test pulse idle time  - $testPulseIdleTime_s us\n";
              }
              my $notificationCallbck_s = $pwmsigconf_ph->{$namePwmSignal_s}{'NotificationCallBack'};
              if ($notificationCallbck_s ne 'NULL_PTR')
              {
                 $pwmSignalInfo_s .= "   Notification Call back function  - $notificationCallbck_s \n";
              }
              my $outDiagnosisCurrent_s = $pwmsigconf_ph->{$namePwmSignal_s}->{'OutDiagnosisCurrent'};
              if(defined $outDiagnosisCurrent_s)
              {
                  $pwmSignalInfo_s .="   Output diagnosis current - $outDiagnosisCurrent_s\n";
              }
              my $outProtectionStrategy_s = $pwmsigconf_ph->{$namePwmSignal_s}{'OutProtectStrategy'};
              $pwmSignalInfo_s .= "   Output protect strategy - $outProtectionStrategy_s\n";
              $pwmSignalInfo_s .= " \n";

          }# end of foreach my $namePwmSignal_s(sort(keys(%$pwmsigconf_ph)))
          $pwmSignalInfo_s .= " \n";
        }
        else
        {
            $pwmSignalInfo_s .= "    None\n";
        }

    } # end of foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    return $pwmSignalInfo_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateCdrvSignalInfoReport: To generate the Cdrv signal info report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# Returns
# String - containing Cdrv signal information for the configuration sets
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCdrvSignalInfoReport
{
    my $config_ph = $_[0];
    my $cdrvSignalInfo_s = '';
    foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    {
        $cdrvSignalInfo_s .= "Cdrv signals configured for ".$postBuildConfigName_s." :\n";
        my $cdrvsigconf_ph = $config_ph->{$postBuildConfigName_s}->{'rba_IoExtCj950_CdrvSignals'};
        # Check if we have Cdrv signals
        if(defined $cdrvsigconf_ph)
        {
            foreach my $nameCdrvSignal_s(sort(keys(%$cdrvsigconf_ph)))
            {
                $cdrvSignalInfo_s .= " Signal Name - $nameCdrvSignal_s \n";
                my $masterConnector_s = $cdrvsigconf_ph->{$nameCdrvSignal_s}->{'Connector'}[0];
                $cdrvSignalInfo_s .= "   Connected to : $masterConnector_s \n";
                foreach my $sigConnector_s (@{$cdrvsigconf_ph->{$nameCdrvSignal_s}->{'Connector'}})
                {
                     if($masterConnector_s ne $sigConnector_s)
                     {
                        $cdrvSignalInfo_s .= "                  $sigConnector_s \n";
                     }
                } # end of foreach my $sigConnector_s (@{$cdrvsigconf_ph->{$nameCdrvSignal_s}->{'Connector'}})
                # Check if customer name is exists
                my $customerSpecificName_s = $cdrvsigconf_ph->{$nameCdrvSignal_s}{'CustSpecificName'};
                if(defined $customerSpecificName_s)
                {
                    $cdrvSignalInfo_s .= "   Customer Specific Name - $customerSpecificName_s \n";
                }
                my $notificationCallback_s = $cdrvsigconf_ph->{$nameCdrvSignal_s}{'CallBackFunction'};
                if(defined $notificationCallback_s)
                {
                  $cdrvSignalInfo_s .= "   Notification Callback function - $notificationCallback_s\n";
                }
                my $header_s = $cdrvsigconf_ph->{$nameCdrvSignal_s}{'HeaderFile'};
                if(defined $header_s)
                {
                    $cdrvSignalInfo_s .= "   Module call back header - $header_s\n";
                }
                my $outDiagnosisCurrent_s = $cdrvsigconf_ph->{$nameCdrvSignal_s}->{'OutDiagnosisCurrent'};
                if(defined $outDiagnosisCurrent_s)
                {
                    $cdrvSignalInfo_s .="   Output diagnosis current - $outDiagnosisCurrent_s\n";
                }
                my $outProtectionStrategy_s = $cdrvsigconf_ph->{$nameCdrvSignal_s}{'OutProtectStrategy'};
                $cdrvSignalInfo_s .= "   Output protect strategy - $outProtectionStrategy_s\n";
                $cdrvSignalInfo_s .= " \n";
            } # end of foreach my $nameCdrvSignal_s(sort(keys(%$cdrvsigconf_ph)))
            $cdrvSignalInfo_s .= " \n";
        }
        else
        {
            $cdrvSignalInfo_s .= "    None\n";
        }
    } # end of foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    return $cdrvSignalInfo_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GeneratePvmtSignalInfoReport: To generate the Pvmt signal info report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# Returns
# String - containing Pvme signal information for the configuration sets
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePvmtSignalInfoReport
{
    my $config_ph = $_[0];
    my $pvmtSignalInfo_s = '';
    foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    {
        $pvmtSignalInfo_s .= "PVMT signals configured for ".$postBuildConfigName_s." :\n";
        my $pvmtsigconf_ph = $config_ph->{$postBuildConfigName_s}->{'rba_IoExtCj950_PvmtSignals'};
         # Check if we have Cdrv signals
        if(defined $pvmtsigconf_ph)
        {
            foreach my $namePvmtSignal_s(sort(keys(%$pvmtsigconf_ph)))
            {
                $pvmtSignalInfo_s .= " Signal Name - $namePvmtSignal_s \n";
                my $connector_s= $pvmtsigconf_ph->{$namePvmtSignal_s}{'Connector'};
                $pvmtSignalInfo_s .= "   Connected to : $connector_s \n";
                $pvmtSignalInfo_s .= "    \n";
            } # end of foreach my $namePvmtSignal_s(sort(keys(%$pvmtsigconf_ph)))

        }
        else
        {
            $pvmtSignalInfo_s .= "    None\n";
        }
    } # end of foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    return $pvmtSignalInfo_s;
}
#----------------------------------------------------------------------------------------------------------------------
# validateOlDiagnosisCurrentConfiguration: To validate the OL diagnosis current configuration
#
# Parameters:
# $_[0]: Reference to (already prepared) config results [IN]
# $_[1]: Reference to Post build configuration  [IN]
# $_[2]: Post build configuration name  [IN]
# $_[3]: Stage short name  [IN]
# $_[4]: Open load diagnosis configuration  [IN]
# Returns - Nothing
#----------------------------------------------------------------------------------------------------------------------
sub validateOlDiagnosisCurrentConfiguration
{
    my $configResult_ph = $_[0];
    my $postBuildConfig_ph = $_[1];
    my $pbCfgShortName_s = $_[2];
    my $stageShortName_s = $_[3];
    my $openLoadDiagnosisCurrent_s = $_[4];
    $stageShortName_s =~ m/STAGE_(\d+)_(\d+)/;
    # Get the chip number
    my $chipNum_s = sprintf($1);
    # Get the power stage number
    my $powerStageNum_s = sprintf($2);
    # Get the signal name
    my $signalName_s = $configResult_ph->{$pbCfgShortName_s}{'PowerstageSpecific'}
                                        {$chipNum_s}{$powerStageNum_s}{'SignalName'};
    my $signalType_s = $configResult_ph->{$pbCfgShortName_s}{'PowerstageSpecific'}
                                        {$chipNum_s}{$powerStageNum_s}{'TypeOfSignal'};
    # check for opel load diagnosis in parallel connection
    foreach my $sigConnector_s (@{$configResult_ph ->{$pbCfgShortName_s}{'PowerstageSpecific'}
                                        {$chipNum_s}{$powerStageNum_s}{'SignalConnector'}})
    {
        #Get power stage number
        my $stageNum_s = GetPowerStageNum($sigConnector_s);
        if($stageNum_s < 11)
        {
          if($openLoadDiagnosisCurrent_s eq 'Disabled')
          {

             conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                                            \n"
                                     . "#                                                                          \n"
                                     . "# Incorrect open load diagnosis configuration-                             \n"
                                     . "#                                                                          \n"
                                     . "#      For the signal $signalName_s [$signalType_s]                        \n"
                                     . "# Power stage $powerStageNum_s is parrelel with $stageNum_s                \n"
                                     . "# OL diagnosis current for $powerStageNum_s is disabled                    \n"
                                     . "# But OL diagnosis current can not be disabled for power stage $stageNum_s \n"
                                     . "#                                                                          \n"
                                     . "#                                                                          \n"
                                     . "# currently parsing :                                                      \n"
                                     . "#  CfgSet    : " . $pbCfgShortName_s . "                                   \n"
                                 );

          }
        }
        #for the power stage 11 to 18
        else
        {
           if($openLoadDiagnosisCurrent_s eq 'Enabled')
           {
              #Check if all the power stages connected in parallel have same configuration
              if(defined $configResult_ph->{$pbCfgShortName_s}{'PowerstageSpecific'}
                                        {$chipNum_s}{$stageNum_s}{'OpenLoadDiagnosis'})
              {
                  if($openLoadDiagnosisCurrent_s ne $configResult_ph->{$pbCfgShortName_s}{'PowerstageSpecific'}
                                        {$chipNum_s}{$stageNum_s}{'OpenLoadDiagnosis'})
                  {
                        conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                                 \n"
                                     . "#                                                                          \n"
                                     . "# Incorrect open load diagnosis configuration-                             \n"
                                     . "#                                                                          \n"
                                     . "#      For the signal $signalName_s [$signalType_s]                        \n"
                                     . "# Power stage $powerStageNum_s is parrelel with $stageNum_s                \n"
                                     . "# OL diagnosis current for $powerStageNum_s is enabled                     \n"
                                     . "# But OL diagnosis current for other power stage $stageNum_s is disabled   \n"
                                     . "#                                                                          \n"
                                     . "#                                                                          \n"
                                     . "# currently parsing :                                                      \n"
                                     . "#  CfgSet    : " . $pbCfgShortName_s . "                                   \n"
                                 );
                  }
              }
           }
           # open load diagnosis current is disabled
           else
           {
                #Check if all the power stages connected in parallel have same configuration
                if(defined $configResult_ph->{$pbCfgShortName_s}{'PowerstageSpecific'}
                                        {$chipNum_s}{$stageNum_s}{'OpenLoadDiagnosis'})
                {
                    if($openLoadDiagnosisCurrent_s ne $configResult_ph->{$pbCfgShortName_s}{'PowerstageSpecific'}
                                            {$chipNum_s}{$stageNum_s}{'OpenLoadDiagnosis'})
                    {
                        conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                                   \n"
                                       . "#                                                                          \n"
                                       . "# Incorrect open load diagnosis configuration-                             \n"
                                       . "#                                                                          \n"
                                       . "#      For the signal $signalName_s [$signalType_s]                        \n"
                                       . "# Power stage $powerStageNum_s is parrelel with $stageNum_s                \n"
                                       . "# OL diagnosis current for $powerStageNum_s is disabled                    \n"
                                       . "# But OL diagnosis current for other power stage $stageNum_s is enabled    \n"
                                       . "#                                                                          \n"
                                       . "#                                                                          \n"
                                       . "# currently parsing :                                                      \n"
                                       . "#  CfgSet    : " . $pbCfgShortName_s . "                                   \n"
                                     );
                   }
               }
               else
               {
                 conf_process::Exit(   "# ERROR (rba_IoExtCj950_EcucProc.pm)                                          \n"
                                     . "#                                                                            \n"
                                     . "# Incorrect open load diagnosis configuration-                               \n"
                                     . "#                                                                            \n"
                                     . "#      For the signal $signalName_s [$signalType_s]                          \n"
                                     . "# Power stage $powerStageNum_s is parrelel with $stageNum_s                  \n"
                                     . "#      OL diagnosis current for $powerStageNum_s is disabled                 \n"
                                     . "#But OL diagnosis current for other power stage $stageNum_s is not configured\n"
                                     . "# so by default OL diagnosis current is enabled for  $stageNum_s             \n"
                                     . "#                                                                            \n"
                                     . "# currently parsing :                                                        \n"
                                     . "#  CfgSet    : " . $pbCfgShortName_s . "                                     \n"
                                 );
               }
            }
        }

    } # end of foreach my $sigConnector_s (@connecor_a)
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateDevicePicturereport: To generate the device picture info report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# Returns
# String - containing device information
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDevicePicturereport
{
    my $config_ph = $_[0];
    my $deviceConfigReport_s = '';
    #loop around each configuration set
    foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    {
        $deviceConfigReport_s .= "Devices for ".$postBuildConfigName_s."  :\n";
        my $deviceConfiguration_ph = $config_ph->{$postBuildConfigName_s}{'DeviceSpecific'};
        foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
        {
            my $deviceShortName_s = $deviceConfiguration_ph->{$deviceNumber_s}{'ShortName'};
            my $powerStageSpecific_ph = $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}{$deviceNumber_s};
            $deviceConfigReport_s.= GenerateDeviceInfoPicture($deviceShortName_s,$powerStageSpecific_ph,18);
            $deviceConfigReport_s.= "\n";
        }

    }
    return $deviceConfigReport_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateDeviceInfoPicture: To generate the device picture info report
#
# Parameters:
# $_[0]: Device short name [IN]
# $_[1]: POwerstage specific hash [IN]
# $_[2]: Number of powerstages in this device [IN]
# Returns
# String - containing device information
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDeviceInfoPicture
{
  my $deviceShortName_s = $_[0];
  my $powerStageSpecific_ph = $_[1];
  my $numPowerStage = $_[2];
  my $pict_s = "                                                                                                  \n".
               "                                                                         </DEVICE/>               \n".
               "                                                          /------------------------------------+  \n";
  for (my $cnt = 1; $cnt <= $numPowerStage - 1; $cnt = $cnt+2)
  {
      my $p1 = $cnt;
      my $p2 = $p1 + 1;
      my $i1 = sprintf( "%02u",$cnt);
      my $i2 = sprintf( "%02u",$cnt + 1);
      $pict_s.=
                "                                   </1SIG$i1/>             |       </1INI$i1/>   </1INI$i2/>       |".
                "             </1SIG$i2/>\n".
                "</NAM$i1/> </2SIG$i1/> </TYP$i1/>   | Out$i1 </2INI$i1/>   </2INI$i2/> Out$i2 |</TYP$i2/>    ".
                "</2SIG$i2/> </NAM$i2/>\n".
                "                                   </3SIG$i1/>             |       </3INI$i1/>   </3INI$i2/>       |".
                "             </3SIG$i2/>\n";
  }
  $pict_s.="                                                         +-------------------------------------+      \n".
           "                                                                                                      \n";
  for(my $cnt = 1; $cnt <= $numPowerStage; $cnt++)
  {
      my $typ  = " " x 9;
      my $nam  = " " x 34;
      my $ini1 = " " x 10;
      my $ini2 = " " x 10;
      my $ini3 = " " x 10;
      my $sig1 = " " x 9;
      my $sig2 = " " x 9;
      my $sig3 = " " x 9;
      my $stage_s = sprintf( "%02u",$cnt);
      # check if any signal is defined for this powerstage
      my $powerStageNumber_ph = $powerStageSpecific_ph->{$stage_s};
      my $ShiftIdx_s;
      if (defined $powerStageNumber_ph->{'TypeOfSignal'})
      {
          if(($cnt % 2) == 0)
          {
            $nam = sprintf("%-34s" ,$powerStageNumber_ph->{'SignalName'});
          }
          else
          {
            $nam = sprintf("%34s" ,$powerStageNumber_ph->{'SignalName'});
          }
          my $signalType_s = $powerStageNumber_ph->{'TypeOfSignal'};
          if($signalType_s eq 'DIO_USED')
          {
            $typ = "---[ DIO]";
            if($powerStageNumber_ph->{'InitState'} eq 'Active')
            {
                $ini2 = "Active";
                $sig1 = "|       |";
                $sig2 = "|ON     |";
                $sig3 = "|-------|";
            }
            else
            {
               $ini2 = "Idle";
               $sig1 = "|-------|";
               $sig2 = "|OFF    |";
               $sig3 = "|       |";
            }
            $ini2 = sprintf("[%-8s]",$ini2 );
           } # end of if($signalType_s eq 'DIO_USED')
           elsif($signalType_s eq 'PWM_USED')
           {
                $typ = "---[ PWM]";
                $ini1 = sprintf("[  0x%4X]",$powerStageNumber_ph->{'InitDutyCycle'} );
                $ini2 = sprintf("[%6uus]"  ,$powerStageNumber_ph->{'InitPeriod'});
                $ini3 = sprintf("[%8s]"    ,$powerStageNumber_ph->{'Polarity'});
                if ($powerStageNumber_ph->{'Polarity'} eq "PWM_HIGH")
                {
                   $sig1 = "|   +---|";
                   $sig2 = "|ON |OFF|";
                   $sig3 = "|---+   |";
                }
                else
                {
                   $sig1 = "|---+   |";
                   $sig2 = "|OFF| ON|";
                   $sig3 = "|   +---|";
                }
           } # end of elsif($signalType_s eq 'PWM_USED')
           else
           {
              $typ = "---[CDRV]";
              $ini2 = "Undef";
              $sig1 = "|       |";
              $sig2 = "|Undef  |";
              $sig3 = "|       |";
              $ini2 = sprintf("[%-8s]",$ini2 );
           }
      } # end of if (defined $powerStageNumber_ph->{'TypeOfSignal'})
      $pict_s =~ s/<\/TYP$stage_s\/>/$typ/g;
      $pict_s =~ s/<\/NAM$stage_s\/>/$nam/g;
      $pict_s =~ s/<\/1INI$stage_s\/>/$ini1/g;
      $pict_s =~ s/<\/2INI$stage_s\/>/$ini2/g;
      $pict_s =~ s/<\/3INI$stage_s\/>/$ini3/g;
      $pict_s =~ s/<\/1SIG$stage_s\/>/$sig1/g;
      $pict_s =~ s/<\/2SIG$stage_s\/>/$sig2/g;
      $pict_s =~ s/<\/3SIG$stage_s\/>/$sig3/g;
  } # end of for(my $cnt = 1; $cnt <= $numPowerStage; $cnt++)
  $pict_s =~ s/<\/DEVICE\/>/$deviceShortName_s/g;
  return $pict_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateOpenLoadDiagnosisCurrentInfoReport: To generate the stage info report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# Returns
# String - containing open load diagnois info for each devices in the configuration sets
#----------------------------------------------------------------------------------------------------------------------
sub GenerateOpenLoadDiagnosisCurrentInfoReport
{
    my $config_ph = $_[0];
    my $olDiagnosisCurrentInfo_s = '';
    #loop around each configuration set
    foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    {
        $olDiagnosisCurrentInfo_s .= "Open load diagnosis current configuration for - ".$postBuildConfigName_s." :\n";
        my $deviceConfiguration_ph = $config_ph->{$postBuildConfigName_s}{'DeviceSpecific'};
        foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
        {
            my $deviceShortName_s = $deviceConfiguration_ph->{$deviceNumber_s}{'ShortName'};
            $olDiagnosisCurrentInfo_s .= "  Device -  ".$deviceShortName_s." :\n";
            # Check If power stages are configured
            if(defined ($config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}{$deviceNumber_s}))
            {
                my $powerStageSpecific_ph = $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}
                                                                               {$deviceNumber_s};
                for(my $powerStageNum = 11; $powerStageNum <= 18; $powerStageNum++)
                {
                    # Check first if Output diagnosis current is defined at signal level
                    if(defined $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}{$deviceNumber_s}
                                                  {$powerStageNum}{'OutDiagnosisCurrent'})
                    {
                        my $outDiagnosisCurrent_s = $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}
                                                {$deviceNumber_s}{$powerStageNum}{'OutDiagnosisCurrent'};
                        if($outDiagnosisCurrent_s eq 'true')
                        {
                            $olDiagnosisCurrentInfo_s .= "   PS[$powerStageNum] - Enabled \n";
                        }
                        else
                        {
                            $olDiagnosisCurrentInfo_s .= "   PS[$powerStageNum] - Disabled \n";
                        }
                    }
                    else
                    {
                        # Check if open load diagnosis current is defined at stage level
                        if(defined $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}{$deviceNumber_s}
                                                     {$powerStageNum}{'OpenLoadDiagnosis'})
                        {
                            my $openLoadDiagnosis_s = $config_ph->{$postBuildConfigName_s}{'PowerstageSpecific'}
                                                    {$deviceNumber_s}{$powerStageNum}{'OpenLoadDiagnosis'};
                            $olDiagnosisCurrentInfo_s .= "   PS[$powerStageNum] - $openLoadDiagnosis_s \n";
                        }
                        else
                        {
                            $olDiagnosisCurrentInfo_s .= "   PS[$powerStageNum] - Enabled (Default) \n";
                        }
                    }
                }
            }
            else
            {
                $olDiagnosisCurrentInfo_s .= "   Open load diagnosis current is enabled for OUT11..18  \n";
            }
            $olDiagnosisCurrentInfo_s .= "\n";
        } # end of foreach my $deviceNumber_s ( sort( keys( %{$deviceConfiguration_ph})))
    } # end of foreach my $postBuildConfigName_s (sort( keys( %{$config_ph})))
    return $olDiagnosisCurrentInfo_s;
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
# PushToExtLib: Push tested flag info to IoExtLib
#
# Parameters:
# $_[0]: Hash containing the configuration set
# $_[1]: Hash containing the Signal Ids
# Returns post build signal and Ppty declarations
#-----------------------------------------------------------------------------------------------------------------------
sub PushToExtLib
{
    my $config_ph  = $_[0];
    my $signalIDs_ph = $_[1];
    my $dioSignalIDs_ph                = $signalIDs_ph->{'dioSignalIDs'};
    my $pwmSignalIDs_ph                = $signalIDs_ph->{'pwmSignalIDs'};
    my %allCfgSetSigs_h = ();
    # Check if configuration set exists
    if (defined ($config_ph))
    {
        # check whether we have signals (DIO,Pwm,CDRV )
        if ($signalIDs_ph->{'Maximum_SignalIDs'} > 0)
        {
            #loop around the parameters of the dataset
            foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
            {
                my $postBuildPBCfgID_s = GetPostBuildConfigSetID( 'Generating PBcfgC', $postBuildConfig_ph);
                 # Check whether we have DIO signals
                if ($signalIDs_ph->{'Maximum_DioSignalIDs'} > 0)
                {
                    my $diosigconf_ph = $config_ph->{$postBuildConfig_ph}->{'rba_IoExtCj950_DioSignals'};
                    #loop around the DIO Signals in alphabetical order.
                    foreach my $nameDioSignal_s (sort(keys(%{$signalIDs_ph->{dioSignalIDs}})))
                    {
                        foreach  my $diosignalsconf_s (sort(keys (%{$diosigconf_ph})))
                        {
                            if ($nameDioSignal_s eq $diosignalsconf_s)
                            {
                                my $connector_s= $diosigconf_ph->{$diosignalsconf_s}->{'Connector'}->[0];
                                my $powerStgNum_s = GetPowerStageNum ($connector_s);
                                my $chipNum_s = GetChipNum ($connector_s);
                                # Get the power stage info
                                my $powerStageNumber_ph = $config_ph->{$postBuildConfig_ph}
                                                                     {'PowerstageSpecific'}{$chipNum_s}{$powerStgNum_s};
                                if ((defined ($powerStageNumber_ph->{'TestPulseActiveTime'})) and
                                       (defined ($powerStageNumber_ph->{'TestPulseIdleTime'})))
                                {

                                    my $signalName = $powerStageNumber_ph->{'SignalName'};
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                                          {'SignalName'}}{type}   = 'DIO';
                                    # Tested flag for active and idle
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                       {'SignalName'}}{tstdFlgsIdle}   = (0x02 | 0x08 );
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                               {'SignalName'}}{tstdFlgsActive} = (0x01 | 0x04);
                                    # test pulse high and low time
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                    {'SignalName'}}{tstdFlgsDurMinIdle}=$powerStageNumber_ph->{'TestPulseIdleTime'};
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                    {'SignalName'}}{tstdFlgsDurMinActive}
                                                                = $powerStageNumber_ph->{'TestPulseActiveTime'};

                                }
                            }

                        } # end of foreach  my $diosignalsconf_s (sort(keys (%{$diosigconf_ph})))
                        #if signal from a different data set then stub the instance of the structure with zeros
                    } # end of foreach my $nameDioSignal_s (sort(keys(%{$signalIDs_ph->{dioSignalIDs}})))
                }#end of if ($signalIDs_ph->{'Maximum_DioSignalIDs'} > 0)

                # Check whether we have PWM signals
                if ($signalIDs_ph->{'Maximum_PwmSignalIDs'} > 0)
                {
                    my $pwmsigconf_ph = $config_ph->{$postBuildConfig_ph}->{'rba_IoExtCj950_PwmSignals'};
                    #loop around the PWM Signals in ascending order of the Signal-IDs.
                    foreach my $namePwmSignal_s (sort(keys(%{$pwmSignalIDs_ph})))
                    {
                        # check if $namePwmSignal_s is configured in this configuration set
                        foreach  my $pwmsignalsconf_s (sort(keys (%{$pwmsigconf_ph})))
                        {
                            if ($namePwmSignal_s eq $pwmsignalsconf_s)
                            {
                                my $connector_s= $pwmsigconf_ph->{$pwmsignalsconf_s}->{'Connector'}->[0];
                                my $powerStgNum_s = GetPowerStageNum ($connector_s);
                                my $chipNum_s = GetChipNum ($connector_s);
                                 # Get the power stage info
                                my $powerStageNumber_ph = $config_ph->{$postBuildConfig_ph}
                                                                     {'PowerstageSpecific'}{$chipNum_s}{$powerStgNum_s};
                                if ((defined ($powerStageNumber_ph->{'TestPulseActiveTime'})) and
                                       (defined ($powerStageNumber_ph->{'TestPulseIdleTime'})))
                                {

                                    my $signalName = $powerStageNumber_ph->{'SignalName'};
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                                         {'SignalName'}}{type}   = 'PWM';
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                                   {'SignalName'}}{sigLevelActive} = "LOW";
                                    # Tested flag for active and idle
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                     {'SignalName'}}{tstdFlgsIdle}   = (0x02 | 0x08 );
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                                      {'SignalName'}}{tstdFlgsActive} = (0x01 | 0x04);
                                    # test pulse high and low time
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                       {'SignalName'}}{tstdFlgsDurMinIdle}=$powerStageNumber_ph->{'TestPulseIdleTime'};
                                    $allCfgSetSigs_h{$postBuildConfig_ph}{$chipNum_s}{$powerStageNumber_ph->
                                       {'SignalName'}}{tstdFlgsDurMinActive}
                                                                     = $powerStageNumber_ph->{'TestPulseActiveTime'};
                                } # end of if ((exists ($powerStageNumber_ph->{'TestPulseActiveTime'}))
                            }
                        } # end of foreach  my $pwmsignalsconf_s (sort(keys (%{$pwmsigconf_ph})))
                    } # end of foreach my $namePwmSignal_s (sort(keys(%{$pwmSignalIDs_ph})))
                } # end of if ($signalIDs_ph->{'Maximum_PwmSignalIDs'} > 0)
            } # end of foreach my $postBuildConfig_ph (sort( keys( %{$config_ph})))
        }# end of if ($signalIDs_ph->{'Maximum_SignalIDs'} > 0)
    }
    my %deviceData_h = ();
    $deviceData_h{header4extLib}    = "rba_IoExtCj950.h";
    $deviceData_h{deviceDioIfDescr} = "rba_IoExtCj950_DioInterface_cst";
    #===========================================================================================================
    # push collected signal configurations towards rba_IoExtLib
    pushSignalConfig4TestedFlags2IoExtLib( "Cj950", "rba_IoExtCj950", \%allCfgSetSigs_h, \%deviceData_h );
}
#----------------------------------------------------------------------------------------------------------------------
#
# GetBooleanString
#
## @fn boolean GetBoolean($boolean)
# Converts a boolean parameter value into the corresponding string value for further Perl processing.
#
# @par
# Returns 'true' for 'true' or '1'
# @par
# Returns 'false' for 'false' or '0'
#
# @param [IN] boolean parameter value
# @return boolean 'true' and 'false'
#----------------------------------------------------------------------------------------------------------------------
sub GetBooleanString
{
    # Store supplied information
    my $booleanValue_s    = $_[0];

    # Validate supplied parameter value and convert into string value
    my $result_s;
    if (($booleanValue_s eq 'true') || ($booleanValue_s eq '1'))
    {
        $result_s = 'true';
    }
    elsif (($booleanValue_s eq 'false') || ($booleanValue_s eq '0'))
    {
        $result_s = 'false';
    }
    return $result_s;
}
#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
