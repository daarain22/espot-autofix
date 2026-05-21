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


package rba_CalWup_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

my $opt_debug = 0;

#----------------------------------------------------------------------------------------------------------------------
#
# whoami
#
#----------------------------------------------------------------------------------------------------------------------
sub Whoami
{

}

#----------------------------------------------------------------------------------------------------------------------
#
# GetHash test function
#
#----------------------------------------------------------------------------------------------------------------------
sub GetHash
{
    my %rba_CalWup_ConfNode_h  = ();           # Hash containing the parsing data for rba_CalWup

    #print "rba_CalWup is: $path_scripts_s\n";

    # get rba_CalWup branch of configuration tree
    $rba_CalWup_ConfNode_h{rba_CalWup} = conf_process::Pop("rba_CalWup");
    #conf_process::CreateDumpFile("c:/temp/parse.txt_CalWup", "rba_CalWup");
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

    # rba_CalWup_DevErrorDetect
    if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_DevErrorDetect}{content})
    {
        $$ecuc_ph{rba_CalWup_General}{rba_CalWup_DevErrorDetect}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_General}{rba_CalWup_DevErrorDetect}{content}) == 1)
        {
            $GeneralConfig_h{DevErrorDetect} = 'STD_ON';
        }
        else
        {
            $GeneralConfig_h{DevErrorDetect} = 'STD_OFF';
        }
    }
    else
    {
        $GeneralConfig_h{DevErrorDetect} = 'STD_OFF';
    }
    # rba_CalWup_VersionInfoApi
    if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_VersionInfoApi}{content})
    {
        $$ecuc_ph{rba_CalWup_General}{rba_CalWup_VersionInfoApi}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_General}{rba_CalWup_VersionInfoApi}{content}) == 1)
        {
            $GeneralConfig_h{VersionInfoApi} = 'STD_ON';
        }
        else
        {
            $GeneralConfig_h{VersionInfoApi} = 'STD_OFF';
        }
    }
    else
    {
        $GeneralConfig_h{VersionInfoApi} = 'STD_OFF';
    }
    # rba_CalWup_Enable
    if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_Enable}{content})
    {
        $$ecuc_ph{rba_CalWup_General}{rba_CalWup_Enable}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_General}{rba_CalWup_Enable}{content}) == 1)
        {
            $GeneralConfig_h{CalWupEnable} = 'STD_ON';
        }
        else
        {
            $GeneralConfig_h{CalWupEnable} = 'STD_OFF';
        }
    }
    else
    {
        $GeneralConfig_h{CalWupEnable} = 'STD_OFF';
    }
    # rba_CalWup_DebugEn
    if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_DebugEn}{content})
    {
        $$ecuc_ph{rba_CalWup_General}{rba_CalWup_DebugEn}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_General}{rba_CalWup_DebugEn}{content}) == 1)
        {
            $GeneralConfig_h{CalWupDebugEnable} = 'STD_ON';
        }
        else
        {
            $GeneralConfig_h{CalWupDebugEnable} = 'STD_OFF';
        }
    }
    else
    {
        $GeneralConfig_h{CalWupDebugEnable} = 'STD_OFF';
    }
    # rba_CalWup_WDAEn
    if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_WDAEnable}{content})
    {
        $$ecuc_ph{rba_CalWup_General}{rba_CalWup_WDAEnable}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_General}{rba_CalWup_WDAEnable}{content}) == 1)
        {
            $GeneralConfig_h{CalWupWDAEnable} = 'STD_ON';
        }
        else
        {
            $GeneralConfig_h{CalWupWDAEnable} = 'STD_OFF';
        }
    }
    else
    {
        $GeneralConfig_h{CalWupWDAEnable} = 'STD_OFF';
    }
    # Module Etks present?
    if (conf_process::IsModuleExistent("rba_Etks"))
    {
        $GeneralConfig_h{EtksPresent} = 'STD_ON';
    }
    else
    {
        $GeneralConfig_h{EtksPresent} = 'STD_OFF';
    }


    # rba_CalWup User Defined Callback function.
    # Check whether User defined Callback functionality is True or False.
    if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkEn}{content})
    {
        $$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkEn}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkEn}{content}) == 1)
        {
         # Check if User Callback function for CalWup Exit exists.
         if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkFunc1})
          {

             # Check includes for the function is existing
             if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkFuncHeader1})
            {

              #Check rba_CalWup_CbkFunc1 is not empty
              if ($$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkFunc1}{content} ne "")
               {
                $GeneralConfig_h{CbkFunc1} = $$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkFunc1}{content};
               }
              else
               {
                conf_process::Exit("rba_CalWup_CbkFunc1 is empty.");
               }


              # Check rba_CalWup_CbkFuncHeader1 is not empty
              if ($$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkFuncHeader1}{content} ne "")
              {
               # Check rba_CalWup_CbkCustomFuncHeader1 is configured with .h at end
               if ($$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkFuncHeader1}{content} =~ m/(.*).h/imsg)
               {
                $GeneralConfig_h{CbkFuncHeader1} = $$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkFuncHeader1}{content};
               }
               else
               {
                 conf_process::Exit("rba_CalWup_CbkFuncHeader1 is configured without .h.");
               }
              }

             else
              {
               conf_process::Exit("rba_CalWup_CbkFuncHeader1 is empty.");
              }
                    #  if something is going wrong in the configuration, the configuration is stopped before
                     $GeneralConfig_h{rba_CalWup_CbkEn} = 'STD_ON';
            }
             else
              {
               $GeneralConfig_h{rba_CalWup_CbkEn} = 'STD_OFF';
               conf_process::Exit("rba_CalWup_CbkFunc1 is specified but rba_CalWup_CbkFuncHeader1 not.");
              }
            }
        else
            {
            $GeneralConfig_h{rba_CalWup_CbkEn} = 'STD_OFF';
            if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_CbkFuncHeader1})
            {
            conf_process::Exit("rba_CalWup_CbkFuncHeader1 is specified but rba_CalWup_CbkFunc1 not.");
            }
          }
        }
         else
        {
        $GeneralConfig_h{rba_CalWup_CbkEn} = 'STD_OFF';
        }
    }
    else
    {
        $GeneralConfig_h{rba_CalWup_CbkEn} = 'STD_OFF';

    }
      # rba_CalWup_UserShutdown
    if (exists $$ecuc_ph{rba_CalWup_General}{rba_CalWup_UserShutdown}{content})
    {
        $$ecuc_ph{rba_CalWup_General}{rba_CalWup_UserShutdown}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_General}{rba_CalWup_UserShutdown}{content}) == 1)
        {
            $GeneralConfig_h{UserShutdown} = 'STD_ON';
        }
        else
        {
            $GeneralConfig_h{UserShutdown} = 'STD_OFF';
        }
    }
    else
    {
        $GeneralConfig_h{UserShutdown} = 'STD_OFF';
    }

    return \%GeneralConfig_h;

}

#----------------------------------------------------------------------------------------------------------------------
# GetDetectionConfig: Generates the pre-compile time header file
#
# Parameters: [0]: Configuration from ecuc_values
# $_[0]: $ecuc_ph -> refernece to ECUC-values which wehere provided via pop::conf_process [IN]
#
# return:  Reference to general configuration  [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetDetectionConfig
{
    my ($ecuc_ph) = @_;

debug($ecuc_ph,'$ecuc_ph');

    my %DetectionConfig_h;  # return value

    # rba_CalWup_DetectCanWak
    if (exists $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCanWak})
    {
        $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCanWak}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCanWak}{content}) ==1)
        {
            $DetectionConfig_h{CanWakDetect} = 'STD_ON';
        }
        else
        {
            $DetectionConfig_h{CanWakDetect} = 'STD_OFF';
        }
    }
    else
    {
        $DetectionConfig_h{CanWakDetect} = 'STD_OFF';
    }
    # No_PinWakDetect
    if (exists $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_NoPin_DetectWak})
    {
        $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_NoPin_DetectWak}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_NoPin_DetectWak}{content}) == 1)
        {
            $DetectionConfig_h{No_PinWakDetect} = 'STD_ON';
        }
        else
        {
            $DetectionConfig_h{No_PinWakDetect} = 'STD_OFF';
        }
    }
    else
    {
        $DetectionConfig_h{No_PinWakDetect} = 'STD_OFF';
    }
    # PinWak1Detect
    if (exists $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectWak1})
    {
        $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectWak1}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectWak1}{content}) == 1)
        {
            $DetectionConfig_h{PinWak1Detect} = 'STD_ON';
        }
        else
        {
            $DetectionConfig_h{PinWak1Detect} = 'STD_OFF';
        }
    }
    else
    {
        $DetectionConfig_h{PinWak1Detect} = 'STD_OFF';
    }
    # PinWak2Detect
    if (exists $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectWak2})
    {
        $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectWak2}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectWak2}{content}) == 1)
        {
            $DetectionConfig_h{PinWak2Detect} = 'STD_ON';
        }
        else
        {
            $DetectionConfig_h{PinWak2Detect} = 'STD_OFF';
        }
    }
    else
    {
        $DetectionConfig_h{PinWak2Detect} = 'STD_OFF';
    }
    # PinWak3Detect
    if (exists $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectWak3})
    {
        $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectWak3}{content} =~ tr/A-Z/a-z/;
        if (conf_process::GetBoolean($$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectWak3}{content}) == 1)
        {
            $DetectionConfig_h{PinWak3Detect} = 'STD_ON';
        }
        else
        {
            $DetectionConfig_h{PinWak3Detect} = 'STD_OFF';
        }
    }
    else
    {
        $DetectionConfig_h{PinWak3Detect} = 'STD_OFF';
    }
    # Wakeup event by custom function
    # Check rba_CalWup_DetectCustomFunc1 is existing
    if (exists $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCustomFunc1})
    {
        # Check rba_CalWup_DetectCustomFuncHeader1 is existing
        if (exists $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCustomFuncHeader1})
        {
            # Check rba_CalWup_DetectCustomFunc1 isnot empty
            if ($$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCustomFunc1}{content} ne "")
            {
                $DetectionConfig_h{CustomFunc1} = $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCustomFunc1}{content};
            }
            else
            {
                conf_process::Exit("rba_CalWup_DetectCustomFunc1 is empty.");
            }
            # Check rba_CalWup_DetectCustomFuncHeader1 isnot empty
            if ($$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCustomFuncHeader1}{content} ne "")
            {
                # Check rba_CalWup_DetectCustomFuncHeader1 is configured with .h at end
                if ($$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCustomFuncHeader1}{content} =~ m/(.*).h/imsg)
                {
                    $DetectionConfig_h{CustomFunc1Header} = $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCustomFuncHeader1}{content};
                }
                else
                {
                    conf_process::Exit("rba_CalWup_DetectCustomFuncHeader1 is configured without .h.");
                }
            }
            else
            {
                conf_process::Exit("rba_CalWup_DetectCustomFuncHeader1 is empty.");
            }
            # if something is going wrong in the configuration, the configuration is stopped before
            $DetectionConfig_h{CustomFunc1Detect} = 'STD_ON';
        }
        else
        {
            $DetectionConfig_h{CustomFunc1Detect} = 'STD_OFF';
            conf_process::Exit("rba_CalWup_DetectCustomFunc1 is specified but rba_CalWup_DetectCustomFuncHeader1 not.");
        }
    }
    else
    {
        $DetectionConfig_h{CustomFunc1Detect} = 'STD_OFF';
        if (exists $$ecuc_ph{rba_CalWup_Cfg}{rba_CalWup_detect_method}{rba_CalWup_DetectCustomFuncHeader1})
        {
            conf_process::Exit("rba_CalWup_DetectCustomFuncHeader1 is specified but rba_CalWup_DetectCustomFunc1 not.");
        }
    }
    return \%DetectionConfig_h;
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
    my ($ht_FileName_s, $ecucGeneral_ph, $ecucDetection_ph) = @_;

    my $CfgH_s       = '';
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];
    my $includes_s   = '';
    # Create #defines for rba_Calwup
    my $defines_s = conf_process::GetCDefine
                    (
                        "Generated defines of general configuration",
                        ["Name","ID"],
                        [
                            ["RBA_CALWUP_VERSION_INFO_API", $$ecucGeneral_ph{VersionInfoApi}],
                            ["RBA_CALWUP_DEV_ERROR_DETECT", $$ecucGeneral_ph{DevErrorDetect}],
                            ["RBA_CALWUP_ENABLE", $$ecucGeneral_ph{CalWupEnable}],
                            ["RBA_CALWUP_WDAENABLE", $$ecucGeneral_ph{CalWupWDAEnable}],
                            ["RBA_CALWUP_DEBUGENABLE", $$ecucGeneral_ph{CalWupDebugEnable}],
                            ["RBA_CALWUP_ETKSPRESENT", $$ecucGeneral_ph{EtksPresent}],
                            ["RBA_CALWUP_USERCALLBACK_ENABLE", $$ecucGeneral_ph{rba_CalWup_CbkEn}],
                            ["RBA_CALWUP_USERSHUTDOWN_ENABLE", $$ecucGeneral_ph{UserShutdown}]
                        ]

                    );
    # Get defines for detect calwup
    $defines_s .= conf_process::GetCDefine
                    (
                        "Generated defines of detection methods",
                        ["Name","ID"],
                        [
                            ["RBA_CALWUP_CANWAK", $$ecucDetection_ph{CanWakDetect}],
                            ["RBA_CALWUP_NOPINWAK",$$ecucDetection_ph{No_PinWakDetect}],
                            ["RBA_CALWUP_PIN1WAK",$$ecucDetection_ph{PinWak1Detect}],
                            ["RBA_CALWUP_PIN2WAK",$$ecucDetection_ph{PinWak2Detect}],
                            ["RBA_CALWUP_PIN3WAK",$$ecucDetection_ph{PinWak3Detect}],
                            ["RBA_CALWUP_CUSTOMFUNC1WAK",$$ecucDetection_ph{CustomFunc1Detect}]
                        ]

                    );

    if ($$ecucDetection_ph{CustomFunc1Detect} eq 'STD_ON')
    {
        $includes_s .= "#include \"".$$ecucDetection_ph{CustomFunc1Header}."\" \n";
        $defines_s  .= "\n#define RBA_CALWUP_CUSTOMFUNC1 ".$$ecucDetection_ph{CustomFunc1}."()\n";
    }
    else
    {
        $defines_s  .= "/* No definition for RBA_CALWUP_CUSTOMFUNC1 configured */\n";
    }

     if ($$ecucGeneral_ph{rba_CalWup_CbkEn} eq 'STD_ON')
    {
        $includes_s .= "#include \"".$$ecucGeneral_ph{CbkFuncHeader1}."\" \n";
        $defines_s  .= "\n#define RBA_CALWUP_USERCALLBACK_FUNC ". $$ecucGeneral_ph{CbkFunc1}."()\n";
    }
    else
    {
        $defines_s  .= "/* No definition for RBA_CALWUP_USERCALLBACK_FUNC configured */\n";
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
    $CfgH_s =~ s/<\/INCLUDES\/>/$includes_s/g;
    $CfgH_s =~ s/<\/DEFINES\/>/$defines_s/g;

    return $CfgH_s;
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
    my ($rt_FileName_s, $ecucGeneral_ph, $ecucDetection_ph) = @_;

    my $Report_s       = '';
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # check if CalWup is enabled
    if ($$ecucGeneral_ph{CalWupEnable} ne 'STD_OFF')
    {
        # CalWup is enabled
        # Load the template file
        conf_process::Log("Loading template file \"$rt_FileName_s\".");
        open(TEMPLATE, '<', $rt_FileName_s) or conf_process::Exit("ERROR ($nameAction_s): $rt_FileName_s file \"$rt_FileName_s\" not found.");
        {
            # Read entire file at once
            local $/;
            $Report_s .= <TEMPLATE>;
        }
        close(TEMPLATE);
    }
    else
    {
        # CalWup is disabled -> generate default-export-file
        $Report_s .= "\n" . 'CalWup is disabled';
    }


    return $Report_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to push configuration data to other modules
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------

sub Forward
{
    # General configruation
    my $ecucGeneral_ph;
    # Get the ECUC values for this module
    my $ecuc_ph;
    conf_process::Log("# begin forward phase for " . "rba_CalWup" . "\n");

    $ecuc_ph = conf_process::Pop("rba_CalWup");


    # Check if there is rba_CalWup configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        $ecucGeneral_ph   = GetGeneralConfig($ecuc_ph);
        if($ecucGeneral_ph->{CalWupEnable} eq 'STD_ON')
        {
            # push to reset CALWUP_RESET configuration
            conf_process::Push(
                    "rba_CalWup",
                    ["rba_Reset"],
                    {   rba_Reset__KEY     => {content => "rba_Reset"},
                        rba_Reset_Config => {rba_Reset_Config__KEY => {content => "rba_Reset_Config"},
                        rba_Reset_ConfData => [( {rba_Reset_ConfData__KEY => {content => "RBA_RESET_RBA_CALWUPFINISH_E"  },
                                                  rba_Reset_DemVis        => {content => "RBA_RESET_DEM_2"                        },
                                                  rba_Reset_Desc          => {content => "Finish CalWup event detected and return to main application"},
                                                  rba_Reset_GrpId         => {content => "RBA_RESET_RBA_CALWUP_E"        },
                                                  rba_Reset_HistBufVis    => {content => "true"                                   },
                                                  rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"             },
                                                 }
                                              )]
                                              },
                    },
                    "/RB/RBA/rba_Reset/EcucModuleDefs"
             );
        }

           #Generate Calibration label
        my @Labels = ();

        my @Calibrations = ();
        push @Calibrations,
        {
               'rba_ArxmlGen_CalParam__KEY'              => {'content' => 'rba_CalWup_WakeupEnable_C'},
               'rba_ArxmlGen_CalParamCategory'           => {'content' => 'Simple'},
               'rba_ArxmlGen_CalParamDispFormat'         => {'content' => '%5.0f'},
               'rba_ArxmlGen_CalParamInitValue'          => {'content' => 42330},
               'rba_ArxmlGen_CalParamLongName'           => {'content' => 'Enable Calibration Wakeup'},
               'rba_ArxmlGen_CalParamAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
               'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_CalWup/rba_CalWup_CalParamType'}
        },
        {
               'rba_ArxmlGen_CalParam__KEY'              => {'content' => 'rba_CalWup_Finish_C'},
               'rba_ArxmlGen_CalParamCategory'           => {'content' => 'Simple'},
               'rba_ArxmlGen_CalParamDispFormat'         => {'content' => '%5.0f'},
               'rba_ArxmlGen_CalParamInitValue'          => {'content' => 0},
               'rba_ArxmlGen_CalParamLongName'           => {'content' => 'Leave Calibration Wakeup calibration label'},
               'rba_ArxmlGen_CalParamAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
               'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_CalWup/rba_CalWup_CalParamType'}
        };

        # Push to ArxmlGen is static because function is static declerated in RTE configuration
        conf_process::Push
        (
            'rba_CalWup',
            ['rba_ArxmlGen'],
            {
                'rba_ArxmlGen__KEY'  => {'content' => 'rba_ArxmlGen'},
                'rba_ArxmlGen_Comp' =>
                {
                    'rba_ArxmlGen_Comp__KEY'          => {'content' => 'rba_CalWup'},
                    'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
                    'rba_ArxmlGen_CompId'             => {'content' => '255'},
                    'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'false'},
                    'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
                    'rba_ArxmlGen_CompLongName'       => {'content' => 'Calibration Wakeup'},
                    'rba_ArxmlGen_CompVersionAr'      => {'content' => '4.0.3'},
                    'rba_ArxmlGen_CompVersionSw'      => {'content' => '1.0.0'},
                    'rba_ArxmlGen_ApplDataType'       => [
                    {
                        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_CalWup_CalParamType'},
                        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
                        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'Application data type for CalWup'},
                        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
                        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
                    }
                    ],
                    'rba_ArxmlGen_CalParam'        => \@Calibrations
                },
            },
            '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
        );
	if ($$ecucGeneral_ph{UserShutdown} eq 'STD_ON')
	{
		my @requiredProcesses_a = ();
        push(@requiredProcesses_a, {content => 'rba_CalWup_Shutdown_Proc' });
        push(@requiredProcesses_a, {content => 'rba_CalWup_Reset_Proc' });

	#
	#        ###########################################
	#        # Push the required processes to OS config
	#        ###########################################
	#
	#        #
	#        # Push intentions must be specified here
	#        #
        if (conf_process::IsModuleExistent("OS"))
        {
            conf_process::PushIntention('RBA_CALWUP', 'OS');
        }

        if (conf_process::IsModuleExistent("OS"))
        {
            conf_process::Push('RBA_CALWUP', ['OS', 'OS_PROCESS_REQUIRE'], \@requiredProcesses_a);
        }
 	}
    }
    else
    {
        conf_process::Exit("No CalWup configuration present existing.");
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
    conf_process::Log("# begin generate phase for " . "rba_CalWup" . "\n");

    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_report_s   = $_[1][6];
    my $path_export_s   = $_[1][10];
    my $path_scripts_s  = $_[2];

    ###################################################
    # Create Paths to all generated files and inputfiles
    ###################################################
    my $CalWup_CfgH_FileName_s    = $path_headers_s. 'rba_CalWup_Cfg.h';
    my $CalWup_ht_FileName_s      = $path_scripts_s. 'rba_CalWup_Cfg.ht';
    my $CalWup_report_FileName_s  = $path_report_s.  'rba_CalWup_Report.txt';
    my $CalWup_rt_FileName_s      = $path_scripts_s. 'rba_CalWup_Report.rt';

    # Get current function name
    my $nameAction_s = (caller(0))[3];
    # General configruation
    my $ecucGeneral_ph;
    # Detection Calibration Wakeupevent configuration
    my $ecucDetection_ph;


    # Get the ECUC values for this module
    my $ecuc_ph;
    $ecuc_ph = conf_process::Pop("rba_CalWup");

    # Check if there is rba_CalWup configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        $ecucGeneral_ph   = GetGeneralConfig($ecuc_ph);
        $ecucDetection_ph = GetDetectionConfig($ecuc_ph);


    }
    else
    {
        conf_process::Exit("No CalWup configuration present existing.");
    }

    ###################################################
    # Write the filled out template to the output file
    ###################################################
    conf_process::GenerateFile($CalWup_CfgH_FileName_s,   GenerateCfgH( $CalWup_ht_FileName_s,   $ecucGeneral_ph, $ecucDetection_ph ));
    conf_process::GenerateFile($CalWup_report_FileName_s, GenerateReport( $CalWup_rt_FileName_s, $ecucGeneral_ph, $ecucDetection_ph));

    return;

}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#----------------------------------------------------------------------------------------------------------------------
sub CreateDefine
{
    my $Name_s = shift();
    my $Value_s = shift();

    return sprintf("#define %-30s %s\n", $Name_s, $Value_s);
}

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
    my $Value;
    $$Value                 = $_[0];
    my $Position            = $_[1];
    my $LogFile             = 'C:\temp\Debug_rba_CalWup_process.pm.log';
    my $Position_MaxLength  = 50;

    if ($opt_debug == 1)
    {

        $Data::Dumper::Indent = 2;

        ####### Calculate date and time: #############
        my ($sec,$min,$hour,$mday,$mon,$year,$wday,$ydat,$isdst)=localtime();
        $mon  = $mon  + 1;
        $year = $year + 1900;
        if (length($mon)  == 1) { $mon  = "0$mon"; }
        if (length($mday) == 1) { $mday = "0$mday"; }
        if (length($hour) == 1) { $hour = "0$hour"; }
        if (length($min)  == 1) { $min  = "0$min";   }
        if (length($sec)  == 1) { $sec  = "0$sec";   }
        my $Xdate = $mday.".".$mon.".".$year;
        my $Xtime = $hour.":".$min.":".$sec;

        ####### Write debug-information to logfile: #############
        open (LOGFILE, ">>$LogFile") or warn "Can't open LogFile: $!\n";

        print LOGFILE sprintf("%-*s %s", $Position_MaxLength, $Position, $Xdate." ".$Xtime);
        print LOGFILE "\n".Dumper($$Value);

        close LOGFILE or warn "Error closing $LogFile: $!"
    }
}
#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>