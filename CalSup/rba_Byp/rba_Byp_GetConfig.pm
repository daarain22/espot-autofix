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

package rba_Byp_GetConfig;
use strict;
use warnings;
use conf_process;
use Clone qw(clone);
use Data::Dumper;

require Exporter;
our @ISA = qw(Exporter);

# These functions are exported:
our @EXPORT_OK = qw(
    Get_BypConfiguration
    Get_BypIpConfiguration
    VerifyHookConfiguration
    Process_BypConfiguration
    GetAllProcRequire
);

#----------------------------------------------------------------------------------------------------------------------
# Process_BypConfiguration: Get all configuration for rba_Byp
#
# Parameters:
# $_[1]: reference to Read -Configuration
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#
# return values:
# $_[1]: reference to -Config
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#----------------------------------------------------------------------------------------------------------------------
sub Process_BypConfiguration
{
    my ($GivenBypConfig) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $BypConfig    = clone($GivenBypConfig); # return value

    my $nameAction_s = (caller(0))[3];

    if ($$BypConfig{EtkEnable})
    {
        if ($$BypConfig{DistabVersion} != 17)
        {
            #####################################################
            # DISTAB 13 CONFIG

            my $ctIndex = 0;
            ###########################################################
            # generate names for all Bypassrasters (Functionnames, Measurementnames, defines, ...
            ###########################################################
            foreach my $Raster (sort @{$$BypConfig{DistabRasters}})
            {
                my %Generated;
                $Generated{MeasurementFunc} = 'rba_BypEtk_Measure'.$Raster;
                $Generated{MeasurementProc} = 'rba_Byp_Measure'.$Raster.'_Proc';

                $Generated{StimFunc}        = 'rba_BypEtk_Stim'.$Raster;
                $Generated{StimProc}        = 'rba_Byp_Stim'.$Raster.'_Proc';

                $Generated{CalLabel}        = 'rba_BypEtk_'.$Raster.'Stimuli_C';
                $Generated{ctStepDelay}     = 'rba_BypEtk_ctStepDelay'.($Raster);

                $Generated{DistabIndex}     = 'RBA_DISTAB_RASTER_'.uc($Raster);
                $Generated{BypIndex}{Name}  = 'RBA_BYPETK_'.uc($Raster);
                $Generated{BypIndex}{Value} = $ctIndex;

                # RBA_BYPETK_CHNL_10MS_FLAG    # --> BitPos wird ersetzt durch index

                $ctIndex ++;

                $$BypConfig{ProcessedRaster}{$Raster} = \%Generated;
            }
        }
        else
        {
            #####################################################
            # DISTAB 17 CONFIG

            # Nothing ToDo for Distab17
        }
    }

    return $BypConfig;
}



#----------------------------------------------------------------------------------------------------------------------
# Get_BypEhooksConfiguration: Get all configuration for rba_BypEHooks
#
# Parameters:
# $_[1]: reference to static  specific configuration part (including pushed values from rba_BypAdapt)
# $_[2]: reference to pushed  specific configuration part
# $_[3]: reference to Error-Hash
# $_[4]: reference to Warning-Hash
#
# return values:
# $_[1]: reference to -Config
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#----------------------------------------------------------------------------------------------------------------------
sub Get_BypEhooksConfiguration
{
    my ($ecuc_BypEhooks, $Errors_ph, $Warnings_ph) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyEcuc_BypEhooks    = clone($ecuc_BypEhooks);
    my $MyErrors_ph         = clone($Errors_ph);
    my $MyWarnings_ph       = clone($Warnings_ph);

    my %EhooksConfigHash;  # return value
    my $EhooksConfig    = \%EhooksConfigHash;
    my $nameAction_s = (caller(0))[3];

    ###########################################################
    # Check if Byp is enabled and which interfaces are enabled
    ###########################################################
    # rba_BypEhooks_01_Enable
    $$EhooksConfig{Enable} = conf_process::GetBoolean($$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_01_Enable}{content});

    # default values foe Ehooks-config
    $$EhooksConfig{ProcessList}      = (); # dummy value
    $$EhooksConfig{dSerap}           = 0;
    $$EhooksConfig{NumVectorsDSerap} = 1;
    $$EhooksConfig{NumHooks}         = 0;
    $$EhooksConfig{NumServicePoints} = 0;
    $$EhooksConfig{ReservedNvram}    = 0;



    if ($$EhooksConfig{Enable})
    {
        # Replace default values by configured values

        # rba_Byp_52_Ehooks_11_ReservedDSerap
        $$EhooksConfig{dSerap}   = $$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_11_ReservedDSerap}{content};

        # rba_Byp_52_Ehooks_12_ReservedVectorsDSerap
        if (defined ($$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_12_ReservedVectorsDSerap}))
        {
            $$EhooksConfig{NumVectorsDSerap} = rba_Byp_Services::AnyToInt($$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_12_ReservedVectorsDSerap}{content});
            if ( (not($$EhooksConfig{NumVectorsDSerap} =~ m/^\d+$/)) || ($$EhooksConfig{NumVectorsDSerap}<1) )
            {
                $MyErrors_ph = rba_Byp_Services::AddError("Configuration Error in rba_Byp_52_Ehooks_12_ReservedVectorsDSerap: Number of dSerapVectors used by Ehooks must be >= 1. It is $$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_12_ReservedVectorsDSerap}{content}.", $MyErrors_ph);
            }
        }

        # rba_Byp_52_Ehooks_18_ReservedNumHooks
        $$EhooksConfig{NumHooks} = rba_Byp_Services::AnyToInt($$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_18_ReservedNumHooks}{content});

        # rba_Byp_52_Ehooks_19_ReservedNumServicePoints
        if (defined ($$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_19_ReservedNumServicePoints}))
        {
            $$EhooksConfig{NumServicePoints} = rba_Byp_Services::AnyToInt($$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_19_ReservedNumServicePoints}{content});
        }

        # rba_Byp_52_Ehooks_20_ReservedNvram
        if (defined ($$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_20_ReservedNvram}))
        {
            my $Value = rba_Byp_Services::AnyToInt($$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_20_ReservedNvram}{content});

            if ($Value%4 != 0)
            {
                $MyErrors_ph = rba_Byp_Services::AddError("Configuration Error: Reserved NVRam-size for EHooks is $Value.\n It must be a multible of 4 !", $MyErrors_ph);
            }
            $$EhooksConfig{ReservedNvram} = $Value/4;

        }


        #rba_BypEhooks_ProcessesList
        if (defined (@{$$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_ProcessesList}{rba_Byp_52_Ehooks_03_ProcessName}}) )
        {
            foreach my $ProcessConfig (sort @{$$MyEcuc_BypEhooks{rba_Byp_52_Ehooks_ProcessesList}{rba_Byp_52_Ehooks_03_ProcessName}})
            {
                push @{$$EhooksConfig{ProcessList}}, $$ProcessConfig{content};
            }
        }

        #########################
        # VerifyEhooksConfig
        #########################

        # dSerap
        $$EhooksConfig{dSerap} = uc($$EhooksConfig{dSerap});
        if ($$EhooksConfig{dSerap} ne 'MAX')
        {
            $$EhooksConfig{dSerap} = rba_Byp_Services::AnyToInt($$EhooksConfig{dSerap});
            if ($$EhooksConfig{dSerap}%8 != 0)
            {
                $MyErrors_ph = rba_Byp_Services::AddError("Configuration Error: Reserved dSerap-size for EHooks is $$EhooksConfig{dSerap}.\n It must be a multible of 8 !", $MyErrors_ph);
            }
            $$EhooksConfig{dSerap} = rba_Byp_Services::Dec2Hex($$EhooksConfig{dSerap});
        }
    }

    return ($EhooksConfig, $MyErrors_ph, $MyWarnings_ph);
}

#----------------------------------------------------------------------------------------------------------------------
# Get_BypConfiguration: Get all configuration for rba_Byp
#
# Parameters:
# $_[1]: reference to static Byp specific configuration part (including pushed values from rba_BypAdapt)
# $_[2]: reference to pushed Byp specific configuration part
# $_[3]: reference to Error-Hash
# $_[4]: reference to Warning-Hash
#
# return values:
# $_[1]: reference to Byp-Config
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#----------------------------------------------------------------------------------------------------------------------
sub Get_BypConfiguration
{
    my ($ecuc_BypStatic_ph, $ecuc_BypPushed_ph, $GeneralConfig_ph) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyEcuc_BypStatic = clone($ecuc_BypStatic_ph);
    my $MyEcuc_BypPushed = clone($ecuc_BypPushed_ph);
    my $BypConfig        = clone($GeneralConfig_ph);

    my $nameAction_s = (caller(0))[3];

    ###########################################################
    # Check which interfaces are enabled
    ###########################################################
    if ($$BypConfig{Enable} ne 'HookBasedBypass_Disable')
    {
        # rba_Byp_12_Etk_Enable
        $$BypConfig{EtkEnable}    =  conf_process::GetBoolean($$MyEcuc_BypStatic{rba_Byp_12_Etk_Enable}{content});

        #rba_Byp_13_Xcp_Enable
        $$BypConfig{XcpEnable}    =  conf_process::GetBoolean($$MyEcuc_BypStatic{rba_Byp_13_Xcp_Enable}{content});

        # rba_Byp_14_Int_Enable
        $$BypConfig{IntEnable}    =  conf_process::GetBoolean($$MyEcuc_BypStatic{rba_Byp_14_Int_Enable}{content});

        # rba_Byp_15_VX1000_Enable
        if (defined ($$MyEcuc_BypStatic{rba_Byp_15_VX1000_Enable}{content}) )
        {
            $$BypConfig{VX1000Enable} =  conf_process::GetBoolean($$MyEcuc_BypStatic{rba_Byp_15_VX1000_Enable}{content});
            if ( ($$BypConfig{VX1000Enable} == 1) && ($$BypConfig{XcpEnable} == 0))
            {
                my $Text .= "Bypassing with VX1000 is configured but XCP Bypassing not. Bypassing with XCP must also be configured!!\n";
                $$BypConfig{Errors} = rba_Byp_Services::AddError($Text, $$BypConfig{Errors});
            }
        }
        else
        {
            $$BypConfig{VX1000Enable} = 0;
        }

        if ( ($$BypConfig{VX1000Enable} == 0) && ($$BypConfig{XcpEnable} == 1))
        {
            my $Text .= "Bypassing with XCP is only supported via VX1000-drivers, yet. VX-1000-Bypass is disabled, therefore XCP-Bypass is disabled also by script !!\n";
            $$BypConfig{Warnings} = rba_Byp_Services::AddWarning($Text, $$BypConfig{Warnings});

            $$BypConfig{XcpEnable} = 0;
        }

        # Byp is disabled, if all interfaces are disabled
        if (       ($$BypConfig{EtkEnable} == 0)
                && ($$BypConfig{XcpEnable} == 0)
                && ($$BypConfig{IntEnable} == 0)
                && ($$BypConfig{Ehooks}{Enable} == 0)
           )
        {
            $$BypConfig{Enable} = 'HookBasedBypass_Disable';
            $$BypConfig{VX1000Enable} = 0;
        }
    }
    else
    {
        $$BypConfig{EtkEnable} = 0;
        $$BypConfig{XcpEnable} = 0;
        $$BypConfig{IntEnable} = 0;
        $$BypConfig{VX1000Enable} = 0;
        $$BypConfig{Ehooks}{Enable} = 0;
    }

    $$BypConfig{DistabVersion} = 13; # default value to be backwards compatible, because old distab versions do not push version information.

    ###########################################################
    # Byp is enabled get further configuration
    ###########################################################
    if ($$BypConfig{Enable} ne 'HookBasedBypass_Disable')
    {
        # rba_Byp_18_MaxNumFunc
        $$BypConfig{MaxNumFunc} = rba_Byp_Services::AnyToInt($$MyEcuc_BypStatic{rba_Byp_18_MaxNumFunc}{content}) ;

        # rba_Byp_20_MaxLostRasterCal
        $$BypConfig{MaxLostRasterCal} = conf_process::GetBoolean($$MyEcuc_BypStatic{rba_Byp_20_MaxLostRasterCal}{content});

        # rba_Byp_21_MaxLostRasterValue
        $$BypConfig{MaxLostRasterValue} = rba_Byp_Services::AnyToInt($$MyEcuc_BypStatic{rba_Byp_21_MaxLostRasterValue}{content}) ;

        # rba_Byp_25_EnableHookByCalibrationLabel
        $$BypConfig{EnableHookByCalibrationLabel} = conf_process::GetBoolean($$MyEcuc_BypStatic{rba_Byp_25_EnableHookByCalibrationLabel}{content});

        # rba_Byp_30_Hooklist
        if ($$BypConfig{Enable} eq 'HookBasedBypass_List')
        {
            if (exists($$MyEcuc_BypStatic{rba_Byp_30_Hooklist}{rba_Byp_31_HookName}))
            {
                foreach my $hookname ( sort { $$a{content} cmp $$b{content} } (@{$$MyEcuc_BypStatic{rba_Byp_30_Hooklist}{rba_Byp_31_HookName}}) )
                {
                    $$BypConfig{HookList}{$$hookname{content}} ++;
                }
            }
        }

        # rba_Byp_40_ModifyHooks
        ($$BypConfig{ModifiedHooks}, $$BypConfig{Errors}, $$BypConfig{Warnings}) = GetModifiedHooks($MyEcuc_BypStatic, $$BypConfig{Errors}, $$BypConfig{Warnings});

        # Get DistabType
        {
            if (defined $$MyEcuc_BypPushed{rba_Byp_82_Pushed_DistabType})
            {
                my $DistabType = $$MyEcuc_BypPushed{rba_Byp_82_Pushed_DistabType}{content};
                if ($DistabType eq 'Distab_V17')
                {
                    $$BypConfig{DistabVersion} = 17;
                }
                if ($DistabType eq 'Distab_V13')
                {
                    $$BypConfig{DistabVersion} = 13;
                }
            }
        }

        # Get DistabRasternames if they were pushed by rba_Distab
        if (defined ($$MyEcuc_BypPushed{rba_Byp_80_Pushed_DistabRastersnames}) )
        {
            foreach my $Raster (@{$$MyEcuc_BypPushed{rba_Byp_80_Pushed_DistabRastersnames}})
            {
                push @{$$BypConfig{DistabRasters}}, $$Raster{content};
                $$BypConfig{NumRasters}++;
            }
        }


    }

    return $BypConfig;
}

#----------------------------------------------------------------------------------------------------------------------
# Get_BypIpConfiguration: Get all configuration for rba_Byp
#
# Parameters:
# $_[1]: reference to static Byp specific configuration part (including pushed values from rba_BypAdapt)
# $_[2]: reference to pushed Byp specific configuration part
# $_[3]: reference to Error-Hash
# $_[4]: reference to Warning-Hash
#
# return values:
# $_[1]: reference to Byp-Config
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#----------------------------------------------------------------------------------------------------------------------
sub Get_BypIpConfiguration
{
    my ($ecuc_BypIp_ph, $BypConfig) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyEcuc_BypIp     = clone($ecuc_BypIp_ph);
    my $MyBypConfig      = clone($BypConfig);

    my $nameAction_s = (caller(0))[3];

    ###########################################################
    # Get IP configuration
    ###########################################################
    # rba_Byp_70_Ip
    if (defined ($MyEcuc_BypIp))
    {
        # Get configuration for each IP

        # idxHook is used for Xcp and internal bypass. Start with 1 for first hook, because 0 means "NoHook selected"
        my $idxHook = 1;
        foreach my $Ip (@{$MyEcuc_BypIp})
        {
            my $IpName = $$Ip{rba_Byp_70_Ip__KEY}{content};
            my @MyIp;
            my $IsCodeGen = 0;

            # Get configuration for each Hook --> rba_Byp_71_Hook
            foreach my $Hook (@{$$Ip{rba_Byp_71_Hook}})
            {
                my $MyHook;

                my $isArray = 0;            # Show, if current Hook is an array and shall be multiplied several times.
                my $NumGetHookConfigs = 1;  # Number of Array-Elements --> number of multiplied hooks

                # check, if hook is an array
                if  (exists ($$Hook{rba_Byp_72_ArraySize}{content}) )
                {
                    $NumGetHookConfigs = $$Hook{rba_Byp_72_ArraySize}{content};
                    $isArray = 1;
                }

                # Get Hook-configuration one/several times
                for(my $ct=0; $ct<$NumGetHookConfigs; $ct++)
                {
                    my $ctArrayElement = undef; # undef, means no array-replacement is done by GetHookConfig()
                    if ($isArray)
                    {
                        $ctArrayElement = $ct; #
                    }
                    ($MyHook, $$MyBypConfig{Errors}, $$MyBypConfig{Warnings}) = GetHookConfig($Hook, $$MyBypConfig{Errors}, $$MyBypConfig{Warnings}, $ctArrayElement);
                    # Check, if this hook was Ascet-Generated
                    if ($$MyHook{CodeGen})
                    {
                        $IsCodeGen = 1;
                    }

                    $$MyHook{IpName} = $IpName;

                    #check, if hookconfig shall be changed by Byp_Modify_Hooks
                    my $MyModifiedHook;
                    ($MyModifiedHook, $$MyBypConfig{Errors}, $$MyBypConfig{Warnings}) = ModifyHook($MyHook, $$MyBypConfig{ModifiedHooks}, $$MyBypConfig{Errors}, $$MyBypConfig{Warnings});

                    # set index of current hook. It is used for internal and xcp-Bypass
                    $$MyModifiedHook{index}= $idxHook;
                    $idxHook ++;

                    # check, if this hook is configured several times
                    my $Hookname     = $$MyModifiedHook{Hookname};
                    if (defined ($$MyBypConfig{Hooks}{$Hookname}) )
                    {
                        #Error-/Warningtext
                        my $Text = "$Hookname is configured several times!\n";
                        $Text .= "Configuration is done in $$MyBypConfig{Hooks}{$Hookname}{FileRef} and in $$MyModifiedHook{FileRef}\n";
                        $Text .= "Please contact the Component-responsible for correction !\n";
                        $Text .= "\n";

                        # check, if this configuration bug causes an error or a warning
                        if  (   (   ($$MyBypConfig{Enable} eq 'HookBasedBypass_List')
                                 && ( not exists($$MyBypConfig{HookList}{$Hookname}) )
                                )
                                # || ($BypConfigNew{Enable} eq 'HookBasedBypass_Disabled') # this is not relevant, because if  is disabled, the configuration is not evaluated
                            )
                        {
                            # give a warning, if this hook is not selected or Bypass is disabled
                            $Text .= "If bypass is enabled and this hook is configured the MAKE will break !!\n";
                            $$MyBypConfig{Warnings} = rba_Byp_Services::AddWarning($Text, $$MyBypConfig{Warnings});
                        }
                        else
                        {
                            # give an error message
                            $Text .= "For a quick workaround you can\n";
                            $Text .= "- disable HookBasedBypass or\n";
                            $Text .= "- set _Enable to \"HookBasedBypass_List\" and don't select this hook\n";
                            $$MyBypConfig{Errors} = rba_Byp_Services::AddError($Text, $$MyBypConfig{Errors});
                        }
                    }

                    # Save Hook, if Bypass is enabled
                    if ($$MyBypConfig{Enable} ne 'HookBasedBypass_Disable')
                    {
                        if ($$BypConfig{Enable} eq 'HookBasedBypass_List')
                        {
                            if ( exists($$MyBypConfig{HookList}{$Hookname}) )
                            {
                                $$MyBypConfig{Hooks}{$Hookname} = $MyModifiedHook; # save hook to hash with all hooks
                                push @MyIp, $Hookname;  # Save Hookname to list of all hooks for this IP
                            }
                        }
                        else
                        {
                            $$MyBypConfig{Hooks}{$Hookname} = $MyModifiedHook; # save hook to hash with all hooks
                            push @MyIp, $Hookname;  # Save Hookname to list of all hooks for this IP
                        }
                    }
                }
            }

            # If data is pushed from rba_BypAdapt there is one array-element. Therefore this if-condition is needed.
            if (defined $IpName)
            {
                $$MyBypConfig{Ips}{$IpName}{HookRef} = \@MyIp;
                $$MyBypConfig{Ips}{$IpName}{CodeGen} = $IsCodeGen;
            }
        }
    }


    return $MyBypConfig;
}

#----------------------------------------------------------------------------------------------------------------------
# ModifyHook: Check, if decentral Hookconfig shall be modified and update if required
#
# Parameters:
# $_[1]: reference to Hook that shall be modified
# $_[2]: reference to hooklist with all modify configuration
# $_[3]: reference to Error-Hash
# $_[4]: reference to Warning-Hash
#
# return values:
# $_[1]: reference to updated Hook
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#----------------------------------------------------------------------------------------------------------------------
sub ModifyHook
{
    my ( $OrgHook_ph, $ModifiedHookList_ph, $Errors_ph, $Warnings_ph ) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyOrgHook_ph          = clone($OrgHook_ph);
    my $MyModifiedHookList_ph = clone($ModifiedHookList_ph);
    my $MyErrors_ph           = clone($Errors_ph);
    my $MyWarnings_ph         = clone($Warnings_ph);

    my $ChangedHook; # return value

    # copy the complete original Hook to %ModifiedHook
    $ChangedHook = clone($MyOrgHook_ph);


    # check, if this hook shall be modified
    my $OrgHookname = $$ChangedHook{Hookname};
    if ( exists($$MyModifiedHookList_ph{$OrgHookname}) )
    {

        $$ChangedHook{HooknameOrg} = $OrgHookname;

        # modify hookname
        $$ChangedHook{Hookname} = $$MyModifiedHookList_ph{$OrgHookname}{ModifiedHookName};

        # Check, if MP_Pre shall be modified
        if ( exists($$MyModifiedHookList_ph{$OrgHookname}{MpPre}) )
        {
            $$ChangedHook{MpPreOrg} = $$ChangedHook{MpPre}; # save original MpPre-configuration
            delete $$ChangedHook{MpPre};
            # Check, if MP_Pre is deleted or if it gets a new value
            if ( $$MyModifiedHookList_ph{$OrgHookname}{MpPre} ne '' )
            {
                # MP_Pre is set with new value
                $$ChangedHook{MpPre} = $$MyModifiedHookList_ph{$OrgHookname}{MpPre};
            }
        }

        # Check, if MP_Post shall be modified
        if ( exists($$MyModifiedHookList_ph{$OrgHookname}{MpPost}) )
        {
            $$ChangedHook{MpPostOrg} = $$ChangedHook{MpPost}; # save original MpPost-configuration
            delete $$ChangedHook{MpPost};
            # Check, if MP_Post is deleted or if it gets a new value
            if ( $$MyModifiedHookList_ph{$OrgHookname}{MpPost} ne '' )
            {
                # MP_Post is set with new value
                $$ChangedHook{MpPost} = $$MyModifiedHookList_ph{$OrgHookname}{MpPost};
            }
        }

        # Check, if CompuMethod shall be modified
        if ( exists($$MyModifiedHookList_ph{$OrgHookname}{ModifiedCompuMethod}) )
        {
            $$ChangedHook{CompuMethodOrg} = $$ChangedHook{CompuMethod}; # save original CompuMethod-configuration
            delete $$ChangedHook{CompuMethod};
            # Check, if MP_Post is deleted or if it gets a new value
            if ( $$MyModifiedHookList_ph{$OrgHookname}{ModifiedCompuMethod} ne '' )
            {
                # MP_Post is set with new value
                $$ChangedHook{CompuMethod} = $$MyModifiedHookList_ph{$OrgHookname}{ModifiedCompuMethod};
            }
        }

        # Check, if MpPre or MpPost is existing, but CompuMethod is missing
        if ( (defined $$ChangedHook{MpPost}) || (defined $$ChangedHook{MpPost}) )
        {
            if (not defined($$ChangedHook{CompuMethod}) )
            {
                my $ErrorText = '';
                $ErrorText .= "MpPre or MpPost is modified by rba_Byp_EcucValues.arxml, but no (original or changed) CompuMethod is existing)\n";
                $ErrorText .= "Original Hookname: $$ChangedHook{HooknameOrg}\n";
                $ErrorText .= "Modified Hookname: $$ChangedHook{Hookname}\n";

                $MyErrors_ph = rba_Byp_Services::AddError($ErrorText,$MyErrors_ph);
            }
        }
    }

    return ($ChangedHook, $MyErrors_ph, $MyWarnings_ph);
}

#----------------------------------------------------------------------------------------------------------------------
# GetModifiedHooks: Get lsit with all hooks that shall be modified.
#                   Configuration is evaluiated therefore
#
# Parameters:
# $_[1]: reference to Byp configuration
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#
# return values:
# $_[1]: reference to Hooklist with modify information
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetModifiedHooks
{
    my ($EcucConfig_ph,$Errors_ph, $Warnings_ph) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyEcucConfig_ph    = clone($EcucConfig_ph);
    my $MyErrors_ph        = clone($Errors_ph);
    my $MyWarnings_ph      = clone($Warnings_ph);


    my %ModifiedHooks_h; # return value

    if (exists($$MyEcucConfig_ph{rba_Byp_40_ModifyHooks}))
    {
        foreach my $ModifiedHookConfig (@{$$MyEcucConfig_ph{rba_Byp_40_ModifyHooks}})
        {
            my %ChangedHook;
            my $OrgHookName = $$ModifiedHookConfig{rba_Byp_40_ModifyHooks__KEY}{content};

            # rba_Byp_43_MpNamePre
            if ( defined( $$ModifiedHookConfig{rba_Byp_43_MpNamePre}{content}))
            {
                $ChangedHook{MpPre} = $$ModifiedHookConfig{rba_Byp_43_MpNamePre}{content};
            }

            # rba_Byp_44_MpNamePost
            if ( defined( $$ModifiedHookConfig{rba_Byp_44_MpNamePost}{content}))
            {
                $ChangedHook{MpPost} = $$ModifiedHookConfig{rba_Byp_44_MpNamePost}{content};
            }

            if ( defined($ChangedHook{MpPre}) || defined($ChangedHook{MpPost}) )
            {
                # rba_Byp_42_ModifyHookName
                if ( defined( $$ModifiedHookConfig{rba_Byp_42_ModifyHookName}{content}))
                {
                    $ChangedHook{ModifiedHookName} = $$ModifiedHookConfig{rba_Byp_42_ModifyHookName}{content};
                }
                else
                {
                    $ChangedHook{ModifiedHookName} = $OrgHookName;
                }

                # rba_Byp_45_ModifyCompuMethod
                if ( defined( $$ModifiedHookConfig{rba_Byp_45_ModifyCompuMethod}{content}))
                {
                    $ChangedHook{ModifiedCompuMethod} = $$ModifiedHookConfig{rba_Byp_45_ModifyCompuMethod}{content};
                }

                # if configuration is existing it is pushed to hash
                $ModifiedHooks_h{$OrgHookName} = \%ChangedHook;
            }
        }
    }

    return (\%ModifiedHooks_h, $MyErrors_ph, $MyWarnings_ph);
}

#----------------------------------------------------------------------------------------------------------------------
# GetHookConfig: Get evaluate complete information of decentral hook configuration.
#
# Parameters:
# $_[1]: reference to Hook configuration
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#
# return values:
# $_[1]: reference to evaluated Hook
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#----------------------------------------------------------------------------------------------------------------------
sub GetHookConfig
{
    my ($HookConfig, $Errors, $Warnings, $ctArrElement) = @_;
    my %MyHook; # return value

    #########################
    # Mandatory configuration
    #########################
    $MyHook{Hookname}       =   $$HookConfig{rba_Byp_71_Hook__KEY}{content};
    $MyHook{Hookvariable}   =   $$HookConfig{rba_Byp_71_2_Hookvariable}{content};
    $MyHook{Datatype}       =   $$HookConfig{rba_Byp_71_3_Datatype}{content};
    $MyHook{Hooktype}       =   lc($$HookConfig{rba_Byp_71_4_HookType}{content});
    $MyHook{FileRef}        =   $$HookConfig{FileRef};

    if (exists ($$HookConfig{HookList}{$MyHook{Hookname}}))
    {
        $MyHook{SelectedByList}        =   1;
    }
    else
    {
        $MyHook{SelectedByList}        =   0;
    }

    #########################
    # Limits for adding Bypass
    #########################
    if ( $MyHook{Hooktype} eq 'add' )
    {
        # if Hook-Type is add the minimum and maximum limit must be specified
        if (not (defined $$HookConfig{rba_Byp_71_5_Min}{content}) )
        {
            my $ErrorText = "Minimum limit for adding hook <$MyHook{Hookname}> not specified.\nDefinition must be done in: $MyHook{FileRef}.\n";
            $Errors = rba_Byp_Services::AddError($ErrorText,$Errors);

            $MyHook{Min}   = 0;     # default value to prevent perl warning
        }
        else
        {
            $MyHook{Min}   = $$HookConfig{rba_Byp_71_5_Min}{content};
        }

        if (not (defined $$HookConfig{rba_Byp_71_6_Max}{content}) )
        {
            my $ErrorText = "Maximum limit for adding hook <$MyHook{Hookname}> not specified.\nDefinition must be done in: $MyHook{FileRef}.\n";
            $Errors = rba_Byp_Services::AddError($ErrorText,$Errors);

            $MyHook{Max}   = 0;     # default value to prevent perl warning
        }
        else
        {
            $MyHook{Max}   = $$HookConfig{rba_Byp_71_6_Max}{content};
        }
    }

    #########################
    # MP Configuration
    #########################

    # rba_Byp_71_7_MpNamePre
    if (defined $$HookConfig{rba_Byp_71_7_MpNamePre}{content})
    {
        $MyHook{MpPre}          =   $$HookConfig{rba_Byp_71_7_MpNamePre}{content};
    }

    # rba_Byp_71_8_MpNamePost
    if (defined $$HookConfig{rba_Byp_71_8_MpNamePost}{content})
    {
        $MyHook{MpPost}          =   $$HookConfig{rba_Byp_71_8_MpNamePost}{content};
    }

    if ( (defined $MyHook{MpPre}) || (defined $MyHook{MpPost}) )
    {
        # rba_Byp_71_9_MpCompuMethod
        if (not (defined $$HookConfig{rba_Byp_71_9_MpCompuMethod}{content}) )
        {
            if (defined $MyHook{MpPre})
            {
                my $ErrorText = "CompuMethod for $MyHook{MpPre} missing.\n It must be done in: $MyHook{FileRef}.\n";
                $Errors = rba_Byp_Services::AddError($ErrorText,$Errors);
            }

            if (defined $MyHook{MpPost})
            {
                my $ErrorText = "CompuMethod for $MyHook{MpPost} missing.\n It must be done in: $MyHook{FileRef}.\n";
                $Errors = rba_Byp_Services::AddError($ErrorText,$Errors);
            }

            $MyHook{CompuMethod} = ''; # default value to prevent perl-warning
        }
        else
        {
            $MyHook{CompuMethod}    =   $$HookConfig{rba_Byp_71_9_MpCompuMethod}{content};
        }
    }

    #########################
    # Get CalibrationLabel Configuration
    #########################
    if (defined $$HookConfig{rba_Byp_74_GenerateCalLabel})
    {
        $MyHook{CalLableName} =   $$HookConfig{rba_Byp_74_GenerateCalLabel}{rba_Byp_74_GenerateCalLabel__KEY}{content};
        $MyHook{CalValue}     =   $$HookConfig{rba_Byp_74_GenerateCalLabel}{rba_Byp_74_1_LabelValue}{content};
    }


    #########################
    # Get Array Configuration
    #########################
    if (defined $$HookConfig{rba_Byp_72_ArraySize}{content})
    {
        $MyHook{ArraySize}          =   $$HookConfig{rba_Byp_72_ArraySize}{content};

        # Make Replacements for array_Placeholders []
        $MyHook{ctArrayElement}     =   $ctArrElement;
        $MyHook{Hookname}           =~ s/\[\]/$ctArrElement/gis;
        $MyHook{Hookvariable}       =~ s/\[\]/\[$ctArrElement\]/gis;
        if( defined($MyHook{MpPre}) )
        {
            $MyHook{MpPre}              =~ s/\[\]/$ctArrElement/gis;
        }
        if( defined($MyHook{MpPost}) )
        {
            $MyHook{MpPost}             =~ s/\[\]/$ctArrElement/gis;
        }
        if( defined($MyHook{CalLableName}) )
        {
            $MyHook{CalLableName}             =~ s/\[\]/$ctArrElement/gis;
        }
    }

    if (defined $$HookConfig{rba_Byp_73_ArrayIndexVar}{content})
    {
        $MyHook{ArrayIndexVar}          =   $$HookConfig{rba_Byp_73_ArrayIndexVar}{content};
    }

    #########################
    # Is this hook generated by Ascet or manually configured
    #########################
    if ($MyHook{Hookvariable} eq "CodeGen")
    {
        $MyHook{CodeGen} = 1;
    }
    else
    {
        $MyHook{CodeGen} = 0;
    }

    $MyHook{StructName} = $MyHook{Hookname}.'_bypass_CST';

    return (\%MyHook, $Errors, $Warnings);
}

#----------------------------------------------------------------------------------------------------------------------
# VerifyHookConfiguration: check if Hook configuratuion is valid and if  is still enabled
#   - Get NumHooks and disable  if 0
#   - Check, if one Hook is defined several times in several IPs
#
# Parameters:
# $_[1]: reference to Byp configuration
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#
# return values:
# $_[1]: reference to updated Byp configuration --> NumHooks added, Byp_Enable updated
# $_[2]: reference to Error-Hash
# $_[3]: reference to Warning-Hash
#----------------------------------------------------------------------------------------------------------------------
sub VerifyHookConfiguration
{
    my ($BypConfigOrg_ph) = @_;

    #copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyBypConfigOrg_ph  = clone($BypConfigOrg_ph);

    my %BypConfigNew;   # return value

    #############################################
    # copy the complete original $BypConfigOrg to %BypConfigNew
    %BypConfigNew = %{clone($MyBypConfigOrg_ph)};


    ##########################################################
    # Get number of all hooks,
    $BypConfigNew{NumHooks} = 0;     #default value of Numhhoks

    # HookBasedBypass_List is set
    if ($BypConfigNew{Enable} eq 'HookBasedBypass_List')
    {
        foreach my $HooknameFromList (sort (keys (%{$$MyBypConfigOrg_ph{HookList}})) ) # check all entries of Hooklist
        {
            if (exists($BypConfigNew{Hooks}{$HooknameFromList}) ) # check if $HooknameFromList matches to entry from hook-configuration
            {
                $BypConfigNew{NumHooks} ++; # Yes, Hookname is defined --> increment NumHooks
            }
        }
    }

    # HookBasedBypass_Enable is set
    if ($BypConfigNew{Enable} eq 'HookBasedBypass_Enable')
    {
        $BypConfigNew{NumHooks} = scalar (keys %{$BypConfigNew{Hooks}});
    }

    # if no hook is configured Byp is disabled
    if (($BypConfigNew{Enable} ne 'HookBasedBypass_Disable') && ($BypConfigNew{NumHooks} == 0) && (rba_Byp_Services::AnyToInt($BypConfigNew{Ehooks}{NumHooks}) == 0) )
    {
        my $WarningText         = "Hook Based Bypass is set to $BypConfigNew{Enable}, but no hook is configured.\n==> Therefore Hook Based Bypass is disabled by configuration script!";
        $BypConfigNew{Warnings} = rba_Byp_Services::AddWarning($WarningText, $BypConfigNew{Warnings});

        # disable external bypass interfaces
        $BypConfigNew{EtkEnable}      = 0;
        $BypConfigNew{XcpEnable}      = 0;
        $BypConfigNew{VX1000Enable}   = 0;
        $BypConfigNew{IntEnable}      = 0;
    }

    if ($BypConfigNew{Enable} eq 'HookBasedBypass_Disable')
    {
        $BypConfigNew{EtkEnable}      = 0;
        $BypConfigNew{XcpEnable}      = 0;
        $BypConfigNew{VX1000Enable}   = 0;
        $BypConfigNew{IntEnable}      = 0;
        $BypConfigNew{Ehooks}{Enable} = 0;
    }


    return \%BypConfigNew;
}

#----------------------------------------------------------------------------------------------------------------------
# GetAllProcRequire: Give an array with all required processes depending on configuration
#
# Parameters:
# $_[1]: reference to Byp configuration
#
# return values:
# $_[1]: reference to array with all required processes
#----------------------------------------------------------------------------------------------------------------------
sub GetAllProcRequire
{
    my ($BypConfig) = @_;
    my @ProcRequire;    # return value


    # Get general processes fro
    if ( $$BypConfig{IntEnable} || ($$BypConfig{EtkEnable} && ($$BypConfig{DistabVersion}!=17)) || $$BypConfig{XcpEnable} )
    {
        push @ProcRequire, "rba_Byp_StateMachine";
    }

    # Get general processes for Etk
    if ($$BypConfig{EtkEnable})
    {
        if ($$BypConfig{DistabVersion} == 17)
        {
            # Distab_v17
        }
        else
        {
            # Distab_v13

            foreach my $RasterName (sort (keys %{$$BypConfig{ProcessedRaster}}))
            {
                push @ProcRequire, $$BypConfig{ProcessedRaster}{$RasterName}{MeasurementProc};
                push @ProcRequire, $$BypConfig{ProcessedRaster}{$RasterName}{StimProc};
            }
        }
    }

    # Get general processes for eHooks
    if ($$BypConfig{Ehooks}{Enable})
    {
        if (defined @{$$BypConfig{Ehooks}{ProcessList}})
        {
            foreach my $ProcName (sort @{$$BypConfig{Ehooks}{ProcessList}})
            {
                push @ProcRequire, $ProcName;
            }
        }
    }

    @ProcRequire = sort (@ProcRequire);

    return \@ProcRequire;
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
