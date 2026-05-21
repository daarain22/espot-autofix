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

package rba_Byp_Generate;
use strict;
use warnings;

use Clone qw(clone);
use conf_process;
use Data::Dumper;

require Exporter;
our @ISA = qw(Exporter);

# These functions are exported:
our @EXPORT_OK = qw(
    Generate_rba_BypInt_Cfg_rba_Byp_h
    Generate_rba_Byp_Cfg_h
    Generate_rba_BypDrv_Cfg_h
    Generate_rba_BypDrv_Cfg_CalPrms_h
    Generate_rba_BypDrv_Cfg_CalPrms_c
    Generate_rba_BypEtk_Cfg_c
    Generate_rba_BypEtk_Cfg_CalPrms_c
    Generate_rba_BypEtk_Cfg_CalPrms_h
    Generate_rba_BypEtk_Prv_Cfg_CalPrms_h
    Generate_rba_BypEtk_Cfg_rba_Byp_h
    Generate_rba_BypXcp_Cfg_c
    Generate_rba_BypEhooks_Cfg_c
    Generate_rba_BypEhooks_Prv_Cfg_h
    Generate_rba_BypEhooks_Export_xml
    Generate_rba_BypDrv_Cfg_MCSupport_arxml
    GenerateExport
    GenerateReport
    GenerateHookReport
    GenerateA2lSnipplet
);

# should be used as const, but this is not possible without Readonly. Therfore it is available as variable.
my %Functions = (
    'replace' =>
    {
        'Func' =>
        {
            float32 => 'rba_BypDrv_Readf32',
            uint32  => 'rba_BypDrv_Read32',
            sint32  => 'rba_BypDrv_Read32',
            uint16  => 'rba_BypDrv_Read16',
            sint16  => 'rba_BypDrv_Read16',
            uint8   => 'rba_BypDrv_Read8',
            sint8   => 'rba_BypDrv_Read8',
        },
        'InputParamType' =>
        {
            float32 => 'float32',
            uint32  => 'uint32',
            sint32  => 'uint32',
            uint16  => 'uint16',
            sint16  => 'uint16',
            uint8   => 'uint8',
            sint8   => 'uint8',
        },
    },
    'add'     =>
    {
        'Func' =>
        {
            float32 => 'rba_BypDrv_Addf32',
            uint32  => 'rba_BypDrv_Addu32',
            sint32  => 'rba_BypDrv_Adds32',
            uint16  => 'rba_BypDrv_Addu16',
            sint16  => 'rba_BypDrv_Adds16',
            uint8   => 'rba_BypDrv_Addu8',
            sint8   => 'rba_BypDrv_Adds8',
        },
        'InputParamType' =>
        {
            float32 => 'float32',
            uint32  => 'uint32',
            sint32  => 'sint32',
            uint16  => 'uint16',
            sint16  => 'sint16',
            uint8   => 'uint8',
            sint8   => 'sint8',
        },
    },
);


#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_Byp_Cfg_h: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_Byp_Cfg_h
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);

    # generate replacement text for defines
    my $Defines   = '';

    if ( $$BypConfig{IntEnable} || $$BypConfig{EtkEnable} || $$BypConfig{XcpEnable} )
    {
        $Defines   .= "#define RBA_BYP_ENABLE           1      /* Enable HBB via rba_Byp or via rba_Svbb */\n\n";
    }
    else
    {
        $Defines   .= "#define RBA_BYP_ENABLE           0      /* Disable HBB */\n\n";
    }

    $Defines   .= "#define RBA_BYP_INT_ENABLE       $$BypConfig{IntEnable}      /* Enable   via internal bypass */\n";
    $Defines   .= "#define RBA_BYP_ETK_ENABLE       $$BypConfig{EtkEnable}      /* Enable   via Etk */\n";
    $Defines   .= "#define RBA_BYP_XCP_ENABLE       $$BypConfig{XcpEnable}      /* Enable   via XCP */\n";
    $Defines   .= "#define RBA_BYP_VX1000_ENABLE    $$BypConfig{VX1000Enable}   /* Enable   via VX1000 */\n";
    $Defines   .= "\n\n";
    $Defines   .= "#define RBA_BYP_EHOOKS_ENABLE    $$BypConfig{Ehooks}{Enable}         /* Enable rba_BypEhooks */\n";
    $Defines   .= "\n\n";
    $Defines   .= "#define RBA_BYP_DEV_ERROR_DETECT $$BypConfig{DevErrorDetect}\n";
    $Defines   .= "\n\n";
    $Defines   .= "#define RBA_BYPETK_DISTAB_VERSION     ".$$BypConfig{DistabVersion}."\n";
    $Defines   .= "\n\n";

    # make replacements
    $Text =~ s/<\/DEFINES\/>/$Defines/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypDrv_Cfg_CalPrms_h: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypDrv_Cfg_CalPrms_h
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    my $Measurements             = '';
    my $NoSerapCalibUnspecified  = '';
    my $NoSerapCalib8            = '';
    my $Dserap                   = '';

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);

    # Generate extern declaration of measuremnts only, if internal/external Bypass is enabled except Ehooks standalone
    if ($$BypConfig{IntEnable} || $$BypConfig{EtkEnable} || $$BypConfig{XcpEnable})
    {

        foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
        {
            my $Hook      = $$BypConfig{Hooks}{$Hookname};

            if (   ($$BypConfig{Enable} eq 'HookBasedBypass_Enable') ||
                 ( ($$BypConfig{Enable} eq 'HookBasedBypass_List') && (exists($$BypConfig{HookList}{$Hookname})) )
               )
            {
                if (exists $$Hook{MpPre})
                {
                    $Measurements .= "extern $$Hook{Datatype} $$Hook{MpPre};\n";
                }
                if (exists $$Hook{MpPost})
                {
                    $Measurements .= "extern $$Hook{Datatype} $$Hook{MpPost};\n";
                }
            }
        }
    }


    # make replacements
    $Text =~ s/<\/MEASUREMENTS\/>/$Measurements/gis;
    $Text =~ s/<\/NOSERAP_CALIB_UNSPECIFIED\/>/$NoSerapCalibUnspecified/gis;
    $Text =~ s/<\/NOSERAP_CALIB_8\/>/$NoSerapCalib8/gis;
    $Text =~ s/<\/DSERAP\/>/$Dserap/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypDrv_Cfg_CalPrms_c: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypDrv_Cfg_CalPrms_c
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    my $Measurements            = '';
    my $NoSerapCalibUnspecified = '';
    my $NoSerapCalib8           = '';
    my $Dserap                  = '';

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);


    # Generate extern declaration of measuremnts only, if internal/external Bypass is enabled except Ehooks standalone
    if ($$BypConfig{IntEnable} || $$BypConfig{EtkEnable} || $$BypConfig{XcpEnable})
    {

        foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
        {
            my $Hook      = $$BypConfig{Hooks}{$Hookname};

            if (   ($$BypConfig{Enable} eq 'HookBasedBypass_Enable') ||
                 ( ($$BypConfig{Enable} eq 'HookBasedBypass_List') && (exists($$BypConfig{HookList}{$Hookname})) )
               )
            {
                if (exists $$Hook{MpPre})
                {
                    $Measurements .= "$$Hook{Datatype} $$Hook{MpPre};\n";
                }
                if (exists $$Hook{MpPost})
                {
                    $Measurements .= "$$Hook{Datatype} $$Hook{MpPost};\n";
                }
            }
        }
    }


    # make replacements
    $Text =~ s/<\/MEASUREMENTS\/>/$Measurements/gis;
    $Text =~ s/<\/NOSERAP_CALIB_UNSPECIFIED\/>/$NoSerapCalibUnspecified/gis;
    $Text =~ s/<\/NOSERAP_CALIB_8\/>/$NoSerapCalib8/gis;
    $Text =~ s/<\/DSERAP\/>/$Dserap/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypDrv_Cfg_h: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypDrv_Cfg_h
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);

    # generate replacement text for defines
    my $defines   = '';
    my $NumHooks  = "#define RBA_BYPDRV_NUMHOOKS    $$BypConfig{NumHooks}uL\n";

    if ($$BypConfig{Ehooks}{Enable})
    {
        $defines  .= "#define RBA_BYP_EHOOKS_NVRAM_SIZE_U32 $$BypConfig{Ehooks}{ReservedNvram}uL /* ".($$BypConfig{Ehooks}{ReservedNvram}*4)." bytes NVRAM reserved for EHOOKS */\n";
        $NumHooks .= "#define RBA_BYPDRV_NUMEHOOKS $$BypConfig{Ehooks}{NumHooks}uL\n";
    }
    else
    {
        $NumHooks .= "#define RBA_BYPDRV_NUMEHOOKS 0uL\n";
    }

    if ($$BypConfig{XcpEnable})
    {

        if ($$BypConfig{MaxLostRasterCal})
        {
            $defines   .= "#define RBA_BYPDRV_MAX_LOST_RASTER  SchM_CData_rba_BypDrv_rba_BypDrv_MaxLostRaster_C()\n";
        }
        else
        {
            $defines   .= "#define RBA_BYPDRV_MAX_LOST_RASTER  $$BypConfig{MaxLostRasterValue}\n";
        }
    }

    foreach my $IpName (sort(keys %{$$BypConfig{Ips}}))
    {
        my $Ip      = $$BypConfig{Ips}{$IpName};

        if ($$Ip{CodeGen})
        {
            # check, if external Bypass is disabled or No Hook is configured
#           if( ($$BypConfig{Enable} eq 'HookBasedBypass_Disable') || (scalar(@{$$Ip{HookRef}}) == 0) )
            if ( (not($$BypConfig{IntEnable} || $$BypConfig{EtkEnable} || $$BypConfig{XcpEnable}) ) || (scalar(@{$$Ip{HookRef}}) == 0) )
            {
                $defines .= "\n#define rba_Byp_CodeGen_".$IpName."(InputValue) (InputValue)";
            }
            else
            {
                foreach my $HookName (@{$$Ip{HookRef}})
                {
                    my $Hook  = $$BypConfig{Hooks}{$HookName};
                    $defines .= AddCodeGenHook($Hook, $IpName, $$BypConfig{EnableHookByCalibrationLabel}, $$BypConfig{EtkEnable}, $$BypConfig{IntEnable}, $$BypConfig{XcpEnable});
                }
            }
        }
        else
        {
            $defines   .= "\n#define $IpName ";
            # Generate Bypass-Fct-call only, if internal/external Bypass is enabled except Ehooks standalone
            if ($$BypConfig{IntEnable} || $$BypConfig{EtkEnable} || $$BypConfig{XcpEnable})
            {
                foreach my $HookName (@{$$Ip{HookRef}})
                {
                     my $Hook = $$BypConfig{Hooks}{$HookName};
                     $defines.= AddClassicHook($Hook, $$BypConfig{EnableHookByCalibrationLabel}, $$BypConfig{EtkEnable}, $$BypConfig{IntEnable}, $$BypConfig{XcpEnable});
                }
            }
        }
        $defines .= "\n";
    }

    # make replacements
    $Text =~ s/<\/DEFINES\/>/$defines/gis;
    $Text =~ s/<\/NUM_HOOKS\/>/$NumHooks/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# AddCodeGenHook: Generate c-Code for Ascet generated hook
#
# Parameters:
# $_[0]: $Hook [IN]             --> Hook configuration
# $_[1]: $EnableBypLabel [IN]   --> dedicated Calibration label to enable this hook
# $_[2]: $EtkEnable [IN]        --> BypEtk is en/disabled
# $_[3]: $IntEnable [IN]        --> BypInt is en/disabled
#
# return: String containing the complete generated #define
#----------------------------------------------------------------------------------------------------------------------
sub AddCodeGenHook
{
    my ($Hook, $IpName, $EnableBypLabel, $EtkEnable, $IntEnable, $XcpEnable) = @_;

    my $defines = ''; # return value

    ##############################################
    # Generate inline function
    $defines   .= "\n";
    $defines   .= "\nstatic inline $$Hook{Datatype} rba_Byp_CodeGen_".$IpName."($$Hook{Datatype} InputValue);";
    $defines   .= "\nstatic inline $$Hook{Datatype} rba_Byp_CodeGen_".$IpName."($$Hook{Datatype} InputValue)";
    $defines   .= "\n{";
    $defines   .= "\n    $$Hook{Datatype} result = InputValue;";
    $defines   .= "\n";

    # Insert measurement in front of the bypass hook, if required.
    if (exists $$Hook{MpPre})
    {
        $defines .= "    $$Hook{MpPre} = result;\n";
    }

    # Is Hook activated by Calibration label?
    if ( $EnableBypLabel && ( defined ($$Hook{CalLableName})))
    {
        # generate: "if ( CalibrationLabel_T_Add_s8 == rba_BypDrv_EnableHook_e ) {"
        $defines .= "    if ( SchM_CData_rba_BypDrv_".$$Hook{CalLableName}."() == (uint8)rba_BypDrv_EnableHook_e )\n";
        $defines .= "    {\n";
    }


    # Make a check, that BypassFunction for Hooktype is defined
    # --> detect unallowed values.
    # Normally this check should be done by BCT depending on defined values in paramdef.
    if (not defined($Functions{$$Hook{Hooktype}}{Func}{$$Hook{Datatype}}) )
    {
        my $ErrorText = "Configuration of Hook: $$Hook{Hookname} is invalid.\nConfigured Hooktype: $$Hook{Hooktype}\nConfigured Datatype: $$Hook{Datatype}\nConfiguration was done in $$Hook{FileRef}";
        conf_process::Exit($ErrorText);
    }

    # Insert bypass_hook --> added code: result = (float32) rba_BypDrv_Addf32( (float32)result, 0u, 55u, &TestCD_Byp_CodeGen_T_Add_r32_Add_bypass, 41);
    $defines .= "    result = ($$Hook{Datatype}) $Functions{$$Hook{Hooktype}}{Func}{$$Hook{Datatype}}( ($Functions{$$Hook{Hooktype}}{InputParamType}{$$Hook{Datatype}})result";

    if ($$Hook{Hooktype} eq 'add')
    {
        $defines .= ", $$Hook{Min}, $$Hook{Max}";
    }

    if ($EtkEnable)
    {
        $defines .= ", SchM_CData_rba_BypEtk_".$$Hook{StructName}.'()';
    }

    if ($IntEnable || $XcpEnable)
    {
        $defines .= ", $$Hook{index}";
    }

    $defines .= ");\n";

    # Is Hook activated by Calibration label?
    if ( $EnableBypLabel && ( defined ($$Hook{CalLableName})))
    {
        # generate: "}"
        $defines .= "    }\n";
    }

    # Insert measurement behind the bypass hook, if required.
    if (exists $$Hook{MpPost})
    {
        $defines .= "    $$Hook{MpPost} = result;\n";
    }

    $defines   .= "\n";
    $defines   .= "\n    return result;";
    $defines   .= "\n}";

    return $defines;
}

#----------------------------------------------------------------------------------------------------------------------
# AddClassicHook: Generate c-Code for on conventional hook
#
# Parameters:
# $_[0]: $Hook [IN]             --> Hook configuration
# $_[1]: $EnableBypLabel [IN]   --> dedicated Calibration label to enable this hook
# $_[2]: $EtkEnable [IN]        --> BypEtk is en/disabled
# $_[3]: $IntEnable [IN]        --> BypInt is en/disabled
#
# return: String containing the complete generated #define
#----------------------------------------------------------------------------------------------------------------------
sub AddClassicHook
{
    my ($Hook, $EnableBypLabel, $EtkEnable, $IntEnable, $XcpEnable) = @_;

    my $defines = ''; # return value

    # Insert measurement in front of the bypass hook, if required.
    if (exists $$Hook{MpPre})
    {
        $defines .= "\\\n$$Hook{MpPre} = $$Hook{Hookvariable};";
    }

    # Is Hook activated by Calibration label?
    if ( $EnableBypLabel && ( defined ($$Hook{CalLableName})))
    {
        # generate: "if ( CalibrationLabel_T_Add_s8 == rba_BypDrv_EnableHook_e ) {"
        $defines .= "\\\nif ( SchM_CData_rba_BypDrv_".$$Hook{CalLableName}."() == (uint8)rba_BypDrv_EnableHook_e )";
        $defines .= "\\\n{";
    }

    # Make a check, that BypassFunction for Hooktype is defined
    # --> detect unallowed values.
    # Normally this check should be done by BCT depending on defined values in paramdef.
    if (not defined($Functions{$$Hook{Hooktype}}{Func}{$$Hook{Datatype}}) )
    {
        my $ErrorText = "Configuration of Hook: $$Hook{Hookname} is invalid.\nConfigured Hooktype: $$Hook{Hooktype}\nConfigured Datatype: $$Hook{Datatype}\nConfiguration was done in $$Hook{FileRef}";
        conf_process::Exit($ErrorText);
    }

    # Insert bypass_hook --> insert code: \n TestCD_Byp_N_Add_s8 = (sint8) rba_BypDrv_Adds8( (sint8) TestCD_Byp_N_Add_s8, -128, 127, &TestCD_Byp_N_Add_s8_bypass, 64);
    $defines .= "\\\n$$Hook{Hookvariable} = ($$Hook{Datatype}) $Functions{$$Hook{Hooktype}}{Func}{$$Hook{Datatype}}( ($Functions{$$Hook{Hooktype}}{InputParamType}{$$Hook{Datatype}}) $$Hook{Hookvariable}";

    if ($$Hook{Hooktype} eq 'add')
    {
        $defines .= ", $$Hook{Min}, $$Hook{Max}";
    }

    if ($EtkEnable)
    {
        $defines .= ", SchM_CData_rba_BypEtk_".$$Hook{StructName}.'()';
    }

    if ($IntEnable || $XcpEnable)
    {
        $defines .= ", $$Hook{index}";
    }

    $defines .= ");";

    # Is Hook activated by Calibration label?
    if ( $EnableBypLabel && ( defined ($$Hook{CalLableName})))
    {
        # generate: "}"
        $defines .= "\\\n}";
    }

    # Insert measurement behind the bypass hook, if required.
    if (exists $$Hook{MpPost})
    {
        $defines .= "\\\n$$Hook{MpPost} = $$Hook{Hookvariable};";
    }

    # Check configured dataytpe-size of hookvariable
    $defines .= "\\\n{";
    $defines .= "\\\n    /* Perform check, if size of $$Hook{Hookvariable} is configured correctly in \"$$Hook{FileRef}\":";
    $defines .= "\\\n       Compiler will break, if datatype-size of configuration does not match to real size of variable */";
    $defines .= "\\\n    uint32 rba_Byp_ThereIsABugInConfiguration[((sizeof($$Hook{Hookvariable})!= sizeof($$Hook{Datatype})) ? -1 : 1)];";
    $defines .= "\\\n    (void) rba_Byp_ThereIsABugInConfiguration; /* avoid compiler warning */";
    $defines .= "\\\n}";

    return $defines;
}


#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypInt_Cfg_rba_Byp_h: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypInt_Cfg_rba_Byp_h
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);
    my $ReplaceDefines    = '';

    if ($$BypConfig{IntEnable})
    {
        # generate replacement text for defines
        $ReplaceDefines = "#define RBA_BYPINT_NUMFUNC $$BypConfig{MaxNumFunc}uL";
    }

    # make replacements
    $Text =~ s/<\/RBA_BYPINT_DEFINES\/>/$ReplaceDefines/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypEtk_Cfg_CalPrms_c:
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated c file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypEtk_Cfg_CalPrms_c
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);

    # generate replacement text for defines
    my $MeasurementPriv = '';
    my $MeasurementPub = '';

    if ($$BypConfig{EtkEnable})
    {
        if ($$BypConfig{DistabVersion} != 17)
        {
            # Distab_v13

            # Loop over all Distab-Raster
            foreach my $RasterName (sort (keys %{$$BypConfig{ProcessedRaster}}))
            {
                $MeasurementPriv   .= "uint8 $$BypConfig{ProcessedRaster}{$RasterName}{ctStepDelay};\n";
            }
        }
    }

    # make replacements
    $Text =~ s/<\/MEASUREMENTS_PRIV\/>/$MeasurementPriv/gis;
    $Text =~ s/<\/MEASUREMENTS_PUB\/>/$MeasurementPub/gis;


    return $Text;
}


#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypEtk_Prv_CalPrms_Cfg_h:
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated c file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypEtk_Prv_Cfg_CalPrms_h
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);

    # generate replacement text for defines
    my $MeasurementPriv = '';

    if ($$BypConfig{EtkEnable})
    {
        if ($$BypConfig{DistabVersion} == 17)
        {
            # Distab_v17
        }
        else
        {
            # Distab_v13

            # Loop over all Distab-Raster
            foreach my $RasterName (sort (keys %{$$BypConfig{ProcessedRaster}}))
            {
                $MeasurementPriv .= "extern uint8 $$BypConfig{ProcessedRaster}{$RasterName}{ctStepDelay};\n";
            }
        }
    }

    # make replacements
    $Text =~ s/<\/MEASUREMENTS_PRIV\/>/$MeasurementPriv/gis;

    return $Text;
}



#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypEtk_Cfg_rba_Byp_h:
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated c file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypEtk_Cfg_rba_Byp_h
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);

    # generate replacement text for defines
    my $Defines   = '';
    my $Functions = '';

    if ($$BypConfig{EtkEnable})
    {

        if ($$BypConfig{DistabVersion} == 17)
        {
            # Distab_v17
        }
        else
        {
            # Distab_v13
            $Defines   .= "#define RBA_BYPETK_NUM_CHANNELS     $$BypConfig{NumRasters}uL\n";
            if ($$BypConfig{MaxLostRasterCal})
            {
                $Defines   .= "#define RBA_BYPETK_MAX_LOST_RASTER  SchM_CData_rba_BypDrv_rba_BypDrv_MaxLostRaster_C()\n";
            }
            else
            {
                $Defines   .= "#define RBA_BYPETK_MAX_LOST_RASTER  $$BypConfig{MaxLostRasterValue}uL\n";
            }
            $Defines   .= "\n\n";
            $Functions .= "extern uint32 rba_BypEtk_StateMachine(uint32 isIni_u32);\n";

            # Loop over all Distab-Raster
            foreach my $RasterName (sort (keys %{$$BypConfig{ProcessedRaster}}))
            {
                $Defines   .= "#define $$BypConfig{ProcessedRaster}{$RasterName}{BypIndex}{Name} $$BypConfig{ProcessedRaster}{$RasterName}{BypIndex}{Value}\n";
                $Functions .= "extern void $$BypConfig{ProcessedRaster}{$RasterName}{StimFunc}(void);\n";
                $Functions .= "extern void $$BypConfig{ProcessedRaster}{$RasterName}{StimProc}(void);\n";
                $Functions .= "extern void $$BypConfig{ProcessedRaster}{$RasterName}{MeasurementFunc}(void);\n";
                $Functions .= "extern void $$BypConfig{ProcessedRaster}{$RasterName}{MeasurementProc}(void);\n";
            }
        }
    }

    # make replacements
    $Text =~ s/<\/DEFINES\/>/$Defines/gis;
    $Text =~ s/<\/FUNCTIONS\/>/$Functions/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypEtk_Cfg_c:
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated c file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypEtk_Cfg_c
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);

    # generate replacement text for defines
    my $Functions = '';
    my $Statemachine = '';
    my $MeasurmentCalls = '';
    my $StimCalls = '';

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
                my $Raster = $$BypConfig{ProcessedRaster}{$RasterName};

                $StimCalls       .= "    $$Raster{StimFunc}();\n";
                $MeasurmentCalls .= "    $$Raster{MeasurementFunc}();\n";

                $Functions .= '/**'."\n";
                $Functions .= ' ***************************************************************************************************'."\n";
                $Functions .= " * $$Raster{MeasurementProc} - Measures $RasterName"."\n";
                $Functions .= ' *'."\n";
                $Functions .= " * This process calls the function $$Raster{MeasurementFunc}()"."\n";
                $Functions .= ' *'."\n";
                $Functions .= ' * \param   -'."\n";
                $Functions .= ' * \return  -'."\n";
                $Functions .= ' * \retval'."\n";
                $Functions .= ' ***************************************************************************************************'."\n";
                $Functions .= ' */'."\n";
                $Functions .= "void $$Raster{MeasurementProc}(void)"."\n";
                $Functions .= '{'."\n";
                $Functions .= "    $$Raster{MeasurementFunc}();"."\n";
                $Functions .= '    return;'."\n";
                $Functions .= '}'."\n";
                $Functions .= "\n";
                $Functions .= '/**'."\n";
                $Functions .= ' ***************************************************************************************************'."\n";
                $Functions .= " * $$Raster{MeasurementFunc} - Measures $RasterName"."\n";
                $Functions .= ' *'."\n";
                $Functions .= ' * This function copies the selected measurement data to the data exchange buffer (display table)'."\n";
                $Functions .= ' * The measured data is the input data for the bypass model.'."\n";
                $Functions .= ' *'."\n";
                $Functions .= ' * \param   -'."\n";
                $Functions .= ' * \return  -'."\n";
                $Functions .= ' * \retval'."\n";
                $Functions .= ' ***************************************************************************************************'."\n";
                $Functions .= ' */'."\n";
                $Functions .= "void $$Raster{MeasurementFunc}(void)"."\n";
                $Functions .= '{'."\n";
                $Functions .= '    if(rba_Etks_IsActive() != 0uL)'."\n";
                $Functions .= '    {'."\n";
                $Functions .= "        rba_Distab_WriteV13(&(rba_Distab_Info_cast[$$Raster{DistabIndex}]));"."\n";
                $Functions .= '    }'."\n";
                $Functions .= ''."\n";
                $Functions .= '    return;'."\n";
                $Functions .= '}'."\n";
                $Functions .= ''."\n";
                $Functions .= '/**'."\n";
                $Functions .= ' ***************************************************************************************************'."\n";
                $Functions .= " * $$Raster{StimProc} - Monitors $RasterName"."\n";
                $Functions .= ' *'."\n";
                $Functions .= " * This process calls the function $$Raster{StimFunc}()"."\n";
                $Functions .= ' *'."\n";
                $Functions .= ' * \param   -'."\n";
                $Functions .= ' * \return  -'."\n";
                $Functions .= ' * \retval'."\n";
                $Functions .= ' ***************************************************************************************************'."\n";
                $Functions .= ' */'."\n";
                $Functions .= "void $$Raster{StimProc}(void)"."\n";
                $Functions .= '{'."\n";
                $Functions .= "    $$Raster{StimFunc}();"."\n";
                $Functions .= '    return;'."\n";
                $Functions .= '}'."\n";
                $Functions .= ''."\n";
                $Functions .= '/**'."\n";
                $Functions .= ' ***************************************************************************************************'."\n";
                $Functions .= " * $$Raster{StimFunc} - Monitors $RasterName"."\n";
                $Functions .= ' *'."\n";
                $Functions .= ' * This function monitors the time synchronous bypass data. Monitoring means that the bypass is'."\n";
                $Functions .= ' * still active. The bypass is active if the communication with the external interface e.g. ASCET'."\n";
                $Functions .= ' * is working and not delayed.'."\n";
                $Functions .= ' *'."\n";
                $Functions .= ' * \param   -'."\n";
                $Functions .= ' * \return  -'."\n";
                $Functions .= ' * \retval'."\n";
                $Functions .= ' ***************************************************************************************************'."\n";
                $Functions .= ' */'."\n";
                $Functions .= "void $$Raster{StimFunc}(void)"."\n";
                $Functions .= '{'."\n";
                $Functions .= '    if(rba_Etks_IsActive() != 0uL)'."\n";
                $Functions .= '    {'."\n";

                $Functions .= ''."\n";
                $Functions .= '        /* rba_Distab_BypReadInfo_cast[RBA_DISTAB_RASTER_SEG1BYP].BypRead_pcun->ctPage_u8 must be read uncached, when data cache uis supported ! */'."\n";
                $Functions .= ''."\n";
                $Functions .= "        rba_BypEtk_Monitor ( &rba_BypEtk_State_st.rba_BypEtk_Monitor_ast[$$Raster{BypIndex}{Name}],"."\n";
                $Functions .= "                             rba_Distab_BypReadInfo_cast[$$Raster{DistabIndex}].BypRead_pcun->ctPage_u8,\n";
                $Functions .= "                             &$$Raster{ctStepDelay},"."\n";
                $Functions .= "                             ( 1uL<<$$Raster{BypIndex}{Value}uL )"."\n";
                $Functions .= '                           );'."\n";
                $Functions .= '    }'."\n";
                $Functions .= '    return;'."\n";
                $Functions .= '}'."\n";
                $Functions .= "\n";

                $Statemachine .= "                    /* Settings for $RasterName-Task                                                     */"."\n";
                $Statemachine .= "                    $$Raster{ctStepDelay}                         = 0;"."\n";
                $Statemachine .= "                    rba_BypEtk_State_st.rba_BypEtk_Monitor_ast[$$Raster{BypIndex}{Name}].ctLastStep_u8  = rba_Distab_BypReadInfo_cast[$$Raster{DistabIndex}].BypRead_pcun->ctPage_u8;"."\n";
                $Statemachine .= "                    if(SchM_CData_rba_BypEtk_".$$Raster{CalLabel}."() != 0uL)"."\n";
                $Statemachine .= '                    {'."\n";
                $Statemachine .= "                        /* Set Mask: some Stimuli on $RasterName channel expected                        */"."\n";
                $Statemachine .= "                        stMonitorExpected_u32 |= (1uL<<$$Raster{BypIndex}{Value}uL);"."\n";
                $Statemachine .= '                    }'."\n";
                $Statemachine .= ''."\n";
            }
        }
    }

    # make replacements
    $Text =~ s/<\/RBA_BYPETK_FUNCTIONS\/>/$Functions/gis;
    $Text =~ s/<\/RBA_BYPETK_STATEMACHINE\/>/$Statemachine/gis;
    $Text =~ s/<\/RBA_BYPETK_MEASUREMENTCALLS\/>/$MeasurmentCalls/gis;
    $Text =~ s/<\/RBA_BYPETK_STIMCALLS\/>/$StimCalls/gis;


    return $Text;
}


#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypXcp_Cfg_c:
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated c file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypXcp_Cfg_c
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);

    # generate LookUp table for XCP
    my $HookTable = '';
    my $ExternDeclaration = '';

    if ($$BypConfig{XcpEnable})
    {
        $HookTable .= "const uint32 rba_BypXcp_HookTable_cau32[RBA_BYPXCP_HOOKTABLE_ENTRIES] = \n";
        $HookTable .= "{\n";
        $HookTable .= "     (uint32)NULL_PTR, /* Start with 1 for first hook, because 0 means NoHook selected */\n";
        my %Var_h = %{$$BypConfig{Hooks}};
        foreach my $HookName (sort({($Var_h{$a}{index} <=> $Var_h{$b}{index})} keys(%Var_h)))
        {
            $HookTable .= "     (uint32)&$$BypConfig{Hooks}{$HookName}{Hookname},\n";

            ###################################################################################################
            # Add extern delaration of hooked variable to c-file, only if it is no internal generated variable
            ###################################################################################################
            my $addExternDeclaration = 1;

            # check, if MpPre is bypassed
            if (defined $$BypConfig{Hooks}{$HookName}{MpPre})
            {
                if ($$BypConfig{Hooks}{$HookName}{MpPre} eq $$BypConfig{Hooks}{$HookName}{Hookname})
                {
                    # variable is an internal generated measurement point --> No extern declaration needed
                    $addExternDeclaration = 0;
                }
            }

            # check, if MpPost is bypassed
            if (defined $$BypConfig{Hooks}{$HookName}{MpPost})
            {
                if ($$BypConfig{Hooks}{$HookName}{MpPost} eq $$BypConfig{Hooks}{$HookName}{Hookname})
                {
                    # variable is an internal generated measurement point --> No extern declaration needed
                    $addExternDeclaration = 0;
                }
            }

            # add extern delclaration if necessary
            if ($addExternDeclaration)
            {
                $ExternDeclaration .= "extern $$BypConfig{Hooks}{$HookName}{Datatype} $$BypConfig{Hooks}{$HookName}{Hookname};\n";
            }
        }

        if ($$BypConfig{Ehooks}{Enable})
        {
            for (my $ct = 0; $ct < rba_Byp_Services::AnyToInt($$BypConfig{Ehooks}{NumHooks}); $ct++)
            {
                $HookTable .= "     (uint32)NULL_PTR, /* reseverd for Ehooks */\n";
            }
        }
        $HookTable .= "};\n";
    }

    # make replacements
    $Text =~ s/<\/RBA_BYPXCP_HOOKTABLE\/>/$HookTable/gis;
    $Text =~ s/<\/RBA_BYPXCP_EXTERNDECLARATION\/>/$ExternDeclaration/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypEhooks_Cfg_c: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypEhooks_Cfg_c
{
    my ($TemplatePath_s, $EhooksConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);

    # generate replacement text
    my $PtaVectEntriesValues = '';
    my $Functions          = '';

    if ($$EhooksConfig{Enable})
    {
        # generate intialization values for the array rba_BypEhooks_PtaVectEntries_cpcau32
        for (my $ct=0; $ct<$$EhooksConfig{NumVectorsDSerap}; $ct++)
        {
            # all other entries are pointing to end of EHOOKS-dserap area
            $PtaVectEntriesValues .= "        __EHOOKS_DSERAP_END";

            # add ",\n" to string, if it is not the last line
            if ( $ct < ($$EhooksConfig{NumVectorsDSerap}-1) )
            {
                $PtaVectEntriesValues .= ",\n";
            }
        }

        #rba_BypEhooks_ProcessesList
        foreach my $Process_Name (sort @{$$EhooksConfig{ProcessList}})
        {
            $Functions .= '/**'."\n";
            $Functions .= ' ***************************************************************************************************'."\n";
            $Functions .= ' * '.$Process_Name.'() - rba_BypEhooks-Container'."\n";
            $Functions .= ' *'."\n";
            $Functions .= ' * Function is scheduled periodically'."\n";
            $Functions .= ' * If rba_BypEhooks has generated an internal bypass'."\n";
            $Functions .= ' * then the internal bypass-function is called inside this function'."\n";
            $Functions .= ' *'."\n";
            $Functions .= ' * \param   none'."\n";
            $Functions .= ' * \return  none'."\n";
            $Functions .= ' * \retval'."\n";
            $Functions .= ' ***************************************************************************************************'."\n";
            $Functions .= ' */'."\n";
            $Functions .= "void $Process_Name(void)\n";
            $Functions .= "{\n";
            $Functions .= '    asm volatile(" nop \n\\'."\n";
            $Functions .= '                   nop \n\\'."\n";
            $Functions .= '                   nop \n\\'."\n";
            $Functions .= '                   nop \n\\'."\n";
            $Functions .= '                 ");'."\n";
            $Functions .= "}\n";
            $Functions .= "\n";
        }
    }

    # make replacements
    $Text =~ s/<\/RBA_BYPEHOOKS_PTA_VECT_ENTRIES_VALUES\/>/$PtaVectEntriesValues/gis;
    $Text =~ s/<\/RBA_BYPEHOOKS_FUNCTION\/>/$Functions/gis;

    return $Text;
}


#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypEhooks_Prv_Cfg_h: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypEhooks_Prv_Cfg_h
{
    my ($TemplatePath_s, $EhooksConfig ) = @_;

    # get Templatefile
    my $Text              = rba_Byp_Services::GetTextFile($TemplatePath_s);


    my $Prototypes = '';
    my $Defines    = '';
    if ($$EhooksConfig{Enable})
    {
        $Defines  .= "#define RBA_BYPEHOOKS_NUM_DSERAP_VECTORS $$EhooksConfig{NumVectorsDSerap}uL /* Calibration data added by EHOOKS can be splitted in ".$$EhooksConfig{NumVectorsDSerap}." dSerap-Structures */\n";

        #rba_BypEhooks_ProcessesList
        foreach my $Process_Name (sort @{$$EhooksConfig{ProcessList}})
        {
           $Prototypes .= "extern void $Process_Name(void);\n";
        }
    }

    # make replacements
    $Text =~ s/<\/RBA_BYPEHOOKS_DEFINES\/>/$Defines/gis;
    $Text =~ s/<\/RBA_BYPEHOOKS_PROTOTYPES\/>/$Prototypes/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_BypEhooks_Export_xml: Generates the pre-compile time export file which is used for EHOOKS-Prep-Tool
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated Export-file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypEhooks_Export_xml
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    ##################################################
    # General-Export
    ##################################################
    my $GeneralExport = '';

    my $BypEnable;
    if ($$BypConfig{Enable} ne 'HookBasedBypass_Disable')
    {
        $BypEnable = 1;
    }
    else
    {
        $BypEnable = 0;
    }

    $GeneralExport .= "        <!-- Version of Export-Format. -->\n";
    $GeneralExport .= "        <RBA_BYP_EXPORT_VERSION>1.1.0</RBA_BYP_EXPORT_VERSION>\n";
    $GeneralExport .= "        <!-- Byp (at least one the interfaces ETK, Internal, Xcp, Ehooks,...) is generally enabled. Possible Values: 0,1 -->\n";
    $GeneralExport .= "        <RBA_BYP_ENABLE>$BypEnable</RBA_BYP_ENABLE>\n";
    $GeneralExport .= "        <!-- absolute number of conventional hooks. Possible Values: <number> -->\n";
    $GeneralExport .= "        <RBA_BYP_NUM_CONVENTIONAL_HOOKS>$$BypConfig{NumHooks}</RBA_BYP_NUM_CONVENTIONAL_HOOKS>\n";
    $GeneralExport .= "        <!-- absolute number of all hooks (conventional hooks + hooks prepared for EHOOKS. Possible Values: <number>-->\n";
    $GeneralExport .= "        <RBA_BYP_NUM_ALL_HOOKS>".($$BypConfig{NumHooks}+$$BypConfig{Ehooks}{NumHooks})."</RBA_BYP_NUM_ALL_HOOKS>";

    ##################################################
    # ETK-Export
    ##################################################
    my $EtkExport = '';

    $EtkExport .= "            <!-- Byp via ETK is enabled. Possible values: 0,1 -->\n";
    $EtkExport .= "            <RBA_BYP_ETK_ENABLE>$$BypConfig{EtkEnable}</RBA_BYP_ETK_ENABLE>\n";
    $EtkExport .= "            <!-- Distab version used by BypEtk. Possible values: 13,17 -->\n";
    $EtkExport .= "            <RBA_BYP_ETK_DISTAB_VERSION>$$BypConfig{DistabVersion}</RBA_BYP_ETK_DISTAB_VERSION>";

    ##################################################
    # Ehooks-Export
    ##################################################
    my $EhooksExport = '';

    $EhooksExport .= "            <!-- EHOOKS is prepared. Possible values: 0,1 -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_ENABLE>$$BypConfig{Ehooks}{Enable}</RBA_BYP_EHOOKS_ENABLE>\n";
    $EhooksExport .= "            <!-- size of reserved dataset for dserap-data, which in added by EHOOKS. Possible Values: <number>, MAX -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_RESERVED_DSERAP>$$BypConfig{Ehooks}{dSerap}</RBA_BYP_EHOOKS_RESERVED_DSERAP>\n";
    $EhooksExport .= "            <!-- name of array containing all dSerap-vectors for EHOOKS. Possible Values: string -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_NAME_DSERAP_VECTOR_TABLE_ARRAY>rba_BypEhooks_PtaVectEntries_cpcau32</RBA_BYP_EHOOKS_NAME_DSERAP_VECTOR_TABLE_ARRAY>\n";
    $EhooksExport .= "            <!-- number of dSerap-vectors for EHOOKS in Dserap-Vector table. Possible Values: <number> -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_RESERVED_NUM_DSERAP_VECTORS>$$BypConfig{Ehooks}{NumVectorsDSerap}</RBA_BYP_EHOOKS_RESERVED_NUM_DSERAP_VECTORS>\n";
    $EhooksExport .= "            <!-- number of hooks reserved for EHOOKS. Possible Values: <number> -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_RESERVED_HOOKS>$$BypConfig{Ehooks}{NumHooks}</RBA_BYP_EHOOKS_RESERVED_HOOKS>\n";
    $EhooksExport .= "            <!-- number of ServicePoints reserved for EHOOKS. Possible Values: <number> -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_RESERVED_SERVICEPOINTS>$$BypConfig{Ehooks}{NumServicePoints}</RBA_BYP_EHOOKS_RESERVED_SERVICEPOINTS>\n";
    $EhooksExport .= "            <!-- name of Array in NVRAM which is reserved for Ehooks. Possible Values: String. -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_RESERVED_NVRAM_NAME>rba_BypEhooks_NvRamReserved_au32</RBA_BYP_EHOOKS_RESERVED_NVRAM_NAME>\n";
    $EhooksExport .= "            <!-- name of function which can be used for RAM-initialization by Ehooks. Possible Values: String. -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_RAM_INIT_NAME>rba_BypEhooks_InitRam</RBA_BYP_EHOOKS_RAM_INIT_NAME>\n";
    $EhooksExport .= "            <!-- name of Array XcpLookTable where adresses of added hooks must be inserted. Possible Values: String. -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_XCP_NAME_LOOKUP_TABLE>rba_BypXcp_HookTable_cau32</RBA_BYP_EHOOKS_XCP_NAME_LOOKUP_TABLE>\n";
    $EhooksExport .= "            <!-- first index in Array XcpLookTable where adresses of added hooks must be inserted. Possible Values: <number> -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_XCP_IDX_START_LOOKUP_TABLE>".($$BypConfig{NumHooks}+1)."</RBA_BYP_EHOOKS_XCP_IDX_START_LOOKUP_TABLE>\n";
    $EhooksExport .= "            <!-- last index in Array XcpLookTable where adresses of added hooks must be inserted. Possible Values: <number> -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_XCP_IDX_END_LOOKUP_TABLE>".($$BypConfig{NumHooks}+$$BypConfig{Ehooks}{NumHooks})."</RBA_BYP_EHOOKS_XCP_IDX_END_LOOKUP_TABLE>\n";
    $EhooksExport .= "            <!-- list of all dummy process used by EHOOKS. -->\n";
    $EhooksExport .= "            <RBA_BYP_EHOOKS_PROCESSLIST>\n";
    $EhooksExport .= "                <!-- dummy process used by EHOOKS. Possible Values: <ProcessName> -->\n";
    # is at least on Ehooks-dummy-process configured ?
    if (defined (@{$$BypConfig{Ehooks}{ProcessList}}))
    {
        foreach my $ProcessListName(sort @{$$BypConfig{Ehooks}{ProcessList}})
        {
            $EhooksExport .= "                <RBA_BYP_EHOOKS_PROCESSLIST_PROCESS>$ProcessListName</RBA_BYP_EHOOKS_PROCESSLIST_PROCESS>\n";
        }
    }
    $EhooksExport .= "            </RBA_BYP_EHOOKS_PROCESSLIST>";

    ##################################################
    # Int-Export
    ##################################################
    my $IntExport = '';

    $IntExport .= "            <!-- Byp via Internal bypass is enabled. Possible values: 0,1 -->\n";
    $IntExport .= "            <RBA_BYP_INT_ENABLE>$$BypConfig{IntEnable}</RBA_BYP_INT_ENABLE>";

    ##################################################
    # Xcp-Export
    ##################################################
    my $XcpExport = '';

    $XcpExport .= "            <!-- Byp via Xcp is enabled. Possible values: 0,1 -->\n";
    $XcpExport .= "            <RBA_BYP_XCP_ENABLE>$$BypConfig{XcpEnable}</RBA_BYP_XCP_ENABLE>\n";
    $XcpExport .= "            <!-- BYP via XcpOnCan is enabled. Possible values: 0,1 -->\n";
    $XcpExport .= "            <RBA_BYP_XCP_ONCAN_ENABLE>0</RBA_BYP_XCP_ONCAN_ENABLE>\n";
    $XcpExport .= "            <!-- BYP via XcpOnVx1000 is enabled. Possible values: 0,1 -->\n";
    $XcpExport .= "            <RBA_BYP_XCP_ONVX1000_ENABLE>$$BypConfig{VX1000Enable}</RBA_BYP_XCP_ONVX1000_ENABLE>";


    ###################################################
    # get Templatefile
    ###################################################
    my $Export_s              = rba_Byp_Services::GetTextFile($TemplatePath_s); # return value

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $Export_s =~ s/<\/RBA_BYP_GENERAL_EXPORT\/>/$GeneralExport/g;
    $Export_s =~ s/<\/RBA_BYP_ETK_EXPORT\/>/$EtkExport/g;
    $Export_s =~ s/<\/RBA_BYP_EHOOKS_EXPORT\/>/$EhooksExport/g;
    $Export_s =~ s/<\/RBA_BYP_INT_EXPORT\/>/$IntExport/g;
    $Export_s =~ s/<\/RBA_BYP_XCP_EXPORT\/>/$XcpExport/g;

    return $Export_s;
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
    my ($TemplatePath_s, $BypConfig ) = @_;

    # get Templatefile
    my $Export_s              = rba_Byp_Services::GetTextFile($TemplatePath_s); # return value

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
    my ($TemplatePath_s, $BypConfig ) = @_;

    my $MpPoints                = ''; # infomration about all configured Raster
    my $IpList                  = ''; # summary information of report file
    my $SelectedButNotFound     = ''; # summary information of report file
    my $RequiredProc            = ''; # summary information of report file
    my $GeneralConfiguration    = ''; # summary about general settings
    my $Errors_Warnings         = ''; # Summary about all errors and warnings

    # check if Bypass is enabled
    if ($$BypConfig{Enable} ne 'HookBasedBypass_Disable')
    {
        foreach my $ProcName (@{$$BypConfig{ProcRequire}})
        {
            $RequiredProc .= "$ProcName\n";
        }

        $GeneralConfiguration .= "rba_BypEnable  : $$BypConfig{Enable}\n";
        $GeneralConfiguration .= "DevErrorDetect : $$BypConfig{DevErrorDetect}\n";
        $GeneralConfiguration .= "\n";

        $GeneralConfiguration .= "\n#######################\n";
        $GeneralConfiguration .= "# Hook Based Bypass:\n";
        $GeneralConfiguration .= "#######################\n";
        $GeneralConfiguration .= "MaxLostRasterValue                                            : $$BypConfig{MaxLostRasterValue}\n";
        $GeneralConfiguration .= "MaxLostRasterValue can be changed by calibration label        : $$BypConfig{MaxLostRasterCal}\n";
        $GeneralConfiguration .= "Calibration labels generated to en/disable hooks individually : $$BypConfig{EnableHookByCalibrationLabel}\n";

        $GeneralConfiguration .= "\n#######################\n";
        $GeneralConfiguration .= "# Hook Based Bypass via Etk:\n";
        $GeneralConfiguration .= "#######################\n";
        $GeneralConfiguration .= "EtkEnable      : $$BypConfig{EtkEnable}\n";
        $GeneralConfiguration .= "DistabVersion  : $$BypConfig{DistabVersion}\n";

        if ($$BypConfig{EtkEnable})
        {
            $GeneralConfiguration .= "Configured Bypass-Raster (pushed by rba_Distab_EcuCValues.arxml)\n";

            # show rasters in both cases: distab13 and distab17
            foreach my $RasterName (sort @{$$BypConfig{DistabRasters}})
            {
                $GeneralConfiguration .= "    - $RasterName;\n";
            }
        }

        $GeneralConfiguration .= "\n#######################\n";
        $GeneralConfiguration .= "# Preparation for Ehooks Bypass:\n";
        $GeneralConfiguration .= "#######################\n";
        $GeneralConfiguration .= "EHooks-Enable  : $$BypConfig{Ehooks}{Enable}\n";
        if ($$BypConfig{Ehooks}{Enable})
        {
            $GeneralConfiguration .= "Reserved dSerap           : $$BypConfig{Ehooks}{dSerap}\n";
            $GeneralConfiguration .= "Minimum reserved hooks    : ".(rba_Byp_Services::AnyToInt($$BypConfig{Ehooks}{NumHooks}) )."\n";

            $GeneralConfiguration .= "Reserved NumServicePoints : ".(rba_Byp_Services::AnyToInt($$BypConfig{Ehooks}{NumServicePoints}) )."\n";
            $GeneralConfiguration .= "\ngenerated processes as placeholder for Ehooks:\n";
            foreach my $ProcName (sort @{$$BypConfig{Ehooks}{ProcessList}})
            {
                $GeneralConfiguration .= "    - $ProcName\n";
            }
        }

        $GeneralConfiguration .= "\n#######################\n";
        $GeneralConfiguration .= "# Internal Bypass:\n";
        $GeneralConfiguration .= "#######################\n";
        $GeneralConfiguration .= "IntEnable  : $$BypConfig{IntEnable}\n";
        $GeneralConfiguration .= "MaxNumFunc : $$BypConfig{MaxNumFunc}\n";


        $GeneralConfiguration .= "\n#######################\n";
        $GeneralConfiguration .= "# XCP Bypass:\n";
        $GeneralConfiguration .= "#######################\n";
        $GeneralConfiguration .= "XcpEnable    : $$BypConfig{XcpEnable}\n";
        $GeneralConfiguration .= "VX1000Enable : $$BypConfig{VX1000Enable}\n";

        if ($$BypConfig{IntEnable} || $$BypConfig{EtkEnable} || $$BypConfig{XcpEnable})
        {
            foreach my $IpName (sort(keys %{$$BypConfig{Ips}}))
            {
                my $Ip      = $$BypConfig{Ips}{$IpName};

                $IpList .= "----------------------------------------------------------------------------------------------------\n";
                $IpList .= "$IpName\n";
                foreach my $HookName (@{$$Ip{HookRef}})
                {
                    if (   ($$BypConfig{Enable} eq 'HookBasedBypass_Enable') ||
                         ( ($$BypConfig{Enable} eq 'HookBasedBypass_List') && (exists($$BypConfig{HookList}{$HookName})) )
                       )
                    {
                        my $Hook = $$BypConfig{$HookName};
                        $IpList .= "    Hook : $HookName\n";

                        if (defined ($$Hook{CalLableName}))
                        {
                            $IpList .= "      CalLable : $$Hook{CalLableName}\n";
                        }
                        if (exists $$Hook{MpPre})
                        {
                            $IpList .= "      MpPre : $$Hook{MpPre}\n";
                        }
                        if (exists $$Hook{MpPost})
                        {
                            $IpList .= "      MpPost : $$Hook{MpPost}\n";
                        }
                    }
                }
            }
        }

        if ($$BypConfig{Enable} eq 'HookBasedBypass_List')
        {
            foreach my $SelectedHook (sort (keys %{$$BypConfig{HookList}}))
            {
                if (not (exists $$BypConfig{Hooks}{$SelectedHook}) )
                {
                    $SelectedButNotFound .= "$SelectedHook\n";
                }
            }
        }
    }
    else
    {
        # Distab is disabled -> generate default-export-file
        $GeneralConfiguration .= "Bypass (rba_Byp) is disabled\n";
    }

    ###################################################
    # Summary of Errors and Warnings
    ###################################################

    # print all Errors to report file
    if ( $$BypConfig{Errors}{NumErrors} > 0 )
    {
        $Errors_Warnings .= "List of Errors:\n";
        foreach my $line (@{$$BypConfig{Errors}{Messages}})
        {
            $Errors_Warnings .= $line . "\n";
        }
    }

    # print all Warnings to report file
    if ( $$BypConfig{Warnings}{NumWarnings} > 0 )
    {
        $Errors_Warnings .= "List of Warnings:\n";
        foreach my $line (@{$$BypConfig{Warnings}{Messages}})
        {
            $Errors_Warnings .= $line . "\n";
        }
    }

    # print number of warnings and errors to report file
    $Errors_Warnings .= "\nCORE-W-SUM: $$BypConfig{Warnings}{NumWarnings}";
    $Errors_Warnings .= "\nCORE-E-SUM: $$BypConfig{Errors}{NumErrors}";

    ###################################################
    # get Templatefile
    ###################################################
    my $Report_s              = rba_Byp_Services::GetTextFile($TemplatePath_s); # return value

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $Report_s =~ s/<\/GENERAL_CONFIGURATION\/>/$GeneralConfiguration/g;
    $Report_s =~ s/<\/REQUIRED_PROC\/>/$RequiredProc/g;
    $Report_s =~ s/<\/IP\/>/$IpList/g;
    $Report_s =~ s/<\/SELECTED_BUT_NOT_FOUND\/>/$SelectedButNotFound/g;
    $Report_s =~ s/<\/SUMMARY_WARNINGS_ERRORS\/>/$Errors_Warnings/g;

    return $Report_s;
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateHookReport: Generates a report-file with all hooks information
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated report-file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHookReport
{
    my ($BypConfig ) = @_;

    my $HookReport = ''; # infomration about all configured Raster

    if ($$BypConfig{IntEnable} || $$BypConfig{EtkEnable} || $$BypConfig{XcpEnable})
    {
        foreach my $HookKey (sort(keys %{$$BypConfig{Hooks}}))
        {

            my $Hook = $$BypConfig{Hooks}{$HookKey};

            $HookReport.= "Hook: $$Hook{Hookname}\n";

            if ($$Hook{CodeGen})
            {
                $HookReport.= " written to 'result'\n";
            }
            else
            {
                $HookReport.= " written to '$$Hook{Hookvariable}'\n";
            }


            if ($$Hook{Hooktype} eq 'replace')
            {
                $HookReport.= " Hook Type: Substitute\n";
            }
            else
            {
                $HookReport.= " Hook Type: Addition\n";
            }

            if ($$Hook{CodeGen})
            {
                $HookReport.= " written in Function: 'rba_Byp_CodeGen_$$Hook{IpName}'\n";
            }

            if (exists $$Hook{MpPre})
            {
                $HookReport.= " MeasurementPoint before: '$$Hook{MpPre}'\n";
            }

            if (exists $$Hook{MpPost})
            {
                $HookReport.= " MeasurementPoint after: '$$Hook{MpPost}'\n";
            }

            $HookReport.="\n";
        }
    }

    return $HookReport;
}

sub GenerateMeasurementEntryForA2l
{
    my ($Hook, $MeasurementName) = @_;

    my $Entry = ''; #return value

    my %Types =
    (
        float32 => { Type => 'FLOAT32_IEEE', Max =>'100000000.',    Min =>'-100000000.'},
        uint32 =>  { Type => 'ULONG',        Max =>'4294967295.00', Min =>'0.00'},
        sint32 =>  { Type => 'SLONG',        Max =>'2147483647.00', Min =>'-2147483648.00'},
        uint16 =>  { Type => 'UWORD',        Max =>'65535.00',      Min =>'0.00'},
        sint16 =>  { Type => 'SWORD',        Max =>'32767.00',      Min =>'-32768.0'},
        uint8 =>   { Type => 'UBYTE',        Max =>'255.0',         Min =>'0.00'},
        sint8 =>   { Type => 'SBYTE',        Max =>'127.0',         Min =>'-128.0'},
    );

    $Entry .= "  /begin MEASUREMENT\n";
    $Entry .= "  \n";
    $Entry .= "      $MeasurementName\n";
    $Entry .= '      "Automatic generated Measurement for Bypass-Hook"'."\n";
    $Entry .= "      $Types{$$Hook{Datatype}}{Type}\n";
    $Entry .= "      $$Hook{CompuMethod}\n";
    $Entry .= "      1\n";
    $Entry .= "      100\n";
    $Entry .= "      $Types{$$Hook{Datatype}}{Min}\n";
    $Entry .= "      $Types{$$Hook{Datatype}}{Max}\n";
    $Entry .= "      FORMAT \"%5.1\"\n";
    $Entry .= "  \n";
    $Entry .= '      ECU_ADDRESS InsertAddress_of_'.$MeasurementName."\n";
    $Entry .= "  \n";
    $Entry .= "  /end MEASUREMENT\n";
    $Entry .= "  \n";


    return $Entry ;
}



#----------------------------------------------------------------------------------------------------------------------
# GenerateA2lSnipplet: Generates the A2l-Snipplet-file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated report-file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateA2lSnipplet
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    # Characteristics
    my $BypDrvCharacteristic = '';
    my $BypEtkCharacteristic = '';
    my $BypIntCharacteristic = '';
    my $BypXcpCharacteristic = '';

    # Measurements
    my $BypDrvMeasurement = '';
    my $BypEtkMeasurement = '';
    my $BypIntMeasurement = '';
    my $BypXcpMeasurement = '';

    # CompuMethods
    my $BypDrvCompuMethod = '';
    my $BypEtkCompuMethod = '';
    my $BypIntCompuMethod = '';
    my $BypXcpCompuMethod = '';

    #Snipplets
    my $BypEtkSnipplet    = '';


    # check if Bypass is enabled
    if ($$BypConfig{Enable} ne 'HookBasedBypass_Disable')
    {

        foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
        {
            my $Hook      = $$BypConfig{Hooks}{$Hookname};

            if (exists $$Hook{MpPre})
            {
                $BypDrvMeasurement .= GenerateMeasurementEntryForA2l($Hook, $$Hook{MpPre});
            }

            if (exists $$Hook{MpPost})
            {
                $BypDrvMeasurement .= GenerateMeasurementEntryForA2l($Hook, $$Hook{MpPost});
            }

        }


        ################################
        # EtkEnable                    #
        ################################
        if ($$BypConfig{EtkEnable} == 1)
        {
            my $VectorName    = '';
            my $ChannelName   = '';
            if ($$BypConfig{DistabVersion} != 17)
            {
                # Distab_v13
                $VectorName    = 'Vector_u8';
                $ChannelName   = 'Channel_u8';
            }
            else
            {
                # Distab 17
                $VectorName    = 'Vector_u16';
                $ChannelName   = 'Channel_u16';
            }


            foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
            {
                my $Hook      = $$BypConfig{Hooks}{$Hookname};

                $BypEtkSnipplet .= '/*  The following entry must be inserted manually to MEASUREMENT '.$$Hook{Hookname}.':'."\n";
                $BypEtkSnipplet .= '/begin IF_DATA ASAP1B_Bypass'."\n";
                $BypEtkSnipplet .= '    /begin KP_BLOB'."\n";

                $BypEtkSnipplet .= '        BUFFER_OFFSET    "'.$$Hook{StructName}.'.'.$VectorName.'"'."\n";
                $BypEtkSnipplet .= '        SOURCE_ID        "'.$$Hook{StructName}.'.'.$ChannelName.'"'."\n";
                $BypEtkSnipplet .= '    /end KP_BLOB'."\n";
                $BypEtkSnipplet .= '/end IF_DATA'."\n";
                $BypEtkSnipplet .= '*/'."\n";
                $BypEtkSnipplet .= "\n";

            }
        }

        ################################
        # IntEnable                    #
        ################################
        if ($$BypConfig{IntEnable} == 1)
        {

            $BypIntCharacteristic .= "\n";
            $BypIntCharacteristic .= '/begin CHARACTERISTIC'."\n";
            $BypIntCharacteristic .= '    '."\n";
            $BypIntCharacteristic .= '    rba_BypInt_Hook_KWB'."\n";
            $BypIntCharacteristic .= '    "Select Hook, that shall be bypassed"'."\n";
            $BypIntCharacteristic .= '    VAL_BLK'."\n";
            $BypIntCharacteristic .= '    InsertAddress_of_rba_BypInt_Hook_KWB'."\n";
            $BypIntCharacteristic .= '    ValA_Wu16'."\n";
            $BypIntCharacteristic .= '    65535.00'."\n";
            $BypIntCharacteristic .= '    rba_BypInt_SelectHook'."\n";
            $BypIntCharacteristic .= '    0.00'."\n";
            $BypIntCharacteristic .= '    65535.00'."\n";
            $BypIntCharacteristic .= '    '."\n";
            $BypIntCharacteristic .= '    FORMAT "%8.2"'."\n";
            $BypIntCharacteristic .= '    '."\n";
            $BypIntCharacteristic .= '    NUMBER '.$$BypConfig{MaxNumFunc}."\n";
            $BypIntCharacteristic .= '    '."\n";
            $BypIntCharacteristic .= '/end CHARACTERISTIC'."\n";
            $BypIntCharacteristic .= "\n";
            $BypIntCharacteristic .= "\n";
            $BypIntCharacteristic .= '/begin CHARACTERISTIC'."\n";
            $BypIntCharacteristic .= '    '."\n";
            $BypIntCharacteristic .= '    rba_BypInt_adFunc_KWB'."\n";
            $BypIntCharacteristic .= '    "Address of function that shall be called by internal bypass"'."\n";
            $BypIntCharacteristic .= '    VAL_BLK'."\n";
            $BypIntCharacteristic .= '    InsertAddress_of_rba_BypInt_adFunc_KWB'."\n";
            $BypIntCharacteristic .= '    ValA_Wu32'."\n";
            $BypIntCharacteristic .= '    4294967295.00'."\n";
            $BypIntCharacteristic .= '    OneToOne'."\n";
            $BypIntCharacteristic .= '    0.00'."\n";
            $BypIntCharacteristic .= '    4294967295.00'."\n";
            $BypIntCharacteristic .= '    '."\n";
            $BypIntCharacteristic .= '    FORMAT "%8.2"'."\n";
            $BypIntCharacteristic .= '    '."\n";
            $BypIntCharacteristic .= '    NUMBER '.$$BypConfig{MaxNumFunc}."\n";
            $BypIntCharacteristic .= '    '."\n";
            $BypIntCharacteristic .= '/end CHARACTERISTIC'."\n";
            $BypIntCharacteristic .= "\n";
            $BypIntCharacteristic .= "\n";


            $BypIntCompuMethod    .= '/begin COMPU_METHOD'."\n";
            $BypIntCompuMethod    .= '    rba_BypInt_SelectHook'."\n";
            $BypIntCompuMethod    .= '    ""'."\n";
            $BypIntCompuMethod    .= '    TAB_VERB'."\n";
            $BypIntCompuMethod    .= '    "%6.3"'."\n";
            $BypIntCompuMethod    .= '    ""'."\n";
            $BypIntCompuMethod    .= '    COMPU_TAB_REF rba_BypInt_SelectHook'."\n";
            $BypIntCompuMethod    .= '    '."\n";
            $BypIntCompuMethod    .= '/end COMPU_METHOD'."\n";
            $BypIntCompuMethod    .= "\n";
            $BypIntCompuMethod    .= "\n";
            $BypIntCompuMethod    .= '/begin COMPU_VTAB'."\n";
            $BypIntCompuMethod    .= ''."\n";
            $BypIntCompuMethod    .= '    rba_BypInt_SelectHook'."\n";
            $BypIntCompuMethod    .= '    ""'."\n";
            $BypIntCompuMethod    .= '    TAB_VERB'."\n";
            $BypIntCompuMethod    .= '    '.($$BypConfig{NumHooks}+1)."\n";
            $BypIntCompuMethod    .= '    0 "Disable"'."\n";

            foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
            {
                my $Hook      = $$BypConfig{Hooks}{$Hookname};

                $BypIntCompuMethod    .= '    '.$$Hook{index}.' "'.$$Hook{Hookname}."\"\n";
            }

            $BypIntCompuMethod    .= '    '."\n";
            $BypIntCompuMethod    .= '    DEFAULT_VALUE "0"'."\n";
            $BypIntCompuMethod    .= '    '."\n";
            $BypIntCompuMethod    .= '/end COMPU_VTAB'."\n";
            $BypIntCompuMethod    .= "\n";
            $BypIntCompuMethod    .= "\n";
        }
    }

    ###################################################
    # get Templatefile
    ###################################################
    my $A2l = rba_Byp_Services::GetTextFile($TemplatePath_s); # return value

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $A2l =~ s/\/\*RBA_BYPDRV_CHARACTERISTIC\*\//$BypDrvCharacteristic/g;
    $A2l =~ s/\/\*RBA_BYPETK_CHARACTERISTIC\*\//$BypEtkCharacteristic/g;
    $A2l =~ s/\/\*RBA_BYPINT_CHARACTERISTIC\*\//$BypIntCharacteristic/g;
    $A2l =~ s/\/\*RBA_BYPXCP_CHARACTERISTIC\*\//$BypXcpCharacteristic/g;

    $A2l =~ s/\/\*RBA_BYPDRV_MEASUREMENT\*\//$BypDrvMeasurement/g;
    $A2l =~ s/\/\*RBA_BYPETK_MEASUREMENT\*\//$BypEtkMeasurement/g;
    $A2l =~ s/\/\*RBA_BYPINT_MEASUREMENT\*\//$BypIntMeasurement/g;
    $A2l =~ s/\/\*RBA_BYPXCP_MEASUREMENT\*\//$BypXcpMeasurement/g;

    $A2l =~ s/\/\*RBA_BYPDRV_COMPUMETHOD\*\//$BypDrvCompuMethod/g;
    $A2l =~ s/\/\*RBA_BYPETK_COMPUMETHOD\*\//$BypEtkCompuMethod/g;
    $A2l =~ s/\/\*RBA_BYPINT_COMPUMETHOD\*\//$BypIntCompuMethod/g;
    $A2l =~ s/\/\*RBA_BYPXCP_COMPUMETHOD\*\//$BypXcpCompuMethod/g;

    $A2l =~ s/\/\*RBA_BYPETK_SNIPPLET\*\//$BypEtkSnipplet/g;


    return $A2l;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateMCSupport: Generates the pre-compile time McSupport file which is used for A2L-generation
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated McSupport-file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_BypDrv_Cfg_MCSupport_arxml
{
    my ($TemplatePath_s, $BypConfig ) = @_;

    my $A2lgen = '';

    # get Templatefile
    my $MCSupport_s              = rba_Byp_Services::GetTextFile($TemplatePath_s); # return value

    if ($$BypConfig{EtkEnable})
    {
        my $VectorName    = '';
        my $ChannelName   = '';
        if ($$BypConfig{DistabVersion} != 17)
        {
            # Distab_v13
            $VectorName    = 'Vector_u8';
            $ChannelName   = 'Channel_u8';
        }
        else
        {
            # Distab 17
            $VectorName    = 'Vector_u16';
            $ChannelName   = 'Channel_u16';
        }

        foreach my $Hookname (sort(keys %{$$BypConfig{Hooks}}))
        {
            my $Hook      = $$BypConfig{Hooks}{$Hookname};
            $A2lgen .= "<MC-DATA-INSTANCE>\n";
            $A2lgen .= "  <SHORT-NAME>".$$Hook{Hookname}."</SHORT-NAME>\n";
            $A2lgen .= "  <ADMIN-DATA><SDGS><SDG GID=\"IF_DATA_BLOCKS\"><SD GID=\"BYPASS_IF_DATA\">\n";
            $A2lgen .= '    /begin IF_DATA ASAP1B_Bypass'."\n";
            $A2lgen .= '       /begin KP_BLOB'."\n";
            $A2lgen .= '          BUFFER_OFFSET    "'.$$Hook{StructName}.'.'.$VectorName.'"'."\n";
            $A2lgen .= '          SOURCE_ID        "'.$$Hook{StructName}.'.'.$ChannelName.'"'."\n";
            $A2lgen .= '       /end KP_BLOB'."\n";
            $A2lgen .= '    /end IF_DATA'."\n";
            $A2lgen .= "  </SD></SDG></SDGS></ADMIN-DATA>\n";
            $A2lgen .= "</MC-DATA-INSTANCE>\n";
        }
    }

    $MCSupport_s =~ s/<\/CFGEXP_RBA_BYP_A2lGEN\/>/$A2lgen/g;

    return $MCSupport_s;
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
