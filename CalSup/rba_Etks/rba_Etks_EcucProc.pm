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

package rba_Etks_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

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

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("rba_Etks");

    # EtksEnable
    if ($$ecuc_ph{rba_Etks_General}{EtksEnable}{content} eq 'true')
    {
        $$ecuc_ph{EtksEnable} = 'YES';
    }
    else
    {
        $$ecuc_ph{EtksEnable} = 'NO';
    }
    $$ecuc_ph{TBMSupport} = 'STD_OFF';
    if (exists $$ecuc_ph{rba_Etks_General}{rba_Etks_TBMSupport})
    {
        if (conf_process::GetBoolean($$ecuc_ph{rba_Etks_General}{rba_Etks_TBMSupport}{content}) == 1)
        {
            $$ecuc_ph{TBMSupport} = 'STD_ON';
        }
    }

    $$ecuc_ph{Push2Memlay} = 'NO';

    if ($$ecuc_ph{EtksEnable} eq 'YES')
    {
        if ($$ecuc_ph{TBMSupport} eq 'STD_ON')
        {
            $$ecuc_ph{Push2Memlay} = 'ETKS_Trace';
        }
        else
        {
            $$ecuc_ph{Push2Memlay} = 'ETKS';
        }
    }

    if( conf_process::IsModuleExistent('rba_MemLay') )
    {
        my $rba_Memlay_Pushed =
            {
                rba_MemLay__KEY => {content => "rba_MemLay"},
                rba_MemLayConfig =>
                {
                    rba_MemLayConfig__KEY          => {content => "rba_MemLayConfig"},
                    rba_MemLay_Etks_Type => {content => $$ecuc_ph{Push2Memlay}},
                },
            };

            # Push Etks type configuration to Memlay
            conf_process::Push(
                    "rba_Etks",
                    ["rba_MemLay"],
                    $rba_Memlay_Pushed,
                    '/RB/RBA/rba_MemLay/EcucModuleDefs'
            );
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

    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_report_s   = $_[1][6];
    my $path_export_s   = $_[1][10];
    my $path_scripts_s  = $_[2];

    ###################################################
    # Create Paths to all generated files and inputfiles
    ###################################################
    my $Etks_CfgH_FileName_s    = $path_headers_s. 'rba_Etks_Cfg.h';
    my $Etks_ht_FileName_s      = $path_scripts_s. 'rba_Etks_Cfg.ht';
    my $Etks_CfgC_FileName_s    = $path_csources_s.'rba_Etks_Cfg.c';
    my $Etks_ct_FileName_s      = $path_scripts_s. 'rba_Etks_Cfg.ct';
    my $Etks_Export_FileName_s  = $path_export_s.  'rba_Etks_Export.xml';
    my $Etks_xt_FileName_s      = $path_scripts_s. 'rba_Etks_Export.xt';
    my $Etks_report_FileName_s  = $path_report_s.  'rba_Etks_Report.txt';
    my $Etks_rt_FileName_s      = $path_scripts_s. 'rba_Etks_Report.rt';

    # Get current function name
    my $nameAction_s = (caller(0))[3];
    my $ecucGeneral_ph;

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("rba_Etks");

    # Check if there is rba_Etks configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        $ecucGeneral_ph = GetGeneralConfig($ecuc_ph);
    }
    else
    {
        conf_process::Exit("No Etks configuration present existing.");
    }


    # It is not sufficient to read the configuration of CalWup. It should be the processed configuration
    $$ecucGeneral_ph{CalWupEnable} = 'STD_OFF'; # # --> Default-Value: CalWup is disabled
    if($$ecucGeneral_ph{EtksEnable} eq 'YES')
    {
        if( conf_process::IsModuleExistent('rba_CalWup') )
        {
             # Get the ECUC values for rba_CalWup
            my $EcucCalWup_ph = conf_process::Pop("rba_CalWup");

            # Check, if rba_CalWup_Enable is set
            if (exists $$EcucCalWup_ph{rba_CalWup_General}{rba_CalWup_Enable}{content})
            {
                if ($$EcucCalWup_ph{rba_CalWup_General}{rba_CalWup_Enable}{content} eq 'true')
                {
                    $$ecucGeneral_ph{CalWupEnable} = 'STD_ON'; # --> CalWup is enabled
                }
            }
        }
    }
    debug(\$ecuc_ph,'$ecuc_ph');
    debug(\$ecucGeneral_ph,'$ecucGeneral_ph');
    ###################################################
    # Write the filled out template to the output file
    ###################################################
    conf_process::GenerateFile($Etks_CfgH_FileName_s,   GenerateCfgH  ( $Etks_ht_FileName_s, $ecucGeneral_ph ));
    conf_process::GenerateFile($Etks_CfgC_FileName_s,   GenerateCfgC  ( $Etks_ct_FileName_s, $ecucGeneral_ph ));
    conf_process::GenerateFile($Etks_Export_FileName_s, GenerateExport( $Etks_xt_FileName_s, $ecucGeneral_ph ));
    conf_process::GenerateFile($Etks_report_FileName_s, GenerateReport( $Etks_rt_FileName_s, $ecucGeneral_ph ));

    conf_process::Log("File generation finished.");

    return;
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
    my ($ecuc_ph) = @_;

    my %GeneralConfig_h;  # return value

    #rba_Etks_DevErrorDetect
    if ($$ecuc_ph{rba_Etks_General}{rba_Etks_DevErrorDetect}{content} eq 'true')
    {
        $GeneralConfig_h{DevErrorDetect} = 'STD_ON';
    }
    else
    {
        $GeneralConfig_h{DevErrorDetect} = 'STD_OFF';
    }

    # rba_Etks_VersionInfoApi
    if ($$ecuc_ph{rba_Etks_General}{rba_Etks_VersionInfoApi}{content} eq 'true')
    {
        $GeneralConfig_h{VersionInfoApi} = 'STD_ON';
    }
    else
    {
        $GeneralConfig_h{VersionInfoApi} = 'STD_OFF';
    }

    # EtksEnable
    if ($$ecuc_ph{rba_Etks_General}{EtksEnable}{content} eq 'true')
    {
        $GeneralConfig_h{EtksEnable} = 'YES';
    }
    else
    {
        $GeneralConfig_h{EtksEnable} = 'NO';
    }
    # Calibration Emulation Handle Method
    if ((exists $$ecuc_ph{rba_Etks_General}{rba_Etks_EmuHandleMethod}))
    {
        if ($$ecuc_ph{rba_Etks_General}{rba_Etks_EmuHandleMethod}{content} eq 'FixedSizeMoveableEmuRAM')
        {
            # OMD V1
            $GeneralConfig_h{EmuHandleMethod} = 'OMDV1';
        }
        elsif ($$ecuc_ph{rba_Etks_General}{rba_Etks_EmuHandleMethod}{content} eq 'ReconfigurableSizeMoveableEmuRAM')
        {
            # OMD V2
            $GeneralConfig_h{EmuHandleMethod} = 'OMDV2';
        }
        else
        {
            conf_process::Exit("Configuration rba_Etks_EmuHandleMethod = ".$$ecuc_ph{rba_Etks_General}{rba_Etks_EmuHandleMethod}{content}." is not known.");
        }
    }
    else
    {
        # default OMDV1 FixedSizeMoveableEmuRAM
        $GeneralConfig_h{EmuHandleMethod} = 'OMDV1';
    }

    # rba_Etks_WaitPattern
    if (exists $$ecuc_ph{rba_Etks_General}{rba_Etks_WaitPattern}{content})
    {
        $$ecuc_ph{rba_Etks_General}{rba_Etks_WaitPattern}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_Etks_General}{rba_Etks_WaitPattern}{content}) == 1)
        {
            $GeneralConfig_h{WaitPattern} = 'STD_ON';
        }
        else
        {
            $GeneralConfig_h{WaitPattern} = 'STD_OFF';
        }
    }
    else
    {
        # default Value = True
        $GeneralConfig_h{WaitPattern} = 'STD_ON';
    }

    # Get configured machine Type from MCU-module
    my $xMcu_ph          = conf_process::Pop("Mcu");
    my $MachineFamily_s  = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
    my $MachineType_s    = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};

    # Save machine-type
    $GeneralConfig_h{MachineFam}  = $MachineFamily_s;
    $GeneralConfig_h{MachineType} = $MachineType_s;

    # Only JDP uC Family supported
    my %SupportedUc4Lfast = (
                                MCU_RB_JDP_UC1  => 1
                            );
    # Not supported devices are Dev1 and all Cut1 devices
    my %NotSupportedUc4Lfast = (
                                   MCU_RB_JDP_UC1_DEV1  => 1,
                                   MCU_RB_JDP_UC1_DEV2  => 1,
                                   MCU_RB_JDP_UC1_DEV3  => 1,
                                   MCU_RB_JDP_UC1_DEV4  => 1
                               );

    # rba_Etks_LfastSupport
    if (exists $$ecuc_ph{rba_Etks_General}{rba_Etks_LfastSupport}{content})
    {
        $$ecuc_ph{rba_Etks_General}{rba_Etks_LfastSupport}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_Etks_General}{rba_Etks_LfastSupport}{content}) == 1)
        {
            if(exists $SupportedUc4Lfast{ $GeneralConfig_h{MachineFam}})
            {
                if(!(exists $NotSupportedUc4Lfast{ $GeneralConfig_h{MachineType}}))
                {
                    $GeneralConfig_h{LfastSupport} = 'STD_ON';
                }
                else
                {
                    $GeneralConfig_h{LfastSupport} = 'STD_OFF';
                }
            }
            else
            {
                $GeneralConfig_h{LfastSupport} = 'STD_OFF';
            }
        }
        else
        {
            $GeneralConfig_h{LfastSupport} = 'STD_OFF';
        }
    }
    else
    {
        # default Value = false
        $GeneralConfig_h{LfastSupport} = 'STD_OFF';
    }

    $GeneralConfig_h{TBMSupport} = 'STD_OFF';
    if (exists $$ecuc_ph{rba_Etks_General}{rba_Etks_TBMSupport})
    {
        if (conf_process::GetBoolean($$ecuc_ph{rba_Etks_General}{rba_Etks_TBMSupport}{content}) == 1)
        {
            $GeneralConfig_h{TBMSupport} = 'STD_ON';
        }
    }
    if ( $GeneralConfig_h{TBMSupport} eq 'STD_ON')
    {
        if (exists $$ecuc_ph{rba_Etks_General}{rba_Etks_TBMTraceWindow})
        {
            foreach my $TraceWindow (@{$$ecuc_ph{rba_Etks_General}{rba_Etks_TBMTraceWindow}})
            {
                my %TraceWindow_h;
                $TraceWindow_h{Name}  = $$TraceWindow{rba_Etks_TBMTraceWindow_01_Name}{content};
                $TraceWindow_h{Start} = $$TraceWindow{rba_Etks_TBMTraceWindow_02_Start}{content};
                $TraceWindow_h{Size}  = $$TraceWindow{rba_Etks_TBMTraceWindow_03_Size}{content};
                foreach my $TraceWindowConfig (@{$$TraceWindow{rba_Etks_TBMTraceWindowConfig}})
                {
                    my %TraceWindowConfig_h;
                    $TraceWindowConfig_h{Config} = $$TraceWindowConfig{rba_Etks_TBMTraceWindowConfig_01_Config}{content};
                    $TraceWindowConfig_h{Value}  = $$TraceWindowConfig{rba_Etks_TBMTraceWindowConfig_02_Value}{content};
                    push @{$TraceWindow_h{TraceWindowConfig}}, \%TraceWindowConfig_h;
                }
                push @{$GeneralConfig_h{TraceWindow}}, \%TraceWindow_h;
            }
        }
        else
        {
            conf_process::Exit("Error: TBM support enabled but no trace window configured.");
        }
        if (exists $$ecuc_ph{rba_Etks_General}{rba_Etks_TBMDistabLoc})
        {
            if ($$ecuc_ph{rba_Etks_General}{rba_Etks_TBMDistabLoc}{content} eq 'EDRam')
            {
                # Distab output area is located in EDRAM for TBM
                # Trace Window should be defined
                my %TraceWindow_h;
                $TraceWindow_h{Name}  = 'EDRAM';
                $TraceWindow_h{Start} = '__RBA_DISTAB_TBM_WRITE_EDRAM_START';
                $TraceWindow_h{Size}  = '__RBA_DISTAB_TBM_WRITE_EDRAM_SIZE';
                my %TraceWindowConfig_h;
                $TraceWindowConfig_h{Config} = 'busslave';
                $TraceWindowConfig_h{Value}  = 'edram';
                push @{$TraceWindow_h{TraceWindowConfig}}, \%TraceWindowConfig_h;
                push @{$GeneralConfig_h{TraceWindow}}, \%TraceWindow_h;
            }
        }

    }
    # Error/Wait Messages
    my $Etks_DataFreeze_Safety_ErrorMsg = "Safety mode condition error";
    my $Etks_DataFreeze_CalWup_ErrorMsg = "ECU does not support Programming at T15 OFF";
    my $Etks_DataFreeze_Safety_WaitMsg = "Datafreeze is pending";

    if (exists $$ecuc_ph{rba_Etks_General}{rba_Etks_DataFreezeSafetyErrorMsg})
    {
        $GeneralConfig_h{DataFreezeSafetyErrorMsg} = $$ecuc_ph{rba_Etks_General}{rba_Etks_DataFreezeSafetyErrorMsg}{content};
    }
    else
    {
        $GeneralConfig_h{DataFreezeSafetyErrorMsg} = $Etks_DataFreeze_Safety_ErrorMsg;
    }
    if (exists $$ecuc_ph{rba_Etks_General}{rba_Etks_DataFreezeCalWupErrorMsg})
    {
        $GeneralConfig_h{DataFreezeCalWupErrorMsg} = $$ecuc_ph{rba_Etks_General}{rba_Etks_DataFreezeCalWupErrorMsg}{content};
    }
    else
    {
        $GeneralConfig_h{DataFreezeCalWupErrorMsg} = $Etks_DataFreeze_CalWup_ErrorMsg;
    }
    if (exists $$ecuc_ph{rba_Etks_General}{rba_Etks_DataFreezeSafetyWaitMsg})
    {
        $GeneralConfig_h{DataFreezeSafetyWaitMsg} = $$ecuc_ph{rba_Etks_General}{rba_Etks_DataFreezeSafetyWaitMsg}{content};
    }
    else
    {
        $GeneralConfig_h{DataFreezeSafetyWaitMsg} = $Etks_DataFreeze_Safety_WaitMsg;
    }

    # rba_Etks_NumOverlay
    $GeneralConfig_h{NumOverlayHandles} = $$ecuc_ph{rba_Etks_Pushed}{rba_Etks_NumOverlay}{content};


    return \%GeneralConfig_h;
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
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Create #defines for rba_Etks
    my $defines_s = conf_process::GetCDefine
                    (
                        "Generated defines",
                        ["Name","ID"],
                        [
                            ["RBA_ETKS_VERSION_INFO_API", $$ecucGeneral_ph{VersionInfoApi}],
                            ["RBA_ETKS_DEV_ERROR_DETECT", $$ecucGeneral_ph{DevErrorDetect}],
                            ["RBA_ETKS_CALWUP_ENABLE",    $$ecucGeneral_ph{CalWupEnable}],
                            ["RBA_ETKS_LFASTSUPPORT",     $$ecucGeneral_ph{LfastSupport}],
                            ["RBA_ETKS_TBM_ENABLE",       $$ecucGeneral_ph{TBMSupport}],
                        ],
                    );

    if ($$ecucGeneral_ph{EtksEnable} eq 'YES')
    {
        $defines_s .="\n\n#define RBA_ETKS_ENABLE\n";
    }
    else
    {
        $defines_s .="\n\n//RBA_ETKS_ENABLE is not defined !! \n";
    }

    $defines_s .="\n\n#define RBA_ETKS_EMUHANDLEMETHOD RBA_ETKS_EMUHANDLEMETHOD_".$$ecucGeneral_ph{EmuHandleMethod}."\n";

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
# GenerateExport: Generates the pre-compile time Etks-Export file which is used for A2L-generation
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

    my $Export_s       = '';
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    if ( $$ecucGeneral_ph{EtksEnable} eq 'YES')
    {
        my $CfgExp_Etks_CalWup = '';
        if ($$ecucGeneral_ph{CalWupEnable} eq 'STD_ON')
        {
            $CfgExp_Etks_CalWup = '1';
        }
        else
        {
            $CfgExp_Etks_CalWup = '0';
        }

        ###################################################
        # Load the template file
        ###################################################
        conf_process::Log("Loading template file \"$xt_FileName_s\".");

        open(TEMPLATE, '<', $xt_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $xt_FileName_s file \"$xt_FileName_s\" not found.");
        {
            # Read entire file at once
            local $/;
            $Export_s = <TEMPLATE>;
        }
        close(TEMPLATE);

        ###################################################
        # Replace the generated configuration in template
        ###################################################
        if ($$ecucGeneral_ph{EmuHandleMethod} eq 'OMDV1')
        {
            $Export_s =~ s/<\/ETKS_OMD_CID\/>/1/g;
        }
        else
        {
            $Export_s =~ s/<\/ETKS_OMD_CID\/>/2/g;
        }
        $Export_s =~ s/<\/CFGEXP_ETKS_CALWUP\/>/$CfgExp_Etks_CalWup/g;
        $Export_s =~ s/<\/CFGEXP_ETKS_OMD_NUMBER_OF_EMU_HANDLES\/>/$$ecucGeneral_ph{NumOverlayHandles}/g;

        #Wait Pattern 0xE5 0xAD 0xEC 0x4D
        if ($$ecucGeneral_ph{WaitPattern} eq 'STD_ON')
        {
            $Export_s =~ s/<\/ETKS_WAIT_PATTERN\/>/0xE5 0xAD 0xEC 0x4D/g;
        }
        else
        {
            $Export_s =~ s/<\/ETKS_WAIT_PATTERN\/>//g;
        }
        #LFast Support
        if ($$ecucGeneral_ph{LfastSupport} eq 'STD_ON')
        {
            $Export_s =~ s/<\/CFGEXP_ETKS_LFAST_ENABLE\/>/TRUE/g;
        }
        else
        {
            $Export_s =~ s/<\/CFGEXP_ETKS_LFAST_ENABLE\/>/FALSE/g;
        }
        #TBM Support
        if ($$ecucGeneral_ph{TBMSupport} eq 'STD_ON')
        {
            $Export_s =~ s/<\/CFGEXP_ETKS_TBM_ENABLE\/>/TRUE/g;
        }
        else
        {
            $Export_s =~ s/<\/CFGEXP_ETKS_TBM_ENABLE\/>/FALSE/g;
        }

        #TBM Trace windows
        my $TraceWindowExport_s = '';
        if ($$ecucGeneral_ph{TBMSupport} eq 'STD_ON')
        {
            foreach my $TraceWindow (@{$$ecucGeneral_ph{TraceWindow}})
            {
                $TraceWindowExport_s .= "<CFGEXP_ETKS_TBM_TRACEWINDOW>\n";
                $TraceWindowExport_s .= "  <CFGEXP_ETKS_TBM_TRACEWINDOW_NAME>$$TraceWindow{Name}</CFGEXP_ETKS_TBM_TRACEWINDOW_NAME>\n";
                $TraceWindowExport_s .= "  <CFGEXP_ETKS_TBM_TRACEWINDOW_START>$$TraceWindow{Start}</CFGEXP_ETKS_TBM_TRACEWINDOW_START>\n";
                $TraceWindowExport_s .= "  <CFGEXP_ETKS_TBM_TRACEWINDOW_SIZE>$$TraceWindow{Size}</CFGEXP_ETKS_TBM_TRACEWINDOW_SIZE>\n";
                foreach my $TraceWindowConfig (@{$$TraceWindow{TraceWindowConfig}})
                {
                     $TraceWindowExport_s .= "<CFGEXP_ETKS_TBM_TRACEWINDOWCONFIG>\n";
                     $TraceWindowExport_s .= "<CFGEXP_ETKS_TBM_TRACEWINDOWCONFIG_CONFIG>$$TraceWindowConfig{Config}</CFGEXP_ETKS_TBM_TRACEWINDOWCONFIG_CONFIG>\n";
                     $TraceWindowExport_s .= "<CFGEXP_ETKS_TBM_TRACEWINDOWCONFIG_VALUE>$$TraceWindowConfig{Value}</CFGEXP_ETKS_TBM_TRACEWINDOWCONFIG_VALUE>\n";
                     $TraceWindowExport_s .= "</CFGEXP_ETKS_TBM_TRACEWINDOWCONFIG>\n";
                }
               $TraceWindowExport_s .= "</CFGEXP_ETKS_TBM_TRACEWINDOW>\n";
            }
        }
        $Export_s =~ s/<\/CFGEXP_ETKS_TBM_TRACEWINDOW\/>/$TraceWindowExport_s/g;

        # Datafreeze messages
        $Export_s =~ s/<\/DATAFREEZE_SAFETY_ERRORMSG\/>/$$ecucGeneral_ph{DataFreezeSafetyErrorMsg}/g;
        $Export_s =~ s/<\/DATAFREEZE_CALWUP_ERRORMSG\/>/$$ecucGeneral_ph{DataFreezeCalWupErrorMsg}/g;
        $Export_s =~ s/<\/DATAFREEZE_SAFETY_WAITMSG\/>/$$ecucGeneral_ph{DataFreezeSafetyWaitMsg}/g;
    }
    else
    {
        # ETKS is disabled -> generate default-export-file
        $Export_s .= "\n" . '<?xml version="1.0" encoding="ISO-8859-1" standalone="no"?>';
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

    my $Report_s       = '';
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Load the template file
    conf_process::Log("Loading template file \"$rt_FileName_s\".");

    open(TEMPLATE, '<', $rt_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $rt_FileName_s file \"$rt_FileName_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $Report_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    return $Report_s;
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
    my $LogFile            = 'C:\temp\Debug_rba_etks_process.pm.log';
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
