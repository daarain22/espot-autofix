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

package rba_Byp_EcucProc;


use strict;
use warnings;
use conf_process;
use Clone qw(clone);

use Data::Dumper;


#ToDo: Support of "rba_Byp_74_ArrayIndexValue"

#----------------------------------------------------------------------------------------------------------------------
# RequireRbaBypModules: require and import all submodules of rba_Byp
#
# Parameters:
# $_[1]: path to submodules
#----------------------------------------------------------------------------------------------------------------------

sub RequireRbaBypModules
{
    my ($path_scripts_s) = @_;

    require $path_scripts_s . "rba_Byp_Services.pm";
    import rba_Byp_Services;

    require $path_scripts_s . "rba_Byp_GetConfig.pm";
    import rba_Byp_GetConfig;

    require $path_scripts_s . "rba_Byp_Generate.pm";
    import rba_Byp_Generate;

    return;
}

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

    # require the rba_Byp submodules
    RequireRbaBypModules($path_scripts_s);

    # Get current function name
    my $nameAction_s = (caller(0))[3];
    my $BypConfig_ph;

    #Initialize error and warning information
    $BypConfig_ph = IniGeneralConfiguration($BypConfig_ph);

    # Get the ECUC values for this module
    my $ecuc_ph;
    $ecuc_ph = conf_process::Pop("rba_Byp");

    # Check if there is rba_Byp configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        $BypConfig_ph = GetGeneralConfig($ecuc_ph, $BypConfig_ph);
    }
    else
    {
        $$BypConfig_ph{Errors} = rba_Byp_Services::AddError('No Byp configuration present existing.',$$BypConfig_ph{Errors});
    }


    PushToOtherModules($BypConfig_ph);

    # break BCT, if there has been some configuration errors
    if ( $$BypConfig_ph{Errors}{NumErrors} > 0 )
    {
        my $ErrorText = "\nError in $nameAction_s:\n";
        foreach my $Message  (@{$$BypConfig_ph{Errors}{Messages}})
        {
            $ErrorText .= "$Message\n";
        }
        conf_process::Exit($ErrorText);
    }


    return;
}

#----------------------------------------------------------------------------------------------------------------------
# GetBypHbbRasternames: Prepare Rasternames, which are pushed to Svbb in case of Distab 17
#
# Parameters:
# $_[1]: $BypConfig_ph [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetBypHbbRasternames
{

    my ($BypConfig_ph) = @_;  # array containing all Measurement- and Bypass-Rasters of rba_Distab
    my @Rasternames_a;      # return value

    if ( ($$BypConfig_ph{EtkEnable} == 1) && ($$BypConfig_ph{DistabVersion} == 17) )
    {
        # without sort, beacause raster-sequence shall be identical, as provided by distab
        foreach my $RasterName (@{$$BypConfig_ph{DistabRasters}})
        {
            my %PushedBypRaster;
            $PushedBypRaster{Module}  = '';
            $PushedBypRaster{content} = $RasterName;

            # Push Bypass-Rastername to Array with all Bypass-Rasternames
            push @Rasternames_a, \%PushedBypRaster;
        }
    }

    return \@Rasternames_a;
}

#----------------------------------------------------------------------------------------------------------------------
# PushToOtherModules: Prepare Push content and push it for all modules except OS.
#
# Parameters:
# $_[1]: $BypConfig_ph [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PushToOtherModules
{
    my ($BypConfig_ph) = @_;

    ###########################
    # Push to Distab
    ###########################
    {
        my $Byp_DistabEnable_ph;
        # Possible Values: Enable_rba_Byp, Byp_DistabEnable_ph
        if ($$BypConfig_ph{EtkEnable} == 1)
        {
            $Byp_DistabEnable_ph = {'content' => 'Enable_rba_Byp'};
        }
        else
        {
            $Byp_DistabEnable_ph = {'content' => 'Disable_rba_Byp'};
        }

        conf_process::Push( 'rba_Byp',
                            ['rba_Distab','rba_Distab_Pushed','rba_Distab_10_BypEnable'],
                            $Byp_DistabEnable_ph,
                            '/RB/RBA/rba_Distab/EcucModuleDefs'
                          );
    }

    ###########################
    # Push to Svbb
    ###########################
    my $NumSp = 0;
    if ( ($$BypConfig_ph{EtkEnable} == 1) && ($$BypConfig_ph{DistabVersion} == 17) )
    {
        $NumSp = $$BypConfig_ph{Ehooks}{NumServicePoints};
    }
    my $HbbRasternames_pa = GetBypHbbRasternames($BypConfig_ph);
    my $rba_Svbb_90_Pushed_Byp = { rba_Svbb_94_HbbRaster    => $HbbRasternames_pa,
                                   rba_Svbb_95_EhooksNumSp  => {content => $NumSp},
                                 };

    conf_process::Push(
        'rba_Byp',
        ['rba_Svbb','rba_Svbb_90_Pushed_Byp'],
        $rba_Svbb_90_Pushed_Byp,
        "/RB/RBA/rba_Svbb/EcucModuleDefs"
    );

    ###########################
    # Push to Memlay
    ###########################
    {
        # Push to rba_Memlay is done in two steps:
        # - the first time the recoureces for Ehooks are requested
        # - the second time the recources for rba_BypEtk are requested


        if ($$BypConfig_ph{Ehooks}{Enable})
        {
            # calculate Demands to Memlay
            my $EdRamDemand = 0;
            my $EhooksDserapDemand = 0;

            if ($$BypConfig_ph{EtkEnable} == 1)
            {
                # Calculate Space for Vector/Channel for Hooks, which are added by EHooks
                if ($$BypConfig_ph{DistabVersion} == 17)
                {
                    $EdRamDemand += (rba_Byp_Services::AnyToInt($$BypConfig_ph{Ehooks}{NumHooks})*4);
                }
                else
                {
                    $EdRamDemand += (rba_Byp_Services::AnyToInt($$BypConfig_ph{Ehooks}{NumHooks})*2);
                }
            }

            if($$BypConfig_ph{Ehooks}{dSerap} eq 'MAX')
            {
                $EhooksDserapDemand = $$BypConfig_ph{Ehooks}{dSerap};
            }
            else
            {
                $EhooksDserapDemand += rba_Byp_Services::AnyToInt($$BypConfig_ph{Ehooks}{dSerap});
            }

            # Generate push-content
            my $rba_Memlay_Pushed =
            {
                rba_MemLay__KEY => {content => "rba_MemLay"},
                rba_MemLayConfig =>
                {
                    rba_MemLayConfig__KEY      => {content => "rba_MemLayConfig"},
                    rba_MemLay_EdRam_EHooks_Dserap => {content => $EhooksDserapDemand },
                    rba_MemLay_EdRam_FixDemand => {content => $EdRamDemand},
                },
            };

            # Push Easyhooks configuration to Memlay
            conf_process::Push(
                    "rba_Byp",
                    ["rba_MemLay"],
                    $rba_Memlay_Pushed,
                    '/RB/RBA/rba_MemLay/EcucModuleDefs'
            );
        }

        if ($$BypConfig_ph{EtkEnable} == 1)
        {
            my $EdRamDemand = 0;
            # Calculate Space for Vector/Channel for conventional Hooks
            if ($$BypConfig_ph{DistabVersion} == 17)
            {
                $EdRamDemand += $$BypConfig_ph{NumHooks} * 4;
            }
            else
            {
                $EdRamDemand += $$BypConfig_ph{NumHooks} * 2;
            }

            # Generate push-content
            my $rba_Memlay_Pushed =
            {
                rba_MemLay__KEY => {content => "rba_MemLay"},
                rba_MemLayConfig =>
                {
                    rba_MemLayConfig__KEY      => {content => "rba_MemLayConfig"},
                    rba_MemLay_EdRam_FixDemand => {content => $EdRamDemand},
                },
            };

            # Push Easyhooks configuration to Memlay
            conf_process::Push(
                    "rba_Byp",
                    ["rba_MemLay"],
                    $rba_Memlay_Pushed,
                    '/RB/RBA/rba_MemLay/EcucModuleDefs'
            );
        }
    }

    ###########################
    # Push to Reset
    ###########################
    {
        if ($$BypConfig_ph{Enable} ne 'HookBasedBypass_Disable')
        {
            # push to reset rba_Byp_RESET configuration
            conf_process::Push(
                    "rba_Byp",
                    ["rba_Reset"],
                    {   rba_Reset__KEY     => {content => "rba_Reset"},
                        rba_Reset_Config => {rba_Reset_Config__KEY => {content => "rba_Reset_Config"},
                        rba_Reset_ConfData => [( {rba_Reset_ConfData__KEY => {content => "RBA_RESET_RBA_BYP_FINISH_E"  },
                                                  rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                        },
                                                  rba_Reset_Desc          => {content => "Bypass was switched off"},
                                                  rba_Reset_GrpId         => {content => "RBA_RESET_RBA_BYP_E"        },
                                                  rba_Reset_HistBufVis    => {content => "true"                                   },
                                                  rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"             },
                                                 }
                                              )]
                                              },
                    },
                    "/RB/RBA/rba_Reset/EcucModuleDefs"
             );
        }
    }

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# PushToOs: Prepae Push content and push it to OS.
#
# PROC_REQUIRE intention for all required processes is pushed.
#
# Parameters:
# $_[1]: $BypConfig_ph [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PushToOs
{
    my ($BypConfig_ph) = @_;

    ###########################
    # Push to OS
    ###########################
    {
        my @ProcRequire;
        foreach my $ProcName (@{$$BypConfig_ph{ProcRequire}})
        {
            push @ProcRequire, {
                                  'Module' => 'OS',
                                  'content' => $ProcName,
                                };
        }


        if( @ProcRequire != 0)
        {
            conf_process::Push( 'rba_Byp', ["OS", "OS_PROCESS_REQUIRE"], \@ProcRequire);
        }
    }

    return;
}


#----------------------------------------------------------------------------------------------------------------------
# PushToBypAdapt: Prepare Push content and push it to rba_BypAdapt.
#
# Calibration parameters and measurementent entries are pushed to rba_BypAdapt
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PushToBypAdapt
{
    my ($BypConfig) = @_;

    ###########################
    # Push to rba_BypAdapt
    ###########################

    my @Measurements;
    my @CalibrationValues;
    my @CompuMethodsVerb;


    #check if internal/external Bypass is enabled except Ehooks standalone
    if ($$BypConfig{IntEnable} || $$BypConfig{EtkEnable} || $$BypConfig{XcpEnable})
    {
        #################################################
        # @Measurements
        #################################################

        # Push Measurments, which shall be processed byrba_BypAdapt
        foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
        {

            if (   ($$BypConfig{Enable} eq 'HookBasedBypass_Enable') ||
                 ( ($$BypConfig{Enable} eq 'HookBasedBypass_List') && (exists($$BypConfig{HookList}{$Hookname})) )
               )
            {
                my $Hook      = $$BypConfig{Hooks}{$Hookname};
                if (exists $$Hook{MpPre})
                {
                    my $Measurement =
                    {
                        'BYP_PUSHED_MEASUREMENT_SHORTNAME'  => {content=>$$Hook{MpPre}},
                        'BYP_PUSHED_MEASUREMENT_DESC'       => {content=>'Automatic generated Measurement before '.$$Hook{Hooktype}.'ing Bypass-Hook '. $Hookname},
                        'BYP_PUSHED_MEASUREMENT_CATEGORY'   => {content=>'VALUE'},
                        'BYP_PUSHED_MEASUREMENT_SW_ADDR_METHOD_REF'    => {content=>'intRam'},
                        'BYP_PUSHED_MEASUREMENT_SW_BASE_TYPE_REF'      => {content=>$$Hook{Datatype}},
                        'BYP_PUSHED_MEASUREMENT_SW_CALIBRATION_ACCESS' => {content=>'READ-ONLY'},
                        'BYP_PUSHED_MEASUREMENT_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
                        'BYP_PUSHED_MEASUREMENT_SW_COMPU_METHOD_REF'   => {content=>$$Hook{CompuMethod}},
                        'BYP_PUSHED_MEASUREMENT_SW_IMPL_POLICY'        => {content=>'MEASUREMENT-POINT'},
                    };
                    push @Measurements, $Measurement;
                };

                if (exists $$Hook{MpPost})
                {
                    my $Measurement =
                    {
                        'BYP_PUSHED_MEASUREMENT_SHORTNAME' => {content=>$$Hook{MpPost}},
                        'BYP_PUSHED_MEASUREMENT_DESC'       => {content=>'Automatic generated Measurement after '.$$Hook{Hooktype}.'ing Bypass-Hook '. $Hookname},
                        'BYP_PUSHED_MEASUREMENT_CATEGORY'   => {content=>'VALUE'},
                        'BYP_PUSHED_MEASUREMENT_SW_ADDR_METHOD_REF'    => {content=>'intRam'},
                        'BYP_PUSHED_MEASUREMENT_SW_BASE_TYPE_REF'      => {content=>$$Hook{Datatype}},
                        'BYP_PUSHED_MEASUREMENT_SW_CALIBRATION_ACCESS' => {content=>'READ-ONLY'},
                        'BYP_PUSHED_MEASUREMENT_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
                        'BYP_PUSHED_MEASUREMENT_SW_COMPU_METHOD_REF'   => {content=>$$Hook{CompuMethod}},
                        'BYP_PUSHED_MEASUREMENT_SW_IMPL_POLICY'        => {content=>'MEASUREMENT-POINT'},
                    };
                    push @Measurements, $Measurement;
                };
            }
        }

        #################################################
        # @CalibrationValues
        #################################################
        if ($$BypConfig{IntEnable} == 1)
        {
            my $rba_BypInt_adFunc_KWB =
            {
                'BYP_PUSHED_CALIB_SHORTNAME'  => {content=>'rba_BypInt_adFunc_KWB'},
                'BYP_PUSHED_CALIB_DESC'       => {content=>'Address of function that shall be called by internal bypass'},
                'BYP_PUSHED_CALIB_CATEGORY'   => {content=>'VALUE_BLOCK'},
                'BYP_PUSHED_CALIB_SW_ADDR_METHOD_REF'    => {content=>'dir'},
                'BYP_PUSHED_CALIB_SW_BASE_TYPE_REF'      => {content=>'uint32'},
                'BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS' => {content=>'READ-WRITE'},
                'BYP_PUSHED_CALIB_KWB_NUMBER'            => {content=>$$BypConfig{MaxNumFunc}},
                'BYP_PUSHED_CALIB_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
                'BYP_PUSHED_CALIB_SW_COMPU_METHOD_REF'   => {content=>'OneToOne'},
                'BYP_PUSHED_CALIB_SW_RECORD_LAYOUT_REF'  => {content=>'ValA_Wu32'},
            };


            my $rba_BypInt_Hook_KWB =
            {
                'BYP_PUSHED_CALIB_SHORTNAME'  => {content=>'rba_BypInt_Hook_KWB'},
                'BYP_PUSHED_CALIB_DESC'       => {content=>'Select Hook, that shall be bypassed'},
                'BYP_PUSHED_CALIB_CATEGORY'   => {content=>'VALUE_BLOCK'},
                'BYP_PUSHED_CALIB_SW_ADDR_METHOD_REF'    => {content=>'dir'},
                'BYP_PUSHED_CALIB_SW_BASE_TYPE_REF'      => {content=>'uint16'},
                'BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS' => {content=>'READ-WRITE'},
                'BYP_PUSHED_CALIB_KWB_NUMBER'            => {content=>$$BypConfig{MaxNumFunc}},
                'BYP_PUSHED_CALIB_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
                'BYP_PUSHED_CALIB_SW_COMPU_METHOD_REF'   => {content=>'rba_BypInt_SelectHook'},
                'BYP_PUSHED_CALIB_SW_RECORD_LAYOUT_REF'  => {content=>'ValA_Wu16'},
            };

            push @CalibrationValues, $rba_BypInt_adFunc_KWB;
            push @CalibrationValues, $rba_BypInt_Hook_KWB;
        }

        #################################################
        # @CompuMethodsVerb
        #################################################
        if ($$BypConfig{IntEnable} == 1)
        {
            my @Values;

            my $rba_BypInt_SelectHook =
            {
                'BYP_PUSHED_COMPU_METHOD_VERB_SHORTNAME'    => {content=>'rba_BypInt_SelectHook'},
            };

            push @Values,   {   'BYP_PUSHED_COMPU_METHOD_VERB_TEXT'     =>  {content=>'Disable'},
                                'BYP_PUSHED_COMPU_METHOD_VERB_VALUE'    =>  {content=>0},
                            };

            foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
            {
                my $Hook      = $$BypConfig{Hooks}{$Hookname};
                push @Values,   {   'BYP_PUSHED_COMPU_METHOD_VERB_TEXT'     =>  {content=>$$Hook{Hookname}},
                                    'BYP_PUSHED_COMPU_METHOD_VERB_VALUE'    =>  {content=>$$Hook{index}},
                                };
            }

            $$rba_BypInt_SelectHook{BYP_PUSHED_COMPU_METHOD_VERB_VALUES}=\@Values;

            push @CompuMethodsVerb, $rba_BypInt_SelectHook;
        }
    }

    conf_process::Push( 'rba_Byp', ["BYP", "BYP_PUSHED", "BYP_PUSHED_CALIB"],        \@CalibrationValues);
    conf_process::Push( 'rba_Byp', ["BYP", "BYP_PUSHED", "BYP_PUSHED_MEASUREMENT"],  \@Measurements);
    conf_process::Push( 'rba_Byp', ["BYP", "BYP_PUSHED", "BYP_PUSHED_COMPU_METHOD_VERB"], \@CompuMethodsVerb);


    return;
}


#----------------------------------------------------------------------------------------------------------------------
# PushToArxml: Prepare Push content and push it to rba_Arxml.
#
# Calibration parameters and measurementent entries are pushed to arxmlgen
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PushToArxml
{
    my ($BypConfig) = @_;
    BypInt_PushToArxml($BypConfig);
    BypEtk_PushToArxml($BypConfig);
    BypDrv_PushToArxml($BypConfig);
    BypXcp_PushToArxml($BypConfig);

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# BypDrv_PushToArxml: Prepare Push content and push it to rba_Arxml.
#
# Calibration parameters and measurementent entries are pushed to arxmlgen
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub BypDrv_PushToArxml
{
    my ($BypConfig) = @_;


    my @Applicationtypes;
    my @CalibrationParams;
    my @Measurements;
    my @Implementationtypes;
    my @CompuMethodsVerb;

    #check if internal/external Bypass is enabled except Ehooks standalone
    if ( $$BypConfig{IntEnable} || $$BypConfig{EtkEnable} || $$BypConfig{XcpEnable} )
    {

        push @Applicationtypes,
        (
            {   # rba_BypDrv_EcucPrimitive01_u8 --> used for: rba_Byp_stEcuGlobal, rba_BypEtk_ctStepDelaySeg1Byp, rba_BypDrv_MaxLostRaster_C
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_BypDrv_EcucPrimitive01_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
            },

            {   # rba_BypDrv_ApplAdapt_u8 --> used for: *vector/*channel with distab13
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_BypDrv_ApplAdapt_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
                'rba_ArxmlGen_ApplDataTypeRefreshing'     => {
                                                                 'rba_ArxmlGen_ApplDataTypeRefreshCode'     => {'content' => '3'},
                                                                 'rba_ArxmlGen_ApplDataTypeRefreshFactor'   => {'content' => '200'},
                                                             },
            },
            {   # rba_BypDrv_ApplAdapt_u16 --> used for: *vector/*channel with distab17
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_BypDrv_ApplAdapt_u16'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint16 as an application data type (defined via ECUC values, using platform impl. data type)'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'},
                'rba_ArxmlGen_ApplDataTypeRefreshing'     => {
                                                                 'rba_ArxmlGen_ApplDataTypeRefreshCode'     => {'content' => '3'},
                                                                 'rba_ArxmlGen_ApplDataTypeRefreshFactor'   => {'content' => '200'},
                                                             },
            },
            {   # rba_BypDrv_Enable_ten --> used for: rba_BypInt_Enable_C, rba_BypEtk_Enable_C,
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_BypDrv_Enable_ten'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Application type to enable Bypass'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypDrv/rba_BypDrv_Enable_CM'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
            },
        );

        push @CompuMethodsVerb,
        (
            {   # rba_BypDrv_Enable_CM --> used for: rba_BypInt_Enable_C, rba_BypEtk_Enable_C,
                'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_BypDrv_Enable_CM'},
                'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'General method to enable Bypass'},

                'rba_ArxmlGen_CompuMethodTextEntry'      => [
                                                                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypDrv_Disable_E'},
                                                                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '0'},
                                                                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Disable'},
                                                                },
                                                                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypDrv_EnableNow_e'},
                                                                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'EnableNow'},
                                                                },
                                                                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypDrv_EnableAlways_e'},
                                                                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '2'},
                                                                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Enable'},
                                                                },
                                                                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypDrv_EnableAfterReset_e'},
                                                                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '3'},
                                                                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'EnableAfterReset'},
                                                                },
                                                            ]
            },
        );


        push @Implementationtypes,
        {   # rba_BypDrv_EcucTypRef01_u8
            'rba_ArxmlGen_ImplDataType__KEY'          => {'content' => 'rba_BypDrv_EcucTypRef01_u8'},
            'rba_ArxmlGen_ImplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ImplDataTypeLongName'       => {'content' => 'Re-declared uint8 implementation data type'},
            'rba_ArxmlGen_ImplDataTypeBaseRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
        },
        {   # rba_BypDrv_EcucTypRef01_u16
            'rba_ArxmlGen_ImplDataType__KEY'          => {'content' => 'rba_BypDrv_EcucTypRef01_u16'},
            'rba_ArxmlGen_ImplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ImplDataTypeLongName'       => {'content' => 'Re-declared uint16 implementation data type'},
            'rba_ArxmlGen_ImplDataTypeBaseRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'},
        },
        {   # rba_BypDrv_EcucTypRef01_u32
            'rba_ArxmlGen_ImplDataType__KEY'          => {'content' => 'rba_BypDrv_EcucTypRef01_u32'},
            'rba_ArxmlGen_ImplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ImplDataTypeLongName'       => {'content' => 'Re-declared uint32 implementation data type'},
            'rba_ArxmlGen_ImplDataTypeBaseRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'},
        };

        #check if internal/external Bypass is enabled except Ehooks standalone or BypEtk via distab17
        if ( $$BypConfig{IntEnable} || ($$BypConfig{EtkEnable}&&($$BypConfig{DistabVersion} != 17)) || $$BypConfig{XcpEnable} )
        {

            ################################
            # rba_Byp_stEcuGlobal #
            ################################
            push @Measurements,
            {   # e.g. rba_BypEtk_ctStepDelaySeg1Byp
                'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_Byp_stEcuGlobal'},
                'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
                'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
                'rba_ArxmlGen_MeasLongName'         => {'content' => 'Hook Based Bypass-state (Bit0: reserved, Bit1: reserved, Bit2: ETK Bypass activ, Bit3: ETK Bypass waiting, Bit4: Internal Bypass activ, Bit5: Internal Bypass waiting, Bit6: Xcp Bypass activ, Bit7: Xcp Bypass waiting)'},
                'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypDrv/rba_BypDrv_EcucPrimitive01_u8'},
            };

        }

        #check if external Bypass via Distab13 or via Xcp is enabled
        if ( ($$BypConfig{EtkEnable}&&($$BypConfig{DistabVersion} != 17)) || $$BypConfig{XcpEnable} )
        {
            ################################
            # MaxLostRasterCal #
            ################################
            if ($$BypConfig{MaxLostRasterCal})
            {
                push @CalibrationParams,
                (
                    {   # rba_BypDrv_MaxLostRaster_C
                        'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_BypDrv_MaxLostRaster_C'},
                        'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                        'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                        'rba_ArxmlGen_CalParamInitValue'      => {'content' => $$BypConfig{MaxLostRasterValue} },
                        'rba_ArxmlGen_CalParamLongName'       => {'content' => '0-254: max allowed Task delay for Hook Based Bypass, 255: No Monitoring of Task delay'},
                        'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                        'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypDrv/rba_BypDrv_EcucPrimitive01_u8'},
                    },
                );
            }
        }

#        foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
#        {
#            my $Hook      = $$BypConfig{Hooks}{$Hookname};
#
#            my %Types =
#            (
##                float32 =>  { ImplTypeRef => '/AUTOSAR_Platform/ImplementationDataTypes/float32'},
#                float32 =>  { ImplTypeRef => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'},
#                uint32 =>   { ImplTypeRef => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'},
#                sint32 =>   { ImplTypeRef => '/AUTOSAR_Platform/ImplementationDataTypes/sint32'},
#
#                uint16 =>   { ImplTypeRef => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'},
#                sint16 =>   { ImplTypeRef => '/AUTOSAR_Platform/ImplementationDataTypes/sint16'},
#
#                uint8  =>   { ImplTypeRef => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
#                sint8  =>   { ImplTypeRef => '/AUTOSAR_Platform/ImplementationDataTypes/sint8'},
#            );
#
#            if (exists $$Hook{MpPre})
#            {
#                my $ApplicationtypeName = 'rba_BypDrv_ApplDatatype'.$Hookname.'MpPre';
#                my $CompuMethod         = '/RB/RBA/Common/CentralElements/CompuMethods/Identical';
#                #my $CompuMethod         = $$Hook{CompuMethod};
#
#                push @Applicationtypes,
#                {   # rba_BypDrv_EcucPrimitive01_u8
#                    'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => $ApplicationtypeName},
#                    'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
#                    'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
#                    'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive application data type for generated Measurement(defined via ECUC values, using platform impl. data type)'},
#                    'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => $CompuMethod},
#                    'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => $Types{$$Hook{Datatype}}{ImplTypeRef} },
#                };
#
#                push @Measurements,
#                {   # e.g. rba_BypEtk_ctStepDelaySeg1Byp
#                    'rba_ArxmlGen_Measurement__KEY'     => {'content' => $$Hook{MpPre}},
#                    'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
#                    'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
#                    'rba_ArxmlGen_MeasLongName'         => {'content' => 'Automatic generated Measurement before '.$$Hook{Hooktype}.'ing Bypass-Hook '. $Hookname},
#                    'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
#                    'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypDrv/' . $ApplicationtypeName},
#                };
#            }
#
#
#            if (exists $$Hook{MpPost})
#            {
#                my $ApplicationtypeName = 'rba_BypDrv_ApplDatatype'.$Hookname.'MpPost';
#                my $CompuMethod         = '/RB/RBA/Common/CentralElements/CompuMethods/Identical';
#                #my $CompuMethod         = $$Hook{CompuMethod};
#
#
#                push @Applicationtypes,
#                {   # rba_BypDrv_EcucPrimitive01_u8
#                    'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => $ApplicationtypeName},
#                    'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
#                    'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
#                    'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive application data type for generated Measurement(defined via ECUC values, using platform impl. data type)'},
#                    'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => $CompuMethod},
#                    'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => $Types{$$Hook{Datatype}}{ImplTypeRef} },
#                };
#
#                push @Measurements,
#                {   # e.g. rba_BypEtk_ctStepDelaySeg1Byp
#                    'rba_ArxmlGen_Measurement__KEY'     => {'content' => $$Hook{MpPost}},
#                    'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
#                    'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
#                    'rba_ArxmlGen_MeasLongName'         => {'content' => 'Automatic generated Measurement after '.$$Hook{Hooktype}.'ing Bypass-Hook ' . $Hookname},
#                    'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
##                     'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/RBA/rba_BypDrv/ApplicationDataTypes/' . $ApplicationtypeName},
#                    'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypDrv/' . $ApplicationtypeName},
#                };
#            }
#        }




        ################################
        # EnableHookByCalibrationLabel #
        ################################
        if ($$BypConfig{EnableHookByCalibrationLabel} == 1)
        {
            push @CompuMethodsVerb,
            {   # rba_BypDrv_HookEnable_CM
                'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_BypDrv_HookEnable_CM'},
                'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'General method to enable each Bypasshook individually'},

                'rba_ArxmlGen_CompuMethodTextEntry'      => [
                                                                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypDrv_DisableHook_E'},
                                                                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '0'},
                                                                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Disable_Hook_for_Hook_Based_Bypass'},
                                                                },
                                                                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypDrv_EnableHook_E'},
                                                                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Enable_Hook_for_Hook_Based_Bypass'},
                                                                },
                                                            ],
            };

            push @Applicationtypes,
            {   # rba_BypDrv_HookEnable_u8
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_BypDrv_HookEnable_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive application data type for generated Measurement(defined via ECUC values, using platform impl. data type)'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypDrv/rba_BypDrv_HookEnable_CM'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/RB/RBA/rba_BypDrv/ImplementationDataTypes/rba_BypDrv_EcucTypRef01_u8'},
            };

            foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
            {
                my $Hook      = $$BypConfig{Hooks}{$Hookname};

                if (defined ($$Hook{CalLableName}))
                {
                    my $CalParamInitValue;

                    if ($$Hook{CalValue} eq 'rba_BypDrv_DisableHook_e')
                    {
                        $CalParamInitValue= '0';
                    }
                    else
                    {
                        $CalParamInitValue= '1';
                    }

                    push @CalibrationParams,
                    (
                        {   #
                            'rba_ArxmlGen_CalParam__KEY'          => {'content' => $$Hook{CalLableName}},
                            'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                            'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                            'rba_ArxmlGen_CalParamInitValue'      => {'content' => $CalParamInitValue},
                            'rba_ArxmlGen_CalParamLongName'       => {'content' => 'Enable/Disable '.$Hookname.' for Hook Based Bypass'},
                            'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                            'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypDrv/rba_BypDrv_HookEnable_u8'},
                        },
                    );
                }
            }
        }
    }

    ###########################
    # Push to rba_ArxmlGen
    ###########################
    conf_process::Push
    (
        'rba_BypDrv',
        ['rba_ArxmlGen'],
        {
            'rba_ArxmlGen__KEY'  => {'content' => 'rba_ArxmlGen'},
            'rba_ArxmlGen_Comp' =>
            {
                'rba_ArxmlGen_Comp__KEY'          => {'content' => 'rba_BypDrv'},
                'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
                'rba_ArxmlGen_CompId'             => {'content' => '255'},
                'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'false'},
                'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
                'rba_ArxmlGen_CompLongName'       => {'content' => 'General parts of Hook Based Bypass'},
                'rba_ArxmlGen_CompVersionAr'      => {'content' => '4.0.3'},
                'rba_ArxmlGen_CompVersionSw'      => {'content' => '2.0.0'},
                'rba_ArxmlGen_ApplDataType'       => \@Applicationtypes,
                'rba_ArxmlGen_CalParam'           => \@CalibrationParams,
                'rba_ArxmlGen_CompuMethod'        => \@CompuMethodsVerb,
                'rba_ArxmlGen_Measurement'        => \@Measurements,
                'rba_ArxmlGen_ImplDataType'       => \@Implementationtypes,
            },
        },
        '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
    );

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# BypXcp_PushToArxml: Prepare Push content and push it to rba_Arxml.
#
# Calibration parameters and measurementent entries are pushed to arxmlgen
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub BypXcp_PushToArxml
{
    my ($BypConfig) = @_;

    my @Applicationtypes;
    my @CalibrationParams;
    my @Measurements;
    my @Implementationtypes;
    my @CompuMethodsVerb;

    if ($$BypConfig{XcpEnable})
    {
        @Applicationtypes =
        (
            {   # rba_BypXcp_Enable_Appl_u8
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_BypXcp_Enable_Appl_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Applicationtype to enable Xcp Bypass'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypXcp/rba_BypXcp_Enable_CM'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/RB/RBA/rba_BypDrv/ImplementationDataTypes/rba_BypDrv_EcucTypRef01_u8'},
            },
        );

        push @CompuMethodsVerb,
        {   # rba_BypXcp_Enable_CM
            'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_BypXcp_Enable_CM'},
            'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
            'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod to enable XCP Bypass Raster'},


            'rba_ArxmlGen_CompuMethodTextEntry'      => [
                                                            { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypXcp_Disable_E'},
                                                              'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '0'},
                                                              'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                              'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Disable'},
                                                            },
                                                            { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypXcp_EnableNow_E'},
                                                              'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '1'},
                                                              'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                              'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Enable_Now'},
                                                            },
                                                            { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypXcp_Enable_E'},
                                                              'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '2'},
                                                              'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                              'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Enable'},
                                                            },
                                                        ]
        };

        @CalibrationParams =
        (
            {   # rba_BypXcp_Enable_C
                'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_BypXcp_Enable_C'},
                'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_CalParamInitValue'      => {'content' => '0'},
                'rba_ArxmlGen_CalParamLongName'       => {'content' => 'Enable Xcp Bypass'},
                'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypXcp/rba_BypXcp_Enable_Appl_u8'},
            },
        );
    }

    my $rba_ArxmlGen_CompContent=
    {
        'rba_ArxmlGen_Comp__KEY'          => {'content' => 'rba_BypXcp'},
        'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompId'             => {'content' => '255'},
        'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'       => {'content' => 'Xcp specific parts of Hook Based Bypass'},
        'rba_ArxmlGen_CompVersionAr'      => {'content' => '4.0.3'},
        'rba_ArxmlGen_CompVersionSw'      => {'content' => '2.0.0'},
        'rba_ArxmlGen_ApplDataType'       => \@Applicationtypes,
        'rba_ArxmlGen_CalParam'           => \@CalibrationParams,
        'rba_ArxmlGen_CompuMethod'        => \@CompuMethodsVerb,
        'rba_ArxmlGen_Measurement'        => \@Measurements,
        'rba_ArxmlGen_ImplDataType'       => \@Implementationtypes,
    };

    if ($$BypConfig{XcpEnable})
    {
        $$rba_ArxmlGen_CompContent{rba_ArxmlGen_CompMappingSetRef}  = {'content' => '/RB/RBA/rba_BypDrv/DataTypeMappingSets/DataTypeMappingSet'};
    }

    ###########################
    # Push to rba_ArxmlGen
    ###########################
    conf_process::Push
    (
        'rba_BypXcp',
        ['rba_ArxmlGen'],
        {
            'rba_ArxmlGen__KEY' => {'content' => 'rba_ArxmlGen'},
            'rba_ArxmlGen_Comp' => $rba_ArxmlGen_CompContent,
        },
        '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
    );

    return;
}


#----------------------------------------------------------------------------------------------------------------------
# BypInt_PushToArxml: Prepare Push content and push it to rba_Arxml.
#
# Calibration parameters and measurementent entries are pushed to arxmlgen
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub BypInt_PushToArxml
{
    my ($BypConfig) = @_;

    my @Applicationtypes;
    my @CalibrationParams;
    my @Measurements;
    my @Implementationtypes;
    my @CompuMethodsVerb;

    if ($$BypConfig{IntEnable})
    {
        my @SelectHookValues =
        (
            { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypInt_HookDisable_E'},
              'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '0'},
              'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
              'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Disable'},
            },
        );

        foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
        {
            my $Hook      = $$BypConfig{Hooks}{$Hookname};
            push @SelectHookValues,
            { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypInt_'.$$Hook{Hookname}.'_E'},
              'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => $$Hook{index}},
              'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
              'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $$Hook{Hookname}},
            };
        };

        push @CompuMethodsVerb,
        {   # rba_BypInt_SelectHook_CM
            'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_BypInt_SelectHook_CM'},
            'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
            'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod to selectHooks for internal (vfg) Bypass'},
            'rba_ArxmlGen_CompuMethodTextEntry'      => \@SelectHookValues,
        };

        @CalibrationParams =
        (
            {   # rba_BypInt_Enable_C
                'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_BypInt_Enable_C'},
                'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_CalParamInitValue'      => {'content' => '0'},
                'rba_ArxmlGen_CalParamLongName'       => {'content' => 'Enable internal Bypass for VFG (0: not active; 1: start internal bypass, if value was zero before; 2: start internal bypass immediately; 3: Start internal bypass after reset of ECU)'},
                'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                'rba_ArxmlGen_CalParamApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_BypDrv/ApplicationDataTypes/rba_BypDrv_Enable_ten'},
            },
        );
    }

    my $rba_ArxmlGen_CompContent=
    {
        'rba_ArxmlGen_Comp__KEY'          => {'content' => 'rba_BypInt'},
        'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompId'             => {'content' => '255'},
        'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'       => {'content' => 'Vfg specific parts of Hook Based Bypass'},
        'rba_ArxmlGen_CompVersionAr'      => {'content' => '4.0.3'},
        'rba_ArxmlGen_CompVersionSw'      => {'content' => '2.0.0'},
        'rba_ArxmlGen_ApplDataType'       => \@Applicationtypes,
        'rba_ArxmlGen_CalParam'           => \@CalibrationParams,
        'rba_ArxmlGen_CompuMethod'        => \@CompuMethodsVerb,
        'rba_ArxmlGen_Measurement'        => \@Measurements,
        'rba_ArxmlGen_ImplDataType'       => \@Implementationtypes,
    };

    if ($$BypConfig{IntEnable})
    {
        $$rba_ArxmlGen_CompContent{rba_ArxmlGen_CompMappingSetRef}  = {'content' => '/RB/RBA/rba_BypDrv/DataTypeMappingSets/DataTypeMappingSet'};
    }


    ###########################
    # Push to rba_ArxmlGen
    ###########################
    conf_process::Push
    (
        'rba_BypInt',
        ['rba_ArxmlGen'],
        {
            'rba_ArxmlGen__KEY' => {'content' => 'rba_ArxmlGen'},
            'rba_ArxmlGen_Comp' => $rba_ArxmlGen_CompContent,
        },
        '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
    );

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# BypEtk_PushToArxml: Prepare Push content and push it to rba_Arxml.
#
# Calibration parameters and measurementent entries are pushed to arxmlgen
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub BypEtk_PushToArxml
{
    my ($BypConfig) = @_;

    my @Applicationtypes;
    my @CalibrationParams;
    my @Measurements;
    my @Implementationtypes;
    my @CompuMethodsVerb;

    if ($$BypConfig{EtkEnable})
    {
        my $VectorChannelApplDataType = '';
        my $VectorChannelImplDataType = '';

        my $VectorName= '';
        my $ChannelName= '';

        if ($$BypConfig{DistabVersion} != 17)
        {
            # Distab_v13

            $VectorChannelApplDataType = '/RB/RBA/rba_BypDrv/ApplicationDataTypes/rba_BypDrv_ApplAdapt_u8';
            $VectorChannelImplDataType = '/RB/RBA/rba_BypDrv/ImplementationDataTypes/rba_BypDrv_EcucTypRef01_u8';
            $VectorName    = 'Vector_u8';
            $ChannelName   = 'Channel_u8';

            @Applicationtypes =
            (
                {   # rba_BypEtk_EnableRasterAppl_u8
                    'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_BypEtk_EnableRasterAppl_u8'},
                    'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                    'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                    'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Enable Bypass-Raster'},
                    'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypEtk/rba_BypEtk_EnableRaster_CM'},
                    'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/RB/RBA/rba_BypDrv/ImplementationDataTypes/rba_BypDrv_EcucTypRef01_u8'},
                },
            );

            @CompuMethodsVerb =
            (
                {   # rba_BypEtk_EnableRaster_CM
                    'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_BypEtk_EnableRaster_CM'},
                    'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                    'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod to enable Bypass Raster'},


                    'rba_ArxmlGen_CompuMethodTextEntry'      => [
                                                                    { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypEtk_DisableRaster_E'},
                                                                      'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '0'},
                                                                      'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                      'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'DisableBypassRaster'},
                                                                    },
                                                                    { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_BypEtk_EnableRaster_E'},
                                                                      'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '1'},
                                                                      'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                      'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'EnableBypassRaster'},
                                                                    },
                                                                ]
                },
            );

            @CalibrationParams =
            (
                {   # rba_BypEtk_Enable_C
                    'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_BypEtk_Enable_C'},
                    'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                    'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                    'rba_ArxmlGen_CalParamInitValue'      => {'content' => '0'},
                    'rba_ArxmlGen_CalParamLongName'       => {'content' => 'Enable ETK-Bypass (0: not active; 1: start ETK-Bypass, if value was zero before; 2: start ETK-Bypass immediately; 3: Start Etk-Bypass after Reset of ECU)'},
                    'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                    'rba_ArxmlGen_CalParamApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_BypDrv/ApplicationDataTypes/rba_BypDrv_Enable_ten'},
                },
            );

            # Loop over all Distab-Raster
            foreach my $RasterName (sort (keys %{$$BypConfig{ProcessedRaster}}))
            {
                push @CalibrationParams,
                {   # e.g. rba_BypEtk_Seg1BypStimuli_C
                    'rba_ArxmlGen_CalParam__KEY'          => {'content' => $$BypConfig{ProcessedRaster}{$RasterName}{CalLabel}},
                    'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                    'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                    'rba_ArxmlGen_CalParamInitValue'      => {'content' => '0'},
                    'rba_ArxmlGen_CalParamLongName'       => {'content' => "Enable $RasterName Bypass-Raster"},
                    'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                    'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypEtk/rba_BypEtk_EnableRasterAppl_u8'},
                };


                push @Measurements,
                {   # e.g. rba_BypEtk_ctStepDelaySeg1Byp
                    'rba_ArxmlGen_Measurement__KEY'     => {'content' => $$BypConfig{ProcessedRaster}{$RasterName}{ctStepDelay}},
                    'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
                    'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
                    'rba_ArxmlGen_MeasLongName'         => {'content' => "Task delay counter for $RasterName of ETK-Bypass"},
                    'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                    'rba_ArxmlGen_MeasApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_BypDrv/ApplicationDataTypes/rba_BypDrv_EcucPrimitive01_u8'},
                };
            }
        }
        # end of distab13-handling
        else
        {
            # Distab 17
            $VectorChannelApplDataType = '/RB/RBA/rba_BypDrv/ApplicationDataTypes/rba_BypDrv_ApplAdapt_u16';
            $VectorChannelImplDataType = '/RB/RBA/rba_BypDrv/ImplementationDataTypes/rba_BypDrv_EcucTypRef01_u16';
            $VectorName    = 'Vector_u16';
            $ChannelName   = 'Channel_u16';

        }

        push @Applicationtypes,
        {   # rba_BypEtk_TabStructAppl_tst
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_BypEtk_TabStructAppl_tst'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Struct'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Value must not be changed manually. This is done automatically by Ascet/Intecrio.'},
            'rba_ArxmlGen_ApplDataTypeImplOwnRef'     => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypEtk/rba_BypEtk_TabStructImpl_tst'},
            'rba_ArxmlGen_ApplDataTypeSub'            => [
                                                            { 'rba_ArxmlGen_ApplDataTypeSub__KEY'         => {'content' => $VectorName},
                                                              'rba_ArxmlGen_ApplDataTypeSubXPrimitiveRef' => {'content' => $VectorChannelApplDataType},
                                                            },
                                                            { 'rba_ArxmlGen_ApplDataTypeSub__KEY'         => {'content' => $ChannelName},
                                                              'rba_ArxmlGen_ApplDataTypeSubXPrimitiveRef' => {'content' => $VectorChannelApplDataType},
                                                            },
                                                         ]
        };

        push @Implementationtypes,
        {   # rba_BypEtk_TabStructImpl_tst
            'rba_ArxmlGen_ImplDataType__KEY'          => {'content' => 'rba_BypEtk_TabStructImpl_tst'},
            'rba_ArxmlGen_ImplDataTypeCategory'       => {'content' => 'Struct'},
            'rba_ArxmlGen_ImplDataTypeLongName'       => {'content' => 'Re-declared rba_BypEtk_TabStructAppl_tst implementation data type'},
            'rba_ArxmlGen_ImplDataTypeSub'            => [
                                                            { 'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => $VectorName},
                                                              'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => $VectorChannelImplDataType},
                                                            },
                                                            { 'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => $ChannelName},
                                                              'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => $VectorChannelImplDataType},
                                                            },
                                                         ]
        };

        # Loop over all Hooks
        foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
        {
            my $Hook      = $$BypConfig{Hooks}{$Hookname};

            push @CalibrationParams,
            {   # e.g. rba_BypEtk_TestCD_Byp_TestHook_N_Rpl_s16_bypassNEU
                'rba_ArxmlGen_CalParam__KEY'              => {'content' => $$Hook{StructName}},
                'rba_ArxmlGen_CalParamCategory'           => {'content' => 'Struct'},
                'rba_ArxmlGen_CalParamDispFormat'         => {'content' => '%5.1f'},
                'rba_ArxmlGen_CalParamLongName'           => {'content' => 'Value must not be changed manually. This is done automatically by Ascet/Intecrio'},
                'rba_ArxmlGen_CalParamAddrMethodRef'      => {'content' => '/RB/RBA/Common/rba_Byp/SwAddrMethods/RBA_BYP_ADAPTIVECALIB'},
                'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_BypEtk/rba_BypEtk_TabStructAppl_tst'},
                'rba_ArxmlGen_CalParamInit'               => [
                                                                { 'rba_ArxmlGen_CalParamInit__KEY' => {'content' => $VectorName},
                                                                  'rba_ArxmlGen_CalParamInitValue' => {'content' => '0'},
                                                                },
                                                                { 'rba_ArxmlGen_CalParamInit__KEY' => {'content' => $ChannelName},
                                                                  'rba_ArxmlGen_CalParamInitValue' => {'content' => '0'},
                                                                },
                                                             ]
            };
        }
    }


    my $rba_ArxmlGen_CompContent=
    {
        'rba_ArxmlGen_Comp__KEY'          => {'content' => 'rba_BypEtk'},
        'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompId'             => {'content' => '255'},
        'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'       => {'content' => 'Etk specific parts of Hook Based Bypass'},
        'rba_ArxmlGen_CompVersionAr'      => {'content' => '4.0.3'},
        'rba_ArxmlGen_CompVersionSw'      => {'content' => '2.0.0'},
        'rba_ArxmlGen_ApplDataType'       => \@Applicationtypes,
        'rba_ArxmlGen_CalParam'           => \@CalibrationParams,
        'rba_ArxmlGen_CompuMethod'        => \@CompuMethodsVerb,
        'rba_ArxmlGen_Measurement'        => \@Measurements,
        'rba_ArxmlGen_ImplDataType'       => \@Implementationtypes,
    };

    if ($$BypConfig{EtkEnable})
    {
        $$rba_ArxmlGen_CompContent{rba_ArxmlGen_CompMappingSetRef}  = {'content' => '/RB/RBA/rba_BypDrv/DataTypeMappingSets/DataTypeMappingSet'};
    }

    ###########################
    # Push to rba_ArxmlGen
    ###########################
    conf_process::Push
    (
        'rba_BypEtk',
        ['rba_ArxmlGen'],
        {
            'rba_ArxmlGen__KEY' => {'content' => 'rba_ArxmlGen'},
            'rba_ArxmlGen_Comp' => $rba_ArxmlGen_CompContent,
        },
        '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
    );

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

    # require the rba_Byp submodules
    RequireRbaBypModules($path_scripts_s);

    ###################################################
    # Create Paths to all generated files and inputfiles
    ###################################################

    #BypXcp
    my $rba_BypXcp_Cfg_c_FileName_s           = $path_csources_s. 'rba_BypXcp_Cfg.c';
    my $rba_BypXcp_Cfg_c_TemplateName_s       = $path_scripts_s. 'rba_Byp_XcpCfg.ct';

    #BypInt
    my $rba_BypInt_Cfg_rba_Byp_FileName_s     = $path_headers_s. 'rba_BypInt_Cfg_rba_Byp.h';
    my $rba_BypInt_Cfg_rba_Byp_TemplateName_s = $path_scripts_s. 'rba_Byp_IntCfgRbaByp.ht';

    #BypEhooks
    my $rba_BypEhooks_Prv_Cfg_h_FileName_s      = $path_headers_s. 'rba_BypEhooks_Prv_Cfg.h';
    my $rba_BypEhooks_Prv_Cfg_h_TemplateName_s  = $path_scripts_s. 'rba_Byp_EhooksPrvCfg.ht';

    my $rba_BypEhooks_Cfg_c_FileName_s          = $path_csources_s. 'rba_BypEhooks_Cfg.c';
    my $rba_BypEhooks_Cfg_c_TemplateName_s      = $path_scripts_s. 'rba_Byp_EhooksCfg.ct';

    my $rba_BypEhooks_Export_FileName_s         = $path_export_s. 'rba_BypEhooks_Export.xml';
    my $rba_BypEhooks_Export_xt_FileName_s      = $path_scripts_s. 'rba_Byp_EhooksExport.xt';

    #BypEtk
    my $rba_BypEtk_Cfg_c_FileName_s           = $path_csources_s. 'rba_BypEtk_Cfg.c';
    my $rba_BypEtk_Cfg_c_TemplateName_s       = $path_scripts_s.  'rba_Byp_EtkCfg.ct';

    my $rba_BypEtk_CalPrms_Cfg_c_FileName_s     = $path_csources_s. 'rba_BypEtk_Cfg_CalPrms.c';
    my $rba_BypEtk_CalPrms_Cfg_c_TemplateName_s = $path_scripts_s.  'rba_Byp_EtkCfgCalPrms.ct';

    my $rba_BypEtk_Prv_CalPrms_Cfg_h_FileName_s     = $path_headers_s.  'rba_BypEtk_Prv_Cfg_CalPrms.h';
    my $rba_BypEtk_Prv_CalPrms_Cfg_h_TemplateName_s = $path_scripts_s.  'rba_Byp_EtkPrvCfgCalPrms.ht';

    my $rba_BypEtk_Cfg_rba_Byp_h_FileName_s     = $path_headers_s.  'rba_BypEtk_Cfg_rba_Byp.h';
    my $rba_BypEtk_Cfg_rba_Byp_h_TemplateName_s = $path_scripts_s.  'rba_Byp_EtkCfgRbaByp.ht';

    #BypDrv
    my $rba_BypDrv_Cfg_h_FileName_s     = $path_headers_s. 'rba_BypDrv_Cfg.h';
    my $rba_BypDrv_Cfg_h_TemplateName_s = $path_scripts_s. 'rba_Byp_DrvCfg.ht';

    my $rba_BypDrv_Cfg_CalPrms_h_FileName_s     = $path_headers_s. 'rba_BypDrv_Cfg_CalPrms.h';
    my $rba_BypDrv_Cfg_CalPrms_h_TemplateName_s = $path_scripts_s. 'rba_Byp_DrvCfgCalPrms.ht';

    my $rba_BypDrv_Cfg_CalPrms_c_FileName_s     = $path_csources_s. 'rba_BypDrv_Cfg_CalPrms.c';
    my $rba_BypDrv_Cfg_CalPrms_c_TemplateName_s = $path_scripts_s.  'rba_Byp_DrvCfgCalPrms.ct';

    my $rba_BypDrv_Cfg_MCSupport_xmt_FileName_s     = $path_csources_s. 'rba_BypDrv_Cfg_MCSupport.arxml';
    my $rba_BypDrv_Cfg_MCSupport_xmt_TemplateName_s = $path_scripts_s.  'rba_Byp_DrvCfgMCSupport.xt';

    #Byp
    my $rba_Byp_Cfg_h_FileName_s        = $path_headers_s. 'rba_Byp_Cfg.h';
    my $rba_Byp_Cfg_h_TemplateName_s    = $path_scripts_s. 'rba_Byp_Cfg.ht';
    my $Byp_export_FileName_s  = $path_export_s.  'rba_Byp_Export.xml';
    my $Byp_xt_FileName_s      = $path_scripts_s. 'rba_Byp_Export.xt';
    my $Byp_report_FileName_s  = $path_report_s.  'rba_Byp_Report.txt';
    my $Byp_rt_FileName_s      = $path_scripts_s. 'rba_Byp_Report.rt';
    my $Byp_HookReport_FileName_s  = $path_report_s.  'rba_Byp_HookReport.txt';
    my $Byp_A2l_FileName_s     = $path_report_s.  'rba_Byp_A2lSnipplet.txt';
    my $Byp_A2t_FileName_s     = $path_scripts_s. 'rba_Byp_A2lSnipplet.rt';

    # Get current function name
    my $nameAction_s = (caller(0))[3];
    my $BypConfig_ph;

    #Initialize error and warning information
    $BypConfig_ph = IniGeneralConfiguration($BypConfig_ph);

    # Get the ECUC values for this module
    my $ecuc_ph;
    $ecuc_ph = conf_process::Pop("rba_Byp");

    my $xMcu_ph      = conf_process::Pop("Mcu");
    my $MachineFam_s = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
    # Check if there is rba_Byp configuration available
    if(defined $ecuc_ph)
    {
        # Evaluate the ECUC values for this module
        $BypConfig_ph = GetGeneralConfig($ecuc_ph, $BypConfig_ph);

        $$BypConfig_ph{MachineFam} = $MachineFam_s;
        if ($$BypConfig_ph{Enable} ne 'HookBasedBypass_Disable')
        {
            $BypConfig_ph = Process_Configuration($BypConfig_ph);
            PushToOs($BypConfig_ph);
        }
    }
    else
    {
        $$BypConfig_ph{Errors} = rba_Byp_Services::AddError('No Byp configuration present existing.',$$BypConfig_ph{Errors});
    }

    ###################################################
    # Write the filled out template to the output file
    ###################################################
    # Byp
    conf_process::GenerateFile($rba_Byp_Cfg_h_FileName_s,                   rba_Byp_Generate::Generate_rba_Byp_Cfg_h                  ( $rba_Byp_Cfg_h_TemplateName_s,                   $BypConfig_ph ));
    conf_process::GenerateFile($Byp_export_FileName_s,                      rba_Byp_Generate::GenerateExport                          ( $Byp_xt_FileName_s,                              $BypConfig_ph ));
    conf_process::GenerateFile($Byp_report_FileName_s,                      rba_Byp_Generate::GenerateReport                          ( $Byp_rt_FileName_s,                              $BypConfig_ph));
    conf_process::GenerateFile($Byp_HookReport_FileName_s,                  rba_Byp_Generate::GenerateHookReport                      (                                                  $BypConfig_ph));
    conf_process::GenerateFile($Byp_A2l_FileName_s,                         rba_Byp_Generate::GenerateA2lSnipplet                     ( $Byp_A2t_FileName_s,                             $BypConfig_ph));

    # BypEhooks
    conf_process::GenerateFile($rba_BypEhooks_Cfg_c_FileName_s,             rba_Byp_Generate::Generate_rba_BypEhooks_Cfg_c            ( $rba_BypEhooks_Cfg_c_TemplateName_s,             $$BypConfig_ph{Ehooks} ));
    conf_process::GenerateFile($rba_BypEhooks_Prv_Cfg_h_FileName_s,         rba_Byp_Generate::Generate_rba_BypEhooks_Prv_Cfg_h        ( $rba_BypEhooks_Prv_Cfg_h_TemplateName_s,         $$BypConfig_ph{Ehooks} ));
    conf_process::GenerateFile($rba_BypEhooks_Export_FileName_s,            rba_Byp_Generate::Generate_rba_BypEhooks_Export_xml       ( $rba_BypEhooks_Export_xt_FileName_s,             $BypConfig_ph ));

    # BypDrv
    conf_process::GenerateFile($rba_BypDrv_Cfg_h_FileName_s,             rba_Byp_Generate::Generate_rba_BypDrv_Cfg_h            ( $rba_BypDrv_Cfg_h_TemplateName_s,             $BypConfig_ph ));
    conf_process::GenerateFile($rba_BypDrv_Cfg_CalPrms_h_FileName_s,     rba_Byp_Generate::Generate_rba_BypDrv_Cfg_CalPrms_h    ( $rba_BypDrv_Cfg_CalPrms_h_TemplateName_s,     $BypConfig_ph ));
    conf_process::GenerateFile($rba_BypDrv_Cfg_CalPrms_c_FileName_s,     rba_Byp_Generate::Generate_rba_BypDrv_Cfg_CalPrms_c    ( $rba_BypDrv_Cfg_CalPrms_c_TemplateName_s,     $BypConfig_ph ));
    conf_process::GenerateFile($rba_BypDrv_Cfg_MCSupport_xmt_FileName_s, rba_Byp_Generate::Generate_rba_BypDrv_Cfg_MCSupport_arxml ( $rba_BypDrv_Cfg_MCSupport_xmt_TemplateName_s,     $BypConfig_ph ));

    # BypInt
    conf_process::GenerateFile($rba_BypInt_Cfg_rba_Byp_FileName_s,       rba_Byp_Generate::Generate_rba_BypInt_Cfg_rba_Byp_h    ( $rba_BypInt_Cfg_rba_Byp_TemplateName_s,    $BypConfig_ph));

    # BypXcp
    conf_process::GenerateFile($rba_BypXcp_Cfg_c_FileName_s,             rba_Byp_Generate::Generate_rba_BypXcp_Cfg_c            ( $rba_BypXcp_Cfg_c_TemplateName_s,    $BypConfig_ph));

    # BypEtk
    conf_process::GenerateFile($rba_BypEtk_Cfg_c_FileName_s,             rba_Byp_Generate::Generate_rba_BypEtk_Cfg_c            ( $rba_BypEtk_Cfg_c_TemplateName_s,             $BypConfig_ph));
    conf_process::GenerateFile($rba_BypEtk_CalPrms_Cfg_c_FileName_s,     rba_Byp_Generate::Generate_rba_BypEtk_Cfg_CalPrms_c    ( $rba_BypEtk_CalPrms_Cfg_c_TemplateName_s,     $BypConfig_ph));
    conf_process::GenerateFile($rba_BypEtk_Prv_CalPrms_Cfg_h_FileName_s, rba_Byp_Generate::Generate_rba_BypEtk_Prv_Cfg_CalPrms_h( $rba_BypEtk_Prv_CalPrms_Cfg_h_TemplateName_s, $BypConfig_ph));
    conf_process::GenerateFile($rba_BypEtk_Cfg_rba_Byp_h_FileName_s,     rba_Byp_Generate::Generate_rba_BypEtk_Cfg_rba_Byp_h    ( $rba_BypEtk_Cfg_rba_Byp_h_TemplateName_s,     $BypConfig_ph));


    #########################################################################
    # Push to Arxml to generate calibration labels and measurment entries
    #########################################################################
    PushToArxml($BypConfig_ph);
    PushToBypAdapt($BypConfig_ph);

    ############################################################
    # break BCT, if there has been some configuration errors
    ############################################################
    if ( $$BypConfig_ph{Errors}{NumErrors} > 0 )
    {
        my $ErrorText = "\nError in $nameAction_s:\n";
        foreach my $Message  (@{$$BypConfig_ph{Errors}{Messages}})
        {
            $ErrorText .= "$Message\n";
        }
        conf_process::Exit($ErrorText);
    }

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneralConfig: Get general configuration of rba_Byp
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> refernece to ECUC-values which wehere provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneralConfig
{
    my ($ecuc_ph_temp, $GeneralConfig_ph_temp) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyEcuc_ph          = clone ($ecuc_ph_temp);
    my $MyGeneralConfig_ph = clone ($GeneralConfig_ph_temp);

    ###############################################################
    # Get values from EcuC-Values configuration files
    ###############################################################

    #rba_Byp_02_DevErrorDetect
    if (conf_process::GetBoolean($$MyEcuc_ph{rba_Byp_01_General}{rba_Byp_02_DevErrorDetect}{content}))
    {
        $$MyGeneralConfig_ph{DevErrorDetect} = 'STD_ON';
    }
    else
    {
        $$MyGeneralConfig_ph{DevErrorDetect} = 'STD_OFF';
    }

    # rba_Byp_03_VersionInfoApi
    if (conf_process::GetBoolean($$MyEcuc_ph{rba_Byp_01_General}{rba_Byp_03_VersionInfoApi}{content}))
    {
        $$MyGeneralConfig_ph{VersionInfoApi} = 'STD_ON';
    }
    else
    {
        $$MyGeneralConfig_ph{VersionInfoApi} = 'STD_OFF';
    }

    # rba_Byp_10_Enable
    $$MyGeneralConfig_ph{Enable} = $$MyEcuc_ph{rba_Byp_01_General}{rba_Byp_10_Enable}{content};

    ############################################
    #Get Easyhooks-configuration, if Bypass is enabled
    ############################################

    if ( (exists ($$MyEcuc_ph{rba_Byp_01_General}{rba_Byp_52_Ehooks}) ) && ($$MyGeneralConfig_ph{Enable} ne 'HookBasedBypass_Disable') )
    {
        ($$MyGeneralConfig_ph{Ehooks},$$MyGeneralConfig_ph{Errors}, $$MyGeneralConfig_ph{Warnings})
            = rba_Byp_GetConfig::Get_BypEhooksConfiguration (  $$MyEcuc_ph{rba_Byp_01_General}{rba_Byp_52_Ehooks},
                                                                  $$MyGeneralConfig_ph{Errors},
                                                                  $$MyGeneralConfig_ph{Warnings}
                                                               );
    }
    else
    {
        $$MyGeneralConfig_ph{Ehooks}{Enable} = 0;
    }

    ############################################
    #Get -configuration
    ############################################
    $MyGeneralConfig_ph
        = rba_Byp_GetConfig::Get_BypConfiguration (   $$MyEcuc_ph{rba_Byp_01_General},
                                                         $$MyEcuc_ph{rba_Byp_80_Pushed},
                                                         $MyGeneralConfig_ph
                                                     );
    $MyGeneralConfig_ph
        = rba_Byp_GetConfig::Get_BypIpConfiguration ( $$MyEcuc_ph{rba_Byp_70_Ip},
                                                         $MyGeneralConfig_ph
                                                       );


    # check, if bypass is still enabled.
    $MyGeneralConfig_ph = rba_Byp_GetConfig::VerifyHookConfiguration($MyGeneralConfig_ph);

    return $MyGeneralConfig_ph;
}

#----------------------------------------------------------------------------------------------------------------------
# Process_Configuration: e.g. generate names of variables, calibration values, ....
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> refernece to ECUC-values which wehere provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub Process_Configuration
{
    my ($GivenGeneralConfig) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $GeneralConfig = clone ($GivenGeneralConfig);

    ###############################################################
    # Call all bypass-types
    ###############################################################
    if ($$GeneralConfig{Enable} ne 'HookBasedBypass_Disable')
    {
        $GeneralConfig = rba_Byp_GetConfig::Process_BypConfiguration($GeneralConfig);
    }
    $$GeneralConfig{ProcRequire} = rba_Byp_GetConfig::GetAllProcRequire($GeneralConfig);


    return $GeneralConfig;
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

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyEcucGeneral_ph = clone($ecucGeneral_ph);

    # Initilize Errors Information
    my @ErrorMessages;
    $$MyEcucGeneral_ph{Errors}{NumErrors} = 0;
    $$MyEcucGeneral_ph{Errors}{Messages}  = \@ErrorMessages;

    # Initilize Warning Information
    my @WarningMessages;
    $$MyEcucGeneral_ph{Warnings}{NumWarnings} = 0;
    $$MyEcucGeneral_ph{Warnings}{Messages}    = \@WarningMessages;

    return $MyEcucGeneral_ph;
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
