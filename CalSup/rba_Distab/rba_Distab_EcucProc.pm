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

package rba_Distab_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

#use constant MAX_NUM_RASTER                => 32;  # max number of ALL used ETK-Raster and of all ETK-Trigger with DistabV13(== 32 at the moment)
use constant MAX_NUM_RASTER                => 24;  # max number of ALL used ETK-Raster and of all ETK-Trigger with DistabV13(== 24 at the moment) due to a IFX Errata
use constant MAX_NUM_MESAUREMENT_RASTER    => 16;  # max number of Rasters, that are used for measurement with INCA
use constant MAX_NUM_BYPASS_RASTER         => 16;  # max number of Rasters, that are used for bypass with Ascet/Intecrio
use constant MAX_NUM_DISTAB17EVT           => 32; # max number of ALL used ETK-Raster and of all ETK-Trigger with DistabV17(== 255 at the moment)
use constant TRACE_TRIGGER_VARIABLE        => 'rba_Distab_TBMTrigger_u32';
use constant TRACE_TRIGGER_ECU_ID          => 128;

my $opt_debug_start = 0;
my $opt_debug_new = 1;
my $opt_debug = 0;


#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{

    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_report_s   = $_[1][6];
    my $path_export_s   = $_[1][10];
    my $path_scripts_s  = $_[2];

    # Get current function name
    my $nameAction_s = (caller(0))[3];
    my $ecucGeneral_ph;

    $ecucGeneral_ph = IniGeneralConfiguration($ecucGeneral_ph);

    # Get the ECUC values for this module
    my $ecuc_ph;
    $ecuc_ph = conf_process::Pop("rba_Distab");

    # Get Configuration of rba_Etks
    GetEtksConfig($ecucGeneral_ph);

    # Check if there is rba_Distab configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        $ecucGeneral_ph = GetGeneralConfigForForward($ecuc_ph, $ecucGeneral_ph);
    }
    else
    {
        conf_process::Exit("No Distab configuration present existing.");
    }

    # Push Enable information to rba_Etks
    my $Distab_EtksEnable_ph = GetEtkEnable($$ecucGeneral_ph{DistabEnable});
    conf_process::Push( 'rba_Distab',
                        ['rba_Etks','rba_Etks_General','EtksEnable'],
                        $Distab_EtksEnable_ph,
                        '/RB/RBA/rba_Etks/EcucModuleDefs'
                      );

    # Push Rasternames of all BypassRaster to rba_Byp
    if( conf_process::IsModuleExistent('rba_Byp') )
    {
        my $HbbRasternames_pa = GetBypHbbRasternames($$ecucGeneral_ph{Rasters});
        my $PushedDistabType = {content => $$ecucGeneral_ph{DistabType}};

        #The following two pushes should be handled by one push due to performance optimization
        conf_process::Push( 'rba_Distab',
                            ['rba_Byp','rba_Byp_80_Pushed','rba_Byp_82_Pushed_DistabType'],
                            $PushedDistabType,
                            '/RB/RBA/rba_Byp/EcucModuleDefs'
                             );

        conf_process::Push( 'rba_Distab',
                            ['rba_Byp','rba_Byp_80_Pushed','rba_Byp_80_Pushed_DistabRastersnames'],
                            $HbbRasternames_pa,
                            '/RB/RBA/rba_Byp/EcucModuleDefs'
                             );

    }
    if( conf_process::IsModuleExistent('rba_Svbb') )
    {
        my $SvbbInfo = GetInfoForSvbb($ecucGeneral_ph);
        conf_process::Push( 'rba_Distab',
                            ['rba_Svbb','rba_Svbb_80_Pushed_Distab'],
                            $SvbbInfo,
                            '/RB/RBA/rba_Svbb/EcucModuleDefs'
                             );
    }

    if ($$ecucGeneral_ph{DistabType} eq 'Distab_V17')
    {

        # Get number of mesurement Raster
        my $ConfiguredRaster =  GetNumEvents($ecucGeneral_ph);
        # Push EDRAM Demand to Memlay

        my $EdRamforDistabV17 = $$ecucGeneral_ph{DistabEvtConfigSize} + $ConfiguredRaster * 4 + 4;
        if ($$ecucGeneral_ph{DistabWriteLoc} eq 'EDRAM')
        {
            # Add Distab output area size only if it is located in EDRAM. Local is used for TBM with Distab support in local Ram
            $EdRamforDistabV17 += $$ecucGeneral_ph{DistabEvtOutputSize}
        }
        # Generate push-content
        my $rba_Memlay_Pushed =
            {
                rba_MemLay__KEY => {content => "rba_MemLay"},
                rba_MemLayConfig =>
                {
                    rba_MemLayConfig__KEY          => {content => "rba_MemLayConfig"},
                    rba_MemLay_EdRam_FixDemand => {content => $EdRamforDistabV17},
                },
            };

            # Push Easyhooks configuration to Memlay
            conf_process::Push(
                    "rba_Distab",
                    ["rba_MemLay"],
                    $rba_Memlay_Pushed,
                    '/RB/RBA/rba_MemLay/EcucModuleDefs'
            );
    }

    # break BCT, if there has been some configuration errors
    if ( $$ecucGeneral_ph{Errors}{NumErrors} > 0 )
    {
        conf_process::Exit(" $$ecucGeneral_ph{Errors}{Text}");
    }


    return;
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
    my $path_report_s   = $_[1][6];
    my $path_export_s   = $_[1][10];
    my $path_scripts_s  = $_[2];

    ###################################################
    # Create Paths to all generated files and inputfiles
    ###################################################
    my $Distab_CfgH_FileName_s    = $path_headers_s. 'rba_Distab_Cfg.h';
    my $Distab_ht_FileName_s      = $path_scripts_s. 'rba_Distab_Cfg.ht';
    my $Distab_CfgC_FileName_s    = $path_csources_s.'rba_Distab_Cfg.c';
    my $Distab_ct_FileName_s      = $path_scripts_s. 'rba_Distab_Cfg.ct';
    my $Distab_export_FileName_s  = $path_export_s.  'rba_Distab_Export.xml';
    my $Distab_xt_FileName_s      = $path_scripts_s. 'rba_Distab_Export.xt';
    my $Distab_report_FileName_s  = $path_report_s.  'rba_Distab_Report.txt';
    my $Distab_rt_FileName_s      = $path_scripts_s. 'rba_Distab_Report.rt';

    # Get current function name
    my $nameAction_s = (caller(0))[3];
    my $ecucGeneral_ph;
    $ecucGeneral_ph = IniGeneralConfiguration($ecucGeneral_ph);

    # Get the ECUC values for this module
    my $ecuc_ph;
    $ecuc_ph = conf_process::Pop("rba_Distab");

    # Get Configuration of rba_Etks
    GetEtksConfig($ecucGeneral_ph);

    # Check if there is rba_Distab configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        $ecucGeneral_ph = GetGeneralConfig($ecuc_ph, $ecucGeneral_ph);

        #Get detailed configuration by evaluating the configured values
        $ecucGeneral_ph = GetDetailedConfig($ecucGeneral_ph);

    }
    else
    {
        conf_process::Exit("No Distab configuration is existing.");
    }

    ###################################################
    # Write the filled out template to the output file
    ###################################################
    conf_process::GenerateFile($Distab_CfgH_FileName_s,   GenerateCfgH( $Distab_ht_FileName_s,   $ecucGeneral_ph ));
    if ($$ecucGeneral_ph{DistabType} eq 'Distab_V13')
    {
        conf_process::GenerateFile($Distab_CfgC_FileName_s,   GenerateCfgCDistabV13( $Distab_ct_FileName_s,   $ecucGeneral_ph ));
    }
    else
    {
        conf_process::GenerateFile($Distab_CfgC_FileName_s,   GenerateCfgCDistabV17( $Distab_ct_FileName_s,   $ecucGeneral_ph ));
    }
    conf_process::GenerateFile($Distab_export_FileName_s, GenerateExport( $Distab_xt_FileName_s, $ecucGeneral_ph ));
    conf_process::GenerateFile($Distab_report_FileName_s, GenerateReport( $Distab_rt_FileName_s, $ecucGeneral_ph));

    debug(\$ecucGeneral_ph,'$ecucGeneral_ph');

    # break BCT, if there has been some configuration errors
    if ( $$ecucGeneral_ph{Errors}{NumErrors} > 0 )
    {
        conf_process::Exit(" $$ecucGeneral_ph{Errors}{Text}");
    }

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneralConfig: Get general configuration of rba_Distab
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> refernece to ECUC-values which wehere provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneralConfig
{
    my ($ecuc_ph, $GeneralConfig_h) = @_;

    ###############################################################
    # Get values from EcuC-Values configuration files
    ###############################################################

    #rba_Distab_DevErrorDetect
    if (conf_process::GetBoolean($$ecuc_ph{rba_Distab_General}{rba_Distab_02_DevErrorDetect}{content}) == 1)
    {
        $$GeneralConfig_h{DevErrorDetect} = 'STD_ON';
    }
    else
    {
        $$GeneralConfig_h{DevErrorDetect} = 'STD_OFF';
    }

    # rba_Distab_VersionInfoApi
    if (conf_process::GetBoolean($$ecuc_ph{rba_Distab_General}{rba_Distab_03_VersionInfoApi}{content}) == 1)
    {
        $$GeneralConfig_h{VersionInfoApi} = 'STD_ON';
    }
    else
    {
        $$GeneralConfig_h{VersionInfoApi} = 'STD_OFF';
    }

    # rba_Distab_09_AsmCopy
    if (exists $$ecuc_ph{rba_Distab_General}{rba_Distab_09_AsmCopy})
    {
        if (conf_process::GetBoolean($$ecuc_ph{rba_Distab_General}{rba_Distab_09_AsmCopy}{content}) == 1)
        {
            $$GeneralConfig_h{AsmCopy} = 'STD_ON';
        }
        else
        {
            $$GeneralConfig_h{AsmCopy} = 'STD_OFF';
        }
    }
    else
    {
        $$GeneralConfig_h{AsmCopy} = 'STD_OFF';
    }

    # rba_Distab_10_TestCompile
    if (exists $$ecuc_ph{rba_Distab_General}{rba_Distab_10_TestCompile})
    {
        if (conf_process::GetBoolean($$ecuc_ph{rba_Distab_General}{rba_Distab_10_TestCompile}{content}) == 1)
        {
            $$GeneralConfig_h{TestCompile} = 'STD_ON';
        }
        else
        {
            $$GeneralConfig_h{TestCompile} = 'STD_OFF';
        }
    }
    else
    {
        $$GeneralConfig_h{TestCompile} = 'STD_OFF';
    }

    # Svbb Enable
    if( conf_process::IsModuleExistent('rba_Svbb') )
    {
        if ( exists $$ecuc_ph{rba_Distab_Pushed}{rba_Distab_11_SvbbEnable}{content})
        {

            if ($$ecuc_ph{rba_Distab_Pushed}{rba_Distab_11_SvbbEnable}{content} eq 'Enable_rba_Svbb')
            {
                $$GeneralConfig_h{SVBB_ENABLE} = 'STD_ON';
            }
            else
            {
                $$GeneralConfig_h{SVBB_ENABLE} = 'STD_OFF';
            }
        }
        else
        {
             $$GeneralConfig_h{SVBB_ENABLE} = 'STD_OFF';
        }
    }
    else
    {
        $$GeneralConfig_h{SVBB_ENABLE} = 'STD_OFF';
    }

    # DistabEnable
    if ($$ecuc_ph{rba_Distab_General}{rba_Distab_01_Enable}{content} eq 'ETKS')
    {
        $$GeneralConfig_h{DistabEnable} = 'ETKS';
    }
    else
    {
        $$GeneralConfig_h{DistabEnable} = 'NO';
    }
    # DistabType
    if (!(exists $$ecuc_ph{rba_Distab_General}{rba_Distab_04_Type}))
    {
        $$GeneralConfig_h{DistabType} = 'Distab_V13';
    }
    else
    {
        if ($$ecuc_ph{rba_Distab_General}{rba_Distab_04_Type}{content} =~ /^Distab_V17|Distab_V13$/)
        {
            $$GeneralConfig_h{DistabType} = $$ecuc_ph{rba_Distab_General}{rba_Distab_04_Type}{content};
        }
        else
        {
            my $ErrorText = '';
            $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
            $ErrorText .= "Only Distab type Distab_V13 and Distab_V17 are valid";
            AddError($ErrorText,  $GeneralConfig_h);
        }
    }

    if ($$GeneralConfig_h{DistabType} eq 'Distab_V17')
    {
        if (exists $$ecuc_ph{rba_Distab_General}{rba_Distab_05_EvtConfigSize})
        {
            $$GeneralConfig_h{DistabEvtConfigSize} = $$ecuc_ph{rba_Distab_General}{rba_Distab_05_EvtConfigSize}{content};
        }
        else
        {
            my $ErrorText = '';
            $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
            $ErrorText .= "Distab_V17 type is configured, size of event config area must be configured";
            AddError($ErrorText,  $GeneralConfig_h);
        }
        if (exists $$ecuc_ph{rba_Distab_General}{rba_Distab_06_EvtOutputSize})
        {
            $$GeneralConfig_h{DistabEvtOutputSize} = $$ecuc_ph{rba_Distab_General}{rba_Distab_06_EvtOutputSize}{content};
        }
        else
        {
            my $ErrorText = '';
            $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
            $ErrorText .= "Distab_V17 type is configured, size of event output area must be configured";
            AddError($ErrorText,  $GeneralConfig_h);
        }

        #   Get global perfomance limits
        if ((exists $$ecuc_ph{rba_Distab_General}{rba_Distab_07_GblLimitsPerfVar}{content}  ||
             exists $$ecuc_ph{rba_Distab_General}{rba_Distab_08_GblLimitsPerfByte}{content} ||
             exists $$ecuc_ph{rba_Distab_General}{rba_Distab_GblLimitsCore})
           )
        {
            if ((exists $$ecuc_ph{rba_Distab_General}{rba_Distab_07_GblLimitsPerfVar}{content}  &&
                 exists $$ecuc_ph{rba_Distab_General}{rba_Distab_08_GblLimitsPerfByte}{content} &&
                 exists $$ecuc_ph{rba_Distab_General}{rba_Distab_GblLimitsCore})
            )
            {
                $$GeneralConfig_h{GblPerfVar}   = $$ecuc_ph{rba_Distab_General}{rba_Distab_07_GblLimitsPerfVar}{content};
                $$GeneralConfig_h{GblPerfBytes} = $$ecuc_ph{rba_Distab_General}{rba_Distab_08_GblLimitsPerfByte}{content};

                foreach my $CoreConfig (@{$$ecuc_ph{rba_Distab_General}{rba_Distab_GblLimitsCore}})
                {
                    my %CorePerf;
                    if(( exists ($$CoreConfig{rba_Distab_GblLimitsCore_01_NumCore}{content})) ||
                       ( exists ($$CoreConfig{rba_Distab_GblLimitsCore_02_Var}{content})) ||
                       ( exists ($$CoreConfig{rba_Distab_GblLimitsCore_03_Byte}{content})))
                    {
                        # For Perfomance limits each of the parameter should be configured
                        if(( exists ($$CoreConfig{rba_Distab_GblLimitsCore_01_NumCore}{content})) &&
                           ( exists ($$CoreConfig{rba_Distab_GblLimitsCore_02_Var}{content})) &&
                           ( exists ($$CoreConfig{rba_Distab_GblLimitsCore_03_Byte}{content})))
                        {
                            # Core number
                            $CorePerf{GblPerfCoreNum} = $$CoreConfig{rba_Distab_GblLimitsCore_01_NumCore}{content};

                            # Variables per second
                            $CorePerf{GblPerfVarCore} = $$CoreConfig{rba_Distab_GblLimitsCore_02_Var}{content};

                            # Bytes per second
                            $CorePerf{GblPerfBytesCore} = $$CoreConfig{rba_Distab_GblLimitsCore_03_Byte}{content};
                        }
                        else
                        {
                            my $ErrorText = '';
                            $ErrorText .= "Not all of the limits are configured for a core!\n";
                            AddError($ErrorText,  $GeneralConfig_h);
                        }
                    }
                    push @{$$GeneralConfig_h{GblPerfCore}}, \%CorePerf;
                }
            }
            else
            {
                my $ErrorText = '';
                $ErrorText .= "Not all of the global performance limits are configured!\n";
                AddError($ErrorText,  $GeneralConfig_h);
            }
        }


    }
    # rba_Distab_10_BypEnable
    # Possible Values: Enable_rba_Byp, Disable_rba_Byp
    if (exists $$ecuc_ph{rba_Distab_Pushed}{rba_Distab_10_BypEnable}{content} )
    {
        if ($$ecuc_ph{rba_Distab_Pushed}{rba_Distab_10_BypEnable}{content} eq 'Enable_rba_Byp')
           {
            $$GeneralConfig_h{DistabHbbEnable} = 'YES';
        }
        else
        {
            $$GeneralConfig_h{DistabHbbEnable} = 'NO';
        }
    }
    else
    {
        $$GeneralConfig_h{DistabHbbEnable} = 'NO';
    }
    #Distab num raster
    $$GeneralConfig_h{DistabMaxEvtRst}    = MAX_NUM_RASTER;

    my $ctA2lRaster = 0;
    #get Configuration of all distab-raster
    foreach my $RasterConfig (@{$$ecuc_ph{rba_Distab_General}{rba_Distab_Raster}})
    {
        my %Raster;
        $ctA2lRaster++;

        # ShortName
        $Raster{ShortName} = $$RasterConfig{rba_Distab_Raster__KEY}{content};

        # Type
        $Raster{Type} = $$RasterConfig{rba_Distab_Raster_02_RasterType}{content};

        # LongName
        $Raster{LongName} = $$RasterConfig{rba_Distab_Raster_03_RasterName}{content};

        if ($$GeneralConfig_h{DistabType} eq 'Distab_V13')
        {
            # MaxNumMeasure
            $Raster{MaxNumMeasure} = $$RasterConfig{rba_Distab_Raster_04_MaxNumMeasure}{content};

            # MaxSizeMeasure
            $Raster{MaxSizeMeasure} = $$RasterConfig{rba_Distab_Raster_05_MaxSizeMeasure}{content};

            # MaxNumStim
            $Raster{MaxNumStim} = $$RasterConfig{rba_Distab_Raster_06_MaxNumStim}{content};

            #MaxSizeStim
            $Raster{MaxSizeStim} = $$RasterConfig{rba_Distab_Raster_07_MaxSizeStim}{content};
        }

        # CseTimeunit
        $Raster{CseTimeunit} = $$RasterConfig{rba_Distab_Raster_08_CseTimeunit}{content};

        # CseTime
        $Raster{CseTime} = $$RasterConfig{rba_Distab_Raster_09_CseTime}{content};

        # MinCycle
        $Raster{MinCycle} = $$RasterConfig{rba_Distab_Raster_10_MinCycleTime}{content};

        # MeasureIniTask
        $Raster{MeasureIniTask} = $$RasterConfig{rba_Distab_Raster_11_MeasureIniTask}{content};

        # InterfaceType
        $Raster{InterfaceType} = $$RasterConfig{rba_Distab_Raster_12_InterfaceType}{content};

        if ($$GeneralConfig_h{DistabType} eq 'Distab_V17')
        {
            # Event DistabV17 perfomance limits
            if(( exists ($$RasterConfig{rba_Distab_Raster_13_PerfLimitsNumCore}{content})) ||
               ( exists ($$RasterConfig{rba_Distab_Raster_14_PerfLimitsVar}{content})) ||
               ( exists ($$RasterConfig{rba_Distab_Raster_15_PerfLimitsByte}{content})))
            {
                # For Perfomance limits each of the parameter should be configured
                if(( exists ($$RasterConfig{rba_Distab_Raster_13_PerfLimitsNumCore}{content})) &&
                   ( exists ($$RasterConfig{rba_Distab_Raster_14_PerfLimitsVar}{content})) &&
                   ( exists ($$RasterConfig{rba_Distab_Raster_15_PerfLimitsByte}{content})))
                {
                    # Core number
                    $Raster{PerfCoreNum} = $$RasterConfig{rba_Distab_Raster_13_PerfLimitsNumCore}{content};

                    # Variables per second
                    $Raster{PerfVar} = $$RasterConfig{rba_Distab_Raster_14_PerfLimitsVar}{content};

                    # Bytes per second
                    $Raster{PerfBytes} = $$RasterConfig{rba_Distab_Raster_15_PerfLimitsByte}{content};
                }
                else
                {
                    my $ErrorText = '';
                    $ErrorText .= "Not all of the Performance limits in event $Raster{ShortName} are configured!";
                    AddError($ErrorText,  $GeneralConfig_h);
                }
            }
            #Add A2l Raster.
            $Raster{a2lRaster} = $ctA2lRaster;
        }

        # Process all Measurement-Raster. Bypass-Rasters are only processed, if Byp is enabled
        if (( $Raster{Type} eq 'MEASUREMENT' ) ||
           (( $Raster{Type} eq 'TBM' ) && ($$GeneralConfig_h{TBMSupport} eq 'STD_ON')) ||
            ( $Raster{Type} eq 'TBM_DISTAB17only' ) ||
           (( $Raster{Type} eq 'BYPASS') && ($$GeneralConfig_h{DistabHbbEnable} eq 'YES') && ($$GeneralConfig_h{DistabType} eq 'Distab_V13' ))
           )
        {
            push @{$$GeneralConfig_h{Rasters}}, \%Raster;
        }

    }

    # Get number of Bypass Raster
    if ( ($$GeneralConfig_h{DistabHbbEnable} eq 'YES') && ($$GeneralConfig_h{DistabType} eq 'Distab_V13' ))
    {
        $$GeneralConfig_h{DistabNumBypassRaster} = GetNumBypassRaster($$GeneralConfig_h{Rasters});
    }

    # Get number of Measurement Raster
    $$GeneralConfig_h{DistabNumEvents} = GetNumEvents($GeneralConfig_h);
    $$GeneralConfig_h{ECU_ID} = TRACE_TRIGGER_ECU_ID;
    return $GeneralConfig_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneralConfigForForward: Get general configuration of rba_Distab called in method forward.
# Use less information then GetGeneralConfig, because of pushing rba_Svbb.
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> refernece to ECUC-values which wehere provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneralConfigForForward
{
    my ($ecuc_ph, $GeneralConfig_h) = @_;

    ###############################################################
    # Get values from EcuC-Values configuration files
    ###############################################################

    # DistabEnable
    if ($$ecuc_ph{rba_Distab_General}{rba_Distab_01_Enable}{content} eq 'ETKS')
    {
        $$GeneralConfig_h{DistabEnable} = 'ETKS';
    }
    else
    {
        $$GeneralConfig_h{DistabEnable} = 'NO';
    }
    # DistabType
    if (!(exists $$ecuc_ph{rba_Distab_General}{rba_Distab_04_Type}))
    {
        $$GeneralConfig_h{DistabType} = 'Distab_V13';
    }
    else
    {
        if ($$ecuc_ph{rba_Distab_General}{rba_Distab_04_Type}{content} =~ /^Distab_V17|Distab_V13$/)
        {
            $$GeneralConfig_h{DistabType} = $$ecuc_ph{rba_Distab_General}{rba_Distab_04_Type}{content};
        }
        else
        {
            my $ErrorText = '';
            $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
            $ErrorText .= "Only Distab type Distab_V13 and Distab_V17 are valid";
            AddError($ErrorText,  $GeneralConfig_h);
        }
    }

    if ($$GeneralConfig_h{DistabType} eq 'Distab_V17')
    {
        if (exists $$ecuc_ph{rba_Distab_General}{rba_Distab_05_EvtConfigSize})
        {
            $$GeneralConfig_h{DistabEvtConfigSize} = $$ecuc_ph{rba_Distab_General}{rba_Distab_05_EvtConfigSize}{content};
        }
        else
        {
            my $ErrorText = '';
            $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
            $ErrorText .= "Distab_V17 type is configured, size of event config area must be configured";
            AddError($ErrorText,  $GeneralConfig_h);
        }
        if (exists $$ecuc_ph{rba_Distab_General}{rba_Distab_06_EvtOutputSize})
        {
            $$GeneralConfig_h{DistabEvtOutputSize} = $$ecuc_ph{rba_Distab_General}{rba_Distab_06_EvtOutputSize}{content};
        }
        else
        {
            my $ErrorText = '';
            $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
            $ErrorText .= "Distab_V17 type is configured, size of event output area must be configured";
            AddError($ErrorText,  $GeneralConfig_h);
        }

    }

    #Distab num raster
    $$GeneralConfig_h{DistabMaxEvtRst}            = MAX_NUM_RASTER;
    #get Configuration of all distab-raster
    foreach my $RasterConfig (@{$$ecuc_ph{rba_Distab_General}{rba_Distab_Raster}})
    {
        my %Raster;

        # ShortName
        $Raster{ShortName} = $$RasterConfig{rba_Distab_Raster__KEY}{content};

        # Type
        $Raster{Type} = $$RasterConfig{rba_Distab_Raster_02_RasterType}{content};

        # LongName
        $Raster{LongName} = $$RasterConfig{rba_Distab_Raster_03_RasterName}{content};

        if ($$GeneralConfig_h{DistabType} eq 'Distab_V13')
        {
            # MaxNumMeasure
            $Raster{MaxNumMeasure} = $$RasterConfig{rba_Distab_Raster_04_MaxNumMeasure}{content};

            # MaxSizeMeasure
            $Raster{MaxSizeMeasure} = $$RasterConfig{rba_Distab_Raster_05_MaxSizeMeasure}{content};

            # MaxNumStim
            $Raster{MaxNumStim} = $$RasterConfig{rba_Distab_Raster_06_MaxNumStim}{content};

            #MaxSizeStim
            $Raster{MaxSizeStim} = $$RasterConfig{rba_Distab_Raster_07_MaxSizeStim}{content};
        }

        # CseTimeunit
        $Raster{CseTimeunit} = $$RasterConfig{rba_Distab_Raster_08_CseTimeunit}{content};

        # CseTime
        $Raster{CseTime} = $$RasterConfig{rba_Distab_Raster_09_CseTime}{content};

        # MinCycle
        $Raster{MinCycle} = $$RasterConfig{rba_Distab_Raster_10_MinCycleTime}{content};

        # MeasureIniTask
        $Raster{MeasureIniTask} = $$RasterConfig{rba_Distab_Raster_11_MeasureIniTask}{content};

        # InterfaceType
        $Raster{InterfaceType} = $$RasterConfig{rba_Distab_Raster_12_InterfaceType}{content};

        # Process all Measurement-Raster and Bypass-Rasters
        push @{$$GeneralConfig_h{Rasters}}, \%Raster;

    }
    # Get number of Bypass Raster
    $$GeneralConfig_h{DistabNumBypassRaster} = GetNumBypassRaster($$GeneralConfig_h{Rasters});

    # Get number of Measurement Raster
    $$GeneralConfig_h{DistabNumEvents} = GetNumEvents($GeneralConfig_h);

    return $GeneralConfig_h;
}


#----------------------------------------------------------------------------------------------------------------------
# GetDetailedConfig: Get detailed configuration of rba_Distab by evaluating the configured values
#
# Parameters: [0]: Output of GetGeneralConfig: this is just a copy from Ecuc-Values to distab internal hash
#
# return:  Reference to detailed configuration, which was processed depending on Ecuc-Values
#----------------------------------------------------------------------------------------------------------------------
sub GetDetailedConfig
{
    my ($DetailedConfig) = @_;

    my $nameAction_s = (caller(0))[3];

    ###############################################################
    # Get configuration values by evaluating the still existing values
    ###############################################################
    $$DetailedConfig{NumRaster} = scalar( @{ $$DetailedConfig{Rasters} } );

    #calculate MinCycleTime for each Raster
    foreach my $Raster (@{$$DetailedConfig{Rasters}})
    {
            # List with valid CSE Timeunits when MinCycle equal auto
            my %AllowedTimeUnits = ( 't_1_usec'   => 1,                # 1µs
                                     't_10_usec'  => 10,               # 10µs
                                     't_100_usec' => 100,              # 100µs
                                     't_1_msec'   => 1000,             # 1ms
                                     't_10_msec'  => 10000,            # 10ms
                                     't_100_msec' => 100000,           # 100ms
                                     't_1_sec'    => 1000000,          # 1s
                                     't_10_sec'   => 10000000,         # 10s
                                     't_1_min'    => 60000000,         # 1min
                                     't_1_hour'   => 3600000000,       # 1hour
                                     't_1_day'    => 24*3600000000,    # 1Day
                                   );
        if (uc($$Raster{MinCycle}) eq 'AUTO')
        {
            #Check, if MinCycleTime can be calculated from CSE-Timeunit
            if (exists($AllowedTimeUnits{$$Raster{CseTimeunit}}))
            {
                # calculate MinCycle to 90% of CSE-Time configuration
                my $time = 0.9 * $$Raster{CseTime} * $AllowedTimeUnits{$$Raster{CseTimeunit}};
                # Round result to 0 digits after decimal point
                $time = sprintf("%.0f", $time);

                $$Raster{MinCycle} = $time;

            }
            else
            {
                my $ErrorText = '';
                $ErrorText .= "ERROR ($nameAction_s):\n";
                $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
                $ErrorText .= "MinCycleTime is set to auto, but it is not possible to calculate this value from CSE-Time and CSE-TimeUnit";
                AddError($ErrorText, $DetailedConfig);
            }
        }
        # calculate raster periode in seconds
        if (exists($AllowedTimeUnits{$$Raster{CseTimeunit}}))
        {
            $$Raster{RasterCycle} = $$Raster{CseTime} * $AllowedTimeUnits{$$Raster{CseTimeunit}} / 1000000;
        }
        elsif (! exists($AllowedTimeUnits{$$Raster{CseTimeunit}}) && uc($$Raster{MinCycle}) ne 'AUTO')
        {
            $$Raster{RasterCycle} = $$Raster{CseTime} * $$Raster{MinCycle} / 1000000;
        }
        else
        {
            my $ErrorText = '';
            $ErrorText .= "ERROR ($nameAction_s):\n";
            $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
            $ErrorText .= "Rastercycle can not be calculated because no CseTime is set to non time synchronous timeunit and MinCycleTime is set to Auto.";
            AddError($ErrorText, $DetailedConfig);
        }
    }

    ####################################################
    # process all Rasters depending on its MinCycleTime
    my $ctRaster       = 0; # counter to set prio and Triggernumber of Raster
    my $ctTraceTrigger = 0; # counter for trace trigger

    $$DetailedConfig{NumMeasurementRaster} = 0;
    $$DetailedConfig{NumBypassRaster}      = 0;

    foreach my $Raster ( sort { $$a{MinCycle} <=> $$b{MinCycle} } (@{$$DetailedConfig{Rasters}}) )
    {
        # List with valid CSE Timeunits when MinCycle equal auto
        my %TimeUnitsInA2l =   ( 't_1_usec'                   => 0,
                                 't_10_usec'                  => 1,
                                 't_100_usec'                 => 2,
                                 't_1_msec'                   => 3,
                                 't_10_msec'                  => 4,
                                 't_100_msec'                 => 5,
                                 't_1_sec'                    => 6,
                                 't_10_sec'                   => 7,
                                 't_1_min'                    => 8,
                                 't_1_hour'                   => 9,
                                 't_1_day'                    => 10,
                                 'Angular_Degrees'          => 100,
                                 'Revolution_360_degrees'   => 101,
                                 'Cycle_720_degrees'        => 102,
                                 'Cylinder_segment'         => 103,
                                 'Event'                    => 998,
                                 'Always_if_there_is_new_value' => 999,
                                 'Non_deterministic'        => 1000,
                               );

        # RasterindexNumber
        $$Raster{IndexNumber}= $ctRaster;

        if ($$DetailedConfig{DistabType} eq 'Distab_V17')
        {
            if ((($$Raster{Type} eq 'MEASUREMENT') || ($$Raster{Type} eq 'TBM')) && ($$DetailedConfig{TBMSupport} eq 'STD_ON'))
            {
                $$Raster{TraceTriggerValue}     = $ctTraceTrigger + 1;
                $ctTraceTrigger++;
            }
            if (($$Raster{Type} eq 'TBM') && ($$DetailedConfig{TBMSupport} eq 'STD_ON'))
            {
                $$Raster{Trigger} = 0;
            }
            else
            {
                # Triggernumber  ==> (1..32) lower number = higher priority
                $$Raster{Trigger} = $$DetailedConfig{DistabMaxEvtRst} - $$DetailedConfig{NumRaster} + $ctRaster + 1;
            }

            $$Raster{IndexNumber} += 1;
            $$Raster{RasterId} = $$Raster{IndexNumber};
            # Prio  ==> (1..32) higher number = higher priority
            $$Raster{Prio} = $$DetailedConfig{NumRaster} - $ctRaster;

        }
        else
        {
            # Triggernumber  ==> (1..32) lower number = higher priority
            $$Raster{Trigger} = $ctRaster;

            # Triggernumber  ==> (1..32) lower number = higher priority
            $$Raster{RasterId} = $$Raster{IndexNumber} + 1;
            # Prio  ==> (1..32) higher number = higher priority
            $$Raster{Prio} = $$DetailedConfig{DistabMaxEvtRst} - $$Raster{IndexNumber};
        }
        $ctRaster++;

        # Measurment ProcName
        $$Raster{MeasurmentProc} = 'rba_Distab_'.$$Raster{ShortName}.'_Proc';

        # RasterindexName
        $$Raster{IndexName} = 'RBA_DISTAB_RASTER_'.uc($$Raster{ShortName});

        # CseTimeunitA2L
        $$Raster{CseTimeunitA2L} = $TimeUnitsInA2l{$$Raster{CseTimeunit}};

        # TableStructName
        $$Raster{TableStructName} = 'rba_Distab_Tab'.$$Raster{ShortName}.'_cst';

        # ChannelStructName
        $$Raster{ChannelStructName} = 'rba_Distab_Chnl'.$$Raster{ShortName}.'_st';

        if (($$Raster{Type} eq 'MEASUREMENT') ||
           (($$Raster{Type} eq 'TBM') && ($$DetailedConfig{TBMSupport} eq 'STD_ON')) ||
           ($$Raster{Type} eq 'TBM_DISTAB17only'))
        {
            $$DetailedConfig{NumMeasurementRaster} ++;
            $$Raster{BypTableStructName} = '0x0';            # BypTableStructName
        }

        if ($$Raster{Type} eq 'BYPASS')
        {
            $$DetailedConfig{NumBypassRaster} ++;
            $$Raster{BypTableStructName} = 'rba_Distab_BypRead'.$$Raster{ShortName}.'_cst'; # BypTableStructName
        }
    }

    $$DetailedConfig{NumTraceTrigger} = $ctTraceTrigger;

    # Check, that Distab is enabled, if Bypass is enabled
    if ( ($$DetailedConfig{DistabEnable} eq 'NO') && ($$DetailedConfig{DistabHbbEnable} eq 'YES') )
    {
        my $ErrorText = '';
        $ErrorText .= "ERROR ($nameAction_s):\n";
        $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
        $ErrorText .= "Distab is disabled while HookBasedBypass via ETK is configured!\nPlease enable Distab or disable rba_BypHbb";
        AddError($ErrorText, $DetailedConfig );
    }

    # Verify Distab Configuration, if rba_distab is enabled
    if ($$DetailedConfig{DistabEnable} ne 'NO')
    {
        # Check, that at least one Raster is configured, if Distab is enabled
        if ($$DetailedConfig{NumRaster} < 1)
        {
            my $ErrorText = '';
            $ErrorText .= "ERROR ($nameAction_s):\n";
            $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
            $ErrorText .= "At least one Distab or Bypass Raster must be configured, if Distab is enabled";
            AddError($ErrorText, $DetailedConfig );
        }

        if ($$DetailedConfig{DistabType} eq 'Distab_V13')
        {
            # Check, that not more than 16 Measaurement Rasters are configured
            if ($$DetailedConfig{NumMeasurementRaster} > MAX_NUM_MESAUREMENT_RASTER)
            {
                my $ErrorText = '';
                $ErrorText .= "ERROR ($nameAction_s):\n";
                $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
                $ErrorText .= "It is not allowed to configure more than ".MAX_NUM_MESAUREMENT_RASTER." Rasters for measurement.";
                AddError($ErrorText, $DetailedConfig );
            }

            #Check, that not more than 32 (Distab_V13) Rasters are configured
            if ($$DetailedConfig{NumRaster} > $$DetailedConfig{DistabMaxEvtRst} )
            {
                my $ErrorText = '';
                $ErrorText .= "ERROR ($nameAction_s):\n";
                $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
                $ErrorText .= "It is not allowed to configure more than ".$$DetailedConfig{DistabMaxEvtRst}." Rasters.";
                AddError($ErrorText, $DetailedConfig );
            }

            #Verify Distab Configuration, if rba_distab and rba_BypHbb is enabled
            if ($$DetailedConfig{DistabHbbEnable} eq 'YES')
            {
                #Check, that at least one Bypass Raster is configured, if Bypass is enabled
                if  ($$DetailedConfig{NumBypassRaster} < 1)
                {
                    my $ErrorText = '';
                    $ErrorText .= "ERROR ($nameAction_s):\n";
                    $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
                    $ErrorText .= "At least one Bypass Raster must be configured, if Bypass and Distab is enabled";
                    AddError($ErrorText, $DetailedConfig );
                }

                #Check, that not more than 16 Bypass Rasters are configured
                if ($$DetailedConfig{NumBypassRaster} > MAX_NUM_BYPASS_RASTER)
                {
                    my $ErrorText = '';
                    $ErrorText .= "ERROR ($nameAction_s):\n";
                    $ErrorText .= "Error in rba_Distab_EcucValues.axml:\n";
                    $ErrorText .= "It is not allowed to configure more than ".MAX_NUM_BYPASS_RASTER." Rasters for bypass.";
                    AddError($ErrorText, $DetailedConfig );
                }
            }
        }

        #########################################################
        # Get Cpu-Type. This is used for generation of A2L-file #
        #########################################################
        my %CpuString_h = (
            ### IFX
            MCU_RB_IFX_UC1_DEV2_ALL     => [ {CpuType => 'TC26xED_A',},
                                             {EtkId   => '162',},
                                             {EtkSubId=> '0',},
                                             {HardwAdvId   => '0',},
                                             {TriggerInterface   => 'reg',},
                                             {PullCalWakeup   => '0',},
                                             {WatchdogDisable   => '1',},
                                             {RegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {Startup   => 'reg',},
                                             {StartupTimeout   => '-1',},
                                             {DebArb   => '1',},
                                             {WatchdogPolarity => '1',},

                                             {DapClockSpeed   => '100',},
                                             {DapBlock   => '1',},
                                             {Dap2Pin   => '0',},
                                           ],

            MCU_RB_IFX_UC1_DEV3_ALL     => [ {CpuType => 'TC27xED_B',},
                                             {EtkId   => '162',},
                                             {EtkSubId=> '0',},
                                             {HardwAdvId   => '0',},
                                             {TriggerInterface   => 'reg',},
                                             {PullCalWakeup   => '0',},
                                             {WatchdogDisable   => '1',},
                                             {RegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {Startup   => 'reg',},
                                             {StartupTimeout   => '-1',},
                                             {DebArb   => '1',},
                                             {WatchdogPolarity => '1',},

                                             {DapClockSpeed   => '100',},
                                             {DapBlock   => '1',},
                                             {Dap2Pin   => '0',},
                                           ],

            MCU_RB_IFX_UC1_DEV4_ALL     => [ {CpuType => 'TC29xED_A',},
                                             {EtkId   => '162',},
                                             {EtkSubId=> '0',},
                                             {HardwAdvId   => '0',},
                                             {TriggerInterface   => 'reg',},
                                             {PullCalWakeup   => '0',},
                                             {WatchdogDisable   => '1',},
                                             {RegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {Startup   => 'reg',},
                                             {StartupTimeout   => '-1',},
                                             {DebArb   => '1',},
                                             {WatchdogPolarity => '1',},

                                             {DapClockSpeed   => '100',},
                                             {DapBlock   => '1',},
                                             {Dap2Pin   => '0',},
                                           ],

            # JDP
            MCU_RB_JDP_UC1_DEV2_ALL     => [ {CpuType => 'MPC5744KED_A',},
                                             {EtkId   => '164',},
                                             {EtkSubId=> '0',},
                                             {HardwAdvId   => '0',},
                                             {TriggerInterface   => 'reg',},
                                             {PullCalWakeup   => '0',},
                                             {WatchdogDisable   => '1',},
                                             {RegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {Startup   => 'reg',},
                                             {StartupTimeout   => '-1',},
                                             {DebArb   => '1',},
                                             {WatchdogPolarity => '1',},

                                             {JtagClockSpeed   => '50',},
                                             {JtagStart   => '1',},
                                           ],

            MCU_RB_JDP_UC1_DEV3_ALL     => [ {CpuType => 'MPC5746MED_A',},
                                             {EtkId   => '164',},
                                             {EtkSubId=> '0',},
                                             {HardwAdvId   => '0',},
                                             {TriggerInterface   => 'reg',},
                                             {PullCalWakeup   => '0',},
                                             {WatchdogDisable   => '1',},
                                             {RegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {Startup   => 'reg',},
                                             {StartupTimeout   => '-1',},
                                             {DebArb   => '1',},
                                             {WatchdogPolarity => '1',},

                                             {JtagClockSpeed   => '50',},
                                             {JtagStart   => '1',},
                                           ],

            MCU_RB_JDP_UC1_DEV4_ALL     => [ {CpuType => 'MPC5777MED_A',},
                                             {EtkId   => '164',},
                                             {EtkSubId=> '0',},
                                             {HardwAdvId   => '0',},
                                             {TriggerInterface   => 'reg',},
                                             {PullCalWakeup   => '0',},
                                             {WatchdogDisable   => '1',},
                                             {RegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {Startup   => 'reg',},
                                             {StartupTimeout   => '-1',},
                                             {DebArb   => '1',},
                                             {WatchdogPolarity => '1',},

                                             {JtagClockSpeed   => '50',},
                                             {JtagStart   => '1',},
                                           ],
            # ST
            MCU_RB_ST_UC1_DEV3PLUS_ALL  => [ {CpuType => 'EMU58NE84_A',},
                                             {EtkId   => '164',},
                                             {EtkSubId=> '0',},
                                             {HardwAdvId   => '0',},
                                             {TriggerInterface   => 'reg',},
                                             {PullCalWakeup   => '0',},
                                             {WatchdogDisable   => '1',},
                                             {RegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {Startup   => 'reg',},
                                             {StartupTimeout   => '-1',},
                                             {DebArb   => '1',},
                                             {WatchdogPolarity => '1',},

                                             {JtagClockSpeed   => '50',},
                                             {JtagStart   => '1',},
                                           ],
        );

        my %XetkCpuString_h = (

            ### IFX
            MCU_RB_IFX_UC1_DEV2_ALL     => [ {CpuType => 'TC26xED',},
                                             {BaseId   => '11',},
                                             {Extension=> '1',},
                                             {DapClockSpeed   => '100',},
                                             {DapBlock   => '1',},
                                             {Dap2Pin   => '0',},
                                             {EcuWatchdogControlDisabled   => '1',},
                                             {EcuWatchdogEnabled => '1',},
                                             {EcuWatchdogPolarity => '1',},
                                             {HandshakeTimeout   => '-1',},
                                             {EcuTrigRegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {TriggerInterface   => 'reg',}
                                           ],

            MCU_RB_IFX_UC1_DEV3_ALL     => [ {CpuType => 'TC27xED_B',},
                                             {BaseId   => '11',},
                                             {Extension=> '1',},
                                             {DapClockSpeed   => '100',},
                                             {DapBlock   => '1',},
                                             {Dap2Pin   => '0',},
                                             {EcuWatchdogControlDisabled   => '1',},
                                             {EcuWatchdogEnabled => '1',},
                                             {EcuWatchdogPolarity => '1',},
                                             {HandshakeTimeout   => '-1',},
                                             {EcuTrigRegPollRate   => '10',}, # Polling rate 10 for GS-EH
                                             {PowerFailDetection   => 'SBRAM',},
                                             {TriggerInterface   => 'reg',}
                                           ],

            MCU_RB_IFX_UC1_DEV4_ALL     => [ {CpuType => 'TC29xED',},
                                             {BaseId   => '11',},
                                             {Extension=> '1',},
                                             {DapClockSpeed   => '100',},
                                             {DapBlock   => '1',},
                                             {Dap2Pin   => '0',},
                                             {EcuWatchdogControlDisabled   => '1',},
                                             {EcuWatchdogEnabled => '1',},
                                             {EcuWatchdogPolarity => '1',},
                                             {HandshakeTimeout   => '-1',},
                                             {EcuTrigRegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {TriggerInterface   => 'reg',}
                                           ],

            # JDP
            MCU_RB_JDP_UC1_DEV2_ALL     => [ {CpuType => 'MPC5744KED_Rev1',},
                                             {BaseId   => '13',},
                                             {Extension=> '1',},
                                             {JtagClockSpeed   => '50',},
                                             {EcuWatchdogControlDisabled   => '1',},
                                             {EcuWatchdogEnabled => '1',},
                                             {EcuWatchdogPolarity => '1',},
                                             {HandshakeTimeout   => '-1',},
                                             {EcuTrigRegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {TriggerInterface   => 'reg',}
                                           ],
            MCU_RB_JDP_UC1_DEV3_ALL     => [ {CpuType => 'MPC5746MED_Rev1',},
                                             {BaseId   => '13',},
                                             {Extension=> '1',},
                                             {JtagClockSpeed   => '50',},
                                             {EcuWatchdogControlDisabled   => '1',},
                                             {EcuWatchdogEnabled => '1',},
                                             {EcuWatchdogPolarity => '1',},
                                             {HandshakeTimeout   => '-1',},
                                             {EcuTrigRegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {TriggerInterface   => 'reg',}
                                           ],

            MCU_RB_JDP_UC1_DEV4_ALL     => [ {CpuType => 'MPC5777MED_Rev1',},
                                             {BaseId   => '13',},
                                             {Extension=> '1',},
                                             {JtagClockSpeed   => '50',},
                                             {EcuWatchdogControlDisabled   => '1',},
                                             {EcuWatchdogEnabled => '1',},
                                             {EcuWatchdogPolarity => '1',},
                                             {HandshakeTimeout   => '-1',},
                                             {EcuTrigRegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {TriggerInterface   => 'reg',}
                                           ],
            # ST
            MCU_RB_ST_UC1_DEV3PLUS_ALL  => [ {CpuType => 'EMU58NE84_A',},
                                             {BaseId   => '13',},
                                             {Extension=> '1',},
                                             {JtagClockSpeed   => '50',},
                                             {EcuWatchdogControlDisabled   => '1',},
                                             {EcuWatchdogEnabled => '1',},
                                             {EcuWatchdogPolarity => '1',},
                                             {HandshakeTimeout   => '-1',},
                                             {EcuTrigRegPollRate   => '50',},
                                             {PowerFailDetection   => 'SBRAM',},
                                             {TriggerInterface   => 'reg',}
                                           ],
        );
        #FETK-S/T
        my %FetkCpuString_h = (

            ### IFX
            MCU_RB_IFX_UC1_DEV2_ALL     => [ {CpuType => 'TC26xED_A',},
                                             {BaseId   => '3',},
                                             {Extension=> '0',},
                                             {DapClockSpeed   => '100',},
                                             {DapBlock   => '1',},
                                             {Dap2Pin   => '0',},
                                             {WatchdogControlDisabled   => '1',},
                                             #{WatchdogDisable => '0',},          #Default in INCA
                                             #{WatchdogPolarity => '1',},         #Default in INCA
                                             #{PullCalWakeup => '1',},            #Default in INCA
                                             #{StartupTimeout => '1',},           #Default in INCA
                                             #{RegPollRate   => '50',},           #Default in INCA
                                             #{PowerFailDetection   => 'SBRAM',}, #Default in INCA
                                             #{DaqOverloadPolicy   => 'STOP',},   #Default in INCA
                                           ],

            MCU_RB_IFX_UC1_DEV3_ALL     => [ {CpuType => 'TC27xED_B',},
                                             {BaseId   => '3',},
                                             {Extension=> '0',},
                                             {DapClockSpeed   => '100',},
                                             {DapBlock   => '1',},
                                             {Dap2Pin   => '0',},
                                             {WatchdogControlDisabled   => '1',},
                                             #{WatchdogDisable => '0',},          #Default in INCA
                                             #{WatchdogPolarity => '1',},         #Default in INCA
                                             #{PullCalWakeup => '1',},            #Default in INCA
                                             #{StartupTimeout => '1',},           #Default in INCA
                                             #{RegPollRate   => '50',},           #Default in INCA
                                             #{PowerFailDetection   => 'SBRAM',}, #Default in INCA
                                             #{DaqOverloadPolicy   => 'STOP',},   #Default in INCA
                                           ],

            MCU_RB_IFX_UC1_DEV4_ALL     => [ {CpuType => 'TC29xED_A',},
                                             {BaseId   => '3',},
                                             {Extension=> '0',},
                                             {DapClockSpeed   => '100',},
                                             {DapBlock   => '1',},
                                             {Dap2Pin   => '0',},
                                             {WatchdogControlDisabled   => '1',},
                                             #{WatchdogDisable => '0',},          #Default in INCA
                                             #{WatchdogPolarity => '1',},         #Default in INCA
                                             #{PullCalWakeup => '1',},            #Default in INCA
                                             #{StartupTimeout => '1',},           #Default in INCA
                                             #{RegPollRate   => '50',},           #Default in INCA
                                             #{PowerFailDetection   => 'SBRAM',}, #Default in INCA
                                             #{DaqOverloadPolicy   => 'STOP',},   #Default in INCA
                                           ],

            # JDP
            MCU_RB_JDP_UC1_DEV2_ALL     => [ {CpuType => 'MPC5744KED_A',},
                                             {BaseId   => '4',},
                                             {Extension=> '0',},
                                             {JtagClockSpeed   => '50',},
                                             {WatchdogControlDisabled   => '1',},
                                             #{WatchdogDisable => '0',},          #Default in INCA
                                             #{WatchdogPolarity => '1',},         #Default in INCA
                                             #{PullCalWakeup => '1',},            #Default in INCA
                                             #{StartupTimeout => '1',},           #Default in INCA
                                             #{RegPollRate   => '50',},           #Default in INCA
                                             #{PowerFailDetection   => 'SBRAM',}, #Default in INCA
                                             #{DaqOverloadPolicy   => 'STOP',},   #Default in INCA
                                             #{InterfaceType   => 'JTAG',},       #Default in INCA, changed by AGI to LFAST
                                             #{LFASTDataRate   => '320',},        #Default in INCA, add by AGI if LFAST
                                             #{LFASTReferenceClock => '10',},     #Default in INCA, add by AGI if LFAST

                                           ],
            MCU_RB_JDP_UC1_DEV3_ALL     => [ {CpuType => 'MPC5746MED_A',},
                                             {BaseId   => '4',},
                                             {Extension=> '0',},
                                             {JtagClockSpeed   => '50',},
                                             {WatchdogControlDisabled   => '1',},
                                             #{WatchdogDisable => '0',},          #Default in INCA
                                             #{WatchdogPolarity => '1',},         #Default in INCA
                                             #{PullCalWakeup => '1',},            #Default in INCA
                                             #{StartupTimeout => '1',},           #Default in INCA
                                             #{RegPollRate   => '50',},           #Default in INCA
                                             #{PowerFailDetection   => 'SBRAM',}, #Default in INCA
                                             #{DaqOverloadPolicy   => 'STOP',},   #Default in INCA
                                             #{InterfaceType   => 'JTAG',},       #Default in INCA, changed by AGI to LFAST
                                             #{LFASTDataRate   => '320',},        #Default in INCA, add by AGI if LFAST
                                             #{LFASTReferenceClock => '10',},     #Default in INCA, add by AGI if LFAST
                                           ],

            MCU_RB_JDP_UC1_DEV4_ALL     => [ {CpuType => 'MPC5777MED_A',},
                                             {BaseId   => '4',},
                                             {Extension=> '0',},
                                             {JtagClockSpeed   => '50',},
                                             {WatchdogControlDisabled   => '1',},
                                             #{WatchdogDisable => '0',},          #Default in INCA
                                             #{WatchdogPolarity => '1',},         #Default in INCA
                                             #{PullCalWakeup => '1',},            #Default in INCA
                                             #{StartupTimeout => '1',},           #Default in INCA
                                             #{RegPollRate   => '50',},           #Default in INCA
                                             #{PowerFailDetection   => 'SBRAM',}, #Default in INCA
                                             #{DaqOverloadPolicy   => 'STOP',},   #Default in INCA
                                             #{InterfaceType   => 'JTAG',},       #Default in INCA, changed by AGI to LFAST
                                             #{LFASTDataRate   => '320',},        #Default in INCA, add by AGI if LFAST
                                             #{LFASTReferenceClock => '10',},     #Default in INCA, add by AGI if LFAST
                                           ],
            # ST
            MCU_RB_ST_UC1_DEV3PLUS_ALL  => [ {CpuType => 'EMU58NE84_A',},
                                             {BaseId   => '4',},
                                             {Extension=> '0',},
                                             {JtagClockSpeed   => '50',},
                                             {WatchdogControlDisabled   => '1',},
                                             #{WatchdogDisable => '0',},          #Default in INCA
                                             #{WatchdogPolarity => '1',},         #Default in INCA
                                             #{PullCalWakeup => '1',},            #Default in INCA
                                             #{StartupTimeout => '1',},           #Default in INCA
                                             #{RegPollRate   => '50',},           #Default in INCA
                                             #{PowerFailDetection   => 'SBRAM',}, #Default in INCA
                                             #{DaqOverloadPolicy   => 'STOP',},   #Default in INCA
                                             #{InterfaceType   => 'JTAG',},       #Default in INCA, changed by AGI to LFAST
                                             #{LFASTDataRate   => '320',},        #Default in INCA, add by AGI if LFAST
                                             #{LFASTReferenceClock => '10',},     #Default in INCA, add by AGI if LFAST
                                           ],
        );
        #todo FETK-T ?

        my %ByteOrder = (
            ### JDP
            MCU_RB_JDP_UC1_DEV2_ALL     => 1, # "BYTE_ORDER_MSB_FIRST" = 1
            MCU_RB_JDP_UC1_DEV3_ALL     => 1, # "BYTE_ORDER_MSB_FIRST" = 1
            MCU_RB_JDP_UC1_DEV4_ALL     => 1, # "BYTE_ORDER_MSB_FIRST" = 1
            ### ST
            MCU_RB_ST_UC1_DEV3PLUS_ALL  => 1, # "BYTE_ORDER_MSB_FIRST" = 1
            ### IFX
            MCU_RB_IFX_UC1_DEV2_ALL     => 2, # "BYTE_ORDER_MSB_LAST" = 2
            MCU_RB_IFX_UC1_DEV3_ALL     => 2, # "BYTE_ORDER_MSB_LAST" = 2
            MCU_RB_IFX_UC1_DEV4_ALL     => 2, # "BYTE_ORDER_MSB_LAST" = 2
        );
        my %CpuFrequncy = (
            ### JDP
            MCU_RB_JDP_UC1_DEV2_ALL     => 160000000, # 160Mhz
            MCU_RB_JDP_UC1_DEV3_ALL     => 200000000, # 200Mhz
            MCU_RB_JDP_UC1_DEV4_ALL     => 200000000, # 200Mhz
            ### ST
            MCU_RB_ST_UC1_DEV3PLUS_ALL  => 200000000, # 200Mhz
            ### IFX
            MCU_RB_IFX_UC1_DEV2_ALL     => 200000000, # 200Mhz
            MCU_RB_IFX_UC1_DEV3_ALL     => 200000000, # 200Mhz
            MCU_RB_IFX_UC1_DEV4_ALL     => 200000000, # 200Mhz
        );
        # Get configured machine Type from MCU-modul
        my $xMcu_ph          = conf_process::Pop("Mcu");
        my $MachineType_s    = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};
        my $MachineTypeDev_s = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineDev}{content};

        # Save machine-type for report
        $$DetailedConfig{MachineType}     = $MachineType_s;
        $$DetailedConfig{MachineTypeDev}  = $MachineTypeDev_s;

        if (defined $CpuString_h{$MachineTypeDev_s})
        {
            # Save string for A2L-file according to configured machine-type
            $$DetailedConfig{DeviceParams}  = $CpuString_h{$MachineTypeDev_s};
            $$DetailedConfig{XetkDeviceParams}  = $XetkCpuString_h{$MachineTypeDev_s};
            $$DetailedConfig{FetkDeviceParams}  = $FetkCpuString_h{$MachineTypeDev_s};
            $$DetailedConfig{ByteOrder}     = $ByteOrder{$MachineTypeDev_s};
            $$DetailedConfig{CPU0Frequency} = $CpuFrequncy{$MachineTypeDev_s};
        }
        else
        {
            # machine-type is not supported by rba_Distab
            my $ErrorText = '';
            $ErrorText .= "ERROR ($nameAction_s):\n";
            $ErrorText .= "rba_Distab is not supported for Cpu-Type: $MachineType_s\n";
            $ErrorText .= "Please disable Distab in rba_Distab_EcucValues.arxml\n";
            AddError($ErrorText, $DetailedConfig );
        }
    }

    return $DetailedConfig;
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    my ($ht_FileName_s, $ecucGeneral_ph, ) = @_;

    my $CfgH_s                 = ''; # return value

    my $DefinesAlways_s        = ''; # generated defines, that are always visible
    my $DefinesIfEnabled_s     = ''; # generated defines are only visible, if distab is enabled
    my $FunctionPrototypes_s   = ''; # generated function prototypes
    my $VariableTraceTrigger_s = ''; # replacements for Trace Trigger

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    my $DefinesDistabType = $$ecucGeneral_ph{DistabType};
    $DefinesDistabType =~ tr/a-z/A-Z/;

    ###########################################################################
    # Generat content, which will replace replacement-pattern in template-file
    ###########################################################################
    $DefinesAlways_s .="#define RBA_DISTAB_WRITE_LOCAL 0\n";
    $DefinesAlways_s .="#define RBA_DISTAB_WRITE_EDRAM 1\n";
    $DefinesAlways_s .="#define RBA_DISTAB_V13 0\n";
    $DefinesAlways_s .="#define RBA_DISTAB_V17 1\n";
    $DefinesAlways_s .= conf_process::GetCDefine
        (
            "Generated defines",
            ["Name","ID"],
            [
                ["RBA_DISTAB_VERSION_INFO_API", $$ecucGeneral_ph{VersionInfoApi}],
                ["RBA_DISTAB_DEV_ERROR_DETECT", $$ecucGeneral_ph{DevErrorDetect}],
                ["RBA_DISTAB_ASMCOPY_ENABLE",   $$ecucGeneral_ph{AsmCopy}],
                ["RBA_DISTAB_TESTCOMPILE",      $$ecucGeneral_ph{TestCompile}],
                ["RBA_DISTAB_SVBB_ENABLE",      $$ecucGeneral_ph{SVBB_ENABLE}],
                ["RBA_DISTAB_TBM_ENABLE",       $$ecucGeneral_ph{TBMSupport}],
                ["RBA_DISTAB_ECU_ID",           $$ecucGeneral_ph{ECU_ID}],
                ["RBA_DISTAB_WRITE_LOC",        "RBA_DISTAB_WRITE_".$$ecucGeneral_ph{DistabWriteLoc}],
                ["RBA_DISTAB_TYPE",             "RBA_".$DefinesDistabType],
            ],
        );

    if ($$ecucGeneral_ph{DistabEnable} eq 'ETKS')
    {
        $DefinesAlways_s .="\n\n#define RBA_DISTAB_ENABLE\n";
    }
    else
    {
        $DefinesAlways_s .="\n\n//RBA_DISTAB_ENABLE is not defined !! \n";
    }

    $DefinesIfEnabled_s .= "/* trigger priority number of first regular (= non SVBB) raster */\n";
    $DefinesIfEnabled_s .= "#define RBA_DISTAB_TRIGGER_PRIO_START    ".$$ecucGeneral_ph{DistabMaxEvtRst}."uL\n";
    $DefinesIfEnabled_s .= "#define RBA_DISTAB_NUM_RASTER        ".$$ecucGeneral_ph{NumRaster}."\n";
    $DefinesIfEnabled_s .= "\n";
    if ($$ecucGeneral_ph{DistabType} eq 'Distab_V17')
    {
        $DefinesIfEnabled_s .= "/* Configuration is done in bytes, array is defined as uint32 */\n";
        $DefinesIfEnabled_s .= "#define RBA_DISTAB_EVENTCONFIGAREA_SIZE        (".$$ecucGeneral_ph{DistabEvtConfigSize}."/4)\n";
        $DefinesIfEnabled_s .= "#define RBA_DISTAB_EVENTOUTPUTAREA_SIZE        (".$$ecucGeneral_ph{DistabEvtOutputSize}."/4)\n";
        $DefinesIfEnabled_s .= "\n";
    }
    foreach my $Raster ( sort { $$a{MinCycle} <=> $$b{MinCycle} } (@{$$ecucGeneral_ph{Rasters}}) )
    {
        $DefinesIfEnabled_s     .= "#define $$Raster{IndexName}  $$Raster{IndexNumber}\n";

        if ($$ecucGeneral_ph{DistabType} eq 'Distab_V13')
        {
            if ( $$Raster{Type} eq 'MEASUREMENT')
            {
                $FunctionPrototypes_s   .= "extern void $$Raster{MeasurmentProc}(void);\n";
            }
        }
        if ($$ecucGeneral_ph{DistabType} eq 'Distab_V17')
        {
            $FunctionPrototypes_s   .= "extern void $$Raster{MeasurmentProc}(void);\n";
        }
    }

    ###################################################
    # Load the template file
    ###################################################
    open(TEMPLATE, '<', $ht_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $ht_FileName_s file \"$ht_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $CfgH_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $CfgH_s =~ s/<\/DEFINES_ALWAYS\/>/$DefinesAlways_s/g;
    $CfgH_s =~ s/<\/DEFINES_IF_ENABLED\/>/$DefinesIfEnabled_s/g;
    $CfgH_s =~ s/<\/FUNCTION_PROTOTYPES\/>/$FunctionPrototypes_s/g;

    return $CfgH_s;
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgCDistabV13: Generates the pre-compile time c-file for DistabV13
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated c-file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgCDistabV13
{
    my ($ct_FileName_s, $ecucGeneral_ph, ) = @_;

    my $CfgC_s                      = ''; # This varibale is used as return value
    my $VariablesChannelsDistabs_s  = ''; # replacements for variable-definition of channels and of distabs
    my $VariablesInfoTable_s        = ''; # replacements for Distab InfoTable
    my $BypassInfoTable_s           = ''; # replacements for Bypass InfoTable
    my $processes_s                 = ''; # Replacements for generated code

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    ###########################################################################
    # Generat content, which will replace replacement-pattern in template-file
    ###########################################################################
    $VariablesInfoTable_s .= "/* information table for distab */\n";
    $VariablesInfoTable_s .= "/* MISRA RULE 11.4 VIOLATION: cast cannot be avoided, to get header information of the dynamic structure. */\n";
    $VariablesInfoTable_s .= "const rba_Distab_Info_tst rba_Distab_Info_cast[RBA_DISTAB_NUM_RASTER] =\n";
    $VariablesInfoTable_s .= "{\n";

    if ( $$ecucGeneral_ph{DistabHbbEnable} eq 'YES')
    {
        $BypassInfoTable_s                 .= "/* MISRA RULE 11.4 VIOLATION: cast cannot be avoided, to get header information of the dynamic structure. */\n";
        $BypassInfoTable_s              .= "const rba_Distab_BypReadInfo_tst rba_Distab_BypReadInfo_cast[RBA_DISTAB_NUM_RASTER] =\n";
        $BypassInfoTable_s              .= "{\n";
    }

    foreach my $Raster ( sort { $$a{MinCycle} <=> $$b{MinCycle} } (@{$$ecucGeneral_ph{Rasters}}) )
    {
        $VariablesChannelsDistabs_s     .= "/* $$Raster{ShortName} raster */\n";
        $VariablesChannelsDistabs_s     .= "/* const structure $$Raster{TableStructName} is initialized by ETK */\n";
        $VariablesChannelsDistabs_s     .= "#define RBA_DISTAB_START_SEC_DATA_READ\n";
        $VariablesChannelsDistabs_s     .= "#include RBA_DISTAB_MEMMAP_H\n";
        $VariablesChannelsDistabs_s     .= "/* MISRA RULE 8.8 VIOLATION:  External link is not necessary. \n";
        $VariablesChannelsDistabs_s     .= "                              Structs are only used within this module in rba_Distab_Info_cast*/\n";
        $VariablesChannelsDistabs_s     .= "const struct\n";
        $VariablesChannelsDistabs_s     .= "{\n";
        $VariablesChannelsDistabs_s     .= "    uint8  stActive_u8;\n";
        $VariablesChannelsDistabs_s     .= "    uint8  Dummy1_u8;\n";
        $VariablesChannelsDistabs_s     .= "    uint8  Dummy2_u8;\n";
        $VariablesChannelsDistabs_s     .= "    uint8  Dummy3_u8;\n";
        $VariablesChannelsDistabs_s     .= "    uint8  numElement64_u8;\n";
        $VariablesChannelsDistabs_s     .= "    uint8  numElement32_u8;\n";
        $VariablesChannelsDistabs_s     .= "    uint8  numElement16_u8;\n";
        $VariablesChannelsDistabs_s     .= "    uint8  numElement8_u8;\n";
        $VariablesChannelsDistabs_s     .= "    uint32 adMeasure_au32[$$Raster{MaxNumMeasure}];\n";
        $VariablesChannelsDistabs_s     .= "} $$Raster{TableStructName};\n";
        $VariablesChannelsDistabs_s     .= "#define RBA_DISTAB_STOP_SEC_DATA_READ\n";
        $VariablesChannelsDistabs_s     .= "#include RBA_DISTAB_MEMMAP_H\n";
        $VariablesChannelsDistabs_s     .= "#define RBA_DISTAB_START_SEC_DATA_WRITE\n";
        $VariablesChannelsDistabs_s     .= "#include RBA_DISTAB_MEMMAP_H\n";
        $VariablesChannelsDistabs_s     .= "uint8 ".$$Raster{ChannelStructName}."[$$Raster{MaxSizeMeasure}];\n";
        $VariablesChannelsDistabs_s     .= "#define RBA_DISTAB_STOP_SEC_DATA_WRITE\n";
        $VariablesChannelsDistabs_s     .= "#include RBA_DISTAB_MEMMAP_H\n";
        $VariablesChannelsDistabs_s     .= "\n";


        $VariablesInfoTable_s           .= "    {\n";
        $VariablesInfoTable_s           .= "        (const rba_Distab_V13_tst*)&$$Raster{TableStructName},\n";
        $VariablesInfoTable_s           .= "        &".$$Raster{ChannelStructName}."[0],\n";
        $VariablesInfoTable_s           .= "        $$Raster{MaxNumMeasure},\n";
        $VariablesInfoTable_s           .= "        $$Raster{MaxSizeMeasure},\n";
        $VariablesInfoTable_s           .= "        &rba_Distab_stValid_au8[$$Raster{IndexNumber}],\n";
        $VariablesInfoTable_s           .= "        $$Raster{Trigger},\n";
        $VariablesInfoTable_s           .= "    },\n";

        if ( $$ecucGeneral_ph{DistabHbbEnable} eq 'YES')
        {
            if ( $$Raster{Type} eq 'BYPASS' )
            {
                $VariablesChannelsDistabs_s .= "#define RBA_DISTAB_START_SEC_DATA_READ\n";
                $VariablesChannelsDistabs_s .= "#include RBA_DISTAB_MEMMAP_H\n";
                $VariablesChannelsDistabs_s .= "/* MISRA RULE 8.8 VIOLATION:  External link is not necessary. \n";
                $VariablesChannelsDistabs_s .= "                              Structs are only used within this module in rba_Distab_Info_cast*/\n";
                $VariablesChannelsDistabs_s .= "const struct\n";
                $VariablesChannelsDistabs_s .= "{\n";
                $VariablesChannelsDistabs_s .= "    uint8  ctPage_u8;\n";
                $VariablesChannelsDistabs_s .= "    uint8  Dummy_au8[3];\n";
                $VariablesChannelsDistabs_s .= "    uint32 Dummy_u32;\n";
                $VariablesChannelsDistabs_s .= "    uint8  Page1_au8[".$$Raster{MaxSizeStim}."];\n";
                $VariablesChannelsDistabs_s .= "    uint8  Page2_au8[".$$Raster{MaxSizeStim}."];\n";
                $VariablesChannelsDistabs_s .= "} ".$$Raster{BypTableStructName}.";\n";
                $VariablesChannelsDistabs_s .= "\n";
                $VariablesChannelsDistabs_s     .= "#define RBA_DISTAB_STOP_SEC_DATA_READ\n";
                $VariablesChannelsDistabs_s     .= "#include RBA_DISTAB_MEMMAP_H\n";
                $BypassInfoTable_s         .= "    {\n";
                $BypassInfoTable_s         .= "        (const rba_Distab_BypRead_tun*)&".$$Raster{BypTableStructName}.",\n";
                $BypassInfoTable_s         .= "        $$Raster{MaxSizeStim}\n";
                $BypassInfoTable_s         .= "    },\n";
            }

            if ( $$Raster{Type} eq 'MEASUREMENT')
            {
                $BypassInfoTable_s         .= "    {\n";
                $BypassInfoTable_s         .= "        NULL_PTR,\n";
                $BypassInfoTable_s         .= "        0\n";
                $BypassInfoTable_s         .= "    },\n";
            }
        }

        if ( $$Raster{Type} eq 'MEASUREMENT')
        {
            $processes_s                .= "/**\n";
            $processes_s                .= " *******************************************************************************\n";
            $processes_s                .= " * $$Raster{MeasurmentProc} - measures the raster data.\n";
            $processes_s                .= " *\n";
            $processes_s                .= " * measures the raster data\n";
            $processes_s                .= " *\n";
            $processes_s                .= " *******************************************************************************\n";
            $processes_s                .= " */\n";
            $processes_s                .= "void $$Raster{MeasurmentProc} (void)\n";
            $processes_s                .= "{\n";
            $processes_s                .= "    rba_Distab_WriteV13(&(rba_Distab_Info_cast[$$Raster{IndexName}]));\n";
            $processes_s                .= "    return;\n";
            $processes_s                .= "}\n";
            $processes_s                .= "\n";
        }

    }

    $VariablesInfoTable_s .= "};\n";
    $VariablesInfoTable_s .= "\n";

    if ( $$ecucGeneral_ph{DistabHbbEnable} eq 'YES')
    {
        $BypassInfoTable_s         .= "};\n";
    }

    ###################################################
    # Load the template file
    ###################################################
    conf_process::Log("Loading template file \"$ct_FileName_s\".");

    open(TEMPLATE, '<', $ct_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $ct_FileName_s file \"$ct_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $CfgC_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $CfgC_s =~ s/<\/VARIABLES_CHANNELS_DISTABS\/>/$VariablesChannelsDistabs_s/g;
    $CfgC_s =~ s/<\/VARIABLES_INFO_TABLES\/>/$VariablesInfoTable_s/g;
    $CfgC_s =~ s/<\/BYPASS_INFO_TABLES\/>/$BypassInfoTable_s/g;
    $CfgC_s =~ s/<\/PROCESSES\/>/$processes_s/g;

    # return string with complete c-file
    return $CfgC_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgCDistabV17: Generates the pre-compile time c-file for DistabV17
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated c-file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgCDistabV17
{
    my ($ct_FileName_s, $ecucGeneral_ph, ) = @_;

    my $CfgC_s                      = ''; # This varibale is used as return value
    my $VariablesChannelsDistabs_s  = ''; # replacements for variable-definition of channels and of distabs
    my $VariablesInfoTable_s        = ''; # replacements for Distab InfoTable
    my $BypassInfoTable_s           = ''; # replacements for Bypass InfoTable
    my $processes_s                 = ''; # Replacements for generated code

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];
    #debug(\$ecucGeneral_ph, "GenerateCfgCDistabV17");
    foreach my $Raster ( sort { $$a{MinCycle} <=> $$b{MinCycle} } (@{$$ecucGeneral_ph{Rasters}}) )
    {
        $processes_s                .= "/**\n";
        $processes_s                .= " *******************************************************************************\n";
        $processes_s                .= " * $$Raster{MeasurmentProc} - measures the event data.\n";
        $processes_s                .= " *\n";
        $processes_s                .= " * measures the raster data\n";
        $processes_s                .= " *\n";
        $processes_s                .= " *******************************************************************************\n";
        $processes_s                .= " */\n";
        $processes_s                .= "void $$Raster{MeasurmentProc} (void)\n";
        $processes_s                .= "{\n";
        if (( $$Raster{Type} eq 'MEASUREMENT') || ($$Raster{Type} eq 'TBM_DISTAB17only'))
        {
            $processes_s                .= "    rba_Distab_WriteV17( $$Raster{IndexNumber}uL);\n";
        }
        elsif (($$ecucGeneral_ph{TBMSupport} eq 'STD_ON') && ($$Raster{Type} eq 'TBM'))
        {
            $processes_s                .= "    ".TRACE_TRIGGER_VARIABLE." = ".$$Raster{TraceTriggerValue}."ul;\n";
        }
        $processes_s                .= "    return;\n";
        $processes_s                .= "}\n";
        $processes_s                .= "\n";
    }

    ###################################################
    # Load the template file
    ###################################################
    conf_process::Log("Loading template file \"$ct_FileName_s\".");

    open(TEMPLATE, '<', $ct_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $ct_FileName_s file \"$ct_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $CfgC_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    ###################################################
    # Replace the generated configuration in template
    ###################################################

    $CfgC_s =~ s/<\/VARIABLES_CHANNELS_DISTABS\/>/$VariablesChannelsDistabs_s/g;
    $CfgC_s =~ s/<\/VARIABLES_INFO_TABLES\/>/$VariablesInfoTable_s/g;
    $CfgC_s =~ s/<\/BYPASS_INFO_TABLES\/>/$BypassInfoTable_s/g;
    $CfgC_s =~ s/<\/PROCESSES\/>/$processes_s/g;

    # return string with complete c-file
    return $CfgC_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateExport: Generates the pre-compile time export file which is used for A2L-generation
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated Export-file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateExport
{
    # Store supplied information
    my ($xt_FileName_s, $ecucGeneral_ph, ) = @_;

    my $Export_s    = '';   # return value
    my $ctBlock = 4;
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # check if distab is enabled
    if ($$ecucGeneral_ph{DistabEnable} ne 'NO')
    {
        # Distab is enabled
        my $Info_s    = '';   # replacement values for Raster information
        ###########################################################################
        # Generate content, which will replace replacement-pattern in template-file
        ###########################################################################
        # sort Raster list for a2l generation
        foreach my $Raster ( sort { $$a{a2lRaster} <=> $$b{a2lRaster} } (@{$$ecucGeneral_ph{Rasters}}) )
        {
            $Info_s .= GenExportOpenBlock("CFGEXP_DISTAB_RASTER", \$ctBlock);
            $Info_s .= GenExportAddItemQuoted("CFGEXP_NAME",     $$Raster{LongName},       \$ctBlock);
            $Info_s .= GenExportAddItem("CFGEXP_RASTERID",       $$Raster{RasterId},       \$ctBlock);
            $Info_s .= GenExportAddItem("CFGEXP_CSE_TIMEUNIT",   $$Raster{CseTimeunitA2L}, \$ctBlock);
            $Info_s .= GenExportAddItem("CFGEXP_CSE_TIME",       $$Raster{CseTime},        \$ctBlock);
            $Info_s .= GenExportAddItem("CFGEXP_MIN_CYCLE_TIME", $$Raster{MinCycle},       \$ctBlock);
            $Info_s .= GenExportAddItem("CFGEXP_TRIGGER_TYPE",   "DIRECT",                 \$ctBlock);
            if ($$ecucGeneral_ph{DistabType} eq 'Distab_V13')
            {
                $Info_s .= GenExportAddItem("CFGEXP_TRIGGER_NUMBER", ($$Raster{Trigger}+1), \$ctBlock); # Trigger starts in A2L-file with 1 and not with 0
            }

            if ($$ecucGeneral_ph{DistabType} eq 'Distab_V17')
            {
                if (exists $$Raster{TraceTriggerValue})
                {
                    $Info_s .= GenExportAddItem("CFGEXP_TRACETRIGGER_VALUE", $$Raster{TraceTriggerValue}, \$ctBlock); # Trace trigger assignment
                }
                $Info_s .= GenExportAddItem("CFGEXP_TRIGGER_NUMBER", "0", \$ctBlock); # Dynamic trigger assignment with 0

                if (($$Raster{Type} eq 'MEASUREMENT') || ($$Raster{Type} eq 'TBM_DISTAB17only'))
                {
                    # Raster ECU_PROPERTY not mandatory for TBM, only Measurement
                    $Info_s .= GenExportOpenBlock("CFGEXP_DISTAB_RASTERPROPERTY", \$ctBlock);
                    if ((defined $$Raster{PerfCoreNum})&&(defined $$Raster{PerfVar})&&(defined $$Raster{PerfBytes}))
                    {
                        $Info_s .= GenExportAddItem("CFGEXP_DISTAB_RASTERPROPERTY_CORE", $$Raster{PerfCoreNum}, \$ctBlock);
                        $Info_s .= GenExportAddItem("CFGEXP_DISTAB_RASTERPROPERTY_VALUE",$$Raster{PerfVar},     \$ctBlock);
                        $Info_s .= GenExportAddItem("CFGEXP_DISTAB_RASTERPROPERTY_BYTE", $$Raster{PerfBytes},   \$ctBlock);
                    }
                    else
                    {
                        my $EcuProperty_Value = 0;
                        $EcuProperty_Value  = int($$ecucGeneral_ph{CPU0Frequency} * 1 * 0.000250 / 33 /  $$Raster{RasterCycle});
                        my $EcuProperty_Bytes = 0;
                        $EcuProperty_Bytes  = $EcuProperty_Value * 4;
                        $Info_s .= GenExportAddItem("CFGEXP_DISTAB_RASTERPROPERTY_CORE", "1",                 \$ctBlock);
                        $Info_s .= GenExportAddItem("CFGEXP_DISTAB_RASTERPROPERTY_VALUE", $EcuProperty_Value, \$ctBlock);
                        $Info_s .= GenExportAddItem("CFGEXP_DISTAB_RASTERPROPERTY_BYTE",  $EcuProperty_Bytes, \$ctBlock);
                    }
                    $Info_s .= GenExportCloseBlock("CFGEXP_DISTAB_RASTERPROPERTY", \$ctBlock);
                }
            }
            $Info_s .= GenExportAddItem("CFGEXP_PRIORITY",        $$Raster{Prio}, \$ctBlock);
            $Info_s .= GenExportAddItem("CFGEXP_RASTER_TYPE",     $$Raster{Type}, \$ctBlock);
            $Info_s .= GenExportAddItem("CFGEXP_AD_TRIGGER_FLAG", "0x0",          \$ctBlock);
            if ($$ecucGeneral_ph{DistabType} eq 'Distab_V13')
            {
                $Info_s .= GenExportAddItem("CFGEXP_MAX_DAQ_BYTE", $$Raster{MaxSizeMeasure},     \$ctBlock);
                $Info_s .= GenExportAddItem("CFGEXP_MAX_DAQ_VAR",  $$Raster{MaxNumMeasure},      \$ctBlock);
                $Info_s .= GenExportAddItem("CFGEXP_AD_DISTAB",    $$Raster{TableStructName},    \$ctBlock);
                $Info_s .= GenExportAddItem("CFGEXP_AD_CHANNEL",   $$Raster{ChannelStructName},  \$ctBlock);
                $Info_s .= GenExportAddItem("CFGEXP_MAX_BYP_BYTE", $$Raster{MaxSizeStim},        \$ctBlock);
                $Info_s .= GenExportAddItem("CFGEXP_MAX_BYP_VAR",  $$Raster{MaxNumStim},         \$ctBlock);
                $Info_s .= GenExportAddItem("CFGEXP_AD_BYPDATA",   $$Raster{BypTableStructName}, \$ctBlock);
            }
            $Info_s .=  GenExportCloseBlock("CFGEXP_DISTAB_RASTER", \$ctBlock);
        }

        my $DeviceParams_s    = '';   # replacement values for Raster information
        $DeviceParams_s .= GenExportOpenBlock("CFGEXP_DISTAB_DEVICE_PARAMS", \$ctBlock);
        foreach my $Param (@{$$ecucGeneral_ph{DeviceParams}})
        {
            foreach my $ParamName (keys(%{$Param}))
            {
                $DeviceParams_s .= GenExportOpenBlock("CFGEXP_DISTAB_DEVICE_PARAM",            \$ctBlock);
                $DeviceParams_s .= GenExportAddItem("CFGEXP_PARAM_NAME",  $ParamName,          \$ctBlock);
                $DeviceParams_s .= GenExportAddItem("CFGEXP_PARAM_VALUE", $$Param{$ParamName}, \$ctBlock);
                $DeviceParams_s .= GenExportCloseBlock("CFGEXP_DISTAB_DEVICE_PARAM",           \$ctBlock);
            }
        }
        $DeviceParams_s .= GenExportCloseBlock("CFGEXP_DISTAB_DEVICE_PARAMS", \$ctBlock);

        my $XetkDeviceParams_s    = '';   # replacement values for Raster information
        $XetkDeviceParams_s .= GenExportOpenBlock("CFGEXP_DISTAB_XETKDEVICE_PARAMS", \$ctBlock);
        foreach my $Param (@{$$ecucGeneral_ph{XetkDeviceParams}})
        {
            foreach my $ParamName (keys(%{$Param}))
            {
                $XetkDeviceParams_s .= GenExportOpenBlock("CFGEXP_DISTAB_XETKDEVICE_PARAM",        \$ctBlock);
                $XetkDeviceParams_s .= GenExportAddItem("CFGEXP_PARAM_NAME",  $ParamName,          \$ctBlock);
                $XetkDeviceParams_s .= GenExportAddItem("CFGEXP_PARAM_VALUE", $$Param{$ParamName}, \$ctBlock);
                $XetkDeviceParams_s .= GenExportCloseBlock("CFGEXP_DISTAB_XETKDEVICE_PARAM",       \$ctBlock);
            }
        }
        $XetkDeviceParams_s .= GenExportCloseBlock("CFGEXP_DISTAB_XETKDEVICE_PARAMS", \$ctBlock);

        my $FetkDeviceParams_s    = '';   # replacement values for Raster information
        $FetkDeviceParams_s .= GenExportOpenBlock("CFGEXP_DISTAB_FETKDEVICE_PARAMS", \$ctBlock);
        foreach my $Param (@{$$ecucGeneral_ph{FetkDeviceParams}})
        {
            foreach my $ParamName (keys(%{$Param}))
            {
                $FetkDeviceParams_s .= GenExportOpenBlock("CFGEXP_DISTAB_FETKDEVICE_PARAM",        \$ctBlock);
                $FetkDeviceParams_s .= GenExportAddItem("CFGEXP_PARAM_NAME",  $ParamName,          \$ctBlock);
                $FetkDeviceParams_s .= GenExportAddItem("CFGEXP_PARAM_VALUE", $$Param{$ParamName}, \$ctBlock);
                $FetkDeviceParams_s .= GenExportCloseBlock("CFGEXP_DISTAB_FETKDEVICE_PARAM",       \$ctBlock);
            }
        }
        $FetkDeviceParams_s .= GenExportCloseBlock("CFGEXP_DISTAB_FETKDEVICE_PARAMS", \$ctBlock);

        #Add all device paramter to one string
        $DeviceParams_s .= $XetkDeviceParams_s.$FetkDeviceParams_s;

        my $DistabV17Config_s = '';
        if ($$ecucGeneral_ph{DistabType} eq 'Distab_V17')
        {
            # generate HW Trigger
            $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_TRIGGER_CFG", \$ctBlock);
            foreach my $Raster ( sort { $$a{Trigger} <=> $$b{Trigger} } (@{$$ecucGeneral_ph{Rasters}}) )
            {
                #todo
                if (($$Raster{Type} eq 'MEASUREMENT') || ($$Raster{Type} eq 'TBM_DISTAB17only'))
                {
                    $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_TRIGGER",                      \$ctBlock);
                    $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_TRIGGER_NUM", $$Raster{Trigger}, \$ctBlock);
                    $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_TRIGGER_TYPE","DIRECT",          \$ctBlock);
                    $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_TRIGGER",                     \$ctBlock);
                }
            }
            $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_TRIGGER_CFG", \$ctBlock);
            # generate Trace Trigger
            if ($$ecucGeneral_ph{TBMSupport} eq 'STD_ON')
            {
                $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_TRACETRIGGER_CFG",                               \$ctBlock);
                $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_TRACETRIGGER",                                   \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_TRIGGER_NUM",   "0",                               \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_TRIGGER_NAME",  TRACE_TRIGGER_VARIABLE,            \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_TRIGGER_VALUE", $$ecucGeneral_ph{NumTraceTrigger}, \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_TRIGGER_ECUID", $$ecucGeneral_ph{ECU_ID},          \$ctBlock);
                $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_TRACETRIGGER",                                  \$ctBlock);
                $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_TRACETRIGGER_CFG",                              \$ctBlock);
            }
            my @RasterPrios = ();
            foreach my $Raster ( sort { $$a{Prio} <=> $$b{Prio} } (@{$$ecucGeneral_ph{Rasters}}) )
            {
                push @RasterPrios, $$Raster{Prio};
            }

            my $PriorityRangeExport = "$RasterPrios[0] $RasterPrios[scalar(@RasterPrios)-1]";
            $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_DATA_ACQUISITION",                   \$ctBlock);
            $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_PRIORITY_RANGE", $PriorityRangeExport, \$ctBlock);
            $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_DATA_ACQUISITION",                  \$ctBlock);

            $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUEVENTLIST_AD",     "rba_Distab_EvtList_cau32",            \$ctBlock);
            $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUEVENTCONFIG_AD",   "rba_Distab_EvtCfgArea_cau32",         \$ctBlock);
            $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUEVENTCONFIG_SIZE", $$ecucGeneral_ph{DistabEvtConfigSize}, \$ctBlock);
            $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUEVENTOUTPUT_AD",   "rba_Distab_EvtOutputArea_au32",       \$ctBlock);
            $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUEVENTOUTPUT_SIZE", $$ecucGeneral_ph{DistabEvtOutputSize}, \$ctBlock);

            $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_ECUPROPERTY", \$ctBlock);
            if ((defined $$ecucGeneral_ph{GblPerfVar}  &&
                 defined $$ecucGeneral_ph{GblPerfBytes} &&
                 defined $$ecucGeneral_ph{GblPerfCore})
            )
            {
                $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_ECUPROPERTY_OVERALL", \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_VALUE", $$ecucGeneral_ph{GblPerfVar},   \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_BYTE",  $$ecucGeneral_ph{GblPerfBytes}, \$ctBlock);
                $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_ECUPROPERTY_OVERALL", \$ctBlock);

                $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_ECUPROPERTY_CORES", \$ctBlock);
                foreach my $CoreConfig (@{$$ecucGeneral_ph{GblPerfCore}})
                {
                    $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_ECUPROPERTY_CORE", \$ctBlock);
                    $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_CORENUMBER", $$CoreConfig{GblPerfCoreNum},   \$ctBlock);
                    $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_VALUE",      $$CoreConfig{GblPerfVarCore},   \$ctBlock);
                    $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_BYTE",       $$CoreConfig{GblPerfBytesCore}, \$ctBlock);
                    $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_ECUPROPERTY_CORE", \$ctBlock);
                }
                $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_ECUPROPERTY_CORES", \$ctBlock);
            }
            else
            {
                my $EcuProperty_Value = 0;
                #                                F_CPU0                 s  CPU-Load    Cycle
                $EcuProperty_Value  = int($$ecucGeneral_ph{CPU0Frequency} * 1 * 0.05    / 33);
                my $EcuProperty_Bytes = 0;
                $EcuProperty_Bytes  = $EcuProperty_Value * 4;
                $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_ECUPROPERTY_OVERALL", \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_VALUE", $EcuProperty_Value, \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_BYTE",  $EcuProperty_Bytes, \$ctBlock);
                $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_ECUPROPERTY_OVERALL", \$ctBlock);
                $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_ECUPROPERTY_CORES", \$ctBlock);
                $DistabV17Config_s .= GenExportOpenBlock("CFGEXP_DISTAB_ECUPROPERTY_CORE",  \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_CORENUMBER", "1",                \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_VALUE",      $EcuProperty_Value, \$ctBlock);
                $DistabV17Config_s .= GenExportAddItem("CFGEXP_DISTAB_ECUPROPERTY_BYTE",       $EcuProperty_Bytes, \$ctBlock);
                $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_ECUPROPERTY_CORE",  \$ctBlock);
                $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_ECUPROPERTY_CORES", \$ctBlock);
            }
            $DistabV17Config_s .= GenExportCloseBlock("CFGEXP_DISTAB_ECUPROPERTY", \$ctBlock);
        }
        ###################################################
        # Load the template file
        ###################################################
        conf_process::Log("Loading template file \"$xt_FileName_s\".");

        open(TEMPLATE, '<', $xt_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $xt_FileName_s file \"$xt_FileName_s\" not found.");
        {
            # Read entire file at once
            local $/;
            $Export_s .= <TEMPLATE>;
        }
        close(TEMPLATE);

        ###################################################
        # Replace the generated configuration in template
        ###################################################
        if ($$ecucGeneral_ph{DistabType} eq 'Distab_V17')
        {
            $Export_s =~ s/<\/CFGEXP_DISTAB_VERSION\/>/17/g;
        }
        if ($$ecucGeneral_ph{DistabType} eq 'Distab_V13')
        {
            $Export_s =~ s/<\/CFGEXP_DISTAB_VERSION\/>/13/g;
        }
        $Export_s =~ s/<\/CFGEXP_DISTAB_RASTER\/>/$Info_s/g;
        $Export_s =~ s/<\/CFGEXP_DISTAB_DEVICE_PARAMS\/>/$DeviceParams_s/g;
        $Export_s =~ s/<\/CFGEXP_DISTAB_V17CONFIG\/>/$DistabV17Config_s/g;
        $Export_s =~ s/<\/BYTEORDER\/>/$$ecucGeneral_ph{ByteOrder}/g;
    }
    else
    {
        # Distab is disabled -> generate default-export-file
        $Export_s .= '<?xml version="1.0" encoding="ISO-8859-1" standalone="no"?>';
        $Export_s .= "\n" . '<!DOCTYPE CONF PUBLIC "-//Robert Bosch GmbH//DTD CONF V 1.0//EN" "medc17_auto_export.dtd">';
        $Export_s .= "\n" . '<CONF>';
        $Export_s .= "\n" . '  <CFGEXP>';
        $Export_s .= "\n" . '    <CFGEXP_INTERFACE>';
        $Export_s .= "\n" . '    </CFGEXP_INTERFACE>';
        $Export_s .= "\n" . '  </CFGEXP>';
        $Export_s .= "\n" . '</CONF>';
    }

    return $Export_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report-file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated report-file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
    # Store supplied information
    my ($rt_FileName_s, $ecucGeneral_ph, ) = @_;

    my $Report_s       = ''; # return value

    my $Configured_Raster       = ''; # infomration about all configured Raster
    my $Raster_Summary          = ''; # summary information of report file
    my $GeneralConfiguration    = ''; # summary about general settings
    my $Errors_Warnings         = ''; # Summary about all errors and warnings

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];


    # check if distab is enabled
    if ($$ecucGeneral_ph{DistabEnable} ne 'NO')
    {
        # Distab is enabled

        my $SumBandwith       = 0;
        my $SumByteEtkRam     = 0;

        $GeneralConfiguration .= "rba_Distab enable:   $$ecucGeneral_ph{DistabEnable}\n\n";
        $GeneralConfiguration .= "Distab Type:         $$ecucGeneral_ph{DistabType}\n\n";
        $GeneralConfiguration .= "Used machine type:   $$ecucGeneral_ph{MachineType}\n";
        $GeneralConfiguration .= "Used machine dev :   $$ecucGeneral_ph{MachineTypeDev}\n";
        $GeneralConfiguration .= "Bypass rasters:      $$ecucGeneral_ph{NumBypassRaster}\n";
        $GeneralConfiguration .= "SVBB:                disabled\n";

#       $GeneralConfiguration .= "ETK type:            ETK-S20 proto 0\n";
        $GeneralConfiguration .= "TriggerType:         DIRECT\n";
        $GeneralConfiguration .= "TriggerMethod:       PINLESS\n";

        $GeneralConfiguration .= "ETK Config:\n";

        foreach my $Param (@{$$ecucGeneral_ph{DeviceParams}})
        {
            foreach my $ParamName (keys(%{$Param}))
            {
                $GeneralConfiguration .= $ParamName."=";
                $GeneralConfiguration .= $$Param{$ParamName}."\n";
            }
        }

        if ($$ecucGeneral_ph{DistabType} eq 'Distab_V13')
        {
            $Configured_Raster .= "Configured Distab Rasters:\n";

            ###########################################################################
            # Generate content, which will replace replacement-pattern in template-file
            ###########################################################################
            foreach my $Raster ( sort { $$a{MinCycle} <=> $$b{MinCycle} } (@{$$ecucGeneral_ph{Rasters}}) )
            {
                my $BandwidthRaster     = ($$Raster{MaxSizeMeasure} + $$Raster{MaxSizeStim}) * (1000000 / $$Raster{MinCycle});
                my $numByteEtkRamRaster;

                $numByteEtkRamRaster = 8 + ($$Raster{MaxNumMeasure} * 4);     # ETK-S display vector table
                if ($$Raster{MaxSizeStim} > 0)
                {
                    $numByteEtkRamRaster += 8 + ($$Raster{MaxSizeStim} * 2);  # ETK-S bypass read table
                }
                $numByteEtkRamRaster += $$Raster{MaxSizeMeasure};             # display channels

                $SumBandwith    += $BandwidthRaster;
                $SumByteEtkRam  += $numByteEtkRamRaster;

                $Configured_Raster .= sprintf("  %-10s Trigger: %2u, Bandwidth: %8u Byte/s, ED-Ram: %5u Byte\n",
                                                 $$Raster{ShortName}, $$Raster{Trigger}, $BandwidthRaster, $numByteEtkRamRaster,);
            }


            $Raster_Summary .= sprintf("Total                     Bandwidth: %8u Byte/s, ED-Ram: %5u Byte\n",
                                        $SumBandwith, $SumByteEtkRam);
        }
    }
    else
    {
        # Distab is disabled -> generate default-export-file
        $GeneralConfiguration .= "Distab is disabled\n";
    }

    ###################################################
    # Summary of Errors and Warnings
    ###################################################

    # print all Errors to report file
    if ( $$ecucGeneral_ph{Errors}{NumErrors} > 0 )
    {
        $Errors_Warnings .= "List of Errors:\n";
        $Errors_Warnings .= "$$ecucGeneral_ph{Errors}{Text}\n\n";
    }

    # print all Warnings to report file
    if ( $$ecucGeneral_ph{Warnings}{NumWarnings} > 0 )
    {
        $Errors_Warnings .= "List of Warnings:\n";
        $Errors_Warnings .= "$$ecucGeneral_ph{Warnings}{Text}\n\n";
    }

    # print number of warnings and errors to report file
    $Errors_Warnings .= "\nCORE-W-SUM: $$ecucGeneral_ph{Warnings}{NumWarnings}";
    $Errors_Warnings .= "\nCORE-E-SUM: $$ecucGeneral_ph{Errors}{NumErrors}";


    ###################################################
    # Load the template file
    ###################################################
    conf_process::Log("Loading template file \"$rt_FileName_s\".");
    open(TEMPLATE, '<', $rt_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $rt_FileName_s file \"$rt_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $Report_s .= <TEMPLATE>;
    }
    close(TEMPLATE);


    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $Report_s =~ s/<\/CONFIGURED_RASTER\/>/$Configured_Raster/g;
    $Report_s =~ s/<\/RASTER_SUMMARY\/>/$Raster_Summary/g;
    $Report_s =~ s/<\/SUMMARY_WARNINGS_ERRORS\/>/$Errors_Warnings/g;
    $Report_s =~ s/<\/GENERAL_CONFIGURATION\/>/$GeneralConfiguration/g;

    return $Report_s;
}



#----------------------------------------------------------------------------------------------------------------------
# IniGeneralConfiguration: Initialize General configuration hash
#
# Parameters:
# $_[0]: $ecucGeneral_ph  # General configuration
#
# return: nothing
#----------------------------------------------------------------------------------------------------------------------
sub IniGeneralConfiguration
{
    my ($ecucGeneral_ph) = @_;

    # Initilize Errors Information
    my @ErrorMessages;
    $$ecucGeneral_ph{Errors}{NumErrors} = 0;
    $$ecucGeneral_ph{Errors}{Text}      = '';
    $$ecucGeneral_ph{Errors}{Messages}  = \@ErrorMessages;

    # Initilize Warning Information
    my @WarningMessages;
    $$ecucGeneral_ph{Warnings}{NumWarnings} = 0;
    $$ecucGeneral_ph{Warnings}{Text}        = '';
    $$ecucGeneral_ph{Warnings}{Messages}    = \@WarningMessages;

    return $ecucGeneral_ph;
}

sub GetBypHbbRasternames
{
    my ($Rasters_pa) = @_;  # array containing all Measurement- and Bypass-Rasters of rba_Distab
    my @Rasternames_a;      # return value

    foreach my $RasterConfig (@{$Rasters_pa})
    {
        if ($$RasterConfig{Type} eq 'BYPASS')
        {
            my %PushedBypRaster;
            $PushedBypRaster{content} = $$RasterConfig{ShortName};

            # Push Bypass-Rastername to Array with all Bypass-Rasternames
            push @Rasternames_a, \%PushedBypRaster;
        }
    }

    return \@Rasternames_a;
}

sub GetNumHWTrigger
{
    my ($GeneralConfig_ph) = @_;  # array containing all Measurement- and Bypass-Rasters of rba_Distab
    my $numRaster = 0;      # return value

    foreach my $Raster (@{$$GeneralConfig_ph{Rasters}})
    {
        if (($$Raster{Type} eq 'MEASUREMENT') || ($$Raster{Type} eq 'TBM_DISTAB17only'))
        {
            $numRaster++
        }
    }

    return $numRaster;
}

sub GetNumEvents
{
    my ($GeneralConfig_ph) = @_;  # array containing all Measurement- and Bypass-Rasters of rba_Distab
    my $numRaster = 0;      # return value

    foreach my $Raster (@{$$GeneralConfig_ph{Rasters}})
    {
        if (($$Raster{Type} eq 'MEASUREMENT') ||
           ($$Raster{Type} eq 'TBM_DISTAB17only') ||
           (($$Raster{Type} eq 'TBM') && ($$GeneralConfig_ph{TBMSupport} eq 'STD_ON')))
        {
            $numRaster++
        }
    }

    return $numRaster;
}
sub GetNumBypassRaster
{
    my ($Rasters_pa) = @_;  # array containing all Measurement- and Bypass-Rasters of rba_Distab
    my $numRaster = 0;      # return value

    foreach my $RasterConfig (@{$Rasters_pa})
    {
        if ($$RasterConfig{Type} eq 'BYPASS')
        {
            $numRaster++
        }
    }

    return $numRaster;
}

########################################
# Function GetInfoForSvbb collects info to push to rba_Svbb
# Needed infos are
#    Range of available trigger for Svbb
#    Range of available priority for Svbb
#
########################################

sub GetInfoForSvbb
{
    my ($GeneralConfig_h) = @_;  # array containing all Measurement- and Bypass-Rasters of rba_Distab

    my $NumRaster = GetNumHWTrigger($GeneralConfig_h);
    my %SvbbInfo = ();
    my $DistabType = 'Disabled';
    if ($$GeneralConfig_h{DistabEnable} eq 'ETKS')
    {
        $DistabType = $$GeneralConfig_h{DistabType};
    }

    if ($$GeneralConfig_h{DistabType} eq 'Distab_V17')
    {

        %SvbbInfo = (
                'rba_Svbb_80_Pushed_Distab__KEY' => { content => 'rba_Svbb_80_Pushed_Distab'},
                'rba_Svbb_81_DistabType'   => {content => $DistabType},

                # Triggernumber  ==> (1..32) lower number = higher priority
                'rba_Svbb_82_DistabTrigger'   =>
                [
                     {
                       'rba_Svbb_82_DistabTrigger__KEY' => { content => 'rba_Svbb_82_DistabTrigger_0'},
                       'rba_Svbb_83_DistabTriggerStart' => { content => 1},
                       'rba_Svbb_84_DistabTriggerEnd'   => { content => $$GeneralConfig_h{DistabMaxEvtRst} - $NumRaster,},
                     },
                ],


                # Prio  ==> (1..32) higher number = higher priority
                'rba_Svbb_85_DistabPrio'   =>
                [
                     {
                       'rba_Svbb_85_DistabPrio__KEY' => { content => 'rba_Svbb_85_DistabPrio_0'},
                       'rba_Svbb_86_DistabPrioStart' => { content => $NumRaster + 1},
                       'rba_Svbb_87_DistabPrioEnd'   => { content => $$GeneralConfig_h{DistabMaxEvtRst} },
                     },
                ],

        );
    }

    if (($$GeneralConfig_h{DistabType} eq 'Distab_V13') || ($DistabType eq 'Disabled'))
    {

        %SvbbInfo = (
                'rba_Svbb_81_DistabType'   => {content => $DistabType},
                'rba_Svbb_80_Pushed_Distab__KEY' => { content => 'rba_Svbb_80_Pushed_Distab'},
                # Triggernumber  ==> (1..32) lower number = higher priority
                'rba_Svbb_82_DistabTrigger'   =>
                [
                     {
                       'rba_Svbb_82_DistabTrigger__KEY' => { content => 'rba_Svbb_82_DistabTrigger_0'},
                       'rba_Svbb_83_DistabTriggerStart' => { content => 0},
                       'rba_Svbb_84_DistabTriggerEnd'   => { content => 0},
                     },
                ],

                # Prio  ==> (1..32) higher number = higher priority
                'rba_Svbb_85_DistabPrio'   =>
                [
                     {
                       'rba_Svbb_85_DistabPrio__KEY' => { content => 'rba_Svbb_85_DistabPrio_0'},
                       'rba_Svbb_86_DistabPrioStart' => { content => 0},
                       'rba_Svbb_87_DistabPrioEnd'   => { content => 0},
                     },
                ],
        );
    }


    return \%SvbbInfo;
}

sub GetEtkEnable
{
    my ($DistabEnable) = @_;

    my $EtksEnable_ph; # return value
    if ($DistabEnable eq 'ETKS')
    {
        $EtksEnable_ph = {'content' => 'true'};
    }
    else
    {
        $EtksEnable_ph = {'content' => 'false'};
    }

    return $EtksEnable_ph;
}
###########################################################################################
#
# Extract Etks Configuration directly from Etks EcucValues configuration
#
# in:  pointer to global config structure to store Etks config
# out: 1) {rba_Etks_General}{rba_Etks_TBMSupport} -> $$EtksConfig_ph{TBMSupport}
#           Values: STD_OFF, STD_ON
#      2) {rba_Etks_General}{rba_Etks_TBMDistabLoc} -> $$EtksConfig_ph{DistabWriteLoc}
#           Values: EDRAM, LOCAL
#
###########################################################################################
sub GetEtksConfig
{
    my ($EtksConfig_ph) = @_;

    # Get ECUC Values from rba_Etks
    my $rba_Etks_ph;
    $rba_Etks_ph = conf_process::Pop("rba_Etks");

    # get state of rba_Etks_TBMSupport
    $$EtksConfig_ph{TBMSupport} = 'STD_OFF';
    $$EtksConfig_ph{DistabWriteLoc} = 'EDRAM';
    if(defined $rba_Etks_ph)
    {
        if (exists $$rba_Etks_ph{rba_Etks_General}{rba_Etks_TBMSupport})
        {
            if (conf_process::GetBoolean($$rba_Etks_ph{rba_Etks_General}{rba_Etks_TBMSupport}{content}) == 1)
            {
                $$EtksConfig_ph{TBMSupport} = 'STD_ON';
            }
            if (exists $$rba_Etks_ph{rba_Etks_General}{rba_Etks_TBMDistabLoc})
            {
                if (($$rba_Etks_ph{rba_Etks_General}{rba_Etks_TBMDistabLoc}{content} eq 'LocalRam') &&
                    ($$EtksConfig_ph{TBMSupport} eq 'STD_ON'))
                {
                    # Distab output area is located in EDRAM for TBM
                    # Trace Window should be defined
                    $$EtksConfig_ph{DistabWriteLoc} = 'LOCAL';
                }
                else
                {
                    # Distab output area is located in EDRAM for TBM
                    # Trace window is already defined for measurement
                    $$EtksConfig_ph{DistabWriteLoc} = 'EDRAM';
                }
            }
            else
            {
                # Distab output area is located in EDRAM for TBM
                # Trace Window should be defined
                $$EtksConfig_ph{DistabWriteLoc} = 'EDRAM';
            }
        }
    }
    else
    {
        conf_process::Exit("No Etks configuration is existing.");
    }
}
###########################################################################################
#
# Services to generate rba_Distab_Export.xml
#
###########################################################################################
sub GenExportAddItem
{
    my ($Item, $Content, $BlockCount) = @_;
    my $String = '';

    $String .= " " x ($$BlockCount * 2);
    $String .= "<".$Item.">";
    $String .= $Content;
    $String .= "</".$Item.">\n";
    return $String;
}
sub GenExportAddItemQuoted
{
    my ($Item, $Content, $BlockCount) = @_;
    my $String = '';

    $String .= " " x ($$BlockCount * 2);
    $String .= "<".$Item.">";
    $String .= "\"".$Content."\"";
    $String .= "</".$Item.">\n";
    return $String;
}
sub GenExportOpenBlock
{
    my ($Item, $BlockCount) = @_;
    my $String = '';
    $String .= " " x ($$BlockCount * 2);
    $String .= "<".$Item.">\n";
    $$BlockCount++;
    return $String;
}
sub GenExportCloseBlock
{
    my ($Item, $BlockCount) = @_;
    my $String = '';
    if ($$BlockCount > 0)
    {
        $$BlockCount--;
    }
    $String .= " " x ($$BlockCount * 2);
    $String .= "</".$Item.">\n";
    return $String;
}

#----------------------------------------------------------------------------------------------------------------------
# AddError: Add Error-Entry to general hash
#
# Parameters:
# $_[0]: $Text            # Error-Message
# $_[1]: $ecucGeneral_ph  # General configuration
#
# return: nothing
#----------------------------------------------------------------------------------------------------------------------
sub AddError
{
    my ($Text, $ecucGeneral_ph) = @_;

    $$ecucGeneral_ph{Errors}{NumErrors} ++;
    $$ecucGeneral_ph{Errors}{Text}      .= "$Text\n";
    push @{ $$ecucGeneral_ph{Errors}{Messages} }, $Text;

    # Write debug information of error message to debugfile.
    # This is helpful for debugging, if BCT breaks, before report file is written
    debug ($Text,'AddError was called with this Message:');

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# AddWarning: Add Warning-Entry to general hash
#
# Parameters:
# $_[0]: $Text            # Warning-Message
# $_[1]: $ecucGeneral_ph  # General configuration
#
# return: nothing
#----------------------------------------------------------------------------------------------------------------------
sub AddWarning
{
    my ($Text, $ecucGeneral_ph) = @_;

    $$ecucGeneral_ph{Warnings}{NumWarnings} ++;
    $$ecucGeneral_ph{Warnings}{Text}      .= "$Text\n";
    push @{ $$ecucGeneral_ph{Warnings}{Messages} }, $Text;

    return;
}

#---------------------------------------------------------------------------------------------------
# Some Service functions ....
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# debug
#
# Parameter: reference to Value, string
#
# This function writes the content of a Value, the date and a position information to $LogFile.
# It is called this way: debug(\%hash,  "DebugPosition_1");
#                        debug(\@array, "DebugPosition_2");
#                        debug(\$scalar,"DebugPosition_3");
#
# the Output is like this:
#  "DebugPosition_3                                    Date Time   "
#  "Content of value                                               "
#  " ....                                                          "
#---------------------------------------------------------------------------------------------------
sub debug
{
    my ( $Value, $Position ) = @_;
    my $LogFile            = 'C:\temp\Debug_rba_distab_process.pm.log';
    my $Position_MaxLength = 50;
    my $fileopt;

    if ( $opt_debug == 1 )
    {
        print "Distab process pm Debug is on";
        $Data::Dumper::Indent = 2;

        ####### Calculate date and time: #############
        my ( $sec, $min, $hour, $mday, $mon, $year, $wday, $ydat, $isdst ) = localtime();
        $mon  = $mon + 1;
        $year = $year + 1900;
        if ( length($mon) == 1 )  { $mon  = "0$mon"; }
        if ( length($mday) == 1 ) { $mday = "0$mday"; }
        if ( length($hour) == 1 ) { $hour = "0$hour"; }
        if ( length($min) == 1 )  { $min  = "0$min"; }
        if ( length($sec) == 1 )  { $sec  = "0$sec"; }
        my $Xdate = $mday . "." . $mon . "." . $year;
        my $Xtime = $hour . ":" . $min . ":" . $sec;

        ####### Write debug-information to logfile: #############
        if (($opt_debug_start == 0) && ($opt_debug_new == 1))
        {
            $fileopt = '>';
            $opt_debug_start++;
        }
        else
        {
            $fileopt = '>>';
        }
        open( my $LOGFILE, $fileopt, $LogFile ) or warn "Can't open LogFile: $!\n";

        print $LOGFILE sprintf( "%-*s %s", $Position_MaxLength, $Position, $Xdate . " " . $Xtime );
        print $LOGFILE "\n" . Dumper($Value);

        close $LOGFILE or warn "Error closing $LogFile: $!";
    }
    return;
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
