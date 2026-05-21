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

package rba_Svbb_Generate;
use strict;
use warnings;

use Clone qw(clone);
use conf_process;

require Exporter;
our @ISA = qw(Exporter);

# These functions are exported:
our @EXPORT_OK = qw(
    GenerateExport
    GenerateReport
    GenerateA2lSnipplet
    Generate_rba_Svbb_ProcLst
    Generate_rba_Svbb_Cfg_h
    Generate_rba_Svbb_Cfg_c
    Generate_rba_Svbb_rba_Svbb_Cfg_h
    Generate_rba_SvbbEhooks_Export_xml
);


#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_Svbb_rba_Svbb_Cfg_h: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_Svbb_rba_Svbb_Cfg_h
{
    my ($TemplatePath_s, $SvbbConfig ) = @_;

    # get Templatefile
    my $Text    = rba_Svbb_Services::GetTextFile($TemplatePath_s);

    ##############################################################
    # generate replacement text
    my $Defines = '';
    my $ExtDeclararionFunc = '';



    if ($$SvbbConfig{Enable})
    {
        foreach my $SpName (sort keys(%{$$SvbbConfig{ServicePoints}}))
        {
            $Defines            .= "#define $$SvbbConfig{ServicePoints}{$SpName}{HASH_ID} $$SvbbConfig{ServicePoints}{$SpName}{Number}u\n";
            if ($$SvbbConfig{ServicePoints}{$SpName}{Hooked} != 1)
            {
                $ExtDeclararionFunc .= "extern void $$SvbbConfig{ServicePoints}{$SpName}{FuncToCall}(void);\n";
            }
        }

        if ($$SvbbConfig{XcpEnable})
        {
            $Defines            .= "/* rba_SvbbXcp */\n";
        }
    }

    # make replacements
    $Text =~ s/<\/DEFINES\/>/$Defines/gis;
    $Text =~ s/<\/EXTERN_DECLARATION_FUNC\/>/$ExtDeclararionFunc/gis;

    return $Text;
}


#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_Svbb_Cfg_c: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_Svbb_Cfg_c
{
    my ($TemplatePath_s, $SvbbConfig ) = @_;

    # get Templatefile
    my $Text = rba_Svbb_Services::GetTextFile($TemplatePath_s);

    my $HbbSp   = '';
    my $ConventionalSp   = '';

    if ($$SvbbConfig{Enable})
    {
        foreach my $SpName (sort keys(%{$$SvbbConfig{ServicePoints}}))
        {
            if ($$SvbbConfig{ServicePoints}{$SpName}{Hooked} == 1)
            {
                ##############################################################
                # generate replacement text for HBB_SP

                # Stim-Process for each HBB-Raster
                $HbbSp .= "/**\n";
                $HbbSp .= " ***************************************************************************************************\n";
                $HbbSp .= " * $$SvbbConfig{ServicePoints}{$SpName}{NewProcNameStim} - check receiption of stimvalues for $$SvbbConfig{ServicePoints}{$SpName}{Name}\n";
                $HbbSp .= " *\n";
                $HbbSp .= " * This process calls the function rba_SvbbEtk_HbbStim\n";
                $HbbSp .= " *\n";
                $HbbSp .= ' * \param   -'."\n";
                $HbbSp .= ' * \return  -'."\n";
                $HbbSp .= ' * \retval  -'."\n";
                $HbbSp .= " ***************************************************************************************************\n";
                $HbbSp .= " */\n";
                $HbbSp .= "void $$SvbbConfig{ServicePoints}{$SpName}{NewProcNameStim}(void)\n";
                $HbbSp .= "{\n";
                $HbbSp .= "    \n";
                $HbbSp .= "    #if(RBA_SVBB_ETK_ENABLE == 1)\n";
                $HbbSp .= "    rba_SvbbEtk_HbbStim( $$SvbbConfig{ServicePoints}{$SpName}{HASH_ID});\n";
                $HbbSp .= "    #endif\n";
                $HbbSp .= "    \n";
                $HbbSp .= "    return;\n";
                $HbbSp .= "}\n";
                $HbbSp .= "\n";

                # Measurement-Process for each HBB-Raster
                $HbbSp .= "/**\n";
                $HbbSp .= " ***************************************************************************************************\n";
                $HbbSp .= " * $$SvbbConfig{ServicePoints}{$SpName}{NewProcNameMeasure} - check receiption of stimvalues for $$SvbbConfig{ServicePoints}{$SpName}{Name}\n";
                $HbbSp .= " *\n";
                $HbbSp .= " * This process calls the function rba_SvbbEtk_HbbMeasure\n";
                $HbbSp .= " *\n";
                $HbbSp .= ' * \param   -'."\n";
                $HbbSp .= ' * \return  -'."\n";
                $HbbSp .= ' * \retval  -'."\n";
                $HbbSp .= " ***************************************************************************************************\n";
                $HbbSp .= " */\n";
                $HbbSp .= "void $$SvbbConfig{ServicePoints}{$SpName}{NewProcNameMeasure}(void)\n";
                $HbbSp .= "{\n";
                $HbbSp .= "\n";
                $HbbSp .= "    #if(RBA_SVBB_ETK_ENABLE == 1)\n";
                $HbbSp .= "    rba_SvbbEtk_HbbMeasure($$SvbbConfig{ServicePoints}{$SpName}{HASH_ID});\n";
                $HbbSp .= "    /* (RBA_SVBB_ETK_ENABLE == 1) */\n";
                $HbbSp .= "    #endif\n";
                $HbbSp .= "    \n";
                $HbbSp .= "    return;\n";
                $HbbSp .= "}\n";
                $HbbSp .= "\n";
            }
            else
            {
                ##############################################################
                # generate replacement text for CONVENTIONAL_SP

                $ConventionalSp .= "/**\n";
                $ConventionalSp .= " ***************************************************************************************************\n";
                $ConventionalSp .= " * $$SvbbConfig{ServicePoints}{$SpName}{NewProcName}\n";
                $ConventionalSp .= " *\n";
                $ConventionalSp .= " * This process calls rba_Svbb_ServicePoint with the pointer to $$SvbbConfig{ServicePoints}{$SpName}{FuncToCall}\n";
                $ConventionalSp .= " *\n";
                $ConventionalSp .= ' * \param   -'."\n";
                $ConventionalSp .= ' * \return  -'."\n";
                $ConventionalSp .= ' * \retval  -'."\n";
                $ConventionalSp .= " ***************************************************************************************************\n";
                $ConventionalSp .= " */\n";
                $ConventionalSp .= "void $$SvbbConfig{ServicePoints}{$SpName}{NewProcName}(void)\n";
                $ConventionalSp .= "{\n";
                $ConventionalSp .= "    \n";
                $ConventionalSp .= "    #if (RBA_SVBB_DISABLE_STIM == 1)\n";
                $ConventionalSp .= "    uint32 stDisableCopyStim_u32 = SchM_CData_rba_SvbbDrv_".$$SvbbConfig{ServicePoints}{$SpName}{CalToDisable}."();\n";
                $ConventionalSp .= "    #endif\n";
                $ConventionalSp .= "    \n";
                $ConventionalSp .= "    rba_Svbb_ServicePoint(  &$$SvbbConfig{ServicePoints}{$SpName}{FuncToCall}\n";
                $ConventionalSp .= "                           ,$$SvbbConfig{ServicePoints}{$SpName}{HASH_ID}\n";
                $ConventionalSp .= "                           #if(RBA_SVBB_DISABLE_STIM == 1)\n";
                $ConventionalSp .= "                           ,stDisableCopyStim_u32 \n";
                $ConventionalSp .= "                           #endif\n";
                $ConventionalSp .= "                           #if (RBA_SVBB_XCP_ENABLE == 1)\n";
                {
                    $ConventionalSp .= "                           , $$SvbbConfig{ServicePoints}{$SpName}{StimEvent}{EventChannelHashId} /* Stim-EventNumber */\n";
                    $ConventionalSp .= "                           , $$SvbbConfig{ServicePoints}{$SpName}{DaqEvent}{EventChannelHashId} /* DAQ-EventNumber */\n";
                }
                $ConventionalSp .= "                           #endif\n";
                $ConventionalSp .= "                         );\n";
                $ConventionalSp .= "    return;\n";
                $ConventionalSp .= "}\n";
                $ConventionalSp .= "\n";
            }
        }

        if ($$SvbbConfig{XcpEnable})
        {

            foreach my $XcpRastername (sort keys(%{$$SvbbConfig{Xcp}{Rasters}}))
            {
                # STIM
                {
                  my $ProcName    = $$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{StimEvent}{ProcName};

                  $ConventionalSp .= "/**\n";
                  $ConventionalSp .= " ***************************************************************************************************\n";
                  $ConventionalSp .= " * $ProcName\n";
                  $ConventionalSp .= " *\n";
                  $ConventionalSp .= " * This process calls monitoring of $XcpRastername for XcpOnCan Bypass\n";
                  $ConventionalSp .= " *\n";
                  $ConventionalSp .= ' * \param   -'."\n";
                  $ConventionalSp .= ' * \return  -'."\n";
                  $ConventionalSp .= ' * \retval  -'."\n";
                  $ConventionalSp .= " ***************************************************************************************************\n";
                  $ConventionalSp .= " */\n";
                  $ConventionalSp .= "void $ProcName(void)\n";
                  $ConventionalSp .= "{\n";
                  $ConventionalSp .= "    /* Stimulation via XCP is only done, if xcp-statemachine is active and if it is not disabled via Cal-Label */\n";
                  $ConventionalSp .= "    if (rba_SvbbXcp_stEnable == (uint32) RBA_SVBBXCP_USE_STIMDATA) /* check internal state, if StimData available */\n";
                  $ConventionalSp .= "    {\n";
                  $ConventionalSp .= "        Xcp_StatusEventChannel_st stResult_tst;\n";
                  $ConventionalSp .= "        stResult_tst = Xcp_EventChannel( $$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{StimEvent}{EventChannelHashId} );\n";
                  $ConventionalSp .= "\n";
                  $ConventionalSp .= "        /* StimData expected ? */\n";
                  $ConventionalSp .= "        if (stResult_tst.status_u8 & XCP_STATUSBIT_STIM_STARTED)\n";
                  $ConventionalSp .= "        {\n";
                  $ConventionalSp .= "            /* ToDo: specify index for Error-Counter */\n";
                  $ConventionalSp .= "            // rba_SvbbXcp_ctMissingStimData_au8[SpId_cu32] += (1-stResult_tst.numOfReceivedStimdata_u8);\n";
                  $ConventionalSp .= "        }\n";
                  $ConventionalSp .= "\n";
                  $ConventionalSp .= "    return;\n";
                  $ConventionalSp .= "}\n";
                  $ConventionalSp .= "\n";
                  $ConventionalSp .= "\n";
                }

                # DAQ
                {
                  my $ProcName = $$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{DaqEvent}{ProcName};

                  $ConventionalSp .= "/**\n";
                  $ConventionalSp .= " ***************************************************************************************************\n";
                  $ConventionalSp .= " * $ProcName\n";
                  $ConventionalSp .= " *\n";
                  $ConventionalSp .= " * This process calls measurement of $XcpRastername for XcpOnCan Bypass\n";
                  $ConventionalSp .= " *\n";
                  $ConventionalSp .= ' * \param   -'."\n";
                  $ConventionalSp .= ' * \return  -'."\n";
                  $ConventionalSp .= ' * \retval  -'."\n";
                  $ConventionalSp .= " ***************************************************************************************************\n";
                  $ConventionalSp .= " */\n";
                  $ConventionalSp .= "void $ProcName(void)\n";
                  $ConventionalSp .= "{\n";
                  $ConventionalSp .= "    \n";
                  $ConventionalSp .= "    Xcp_StatusEventChannel_st stResult_tst;\n";
                  #                       rba_Svbb_XcpDaqT10ms_Daqevent();
                  $ConventionalSp .= "    stResult_tst = Xcp_EventChannel($$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{DaqEvent}{EventChannelHashId});\n";
                  $ConventionalSp .= "    (void) stResult_tst;\n";
                  $ConventionalSp .= "    \n";
                  $ConventionalSp .= "    return;\n";
                  $ConventionalSp .= "}\n";
                  $ConventionalSp .= "\n";
                }
            }
        }
    }

    # make replacements
    $Text =~ s/<\/HBB_SP\/>/$HbbSp/gis;
    $Text =~ s/<\/CONVENTIONAL_SP\/>/$ConventionalSp/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_Svbb_Cfg_h: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated header file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_Svbb_Cfg_h
{
    my ($TemplatePath_s, $SvbbConfig ) = @_;

    # get Templatefile
    my $Text    = rba_Svbb_Services::GetTextFile($TemplatePath_s);

    ##############################################################
    # generate replacement text for defines
    my $Defines = '';
    $Defines   .= "#define RBA_SVBB_DEV_ERROR_DETECT         $$SvbbConfig{DevErrorDetect}\n";
    $Defines   .= "#define RBA_SVBB_ENABLE                   $$SvbbConfig{Enable}u    /* Enable Service Based Bypass */\n\n";

    $Defines   .= "#define RBA_SVBB_ETK_ENABLE               $$SvbbConfig{EtkEnable}u    /* Enable Svbb via Etk */\n";
    $Defines   .= "#define RBA_SVBB_XCP_ENABLE               $$SvbbConfig{XcpEnable}u    /* Enable Svbb via Xcp */\n";
    $Defines   .= "#define RBA_SVBB_DISABLE_STIM             $$SvbbConfig{DisableStimByLabel}u    /* Enable each Sp by individual calibration label  */\n\n";

    if ($$SvbbConfig{EtkEnable})
    {
        $Defines   .= "\n\n/* rbaSvbbEtk specific defines */\n";
        $Defines   .= "#define RBA_SVBB_ETK_MAX_LOST_RASTER_VALUE      $$SvbbConfig{Etk}{MaxLostRaster}u    /* default value of MaxLostRaster  */\n";
        $Defines   .= "#define RBA_SVBB_ETK_MAX_LOST_RASTER_CAL_ENABLE $$SvbbConfig{Etk}{MaxLostRasterCalEnable}u    /* MaxLostRaster can be set by calibration Label */\n";
        $Defines   .= "#define RBA_SVBB_ETK_DISABLE_WITH_RESET         $$SvbbConfig{Etk}{DisableWithReset}u    /* Dis-/Enable customer specific reset behaviour */\n";
        $Defines   .= "#define RBA_SVBB_ETK_NUM_SP                     $$SvbbConfig{NumSp}u    /* overall number of SP */\n";
        $Defines   .= "#define RBA_SVBB_ETK_NUM_TRIGGER                $$SvbbConfig{NumTrigger}u    /* Maximum number of activated SP at the same time */\n";
        $Defines   .= "#define RBA_SVBB_ETK_MAX_NUM_HOOKED_SP          $$SvbbConfig{Etk}{NumHookedServicePoints}u    /* Number of all HBB-Rasters */\n";
        $Defines   .= "#define RBA_SVBB_ETK_FIRST_SP_HOOKED_ID         $$SvbbConfig{Etk}{FirstHookedServicePoint}u    /* Sp-Number of first Hooked SP */\n";
        $Defines   .= "#define RBA_SVBB_ETK_LAST_SP_HOOKED_ID          $$SvbbConfig{Etk}{LastHookedServicePoint}u    /* Sp-Number of last Hooked SP */\n";
        $Defines   .= "#define RBA_SVBB_ETK_SIZE_READ_BUFFER           $$SvbbConfig{Etk}{ReadAreaSize}u    /* Buffer size containing Stim-Values */\n";
        $Defines   .= "#define RBA_SVBB_ETK_SIZE_WRITE_BUFFER          $$SvbbConfig{Etk}{WriteAreaSize}u    /* Buffer size containing measured Values */\n";
        $Defines   .= "#define RBA_SVBB_ETK_RESID_SRV_PT               $$SvbbConfig{Etk}{Monitor}u    /* rba_SvbbEtk_ResIdSrvPt_KWB[RBA_SVBB_ETK_NUM_TRIGGER] is generated */\n";
        $Defines   .= "#define RBA_SVBB_ETK_DISTAB_TIMEOUT_TICKS       300u    /*  */\n";
        $Defines   .= "#define RBA_SVBB_ETK_TIME_MONITOR_SRV_PT        $$SvbbConfig{Etk}{TimestampsEnable}u    /* additional timestamps for runtime analyze are taken */\n";

        $Defines   .= "#define RBA_SVBB_ETK_BYP_WAIT_TIME_VALUE        $$SvbbConfig{Etk}{MaxWaitTime}u         /* maximum wait time after rba_Svbb initialization for first receiption of stimuli values */\n";
        $Defines   .= "#define RBA_SVBB_ETK_STATEMACHINE_VARIANT       $$SvbbConfig{Etk}{VolkswagenFeature}u   /* Volkswagen specific state machine is acitvated */\n";
    }

    if ($$SvbbConfig{XcpEnable})
    {
        $Defines   .= "\n\n/* rbaSvbbXcp specific defines */\n";
        $Defines   .= "#define RBA_SVBB_XCP_MAX_LOST_RASTER_VALUE      $$SvbbConfig{Xcp}{MaxLostRaster}u    /* default value of MaxLostRaster  */\n";
        $Defines   .= "#define RBA_SVBB_XCP_MAX_LOST_RASTER_CAL_ENABLE $$SvbbConfig{Xcp}{MaxLostRasterCalEnable}u    /* MaxLostRaster can be set by calibration Label */\n";
        $Defines   .= "#define RBA_SVBB_XCP_NUM_STIMEVENTS             $$SvbbConfig{NumSp}u    /* Maximum number of activated SP at the same time for XcpOnCan*/\n";

    }

    ##############################################################
    # generate replacement for extern declarations of SP-Functions
    my $ExtDeclararionSp = '';

    if ($$SvbbConfig{Enable})
    {
        foreach my $SpName (sort keys(%{$$SvbbConfig{ServicePoints}}))
        {
            if ($$SvbbConfig{ServicePoints}{$SpName}{Hooked} == 1)
            {
                # HBB
                $ExtDeclararionSp .= "extern void $$SvbbConfig{ServicePoints}{$SpName}{NewProcNameStim}(void);\n";
                $ExtDeclararionSp .= "extern void $$SvbbConfig{ServicePoints}{$SpName}{NewProcNameMeasure}(void);\n";
            }
            else
            {
                # conventional SP
                $ExtDeclararionSp .= "extern void $$SvbbConfig{ServicePoints}{$SpName}{NewProcName}(void);\n";
            }
        }

        if ($$SvbbConfig{XcpEnable})
        {
            foreach my $XcpRastername (sort keys(%{$$SvbbConfig{Xcp}{Rasters}}))
            {
                $ExtDeclararionSp .= "extern void $$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{StimEvent}{ProcName}(void);\n";
                $ExtDeclararionSp .= "extern void $$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{DaqEvent}{ProcName}(void);\n";
            }
        }
    }

    # make replacements
    $Text =~ s/<\/DEFINES\/>/$Defines/gis;
    $Text =~ s/<\/EXTERN_DECLARATION_SP_POINTS\/>/$ExtDeclararionSp/gis;

    return $Text;
}

#----------------------------------------------------------------------------------------------------------------------
# GetExportTemplate: Generates the pre-compile time export depending, if Svbb is en-/or disabled
#
# Parameters:
# $_[0]: En/Disabale
#
# return: String containing the generated Export-template-file
#----------------------------------------------------------------------------------------------------------------------
sub GetExportTemplate
{
    my ($Enable) = @_;

    my $Export_s =
'<?xml version="1.0" encoding="UTF-8" standalone="no"?>
<!DOCTYPE CONF PUBLIC "-//Robert Bosch GmbH//DTD CONF V 1.0//EN" "medc17_auto_export.dtd">
<CONF>
    <CFGEXP>
        <CFGEXP_INTERFACE>
';
    if ($Enable)
    {
        $Export_s .=
'
            <CFGEXP_RBA_SVBB>
                <CFGEXP_RBA_SVBB_BASE_OFFSET_VALUE>4</CFGEXP_RBA_SVBB_BASE_OFFSET_VALUE>
                <CFGEXP_RBA_SVBB_NUMBER_OF_SERVICEPOINTS>Replace_NumServicePoints</CFGEXP_RBA_SVBB_NUMBER_OF_SERVICEPOINTS>
                <CFGEXP_RBA_SVBB_SRVPTRESID_NAME>rba_SvbbEtk_SrvPtResId_KWB</CFGEXP_RBA_SVBB_SRVPTRESID_NAME>
                <CFGEXP_RBA_SVBB_SRVPTENABLED_NAME>rba_SvbbEtk_SrvPtEnabled_KWB</CFGEXP_RBA_SVBB_SRVPTENABLED_NAME>
                <CFGEXP_RBA_SVBB_TIMEOUTPRE_NAME>rba_SvbbEtk_TimeOutPre_KWB</CFGEXP_RBA_SVBB_TIMEOUTPRE_NAME>
                <CFGEXP_RBA_SVBB_TIMEOUTPOST_NAME>rba_SvbbEtk_TimeOutPost_KWB</CFGEXP_RBA_SVBB_TIMEOUTPOST_NAME>
                <CFGEXP_RBA_SVBB_BUFFER_METHOD>DOUBLE_BUFFERING_USED</CFGEXP_RBA_SVBB_BUFFER_METHOD>
                <CFGEXP_RBA_SVBB_DISABLEFCTEXEC_NAME>rba_SvbbEtk_DisableProcExec_KWB</CFGEXP_RBA_SVBB_DISABLEFCTEXEC_NAME>
                <CFGEXP_RBA_SVBB_VERSION>SBB_V3_1</CFGEXP_RBA_SVBB_VERSION>
</REPLACE_CFGEXP_RBA_SVBB_RECOURCE_IDS_SERVICE_POINT_NAME/>

                <!-- dynamic Structure -->
                <CFGEXP_RBA_SVBB_DYNSTRUCT>
                    <CFGEXP_RBA_SVBB_DYNSTRUCT_VERSION>2</CFGEXP_RBA_SVBB_DYNSTRUCT_VERSION>
                    <CFGEXP_RBA_SVBB_DYNSTRUCT_READ_SYM>__SVBB_RESWORKAREA_START</CFGEXP_RBA_SVBB_DYNSTRUCT_READ_SYM>
                    <CFGEXP_RBA_SVBB_DYNSTRUCT_READ_SIZE>__SVBB_RESWORKAREA_SIZE</CFGEXP_RBA_SVBB_DYNSTRUCT_READ_SIZE>
                    <CFGEXP_RBA_SVBB_DYNSTRUCT_WRITE_SYM>rba_SvbbEtk_WriteBuf_vau8</CFGEXP_RBA_SVBB_DYNSTRUCT_WRITE_SYM>
                    <CFGEXP_RBA_SVBB_DYNSTRUCT_WRITE_SIZE></REPLACE_CFGEXP_RBA_SVBB_WRITE_SIZE/></CFGEXP_RBA_SVBB_DYNSTRUCT_WRITE_SIZE>

                    <CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG>
</REPLACE_CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG/>
                    </CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG>

                    <CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION>
</REPLACE_CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION/>
                    </CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION>
                </CFGEXP_RBA_SVBB_DYNSTRUCT>

                <!-- Service Points -->
                <CFGEXP_RBA_SVBB_SERVICEPOINTS>
</REPLACE_CFGEXP_RBA_SVBB_SERVICEPOINTS/>
                </CFGEXP_RBA_SVBB_SERVICEPOINTS>

            </CFGEXP_RBA_SVBB>
';
    }


    $Export_s .=
'     </CFGEXP_INTERFACE>
  </CFGEXP>
</CONF>
';

    return $Export_s;
}


#----------------------------------------------------------------------------------------------------------------------
# Generate_rba_SvbbEhooks_Export_xml: Generates the pre-compile time export file which is used for EHOOKS-Prep-Tool
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated Export-file
#----------------------------------------------------------------------------------------------------------------------
sub Generate_rba_SvbbEhooks_Export_xml
{
    my ($TemplatePath_s, $SvbbConfig ) = @_;

    ##################################################
    # General-Export
    ##################################################
    my $GeneralExport = '';

    $GeneralExport .= "        <!-- Version of Export-Format. -->\n";
    $GeneralExport .= "        <RBA_SVBB_EXPORT_VERSION>1.0.0</RBA_SVBB_EXPORT_VERSION>\n";
    $GeneralExport .= "        <!-- At least one of the interfaces ETK, Internal, Xcp, Ehooks, ... is enabled. Possible Values: 0,1 -->\n";
    $GeneralExport .= "        <RBA_SVBB_ENABLE>$$SvbbConfig{Enable}</RBA_SVBB_ENABLE>\n";
    $GeneralExport .= "        <!-- absolute number of conventional ServicePoints. Possible Values: <number> -->\n";
    $GeneralExport .= "        <RBA_SVBB_NUM_CONVENTIONAL_SP>".($$SvbbConfig{NumSp}-$$SvbbConfig{SpReservedForEhooks})."</RBA_SVBB_NUM_CONVENTIONAL_SP>\n";
    $GeneralExport .= "        <!-- absolute number of all ServicePoints (conventional ServicePoints + ServicePoints prepared for EHOOKS. Possible Values: <number>-->\n";
    $GeneralExport .= "        <RBA_SVBB_NUM_ALL_SP>$$SvbbConfig{NumSp}</RBA_SVBB_NUM_ALL_SP>\n";
    $GeneralExport .= "        <!-- value of \"#define RBA_SVBB_DISABLE_STIM\". This is used for second paramter of the function \"void rba_Svbb_ServicePoint(...)\". Possible values: 0,1 -->\n";
    $GeneralExport .= "        <RBA_SVBB_DISABLE_STIM>$$SvbbConfig{DisableStimByLabel}</RBA_SVBB_DISABLE_STIM>\n";
    $GeneralExport .= "\n";
    $GeneralExport .= "        <!-- List of all processes which are configured as conventional SP and are automatically inserted to OS-Scheduling by replacing the original process.\n";
    $GeneralExport .= "             Replaces rba_Svbb_ProcLst.txt -->\n";
    $GeneralExport .= "        <RBA_SVBB_SPLIST>\n";
    if ($$SvbbConfig{Enable})
    {
        foreach my $SpName (sort (keys %{$$SvbbConfig{ServicePoints}}))
        {
            my $Sp = $$SvbbConfig{ServicePoints}{$SpName};

            # show only convention SP. No hooked SP
            if ($$Sp{Hooked} == 0)
            {
                # show only SP that replace existing processes in Os_Sched
                if ($$Sp{ProcReplace})
                {
                    $GeneralExport .= "\n";
                    $GeneralExport .= "            <RBA_SVBB_SPLIST_SP>\n";
                    $GeneralExport .= "                <!-- original ProcessName -->\n";
                    $GeneralExport .= "                <RBA_SVBB_SPLIST_SP_REPLACED_PROCESS>$$Sp{FuncToCall}</RBA_SVBB_SPLIST_SP_REPLACED_PROCESS>\n";
                    $GeneralExport .= "                <!-- SP-Name - New ProcessName -->\n";
                    $GeneralExport .= "                <RBA_SVBB_SPLIST_SP_INSERTED_PROCESS>$$Sp{NewProcName}</RBA_SVBB_SPLIST_SP_INSERTED_PROCESS>\n";
                    $GeneralExport .= "                <!-- ServicePoint Priority. Possible Values: <number> -->\n";
                    $GeneralExport .= "                <RBA_SVBB_SPLIST_SP_PRIO>$$Sp{Priority}</RBA_SVBB_SPLIST_SP_PRIO>\n";
                    $GeneralExport .= "                <!-- ServicePoint Cluster. Possible Values: <number> or \"undefined\" -->\n";
                    $GeneralExport .= "                <RBA_SVBB_SPLIST_SP_CLUSTER>undefined</RBA_SVBB_SPLIST_SP_CLUSTER>\n";
                    $GeneralExport .= "                <!-- ServicePoint ClusterGroup. Possible Values: <number> or \"undefined\" -->\n";
                    $GeneralExport .= "                <RBA_SVBB_SPLIST_SP_CLUSTER_GROUP>undefined</RBA_SVBB_SPLIST_SP_CLUSTER_GROUP>\n";
                    $GeneralExport .= "            </RBA_SVBB_SPLIST_SP>\n";
                }
            }
        }
    }
    $GeneralExport .= "        </RBA_SVBB_SPLIST>";

    ##################################################
    # ETK-Export
    ##################################################
    my $EtkExport = '';
    $EtkExport .= "            <!-- SVBB via ETK is enabled. Possible values: 0,1 -->\n";
    $EtkExport .= "            <RBA_SVBB_ETK_ENABLE>$$SvbbConfig{EtkEnable}</RBA_SVBB_ETK_ENABLE>\n";
    $EtkExport .= "            <!-- supported Svbb versions for Svbb via ETK. Also available in A2L-file as \"IMPLEMENTED_SBB_VERSIONS\" -->\n";
    $EtkExport .= "            <RBA_SVBB_ETK_VERSIONLIST>\n";
    if($$SvbbConfig{EtkEnable})
    {
        $EtkExport .= "                <!-- Svbb v3 via Distab17 -->\n";
        $EtkExport .= "                <RBA_SVBB_ETK_VERSIONLIST_VERSION>SBB_V3_1</RBA_SVBB_ETK_VERSIONLIST_VERSION>\n";
    }
    $EtkExport .= "            </RBA_SVBB_ETK_VERSIONLIST>";


    ##################################################
    # Ehooks-Export
    ##################################################
    my $EhooksExport = '';
    $EhooksExport .= "            <!-- number of ServicePoints reserved for EHOOKS. Possible Values: <number> -->\n";
    $EhooksExport .= "            <RBA_SVBB_EHOOKS_RESERVED_SERVICEPOINTS>$$SvbbConfig{SpReservedForEhooks}</RBA_SVBB_EHOOKS_RESERVED_SERVICEPOINTS>";


    ##################################################
    # Xcp-Export
    ##################################################
    my $XcpExport = '';

    $XcpExport .= "            <!-- SVBB via Xcp is enabled. Possible values: 0,1 -->\n";
    $XcpExport .= "            <RBA_SVBB_XCP_ENABLE>$$SvbbConfig{XcpEnable}</RBA_SVBB_XCP_ENABLE>\n";
    $XcpExport .= "            <!-- SVBB via XcpOnCan is enabled. Possible values: 0,1 -->\n";
    $XcpExport .= "            <RBA_SVBB_XCP_ONCAN_ENABLE>$$SvbbConfig{XcpEnable}</RBA_SVBB_XCP_ONCAN_ENABLE>";


    ###################################################
    # get Templatefile
    ###################################################
    my $Export_s              = rba_Svbb_Services::GetTextFile($TemplatePath_s); # return value

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $Export_s =~ s/<\/RBA_SVBB_GENERAL_EXPORT\/>/$GeneralExport/g;
    $Export_s =~ s/<\/RBA_SVBB_ETK_EXPORT\/>/$EtkExport/g;
    $Export_s =~ s/<\/RBA_SVBB_EHOOKS_EXPORT\/>/$EhooksExport/g;
    $Export_s =~ s/<\/RBA_SVBB_XCP_EXPORT\/>/$XcpExport/g;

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
    my ($TemplatePath_s, $SvbbConfig ) = @_;

    my $ServicePointsText  = '';
    my $DataAquisitionText = '';
    my $TriggerText = '';
    my $ResIdSrvPt = '';
    my $NumServicePoints = 0;
    my $WriteSize = 0;

    if ($$SvbbConfig{Enable})
    {
        ###################################################
        # General Settings
        ###################################################
        if ( $$SvbbConfig{Etk}{Monitor} == 1 )
        {
            $ResIdSrvPt .= '                <CFGEXP_RBA_SVBB_RECOURCE_IDS_SERVICE_POINT_NAME>rba_SvbbEtk_ResIdSrvPt_KWB</CFGEXP_RBA_SVBB_RECOURCE_IDS_SERVICE_POINT_NAME>';
        }
        $NumServicePoints = $$SvbbConfig{NumSp};

        ###################################################
        # Service Points
        ###################################################
        foreach my $SpName (sort(keys %{$$SvbbConfig{ServicePoints}}))
        {
            my $Sp = $$SvbbConfig{ServicePoints}{$SpName};
            my $Hooked;
            if ($$Sp{Hooked}){ $Hooked = 'YES';} else { $Hooked = 'NO';}

            $ServicePointsText .= '                  <CFGEXP_RBA_SVBB_SERVICEPOINT>'."\n";
            $ServicePointsText .= '                    <CFGEXP_RBA_SVBB_SERVICEPOINT_NAME>'.$$Sp{Name}.'</CFGEXP_RBA_SVBB_SERVICEPOINT_NAME>'."\n";
            $ServicePointsText .= '                    <CFGEXP_RBA_SVBB_SERVICEPOINT_NUMBER>'.$$Sp{Number}.'</CFGEXP_RBA_SVBB_SERVICEPOINT_NUMBER>'."\n";
            $ServicePointsText .= '                    <CFGEXP_RBA_SVBB_SERVICEPOINT_PRIORITY>'.$$Sp{Priority}.'</CFGEXP_RBA_SVBB_SERVICEPOINT_PRIORITY>'."\n";
#            $ServicePointsText .= '                    <CFGEXP_RBA_SVBB_SERVICEPOINT_CLUSTER>'.$$Sp{Cluster}.'</CFGEXP_RBA_SVBB_SERVICEPOINT_CLUSTER>'."\n";
#            $ServicePointsText .= '                    <CFGEXP_RBA_SVBB_SERVICEPOINT_CLUSTER_GROUP>'.$$Sp{ClusterGroup}.'</CFGEXP_RBA_SVBB_SERVICEPOINT_CLUSTER_GROUP>'."\n";
            $ServicePointsText .= '                    <CFGEXP_RBA_SVBB_SERVICEPOINT_HOOKED>'.$Hooked.'</CFGEXP_RBA_SVBB_SERVICEPOINT_HOOKED>'."\n";
            $ServicePointsText .= '                  </CFGEXP_RBA_SVBB_SERVICEPOINT>'."\n";
        }

        if ($$SvbbConfig{EtkEnable})
        {
            $WriteSize = $$SvbbConfig{Etk}{WriteAreaSize};

            ###################################################
            # Data Aquisition Channel
            ###################################################
            # Data Aquistion channels are written in ascending order of DataAquisitionChannel{Min} to export file
            my @DataAquisitionChannels = @{$$SvbbConfig{Etk}{DataAquisitionChannel}};
            my @SortedDataAquisitionChannels =  sort { $a->{Min} <=> $b->{Min} } @DataAquisitionChannels;
            foreach my $DataAquisitionChannel (@SortedDataAquisitionChannels)
            {
                $DataAquisitionText .= '                        <CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE>'."\n";
                $DataAquisitionText .= '                          <CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MIN>'.$$DataAquisitionChannel{Min}.'</CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MIN>'."\n";
                $DataAquisitionText .= '                          <CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MAX>'.$$DataAquisitionChannel{Max}.'</CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MAX>'."\n";
                $DataAquisitionText .= '                        </CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE>'."\n";
            }

            ###################################################
            # Trigger
            ###################################################
            # Triggers are written in ascending order of $Trigger{Number} to export file
            my @Triggers = @{$$SvbbConfig{Etk}{Triggers}};
            my @SortedTriggers =  sort { $a->{Number} <=> $b->{Number} } @Triggers;
            foreach my $Trigger (@SortedTriggers)
            {
                $TriggerText .= '                        <CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER>'."\n";
                $TriggerText .= '                          <CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERTYPE>'.$$Trigger{Type}.'</CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERTYPE>'."\n";
                $TriggerText .= '                          <CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERNUMBER>'.$$Trigger{Number}.'</CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERNUMBER>'."\n";
                $TriggerText .= '                        </CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER>'."\n";
            }
        }
    }

    ###################################################
    # get Templatefile
    ###################################################
    my $Export_s = GetExportTemplate($$SvbbConfig{EtkEnable});

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $Export_s =~ s/Replace_NumServicePoints/$NumServicePoints/g;
    $Export_s =~ s/<\/REPLACE_CFGEXP_RBA_SVBB_RECOURCE_IDS_SERVICE_POINT_NAME\/>/$ResIdSrvPt/g;
    $Export_s =~ s/<\/REPLACE_CFGEXP_RBA_SVBB_SERVICEPOINTS\/>/$ServicePointsText/g;
    $Export_s =~ s/<\/REPLACE_CFGEXP_RBA_SVBB_WRITE_SIZE\/>/$WriteSize/g;
    $Export_s =~ s/<\/REPLACE_CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION\/>/$DataAquisitionText/g;
    $Export_s =~ s/<\/REPLACE_CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG\/>/$TriggerText/g;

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
    my ($TemplatePath_s, $SvbbConfig ) = @_;

    my $GeneralConfiguration    = ''; # summary about general settings
    my $Errors_Warnings         = ''; # Summary about all errors and warnings
    my $RequiredProc            = ''; # List with all processes, that must be added to os_sched_dy.xml

    ###################################################
    # general configuration
    ###################################################
    $GeneralConfiguration .= "rba_SvbbEnable : $$SvbbConfig{Enable}\n";
    # check if Svbbass is enabled
    if ($$SvbbConfig{Enable})
    {
        $GeneralConfiguration .= "\n";
        $GeneralConfiguration .= "Disable/Enable Stimulation for each Sp by individual calibration label : $$SvbbConfig{DisableStimByLabel}\n";
        $GeneralConfiguration .= "DevErrorDetect : $$SvbbConfig{DevErrorDetect}\n";
        $GeneralConfiguration .= "VersionInfoApi : $$SvbbConfig{VersionInfoApi}\n";
        $GeneralConfiguration .= "\n";

        $GeneralConfiguration .= "SvbbEtkEnable          : $$SvbbConfig{EtkEnable}\n";
        $GeneralConfiguration .= "SvbbXcpEnable          : $$SvbbConfig{XcpEnable}\n";
        $GeneralConfiguration .= "Reserved ServicePoints for EHOOKS : $$SvbbConfig{SpReservedForEhooks}\n";
        $GeneralConfiguration .= "\n";

        if ($$SvbbConfig{EtkEnable})
        {
            $GeneralConfiguration .= "############################\n";
            $GeneralConfiguration .= "Etk specific settings:\n";
            $GeneralConfiguration .= "ReadAreaSize              : $$SvbbConfig{Etk}{ReadAreaSize}\n";
            $GeneralConfiguration .= "WriteAreaSize             : $$SvbbConfig{Etk}{WriteAreaSize}\n";
            $GeneralConfiguration .= "SvbbEtk Monitor           : $$SvbbConfig{Etk}{Monitor}\n";
            $GeneralConfiguration .= "SvbbEtk MaxLostRaster     : $$SvbbConfig{Etk}{MaxLostRaster}\n";
            $GeneralConfiguration .= "MaxLostRasterCalEnable    : $$SvbbConfig{Etk}{MaxLostRasterCalEnable}\n";
            $GeneralConfiguration .= "SvbbEtk DisableWithReset  : $$SvbbConfig{Etk}{DisableWithReset}\n";
            $GeneralConfiguration .= "TimestampsEnable          : $$SvbbConfig{Etk}{TimestampsEnable}\n";
            $GeneralConfiguration .= "\n";
        }


        if ($$SvbbConfig{XcpEnable})
        {
            $GeneralConfiguration .= "############################\n";
            $GeneralConfiguration .= "Xcp specific settings:\n";
            $GeneralConfiguration .= "SvbbXcp MaxLostRaster     : $$SvbbConfig{Xcp}{MaxLostRaster}\n";
            $GeneralConfiguration .= "MaxLostRasterCalEnable    : $$SvbbConfig{Xcp}{MaxLostRasterCalEnable}\n";

            # is at least on process added for XCP-Bypass used for HBB ?
            if (ref ($$SvbbConfig{Xcp}{Rasters}) eq 'ARRAY' )
            {
                $GeneralConfiguration .= "Processes for Xcp-Bypass    :\n";

                # write each XCP-process to report file
                foreach my $XcpRastername (sort keys(%{$$SvbbConfig{Xcp}{Rasters}}))
                {
                    $GeneralConfiguration .= "    $$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{StimEvent}{ProcName};\n";
                    $GeneralConfiguration .= "    $$SvbbConfig{Xcp}{Rasters}{$XcpRastername}{DaqEvent}{ProcName};\n";
                }
            }
            $GeneralConfiguration .= "\n";
        }

        if (scalar(@{$$SvbbConfig{ProcRequire}}) > 0)
        {
            foreach my $process (sort(@{$$SvbbConfig{ProcRequire}}))
            {
                $RequiredProc .= "$process\n";
            }
        }

        $GeneralConfiguration .= "####################################################################################################\n";
        $GeneralConfiguration .= "#   List all Service Points\n";
        $GeneralConfiguration .= "####################################################################################################\n";

        my %num_letters = (
                            NewProcName      => 45,
                            FuncToCall       => 53,
                            Number           => 4,
                            ProcessSearchStr => 45,
                            ProcessList      => 4,
                            ProcReplace      => 4,
        );

        #Inserted Process;  Replaced Process;   ID;   Search Pattern;  Prio;  Cluster;
        $GeneralConfiguration .= sprintf( '%-*s', $num_letters{NewProcName},      'Inserted Process' ) . '  ';
        $GeneralConfiguration .= sprintf( '%-*s', $num_letters{FuncToCall},       'Replaced Process' ) . '  ';
        $GeneralConfiguration .= sprintf( '%*s',  $num_letters{Number},           'ID' ) . '  ';
        $GeneralConfiguration .= sprintf( '%-*s', $num_letters{ProcessSearchStr}, 'Search Pattern' ) . '  ';
        $GeneralConfiguration .= sprintf( '%*s',  $num_letters{ProcessList},      'Proc' );
        $GeneralConfiguration .= sprintf( '%*s',  $num_letters{ProcReplace},      'Rep' );
        $GeneralConfiguration .= "\n";
        $GeneralConfiguration .= "\n";

        #Generate entries for each Service Point
        foreach my $ServicePointName ( sort { uc($a) cmp uc($b) } ( keys %{ $$SvbbConfig{ServicePoints} } ) )
        {
            my %ServicePoint = %{ $$SvbbConfig{ServicePoints}{$ServicePointName} };

            if (not ($ServicePoint{Hooked}) )
            {
                my $SearchStr   = '-';
                my $Proc        = '-';
                my $ProcReplace = '-';

                if ($ServicePoint{ProcessList})
                {
                    $SearchStr = $ServicePoint{ProcessSearchStr};
                    $Proc      = 'x';
                }

                if ($ServicePoint{ProcReplace})
                {
                    $ProcReplace      = 'x';
                }

                # RBA_SVBB_rba_BypEasyhooks_DummyProc100ms  rba_BypEasyhooks_DummyProc100ms  4  rba_BypEasyh?oks_DummyProc*   x
                $GeneralConfiguration .= sprintf( '%-*s', $num_letters{NewProcName},      $ServicePoint{NewProcName} ) . '  ';
                $GeneralConfiguration .= sprintf( '%-*s', $num_letters{FuncToCall},       $ServicePoint{FuncToCall}  ) . '  ';
                $GeneralConfiguration .= sprintf( '%*s',  $num_letters{Number},           $ServicePoint{Number}      ) . '  ';
                $GeneralConfiguration .= sprintf( '%-*s', $num_letters{ProcessSearchStr}, $SearchStr                 ) . '  ';
                $GeneralConfiguration .= sprintf( '%-*s', $num_letters{ProcessList},      $Proc                      ) . '  ';
                $GeneralConfiguration .= sprintf( '%-*s', $num_letters{ProcReplace},      $ProcReplace               ) . '  ';

                $GeneralConfiguration .= "\n";
            }
        }
    }

    ###################################################
    # Summary of Errors and Warnings
    ###################################################

    # print all Errors to report file
    if ( $$SvbbConfig{Errors}{NumErrors} > 0 )
    {
        $Errors_Warnings .= "List of Errors:\n";
        foreach my $line (@{$$SvbbConfig{Errors}{Messages}})
        {
            $Errors_Warnings .= $line . "\n";
        }
    }

    # print all Warnings to report file
    if ( $$SvbbConfig{Warnings}{NumWarnings} > 0 )
    {
        $Errors_Warnings .= "List of Warnings:\n";
        foreach my $line (@{$$SvbbConfig{Warnings}{Messages}})
        {
            $Errors_Warnings .= $line . "\n";
        }
    }

    # print number of warnings and errors to report file
    $Errors_Warnings .= "\nCORE-W-SUM: $$SvbbConfig{Warnings}{NumWarnings}";
    $Errors_Warnings .= "\nCORE-E-SUM: $$SvbbConfig{Errors}{NumErrors}";

    ###################################################
    # get Templatefile
    ###################################################
    my $Report_s              = rba_Svbb_Services::GetTextFile($TemplatePath_s); # return value

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $Report_s =~ s/<\/GENERAL_CONFIGURATION\/>/$GeneralConfiguration/g;
    $Report_s =~ s/<\/REQUIRED_PROC\/>/$RequiredProc/g;
    $Report_s =~ s/<\/SUMMARY_WARNINGS_ERRORS\/>/$Errors_Warnings/g;

    return $Report_s;
}

###########################################################################
# A2L-File:
###########################################################################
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
    $Entry .= '      "Automatic generated Measurement for Svbbass-Hook"'."\n";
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


###########################################################################
# Generate_rba_Svbb_ProcLst
# generate list of processes to replace
###########################################################################
sub Generate_rba_Svbb_ProcLst
{
    my ($SvbbConfig) = @_;
    my $ProcLst = ''; #return value

    # generate entries for all SP scheduled via Os ( --> ProcessList == 1 )
    foreach my $SpName (sort keys(%{$$SvbbConfig{ServicePoints}}))
    {
        if ($$SvbbConfig{ServicePoints}{$SpName}{ProcReplace} == 1)
        {
            # Conventional SP for Svbb
            # e.g. SVBB_AdpCus_10ms;AdpCus_10ms
            $ProcLst .= "$$SvbbConfig{ServicePoints}{$SpName}{NewProcName};$$SvbbConfig{ServicePoints}{$SpName}{FuncToCall}\n";

        }
        else
        {
            # SP  is used for HBB or is configured as FunctionList
        }
    }

    return $ProcLst;
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateA2lSnipplet: Generates the A2l-Snipplet-file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# return: String containing the complete generated snipplet-file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateA2lSnipplet
{
    my ($TemplatePath_s, $SvbbConfig ) = @_;

    # Characteristics
    my $SvbbCharacteristic = '';
    my $SvbbEtkCharacteristic = '';

    # Measurements
    my $SvbbEtkMeasurement = '';

    # CompuMethods
    my $SvbbEtkCompuMethod = '';


    if($$SvbbConfig{EtkEnable})
    {

        #####################################
        # SvbbEtkTimeOutPost_C and TimeOutPre;
        #####################################
        {
            $SvbbEtkCharacteristic .= '
/begin CHARACTERISTIC
    rba_SvbbEtk_TimeOutPost_KWB
    "Timeout for waiting for stimulation values after a ServicePoint - Value is set by toolchain. "
    VAL_BLK
    InsertAddress_of_rba_SvbbEtk_TimeOutPost_KWB
    ValA_Wu16
    500.0000
    rba_Svbb_Time_us
    0.00
    500.0000
    FORMAT "%8.4"
    EXTENDED_LIMITS 0.00 728.1667
    NUMBER RBA_SVBB_ETK_NUM_SP
    MAX_REFRESH 3 200
/end CHARACTERISTIC

/begin CHARACTERISTIC
    rba_SvbbEtk_TimeOutPre_KWB
    "Timeout for waiting for stimulation values in front of a ServicePoint - Value is set by toolchain. "
    VAL_BLK
    InsertAddress_of_rba_SvbbEtk_TimeOutPre_KWB
    ValA_Wu16
    500.0000
    rba_Svbb_Time_us
    0.00
    500.0000
    FORMAT "%8.4"
    EXTENDED_LIMITS 0.00 728.1667
    NUMBER RBA_SVBB_ETK_NUM_SP
    MAX_REFRESH 3 200
/end CHARACTERISTIC
';
            $SvbbEtkCompuMethod .= '
/begin COMPU_METHOD
    rba_Svbb_Time_us
    ""
    RAT_FUNC
    "%6.4"
    "us"
    COEFFS 0 90 0 0 0 1
/end COMPU_METHOD
';
        }


        #####################################
        # ;
        # rba_SvbbEtk_DisableProcExec_KWB;
        #####################################
        {


            $SvbbEtkCharacteristic .= '
/begin CHARACTERISTIC
    rba_SvbbEtk_DisableProcExec_KWB
    ""
    VAL_BLK
    InsertAddress_of_rba_SvbbEtk_DisableProcExec_KWB
    ValA_Wu8
    255.0
    OneToOne
    0.00
    255.0
    FORMAT "%5.1"
    EXTENDED_LIMITS 0.00 255.0
    NUMBER RBA_SVBB_ETK_NUM_PLUS_1_SP
    MAX_REFRESH 3 200
/end CHARACTERISTIC

/begin CHARACTERISTIC
    rba_SvbbEtk_SrvPtEnabled_KWB
    ""
    VAL_BLK
    InsertAddress_of_rba_SvbbEtk_SrvPtEnabled_KWB
    ValA_Wu8
    255.0
    OneToOne
    0.00
    255.0
    FORMAT "%5.1"
    EXTENDED_LIMITS 0.00 255.0
    NUMBER RBA_SVBB_ETK_NUM_TRIGGER
    MAX_REFRESH 3 200
/end CHARACTERISTIC

/begin CHARACTERISTIC
    rba_SvbbEtk_SrvPtResId_KWB
    ""
    VAL_BLK
    InsertAddress_of_rba_SvbbEtk_SrvPtResId_KWB
    ValA_Wu8
    255.0
    OneToOne
    0.00
    255.0
    FORMAT "%5.1"
    EXTENDED_LIMITS 0.00 255.0
    NUMBER RBA_SVBB_ETK_NUM_PLUS_1_SP
    MAX_REFRESH 3 200
/end CHARACTERISTIC

';
            if($$SvbbConfig{Etk}{Monitor})
            {
                $SvbbEtkCharacteristic .= '
/begin CHARACTERISTIC
    rba_SvbbEtk_ResIdSrvPt_KWB
    ""
    VAL_BLK
    InsertAddress_of_rba_SvbbEtk_ResIdSrvPt_KWB
    ValA_Wu16
    RBA_SVBB_ETK_NUM_SP.00000000000
    SvbbEtk_SpName
    0.00
    RBA_SVBB_ETK_NUM_SP.00000000000
    FORMAT "%13.11"
    EXTENDED_LIMITS 0.00 RBA_SVBB_ETK_NUM_SP.00000000000
    NUMBER RBA_SVBB_ETK_NUM_TRIGGER
    MAX_REFRESH 3 200
/end CHARACTERISTIC

';

            $SvbbEtkCompuMethod .= '
/begin COMPU_METHOD
    SvbbEtk_SpName
    ""
    TAB_VERB
    "%6.3"
    ""
    COMPU_TAB_REF SvbbEtk_SpName

/end COMPU_METHOD

/begin COMPU_VTAB

    SvbbEtk_SpName
    ""
    TAB_VERB
    RBA_SVBB_ETK_NUM_PLUS_1_SP
    0 "Disabled"
';

                foreach my $SpName (sort(keys %{$$SvbbConfig{ServicePoints}}))
                {
                    my $Sp = $$SvbbConfig{ServicePoints}{$SpName};
                    $SvbbEtkCompuMethod .= "    $$Sp{Number} \"$$Sp{Name}\"\n";
                }

                my $ct;
                my $Startvalue = $$SvbbConfig{NumSp}-$$SvbbConfig{SpReservedForEhooks};
                for ($ct= $Startvalue; $ct < $$SvbbConfig{NumSp}; $ct++)
                {
                    $SvbbEtkCompuMethod .= "    ".($ct+1)." \"SP reserved for EHooks\"\n";
                }

            $SvbbEtkCompuMethod .= '
/end COMPU_VTAB
';
            }
        }
    }



    ###################################################
    # get Templatefile
    ###################################################
    my $A2l = rba_Svbb_Services::GetTextFile($TemplatePath_s); # return value

    ###################################################
    # Replace the generated configuration in template
    ###################################################
    $A2l =~ s/\/\*RBA_SVBBETK_CHARACTERISTIC\*\//$SvbbEtkCharacteristic/g;
    $A2l =~ s/\/\*RBA_SVBB_CHARACTERISTIC\*\//$SvbbCharacteristic/g;
    $A2l =~ s/\/\*RBA_SVBBETK_MEASUREMENT\*\//$SvbbEtkMeasurement/g;
    $A2l =~ s/\/\*RBA_SVBBETK_COMPUMETHOD\*\//$SvbbEtkCompuMethod/g;

    ###################################################
    # Replace Placeholders
    ###################################################
    my $NumSpPlus1= $$SvbbConfig{NumSp}+1;
    $A2l =~ s/RBA_SVBB_ETK_NUM_TRIGGER/$$SvbbConfig{NumTrigger}/g;
    $A2l =~ s/RBA_SVBB_ETK_NUM_PLUS_1_SP/$NumSpPlus1/g;
    $A2l =~ s/RBA_SVBB_ETK_NUM_SP/$$SvbbConfig{NumSp}/g;

    return $A2l;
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
