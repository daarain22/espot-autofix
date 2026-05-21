#! /usr/bin/perl -w
#*********************************************************************************************************************
#
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved..
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#

package rba_IoExtCy327_EcucProc;
use strict;
use warnings;
require Exporter;
use conf_process;
use Data::Dumper;
use Storable qw(dclone);        # contains the function for recursive copy of deep data storages

# *************************************************************************************************
# *************************************************************************************************
# **                                                                                             **
# **                          G L O B A L   V A R I A B L E S                                    **
# **                                                                                             **
# *************************************************************************************************
# *************************************************************************************************


#---------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Called by the configuration framework to allow ECUC processors to forward configuration data
#
# Parameters:
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[1][0]: Path to C source files
# $_[1][1]: Path to C header files
# $_[2]: Path to this ECUC processor [IN]
#---------------------------------------------------------------------------------------------------------------------
sub ForwardDevInfo
{
    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("rba_IoExtCy327");
    my $nameActions = 'ForwardDevInfo';

    # Check if there are configuration values available
    if (defined $ecuc_ph)
    {
        my $config_ph->{'General'} = GetGeneral( $nameActions, $ecuc_ph );
        # Add standard device description parameters to configuration data hash
        my %pushData_h = (
            'rba_IoSigPwr__KEY' => {'content' => 'rba_IoSigPwr'},
            'rba_IoSigPwr_DevicePwrSply' => {
                'rba_IoSigPwr_DevicePwrSply__KEY' => { 'content' => 'rba_IoSigPwr_DevicePwrSply' },
                'rba_IoSigPwr_DeviceCompName'     => { 'content' => 'rba_IoExtCy327' },
                'rba_IoSigPwr_DeviceDescName'     => { 'content' => 'rba_IoExtCy327_PwrInterface_cst' },
                'rba_IoSigPwr_Rst5_Present'       => { 'content' => 'TRUE' },
                'rba_IoSigPwr_NumWakPins'         => { 'content' => '3' },
                'rba_IoSigPwr_DeviceHeader'       => { 'content' => 'rba_IoExtCy327.h' },
                'rba_IoSigPwr_SensSplyDescName'   => { 'content' => 'rba_IoExtCy327_VltSplyCntrlInterface_cst' },
                'rba_IoSigPwr_SensSplyControl'    => { 'content' => 'TRUE' },
            }
        );

        # Create the list of power supply features
        my @features_ar =
        (
            {'content' => 'Bo_En'},
            {'content' => 'Boost_TLim'},
            {'content' => 'Can_Wak_En'},
            {'content' => 'Fin_Wak'},
            {'content' => 'Fin_Wak_E'},
            {'content' => 'Nl'},
            {'content' => 'NlRst'},
            {'content' => 'Pf_U_Sup'},
            {'content' => 'PsOff'},
            {'content' => 'Vpr_Conf'},
            {'content' => 'R_Wak1_Event'},
            {'content' => 'R_Wak2_Event'},
            {'content' => 'R_Wak3_Event'},
            {'content' => 'Can_Wak_Cond'},
        );
        # Add the list to the configuration data hash
        push(@{$pushData_h{'rba_IoSigPwr_DevicePwrSply'}{'rba_IoSigPwr_Feature'}}, @features_ar);

        # Create the list of read-only power supply features
        my @featuresReadOnly_ar =
        (
            {'content' => 'Bo_On'},
            {'content' => 'R_SetMr'},
            {'content' => 'R_Wak_Can'},
            {'content' => 'R_Wak_Pin1'},
            {'content' => 'R_Wak_Pin2'},
            {'content' => 'R_Wak_Pin3'},
            {'content' => 'R_Wak_Stc'},
            {'content' => 'St'},
            {'content' => 'Wak_Pin1'},
            {'content' => 'Wak_Pin2'},
            {'content' => 'Wak_Pin3'},
        );
        # Add the list to the configuration data hash
        push(@{$pushData_h{'rba_IoSigPwr_DevicePwrSply'}{'rba_IoSigPwr_FeatureReadOnly'}}, @featuresReadOnly_ar);

        # Forward device information to IoSigPwr module
        conf_process::Push("rba_IoExtCy327",
                           ["rba_IoSigPwr"],
                           [\%pushData_h],
                           '/RB/RBA/rba_IoSigPwr/EcucModuleDefs'
        );

        conf_process::Log("Registered rba_IoExtCy327 as power supply device in rba_IoSigPwr.");
        conf_process::Log("");

     # Forward MEM API - if enabled
    if ( $config_ph->{'General'}{'rba_IoExtCy327_MemApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtCy327",
        ["rba_EepAdaptDGS"],
        {
          'rba_EepAdaptDGS__KEY'   => { 'content' => 'rba_EepAdaptDGS' },
          'rba_EepAdaptDGS_Device' => {
            'rba_EepAdaptDGS_Device__KEY'       => { 'content' => 'rba_EepAdaptDGS_Device'},
            'rba_EepAdaptDGS_DeviceCompName'    => { 'content' => 'rba_IoExtCy327' },
            'rba_EepAdaptDGS_DeviceHeader'      => { 'content' => 'rba_IoExtCy327_Mem.h' },
          },
        },
        '/RB/RBA/rba_EepAdaptDGS/EcucModuleDefs'
      );
    }
    conf_process::Log("Registered rba_IoExtCy327 as CY327 device in rba_EepAdaptDGS.");

       #If the tag "rba_IoExtCy327_AllowStcApi"  is configured to true the the driver must push information to RTC
       if($config_ph->{'General'}{'rba_IoExtCy327_AllowStcApi'} == 1)
       {
        # Forward device information to IoSigRtc module
        conf_process::Push(
            "rba_IoExtCy327",
            ["rba_IoSigRtc"],
            {
                'rba_IoSigRtc__KEY' => {'content' => 'rba_IoSigRtc'},
                'rba_IoSigRtc_Device' => {
                    'rba_IoSigRtc_Device__KEY'              => {'content' => 'CY327'},
                    'rba_IoSigRtc_DeviceCompName'           => {'content' => 'rba_IoExtCy327'},
                    'rba_IoSigRtc_DeviceHeader'             => {'content' => 'rba_IoExtCy327.h'},
                    'rba_IoSigRtc_DeviceDescNameCounterApi' => {'content' => 'rba_IoExtCy327_StcInterface_cst'},
                }
            },
            '/RB/RBA/rba_IoSigRtc/EcucModuleDefs'
        );
       }

        conf_process::Log("Registered rba_IoExtCy327 as timer device in rba_IoSigRtc.");
        conf_process::Log("");
       if($config_ph->{'General'}{'rba_IoExtCy327_DiagPwrApi'} == 1)
       {
          conf_process::Push(
            "rba_IoExtCy327",
            ["rba_IoDiagPwr"],
            {
                'rba_IoDiagPwr__KEY'   => { 'content' => 'rba_IoDiagPwr' },
                'rba_IoDiagPwr_Device' =>
                {
                  'rba_IoDiagPwr_Device__KEY'           => { 'content' => 'CY327'},
                  'rba_IoDiagPwr_DeviceCompName'        => { 'content' => 'rba_IoExtCy327'},
                  'rba_IoDiagPwr_DeviceDescNameMrly'    => { 'content' => 'rba_IoExtCy327_MrlyDiagInterface_cst' },
                  'rba_IoDiagPwr_DeviceDescNameVltSply' => { 'content' => 'rba_IoExtCy327_VltSplyDiagInterface_cst'},
                  'rba_IoDiagPwr_DeviceHeader'          => { 'content' => 'rba_IoExtCy327.h' },
                },
            },
            '/RB/RBA/rba_IoDiagPwr/EcucModuleDefs'
         );
         conf_process::Log("Registered rba_IoDiagPwr in rba_IoDiagPwr.");
       }

       if($config_ph->{'General'}{'rba_IoExtCy327_DioApi'} == 1)
       {
            conf_process::Push(
                    "rba_IoExtCy327",
                    ["rba_IoSigDio"],
                    {
                        'rba_IoSigDio__KEY'   => {'content' => 'rba_IoSigDio'},
                        'rba_IoSigDio_Device' =>
                        {
                            'rba_IoSigDio_Device__KEY'    => {'content' => 'CY327'},
                            'rba_IoSigDio_DeviceCompName' => {'content' => 'rba_IoExtCy327'},
                            'rba_IoSigDio_DeviceDescName' => {'content' => 'rba_IoExtCy327_DioInterface_cst'},
                            'rba_IoSigDio_DeviceHeader'   => {'content' => 'rba_IoExtCy327.h'},
                        },
                    },
                    '/RB/RBA/rba_IoSigDio/EcucModuleDefs'
                );
                conf_process::Log("Registered rba_IoExtCy327 as External device in rba_IoSigDio.");
        }

    }
}


#---------------------------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------------------------

sub Forward
{
    # local variables
    my $MM = "RBA_IOEXTCY327";
    my $mm = "rba_IoExtCy327";
    my $Mm = "Cy327";
    my $i;
    my $nameAction_s = 'Forward';
    my $value = 0;
    my $olscg;
    my $offolscg;
    my $cfg_devicepresent;              # contains the config if the chips is present
    my $cfg_permsplysys_sy;             # contains the config if we have a permanently supplied system
    my $cfg_EnDsPwrFlrRst_sy;           # contains the config if we have to set or reset the powerfailure bit.
    my $spi_c                = "";
    my $spi_h                = "";
    my $spi_cfg_c            = "";
    my $spi_cfg_h            = "";
    my $Pbspi_c              = "";
    my $Pbspi_h              = "";
    my $Pbdata_c             = " ";
    my $Pbdata_h             = " ";
    my $ContainerForDefines_s         = "";
    my $ContainerForDeclarations_s    = "";
    my $ContainerForExternals_s       = "";
    my $ContainerForVariableinits_s   = "";
    my $numConfigSet_s       = 0;
    my $numChips             = 0;
    my $cfg_mr_olscgon       =  "";
    my $cfg_mi_canstbyena;     # contains the config if DFCs for sensor supply are generated
    my $register_STAT_REG    = 0x40;    # CY327.STAT_REG
    my $register_WAK_INI     = 0x00;    # CY327.WAK_INI
    my $register_INIT_REG    = 0x10;    # CY327.INIT_REG
    my $register_AB1_Lock    = 0x00;    # CY327.AB1_Lock
    my $register_VREG        = 0x11;    # CY327.VREG
    my $register2_VREG       = 0x11;    # CY327_2.VREG
    my $register_CONF        = 0x01;    # CY327.CONF
    my $register2_CONF       = 0x01;    # CY327_2.CONF
    my $register2_INIT_REG   = 0x50;    # CY327_2.INIT_REG
    my $nameTimerSignal_s    = '';
    my $timerSignalID_s;
    my $value_tstpls_nummax;
    my $value_tstpls_recover;
    my $value_tstpls_OnTime_s;
    my @Cdefine              = ( 0,40,50,60,70,80);
    my $name;
    my $varchipinfo_s        = "";
    my %DIR_h;
    my %template_files       = (
                                    "cfile" => "rba_IoExtCy327_Cfg.ct",
                                    "hfile" => "rba_IoExtCy327_Cfg.ht",
                                    "PBcfile" => "rba_IoExtCy327_PBcfg.ct",
                                    "PBhfile" => "rba_IoExtCy327_PBcfg.ht"
                                );
    $DIR_h{csources}         = $_[1][0];
    $DIR_h{headers}          = $_[1][1];
    $DIR_h{reports}          = $_[1][6];
    $DIR_h{dumps}            = $_[1][7];
    $DIR_h{scripts}          = $_[2];
    my $path_Reports_s       = $_[1][6]; #= "../../_log/";
    my $dirScripts_s = $_[1][6];
    my $dirSources_s = $_[1][0];
    my $dirHeaders_s = $_[1][1];
    my $numConfig_s = 0 ;
    my $valuespi_c                         = "";
    my $valuespi_h                         = "";
    my $nameMainRlySignal_s    = '';
    my $nameVltSplySignal_s    = '';
    my $nameMRlySignalId_s     = '0';
    my $idx_s                  = '';
    my $maxNoSignalCfg_s       = '';
    my $maxNoVltSplySignals_s  = '';
    my %vltSplySignals_h           ;
    my $sensorSplySignal_pa    = '';
    my @vltSplySigCollect_a;
    my %vltSplySignalIds_h;
    my $evtExists_s            ='0';
    my $evtConnectorName_s     = '';
    my $evtShortName_s         = '';
    my $signalConfig_ph    = '';
    my $mRlySignalCfg_ph   = '';
    my $evtSignalConfig_ph = '';
    my $evtConfigFound_s   = '0';
    my $sS1Found_s         = '0';
    my $sS2Found_s         = '0';
    my $sS3Found_s         = '0';
    my $sS4Found_s         = '0';
    my $isSs1Exist_s       = '0';
    my $isSs2Exist_s       = '0';
    my $isSs3Exist_s       = '0';
    my $maxDev_s      = 0;
    my $hfile_s            = '';
    my $cfile_s            = '' ;
    my $Pbhfile_s          = '';
    my $Pbcfile_s          = '';
    my $report_s           = "";
    my $reportPb_s         = "";
    my $ecucGeneral_ph;
    my $signalConfigured_ph       = '';
    my $dioSignalInf_ph           = '';
    my $dioSgnShortName_ph        = '';
    my $configFileContent_s       = '';
    my $pbconfigFileContent_s     = '';
    my $pbconfigCFileContent_s    = '';
    my $strCfgDefine_s     = '';
    my $configSetNo_s       = '';
    my $varhfile_s          = '';
    my $varcfile_s          = '';
    my $cfgAllArrayPtr_s    = '';
    my $isRtcExists_s       = '';
    my $vltSplyCustName1_s  = '';
    my $vltSplyCustName2_s  = '';
    my $vltSplyCustName3_s  = '';
    my $vltSplyCustName4_s  = '';
    my $defCustName1_s      = 0;
    my $defCustName2_s      = 0;
    my $defCustName3_s      = 0;
    my $defCustName4_s      = 0;
    my $ecucUniqueList_ph   = '';
    my $ecucReduced_ph      = '';
    my $vardeffile_s        = '';
    my $redNoConfigSet_s    = '';
    my $varCfgdef_s         = '';
    my $dumpString_s        = '';
    my $rba_IoExtCy327_AllowStcApi_s  = 0 ;
    my $isMrlyExists_ph ;
    my $dioSignalRep_ph;
    my $ContainerForSpiSequences_s    = '';
    my %Cy327SpiPbDeviceData_h;
    my %Cy327SpiSequenceData_h;
	my $rxPinSignalName_s = 0;
    #---------------------------------------------------------------------------------------
    # READ Cfg header file template
    #---------------------------------------------------------------------------------------
    $hfile_s = conf_process::GetFileContent('rba_IoExtCy327', $DIR_h{scripts} . $template_files{hfile});
    #---------------------------------------------------------------------------------------
    # READ Cfg source file template
    #---------------------------------------------------------------------------------------
    $cfile_s = conf_process::GetFileContent('rba_IoExtCy327', $DIR_h{scripts} . $template_files{cfile});
    #---------------------------------------------------------------------------------------
    # READ PbCfg header file template
    #---------------------------------------------------------------------------------------
    $Pbhfile_s = conf_process::GetFileContent('rba_IoExtCy327', $DIR_h{scripts} . $template_files{PBhfile});
    #---------------------------------------------------------------------------------------
    # READ PbCfg source file template
    #---------------------------------------------------------------------------------------
    $Pbcfile_s = conf_process::GetFileContent('rba_IoExtCy327', $DIR_h{scripts} . $template_files{PBcfile});
    # Initialize the so far empty buffers
    my $reportHdr_s = InitCoreReport();
    $report_s .= $reportHdr_s;
    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("rba_IoExtCy327");

    #..................................................................................................................
    # For Post Build data reduction, need to use reduced data sets
    # Check if there are configuration values available
    if(defined $ecuc_ph)
    {
        # get list with unique config-sets
        $ecucUniqueList_ph = conf_process::GetPbDataSetUniqueList( $ecuc_ph->{rba_IoExtCy327_ConfigSet} );
        $ecucReduced_ph    = ShrinkHash($ecuc_ph, "rba_IoExtCy327_ConfigSet", $ecucUniqueList_ph );
        my $reducedConfigSet_pa = $ecucReduced_ph->{'rba_IoExtCy327_ConfigSet'};
        $configSetNo_s = @{$reducedConfigSet_pa};
    }

    #..................................................................................................................
    # dump input hash and unique list of data config sets
    my $dumper_s = Data::Dumper -> new([$ecuc_ph, $ecucUniqueList_ph, $ecucReduced_ph],
                           ["\$ecuc_ph{rba_IoExtCy327}",
                            "\$ecucUniqueList_ph",
                            "\$ecucReduced_ph{rba_IoExtCy327}"]);
    $dumpString_s = $dumper_s -> Dump();
    my $separator_s = "# ". "-" x 100 ."\n" ;
    $dumpString_s =~ s/;(?=\n.*\w+)/;\n$separator_s/gm;

    #===============================================================================================================

    # Check if there are configuration values available
    if (defined $ecuc_ph)
    {

        #-------------------------------------------------------------------------------------------------------
        # Check if rba_IoExtCy327_ConfigSet exists
        #--------------------------------------------------------------------------------------------------------

        if (!(exists $ecuc_ph->{'rba_IoExtCy327_ConfigSet'}))
        {
            conf_process::Exit("# ERROR (rba_IoExtCy327_EcucProc.pm)                    \n". ### error
                               "#                                                      \n". ### error
                               "# ARXML-Container rba_IoExtCy327_ConfigSet is missing  \n". ### error
                               "# minimum 1 required                                   \n". ### error
                               "#                                                      \n"  ### error
                              );                                                            ### error
        }
        $numConfigSet_s =  scalar @{$ecuc_ph->{rba_IoExtCy327_ConfigSet}};

        #-------------------------------------------------------------------------------------------
        # check config container ( at this point each container must be available)
        #-------------------------------------------------------------------------------------------
        if (!(exists $ecuc_ph->{'rba_IoExtCy327_General'}))
        {
            conf_process::Exit("# ERROR (rba_IoExtCy327_EcucProc.pm)                   \n".     ### error
                               "#                                                     \n".     ### error
                               "# ARXML-Container rba_IoExtCy327_General is missing   \n".     ### error
                               "#                                                     \n"      ### error
                              );                                                            ### error
        }
            if (!(exists $ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_DevErrorDetect'}))
        {
            conf_process::Exit("# ERROR (rba_IoExtCy327_EcucProc.pm)                  \n".     ### error
                               "#                                                    \n".     ### error
                               "# XML-Tag rba_IoExtCy327_DevErrorDetect is missing   \n".     ### error
                               "#                                                    \n"      ### error
                              );                                                            ### error
        }

        #If the tag "rba_IoExtCy327_AllowStcApi"  is configured to true then the driver must push information to NVM
        if($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_AllowStcApi'}{'content'} eq "true")
        {
         # forward to NVM, used to Store STC Mode attributes in NVRAM
         ForwardToNvm ();
        }

        if (lc($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_DevErrorDetect'}{'content'}) eq "true")
        {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT   STD_ON                \n";
        }
        else
        {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT   STD_OFF               \n";
        }

         if (lc($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_MemApi'}{'content'}) eq "true")
        {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_MEM_API    STD_ON                \n";
        }
        else
        {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_MEM_API    STD_OFF               \n";
        }


          if (!(exists $ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_VersionInfoApi'}))
        {
            conf_process::Exit("# ERROR (rba_IoExtCy327_EcucProc.pm)                    \n". ### error
                               "#                                                      \n". ### error
                               "# XML-Tag rba_IoExtCy327_VersionInfoApi is missing     \n". ### error
                               "#                                                      \n"  ### error
                              );                                                            ### error
        }
        if (lc($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_DiagPwrApi'}{'content'}) eq "true")
        {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_DIAGPWR_API     STD_ON                \n";
        }
        else
        {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_DIAGPWR_API     STD_OFF               \n";
        }

        if (lc($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_VersionInfoApi'}{'content'}) eq "true")
        {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_VERSION_INFO_API   STD_ON                \n";
        }
        else
        {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_VERSION_INFO_API   STD_OFF               \n";
        }

        if(lc($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_AllowStcApi'}{'content'}) eq "true")
        {
            $ContainerForDefines_s .= CreateDefine( "RBA_IOEXTCY327_CFG_STC_API",'STD_ON');
            $rba_IoExtCy327_AllowStcApi_s = 1;
        }
        else
        {
            $ContainerForDefines_s .= CreateDefine( "RBA_IOEXTCY327_CFG_STC_API",'STD_OFF');
        }

        if(exists($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_RxPin'}{'content'}))
        {
            $ContainerForDefines_s .= CreateDefine( "RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API",'STD_ON');
            $rxPinSignalName_s = 1;
            $ContainerForDefines_s .= CreateDefine( "RBA_IOEXTCY327_CAN_RX_XMCUDIO",
                                                   "rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_CY327_Can_Rx_Pin");

        }
        else
        {
            $ContainerForDefines_s .= CreateDefine( "RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API",'STD_OFF');
            $ContainerForDefines_s .= CreateDefine( "RBA_IOEXTCY327_CAN_RX_XMCUDIO",
                                                   "0xFFFF");
        }


        my $configSet_pa = $ecucReduced_ph->{'rba_IoExtCy327_ConfigSet'};
        $configSetNo_s = @{$configSet_pa};

        # ===============================================================================
        # Get general information for DIO STM Signals
        # Getting signal information for DIO Signals configured
        #=================================================================================
        if(defined $ecuc_ph)
        {
           $ecucGeneral_ph->{'General'} = GetGeneral( $nameAction_s, $ecuc_ph);
          ($signalConfigured_ph, $dioSignalInf_ph,
                           $dioSgnShortName_ph, $dioSignalRep_ph)= GetDioSignalConfig($nameAction_s,$ecucReduced_ph );
        }
        # for each post build dataset
        foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCy327_ConfigSet}})
        {
          my $register_WAK_CAN     = 0x00;    # CY327.WAK_CAN

          # get the post build dataset name
          my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCy327_Forward2Spi"
                                                         ,$currentSet_s->{'rba_IoExtCy327_ConfigSet__KEY'}{'content'}
                                                         );


    ($signalConfig_ph,$mRlySignalCfg_ph,$evtSignalConfig_ph, $maxNoSignalCfg_s )= GetConfig($nameAction_s,
                                                                                            $ecuc_ph );


    $sensorSplySignal_pa = $currentSet_s->{'rba_IoExtCy327_SignalVltSply'};
    %vltSplySignals_h = GetHashFromKeyedArray($nameAction_s, $sensorSplySignal_pa,
                        'rba_IoExtCy327_SignalVltSply', 'rba_IoExtCy327_SignalVltSply__KEY');
    foreach my $vltSply_s (sort(keys(%{vltSplySignals_h})))
    {
       my $evtConnectorName_s = $vltSplySignals_h{$vltSply_s}{'rba_IoExtCy327_ConnectedTo'}{'content'};
       my $signalConnector = GetSensorSupplyConnector($evtConnectorName_s);
       if((4 == $signalConnector) )
       {
          $evtConfigFound_s = 1;
       }
    }

    if(($evtConfigFound_s == 1) && !(defined $currentSet_s->{'rba_IoExtCy327_Evt'}
       {'rba_IoExtCy327_EvtConnector'}{'content'}) )
    {
         conf_process::Exit("# ERROR (rba_IoExtCy327_EcucProc.pm)                           \n". ### error
                            "#                                                             \n". ### error
                            "#  rba_IoExtCy327_Evt: rba_IoExtCy327EvtConnector is missing  \n". ### error
                            "#                                                             \n"  ### error
                           );                                                                   ### error
     }
     else
     {
       if(($evtConfigFound_s != 1) && (defined $currentSet_s->{'rba_IoExtCy327_Evt'}
          {'rba_IoExtCy327_EvtConnector'}{'content'}) )
     {
       conf_process::Exit("# ERROR (rba_IoExtCy327_EcucProc.pm)                                       \n". ### error
                          "#                                                                         \n". ### error
                          "#  rba_IoExtCy327_SignalVltSply: rba_IoExtCy327ConnectedTo is missing     \n". ### error
                          "#                                                                         \n"  ### error
                         );                                                                               ### error

         }

       }


     #**********************************************************************
     #Pushing the CY327_EVT in IoMcuDio
     #*********************************************************************

       if(($evtConfigFound_s == 1) && (defined $currentSet_s->{'rba_IoExtCy327_Evt'}
       {'rba_IoExtCy327_EvtConnector'}{'content'}))
       {
          # Update the Hash for the tags to be pushed to IoMcuDio
          #=======================================================
          my %pushData_h = (
                            'rba_IoMcuDio_SignalDio__KEY'      => {'content' => $evtSignalConfig_ph->{'shortname'}
                                                                  {$namePbVariant_s}},
                            'rba_IoMcuDio_Connector'           => {'content' => $currentSet_s->{'rba_IoExtCy327_Evt'}
                                                                  {'rba_IoExtCy327_EvtConnector'}{'content'}},
                            'rba_IoMcuDio_Direction'           => {'content' => 'Output'},
                            'rba_IoMcuDio_DirectionChangeable' => {'content' => 'false'},
                            'rba_IoMcuDio_InitState'           => {'content' => $evtSignalConfig_ph->{'InitState'}
                                                                                {$namePbVariant_s}},
                        );
           # Push the customer specific name to McuDio  only if the tag is defined
           #=======================================================================
           if (defined $evtSignalConfig_ph->{'CustomerSpecificName'}{$namePbVariant_s})
           {
              $pushData_h{'rba_IoMcuDio_CustSpecName'}{'content'} = $evtSignalConfig_ph->{'CustomerSpecificName'}
                                                                    {$namePbVariant_s};
           }
        conf_process::Push(
            "rba_IoExtCy327",
            ["rba_IoMcuDio"],
            {
                'rba_IoMcuDio__KEY'       => {'content' => 'rba_IoMcuDio'},
                'rba_IoMcuDio_ConfigSet' =>
                {
                    'rba_IoMcuDio_ConfigSet__KEY' => {'content' =>  'rba_IoMcuDio_ConfigSet'.$namePbVariant_s},
                    'rba_IoMcuDio_SignalDio'      => [\%pushData_h],
                },
            },
            '/RB/RBA/rba_IoMcuDio/EcucModuleDefs'
        );
        conf_process::Log("Forwarded data to rba_IoMcuDio as Dio device for config $namePbVariant_s");
        conf_process::Log("");
        $evtConfigFound_s = 0;
       }

 if(exists($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_RxPin'}{'content'}))
 {
     #**********************************************************************
     #Pushing the CY327_Can_Rx_Pin in IoMcuDio
     #*********************************************************************

          # Update the Hash for the tags to be pushed to IoMcuDio
          #=======================================================
          my %pushData_h = (
                            'rba_IoMcuDio_SignalDio__KEY'      => {'content' => 'CY327_Can_Rx_Pin'},
                            'rba_IoMcuDio_Connector'           =>  {'content' => $ecuc_ph->{'rba_IoExtCy327_General'}
                                                                    {'rba_IoExtCy327_RxPin'}{'content'}},
                            'rba_IoMcuDio_Direction'           => {'content' => 'Input'},
                            'rba_IoMcuDio_DirectionChangeable' => {'content' => 'false'},

                        );

            conf_process::Push(
            "rba_IoExtCy327",
            ["rba_IoMcuDio"],
            {
                'rba_IoMcuDio__KEY'       => {'content' => 'rba_IoMcuDio'},
                'rba_IoMcuDio_ConfigSet' =>
                {
                    'rba_IoMcuDio_ConfigSet__KEY' => {'content' =>  'rba_IoMcuDio_ConfigSet'.$namePbVariant_s},
                    'rba_IoMcuDio_SignalDio'      => [\%pushData_h],
                },
            },
            '/RB/RBA/rba_IoMcuDio/EcucModuleDefs'
        );
        conf_process::Log("Forwarded data to rba_IoMcuDio as Dio device for config $namePbVariant_s");
        conf_process::Log("");
 }
     #**********************************************************************
     # push keep alive i.e. Register in IoExtLib for peripheral monitoring
     #**********************************************************************

    my @DeviceList_a = ();

    foreach my $dev (0..$maxDev_s)
        {
          my %DeviceHash_h;
          $DeviceHash_h{'content'} = $dev;
          push(@DeviceList_a, \%DeviceHash_h);
        }

        conf_process::Push(
          'rba_IoExtCy327',
          ["rba_IoExtLib"],
          {
            'rba_IoExtLib__KEY'      => { 'content' => 'rba_IoExtLib' },
            'rba_IoExtLib_ConfigSet' =>
            [
              {
                'rba_IoExtLib_ConfigSet__KEY' => { 'content' => 'rba_IoExtLib_ConfigSet' . $namePbVariant_s },
                'rba_IoExtLib_KeepAlive' =>
                [
                  { 'rba_IoExtLib_KeepAlive__KEY' => { 'content' => 'Cy327'},
                    'rba_IoExtLib_IncludeHeader'  => { 'content' => 'rba_IoExtCy327.h'},
                    'rba_IoExtLib_DevNum'         => \@DeviceList_a,
                    'rba_IoExtLib_DrvFunc'        => { 'content' => 'rba_IoExtCy327_KeepAliveError'},
                    'rba_IoExtLib_IniFunc'        => { 'content' => 'rba_IoExtCy327_KeepAliveErrorIni'}
                  }
                ]
              }
            ],
          },
          '/RB/RBA/rba_IoExtLib/EcucModuleDefs'
        );
        #-------------------------------------------------------------------------------------------
        # check config container ( at this point each container must be available
        #-------------------------------------------------------------------------------------------
        if (!(exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}))
        {
            conf_process::Exit("# ERROR (rba_IoExtCy327_EcucProc.pm)                           \n". ### error
                               "#                                                             \n". ### error
                               "# ARXML-Container rba_IoExtCy327_DeviceSettings is missing    \n". ### error
                               "#                                                             \n"  ### error
                              );                                                                   ### error
        }

        # The above variables are added for use, when more number of chips are added.
        #But currently the SW supports for only one chip.
        $cfg_devicepresent = "1";
        $numChips = 1;

        # **********************************************************************************************
        # Do all the other stuff only if the CY327 is present
        if  ($cfg_devicepresent > "0")
        {
        # at this version of Cy327 device driver only 1 CY327 device are supported by the device
        # driver. Therefore the script will abort when the device number is larger than 1 !!!
        # Later when the support of several CY327 device is implemented this condition must be deleted !
        if($numChips > 1)
        {
            conf_process::Exit(
                "\nERROR (Cy327)\n" .
                "The device driver Cy327 only supports 1 CY327 device.\n" .
                "Adapt the value of the tag."
                    );
        }
        #-------------------------------------------------------------------------------------------
        # check config container ( at this point each container must be available
        #-------------------------------------------------------------------------------------------
        if (!(exists $currentSet_s->{'rba_IoExtCy327_VoltageRegulator'}))
        {
            conf_process::Exit("# ERROR (rba_IoExtCy327_EcucProc.pm)                           \n". ### error
                               "#                                                             \n". ### error
                               "# ARXML-Container rba_IoExtCy327_VoltageRegulator is missing  \n". ### error
                               "#                                                             \n"  ### error
                              );                                                                   ### error
        }
        #-------------------------------------------------------------------------------------------
        # check config container ( at this point each container must be available
        #-------------------------------------------------------------------------------------------
        if (!(exists $currentSet_s->{'rba_IoExtCy327_Booster'}))
        {
            conf_process::Exit("# ERROR (rba_IoExtCy327_EcucProc.pm)                   \n". ### error
                               "#                                                     \n". ### error
                               "# ARXML-Container rba_IoExtCy327_Booster is missing   \n". ### error
                               "#                                                     \n"  ### error
                              );                                                           ### error
        }


        # **********************************************************************************************
        if (exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_PermSplySys'}{'content'})
         {
             $cfg_permsplysys_sy =  conf_process::GetBoolean($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}
                                    {'rba_IoExtCy327_PermSplySys'}{'content'});
         }
         else
         {
                conf_process::Exit("# ERROR Permanently supplied system tag(rba_IoExtCy327_PermSplySys)
                                    is not configured!\n");
         }

        if (!(exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_MonitoringModuleReset'}
                      {'content'}))
         {

                conf_process::Exit("# ERROR monitoring module reset tag(rba_IoExtCy327_MonitoringModuleReset)
                                    is not configured!\n");
         }

         if (exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_EnDsPwrFlrRst'}{'content'})
         {
             $cfg_EnDsPwrFlrRst_sy = conf_process::GetBoolean($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}
                                     {'rba_IoExtCy327_EnDsPwrFlrRst'}{'content'});

         }
         else
         {
                conf_process::Exit("# ERROR Permanently supplied system tag(rba_IoExtCy327_EnDsPwrFlrRst)
                                   is not configured!\n");
         }

         if (defined($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_PermSplySys'}{'content'}))
         {
          if (defined($currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_ConnectedTo'}{'content'}))
          {
           if (defined($currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgOnDist'}{'content'}))
            {

            }
            else
            {
                conf_process::Exit("# ERROR tag(rba_IoExtCy327_MrlyOlScgOnDist)is not defined. !\n".
                                   "#                                                           \n". ### error
                                   "# Possible values are true or false for PSS system          \n". ### error
                                   "# And always false for NPSS System                          \n"  ### error
                                   );                                                                ### error
            }
          }
         }
             # Init the SPI sequences based on Number of chips if Number of chip is 1 then seq2 is not reqd
             if($numConfig_s == '0')
             {
                %Cy327SpiSequenceData_h = InitSpiSequences($numChips, $rba_IoExtCy327_AllowStcApi_s,
				                                           $rxPinSignalName_s);
                %Cy327SpiPbDeviceData_h = InitPBSpiSequences($numConfigSet_s);
                $ContainerForDefines_s .= "#define RBA_IOEXTCY327_NUM_CHIPS ".$numChips."u\n";
             }

            # **********************************************************************************************
            # evaluate CY327_MISC
            # **********************************************************************************************
            $report_s .= "Miscellaneous configuration:\n";
            $report_s .= "============================\n";
            # **********************************************************************************************
            # **********************************************************************************************

            if ((exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_SpiDriver'}{'content'}))
            {
              my $spidriver = $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_SpiDriver'}{'content'};
                if ($spidriver eq "STRONG")
                {
                   $register_CONF = $register_CONF & ~0x06;
                   $report_s .= "  - SPI strength strong 10ns                            (CONF.2 = 0 ; CONF.1 = 0)\n";
                }
                elsif ($spidriver eq "MEDIUM")
                {
                   $register_CONF = $register_CONF & ~0x06;
                   $register_CONF = $register_CONF |  0x04;
                   $report_s .= "  - SPI strength medium 20ns                           (CONF.2 = 1 ; CONF.1 = 0)\n";
                }
                elsif ($spidriver eq "WEAK")
                {
                   $register_CONF = $register_CONF & ~0x06;
                   $register_CONF = $register_CONF |  0x02;
                   $report_s .= "  - SPI strength weak 40ns                              (CONF.2 = 0 ; CONF.1 = 1)\n";
                }
                elsif ($spidriver eq "WEAKEST")
                {
                   $register_CONF = $register_CONF |  0x06;
                   $report_s .= "  - SPI strength weakest 80ns                           (CONF.2 = 1 ; CONF.1 = 1)\n";
                }
                else
                {
                   conf_process::Exit("# ERROR SPI driver tag(rba_IoExtCy327_SpiDriver)is not configured!\n");
                }
            }
            # **********************************************************************************************
            if (exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_LINReference'}{'content'})
            {
                if (uc($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_LINReference'}
                   {'content'}) eq "VDD5")
                {
                   $register_CONF = $register_CONF |  0x08;
                   $report_s .= "  - LIN reference is VDD5                              (CONF.3 = 1)\n";
                }
                else
                {
                   $register_CONF = $register_CONF & ~0x08;
                   $report_s .= "  - LIN reference is USUP                              (CONF.3 = 0)\n";
                }
            }
            # **********************************************************************************************
            if (exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanTrasmitterWda'}{'content'})
            {
                if (lc($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanTrasmitterWda'}
                    {'content'}) eq "true")
                {
                   $register_INIT_REG = $register_INIT_REG |  0x08;
                   $report_s .= "  - WDA disables transmitter of the CAN driver         (INIT.3 = 1 )\n";
                }
                else
                {
                   $register_INIT_REG = $register_INIT_REG & ~0x08;
                   $report_s .= "  - WDA does not effect the CAN driver                 (INIT.3 = 0)\n";
                }
            }

            # if the Tag rba_IoExtCy327_EnableCanWakupInit is not configured then default value must be selected
            my $enableCanWakeUp = 'CanWakeUpDisable';

            # If the Tag rba_IoExtCy327_EnableCanWakupInit is configured then load value to the local variable.
            if (exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_EnableCanWakupInit'}{'content'})
            {
               $enableCanWakeUp = $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_EnableCanWakupInit'}
                                  {'content'};
            }

            if ($enableCanWakeUp eq 'CanWakeUpDisable')
            {
                # *********disable CAN wakeup in init******************************************

                $register_WAK_CAN = $register_WAK_CAN |  0x80;
                $report_s .= "  - Disable CAN WAK                                     (WAK_CAN.7 = 1 )\n";

                # **************disable CAN wakeup in init*****************************************

                $register_WAK_CAN = $register_WAK_CAN |  0x02;
                $report_s .= "  - Disable CAN WAKUP COND                              (WAK_CAN.1 = 1 )\n";
            }

            elsif ($enableCanWakeUp eq 'CanWakeUpAtype')
            {
                # *********Set CAN wakeupA type in init******************************************

                $register_WAK_CAN = $register_WAK_CAN |  0x40;
                $report_s .= "  - Set CAN wakeupA type                                     (WAK_CAN.6 = 1 )\n";

                # **************Set CAN wakeupA type in init*****************************************

                $register_WAK_CAN = $register_WAK_CAN |  0x02;
                $report_s .= "  -Set CAN wakeupA type COND                              (WAK_CAN.1 = 1 )\n";
            }

            elsif ($enableCanWakeUp eq 'CanWakeUpBtype')
            {
                # *********Set CAN wakeupB type in init******************************************

                $register_WAK_CAN = $register_WAK_CAN |  0x80;
                $report_s .= "  - Set CAN wakeupB type                                    (WAK_CAN.7 = 1 )\n";

                # **************Set CAN wakeupB type in init*****************************************

                $register_WAK_CAN = $register_WAK_CAN |  0x01;
                $report_s .= "  - Set CAN wakeupB type COND                              (WAK_CAN.0 = 1 )\n";
            }

            elsif ($enableCanWakeUp eq 'CanWakeUpCtype')
            {
                # *********Set CAN wakeupC type in init******************************************

                $register_WAK_CAN = $register_WAK_CAN |  0x40;
                $report_s .= "  - Set CAN wakeupC type                                    (WAK_CAN.6 = 1 )\n";

                # **************Set CAN wakeupC type in init*****************************************

                $register_WAK_CAN = $register_WAK_CAN |  0x01;
                $report_s .= "  - Set CAN wakeupC type COND                              (WAK_CAN.0 = 1 )\n";
            }

            if (exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanStandBy'}{'content'})
            {
                if ((($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanStandBy'}
                   {'content'}) eq 'SetCanStandBy') ||
                   (uc($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanStandBy'}
                   {'content'}) eq '1'))
                {
                   $register_WAK_CAN = $register_WAK_CAN |  0x10;
                   $report_s .= "  - Enable CAN Standby                                 (WAK_CAN.4 = 1 )\n";
                }
                elsif ((($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanStandBy'}{'content'})
                       eq 'ClearCanStandBy') ||
                       (uc($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanStandBy'}{'content'})
                       eq '0' ))
                {
                # clear the corrospondiong bits in the WAK_CAN during init(softreset)
                }
                elsif ((($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanStandBy'}{'content'})
                       eq 'NoChangeCanStandBy') ||
                       (uc($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanStandBy'}{'content'})
                       eq '2' ))
                {
                # set flag to read the value before write durnig init
                $cfg_mi_canstbyena = $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_CanStandBy'}
                                     {'content'};
                }
                else
                {
                conf_process::Exit("Wrong value passed to tag rba_IoExtCy327_CanStandBy for config set
                                             $namePbVariant_s  \n");
                }
            }
            # **********************************************************************************************

                   $register_WAK_INI = $register_WAK_INI |  0x01;
                   $report_s .= "  - WAK PIN1 is Edge sensitive                        (WAK_INI.0 = 1 )\n";
                                  $register_WAK_INI = $register_WAK_INI |  0x02;
                   $report_s .= "  - WAK PIN2 is Edge sensitive                        (WAK_INI.1 = 1 )\n";
                                  $register_WAK_INI = $register_WAK_INI |  0x04;
                   $report_s .= "  - WAK PIN3 is Edge sensitive                        (WAK_INI.2 = 1 )\n";

            # **********************************************************************************************
                   # nothing to do because WR_STATUS cmd was init by 0
                   $report_s .= "  - STC_WAK signal normal function                  (WAK_INI.3 = 0 )\n";

            # **********************************************************************************************
                   # nothing to do because WR_STATUS cmd was init by 0
                   $report_s .= "  - STC_OFF signal normal function                  (WAK_INI.4 = 0 )\n";

            # **********************************************************************************************
            if (exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_OnPinDeb'}{'content'})
            {
                my $spidriver = $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_OnPinDeb'}
                                {'content'};
                if ($spidriver eq "deb_4ms")
                {
                   $register_WAK_INI = $register_WAK_INI & ~0xC0;
                   $report_s .= "  - Debounce time at pin [ON] is typ. 4 ms             (CONF.7 = 0 ; CONF.6 = 0)\n";
                }
                elsif ($spidriver eq "deb_8ms")
                {
                   $register_WAK_INI = $register_WAK_INI & ~0xC0;
                   $register_WAK_INI = $register_WAK_INI |  0x40;
                   $report_s .= "  - Debounce time at pin [ON] is typ. 8 ms             (CONF.7 = 0 ; CONF.6 = 1)\n";
                }
                elsif ($spidriver eq "deb_16ms")
                {
                   $register_WAK_INI = $register_WAK_INI & ~0xC0;
                   $register_WAK_INI = $register_WAK_INI |  0x80;
                   $report_s .= "  - Debounce time at pin [ON] is typ. 16 ms              (CONF.7 = 1 ; CONF.6 = 0)\n";
                }
                elsif ($spidriver eq "deb_32ms")
                {
                   $register_WAK_INI = $register_WAK_INI |  0xC0;
                   $report_s .= "  - Debounce time at pin [ON] is typ. 32 ms              (CONF.7 = 1 ; CONF.6 = 1)\n";
                }
                else
                {
                 # default value needs to be selected
                }
            }
            # **********************************************************************************************

            if (exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_RstOnEna'}{'content'})
            {
                if (lc($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_RstOnEna'}{'content'})
                    eq "true")
                {
                   $register_CONF = $register_CONF |  0x40;
                   $report_s .= "  - T15[ON]-RST  is a reset source for[RSTON]          (CONF.6 = 1)\n";
                }
                else
                {
                   $register_CONF = $register_CONF & ~0x40;
                   $report_s .= "  - T15[ON]-RST is not reset source for[RSTON]         (CONF.6 = 0)\n";
                }
            }
            # **********************************************************************************************
            if (exists $currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_RstcSwEna'}{'content'})
            {
                if (lc($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_RstcSwEna'}{'content'})
                    eq "true")
                {
                   $register_CONF = $register_CONF |  0x20;
                   $report_s .= "  - RSTC_SW reset impulse is possible                   (CONF.5 = 1)\n";
                }
                else
                {
                   $register_CONF = $register_CONF & ~0x20;
                   $report_s .= "  - RSTC_SW reset impulse is not possible              (CONF.5 = 0)\n";
                }
            }

            $report_s .= "\n";


        # **********************************************************************************************
        # evaluate CY327_MAIN_RELAY
        # **********************************************************************************************
        $report_s .= "Main Relay configuration:\n";
        $report_s .= "============================\n";
        if( defined $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_CustSpecName'}{'content'} )
        {
          $report_s .= "Customer Specific Name =>". $currentSet_s->{'rba_IoExtCy327_SignalMrly'}
                       {'rba_IoExtCy327_CustSpecName'}{'content'};
        }
        # **********************************************************************************************
       if (defined $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgOnDist'}{'content'})
        {
          $cfg_mr_olscgon = $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgOnDist'}{'content'};
        }
        # Check if the system is PSS and NPSS
        #========================================
        if($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_PermSplySys'}{'content'} eq "true")
        {
          #-----------------------------------------------------------------------------------------------
          $value =160;         # default value
          $olscg    = 0;        # set defaultvalue for number of addition SPI commands for delay
          $offolscg = $olscg;   # set defaultvalue for number of addition SPI commands for delay
          if (defined $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgTime'}{'content'})
          {
            $value =  $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgTime'}{'content'};
            if (!( ( ( $value =~ m/\d+/ ) ) &&    # zahlen
                   (!( $value =~ m/\D+/ ) ) &&    # keine buchstaben
                   ( ( $value >= 60     ) ) &&    # min value
                   ( ( $value <= 1000    ) )   ) ) # max value
            {
                conf_process::Exit("# ERROR (${Mm})                                                       \n".
                                   "#                                                                     \n".
                                   "# XML-Tag Testpulse T2 powerstage switch off time has wrong value     \n".
                                   "#                                                                     \n".
                                   "# WRONG    value    : ${value}                                        \n".
                                   "# POSSIBLE values   : 60..1000                                        \n".
                                   "# DEFAULT  value    : 160                                             \n".
                                   "#                                                                     \n"
                                  );
            }

          }

          # calculate number of additional SPI commands for delay
          if($value >=60 )
          {
           $olscg = (($value-60) / 20);
          }
          $value =160;         # default value
          #-----------------------------------------------------------------------------------------------
          if (defined $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgOffTime'}{'content'})
          {
           $value =  $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgOffTime'}{'content'};
            if (!( ( ( $value =~ m/\d+/ ) ) &&    # zahlen
                   (!( $value =~ m/\D+/ ) ) &&    # keine buchstaben
                   ( ( $value >= 60     ) ) &&    # min value
                   ( ( $value <= 1000    ) )   ) ) # max value
            {
                conf_process::Exit("# ERROR (${Mm})                                                   \n".
                                   "#                                                                 \n".
                                   "# XML-Tag Testpulse T1 powerstage switch off time has wrong value \n".
                                   "#                                                                 \n".
                                   "# WRONG    value    : ${value}                                    \n".
                                   "# POSSIBLE values   : 60..1000                                    \n".
                                   "# DEFAULT  value    : 160                                         \n".
                                   "#                                                                 \n"
                                  );
            }

           }

           # calculate number of additional SPI commands for delay
           if($value >=60 )
           {
             $offolscg = (($value-60) / 20);
           }


          # sequence TI1set must be adapted because the delay requires more spi commands
          # detect OL/SCG (during MR=off)
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{UNLOCK       => 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{WR_MR        => 0x01,};
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{WR_STATUS_OFF=> 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{RD_WAK       => 0,   };

          $i= 0;
          do
          {
            push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{RD_STATUS=> 0,   };
            $i++;
          } until ($i >= $offolscg);

          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{RD_MR_OLSCG  => 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{WR_STATUS_ORI=> 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{WR_MR_ORI    => 0x00,};
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{LOCK         => 0,   };


          # sequence TI2set must be adapted because the delay requires more spi commands
          # distinction OL-SCG (during all times)
          push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{UNLOCK       => 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{WR_MR        => 0x02,};
          push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{WR_STATUS_OFF=> 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{RD_WAK       => 0,   };

          $i= 0;
         do
         {
            push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{RD_STATUS=> 0,   };
            $i++;
         } until ($i >= $olscg);

         push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{RD_MR_OLSCG  => 0,   };
         push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{WR_STATUS_ORI=> 0,   };
         push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{WR_MR_ORI    => 0x00,};
         push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{LOCK         => 0,   };


         $report_s .= "\nMainRelay diagnosis timing: \n".
                     "=========================== \n".
                   "Test pulse T1: MainRelay off time is " . ($offolscg*20+20) . "us \n";

         if ($cfg_mr_olscgon eq "true")
         {
             $report_s .= "Test pulse T2: MainRelay off time is " . ($olscg*20+20) . "us \n";
         }
         else
         {
            $report_s .= "Test pulse T2: disabled (no OL/SCG distinction) \n";
         }

         $report_s .= "CY327_PERMSPLYSYS_SY = ";

         if ($cfg_permsplysys_sy eq "0")
         {
            $report_s .= "0 (non permantently supplied system)\n";
         }
         else
         {
            $report_s .= "1 (permantently supplied system)\n\n";
         }

         $report_s .= "\n";
        }
        else
        {
          # sequence TI1set must be adapted because the delay requires more spi commands
          # detect OL/SCG (during MR=off)

          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{UNLOCK       => 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{WR_MR        => 0x00,};
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{WR_STATUS_OFF=> 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{RD_WAK       => 0,   };

          $i= 0;
          do
          {
            push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{RD_STATUS=> 0,   };
            $i++;
          } until ($i >1);

          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{RD_MR_OLSCG  => 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{WR_STATUS_ORI=> 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{WR_MR_ORI    => 0x00,};
          push @{ $Cy327SpiPbDeviceData_h{"TI1Set"}[$numConfig_s]{"seq"} },{LOCK         => 0,   };


          # sequence TI2set must be adapted because the delay requires more spi commands
          # distinction OL-SCG (during all times)
          push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{UNLOCK       => 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{WR_MR        => 0x00,};
          push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{WR_STATUS_OFF=> 0,   };
          push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{RD_WAK       => 0,   };

          $i= 0;
         do
         {
            push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{RD_STATUS=> 0,   };
            $i++;
         } until ($i >1);

         push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{RD_MR_OLSCG  => 0,   };
         push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{WR_STATUS_ORI=> 0,   };
         push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{WR_MR_ORI    => 0x00,};
         push @{ $Cy327SpiPbDeviceData_h{"TI2Set"}[$numConfig_s]{"seq"} },{LOCK         => 0,   };

          if (defined $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgOffTime'}{'content'})
          {
                conf_process::Exit("# ERROR (${Mm})                                             \n".
                                   "#                                                           \n".
                                   "# XML-Tag Testpulse T1 Test pulse is configure              \n".
                                   "#                                                           \n".
                                   "# For NPSS System T1 cannot be configured                   \n".
                                   "# Remove the T1 OL SCG distinction time period              \n".
                                   "#                                                           \n"
                                  );
          }

          if (defined $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgTime'}{'content'})
          {
                conf_process::Exit("# ERROR (${Mm})                                             \n".
                                   "#                                                           \n".
                                   "# XML-Tag Testpulse T2 Test pulse is configure              \n".
                                   "#                                                           \n".
                                   "# For NPSS System T2 cannot be configured                   \n".
                                   "# Remove the T2 time period                                 \n".
                                   "#                                                           \n"
                                  );
          }
          if (defined $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgOnDist'}{'content'}
              eq 'true')
          {
               conf_process::Exit("# ERROR (${Mm})                                              \n".
                                   "#                                                           \n".
                                   "# XML-Tag OL/SCG distinction is set to True                 \n".
                                   "#                                                           \n".
                                   "# For NPSS System Only SCG can be detected                  \n".
                                   "# No OL/SCG is required                                     \n".
                                   "# Set OL/SCG distinction to False                           \n"
                                  );
          }
        }
        #check if the signal for the Main Relay has been defined
        if(exists $currentSet_s ->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_SignalMrly__KEY'}{'content'})
        {
           $nameMainRlySignal_s = $currentSet_s ->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_SignalMrly__KEY'}
                                  {'content'};
           my $signalMrly_ph = $currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_ConnectedTo'}{'content'};
          $nameMRlySignalId_s = GetSignalNumber($signalMrly_ph );
          $isMrlyExists_ph->{$namePbVariant_s} = 1;
        }
        else
        {
          $isMrlyExists_ph->{$namePbVariant_s} = 0;
        }

        if (exists $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_VtTstplsNumMax'}{'content'})
        {
            $value_tstpls_nummax =  $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_VtTstplsNumMax'}{'content'} ;
             if (!( ( ( $value_tstpls_nummax =~ m/\d+/ ) ) &&    # zahlen
                (!( $value_tstpls_nummax =~ m/\D+/ ) ) &&    # keine buchstaben
                ( ( $value_tstpls_nummax >= 1    ) ) &&    # min value
                ( ( $value_tstpls_nummax <= 255   ) )   ) ) # max value
                {
                    conf_process::Exit("# ERROR (${Mm})                                                \n".
                                       "#                                                              \n".
                                       "# XML-Tag Sensor Supply number of test pulses has wrong value  \n".
                                       "#                                                              \n".
                                       "# WRONG    value    : ${value_tstpls_nummax}                   \n".
                                       "# POSSIBLE values   : 1 to 255                                 \n".
                                       "# DEFAULT  value    : 5                                        \n".
                                       "#                                                              \n"
                                      );
                }

                else
                {

                }
            }
            # **********************************************************************************************
            if (exists  $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_VtPlsActOffTime'}{'content'})
            {
               $value_tstpls_recover = $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_VtPlsActOffTime'}
                                       {'content'};
                if (!( ( ( $value_tstpls_recover =~ m/\d+/ ) ) &&    # zahlen
                       (!( $value_tstpls_recover =~ m/\D+/ ) ) &&    # keine buchstaben
                       ( ( $value_tstpls_recover >= 1000   ) ) &&    # min value
                       ( ( $value_tstpls_recover <= 60000  ) )   ) ) # max value
                {
                    conf_process::Exit("# ERROR (${Mm})                                             \n".
                                       "#                                                           \n".
                                       "# XML-Tag Sensor Supply recover time has wrong value        \n".
                                       "#                                                           \n".
                                       "# WRONG    value    : ${value_tstpls_recover}               \n".
                                       "# POSSIBLE values   : 1000 - 60000                          \n".
                                       "# DEFAULT  value    : 1000                                  \n".
                                       "#                                                           \n"
                                      );
                }
                else
                {

                }

            }
            # **********************************************************************************************
            if (exists  $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_VtPlsActOnTime'}{'content'})
            {
               $value_tstpls_OnTime_s =   $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_VtPlsActOnTime'}
                                          {'content'};
                if (!( ( ( $value_tstpls_OnTime_s =~ m/\d+/ ) ) &&    # zahlen
                       (!( $value_tstpls_OnTime_s =~ m/\D+/ ) ) &&    # keine buchstaben
                       ( ( $value_tstpls_OnTime_s >= 1   ) ) &&    # min value
                       ( ( $value_tstpls_OnTime_s <= 6  ) )   ) ) # max value
                {
                    conf_process::Exit("# ERROR (${Mm})                                             \n".
                                       "#                                                           \n".
                                       "# XML-Tag Sensor Supply recover time has wrong value        \n".
                                       "#                                                           \n".
                                       "# WRONG    value    : ${value_tstpls_OnTime_s}              \n".
                                       "# POSSIBLE values   : 1  to 6                               \n".
                                       "# DEFAULT  value    : 1                                     \n".
                                       "#                                                           \n"
                                      );
                }
                else
                {

                }

            }
            $report_s .= "\n";

            $sensorSplySignal_pa = $currentSet_s->{'rba_IoExtCy327_SignalVltSply'};
            %vltSplySignals_h = GetHashFromKeyedArray($nameAction_s, $sensorSplySignal_pa,
                                'rba_IoExtCy327_SignalVltSply', 'rba_IoExtCy327_SignalVltSply__KEY');
            $maxNoVltSplySignals_s = keys(%{vltSplySignals_h});
            foreach my $vltSignal_s (sort(keys(%{vltSplySignals_h})))
            {
               my $signal_ShortName_s = $vltSignal_s;
               push(@vltSplySigCollect_a,$signal_ShortName_s);
            }
            if(exists $currentSet_s ->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_SignalMrly__KEY'}{'content'})
            {
              $maxNoSignalCfg_s = $maxNoVltSplySignals_s + 1;
            }

           # **********************************************************************************************
           # evaluate CY327_SENSORSUPPLY
           # **********************************************************************************************
            $report_s .= "Sensor Supply configuration:\n";
            $report_s .= "============================\n";

            foreach my $vltSignal_s (sort(keys(%{vltSplySignals_h})))
            {
              $evtConnectorName_s = $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_ConnectedTo'}{'content'};
              my $signalConnector = GetSensorSupplyConnector($evtConnectorName_s);
               if($signalConnector == 1)
               {
                 $sS1Found_s = 1;
                 $isSs1Exist_s = '1';

                 if(defined $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_CustSpecName'}{'content'})
                 {
                   $vltSplyCustName1_s = $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_CustSpecName'}{'content'};
                   $defCustName1_s  = 1;
                 }
               }
               elsif($signalConnector ==2)
               {
                    $sS2Found_s = 1;
                    $isSs2Exist_s = '1';
                    if(defined $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_CustSpecName'}{'content'})
                    {
                      $vltSplyCustName2_s = $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_CustSpecName'}{'content'};
                      $defCustName2_s = 1;
                    }
               }
             elsif($signalConnector ==3)
             {
                 $sS3Found_s = 1;
                 $isSs3Exist_s = '1';
                 if(defined $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_CustSpecName'}{'content'})
                 {
                   $vltSplyCustName3_s = $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_CustSpecName'}{'content'};
                   $defCustName3_s = 1;
                 }
              }
              elsif($signalConnector == 4)
              {
                  $sS4Found_s =1;
                  if(defined $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_CustSpecName'}{'content'})
                  {
                    $vltSplyCustName4_s = $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_CustSpecName'}
                                          {'content'};
                    $defCustName4_s = 1;
                  }

               }
               else
               {

               }

            }# End of foreach

            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

             if ($sS1Found_s == 1)
             {
                 $register_INIT_REG = $register_INIT_REG & ~0x01;
                 if($defCustName1_s == 1)
                 {
                    $report_s .= "Customer Sepecific Name =>" . $vltSplyCustName1_s."\n";
                    $report_s .= "=====================================================";
                    $defCustName1_s = 0;
                 }
                 $report_s .= "  - Sensor supply 1 enabled     (INIT.0 = 0)\n";
                 $sS1Found_s = 0;
             }
             else
             {
                  $register_INIT_REG = $register_INIT_REG | 0x01;
                  $report_s .= "  - Sensor supply 1 disabled    (INIT.0 = 1)\n";
              }

             if ($sS2Found_s == 1)
             {
                 $register_INIT_REG = $register_INIT_REG & ~0x02;
                 if($defCustName2_s == 1)
                 {
                    $report_s .= "Customer Sepecific Name =>" . $vltSplyCustName2_s."\n";
                    $report_s .= "=====================================================";
                    $defCustName2_s = 0;
                 }
                 $report_s .= "  - Sensor supply 2 enabled     (INIT.1 = 0)\n";
                 $sS2Found_s = 0;
             }
             else
             {
                  $register_INIT_REG = $register_INIT_REG | 0x02;
                  $report_s .= "  - Sensor supply 2 disabled    (INIT.1 = 1)\n";
             }

             if ($sS3Found_s == 1)
             {
                 $register_INIT_REG = $register_INIT_REG & ~0x04;
                 if($defCustName3_s == 1)
                 {
                   $report_s .= "Customer Sepecific Name =>" . $vltSplyCustName3_s."\n";
                   $report_s .= "=====================================================";
                   $defCustName3_s = 0;
                 }
                 $report_s .= "  - Sensor supply 3 enabled     (INIT.2 = 0)\n";
                 $sS3Found_s = 0;
             }
             else
             {
                  $register_INIT_REG = $register_INIT_REG | 0x04;
                  $report_s .= "  - Sensor supply 3 disabled    (INIT.2 = 1)\n";
             }


             if($sS4Found_s == 1)
             {
                if($defCustName4_s == 1)
                {
                   $report_s .= "EVT configuration:\n";
                   $report_s .= "============================\n";
                   $report_s .= "Customer Sepecific Name =>" .$vltSplyCustName4_s."\n";
                   $report_s .= "=====================================================\n\n";
                   $defCustName4_s = 0;
                }

             }



            #**********************************************************************************************
            #evaluate Voltage Tracker
            #**********************************************************************************************
            foreach my $vltSignal_s (sort(keys(%{vltSplySignals_h})))
            {
              $evtConnectorName_s = $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_ConnectedTo'}{'content'};
              my $signalConnector = GetSensorSupplyConnector($evtConnectorName_s);
              $evtShortName_s = $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_SignalVltSply__KEY'}{'content'};
              if(($signalConnector == 4) && (defined $currentSet_s->{'rba_IoExtCy327_Evt'}
                 {'rba_IoExtCy327_EvtConnector'}{'content'}))
              {
                $evtExists_s =1;
              }

            }
            # **********************************************************************************************
            # evaluate rba_IoExtCy327_SignalRtc
            # **********************************************************************************************
            $report_s .= "STC timer signal configuration:\n";
            $report_s .= "================================\n";

            my $nameConfigSet_s = $currentSet_s->{'rba_IoExtCy327_ConfigSet__KEY'}{'content'};

            #If the tag "rba_IoExtCy327_AllowStcApi" is configured to true only
             # then driver must evaluate the RTC tags
            if($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_AllowStcApi'}{'content'} eq "true")
            {
                if (exists $currentSet_s->{'rba_IoExtCy327_SignalRtc'})
                {
                    my $timerSignals_pa = $currentSet_s->{'rba_IoExtCy327_SignalRtc'};
                    # Check the number of configured timer signals
                    my $numberOfTimerSignals_s = @{$timerSignals_pa};
                    if ($numberOfTimerSignals_s == 1)
                    {
                        my $timerSignal_ph    = $timerSignals_pa->[0];
                           $nameTimerSignal_s = $timerSignal_ph->{'rba_IoExtCy327_SignalRtc__KEY'}{'content'};
                        if(defined $timerSignal_ph->{'rba_IoExtCy327_CustSpecName'}{'content'} )
                        {
                          $report_s .= "Customer specific Name =>". $timerSignal_ph->{'rba_IoExtCy327_CustSpecName'}
                                       {'content'}."\n";
                        }
                        # Validate the connector parameter
                        my $connector_s = $timerSignal_ph->{'rba_IoExtCy327_Connector'}{'content'};
                        if ($connector_s ne 'CY327_01')
                        {
                            conf_process::Exit("# ERROR (${Mm})                                             \n".
                                               "#                                                           \n".
                                               "# The connector string of the timer signal for the stop     \n".
                                               "# counter does not comply with the required format.         \n".
                                               "#                                                           \n".
                                               "# ConfigSet      : $nameConfigSet_s\n".
                                               "# Signal name    : $nameTimerSignal_s\n".
                                               "# WRONG    value : $connector_s\n".
                                               "# POSSIBLE value : CY327_01\n".
                                               "#                                                           \n"
                                              );
                        }

                        # Note: A validation of the four timer mode parameters is not necessary!
                        # The CY327 supports all four timer modes:
                        # - ECU off-time measurement
                        # - ECU switch-off
                        # - ECU wake-up
                        # - Free running time measurement
                        # Side effect: If a timer mode parameter is set to false the CY327 will ignore that setting.

                        # Validate the required accuracy parameter
                        my $reqAccuracy_s = $timerSignal_ph->{'rba_IoExtCy327_ReqAccuracy'}{'content'};
                        if ($reqAccuracy_s < 4)
                        {
                            conf_process::Exit("# ERROR (${Mm})                                             \n".
                                               "#                                                           \n".
                                               "# The required accuracy of the timer signal for the stop    \n".
                                               "# counter is too strict. Only an accuracy of 4% or higher   \n".
                                               "# can be guaranteed by the CY327.                           \n".
                                               "#                                                           \n".
                                               "# ConfigSet      : $nameConfigSet_s\n".
                                               "# Signal name    : $nameTimerSignal_s\n".
                                               "# WRONG    value : $reqAccuracy_s\%\n".
                                               "# POSSIBLE value : 4.0\% or higher\n".
                                               "#                                                           \n"
                                              );
                        }

                        # Validate the required range parameter
                        my $reqRange_s = $timerSignal_ph->{'rba_IoExtCy327_ReqRange'}{'content'};
                        if ($reqRange_s > 0xFFFFFF)
                        {
                            conf_process::Exit("# ERROR (${Mm})                                             \n".
                                               "#                                                           \n".
                                               "# The required range of the timer signal for the stop       \n".
                                               "# counter is too long. The stop counter has a maximum range \n".
                                               "# of 16777215 seconds (24 bit, 1 second per bit).           \n".
                                               "#                                                           \n".
                                               "# ConfigSet      : $nameConfigSet_s\n".
                                               "# Signal name    : $nameTimerSignal_s\n".
                                               "# WRONG    value : hex($reqRange_s)\n".
                                               "# POSSIBLE value : 0xFFFFFF or lower\n".
                                               "#                                                           \n"
                                              );
                        }

                        # Validate the required resolution parameter
                        my $reqResolution_s = $timerSignal_ph->{'rba_IoExtCy327_ReqResolution'}{'content'};
                        if ((($reqResolution_s % 1000) != 0 ) && ($reqResolution_s < 1000))
                        {
                            conf_process::Exit("# ERROR (${Mm})                                             \n".
                                               "#                                                           \n".
                                               "# The required resolution of the timer signal for the stop  \n".
                                               "# counter is too fine. The stop counter has a resolution of \n".
                                               "# 1000 millisecond per digit.The resolution must be in      \n".
                                               "# multiples of 1000ms                                       \n".
                                               "# ConfigSet      : $nameConfigSet_s\n".
                                               "# Signal name    : $nameTimerSignal_s\n".
                                               "# WRONG    value : $reqResolution_s second(s)\n".
                                               "# POSSIBLE value : 1000 millisecond or higher\n".
                                               "#                                                           \n"
                                              );
                        }

                        # Create the signal ID for the timer signal
                        $timerSignalID_s = 0;


                        $report_s .= "  - Timer signal \"$nameTimerSignal_s\" in ConfigSet \"$nameConfigSet_s\"\n".
                                   "    Signal ID: $timerSignalID_s\n";

                        my $EcuOffTimeMeas = $timerSignal_ph->{'rba_IoExtCy327_EcuOffTimeMeas'}{'content'};
                        my $EcuSwitchOff = $timerSignal_ph->{'rba_IoExtCy327_EcuSwitchOff'}{'content'};
                        my $EcuWakeUp = $timerSignal_ph->{'rba_IoExtCy327_EcuWakeUp'}{'content'};
                        my $FreeRunng = $timerSignal_ph->{'rba_IoExtCy327_FreeRunng'}{'content'};

                       $report_s .="In $nameConfigSet_s ConfigSet mode EcuOffTimeMeas is supported by cy327 \n";
                       $report_s .="In $nameConfigSet_s ConfigSet mode EcuSwitchOff is supported by cy327 \n";
                       $report_s .="In $nameConfigSet_s ConfigSet mode EcuWakeUp is supported by cy327 \n";
                       $report_s .="In $nameConfigSet_s ConfigSet mode FreeRunng is supported by cy327 \n";

                    }
                    else
                    {
                        conf_process::Exit("# ERROR (${Mm})                                             \n".
                                           "#                                                           \n".
                                           "# More than one timer signal was found in configuration.    \n".
                                           "# CY327 supports max. one timer signal for the stop counter.\n".
                                           "#                                                           \n".
                                           "# ConfigSet      : $nameConfigSet_s\n".
                                           "# WRONG    value : $numberOfTimerSignals_s\n".
                                           "# POSSIBLE value : 1\n".
                                           "#                                                           \n"
                                          );
                    }
                  $isRtcExists_s =1;
                }
                else
                {
                    $report_s .= "  - ConfigSet \"$nameConfigSet_s\" contains no timer signal.\n";
                    $isRtcExists_s = 0;
                }
            }
            else
            {
                 $report_s .= "  - ConfigSet \"$nameConfigSet_s\" cannot evaluate the rba_IoExtCy327_SignalRtc
                              because the generatl tags rba_IoExtCy327_AllowStcApii snot set to TRUE  .\n";
                $isRtcExists_s = 0;
            }

            $report_s .= "\n";

            # **********************************************************************************************
            # evaluate CY327_VOLTAGEREGULATOR
            # **********************************************************************************************
            $report_s .= "Voltage regulator configuration:\n";
            $report_s .= "================================\n";

            if (exists $currentSet_s->{rba_IoExtCy327_VoltageRegulator}{rba_IoExtCy327_VrEnableVdde}{content})
            {
              if (lc($currentSet_s->{rba_IoExtCy327_VoltageRegulator}{rba_IoExtCy327_VrEnableVdde}{content})
                  eq "true")
              {
                   $register_VREG = $register_VREG |  0x01;
                   $report_s .= "  - VDDE supply is enabled       (VREG.0 = 1)\n";
              }
              else
              {
                   $register_VREG = $register_VREG & ~0x01;
                   $report_s .= "  - VDDE supply is disabled      (VREG.0 = 0)\n";
              }
            }
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if (exists $currentSet_s->{rba_IoExtCy327_VoltageRegulator}{rba_IoExtCy327_VrVoltageVdde}{content})
            {
               if (lc($currentSet_s->{rba_IoExtCy327_VoltageRegulator}{rba_IoExtCy327_VrVoltageVdde}{content})
                   eq "v5_0")
               {
                   $register_VREG = $register_VREG |  0x02;
                   $report_s .= "  - VDDE voltage is 5.0V         (VREG.1 = 1)\n";
               }
               else
               {
                   $register_VREG = $register_VREG & ~0x02;
                   $report_s .= "  - VDDE voltage is 3.3V         (VREG.1 = 0)\n";
               }
            }
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if (exists $currentSet_s->{rba_IoExtCy327_VoltageRegulator}{rba_IoExtCy327_VrVoltageVddr}{content})
            {
               if (lc($currentSet_s->{rba_IoExtCy327_VoltageRegulator}{rba_IoExtCy327_VrVoltageVddr}{content})
                   eq "v6_5")
               {
                   $register_VREG = $register_VREG |  0x20;
                   $report_s .= "  - VDDE voltage is 6.5V         (VREG.5 = 1)\n";
               }
               else
               {
                   $register_VREG = $register_VREG & ~0x20;
                   $report_s .= "  - VDDE voltage is 6.0V         (VREG.5 = 0)\n";
               }
            }
            $report_s .= "\n";

            # **********************************************************************************************
            # Evaluate CY327_BOOSTER
            # **********************************************************************************************
            $report_s .= "Booster configuration:\n";
            $report_s .= "======================\n";

            if (exists $currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostEnable}{content})
            {
               if (lc($currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostEnable}{content}) eq "true")
               {
                   $register_VREG = $register_VREG |  0x08;
                   $report_s .= "  - Booster is enabled           (VREG.3 = 1)\n";
               }
               else
               {
                   $register_VREG = $register_VREG & ~0x08;
                   $report_s .= "  - Booster is disabled          (VREG.3 = 0)\n";
               }
            }
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if (exists $currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostConfig}{content})
            {
               if (lc($currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostConfig}{content}) eq "one")
               {
                   $register_VREG = $register_VREG |  0x40;
                   $report_s .= "  - Booster config is 2          (VREG.6 = 1)\n";
               }
               else
               {
                   $register_VREG = $register_VREG & ~0x40;
                   $report_s .= "  - Booster config is 1          (VREG.6 = 0)\n";
               }
            }
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if (exists $currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostVoltage}{content})
            {
               if (lc($currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostVoltage}{content}) eq "v7_0")
               {
                   if (lc($currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostConfig}{content}) eq "one")
                   {
                       $register_VREG = $register_VREG |  0x80;
                       $report_s .= "  - Booster voltage is 7.0V  (VREG.7 = 1)\n";
                   }
                   else
                   {
                        conf_process::Exit("# ERROR (${Mm})                                             \n".
                                           "#                                                           \n".
                                           "# BOOSTER VOLTAGE 7.0V is possible only if Booster          \n".
                                           "# configured in 2 inductance mode.Please verify the         \n".
                                           "# Booster Configuration                                     \n".
                                           "#                                                           \n"
                                          );
                   }
               }
               else
               {
                   $register_VREG = $register_VREG & ~0x80;
                   $report_s .= "  - Booster voltage is 6.5V      (VREG.7 = 0)\n";
               }
            }
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if (exists $currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostTimeLimit}{content} )
            {
               if (lc($currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostTimeLimit}{content})  eq "max2s")
               {
                   $register_VREG = $register_VREG |  0x10;
                   $report_s .= "  - Booster time limit is 2s     (VREG.4 = 1)\n";
               }
               else
               {
                   $register_VREG = $register_VREG & ~0x10;
                   $report_s .= "  - No booster time limit        (VREG.4 = 0)\n";
               }
            }
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

                if (exists $currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostPhase}{content})
                {
                    if (uc($currentSet_s->{rba_IoExtCy327_Booster}{rba_IoExtCy327_BoostPhase}{content}) eq "IN")
                    {
                         $register_CONF = $register_CONF |  0x01;
                         $report_s .= "  - Booster is in phase          (CONF.0 = 1)\n";
                    }
                    else
                    {
                         $register_CONF = $register_CONF & ~0x01;
                         $report_s .= "  - Booster is 180� off phase    (CONF.0 = 0)\n";
                    }
                }
              # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

                if (exists $currentSet_s->{rba_IoExtCy327_DeviceSettings}{rba_IoExtCy327_MonitoringModuleReset}
				                                                           {content})
                {
                    if (($currentSet_s->{rba_IoExtCy327_DeviceSettings}
                              {rba_IoExtCy327_MonitoringModuleReset}{content}) eq "Seven_monitoring_module_resets")
                    {
                         $register_AB1_Lock = $register_AB1_Lock | 0x80;
                         $report_s .= "  up to 7 WDG resets possible     (AB1_Lock.7 = 1)\n";
                    }
                    else
                    {
                         $register_AB1_Lock = $register_AB1_Lock & ~0x80;
                         $report_s .= " only 1 WDG reset possible.    (AB1_Lock.7 = 0)\n";
                    }
                }
            $report_s .= "\n";

            # **********************************************************************************************
            $report_s .= "Register content:\n";
            $report_s .= "=================\n";
            $report_s .= "  STAT_REG  = " . sprintf("0x%.2X", $register_STAT_REG  ) . "\n";
            $report_s .= "  WAK_INI   = " . sprintf("0x%.2X", $register_WAK_INI   ) . "\n";
            $report_s .= "  WAK_CAN   = " . sprintf("0x%.2X", $register_WAK_CAN   ) . "\n";
            $report_s .= "  INIT_REG  = " . sprintf("0x%.2X", $register_INIT_REG  ) . "\n";
            $report_s .= "  AB1_Lock  = " . sprintf("0x%.2X", $register_AB1_Lock  ) . "\n";
            $report_s .= "  VREG      = " . sprintf("0x%.2X", $register_VREG      ) . "\n";
            $report_s .= "  CONF      = " . sprintf("0x%.2X", $register_CONF      ) . "\n";
            # **********************************************************************************************
            #***********************************************************************************************
            #Update the information related to IoSigDio into Report file
            #==============================================================================================+
            if(defined $dioSignalRep_ph)
            {
              my $dioSignal_ph = $dioSignalRep_ph->{$namePbVariant_s};
              if((defined $dioSignal_ph))
              {
                 $report_s .= "\n Dio Signal configuration in $namePbVariant_s Configuration \n";
                 $report_s .= "==============================================================\n\n";
              }
              foreach my $signalinfo_s (sort(keys(%{$dioSignal_ph})))
              {
                $report_s .= "Signal Name                :        $signalinfo_s \n";
                $report_s .= "Signal Connector           :"."        " .$dioSignal_ph->{$signalinfo_s}
                                                                                    {'rba_IoExtCy327_Connector'}."\n";

                if(defined $dioSignal_ph->{$signalinfo_s}{'rba_IoExtCy327_CustSpecName'})
                {
                  $report_s .= "Customer Specific Name     :"."        ".$dioSignal_ph->{$signalinfo_s}
                                                                                 {'rba_IoExtCy327_CustSpecName'}."\n";
                }

                $report_s .= "Signal Direction           :"."        ".$dioSignal_ph->{$signalinfo_s}
                                                                                    {'rba_IoExtCy327_Direction'}."\n";

                if(defined $dioSignal_ph->{$signalinfo_s}{'rba_IoExtCy327_DirectionChangeable'})
                {
                  if($dioSignal_ph->{$signalinfo_s}{'rba_IoExtCy327_DirectionChangeable'} == 0)
                  {
                    $report_s .= "Signal Direction Changeable:"."        "."FALSE \n";
                  }

                }

                if((defined $dioSignal_ph->{$signalinfo_s}{'rba_IoExtCy327_InitState'}) &&
                   ($dioSignal_ph->{$signalinfo_s}{'rba_IoExtCy327_Direction'} eq 'Output'))
                {
                  $report_s .= "Signal Initial State       :"."        ".$dioSignal_ph->{$signalinfo_s}
                                                                                    {'rba_IoExtCy327_InitState'}."\n";
                }

                if((defined $dioSignal_ph->{$signalinfo_s}{'rba_IoExtCy327_InitStrategy'}) &&
                   ($dioSignal_ph->{$signalinfo_s}{'rba_IoExtCy327_Direction'} eq 'Output'))
                {
                  $report_s .= "Signal Init Strategy       :"."        ".$dioSignal_ph->{$signalinfo_s}
                                                                                 {'rba_IoExtCy327_InitStrategy'}."\n";
                }

                if(defined $dioSignal_ph->{$signalinfo_s}{'rba_IoExtCy327_OutProtectStrategy'})
                {
                  $report_s .= "Signal Out Protect Strategy:"."        ".$dioSignal_ph->{$signalinfo_s}
                                                                            {'rba_IoExtCy327_OutProtectStrategy'}."\n";
                }
                $report_s .= "\n==============================================================\n\n";

              }
            }

            #************************************************************************************************
            $report_s .= "\n==================================================================================\n";
            $report_s .= "\n/*--------------- End of $namePbVariant_s Configuration ------------------------*/\n";
            $report_s .= "\n==================================================================================\n\n";
            # **********************************************************************************************
            # Modify the standard SPI sequence according to the parsed config
            # **********************************************************************************************

            if ( !exists($Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[1]{"WR_STATUS"}) )
            {
                GuruMeditationError("Wrong index in PWRSet used for WR_STATUS!");
            }
            $Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[1]{"WR_STATUS"} = $register_STAT_REG;

            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if ( !exists($Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[2]{"WR_VREG"}) )
            {
                GuruMeditationError("Wrong index in PWRSet used for WR_VREG!");
            }
            $Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[2]{"WR_VREG"}   = $register_VREG;
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if ( !exists($Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[3]{"WR_CONF"}) )
            {
                GuruMeditationError("Wrong index in PWRSet used for WR_CONF!");
            }
            $Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[3]{"WR_CONF"}   = $register_CONF;
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if ( !exists($Cy327SpiPbDeviceData_h{"STCRegSet"}[$numConfig_s]{"seq"}[1]{"WR_WAKPIN_INI"}) )
            {
                GuruMeditationError("Wrong index in PWRSet used for WR_WAKPIN_INI!");
            }
            $Cy327SpiPbDeviceData_h{"STCRegSet"}[$numConfig_s]{"seq"}[1]{"WR_WAKPIN_INI"}   = $register_WAK_INI;
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if ( !exists($Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[4]{"WR_WAK_CAN"}) )
            {
                GuruMeditationError("Wrong index in PWRSet used for WR_WAK_CAN!");
            }
            $Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[4]{"WR_WAK_CAN"}      = $register_WAK_CAN;

            #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if ( !exists($Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[5]{"WR_AB1_LOCK"}) )
            {
                GuruMeditationError("Wrong index in PWRSet used for WR_AB1_LOCK!");
            }
            $Cy327SpiPbDeviceData_h{"PWRSet"}[$numConfig_s]{"seq"}[5]{"WR_AB1_LOCK"}   = $register_AB1_Lock;

            #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            if ( !exists($Cy327SpiPbDeviceData_h{"PWRSetInitReg"}[$numConfig_s]{"seq"}[1]{"WR_INIT"}) )
            {
                GuruMeditationError("Wrong index in PWRSetInitReg used for WR_INIT!");
            }
            $Cy327SpiPbDeviceData_h{"PWRSetInitReg"}[$numConfig_s]{"seq"}[1]{"WR_INIT"}   = $register_INIT_REG;

            # **********************************************************************************************
            # Generate the SPI sequences from the data hashes
            # **********************************************************************************************

            if($numConfig_s == '0')
            {
              $ContainerForSpiSequences_s.= GenerateSpiSequences(\%Cy327SpiSequenceData_h);
#              ($spi_c, $spi_h) =  PrepareSpiData($namePbVariant_s,$numConfig_s );
            }
#           else
#           {
#              PrepareSpiData($namePbVariant_s,$numConfig_s );
#           }
            my $h_clb_cfg_fn_s = "";
            my $c_clb_cfg_fn_s = "";
            ($valuespi_c, $valuespi_h, $h_clb_cfg_fn_s, $c_clb_cfg_fn_s) = PrepareSpiData($namePbVariant_s,
                                                                                          $numConfig_s,
                                                                                          $isRtcExists_s,
			                                                                              $rba_IoExtCy327_AllowStcApi_s,
			                                                                             \%Cy327SpiSequenceData_h,
																						  $rxPinSignalName_s );
            $spi_c .= $valuespi_c;
            $spi_h .= $valuespi_h;
            $spi_cfg_h .= $h_clb_cfg_fn_s;
            $spi_cfg_c .= $c_clb_cfg_fn_s;


        } # if  ($cfg_devicepresent > "0")
        else
        {
            $report_s .= "No CY327 device present:\n";

            conf_process::Exit(
                                "\nERROR (Cy327)\n" .
                                "Illegal value (= $numChips) at tag <Number of CY327 devices> found !\n" .
                                "Allowed values are '1'.\n\n" .
                                "The device driver Cy327 supports 1 CY327 device.\n" .
                                "Adapt the value of the tag."
                               );
        }
             $numConfig_s++;

        } # End for $currentSet_s for loop.

    #==============================================================================================================
    #Function call to define the Array for all the Config Data type
    #==============================================================================================================
         $cfgAllArrayPtr_s = GeneratePbStArr($ecucReduced_ph, $configSetNo_s);
         #***************************************************************************************
         #Generation of Cfg header file for the configured IoSigDio for STM
         #***************************************************************************************
         $configFileContent_s = GenerateCfgH( $ecucGeneral_ph,$dioSgnShortName_ph);
         #***************************************************************************************
         #Generation of PbCfg header file for the configured IoSigDio for STM
         #***************************************************************************************
         $pbconfigFileContent_s = GeneratePbCfgH($signalConfigured_ph,$ecucGeneral_ph);

        ($Pbdata_c,$Pbdata_h,$varhfile_s,$varcfile_s,$vardeffile_s)= PreparePostBuildData($ecucReduced_ph,
                                                                                        $ecucUniqueList_ph);
         #***************************************************************************************
         #Generation of PbCfg source file for the configured IoSigDio for STM
         #***************************************************************************************
         $pbconfigCFileContent_s = GeneratePbCfgC( $signalConfigured_ph, $ecucGeneral_ph);
         my $getSpiSequence_s ='';
        ($Pbspi_c, $Pbspi_h,$reportPb_s,$varCfgdef_s, $getSpiSequence_s) = PreparePbSpiData($ecuc_ph, $ecucReduced_ph,
                                                                                            $ecucUniqueList_ph,
                                                                                            $isMrlyExists_ph,
                                                                                            \%Cy327SpiPbDeviceData_h,
                                                                                            \%Cy327SpiSequenceData_h);
        $report_s .= $reportPb_s;
        $ContainerForSpiSequences_s .= $getSpiSequence_s;
        $idx_s =0;
        if(1==$evtExists_s)
        {
          $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE   STD_ON \n";
        }
        else
        {
          $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE   STD_OFF \n";
        }
        #check the Number of signals there must be only one main relay signal
        if(1 == $nameMRlySignalId_s)
        {
          $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE   STD_ON \n\n";
          $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_MAX_NO_MRLY ".($idx_s+1)."\n\n";

          $ContainerForDefines_s .= sprintf("#define %-70s 0x%02X\n",
                                              'rba_IoExtCy327Conf_rba_IoExtCy327_SignalMrly_'.$nameMainRlySignal_s,
                                             $idx_s );
          $idx_s++;
          #keep this macro here as it states that the Main relay exists

        }
        else
        {
          $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE   STD_OFF \n\n";
        }
        #**************************************************************************************************
        #Signal ID macro for Sensor Supply
        #*************************************************************************************************
        if(0 != @vltSplySigCollect_a)
        {
          foreach my $vltSplySignal_s (sort @vltSplySigCollect_a)
          {
              #  The signal ID is simply a consecutive number which can be used as index to an array of signals.
             if (!exists( $vltSplySignalIds_h{$vltSplySignal_s}))
             {
               $vltSplySignalIds_h{$vltSplySignal_s} = keys( %{vltSplySignalIds_h});
             }
          }

          foreach my $vltSplyIds_s (sort(keys(%{vltSplySignalIds_h})))
          {
             $ContainerForDefines_s .= sprintf("#define %-70s 0x%02X\n",
                                       'rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_'.$vltSplyIds_s,
                                             $idx_s );
             $idx_s++;
          }
          if((1 == $nameMRlySignalId_s) && (1==$evtExists_s))
          {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_MAXNO_VLTSPLY_SIGNALS"."  ".($idx_s-2)."\n";
          }
          else
          {
            $ContainerForDefines_s .= "#define RBA_IOEXTCY327_MAXNO_VLTSPLY_SIGNALS"."  ".($idx_s-1)."\n";
          }
        }
        if(1==$evtExists_s)
        {

           $ContainerForDefines_s .= "#define RBA_IOEXTCY327_NO_EVT_SIGNALS    1\n";
           $ContainerForDefines_s .= "#define RBA_IOEXTCY327_EVT_SIGNAL_INDEX"."  ". "4"."\n";


        }
        if(($isSs1Exist_s ==1)||($isSs2Exist_s ==1)||($isSs3Exist_s ==1))
        {
          $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE   STD_ON \n\n";
        }
        else
        {
          $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE   STD_OFF \n\n";
        }
        $ContainerForDefines_s .= "#define RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS"."  ".$idx_s."\n";
        # Check if a timer signal was found in the post-build configuration
        if(defined $timerSignalID_s)
        {
          $ContainerForDefines_s .= "#define RBA_IOEXTCY327_NUM_TIMER_SIGNALS 1\n";
          # Create the define that represents the timer signal's ID
          $ContainerForDefines_s .= sprintf("#define %-70s 0x%02X\n",
                                    'rba_IoExtCy327Conf_rba_IoExtCy327_SignalRtc_'.$nameTimerSignal_s,
                                              $timerSignalID_s);
        }
        else
        {
          $ContainerForDefines_s .= "#define RBA_IOEXTCY327_NUM_TIMER_SIGNALS 0\n";
        }
        $varchipinfo_s .= "#define RBA_IOEXTCY327_CFG_MODULE_ACTIVE   STD_ON                \n";
    }
    else
    {
        $varchipinfo_s .= "#define RBA_IOEXTCY327_CFG_MODULE_ACTIVE   STD_OFF                \n";
        $report_s =
        "####################################################################################################\n".
        "#                                                                                                   \n".
        "# CY327 is not active                                                                               \n".
        "#                                                                                                   \n".
        "####################################################################################################\n";
    }
    $ContainerForDefines_s .= "#define RBA_IOEXTCY327_CFG_NUM_CONFIGSETS"."         ".$configSetNo_s."\n";

    # update cfile and hfile with configured values
    $ContainerForVariableinits_s .= $varchipinfo_s;
    $cfile_s =~ s/<\/RBA_IOEXTCY327_DECLARATION\/>/$ContainerForDeclarations_s/g;
    $cfile_s =~ s/<\/RBA_IOEXTCY327_CFG_VARDATA_CFGSETS\/>/$cfgAllArrayPtr_s/g;
    $cfile_s =~ s/<\/RBA_IOEXTCY327_CLBK_CFG_DEFINES\/>/$spi_cfg_c/g;
    $hfile_s =~ s/<\/RBA_IOEXTCY327_VARIABLEINITS\/>/$ContainerForVariableinits_s/g;
    $hfile_s =~ s/<\/RBA_IOEXTCY327_DEFINES\/>/$ContainerForDefines_s/g;
    $hfile_s =~ s/<\/RBA_IOEXTCY327_SEQUENCES\/>/$ContainerForSpiSequences_s/g;
    $hfile_s =~ s/<\/RBA_IOEXTCY327_EXTERNAL\/>/$ContainerForExternals_s/g;
    $hfile_s =~ s/<\/RBA_IOEXTCY327_DIO_MACRO_DEF\/>/$configFileContent_s/g;
    $hfile_s =~ s/<\/RBA_IOEXTCY327_CLBK_CFG_DECLARES\/>/$spi_cfg_h/g;
    $Pbcfile_s =~ s/<\/RBA_IOEXTCY327_SPI_DECLERATION\/>/$spi_c/g;
    $Pbhfile_s =~ s/<\/RBA_IOEXTCY327_SPI_DEFINES\/>/$spi_h/g;
    $Pbcfile_s =~ s/<\/RBA_IOEXTCY327_SPI_PB_DECLERATION\/>/$Pbspi_c/g;
    $Pbhfile_s =~ s/<\/RBA_IOEXTCY327_SPI_PB_DEFINES\/>/$Pbspi_h/g;
    $Pbcfile_s =~ s/<\/RBA_IOEXTCY327_PB_DECLERATION\/>/$Pbdata_c/g;
    $Pbcfile_s =~ s/<\/RBA_IOEXTCY327_PB_DIO_DEFINITION\/>/$pbconfigCFileContent_s/g;
    $Pbhfile_s =~ s/<\/RBA_IOEXTCY327_PB_DEFINES\/>/$Pbdata_h/g;
    $Pbhfile_s =~ s/<\/RBA_IOEXTCY327_PB_DIO_DECLARATIONS\/>/$pbconfigFileContent_s/g;
    $Pbhfile_s =~ s/<\/RBA_IOEXTCY327_COMMONCONFIGSET_PB_DEFINES\/>/$vardeffile_s/g;
    $Pbhfile_s =~ s/<\/RBA_IOEXTCY327_CONFIGMACROS_PB_DEFINES\/>/$varCfgdef_s/g;
    $Pbhfile_s =~ s/<\/RBA_IOEXTCY327_PBCFG_VARDATA_CFGSETS\/>/$varhfile_s/g;
    $Pbcfile_s =~ s/<\/RBA_IOEXTCY327_PBCFG_VARDATA_CFGSETS\/>/$varcfile_s/g;
    GenerateOutFiles($hfile_s, $Pbhfile_s, $cfile_s, $Pbcfile_s, $report_s, $dumpString_s, $dirScripts_s,
                     $dirSources_s, $dirHeaders_s);

}

#*********************************************************************************************************************
# Write header into the core report file
#
#
# \param   -
# \return  -
# \retval  -
#*********************************************************************************************************************
sub InitCoreReport
{
  my $RBA_IOEXTCY327_CONFIG_SCRIPT_VERSION='tbd';
  my $hdrReport =
    "####################################################################################################\n".
    "#                                                                                                   \n".
    "# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.                                         \n".
    "#                                                                                                   \n".
    "####################################################################################################\n".
    "#                                                                                                   \n".
    "#    __   __   ___  __                                                                              \n".
    "#   /_ / /  / /__  /    /__/                                                                        \n".
    "#  /__/ /__/ __ / /__  /  /                                                                         \n".
    "#                                                                                                   \n".
    "#  C O R E                                                                                          \n".
    "#                                                                                                   \n".
    "####################################################################################################\n".
    "                                                                                                    \n".
    "Used version of rba_IoExtCy327 -Module: $RBA_IOEXTCY327_CONFIG_SCRIPT_VERSION                       \n".
    "                                                                                                    \n".
    "Report of Cy327 configuration process                                                               \n".
    "#####################################                                                               \n".
    "                                                                                                    \n";
    return($hdrReport);
}



#---------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#---------------------------------------------------------------------------------------------------------------------
sub Generate {

 conf_process::Log("Generate phase is completed.");


}


#---------------------------------------------------------------------------------------------------------------------
# GenerateOutFiles: Called from forward phase for generation of Output files in order to support incremental build.
#
# Parameters:
# $_[0]: information for Cfg.h file
# $_[1]: information for PbCfg.h file
# $_[2]: information for Cfg.c file
# $_[3]: information for PbCfg.c file
# $_[4]: information for Report file
# $_[5]: information for Input_hash.txt file
#---------------------------------------------------------------------------------------------------------------------
sub GenerateOutFiles {


  my  $hfile_s      = $_[0];
  my  $Pbhfile_s    = $_[1];
  my  $cfile_s      = $_[2];
  my  $Pbcfile_s    = $_[3];
  my  $report_s     = $_[4];
  my  $dumpString_s = $_[5];
  my  $dirScripts_s = $_[6];
  my  $dirSources_s = $_[7];
  my  $dirHeaders_s = $_[8];

  conf_process::GenerateFile($dirHeaders_s . "rba_IoExtCy327_Cfg.h",
                               $hfile_s);
  conf_process::GenerateFile($dirHeaders_s . "rba_IoExtCy327_PBcfg.h",
                               $Pbhfile_s);
  conf_process::GenerateFile($dirSources_s . "rba_IoExtCy327_Cfg.c",
                               $cfile_s);
  conf_process::GenerateFile($dirSources_s . "rba_IoExtCy327_PBcfg.c",
                               $Pbcfile_s);
  conf_process::GenerateFile($dirScripts_s . "rba_IoExtCy327_Report.txt",
                               $report_s);
  # Dump all hashes into a text file
  conf_process::GenerateFile( $dirScripts_s."rba_IoExtCy327_InputHash.txt",
                                $dumpString_s );


}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToNvM: Forwards configuration data to NvM
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToNvm
{
  #Push to NvM module
  conf_process::Push("rba_IoExtCy327",["NvM"],
        { NvM__KEY   => {content => "NvM"},
          NvMBlockDescriptor    => ( {NvMBlockDescriptor__KEY    => {content => "rba_IoExtCy327_Blk"},
                                       NvMBlockCrcType           => {content => "NVM_CRC16"   },
                                       NvMBlockJobPriority       => {content => "1"           },
                                       NvMBlockManagementType    => {content => "NVM_BLOCK_NATIVE"},
                                       NvMBlockUseCrc            => {content => "true"        },
                                       NvMBlockUseSyncMechanism  => {content => "false"       },
                                       NvMBlockWriteProt         => {content => "false"       },
                                       NvMCalcRamBlockCrc        => {content => "false"       },
                                       NvMMaxNumOfReadRetries    => {content => "0"           },
                                       NvMMaxNumOfWriteRetries   => {content => "0"           },
                                       NvMNvBlockLength          => {content => "4"           },
                                       NvMNvBlockNum             => {content => "1"           },
                                       NvMNvramDeviceId          => {content => "0"           },
                                       NvMRbGenRteServicePort    => {content => "false"       },
                                       NvMResistantToChangedSw   => {content => "false"       },
                                       NvMRomBlockDataAddress    => {content => "NULL_PTR"    },
                                       NvMRomBlockNum            => {content => "0"           },
                                       NvMSelectBlockForReadAll  => {content => "false"        },
                                       NvMRamBlockDataAddress    => {content => "rba_IoExtCy327_StcMode_Nvm_Prv_u16" },
                                       NvMSelectBlockForWriteAll => {content => "true"        },
                                       NvMSingleBlockCallback    => {content => "NULL_PTR"    },
                                       NvMStaticBlockIDCheck     => {content => "false"       },
                                       NvMWriteBlockOnce         => {content => "false"       },
                                       NvMWriteVerification      => {content => "false"       },
                                       NvMWriteVerificationDataSize  => {content => "0"       },
                                       }
                                   )
        },
        "/AUTOSAR_NvM/EcucModuleDefs"
        );
}


####################################################################################################
# GenerateSpiSequences
#
# generates the SPI sequence from the global data for the non Post build data.
#
# \param   -
# \return  -
# \retval  -
####################################################################################################
sub GenerateSpiSequences
{
    my $cy327SpiSeq_s = $_[0];
    my $MM = "RBA_IOEXTCY327";
    my $mm = "rba_IoExtCy327";
    my $Mm = "Cy327";
    my @spiSequences_a;
    my $name;
    my $text2       = "";
    my %hashCMD     = ();
    my @Cdefine     = ( 0,50,50,60,70,80);
    my @CdefineSEQ  = ( 0,50,60,70,80);
    my @CdefineSEQ2 = (12,45,50,60,70,80,90);
    my $i;
    my $j;
    my $cmd;
    my $length;
    my $maxindex;
    my $s;
    my @cmd_list    = ();
    my @PushBufferForSpiSequences_a   = ();
    my @spiSeqGenerate_a   = ();
    my $seq_s ;
    my $spiSequenceGen_s = '';
    my %Cy327SpiSequenceData_h = %{$cy327SpiSeq_s};


    @spiSequences_a = sort keys %Cy327SpiSequenceData_h;

    my $ecuc_ph = conf_process::Pop("rba_IoExtCy327");
    my $ecucGeneral_ph = $ecuc_ph->{'rba_IoExtCy327_General'};
    my $result_s = conf_process::GetBoolean( $ecucGeneral_ph->{'rba_IoExtCy327_MemApi'}{'content'} );
    if($result_s == 0)
    {
      foreach my $seq_s ( @spiSequences_a )
      {
         if(($seq_s eq "NVRwr1") || ($seq_s eq "NVRwr2") || ($seq_s eq "NVRwr3")|| ($seq_s eq "NVRrd1") )
         {

         }
         else
         {
            @spiSeqGenerate_a = ( @spiSeqGenerate_a, $seq_s) ;
         }

      }
    }
    else
    {
      @spiSeqGenerate_a = @spiSequences_a;
    }
    foreach $name (@spiSeqGenerate_a)
    {
        {
            #---------------------------------------------
            # collect push data
            #---------------------------------------------
            push @PushBufferForSpiSequences_a, $Cy327SpiSequenceData_h{$name}{"spi"};

            #---------------------------------------------
            # generate the spi sequences  -> used in hfile
            #---------------------------------------------
            $spiSequenceGen_s .=
                "                                                                     \n".
                "/*-----------------------------------------------------------------* \n".
                " * ${MM}_${name} (".$Cy327SpiSequenceData_h{$name}{"state"}.")          \n".
                " *-----------------------------------------------------------------*/\n";
            # define for length
            $length   = scalar @{$Cy327SpiSequenceData_h{$name}{"seq"}};

            $spiSequenceGen_s .= line(\@Cdefine,    "#define ${MM}_".uc $name."_LEN",$length );
            $spiSequenceGen_s .= line(\@CdefineSEQ, "#define ${MM}_".uc $name."_SEQ"," \\");

            $text2    = "";
            %hashCMD  = ();

            # definescontainer for sequence
            $maxindex = $length -1;
            for $i (0..$maxindex)
            {
                @cmd_list = keys %{$Cy327SpiSequenceData_h{$name}{"seq"}[$i]};
                $cmd      = $cmd_list[0];

                if (!($cmd =~ m/0x[A-F0-9]{4}/))   # look if the command is a raw hex value
                {
                    $s = "${MM}_${cmd}";
                }
                else
                {
                    $s = ${cmd};
                }

                if ($i < $maxindex)
                {
                    $spiSequenceGen_s .= line(\@CdefineSEQ2,$s,"|",
                                                "0x".sprintf("%X",$Cy327SpiSequenceData_h{$name}{"seq"}[$i]{$cmd})."u",
                                                    ",\\"
                                                    );
                }
                else
                {
                    $spiSequenceGen_s .= line(\@CdefineSEQ2,$s,"|",
                                                 "0x".sprintf("%X",$Cy327SpiSequenceData_h{$name}{"seq"}[$i]{$cmd})."u"
                                                    );
                }

                # -------------------------------------------------------------------------------------
                # generate index value  (only once for each name )
                # -------------------------------------------------------------------------------------
                if (!(exists $hashCMD{$cmd}))
                {
                    $text2 .= line(\@Cdefine,"#define ${MM}_".
                                             $Cy327SpiSequenceData_h{$name}{"short"}.
                                             "_IDX_${cmd}",
                                             ${i}
                                  );
                    $hashCMD{$cmd} = 1;
                }
                else
                {
                    $hashCMD{$cmd}++;
                }

            } #for $i (0..$maxindex)

            $spiSequenceGen_s .= $text2;
         }
    } #foreach $name (@spiSequences_a)

    return($spiSequenceGen_s);
}


#*********************************************************************************************************************
#
#   SSS  PPPP  IIIII     generate spi sequences for each device of non post build data
#  S     P   P   I       generate the required control strcutures
#  S     P   P   I       generate the corrosponfing RX buffer
#   SSS  PPPP    I       generate function to setup the SPi duitn init time
#      S P       I
#      S P       I
#   SSS  P     IIIII
#
#*********************************************************************************************************************

sub PrepareSpiData
{
    my $MM = "RBA_IOEXTCY327";
    my $CfgNameExt_s                  = $_[0];
    my $numConfig_s                   = $_[1];
    my $xRtcExists_s                  = $_[2];
    my $rba_IoExtCy327_AllowStcApi_s  = $_[3];
    my $cy327SpiSeq_s                 = $_[4];
    my $rxPinSignalName_s = $_[5];
    my $h_file_ch     = "";
    my $c_file_ch     = "";
    my $h_file_clb    = "";
    my $c_file_clb    = "";
    my $h_file_spiini = "";
    my $c_file_spiini = "";
    my $c_file_Cfg_clb = "";
    my $h_file_Cfg_clb = "";
    my $CfgIdx_s      = 0;
    my $maxDev_s      = 0;
    my $h_file_spi    = "";
    my $c_file_method = "";
    my $c_file_spi    = "";
    my $h_file_def    = "";
    my $c_file_dec    = "";
    my $h_file_Cfg_spi= "";
    my $c_file_Cfg_spi= "";
    my $length;
    $CfgIdx_s = $numConfig_s;
    my %hashSeqCfg;
    my $h_file_rxtx;
    my $c_file_rxtx;
    my $callbackfunction_s;
    my $result_s     = "";
    my $cmd_s        = '';
    my $pushJob_s    = '';
    my %Cy327SpiSequenceData_h = %{$cy327SpiSeq_s};
  # Prepare template
  my %hashSeqMaster =
  (
      #-----------------------------------------------------------------------------------------------
      # WriteId -   CY327_ASWSet (original) sequence
      # Spi command to write some general rgeister for WDG.
      #-----------------------------------------------------------------------------------------------
      ASWSet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence ROM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_ASWSET_SEQ"
                             ],
                 'Priority' => 1   # Spi queue priority, from 0:low (default) to 3:high.
      }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_DIAGet (original)  sequence
      # Spi command to reead the Diagnostic register.
      #-----------------------------------------------------------------------------------------------
      DIAGet =>  [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "ROM",  # Read sequence ROM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_DIAGET_SEQ"
                             ],
                 'Priority' => 1 # Spi queue priority, from 0:low (default) to 3:high.
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_INISet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      INISet =>  [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_INISET_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -   CY327_NVRrd (original)   sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      NVRrd =>  [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_NVRRD_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -   CY327_NVRrd1 (original)   sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      NVRrd1 =>  [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_NVRRD1_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_NVRwr (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      NVRwr => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_NVRWR_SEQ"
                             ]
                }],

       #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_NVRwr1 (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      NVRwr1 => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_NVRWR1_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_NVRwr2 (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      NVRwr2 => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_NVRWR2_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_NVRwr3 (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      NVRwr3 => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_NVRWR3_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_PWRGet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      PWRGet =>  [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "ROM",  # Read sequence ROM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_PWRGET_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_CANMODESet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      CANMODESet =>  [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "ROM",  # write sequence ROM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_CANMODESET_SEQ"
                             ]
                }],


      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_QERGet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      QERGet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "ROM",  # Read sequence ROM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_QERGET_SEQ"
                             ],
                 'Priority' => 1   # Spi queue priority, from 0:low (default) to 3:high.
               }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_RdInit (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      RdInit => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "ROM",  # Read sequence ROM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_RDINIT_SEQ"
                             ]
                }],

      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_STCGet (original)  sequence
      # Spi command to read from the register.
      #-----------------------------------------------------------------------------------------------
      STCGet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "ROM",  # Read sequence ROM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_STCGET_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # CY327_STCSet (original)  sequence
      #
      #-----------------------------------------------------------------------------------------------
      STCSet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_STCSET_SEQ"
                             ]
               }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_StcConSet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      StcConSet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                   'TxLoc'  => "RAM",  # Read sequence RAM can be used
                   'TxData' => [
                                "RBA_IOEXTCY327_STCCONSET_SEQ"
                               ]
                 }],

      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_SWRst (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      SWRst => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence ROM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_SWRST_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_TI0Set (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      TI0Set => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_TI0SET_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_TIMSet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      TIMSet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_TIMSET_SEQ"
                             ],
                 'Priority' => 1   # Spi queue priority, from 0:low (default) to 3:high.
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_WDAGet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      WDAGet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "ROM",  # Read sequence ROM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_WDAGET_SEQ"
                             ]
                }],
      #gpj2kor -- start section

      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_MRSet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      MRSet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence RAM can be used
                 'TxData' => [
                              "RBA_IOEXTCY327_MRSET_SEQ"
                             ]
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_PSOFSet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      PSOFSet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                   'TxLoc'  => "RAM",  # Read sequence RAM can be used
                   'TxData' => [
                                "RBA_IOEXTCY327_PSOFSET_SEQ"
                               ]
                 }],

      #-----------------------------------------------------------------------------------------------
      #gpj2kor -- stop section

  ); # end of my %templateSpiCommand_h
  %hashSeqCfg = %{dclone(\%hashSeqMaster)};        # copy the master hash
  foreach my $dev (0..$maxDev_s)
  {
    if($CfgIdx_s == 0)
    {
      $h_file_rxtx = "\n\n".
                     "/*----------------------------------------------------------------------------------*/\n".
                     "/*  SPI related Unified Cmd stuff of Device:".$dev."                                */\n".
                     "/*----------------------------------------------------------------------------------*/\n";
      $c_file_rxtx = "\n\n".
                     "/*----------------------------------------------------------------------------------*/\n".
                     "/*   SPI related Unified Cmd stuff of Device:".$dev."                               */\n".
                     "/*----------------------------------------------------------------------------------*/\n";
    }
    #-------------------------------------------------------------------------------------------
    # use hashSeqCfg as prototype for each device
    #-------------------------------------------------------------------------------------------
    my %hashSeqDev = %{dclone(\%hashSeqCfg)};        # copy the config set hash

    #-------------------------------------------------------------------------------------------
    # add the seqneces from the database (typacally the Co1/2 sequences located there)
    #-------------------------------------------------------------------------------------------
     my @pushSPIseq  = ();          # SPI configuration for each SPI sequence af all Cy327 device
     my @pushSPIjob  = ();          # SPI configuration for each SPI job af all Cy327 device
     my @pushSPIcha  = ();          # SPI configuration for each SPI channel af all Cy327 device

     if($CfgIdx_s == 0)
     {
        $h_file_spiini .= "extern void rba_IoExtCy327_".$dev."_Spi_Ini(void);               \n";
        $c_file_spiini .= "/******************************************************************************\n".
                          " * rba_IoExtCy327_".$dev."_Spi_Ini                               \n".
                          " *                                                                             \n".
                          " * Initialise the Spi TX/RX buffer pointer                                     \n".
                          " *                                                                             \n".
                          " *****************************************************************************/\n".
                          "void rba_IoExtCy327_".$dev."_Spi_Ini(void)                       \n".
                          "{                                                                              \n".
                          "    Std_ReturnType                        xStatus_uo = E_OK;                           \n".
                          "    /* -------------------------------------------------------------------- */ \n";
     }
     #To get the general settings of the configurations
     my $ecuc_ph = conf_process::Pop("rba_IoExtCy327");
     my $ecucGeneral_ph = $ecuc_ph->{'rba_IoExtCy327_General'};
     $result_s = conf_process::GetBoolean( $ecucGeneral_ph->{'rba_IoExtCy327_MemApi'}{'content'} );
     if($result_s == 0)
     {
        delete $hashSeqDev{'NVRwr1'};
        delete $hashSeqDev{'NVRwr2'};
        delete $hashSeqDev{'NVRwr3'};
        delete $hashSeqDev{'NVRrd1'};
     }
     # if rba_IoExtCy327_AllowStcApi is set to false then do not generate the STC related sequences (STCGet, STCSet,StcConSet )
     my $result1_s = conf_process::GetBoolean( $ecucGeneral_ph->{'rba_IoExtCy327_AllowStcApi'}{'content'} );
     if($result1_s != 1)
     {
        delete $hashSeqDev{'STCGet'};
        delete $hashSeqDev{'STCSet'};
        delete $hashSeqDev{'StcConSet'};
     }
     if( $rxPinSignalName_s == 0)
      {
         delete $hashSeqDev{'CANMODESet'};
      }

            foreach my $seq (sort(keys %hashSeqDev))
            {
                my $SeqNamePb = "rba_IoExtCy327_".$dev."_".$seq;  #name =  rba_IoExtCy327_0_0_yy - with postbuild index
                my $SeqName   = "rba_IoExtCy327_".$dev."_".$seq."_Seq";         #      name =  rba_IoExtCy327_0_yy
                my $ChIdx_s = 0;

                my @pushSPIjoblist = ();
                foreach my $ch_ph (@{$hashSeqDev{$seq}})
                {
                    #spiJobPriority = default priority is 0 (Low)
                    my $spiJobPriority = 0;
                    #JobName =  rba_IoExtCy327_0_0_Ver_00 - with postbuil index
                    my $JobNamePb = $SeqNamePb."_".sprintf("%02d",$ChIdx_s);
                    #JobName =  rba_IoExtCy327_0_Ver_00
                    my $JobName   = $SeqName."_".sprintf("%02d",$ChIdx_s)."_Job";
                    #ChName  =  rba_IoExtCy327_0_0_Ver_00 - with postbuil index
                    my $ChNamePb  = $SeqNamePb."_".sprintf("%02d",$ChIdx_s);
                    #ChName  =  rba_IoExtCy327_0_Ver_00
                    my $ChName    = $SeqName."_".sprintf("%02d",$ChIdx_s)."_Cha";

                    #-----------------------------------------------------------------------------------
                  if($CfgIdx_s == 0)
                  {
                    my $InfoLine = "\n/*----Device:".$dev."--Sequence:".$seq.
                                   "[".($ChIdx_s+1)."/".scalar(@{$hashSeqDev{$seq}})."]".
                                   "---------------------------------------------*/\n";
                    $c_file_rxtx .= $InfoLine;
                    $h_file_rxtx .= $InfoLine;
                  }
                  else
                  {
                    $c_file_rxtx .= "\n";
                    $h_file_rxtx .= "\n";

                  }
                    # define for length
                     $length   = scalar @{$Cy327SpiSequenceData_h{$seq}{"seq"}};

                    #-----------------------------------------------------------------------------------
                    #  create Tx buffer
                    #-----------------------------------------------------------------------------------
                  if($CfgIdx_s == 0)
                  {
                    if (exists $ch_ph->{TxData})  # not available for the co1/co1 which is generated elsewhere
                    {
                        $h_file_rxtx .= "#define ".$ChNamePb."_Len     "."${MM}_".(uc $seq)."_LEN"."             \n";
                        if(  (exists $ch_ph->{TxLoc})    # location rule available
                           &&($ch_ph->{TxLoc} eq "RAM")  # location of TX ram
                          )
                        {
                            $h_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, ".
                                             $ChNamePb."_Tx_auo[${MM}_".(uc $seq)."_LEN] ); \n";
                            $c_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        ".
                                             $ChNamePb."_Tx_auo[${MM}_".(uc $seq)."_LEN]) =      \n";
                        }
                        else
                        {
                            $h_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, ".
                                             $ChNamePb."_Tx_cauo[${MM}_".(uc $seq)."_LEN]);\n";
                            $c_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType,  ".$ChNamePb.
                                             "_Tx_cauo[${MM}_".(uc $seq)."_LEN]) =     \n";
                        }
                        $c_file_rxtx .= "{                                                                      \n";
                        foreach my $val_s(@{$ch_ph->{TxData}} )
                        {
                            # write the TXRAM/TXFLASH elements
                            # hex value - use cmd as given
                            my $cmd_s = $val_s;
                            if    ($val_s =~ m/^0x/)
                            {
                                # $cmd_s = $val_s;
                            }
                            # stingvalue - update name by adding postbuild set and device
                            elsif ($val_s =~ m/^\D/)
                            {
                                $cmd_s =~ s/_REGINI_/_REGINI_${CfgIdx_s}_${dev}_/;
                            }
                            # dezimal value - convert to hex value
                            else
                            {
                                $cmd_s = "0x".sprintf("%04X",$val_s);
                            }
                            $c_file_rxtx .= sprintf("    %s,\n", $cmd_s );
                        }
                        $c_file_rxtx.= "};                                                               \n";
                    }
                    #-----------------------------------------------------------------------------------
                    #  create Rx buffer - if located in RAM
                    #-----------------------------------------------------------------------------------
                    if(  (exists $ch_ph->{RxLoc})    # location rule available
                       &&($ch_ph->{RxLoc} eq "RAM")  # location of RX ram
                      )
                    {
                        $h_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, ".
                                         $ChNamePb."_Rx_auo[${MM}_".(uc $seq)."_LEN]);  \n";
                        $c_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        ".
                                         $ChNamePb."_Rx_auo[${MM}_".(uc $seq)."_LEN]);  \n";
                    }
                    #-----------------------------------------------------------------------------------
                    #  create Channel struct - ROM/RAM depends on TxLoc
                    #-----------------------------------------------------------------------------------
                    if(  (exists $ch_ph->{TxLoc})    # location rule available
                       &&($ch_ph->{TxLoc} eq "RAM")  # location of TX ram
                      )
                    {
                        $h_file_ch .= "extern const rba_IoExtCy327_RamCh_t ".$ChNamePb."_cs;             \n";
                        $c_file_ch .= "const rba_IoExtCy327_RamCh_t  ".$ChNamePb."_cs =                  \n".
                                      "{                                                                 \n".
                                      "   SpiConf_SpiChannel_".$ChName.",        /* Channel ID   */      \n".
                                      "   ${MM}_".(uc $seq)."_LEN,              /* data length  */       \n";
                        $c_file_ch .= "   &".$ChNamePb."_Tx_auo[0],            /* TX-RAM data pointer */ \n";
                    }
                    else
                    {
                        $h_file_ch .= "extern const rba_IoExtCy327_RomCh_t ".$ChNamePb."_cs;             \n";
                        $c_file_ch .= "const rba_IoExtCy327_RomCh_t  ".$ChNamePb."_cs =                  \n".
                                      "{                                                                 \n".
                                      "   SpiConf_SpiChannel_".$ChName.",        /* Channel ID   */      \n".
                                      "   ${MM}_".(uc $seq)."_LEN,              /* data length  */       \n";
                        $c_file_ch .= "   &".$ChNamePb."_Tx_cauo[0],           /* TX-ROM data pointer */ \n";
                    }
                    #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                    if(  (exists $ch_ph->{RxLoc})    # location rule available
                       &&($ch_ph->{RxLoc} eq "RAM")  # location of TX ram
                      )
                    {
                        $c_file_ch .= "   &".$ChNamePb."_Rx_auo[0],             /* RX data pointer */    \n";
                    }
                    else
                    {
                        $c_file_ch .= "   NULL_PTR,                             /* no RX data pointer */ \n";
                    }
                    #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

                    $c_file_ch     .= "};                                                                \n";


                    #-----------------------------------------------------------------------------------
                    #  add the call inside the SpiIni to setup SPI buffer pointer
                    #-----------------------------------------------------------------------------------

                      $c_file_spiini .= "    if (xStatus_uo == E_OK)                                           \n".
                                        "    {                                                                \n".
                                        "      xStatus_uo = Spi_SetupEB(".$ChNamePb."_cs.Id_cu8, "."           \n".
                                                    "                  ".$ChNamePb."_cs.Tx_puo, "."           \n".
                                                    "                  ".$ChNamePb."_cs.Rx_puo, "."           \n".
                                                    "                  ".$ChNamePb."_cs.NumData_u16 );        \n".
                                        "    }                                                                \n";

                  }#end of if($CfgIdx_s == 0)



                    #-----------------------------------------------------------------------------------
                    #  push the required data to the SPI
                    #-----------------------------------------------------------------------------------

                    #Checking for Priority tag if found
                    if(defined( $ch_ph->{Priority}))
                    {
                        # set SPI priority if found
                        $spiJobPriority = $ch_ph->{Priority};
                    }

                    push @pushSPIcha,
                    {(
                        SpiChannel__KEY       => {content => $ChName},
                        SpiChannelType        => {content => "EB"},
                        SpiDataWidth          => {content => 16},
                        SpiDefaultData        => {content => 0xffff},
                        SpiEbMaxLength        => {content => $length},
                        SpiTransferStart      => {content => "MSB"},
                    )};

                      push @pushSPIjob,
                      {(
                          SpiJob__KEY           => {content => $JobName},
                          SpiJobPriority        => {content => $spiJobPriority},
                          SpiRbJobTrsmMod       => {content => "SINGLE"},
                          SpiDeviceAssignment   => {content =>
                                                   "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".
                                                   $CfgNameExt_s."/Cy327_".$dev},
                          SpiChannelList        => [{
                                                      SpiChannelList__KEY   => {content => $JobName."_ChList"},
                                                      SpiChannelIndex       => {content => 0},
                                                      SpiChannelAssignment  => {content =>
                                                      "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".
                                                      $CfgNameExt_s."/".$ChName},
                                                   }]
                      )};

                      push @pushSPIjoblist,
                      {(
                         content => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".$CfgNameExt_s."/".
                                     $JobName,
                      )};

                    #---------------------------------------------------------------------------------------
                    # prepare next channel number
                    #---------------------------------------------------------------------------------------
                } # foreach my $ch_ph (@{$hashSeqDev{$seq}})


              # check if last channel of sequences hold a callback configuration
                my $cnt = scalar @{$hashSeqDev{$seq}};
                if (   ($seq eq "ASWSet") ||($seq eq "TIMSet") ||($seq eq "QERGet")||($seq eq "NVRwr3"))
                {
                    push @pushSPIseq,
                    {(
                        SpiSequence__KEY         => {content => $SeqName},
                        SpiInterruptibleSequence => {content => "TRUE"},
                        SpiSeqEndNotification    => {content => $SeqName."_Callback_wrapper"},
                        SpiJobAssignment         => \@pushSPIjoblist,
                    )};
                    if($numConfig_s == '0')
                   {
                    # create the used callback wrapper
                     if( ($seq eq "ASWSet") || ($seq eq "TIMSet") || ($seq eq "QERGet") )
                     {
                        $h_file_Cfg_clb  .= "extern uint32 ".$seq."tiStamp_u32; \n";
                        $callbackfunction_s = $seq."tiStamp_u32 = rba_IoExtCy327_Timestamp()";
                        $c_file_Cfg_clb .= "uint32 ".$seq."tiStamp_u32; \n";
                     }
                     else
                     {
                       $h_file_Cfg_clb  .= "extern boolean "."rba_IoExtCy327_NVRWr_Pending_b; \n";
                       $callbackfunction_s = "rba_IoExtCy327_NVRWr_Pending_b = FALSE";
                       $c_file_Cfg_clb  .= "boolean "."rba_IoExtCy327_NVRWr_Pending_b; \n";
                     }
                     $h_file_Cfg_clb  .= "extern void ".$SeqName."_Callback_wrapper(void); \n";
                     $c_file_Cfg_clb  .= "/*************************************************************  \n".
                                         " * ".$SeqName."_Callback_wrapper                                \n".
                                         " *************************************************************/ \n".
                                         "void ".$SeqName."_Callback_wrapper(void)                        \n".
                                         "{                                                               \n".
                                         "    ".$callbackfunction_s.";                                    \n".
                                         "}                                                               \n".
                                         "                                                                \n";
                   }
                    # default function in case of -yes-
                }
                else
                {
                    push @pushSPIseq,
                    {(
                        SpiSequence__KEY         => {content => $SeqName},
                        SpiInterruptibleSequence => {content => "TRUE"},
                        SpiJobAssignment         => \@pushSPIjoblist,
                    )};
                }




            }# foreach my $seq (keys %hashSeqDev)

            $c_file_spiini .= "} \n";


            #---------------------------------------------------------------------------------------
            #  push SPI data
            #---------------------------------------------------------------------------------------
            conf_process::Push( "Spi",
                               ["Spi"],
                               {( Spi__KEY  => {content => "Spi"},
                                  SpiDriver => {SpiDriver__KEY    => {content => "SpiDriver".$CfgNameExt_s},
                                                FileRef           => "rba_IoExtCy327_EcucProc.pm",
                                                SpiSequence       => [ @pushSPIseq ],
                                                SpiJob            => [ @pushSPIjob ],
                                                SpiChannel        => [ @pushSPIcha ],
                                               },
                               )},
                               "/AUTOSAR_Spi/EcucModuleDefs"
                              );
        } # foreach my $dev (0..$maxDev_s)

  #-----------------------------------------------------------------------------------------------------------
  # create rba_IoExtCy327_Device_cast
  #-----------------------------------------------------------------------------------------------------------
  # open vaiables decleration
  if($CfgIdx_s == 0)
  {

    $h_file_def .= "extern const rba_IoExtCy327_Device_ct  rba_IoExtCy327_DataSetCmd_Device_cast".
                   "[RBA_IOEXTCY327_NUM_CHIPS];\n";
    $c_file_dec .= "                                                                                           \n".
                   "/*--------------------------------------------------------------------*/                   \n".
                   "const rba_IoExtCy327_Device_ct  rba_IoExtCy327_DataSetCmd_Device_cast[RBA_IOEXTCY327_NUM_CHIPS]= \n".
                   "{                                                                                          \n";
   foreach my $dev (0..$maxDev_s)
    {
      $c_file_dec .= "    { /*DEV".$dev." */                                                                      \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_ASWSet_00_cs,         /* ptr to first ASWSet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_ASWSet_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_DIAGet_00_cs,         /* ptr to first DIAGet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_DIAGet_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_INISet_00_cs,         /* ptr to first INISet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_INISet_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_NVRrd_00_cs,           /* ptr to first NVRrd channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_NVRrd_Seq          /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_NVRwr_00_cs,           /* ptr to first NVRwr channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_NVRwr_Seq          /* sequence id */ \n".
                     "       },                                                                                   \n";
   if($result_s == 1)
   {
      $c_file_dec .= "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_NVRwr1_00_cs,           /* ptr to first NVRwr1 channel*/\n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_NVRwr1_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "        {                                                                                   \n".
                     "           &rba_IoExtCy327_".$dev."_NVRwr2_00_cs,           /* ptr to first NVRwr2 channel*/\n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_NVRwr2_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_NVRwr3_00_cs,           /* ptr to first NVRwr3 channel*/\n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_NVRwr3_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_NVRrd1_00_cs,           /*ptr to first NVRrd1 channel*/ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_NVRrd1_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n";
   }

      $c_file_dec .= "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_PWRGet_00_cs,         /* ptr to first PWRGet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_PWRGet_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n";
	if($rxPinSignalName_s == 1)
	{
      $c_file_dec .= "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_CANMODESet_00_cs, /* ptr to first CANMODESet channel */ \n".
                     "          SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_CANMODESet_Seq     /* sequence id */ \n".
                     "       },                                                                                  \n";
    }
      $c_file_dec .= "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_QERGet_00_cs,         /* ptr to first QERGet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_QERGet_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_RdInit_00_cs,         /* ptr to first RdInit channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_RdInit_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n";
    # if rba_IoExtCy327_AllowStcApi is set to false then do not generate the STC related sequences (STCGet, STCSet )
   if($rba_IoExtCy327_AllowStcApi_s == 1)
   {
      $c_file_dec .= "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_STCGet_00_cs,         /* ptr to first STCGet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_STCGet_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_STCSet_00_cs,         /* ptr to first STCSet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_STCSet_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_StcConSet_00_cs,      /*ptr to first StcConSet channel */\n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_StcConSet_Seq    /* sequence id */ \n".
                     "       },                                                                                   \n";

   }
     $c_file_dec .=  "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_SWRst_00_cs,           /* ptr to first SWRst channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_SWRst_Seq          /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_TI0Set_00_cs,         /* ptr to first TI0Set channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_TI0Set_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_TIMSet_00_cs,         /* ptr to first TIMSet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_TIMSet_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_WDAGet_00_cs,         /* ptr to first WDAGet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_WDAGet_Seq         /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_MRSet_00_cs,           /* ptr to first MRSet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_MRSet_Seq          /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       {                                                                                    \n".
                     "           &rba_IoExtCy327_".$dev."_PSOFSet_00_cs,         /* ptr to first MRSet channel */ \n".
                     "           SpiConf_SpiSequence_rba_IoExtCy327_".$dev."_PSOFSet_Seq        /* sequence id */ \n".
                     "       },                                                                                   \n".
                     "       &rba_IoExtCy327_".$dev."_Spi_Ini                /* ptr to setup spi stuff         */ \n".
                     "    },                                                                                      \n";
    }
    $c_file_dec .=     "}; \n";
  }
        #-------------------------------------------------------------------------------------------
        # Print the data only once, As the data does not change with different config set, But need to
        # Push Spi data for each conf set.
        #-------------------------------------------------------------------------------------------

       if($CfgIdx_s != 0)
       {
          $h_file_rxtx .= "\n";
          $c_file_rxtx .= "\n";
      }

      if($CfgIdx_s == 0)
      {
         $h_file_spi .= $h_file_rxtx . "\n";
         $c_file_spi .= $c_file_rxtx . "\n";

         $h_file_spi .= "#define RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED\n";
         $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
         $h_file_spi .= $h_file_ch . "\n";
         $h_file_spi .= "#define RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED\n";
         $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

         $c_file_spi .= "#define RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED\n";
         $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
         $c_file_spi .= $c_file_ch . "\n";
         $c_file_spi .= "#define RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED\n";
         $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

         $h_file_Cfg_spi .= "#define  RBA_IOEXTCY327_START_SEC_CODE\n";
         $h_file_Cfg_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
         $h_file_Cfg_spi .= $h_file_Cfg_clb . "\n";
         $h_file_Cfg_spi .= "#define  RBA_IOEXTCY327_STOP_SEC_CODE\n";
         $h_file_Cfg_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

         $c_file_Cfg_spi .= "#define  RBA_IOEXTCY327_START_SEC_CODE\n";
         $c_file_Cfg_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
         $c_file_Cfg_spi .= $c_file_Cfg_clb . "\n";
         $c_file_Cfg_spi .= "#define  RBA_IOEXTCY327_STOP_SEC_CODE\n";
         $c_file_Cfg_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

         $h_file_spi .= "#define  RBA_IOEXTCY327_START_SEC_CODE\n";
         $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
         $h_file_spi .= $h_file_spiini . "\n";
         $h_file_spi .= "#define  RBA_IOEXTCY327_STOP_SEC_CODE\n";
         $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

         $c_file_spi .= "#define  RBA_IOEXTCY327_START_SEC_CODE\n";
         $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
         $c_file_spi .= $c_file_spiini . "\n";
         $c_file_spi .= "#define  RBA_IOEXTCY327_STOP_SEC_CODE\n";
         $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

         $h_file_spi .= "#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
         $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
         $h_file_spi .= $h_file_def;
         $h_file_spi .= "#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
         $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

         $c_file_spi .= "#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
         $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
         $c_file_spi .= $c_file_dec;
         $c_file_spi .= "#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
         $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
      }



        #-------------------------------------------------------------------------------------------
        # increment the index of the configuration set
        #-------------------------------------------------------------------------------------------
        $CfgIdx_s++;
     return($c_file_spi , $h_file_spi, $h_file_Cfg_spi, $c_file_Cfg_spi);
    }

#*********************************************************************************************************************
#
#   SSS  PPPP  IIIII     generate spi sequences for each device of non post build data
#  S     P   P   I       generate the required control strcutures
#  S     P   P   I       generate the corrosponfing RX buffer
#   SSS  PPPP    I       generate function to setup the SPi duitn init time
#      S P       I
#      S P       I
#   SSS  P     IIIII
#
#*********************************************************************************************************************
#rba_IoExtCy327_EcucProc::DumpLocalString( $DIR_ph->{dumps}."rba_IoExtCy327_".$CfgIdx_s.
#"_dump_spi_hashseq.txt", Dumper(\%hashSeqCfg) );

sub PreparePbSpiData
{
    my $MM = "RBA_IOEXTCY327";
    my $ecuc_ph             = $_[0];
    my $redConfig_ph        = $_[1];
    my $uniqueConfigSet_ph  = $_[2];
    my $isMrlyExist_ph      = $_[3];
    my $spiPbSequenceData_s = $_[4];
    my $cy327SpiSeq_s       = $_[5];
    my $h_file_ch     = "";
    my $c_file_ch     = "";
    my $h_file_clb    = "";
    my $c_file_clb    = "";
    my $h_file_spiini = "";
    my $c_file_spiini = "";
    my $CfgIdx_s      = 0;
    my $maxDev_s      = 0;
    my $h_file_spi    = "";
    my $c_file_method = "";
    my $c_file_spi    = "";
    my $h_file_def    = "";
    my $c_file_dec    = "";
    my $length;
    my $j;
    my $text2         = "";
    my %hashCMD       = ();
    my $cmd;
    my $maxindex;
    my @Cdefine       = ( 0,50,50,60,70,80);
    my @CdefineSEQ    = ( 0,50,60,70,80);
    my @CdefineSEQ2   = (12,45,50,60,70,80,90);
    my $s;
    my @cmd_list      = ();
    my $h_file_rxtx   = "";
    my $c_file_rxtx   = "";
    my $reportTxt_s   = "";
    my @redConfigSet_a  = "";
    my $cfgSetArray_s = "";
    my $cfgUniqueSet_h = '';
    my %configSetHash_h ;
    my %cfgUniqueSet_h  ;
    my $uniqueCfgFound_s = 0 ;
    my $priority = 0;
    my $generateMacros_s        = '';
    my $collectSpiSeq_s  = '';
    my %Cy327SpiPbDeviceData_h = %{$spiPbSequenceData_s};
    my %Cy327SpiSequenceData_h = %{$cy327SpiSeq_s};
        # Prepare template
      my %hashSeqMaster =
      (

      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_PWRSet (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      PWRSet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence ROM can be used
                 'TxData' => [

                             ],
                 'ConFig'  => "PostBuild"  # PostBuild
                }],
                PWRSetInitReg => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence ROM can be used
                 'TxData' => [

                             ],
                 'ConFig'  => "PostBuild"  # PostBuild
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_STCRegSet (original)  sequence
      # Spi command to write into the STC  register.
      #-----------------------------------------------------------------------------------------------

        STCRegSet => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence ROM can be used
                 'TxData' => [

                             ],
                 'ConFig'  => "PostBuild"  # PostBuild
                }],

      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_TI1Set (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      TI1Set => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence ROM can be used
                 'TxData' => [

                             ],
                 'ConFig'  => "PostBuild"  # PostBuild
                }],
      #-----------------------------------------------------------------------------------------------
      # ReadId -    CY327_TI2Set (original)  sequence
      # Spi command to write into the register.
      #-----------------------------------------------------------------------------------------------
      TI2Set => [{'RxLoc'  => "RAM",  # provide the RX buffer to evalaute the data
                 'TxLoc'  => "RAM",  # Read sequence ROM can be used
                 'TxData' => [

                             ],
                 'ConFig'  => "PostBuild"  # PostBuild
                }],

     ); # end of my %templateSpiCommand_h
    # **********************************************************************************************
    # Required for check for Forwarding SPI to startup block
    # **********************************************************************************************
    my $ecucConfig_pa = $ecuc_ph->{'rba_IoExtCy327_ConfigSet'};
    my $noOfConfigSet_s = @{$ecuc_ph->{rba_IoExtCy327_ConfigSet}};
    foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCy327_ConfigSet}})
    {
        my $namePb_s = $currentSet_s->{rba_IoExtCy327_ConfigSet__KEY}{content};

        if($noOfConfigSet_s == 1)
        {
            $generateMacros_s .= CreateDefine('rba_IoExtCy327_Config', $namePb_s)."\n";
         }
         else
         {
             my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCy327_BuildPostBuildData", $namePb_s);
             $generateMacros_s .= CreateDefine('rba_IoExtCy327_Config'.$namePbVariant_s,$namePb_s )
         }
    }

    my %cfgKeyedHash_h =  GetHashFromKeyedArray("rba_IoExtCy327_BuildPostBuildData", $ecucConfig_pa,
                                           'rba_IoExtCy327_ConfigSet','rba_IoExtCy327_ConfigSet__KEY');
    # Subroutine called for the generation of the structures in PBcfg.h and PBcfg.c files
    ($c_file_rxtx , $h_file_rxtx, $h_file_ch, $c_file_ch, $h_file_spiini, $c_file_spiini, $h_file_def,
     $c_file_dec, $reportTxt_s, $collectSpiSeq_s) = GeneratePbSpiData(\%hashSeqMaster,
                                                                       $redConfig_ph,\%Cy327SpiPbDeviceData_h,
                                                                       \%Cy327SpiSequenceData_h);

     #Convert reference to Hash into Hash just for simplification purpose
     %configSetHash_h = %{$uniqueConfigSet_ph};
    foreach my $currentCfg_s (sort(keys(%configSetHash_h)))
    {
      $cfgSetArray_s = $configSetHash_h{$currentCfg_s};
      # Check if similar configSets exists in Unique ConfigSet hash
      if(@{$cfgSetArray_s} > 0)
      {
        %cfgUniqueSet_h = ConvertUniqueCfgSettoHash($currentCfg_s, $cfgSetArray_s);
        $uniqueCfgFound_s = 1;
      }
      else
      {
        my $configSetID_s = GetPostBuildConfigSetID( "PreparePbSpiData", $currentCfg_s);
        $cfgUniqueSet_h{$configSetID_s} = $currentCfg_s;
        $uniqueCfgFound_s = 0;
      }
      #Run the loop for each of the similar configSet loops
      foreach my $uniqueCfgSet_s (keys(%cfgUniqueSet_h))
      {
        # get name of post build data set
        my $namePb_s           = $cfgUniqueSet_h{$uniqueCfgSet_s};
        my $spiforwardPb_s     = "true";
        # get the post build dataset name
        my $CfgNameExt_s = GetPostBuildConfigSetID( "BuildPostBuildData", $namePb_s);
        my %hashSeqCfg = %{dclone(\%hashSeqMaster)};        # copy the master hash

        foreach my $dev (0..$maxDev_s)
        {
            #-------------------------------------------------------------------------------------------
            # use hashSeqCfg as prototype for each device
            #-------------------------------------------------------------------------------------------
            my %hashSeqDev = %{dclone(\%hashSeqCfg)};        # copy the config set hash

            #-------------------------------------------------------------------------------------------
            # add the seqneces from the database (typacally the Co1/2 sequences located there)
            #-------------------------------------------------------------------------------------------
            my @pushSPIseq  = ();          # SPI configuration for each SPI sequence af all Cy327 device
            my @pushSPIjob  = ();          # SPI configuration for each SPI job af all Cy327 device
            my @pushSPIcha  = ();          # SPI configuration for each SPI channel af all Cy327 device

            foreach my $seq (sort (keys %hashSeqDev))
            {
                # name =  rba_IoExtCy327_0_0_yy - with postbuil index
                my $SeqNamePb = "rba_IoExtCy327_".$CfgIdx_s."_".$dev."_".$seq;
                my $SeqName   = "rba_IoExtCy327_".$CfgIdx_s."_".$seq."_Seq";#name =  rba_IoExtCy327_0_yy
                my $ChIdx_s = 0;
                my @pushSPIjoblist = ();
                if ($seq eq "PWRSetInitReg")
                    {
                        $priority = 1
                    }
                if ($seq ne "PWRSetInitReg")
                    {
                        $priority = 0
                    }

                foreach my $ch_ph (@{$hashSeqDev{$seq}})
                {
                    #JobName =  rba_IoExtCy327_0_0_Ver_00 - with postbuil index
                    my $JobNamePb = $SeqNamePb."_".sprintf("%02d",$ChIdx_s);
                    my $JobName   = $SeqName."_".sprintf("%02d",$ChIdx_s)."_Job"; #JobName = rba_IoExtCy327_0_Ver_00
                    #ChName  =  rba_IoExtCy327_0_0_Ver_00 - with postbuil index
                    my $ChNamePb  = $SeqNamePb."_".sprintf("%02d",$ChIdx_s);
                    my $ChName    = $SeqName."_".sprintf("%02d",$ChIdx_s)."_Cha"; #ChName = rba_IoExtCy327_0_Ver_00


                    if (exists $ch_ph->{TxData})  # not available for the co1/co1 which is generated elsewhere
                    {

                        $length   = scalar @{$Cy327SpiPbDeviceData_h{$seq}[$CfgIdx_s]{"seq"}};

                    }
                    else
                    {

                         $length   = scalar @{$Cy327SpiSequenceData_h{$seq}{"seq"}};

                    }


                    #-----------------------------------------------------------------------------------
                    #  push the required data to the SPI
                    #-----------------------------------------------------------------------------------
                    push @pushSPIcha,
                    {(
                        SpiChannel__KEY       => {content => $ChName},
                        SpiChannelType        => {content => "EB"},
                        SpiDataWidth          => {content => 16},
                        SpiDefaultData        => {content => 0xffff},
                        SpiEbMaxLength        => {content => $length},
                        SpiTransferStart      => {content => "MSB"},
                    )};

                    push @pushSPIjob,
                    {(
                        SpiJob__KEY           => {content => $JobName},
                        SpiJobPriority        => {content => $priority},
                        SpiRbJobTrsmMod       => {content => "SINGLE"},
                        SpiDeviceAssignment   => {content =>
                                                  "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".
                                                  $CfgNameExt_s."/Cy327_".$dev},
                        SpiChannelList        =>[{
                                                    SpiChannelList__KEY   => {content => $JobName."_ChList"},
                                                    SpiChannelIndex       => {content => 0},
                                                    SpiChannelAssignment  => {content =>
                                                    "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".
                                                                             $CfgNameExt_s."/".$ChName},
                                                }]
                    )};

                    push @pushSPIjoblist,
                    {(
                        content => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".$CfgNameExt_s."/".
                                    $JobName,
                    )};

                    #---------------------------------------------------------------------------------------
                    # prepare next channel number
                    #---------------------------------------------------------------------------------------
                    #if any of the similar configSets found the use same Ch index donot increment the channel Index.
                    if($uniqueCfgFound_s != 1)
                    {
                        #Increment only if there is no unique configset available (there are separate configSets).
                        $ChIdx_s++;
                    }

                } # foreach my $ch_ph (@{$hashSeqDev{$seq}})


                # check if last channel of sequences hold a callback configuration
                my $cnt = scalar @{$hashSeqDev{$seq}};


                 push @pushSPIseq,
                 {(
                    SpiSequence__KEY         => {content => $SeqName},
                    SpiInterruptibleSequence => {content => "TRUE"},
                    SpiJobAssignment         => \@pushSPIjoblist,
                 )};


            }# foreach my $seq (keys %hashSeqDev)


            # **********************************************************************************************
            # check for Forwarding SPI to startup block
            # **********************************************************************************************
            if(exists $cfgKeyedHash_h{$currentCfg_s}{rba_IoExtCy327_DeviceSettings}{rba_IoExtCy327_SbForward}{content})
            {
                if (lc($cfgKeyedHash_h{$currentCfg_s}{rba_IoExtCy327_DeviceSettings}{rba_IoExtCy327_SbForward}
                      {content}) eq "true")
                {
#                # nothing to do, default is "yes"

                }
                else
                {
                  $spiforwardPb_s = "false";
                }
            }
            #---------------------------------------------------------------------------------------
            #  push SPI data
            #---------------------------------------------------------------------------------------
            if($isMrlyExist_ph->{$CfgNameExt_s} != 1)
            {
                conf_process::Push( "Spi",
                               ["Spi"],
                               {( Spi__KEY  => {content => "Spi"},
                                  SpiDriver => {SpiDriver__KEY    => {content => "SpiDriver".$CfgNameExt_s},
                                                FileRef           => "rba_IoExtCy327_EcucProc.pm",
                                                SpiSequence       => [ @pushSPIseq ],
                                                SpiJob            => [ @pushSPIjob ],
                                                SpiChannel        => [ @pushSPIcha ],
                                                SpiExternalDevice => [
                                                                       {(
                                                        # 036check all the tags if removed from SPi ecuc conf - jgs2si
                                                                          SpiExternalDevice__KEY => {content =>
                                                                                                   "Cy327_".$dev},
                                                                          SpiDataShiftEdge       => {content =>
                                                                                                    "LEADING"},
                                                                          SpiRbDevDelayInact     => {content => 250},
                                                                          SpiRbDevDelayLead      => {content => 50},
                                                                          SpiRbDevDelayTrail     => {content => 125},
                                                                          SpiRbBootCtlFwd        => {content =>
                                                                                                     $spiforwardPb_s},
                                                                       )},
                                                                     ],
                                               },
                               )
                              },
                               "/AUTOSAR_Spi/EcucModuleDefs"
                              );

            }#end of if($isMrlyExist_s != 1)
            else
            {
               conf_process::Push( "Spi",
                               ["Spi"],
                               {( Spi__KEY  => {content => "Spi"},
                                  SpiDriver => {SpiDriver__KEY    => {content => "SpiDriver".$CfgNameExt_s},
                                                FileRef           => "rba_IoExtCy327_EcucProc.pm",
                                                SpiSequence       => [ @pushSPIseq ],
                                                SpiJob            => [ @pushSPIjob ],
                                                SpiChannel        => [ @pushSPIcha ],
                                                SpiExternalDevice => [
                                                                       {(
                                                        # 036check all the tags if removed from SPi ecuc conf - jgs2si
                                                                          SpiExternalDevice__KEY => {content =>
                                                                                                   "Cy327_".$dev},
                                                                          SpiBaudrate            => {content => 1000},
                                                                          SpiDataShiftEdge       => {content =>
                                                                                                    "LEADING"},
                                                                          SpiRbDevDelayInact     => {content => 250},
                                                                          SpiRbDevDelayLead      => {content => 50},
                                                                          SpiRbDevDelayTrail     => {content => 125},
                                                                          SpiRbBootCtlFwd        => {content =>
                                                                                                     $spiforwardPb_s},
                                                                       )},
                                                                     ],
                                               },
                               )
                              },
                               "/AUTOSAR_Spi/EcucModuleDefs"
                              );
            }

        } # foreach my $dev (0..$maxDev_s)

    }  #end of foreach my $uniqueCfgSet_s (%cfgUniqueSet_h)
    # empty the unique set hash so that it can be update new ConfigSet.
    %cfgUniqueSet_h = ();
        #-------------------------------------------------------------------------------------------
        # increment the index of the configuration set
        #-------------------------------------------------------------------------------------------
        $CfgIdx_s++;
    } # foreach my $currentCfg_s (keys(%configSetHash_h))

     $h_file_spi .= $h_file_rxtx . "\n";
     $c_file_spi .= $c_file_rxtx . "\n";

     $h_file_spi .= "#define RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED\n";
     $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
     $h_file_spi .= $h_file_ch . "\n";
     $h_file_spi .= "#define RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED\n";
     $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

     $c_file_spi .= "#define RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED\n";
     $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
     $c_file_spi .= $c_file_ch . "\n";
     $c_file_spi .= "#define RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED\n";
     $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

     $h_file_spi .= "#define  RBA_IOEXTCY327_START_SEC_CODE\n";
     $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
     $h_file_spi .= $h_file_clb . "\n";
#    $h_file_spi .= "#define  RBA_IOEXTCY327_STOP_SEC_CODE\n";
#    $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

     $c_file_spi .= "#define  RBA_IOEXTCY327_START_SEC_CODE\n";
     $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
     $c_file_spi .= $c_file_clb . "\n";
#    $c_file_spi .= "#define  RBA_IOEXTCY327_STOP_SEC_CODE\n";
#    $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

#    $h_file_spi .= "#define  RBA_IOEXTCY327_START_SEC_CODE\n";
#    $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
     $h_file_spi .= $h_file_spiini . "\n";
     $h_file_spi .= "#define  RBA_IOEXTCY327_STOP_SEC_CODE\n";
     $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

#    $c_file_spi .= "#define  RBA_IOEXTCY327_START_SEC_CODE\n";
#    $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
     $c_file_spi .= $c_file_spiini . "\n";
     $c_file_spi .= "#define  RBA_IOEXTCY327_STOP_SEC_CODE\n";
     $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

     $h_file_spi .= "#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
     $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
     $h_file_spi .= $h_file_def;
     $h_file_spi .= "#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
     $h_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

     $c_file_spi .= "#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
     $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";
     $c_file_spi .= $c_file_dec;
     $c_file_spi .= "#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
     $c_file_spi .= "#include RBA_IOEXTCY327_MEMMAP_H\n";

     return($c_file_spi , $h_file_spi, $reportTxt_s, $generateMacros_s, $collectSpiSeq_s);
}

sub GeneratePbSpiData
{
   my $seqHash_ph          = $_[0];
   my $redConfig_ph        = $_[1];
   my $spiPbSequenceData_s = $_[2];
   my $cy327SpiSeq_s       = $_[3];
   my $cmd                = '';
   my $CfgIdx_s           = 0;
   my $h_file_ch          = "";
   my $c_file_ch          = "";
   my $h_file_rxtx        = "";
   my $c_file_rxtx        = "";
   my $h_file_spiini      = "";
   my $c_file_spiini      = "";
   my $h_file_def         = "";
   my $c_file_dec         = "";
   my $reportTxt_s        = "";
   my $MM                 = "RBA_IOEXTCY327";
   my $maxDev_s           = 0;
   my $maxindex           = '';
   my $s                  = '';
   my $text2              = "";
   my $length             = '';
   my @Cdefine            = ( 0,50,50,60,70,80);
   my @CdefineSEQ         = ( 0,50,60,70,80);
   my @CdefineSEQ2        = (12,45,50,60,70,80,90);
   my @cmd_list           = ();
   my %hashCMD  = ();
   my %hashSeqCfg = %{$seqHash_ph};
   my $configSet_pa = $redConfig_ph->{rba_IoExtCy327_ConfigSet};
   my $collectionforSpiSequences_s = '';
   my %Cy327SpiPbDeviceData_h = %{$spiPbSequenceData_s};
   my %Cy327SpiSequenceData_h = %{$cy327SpiSeq_s};

    my %cfgKeyedHash_h =  GetHashFromKeyedArray("GeneratePbSpiData", $configSet_pa,
                                           'rba_IoExtCy327_ConfigSet','rba_IoExtCy327_ConfigSet__KEY');
   foreach my $currentCfg_s (sort(keys %cfgKeyedHash_h))
   {
       # get name of post build data set
       my $namePb_s           = $currentCfg_s;
       my $CfgNameExt_s = GetPostBuildConfigSetID( "rba_IoExtCy327_BuildPostBuildData", $namePb_s);
       my $spiforwardPb_s     = "true";



       $h_file_rxtx    .= "\n\n".
                          "/*-------------------------------------------------------------------------------*/\n".
                          "/*  SPI related stuff of CfgIdx:".$CfgIdx_s."                                    */\n".
                          "/*-------------------------------------------------------------------------------*/\n";
       $c_file_rxtx   .=  "\n\n".
                          "/*------------------------------------------------------------------------------*/\n".
                          "/*  SPI related stuff of CfgIdx:".$CfgIdx_s."                                   */\n".
                          "/*------------------------------------------------------------------------------*/\n";
       foreach my $dev (0..$maxDev_s)
       {
         $h_file_spiini .= "extern void rba_IoExtCy327_".$CfgIdx_s."_".$dev."_PbSpi_Ini(void);                \n";
         $c_file_spiini .= "/*******************************************************************************  \n".
                           " * rba_IoExtCy327_".$CfgIdx_s."_".$dev."_PbSpi_Ini                                \n".
                           " *                                                                                \n".
                           " * Initialise the Spi TX/RX buffer pointer                                        \n".
                           " *                                                                                \n".
                           " ******************************************************************************/  \n".
                           "void rba_IoExtCy327_".$CfgIdx_s."_".$dev."_PbSpi_Ini(void)                        \n".
                           "{                                                                                 \n".
                           "    Std_ReturnType                        xStatus_uo = E_OK;                              \n".
                           "    /* ---------------------------------------------------------------------- */  \n";
         foreach my $seq (sort (keys %hashSeqCfg))
         {
            # name =  rba_IoExtCy327_0_0_yy - with postbuil index
            my $SeqNamePb = "rba_IoExtCy327_".$CfgIdx_s."_".$dev."_".$seq;
            my $SeqName   = "rba_IoExtCy327_".$CfgIdx_s."_".$seq."_Seq";#name =  rba_IoExtCy327_0_yy
            my $ChIdx_s = 0;
            foreach my $ch_ph (@{$hashSeqCfg{$seq}})
            {
                #JobName =  rba_IoExtCy327_0_0_Ver_00 - with postbuil index
                my $JobNamePb = $SeqNamePb."_".sprintf("%02d",$ChIdx_s);
                my $JobName   = $SeqName."_".sprintf("%02d",$ChIdx_s)."_Job"; #JobName = rba_IoExtCy327_0_Ver_00
                #ChName  =  rba_IoExtCy327_0_0_Ver_00 - with postbuil index
                my $ChNamePb  = $SeqNamePb."_".sprintf("%02d",$ChIdx_s);
                my $ChName    = $SeqName."_".sprintf("%02d",$ChIdx_s)."_Cha";    #ChName = rba_IoExtCy327_0_Ver_00

                #-----------------------------------------------------------------------------------
                my $InfoLine = "\n/*--CfgIdx:".$CfgIdx_s."--Device:".$dev."--Sequence:".$seq."[".($ChIdx_s+1)."/".
                                scalar(@{$hashSeqCfg{$seq}})."]".
                                   "---------------------------------------------*/\n";
                $c_file_rxtx .= $InfoLine;
                $h_file_rxtx .= $InfoLine;

                # define for length

                $h_file_rxtx .= "#define ".$ChNamePb."_Len     "."${MM}_".(uc $seq)."_".$CfgIdx_s."_LEN"."       \n";
                #-----------------------------------------------------------------------------------
                #  create Tx buffer
                #-----------------------------------------------------------------------------------
                if (exists $ch_ph->{TxData})  # not available for the co1/co1 which is generated elsewhere
                {

                    if(  (exists $ch_ph->{TxLoc})    # location rule available
                       &&($ch_ph->{TxLoc} eq "RAM")  # location of TX ram
                      )
                    {
                        $h_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, ".
                                         $ChNamePb."_Tx_auo[${MM}_".(uc $seq)."_".$CfgIdx_s."_LEN]);       \n";
                        $c_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        ".
                                         $ChNamePb."_Tx_auo[${MM}_".(uc $seq)."_".$CfgIdx_s."_LEN]) =      \n";
                    }
                    else
                    {
                        $h_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, ".
                                         $ChNamePb."_Tx_cauo[${MM}_".(uc $seq)."_".$CfgIdx_s."_LEN]);  \n";
                        $c_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType,  ".
                                         $ChNamePb."_Tx_cauo[${MM}_".(uc $seq)."_".$CfgIdx_s."_LEN]) = \n";
                    }
                    $c_file_rxtx .= "{                                                                      \n";
                    $c_file_rxtx .= "${MM}_".uc $seq."_".$CfgIdx_s."_SEQ                                    \n";
                    $c_file_rxtx.= "};                                                                      \n";
                    $text2    = "";
                    %hashCMD  = ();

                    $collectionforSpiSequences_s .=
                    "                                                                     \n".
                    "/*-----------------------------------------------------------------* \n".
                    " * ${MM}_${seq} (".$Cy327SpiPbDeviceData_h{$seq}[$CfgIdx_s]{"state"}.")          \n".
                    " *-----------------------------------------------------------------*/\n";
                    $length   = scalar @{$Cy327SpiPbDeviceData_h{$seq}[$CfgIdx_s]{"seq"}};
                    $collectionforSpiSequences_s .= line(\@Cdefine,    "#define ${MM}_".uc $seq."_".$CfgIdx_s.
                                                   "_LEN",$length );
                    $collectionforSpiSequences_s .= line(\@CdefineSEQ, "#define ${MM}_".uc $seq."_".$CfgIdx_s.
                                                   "_SEQ"," \\");

                    # definescontainer for sequence
                    $maxindex = $length -1;
                    for my $j (0..$maxindex)
                    {
                        @cmd_list = keys %{$Cy327SpiPbDeviceData_h{$seq}[$CfgIdx_s]{"seq"}[$j]};
                        $cmd      = $cmd_list[0];

                        if (!($cmd =~ m/0x[A-F0-9]{4}/))   # look if the command is a raw hex value
                        {
                            $s = "${MM}_${cmd}";
                        }
                        else
                        {
                            $s = ${cmd};
                        }

                        if ($j < $maxindex)
                        {

                            $collectionforSpiSequences_s .= line(\@CdefineSEQ2,$s,"|",
                                                           "0x".sprintf("%X",$Cy327SpiPbDeviceData_h
                                                           {$seq}[$CfgIdx_s]{"seq"}[$j]{$cmd})."u",",\\"
                                                           );
                        }
                        else
                        {

                            $collectionforSpiSequences_s .= line(\@CdefineSEQ2,$s,"|",
                                                           "0x".sprintf("%X",$Cy327SpiPbDeviceData_h
                                                           {$seq}[$CfgIdx_s]{"seq"}[$j]{$cmd})."u",
                                                           );
                        }

                        if($CfgIdx_s=='0')
                        {

                           # -------------------------------------------------------------------------------------
                           # generate index value  (only once for each name )
                           # -------------------------------------------------------------------------------------
                           if (!(exists $hashCMD{$cmd}))
                           {
                              $text2 .= line(\@Cdefine,"#define ${MM}_".
                                                     $Cy327SpiPbDeviceData_h{$seq}[$CfgIdx_s]{"short"}.
                                                     "_IDX_${cmd}",
                                                     ${j}
                                          );
                              $hashCMD{$cmd} = 1;
                           }
                           else
                           {
                              $hashCMD{$cmd}++;
                           }


                       }#end of if($CfgIdx_s=='0')

                    } #for $j (0..$maxindex)
                    $collectionforSpiSequences_s .= $text2;
                    #-----------------------------------------------------------------------------------
                    #  create Rx buffer - if located in RAM
                    #-----------------------------------------------------------------------------------
                    if(  (exists $ch_ph->{RxLoc})    # location rule available
                       &&($ch_ph->{RxLoc} eq "RAM")  # location of RX ram
                      )
                    {
                        $h_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, ".
                                        $ChNamePb."_Rx_auo[${MM}_".(uc $seq)."_".$CfgIdx_s."_LEN]);  \n";
                        $c_file_rxtx .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        ".
                                        $ChNamePb."_Rx_auo[${MM}_".(uc $seq)."_".$CfgIdx_s."_LEN]);  \n";
                    }
                    #-----------------------------------------------------------------------------------
                    #  create Channel struct - ROM/RAM depends on TxLoc
                    #-----------------------------------------------------------------------------------
                    if(  (exists $ch_ph->{TxLoc})    # location rule available
                       &&($ch_ph->{TxLoc} eq "RAM")  # location of TX ram
                      )
                    {
                        $h_file_ch .= "extern const rba_IoExtCy327_RamCh_t ".$ChNamePb."_cs;                 \n";
                        $c_file_ch .= "const rba_IoExtCy327_RamCh_t  ".$ChNamePb."_cs =                      \n".
                                      "{                                                                     \n".
                                      "   SpiConf_SpiChannel_".$ChName.",            /* Channel ID   */      \n".
                                      "   ${MM}_".(uc $seq)."_".$CfgIdx_s."_LEN,           /* data length  */\n";
                        $c_file_ch .= "   &".$ChNamePb."_Tx_auo[0],                /* TX-RAM data pointer */ \n";
                    }
                    else
                    {
                        $h_file_ch .= "extern const rba_IoExtCy327_RomCh_t ".$ChNamePb."_cs;                 \n";
                        $c_file_ch .= "const rba_IoExtCy327_RomCh_t  ".$ChNamePb."_cs =                      \n".
                                      "{                                                                     \n".
                                      "   SpiConf_SpiChannel_".$ChName.",            /* Channel ID   */      \n".
                                      "   ${MM}_".(uc $seq)."_".$CfgIdx_s."_LEN,    /* data length  */       \n";
                        $c_file_ch .= "   &".$ChNamePb."_Tx_cauo[0],               /* TX-ROM data pointer */ \n";
                    }

                    #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
                    if(  (exists $ch_ph->{RxLoc})    # location rule available
                       &&($ch_ph->{RxLoc} eq "RAM")  # location of TX ram
                      )
                    {
                        $c_file_ch .= "   &".$ChNamePb."_Rx_auo[0],             /* RX data pointer */    \n";
                    }
                    else
                    {
                        $c_file_ch .= "   NULL_PTR,                             /* no RX data pointer */ \n";
                    }
                    #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

                    $c_file_ch     .= "};                                                                \n";
                  } #end of if (exists $ch_ph->{TxData})
                  else
                  {
                      $length   = scalar @{$Cy327SpiSequenceData_h{$seq}{"seq"}};
                  }

            #-----------------------------------------------------------------------------------
            #  add the call inside the SpiIni to setup SPI buffer pointer
            #-----------------------------------------------------------------------------------

            $c_file_spiini .= " if (xStatus_uo == E_OK)                                                    \n".
                              " {                                                                         \n".
                              "   xStatus_uo = Spi_SetupEB(".$ChNamePb."_cs.Id_cu8, "."                    \n".
                                                          "               ".$ChNamePb."_cs.Tx_puo,        \n".
                                                          "               ".$ChNamePb."_cs.Rx_puo, "."    \n".
                                                          "               ".$ChNamePb."_cs.NumData_u16 ); \n".
                              " }                                                                         \n";

         }#end of foreach my $seq (sort (keys %hashSeqCfg))



        # **********************************************************************************************
        if (exists $cfgKeyedHash_h{$currentCfg_s}{rba_IoExtCy327_DeviceSettings}{rba_IoExtCy327_SbForward}{content})
        {
            if (lc($cfgKeyedHash_h{$currentCfg_s}{rba_IoExtCy327_DeviceSettings}{rba_IoExtCy327_SbForward}{content})
                  eq "true")
            {
              # nothing to do, default is "yes"
              $reportTxt_s .= "  - CY327 SPI interface is forwarded to the SB\n";
              $reportTxt_s .= "  - CY327 SPI shutdown trans interface is installed\n";
            }
            else
            {
              $spiforwardPb_s = "false";
              $reportTxt_s .= "  - CY327 SPI interface is NOT forwared to the SB!\n";
            }
          }

  }#end of foreach my $dev (0..$maxDev_s)
   $c_file_spiini .= "} \n";
  #-----------------------------------------------------------------------------------------------------------
  # create rba_IoExtCy327_Device_cast
  #-----------------------------------------------------------------------------------------------------------
  # open vaiables decleration
  $h_file_def .=     "extern const rba_IoExtCy327_PbDevice_ct  rba_IoExtCy327_DataSetCmd".$CfgNameExt_s.
                     "_PbDevice_ct[RBA_IOEXTCY327_NUM_CHIPS];\n";
  $c_file_dec .=     "                                                                                       \n".
                     "/*--------------------------------------------------------------------*/               \n".
                     "const rba_IoExtCy327_PbDevice_ct  rba_IoExtCy327_DataSetCmd".$CfgNameExt_s.
                     "_PbDevice_ct[RBA_IOEXTCY327_NUM_CHIPS]=                                               \n".
                     "{                                                                                      \n";
  foreach my $dev (0..$maxDev_s)
  {
    $c_file_dec .= "   { /*DEV".$dev." */                                                                          \n".
                   "     {                                                                                         \n".
                   "       &rba_IoExtCy327_".$CfgIdx_s."_".$dev."_PWRSet_00_cs, /* ptr to first PWRSet channel */  \n".
                   "       SpiConf_SpiSequence_rba_IoExtCy327_".$CfgIdx_s."_PWRSet_Seq         /* sequence id */   \n".
                   "     },                                                                                        \n".
                   "     {                                                                                         \n".
                   "       &rba_IoExtCy327_".$CfgIdx_s."_".$dev."_PWRSetInitReg_00_cs, /* ptr to first PWRSetInitReg".
                   " channel */  \n".
                   "       SpiConf_SpiSequence_rba_IoExtCy327_".$CfgIdx_s."_PWRSetInitReg_Seq  /* sequence id */   \n".
                   "     },                                                                                        \n".
                   "     {                                                                                         \n".
                   "       &rba_IoExtCy327_".$CfgIdx_s."_".$dev."_STCRegSet_00_cs, /* ptr to first STCRegSet".
                   " channel */  \n".
                   "       SpiConf_SpiSequence_rba_IoExtCy327_".$CfgIdx_s."_STCRegSet_Seq  /* sequence id */   \n".
                   "     },                                                                                        \n".
                   "     {                                                                                         \n".
                   "       &rba_IoExtCy327_".$CfgIdx_s."_".$dev."_TI1Set_00_cs, /* ptr to first TI1Set channel */  \n".
                   "       SpiConf_SpiSequence_rba_IoExtCy327_".$CfgIdx_s."_TI1Set_Seq          /* sequence id */  \n".
                   "     },                                                                                        \n".
                   "     {                                                                                         \n".
                   "        &rba_IoExtCy327_".$CfgIdx_s."_".$dev."_TI2Set_00_cs, /* ptr to first TI2Set channel */ \n".
                   "        SpiConf_SpiSequence_rba_IoExtCy327_".$CfgIdx_s."_TI2Set_Seq      /* sequence id     */ \n".
                   "     },                                                                                        \n".
                   "       &rba_IoExtCy327_".$CfgIdx_s."_".$dev."_PbSpi_Ini     /* ptr to setup spi stuff       */ \n".
                   "   }                                                                                           \n";
  }
  $c_file_dec .=   "}; \n";
     #-------------------------------------------------------------------------------------------
     # increment the index of the configuration set
     #-------------------------------------------------------------------------------------------
     $CfgIdx_s++;
   }#end of foreach my $currentCfg_ph (sort(keys($redConfig_ph->{rba_IoExtCy327_ConfigSet})))
  }
  return ($c_file_rxtx , $h_file_rxtx, $h_file_ch, $c_file_ch, $h_file_spiini, $c_file_spiini, $h_file_def,
          $c_file_dec, $reportTxt_s, $collectionforSpiSequences_s);

}

#*********************************************************************************************************************
# BuildPostBuildData: Builds Post build data
#
# Parameters:
# $_[0]: Reference to the signal configuration hash
#
#*********************************************************************************************************************

sub PreparePostBuildData
{
    my $MM = "RBA_IOEXTCY327";
    my $mm = "rba_IoExtCy327";
    my $Mm = "Cy327";
    my $ecuc_ph              = $_[0];
    my $uniqueList_ph        = $_[1];
    my $codeDataSets_s      .= "";
    my $maxNumberOfDevices_s = 1;
    my $nameDataSets_s       = "PreparePostBuildData";
    my $codeDeviceLists_s    = "";
    my $h_file_s             = "";
    my $c_file_s             = "";
    my $varchipinfo_s        = "";
    my $cfg_mi_canstbyena_s;
    my $value_tstpls_nummax  = "0";
    my $value_tstpls_OffTime = "0";
    my $value_tstpls_OnTime = "0";
    my $signalConfig_ph      = '';
    my $mRlySignalCfg_ph     = '';
    my $evtSignalCfg_ph      = '';
    my $maxNoSignalCfg_s     = '';
    my $i ;
    my $sensorSplySignal_s   = '';
    my $mRlyConfig_s         = '';
    my $signalNo_s           = '';
    my $mRlyCfgExist_s       = '0';
    my $evtExists_s          = '0';
    my $evtShortName_s       = '';
    my %vltSplySignals_h;
    my $evtSignalConfig_ph = '';
    my $sS1Exist_s            = '0';
    my $sS2Exist_s            = '0';
    my $sS3Exist_s            = '0';
    my $nameAction_s          = "PreparePostBuildData";
    my $ecucGeneral_ph;
    my $configVarDeclare_s    = '';
    my $configVarDefine_s     = '';
    my $configSetIndexMapping_s = '';
    ($signalConfig_ph,$mRlySignalCfg_ph,$evtSignalConfig_ph, $maxNoSignalCfg_s )= GetConfig($nameDataSets_s,$ecuc_ph);
    foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCy327_ConfigSet}})
    {
      my $namePb_s = $currentSet_s->{rba_IoExtCy327_ConfigSet__KEY}{content};
      my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCy327_BuildPostBuildData", $namePb_s);
      foreach my $mRlySignal_s  (sort(keys(%{$mRlySignalCfg_ph})))
         {
          my $signal_s =  $mRlySignalCfg_ph->{$mRlySignal_s};
          if(defined $signal_s)
          {
           $mRlyCfgExist_s =1;
          }
         }

    }
    my $configSetNo_s = 0;
    if(defined $ecuc_ph)
    {
      $ecucGeneral_ph->{'General'} = GetGeneral( $nameAction_s, $ecuc_ph );
    }
    my $indexMappingFound = 0;
    # for each post build dataset
    foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCy327_ConfigSet}})
    {
        # get name of post build data set
        my $namePb_s = $currentSet_s->{rba_IoExtCy327_ConfigSet__KEY}{content};
        # get the post build dataset name
        my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCy327_BuildPostBuildData", $namePb_s);

          $varchipinfo_s .= "const rba_IoExtCy327_VarChipInfo_t rba_IoExtCy327".$namePbVariant_s.
                            "_VarChipInfo_ct[1] = \n".
          "{                                                                                               \n".
        "   {                                                                                              \n".
        "    0,                                                                                            \n".
        "    0,                     /* MR diagnosis status                                      */         \n".
        "    0,                     /* last debounce time of DSM call for SPI errors            */         \n".
        "    0,                     /* last debounce time of DSM call for SS  errors            */         \n".
        "    0,                     /* last debounce time of DSM call for SPI errors (RBA_IOEXTCY327_2)*/  \n".
        "    0,                     /* last debounce time of DSM call for SS  errors (RBA_IOEXTCY327_2) */ \n".
        "    0,                     /* process-call counter for cyclic sending diagnosis        */         \n".
        "    0,                     /* process-call counter for cyclic sending power_get seq.   */         \n".
        "    RBA_IOEXTCY327_REQ_POWERSET,    /* flag for sending PWRSet soon as possible                 */\n".
		"    RBA_IOEXTCY327_REQ_POWERSETINITREG, /*flag to indicate transmission of PWRSetInitReg,STCCONREG seq*/\n";


          $cfg_mi_canstbyena_s = $currentSet_s->{rba_IoExtCy327_DeviceSettings}{rba_IoExtCy327_CanStandBy}{content};

        # set NO flag to read the value before write during init ---> used if not replaced before
        if(($cfg_mi_canstbyena_s eq 'NoChangeCanStandBy') ||($cfg_mi_canstbyena_s eq "2"))
        {
                $varchipinfo_s .= "    1 /* 1 if value from chip must not initialised                */ \n";
           }
        else
        {
                $varchipinfo_s .= "    0                                                                \n";
        }
        $varchipinfo_s .= "   }                                                                       \n";
        $varchipinfo_s .= "};
                                                                        \n";
        $h_file_s .= "extern const rba_IoExtCy327_VarChipInfo_t    rba_IoExtCy327".$namePbVariant_s.
                     "_VarChipInfo_ct[$maxNumberOfDevices_s]; \n";
        $h_file_s .= "extern const ".${mm}."_DeviceConfig_tst ".${mm}.$namePbVariant_s.
                     "_DeviceConfig_cast[$maxNumberOfDevices_s]; \n";
         if(0!=$maxNoSignalCfg_s)
         {
          $h_file_s .= "extern const ".${mm}."_SignalConfig_tst ".${mm}.$namePbVariant_s.
                     "_SignalConfig_cast[RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS]; \n";
         }
        $codeDeviceLists_s .= "const ".${mm}."_DeviceConfig_tst ".${mm}.$namePbVariant_s.
                              "_DeviceConfig_cast[$maxNumberOfDevices_s] =\n";
        $codeDeviceLists_s .= "{\n";
        $codeDeviceLists_s .= "  {\n";;
        if (defined($currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgOnDist'}{'content'}))
        {
          if (($currentSet_s->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_MrlyOlScgOnDist'}{'content'})eq "true")
          {
             $codeDeviceLists_s .= sprintf("%10s %20s", "TRUE,","/* MRLY OLSCG detection enabled */\n");

          }
          else
          {
             $codeDeviceLists_s .= sprintf("%10s %20s",  "FALSE,","/* MRLY OLSCG detection disenabled */ \n");
          }

        }
        else
        {
           $codeDeviceLists_s .= sprintf("%10s %20s", "FALSE,","/* MRLY OLSCG detection disenabled */ \n");
        }


        if (lc($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_PermSplySys'}{'content'}) eq "true")
        {
            $codeDeviceLists_s .= sprintf("%10s %20s", "TRUE,","/* Permanently supplied system */ \n");
        }
        elsif(lc($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_PermSplySys'}{'content'})
              eq "false")
        {
            $codeDeviceLists_s .= sprintf("%10s %20s", "FALSE,","/* Non Permanently supplied system */ \n");
        }
        if(exists $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_Evt__KEY'}{'content'})
        {
          $value_tstpls_nummax = $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_VtTstplsNumMax'}{'content'};
          $value_tstpls_OffTime = $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_VtPlsActOffTime'}{'content'};
          $value_tstpls_OnTime = $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_VtPlsActOnTime'}{'content'};
        }

        $codeDeviceLists_s .= sprintf("%10s %20s", "$value_tstpls_nummax,","/* Num of Test pulses for EVT */ \n");
        $codeDeviceLists_s .= sprintf("%10s %20s", "$value_tstpls_OffTime,","/*period for recover time of EVT */\n");
        $codeDeviceLists_s .= sprintf("%10s %20s", "$value_tstpls_OnTime,","/*period for the activation of EVT*/ \n");
        $value_tstpls_nummax =0;
        $value_tstpls_OffTime =0;
        $value_tstpls_OnTime =0;
        if (lc($currentSet_s->{rba_IoExtCy327_DeviceSettings}{rba_IoExtCy327_EnDsPwrFlrRst}{content}) eq "true")
        {
             $codeDeviceLists_s .= sprintf("%10s %20s", "TRUE,","/* Powerfailure bit reset enabled*/ \n");
        }
        elsif(lc($currentSet_s->{rba_IoExtCy327_DeviceSettings}{rba_IoExtCy327_EnDsPwrFlrRst}{content}) eq "false")
        {
             $codeDeviceLists_s .= sprintf("%10s %20s", "FALSE,","/* Powerfailure bit reset disabled */ \n");
        }
        #gpj2kor - start section

        if (exists $currentSet_s->{'rba_IoExtCy327_SignalRtc'})
        {
             $codeDeviceLists_s .= sprintf("%10s %20s", "TRUE,",
                                   "/* Condition: stop-counter is enabled in postbuild dataset*/ \n");
        }
        else
        {
             $codeDeviceLists_s .= sprintf("%10s %20s", "FALSE,",
                                            "/* Condition: stop-counter is Disabled in postbuild dataset */ \n");
        }



        my $sensorSplySignal_pa = $currentSet_s->{'rba_IoExtCy327_SignalVltSply'};
        %vltSplySignals_h = GetHashFromKeyedArray($nameDataSets_s, $sensorSplySignal_pa,
                                'rba_IoExtCy327_SignalVltSply', 'rba_IoExtCy327_SignalVltSply__KEY');
        foreach my $vltSply_s (sort(keys(%{vltSplySignals_h})))
        {
          my $evtConnectorName_s = $vltSplySignals_h{$vltSply_s}{'rba_IoExtCy327_ConnectedTo'}{'content'};
          my $signalConnector = GetSensorSupplyConnector($evtConnectorName_s);
            $evtShortName_s = $vltSply_s;
            if($signalConnector == 1)
            {
             $sS1Exist_s = '1';
            }
             if($signalConnector == 2)
            {
                $sS2Exist_s = '1';
            }
            if($signalConnector == 3)
            {
               $sS3Exist_s = '1';
            }
            if(4 == $signalConnector)
            {
              $evtExists_s =1;
            }
        }
        if($sS1Exist_s == '1')
        {
          $codeDeviceLists_s .= sprintf("%10s %20s", "TRUE,","/*Sensor supply 1 enabled*/ \n");
        }
        else
        {
          $codeDeviceLists_s .= sprintf("%10s %20s", "FALSE,","/*Sensor supply 1 disabled*/ \n");
        }

        if($sS2Exist_s == '1')
        {
          $codeDeviceLists_s .= sprintf("%10s %20s", "TRUE,","/*Sensor supply 2 enabled*/ \n");
        }
        else
        {
          $codeDeviceLists_s .= sprintf("%10s %20s", "FALSE,","/*Sensor supply 2 disabled*/ \n");
        }
        if($sS3Exist_s == '1')
        {
          $codeDeviceLists_s .= sprintf("%10s %20s", "TRUE,","/*Sensor supply 3 enabled*/ \n");
        }
        else
        {
          $codeDeviceLists_s .= sprintf("%10s %20s", "FALSE,","/*Sensor supply 3 disabled*/ \n");
        }
        $sS1Exist_s = '0';
        $sS2Exist_s = '0';
        $sS3Exist_s = '0';
        if($evtExists_s == 1)
        {
          if(defined ($currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_Invert'}{'content'}))
          {
             if($currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_Invert'}{'content'} eq 'true')
             {
               $codeDeviceLists_s .= sprintf("%10s %20s", "TRUE,","/*Port pin inversion enabled */ \n");
             }
             else
             {
               $codeDeviceLists_s .= sprintf("%10s %20s", "FALSE,","/*Port pin inversion  disabled*/ \n");
             }
          }
          else
          {
            conf_process::Exit(
             "ERROR ($nameAction_s): The tag rba_IoExtCy327_Invert is not defined please define either
              as TRUE or FALSE inside the configuration!!!!");
          }


        }
        else
        {
          $codeDeviceLists_s .= sprintf("%10s %20s", "FALSE,","/*Port pin inversion  disabled*/ \n");
        }
        if($evtExists_s == 1)
        {
          $codeDeviceLists_s .= sprintf("%10s %20s", 'rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_'.$evtShortName_s.",",
                                "/*McuDio signal ID for contronlling port pin*/\n");
        }
        else
        {
           $codeDeviceLists_s .= sprintf("%10s %20s", " 255,","/*McuDio signal ID for contronlling port pin*/ \n");
        }
        $evtExists_s = 0;
        $cfg_mi_canstbyena_s = $currentSet_s->{rba_IoExtCy327_DeviceSettings}{rba_IoExtCy327_CanStandBy}{content};

        # set NO flag to read the value before write during init ---> used if not replaced before
        if(($cfg_mi_canstbyena_s eq 'NoChangeCanStandBy') || ($cfg_mi_canstbyena_s eq '2'))
        {
           $codeDeviceLists_s .=
                         sprintf("%10s %20s", " TRUE, ","/* TRUE if value from chip must not be initialised  */ \n");
        }
        else
        {
           $codeDeviceLists_s .=
                           sprintf("%10s %20s", " FALSE, ","/* FALSE if value from chip must be initialised  */ \n");
        }
        # To check if enabling the Can wake up is allowed

        if(exists ($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_AllowCanWakupSetting'}{'content'}))
        {
            if($currentSet_s->{'rba_IoExtCy327_DeviceSettings'}{'rba_IoExtCy327_AllowCanWakupSetting'}{'content'}
                                                                                               eq'false')
            {
                $codeDeviceLists_s .= sprintf("%10s %20s", " FALSE ","/*Can Wakup configuration is not allowed */ \n");
            }
            else
            {
                $codeDeviceLists_s .= sprintf("%10s %20s", " TRUE ","/* Can Wakup configuration is allowed */ \n");
            }
        }
        else
        {
          $codeDeviceLists_s .= sprintf("%10s %20s", " TRUE ","/* Can Wakup configuration is allowed */ \n");
        }

        #gpj2kor - stop section

        $codeDeviceLists_s .= "   }\n";
        $codeDeviceLists_s .= "};\n";
        if(0!=$maxNoSignalCfg_s)
        {
         $i = 0;
         $mRlyConfig_s = $currentSet_s->{'rba_IoExtCy327_SignalMrly'};
         $codeDeviceLists_s .= "const rba_IoExtCy327_SignalConfig_tst rba_IoExtCy327".$namePbVariant_s.
                              "_SignalConfig_cast[RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS] = \n";
         $codeDeviceLists_s .= "{\n";
         if(1==$mRlyCfgExist_s)
         {
           if(defined $mRlySignalCfg_ph->{$namePbVariant_s})
           {
             if($signalConfig_ph->{'Maximum_VltSplySignalIDs'} > 0)
            {
              $codeDeviceLists_s .= "    {0},".
                   "               /*Signal ID for $mRlyConfig_s->{'rba_IoExtCy327_SignalMrly__KEY'}{'content'}".
                                   "*/ \n ";
            }
            else
            {
              $codeDeviceLists_s .= "    {0}".
                   "               /*Signal ID for $mRlyConfig_s->{'rba_IoExtCy327_SignalMrly__KEY'}{'content'}".
                                   "*/ \n ";
            }

           }
           else
           {
              if($signalConfig_ph->{'Maximum_VltSplySignalIDs'} > 0)
            {
               $codeDeviceLists_s .= "  {255},".
                   "               /*Signal ID for Main Relay*/ \n ";
            }
            else
            {
               $codeDeviceLists_s .= "    {255}".
                   "               /*Signal ID for Main Relay*/ \n ";
            }

           }

              $i =1;
         }

        my $configSet_pa = $currentSet_s->{'rba_IoExtCy327_SignalVltSply'};
        my %vltSignalCfg_h = GetHashFromKeyedArray($nameDataSets_s, $configSet_pa, 'rba_IoExtCy327_SignalVltSply',
                             'rba_IoExtCy327_SignalVltSply__KEY');
           foreach my $vltSplySignalName_s (sort(keys(%{$signalConfig_ph->{'VltSplySignalIDs'}})))
           {
             my $found = 0;
             foreach my $vltSplySignalIDs_s (sort(keys(%{vltSignalCfg_h})))
             {
               if($vltSplySignalName_s eq $vltSplySignalIDs_s)
               {
                   $sensorSplySignal_s = $vltSignalCfg_h{$vltSplySignalIDs_s}{'rba_IoExtCy327_ConnectedTo'}
                                         {'content'};
                  if(($i < $maxNoSignalCfg_s-1)&&($maxNoSignalCfg_s > 1) )
                  {
                    $signalNo_s  =  GetSensorSupplyConnector($sensorSplySignal_s );
                    $codeDeviceLists_s .="   {".GetSensorSupplyConnector($sensorSplySignal_s )."},".
                   "              /*Signal ID for $vltSplySignalIDs_s*/ \n ";
                  }
                  else
                  {
                    $codeDeviceLists_s .="    {". GetSensorSupplyConnector($sensorSplySignal_s ) . "}".
                   "             /*Signal ID for $vltSplySignalIDs_s*/ \n ";
                  }
                  $found =1;
               }
               else
               {
                 #do nothing
               }
             }
             if($found == 0)
             {
                if(($i < $maxNoSignalCfg_s-1)&&($maxNoSignalCfg_s > 1) )
                 {
                   $codeDeviceLists_s .= "  {255},            /*Signal ID for $vltSplySignalName_s*/\n";
                 }else
                 {
                   $codeDeviceLists_s .= "  {255}            /*Signal ID for $vltSplySignalName_s*/\n";
                 }
             }
             $i++;
           }

           $codeDeviceLists_s .= "}; \n";


        }



        $codeDataSets_s      .= "const ".${mm}."_PbConfig_tst " .${mm}."_PbConfigSet".$namePbVariant_s;
        $codeDataSets_s      .= " = \n";
        #Generate post-build structure of current data set
        $codeDataSets_s .= "    {\n";
        $codeDataSets_s .= sprintf("        &%-50s%40s\n",
                           ${mm}.$namePbVariant_s."_DeviceConfig_cast[0],","// Pointer to device array");
        $codeDataSets_s .= sprintf("        &%-50s%40s\n",
                           ${mm}."_DataSetCmd".$namePbVariant_s."_PbDevice_ct[0],","// Pointer to Postbuild Spi array");
        $codeDataSets_s .= sprintf("        &%-50s%40s\n",
                           ${mm}.$namePbVariant_s."_VarChipInfo_ct[0],","// Pointer to Postbuild Spi array");
        $codeDataSets_s .= sprintf("        &%-50s%40s\n",
                           ${mm}."_DataSetCmd_Device_cast[0],","// Pointer to Postbuild Spi array");
        if(0!=$maxNoSignalCfg_s)
        {
          $codeDataSets_s .= sprintf("        &%-50s%40s\n",
                             ${mm}.$namePbVariant_s."_SignalConfig_cast[0],","// Pointer to Signal array");
        }
        else
        {
          $codeDataSets_s .=sprintf("         %-50s%40s\n", 'NULL_PTR,',
                                    "//No Main Relay, Sensor Supply and EVT signals configured\n");
        }
        if($ecucGeneral_ph->{'General'}{'rba_IoExtCy327_DioApi'} eq '1')
        {
          $codeDataSets_s .= sprintf("        &%-50s%40s\n",
                             ${mm}.$namePbVariant_s."_DioSignalInfoConfig_cast[0]","// Pointer to Signal array");
        }
        else
        {
          $codeDataSets_s .=sprintf("         %-50s%40s\n", 'NULL_PTR',
                           "//No Dio signal configured, STM signals not configured\n");
        }
        $codeDataSets_s .= "    };\n";

        $h_file_s .= "extern const ".${mm}."_PbConfig_tst " .   ${mm}."_PbConfigSet".$namePbVariant_s."; \n";
        # create C-defines for duplicate config-sets for mapping
        if(exists $uniqueList_ph ->{$namePb_s})
        {
           foreach my $currSubSet_s (@{$uniqueList_ph->{$namePb_s}})
           {
              # Create mapping for duplicate config-sets
              $configSetIndexMapping_s .= CreateDefine( $currSubSet_s, $namePb_s  );
              #Marking index mapping found
              $indexMappingFound = 1;
           }
        }

        $configVarDeclare_s .= "extern const rba_IoExtCy327_ConfigType rba_IoExtCy327_ConfigSet".
                $namePbVariant_s.";\n";
        $configVarDefine_s .= "const rba_IoExtCy327_ConfigType rba_IoExtCy327_ConfigSet".$namePbVariant_s." =".
                                   $configSetNo_s.";\n";
        $configSetNo_s = $configSetNo_s + 1;
  }# end of data set loop
   # If no index mapping found
   if( $indexMappingFound == 0 )
   {
     $configSetIndexMapping_s  .= "// --> no duplicate config-sets\n";
   }
    # Finish Data set index list
    $c_file_s .= $codeDeviceLists_s. "\n". $varchipinfo_s. "\n". $codeDataSets_s;

   return($c_file_s,$h_file_s, $configVarDeclare_s, $configVarDefine_s, $configSetIndexMapping_s);
}

#*********************************************************************************************************************
# Initialize the Post build SPI sequence data
#
#
# \param   -
# \return  -
# \retval  -InitPBSpiSequences
#*********************************************************************************************************************
sub InitPBSpiSequences
{
    my $numconf_s     = $_[0];
    my $i = 0;
    my %Cy327SpiPbDeviceData_h;
    for($i=0 ; $i <$numconf_s; $i++ )
   {
        # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiPbDeviceData_h{"PWRSet"}[$i]=
    {    state => "original",
         short => "WP",
         seq   => [{UNLOCK         => 0,   },
                   {WR_STATUS      => 0x00,},
                   {WR_VREG        => 0x00,},
                   {WR_CONF        => 0x00,},
                   {WR_WAK_CAN     => 0x00,},
                   {WR_AB1_LOCK    => 0x00,},
                   {LOCK           => 0,   },
                  ],
    };
    $Cy327SpiPbDeviceData_h{"PWRSetInitReg"}[$i] =
    {    state => "original",
         short => "PSIR",
         seq   => [{UNLOCK         => 0,   },
                   {WR_INIT        => 0x00,},
                   {LOCK           => 0,   },
                  ],
    };
     $Cy327SpiPbDeviceData_h{"STCRegSet"}[$i] =
    {    state => "original",
         short => "SRS",
         seq   => [{UNLOCK         => 0,   },
                   {WR_WAKPIN_INI  => 0x00,},
                   {WR_STC_CON     => 0x00,},
                   {LOCK           => 0,   },
                  ],
    };


        # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiPbDeviceData_h{"TI1Set"}[$i] =
    {    state => "original",
         short => "T1",
           seq   => [ ],
    };

    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiPbDeviceData_h{"TI2Set"}[$i] =
    {    state => "original",
         short => "T2",
       seq   => [],
     };
   }
   return(%Cy327SpiPbDeviceData_h);
}
#*********************************************************************************************************************
# Initialize the SPI sequence data
#
#
# \param   -
# \return  -
# \retval  -
#*********************************************************************************************************************
sub InitSpiSequences
{
    my $numchipsused_s     = $_[0];
	my $rba_IoExtCy327_AllowStcApi_s = $_[1];
    my $rxPinSignalName_s  = $_[2];
    my %Cy327SpiSequenceData_h;

    $Cy327SpiSequenceData_h{"INISet"} =
    {   state => "original",
        short => "IN",
        seq   => [{RD_IDENT       => 0,   },
                  {RD_REV         => 0,   },
                  {RD_STC_CON     => 0,   },  # get powerfail condition,STC Mode
                  {RD_MR          => 0,   },  # clear the scb error
                  {RD_STATUS      => 0,   },  # Read the Status of Mainrelay and PwrSply
                  {RD_INIT        => 0,   },  # Read the Status RSTC
                  {RD_WAK_CAN     => 0,   },  # Read CAN_TOUT
                  {RD_WAKPIN_INI  => 0,   },  # Read the STC mode
                 ],
    };

    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"DIAGet"} =
    {   state => "original",
        short => "DG",
        seq   => [
                  {RD_DIA_Gx_REG  => 0,   },
                  {RD_DIA_Gx_SCG  => 0,   },
                 ],
    };
   # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
 # if rba_IoExtCy327_AllowStcApi is set to false then do not generate STCSet
if(  $rba_IoExtCy327_AllowStcApi_s == 1)
{
    $Cy327SpiSequenceData_h{"STCSet"}  =
    {    state => "original",
         short => "SS",
         seq   => [{UNLOCK   => 0,   },
                   {WR_STC0  => 0x00,},
                   {WR_STC1  => 0x00,},
                   {WR_STC2  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {RD_IDENT  => 0x00,},
                   {LOCK     => 0,   },
                  ],
    };
}
    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"WDAGet"} =
    {    state => "original",
         short => "WA",
         seq   => [{RD_STATUS      => 0,},
                  ],
    };
    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"RdInit"} =
    {    state => "original",
         short => "PM",
         seq   => [{RD_INIT      => 0,},
                  ],
    };
    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"TI0Set"} =
    {    state => "original",
         short => "T0",
       seq   => [{UNLOCK       => 0,   },
                                           # ----   OL/SCG detection
                 {WR_MR0       => 0x01,},  #        set  MR_PU/PD = 01 (prepare OL/SCGdetection)
                 {WR_STATUS_OFF=> 0,   },  #      x switch off NL bit  (deactivate MR)
                 {RD_STATUS    => 0,   },  # off    -> get EIN    bit  (wait 20탎)
                 {RD_MR_OLSCG  => 0,   },  # off    -> get MR_OL/SCG bit
                                           # ----   SCB detection
                 {WR_STATUS_ON => 0,   },  # off  x switch on NL bit   (activate MR)
                 {RD_WAK       => 0,   },  # on     -> get WAK bits    (wait 20탎 )
                 {RD_MR_SCB    => 0,   },  # on     -> get MR_SCB bit  (SCB-Error  )
                 {WR_STATUS_ORI=> 0,   },  # on   x switch NL to original value
                 {WR_MR1       => 0x00,},  #        set  MR_PU/PD = 00

                 {LOCK         => 0,   },
                ],
    };

    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"PWRGet"} =
    {   state => "original",
        short => "RP",
        seq   => [{RD_STATUS      => 0,   },
                  {RD_INIT        => 0,   },
                  {RD_WAK         => 0,   },
                  {RD_WAK_CAN     => 0,   },
                  {RD_REGOV       => 0,   },
                  {RD_CAN_DIAG    => 0,   },
                  {RD_VREG        => 0,   },
                  {RD_CONF        => 0,   },
                  {RD_WAKPIN_INI  => 0,   },
                  {RD_SYSSTAT     => 0,   },
                  {RD_STC_CON     => 0,   },
                  {RD_CUI_ADR     => 0,   },
                  {RD_CUI         => 0,   },
                  {RD_MR          => 0,   },
                  {RD_AB1_LOCK    => 0,   },
                 ],
    };
if($rxPinSignalName_s == 1)
{
	$Cy327SpiSequenceData_h{"CANMODESet"} =
    {   state => "original",
        short => "CM",
       seq   => [{UNLOCK           => 0,      },
                 {WR_WAK_CAN       => 0x10,   },   #   Set CAN mode as Normal
                 {WR_WAK_CAN       => 0,     },   #  Set CAN mode as Standby
                 {LOCK             => 0,      },
                ],
    };
}
 # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    #gpj2kor start section
    $Cy327SpiSequenceData_h{"MRSet"} =
    {    state => "original",
         short => "MR",
       seq   => [{UNLOCK           => 0,      },
                 {WR_FIN_WAK       => 0x10,   },   #   set Fin_wak high to finish wakups, inturn reset R_Set_Mr
                 {RD_IDENT0         => 0,      },   #   Dummy sequence  (wait 20탎)
                 {RD_IDENT1         => 0,      },   #   Dummy sequence  (wait 20탎)
                 {RD_IDENT0         => 0,      },   #   Dummy sequence  (wait 20탎)
                 {WR_STATUS        => 0x40,   },   #   restore Fin_wak & Open Main relay
                 {LOCK             => 0,      },
                ],
    };

        $Cy327SpiSequenceData_h{"PSOFSet"} =
    {    state => "original",
         short => "PSOF",
       seq   => [{UNLOCK            => 0,      },
                 {WR_FIN_WAK        => 0x10,   },   #   set Fin_wak high to finish wakups, inturn reset R_Set_Mr
                 {RD_IDENT0         => 0,      },   #   Dummy sequence  (wait 20탎)
                 {RD_IDENT1         => 0,      },   #   Dummy sequence  (wait 20탎)
                 {RD_IDENT0         => 0,      },   #   Dummy sequence  (wait 20탎)
                 {RD_WAK            => 0,      },   #   Read wakup sources
                 {WR_STATUS        => 0x40,    },   #   restore Fin_wak & Open Main relay
                 {LOCK             => 0,       },
                ],
    };

   # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -

    #gpj2kor stop section

 # if rba_IoExtCy327_AllowStcApi is set to false then do not generate STCGet
if( $rba_IoExtCy327_AllowStcApi_s == 1)
{
   # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"STCGet"} =
    {    state => "original",
         short => "SG",
         seq   => [{RD_STC_TRIG    => 0,   },
                   {RD_STC2        => 0,   },
                   {RD_STC1        => 0,   },
                   {RD_STC0        => 0,   },
                  ],
    };
}

    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"TIMSet"} =
    {   state => "original",
        short => "WT",
        seq   => [{WR_RESP_TIME   => 0,   },
                  {RD_REQUHI      => 0,   },
                  {RD_REQULO      => 0,   },
                  {RD_RESP_TIME   => 0,   },
                 ],
    };
    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"ASWSet"} =
    {   state => "original",
        short => "WR",
        seq   => [{WR_RESP3       => 0,   },
                  {WR_RESP2       => 0,   },
                  {WR_RESP1       => 0,   },
                  {WR_RESP0       => 0,   },
                  {RD_REQUHI      => 0,   },
                  {RD_REQULO      => 0,   },
                  {RD_RESP_TIME   => 0,   },
                 ],
    };
    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"QERGet"} =
    {   state => "original",
        short => "RQ",
        seq   => [{RD_REQUHI      => 0,},
                  {RD_REQULO      => 0,},
                  {RD_RESP_TIME   => 0,},
                 ],
    };
    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"SWRst"} =
    {   state => "original",
        short => "SR",
        seq   => [{UNLOCK       => 0,   },
                  {SW_RST       => 0xA5,},
                  {LOCK         => 0,   },
                 ],
    };
    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"NVRwr"} =
    {   state => "original",
        short => "NW",
        seq   => [{UNLOCK           => 0,  },
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {LOCK             => 0,  },
                 ],
    };

     # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"NVRwr1"} =
    {   state => "original",
        short => "NW1",
        seq   => [{UNLOCK           => 0,  },
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {LOCK             => 0,  },
                 ],
    };
     # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"NVRwr2"} =
    {   state => "original",
        short => "NW2",
        seq   => [{UNLOCK           => 0,  },
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {LOCK             => 0,  },
                 ],
    };
     # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"NVRwr3"} =
    {   state => "original",
        short => "NW3",
       seq   => [{UNLOCK           => 0,  },
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {WR_CUI           => 0x0,},
                  {LOCK             => 0,  },
                 ],
    };
    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"NVRrd"} =
    {   state => "original",
        short => "NR",
        seq   => [{WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                 ],
    };
     # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"NVRrd1"} =
    {   state => "original",
        short => "NR1",
        seq   => [{WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                  {WR_CUI_ADR       => 0x0,},
                  {RD_CUI           => 0x0,},
                 ],
    };

 # if rba_IoExtCy327_AllowStcApi is set to false then do not generate StcConSet
if( $rba_IoExtCy327_AllowStcApi_s == 1)
{
    # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
    $Cy327SpiSequenceData_h{"StcConSet"} =
    {   state => "original",
            short => "SCS",
            seq   => [{UNLOCK         => 0,   },
                      {WR_STC_CON     => 0x00,},
                      {LOCK           => 0,   },
                     ],
    };
}

    if($numchipsused_s == 2)
    {
        $Cy327SpiSequenceData_h{"INISet2"} =
        {   state => "original",
            short => "IN2",
            seq   => [{RD_IDENT       => 0,   },
                      {RD_REV         => 0,   },
                      {RD_STC_CON     => 0,   },  # get powerfail condition
                      {RD_MR          => 0,   },  # clear the scb error
                     ],
        };
        # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
        $Cy327SpiSequenceData_h{"PWRSet2"} =
        {    state => "original",
             short => "WP2",
             seq   => [{UNLOCK         => 0,   },
                       {WR_STATUS      => 0x00,},
                       {WR_INIT        => 0x00,},
                       {WR_VREG        => 0x00 },
                       {WR_CONF        => 0x00 },
                       {WR_WAKPIN_INI  => 0x00,},
                       {WR_WAK_CAN     => 0x00,},
                       {WR_STC_CON     => 0x00,},
                       {LOCK           => 0,   },
                      ],
        };
        # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
        $Cy327SpiSequenceData_h{"DIAGet2"} =
        {   state => "original",
            short => "DG2",
            seq   => [
                      {RD_DIA_Gx_REG  => 0,   },
                      {RD_DIA_Gx_SCG  => 0,   },
                     ],
        };
       # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
        $Cy327SpiSequenceData_h{"PWRGet2"} =
        {   state => "original",
            short => "RP2",
            seq   => [{RD_STATUS      => 0,   },
                      {RD_INIT        => 0,   },
                      {RD_WAK         => 0,   },
                      {RD_WAK_CAN     => 0,   },
                      {RD_REGOV       => 0,   },
                      {RD_CAN_DIAG    => 0,   },
                      {RD_VREG        => 0,   },
                      {RD_CONF        => 0,   },
                      {RD_WAKPIN_INI  => 0,   },
                      {RD_SYSSTAT     => 0,   },
                      {RD_STC_CON     => 0,   },
                      {RD_CUI_ADR     => 0,   },
                      {RD_CUI         => 0,   },
                      {RD_MR          => 0,   },
                     ],
        };
        # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
        $Cy327SpiSequenceData_h{"RdInit2"} =
        {    state => "original",
             short => "PM2",
             seq   => [{RD_INIT      => 0,},
                      ],
        };
        # -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -

    }
    return(%Cy327SpiSequenceData_h);
};

#********************************************************************************************************************
# genrate formated string values are placed on the tabs
#
#
# \param   pointer to tabsliste, value1,value2,....
# \return  string
# \retval  formatierte text zeile
#********************************************************************************************************************
sub line
{

    my $TAB_ptr = shift;          # get first paramter
    my @TAB     = @{$TAB_ptr};
    my @VAL     = @_;             # get other parameters

    my $s       = " " x $TAB[0];

    for my $i(0..scalar $#VAL)
    {
        $s .= $VAL[$i];
        if ($i <  scalar $#VAL)
        {
            $s .= " " x ($TAB[$i+1]-length($s));
        }
    }

    $s .= "\n";

    return ($s);

}

#********************************************************************************************************************
# Break script with bug report
#
#
# \param   Error text
# \return  -
# \retval  -
#********************************************************************************************************************
sub GuruMeditationError
{
    my $errortext     = $_[0];
    conf_process::Exit("# ERROR (CY327)                     \n".
                       "#                                   \n".
                       "# Bug in the Corecfg script!!!      \n".
                       "# $errortext \n"
                      );
}
#--------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the individual ID from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
#
# Example:
# Input:   "rba_IoExtCy327_ConfigSet_XCyl" or rba_IoExtCy327_ConfigSet
# Returns: "XCyl" or""
#--------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
    my $nameAction_s          = $_[0];
    my $postBuildDataSetName  = $_[1];

    # Store supplied information

    my $nameVariant_s;

    if ($postBuildDataSetName =~ /^rba_IoExtCy327_ConfigSet$/)
    {
        $nameVariant_s = "";
    }
    elsif ($postBuildDataSetName =~ /^rba_IoExtCy327_ConfigSet(_.+)$/)
    {
        $nameVariant_s = $1;
    }
    else
    {
        conf_process::Exit("ERROR ($nameAction_s): \"$postBuildDataSetName\" ".
                           "is not a valid post-build configuration name!\n".
                           "Valid names are: rba_IoExtCy327_ConfigSet or rba_IoExtCy327_ConfigSet_<PostbuildName>.");
    }
    # Return the result
    return $nameVariant_s;
}

#--------------------------------------------------------------------------------------------------------------------
# GetSignalNumber: Extracts the Signal number from the received string.
#
# Parameters:
# $_[0]: Name of signal string [IN]
# Example:
# Input:   "Cy327_Mrly_01"
# Returns: "01"
#--------------------------------------------------------------------------------------------------------------------
sub GetSignalNumber()
{
    my $deviceInterface_s = $_[0];
    my $deviceNumber_s;
     $deviceInterface_s=~ /[A-Za-z_]*Mrly\_(\d+)/;


     if((defined $1) && ($1 == 1))
     {
       $deviceNumber_s = $1;
     }
     else
     {
        conf_process::Exit("# ===========================================================\n".
                           "# ERROR: Found invalid Device Interface: $1!                 \n".
                           "# There can be only one Main relay                           \n".
                           "# The Main relay number should be _01                        \n".
                           "# ===========================================================\n");
     }

     if(!($1=~/^\d{2}$/))
     {
         conf_process::Exit("# =========================================================================\n".
                            "# ERROR:  Device Interface format incorrect: $1!                           \n".
                            "# Main relay configuration is incorrect,            \n".
                            "# the configured value must be as e.g 01 but not 1                      \n".
                            "# =========================================================================\n");
     }

    return (chop($deviceNumber_s))
}

#--------------------------------------------------------------------------------------------------------------------
# GetHashFromKeyedArray: Takes an array as supplied by the configuration framework where the corresponding
#                        configuration data is a keyed group with an upper muliplicity greater than one.
#                        From this array, a hash is generated and returned with the keys of this hash being
#                        the contents of the key item.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to an array of keyed group instances [IN]
# $_[2]: Name of the configuration container represented by this array [IN]
# $_[3]: Name of the key item in this array [IN]
#--------------------------------------------------------------------------------------------------------------------
sub GetHashFromKeyedArray
{

  # Store supplied information and declare result hash
  my $nameAction_s  = $_[0];
  my $ecucArray_pa  = $_[1];
  my $nameArray_s   = $_[2];
  my $nameKeyItem_s = $_[3];
  my %result_h;

  # Create a hash from the input array
foreach my $ecucArrayInstance_ph ( @{$ecucArray_pa} )
{
  if ( !exists( $ecucArrayInstance_ph->{$nameKeyItem_s} ) )
  {
    conf_process::Exit("ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not exist!");
  }
  my $ecucKeyItem_ph = $ecucArrayInstance_ph->{$nameKeyItem_s};
  if ( !exists( $ecucKeyItem_ph->{'content'} ) )
  {
    conf_process::Exit(
           "ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not have content data!");
  }
  my $ecucKey_s = $ecucKeyItem_ph->{'content'};
  if ( exists( $result_h{$ecucKey_s} ) )
  {
    conf_process::Exit(
              "ERROR ($nameAction_s): The item \"$ecucKey_s\" is contained more than once inside \"$nameArray_s\"!");
  }
    $result_h{$ecucKey_s} = $ecucArrayInstance_ph;
}
return %result_h;
}

#--------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
# Returns:
# - Hash containing all configured signals
#--------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my $sensorSplySignal_pa ;
  my $postBuildDataSetName_s;
  my $namePb_s;
  my %vltSplySignals_h;
  my $maxNoSignalCfg_s;
  my %signalIDResult_h;
  my %vltSplySignalIds_h;
  my %configResult_h;
  my $mRlySignalPresent_s = '0';
  my @configSignals_a;
  my $i =0;
  my %mRlySiganlIds_h;
  my %configVltSplySignal_h;
  my %vltSply_h ;
  my %evtCfgSignalIds_h;
  my $mainRelayID =    '';
  my $evtSignalCfg_s = '';
  my $evtSignalID_s  = '';
  my %cfgVltSplySignals_h;
  my $value_s  = '';
  my $evtfound = 0;

  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCy327_ConfigSet}})
 {
   $namePb_s = $currentSet_s->{'rba_IoExtCy327_ConfigSet__KEY'}{'content'};
   $postBuildDataSetName_s = GetPostBuildConfigSetID( "rba_IoExtCy327_BuildPostBuildData", $namePb_s);
   $sensorSplySignal_pa = $currentSet_s->{'rba_IoExtCy327_SignalVltSply'};
   %vltSplySignals_h = GetHashFromKeyedArray($nameAction_s, $sensorSplySignal_pa,
                       'rba_IoExtCy327_SignalVltSply', 'rba_IoExtCy327_SignalVltSply__KEY');
   if(defined $currentSet_s ->{'rba_IoExtCy327_SignalMrly'}{'rba_IoExtCy327_SignalMrly__KEY'}{'content'})
   {
      $mRlySignalPresent_s =1;
   }
   my $mainRelayID = $currentSet_s->{'rba_IoExtCy327_SignalMrly'};
   $mRlySiganlIds_h{$postBuildDataSetName_s} = $mainRelayID->{'rba_IoExtCy327_ConnectedTo'}{'content'};
   foreach my $vltSignal_s (sort(keys(%{vltSplySignals_h})))
   {
     if(!exists($configResult_h{$vltSignal_s}))
     {
       $configResult_h{$vltSignal_s} = $vltSplySignals_h{$vltSignal_s};
     }
     #collecting again to check if any duplication in Sensor Supply
     $cfgVltSplySignals_h{$vltSignal_s} = $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_ConnectedTo'}{'content'};
   }
   foreach my $vltSignal_s (sort(keys(%{vltSplySignals_h})))
   {
      $evtSignalCfg_s = $vltSplySignals_h{$vltSignal_s}{'rba_IoExtCy327_ConnectedTo'}{'content'};
      $evtSignalID_s = GetSensorSupplyConnector($evtSignalCfg_s);
      if(4 == $evtSignalID_s)
      {
         $evtCfgSignalIds_h{$postBuildDataSetName_s} = $vltSplySignals_h{$vltSignal_s}
                                                       {'rba_IoExtCy327_ConnectedTo'}{'content'};
         #Update the customer specific name for EVT in order to push to McuDio.
         $evtCfgSignalIds_h{'CustomerSpecificName'}{$postBuildDataSetName_s} = $vltSplySignals_h{$vltSignal_s}
                                                       {'rba_IoExtCy327_CustSpecName'}{'content'};
         $evtCfgSignalIds_h{'shortname'}{$postBuildDataSetName_s} = $vltSignal_s;
         if(defined ($currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_Invert'}{'content'}))
         {
           my $signalInversion_s = $currentSet_s->{'rba_IoExtCy327_Evt'}{'rba_IoExtCy327_Invert'}{'content'};
           if($signalInversion_s  eq  'true')
           {
             $evtCfgSignalIds_h{'InitState'}{$postBuildDataSetName_s} = 'Idle'
           }
           else
           {
             $evtCfgSignalIds_h{'InitState'}{$postBuildDataSetName_s} = 'Active'
           }
         }
         else
         {
            conf_process::Exit(
             "ERROR ($nameAction_s): The tag rba_IoExtCy327_Invert is not defined please define either
              as TRUE or FALSE inside the configuration!!!!");
         }
      }
   }
   #*****************************************************************************
   # Check for the duplication of the Sensor Supply Signals in each configuration
   #*****************************************************************************
   foreach my $key_s(sort(keys(%{cfgVltSplySignals_h}) ))
   {
       $value_s = $cfgVltSplySignals_h{$key_s};
       if (!exists $vltSply_h{$value_s})
       {
          $vltSply_h{$value_s} = $key_s;
       }
       else
       {
         conf_process::Exit(                 "ERROR ($nameAction_s): The item \"$value_s
                 \"is contained more than once inside configuration $postBuildDataSetName_s!");
       }
   }
   %vltSply_h =();
   #******************************************************************************************
   # Check for the duplication of the Sensor Supply Signals short names in each configuration
   #******************************************************************************************
   foreach my $key_s(sort(keys(%{cfgVltSplySignals_h}) ))
   {
     $value_s = $cfgVltSplySignals_h{$key_s};
     if (!exists $vltSply_h{$key_s})
     {
       $vltSply_h{$key_s} = $value_s;
     }
     else
     {
       conf_process::Exit(                 "ERROR ($nameAction_s): The item \"$key_s
                 \"is contained more than once inside configuration $postBuildDataSetName_s!");
     }
   }

    %configVltSplySignal_h = ();
    %vltSply_h =();
    %cfgVltSplySignals_h = ();

 } # End of foreachLoop

  if(1 == $mRlySignalPresent_s)
  {
     $maxNoSignalCfg_s = (keys(%{configResult_h})+1);
  }else
  {
     $maxNoSignalCfg_s = keys(%{configResult_h});
  }
  $signalIDResult_h{'VltSplySignalIDs'}  = \%configResult_h;
  $signalIDResult_h{'Maximum_SignalIDs'} =  $maxNoSignalCfg_s;
  $signalIDResult_h{'Maximum_VltSplySignalIDs'} = keys( %configResult_h);

  return (\%signalIDResult_h,\%mRlySiganlIds_h,\%evtCfgSignalIds_h,$maxNoSignalCfg_s);
}

#--------------------------------------------------------------------------------------------------------------------
# GetSensorSupplyConnector: Gets the Number of Sensor supply connector
#
# Parameters:
# $_[0]: Name of the Sensor Supply signal[IN]
# Example:
# Input:   "Cy327_VltSply_01"
# Returns: "01"
#--------------------------------------------------------------------------------------------------------------------
sub GetSensorSupplyConnector()
{
    my $deviceInterface_s = $_[0];
    my $deviceNumber_s;
    $deviceInterface_s=~ /[A-Za-z_]*VltSply\_(\d+)/;


    if((defined $1) && ($1 > 0) && ($1 <= 4))
    {
      $deviceNumber_s = $1;
    }
    else
    {
     conf_process::Exit("# ===========================================================\n".
                        "# ERROR: Found invalid Device Interface: $1!                 \n".
                        "# There can be only one Main relay                           \n".
                        "# The Sensor supply number should be in range _01 to _04     \n".
                        "# ===========================================================\n");
    }

    if(!($1=~/^\d{2}$/))
    {
       conf_process::Exit("# =========================================================================\n".
                          "# ERROR:  Device Interface format incorrect: $1!                           \n".
                          "# Sensor supply number configuration is incorrect,                          \n".
                          "# the configured value must be as     e.g 01 but not 1                      \n".
                          "# =========================================================================\n");
    }

    return (chop($deviceNumber_s))
}


#--------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#--------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my $errorText_s  = '';
  my %result_h;

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoExtCy327_General'};
  if ( defined($ecucGeneral_ph) )
  {
    # Validate and store the STC api switch
    my $ecucAllowStcApi_ph = $ecucGeneral_ph->{'rba_IoExtCy327_AllowStcApi'};
    if ( defined($ecucAllowStcApi_ph) )
    {
      $result_h{'rba_IoExtCy327_AllowStcApi'} = conf_process::GetBoolean( $ecucAllowStcApi_ph->{'content'} );
    }
    else
    {
      $errorText_s .= "ERROR ($nameAction_s): No development error detection setting found!\n";
    }
    # Validate and store the development error detection switch
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoExtCy327_DevErrorDetect'};
    if ( defined($ecucDevErrorDetect_ph) )
    {
      $result_h{'rba_IoExtCy327_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );
    }
    else
    {
      $errorText_s .= "ERROR ($nameAction_s): No development error detection setting found!\n";
    }
    # Validate and store the main relay and voltage supply diagnosis API switch
    my $ecucDiagPwr_ph = $ecucGeneral_ph->{'rba_IoExtCy327_DiagPwrApi'};
    if ( defined($ecucDiagPwr_ph) )
    {
      $result_h{'rba_IoExtCy327_DiagPwrApi'} = conf_process::GetBoolean( $ecucDiagPwr_ph->{'content'} );
    }
    else
    {
      $errorText_s .= "ERROR ($nameAction_s): No main relay or voltage supply diagnosis API setting found!\n";
    }
    # Validate and store the DIO API switch
    my $ecucDioApi_ph = $ecucGeneral_ph->{'rba_IoExtCy327_DioApi'};
    if ( defined($ecucDioApi_ph) )
    {
      $result_h{'rba_IoExtCy327_DioApi'} = conf_process::GetBoolean( $ecucDioApi_ph->{'content'} );
    }
    else
    {
      $errorText_s .= "ERROR ($nameAction_s): No main relay or voltage supply diagnosis API setting found!\n";
    }
    # Validate and store the Memory interface API switch
    my $ecucMemInterface_ph = $ecucGeneral_ph->{'rba_IoExtCy327_MemApi'};
    if ( defined($ecucMemInterface_ph) )
    {
      $result_h{'rba_IoExtCy327_MemApi'} = conf_process::GetBoolean( $ecucMemInterface_ph->{'content'} );
    }
    else
    {
      $errorText_s .= "ERROR ($nameAction_s): No Memory interface API setting found!\n";
    }
    # Validate and store the version info API switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoExtCy327_VersionInfoApi'};
    if ( defined($ecucVersionInfoApi_ph) )
    {
      $result_h{'rba_IoExtCy327_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );
    }
    else
    {
      $errorText_s .= "ERROR ($nameAction_s): No version info API setting found!\n";
    }
  }
  else
  {
    $errorText_s .= "ERROR ($nameAction_s): No general section found in ECU configuration parameters!\n";
  }
  if ( $errorText_s ne '' )
  {
    conf_process::Exit($errorText_s);
  }
  return \%result_h;
}

#---------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the configuration data and stores it in a more efficient structure
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# Returns:
# - Hash containing all configured signals
# - Hash containing the signal IDs for the DIO signals
#---------------------------------------------------------------------------------------------------------------------
sub GetDioSignalConfig
{
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my $ICCountStore_s = 0;
  my %configDataSets_h;
  my @deviceNumber_a;
  my @wakPinNumber_a;
  my $pinConnection_s = '';
  my $chipConnection_s = '';
  my %dioSignalsInfo_h;
  my %signalConfigInfo_h;
  my %configDioSignalInfo_h;
  my %signalShortName_h;
  my @dioSigCollect_a;
  my @signalConnect_a;
  my $found_s;
  my $idx_s ='';
  my %signalInfoReport_h;
  my $ecucConfig_pa = $ecuc_ph->{'rba_IoExtCy327_ConfigSet'};
  if(!(defined($ecucConfig_pa)))
  {
    conf_process::Exit("ERROR ($nameAction_s): No configuration data set section found in ECU configuration
                        parameters!");
  }
   %configDataSets_h =  GetHashFromKeyedArray($nameAction_s, $ecucConfig_pa,
                                               'rba_IoExtCy327_ConfigSet','rba_IoExtCy327_ConfigSet__KEY');
   $found_s = 0;

   #--------------Sort the Post Build configuration and get proper configSet -------------------------
   foreach my $postBuildConfig_s (sort(keys(%{configDataSets_h})))
   {
        my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $postBuildConfig_s);
        my $dioSignalConfig_pa = $configDataSets_h{$postBuildConfig_s}{'rba_IoExtCy327_SignalDio'};
        my %dioSignalDataSet_h = GetHashFromKeyedArray($nameAction_s, $dioSignalConfig_pa,
                                               'rba_IoExtCy327_SignalDio','rba_IoExtCy327_SignalDio__KEY');
        my $dioSignalInfo_ph;
        #-------------------Check if the Diosignals are configured or not --------------------------
        if(defined($dioSignalConfig_pa))
        {
          $found_s = 1;
          #--------------Sort tne signals  configured ----------------------------------------------
          foreach my $dioSignal_s (sort(keys(%{dioSignalDataSet_h})))
          {
            #---------------------Check if the connector info is received for the signal ---------------------------
               my $dioSignalConnector_s = $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_Connector'}{'content'};
               if(!defined ($dioSignalConnector_s))
               {
                 conf_process::Exit("ERROR ($nameAction_s): signal $dioSignalConnector_s is configured in
                                     $postBuildConfig_s but signal request is not present in
                                     rba_IoSigDio(invalid connector string)");
               }
                #========================================================================================
                # Check if the Output Diagnostic current is defined or not
                #========================================================================================
                if(defined $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_OutDiagCurrent'}{'content'})
                {
                     conf_process::Exit( "ERROR ($nameAction_s):In $dioSignal_s dio signal      \n".
                     "'rba_IoExtCy327_OutDiagCurrent' is defined in $postBuildCfgID_s configuration.    \n".
                     "Cy327  ASIC doesnot support diagnosis. So do not define this tag neither  \n".
                     "as True nor as False keep it undefined.                                          \n");

                }
               #--------------- Collect all the pins configure in the configuration --------------------------------
               @wakPinNumber_a = (@wakPinNumber_a,GetDioPinNumber($dioSignalConnector_s));
               #-------------------Check if the pins configured in input or output ---------------------------------
               my $ecucDirection_s = $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_Direction'}{'content'};
               #----------------Check if the signal is configured as direction changeable --------------------------
               my $ecucDirectionChng_s = $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_DirectionChangeable'}
                                         {'content'};
               if($ecucDirectionChng_s eq '1')
               {
                 conf_process::Exit(   "# ERROR (rba_IoExtCy327_EcucProc.pm)                \n"
                              . "#                                                          \n"
                              . "# In Cy327 device direction of the signals cannot          \n"
                              . "# be changed, so tag'rba_IoExtCy327_DirectionChangeable'   \n"
                              . "# should not be configured as true in                      \n"
                              . "# IoSigDio configuration .                                 \n"
                              . "# Configure the values for this tag as false in            \n"
                              . "# below signal in corresponding configset:                 \n"
                              . "#                                                          \n"
                              . "# Signal : [DIO] " . $dioSignal_s . "                      \n"
                              . "#                                                          \n"
                              . "# currently parsing :                                      \n"
                              . "#  CfgSet    : " . $postBuildCfgID_s . "                   \n");
               }
               #-------------------Check Customer specific name ----------------------------------------------
               my $ecucSignal_CustSpecName_s = undef;
               if(defined $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_CustSpecName'}{'content'} )
               {
                  $ecucSignal_CustSpecName_s= $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_CustSpecName'}
                                              {'content'};
               }
               #------------Check all the optional tags are configured ---------------------------------------
               #---Check if the tag is defined for Init if not then provide Idle as default value---
               my $ecucSignal_InitState_s = CheckOptionalParameter($dioSignalDataSet_h{$dioSignal_s}
                                                                        {'rba_IoExtCy327_InitState'}{'content'});

               if((!defined $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_InitState'}{'content'}))
               {
                   $ecucSignal_InitState_s    =  'Idle';
               }
               #---Check if the tag is defined for Init Strategy if not then provide AnyReset as default value---
			   #---Init Strategy tag need to be processed only for output signals
			   #---Init Strategy tag information will not be processed for Input signals.
               my $ecucSignal_InitStrategy_s = CheckOptionalParameter($dioSignalDataSet_h{$dioSignal_s}
                                                                        {'rba_IoExtCy327_InitStrategy'}{'content'});
               if($ecucSignal_InitStrategy_s eq 'PwrOnReset')
               {
                  conf_process::Exit(   "# ERROR (rba_IoExtCy327_EcucProc.pm)               \n"
                              . "#                                                          \n"
                              . "# Cy327 device does not support PowerOnReset, so tag       \n"
                              . "# 'rba_IoExtCy327_InitStrategy' should not be configured   \n"
                              . "#  other than in AnyReset.                                 \n"
                              . "# Below is the signal in corresponding configset:          \n"
                              . "#                                                          \n"
                              . "# Signal : [DIO] " . $dioSignal_s . "                      \n"
                              . "#                                                          \n"
                              . "# currently parsing :                                      \n"
                              . "#  CfgSet    : " . $postBuildCfgID_s . "                   \n");
               }
               if((!defined $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_InitStrategy'}{'content'}))
               {
                  $ecucSignal_InitStrategy_s    =  'AnyReset';
               }
			   #---OutProtect Strategy tag need to be processed only for output signals
			   #---OutProtect Strategy tag information will not be processed for Input signals.
               #---------Outprotect strategy will be taken into consideration for output signal------------
               my $ecucSignal_OutProtectStrategy_s = undef;
               if( ($ecucDirection_s eq 'Output'))
               {
                   $ecucSignal_OutProtectStrategy_s = CheckOptionalParameter($dioSignalDataSet_h{$dioSignal_s}
                                                                   {'rba_IoExtCy327_OutProtectStrategy'}{'content'});

                   # Make should abort if the OutProtectStrategy tag is configured as CurrentLimit or SwitchOff
                   if (defined $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_OutProtectStrategy'}{'content'})
                   {
                      if(($ecucSignal_OutProtectStrategy_s eq 'SwitchOff')||
                      ($ecucSignal_OutProtectStrategy_s eq 'CurrentLimit'))
                      {
                         conf_process::Exit(   "# ERROR (rba_IoExtCy327_EcucProc.pm)            \n"
                                  . "#                                                          \n"
                                  . "# Cy327 device does not support diagnostics, so tag        \n"
                                  . "# 'rba_IoExtCy327_OutProtectStrategy' should not be        \n"
                                  . "# configured as SwitchOff or CurrentLimit.                 \n"
                                  . "# Configure this tag as NoProtect.                         \n"
                                  . "# configured values for this tag in                        \n"
                                  . "# below signal in corresponding configset:                 \n"
                                  . "#                                                          \n"
                                  . "# Signal : [DIO] " . $dioSignal_s . "                      \n"
                                  . "#                                                          \n"
                                  . "# currently parsing :                                      \n"
                                  . "#  CfgSet    : " . $postBuildCfgID_s . "                   \n");
                     }
                   }
                   else
                   {
                      $ecucSignal_OutProtectStrategy_s = 'NoProtect';
                   }

               }
              #----Diagnosis not supported by Cy327 for Dio hence break build for this task ----------------
              if (defined $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_DiagTestPulseDurActive'}{'content'})
              {
                  conf_process::Exit(   "# ERROR (rba_IoExtCy327_EcucProc.pm)               \n"
                              . "#                                                          \n"
                              . "# Cy327 device does not support diagnostics, so tag        \n"
                              . "# 'rba_IoExtCy327_DiagTestPulseDurActive' should not be    \n"
                              . "# configured in IoSigDio configuration.                    \n"
                              . "# Remove the configured values for this tag in             \n"
                              . "# below signal in corresponding configset:                 \n"
                              . "#                                                          \n"
                              . "# Signal : [DIO] " . $dioSignal_s . "                      \n"
                              . "#                                                          \n"
                              . "# currently parsing :                                      \n"
                              . "#  CfgSet    : " . $postBuildCfgID_s . "                   \n");
              }
              #----Diagnosis not supported by Cy327 for Dio hence break build for this task ----------------
              if (defined $dioSignalDataSet_h{$dioSignal_s}{'rba_IoExtCy327_DiagTestPulseDurIdle'}{'content'})
              {
                 conf_process::Exit(   "# ERROR (rba_IoExtCy327_EcucProc.pm)                \n"
                              . "#                                                          \n"
                              . "# Cy327 device does not support diagnostics, so tag        \n"
                              . "# 'rba_IoExtCy327_DiagTestPulseDurIdle' should not be      \n"
                              . "# configured in IoSigDio configuration.                    \n"
                              . "# Remove the configured values for this tag in             \n"
                              . "# below signal in corresponding configset:                 \n"
                              . "#                                                          \n"
                              . "# Signal : [DIO] " . $dioSignal_s . "                      \n"
                              . "#                                                          \n"
                              . "# currently parsing :                                      \n"
                              . "#  CfgSet    : " . $postBuildCfgID_s . "                   \n");

              }
              #---------------Check the direction for Start and Start Latch---------------------------------
               CheckDioSignalDirection($dioSignalConnector_s, $ecucDirection_s, $postBuildCfgID_s);
               push(@dioSigCollect_a,$dioSignal_s);
               $dioSignalsInfo_h{$dioSignal_s}=
               {
                 'rba_IoExtCy327_Connector'  => $dioSignalConnector_s,
                'rba_IoExtCy327_Direction'  => $ecucDirection_s,
               };
               $configDioSignalInfo_h{$postBuildCfgID_s}{$dioSignal_s} = $dioSignalsInfo_h{$dioSignal_s};
               $dioSignalInfo_ph->{$dioSignal_s} =
               {
                 'rba_IoExtCy327_Connector'            => $dioSignalConnector_s,
                 'rba_IoExtCy327_CustSpecName'         => $ecucSignal_CustSpecName_s,
                 'rba_IoExtCy327_Direction'            => $ecucDirection_s,
                 'rba_IoExtCy327_DirectionChangeable'  => $ecucDirectionChng_s,
                 'rba_IoExtCy327_InitState'            => $ecucSignal_InitState_s,
                 'rba_IoExtCy327_InitStrategy'         => $ecucSignal_InitStrategy_s,
                 'rba_IoExtCy327_OutProtectStrategy'   => $ecucSignal_OutProtectStrategy_s,
               };
            } # End of $dioSignal_s
            #--------Collect signals for checking of duplication of Signal connector --------------------------------
            foreach my $sgnShortName_s (sort(keys(%{dioSignalsInfo_h})))
            {
              @signalConnect_a = (@signalConnect_a, $dioSignalsInfo_h{$sgnShortName_s }{'rba_IoExtCy327_Connector'});
            }
            #----------- Check of duplication of Signal number -------------------------------------------
            for($idx_s = 1; $idx_s < @signalConnect_a ; $idx_s++)
            {
               if($signalConnect_a[@signalConnect_a -1] eq $signalConnect_a[(@signalConnect_a -1)- $idx_s])
                {
                conf_process::Exit("# ================================================================\n".
                                   "# ERROR: Singal connector $signalConnect_a[$idx_s]                \n".
                                   "# duplicated in $postBuildCfgID_s.                                \n".
                                   "# Please check the Signal connector.                              \n".
                                   "# ================================================================\n");
                }

            }
            #---------------Collection of Shortnames for signals ----------------------------------------
            foreach my $sgnShortName_s (sort(@dioSigCollect_a))
            {
              if (!exists( $signalShortName_h{$sgnShortName_s}))
              {
                 my $dioSignalCnctr1_s = $dioSignalDataSet_h{$sgnShortName_s}{'rba_IoExtCy327_Connector'}{'content'};
                 if($dioSignalCnctr1_s =~/CY327_S\_(\d+)/)
                 {
                    $signalShortName_h{$sgnShortName_s} = 0 ;
                 }
                 else
                 {
                    $signalShortName_h{$sgnShortName_s} = 1 ;
                 }
              }

            }
           #---------- Empty all the hashes and array for next loop ---------------
            %dioSignalsInfo_h = ();
           #-----------Check with the Pin number and number of signals configured -----------
            ($pinConnection_s) =  CheckPinNumberandDevNumber(\@wakPinNumber_a);
            @deviceNumber_a = ();
            @wakPinNumber_a = ();
            @signalConnect_a =();
            $signalConfigInfo_h{$postBuildCfgID_s} =
            {
             'Signal_Chip_PinNum' => $pinConnection_s,
             'MaxSgnPinConfigured'=> 1,
            }

        }# End of if(defined($dioSignalConfig_pa))
        else
        {
          #------------------ Generate 0xFF if signal not configured in any of configset-------------
          if($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_DioApi'}{'content'} eq 'true')
          {
             $signalConfigInfo_h{$postBuildCfgID_s} =
               {
                  'Signal_Chip_PinNum' => '0xFF',
                  'MaxSgnPinConfigured'=> 1,
               }
          }
        }
       #---------Collect all the Signal related information in hash for Report generation------------------------
       $signalInfoReport_h{$postBuildCfgID_s} = $dioSignalInfo_ph;
   }# End of $postBuildConfig_s
   #---------Check if the signal is not configured in IoSigDio but Dio Api is true ------------------------------
   if(($found_s == 0) && ($ecuc_ph->{'rba_IoExtCy327_General'}{'rba_IoExtCy327_DioApi'}{'content'} eq 'true'))
   {
     conf_process::Exit("# ================================================================\n".
                        "# ERROR: Signals are not configured in IoSigDio for CY327         \n".
                        "# still rba_IoExtCy327_DioApi  is configured as true.             \n".
                        "# Please set the tag to false.                                    \n".
                        "# ================================================================\n");
   }

   return(\%signalConfigInfo_h,\%configDioSignalInfo_h,\%signalShortName_h,\%signalInfoReport_h);
}


#--------------------------------------------------------------------------------------------------------------------
# GetDioPinNumber: Extracts the Pin number from the received string.
#
# Parameters:
# $_[0]: Name of signal string [IN]
# Example:
# Input:   "Cy327_01_01" or CY327_StartLatch_01_01
# Returns: "01"
#--------------------------------------------------------------------------------------------------------------------
sub GetDioPinNumber
{
    my $deviceInterface_s = $_[0];
    my $pinNumber_s = '';

    if(($deviceInterface_s =~/CY327_S\_(\d+)/) || ($deviceInterface_s =~/CY327_L\_(\d+)/))
    {

        if((defined $1) && (($1 > 0) && ($1 < 4)))
        {
          $pinNumber_s = $1;
        }
        else
        {
           conf_process::Exit("# =========================================================================\n".
                                  "# ERROR: Found invalid Pin Number: $1!                                     \n".
                                  "# Only three WAK PINS are available so the configured value must be within \n".
                                  "# the range 01 to 03.                                                      \n".
                                  "# =========================================================================\n");
        }

        if(!($1=~/^\d{2}$/))
        {
               conf_process::Exit("# =========================================================================\n".
                                  "# ERROR:  Pin Number format in correct: $1!                                \n".
                                  "# WAK PINS configuration is incorrect, the configured value must be as     \n".
                                  "# e.g 01 but not 1                                                       \n".
                                  "# =========================================================================\n");

        }
    }
    else
    {
        conf_process::Exit("# =========================================================================\n".
                           "# ERROR: Found invalid Signal string: $deviceInterface_s!                  \n".
                           "# The signal string must be either CY327_L_d{2} or                         \n".
                           "# CY327_S_d{2}.                                                            \n".
                           "# =========================================================================\n");

    }


    return (chop($pinNumber_s))
}

#--------------------------------------------------------------------------------------------------------------------
# CheckPinNumberandDevNumber: Checks if the signal is configured to same chip number and pin number
#
# Parameters:
# $_[0]: Chip numbers
# $_[1]: Pin numbers
# Example:
# Input:   Array of devices and Array of pin numbers
# Returns: Chip number and pin number
#--------------------------------------------------------------------------------------------------------------------
sub CheckPinNumberandDevNumber
{
  my $pinInfo_pa = $_[0];
  my $pinNo_s = '';

  my @noOfSignal_a = @{$pinInfo_pa};
  my $nosignalConfig_s = @noOfSignal_a ;
  if($nosignalConfig_s ne '2')
  {
     conf_process::Exit(   "# =========================================================================\n".
                           "# ERROR: Numberof signals configure is more than 2 or less than 2          \n".
                           "# Number of signals to be configured  per WAK pin are always two           \n".
                           "# Check the Signals in the configuration.                                  \n".
                           "# No. of signals configured: $nosignalConfig_s                             \n".
                           "# =========================================================================\n");
  }

  if($pinInfo_pa->[0] == $pinInfo_pa->[1])
  {
    $pinNo_s = $pinInfo_pa->[0];
  }
  else
  {
        conf_process::Exit("# =========================================================================\n".
                           "# ERROR: Mismatch in Pin  Number                                           \n".
                           "# The Pin Numbers must be same for both the Signals                        \n".
                           "# Check the Pin number for both the signals they are routed to same pin    \n".
                           "# =========================================================================\n");

  }

  return($pinNo_s);
}


#---------------------------------------------------------------------------------------------------------------------
#Check parameters ()
#
#
#  $_[0]: parameter to be checked
# return: value if parameter defined
#---------------------------------------------------------------------------------------------------------------------
sub CheckOptionalParameter
{
    my $result;
    if (exists($_[0]))
    {
        if (defined($_[0]))
        {
            $result = $_[0];
        }
        else
        {
            $result = '';
        }
    }
    else
    {
        $result = '';
    }
    return ($result)
}

#--------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: General configuration
# $_[1]: Shortname configuration
#---------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
  my $generalSet_s = $_[0];
  my $shortName_s =  $_[1];
  my $configFileContent_s = '';

    my $dioGeneralConfig_s = $generalSet_s->{'General'}{'rba_IoExtCy327_DioApi'};

    if($dioGeneralConfig_s eq '1')
    {
      $configFileContent_s .= "/*=================================DIO MARCOS====================================*/\n";
      $configFileContent_s .= CreateDefine( "RBA_IOEXTCY327_DIO_CFG_API",'STD_ON');
      $configFileContent_s .= CreateDefine( "RBA_IOEXTCY327_MAX_DIO_STM_SIGNAL",'1');

      foreach my $dioSignalConfig_s (sort(keys(%{$shortName_s})))
      {
        my  $ioSignalInterface_s ='rba_IoExtCy327Conf_rba_IoExtCy327_SignalDio_'.$dioSignalConfig_s;
        $configFileContent_s .= CreateDefine( $ioSignalInterface_s,$shortName_s->{$dioSignalConfig_s});
      }

    }
    else
    {
      $configFileContent_s .= "/*=================================DIO MARCOS====================================*/\n";
      $configFileContent_s .= CreateDefine( "RBA_IOEXTCY327_DIO_CFG_API",'STD_OFF');
    }
    return($configFileContent_s);
}

#---------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgH: Generates the post-build time header file
#
# Parameters:
# $_[0]: Configuration set
# $_[1]: General settings
#---------------------------------------------------------------------------------------------------------------------
sub GeneratePbCfgH
{

  my $configSet_s  = $_[0];
  my $generalSet_s = $_[1];
  my $pbConfigHContent_s =  '';

  if($generalSet_s->{'General'}{'rba_IoExtCy327_DioApi'} eq '1')
  {
     $pbConfigHContent_s .= "/******************DIO SIGNAL POST BUILD STRUCTURE DECLARATION*****************/\n";
     foreach my $configSetId_s (sort(keys(%{$configSet_s})))
     {

       $pbConfigHContent_s .= "extern const rba_IoExtCy327_DioSignalInfoConfig_tst\n"." rba_IoExtCy327"
                              .$configSetId_s."_DioSignalInfoConfig_cast[RBA_IOEXTCY327_MAX_DIO_STM_SIGNAL];\n";
    }
  }
  return($pbConfigHContent_s);


}

#---------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgH: Generates the post-build time source file
#
# Parameters:
# $_[0]: Configuration set
# $_[1]: General settings
#---------------------------------------------------------------------------------------------------------------------
sub GeneratePbCfgC
{

  my $configSet_s  = $_[0];
  my $generalSet_s = $_[1];
  my $pbConfigCContent_s =  '';

  if($generalSet_s->{'General'}{'rba_IoExtCy327_DioApi'} eq '1')
  {
     $pbConfigCContent_s .= "/******************DIO SIGNAL POST BUILD STRUCTURE DEFINITION*****************/\n";
     foreach my $configSetId_s (sort(keys(%{$configSet_s})))
     {
        $pbConfigCContent_s .= "const rba_IoExtCy327_DioSignalInfoConfig_tst\n"."rba_IoExtCy327".$configSetId_s.
                              "_DioSignalInfoConfig_cast[RBA_IOEXTCY327_MAX_DIO_STM_SIGNAL] =\n";
        $pbConfigCContent_s .= "{\n";
        $pbConfigCContent_s .= "   {\n";
        if(defined ($configSet_s->{$configSetId_s}{'Signal_Chip_PinNum'}))
        {
          $pbConfigCContent_s .= "      $configSet_s->{$configSetId_s}{'Signal_Chip_PinNum'}\n";
        }
        $pbConfigCContent_s .= "   }\n";
        $pbConfigCContent_s .= "};\n\n";

     }
  }
  return($pbConfigCContent_s);
}

#--------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#--------------------------------------------------------------------------------------------------------------------
sub CreateDefine {
    my $name_s  = shift();
    my $value_s = shift();

    return sprintf( "#define %-70s %s\n", $name_s, $value_s );
}

sub GeneratePbStArr
{
    my $ecuc_ph = $_[0];
    my $configSetNo_s = $_[1];
    my $nameAction_s = "GeneratePbStArr";
    my $strCfgDefine_s;

    #==============================================================================================================
    #Define the Array for all the Config Data type
    #==============================================================================================================
    $strCfgDefine_s .= "const rba_IoExtCy327_PbConfig_tst".
                       "  *const rba_IoExtCy327_PbConfigTable_apst[RBA_IOEXTCY327_CFG_NUM_CONFIGSETS]=\n";
    $strCfgDefine_s .= "{\n";
    my $noConfigSet_s = 1;
    foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCy327_ConfigSet}})
    {

       # get the post build dataset name
       my $namePbVariant_s = GetPostBuildConfigSetID( $nameAction_s
                                                         ,$currentSet_s->{'rba_IoExtCy327_ConfigSet__KEY'}{'content'}
                                                         );

      if($noConfigSet_s < $configSetNo_s )
      {
        $strCfgDefine_s .= "/*******POSTBUILD DataSet for $namePbVariant_s**********/\n";
        $strCfgDefine_s .= "    &rba_IoExtCy327_PbConfigSet".$namePbVariant_s.",\n";
      }
      else
      {
        $strCfgDefine_s .= "/*******POSTBUILD DataSet for $namePbVariant_s**********/\n";
        $strCfgDefine_s .= "    &rba_IoExtCy327_PbConfigSet".$namePbVariant_s."\n";
      }
      $noConfigSet_s++;
    }
    $strCfgDefine_s .= "};\n";  # End of All configSet Array

    return($strCfgDefine_s);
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
#
#  Function  ConvertUniqueCfgSettoHash
#  This function will convert the unique configSet into hash.
#
#
# Parameters:
# $_[0]: keyof the uniqueConfigSet having multiple unique ConfigSets
# $_[1]: Array of unique configSets
#
# return value: shrinked config hash
#
#----------------------------------------------------------------------------------------------------------------------

sub ConvertUniqueCfgSettoHash
{
   my $uniqueConfigSetKey_s = $_[0];
   my $uniqueCfgArr_s       = $_[1];
   my %convertedHash_h ;
   my $configSet_s = GetPostBuildConfigSetID('ConvertUniqueCfgSettoHash', $uniqueConfigSetKey_s);

   $convertedHash_h{$configSet_s} = $uniqueConfigSetKey_s;

   foreach my $cfgSet_s (@{$uniqueCfgArr_s})
   {
       my $configSetId_s = GetPostBuildConfigSetID('ConvertUniqueCfgSettoHash', $cfgSet_s);
       $convertedHash_h{$configSetId_s} = $cfgSet_s;
   }

   return(%convertedHash_h);

}

#--------------------------------------------------------------------------------------------------------------------
# Subroutine to check if the direction of the signal is correct or not
#
# Parameters:
# $_[0]: Connector of Signal
# $_[1]: Direction of the signal
# $_[2]: Configuration set Id.
#--------------------------------------------------------------------------------------------------------------------

sub CheckDioSignalDirection
{
   my $sigConnector_s = $_[0];
   my $sigDirection_s = $_[1];
   my $configSetId_s  = $_[2];

   if(($sigConnector_s =~/CY327_S_(\d{2})/) || ($sigConnector_s =~/CY327_L_(\d{2})/))
   {
        my @array_a = split(/_/, $sigConnector_s);
       if((($array_a[1] eq 'L') && ($sigDirection_s eq 'Input'))||(($array_a[1] eq 'S') &&
           ($sigDirection_s eq 'Output')))
       {
           conf_process::Exit(  "# ERROR (rba_IoExtCy327_EcucProc.pm)                       \n"
                              . "# Current direction for connector $sigConnector_s which is \n"
                              . "# configured as $sigDirection_s is not correct.            \n"
                              . "# IoSigDio configuration:                                  \n"
                              . "# In Cy327 Dio Signals have fixed directions               \n"
                              . "# Start signal CY327_S_XX will have input as direction     \n"
                              . "# Start Latch signal CY327_L_XX will have output direction \n"
                              . "#                                                          \n"
                              . "# Signal : [DIO] " . $sigConnector_s . "                   \n"
                              . "#                                                          \n"
                              . "# Current direction: $sigDirection_s                       \n"
                              . "# currently parsing :                                      \n"
                              . "# CfgSet    : " . $configSetId_s . "                       \n");

       }

   }

}

#---------------------------------------------------------------------------------------------------------------- ---
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#---------------------------------------------------------------------------------------------------------------- ---

{
    1;
}
