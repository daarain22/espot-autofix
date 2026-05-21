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

package rba_BypAdapt_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;
use Clone qw(clone);

my $opt_debug = 0;

#----------------------------------------------------------------------------------------------------------------------
# RegisterBYP: Adapter function provided by DGS-Integration
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub RegisterBYP
{
}


#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework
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

    #Initialize error and warning information
    $ecucGeneral_ph = IniGeneralConfiguration($ecucGeneral_ph);

    # Get the ECUC values for this module
    my $ecuc_ph;
    $ecuc_ph = conf_process::Pop("BYP");

    # Check if there is Bypass configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        $ecucGeneral_ph = GetGeneralConfig($ecuc_ph, $ecucGeneral_ph);
    }
    else
    {
        conf_process::Exit("No Byp configuration present existing.");
    }

    my $PushConfig;
    ($PushConfig, $$ecucGeneral_ph{Errors}, $$ecucGeneral_ph{Warnings}) = PreparePushConfig($ecuc_ph, $$ecucGeneral_ph{Errors}, $$ecucGeneral_ph{Warnings});

    conf_process::Push( 'rba_Byp',
                        ['rba_Byp','rba_Byp_70_Ip'],
                        $PushConfig,
                        '/RB/RBA/rba_Byp/EcucModuleDefs',
                      );


    ########################################################
    # break BCT, if there has been some configuration errors
    ########################################################
    if ( $$ecucGeneral_ph{Errors}{NumErrors} > 0 )
    {
        my $ErrorText = "\nError in $nameAction_s:\n";
        foreach my $Message  (@{$$ecucGeneral_ph{Errors}{Messages}})
        {
            $ErrorText .= "$Message\n";
        }
        conf_process::Exit($ErrorText);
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
    my $path_scripts_s  = $_[2];

    ###################################################
    # Create Paths to all generated files and inputfiles
    ###################################################
    my $rba_BypAdapt_CfgH_FileName_s    = $path_headers_s. 'rba_BypAdapt_Cfg.h';
    my $rba_BypAdapt_ht_FileName_s      = $path_scripts_s. 'rba_BypAdapt_Cfg.ht';
    my $rba_BypAdapt_CfgC_FileName_s    = $path_csources_s.'rba_BypAdapt_Cfg.c';
    my $rba_BypAdapt_ct_FileName_s      = $path_scripts_s. 'rba_BypAdapt_Cfg.ct';
    my $rba_BypAdapt_report_FileName_s  = $path_report_s.  'rba_BypAdapt_Report.txt';
    my $rba_BypAdapt_rt_FileName_s      = $path_scripts_s. 'rba_BypAdapt_Report.rt';
    my $rba_BypAdapt_CfgPavast_FileName_s           = $path_csources_s. 'rba_BypAdapt_Cfg_Pavast.xml';
    my $rba_BypAdapt_TemplatePavast_FileName_s      = $path_scripts_s.  'rba_BypAdapt_Cfg_Pavast.xt';

    # Get current function name
    my $nameAction_s = (caller(0))[3];
    my $ecucGeneral_ph;

    #Initialize error and warning information
    $ecucGeneral_ph = IniGeneralConfiguration($ecucGeneral_ph);

    # Get the ECUC values for this module
    my $ecuc_ph;
    $ecuc_ph = conf_process::Pop("BYP");


    # Check if there is Bypass configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        $ecucGeneral_ph = GetGeneralConfig($ecuc_ph, $ecucGeneral_ph);
    }
    else
    {
        conf_process::Exit("No Byp configuration present existing.");
    }

    # this function is only called to generate warnings to report file by GenerateReport(), which are caused by this functions.
    my $PushConfig;
    ($PushConfig, $$ecucGeneral_ph{Errors}, $$ecucGeneral_ph{Warnings}) = PreparePushConfig($ecuc_ph, $$ecucGeneral_ph{Errors}, $$ecucGeneral_ph{Warnings});

    ###################################################
    # Write the filled out template to the output file
    ###################################################
    conf_process::GenerateFile($rba_BypAdapt_CfgH_FileName_s,       GenerateCfgH      ( $rba_BypAdapt_ht_FileName_s,             $ecucGeneral_ph ));
    conf_process::GenerateFile($rba_BypAdapt_CfgC_FileName_s,       GenerateCfgC      ( $rba_BypAdapt_ct_FileName_s,             $ecucGeneral_ph ));
    conf_process::GenerateFile($rba_BypAdapt_report_FileName_s,     GenerateReport    ( $rba_BypAdapt_rt_FileName_s,             $ecucGeneral_ph ));
    conf_process::GenerateFile($rba_BypAdapt_CfgPavast_FileName_s,  GenerateCfgPavast ( $rba_BypAdapt_TemplatePavast_FileName_s, $ecucGeneral_ph ));


    ########################################################
    # break BCT, if there has been some configuration errors
    ########################################################
    if ( $$ecucGeneral_ph{Errors}{NumErrors} > 0 )
    {
        my $ErrorText = "\nError in $nameAction_s:\n";
        foreach my $Message  (@{$$ecucGeneral_ph{Errors}{Messages}})
        {
            $ErrorText .= "$Message\n";
        }
        conf_process::Exit($ErrorText);
    }

    return;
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
# GetGeneralConfig: Generates the pre-compile time header file
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> refernece to ECUC-values which wehere provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneralConfig
{
    my ($ecuc_ph, $GeneralConfig_h) = @_;

    my %GeneralConfig_h = %{clone($GeneralConfig_h)};  # return value


    #RBA_BYP_ADAPT_ADAPTER_DEV_ERROR_DETECT
    if ($$ecuc_ph{RBA_BYP_ADAPT_ADAPTER}{RBA_BYP_ADAPT_ADAPTER_DEV_ERROR_DETECT}{content} eq 'yes')
    {
        $GeneralConfig_h{DevErrorDetect} = 'STD_ON';
    }
    else
    {
        $GeneralConfig_h{DevErrorDetect} = 'STD_OFF';
    }

    # RBA_BYP_ADAPT_ADAPTER_VERSION_INFO_API
    if ($$ecuc_ph{RBA_BYP_ADAPT_ADAPTER}{RBA_BYP_ADAPT_ADAPTER_VERSION_INFO_API}{content} eq 'yes')
    {
        $GeneralConfig_h{VersionInfoApi} = 'STD_ON';
    }
    else
    {
        $GeneralConfig_h{VersionInfoApi} = 'STD_OFF';
    }

    # RBA_BYP_ADAPT_ADAPTER_ENABLE
    if ($$ecuc_ph{RBA_BYP_ADAPT_ADAPTER}{RBA_BYP_ADAPT_ADAPTER_ENABLE}{content} eq 'yes')
    {
        $GeneralConfig_h{AdapterEnable} = 1;
    }
    else
    {
        $GeneralConfig_h{AdapterEnable} = 0;
    }

    # RBA_BYP_ADAPT_ADAPTER_STOP_IF_MISSING_FETAURE
    if ($$ecuc_ph{RBA_BYP_ADAPT_ADAPTER}{RBA_BYP_ADAPT_ADAPTER_STOP_IF_MISSING_FETAURE}{content} eq 'yes')
    {
        $GeneralConfig_h{StopOnMissingFeature} = 1;
    }
    else
    {
        $GeneralConfig_h{StopOnMissingFeature} = 0;
    }

    # BYP_PUSHED_BYPPAVAST
    if (defined ($$ecuc_ph{BYP_PUSHED}))
    {
        # BYP_PUSHED_CALIB
        if (defined ($$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_CALIB}) )
        {
            my @CalPrms;
            foreach my $Block (sort (@{$$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_CALIB}}) )
            {
                push @CalPrms, $Block;
            }
            $GeneralConfig_h{PushedCalib} = \@CalPrms;
        }

        # BYP_PUSHED_MEASUREMENT
        if (defined ($$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_MEASUREMENT}) )
        {
            my @PushedMeasurements;
            foreach my $Block (sort (@{$$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_MEASUREMENT}}) )
            {
                push @PushedMeasurements, $Block;
            }
            $GeneralConfig_h{PushedMeasurement} = \@PushedMeasurements;
        }

        # BYP_PUSHED_COMPU_METHOD_VERB
        if (defined ($$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_COMPU_METHOD_VERB}) )
        {
            my @PushedCompuMethods;
            foreach my $Block (sort (@{$$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_COMPU_METHOD_VERB}}) )
            {
                push @PushedCompuMethods, $Block;
            }
            $GeneralConfig_h{PushedCompuMethodVerb} = \@PushedCompuMethods;
        }

        # BYP_PUSHED_COMPU_METHOD_COEFF
        if (defined ($$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_COMPU_METHOD_COEFF}) )
        {
            my @PushedCompuMethodsCoeff;
            foreach my $Block (sort (@{$$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_COMPU_METHOD_COEFF}}) )
            {
                push @PushedCompuMethodsCoeff, $Block;
            }
            $GeneralConfig_h{PushedCompuMethodCoeff} = \@PushedCompuMethodsCoeff;
        }

        # BYP_PUSHED_DATACONSTR
        if (defined ($$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_DATACONSTR}) )
        {
            my @PushedDataConstr;
            foreach my $Block (sort (@{$$ecuc_ph{BYP_PUSHED}{BYP_PUSHED_DATACONSTR}}) )
            {
                push @PushedDataConstr, $Block;
            }
            $GeneralConfig_h{PushedDataConstr} = \@PushedDataConstr;
        }

    }

    return \%GeneralConfig_h;
}



#----------------------------------------------------------------------------------------------------------------------
# PreparePushConfig: Generates Configuration, that is pushed to rba_Byp
#
# Parameters: [0]: Configuration from ecuc_values
#
# return:  Reference to push configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub PreparePushConfig
{
    my ($ecuc_ph, $Errors_ph, $Warnings_ph) = @_;
    my @PushConfig;  # return value

    foreach my $InterventionPoint (@{$$ecuc_ph{BYP_INTERVENTIONPOINT}})
    {
        my %NewIP;

        my $NumHooksForthisIp = 0;

        $NewIP{Module}  = '';
        $NewIP{FileRef} = $$InterventionPoint{FileRef};
        $NewIP{rba_Byp_70_Ip__KEY}{content} = $$InterventionPoint{BYP_INTERVENTIONPOINT_NAME}{content}; # IpName

        foreach my $Hook (@{$$InterventionPoint{BYP_HOOK}})
        {
            my %NewHook;
            my $ForwardHook = 1; # if 1, Hook is forwarded to rba_BypAdapt
            $NewHook{FileRef} = $$Hook{FileRef};
            $NewHook{Module}  = '';

            my %Assignment =
            (
                # tags are required in MDG1
                BYP_HOOK_NAME              => { key => 'rba_Byp_71_Hook__KEY',      mandatory => 1,  },
                BYP_HOOK_VARIABLE          => { key => 'rba_Byp_71_2_Hookvariable', mandatory => 1,  },
                BYP_HOOK_DATATYPE          => { key => 'rba_Byp_71_3_Datatype',     mandatory => 1,  },
                BYP_HOOK_TYPE              => { key => 'rba_Byp_71_4_HookType',     mandatory => 1,  },

                # optional in MDG1
                BYP_HOOK_MIN               => { key => 'rba_Byp_71_5_Min',          mandatory => 0,  },
                BYP_HOOK_MAX               => { key => 'rba_Byp_71_6_Max',          mandatory => 0,  },
                BYP_HOOK_ARRAY_SIZE        => { key => 'rba_Byp_72_ArraySize',      mandatory => 0,  },
                BYP_HOOK_ARRAY_INDEX_VAR   => { key => 'rba_Byp_73_ArrayIndexVar',  mandatory => 0,  },
                BYP_HOOK_ARRAY_INDEX_VALUE => { key => 'rba_Byp_74_ArrayIndexValue',mandatory => 0,  },
            );

            foreach my $BypAdaptKey (keys %Assignment)
            {
                if (not defined ($$Hook{$BypAdaptKey}{content}))
                {
                    if ($Assignment{$BypAdaptKey}{mandatory})
                    {
                        $Errors_ph = AddError("Configuration of $BypAdaptKey is missing in $$Hook{FileRef}\n", $Errors_ph);
                    }
                }
                else
                {
                    $NewHook{$Assignment{$BypAdaptKey}{key}}{content} = $$Hook{$BypAdaptKey}{content};
                }
            }

            #replace datatype real with float
            $NewHook{rba_Byp_71_3_Datatype}{content} =~ s/real/float/gis;

            #replace deprecated hooktype read with replace
            $NewHook{rba_Byp_71_4_HookType}{content} =~ s/read/replace/gis;

            # Handling of Bit-Bypass
            if( lc($NewHook{rba_Byp_71_3_Datatype}{content}) eq 'bit')
            {
                # check if Bit-Bypass is configured as "add"-Bypass
                if( lc($NewHook{rba_Byp_71_4_HookType}{content}) eq 'add')
                {
                    my $ErrorText = "CAUTION ! \"add\" is not supported for BitBypass! \n".
                                    "Please correct $NewHook{rba_Byp_71_Hook__KEY}{content} which is defined in $NewHook{FileRef}.";
                    $Errors_ph = AddError($ErrorText, $Errors_ph);
                }
                else
                {
                    my $WarningText = "CAUTION ! Bit-variables are not supported anymore. Therefore the hook $NewHook{rba_Byp_71_Hook__KEY}{content} is removed! \n".
                                      "Please change datatype of $NewHook{rba_Byp_71_Hook__KEY}{content} which is defined in $NewHook{FileRef}.";
                    $Warnings_ph = AddWarning($WarningText, $Warnings_ph);
                }

                $ForwardHook = 0; # hook is not forwarded to rba_Byp, because it is of datatype bit
            }

            if (defined ($$Hook{BYP_HOOK_MP_CONFIG}))
            {
                $NewHook{rba_Byp_71_9_MpCompuMethod} = $$Hook{BYP_HOOK_MP_CONFIG}{BYP_HOOK_MP_SW_COMPU_METHOD_REF};

                if (defined ($$Hook{BYP_HOOK_MP_CONFIG}{BYP_HOOK_MP_LOCATION}{content}))
                {
                    my $Location = $$Hook{BYP_HOOK_MP_CONFIG}{BYP_HOOK_MP_LOCATION}{content};

                    if ( $Location eq 'before_hook')
                    {
                        $NewHook{rba_Byp_71_7_MpNamePre}{content} = $NewHook{rba_Byp_71_Hook__KEY}{content}.'1';
                        $NewHook{rba_Byp_71_Hook__KEY}{content}   = $NewHook{rba_Byp_71_7_MpNamePre}{content};
                    }

                    if ( $Location eq 'behind_hook')
                    {
                        $NewHook{rba_Byp_71_8_MpNamePost}{content} = $NewHook{rba_Byp_71_Hook__KEY}{content}.'2';
                        $NewHook{rba_Byp_71_Hook__KEY}{content}    = $NewHook{rba_Byp_71_8_MpNamePost}{content};
                    }

                    if ( ($Location eq 'before_and_behind_hook')  )
                    {
                        $NewHook{rba_Byp_71_7_MpNamePre}{content}  = $NewHook{rba_Byp_71_Hook__KEY}{content}.'1';
                        $NewHook{rba_Byp_71_8_MpNamePost}{content} = $NewHook{rba_Byp_71_Hook__KEY}{content}.'2';
                        $NewHook{rba_Byp_71_Hook__KEY}{content}    = $NewHook{rba_Byp_71_8_MpNamePost}{content};
                    }
                }
                else
                {
                    if (defined ($$Hook{BYP_HOOK_MP_CONFIG}{BYP_HOOK_MP_NAME_BEFORE}))
                    {
                        $NewHook{rba_Byp_71_7_MpNamePre}{content} = $$Hook{BYP_HOOK_MP_CONFIG}{BYP_HOOK_MP_NAME_BEFORE}{content};
                    }

                    if (defined ($$Hook{BYP_HOOK_MP_CONFIG}{BYP_HOOK_MP_NAME_BEHIND}))
                    {
                        $NewHook{rba_Byp_71_8_MpNamePost}{content} = $$Hook{BYP_HOOK_MP_CONFIG}{BYP_HOOK_MP_NAME_BEHIND}{content};
                    }
                }
            }

            if (defined ($$Hook{BYP_HOOK_ENABLE_BY_LABEL}))
            {
                $NewHook{rba_Byp_74_GenerateCalLabel}{rba_Byp_74_GenerateCalLabel__KEY}{content} = $$Hook{BYP_HOOK_ENABLE_BY_LABEL}{BYP_HOOK_LABEL_NAME}{content};

                if($$Hook{BYP_HOOK_ENABLE_BY_LABEL}{BYP_HOOK_LABEL_VALUE}{content})
                {
                    $NewHook{rba_Byp_74_GenerateCalLabel}{rba_Byp_74_1_LabelValue}{content}  = 'rba_BypDrv_EnableHook_e';
                }
                else
                {
                    $NewHook{rba_Byp_74_GenerateCalLabel}{rba_Byp_74_1_LabelValue}{content}  = 'rba_BypDrv_DisableHook_e';
                }
            }

            if ($ForwardHook)
            {
                $NumHooksForthisIp ++;
                push @{$NewIP{rba_Byp_71_Hook}}, \%NewHook; # Add Hook to Ip
            }
        }

        if($NumHooksForthisIp>0)
        {
            # Add Ip to PushConfig, if at least one hook is configured for this IP.
            push @PushConfig, \%NewIP;
        }
    }

    return (\@PushConfig, $Errors_ph, $Warnings_ph);
}



#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgPavast: Generates the pre-compile time pavast file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgPavast
{
    my ($TemplateFileName_s, $GivenEcucGeneral_ph ) = @_;

    my $Pavast       = ''; # return value

    my $ecucGeneral = clone($GivenEcucGeneral_ph);
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    my $SwCompuMethods      = '';
    my $SwCompuMethodsRefs  = '';
    my $SwDataConstr        = '';
    my $SwCalprms           = '';
    my $SwCalprmsRefs       = '';
    my $SwVariables         = '';
    my $SwVariablesRefs     = '';

    ######################################
    # CompuMethods
    if (defined ($$ecucGeneral{PushedCompuMethodVerb}) )
    {
        my @PushedCompuMethodVerbsSorted = sort { $$a{BYP_PUSHED_COMPU_METHOD_VERB_SHORTNAME}{content} cmp $$b{BYP_PUSHED_COMPU_METHOD_VERB_SHORTNAME}{content} } (@{$$ecucGeneral{PushedCompuMethodVerb}});
        foreach my $CompuMethod (@PushedCompuMethodVerbsSorted)
        {
            $SwCompuMethods .='          <SW-COMPU-METHOD>'."\n";
            $SwCompuMethods .='            <SHORT-NAME>'.$$CompuMethod{BYP_PUSHED_COMPU_METHOD_VERB_SHORTNAME}{content}.'</SHORT-NAME>'."\n";
            $SwCompuMethods .='            <CATEGORY>TAB_VERB</CATEGORY>'."\n";
            $SwCompuMethods .='            <SW-COMPU-INTERNAL-TO-PHYS>'."\n";
            $SwCompuMethods .='              <SW-COMPU-SCALES>'."\n";

            my @ValuesSorted = sort { $$a{BYP_PUSHED_COMPU_METHOD_VERB_VALUE}{content} <=> $$b{BYP_PUSHED_COMPU_METHOD_VERB_VALUE}{content} } (@{$$CompuMethod{BYP_PUSHED_COMPU_METHOD_VERB_VALUES}});
            foreach my $MethodVerb (@ValuesSorted)
            {
                $SwCompuMethods .='                <SW-COMPU-SCALE>'."\n";
                $SwCompuMethods .='                  <LOWER-LIMIT>'.$$MethodVerb{BYP_PUSHED_COMPU_METHOD_VERB_VALUE}{content}.'</LOWER-LIMIT>'."\n";
                $SwCompuMethods .='                  <UPPER-LIMIT>'.$$MethodVerb{BYP_PUSHED_COMPU_METHOD_VERB_VALUE}{content}.'</UPPER-LIMIT>'."\n";
                $SwCompuMethods .='                  <SW-COMPU-CONST>'."\n";
                $SwCompuMethods .='                    <VT>'.$$MethodVerb{BYP_PUSHED_COMPU_METHOD_VERB_TEXT}{content}.'</VT>'."\n";
                $SwCompuMethods .='                  </SW-COMPU-CONST>'."\n";
                $SwCompuMethods .='                </SW-COMPU-SCALE>'."\n";
            }
            $SwCompuMethods .='              </SW-COMPU-SCALES>'."\n";
            $SwCompuMethods .='            </SW-COMPU-INTERNAL-TO-PHYS>'."\n";
            $SwCompuMethods .='          </SW-COMPU-METHOD>'."\n";
            $SwCompuMethods .= "\n";

            $SwCompuMethodsRefs .='                  <SW-COMPU-METHOD-REF>'.$$CompuMethod{BYP_PUSHED_COMPU_METHOD_VERB_SHORTNAME}{content}.'</SW-COMPU-METHOD-REF>'."\n";
        }
    }

    if (defined ($$ecucGeneral{PushedCompuMethodCoeff}) )
    {
        my @PushedCompuMethodCoeffsSorted = sort { $$a{BYP_PUSHED_COMPU_METHOD_COEFF_SHORTNAME}{content} cmp $$b{BYP_PUSHED_COMPU_METHOD_COEFF_SHORTNAME}{content} } (@{$$ecucGeneral{PushedCompuMethodCoeff}});
        foreach my $CompuMethod (@PushedCompuMethodCoeffsSorted)
        {
            $SwCompuMethods .='          <SW-COMPU-METHOD>'."\n";
            $SwCompuMethods .='            <SHORT-NAME>'.$$CompuMethod{BYP_PUSHED_COMPU_METHOD_COEFF_SHORTNAME}{content}.'</SHORT-NAME>'."\n";
            $SwCompuMethods .='            <CATEGORY>RAT_FUNC</CATEGORY>'."\n";
            $SwCompuMethods .='            <SW-COMPU-PHYS-TO-INTERNAL>'."\n";
            $SwCompuMethods .='              <SW-COMPU-SCALES>'."\n";
            $SwCompuMethods .='                <SW-COMPU-SCALE>'."\n";
            $SwCompuMethods .='                  <SW-COMPU-RATIONAL-COEFFS>'."\n";
            $SwCompuMethods .='                    <SW-COMPU-NUMERATOR>'."\n";
            $SwCompuMethods .='                      <VF>'.$$CompuMethod{BYP_PUSHED_COMPU_METHOD_COEFF_VALUES}{BYP_PUSHED_COMPU_METHOD_COEFF_VALUES_COEFF_A}{content}.'</VF>'."\n";
            $SwCompuMethods .='                      <VF>'.$$CompuMethod{BYP_PUSHED_COMPU_METHOD_COEFF_VALUES}{BYP_PUSHED_COMPU_METHOD_COEFF_VALUES_COEFF_B}{content}.'</VF>'."\n";
            $SwCompuMethods .='                    </SW-COMPU-NUMERATOR>'."\n";
            $SwCompuMethods .='                    <SW-COMPU-DENOMINATOR>'."\n";
            $SwCompuMethods .='                      <VF>'.$$CompuMethod{BYP_PUSHED_COMPU_METHOD_COEFF_VALUES}{BYP_PUSHED_COMPU_METHOD_COEFF_VALUES_COEFF_C}{content}.'</VF>'."\n";
            $SwCompuMethods .='                      <VF>'.$$CompuMethod{BYP_PUSHED_COMPU_METHOD_COEFF_VALUES}{BYP_PUSHED_COMPU_METHOD_COEFF_VALUES_COEFF_D}{content}.'</VF>'."\n";
            $SwCompuMethods .='                    </SW-COMPU-DENOMINATOR>'."\n";
            $SwCompuMethods .='                  </SW-COMPU-RATIONAL-COEFFS>'."\n";
            $SwCompuMethods .='                </SW-COMPU-SCALE>'."\n";
            $SwCompuMethods .='              </SW-COMPU-SCALES>'."\n";
            $SwCompuMethods .='            </SW-COMPU-PHYS-TO-INTERNAL>'."\n";
            $SwCompuMethods .='          </SW-COMPU-METHOD>'."\n";
            $SwCompuMethods .= "\n";

            $SwCompuMethodsRefs .='                  <SW-COMPU-METHOD-REF>'.$$CompuMethod{BYP_PUSHED_COMPU_METHOD_COEFF_SHORTNAME}{content}.'</SW-COMPU-METHOD-REF>'."\n";
        }
    }

    ######################################
    # SwDataConstr
    if (defined ($$ecucGeneral{PushedDataConstr}) )
    {
        my @DataConstrsSorted = sort { $$a{BYP_PUSHED_DATACONSTR_SHORTNAME}{content} cmp $$b{BYP_PUSHED_DATACONSTR_SHORTNAME}{content} } (@{$$ecucGeneral{PushedDataConstr}});
        foreach my $DataConstr (@DataConstrsSorted)
        {
            $SwDataConstr .='          <SW-DATA-CONSTR>'."\n";
            $SwDataConstr .='            <SHORT-NAME>'.$$DataConstr{BYP_PUSHED_DATACONSTR_SHORTNAME}{content}.'</SHORT-NAME>'."\n";
            $SwDataConstr .='            <SW-DATA-CONSTR-RULE>'."\n";
            $SwDataConstr .='              <SW-PHYS-CONSTRS>'."\n";
            $SwDataConstr .='                <LOWER-LIMIT>'.$$DataConstr{BYP_PUSHED_DATACONSTR_LOWER_LIMIT}{content}.'</LOWER-LIMIT>'."\n";
            $SwDataConstr .='                <UPPER-LIMIT>'.$$DataConstr{BYP_PUSHED_DATACONSTR_UPPER_LIMIT}{content}.'</UPPER-LIMIT>'."\n";
            $SwDataConstr .='              </SW-PHYS-CONSTRS>'."\n";
            $SwDataConstr .='            </SW-DATA-CONSTR-RULE>'."\n";
            $SwDataConstr .='          </SW-DATA-CONSTR>'."\n";
            $SwDataConstr .= "\n";
        }
    }

    ######################################
    # SwCalprms
    if (defined ($$ecucGeneral{PushedCalib}) )
    {
        my @CalPrmsSorted = sort { $$a{BYP_PUSHED_CALIB_SHORTNAME}{content} cmp $$b{BYP_PUSHED_CALIB_SHORTNAME}{content} } (@{$$ecucGeneral{PushedCalib}});
        foreach my $CalPrm (@CalPrmsSorted)
        {
            $SwCalprms .='          <SW-CALPRM>'."\n";
            $SwCalprms .='            <SHORT-NAME>'.$$CalPrm{BYP_PUSHED_CALIB_SHORTNAME}{content}.'</SHORT-NAME>'."\n";
            $SwCalprms .='            <DESC>'.$$CalPrm{BYP_PUSHED_CALIB_DESC}{content}.'</DESC>'."\n";
            $SwCalprms .='            <CATEGORY>'.$$CalPrm{BYP_PUSHED_CALIB_CATEGORY}{content}.'</CATEGORY>'."\n";
            $SwCalprms .='            <SW-DATA-DEF-PROPS>'."\n";
            $SwCalprms .='              <SW-ADDR-METHOD-REF>'.$$CalPrm{BYP_PUSHED_CALIB_SW_ADDR_METHOD_REF}{content}.'</SW-ADDR-METHOD-REF>'."\n";
            $SwCalprms .='              <SW-BASE-TYPE-REF>'.$$CalPrm{BYP_PUSHED_CALIB_SW_BASE_TYPE_REF}{content}.'</SW-BASE-TYPE-REF>'."\n";
            $SwCalprms .='              <SW-CALIBRATION-ACCESS>'.$$CalPrm{BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS}{content}.'</SW-CALIBRATION-ACCESS>'."\n";
            $SwCalprms .='              <SW-CALPRM-AXIS-SET>'."\n";
            $SwCalprms .='                <SW-CALPRM-AXIS>'."\n";
            $SwCalprms .='                  <SW-AXIS-INDEX>1</SW-AXIS-INDEX>'."\n";
            $SwCalprms .='                  <SW-AXIS-INDIVIDUAL>'."\n";
            $SwCalprms .='                    <SW-AXIS-GENERIC>'."\n";
            $SwCalprms .='                      <SW-AXIS-TYPE-REF>KWB</SW-AXIS-TYPE-REF>'."\n";
            $SwCalprms .='                      <SW-NUMBER-OF-AXIS-POINTS>'.$$CalPrm{BYP_PUSHED_CALIB_KWB_NUMBER}{content}.'</SW-NUMBER-OF-AXIS-POINTS>'."\n";
            $SwCalprms .='                    </SW-AXIS-GENERIC>'."\n";
            $SwCalprms .='                  </SW-AXIS-INDIVIDUAL>'."\n";
            $SwCalprms .='                </SW-CALPRM-AXIS>'."\n";
            $SwCalprms .='              </SW-CALPRM-AXIS-SET>'."\n";
            $SwCalprms .='              <SW-CODE-SYNTAX-REF>'.$$CalPrm{BYP_PUSHED_CALIB_SW_CODE_SYNTAX_REF}{content}.'</SW-CODE-SYNTAX-REF>'."\n";
            $SwCalprms .='              <SW-COMPU-METHOD-REF>'.$$CalPrm{BYP_PUSHED_CALIB_SW_COMPU_METHOD_REF}{content}.'</SW-COMPU-METHOD-REF>'."\n";
            if (defined ($$CalPrm{BYP_PUSHED_CALIB_SW_DATA_CONSTR_REF}) )
            {
                $SwCalprms .='              <SW-DATA-CONSTR-REF>'.$$CalPrm{BYP_PUSHED_CALIB_SW_DATA_CONSTR_REF}{content}.'</SW-DATA-CONSTR-REF>'."\n";
            }
            $SwCalprms .='              <SW-RECORD-LAYOUT-REF>'.$$CalPrm{BYP_PUSHED_CALIB_SW_RECORD_LAYOUT_REF}{content}.'</SW-RECORD-LAYOUT-REF>'."\n";
            if ($$CalPrm{BYP_PUSHED_CALIB_SW_CALIBRATION_ACCESS}{content} eq 'ADAPTIVE' )
            {
                $SwCalprms .='                      <SW-REFRESH-TIMING>'."\n";
                $SwCalprms .='                        <SW-CSE-CODE>'.$$CalPrm{BYP_PUSHED_CALIB_SW_CSE_CODE}{content}.'</SW-CSE-CODE>'."\n";
                $SwCalprms .='                        <SW-CSE-CODE-FACTOR>'.$$CalPrm{BYP_PUSHED_CALIB_SW_CSE_CODE_FACTOR}{content}.'</SW-CSE-CODE-FACTOR>'."\n";
                $SwCalprms .='                      </SW-REFRESH-TIMING>'."\n";
            }

            $SwCalprms .='            </SW-DATA-DEF-PROPS>'."\n";
            $SwCalprms .='          </SW-CALPRM>'."\n";
            $SwCalprms .= "\n";

            $SwCalprmsRefs .='                  <SW-CALPRM-REF>'.$$CalPrm{BYP_PUSHED_CALIB_SHORTNAME}{content}.'</SW-CALPRM-REF>'."\n";
        }
    }

    ######################################
    # SwVariables
    if (defined ($$ecucGeneral{PushedMeasurement}) )
    {
        my @PushedMeasurementsSorted = sort { $$a{BYP_PUSHED_MEASUREMENT_SHORTNAME}{content} cmp $$b{BYP_PUSHED_MEASUREMENT_SHORTNAME}{content} } (@{$$ecucGeneral{PushedMeasurement}});
        foreach my $Measurement (@PushedMeasurementsSorted)
        {
            $SwVariables .='          <SW-VARIABLE>'."\n";
            $SwVariables .='            <SHORT-NAME>'.$$Measurement{BYP_PUSHED_MEASUREMENT_SHORTNAME}{content}.'</SHORT-NAME>'."\n";
            $SwVariables .='            <DESC>'.$$Measurement{BYP_PUSHED_MEASUREMENT_DESC}{content}.'</DESC>'."\n";
            $SwVariables .='            <CATEGORY>'.$$Measurement{BYP_PUSHED_MEASUREMENT_CATEGORY}{content}.'</CATEGORY>'."\n";
            $SwVariables .='            <SW-DATA-DEF-PROPS>'."\n";
            $SwVariables .='              <SW-ADDR-METHOD-REF>'.$$Measurement{BYP_PUSHED_MEASUREMENT_SW_ADDR_METHOD_REF}{content}.'</SW-ADDR-METHOD-REF>'."\n";
            $SwVariables .='              <SW-BASE-TYPE-REF>'.$$Measurement{BYP_PUSHED_MEASUREMENT_SW_BASE_TYPE_REF}{content}.'</SW-BASE-TYPE-REF>'."\n";
            $SwVariables .='              <SW-CALIBRATION-ACCESS>'.$$Measurement{BYP_PUSHED_MEASUREMENT_SW_CALIBRATION_ACCESS}{content}.'</SW-CALIBRATION-ACCESS>'."\n";
            $SwVariables .='              <SW-CODE-SYNTAX-REF>'.$$Measurement{BYP_PUSHED_MEASUREMENT_SW_CODE_SYNTAX_REF}{content}.'</SW-CODE-SYNTAX-REF>'."\n";
            $SwVariables .='              <SW-COMPU-METHOD-REF>'.$$Measurement{BYP_PUSHED_MEASUREMENT_SW_COMPU_METHOD_REF}{content}.'</SW-COMPU-METHOD-REF>'."\n";

            if ($$Measurement{BYP_PUSHED_MEASUREMENT_SW_BASE_TYPE_REF}{content} eq 'float32')
            {
                $SwVariables .='              <SW-DATA-CONSTR-REF>rba_BypAdapt_GlbFloat_CNS</SW-DATA-CONSTR-REF>'."\n";
            }

            $SwVariables .='              <SW-IMPL-POLICY>'.$$Measurement{BYP_PUSHED_MEASUREMENT_SW_IMPL_POLICY}{content}.'</SW-IMPL-POLICY>'."\n";
            $SwVariables .='            </SW-DATA-DEF-PROPS>'."\n";
            $SwVariables .='          </SW-VARIABLE>'."\n";
            $SwVariables .= "\n";

            $SwVariablesRefs .='                  <SW-VARIABLE-REF>'.$$Measurement{BYP_PUSHED_MEASUREMENT_SHORTNAME}{content}.'</SW-VARIABLE-REF>'."\n";
        }

        # add data-constraint for float-values always, if at least one Measurement is defined
        $SwDataConstr .='          <SW-DATA-CONSTR>'."\n";
        $SwDataConstr .='            <SHORT-NAME>rba_BypAdapt_GlbFloat_CNS</SHORT-NAME>'."\n";
        $SwDataConstr .='            <SW-DATA-CONSTR-RULE>'."\n";
        $SwDataConstr .='              <SW-PHYS-CONSTRS>'."\n";
        $SwDataConstr .='                <LOWER-LIMIT INTERVAL-TYPE="CLOSED">-100000000.00</LOWER-LIMIT>'."\n";
        $SwDataConstr .='                <UPPER-LIMIT INTERVAL-TYPE="CLOSED">100000000.00</UPPER-LIMIT>'."\n";
        $SwDataConstr .='              </SW-PHYS-CONSTRS>'."\n";
        $SwDataConstr .='            </SW-DATA-CONSTR-RULE>'."\n";
        $SwDataConstr .='          </SW-DATA-CONSTR>'."\n";
        $SwDataConstr .="\n";

    }

    open(TEMPLATE, '<', $TemplateFileName_s) or conf_process::Exit("ERROR ($nameAction_s): $TemplateFileName_s file \"$TemplateFileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $Pavast = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Insert the generated configuration into template
    $Pavast =~ s/<\/SW-VARIABLES\/>/$SwVariables/g;
    $Pavast =~ s/<\/SW-DATA-CONSTRS\/>/$SwDataConstr/g;
    $Pavast =~ s/<\/SW-CALPRMS\/>/$SwCalprms/g;
    $Pavast =~ s/<\/SW-COMPU-METHODS\/>/$SwCompuMethods/g;
    $Pavast =~ s/<\/SW-CALPRM-REFS\/>/$SwCalprmsRefs/g;
    $Pavast =~ s/<\/SW-COMPU-METHOD-REFS\/>/$SwCompuMethodsRefs/g;
    $Pavast =~ s/<\/SW-VARIABLE-REFS\/>/$SwVariablesRefs/g;

    return $Pavast;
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

    my $CfgH_s       = '';
    my $IPs_s        = '';  # defines of all Intervention Points
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Create #defines for Byp
    my $defines_s = conf_process::GetCDefine
                    (
                        "Generated defines",
                        ["Name","ID"],
                        [
                            ["RBA_BYPADAPT_VERSION_INFO_API", $$ecucGeneral_ph{VersionInfoApi}],
                            ["RBA_BYPADAPT_DEV_ERROR_DETECT", $$ecucGeneral_ph{DevErrorDetect}],
                        ],
                    );

    if ($$ecucGeneral_ph{AdapterEnable} == 1)
    {
        $defines_s .="\n\n#define RBA_BYPADAPT_ENABLE_ADAPTER\n";
    }
    else
    {
        $defines_s .="\n\n//RBA_BYPADAPT_ENABLE_ADAPTER is not defined !! \n";
    }


    # Load the template file
    conf_process::Log("Loading template file \"$ht_FileName_s\".");

    open(TEMPLATE, '<', $ht_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $ht_FileName_s file \"$ht_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $CfgH_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Insert the generated configuration into template
    $CfgH_s =~ s/<\/DEFINES\/>/$defines_s/g;
    $CfgH_s =~ s/<\/IPS\/>/$IPs_s/g;

    return $CfgH_s;
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time c-file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated c-file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
    # Store supplied information
    my ($ct_FileName_s, $ecucGeneral_ph, ) = @_;

    my $CfgC_s       = '';
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Load the template file
    conf_process::Log("Loading template file \"$ct_FileName_s\".");

    open(TEMPLATE, '<', $ct_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $ct_FileName_s file \"$ct_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $CfgC_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    return $CfgC_s;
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
    my ($rt_FileName_s, $BypAdaptConfig ) = @_;

    my $Report_s                = '';
    my $Errors_Warnings         = ''; # Summary about all errors and warnings

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    ###################################################
    # Summary of Errors and Warnings
    ###################################################

    # print all Errors to report file
    if ( $$BypAdaptConfig{Errors}{NumErrors} > 0 )
    {
        $Errors_Warnings .= "List of Errors:\n";
        foreach my $line (@{$$BypAdaptConfig{Errors}{Messages}})
        {
            $Errors_Warnings .= $line . "\n";
        }
    }

    # print all Warnings to report file
    if ( $$BypAdaptConfig{Warnings}{NumWarnings} > 0 )
    {
        $Errors_Warnings .= "List of Warnings:\n";
        foreach my $line (@{$$BypAdaptConfig{Warnings}{Messages}})
        {
            $Errors_Warnings .= $line . "\n";
        }
    }

    # print number of warnings and errors to report file
    $Errors_Warnings .= "\nCORE-W-SUM: $$BypAdaptConfig{Warnings}{NumWarnings}";
    $Errors_Warnings .= "\nCORE-E-SUM: $$BypAdaptConfig{Errors}{NumErrors}";


    ###################################################
    # get Templatefile
    ###################################################
    conf_process::Log("Loading template file \"$rt_FileName_s\".");

    open(TEMPLATE, '<', $rt_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $rt_FileName_s file \"$rt_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $Report_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $Report_s =~ s/<\/SUMMARY_WARNINGS_ERRORS\/>/$Errors_Warnings/g;


    return $Report_s;
}


#----------------------------------------------------------------------------------------------------------------------
# AddError: Add Error-Entry to general hash
#
# Parameters:
# $_[0]: $Text     # Error-Message
# $_[1]: $Errors   # reference to errorHash
#
# return: $Errors  # reference to updated errorHash
#----------------------------------------------------------------------------------------------------------------------
sub AddError
{
    my ($Text_s, $Errors_ph) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyErrors_ph = clone($Errors_ph);

    $$MyErrors_ph{NumErrors} ++;
    push @{ $$MyErrors_ph{Messages} }, $Text_s;

    # Write debug information of error message to debugfile.
    # This is helpful for debugging, if BCT breaks, before report file is written
    debug ($Text_s,'AddError was called with this Message:');

    return $MyErrors_ph;
}

#----------------------------------------------------------------------------------------------------------------------
# AddWarning: Add Warning-Entry to general hash
#
# Parameters:
# $_[0]: $Text       # Warning-Message
# $_[1]: $Warnings   # reference to warning hash
#
# return: $Warnings  # reference to updated warning hash
#----------------------------------------------------------------------------------------------------------------------
sub AddWarning
{
    my ($Text_s, $Warnings_ph) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyWarnings_ph = clone($Warnings_ph);

    $$MyWarnings_ph{NumWarnings} ++;
    push @{ $$MyWarnings_ph{Messages} }, $Text_s;

    return $MyWarnings_ph;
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
# It is called this way: svbb_debug(\%hash,  "DebugPosition_1");
#                        svbb_debug(\@array, "DebugPosition_2");
#                        svbb_debug(\$scalar,"DebugPosition_3");
#
# the Output is like this:
#  "DebugPosition_3                                    Date Time   "
#  "Content of value                                               "
#  " ....                                                          "
#---------------------------------------------------------------------------------------------------
sub debug
{
    my ( $Value, $Position ) = @_;
    my $LogFile            = 'C:\temp\Debug_BypAdapter_process.pm.log';
    my $Position_MaxLength = 50;

    if ( $opt_debug == 1 )
    {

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
        open( my $LOGFILE, '>>', $LogFile ) or warn "Can't open LogFile: $!\n";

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
