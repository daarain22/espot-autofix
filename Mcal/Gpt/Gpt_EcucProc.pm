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

package Gpt_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1][5]: Path to report files
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{

    my $ChanIdCalculated = 0;

    # Create initial log entry
    my $nameAction_s = 'Gpt_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Storing all the return error strings.
    my $Return_error_all = '';

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('Gpt');

    # Debug output of HASH
    # print Dumper( \$ecuc_ph );

    # use configured report folder
    my $path_Reports_s = $_[1][5];

    # Check if Gtm configuration is available
    if(defined $ecuc_ph)
    {
        my %Gpt_GtmInfo_h;
        # Get config set information from ECUC values
        my $ecucConfig_ph = $ecuc_ph->{'GptChannelConfigSet'};

        my $ReturnError = Gpt_CheckChannelConfigData($ecucConfig_ph,"FORWARD");
        if ($ReturnError)
        {
            $Return_error_all .= $ReturnError;
            conf_process::Log("Errors present \n $ReturnError");
        }

        $ecucConfig_ph = $ecuc_ph->{'GptConfigurationOfOptApiServices'};
        $ReturnError = Gpt_CheckGptConfigOfOptApiServices($ecucConfig_ph);
        if ($ReturnError)
        {
            $Return_error_all .= $ReturnError;
            conf_process::Log("Errors present \n $ReturnError");
        }

        $ecucConfig_ph = $ecuc_ph->{'GptDriverConfiguration'};
        $ReturnError = Gpt_CheckGptDriverConfiguration($ecucConfig_ph);
        if ($ReturnError)
        {
            $Return_error_all .= $ReturnError;
            conf_process::Log("Errors present \n $ReturnError");
        }


        $ecucConfig_ph = $ecuc_ph->{'GptChannelConfigSet'}; # array of configsets

        (my %GptChanSortStruct_h) = Gpt_CreateOutputStruct($ecucConfig_ph,\%Gpt_GtmInfo_h );

        if ($ReturnError)
        {
            conf_process::Log("Errors present \n $ReturnError");
        }

        conf_process::GenerateFile($path_Reports_s."Gpt_Forward.txt", Dumper( \%Gpt_GtmInfo_h ));
        conf_process::GenerateFile($path_Reports_s."Gpt_Forward_Signal_Structure.txt", Dumper( \%GptChanSortStruct_h ));

        conf_process::Push("Gpt",
                        ["rba_Gtm"],
                        \%Gpt_GtmInfo_h,
                        '/RB/RBA/rba_Gtm/EcucModuleDefs'
                       );
    }
    else
    {
        conf_process::Log("No Gpt (MCAL) configuration present.\nNothing forwarded.\n");
    }

    conf_process::Log("Finished Forward content generation for \"$nameAction_s\".");

}

#-----------------------------------------------------------------------------------------------------------------------
# Prepare AUTOSAR configuration (add IDs)
#-----------------------------------------------------------------------------------------------------------------------
sub Prepare
{
    my $ChanIdCalculated = 0;

    # Create initial log entry
    my $nameAction_s = 'Gpt_Prepare';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Storing all the return error strings.
    my $Return_error_all = '';

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('Gpt');

    # use configured report folder
    my $path_Reports_s = $_[1][5];

    # Check if Gtm configuration is available
    if(defined $ecuc_ph)
    {
        my %GptInfo_h;

        # Get config set information from ECUC values
        my $ecucConfig_ph = $ecuc_ph->{'GptChannelConfigSet'};

        my $ReturnError = Gpt_CheckChannelConfigData($ecucConfig_ph,"PREPARE");
        if ($ReturnError)
        {
            $Return_error_all .= $ReturnError;
            conf_process::Log("Errors present \n $ReturnError");
        }

        $ecucConfig_ph = $ecuc_ph->{'GptConfigurationOfOptApiServices'};
        $ReturnError = Gpt_CheckGptConfigOfOptApiServices($ecucConfig_ph);
        if ($ReturnError)
        {
            $Return_error_all .= $ReturnError;
            conf_process::Log("Errors present \n $ReturnError");
        }

        $ecucConfig_ph = $ecuc_ph->{'GptDriverConfiguration'};
        $ReturnError = Gpt_CheckGptDriverConfiguration($ecucConfig_ph);
        if ($ReturnError)
        {
            $Return_error_all .= $ReturnError;
            conf_process::Log("Errors present \n $ReturnError");
        }


        $ecucConfig_ph = $ecuc_ph->{'GptChannelConfigSet'}; # array of configsets

        (my %GptChanSortStruct_h) = Gpt_CreateOutputStruct($ecucConfig_ph,\%GptInfo_h );

        foreach my $SortedChan_h (sort(keys(%GptChanSortStruct_h)))
        {
            foreach my $ChannelEntry_h (@{$GptChanSortStruct_h{$SortedChan_h}})
            {
                $ChannelEntry_h->{'GptChannelId'} = $ChanIdCalculated;
            }
            $ChanIdCalculated += 1;
        }

        my @GptChannelConfigSet;
        my %GptPushBody_h =
        (
            'Gpt__KEY'      => {'content' => 'Gpt'},
            'GptChannelConfigSet'      => \@GptChannelConfigSet,     # first the reference, then fill the content
        );

        foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
        {
            my @ChanListPush;
            foreach my $ecucGptChannel_ph (@{$ecucPostBuildConfig_ph->{GptChannelConfiguration}})
            {
                $ecucGptChannel_ph->{'GptChannelId'}{'content'} = (@{$GptChanSortStruct_h{$ecucGptChannel_ph->{'GptChannelConfiguration__KEY'}{'content'}}}[0]->{'GptChannelId'});

                    push @ChanListPush,
                    {
                        'GptChannelConfiguration__KEY'     => {'content' => $ecucGptChannel_ph->{'GptChannelConfiguration__KEY'}{'content'}},
                        'GptChannelId'     => {'content' => $ecucGptChannel_ph->{'GptChannelId'}{'content'}}
                    }
            }
            push @GptChannelConfigSet,
            {
                'GptChannelConfigSet__KEY'     => {'content' => $ecucPostBuildConfig_ph->{GptChannelConfigSet__KEY}{'content'}},
                'GptChannelConfiguration'     => \@ChanListPush
            }
        }

        # complete forward hash
        conf_process::Push(
          "Gpt",
          ["Gpt"],
           \%GptPushBody_h,
          '/AUTOSAR_Gpt/EcucModuleDefs'
        );

    }
    else
    {
        conf_process::Log("No Gpt (MCAL) configuration present.\nNothing forwarded.\n");
    }

    conf_process::Log("Finished Prepare content generation for \"$nameAction_s\".");
}

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[1][5] : Path to report files
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{

    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_Reports_s  = $_[1][5];
    my $path_scripts_s  = $_[2];
    my $GptSignal_s;


    # Get current function name
    my $nameAction_s = (caller(0))[3];

    conf_process::Log("Start " . WhoAmI() . " script");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("Gpt");
    #print Dumper( \$ecuc_ph );

    # Check if there is Gpt configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        my %ecucConfigOfOptApiServ_h = GetConfigOfOptApiServ($ecuc_ph);
        my %ecucDriverConfig_h  = GetDriverConfig($ecuc_ph);
        my %ecucConfig_h  = GetConfig($ecuc_ph, \%ecucConfigOfOptApiServ_h);
        my ($Gtm_PostBuildConfigContainer_s, $GptSignal_s, $Gpt_PostBuild_Notification_Gpt_Header_s, $Gpt_PostBuild_Notification_Source_s ) = GenerateConfigData(\%ecucConfig_h);

#       # Invoke the actual generator methods
        GenerateCfgH($path_scripts_s, $path_headers_s, \%ecucDriverConfig_h, \%ecucConfigOfOptApiServ_h, $GptSignal_s, $Gpt_PostBuild_Notification_Gpt_Header_s );
        GenerateCfgC($path_scripts_s, $path_csources_s, $Gtm_PostBuildConfigContainer_s, $Gpt_PostBuild_Notification_Source_s );

        conf_process::Log("File generation finished.");
    }
    else
    {
        conf_process::Log("No Gpt (MCAL) configuration present, but BAMF is executed.\nTherefor dummy cfg files are generated.\n");

        # output artefacts are given in bamf, so they must be generated (empty),
        # otherwise confprocess aborts with error message
        GenerateCfgH_dummy($path_scripts_s, $path_headers_s);
        GenerateCfgC_dummy($path_scripts_s, $path_csources_s);

    }


}

sub GenerateCfgH
{
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $ecucConfigDriver_ph            = $_[2];
    my $ecucConfigOfOptApiServ_ph      = $_[3];
    my $GptSignals_s                   = $_[4];
    my $Gpt_PostBuild_Notification_Gpt_Header_s = $_[5];

    my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];
    my $nameTemplateFile_s             = 'Gpt_Cfg.ht';
    my $nameGenFile_s                  = 'Gpt_Cfg.h';
    my $contentsGenFile_s              = '';
    my $Gpt_OptApiDefines_s            = '';
    my $Gpt_DriverConfigDefines_s      = '';

    my $Gpt_NotificationDefines_s      = '';
    my $Notification_nameTemplateFile_s = 'Gpt_Gtm_Notify.ht';
    my $Notification_nameGenFile_s      = 'Gpt_Gtm_Notify.h';
    my $Notification_contentsGenFile_s  = '';

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
    # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);
    open(TEMPLATE, '<' . $dirSource_s . $Notification_nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$Notification_nameTemplateFile_s\" not found.");
    {
    # Read entire file at once
        local $/;
        $Notification_contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);


    # Fill out the Gpt Configuration of optional API services
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_DEINIT_API", (($ecucConfigOfOptApiServ_ph->{'GptDeinitApi'} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_NOTIFICATION_API", (($ecucConfigOfOptApiServ_ph->{'GptEnableDisableNotificationApi'} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_TIME_ELAPSED_API", (($ecucConfigOfOptApiServ_ph->{'GptTimeElapsedApi'} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_TIME_REMAINING_API", (($ecucConfigOfOptApiServ_ph->{'GptTimeRemainingApi'} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_VERSION_INFO_API", (($ecucConfigOfOptApiServ_ph->{'GptVersionInfoApi'} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_WAKEUP_FUNC_API", (($ecucConfigOfOptApiServ_ph->{'GptWakeupFunctionalityApi'} != 0) ? '(STD_ON)' : '(STD_OFF)'));

    # Fill out the Gpt Driver configuration
    $Gpt_DriverConfigDefines_s .= CreateDefine( "GPT_CFG_DEV_ERROR_DETECT", (($ecucConfigDriver_ph->{'GptDevErrorDetect'} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $Gpt_DriverConfigDefines_s .= CreateDefine( "GPT_CFG_REPORT_WAKEUP_SOURCE", (($ecucConfigDriver_ph->{'GptReportWakeupSource'} != 0) ? '(STD_ON)' : '(STD_OFF)'));
    $Gpt_DriverConfigDefines_s .= CreateDefine( "GPT_CFG_RB_GPT_IS_CONFIGURED", '');


    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/GPT_OPT_APS_SERV_CONFIG\/>/$Gpt_OptApiDefines_s/;
    $contentsGenFile_s =~ s/<\/GPT_DRIVER_CONFIG\/>/$Gpt_DriverConfigDefines_s/;
    $contentsGenFile_s =~ s/<\/GPT_SIGNAL_DEFINES\/>/$GptSignals_s/;

    # Insert the notification handlers
    $Notification_contentsGenFile_s  =~ s/<\/GPT_PBCONFIG_GPT_NOTIFICATION_PROTO\/>/$Gpt_PostBuild_Notification_Gpt_Header_s/;


    # Write the filled out template to the output file
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

    # Write the filled out template to the output notification file
    conf_process::GenerateFile($dirDestination_s . $Notification_nameGenFile_s, $Notification_contentsGenFile_s);


}

sub GenerateCfgH_dummy
{
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];

    #Assign all these variable empty strings.
    my $GptSignals_s                   = '';
    my $Gpt_PostBuild_Notification_Gpt_Header_s = '';

    my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];
    my $nameTemplateFile_s             = 'Gpt_Cfg.ht';
    my $nameGenFile_s                  = 'Gpt_Cfg.h';
    my $contentsGenFile_s              = '';
    my $Gpt_OptApiDefines_s            = '';
    my $Gpt_DriverConfigDefines_s      = '';

    my $Gpt_NotificationDefines_s      = '';
    my $Notification_nameTemplateFile_s = 'Gpt_Gtm_Notify.ht';
    my $Notification_nameGenFile_s      = 'Gpt_Gtm_Notify.h';
    my $Notification_contentsGenFile_s  = '';


    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
    # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);
    open(TEMPLATE, '<' . $dirSource_s . $Notification_nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$Notification_nameTemplateFile_s\" not found.");
    {
    # Read entire file at once
        local $/;
        $Notification_contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Fill out the Gpt Configuration of optional API services
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_DEINIT_API", '(STD_OFF)' );
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_NOTIFICATION_API", '(STD_OFF)' );
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_TIME_ELAPSED_API", '(STD_OFF)' );
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_TIME_REMAINING_API", '(STD_OFF)' );
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_VERSION_INFO_API", '(STD_OFF)' );
    $Gpt_OptApiDefines_s .= CreateDefine( "GPT_CFG_WAKEUP_FUNC_API", '(STD_OFF)' );

    # Fill out the Gpt Driver configuration
    $Gpt_DriverConfigDefines_s .= CreateDefine( "GPT_CFG_DEV_ERROR_DETECT", '(STD_OFF)' );
    $Gpt_DriverConfigDefines_s .= CreateDefine( "GPT_CFG_REPORT_WAKEUP_SOURCE", '(STD_OFF)' );
    $Gpt_DriverConfigDefines_s .= CreateDefine( "GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS", '0' );


    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/GPT_OPT_APS_SERV_CONFIG\/>/$Gpt_OptApiDefines_s/;
    $contentsGenFile_s =~ s/<\/GPT_DRIVER_CONFIG\/>/$Gpt_DriverConfigDefines_s/;
    $contentsGenFile_s =~ s/<\/GPT_SIGNAL_DEFINES\/>/$GptSignals_s/;

    # Insert the notification handlers
    $Notification_contentsGenFile_s  =~ s/<\/GPT_PBCONFIG_GPT_NOTIFICATION_PROTO\/>/$Gpt_PostBuild_Notification_Gpt_Header_s/;


    # Write the filled out template to the output file
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

    # Write the filled out template to the output notification file
    conf_process::GenerateFile($dirDestination_s . $Notification_nameGenFile_s, $Notification_contentsGenFile_s);


}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated c-file [IN]
# $_[2]: Destination directory for the generated h-file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
    my $dirSource_s                     = $_[0];
    my $dirCFiles_s                     = $_[1];
    my $Gtm_PostBuildConfigContainer_s  = $_[2];
    my $Gpt_PostBuild_Notification_Source_s = $_[3];

    my $nameTemplateFile_s              = 'Gpt_PBCfg.ct';
    my $nameGenFile_s                   = 'Gpt_PBCfg.c';
    my $contentsGenFile_s               = '';

    my $Notification_nameTemplateFile_s              = 'Gpt_Gtm_Notify.ct';
    my $Notification_nameGenFile_s                   = 'Gpt_Gtm_Notify.c';
    my $Notifcation_contentsGenFile_s               = '';
    my $nameAction_s                    = (caller(1))[3] . "->" . (caller(0))[3];

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    open(TEMPLATE, '<' . $dirSource_s . $Notification_nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$Notification_nameTemplateFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $Notifcation_contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);


    $contentsGenFile_s =~ s/<\/GPT_PBCONFIG_CONTAINER\/>/$Gtm_PostBuildConfigContainer_s/;

    $Notifcation_contentsGenFile_s =~ s/<\/GPT_PBCONFIG_GPT_NOTIFICATIONS\/>/$Gpt_PostBuild_Notification_Source_s/;

    conf_process::GenerateFile($dirCFiles_s . $nameGenFile_s, $contentsGenFile_s);

    conf_process::GenerateFile($dirCFiles_s . $Notification_nameGenFile_s, $Notifcation_contentsGenFile_s);

}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated c-file [IN]
# $_[2]: Destination directory for the generated h-file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC_dummy
{
    my $dirSource_s                     = $_[0];
    my $dirCFiles_s                     = $_[1];

    #Assign all the variables to empty string
    my $Gtm_PostBuildConfigContainer_s  = '';
    my $Gpt_PostBuild_Notification_Source_s = '';

    my $nameTemplateFile_s              = 'Gpt_PBCfg.ct';
    my $nameGenFile_s                   = 'Gpt_PBCfg.c';
    my $contentsGenFile_s               = '';

    my $Notification_nameTemplateFile_s              = 'Gpt_Gtm_Notify.ct';
    my $Notification_nameGenFile_s                   = 'Gpt_Gtm_Notify.c';
    my $Notifcation_contentsGenFile_s                = '';
    my $nameAction_s                                 = (caller(1))[3] . "->" . (caller(0))[3];

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    open(TEMPLATE, '<' . $dirSource_s . $Notification_nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$Notification_nameTemplateFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $Notifcation_contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    $contentsGenFile_s =~ s/<\/GPT_PBCONFIG_CONTAINER\/>/$Gtm_PostBuildConfigContainer_s/;

    $Notifcation_contentsGenFile_s =~ s/<\/GPT_PBCONFIG_GPT_NOTIFICATIONS\/>/$Gpt_PostBuild_Notification_Source_s/;

    conf_process::GenerateFile($dirCFiles_s . $nameGenFile_s, $contentsGenFile_s);

    conf_process::GenerateFile($dirCFiles_s . $Notification_nameGenFile_s, $Notifcation_contentsGenFile_s);

}

sub GenerateConfigData
{
    my $ecucConfig_ph                   = $_[0];

    my $Gpt_PostBuildConfigContainer_s;
    my $Gpt_PostBuild_Gtm_ChannelConfig_s;
    my $Gpt_PostBuild_Gtm_Externs_s;
    my $Gpt_PostBuildReDef_s = "";
    my $Gpt_Signals;
    my $GptSignalCount = 0;
    my $SignalDefine_s;
    my $Gpt_PostBuild_Notification_Gpt_Header_s;
    my $Gpt_PostBuild_Notification_User_Header_s;
    my $Gpt_PostBuild_Notification_Source_s;
    my @gpt_Notifications_s;
    my %gpt_SignalNumberPerPB;
    my $gptSignalsPerPB_p;
    my @PbNames_a;

     # Create signal #define
    foreach my $Gpt_Signals (sort(keys(%$ecucConfig_ph)))
    {
        $SignalDefine_s .= CreateDefine( "GptConf_GptChannelConfiguration_".$Gpt_Signals, "$ecucConfig_ph->{$Gpt_Signals}[0]->{'GptChannelId'}");

        $GptSignalCount += 1;
    }

    $gptSignalsPerPB_p = GetPbCfgNames($ecucConfig_ph);

    $SignalDefine_s .= "\n".CreateDefine("GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS",$GptSignalCount);

    # get all postbuild names in a sorted manner
    @PbNames_a = sort( keys( %$gptSignalsPerPB_p ) );

    foreach my $PbName_s( @PbNames_a )
    {
        $PbName_s =~ m/^GptChannelConfigSet(.*)$/;
        my $PbVarName_s = $1;

        $Gpt_PostBuildConfigContainer_s .= "const Gpt_Prv_ChannelConfig_tst Gpt_Cfg_PbChannelConfig${PbVarName_s}_cast[GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS] =\n"
                                      .  "{\n"
                                      .  "    //Notification function pointer\n"
                                      .  "    //GptChannelId     Channel used/     GptChannelMode     GptChannelTickFrequency    Polarity    Idle state   Channel class\n"
                                      .  "            //                      active?                                 \n";

        $Gpt_PostBuild_Gtm_ChannelConfig_s .= "const Gpt_Prv_GtmChannelConfig_tst Gpt_Cfg_GtmPbChannelConfig${PbVarName_s}_cast[GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS] =\n"
                                      .  "{\n"
                                      .  "    // Timer    rba_Gtm_ChanId\n";

        #Denoting whether atleast one Signal is available for that PB.
        my $gpt_found_atleast_one_signal_in_pb = 0;

        foreach my $Signal_s (sort(keys(%$ecucConfig_ph)))
        {
            $gpt_found_atleast_one_signal_in_pb = 0;

            foreach my $SignalList_s (@{$ecucConfig_ph->{$Signal_s}})
            {
                my $enable_Wakup = uc($SignalList_s->{'GptEnableWakeup'});

                if ( ($SignalList_s->{'PostBuildCfg'} eq $PbName_s) )
                {

                    if ($SignalList_s->{'GptNotification'} eq '')
                    {
                        $Gpt_PostBuildConfigContainer_s .= "    {\n"
                                                .  "#if (GPT_CFG_NOTIFICATION_API == STD_ON)\n"
                                                .  "        (NULL_PTR),\n"
                                                .  "#endif\n";
                        $Gpt_PostBuild_Notification_User_Header_s .= "// NullPtr Notification\n";
                    }
                    else
                    {
                        my $Duplication_found = 0;

                        foreach my $gpt_notification (@gpt_Notifications_s)
                        {
                            if ($gpt_notification eq $Signal_s)
                            {
                                $Duplication_found = 1;
                            }

                        }

                        $Gpt_PostBuildConfigContainer_s .= "    {\n"
                                                .  "#if (GPT_CFG_NOTIFICATION_API == STD_ON)\n"
                                                .  "        (&$SignalList_s->{'GptNotification'}),\n"
                                                .  "#endif\n";

                        #Take the user handler as it is.
                        $Gpt_PostBuild_Notification_User_Header_s .= CreateUserNotificationHandlerPrototype($SignalList_s->{'GptNotification'});

                        #But the Gpt Handler should be for a unique name.
                        if ($Duplication_found == 0)
                        {

                            $Gpt_PostBuild_Notification_Gpt_Header_s .= CreateGptNotificationHandlerPrototype($Signal_s);
                            $Gpt_PostBuild_Notification_Source_s .= CreateGptNotificationHandler($Signal_s);

                            push @gpt_Notifications_s, $Signal_s;
                        }
                    }

                    # signal configured in current PostBuildCfg
                    $Gpt_PostBuildConfigContainer_s .= "         GptConf_GptChannelConfiguration_".$Signal_s.","
                                                    .  " TRUE,"
                                                    .  " $SignalList_s->{'GptChannelMode'},"
                                                    .  " $SignalList_s->{'GptChannelTickFrequency'},"
                                                    .  " $SignalList_s->{'GptChannelTickValueMax'},"
                                                    .  " $enable_Wakup        // $Signal_s\n"
                                                    .  "    },\n";

                    my $gtm_signal_name = '';

                    my $gtm_module_type = CheckGtmModuleType($SignalList_s->{'GtmModule'});

                    if($gtm_module_type eq '')
                    {
                        #Default is TOM
                        $gtm_module_type = 'TOM';

                        $gtm_signal_name = CreateGtmSignalName($Signal_s,$gtm_module_type);

                        $Gpt_PostBuild_Gtm_ChannelConfig_s .= "    { TRUE, "
                                                       .  "{ (uint32) $gtm_signal_name }, "
                                                       .  "$gtm_module_type,"
                                                       .  "TOM0,"
                                                       .  "CH0 "
                                                       .  "}, //$Signal_s\n";

                    }
                    else
                    {
                        $gtm_signal_name = CreateGtmSignalName($Signal_s,$gtm_module_type);

                        $Gpt_PostBuild_Gtm_ChannelConfig_s .= "    { TRUE, "
                                                       .  "{ (uint32) $gtm_signal_name }, "
                                                       .  "$gtm_module_type,"
                                                       .  "$SignalList_s->{'GtmModule'},"
                                                       .  "$SignalList_s->{'GtmChannel'}"
                                                       .  " }, //$Signal_s\n";
                    }



                    $gpt_found_atleast_one_signal_in_pb = 1;

                }



            }
            if ($gpt_found_atleast_one_signal_in_pb == 0)
            {
                    $Gpt_PostBuildConfigContainer_s .= "    {\n"
                                            .  "#if (GPT_CFG_NOTIFICATION_API == STD_ON)\n"
                                            .  "        (NULL_PTR),\n"
                                            .  "#endif\n";

                    # signal configured in current PostBuildCfg
                    $Gpt_PostBuildConfigContainer_s .= "         GptConf_GptChannelConfiguration_".$Signal_s.","
                                                    .  " FALSE,"
                                                    .  " GPT_CH_MODE_ONESHOT,"
                                                    .  " 0,"
                                                    .  " 0,"
                                                    .  " 0        // $Signal_s\n"
                                                    .  "    },\n";

                    $Gpt_PostBuild_Gtm_ChannelConfig_s .= "    { FALSE, "
                                                       .  "{ 0 }, "
                                                       .  "TOM, "
                                                       .  "TOM0, "
                                                       .  "CH0 "
                                                       .  "},//$Signal_s\n";

            }


        }

        $Gpt_PostBuildConfigContainer_s .= "};\n\n\n\n";

        $Gpt_PostBuild_Gtm_ChannelConfig_s .= "};\n\n\n\n";

        $Gpt_PostBuild_Gtm_ChannelConfig_s .= "const Gpt_ConfigType GptChannelConfigSet${PbVarName_s} =\n"
                                      .  "{\n"
                                      .  "    GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS,\n"
                                      .  "    Gpt_Cfg_PbChannelConfig".$PbVarName_s."_cast,\n"
                                      .  "    Gpt_Cfg_GtmPbChannelConfig".$PbVarName_s."_cast\n"
                                      .  "};\n";

        # create redefinition macro required for PostBuildSelectable configuration approach according to AR4.2.1
        if (scalar(@PbNames_a) > 1)
        {
            $Gpt_PostBuildReDef_s .= CreateDefine("Gpt_Config" . $PbVarName_s, $PbName_s);
        }
        else
        {
            # special treatment in case only one PB variant is present
            $Gpt_PostBuildReDef_s .= CreateDefine("Gpt_Config", $PbName_s);
        }

        $Gpt_PostBuild_Gtm_Externs_s .= "extern const Gpt_ConfigType GptChannelConfigSet${PbVarName_s};\n";
        $Gpt_PostBuild_Gtm_Externs_s .= "extern const Gpt_Prv_ChannelConfig_tst Gpt_Cfg_PbChannelConfig${PbVarName_s}_cast[GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS];\n";
        $Gpt_PostBuild_Gtm_Externs_s .= "extern const Gpt_Prv_GtmChannelConfig_tst Gpt_Cfg_GtmPbChannelConfig${PbVarName_s}_cast[GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS];\n";
        $Gpt_PostBuild_Gtm_ChannelConfig_s .= "\n\n\n\n";

    }


    $Gpt_PostBuildConfigContainer_s .= $Gpt_PostBuild_Gtm_ChannelConfig_s;

    $SignalDefine_s .= "\n\n" . $Gpt_PostBuildReDef_s . "\n\n";

    $Gpt_PostBuild_Gtm_Externs_s .= "\n\n";

    $SignalDefine_s .= $Gpt_PostBuild_Gtm_Externs_s;

    $Gpt_PostBuild_Notification_Gpt_Header_s .= "\n\n";
    $Gpt_PostBuild_Notification_Gpt_Header_s .= $Gpt_PostBuild_Notification_User_Header_s;

    return $Gpt_PostBuildConfigContainer_s, $SignalDefine_s, $Gpt_PostBuild_Notification_Gpt_Header_s, $Gpt_PostBuild_Notification_Source_s;

}

sub GetConfigOfOptApiServ
{
    # Store supplied information and declare result hash
    my $ecuc_ph      = $_[0];
    my %result_h;
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Get general information from ECUC values
    my $ecucConfigOfOptApiServ_ph = $ecuc_ph->{'GptConfigurationOfOptApiServices'};
    if (!defined($ecucConfigOfOptApiServ_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptConfigurationOfOptApiServices section found in ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }


    # Validate and store the GptDeinitApi switch
    my $ecucGptDeinitApi_ph = $ecucConfigOfOptApiServ_ph->{'GptDeinitApi'};
    if (!defined($ecucGptDeinitApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptConfigurationOfOptApiServices->GptDeinitApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $result_h{'GptDeinitApi'} = conf_process::GetBoolean($ecucGptDeinitApi_ph->{'content'}, 'GptDeinitApi', 'GptConfigurationOfOptApiServices');

    # Validate and store the GptEnableDisableNotificationApi switch
    my $ecucGptEnableDisableNotificationApi_ph = $ecucConfigOfOptApiServ_ph->{'GptEnableDisableNotificationApi'};
    if (!defined($ecucGptEnableDisableNotificationApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptConfigurationOfOptApiServices->GptEnableDisableNotificationApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $result_h{'GptEnableDisableNotificationApi'} = conf_process::GetBoolean($ecucGptEnableDisableNotificationApi_ph->{'content'}, 'GptEnableDisableNotificationApi', 'GptConfigurationOfOptApiServices');

    # Validate and store the GptTimeElapsedApi switch
    my $ecucGptTimeElapsedApi_ph = $ecucConfigOfOptApiServ_ph->{'GptTimeElapsedApi'};
    if (!defined($ecucGptTimeElapsedApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptConfigurationOfOptApiServices->GptTimeElapsedApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $result_h{'GptTimeElapsedApi'} = conf_process::GetBoolean($ecucGptTimeElapsedApi_ph->{'content'}, 'GptTimeElapsedApi', 'GptConfigurationOfOptApiServices');


    # Validate and store the GptTimeRemainingApi switch
    my $ecucGptTimeRemainingApi_ph = $ecucConfigOfOptApiServ_ph->{'GptTimeRemainingApi'};
    if (!defined($ecucGptTimeRemainingApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptConfigurationOfOptApiServices->GptTimeRemainingApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $result_h{'GptTimeRemainingApi'} = conf_process::GetBoolean($ecucGptTimeRemainingApi_ph->{'content'}, 'GptTimeRemainingApi', 'GptConfigurationOfOptApiServices');

    # Validate and store the GptVersionInfoApi switch
    my $ecucGptVersionInfoApi_ph = $ecucConfigOfOptApiServ_ph->{'GptVersionInfoApi'};
    if (!defined($ecucGptVersionInfoApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptConfigurationOfOptApiServices->GptVersionInfoApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $result_h{'GptVersionInfoApi'} = conf_process::GetBoolean($ecucGptVersionInfoApi_ph->{'content'}, 'GptVersionInfoApi', 'GptConfigurationOfOptApiServices');

    # Validate and store the GptWakeupFunctionalityApi switch
    my $ecucGptWakeupFunctionalityApi_ph = $ecucConfigOfOptApiServ_ph->{'GptWakeupFunctionalityApi'};
    if (!defined($ecucGptWakeupFunctionalityApi_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptConfigurationOfOptApiServices->GptWakeupFunctionalityApi setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $result_h{'GptWakeupFunctionalityApi'} = conf_process::GetBoolean($ecucGptWakeupFunctionalityApi_ph->{'content'}, 'GptWakeupFunctionalityApi', 'GptConfigurationOfOptApiServices');


    return %result_h;


}

sub GetDriverConfig
{
    # Store supplied information and declare result hash
    my $ecuc_ph      = $_[0];
    my %result_h;
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Get general information from ECUC values
    my $ecucGptDriverConfig_ph = $ecuc_ph->{'GptDriverConfiguration'};
    if (!defined($ecucGptDriverConfig_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptDriverConfiguration section found in ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }

    # Get general information from ECUC values
    my $ecucGptDevErrorDetect_ph = $ecucGptDriverConfig_ph->{'GptDevErrorDetect'};
    if (!defined($ecucGptDevErrorDetect_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptDriverConfiguration->GptDevErrorDetect setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $result_h{'GptDevErrorDetect'} = conf_process::GetBoolean($ecucGptDevErrorDetect_ph->{'content'}, 'GptDevErrorDetect', 'GptDriverConfiguration');

    my $ecucGptReportWakeupSource_ph = $ecucGptDriverConfig_ph->{'GptReportWakeupSource'};
    if (!defined($ecucGptReportWakeupSource_ph))
    {
        conf_process::Exit(
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No GptDriverConfiguration->GptReportWakeupSource setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n");
    }
    $result_h{'GptReportWakeupSource'} = conf_process::GetBoolean($ecucGptReportWakeupSource_ph->{'content'}, 'GptReportWakeupSource', 'GptDriverConfiguration');

    return %result_h;

}

sub GetConfig
{
    my $ecuc_ph      = $_[0];
    my $ConfigOfOptApiServ_h = $_[1];

    my %Gpt_GtmInfo_h;
    my $ecucConfig_ph;

    # Get config set information from ECUC values
    $ecucConfig_ph = $ecuc_ph->{'GptChannelConfigSet'}; # array of configsets

    Gpt_CheckChannelConfigData($ecucConfig_ph,"GENARATE",$ConfigOfOptApiServ_h);

    # both hashes will be filled, one implemented as return value, the other as reference parameter
    (my %GptChanSortStruct_h) = Gpt_CreateOutputStruct($ecucConfig_ph, \%Gpt_GtmInfo_h);

    return %GptChanSortStruct_h;
}

#----------------------------------------------------------------------------------------------------------------------
# CalcGptInfoAndChanSortStruct:
#
# Parameters:
# $_[0]: $ecucConfig_ph [IN]
# $_[1]: $Gpt_GtmInfo_ph [IN, OUT] reference to hash of Gtm push structure that will be filled here
# Return:
# %GptChanSortStruct_h:  Hash of all channels containing arrays of PBVar values
#----------------------------------------------------------------------------------------------------------------------
sub Gpt_CreateOutputStruct
{
    my $ecucConfig_ph = $_[0];
    my $Gpt_GtmInfo_ph = $_[1]; #Reference of the Gtm channel structure that would be pushed later

    my $loop_count_s = 0;
    my $ReturnError='';
    my %GptChanSortStruct_h;

    my $resource_list = 0;

    my @Gpt_Configured_Signals_per_PB;


    my $nameAction_s = 'Gpt_Forward';

    %$Gpt_GtmInfo_ph = (
        'rba_Gtm__KEY'  => {'content' => 'rba_Gtm'},
        );

    # Loop over all available PostBuild configurations, means each array index
    foreach my $ecucPostBuildConfig_ph (@$ecucConfig_ph)
    {
        my @GptTomList;
        my $PbVarName_s = $ecucPostBuildConfig_ph->{'GptChannelConfigSet__KEY'}{'content'};

        $PbVarName_s =~ m/^GptChannelConfigSet(.*)$/;
        $PbVarName_s = $1;

        @Gpt_Configured_Signals_per_PB = ();

        # Loop over all available Gtm channel configurations
        foreach my $ecucGptChannel_ph (@{$ecucPostBuildConfig_ph->{'GptChannelConfiguration'}}) # array of channel information
        {
            my $clock_number = 0;
            my $clock_resolution;
            my $gtm_ctrl_reg = 0;
            my $MaxPeriod;

            my $irq_name = "Gpt_Irq_$ecucGptChannel_ph->{'GptChannelConfiguration__KEY'}{'content'}";
            my $irq_key = "$ecucGptChannel_ph->{'GptChannelConfiguration__KEY'}{'content'}_IRQ";
            my $timer_module;

            my $GptChannelMode;
            my $GptTickFrequency;
            my $GptFxClk;
            my $GptCtrlVal;
            my $GptTomMod;
            my $GptTomCh;
            my $GtmModuleType;

            my $ecucGptChannel_ShortName_s = $ecucGptChannel_ph->{'GptChannelConfiguration__KEY'}{'content'};

            foreach my $gpt_signal_temp (@Gpt_Configured_Signals_per_PB)
            {
                if($gpt_signal_temp eq $ecucGptChannel_ShortName_s)
                {
                    conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    Duplicate GptChannelId !\n".
                                  "#\n".
                                  "#    Location: $ecucPostBuildConfig_ph->{GptChannelConfigSet__KEY}->{content}, signal $ecucGptChannel_ph->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#\n");
                }

            }


            push @Gpt_Configured_Signals_per_PB, $ecucGptChannel_ShortName_s;

            $GptChannelMode = $ecucGptChannel_ph->{'GptChannelMode'}{'content'};
            $GptTickFrequency = $ecucGptChannel_ph->{'GptChannelTickFrequency'}{'content'};

            #Getting the Gtm Timer type.
            $GtmModuleType = CheckGtmModuleType($ecucGptChannel_ph->{'rba_GtmModule'}{'content'});

            #Calculating A/TOM control register value.
            if($GtmModuleType eq 'TOM')
            {
                if ($GptTickFrequency eq '40000000')
                {

                        $clock_number = 0;

                }
                elsif ($GptTickFrequency eq '2500000')
                {

                        $clock_number = 1;

                }
                elsif ($GptTickFrequency eq '156250')
                {

                        $clock_number = 2;

                }
                elsif ($GptTickFrequency eq '9760')
                {

                        $clock_number = 3;

                }
                elsif ( $GptTickFrequency eq '610' )
                {

                        $clock_number = 4;

                }

                if ( $GptChannelMode eq 'GPT_CH_MODE_CONTINUOUS' )
                {
                    #Do nothing.
                }
                elsif ( $GptChannelMode eq 'GPT_CH_MODE_ONESHOT' )
                {
                    $GptCtrlVal |=   ( 1    << 26 );
                }

            }
            #Only Clock 1 = 2.5MHz, Clock4 = 610.3515625 Hz and Clock5 = 38.14697265625 Hz are available.
            elsif($GtmModuleType eq 'ATOM')
            {
                if ($GptTickFrequency eq '40000000')
                {
                    $clock_number = 0;

                }
                elsif ($GptTickFrequency eq '20000000')
                {

                    $clock_number = 1;

                }
                elsif ($GptTickFrequency eq '2500000')
                {

                    $clock_number = 2;

                }
                elsif ($GptTickFrequency eq '80000000')
                {

                    $clock_number = 3;

                }
                elsif ($GptTickFrequency eq '610')
                {

                    $clock_number = 4;

                }

                if ( $GptChannelMode eq 'GPT_CH_MODE_CONTINUOUS')
                {
                    #Do nothing.
                }
                elsif ( $GptChannelMode eq 'GPT_CH_MODE_ONESHOT')
                {
                    $GptCtrlVal |=   ( 1    << 26 );
                }

            }

            $GptCtrlVal += ($clock_number) * 4096 ; #CLK_SRC_SR, Shifting the bit position by 12 (4096 = 2^12).

            $GptCtrlVal += 2; # ATOM Signal Output Mode PWM (SOMP)

            $GptCtrlVal |= ( 1 << 24 ); #TRIG_[x] is TRIG_CCU0

            if ( ($ecucGptChannel_ph->{'rba_GtmModule'}{'content'} eq '' ) or
                 ($ecucGptChannel_ph->{'rba_GtmChannel'}{'content'} eq '' ) )
                 {
                    push @GptTomList,
                    {
                            'rba_Gtm_Tom__KEY'          => {'content' => $ecucGptChannel_ShortName_s},
                            'rba_Gtm_Tom_4a_Ctrl'       => {'content' => $GptCtrlVal},
                            'rba_Gtm_Tom_4b_Cn0'        => {'content' => '0'},
                            'rba_Gtm_Tom_4c_Cm0'        => {'content' => '0'},
                            'rba_Gtm_Tom_4d_Sr0'        => {'content' => '0'},
                            'rba_Gtm_Tom_4e_Cm1'        => {'content' => '0'},
                            'rba_Gtm_Tom_4f_Sr1'        => {'content' => '0'},
                            'rba_Gtm_Tom_1_Irq'         => {
                                'rba_Gtm_Tom_1_Irq__KEY'    => {'content' => 'Gpt_Irq'},
                                'rba_Gtm_Tom_IrqId'         => {'content' => $ecucGptChannel_ShortName_s."Irq_Id"},
                                'rba_Gtm_Tom_IrqType'       => {'content' => 'yes'}
                                                            }
                        };
                 }
            else
            {

                    push @GptTomList,
                    {
                        'rba_Gtm_Tom__KEY'          => {'content' => $ecucGptChannel_ShortName_s},
                        'rba_Gtm_Tom_2_Module'      => {'content' => $ecucGptChannel_ph->{'rba_GtmModule'}{'content'}},
                        'rba_Gtm_Tom_3_Channel'     => {'content' => $ecucGptChannel_ph->{'rba_GtmChannel'}{'content'}},
                        'rba_Gtm_Tom_4a_Ctrl'       => {'content' => $GptCtrlVal},
                        'rba_Gtm_Tom_4b_Cn0'        => {'content' => '0'},
                        'rba_Gtm_Tom_4c_Cm0'        => {'content' => '0'},
                        'rba_Gtm_Tom_4d_Sr0'        => {'content' => '0'},
                        'rba_Gtm_Tom_4e_Cm1'        => {'content' => '0'},
                        'rba_Gtm_Tom_4f_Sr1'        => {'content' => '0'},
                        'rba_Gtm_Tom_1_Irq'         => {
                            'rba_Gtm_Tom_1_Irq__KEY'    => {'content' => 'Gpt_Irq'},
                            'rba_Gtm_Tom_IrqId'         => {'content' => $ecucGptChannel_ShortName_s."Irq_Id"},
                            'rba_Gtm_Tom_IrqType'       => {'content' => 'yes'}
                                                        }
                    };
            }

            if (!defined($ecucGptChannel_ph->{'GptNotification'}{'content'}))
            {
                $ecucGptChannel_ph->{'GptNotification'}{'content'} = '';
            }

            push(   @{$GptChanSortStruct_h{$ecucGptChannel_ShortName_s}},
                    {
                    'GptChannelId'          => $ecucGptChannel_ph->{'GptChannelId'}{'content'},
                    'PostBuildCfg'          => $ecucPostBuildConfig_ph->{'GptChannelConfigSet__KEY'}{'content'},
                    'PbCfg_Module'          => $ecucGptChannel_ph->{'Module'},
                    'PbCfg_FileRef'         => $ecucGptChannel_ph->{'FileRef'},
                    'GptChannelMode'        => $ecucGptChannel_ph->{'GptChannelMode'}{'content'},
                    'GptChannelTickFrequency'   => $ecucGptChannel_ph->{'GptChannelTickFrequency'}{'content'},
                    'GptChannelTickValueMax'  => $ecucGptChannel_ph->{'GptChannelTickValueMax'}{'content'},
                    'GptEnableWakeup'   => $ecucGptChannel_ph->{'GptEnableWakeup'}{'content'},
                    'GptNotification'   => $ecucGptChannel_ph->{'GptNotification'}{'content'},
                    'GptChannelClkSrcRef'       => $ecucGptChannel_ph->{'GptChannelClkSrcRef'}{'content'},
                    'GtmModule'                 => $ecucGptChannel_ph->{'rba_GtmModule'}{'content'},
                    'GtmChannel'                => $ecucGptChannel_ph->{'rba_GtmChannel'}{'content'}
                    }
                );


            $$Gpt_GtmInfo_ph{'rba_Gtm_Config'}[$loop_count_s]->{rba_Gtm_Config__KEY}{'content'} = "rba_Gtm_Config$PbVarName_s";

            push (@{$$Gpt_GtmInfo_ph{'rba_Gtm_Config'}[$loop_count_s]->{rba_Gtm_Tom}}, @GptTomList);

            $loop_count_s +=1;
        }

    }

    return(%GptChanSortStruct_h);

}

sub Gpt_CheckChannelConfigData
{
    my $nameAction_s = 'Gpt_Forward';

    my $Config_ph          = $_[0];
    my $BuildPhase         = $_[1];
    my $ConfigOfOptApiServ_h = $_[2];
	my @Gpt_Channel_Tick_Frequency = ('80000000',
                                      '40000000',
                                      '20000000',
                                      '2500000',
                                      '156250',
                                      '9760',
                                      '610');

	my $Notifications_Found;
    $Notifications_Found = 0;

    my $ErrorString_s="-----------------------------------------\n";

    foreach my $PbCfg_s (@{$Config_ph}) # get each array element [0], [1], ...
    {

        foreach my $Channel_h (@{$PbCfg_s->{GptChannelConfiguration}}) # get each array element [0], [1], ...
        {
            if ($BuildPhase eq "PREPARE")
            {
                if (exists $Channel_h->{GptChannelId}->{content})
                {
                    conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    GptChannelId would be configured internally by Gpt module.\n".
                                  "#\n".
                                  "#    Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#\n");

                }

            }


            if (!(exists $Channel_h->{GptChannelMode}->{content}))
            {
                conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    GptChannelMode missing.\n".
                                  "#\n".
                                  "#    Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#\n");
            }
            else
            {
                if (!(($Channel_h->{'GptChannelMode'}{'content'} eq 'GPT_CH_MODE_CONTINUOUS') or
                      ($Channel_h->{'GptChannelMode'}{'content'} eq 'GPT_CH_MODE_ONESHOT') ) )
                {
                    conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    GptChannelMode invalid data.\n".
                                  "#\n".
                                  "#    Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#    Valid options are:\n".
                                  "#        GPT_CH_MODE_CONTINUOUS\n".
                                  "#        GPT_CH_MODE_ONESHOT\n".
                                  "#You configured $Channel_h->{'GptChannelMode'}{'content'}\n".
                                  "#\n");

                }

            }


            if (!(exists $Channel_h->{GptChannelTickFrequency}->{content}))
            {
                conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    GptChannelTickFrequency missing\n".
                                  "#\n".
                                  "#    Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#\n");

            }
            else
            {
                my @grep_out = grep(/$Channel_h->{GptChannelTickFrequency}->{content}/,@Gpt_Channel_Tick_Frequency);

                if(@grep_out)
                {
                  # No problem
                     }
                     else
                     {
                        conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    GptChannelTickFrequency invalid.\n".
                                  "#\n".
                                  "#    Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#    Valid Options are:\n".
                                  "#        80000000\n".
								  "#        40000000\n".
								  "#        20000000\n".
                                  "#        2500000\n".
                                  "#        156250\n".
                                  "#        9760\n".
                                  "#        610\n".
                              "#    You have configured $Channel_h->{GptChannelTickFrequency}->{content}\n".
                                  "#\n");

                     }

            }

            if (!(exists $Channel_h->{GptChannelTickValueMax}->{content}))
            {
                conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    GptChannelTickValueMax missing.\n".
                                  "#\n".
                                  "#    Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#\n");

            }
            else
            {
                if ( int($Channel_h->{GptChannelTickValueMax}->{content}) > 16777215 )
                {
                    conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    GptChannelTickValueMax invalid.\n".
                                  "#\n".
                                  "#    Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#    Maximum value is 16777215\n".
                                  "#    You configured $Channel_h->{GptChannelTickValueMax}->{content}\n".
                                  "#\n");
                }

            }



            if (!(exists $Channel_h->{GptEnableWakeup}->{content}))
            {
                conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    GptEnableWakeup missing.\n".
                                  "#\n".
                                  "#    Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#\n");

            }
            else
            {
                 if ( ( lc($Channel_h->{GptEnableWakeup}->{content}) eq 'true' ) or
                      ( lc($Channel_h->{GptEnableWakeup}->{content}) eq 'false' ) )
                     {
                        $Channel_h->{GptEnableWakeup}->{content} = lc ($Channel_h->{GptEnableWakeup}->{content});
                     }
                     else
                     {
                        conf_process::Exit(
                                  "#\n".
                                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                                  "#\n".
                                  "#    GptEnableWakeup invalid value.\n".
                                  "#\n".
                                  "#    Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfiguration__KEY}->{content} \n".
                                  "#    Valid Options are:\n".
                                  "#        true\n".
                                  "#        false\n".
                                  "#You configured $Channel_h->{GptEnableWakeup}->{content}\n".
                                  "#\n");
                     }

            }



            if (!(exists $Channel_h->{GptNotification}->{content}))
            {


            }
            else
            {
                $Notifications_Found++;
            }


            if ((exists $Channel_h->{GptWakeupConfiguration}->{content}))
            {
                $ErrorString_s .= "ERROR: GptChannelClkSrcRef missing.\n".
                                  "Location: $PbCfg_s->{GptChannelConfigSet__KEY}->{content}, signal $Channel_h->{GptChannelConfigSet__KEY}->{content} \n".
                                  "in file: $Channel_h->{FileRef} \n-----------------------------------------\n";


            }

            if (!(exists $Channel_h->{rba_GtmChannel}->{content}))
            {

                $Channel_h->{rba_GtmChannel}->{content} = '';

            }

            if (!(exists $Channel_h->{rba_GtmModule}->{content}))
            {

                $Channel_h->{rba_GtmModule}->{content} = '';

            }

        }
    }

    #No Notification but GptEnableDisableNotificationApi is enabled.
    if( defined( $ConfigOfOptApiServ_h ) )
    {
             if ($ConfigOfOptApiServ_h->{GptEnableDisableNotificationApi})
             {
                if ($Notifications_Found == 0)
                {
                 conf_process::Exit(
                              "#\n".
                              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                              "#\n".
                              "#     GptEnableDisableNotificationApi has been enabled in Gpt Configuration of optional API services.\n".
                              "#     But no notification API has been configured in any of the Channels\n".
                              "#\n");
                }

              }
              else
              {
                if ($Notifications_Found > 0)
                {
                conf_process::Exit(
                              "#\n".
                              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n".
                              "#\n".
                              "#     Global Notification has been disabled in Gpt Configuration of optional API services.\n".
                              "#     But atleast one Notification API has been configured in any of the Channels\n".
                              "#     Please enable the GptEnableDisableNotificationApi flag in  Gpt Configuration of optional API services.".
                              "#\n");
                }

              }
    }

    return $ErrorString_s;
}

sub Gpt_CheckGptConfigOfOptApiServices
{
    my $Config_ph          = $_[0];
    my $ErrorString_s="-----------------------------------------\n";

    if (!(exists $Config_ph->{'GptDeinitApi'}{content}) )
    {
        {

                $Config_ph->{'GptDeinitApi'}{content} = 'FALSE';

        }

    }

    if (!(exists $Config_ph->{'GptEnableDisableNotificationApi'}{content}) )
    {
        {

                $Config_ph->{'GptEnableDisableNotificationApi'}{content} = 'FALSE';

        }

    }

    if (!(exists $Config_ph->{'GptTimeElapsedApi'}{content}) )
    {
        {

                $Config_ph->{'GptTimeElapsedApi'}{content} = 'FALSE';

        }

    }

    if (!(exists $Config_ph->{'GptTimeRemainingApi'}{content}) )
    {
        {

                $Config_ph->{'GptTimeRemainingApi'}{content} = 'FALSE';

        }

    }

    if (!(exists $Config_ph->{'GptVersionInfoApi'}{content}) )
    {
        {

                $Config_ph->{'GptVersionInfoApi'}{content} = 'FALSE';

        }

    }

    if (!(exists $Config_ph->{'GptWakeupFunctionalityApi'}{content}) )
    {
        {

                $Config_ph->{'GptWakeupFunctionalityApi'}{content} = 'FALSE';

        }

    }

}

sub Gpt_CheckGptDriverConfiguration
{
    my $Config_ph          = $_[0];
    my $ErrorString_s="-----------------------------------------\n";
    my $GptclockrefPoint_hp;

    if (!(exists $Config_ph->{'GptDevErrorDetect'}{content}) )
    {

            $Config_ph->{'GptDevErrorDetect'}{content} = 'FALSE';

    }

    if (!(exists $Config_ph->{'GptReportWakeupSource'}{content}) )
    {

            $Config_ph->{'GptReportWakeupSource'}{content} = 'FALSE';

    }


}

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # ToDo since BCT dos not print the path to file where the error occured it might be usefull to have the full path available here
    #use File::Basename;
    # return name of component file
    #return basename(__FILE__)
    return __FILE__;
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

    return sprintf( "#define %-40s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate Unique Gpt signal name.
#
# Parameters:
# $_[0]: Name of the define to be generated
#
#----------------------------------------------------------------------------------------------------------------------
sub CreateGptUniqueSignalName {
    my $name_s  = shift();

    return "GptConf_GptChannelConfiguration_".$name_s;
}


#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate Unique Gpt Notification name.
#
# Parameters:
# $_[0]: Name of the define to be generated
#
#----------------------------------------------------------------------------------------------------------------------
sub CreateGptUniqueNotificationSignalName {
    my $name_s  = shift();

    return "Gpt_Notification_channel_".$name_s;
}


#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate Gpt unique Notification ISRs.
# These ISRs needs to be configured in the OS
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#----------------------------------------------------------------------------------------------------------------------
sub CreateGptNotificationHandler {
    my $Signal_name = shift();

    my $Notifcation_Handler_s = "\n//Gpt Notification handler for the signal, ".$Signal_name.
                                "\nvoid ".CreateGptUniqueNotificationSignalName($Signal_name)."( void )".
                                "\n{".
                                "\n    Gpt_Notification_Generic(".CreateGptUniqueSignalName($Signal_name).");".
                                "\n}\n\n";
    return $Notifcation_Handler_s;
}


sub CreateGptNotificationHandlerPrototype{
    my $Signal_name = shift();

    return "void ".CreateGptUniqueNotificationSignalName($Signal_name)."( void );\n";
}

sub CreateUserNotificationHandlerPrototype{
    my $UserNotification = shift();

    return "void ".$UserNotification."( void );\n";
}



#----------------------------------------------------------------------------------------------------------------------
# GetPbCfgNames: Returns a sorted array of all known PostBuild names
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetPbCfgNames
{
    my $ecucConfig_ph = $_[0];
    my %FoundPbCfg;
    my $numberOfSignals = 1;

    foreach my $ecucConfiguredSignals_s (keys(%{$ecucConfig_ph}))
    {
        foreach my $DataSetConfig_h (@{$ecucConfig_ph->{$ecucConfiguredSignals_s}})
        {
           $FoundPbCfg{$DataSetConfig_h->{'PostBuildCfg'}} += 1;
        }

        $numberOfSignals++;
    }

   # return ( [sort(keys(%FoundPbCfg))],\%FoundPbCfg );
   return (\%FoundPbCfg );
}

#----------------------------------------------------------------------------------------------------------------------
# CreateOptionString: Returns a string suitable to print in the help
#  with the paramters it contains.
# Parameters:
# $_[0]: Reference to Parameter array.
#----------------------------------------------------------------------------------------------------------------------

sub CreateOptionString
{
    my $parameter_array = shift();
    my $parameter_string;

    foreach my $entry (@$parameter_array)
    {
        $parameter_string .= "#        ";
        $parameter_string .= $entry;
        $parameter_string .= "\n";
    }

    return  $parameter_string;
}


#----------------------------------------------------------------------------------------------------------------------
# CheckGtmModuleType: Returns a whether ATOM or TOM
#  with the paramters it contains.
# Parameters:
# $_[0]: Reference to Parameter array.
#----------------------------------------------------------------------------------------------------------------------
sub CheckGtmModuleType
{
    my $gtmModule = shift();
    my $gtmModuleType = '';

	# ATOM modules in the GTM
	my @Gtm_Timer_ATOM_Modules = ('ATOM0',
                                  'ATOM1',
                                  'ATOM2',
                                  'ATOM3',
                                  'ATOM4');

    # TOM modules in the TOM
	my @Gtm_Timer_TOM_Modules = ('TOM0',
								 'TOM1',
								 'TOM2',
								 'TOM3');

	my @grep_out = grep(/^$gtmModule$/,@Gtm_Timer_ATOM_Modules);

    if(@grep_out)
    {
        $gtmModuleType =  "ATOM";
    }
    else
    {
        @grep_out = grep(/^$gtmModule$/,@Gtm_Timer_TOM_Modules);

        if(@grep_out)
        {
            $gtmModuleType = "TOM";
        }

    }

    return  $gtmModuleType;

}

#----------------------------------------------------------------------------------------------------------------------
# CheckGtmModuleType: Returns a whether ATOM or
#  with the paramters it contains.
# Parameters:
# $_[0]: Reference to Parameter array.
#----------------------------------------------------------------------------------------------------------------------

sub CreateGtmSignalName
{
    my $gpt_signal = shift();
    my $gtm_timer_type = shift();
    my $gtm_signal = '';

    if ($gtm_timer_type eq 'ATOM')
    {
        $gtm_signal = "rba_Gtm_Atom_".$gpt_signal;
    }
    elsif ($gtm_timer_type eq 'TOM')
    {
        $gtm_signal = "rba_Gtm_Tom_".$gpt_signal;
    }

    return $gtm_signal;
}

#----------------------------------------------------------------------------------------------------------------------
# CreateGptSignalListPerPB: Returns the Gpt Signals per PB.
#
# Parameters:
# $_[0]: Reference to Gpt Signal Array.
#----------------------------------------------------------------------------------------------------------------------
sub CreateGptSignalListPerPB
{
    my $gpt_signal_array_hp = shift();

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
