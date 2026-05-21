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

package rba_Svbb_EcucProc;


use strict;
use warnings;
use conf_process;
use Clone qw(clone);
use POSIX qw(ceil);


use constant MAX_NUM_TRIGGER => 250;


#----------------------------------------------------------------------------------------------------------------------
# RequireRbaSvbbModules: require and import all submodules of rba_Svbb
#
# Parameters:
# $_[1]: path to submodules
#----------------------------------------------------------------------------------------------------------------------
sub RequireRbaSvbbModules
{
    my ($path_scripts_s) = @_;

    require $path_scripts_s . "rba_Svbb_Services.pm";
    import rba_Svbb_Services;

    require $path_scripts_s . "rba_Svbb_Generate.pm";
    import rba_Svbb_Generate;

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

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# PushToOtherModules: Generate Pushes to other PErl or OAW modules
#
# Parameters:
# $_[1]: General confiuration[IN]
# return: none
#----------------------------------------------------------------------------------------------------------------------
sub PushToOtherModules
{
    my ($SvbbConfig_ph) = @_;

    ###########################################
    # PUSH TO OS
    ###########################################
    # shall at least one process be replaced?
    if ($$SvbbConfig_ph{Enable})
    {
        my @ReplProcesses = @{$$SvbbConfig_ph{ReplProcess}};

        if (scalar(@ReplProcesses) > 0)
        {
            # Push to Processes to Replace to OS
            conf_process::Push
            (
                'rba_Svbb',
                ['rba_OsShell'],
                {
                    'rba_OsShell__KEY' => {'content' => 'rba_OsShell'},
                    'rba_OsShell_ReplaceProcess' => \@ReplProcesses,
                },
                '/RB/RBA/rba_OsShell/EcucModuleDefs'
            );
        }
    }

    ###########################
    # Push ProcRequire to OS
    ###########################
    if ($$SvbbConfig_ph{Enable})
    {
        my @ProcRequire;

        foreach my $ProcName (@{$$SvbbConfig_ph{ProcRequire}})
        {
            push @ProcRequire, {
                                  'Module' => 'OS',
                                  'content' => $ProcName,
                                };
        }

        if( @ProcRequire != 0)
        {
            conf_process::Push( 'rba_Svbb', ["OS", "OS_PROCESS_REQUIRE"], \@ProcRequire);
        }
    }

    ###########################
    # Push EtkEnable to Distab
    ###########################
    my $Svbb_DistabEnable_ph;

    if ($$SvbbConfig_ph{EtkEnable})
    {
        $Svbb_DistabEnable_ph = {'content' => 'Enable_rba_Svbb'};
    }
    else
    {
        $Svbb_DistabEnable_ph = {'content' => 'Disable_rba_Svbb'};
    }

    conf_process::Push( 'rba_Svbb',
                        ['rba_Distab','rba_Distab_Pushed','rba_Distab_11_SvbbEnable'],
                        $Svbb_DistabEnable_ph,
                        '/RB/RBA/rba_Distab/EcucModuleDefs'
                      );


    ###########################
    # Push to Reset
    ###########################
    if ($$SvbbConfig_ph{Enable})
    {
        # push to reset rba_Byp_RESET configuration
        conf_process::Push(
                "rba_Svbb",
                ["rba_Reset"],
                {   rba_Reset__KEY     => {content => "rba_Reset"},
                    rba_Reset_Config => {rba_Reset_Config__KEY => {content => "rba_Reset_Config"},
                    rba_Reset_ConfData => [( {rba_Reset_ConfData__KEY => {content => "RBA_RESET_RBA_SVBB_FINISH_E"  },
                                              rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                        },
                                              rba_Reset_Desc          => {content => "Service Based Bypass was switched off"},
                                              rba_Reset_GrpId         => {content => "RBA_RESET_RBA_SVBB_E"        },
                                              rba_Reset_HistBufVis    => {content => "true"                                   },
                                              rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"             },
                                             }
                                          )]
                                          },
                },
                "/RB/RBA/rba_Reset/EcucModuleDefs"
         );
    }

    ###############################
    # Push EDRAM Demand to Memlay
    ###############################
    if ($$SvbbConfig_ph{Enable})
    {
        # calculate EDRAM Demand

        my $EdRamDemand =   $$SvbbConfig_ph{Etk}{ReadAreaSize}
                          + $$SvbbConfig_ph{Etk}{WriteAreaSize}
                          + (  $$SvbbConfig_ph{NumSp}*(2+2)          )   # sizeof (TimeOutPost_C + TimeOutPre_C)
                          + ( ($$SvbbConfig_ph{NumSp}+1)*(2+2)       )   # sizeof (SrvPtResId + DisableProcExec)
                          + (  $$SvbbConfig_ph{NumTrigger}*(1+2+36)  )   # sizeof (SrvPtEnabled + ResIdSrvPt + rba_SvbbEtk_ServicePointDescriptor_cast )
                          + 64;                                          # Backup for alignment problems


        # Generate push-content
        my $rba_Memlay_Pushed =
            {
                rba_MemLay__KEY => {content => "rba_MemLay"},
                rba_MemLayConfig =>
                {
                    rba_MemLayConfig__KEY      => {content => "rba_MemLayConfig"},
                    rba_MemLay_EdRam_FixDemand => {content => $EdRamDemand },
                },
            };

            # Push ED-Ram demand configuration to Memlay
            conf_process::Push(
                    "rba_Svbb",
                    ["rba_MemLay"],
                    $rba_Memlay_Pushed,
                    '/RB/RBA/rba_MemLay/EcucModuleDefs'
            );
    }

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# GetSystemClk: Get SystemClock from MCU. If clock is not available it is assumed to be 90 Mhz. This would be a failure of about 10%.
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetSystemClk
{
  my ($SvbbConfig) = @_; # warnings and errors are added to this hashreference

  my $frqSpb_s = undef; # return value

  # get MCU hash
  my $ecucMcu_ph;
  $ecucMcu_ph = conf_process::Pop("Mcu");

  # get f_SPB
  foreach my $ecucPbCfg_ph (@{$ecucMcu_ph->{McuModuleConfiguration}})
  {
    foreach my $ecucMcuClkCfg_ph (@{$ecucPbCfg_ph->{McuClockSettingConfig}})
    {
      foreach my $ecucMcuClkRefPnt_ph (@{$ecucMcuClkCfg_ph->{McuClockReferencePoint}})
      {
        if ($ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} eq "F_MCU_SYSTIMER")
        {
          if (defined($frqSpb_s))
          {
            if ($frqSpb_s != $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content})
            {
              my $ErrorText = "ERROR in configuration script of rba_Svbb:\n" .
                              "\n" .
                              "  Found differing configurations of F_SPB in MCU clock configuration.\n" .
                              "  rba_Svbb currently only supports one F_SPB setting accross all PB variants.";
              $$SvbbConfig{Errors} = rba_Svbb_Services::AddError($ErrorText,$$SvbbConfig{Errors});
            }
          }
          else
          {
            $frqSpb_s = $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content};
          }
        }
      }
    }
  }

  if (!defined($frqSpb_s))
  {
    # frqSpb_s was not pushed from Bootblock to MCU.
    # At the moment the System-clock frequence is 80Mhz for JDP and 100 MHZ for IFX. so in both cases there is a fault of about 10%
    $frqSpb_s = 90; # give default value of system clock, because the exact value is missing
    $$SvbbConfig{Warnings} = rba_Svbb_Services::AddWarning("System clock is missing therefore it is assumed to be $frqSpb_s Mhz.\n Maybe update of bootblock would fix this behaviour.\n",$$SvbbConfig{Warnings});
  }
  else
  {
      # convert f_SPB from Hz to MHz
      # -> rounding should not be necessary, but to be on the save side round to the next higher value which
      #    will result in lower actual baud rates
      $frqSpb_s = ceil($frqSpb_s / 1000000);
  }

  return($frqSpb_s);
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
    my ($SvbbConfig) = @_;

    ###########################
    # Push to rba_BypAdapt
    ###########################
    my @CalibrationValues;
    my @CompuMethodsVerb;
    my @CompuMethodsCoeff;
    my @DataConstr;

    if($$SvbbConfig{EtkEnable})
    {
        #################################################
        # @DataConstr
        #################################################
        my $SvbbEtas_TimeUs_0_500 =
        {
            'BYP_PUSHED_DATACONSTR_SHORTNAME'       => {content=>'SvbbEtas_TimeUs_0_500'},
            'BYP_PUSHED_DATACONSTR_DESC'            => {content=>'-'},
            'BYP_PUSHED_DATACONSTR_LOWER_LIMIT'     => {content=>'0'},
            'BYP_PUSHED_DATACONSTR_UPPER_LIMIT'     => {content=>'500'},
        };
        push @DataConstr, $SvbbEtas_TimeUs_0_500;

        #################################################
        # @CalibrationValues
        #################################################
        my $rba_SvbbEtk_TimeOutPost_KWB =
        {
            'BYP_PUSHED_CALIB_SHORTNAME'  => {content=>'rba_SvbbEtk_TimeOutPost_KWB'},
            'BYP_PUSHED_CALIB_DESC'       => {content=>'Timeout for waiting for stimulation values after a ServicePoint - Value is set by toolchain.'},
            'BYP_PUSHED_CALIB_CATEGORY'   => {content=>'VALUE_BLOCK'},
            'BYP_PUSHED_CALIB_SW_ADDR_METHOD_REF'    => {content=>'dir'},
            'BYP_PUSHED_CALIB_SW_BASE_TYPE_REF'      => {content=>'uint16'},
            'BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS' => {content=>'ADAPTIVE'},
            'BYP_PUSHED_CALIB_KWB_NUMBER'            => {content=>$$SvbbConfig{NumSp}},
            'BYP_PUSHED_CALIB_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
            'BYP_PUSHED_CALIB_SW_COMPU_METHOD_REF'   => {content=>'rba_Svbb_Time_us'},
            'BYP_PUSHED_CALIB_SW_DATA_CONSTR_REF'    => {content=>'SvbbEtas_TimeUs_0_500'},
            'BYP_PUSHED_CALIB_SW_RECORD_LAYOUT_REF'  => {content=>'ValA_Wu16'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE'           => {content=>'3'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE_FACTOR'    => {content=>'200'},
        };
        push @CalibrationValues, $rba_SvbbEtk_TimeOutPost_KWB;

        my $rba_SvbbEtk_TimeOutPre_KWB =
        {
            'BYP_PUSHED_CALIB_SHORTNAME'  => {content=>'rba_SvbbEtk_TimeOutPre_KWB'},
            'BYP_PUSHED_CALIB_DESC'       => {content=>'Timeout for waiting for stimulation values after a ServicePoint - Value is set by toolchain.'},
            'BYP_PUSHED_CALIB_CATEGORY'   => {content=>'VALUE_BLOCK'},
            'BYP_PUSHED_CALIB_SW_ADDR_METHOD_REF'    => {content=>'dir'},
            'BYP_PUSHED_CALIB_SW_BASE_TYPE_REF'      => {content=>'uint16'},
            'BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS' => {content=>'ADAPTIVE'},
            'BYP_PUSHED_CALIB_KWB_NUMBER'            => {content=>$$SvbbConfig{NumSp}},
            'BYP_PUSHED_CALIB_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
            'BYP_PUSHED_CALIB_SW_COMPU_METHOD_REF'   => {content=>'rba_Svbb_Time_us'},
            'BYP_PUSHED_CALIB_SW_DATA_CONSTR_REF'    => {content=>'SvbbEtas_TimeUs_0_500'},
            'BYP_PUSHED_CALIB_SW_RECORD_LAYOUT_REF'  => {content=>'ValA_Wu16'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE'           => {content=>'3'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE_FACTOR'    => {content=>'200'},
        };
        push @CalibrationValues, $rba_SvbbEtk_TimeOutPre_KWB;

        my $rba_SvbbEtk_DisableProcExec_KWB =
        {
            'BYP_PUSHED_CALIB_SHORTNAME'  => {content=>'rba_SvbbEtk_DisableProcExec_KWB'},
            'BYP_PUSHED_CALIB_DESC'       => {content=>'-'},
            'BYP_PUSHED_CALIB_CATEGORY'   => {content=>'VALUE_BLOCK'},
            'BYP_PUSHED_CALIB_SW_ADDR_METHOD_REF'    => {content=>'dir'},
            'BYP_PUSHED_CALIB_SW_BASE_TYPE_REF'      => {content=>'uint8'},
            'BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS' => {content=>'ADAPTIVE'},
            'BYP_PUSHED_CALIB_KWB_NUMBER'            => {content=>($$SvbbConfig{NumSp}+1)},
            'BYP_PUSHED_CALIB_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
            'BYP_PUSHED_CALIB_SW_COMPU_METHOD_REF'   => {content=>'OneToOne'},
            'BYP_PUSHED_CALIB_SW_RECORD_LAYOUT_REF'  => {content=>'ValA_Wu8'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE'           => {content=>'3'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE_FACTOR'    => {content=>'200'},
        };
        push @CalibrationValues, $rba_SvbbEtk_DisableProcExec_KWB;

        my $rba_SvbbEtk_SrvPtEnabled_KWB =
        {
            'BYP_PUSHED_CALIB_SHORTNAME'  => {content=>'rba_SvbbEtk_SrvPtEnabled_KWB'},
            'BYP_PUSHED_CALIB_DESC'       => {content=>'-'},
            'BYP_PUSHED_CALIB_CATEGORY'   => {content=>'VALUE_BLOCK'},
            'BYP_PUSHED_CALIB_SW_ADDR_METHOD_REF'    => {content=>'dir'},
            'BYP_PUSHED_CALIB_SW_BASE_TYPE_REF'      => {content=>'uint8'},
            'BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS' => {content=>'ADAPTIVE'},
            'BYP_PUSHED_CALIB_KWB_NUMBER'            => {content=>$$SvbbConfig{NumTrigger}},
            'BYP_PUSHED_CALIB_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
            'BYP_PUSHED_CALIB_SW_COMPU_METHOD_REF'   => {content=>'OneToOne'},
            'BYP_PUSHED_CALIB_SW_RECORD_LAYOUT_REF'  => {content=>'ValA_Wu8'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE'           => {content=>'3'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE_FACTOR'    => {content=>'200'},
        };
        push @CalibrationValues, $rba_SvbbEtk_SrvPtEnabled_KWB;

        my $rba_SvbbEtk_SrvPtResId_KWB =
        {
            'BYP_PUSHED_CALIB_SHORTNAME'  => {content=>'rba_SvbbEtk_SrvPtResId_KWB'},
            'BYP_PUSHED_CALIB_DESC'       => {content=>'-'},
            'BYP_PUSHED_CALIB_CATEGORY'   => {content=>'VALUE_BLOCK'},
            'BYP_PUSHED_CALIB_SW_ADDR_METHOD_REF'    => {content=>'dir'},
            'BYP_PUSHED_CALIB_SW_BASE_TYPE_REF'      => {content=>'uint8'},
            'BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS' => {content=>'ADAPTIVE'},
            'BYP_PUSHED_CALIB_KWB_NUMBER'            => {content=>($$SvbbConfig{NumSp}+1)},
            'BYP_PUSHED_CALIB_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
            'BYP_PUSHED_CALIB_SW_COMPU_METHOD_REF'   => {content=>'OneToOne'},
            'BYP_PUSHED_CALIB_SW_RECORD_LAYOUT_REF'  => {content=>'ValA_Wu8'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE'           => {content=>'3'},
            'BYP_PUSHED_CALIB_SW_CSE_CODE_FACTOR'    => {content=>'200'},
        };
        push @CalibrationValues, $rba_SvbbEtk_SrvPtResId_KWB;


        if($$SvbbConfig{Etk}{Monitor})
        {
            my $rba_SvbbEtk_ResIdSrvPt_KWB =
            {
                'BYP_PUSHED_CALIB_SHORTNAME'  => {content=>'rba_SvbbEtk_ResIdSrvPt_KWB'},
                'BYP_PUSHED_CALIB_DESC'       => {content=>'-'},
                'BYP_PUSHED_CALIB_CATEGORY'   => {content=>'VALUE_BLOCK'},
                'BYP_PUSHED_CALIB_SW_ADDR_METHOD_REF'    => {content=>'dir'},
                'BYP_PUSHED_CALIB_SW_BASE_TYPE_REF'      => {content=>'uint16'},
                'BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS' => {content=>'ADAPTIVE'},
                'BYP_PUSHED_CALIB_KWB_NUMBER'            => {content=>$$SvbbConfig{NumTrigger}},
                'BYP_PUSHED_CALIB_SW_CODE_SYNTAX_REF'    => {content=>'NoAlloc'},
                'BYP_PUSHED_CALIB_SW_COMPU_METHOD_REF'   => {content=>'rba_SvbbEtk_SpName'},
                'BYP_PUSHED_CALIB_SW_RECORD_LAYOUT_REF'  => {content=>'ValA_Wu16'},
                'BYP_PUSHED_CALIB_SW_CSE_CODE'           => {content=>'3'},
                'BYP_PUSHED_CALIB_SW_CSE_CODE_FACTOR'    => {content=>'200'},
            };
            push @CalibrationValues, $rba_SvbbEtk_ResIdSrvPt_KWB;
        }

        #################################################
        # @CompuMethodsVerb
        #################################################
        my @Values;
        my $rba_SvbbEtk_SpName =
        {
            'BYP_PUSHED_COMPU_METHOD_VERB_SHORTNAME'    => {content=>'rba_SvbbEtk_SpName'},
        };
        push @Values,   {   'BYP_PUSHED_COMPU_METHOD_VERB_TEXT'     =>  {content=>'Disable'},
                            'BYP_PUSHED_COMPU_METHOD_VERB_VALUE'    =>  {content=>0},
                        };

        my $ct;
        my $Startvalue = $$SvbbConfig{NumSp}-$$SvbbConfig{SpReservedForEhooks};
        for ($ct= $Startvalue; $ct < $$SvbbConfig{NumSp}; $ct++)
        {
            my $Value = "ReservedForEHooks_".($ct+1);
            push @Values,   {   'BYP_PUSHED_COMPU_METHOD_VERB_TEXT'     =>  {content=>$Value},
                                'BYP_PUSHED_COMPU_METHOD_VERB_VALUE'    =>  {content=>($ct+1)},
                            };
        }

        foreach my $SpName (sort(keys %{$$SvbbConfig{ServicePoints}}))
        {
            my $Sp = $$SvbbConfig{ServicePoints}{$SpName};
            push @Values,   {   'BYP_PUSHED_COMPU_METHOD_VERB_TEXT'     =>  {content=>$$Sp{Name}},
                                'BYP_PUSHED_COMPU_METHOD_VERB_VALUE'    =>  {content=>$$Sp{Number}},
                            };
        }

        $$rba_SvbbEtk_SpName{BYP_PUSHED_COMPU_METHOD_VERB_VALUES}=\@Values;
        push @CompuMethodsVerb, $rba_SvbbEtk_SpName;

        #################################################
        # @CompuMethodsCoeff
        #################################################
        my $SystemClock = GetSystemClk($SvbbConfig);

        my $rba_Svbb_Time_us =
        {
            'BYP_PUSHED_COMPU_METHOD_COEFF_SHORTNAME'    => {content=>'rba_Svbb_Time_us'},
            'BYP_PUSHED_COMPU_METHOD_COEFF_VALUES'       =>
            {
                'BYP_PUSHED_COMPU_METHOD_COEFF_VALUES_COEFF_A'           => {content => '0'},
                'BYP_PUSHED_COMPU_METHOD_COEFF_VALUES_COEFF_B'           => {content => "$SystemClock"},
                'BYP_PUSHED_COMPU_METHOD_COEFF_VALUES_COEFF_C'           => {content => '1'},
                'BYP_PUSHED_COMPU_METHOD_COEFF_VALUES_COEFF_D'           => {content => '0'},
            },
        };
        push @CompuMethodsCoeff, $rba_Svbb_Time_us;

    }

    conf_process::Push( 'rba_Svbb', ["BYP", "BYP_PUSHED", "BYP_PUSHED_DATACONSTR"],         \@DataConstr);
    conf_process::Push( 'rba_Svbb', ["BYP", "BYP_PUSHED", "BYP_PUSHED_CALIB"],              \@CalibrationValues);
    conf_process::Push( 'rba_Svbb', ["BYP", "BYP_PUSHED", "BYP_PUSHED_COMPU_METHOD_VERB"],  \@CompuMethodsVerb);
    conf_process::Push( 'rba_Svbb', ["BYP", "BYP_PUSHED", "BYP_PUSHED_COMPU_METHOD_COEFF"], \@CompuMethodsCoeff);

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
    my ($SvbbConfig) = @_;

    SvbbEtk_PushToArxml($SvbbConfig);
    SvbbDrv_PushToArxml($SvbbConfig);
    SvbbXcp_PushToArxml($SvbbConfig);


    return;
}

#----------------------------------------------------------------------------------------------------------------------
# SvbbDrv_PushToArxml: Prepare Push content and push it to rba_Arxml.
#
# Calibration parameters and measurementent entries are pushed to arxmlgen
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub SvbbDrv_PushToArxml
{
    my ($SvbbConfig) = @_;

    my @Applicationtypes;
    my @CalibrationParams;
    my @Measurements;
    my @Implementationtypes;
    my @CompuMethods;

    #####################################
    # DisableStimByLabel;
    #####################################
    if($$SvbbConfig{Enable})
    {
        push @Applicationtypes,
        {   # rba_BypDrv_EcucPrimitive01_u8
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbDrv_EcucPrimitive01_u8'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
            'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
        };

        push @Applicationtypes,
        {   # rba_BypDrv_EcucPrimitive01_u16
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbDrv_EcucPrimitive01_u16'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint16 as an application data type (defined via ECUC values, using platform impl. data type)'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
            'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'},
        };

        if ($$SvbbConfig{DisableStimByLabel})
        {
            push @CompuMethods,
            {   # rba_SvbbEtk_EnableSp_CM
                'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_SvbbDrv_EnableSp_CM'},
                'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod for SvbbEtk state'},
                'rba_ArxmlGen_CompuMethodTextEntry'      => [
                                                                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_SVBBDRV_STIMULATION_ENABLED'},
                                                                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '0'},
                                                                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Enable_SP'},
                                                                },
                                                                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_SVBBDRV_STIMULATION_DISABLED'},
                                                                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                                                                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'Disable_SP'},
                                                                },
                                                            ],
            };

            push @Applicationtypes,
            {   # rba_SvbbDrv_EnableSp_ApplType_u8
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbDrv_EnableSp_ApplType_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbDrv/rba_SvbbDrv_EnableSp_CM'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
            };

            foreach my $SpName (sort keys(%{$$SvbbConfig{ServicePoints}}))
            {
                # Don't generate CalibrationLabel for disabling Hooked ServicePoints
                if ($$SvbbConfig{ServicePoints}{$SpName}{Hooked} == 0)
                {
                    push @CalibrationParams,
                    {   #
                        'rba_ArxmlGen_CalParam__KEY'          => {'content' => $$SvbbConfig{ServicePoints}{$SpName}{CalToDisable}},
                        'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                        'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                        'rba_ArxmlGen_CalParamInitValue'      => {'content' => '1'},
                        'rba_ArxmlGen_CalParamLongName'       => {'content' => 'En-/Disable Stimulation of '.$$SvbbConfig{ServicePoints}{$SpName}{FuncToCall}},
                        'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                        'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbDrv/rba_SvbbDrv_EnableSp_ApplType_u8'},
                    };
                }
            }
        }
    }

    my $rba_ArxmlGen_CompContent=
    {
        'rba_ArxmlGen_Comp__KEY'          => {'content' => 'rba_SvbbDrv'},
        'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompId'             => {'content' => '255'},
        'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'       => {'content' => 'General parts of Service Based Bypass'},
        'rba_ArxmlGen_CompVersionAr'      => {'content' => '4.0.3'},
        'rba_ArxmlGen_CompVersionSw'      => {'content' => '2.0.0'},
        'rba_ArxmlGen_ApplDataType'       => \@Applicationtypes,
        'rba_ArxmlGen_CalParam'           => \@CalibrationParams,
        'rba_ArxmlGen_CompuMethod'        => \@CompuMethods,
        'rba_ArxmlGen_Measurement'        => \@Measurements,
        'rba_ArxmlGen_ImplDataType'       => \@Implementationtypes,
    };

    ###########################
    # Push to rba_ArxmlGen
    ###########################
    conf_process::Push
    (
        'rba_SvbbDrv',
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
# SvbbEtk_PushToArxml: Prepare Push content and push it to rba_Arxml.
#
# Calibration parameters and measurementent entries are pushed to arxmlgen
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub SvbbEtk_PushToArxml
{
    my ($SvbbConfig) = @_;

    my @Applicationtypes;
    my @CalibrationParams;
    my @Measurements;
    my @Implementationtypes;
    my @CompuMethods;

    if($$SvbbConfig{EtkEnable})
    {
        {
            ####################################################
            # rba_SvbbEtk_ControlVar[RBA_SVBB_ETK_NUM_TRIGGER} #
            ####################################################
            push @Measurements,
            {
                'rba_ArxmlGen_Measurement__KEY'       => {'content' => 'rba_SvbbEtk_ControlVar'},
                'rba_ArxmlGen_MeasCategory'           => {'content' => 'Array'},
                'rba_ArxmlGen_MeasDispFormat'         => {'content' => '%5.1f'},
                'rba_ArxmlGen_MeasLongName'           => {'content' => 'State of configured ServicePoints'},
                'rba_ArxmlGen_MeasAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_ControlVar_ApplType_ast'},
            };

            push @Implementationtypes,
            {
                'rba_ArxmlGen_ImplDataType__KEY'       => {'content' => 'rba_SvbbEtk_ControlVar_ImplType_ast'},
                'rba_ArxmlGen_ImplDataTypeCategory'    => {'content' => 'Array'},
                'rba_ArxmlGen_ImplDataTypeLongName'    => {'content' => 'rba_SvbbEtk_ControlVar_ImplType_ast longname'},
                'rba_ArxmlGen_ImplDataTypeNumElements' => {'content' => $$SvbbConfig{NumTrigger}},
                'rba_ArxmlGen_ImplDataTypeSub'         => {
                                                              'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'rba_SvbbEtk_ControlVar_ImplType_st' },
                                                              'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/RB/RBA/rba_SvbbEtk/ImplementationDataTypes/rba_SvbbEtk_ControlVar_ImplType_st' }
                                                          }
            };
            push @Implementationtypes,
            {
                'rba_ArxmlGen_ImplDataType__KEY'    => {'content' => 'rba_SvbbEtk_ControlVar_ImplType_st'},
                'rba_ArxmlGen_ImplDataTypeCategory' => {'content' => 'Struct'},
                'rba_ArxmlGen_ImplDataTypeLongName' => {'content' => 'structure implementation data type'},
                'rba_ArxmlGen_ImplDataTypeSub'      => [
                                                    {
                                                        'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Control_u8' },
                                                        'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8' }
                                                    },
                                                    {
                                                        'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'ErrCntPre_u8' },
                                                        'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8' }
                                                    },
                                                    {
                                                        'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'ErrCntPost_u8' },
                                                        'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8' }
                                                    },
                                                    {
                                                        'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'FailedTriggerCounter_u8' },
                                                        'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8' }
                                                    },
                                                   ]
            };

            push @Applicationtypes,
            {
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'Control_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Bit0: TimeOut for PreSp occured, Bit1: TimeOut for PostSp occured, Bit2: Failed TriggerPre, Bit3: Failed TriggerPost'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
            };
            push @Applicationtypes,
            {
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'ErrCntPre_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Number of Raster loses PreServicePoint'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
            };
            push @Applicationtypes,
            {
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'ErrCntPost_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Number of Raster loses PostServicePoint'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
            };

            push @Applicationtypes,
            {
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'FailedTriggerCounter_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'count how often a trigger is not set'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
            };

            push @Applicationtypes,
            {
                'rba_ArxmlGen_ApplDataType__KEY'      => {'content' => 'rba_SvbbEtk_ControlVar_ApplType_s'},
                'rba_ArxmlGen_ApplDataTypeCategory'   => {'content' => 'Struct'},
                'rba_ArxmlGen_ApplDataTypeLongName'   => {'content' => 'rba_SvbbEtk_ControlVar_ApplType_s longname'},
                'rba_ArxmlGen_ApplDataTypeImplOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_ControlVar_ImplType_st'},
                'rba_ArxmlGen_ApplDataTypeSub'        => [
                                                             {
                                                                 'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'Control_u8' },
                                                                 'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/Control_u8"}
                                                             },
                                                             {
                                                                 'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'ErrCntPre_u8' },
                                                                 'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/ErrCntPre_u8"}
                                                             },
                                                             {
                                                                 'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'ErrCntPost_u8' },
                                                                 'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/ErrCntPost_u8"}
                                                             },
                                                             {
                                                                 'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'FailedTriggerCounter_u8' },
                                                                 'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/FailedTriggerCounter_u8"}
                                                             },
                                                         ]
            };

            push @Applicationtypes,
            {
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbEtk_ControlVar_ApplType_ast'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Array'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'rba_SvbbEtk_ControlVar_ApplType_ast longname'},
                'rba_ArxmlGen_ApplDataTypeNumElements'    => {'content' => $$SvbbConfig{NumTrigger}},
                'rba_ArxmlGen_ApplDataTypeImplOwnRef'     => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_ControlVar_ImplType_ast'},
                'rba_ArxmlGen_ApplDataTypeSub'            =>
                {
                    'rba_ArxmlGen_ApplDataTypeSub__KEY'   => {'content' => 'rba_SvbbEtk_ControlVar_ApplType_u16'},
                    'rba_ArxmlGen_ApplDataTypeSubOwnRef'  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_ControlVar_ApplType_s'},
                },
            };
            ####################################################
            # end of rba_SvbbEtk_ControlVar[RBA_SVBB_ETK_NUM_TRIGGER} #
            ####################################################
        }

        ################################
        # MaxLostRasterCal #
        ################################
        if ($$SvbbConfig{Etk}{MaxLostRasterCalEnable})
        {
            push @CalibrationParams,
            {   # rba_SvbbEtk_MaxLostRaster_C
                'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_SvbbEtk_MaxLostRaster_C'},
                'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_CalParamInitValue'      => {'content' => $$SvbbConfig{Etk}{MaxLostRaster}},
                'rba_ArxmlGen_CalParamLongName'       => {'content' => 'Set maximum number of allowed task delays. 0-254: max allowed Task delay for Service Based Bypass, 255: No Monitoring of Task delay'},
                'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                'rba_ArxmlGen_CalParamApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_SvbbDrv/ApplicationDataTypes/rba_SvbbDrv_EcucPrimitive01_u8'},
            };
        }

        ################################
        # DisableWithReset #
        ################################
        if (not ($$SvbbConfig{Etk}{DisableWithReset}) )
        {
            push @CalibrationParams,
            {   # rba_SvbbEtk_DisableTrigger_C
                'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_SvbbEtk_DisableTrigger_C'},
                'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_CalParamInitValue'      => {'content' => '0'},
                'rba_ArxmlGen_CalParamLongName'       => {'content' => 'Disable Trigger for Bypass measurements depending on Svbb-State'},
                'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                'rba_ArxmlGen_CalParamApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_SvbbDrv/ApplicationDataTypes/rba_SvbbDrv_EcucPrimitive01_u8'},
            },
            {   # rba_SvbbEtk_DisableStimulation_C
                'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_SvbbEtk_DisableStimulation_C'},
                'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_CalParamInitValue'      => {'content' => '0'},
                'rba_ArxmlGen_CalParamLongName'       => {'content' => 'Disable WriteBack of stimulation values, if Svbb is active'},
                'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                'rba_ArxmlGen_CalParamApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_SvbbDrv/ApplicationDataTypes/rba_SvbbDrv_EcucPrimitive01_u8'},
            };
        }

        my $SystemClock = GetSystemClk($SvbbConfig);
        push @CompuMethods,
        {   # rba_SvbbEtk_TicksToUs_CM
            'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_SvbbEtk_TicksToUs_CM'},
            'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'Linear'},
            'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'Convert ticks to us'},
            'rba_ArxmlGen_CompuMethodFactor'         => {'content' => 1/$SystemClock},
            'rba_ArxmlGen_CompuMethodUnitRef'         => {'content' => '/RB/RBA/rba_Svbb/Units/MicroSec'},
        };

        push @Implementationtypes,
        {   # rba_SvbbEtk_TimeMaesurement_ImplType_au32
            'rba_ArxmlGen_ImplDataType__KEY'          => {'content' => 'rba_SvbbEtk_TimeMaesurement_ImplType_au32'},
            'rba_ArxmlGen_ImplDataTypeCategory'       => {'content' => 'Array'},
            'rba_ArxmlGen_ImplDataTypeLongName'       => {'content' => 'Array of uint32 as an implementation data type'},
            'rba_ArxmlGen_ImplDataTypeNumElements'    => {'content' => $$SvbbConfig{NumTrigger}},
            'rba_ArxmlGen_ImplDataTypeSub'            =>
            {
                'rba_ArxmlGen_ImplDataTypeSub__KEY'   => {'content' => 'rba_SvbbEtk_ImpllDataTypeSub'},
                'rba_ArxmlGen_ImplDataTypeSubRef'     => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'},
            },
        };

        push @Applicationtypes,
        {   # rba_SvbbEtk_TimeMaesurement_ApplType_au32
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbEtk_TimeMaesurement_ApplType_au32'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Array'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Array of uint32 as an application data type'},
            'rba_ArxmlGen_ApplDataTypeNumElements'    => {'content' => $$SvbbConfig{NumTrigger}},
            'rba_ArxmlGen_ApplDataTypeImplOwnRef'     => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_TimeMaesurement_ImplType_au32'},
            'rba_ArxmlGen_ApplDataTypeSub'            =>
            {
                'rba_ArxmlGen_ApplDataTypeSub__KEY'   => {'content' => 'rba_SvbbEtk_TimeMaesurement_ApplType_u32'},
                'rba_ArxmlGen_ApplDataTypeSubOwnRef'  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_TimeMaesurement_ApplType_u32'},
            },
        };

        push @Applicationtypes,
        {   # rba_SvbbEtk_TimeMaesurement_ApplType_u32
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbEtk_TimeMaesurement_ApplType_u32'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint32 as an application data type with ticks2us CompuMethod (defined via ECUC values, using platform impl. data type)'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_TicksToUs_CM'},
            'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'},

        };


        if ($$SvbbConfig{Etk}{VolkswagenFeature} == 0)
        {
            ################################
            # rba_SvbbEtk_stEnable #
            ################################

            ############ CompuMethod #########
            my %rba_SvbbEtk_stEnableValues =            # set standard enum values
            (
                RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E   => {Value => 5, TabVer =>'Stimulivalues_are_used__Processes_can_be_disabled'},
                RBA_SVBBETK_WAITING_FOR_STIMDATA_E                  => {Value => 4, TabVer =>'Waiting_for_stimulation_data'},
                RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E                  => {Value => 3, TabVer =>'Waiting_for_stimulation_data_directly_after_reset'},
                RBA_SVBBETK_WAITING_FOR_CALLABEL_E                  => {Value => 2, TabVer =>'Waiting_for_setting_of_calibration_label'},
                RBA_SVBBETK_INACTIVE_E                              => {Value => 1, TabVer =>'Waiting_for_activation'},
                RBA_SVBBETK_WAITING_FOR_INTECRIO_ACTIVATION_E       => {Value => 0, TabVer =>'Inactive'},
            );

            # add specific enum values depending on configuration
            if (not ($$SvbbConfig{Etk}{DisableWithReset}) )
            {
                $rba_SvbbEtk_stEnableValues{RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E} = {Value => 7, TabVer =>'Finally_Disabled'};
                $rba_SvbbEtk_stEnableValues{RBA_SVBBETK_DISABLE_PROCESS_E}           = {Value => 6, TabVer =>'WriteBack_is_disabled'};
            }

            my @SvbbEtkStates;

            my @keys_sorted_by_value = sort { $rba_SvbbEtk_stEnableValues{$a}{Value} <=> $rba_SvbbEtk_stEnableValues{$b}{Value} } (keys %rba_SvbbEtk_stEnableValues);
            foreach my $key(@keys_sorted_by_value)
            {
                push @SvbbEtkStates,
                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $key },
                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => $rba_SvbbEtk_stEnableValues{$key}{Value} },
                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $rba_SvbbEtk_stEnableValues{$key}{TabVer} },
                },
            }

            push @Applicationtypes,
            {   # rba_SvbbEtk_StateEnable_ApplType_u8
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbEtk_StateEnable_ApplType_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_StateEnable_CM'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
            };

            push @CompuMethods,
            {   # rba_SvbbEtk_StateEnable_CM
                'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_SvbbEtk_StateEnable_CM'},
                'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod for SvbbEtk state'},
                'rba_ArxmlGen_CompuMethodTextEntry'      => \@SvbbEtkStates,
            };

            push @Measurements,
            {   # rba_SvbbEtk_stEnable
                'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbEtk_stEnable'},
                'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
                'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
                'rba_ArxmlGen_MeasLongName'         => {'content' => 'Internal state of Service Based Bypass'},
                'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_StateEnable_ApplType_u8'},
            };

            ################################
            # rba_SvbbEtk_Enable_C #
            ################################
            {
                ############ CompuMethod #########

                # set standard enum values
                my %rba_SvbbEtk_Enable_C_Values =
                (
                    RBA_SVBB_ENABLE_AFTER_RESET_E => {Value => 3, TabVer =>'Enable_after_reset'},
                    RBA_SVBB_ENABLE_ALWAYS_E     => {Value => 2, TabVer =>'Enable_always'},
                    RBA_SVBB_ENABLE_NOW_E        => {Value => 1, TabVer =>'Enable_now'},
                    RBA_SVBB_DISABLE_E          => {Value => 0, TabVer =>'Disable'},
                );

                # add specific enum values depending on configuration
                if (not ($$SvbbConfig{Etk}{DisableWithReset}) )
                {
                    $rba_SvbbEtk_Enable_C_Values{RBA_SVBB_DISABLE_FINALLY_E} = {Value => 4, TabVer =>'Disable_finally'};
                }

                my @SvbbEtkEnable;
                my @keys_sorted_by_value = sort { $rba_SvbbEtk_Enable_C_Values{$a}{Value} <=> $rba_SvbbEtk_Enable_C_Values{$b}{Value} } (keys %rba_SvbbEtk_Enable_C_Values);
                foreach my $key(@keys_sorted_by_value)
                {
                    push @SvbbEtkEnable,
                    { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $key },
                      'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => $rba_SvbbEtk_Enable_C_Values{$key}{Value} },
                      'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                      'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $rba_SvbbEtk_Enable_C_Values{$key}{TabVer} },
                    },
                }

                push @CompuMethods,
                {   # rba_SvbbEtk_Enable_CM
                    'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_SvbbEtk_Enable_CM'},
                    'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                    'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod for SvbbEtk state'},
                    'rba_ArxmlGen_CompuMethodTextEntry'      => \@SvbbEtkEnable,
                };

                push @Applicationtypes,
                {   # rba_SvbbEtk_Enable_ApplType_u8
                    'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbEtk_Enable_ApplType_u8'},
                    'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                    'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                    'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
                    'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_Enable_CM'},
                    'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
                };

                push @CalibrationParams,
                {   # rba_SvbbEtk_Enable_C
                    'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_SvbbEtk_Enable_C'},
                    'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                    'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                    'rba_ArxmlGen_CalParamInitValue'      => {'content' => '0'},
                    'rba_ArxmlGen_CalParamLongName'       => {'content' => "Enable Service Based Bypass"},
                    'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                    'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_Enable_ApplType_u8'},
                };
            }
        }
        else
        {
            # ($$SvbbConfig{Etk}{VolkswagenFeature} != 0)
            {
                ################################
                # rba_SvbbEtk_EtkBypState #
                ################################

                ############ CompuMethod #########
                my %rba_SvbbEtk_EtkBypStateValues =            # set standard enum values
                (
                    RBA_SVBBETK_ERROR_FROM_NO_WRITEBACK_E                  => {Value => 8, TabVer =>'ERROR_FROM_NO_WRITEBACK'},
                    RBA_SVBBETK_ERROR_FROM_ENABLED_E                       => {Value => 7, TabVer =>'ERROR_FROM_ENABLED'},
                    RBA_SVBBETK_STIMULI_VALUES_MISSING_E                   => {Value => 6, TabVer =>'STIMULI_VALUES_MISSING'},
                    RBA_SVBBETK_STATE_OFF_SAFE_E                           => {Value => 5, TabVer =>'STATE_OFF_SAFE'},
                    RBA_SVBBETK_NO_WRITEBACK_E                             => {Value => 4, TabVer =>'NO_WRITEBACK'},
                    RBA_SVBBETK_ENABLED_E                                  => {Value => 3, TabVer =>'ENABLED'},
                    RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E  => {Value => 2, TabVer =>'AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING'},
                    RBA_SVBBETK_WAITING_FOR_SETTING_OF_CALIBRATION_LABEL_E => {Value => 1, TabVer =>'WAITING_FOR_SETTING_OF_CALIBRATION_LABEL'},
                    RBA_SVBBETK_NO_CONFIGURATION_E                         => {Value => 0, TabVer =>'NO_CONFIGURATION'},
                );

                my @EtkBypStates;

                my @keys_sorted_by_value = sort { $rba_SvbbEtk_EtkBypStateValues{$a}{Value} <=> $rba_SvbbEtk_EtkBypStateValues{$b}{Value} } (keys %rba_SvbbEtk_EtkBypStateValues);
                foreach my $key(@keys_sorted_by_value)
                {
                    push @EtkBypStates,
                    { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $key },
                      'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => $rba_SvbbEtk_EtkBypStateValues{$key}{Value} },
                      'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                      'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $rba_SvbbEtk_EtkBypStateValues{$key}{TabVer} },
                    },
                }


                push @Applicationtypes,
                {   # rba_SvbbEtk_EtkBypstate_ApplType_u8
                    'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbEtk_EtkBypstate_ApplType_u8'},
                    'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                    'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                    'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
                    'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_EtkBypState_CM'},
                    'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
                };

                push @CompuMethods,
                {   # rba_SvbbEtk_EtkBypState_CM
                    'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_SvbbEtk_EtkBypState_CM'},
                    'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                    'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod for SvbbEtk state'},
                    'rba_ArxmlGen_CompuMethodTextEntry'      => \@EtkBypStates,
                };

                push @Measurements,
                {   # rba_SvbbEtk_EtkBypState
                    'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbEtk_EtkBypState'},
                    'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
                    'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
                    'rba_ArxmlGen_MeasLongName'         => {'content' => 'Internal state of Service Based Bypass via ETK'},
                    'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                    'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_EtkBypstate_ApplType_u8'},
                };
            }
            {
                ################################
                # rba_SvbbEtk_EtkBypRpHwState #
                ################################

                ############ CompuMethod #########
                my %rba_SvbbEtk_EtkBypRpHwStateValues =            # set standard enum values
                (
                    RBA_SVBBETK_RP_HARDWARE_RUNNING_E => {Value => 1, TabVer =>'RP_HARDWARE_RUNNING'},
                    RBA_SVBBETK_RP_HARDWARE_STOPPED_E => {Value => 0, TabVer =>'RP_HARDWARE_STOPPED'},
                );

                my @EtkBypRpHwStates;

                my @keys_sorted_by_value = sort { $rba_SvbbEtk_EtkBypRpHwStateValues{$a}{Value} <=> $rba_SvbbEtk_EtkBypRpHwStateValues{$b}{Value} } (keys %rba_SvbbEtk_EtkBypRpHwStateValues);
                foreach my $key(@keys_sorted_by_value)
                {
                    push @EtkBypRpHwStates,
                    { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $key },
                      'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => $rba_SvbbEtk_EtkBypRpHwStateValues{$key}{Value} },
                      'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                      'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $rba_SvbbEtk_EtkBypRpHwStateValues{$key}{TabVer} },
                    },
                }

                push @Applicationtypes,
                {   # rba_SvbbEtk_EtkBypRpHwState_ApplType_u8
                    'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbEtk_EtkBypRpHwState_ApplType_u8'},
                    'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                    'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                    'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
                    'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_EtkBypRpHwState_CM'},
                    'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
                };

                push @CompuMethods,
                {   # rba_SvbbEtk_EtkBypRpHwState_CM
                    'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_SvbbEtk_EtkBypRpHwState_CM'},
                    'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                    'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod for SvbbEtk state'},
                    'rba_ArxmlGen_CompuMethodTextEntry'      => \@EtkBypRpHwStates,
                };

                push @Measurements,
                {   # rba_SvbbEtk_EtkBypRpHwState
                    'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbEtk_EtkBypRpHwState'},
                    'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
                    'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
                    'rba_ArxmlGen_MeasLongName'         => {'content' => 'State of external RapidPrototyping Hardware'},
                    'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                    'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_EtkBypRpHwState_ApplType_u8'},
                };
            }
            {
                ################################
                # rba_SvbbEtk_EtkBypNoWbProc #
                ################################
                push @Measurements,
                {   # rba_SvbbEtk_EtkBypNoWbProc
                    'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbEtk_EtkBypNoWbProc'},
                    'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
                    'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
                    'rba_ArxmlGen_MeasLongName'         => {'content' => 'Number of configured ServiceBasedBypass writeback processes'},
                    'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                    'rba_ArxmlGen_MeasApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_SvbbDrv/ApplicationDataTypes/rba_SvbbDrv_EcucPrimitive01_u8'},
                };
            }
            {
                ################################
                # rba_SvbbEtk_TimeOutOccured #
                ################################
                push @Measurements,
                {   # rba_SvbbEtk_TimeOutOccured
                    'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbEtk_TimeOutOccured'},
                    'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
                    'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
                    'rba_ArxmlGen_MeasLongName'         => {'content' => 'ServicePoint number where timeout occured'},
                    'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                    'rba_ArxmlGen_MeasApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_SvbbDrv/ApplicationDataTypes/rba_SvbbDrv_EcucPrimitive01_u16'},
                };
            }
            {
                ################################
                # rba_SvbbEtk_EtkBypEna_C #
                ################################
                ############ CompuMethod #########

                # set standard enum values
                my %rba_SvbbEtk_EtkBypEna_C_Values =
                (
                    RBA_SVBBETK_COMPLETELY_DISABLE_E                => {Value => 0, TabVer =>'COMPLETELY_DISABLE'},
                    RBA_SVBBETK_ENABLE_RIGHT_NOW_E                  => {Value => 1, TabVer =>'ENABLE_RIGHT_NOW'},
                    RBA_SVBBETK_AUTOMATIC_ENABLE_AFTER_IGK_CHANGE_E => {Value => 2, TabVer =>'AUTOMATIC_ENABLE_AFTER_IGK_CHANGE'},
                    RBA_SVBBETK_DISABLE_WRITEBACK_E                 => {Value => 5, TabVer =>'DISABLE_WRITEBACK'},
                );

                my @EtkBypEna;
                my @keys_sorted_by_value = sort { $rba_SvbbEtk_EtkBypEna_C_Values{$a}{Value} <=> $rba_SvbbEtk_EtkBypEna_C_Values{$b}{Value} } (keys %rba_SvbbEtk_EtkBypEna_C_Values);
                foreach my $key(@keys_sorted_by_value)
                {
                    push @EtkBypEna,
                    { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $key },
                      'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => $rba_SvbbEtk_EtkBypEna_C_Values{$key}{Value} },
                      'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                      'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $rba_SvbbEtk_EtkBypEna_C_Values{$key}{TabVer} },
                    },
                }


                push @CompuMethods,
                {   # rba_SvbbEtk_EtkBypEna_CM
                    'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_SvbbEtk_EtkBypEna_CM'},
                    'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                    'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod for rba_SvbbEtk_EtkBypEna_C'},
                    'rba_ArxmlGen_CompuMethodTextEntry'      => \@EtkBypEna,
                };

                push @Applicationtypes,
                {   # rba_SvbbEtk_EtkBypEna_ApplType_u8
                    'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbEtk_EtkBypEna_ApplType_u8'},
                    'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                    'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                    'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
                    'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_EtkBypEna_CM'},
                    'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
                };

                push @CalibrationParams,
                {   # rba_SvbbEtk_EtkBypEna_C
                    'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_SvbbEtk_EtkBypEna_C'},
                    'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                    'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                    'rba_ArxmlGen_CalParamInitValue'      => {'content' => '0'},
                    'rba_ArxmlGen_CalParamLongName'       => {'content' => "Enable Service Based Bypass"},
                    'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                    'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_EtkBypEna_ApplType_u8'},
                };
            }
        }

        push @Measurements,
        {   # rba_SvbbEtk_DummyVar
            'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbEtk_DummyVar'},
            'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
            'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
            'rba_ArxmlGen_MeasLongName'         => {'content' => 'Dummy variable which can be stimulated at ServicePoint "rba_Svbb_DummyActivate" for activation of ServiceBasedBypass'},
            'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
            'rba_ArxmlGen_MeasApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_SvbbDrv/ApplicationDataTypes/rba_SvbbDrv_EcucPrimitive01_u8'},
        };


#       # Measurement
#       rba_SvbbEtk_ProcessStartTime_KWB
#           # Application Type:
#           rba_SvbbEtk_TimeMaesurement_ApplType_au32
#               # Sub-Application Type:
#               rba_SvbbEtk_TimeMaesurement_ApplType_u32
#
#           # Implementation Type:
#           rba_SvbbEtk_TimeMaesurement_ImplType_au32


        if ($$SvbbConfig{Etk}{TimestampsEnable})
        {
            push @Measurements,
            {   # rba_SvbbEtk_ProcessStartTime_KWB
                'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbEtk_ProcessStartTime'},
                'rba_ArxmlGen_MeasCategory'         => {'content' => 'Array'},
                'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.0f'},
                'rba_ArxmlGen_MeasLongName'         => {'content' => 'CPU time-stamp: ECU process calculation start time'},
                'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_TimeMaesurement_ApplType_au32'},
            };

            push @Measurements,
            {   # rba_SvbbEtk_ProcessStartTime_KWB
                'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbEtk_ProcessEndTime'},
                'rba_ArxmlGen_MeasCategory'         => {'content' => 'Array'},
                'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.0f'},
                'rba_ArxmlGen_MeasLongName'         => {'content' => 'CPU time-stamp: ECU process calculation end time'},
                'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_TimeMaesurement_ApplType_au32'},
            };

            push @Measurements,
            {   # rba_SvbbEtk_ProcessStartTime_KWB
                'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbEtk_StimValuesReplaceTime'},
                'rba_ArxmlGen_MeasCategory'         => {'content' => 'Array'},
                'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.0f'},
                'rba_ArxmlGen_MeasLongName'         => {'content' => 'CPU time-stamp: time when RPU value is taken into account by ECU'},
                'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
                'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbEtk/rba_SvbbEtk_TimeMaesurement_ApplType_au32'},
            };
        }


    }

    my $rba_ArxmlGen_CompContent=
    {
        'rba_ArxmlGen_Comp__KEY'          => {'content' => 'rba_SvbbEtk'},
        'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompId'             => {'content' => '255'},
        'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'       => {'content' => 'Etk specific parts of Service Based Bypass'},
        'rba_ArxmlGen_CompVersionAr'      => {'content' => '4.0.3'},
        'rba_ArxmlGen_CompVersionSw'      => {'content' => '2.0.0'},
        'rba_ArxmlGen_ApplDataType'       => \@Applicationtypes,
        'rba_ArxmlGen_CalParam'           => \@CalibrationParams,
        'rba_ArxmlGen_CompuMethod'        => \@CompuMethods,
        'rba_ArxmlGen_Measurement'        => \@Measurements,
        'rba_ArxmlGen_ImplDataType'       => \@Implementationtypes,
    };

    if($$SvbbConfig{EtkEnable})
    {
        $$rba_ArxmlGen_CompContent{rba_ArxmlGen_CompMappingSetRef}  = {'content' => '/RB/RBA/rba_SvbbDrv/DataTypeMappingSets/DataTypeMappingSet'};
    }

    ###########################
    # Push to rba_ArxmlGen
    ###########################
    conf_process::Push
    (
        'rba_SvbbEtk',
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
# SvbbXcp_PushToArxml: Prepare Push content and push it to rba_Arxml.
#
# Calibration parameters and measurementent entries are pushed to arxmlgen
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub SvbbXcp_PushToArxml
{
    my ($SvbbConfig) = @_;

    my @Applicationtypes;
    my @CalibrationParams;
    my @Measurements;
    my @Implementationtypes;
    my @CompuMethods;

    if($$SvbbConfig{XcpEnable})
    {
        push @Applicationtypes,
        {   # rba_BypXcp_EcucPrimitive01_u8
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbXcp_EcucPrimitive01_u8'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
            'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
        };
        ################################
        # MaxLostRasterCal #
        ################################
        if ($$SvbbConfig{Xcp}{MaxLostRasterCalEnable})
        {
            push @CalibrationParams,
            {   # rba_SvbbEtk_MaxLostRaster_C
                'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_SvbbXcp_MaxLostRaster_C'},
                'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_CalParamInitValue'      => {'content' => $$SvbbConfig{Xcp}{MaxLostRaster}},
                'rba_ArxmlGen_CalParamLongName'       => {'content' => 'Set maximum number of allowed task delays. 0-254: max allowed Task delay for Service Based Bypass, 255: No Monitoring of Task delay'},
                'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                'rba_ArxmlGen_CalParamApplDataTypeXPrimitiveRef' => {'content' => '/RB/RBA/rba_SvbbDrv/ApplicationDataTypes/rba_SvbbDrv_EcucPrimitive01_u8'},
            };
        }

        ################################
        # rba_SvbbXcp_stEnable #
        ################################

        ############ CompuMethod #########
        my %rba_SvbbXcp_stEnableValues =            # set standard enum values
        (
            RBA_SVBBXCP_USE_STIMDATA                            => {Value => 4, TabVer =>'Stimulivalues_are_used'},
            RBA_SVBBXCP_WAITING_FOR_CALLABEL_E                  => {Value => 3, TabVer =>'Waiting_for_setting_of_calibration_label'},
            RBA_SVBBXCP_WAITING_FOR_STIMDATA_E                  => {Value => 2, TabVer =>'Waiting_for_stimulation_data'},
            RBA_SVBBXCP_WAITING_FOR_STIMDATA_AFTER_RESET_E      => {Value => 1, TabVer =>'Waiting_for_stimulation_data_directly_after_reset'},
            RBA_SVBBXCP_INACTIVE_E                              => {Value => 0, TabVer =>'Inactive'},
        );
        my @SvbbXcpStates;

        my @keys_sorted_by_value = sort { $rba_SvbbXcp_stEnableValues{$a}{Value} <=> $rba_SvbbXcp_stEnableValues{$b}{Value} } (keys %rba_SvbbXcp_stEnableValues);
        foreach my $key(@keys_sorted_by_value)
        {
            push @SvbbXcpStates,
            { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $key },
              'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => $rba_SvbbXcp_stEnableValues{$key}{Value} },
              'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
              'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $rba_SvbbXcp_stEnableValues{$key}{TabVer} },
            },
        }

        push @CompuMethods,
        {   # rba_SvbbXcp_StateEnable_CM
            'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_SvbbXcp_StateEnable_CM'},
            'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
            'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod for SvbbXcp state'},
            'rba_ArxmlGen_CompuMethodTextEntry'      => \@SvbbXcpStates,
        };

        push @Applicationtypes,
        {   # rba_SvbbXcp_StateEnable_ApplType_u8
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbXcp_StateEnable_ApplType_u8'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbXcp/rba_SvbbXcp_StateEnable_CM'},
            'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
        };

        push @Implementationtypes,
        {   # rba_SvbbXcp_MissingStimValues_ImplType_au8
            'rba_ArxmlGen_ImplDataType__KEY'          => {'content' => 'rba_SvbbXcp_MissingStimValues_ImplType_au8'},
            'rba_ArxmlGen_ImplDataTypeCategory'       => {'content' => 'Array'},
            'rba_ArxmlGen_ImplDataTypeLongName'       => {'content' => 'Array of uint8 as an implementation data type'},
            'rba_ArxmlGen_ImplDataTypeNumElements'    => {'content' => $$SvbbConfig{NumSp}},
            'rba_ArxmlGen_ImplDataTypeSub'            =>
            {
                'rba_ArxmlGen_ImplDataTypeSub__KEY'   => {'content' => 'rba_SvbbXcp_ImpllDataTypeSub'},
                'rba_ArxmlGen_ImplDataTypeSubRef'     => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
            },
        };
        push @Applicationtypes,
        {   # rba_SvbbXcp_MissingStimValues_ApplType_au8
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbXcp_MissingStimValues_ApplType_au8'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Array'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Array of uint8 as an application data type'},
            'rba_ArxmlGen_ApplDataTypeNumElements'    => {'content' => $$SvbbConfig{NumSp}},
            'rba_ArxmlGen_ApplDataTypeImplOwnRef'     => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbXcp/rba_SvbbXcp_MissingStimValues_ImplType_au8'},
            'rba_ArxmlGen_ApplDataTypeSub'            =>
            {
                'rba_ArxmlGen_ApplDataTypeSub__KEY'   => {'content' => 'rba_SvbbXcp_EcucPrimitive01_u8'},
#                'rba_ArxmlGen_ApplDataTypeSubRef'  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbDrv/rba_SvbbDrv_EcucPrimitive01_u8'},
                'rba_ArxmlGen_ApplDataTypeSubXPrimitiveRef' => {'content' => '/RB/RBA/rba_SvbbXcp/ApplicationDataTypes/rba_SvbbXcp_EcucPrimitive01_u8'},
            },
        };

        push @Measurements,
        {   # rba_SvbbXcp_ctMissingStimData_au8
            'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbXcp_ctMissingStimData_au8'},
            'rba_ArxmlGen_MeasCategory'         => {'content' => 'Array'},
            'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.0f'},
            'rba_ArxmlGen_MeasLongName'         => {'content' => 'Taskdelay of ServiceBasedBypass via XcpOnCan for each ServicePoint'},
            'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
            'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbXcp/rba_SvbbXcp_MissingStimValues_ApplType_au8'},
        };


        push @Measurements,
        {   # rba_SvbbXcp_stEnable
            'rba_ArxmlGen_Measurement__KEY'     => {'content' => 'rba_SvbbXcp_stEnable'},
            'rba_ArxmlGen_MeasCategory'         => {'content' => 'Simple'},
            'rba_ArxmlGen_MeasDispFormat'       => {'content' => '%5.1f'},
            'rba_ArxmlGen_MeasLongName'         => {'content' => 'Internal state of Service Based Bypass via XcpOnCan'},
            'rba_ArxmlGen_MeasAddrMethodRef'    => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
            'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbXcp/rba_SvbbXcp_StateEnable_ApplType_u8'},
        };

        ################################
        # rba_SvbbXcp_Enable_C #
        ################################
        {
            ############ CompuMethod #########

            # set standard enum values
            my %rba_SvbbXcp_Enable_C_Values =
            (
                RBA_SVBB_ENABLE_AFTER_RESET_E => {Value => 3, TabVer =>'Enable_after_reset'},
                RBA_SVBB_ENABLE_ALWAYS_E      => {Value => 2, TabVer =>'Enable_always'},
                RBA_SVBB_ENABLE_NOW_E         => {Value => 1, TabVer =>'Enable_now'},
                RBA_SVBB_DISABLE_E            => {Value => 0, TabVer =>'Disable'},
            );


            my @SvbbXcpEnable;
            my @keys_sorted_by_value = sort { $rba_SvbbXcp_Enable_C_Values{$a}{Value} <=> $rba_SvbbXcp_Enable_C_Values{$b}{Value} } (keys %rba_SvbbXcp_Enable_C_Values);
            foreach my $key(@keys_sorted_by_value)
            {
                push @SvbbXcpEnable,
                { 'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $key },
                  'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => $rba_SvbbXcp_Enable_C_Values{$key}{Value} },
                  'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => '1'},
                  'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $rba_SvbbXcp_Enable_C_Values{$key}{TabVer} },
                },
            }

            push @CompuMethods,
            {   # rba_SvbbXcp_Enable_CM
                'rba_ArxmlGen_CompuMethod__KEY'          => {'content' => 'rba_SvbbXcp_Enable_CM'},
                'rba_ArxmlGen_CompuMethodCategory'       => {'content' => 'TextTable'},
                'rba_ArxmlGen_CompuMethodLongName'       => {'content' => 'CompuMethod for SvbbXcp state'},
                'rba_ArxmlGen_CompuMethodTextEntry'      => \@SvbbXcpEnable,
            };

            push @Applicationtypes,
            {   # rba_SvbbXcp_Enable_ApplType_u8
                'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_SvbbXcp_Enable_ApplType_u8'},
                'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Primitive uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
                'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbXcp/rba_SvbbXcp_Enable_CM'},
                'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
            };

            push @CalibrationParams,
            {   # rba_SvbbXcp_Enable_C
                'rba_ArxmlGen_CalParam__KEY'          => {'content' => 'rba_SvbbXcp_Enable_C'},
                'rba_ArxmlGen_CalParamCategory'       => {'content' => 'Simple'},
                'rba_ArxmlGen_CalParamDispFormat'     => {'content' => '%5.1f'},
                'rba_ArxmlGen_CalParamInitValue'      => {'content' => '0'},
                'rba_ArxmlGen_CalParamLongName'       => {'content' => "Enable Service Based Bypass"},
                'rba_ArxmlGen_CalParamAddrMethodRef'  => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
                'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_SvbbXcp/rba_SvbbXcp_Enable_ApplType_u8'},
            };
        }
    }

    my $rba_ArxmlGen_CompContent=
    {
        'rba_ArxmlGen_Comp__KEY'          => {'content' => 'rba_SvbbXcp'},
        'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompId'             => {'content' => '255'},
        'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'       => {'content' => 'Xcp specific parts of Service Based Bypass'},
        'rba_ArxmlGen_CompVersionAr'      => {'content' => '4.0.3'},
        'rba_ArxmlGen_CompVersionSw'      => {'content' => '2.0.0'},
        'rba_ArxmlGen_ApplDataType'       => \@Applicationtypes,
        'rba_ArxmlGen_CalParam'           => \@CalibrationParams,
        'rba_ArxmlGen_CompuMethod'        => \@CompuMethods,
        'rba_ArxmlGen_Measurement'        => \@Measurements,
        'rba_ArxmlGen_ImplDataType'       => \@Implementationtypes,
    };

    if($$SvbbConfig{XcpEnable})
    {
        $$rba_ArxmlGen_CompContent{rba_ArxmlGen_CompMappingSetRef}  = {'content' => '/RB/RBA/rba_SvbbDrv/DataTypeMappingSets/DataTypeMappingSet'};
    }

    ###########################
    # Push to rba_ArxmlGen
    ###########################
    conf_process::Push
    (
        'rba_SvbbXcp',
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
# PushToXcp: Prepare Push content and push it to Xcp.
#
# event-configuration is pushed to Xcp
#
# Parameters:
# $_[1]: $BypConfig [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PushToXcp
{
    my ($SvbbConfig) = @_;

    # Is Svbb for XcpOnCan enabled ?
    if($$SvbbConfig{XcpEnable})
    {

        ###########################
        # Prepare Push-config for XcpEvents
        ###########################
        my @XcpEvents;

        ######################################################################################
        # Events for HBB:
        ######################################################################################
        foreach my $XcpRastername (sort (keys %{$$SvbbConfig{Xcp}{Rasters}}) )
        {
            # STIM - HBB
            my $Event                = $$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{StimEvent};

            my $StimEvent =
            {
               'XcpEventChannelTimeCycle'   => { content => $$Event{EventChannelTimeCycle} },
#               'XcpEventChannelNumber'      => { content => $$Event{EventChannelNumber} },
               'XcpEventChannel__KEY'       => { content => $$Event{EventChannel__KEY} },
               'XcpEventChannelType'        => { content => $$Event{EventChannelType} },
               'XcpEventChannelTimeUnit'    => { content => $$Event{EventChannelTimeUnit} },
               'XcpEventChannelName'        => { content => $$Event{EventChannelName} },
               'XcpEventChannelPriority'    => { content => $$Event{EventChannelPriority} },
               'XcpEventChannelShortName'   => { content => $$Event{EventChannelShortName} },
            };

            if (defined ($$Event{EventChannelRefComplementaryBypass}))
            {
               $$StimEvent{XcpEventChannelRefComplementaryBypass}{content}= $$Event{EventChannelRefComplementaryBypass};
            }


            push @XcpEvents, $StimEvent;

            # DAQ - HBB
            $Event                = $$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{DaqEvent};

            my $DaqEvent =
            {
               'XcpEventChannelTimeCycle'   => { content => $$Event{EventChannelTimeCycle} },
#               'XcpEventChannelNumber'      => { content => $$Event{EventChannelNumber} },
               'XcpEventChannel__KEY'       => { content => $$Event{EventChannel__KEY} },
               'XcpEventChannelType'        => { content => $$Event{EventChannelType} },
               'XcpEventChannelTimeUnit'    => { content => $$Event{EventChannelTimeUnit} },
               'XcpEventChannelName'        => { content => $$Event{EventChannelName} },
               'XcpEventChannelPriority'    => { content => $$Event{EventChannelPriority} },
               'XcpEventChannelShortName'   => { content => $$Event{EventChannelShortName} },
            };

            if (defined ($$Event{EventChannelRefComplementaryBypass}))
            {
               $$DaqEvent{XcpEventChannelRefComplementaryBypass}{content}= $$Event{EventChannelRefComplementaryBypass};
            }

            push @XcpEvents, $DaqEvent;
        }

        #################################################################################
        # Events for Svbb:
        #################################################################################
        foreach my $SpName (sort keys(%{$$SvbbConfig{ServicePoints}}))
        {
            if ($$SvbbConfig{ServicePoints}{$SpName}{Hooked} == 0)
            {
                # STIM - conventional SP
                my $Event                = $$SvbbConfig{ServicePoints}{$SpName}{StimEvent};

                my $StimEvent =
                {
                   'XcpEventChannelTimeCycle'   => { content => $$Event{EventChannelTimeCycle} },
#                   'XcpEventChannelNumber'      => { content => $$Event{EventChannelNumber} },
                   'XcpEventChannel__KEY'       => { content => $$Event{EventChannel__KEY} },
                   'XcpEventChannelType'        => { content => $$Event{EventChannelType} },
                   'XcpEventChannelTimeUnit'    => { content => $$Event{EventChannelTimeUnit} },
                   'XcpEventChannelName'        => { content => $$Event{EventChannelName} },
                   'XcpEventChannelPriority'    => { content => $$Event{EventChannelPriority} },
                   'XcpEventChannelShortName'   => { content => $$Event{EventChannelShortName} },
                };

                if (defined ($$Event{EventChannelRefComplementaryBypass}))
                {
                   $$StimEvent{XcpEventChannelRefComplementaryBypass}{content}= $$Event{EventChannelRefComplementaryBypass};
                }


                push @XcpEvents, $StimEvent;

                # DAQ - conventional SP
                $Event                = $$SvbbConfig{ServicePoints}{$SpName}{DaqEvent};

                my $DaqEvent =
                {
                   'XcpEventChannelTimeCycle'   => { content => $$Event{EventChannelTimeCycle} },
#                   'XcpEventChannelNumber'      => { content => $$Event{EventChannelNumber} },
                   'XcpEventChannel__KEY'       => { content => $$Event{EventChannel__KEY} },
                   'XcpEventChannelType'        => { content => $$Event{EventChannelType} },
                   'XcpEventChannelTimeUnit'    => { content => $$Event{EventChannelTimeUnit} },
                   'XcpEventChannelName'        => { content => $$Event{EventChannelName} },
                   'XcpEventChannelPriority'    => { content => $$Event{EventChannelPriority} },
                   'XcpEventChannelShortName'   => { content => $$Event{EventChannelShortName} },
                };

                if (defined ($$Event{EventChannelRefComplementaryBypass}))
                {
                   $$DaqEvent{XcpEventChannelRefComplementaryBypass}{content}= $$Event{EventChannelRefComplementaryBypass};
                }

                push @XcpEvents, $DaqEvent;
            }
        }
        # Ehooks
        foreach my $SpName (sort keys(%{ $$SvbbConfig{Xcp}{SpEhooks} }))
        {
            # STIM - conventional SP
            my $Event                = $$SvbbConfig{Xcp}{SpEhooks}{$SpName}{StimEvent};

            my $StimEvent =
            {
               'XcpEventChannelTimeCycle'   => { content => $$Event{EventChannelTimeCycle} },
#               'XcpEventChannelNumber'      => { content => $$Event{EventChannelNumber} },
               'XcpEventChannel__KEY'       => { content => $$Event{EventChannel__KEY} },
               'XcpEventChannelType'        => { content => $$Event{EventChannelType} },
               'XcpEventChannelTimeUnit'    => { content => $$Event{EventChannelTimeUnit} },
               'XcpEventChannelName'        => { content => $$Event{EventChannelName} },
               'XcpEventChannelPriority'    => { content => $$Event{EventChannelPriority} },
               'XcpEventChannelShortName'   => { content => $$Event{EventChannelShortName} },
            };

            if (defined ($$Event{EventChannelRefComplementaryBypass}))
            {
               $$StimEvent{XcpEventChannelRefComplementaryBypass}{content}= $$Event{EventChannelRefComplementaryBypass};
            }

            push @XcpEvents, $StimEvent;

            # DAQ - conventional SP
            $Event                = $$SvbbConfig{Xcp}{SpEhooks}{$SpName}{DaqEvent};

            my $DaqEvent =
            {
               'XcpEventChannelTimeCycle'   => { content => $$Event{EventChannelTimeCycle} },
#               'XcpEventChannelNumber'      => { content => $$Event{EventChannelNumber} },
               'XcpEventChannel__KEY'       => { content => $$Event{EventChannel__KEY} },
               'XcpEventChannelType'        => { content => $$Event{EventChannelType} },
               'XcpEventChannelTimeUnit'    => { content => $$Event{EventChannelTimeUnit} },
               'XcpEventChannelName'        => { content => $$Event{EventChannelName} },
               'XcpEventChannelPriority'    => { content => $$Event{EventChannelPriority} },
               'XcpEventChannelShortName'   => { content => $$Event{EventChannelShortName} },
            };

            if (defined ($$Event{EventChannelRefComplementaryBypass}))
            {
               $$DaqEvent{XcpEventChannelRefComplementaryBypass}{content}= $$Event{EventChannelRefComplementaryBypass};
            }

            push @XcpEvents, $DaqEvent;
        }

        ##########################################################################################################
        # Prepare push config for XcpEventChannelA2L
        ##########################################################################################################
        my $XcpEventChannelA2L =
        {
            'XcpEventChannelA2L__KEY'             => { content => 'XcpEventChannelA2L_rba_Svbb' },
        };

        #####################
        # EventRefs
        my @EventRefs;
        foreach my $Event (@XcpEvents)
        {
            my $EventRef;
            my $Name = $$Event{XcpEventChannelName}{content};
            $$EventRef{content} = '/RB/UBK/Project/EcucModuleConfigurationValuess/Xcp/XcpConfig/'.$Name;
            push @EventRefs, $EventRef;
        }
        $$XcpEventChannelA2L{XcpEventChannelRef} = \@EventRefs;

        #####################
        # MinCycletime
        if (defined ($$SvbbConfig{Xcp}{MinCycleTime}) )
        {
            $$XcpEventChannelA2L{XcpEventChannelMinCycleTimeCycle}{content} = $$SvbbConfig{Xcp}{MinCycleTime};
        }

        ##########################################################################################################
        # Push all events to XCP, if something is available
        ##########################################################################################################
        if (scalar(@XcpEvents) > 0)
        {
            conf_process::Push
            (
                'rba_Svbb',
                ['Xcp','XcpConfig','XcpEventChannel'],
                \@XcpEvents,
                '/AUTOSAR_Xcp/EcucModuleDefs',
            );

            conf_process::Push
            (
                'rba_Svbb',
                ['Xcp','XcpA2LFile','XcpEventChannelA2L'],
                $XcpEventChannelA2L,
                '/AUTOSAR_Xcp/EcucModuleDefs',
            );
        }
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


    # require the rba_Svbb submodules
    RequireRbaSvbbModules($path_scripts_s);

    ###################################################
    # Create Paths to all generated files and inputfiles
    ###################################################
    #Svbb
    my $rba_Svbb_Cfg_h_FileName_s                 = $path_headers_s. 'rba_Svbb_Cfg.h';
    my $rba_Svbb_Cfg_h_TemplateName_s             = $path_scripts_s. 'rba_Svbb_Cfg.ht';
    my $rba_Svbb_Cfg_c_FileName_s                 = $path_headers_s. 'rba_Svbb_Cfg.c';
    my $rba_Svbb_Cfg_c_TemplateName_s             = $path_scripts_s. 'rba_Svbb_Cfg.ct';
    my $rba_Svbb_rba_Svbb_Cfg_h_FileName_s        = $path_headers_s. 'rba_Svbb_rba_Svbb_Cfg.h';
    my $rba_Svbb_rba_Svbb_Cfg_h_TemplateName_s    = $path_scripts_s. 'rba_Svbb_rba_Svbb_Cfg.ht';
    my $Svbb_export_FileName_s                    = $path_export_s.  'rba_Svbb_Export.xml';
    my $Svbb_xt_FileName_s                        = $path_scripts_s. 'rba_Svbb_Export.xt';
    my $Svbb_report_FileName_s                    = $path_report_s.  'rba_Svbb_Report.txt';
    my $Svbb_rt_FileName_s                        = $path_scripts_s. 'rba_Svbb_Report.rt';
    my $Svbb_A2l_FileName_s                       = $path_report_s.  'rba_Svbb_A2lSnipplet.txt';
    my $Svbb_A2t_FileName_s                       = $path_scripts_s. 'rba_Svbb_A2lSnipplet.rt';
    my $Svbb_ProcLst_FileName_s                   = $path_report_s.  'rba_Svbb_ProcLst.txt';

    #   rba_SvbbEhooks
    my $rba_SvbbEhooks_Export_FileName_s          = $path_export_s.  'rba_SvbbEhooks_Export.xml';
    my $rba_SvbbEhooks_Export_xt_FileName_s       = $path_scripts_s. 'rba_Svbb_EhooksExport.xt';

    # Get current function name
    my $nameAction_s = (caller(0))[3];
    my $SvbbConfig_ph;

    #Initialize error and warning information
    $SvbbConfig_ph = IniGeneralConfiguration($SvbbConfig_ph);


    # Get the ECUC values for this module
    my $ecuc_ph;
    $ecuc_ph = conf_process::Pop("rba_Svbb");

    # Check if there is rba_Svbb configuration available
    if(defined $ecuc_ph)
    {
        # Evaluate the ECUC values for this module
        $SvbbConfig_ph = GetGeneralConfig($ecuc_ph, $SvbbConfig_ph);

        if ($$SvbbConfig_ph{Enable} && $$SvbbConfig_ph{EtkEnable})
        {
            $$SvbbConfig_ph{Etk} = GetEtkConfig($ecuc_ph);
        }
        else
        {
            $$SvbbConfig_ph{Etk}{ReadAreaSize}  = 0;
            $$SvbbConfig_ph{Etk}{WriteAreaSize} = 0;
            $$SvbbConfig_ph{Etk}{DistabType}    = 'NoDistabTypePushed';
            $$SvbbConfig_ph{EtkEnable}          = 0;
        }

        if ($$SvbbConfig_ph{Enable} && $$SvbbConfig_ph{XcpEnable})
        {
            $$SvbbConfig_ph{Xcp} = GetXcpConfig($ecuc_ph);
        }
        else
        {
            $$SvbbConfig_ph{XcpEnable}          = 0;
        }

        if ($$SvbbConfig_ph{Enable})
        {
            $SvbbConfig_ph = Process_Configuration($SvbbConfig_ph);
        }
        else
        {
            $$SvbbConfig_ph{NumSp}              = 0;
        }
    }
    else
    {
        $$SvbbConfig_ph{Errors} = rba_Svbb_Services::AddError('No Svbb configuration present existing.',$$SvbbConfig_ph{Errors});
    }

    PushToOtherModules($SvbbConfig_ph);

    #########################################################################
    # Push to rba_ArxmlGen to generate calibration labels and measurment entries
    #########################################################################
    PushToArxml($SvbbConfig_ph);
    PushToBypAdapt($SvbbConfig_ph);
    PushToXcp($SvbbConfig_ph);

    ###################################################
    # Write the filled out template to the output file
    ###################################################
    # Svbb
    conf_process::GenerateFile($rba_Svbb_Cfg_h_FileName_s,           rba_Svbb_Generate::Generate_rba_Svbb_Cfg_h          ( $rba_Svbb_Cfg_h_TemplateName_s,          $SvbbConfig_ph ));
    conf_process::GenerateFile($rba_Svbb_Cfg_c_FileName_s,           rba_Svbb_Generate::Generate_rba_Svbb_Cfg_c          ( $rba_Svbb_Cfg_c_TemplateName_s,          $SvbbConfig_ph ));
    conf_process::GenerateFile($rba_Svbb_rba_Svbb_Cfg_h_FileName_s,  rba_Svbb_Generate::Generate_rba_Svbb_rba_Svbb_Cfg_h ( $rba_Svbb_rba_Svbb_Cfg_h_TemplateName_s, $SvbbConfig_ph ));
    conf_process::GenerateFile($Svbb_export_FileName_s,              rba_Svbb_Generate::GenerateExport                   ( $Svbb_xt_FileName_s,                     $SvbbConfig_ph ));
    conf_process::GenerateFile($Svbb_report_FileName_s,              rba_Svbb_Generate::GenerateReport                   ( $Svbb_rt_FileName_s,                     $SvbbConfig_ph));
    conf_process::GenerateFile($Svbb_A2l_FileName_s,                 rba_Svbb_Generate::GenerateA2lSnipplet              ( $Svbb_A2t_FileName_s,                    $SvbbConfig_ph));
    conf_process::GenerateFile($Svbb_ProcLst_FileName_s,             rba_Svbb_Generate::Generate_rba_Svbb_ProcLst        ( $SvbbConfig_ph));

    #   rba_SvbbEhooks
    conf_process::GenerateFile($rba_SvbbEhooks_Export_FileName_s,   rba_Svbb_Generate::Generate_rba_SvbbEhooks_Export_xml ( $rba_SvbbEhooks_Export_xt_FileName_s,    $SvbbConfig_ph ));


    # break BCT, if there has been some configuration errors
    if ( $$SvbbConfig_ph{Errors}{NumErrors} > 0 )
    {
        my $ErrorText = "\nError in $nameAction_s:\n";
        foreach my $Message  (@{$$SvbbConfig_ph{Errors}{Messages}})
        {
            $ErrorText .= "$Message\n";
        }
        conf_process::Exit($ErrorText);
    }

    return;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEtkConfig: Get general configuration of rba_Svbb
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> refernece to ECUC-values which wehere provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetEtkConfig
{
    my ($ecuc_ph_temp) = @_;
    my $MyEtkConfig_ph;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyEcuc_ph          = clone ($ecuc_ph_temp);

    ###############################################################
    # Get values from EcuC-Values configuration files
    ###############################################################

    # rba_Svbb_76_VolkswagenFeature
    if ( defined($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_76_VolkswagenFeature}) )
    {
        $$MyEtkConfig_ph{VolkswagenFeature} = conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_76_VolkswagenFeature}{content});
    }
    else
    {
        $$MyEtkConfig_ph{VolkswagenFeature} = 0; # default value is 0, if optional configuration tag is not defined
    }

    if ($$MyEtkConfig_ph{VolkswagenFeature} == 0)
    {
        # config is evaluated only, if VolkswagenFeature is disabled

        # rba_Svbb_70_EtkDisableWithReset
        $$MyEtkConfig_ph{DisableWithReset}  = conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_70_EtkDisableWithReset}{content});

    }
    else
    {
        # config is not evaluated, if VolkswagenFeature is enabled

        # rba_Svbb_70_EtkDisableWithReset
        $$MyEtkConfig_ph{DisableWithReset}  = 1;
    }

    # rba_Svbb_70_EtkMaxLostRasterCalEnable
    $$MyEtkConfig_ph{MaxLostRasterCalEnable}= conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_70_EtkMaxLostRasterCalEnable}{content});

    # rba_Svbb_70_EtkMaxLostRaster
    $$MyEtkConfig_ph{MaxLostRaster}         = rba_Svbb_Services::AnyToInt($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_70_EtkMaxLostRaster}{content});

    # rba_Svbb_70_EtkMonitor
    $$MyEtkConfig_ph{Monitor}               = conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_70_EtkMonitor}{content});

    # rba_Svbb_71_ReadSize
    $$MyEtkConfig_ph{ReadAreaSize}          = rba_Svbb_Services::AnyToInt($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_71_ReadSize}{content});

    # rba_Svbb_71_WriteSize
    $$MyEtkConfig_ph{WriteAreaSize}         = rba_Svbb_Services::AnyToInt($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_71_WriteSize}{content});


    # rba_Svbb_75_TimestampsEnable
    if ( defined($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_75_TimestampsEnable}) )
    {
        $$MyEtkConfig_ph{TimestampsEnable}  = conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_75_TimestampsEnable}{content});
    }
    else
    {
        $$MyEtkConfig_ph{TimestampsEnable}  = 0; # default value is 0, if optional configuration tag is not defined
    }

    # rba_Svbb_77_MaxWaitTime
    if ( defined($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_77_MaxWaitTime}) )
    {
        $$MyEtkConfig_ph{MaxWaitTime}       = $$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_70_Etk}{rba_Svbb_77_MaxWaitTime}{content};
    }
    else
    {
        $$MyEtkConfig_ph{MaxWaitTime}       = 10; # default value is 10, if optional configuration tag is not defined
    }

    # rba_Svbb_80_Pushed_Distab
    {
        # rba_Svbb_81_DistabType
        $$MyEtkConfig_ph{DistabType} = $$MyEcuc_ph{rba_Svbb_80_Pushed_Distab}{rba_Svbb_81_DistabType}{content};

        # rba_Svbb_85_DistabPrio
        my @DataAquisitionChannels;
        foreach my $PushedAquisitionChannel (sort(@{$$MyEcuc_ph{rba_Svbb_80_Pushed_Distab}{rba_Svbb_85_DistabPrio}}))
        {
            my %DataAquisitionChannel;

            $DataAquisitionChannel{Min} = $$PushedAquisitionChannel{rba_Svbb_86_DistabPrioStart}{content};
            $DataAquisitionChannel{Max} = $$PushedAquisitionChannel{rba_Svbb_87_DistabPrioEnd}{content};
            push @DataAquisitionChannels, \%DataAquisitionChannel;
        }
        $$MyEtkConfig_ph{DataAquisitionChannel} = \@DataAquisitionChannels;

        # rba_Svbb_82_DistabTrigger
        my @Triggers;
        foreach my $PushedTriggers (sort(@{$$MyEcuc_ph{rba_Svbb_80_Pushed_Distab}{rba_Svbb_82_DistabTrigger}}))
        {
            my $ctTrigger;
            for ($ctTrigger=$$PushedTriggers{rba_Svbb_83_DistabTriggerStart}{content}; $ctTrigger<=$$PushedTriggers{rba_Svbb_84_DistabTriggerEnd}{content}; $ctTrigger++)
            {

                my %Trigger;
                $Trigger{Number} = $ctTrigger;
                $Trigger{Type}   = 'DIRECT';
                push @Triggers, \%Trigger;
            }
        }
        $$MyEtkConfig_ph{Triggers} = \@Triggers;
    }

    # rba_Svbb_90_Pushed_Byp
    {
        # rba_Svbb_94_HbbRaster
        my @Rasters = ();
        if (exists ($$MyEcuc_ph{rba_Svbb_90_Pushed_Byp}{rba_Svbb_94_HbbRaster} ))
        {
            # without sort, because the sequence shall be identical as provided by rba_Byp
            foreach my $Raster ( @{$$MyEcuc_ph{rba_Svbb_90_Pushed_Byp}{rba_Svbb_94_HbbRaster}})
            {
                push @Rasters,$$Raster{content};
            }
        }
        $$MyEtkConfig_ph{HbbRasters} = \@Rasters;
    }


    return $MyEtkConfig_ph;
}


#----------------------------------------------------------------------------------------------------------------------
# GetXcpConfig: Get general configuration of rba_Svbb
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> refernece to ECUC-values which wehere provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetXcpConfig
{
    my ($ecuc_ph_temp) = @_;
    my $MyXcpConfig_ph;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyEcuc_ph          = clone ($ecuc_ph_temp);

    ###############################################################
    # Get values from EcuC-Values configuration files
    ###############################################################
    if ( not defined ($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_76_XcpOnCan}) )
    {
        my $ErrorText ='';
        $ErrorText .= "Error in configuration of rba_Svbb via XcpOnCan:\n";
        $ErrorText .= "Svbb via XcpOnCan is configured but the XCP configuration block rba_Svbb_76_XcpOnCan is missing !\n";
        $$MyEcuc_ph{Errors} = rba_Svbb_Services::AddError($ErrorText,$$MyEcuc_ph{Errors});
    }

    # rba_Svbb_76_XcpOnCanMaxLostRaster
    $$MyXcpConfig_ph{MaxLostRaster}    = rba_Svbb_Services::AnyToInt($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_76_XcpOnCan}{rba_Svbb_76_XcpOnCanMaxLostRaster}{content});

    # rba_Svbb_76_XcpOnCanMaxLostRasterCalEnable
    $$MyXcpConfig_ph{MaxLostRasterCalEnable} = conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_76_XcpOnCan}{rba_Svbb_76_XcpOnCanMaxLostRasterCalEnable}{content});

    # rba_Svbb_77_XcpEventChannelMinCycleTimeCycle
    if (defined ($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_76_XcpOnCan}{rba_Svbb_77_XcpEventChannelMinCycleTimeCycle}{content}) )
    {
        $$MyXcpConfig_ph{MinCycleTime} = $$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_76_XcpOnCan}{rba_Svbb_77_XcpEventChannelMinCycleTimeCycle}{content};
    }
    else
    {
        $$MyXcpConfig_ph{MinCycleTime} = undef;
    }

    # rba_Svbb_96_HbbXcpOnCanRaster
    $$MyXcpConfig_ph{NumRasters} = 0;
    if (exists ($$MyEcuc_ph{rba_Svbb_90_Pushed_Byp}{rba_Svbb_96_HbbXcpOnCanRaster} ))
    {
        foreach my $Raster ( @{$$MyEcuc_ph{rba_Svbb_90_Pushed_Byp}{rba_Svbb_96_HbbXcpOnCanRaster}})
        {
            my $Rastername = $$Raster{content};

            $$MyXcpConfig_ph{Rasters}{$Rastername}{RasterName}  = $Rastername;

            $$MyXcpConfig_ph{NumRasters} ++;
        }
    }

    return $MyXcpConfig_ph;
}

#----------------------------------------------------------------------------------------------------------------------
# GetOsReplaceInfo: Get content which is pushed to Os for replacing processes.
#
# return:  Array which can be pushed to Os  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetOsReplaceInfo
{
    my ($GivenGeneralConfig_ph) = @_;

    my $MyGeneralConfig_ph          = clone ($GivenGeneralConfig_ph);     #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my @ReplProcesses;              # return value;
    my %ServicePointsOs;            # temporary used hash, which contains all SpNames

    # Get a list of all processes, that shall be replaced by Os
    foreach my $ServicePointName ( sort ( keys %{ $$MyGeneralConfig_ph{ServicePoints} } ) )
    {
        my %ServicePoint = %{ $$MyGeneralConfig_ph{ServicePoints}{$ServicePointName} };

        if ($ServicePoint{ProcReplace})
        {
            my $New_ProcName   = $ServicePoint{NewProcName};
            my $Proc_OrgName   = $ServicePoint{FuncToCall};
            $ServicePointsOs{$Proc_OrgName} = $New_ProcName;
        }
    }

    # shall at least on process be replaced ?
    if (scalar( keys %ServicePointsOs) > 0)
    {
        # get OS hash
        my $ecucOs_ph;
        $ecucOs_ph = conf_process::Pop("OS");

        ###################################################################################
        # Find all processes in task-scheduling to replace
        my $ctReplace = 0;  # Variable is used to get unique values for rba_OsShell_ReplaceProcess__KEY

        foreach my $TaskSet (@{$$ecucOs_ph{OS_PROCESS_LIST}})   # loop over all tasks
        {
            my $Taskname = $$TaskSet{OS_TASKNAME_REF}{content}; # Get taskname
            foreach my $ProcSet (@{$$TaskSet{OS_PROCESS}})      # loop over all processes inside current task
            {
                my $ProcName = $$ProcSet{content};              # get processname

                if (defined ($ServicePointsOs{$ProcName}) )     # shall $ProcName be replaced by SP ?
                {
                    my $SpName = $ServicePointsOs{$ProcName};
                    my $Sp     = $$MyGeneralConfig_ph{ServicePoints}{$SpName};
                    $ctReplace++;
                    # this hash is part of push to OS
                    my $ReplaceProc =
                    {
                        'Module' => 'rba_Svbb',
                        'rba_OsShell_NameReplaceInTask'     => {'content' => $Taskname},
                        'rba_OsShell_OriginalProcess'       => {'content' => $$Sp{FuncToCall} },
                        'rba_OsShell_ReplacementProcess'    => {'content' => $$Sp{NewProcName} },

                        'rba_OsShell_ReplaceProcess__KEY'   => {'content' => "rba_Svbb_ReplaceProcess_$ctReplace"},
                    };
                    # Add Replacement Information to hash that shall be pushed to OS
                    push @ReplProcesses, $ReplaceProc;
                };
            }
        }
    }

    return \@ReplProcesses;
}


#----------------------------------------------------------------------------------------------------------------------
# GetGeneralConfig: Get general configuration of rba_Svbb
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> refernece to ECUC-values which wehere provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetSpConfigForOsProcessList
{
    my ($GivenGeneralConfig_ph, $ctSpNumber) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyGeneralConfig_ph          = clone ($GivenGeneralConfig_ph);

    if (defined @{$$MyGeneralConfig_ph{Processes}})
    {
        # get OS hash
        my $ecucOs_ph;
        $ecucOs_ph = conf_process::Pop("OS");

        ###########################################
        # Get a list with all OsProcessRequire.
        my $ProRequireList;
        foreach my $ProcRequireSet (@{$$ecucOs_ph{OS_PROCESS_REQUIRE}})
        {   # get a hash containing all ProcRequire
            my $Proc_OrgName = $$ProcRequireSet{content};
            $$ProRequireList{$Proc_OrgName} ++;
        }

        ###################################################################################
        # Get a list with all configured SP (SP-name matches to entry in OsProcRequireList)
        foreach my $Proc_OrgName (sort (keys%{$ProRequireList}))
        {
            # check if $Proc_OrgName shall be replaced by SVBB-Process
            foreach my $ConfProcessToReplace (sort(@{$$MyGeneralConfig_ph{Processes}}))
            {
                # replace wildcards in $ConfProcessToReplace configuration
                my $ConfProcessToReplace_RegEx;    # Regular Expression, which is used for processname comparision
                $ConfProcessToReplace_RegEx = '^' . $ConfProcessToReplace . '$';
                $ConfProcessToReplace_RegEx =~ s/\?/./g;      # Replace DOS-Wildcards by RegEx-Wildcards
                $ConfProcessToReplace_RegEx =~ s/\*/.\*/g;    # "?" -> "." and "*" ->  ".*"

                # Shall $ProcRequire_href be replaced by SVBB-Process?
                if ( $Proc_OrgName =~ m/$ConfProcessToReplace_RegEx/ )
                {
                    # replace original PROCESS_REQUIRE in OS
                    my $New_ProcName = "rba_Svbb_" . $Proc_OrgName;    # set new ProcName
                    my $SpName = $New_ProcName;

                    my $ServicePointConfig;
                    $$ServicePointConfig{Name}              = $Proc_OrgName;
                    $$ServicePointConfig{FuncToCall}        = $Proc_OrgName;
                    $$ServicePointConfig{NewProcName}       = $New_ProcName;
                    $$ServicePointConfig{ProcessSearchStr}  = $ConfProcessToReplace;
                    $$ServicePointConfig{Hooked}            = 0;
                    $$ServicePointConfig{FunctionList}      = 0;
                    $$ServicePointConfig{ProcessList}       = 1;
                    $$ServicePointConfig{ProcReplace}       = 1;
                    $$ServicePointConfig{Number}            = $ctSpNumber;
                    $$ServicePointConfig{Priority}          = $ctSpNumber;
                    $$ServicePointConfig{HASH_ID}           = uc('RBA_SVBB_SP_'.$SpName);;
                    $$ServicePointConfig{CalToDisable}      = $SpName."_DisableStimuli_C";


                    $$MyGeneralConfig_ph{ServicePoints}{$SpName} = $ServicePointConfig;

                    $$MyGeneralConfig_ph{Etk}{ConventionalServicePoints}{$SpName} ++;
                    $ctSpNumber ++;

                    #Xcp settings
                    {
                        my $FuncToCall = $$MyGeneralConfig_ph{ServicePoints}{$SpName}{FuncToCall};
                        my $DaqEventName  = $FuncToCall."_Measure";
                        my $StimEventName = $FuncToCall."_Stim";

                        # Add Daq-Event
                        $$MyGeneralConfig_ph{ServicePoints}{$SpName}{DaqEvent}  = GetXcpEventDescription($DaqEventName,'DAQ',$$MyGeneralConfig_ph{Xcp}{ctEvents}, $StimEventName);
                        $$MyGeneralConfig_ph{Xcp}{ctEvents} ++;

                        # Add Stim-Event
                        $$MyGeneralConfig_ph{ServicePoints}{$SpName}{StimEvent} = GetXcpEventDescription($StimEventName,'STIM',$$MyGeneralConfig_ph{Xcp}{ctEvents}, $DaqEventName);
                        $$MyGeneralConfig_ph{Xcp}{ctEvents} ++;
                    }
                }
            }
        }
    }

    return ($MyGeneralConfig_ph, $ctSpNumber);
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneralConfig: Get general configuration of rba_Svbb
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
    if (conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_02_DevErrorDetect}{content}))
    {
        $$MyGeneralConfig_ph{DevErrorDetect} = 'STD_ON';
    }
    else
    {
        $$MyGeneralConfig_ph{DevErrorDetect} = 'STD_OFF';
    }

    # rba_Byp_03_VersionInfoApi
    if (conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_03_VersionInfoApi}{content}))
    {
        $$MyGeneralConfig_ph{VersionInfoApi} = 'STD_ON';
    }
    else
    {
        $$MyGeneralConfig_ph{VersionInfoApi} = 'STD_OFF';
    }

    # rba_Svbb_10_Enable
    $$MyGeneralConfig_ph{Enable}             = conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_10_Enable}{content});

    # rba_Svbb_12_Etk_Enable
    $$MyGeneralConfig_ph{EtkEnable}         = conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_12_Etk_Enable}{content});

    # rba_Svbb_13_Xcp_Enable
    $$MyGeneralConfig_ph{XcpEnable}          = conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_13_Xcp_Enable}{content});

    # rba_Svbb_20_DisableStimByLabel
    $$MyGeneralConfig_ph{DisableStimByLabel} = conf_process::GetBoolean($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_20_DisableStimByLabel}{content});

    #rba_Svbb_60_ProcessList
    if (defined($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_60_OsProcessList}))
    {
        foreach my $Proc (@{$$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_60_OsProcessList}{rba_Svbb_60_ProcessName}})
        {
            push @{$$MyGeneralConfig_ph{Processes}}, $$Proc{content};
        }
    }

    # rba_Svbb_65_FunctionList
    if (defined($$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_65_FunctionList}))
    {
        foreach my $SP_Raw (sort(@{$$MyEcuc_ph{rba_Svbb_01_General}{rba_Svbb_65_FunctionList}{rba_Svbb_65_SP}}))
        {
            my $FuncToCall  = $$SP_Raw{rba_Svbb_65_SP_FuncName}{content};
            my $SpName      = $$SP_Raw{rba_Svbb_65_SP_Name}{content};
            my $ProcReplace = 1;   # default value is true to be backwards compatible

            if(defined ($$SP_Raw{rba_Svbb_65_SP_ProcOsReplace}{content}))
            {
                $ProcReplace = conf_process::GetBoolean($$SP_Raw{rba_Svbb_65_SP_ProcOsReplace}{content});
            }

            if (not (defined $$MyGeneralConfig_ph{ServicePoints}{$SpName}))
            {
                $$MyGeneralConfig_ph{ServicePoints}{$SpName}{NewProcName}  = $SpName;
                $$MyGeneralConfig_ph{ServicePoints}{$SpName}{Name}         = $FuncToCall;
                $$MyGeneralConfig_ph{ServicePoints}{$SpName}{FuncToCall}   = $FuncToCall;
                $$MyGeneralConfig_ph{ServicePoints}{$SpName}{Hooked}       = 0;
                $$MyGeneralConfig_ph{ServicePoints}{$SpName}{FunctionList} = 1;
                $$MyGeneralConfig_ph{ServicePoints}{$SpName}{ProcessList}  = 0;
                $$MyGeneralConfig_ph{ServicePoints}{$SpName}{ProcReplace}  = $ProcReplace;
            }
            else
            {
                $$MyGeneralConfig_ph{Warnings} = rba_Svbb_Services::AddWarning("ServicePoint $SpName is configured twice.\nFunction that is called by SP is $FuncToCall and $$MyGeneralConfig_ph{ServicePoints}{$SpName}{FuncToCall}\n$FuncToCall is ignored\n",$$MyGeneralConfig_ph{Warnings});
            }
        }
    }

    # rba_Svbb_90_Pushed_Byp
    {

        # rba_Svbb_95_EHooksNumSp
        if (exists ($$MyEcuc_ph{rba_Svbb_90_Pushed_Byp}{rba_Svbb_95_EhooksNumSp} ))
        {
            $$MyGeneralConfig_ph{SpReservedForEhooks} = $$MyEcuc_ph{rba_Svbb_90_Pushed_Byp}{rba_Svbb_95_EhooksNumSp}{content}
        }
        else
        {
            $$MyGeneralConfig_ph{SpReservedForEhooks} = 0;
        }


    }


    return $MyGeneralConfig_ph;
}

#----------------------------------------------------------------------------------------------------------------------
# Generate Xcp-Event-Descripition for conventional ServicePoints and Hooked ServicePoints
#
# Parameters:
#     $EventName: Name of current event
#     $Type: DAQ or STIM
#     $EventChannelNumber: number of current event, not used anymore with new xcp delivery (12.01.2015)
#     $EventChannelRef: optional parameter: Name of corresponding Stim- or Daq-Event
#
# return:
#----------------------------------------------------------------------------------------------------------------------
sub GetXcpEventDescription
{
    my ($EventName, $Type, $EventChannelNumber, $EventChannelRef) = @_;

    my $EventChannelShortName;
    my $ProcName;
    $Type = uc($Type);

    if ($Type eq 'DAQ')
    {
        $EventChannelShortName = "SP_M".$EventChannelNumber;
    }
    if ($Type eq 'STIM')
    {
        $EventChannelShortName = "SP_S".$EventChannelNumber;
    }

    my $EventConfig =
    {
        EventChannelTimeCycle    => 0,
#        EventChannelNumber       => $EventChannelNumber,
        EventChannelHashId       => 'XCP_EVENT_CHANNEL_NUMBER_'.uc($EventChannelShortName), #define probvided by Xcp.h
        EventChannel__KEY        => $EventName,
        EventChannelTimeUnit     => 'TIMESTAMP_UNIT_1MS',
        EventChannelName         => $EventName,
        EventChannelPriority     => 200, # pretty high prio, maximum is 255, measurment of seg1 is 7 in default config for dgs
        EventChannelShortName    => $EventChannelShortName,
        EventChannelType         => $Type,
        ProcName                 => 'rba_SvbbXcp_'.$EventName.'_Proc',  # only used for HBB
    };

    if ( defined($EventChannelRef))
    {
        $$EventConfig{EventChannelRefComplementaryBypass} = '/RB/UBK/Project/EcucModuleConfigurationValuess/Xcp/XcpConfig/'.$EventChannelRef;
    }

    return $EventConfig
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

    #########################################################################
    # Check, if global switch for Svbb is disabled --> Disable Etk-Interface
    #########################################################################
    if($$GeneralConfig{Enable} == 0)
    {
        # normally this line can not be reached. It just available as backup.
        $$GeneralConfig{EtkEnable} = 0;
        $$GeneralConfig{XcpEnable} = 0;
    }


    if (     $$GeneralConfig{Enable}
         && ($$GeneralConfig{EtkEnable} || $$GeneralConfig{XcpEnable})
       )
    {
        my $ctSpNumber = 1;

        # channel number starting with 100 for XcpOnCan Bypass
        # This is a workaround, because according to XCP-Spec all channel number should be "fortlaufend"
        # In the final solution the channel number is given by Xcp-script and exported to rba_SvbbXcp (e.g. as Hash-Define)
        $$GeneralConfig{Xcp}{EventOffset} = 100;
        $$GeneralConfig{Xcp}{ctEvents}    = $$GeneralConfig{Xcp}{EventOffset};

        #########################################################################
        # Generate a SP with Number 1
        #########################################################################
        {
            my $FirstSpName = 'rba_Svbb_DummyActivate_Proc_Ini';
            $$GeneralConfig{ServicePoints}{$FirstSpName}{NewProcName}  = $FirstSpName;
            $$GeneralConfig{ServicePoints}{$FirstSpName}{Name}         = 'rba_Svbb_DummyActivate';
            $$GeneralConfig{ServicePoints}{$FirstSpName}{FuncToCall}   = 'rba_Svbb_DummyActivate';
            $$GeneralConfig{ServicePoints}{$FirstSpName}{Hooked}       = 0;
            $$GeneralConfig{ServicePoints}{$FirstSpName}{FunctionList} = 1;
            $$GeneralConfig{ServicePoints}{$FirstSpName}{ProcessList}  = 0;
            $$GeneralConfig{ServicePoints}{$FirstSpName}{ProcReplace}  = 0;
            $$GeneralConfig{ServicePoints}{$FirstSpName}{Number}       = $ctSpNumber;
            $$GeneralConfig{ServicePoints}{$FirstSpName}{Priority}     = $ctSpNumber;
            $$GeneralConfig{ServicePoints}{$FirstSpName}{CalToDisable} = $FirstSpName."_DisableStimuli_C";
            $$GeneralConfig{ServicePoints}{$FirstSpName}{HASH_ID}      = uc('RBA_SVBB_SP_'.$FirstSpName);

            $$GeneralConfig{Etk}{ConventionalServicePoints}{$FirstSpName}  ++;
            $ctSpNumber ++;

            #############################################################################
            #Xcp settings
            my $FuncToCall = $$GeneralConfig{ServicePoints}{$FirstSpName}{FuncToCall};
            my $DaqEventName  = $FuncToCall."_Measure";
            my $StimEventName = $FuncToCall."_Stim";

            # Add Daq-Event
            $$GeneralConfig{ServicePoints}{$FirstSpName}{DaqEvent}  = GetXcpEventDescription($DaqEventName,'DAQ',$$GeneralConfig{Xcp}{ctEvents}, $StimEventName);
            $$GeneralConfig{Xcp}{ctEvents} ++;

            # Add Stim-Event
            $$GeneralConfig{ServicePoints}{$FirstSpName}{StimEvent} = GetXcpEventDescription($StimEventName,'STIM',$$GeneralConfig{Xcp}{ctEvents}, $DaqEventName);
            $$GeneralConfig{Xcp}{ctEvents} ++;
        }

        #########################################################################
        # Calculate SP-Numbers for all hooked ServicePoints
        # Generate a SP for each given HBB-Raster
        #########################################################################
        {
            my $LastHookedSp  = 0;
            my $FirstHookedSp = $ctSpNumber;
            foreach my $RasterName (@{$$GeneralConfig{Etk}{HbbRasters}})
            {
                my $HookedSpName = "rba_SvbbEtk_".$RasterName;

                $$GeneralConfig{ServicePoints}{$HookedSpName}{Hooked}              = 1;
                $$GeneralConfig{ServicePoints}{$HookedSpName}{ProcessList}         = 0;
                $$GeneralConfig{ServicePoints}{$HookedSpName}{FunctionList}        = 0;
                $$GeneralConfig{ServicePoints}{$HookedSpName}{ProcReplace}         = 0;
                $$GeneralConfig{ServicePoints}{$HookedSpName}{NewProcNameMeasure}  = 'rba_Svbb_Measure'.$RasterName.'_Proc';
                $$GeneralConfig{ServicePoints}{$HookedSpName}{NewProcNameStim}     = 'rba_Svbb_Stim'.$RasterName.'_Proc';
                $$GeneralConfig{ServicePoints}{$HookedSpName}{Name}                = $HookedSpName;
                $$GeneralConfig{ServicePoints}{$HookedSpName}{Number}              = $ctSpNumber;
                $$GeneralConfig{ServicePoints}{$HookedSpName}{Priority}            = $ctSpNumber;
                $$GeneralConfig{ServicePoints}{$HookedSpName}{HASH_ID}             = uc('RBA_SVBB_HOOK_'.$HookedSpName);
                $$GeneralConfig{ServicePoints}{$HookedSpName}{CalToDisable}        = $HookedSpName."_DisableStimuli_C";

                $$GeneralConfig{Etk}{HookedServicePoints}{$HookedSpName} ++;
                $ctSpNumber ++;
            }

            my $NumHookedSp = scalar(keys(%{$$GeneralConfig{Etk}{HookedServicePoints}}));
            if ($NumHookedSp>0)
            {
                $LastHookedSp  = $ctSpNumber-$FirstHookedSp+1;
            }
            $$GeneralConfig{Etk}{NumHookedServicePoints}  = $NumHookedSp;
            $$GeneralConfig{Etk}{LastHookedServicePoint}  = $LastHookedSp;
            $$GeneralConfig{Etk}{FirstHookedServicePoint} = $FirstHookedSp;
        }

        #########################################################################
        # Process all conventional SP configured with configurationTag "rba_Svbb_60_ProcessList"
        #########################################################################
        ($GeneralConfig, $ctSpNumber) = GetSpConfigForOsProcessList($GeneralConfig, $ctSpNumber);

        #########################################################################
        # Process all conventional SP configured with configurationTag "rba_Svbb_65_FunctionList"
        #########################################################################
        foreach my $SpName (sort keys(%{$$GeneralConfig{ServicePoints}}))
        {
            # check if SP is not already processed
            if (    (not (exists($$GeneralConfig{Etk}{HookedServicePoints}{$SpName})))
                 && (not (exists($$GeneralConfig{Etk}{ConventionalServicePoints}{$SpName})))
               )
            {
                $$GeneralConfig{ServicePoints}{$SpName}{Number}         = $ctSpNumber;
                $$GeneralConfig{ServicePoints}{$SpName}{Priority}       = $ctSpNumber;
                $$GeneralConfig{ServicePoints}{$SpName}{HASH_ID}        = uc('RBA_SVBB_SP_'.$SpName);
                $$GeneralConfig{ServicePoints}{$SpName}{CalToDisable}   = $SpName."_DisableStimuli_C";

                $$GeneralConfig{Etk}{ConventionalServicePoints}{$SpName} ++;
                $ctSpNumber ++;

                #Xcp settings
                {
                    my $FuncToCall = $$GeneralConfig{ServicePoints}{$SpName}{FuncToCall};
                    my $DaqEventName  = $FuncToCall."_Measure";
                    my $StimEventName = $FuncToCall."_Stim";

                    # Add Daq-Event
                    $$GeneralConfig{ServicePoints}{$SpName}{DaqEvent}  = GetXcpEventDescription($DaqEventName,'DAQ',$$GeneralConfig{Xcp}{ctEvents}, $StimEventName);
                    $$GeneralConfig{Xcp}{ctEvents} ++;

                    # Add Stim-Event
                    $$GeneralConfig{ServicePoints}{$SpName}{StimEvent} = GetXcpEventDescription($StimEventName,'STIM',$$GeneralConfig{Xcp}{ctEvents}, $DaqEventName);
                    $$GeneralConfig{Xcp}{ctEvents} ++;
                }
            }
        }

        #########################################################################
        # Get Info which processes shall be replaced by Os
        #########################################################################
        $$GeneralConfig{ReplProcess} = GetOsReplaceInfo($GeneralConfig);

        #########################################################################
        # Process SP for Ehooks (Xcp sepcific handling, not needed for ETK)
        #########################################################################
        for (my $ctSpEhooks=0; $ctSpEhooks<$$GeneralConfig{SpReservedForEhooks}; $ctSpEhooks++)
        {
            my $SpName = "ResForEhooks".$ctSpEhooks;
            my $DaqEventName  = $SpName."_Measure";
            my $StimEventName = $SpName."_Stim";

            # Add Daq-Event
            $$GeneralConfig{Xcp}{SpEhooks}{$SpName}{DaqEvent}  = GetXcpEventDescription($DaqEventName,'DAQ',$$GeneralConfig{Xcp}{ctEvents}, $StimEventName);
            $$GeneralConfig{Xcp}{ctEvents} ++;

            # Add Stim-Event
            $$GeneralConfig{Xcp}{SpEhooks}{$SpName}{StimEvent} = GetXcpEventDescription($StimEventName,'STIM',$$GeneralConfig{Xcp}{ctEvents}, $DaqEventName);
            $$GeneralConfig{Xcp}{ctEvents} ++;
        }

        # calculate number of SP including reserved SP for EHooks
        $$GeneralConfig{NumSp} = scalar(keys(%{$$GeneralConfig{ServicePoints}})) + $$GeneralConfig{SpReservedForEhooks};

        # calculate number of SP which can be activated at the same time
        if ( $$GeneralConfig{NumSp} < MAX_NUM_TRIGGER )
        {
            $$GeneralConfig{NumTrigger} = $$GeneralConfig{NumSp};
        }
        else
        {
            $$GeneralConfig{NumTrigger} = MAX_NUM_TRIGGER;
        }

        if( $$GeneralConfig{Etk}{DistabType} ne 'Distab_V17')
        {
            $$GeneralConfig{EtkEnable} = 0;
            $$GeneralConfig{Warnings} = rba_Svbb_Services::AddWarning('SvbbEtk is disabled, because Distab_V17 is not configured as Distab-Type in configuration of rba_Distab.',$$GeneralConfig{Warnings});
        }


        if ( $$GeneralConfig{XcpEnable} )
        {
            #########################################################################
            # Process all Hooked SP for Xcp
            #########################################################################
            foreach my $XcpRastername (sort (keys %{$$GeneralConfig{Xcp}{Rasters}}) )
            {
                my $DaqEventName  = $XcpRastername."_Measure";
                my $StimEventName = $XcpRastername."_Stim";

                # Add Daq-Event
                $$GeneralConfig{Xcp}{Rasters}{$XcpRastername}{DaqEvent}  = GetXcpEventDescription($DaqEventName,'DAQ',$$GeneralConfig{Xcp}{ctEvents}, $StimEventName);
                $$GeneralConfig{Xcp}{ctEvents} ++;

                # Add Stim-Event
                $$GeneralConfig{Xcp}{Rasters}{$XcpRastername}{StimEvent} = GetXcpEventDescription($StimEventName,'STIM',$$GeneralConfig{Xcp}{ctEvents}, $DaqEventName);
                $$GeneralConfig{Xcp}{ctEvents} ++;
            }

            #########################################################################
            # Check, if at least 1 SP is configured. This means, that at least 2 SP  must be available now
            #########################################################################
            if ( ($$GeneralConfig{NumSp} <= 1) && ($$GeneralConfig{Xcp}{NumRasters} == 0) )
            {
                $$GeneralConfig{Warnings}  = rba_Svbb_Services::AddWarning('SvbbXcp is disabled, because no SP and no raster for HBB is configured.',$$GeneralConfig{Warnings});
                $$GeneralConfig{XcpEnable} = 0;
            }
        }



        if($$GeneralConfig{EtkEnable} == 0)
        {
            # Check, if at least 1 SP is configured. This means, that at least 2 SP  must be available now
            if ($$GeneralConfig{NumSp} <= 1)
            {
                $$GeneralConfig{Warnings}  = rba_Svbb_Services::AddWarning('SvbbEtk is disabled, because no SP is configured.',$$GeneralConfig{Warnings});
                $$GeneralConfig{EtkEnable} = 0;
            }
        }
    }


    # Check if Svbb shall remain activated
    if ($$GeneralConfig{Enable} != 0)
    {
        if( ($$GeneralConfig{EtkEnable} == 0) && ($$GeneralConfig{XcpEnable} == 0) )
        {
            $$GeneralConfig{Warnings} = rba_Svbb_Services::AddWarning('Svbb is disabled, because all SBB-Interfaces (SvbbEtk, SvbbXcp) are disabled.',$$GeneralConfig{Warnings});
            $$GeneralConfig{Enable} = 0;
        }
    }

    $$GeneralConfig{ProcRequire} = GetAllProcRequire($GeneralConfig);

    return $GeneralConfig;
}

#----------------------------------------------------------------------------------------------------------------------
# GetAllProcRequire:
#
# Parameters:
# $_[0]: $GeneralConfig  # General configuration
#
# return: array with all processes, that shall be required
#----------------------------------------------------------------------------------------------------------------------
sub GetAllProcRequire
{
    my ($GeneralConfig) = @_;

    my @ProcRequire=();         # return value

    if ($$GeneralConfig{Enable})
    {
        # Monitoring Process
        push @ProcRequire, 'rba_Svbb_Monitor_Proc';

        # Service Point with Number 1 --> rba_Svbb_DummyActivate_Proc_Ini
        push @ProcRequire, 'rba_Svbb_DummyActivate_Proc_Ini';

        # add ProcRequire for each hooked Service Point
        foreach my $SpName (sort keys(%{$$GeneralConfig{ServicePoints}}))
        {
            if ($$GeneralConfig{ServicePoints}{$SpName}{Hooked} == 1)
            {
                # HBB
                push @ProcRequire, $$GeneralConfig{ServicePoints}{$SpName}{NewProcNameStim};
                push @ProcRequire, $$GeneralConfig{ServicePoints}{$SpName}{NewProcNameMeasure};
            }
        }

        # Proc_Require for XCP
        if ($$GeneralConfig{XcpEnable} == 1)
        {
            foreach my $XcpRastername (sort (keys %{$$GeneralConfig{Xcp}{Rasters}}) )
            {
                push @ProcRequire, $$GeneralConfig{Xcp}{Rasters}{$XcpRastername}{StimEvent}{ProcName};
                push @ProcRequire, $$GeneralConfig{Xcp}{Rasters}{$XcpRastername}{DaqEvent}{ProcName};
            }
        }

    }

    return \@ProcRequire;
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
