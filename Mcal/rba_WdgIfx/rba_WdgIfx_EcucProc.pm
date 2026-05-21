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

package rba_WdgIfx_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;
use POSIX qw(ceil);

# Device contents hash table which is constant and should not be modified
my %DevContents_ch = (   MCU_RB_IFX_UC1_DEV1_ALL => { Watchdogs   => "1",
                                                     CpuWdts     => "1",
                                                     SafetyWdts  => "0",
                                                     Shortnames  => ["Wdg_6_IfxUc1Cpu0"]},

                        MCU_RB_IFX_UC1_DEV2_ALL => { Watchdogs   => "3",
                                                     CpuWdts     => "2",
                                                     SafetyWdts  => "1",
                                                     Shortnames => ["Wdg_6_IfxUc1Cpu0", "Wdg_6_IfxUc1Cpu1", "Wdg_6_IfxUc1Safety"]},

                        MCU_RB_IFX_UC1_DEV3_ALL => { Watchdogs   => "4",
                                                     CpuWdts     => "3",
                                                     SafetyWdts  => "1",
                                                     Shortnames  => ["Wdg_6_IfxUc1Cpu0", "Wdg_6_IfxUc1Cpu1", "Wdg_6_IfxUc1Cpu2", "Wdg_6_IfxUc1Safety"]},

                        MCU_RB_IFX_UC1_DEV4_ALL => { Watchdogs   => "4",
                                                     CpuWdts     => "3",
                                                     SafetyWdts  => "1",
                                                     Shortnames => ["Wdg_6_IfxUc1Cpu0", "Wdg_6_IfxUc1Cpu1", "Wdg_6_IfxUc1Cpu2", "Wdg_6_IfxUc1Safety"]},

                    );

# Timer hash table which is constant and should not be modified
my %TimerStr_ch =    (   Wdg_6_IfxUc1Cpu0    =>{ WDT0 => "WDTCPU0CON0",
                                                WDT1 => "WDTCPU0CON1",
                                                WDTS => "WDTCPU0SR",
                                                WDT_TYPE => "WDG_NORMAL_WDT",
                                                WDT_ID => "0",
                                                WDT_FXCLK => "CMU_FXCLK2"},

                        Wdg_6_IfxUc1Cpu1    =>{ WDT0 => "WDTCPU1CON0",
                                                WDT1 => "WDTCPU1CON1",
                                                WDTS => "WDTCPU1SR",
                                                WDT_TYPE => "WDG_NORMAL_WDT",
                                                WDT_ID => "1",
                                                WDT_FXCLK => "CMU_FXCLK2"},

                        Wdg_6_IfxUc1Cpu2    =>{ WDT0 => "WDTCPU2CON0",
                                                WDT1 => "WDTCPU2CON1",
                                                WDTS => "WDTCPU2SR",
                                                WDT_TYPE => "WDG_NORMAL_WDT",
                                                WDT_ID => "2",
                                                WDT_FXCLK => "CMU_FXCLK2"},

                        Wdg_6_IfxUc1Safety  =>{ WDT0 => "WDTSCON0",
                                                WDT1 => "WDTSCON1",
                                                WDTS => "WDTSSR",
                                                WDT_TYPE => "WDG_SAFETY_WDT",
                                                WDT_ID => "4",
                                                WDT_FXCLK => "CMU_FXCLK2"}
                    );









#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to push configuration data to other modules
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------

sub Forward
{
  my $Temp_ph;
  my %TempH;
  my $WdgTomMod;
  my $WdgTomCh;
  my $xMachineFam_s;
  my $path_Reports_s = $_[1][5];

  $xMachineFam_s = GetMachineFamily();

  #---------------------------------------------------------------------------------------------------------------------
  # check machine family type
  # -> this script shall only forward in case IFX family is used

  if ($xMachineFam_s eq "MCU_RB_IFX_UC1")
  {
    # Create initial log entry
    my $nameAction_s = 'rba_WdgIfx_Forward';
    conf_process::Log("Starting Forward action for \"$nameAction_s\".");

    #conf_process::CreateDumpFile("$path_Reports_s/global_hash_Wdg.txt");

    # Get the configured machine sub device type from Mcu
    my $ecucCpuType = GetMachineSubDev();

    # Extract the pointer to Infix information from the Device Content hash
    my $WdtInfix_p = $DevContents_ch{$ecucCpuType}->{'Shortnames'};

    # Get the ECUC values for this module from the global hash
    my $WdgValues_ph = conf_process::Pop('Wdg');

    # Check for the presence of wdg configuration data
    if (!defined($WdgValues_ph))
    {
      conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found for internal WDT!");
    }



    # Now loop through the WDTs for the selected device and generate the TOM list to the pushed
    foreach my $WdgInfix (@{$WdtInfix_p})
    {
      foreach my $WdgEcucVal (@{$WdgValues_ph})
      {
        my $WdgValuesKey = $WdgEcucVal->{'Wdg__KEY'}{'content'};
        my $WdgLegacyService = $WdgEcucVal->{'WdgGeneral'}{'WdgLegacyService'}{'content'};
        # Check if the configured WDT is present in the Device Content list
        if ($WdgValuesKey eq $WdgInfix)
        {
          if(($WdgLegacyService eq 'false') || (!defined($WdgLegacyService)))
          {
              conf_process::Log("correct index found: $WdgValuesKey");

              # Create a hash for the forward to GTM
              # (TOM channel requests are to be pushed for the configured WDTs)
              my %Wdg_GtmInfo_h = (
                'rba_Gtm__KEY'    => {'content' => 'rba_Gtm'},
                    );

              # Loop over all available PostBuild configurations, means each array index
              #foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph->{GptChannelConfiguration}})
              # Get SettingsConfig information from ECUC values
              $Temp_ph = $WdgEcucVal->{'WdgSettingsConfig'};
              my $loop_count_s = 0;


              foreach my $ecucPostBuildConfig_ph (@$Temp_ph)
              {
                if (!defined($ecucPostBuildConfig_ph))
                {
                  conf_process::Exit("ERROR ($nameAction_s): No WdgSettingsConfig data found in ECU configuration parameters!");
                }


                my @Wdg_TomList;
                my $PbVarName_s = $ecucPostBuildConfig_ph->{'WdgSettingsConfig__KEY'}{'content'};

                # Read the post build variable
                # Checking whether post build variable is only WdgSettingsConfig
                # or it is WdgSettingsConfig_<PostbuildName>
                # If anything other than above then throw the error.

                if($PbVarName_s =~ /^WdgSettingsConfig$/)
                {
                    $PbVarName_s = "";
                }
                elsif($PbVarName_s =~ /^WdgSettingsConfig(_.+)$/)
                {
                    $PbVarName_s = $1;
                }
                else
                {
                    conf_process::Exit("ERROR: $PbVarName_s is not a valid PostBuild configuration name!\n".
                            "Valid names are: WdgSettingsConfig or WdgSettingsConfig_<PostbuildName>");
                }

                # Fast mode settings
                my $ecucSettingsFast_ph = $ecucPostBuildConfig_ph->{'WdgSettingsFast'};

                # Validate the Fast mode settings
                if (!defined($ecucSettingsFast_ph))
                {
                  conf_process::Exit("ERROR ($nameAction_s): No WdgSettingsFast data found in WdgSettingsConfig configuration parameters!");
                }
                my $ecucWdgTimeoutF = $ecucSettingsFast_ph->{'WdgTimeout'};
                if (!defined($ecucWdgTimeoutF))
                {
                  conf_process::Exit("ERROR ($nameAction_s): No Watchdog timeout value for 'Fast' setting found!");
                }
                if ((length($ecucWdgTimeoutF->{'content'}) == 0) || ($ecucWdgTimeoutF->{'content'} !~ /[0-9]/))
                {
                  conf_process::Exit("ERROR ($nameAction_s): The WdgTimeout contains invalid characters or is empty.");
                }

                # Slow mode settings
                my $ecucSettingsSlow_ph = $ecucPostBuildConfig_ph->{'WdgSettingsSlow'};
                # Validate the Slow mode settings
                if (!defined($ecucSettingsSlow_ph))
                {
                  conf_process::Exit("ERROR ($nameAction_s): No WdgSettingsSlow data found in WdgSettingsConfig configuration parameters!");
                }
                my $ecucWdgTimeoutS = $ecucSettingsSlow_ph->{'WdgTimeout'};
                if (!defined($ecucWdgTimeoutS))
                {
                  conf_process::Exit("ERROR ($nameAction_s): No Watchdog timeout value for 'Fast' setting found!");
                }
                if ((length($ecucWdgTimeoutS->{'content'}) == 0) || ($ecucWdgTimeoutS->{'content'} !~ /[0-9]/))
                {
                  conf_process::Exit("ERROR ($nameAction_s): The WdgTimeout contains invalid characters or is empty!");
                }

                # Select max of the two timeouts to determine the FXCLK setting
                my $WdgMaxTimeout = $ecucWdgTimeoutF->{'content'};
                if($ecucWdgTimeoutS->{'content'} >= $ecucWdgTimeoutF->{'content'})
                {
                  $WdgMaxTimeout = $ecucWdgTimeoutS->{'content'};
                }

                # Now do the clock selection based on the timeouts of each clock source
                # $WdgFxClk shall be removed after doing the analysis
                my $WdgFxClk = "CMU_FXCLK2";
                my $WdgCtrlVal = "0x00002000";



                # FXCLK2 has timeout at 419ms
                # FXCLK3 has timeout at 6.7seconds
                # FXCLK4 has timeout at 10.7seconds
                if ( ( $WdgMaxTimeout > 419) && ($WdgMaxTimeout < 6700) )
                {
                  $WdgFxClk = "CMU_FXCLK3";
                  $WdgCtrlVal = "0x00003000";

                }
                elsif ($WdgMaxTimeout >= 6700)
                {
                  $WdgFxClk = "CMU_FXCLK4";
                  $WdgCtrlVal = "0x00004000";

                }

                push @Wdg_TomList,
                {
                    'rba_Gtm_Tom__KEY'      => {'content' => $WdgInfix},
                    'rba_Gtm_Tom_4a_Ctrl'   => {'content' => $WdgCtrlVal},
                    'rba_Gtm_Tom_4b_Cn0'    => {'content' => '0'},
                    'rba_Gtm_Tom_4c_Cm0'    => {'content' => '0'},
                    'rba_Gtm_Tom_4d_Sr0'    => {'content' => '0'},
                    'rba_Gtm_Tom_4e_Cm1'    => {'content' => '0'},
                    'rba_Gtm_Tom_4f_Sr1'    => {'content' => '0'},
                    'rba_Gtm_Tom_1_Irq'     => {
                    'rba_Gtm_Tom_1_Irq__KEY'  => {'content' => 'rba_Gtm_Tom_1_Irq'},
                    'rba_Gtm_Tom_IrqId'       => {'content' => $WdgInfix."Irq_Id"},
                    'rba_Gtm_Tom_IrqType'     => {'content' => 'yes'}
                                    }
                };

                $Wdg_GtmInfo_h{'rba_Gtm_Config'}[$loop_count_s]->{rba_Gtm_Config__KEY}{'content'} = "rba_Gtm_Config$PbVarName_s";
                push (@{$Wdg_GtmInfo_h{'rba_Gtm_Config'}[$loop_count_s]->{rba_Gtm_Tom}}, @Wdg_TomList);
                $loop_count_s += 1;
              }

              conf_process::GenerateFile($path_Reports_s."rba_Wdg_Forward.txt", Dumper( \%Wdg_GtmInfo_h ));

              conf_process::Push("rba_WdgIfx",
                ["rba_Gtm"],
                \%Wdg_GtmInfo_h,
                '/RB/RBA/rba_Gtm/EcucModuleDefs'
                 );

              last;
          }
          else
          {
             $Temp_ph = $WdgEcucVal->{'WdgSettingsConfig'};

              foreach my $ecucPostBuildConfig_ph (@$Temp_ph)
              {
                if (!defined($ecucPostBuildConfig_ph))
                {
                  conf_process::Exit("ERROR ($nameAction_s): No WdgSettingsConfig data found in ECU configuration parameters!");
                }

                my $PbVarName1_s = $ecucPostBuildConfig_ph->{'WdgSettingsConfig__KEY'}{'content'};

                # Read the post build variable
                # Checking whether post build variable is only WdgSettingsConfig
                # or it is WdgSettingsConfig_<PostbuildName>
                # If anything other than above then throw the error.

                if($PbVarName1_s =~ /^WdgSettingsConfig$/)
                {
                    $PbVarName1_s = "";
                }
                elsif($PbVarName1_s =~ /^WdgSettingsConfig(_.+)$/)
                {
                    $PbVarName1_s = $1;
                }
                else
                {
                    conf_process::Exit("ERROR: $PbVarName1_s is not a valid PostBuild configuration name!\n".
                            "Valid names are: WdgSettingsConfig or WdgSettingsConfig_<PostbuildName>");
                }
              }
           }
        }
      }
    }

      # rba_Gtm_Tom_4a_Ctrl build-up:
      # bits 10 -  0: Reserved  : 0
      # bits        11: SL          : 0 (Dont care)
      # bits 14 - 12: CLK_SRC_SR    : 100
      # bits 19 - 15: Reserved  : 0
      # bit       20: RST_CCU0  : 0
      # bits 23 - 21: Reserved  : 0
      # bit       24: TRIGOUT       : 0
      # bit       25: Reserved  : 0
      # bit       26: OSM           : 0
      # bit       27: Reserved  : 0
      # bit       28: SPEM      : 0
      # bit       29: GCM           : 0
      # bits 31 - 30: Reserved  : 0
      # build-up: 00000000000000000100000000000000b
      # Hex   : 0   0   0   0   4   0   0   0 => 0x00004000


    #push (@{$Wdg_GtmInfo_h{'rba_Gtm_Config'}[0]->{rba_Gtm_Tom}}, @Wdg_TomList);
    #push (@{$Wdg_GtmInfo_h{'rba_Gtm_Config'}[1]->{rba_Gtm_Tom}}, @Wdg_TomList);

    conf_process::Log("Finished Forward content generation for \"$nameAction_s\".");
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
  # Store supplied path information(s) for source, header and script files
  my $path_csources_s = $_[1][0];
  my $path_headers_s = $_[1][1];
  my $path_Reports_s  = $_[1][6];
  my $path_scripts_s = $_[2];
  my %CommonCfgStr_h;

  my $Temp_ph;
  my %TempH;

  my $xMachineFam_s;
  my $strContent_s = <<EOT;
/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************

This file has intentionally no active content as machine Sub-type is found.
This Watchdog does not exist in this Machine Sub Type. Hence this file is empty.

*/
EOT
  $xMachineFam_s = GetMachineFamily();

  # Generate common header file
  GenerateCommonHeader($path_scripts_s, $path_headers_s);
  #---------------------------------------------------------------------------------------------------------------------
  # check machine family type
  # -> this script shall only Generate files with Data in case IFX family is used

  if ($xMachineFam_s eq "MCU_RB_IFX_UC1")
  {
    # Create initial log entry
    my $nameAction_s = 'rba_WdgIfx';
      conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the configured machine sub device type from Mcu
    my $ecucCpuType = GetMachineSubDev();

    my $WdtCtr = $DevContents_ch{$ecucCpuType}{Watchdogs};

    my $WdtInfix_p = $DevContents_ch{$ecucCpuType}->{'Shortnames'};

    my $i = 0;

    # Get the ECUC values for this module from the global hash
    my $WdgValues_ph = conf_process::Pop('Wdg');

    my $WdgInfixAction;

    CheckUniqueIndex($WdtInfix_p, $WdgValues_ph);

    foreach my $WdgInfix (@{$WdtInfix_p})
    {
      ++$i;
      conf_process::Log("$i $WdgInfix");

      $WdgInfixAction = $WdgInfix."_Generate";

      GenerateCFile($WdgInfixAction,  $path_scripts_s, $path_headers_s, $WdgInfix);
      GenerateHFile($WdgInfixAction,  $path_scripts_s, $path_headers_s, $WdgInfix);
      GenerateIsrFile($WdgInfixAction,  $path_scripts_s, $path_headers_s, $WdgInfix);

      my $Flag = 0;
      foreach my $WdgEcucVal (@{$WdgValues_ph})
      {
        my $WdgValuesKey = $WdgEcucVal->{'Wdg__KEY'}{'content'};
        if ($WdgValuesKey eq $WdgInfix)
        {
          $Flag = 1;
          conf_process::Log("correct index found \"$WdgValuesKey\" found from EcucValues");
          GenerateConfigFiles($WdgInfixAction, $path_scripts_s, $path_headers_s, $WdgEcucVal, \%CommonCfgStr_h);
          last;
        }
      }
      if($Flag == 0)
      {
        GenerateEmptyFiles($path_csources_s, $WdgInfix, $strContent_s);
      }

    }
    GenerateReport($path_Reports_s);
    GenerateCommonCfg($WdgInfixAction,  $path_scripts_s, $path_headers_s, $WdtInfix_p, $ecucCpuType, \%CommonCfgStr_h);

    # Create a final log entry
    conf_process::Log("File generation finished.");
  }

  # Now check the Machine Family for IFX. If it is IFX, then check for the sub-type
  # Else for JDP machine family generate emplty files as they are specified as output artifacts in the static BAMF.
  if ($xMachineFam_s eq "MCU_RB_IFX_UC1")
  {
    # Get the configured machine sub device type from Mcu
    my $ecucCpuType = GetMachineSubDev();

    conf_process::Log("Generating Empty files for $ecucCpuType machine SubType");

    # Check for the MachineSubTypes within IFX which have some WDTs missing
    if ($ecucCpuType eq "MCU_RB_IFX_UC1_DEV1_ALL")
    {
      # for MCU_RB_IFX_UC1_DEV1 only CPU0 watchdog is present on the µC
      # So generate empty files for remaining WDTs
      GenerateEmptyFiles($path_csources_s, "Wdg_6_IfxUc1Cpu1", $strContent_s);
      GenerateEmptyFiles($path_csources_s, "Wdg_6_IfxUc1Cpu2", $strContent_s);
      GenerateEmptyFiles($path_csources_s, "Wdg_6_IfxUc1Safety", $strContent_s);
    }
    elsif ($ecucCpuType eq "MCU_RB_IFX_UC1_DEV2_ALL")
    {
      # for MCU_RB_IFX_UC1_DEV2_ALL only CPU0, CPU1 and Safety watchdogs are present on the µC
      # So generate empty files for remaining WDTs
      GenerateEmptyFiles($path_csources_s, "Wdg_6_IfxUc1Cpu2", $strContent_s);
    }

  }
  else
  {
    # This is JDP (non-IFX) Machine Family !!!
    # generate empty files
    # These files must be generated because they are specified as output artifacts in the static BAMF

    my $strContent_s = <<EOT;
/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************

This file has intentionally no active content as machine family type $xMachineFam_s is found.
To have content in this file set machine family type to MCU_RB_IFX_UC1.

*/
EOT

    # generate empty files
    GenerateEmptyFiles($path_csources_s, "Wdg_6_IfxUc1Cpu0", $strContent_s);
    GenerateEmptyFiles($path_csources_s, "Wdg_6_IfxUc1Cpu1", $strContent_s);
    GenerateEmptyFiles($path_csources_s, "Wdg_6_IfxUc1Cpu2", $strContent_s);
    GenerateEmptyFiles($path_csources_s, "Wdg_6_IfxUc1Safety", $strContent_s);
    GenerateEmptyFile($path_csources_s, "Wdg_Ifx", $strContent_s);
  }
}

#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************
#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report text
#
# Parameters:
# $_[0]: Destination directory for the generated file [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateReport
{
    # Store supplied information
    my $dirDestination_ps               = $_[0];
    my $nameGenFile_s                  = 'Wdg_Report.txt';
    my $xMachineFam_s ;
    my $temp_ph;
    # Variable $tempIndex1_s is used for indexing allowed Wdg cofig
    my $tempIndex1_s = 1;
    # Variable $tempIndex2_s is used for indexing configured Wdg cofig
    my $tempIndex2_s = 1;
    # Variable $tempIndex3_s is used for indexing post build Wdg cofig
    my $tempIndex3_s = 1;
    my $contentsGenFile1_s = '';
    my $contentsGenFile2_s = '';


    $contentsGenFile1_s .= "\n\n                                        ".$nameGenFile_s ."\n \n";
    $contentsGenFile1_s .= "    ####################################################################################################\n" .
                          "    #  (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART\n" .
                          "    ####################################################################################################\n \n" .
                          "    ####################################################################################################\n" .
                          "    #\n" .
                          "    #    __   __   ___  __\n" .
                          "    #   /_ / /  / /__  /    /__/\n" .
                          "    #  /__/ /__/ __ / /__  /  /\n" .
                          "    #\n" .
                          "    #\n" .
                          "    ####################################################################################################\n \n \n";

    # Get the Machine Type
    $xMachineFam_s = GetMachineFamily();
    # Get the configured machine sub device type from Mcu
    my $ecucCpuType = GetMachineSubDev();

    #  Get the allowed Watchdog
    my $WdtInfix_p = $DevContents_ch{$ecucCpuType}->{'Shortnames'};

    # Read Configuration values of all CPU Wdg
    my $WdgValues_ph =  conf_process::Pop('Wdg');


    $contentsGenFile1_s .= "          Machine_Type : ";
    # Read and Store the machine type
    if($xMachineFam_s eq "MCU_RB_IFX_UC1")
    {
        $contentsGenFile1_s .= "IFX\n";
    }
    else
    {
        $contentsGenFile1_s .= " UNKNOWN\n"
    }

    # Get machine sub type by doing pattern matching with the ECU types
    if ($ecucCpuType =~ /DEV1/)
    {
        $contentsGenFile1_s .= "          Machine Sub Type :  DEV1\n ";
    }
    elsif ($ecucCpuType =~ /DEV2/)
    {
        $contentsGenFile1_s .= "          Machine Sub Type :  DEV2\n ";
    }
    elsif ($ecucCpuType =~ /DEV3/)
    {
        $contentsGenFile1_s .= "          Machine Sub Type :  DEV3\n ";
    }
    elsif ($ecucCpuType =~ /DEV4/)
    {
        $contentsGenFile1_s .= "          Machine Sub Type :  DEV4\n ";
    }

    # Get the allowed Wdg drivers shortnames
    $contentsGenFile1_s .= "         Allowed Watchdog Drivers : \n";
    foreach my $WdgInfix (@{$WdtInfix_p})
    {
        $contentsGenFile1_s .= "          ". $tempIndex1_s.". " . $WdgInfix."\n";
        $tempIndex1_s++;
    }
    $contentsGenFile1_s .= "\n";


    my $ConfiguredWdg .= "          Configured Watchdog Drivers :\n";
    # Loop through the WDTs for the selected device
    foreach my $WdgEcucVal (@{$WdgValues_ph})
    {
        my $WdgValuesKey = $WdgEcucVal->{'Wdg__KEY'}{'content'};


        #  Read all General Container Parameters
        my $WdgLegacyService = $WdgEcucVal->{'WdgGeneral'}{'WdgLegacyService'}{'content'};
        my $WdgDevErrorDetect = $WdgEcucVal->{'WdgGeneral'}{'WdgDevErrorDetect'}{'content'};
        my $WdgInitialTimeout = $WdgEcucVal->{'WdgGeneral'}{'WdgInitialTimeout'}{'content'};
        my $WdgLegacySupport = $WdgEcucVal->{'WdgGeneral'}{'WdgLegacySupport'}{'content'};
        my $WdgMaxTimeout = $WdgEcucVal->{'WdgGeneral'}{'WdgMaxTimeout'}{'content'};

        # Read and Store the Configured Wdg drivers shortnames
        $ConfiguredWdg .=   "          ".$tempIndex2_s.". ". $WdgValuesKey . "\n";

        # Read and Store the WDT shortnames
        $contentsGenFile2_s .= "    ****************************************************************************************************\n";
        $contentsGenFile2_s .= "    *                                     ".$tempIndex2_s.". ". $WdgValuesKey. "                                          *\n";
        $contentsGenFile2_s .= "    ****************************************************************************************************\n";

        # Print the Development Error Detection information
        if($WdgDevErrorDetect eq 'false')
        {
            $contentsGenFile2_s  .= "              Development Error Detection :  Disabled \n";
        }
        elsif($WdgDevErrorDetect eq 'true')
        {
            $contentsGenFile2_s  .= "              Development Error Detection :  Enabled \n";
        }
        else
        {
            $contentsGenFile2_s  .= "              Development Error Detection :  Unknown value \n";
        }

        # Print the information regarding servicing method
        if($WdgLegacyService eq 'false')
        {
            $contentsGenFile2_s  .= "              Servicing Method : Interrupt Service Routine \n";
        }
        elsif($WdgLegacyService eq 'true')
        {
            $contentsGenFile2_s  .= "              Servicing Method : Periodic Task ( 10ms raster ) \n";
        }
        else
        {
            $contentsGenFile2_s  .= "              Servicing Method :  Unknown value \n";
        }

        # Print information regarding availability of Legacy interface
        if($WdgLegacySupport eq 'false')
        {
            $contentsGenFile2_s  .= "              Legacy Interface(GetTimeout) : Disabled \n";
        }
        elsif($WdgLegacySupport eq 'true')
        {
            $contentsGenFile2_s  .= "              Legacy Interface(GetTimeout) : Enabled \n";
        }
        else
        {
            $contentsGenFile2_s  .= "              Legacy Interface(GetTimeout)  Unknown value \n";
        }
        # Print Initial Timeout value
        $contentsGenFile2_s  .= "              Initial Timeout Value : ".$WdgInitialTimeout." sec\n";

        # Print Max Timeout value
        $contentsGenFile2_s  .= "              Maximum Timeout Value : ".$WdgMaxTimeout." sec\n\n";


        # Get SettingsConfig information from ECUC values
        $temp_ph = $WdgEcucVal->{'WdgSettingsConfig'};
        $contentsGenFile2_s .=   "    ======================================================================================\n".
                                 "        Post Build Configuration : \n\n" ;

        # Loop over all available PostBuild configurations
        foreach my $ecucPostBuildConfig_ph (@$temp_ph)
        {
            #Get the shortname of the postbuild config
            my $PbVarName_s = $ecucPostBuildConfig_ph->{'WdgSettingsConfig__KEY'}{'content'};
            # Get the default mode
            my $ecucWdgDefaultMode = $ecucPostBuildConfig_ph->{'WdgDefaultMode'}{'content'};

            # Get WdgSettingsFast parameter
            my $ecucSettingsFast_ph = $ecucPostBuildConfig_ph->{'WdgSettingsFast'}{'WdgTimeout'}{'content'};

            # Get WdgSettingsSlow parameter
            my $ecucSettingsSlow_ph = $ecucPostBuildConfig_ph->{'WdgSettingsSlow'}{'WdgTimeout'}{'content'};

            #  Get all Postbuild Configurations
            $contentsGenFile2_s  .= "        ".$tempIndex3_s.".".$PbVarName_s." : \n";

            # Print the Default Mode value
            if($ecucWdgDefaultMode eq "WDGIF_FAST_MODE" )
            {
                 $contentsGenFile2_s  .= "              Default Mode : Fast Mode \n";
            }
            elsif($ecucWdgDefaultMode eq "WDGIF_SLOW_MODE" )
            {
                 $contentsGenFile2_s  .= "              Default Mode : Slow Mode \n";
            }
            elsif($ecucWdgDefaultMode eq "WDGIF_OFF_MODE" )
            {
                 $contentsGenFile2_s  .= "              OFF Mode is not allowed as Default Mode \n";
            }

            # Print the 'Fast' mode timeout value
            $contentsGenFile2_s  .= "              Fast Mode Timeout Value : ".$ecucSettingsFast_ph." ms\n";

            # Print the 'Slow' mode timeout value
            $contentsGenFile2_s  .= "              Slow Mode Timeout Value : ".$ecucSettingsSlow_ph." ms\n \n";
            $contentsGenFile2_s .= "       ---------------------------------------------------------------------------------\n\n";
            $tempIndex3_s++;
         }
         $tempIndex3_s = 1;
         $tempIndex2_s++;
    }

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    my $Wdgoutput;
    $Wdgoutput .= $contentsGenFile1_s;
    $Wdgoutput .= $ConfiguredWdg;
    $Wdgoutput .= $contentsGenFile2_s;
    # Call the function to generate the report
    conf_process::GenerateFile($dirDestination_ps . $nameGenFile_s, $Wdgoutput);

}

#----------------------------------------------------------------------------------------------------------------------
# Validate: Called by the configuration framework to allow ECUC processors to validate
# the Watchdog Gtm configuration
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Validate
{
    # Variable for Error Message
    my $nameAction_s = $_[0];

    # Get the Machine Type
    my $xMachineFam_s = GetMachineFamily();

    # Get the configured machine sub device type from Mcu
    my $ecucCpuType_s = GetMachineSubDev();

    #  Get the allowed Watchdog shortnames from device content list
    my $wdtInfix_pa = $DevContents_ch{$ecucCpuType_s}->{'Shortnames'};

    # Get Configuration values of all CPU Wdg timers
    my $wdgValues_ph = conf_process::Pop('Wdg');

    # Flag to indicate whether the allowed watchdog's configuration is available.
    # Value=1, indicates allowed watchdog's configuration is available
    # Value=0, indicates allowed watchdog's configuration is not available
    my $allowedWdgFound_s = 0;

    # Validate the machine type
    if($xMachineFam_s ne "MCU_RB_IFX_UC1")
    {
        conf_process::Exit("ERROR: Unknown device is configured in Mcu. Expected device is IFX");
    }
    else
    {
        # Access the allowed watchdog shortnames from 1st foreach loop. Access configured watchdogs shortnames from 2nd foreach loop.
		# Compare each allowed watchdog shortname against the configured watchdog shortnames until the match found, i.e. check whether all the allowed watchdogs are configured or not.
        # If match found, proceed with the validation of configuration parameters, otherwise break the build and throw error message.
        foreach my $wdgShortname_s (@{$wdtInfix_pa})
        {
            # Reset the flag after every execution of 1st foreach loop
            $allowedWdgFound_s = 0;

            # Access all the configured watchdogs for the selected device
            foreach my $wdgEcucVal_ph (sort({$a->{'Wdg__KEY'}{'content'} cmp
                                      $b->{'Wdg__KEY'}{'content'}} @{$wdgValues_ph}))
            {
                # Get configured WDT shortnames
                my $wdgValuesKey_s = $wdgEcucVal_ph->{'Wdg__KEY'}{'content'};

                # Check if each and every allowed watchdog's configuration is available
                if ($wdgShortname_s eq $wdgValuesKey_s)
                {

                    # Set the flag when the shortnames of allowed and configured watchdogs are matching
                    $allowedWdgFound_s = 1;

                    # VALIDATION FOR GENERAL CONTAINER PARAMETERS


                    # Get general information from ECUC values
                    my $ecucGeneral_ph = $wdgEcucVal_ph->{'WdgGeneral'};

                    # If general container configuration does not exists, throw error message
                    if (!defined($ecucGeneral_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Container 'WdgGeneral' is not configured in ECU configuration parameters!");
                    }

                    # VALIDATE THE DEVELOPMENT ERROR DETECTION SWITCH

                    # Get development error detection switch value
                    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'WdgDevErrorDetect'};

                    # If development error detection setting does not exists, throw error message
                    if (!defined($ecucDevErrorDetect_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgDevErrorDetect' is not configured !");
                    }

                    # If development error detection value is other than true or false or if it is empty, throw error message
                    if ((length($ecucDevErrorDetect_ph->{'content'}) == 0) || (($ecucDevErrorDetect_ph->{'content'} ne "true") && ($ecucDevErrorDetect_ph->{'content'} ne "false")))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The development error detection tag contains Invalid value. Allowed values are either TRUE or FALSE!");
                    }


                    # VALIDATE THE DISABLE WDG DURING RUNTIME SWITCH

                    # Get Disable wdg during runtime switch value
                    my $ecucDisableAllowed_ph = $ecucGeneral_ph->{'WdgDisableAllowed'};

                    # If Disable wdg during runtime setting does not exists, throw error message
                    if (!defined($ecucDisableAllowed_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgDisableAllowed' is not configured !");
                    }

                    # If Disable wdg during runtime value is other than true or false or if it is empty, throw error message
                    if ((length($ecucDisableAllowed_ph->{'content'}) == 0) || (($ecucDisableAllowed_ph->{'content'} ne "true") && ($ecucDisableAllowed_ph->{'content'} ne "false")))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The Watchdog Disable Allowed tag contains Invalid value. Allowed values are either TRUE or FALSE!");
                    }


                    # VALIDATE THE WATCHDOG INDEX VALUE

                    # Get Watchdog Index value
                    my $ecucIndex_ph = $ecucGeneral_ph->{'WdgIndex'};

                    # If the Watchdog Index setting does not exists, throw error message
                    if (!defined($ecucIndex_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgIndex' is not configured!");
                    }

                    # If the Watchdog Index value contains invalid characters or is empty, throw error message
                    # \D = [^0-9]
                    if ((length($ecucIndex_ph->{'content'}) == 0) || ($ecucIndex_ph->{'content'} =~ /\D/))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The Watchdog Index contains invalid characters or is empty. The allowed value is from 0 to 255!");
                    }

                    # If the Watchdog Index value is greater than the max allowed value-255, throw error message
                    if ($ecucIndex_ph->{'content'} > 255)
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The Watchdog Index value ($ecucIndex_ph->{'content'}) is greater than 255. The allowed value is from 0 to 255!");
                    }


                    # VALIDATE THE MAX TIMEOUT VALUE

                    my $ecucMaxTimeout_ph = $ecucGeneral_ph->{'WdgMaxTimeout'};

                    # If the Watchdog Max timeout setting does not exists, throw error message
                    if (!defined($ecucMaxTimeout_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgMaxTimeout' is not configured!");
                    }

                    my $maxTimeout_s = $ecucMaxTimeout_ph->{'content'};

                    # If The Watchdog Max timeout contains invalid characters or is empty, throw error message
                    # \d = [0-9]
                    if ((length($maxTimeout_s) == 0) || ($maxTimeout_s !~ /^\d*\.?\d+$/) )
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The WdgMaxTimeout contains invalid characters or is empty");
                    }

                    # If The Watchdog Max timeout is greater than the max allowed value -> 10.7 seconds, throw error message
                    if ($maxTimeout_s > 10.7)
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The WdgMaxTimeout ($maxTimeout_s) is greater than 10.7 seconds. The value configured shoud be less than or equal to 10.7 seconds!");
                    }


                    # VALIDATE  THE INITIAL TIMEOUT VALUE

                    my $ecucInitialTimeout_ph = $ecucGeneral_ph->{'WdgInitialTimeout'};

                    # If The Watchdog Initial timeout setting does not exists, throw error message
                    if (!defined($ecucInitialTimeout_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgInitialTimeout' is not configured!");
                    }
                    my $initialTimeout_s = $ecucInitialTimeout_ph->{'content'};

                    # If The Watchdog Initial Timeout contains invalid characters or is empty, throw error message
                    # \d = [0-9]
                    if ((length($initialTimeout_s) == 0) || ($initialTimeout_s !~ /^\d*\.?\d+$/))
                    {

                        conf_process::Exit("ERROR ($nameAction_s): The WdgInitialTimeout contains invalid characters or is empty!");
                    }

                    # If The Watchdog Initial Timeout is greater than the max timeout, throw error message
                    if (($initialTimeout_s > $ecucMaxTimeout_ph->{'content'}))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The WdgInitialTimeout ($initialTimeout_s), is greater than the max timeout ($ecucMaxTimeout_ph->{'content'})!");
                    }


                    # VALIDATE THE RUN AREA VALUE

                    my $ecucRunArea_ph = $ecucGeneral_ph->{'WdgRunArea'};

                    # If The Run Area setting does not exists, throw error message
                    if (!defined($ecucRunArea_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgRunArea' is not configured!");
                    }

                    # If The Run Area tag value is other than ROM or RAM or is empty, throw error message
                    if ((length($ecucRunArea_ph->{'content'}) == 0) || (($ecucRunArea_ph->{'content'} ne "ROM") && ($ecucRunArea_ph->{'content'} ne "RAM")))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The WdgRunArea tag contains invalid characters or is empty. Allowed values are either ROM or RAM!");
                    }


                    # VALIDATE  THE TRIGGER LOCATION VALUE

                    my $ecucTriggerLocation_ph = $ecucGeneral_ph->{'WdgTriggerLocation'};

                    # If The Trigger Location setting does not exists, throw error message
                    if (!defined($ecucTriggerLocation_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgTriggerLocation' is not configured!");
                    }

                    # If The Trigger Location tag contains invalid characters or is empty, throw error message
                    #\W = [^0-9a-zA-Z]
                    if ((length($ecucTriggerLocation_ph->{'content'}) == 0) || ($ecucTriggerLocation_ph->{'content'} =~ /[\W]/))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The Trigger Location tag contains invalid characters or is empty!");
                    }


                    # VALIDATE THE VERSION INFO API SWITCH

                    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'WdgVersionInfoApi'};

                    # If The version info API setting does not exists, throw error message
                    if (!defined($ecucVersionInfoApi_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgVersionInfoApi' is not configured!");
                    }

                    # If The version info API tag is other than true or false or is empty, throw error message
                    if ((length($ecucVersionInfoApi_ph->{'content'}) == 0) || (($ecucVersionInfoApi_ph->{'content'} ne "true") && ($ecucVersionInfoApi_ph->{'content'} ne "false")))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): The version info API tag contains Invalid value. Allowed values are either TRUE or FALSE!");
                    }


                    # VALIDATE THE MX17 LEGACY SWITCH

                    my $ecucLegacySupport_ph = $ecucGeneral_ph->{'WdgLegacySupport'};

                    # If The legacy support tag is other than true or false or if it is empty, throw error message

                    if (defined($ecucLegacySupport_ph))
                    {
                        if ((length($ecucLegacySupport_ph->{'content'}) == 0) || (($ecucLegacySupport_ph->{'content'} ne "true") && ($ecucLegacySupport_ph->{'content'} ne "false")))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The Legacy support tag contains Invalid value. Allowed values are either TRUE or FALSE!");
                        }
                    }

                    # VALIDATE THE LEGACY SERVICING SWITCH

                    my $ecucLegacyService_ph = $ecucGeneral_ph->{'WdgLegacyService'};

                    # If The legacy Service tag is other than true or false or if it is empty, throw error message

                    if (defined($ecucLegacyService_ph))
                    {
                        if ((length($ecucLegacyService_ph->{'content'}) == 0) || (($ecucLegacyService_ph->{'content'} ne "true") && ($ecucLegacyService_ph->{'content'} ne "false")))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The Legacy Service tag contains Invalid value. Allowed values are either TRUE or FALSE!");
                        }
                    }

                    # VALIDATE POSTBUILD CONFIGURATION PARAMETERS

                    my $temp_ph;

                    # Get SettingsConfig information from ECUC values
                    $temp_ph = $wdgEcucVal_ph->{'WdgSettingsConfig'};

                    # If the post build configuration container does not exists, throw error message
                    if (scalar(@{$temp_ph}) == 0)
                    {
                      conf_process::Exit("ERROR ($nameAction_s): Container 'WdgSettingsConfig' is not configured in ECU configuration parameters!");
                    }

                    foreach my $ecucPostBuildConfig_ph (@$temp_ph)
                    {

                        # VALIDATE THE DEFAULT MODE VALUE

                        my $ecucDefaultMode_ph = $ecucPostBuildConfig_ph->{'WdgDefaultMode'};
                        my $defaultMode_s = $ecucDefaultMode_ph->{'content'};

                        # if the DefaultMode setting does not exists, throw error message
                        if (!defined($ecucDefaultMode_ph))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgDefaultMode' is not configured!");
                        }

                        # If the DefaultMode tag contains invalid characters or is empty, throw error message
                        if ((length($defaultMode_s) == 0) || ($defaultMode_s =~ /\d/))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The WdgDefaultMode tag contains invalid characters or is empty. Allowed values are either WDGIF_FAST_MODE or WDGIF_SLOW_MODE!");
                        }

                        # If the DefaultMode is Off Mode, throw error message
                        if ($defaultMode_s =~ /^WDGIF_OFF_MODE$/)
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The Default mode of watchdog cannot be WDGIF_OFF_MODE! \n");
                        }

                        # If the DefaultMode tag is other than Fast or Slow mode, throw error message
                        if (!(($defaultMode_s =~ /^WDGIF_FAST_MODE$/) || ($defaultMode_s =~ /^WDGIF_SLOW_MODE$/)))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The WdgDefaultMode tag contains invalid configuration. Allowed values are either WDGIF_FAST_MODE or WDGIF_SLOW_MODE!");
                        }



                        # VALIDATE THE VALUE FOR 'FAST' MODE TIMEOUT OF WDG DRIVER

                        my $ecucSettingsFast_ph = $ecucPostBuildConfig_ph->{'WdgSettingsFast'};

                        # If the Fast Mode setting is not found in Postbuild configuraion container, throw error message
                        if (!defined($ecucSettingsFast_ph))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): Container 'WdgSettingsFast' is not configured in Postbuild configuration container!");
                        }
                        my $ecucTimeoutFast_ph = $ecucSettingsFast_ph->{'WdgTimeout'};

                        # If the timeout value for 'Fast' mode does not exists, throw error message
                        if (!defined($ecucTimeoutFast_ph))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): Parameter' WdgSettingsFast->WdgTimeout' for 'Fast Mode' is not configured!");
                        }

                        # If the Fast mode Timeout contains invalid characters or is empty, throw error message
                        # \d = [0-9]
                        if ((length($ecucTimeoutFast_ph->{'content'}) == 0) || ($ecucTimeoutFast_ph->{'content'} =~ /\D/))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The Fast mode WdgTimeout contains invalid characters or is empty!");
                        }

                        # Get Maximum timeout value

                        my $fastTimeout_s = $ecucTimeoutFast_ph->{'content'};

                        # Convert Maximum timeout value into milliseconds and store
                        $maxTimeout_s = $maxTimeout_s * 1000 ;

                        # If the Fast mode Timeout is greater than the max timeout, throw error message
                        if (($fastTimeout_s > $maxTimeout_s))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The WdgTimeout for Fast mode ($fastTimeout_s), is greater than the max timeout ($maxTimeout_s)!");
                        }


                        # VALIDATE THE VALUE FOR 'SLOW' MODE TIMEOUT OF WDG DRIVER

                        my $ecucSettingsSlow_ph = $ecucPostBuildConfig_ph->{'WdgSettingsSlow'};

                        # If the Slow Mode setting is not found in Postbuild configuraion container, throw error message
                        if (!defined($ecucSettingsSlow_ph))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): Container 'WdgSettingsSlow' is not configured in WdgSettingsConfig container!");
                        }
                        my $ecucTimeoutSlow_ph = $ecucSettingsSlow_ph->{'WdgTimeout'};

                        # If the Watchdog timeout value for 'Slow' mode does not exists, throw error message
                        if (!defined($ecucTimeoutSlow_ph))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgSettingsSlow->WdgTimeout' for 'Slow Mode' is not configured!");
                        }

                        # If the Slow mode Timeout contains invalid characters or is empty, throw error message
                        # \d = [0-9]
                        if ((length($ecucTimeoutSlow_ph->{'content'}) == 0) || ($ecucTimeoutSlow_ph->{'content'} =~ /\D/))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The Slow mode WdgTimeout contains invalid characters or is empty!");
                        }
                        my $slowTimeout_s = $ecucTimeoutSlow_ph->{'content'};

                        # If the Timeout for Slow mode is greater than the max timeout, throw error message
                        if (($slowTimeout_s > $maxTimeout_s))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The WdgTimeout for Slow mode ($slowTimeout_s), is greater than the max timeout ($maxTimeout_s)!");
                        }


                        # VALIDATE  THE VALUE FOR 'OFF' MODE TIMEOUT OF WDG DRIVER

                        my $ecucSettingsOff_ph = $ecucPostBuildConfig_ph->{'WdgSettingsOff'};

                        # If the Off Mode setting is not found in Postbuild configuration container, throw error message
                        if (!defined($ecucSettingsOff_ph))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): Container 'WdgSettingsOff' is not configured in Postbuild configuration container!");
                        }
                        my $ecucTimeoutOff_ph = $ecucSettingsOff_ph->{'WdgTimeout'};

                        # If the Watchdog timeout value for 'Off' mode does not exists, throw error message
                        if (!defined($ecucTimeoutOff_ph))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): Parameter 'WdgSettingsOff->WdgTimeout' for 'Off Mode' s not configured!");
                        }
                        # If the Off mode WdgTimeout contains invalid characters or is empty, throw error message
                        if ((length($ecucTimeoutOff_ph->{'content'}) == 0) || ($ecucTimeoutOff_ph->{'content'} =~ /\D/))
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The Off mode WdgTimeout contains invalid characters or is empty!");
                        }
                        if ($ecucTimeoutOff_ph->{'content'} !~ /^0$/)
                        {
                            conf_process::Exit("ERROR ($nameAction_s): The configured Off mode WdgTimeout value ($ecucTimeoutOff_ph->{'content'}) cannot be other than '0' !");
                        }
                    }
                    # Exit the 2nd(nested) foreach loop, if the allowed watchdog's configuration found
                    last;
                }
            }
            # Build should break and throw error message when the allowed watchdog's configuration is not found
            if ($allowedWdgFound_s == 0)
            {
                conf_process::Exit("ERROR: The configuration for the $wdgShortname_s watchdog, is missing");
            }
        }

    }

}



#----------------------------------------------------------------------------------------------------------------------
# CheckUniqueIndex: checks for unique Indexes for the configured watchdogs
#
# Parameters:
# $_[0]: Pointer to path of C - files [IN]
# $_[1]: Pointer to path of H - files [IN]
# $_[2]: Name of the WDT for whcih the files need to be generated [IN]
# $_[3]: Content of the info to be put inside the file [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateEmptyFiles
{
  # Store supplied information
  my $path_dest_s     = $_[0];
  my $WdtName         = $_[1];
  my $strContent_s    = $_[2];

  # generate empty files
  conf_process::GenerateFile($path_dest_s . $WdtName."_PBcfg.c",  $strContent_s);
  conf_process::GenerateFile($path_dest_s . $WdtName."_PBcfg.h",  $strContent_s);
  conf_process::GenerateFile($path_dest_s . $WdtName."_Cfg.h",    $strContent_s);
  conf_process::GenerateFile($path_dest_s . $WdtName."_Irq.c",    $strContent_s);
  conf_process::GenerateFile($path_dest_s . $WdtName.".c",        $strContent_s);
  conf_process::GenerateFile($path_dest_s . $WdtName.".h",        $strContent_s);
}

#----------------------------------------------------------------------------------------------------------------------
# CheckUniqueIndex: checks for unique Indexes for the configured watchdogs
#
# Parameters:
# $_[0]: Pointer to path of C - files [IN]
# $_[1]: Pointer to path of H - files [IN]
# $_[2]: Name of the WDT for whcih the files need to be generated [IN]
# $_[3]: Content of the info to be put inside the file [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateEmptyFile
{
  # Store supplied information
  my $path_dest_s     = $_[0];
  my $WdtName         = $_[1];
  my $strContent_s    = $_[2];

  # generate empty files
  conf_process::GenerateFile($path_dest_s . $WdtName.".c",        $strContent_s);
  conf_process::GenerateFile($path_dest_s . $WdtName.".h",        $strContent_s);
}

#----------------------------------------------------------------------------------------------------------------------
# CheckUniqueIndex: checks for unique Indexes for the configured watchdogs
#
# Parameters:
# $_[0]: Pointer to Shortnames list for the configured device [IN]
# $_[1]: pointer to the config hash 'Wdg' [IN]
#----------------------------------------------------------------------------------------------------------------------

sub CheckUniqueIndex
{
    # Store supplied information
    my $WdtInfix_p      = $_[0];
    my $WdgValues_ph    = $_[1];

    my @Wdg_IdCheck;

    foreach my $WdgInfix (@{$WdtInfix_p})
    {
        foreach my $WdgEcucVal (@{$WdgValues_ph})
        {
            my $WdgValuesKey = $WdgEcucVal->{'Wdg__KEY'}{'content'};
            if ($WdgValuesKey eq $WdgInfix)
            {
                my $WdgIndex = $WdgEcucVal->{'WdgGeneral'}{'WdgIndex'}{'content'};
                if (@Wdg_IdCheck == 0)
                {
                    push @Wdg_IdCheck,
                        {
                        'Wdg_Id'    => {'content' => $WdgIndex},
                        'Wdg_Name'  => {'content' => $WdgInfix}
                        };
                }
                else
                {
                    my $ErrVal = 'NO_ERROR';
                    foreach my $Id (@Wdg_IdCheck)
                    {
                        my $Index = $Id->{'Wdg_Id'}{'content'};
                        conf_process::Log("Comapring $WdgIndex with $Index");
                        if ($WdgIndex == $Index)
                        {
                            $ErrVal = $Id->{'Wdg_Name'}{'content'};
                        }
                    }

                    if ($ErrVal eq 'NO_ERROR')
                    {
                        push @Wdg_IdCheck,
                            {
                            'Wdg_Id'    => {'content' => $WdgIndex},
                            'Wdg_Name'  => {'content' => $WdgInfix}
                            };
                    }
                    else
                    {
                        conf_process::Exit("ERROR: The Index '$WdgIndex' is used by $WdgInfix and $ErrVal. Kindly use unique Indexes for different watchdogs!");
                    }
                }
                last;
            }

        }
    }
}



#----------------------------------------------------------------------------------------------------------------------
# GetMachineSubDev: Returns the configured machine sub device type from Mcu
#
# Parameters:
#----------------------------------------------------------------------------------------------------------------------

sub GetMachineSubDev
{
  my $xMachineDev_s;
  my $ecucMcu_ph = conf_process::Pop("Mcu");

  if (   (exists($ecucMcu_ph->{McuRbCpuInformation}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineDev}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineDev}{content})))
  {
    $xMachineDev_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineDev}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of rba_WdgIfx: CPU info (machine sub device type) not found.");
  }

  return $xMachineDev_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetMachineFamily: Returns the configured Machine Family from Mcu
#
# Parameters:
#----------------------------------------------------------------------------------------------------------------------

sub GetMachineFamily
{
  my $xMachineFam_s;
  my $ecucMcu_ph = conf_process::Pop("Mcu");

  if (   (exists($ecucMcu_ph->{McuRbCpuInformation}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content})))
  {
    $xMachineFam_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of rba_WdgIfx: CPU info (machine type) not found.");
  }

  return $xMachineFam_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;

    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'WdgGeneral'};
    if (!defined($ecucGeneral_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
    }

    # Validate and store the development error detection switch
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'WdgDevErrorDetect'};
    if (!defined($ecucDevErrorDetect_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
    }
    $result_h{'WdgDevErrorDetect'} = conf_process::GetBoolean($ecucDevErrorDetect_ph->{'content'}, 'WdgGeneral->WdgDevErrorDetect');

    # Validate and store the Disable wdg during runtime switch
    my $ecucDisableAllowed_ph = $ecucGeneral_ph->{'WdgDisableAllowed'};
    if (!defined($ecucDisableAllowed_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No Watchdog Disable config 'WdgDisableAllowed' setting found!");
    }
    $result_h{'WdgDisableAllowed'} = conf_process::GetBoolean($ecucDisableAllowed_ph->{'content'}, 'WdgGeneral->WdgDisableAllowed');

    # Validate and store the Watchdog Index value
    my $ecucIndex_ph = $ecucGeneral_ph->{'WdgIndex'};
    if (!defined($ecucIndex_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No Watchdog Index found!");
    }
    if ((length($ecucIndex_ph) == 0) || ($ecucIndex_ph->{'content'} =~ /\D/))
    {
        conf_process::Exit("ERROR ($nameAction_s): The Watchdog Index contains invalid characters or is empty!");
    }
    $result_h{'WdgIndex'} = $ecucIndex_ph->{'content'};

    # Validate and store the Max Timeout value
    my $ecucMaxTimeout_ph = $ecucGeneral_ph->{'WdgMaxTimeout'};
    if (!defined($ecucMaxTimeout_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No Watchdog Max timeout value found!");
    }
    my $buffer = $ecucMaxTimeout_ph->{'content'};
    # Remove whitespaces
    $buffer =~ s/\s*//sg ;
    #if ((length($ecucMaxTimeout_ph) == 0) || ($ecucMaxTimeout_ph->{'content'} !~ /\d+\.\d+|\d+\.|\.\d+|\d+/) )
    #if ((length($ecucMaxTimeout_ph) == 0) || ($ecucMaxTimeout_ph->{'content'} !~ /[0-9]+\.[0-9]+|[0-9]+\.|\.[0-9]+/) )
    if ((length($ecucMaxTimeout_ph) == 0) || ($buffer !~ /\d+/) )
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgMaxTimeout contains invalid characters or is empty");
    }
    if ($buffer > 10.7)
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgMaxTimeout is greater than 65.535 seconds! Autosar max allowed is 65.535 seconds");
    }
    $buffer = sprintf("%.3f", $buffer);
    $buffer = $buffer * 1000;
    $result_h{'WdgMaxTimeout'} = $buffer;

    # Validate and store the Initial Timeout value
    my $ecucInitialTimeout_ph = $ecucGeneral_ph->{'WdgInitialTimeout'};
    if (!defined($ecucInitialTimeout_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No Watchdog Initial timeout value found!");
    }
    $buffer = $ecucInitialTimeout_ph->{'content'};
    # Remove whitespaces
    $buffer =~ s/\s*//sg ;
    if ((length($buffer) == 0) || ($buffer !~ /\d+/) )
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgInitialTimeout contains invalid characters or is empty!");
    }
    $buffer = sprintf("%.3f", $buffer);

    if (($buffer > $ecucMaxTimeout_ph->{'content'}))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgInitialTimeout $buffer is greater than the max timeout $ecucMaxTimeout_ph->{'content'}!");
    }
    # Convert into miliseconds and store
    $result_h{'WdgInitialTimeout'} = $buffer * 1000;

    # Validate and store the Run Area value
    my $ecucRunArea_ph = $ecucGeneral_ph->{'WdgRunArea'};
    if ((length($ecucRunArea_ph->{'content'}) == 0) || ($ecucRunArea_ph->{'content'} !~ /[A-Za-z]/))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgRunArea tag contains invalid characters or is empty!");
    }
    $result_h{'WdgRunArea'} = $ecucRunArea_ph->{'content'};

    # Validate and store the Trigger Location value
    my $ecucTriggerLocation_ph = $ecucGeneral_ph->{'WdgTriggerLocation'};
    if ((length($ecucTriggerLocation_ph->{'content'}) == 0) || ($ecucTriggerLocation_ph->{'content'} !~ /[A-Za-z]/))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgRunArea tag contains invalid characters or is empty!");
    }
    $result_h{'WdgTriggerLocation'} = $ecucTriggerLocation_ph->{'content'};

    # Validate and store the version info API switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'WdgVersionInfoApi'};
    if (!defined($ecucVersionInfoApi_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
    }
    $result_h{'WdgVersionInfoApi'} = conf_process::GetBoolean($ecucVersionInfoApi_ph->{'content'},'WdgGeneral->WdgVersionInfoApi');

    # Validate and store the Mx17 legacy switch
    my $ecucLegacySupport_ph = $ecucGeneral_ph->{'WdgLegacySupport'};
    if (!defined($ecucLegacySupport_ph))
    {
        $result_h{'WdgLegacySupport'} = '0';
    }
    else
    {
        $result_h{'WdgLegacySupport'} = conf_process::GetBoolean($ecucLegacySupport_ph->{'content'}, 'WdgGeneral->WdgLegacySupport');
    }

    # Validate and store the legacy Servicing
    my $ecucLegacySrcSupport_ph = $ecucGeneral_ph->{'WdgLegacyService'};
    if (!defined($ecucLegacySrcSupport_ph))
    {
        $result_h{'WdgLegacyService'} = '0';
    }
    else
    {
        $result_h{'WdgLegacyService'} = conf_process::GetBoolean($ecucLegacySrcSupport_ph->{'content'}, 'WdgGeneral->WdgLegacyService');
    }

    # Return result
    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDemEventPara: Checks the validity of the Dem Event Parameter configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetDemEventPara
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;

    # Get DemEventParameter information from ECUC values
    my $ecucDemEventPara_ph = $ecuc_ph->{'WdgDemEventParameterRefs'};
    if (!defined($ecucDemEventPara_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No WdgDemEventParameterRefs data found in ECU configuration parameters!");
    }

    # Validate and store the WDG_E_DISABLE_REJECTED value
    my $ecucEDisableRej_ph = $ecucDemEventPara_ph->{'WDG_E_DISABLE_REJECTED'};
    my $buffer = $ecucEDisableRej_ph->{'content'};
    $buffer =~ s/^\/\D+\///;
    if ((length($ecucEDisableRej_ph->{'content'}) == 0))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WDG_E_DISABLE_REJECTED tag is empty!");
    }
    $result_h{'WDG_E_DISABLE_REJECTED'} = $buffer;

    # Validate and store the WDG_E_MODE_FAILED value
    my $ecucEModeFail_ph = $ecucDemEventPara_ph->{'WDG_E_MODE_FAILED'};
    $buffer = $ecucEModeFail_ph->{'content'};
    $buffer =~ s/^\/\D+\///;
    if ((length($buffer) == 0))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WDG_E_MODE_FAILED tag is empty!");
    }
    $result_h{'WDG_E_MODE_FAILED'} = $buffer;

    # Return result
    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetSettingsConfig: Checks the validity of the WdgSettingsConfig data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetSettingsConfig
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my @WdgPbSettingsConfig;

  my $Temp_pa;


  # Postbuild files
  # Loop over all available PostBuild configurations, means each array index
  #foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph->{GptChannelConfiguration}})
  # Get SettingsConfig information from ECUC values
  $Temp_pa = $ecuc_ph->{'WdgSettingsConfig'};

  if (scalar(@{$Temp_pa}) == 0)
  {
    conf_process::Exit("ERROR ($nameAction_s): No WdgSettingsConfig data found in ECU configuration parameters!");
  }

  foreach my $ecucPostBuildConfig_ph (sort({$a->{'WdgSettingsConfig__KEY'}{'content'} cmp
                                            $b->{'WdgSettingsConfig__KEY'}{'content'}} @{$Temp_pa}))
  {
    my %result_h;
    my %ResultSettingsFast;
    my %ResultSettingsSlow;
    my $PbVarName_s = $ecucPostBuildConfig_ph->{'WdgSettingsConfig__KEY'}{'content'};
    $result_h{'WdgSettingsConfig__KEY'}{'content'} = $PbVarName_s;

    # Validate and store the Default Mode value
    my $ecucDefaultMode_ph = $ecucPostBuildConfig_ph->{'WdgDefaultMode'};
    my $Buffer = $ecucDefaultMode_ph->{'content'};
    if ((length($Buffer) == 0) || ($Buffer =~ /\d/))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgDefaultMode tag contains invalid characters or is empty!");
    }
    if ($Buffer =~ /^WDGIF_OFF_MODE$/)
    {
        conf_process::Exit("ERROR ($nameAction_s): The Default mode of watchdog cannot be WDGIF_OFF_MODE! \n");
    }
    if (!(($Buffer =~ /^WDGIF_FAST_MODE$/) || ($Buffer =~ /^WDGIF_SLOW_MODE$/)))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgDefaultMode tag contains invalid configuration!");
    }
    $result_h{'WdgDefaultMode'} = $Buffer;

    # Validate and store the value for 'Fast' mode of Wdg driver
    my $ecucSettingsFast_ph = $ecucPostBuildConfig_ph->{'WdgSettingsFast'};
    if (!defined($ecucSettingsFast_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No WdgSettingsFast data found in WdgSettingsConfig configuration parameters!");
    }
    my $ecucTimeoutFast_ph = $ecucSettingsFast_ph->{'WdgTimeout'};
    if (!defined($ecucTimeoutFast_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No Watchdog timeout value for 'Fast' setting found!");
    }
    if ((length($ecucTimeoutFast_ph->{'content'}) == 0) || ($ecucTimeoutFast_ph->{'content'} !~ /[0-9]/))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgTimeout contains invalid characters or is empty or is greater than the max timeout!");
    }
    $ResultSettingsFast{'WdgTimeout'} = $ecucTimeoutFast_ph->{'content'};
    $result_h{'WdgSettingsFast'} = \%ResultSettingsFast;

    # Validate and store the value for 'Slow' mode of Wdg driver
    my $ecucSettingsSlow_ph = $ecucPostBuildConfig_ph->{'WdgSettingsSlow'};
    if (!defined($ecucSettingsSlow_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No WdgSettingsSlow data found in WdgSettingsConfig configuration parameters!");
    }
    my $ecucTimeoutSlow_ph = $ecucSettingsSlow_ph->{'WdgTimeout'};
    if (!defined($ecucTimeoutSlow_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No Watchdog timeout value for 'Slow' setting found!");
    }
    if ((length($ecucTimeoutSlow_ph->{'content'}) == 0) || ($ecucTimeoutSlow_ph->{'content'} !~ /[0-9]/))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgTimeout contains invalid characters or is empty or is greater than the max timeout!");
    }
    $ResultSettingsSlow{'WdgTimeout'} = $ecucTimeoutSlow_ph->{'content'};
    $result_h{'WdgSettingsSlow'} = \%ResultSettingsSlow;

    push(@WdgPbSettingsConfig, \%result_h);

  }

  # Return result
  return @WdgPbSettingsConfig;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPublishedInfo: Checks the validity of the WdgPublishedInformation data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetPublishedInfo
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;

    # Get Published Information information from ECUC values
    my $ecucPublishedInfo_ph = $ecuc_ph->{'WdgPublishedInformation'};
    if (!defined($ecucPublishedInfo_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No WdgPublishedInformation data found in ECU configuration parameters!");
    }

    # Validate and store the Trigger Mode value
    my $ecucTriggerMode_ph = $ecucPublishedInfo_ph->{'WdgTriggerMode'};
    if ((length($ecucTriggerMode_ph->{'content'}) == 0) || ($ecucTriggerMode_ph->{'content'} =~ /^\d/))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgTriggerMode tag contains invalid characters or is empty!");
    }
    if (($ecucTriggerMode_ph->{'content'} !~ /^WDG_BOTH$|^WDG_TOGGLE$|^WDG_WINDOW$/))
    {
        conf_process::Exit("ERROR ($nameAction_s): The WdgTriggerMode tag contains invalid configuration!");
    }
    $result_h{'WdgTriggerMode'} = $ecucTriggerMode_ph->{'content'};

    # Return result
    return %result_h;
}

#**********************************************************************************************************************
# File Generator function
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
# $_[4]: Reference to (already prepared) DEM Parameter configuration [IN]
# $_[5]: Reference to (already prepared) Published Information [IN]
# $_[6]: Reference to (already prepared) Settings Configuration (hardware) [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgH
{
    # Store supplied information
    my $nameAction_s            = $_[0];
    my $dirSource_s             = $_[1];
    my $dirDestination_s        = $_[2];
    my $ecucGeneral_ph          = $_[3];
    my $ecucPublishedInfo_ph    = $_[4];
    my $ecucSettingsConfig_ph   = $_[5];
    my $WdgShortName            = $_[6];

    # Load the template file
    my $nameTemplateFile_s = 'rba_WdgIfx_Module_Cfg.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    my $Wdg_GenFile_s = '';
    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        local $/;
        $Wdg_GenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    my $WdgInfixUCase = uc $WdgShortName;
    $Wdg_GenFile_s =~ s/<(\/WDG_INFIX_UCASE\/)+>/$WdgInfixUCase/g;

    my $ReplaceValue_s;
    my $WdgDefineval;
    # Fill out the WDG_CFG_DEV_ERROR_DETECT setting
    $ReplaceValue_s = ($ecucGeneral_ph->{'WdgDevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF';
    $Wdg_GenFile_s =~ s/<\/WDG_CFG_DEV_ERROR_DETECT\/>/$ReplaceValue_s/;

    # Fill out the WDG_CFG_DISABLE_ALLOW setting
    $ReplaceValue_s = ($ecucGeneral_ph->{'WdgDisableAllowed'} != 0) ? 'STD_ON' : 'STD_OFF';
    $Wdg_GenFile_s =~ s/<\/WDG_CFG_DISABLE_ALLOW\/>/$ReplaceValue_s/;

    # Fill out the WDG_CFG_ID setting
    $ReplaceValue_s = $ecucGeneral_ph->{'WdgIndex'};
    $Wdg_GenFile_s =~ s/<\/WDG_CFG_ID\/>/$ReplaceValue_s/;

    # Fill out the WDG_CFG_INIT_TIMEOUT setting
    $ReplaceValue_s = $ecucGeneral_ph->{'WdgInitialTimeout'};
    $ReplaceValue_s = "((uint16)".$ReplaceValue_s.")";
    $Wdg_GenFile_s =~ s/<\/WDG_CFG_INIT_TIMEOUT\/>/$ReplaceValue_s/;

    # Fill out the WDG_CFG_MAX_TIMEOUT setting
    $ReplaceValue_s = $ecucGeneral_ph->{'WdgMaxTimeout'};
    $ReplaceValue_s = "((uint16)".$ReplaceValue_s.")";
    $Wdg_GenFile_s =~ s/<\/WDG_CFG_MAX_TIMEOUT\/>/$ReplaceValue_s/;

    # Fill out the WDG_CFG_RUN_AREA setting
    $ReplaceValue_s = $ecucGeneral_ph->{'WdgRunArea'};
    $Wdg_GenFile_s =~ s/<\/WDG_CFG_RUN_AREA\/>/$ReplaceValue_s/;

    # Fill out the WDG_CFG_ISR setting
    $ReplaceValue_s = $ecucGeneral_ph->{'WdgTriggerLocation'};
    $Wdg_GenFile_s =~ s/<\/WDG_CFG_ISR\/>/$ReplaceValue_s/;

    # Fill out the WDG_CFG_VERSION_INFO_API setting
    $ReplaceValue_s = ($ecucGeneral_ph->{'WdgVersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF';
    $Wdg_GenFile_s =~ s/<\/WDG_CFG_VERSION_INFO_API\/>/$ReplaceValue_s/;

    # Fill out the Published Information
    $ReplaceValue_s = $ecucPublishedInfo_ph->{'WdgTriggerMode'};
    $Wdg_GenFile_s =~ s/<\/WDG_TRIGGER_MODE\/>/$ReplaceValue_s/;

    # Fill out the Mx17 Legacy support Information
    $ReplaceValue_s = ($ecucGeneral_ph->{'WdgLegacySupport'} != 0) ? 'STD_ON' : 'STD_OFF';
    $Wdg_GenFile_s =~ s/<\/WDG_MEDC17_API\/>/$ReplaceValue_s/;

    # Fill out the Legacy Service Information
    $ReplaceValue_s = ($ecucGeneral_ph->{'WdgLegacyService'} != 0) ? 'STD_ON' : 'STD_OFF';
    $Wdg_GenFile_s =~ s/<\/WDG_LEGACY_SERVICE\/>/$ReplaceValue_s/;

    # Write the filled out template to the output file
    my $nameGenFile_s = $WdgShortName.'_Cfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $Wdg_GenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgH: Generates the PostBuild header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) WdgSettingsConfig [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePBcfgH
{
  # Store supplied information
  my $nameAction_s          = $_[0];
  my $dirSource_s           = $_[1];
  my $dirDestination_s      = $_[2];
  my $ecucSettingsConfig_pa = $_[3];
  my $WdgShortName          = $_[4];

  my $ecucSettingsConfig_ph;
  my $ReplaceValue_s ='';
  my @PbVarNames_a = ();

  # Load the template file
  my $nameTemplateFile_s = 'rba_WdgIfx_Module_PbCfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $Wdg_GenFile_s = '';
  open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
      local $/;
      $Wdg_GenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  my $WdgInfixCCase = $WdgShortName;
  my $WdgInfixUCase = uc $WdgShortName;
  $Wdg_GenFile_s =~ s/<\/WDG_INFIX_CAMLECASE\/>/$WdgInfixCCase/g;
  $Wdg_GenFile_s =~ s/<\/WDG_INFIX_UCASE\/>/$WdgInfixUCase/g;


  # Postbuild files
  # Loop over all available PostBuild configurations, means each array index
  # Get SettingsConfig information from ECUC values

  foreach my $ecucPostBuildConfig_ph (@$ecucSettingsConfig_pa)
  {
    my $PbVarName_s;

    # Get postbuild variant name
    $PbVarName_s = $ecucPostBuildConfig_ph->{'WdgSettingsConfig__KEY'}{'content'};
    $PbVarName_s =~ m/^WdgSettingsConfig(.*)$/;
    $PbVarName_s = $1;

    # Store postbuild variant name for creation of redefinition macros below
    push(@PbVarNames_a, $PbVarName_s);

    # Fill out the WDG_CFG_HW section
    my $Wdg_temp;
    my $WdgFastPtr;
    my $WdgSlowPtr;

    $Wdg_temp = 'extern  rba_WdgIfx_ModeSettings_tst '.$WdgShortName.'ModeFast'.$PbVarName_s.';';
    $ReplaceValue_s .= $Wdg_temp;
    $ReplaceValue_s .= "\n";

    $Wdg_temp = 'extern  rba_WdgIfx_ModeSettings_tst '.$WdgShortName.'ModeSlow'.$PbVarName_s.';';
    $ReplaceValue_s .= $Wdg_temp;
    $ReplaceValue_s .= "\n";

    $Wdg_temp = 'extern  '.$WdgShortName.'_ConfigType '.$WdgShortName.'_ConfigSet'.$PbVarName_s.';';
    $ReplaceValue_s .= $Wdg_temp;
    $ReplaceValue_s .= "\n";

  }

  # Create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
  # -> place these macros just before the set of extern declarations
  if (scalar(@PbVarNames_a) > 1)
  {
    $ReplaceValue_s = join("", map(CreateDefine($WdgShortName . "_Config" . $_, $WdgShortName . "_ConfigSet" . $_),
                                   sort(@PbVarNames_a)))
                    . "\n"
                    . $ReplaceValue_s;
  }
  else
  {
    # Special treatment in case only one PB variant is present
    $ReplaceValue_s = CreateDefine($WdgShortName . "_Config", $WdgShortName . "_ConfigSet" . $PbVarNames_a[0])
                    . "\n"
                    . $ReplaceValue_s;
  }

  # Replace the WDG_CFG_HW section with the prepared values
  $Wdg_GenFile_s =~ s/<\/WDG_CFG_HW\/>/$ReplaceValue_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = $WdgShortName.'_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $Wdg_GenFile_s);

}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgC: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) WdgSettingsConfig [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePBcfgC
{
  # Store supplied information
  my $nameAction_s          = $_[0];
  my $dirSource_s           = $_[1];
  my $dirDestination_s      = $_[2];
  my $ecucSettingsConfig_pa = $_[3];
  my $WdgShortName          = $_[4];
  my $CommonCfgStr_ph       = $_[5];

  my $ecucSettingsConfig_ph;
    my $ReplaceValue_s ='';

  # Load the template file
  my $nameTemplateFile_s = 'rba_WdgIfx_Module_PbCfg.ct';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $Wdg_GenFile_s = '';
  open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
      local $/;
      $Wdg_GenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  my $WdgInfixCCase = $WdgShortName;
  $Wdg_GenFile_s =~ s/<\/WDG_INFIX_CAMLECASE\/>/$WdgInfixCCase/g;


  # Postbuild files
  # Loop over all available PostBuild configurations, means each array index
  #foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph->{GptChannelConfiguration}})
  # Get SettingsConfig information from ECUC values
  #my $temp_ph = $WdgEcucVal->{'WdgSettingsConfig'};
  #my $loop_count_s = 0;


  foreach my $ecucPostBuildConfig_ph (@$ecucSettingsConfig_pa)
  {

    my $PbVarName_s = $ecucPostBuildConfig_ph->{'WdgSettingsConfig__KEY'}{'content'};
    my $CfgStr_s = $PbVarName_s;
    $PbVarName_s =~ m/^WdgSettingsConfig(.*)$/;
    $PbVarName_s = $1;

    if (!defined($ecucPostBuildConfig_ph))
    {
      conf_process::Exit("ERROR ($nameAction_s): No WdgSettingsConfig data found in ECU configuration parameters!");
    }

    # Fill out the WDG_CFG_HW section
    my $Wdg_temp;
    my $WdgFastPtr;
    my $WdgSlowPtr;

    # Fast mode settings
    my $ecucSettingsFast_ph = $ecucPostBuildConfig_ph->{'WdgSettingsFast'};
    my $ecucWdgTimeoutF = $ecucSettingsFast_ph->{'WdgTimeout'};

    # Slow mode settings
    my $ecucSettingsSlow_ph = $ecucPostBuildConfig_ph->{'WdgSettingsSlow'};
    my $ecucWdgTimeoutS = $ecucSettingsSlow_ph->{'WdgTimeout'};

    # Defalut mode
    my $ecucWdgDefaultMode = $ecucPostBuildConfig_ph->{'WdgDefaultMode'};

    my $ecucWdgTimeoutF_ticks;
    my $ecucWdgTimeoutS_ticks;

    my $WdgMaxTimeout = $ecucWdgTimeoutF;
    if($ecucWdgTimeoutS >= $ecucWdgTimeoutF)
    {
        $WdgMaxTimeout = $ecucWdgTimeoutS;
    }

    # Calculate the timeouts in ticks based on the Wdg Timeout value
    if (($WdgMaxTimeout >= 0) && ($WdgMaxTimeout <= 419))
    {
        $ecucWdgTimeoutF_ticks = ceil( ((($ecucWdgTimeoutF / 3 * 156250 * 2) + 1) / (2 * 1000)) );
        $ecucWdgTimeoutS_ticks = ceil( ((($ecucWdgTimeoutS / 3 * 156250 * 2) + 1) / (2 * 1000)) );
    }
    elsif (($WdgMaxTimeout > 419) && ($WdgMaxTimeout < 6700))
    {
        $ecucWdgTimeoutF_ticks = ceil( ((($ecucWdgTimeoutF / 3 * 9765 * 2) + 1) / (2 * 1000)) );
        $ecucWdgTimeoutS_ticks = ceil( ((($ecucWdgTimeoutS / 3 * 9765 * 2) + 1) / (2 * 1000)) );
    }
    elsif ($WdgMaxTimeout >= 6700)
    {
        $ecucWdgTimeoutF_ticks = ceil( ((($ecucWdgTimeoutF / 3 * 610351 * 2) + 1) / (2 * 1000 * 1000)) );
        $ecucWdgTimeoutS_ticks = ceil( ((($ecucWdgTimeoutS / 3 * 610351 * 2) + 1) / (2 * 1000 * 1000)) );
    }

    $Wdg_temp = 'rba_WdgIfx_ModeSettings_tst '.$WdgShortName.'ModeFast'.$PbVarName_s.' =';
    $ReplaceValue_s .= $Wdg_temp;
    $ReplaceValue_s .= "\n{\n";
    $ReplaceValue_s .= "    WDGIF_FAST_MODE, /* Current Mode */\n";
    $ReplaceValue_s .= "    $ecucWdgTimeoutF, /* Timeout in ms */\n";
    $ReplaceValue_s .= "    $ecucWdgTimeoutF_ticks /* Timeout in ticks */\n";
    $ReplaceValue_s .= "};\n";
    $ReplaceValue_s .= "\n";

    $Wdg_temp = 'rba_WdgIfx_ModeSettings_tst '.$WdgShortName.'ModeSlow'.$PbVarName_s.' =';
    $ReplaceValue_s .= $Wdg_temp;
    $ReplaceValue_s .= "\n{\n";
    $ReplaceValue_s .= "    WDGIF_SLOW_MODE, /* Current Mode */\n";
    $ReplaceValue_s .= "    $ecucWdgTimeoutS, /* Timeout in ms */\n";
    $ReplaceValue_s .= "    $ecucWdgTimeoutS_ticks /* Timeout in ticks */\n";
    $ReplaceValue_s .= "};\n";
    $ReplaceValue_s .= "\n";

    $WdgFastPtr = '&'.$WdgShortName.'ModeFast'.$PbVarName_s;
    $WdgSlowPtr = '&'.$WdgShortName.'ModeSlow'.$PbVarName_s;
    $Wdg_temp = $WdgShortName.'_ConfigType '.$WdgShortName.'_ConfigSet'.$PbVarName_s.' =';
    $ReplaceValue_s .= $Wdg_temp;
    $ReplaceValue_s .= "\n{\n";
    $ReplaceValue_s .= "    $ecucWdgDefaultMode, /* Default Mode */\n";
    $ReplaceValue_s .= "    $WdgFastPtr, /* Pointer to the Fast mode settings */\n";
    $ReplaceValue_s .= "    $WdgSlowPtr /* Pointer to the Slow mode settings */\n";
    $ReplaceValue_s .= "};\n";
    $ReplaceValue_s .= "\n";

    #$TomInfo_h{$WdgInfix}={'TOM_MODULE'=>$WdgTomMod,'TOM_CH'=>$WdgTomCh} if(!exists $TomInfo_h{$WdgInfix});

    push (@{$CommonCfgStr_ph->{$CfgStr_s}}, $WdgShortName . '_ConfigSet' . $PbVarName_s);
  }

  #$TomInfo_h{$WdgInfix} = {'TOM_MODULE'=>$WdgTomMod,'TOM_CH'=>$WdgTomCh} if(!exists $TomInfo_h{$WdgInfix});

  # Replace the WDG_CFG_HW section with the prepared values
  $Wdg_GenFile_s =~ s/<\/WDG_CFG_HW\/>/$ReplaceValue_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = $WdgShortName.'_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $Wdg_GenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCommonHeader: Generates the common header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) WdgSettingsConfig [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCommonHeader
{
  # Store supplied information
  my $dirSource_s           = $_[0];
  my $dirDestination_s      = $_[1];

  # Load the template file
  my $HeaderTemplateFile_s = 'Wdg.ht';
  conf_process::Log("Loading template file \"$HeaderTemplateFile_s\".");

  my $Wdg_GenerateFile_s = '';
  open(TEMPLATE, '<' . $dirSource_s . $HeaderTemplateFile_s) or conf_process::Exit("ERROR Template file \"$HeaderTemplateFile_s\" not found.");
  {
      local $/;
      $Wdg_GenerateFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  # Write the filled out template to the output file
  my $GenFile_s = 'Wdg.h';
  conf_process::Log("Writing generated file \"$GenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $GenFile_s, $Wdg_GenerateFile_s);

}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCommonCfg: Generates the overall structure with references to data of each core
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) WdgSettingsConfig [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCommonCfg
{
  # Store supplied information
  my $nameAction_s          = $_[0];
  my $dirSource_s           = $_[1];
  my $dirDestination_s      = $_[2];
  my $WdtInfix_p            = $_[3];
  my $ecucCpuType           = $_[4];
  my $CommonCfgStr_ph = $_[5];

  my $xMachineFam_s;
  my $ecucSettingsConfig_ph;
  my $ReplaceValue_s ='';
  my $ReplacePbValue_s ='';
  my $ReplaceHeadder_s = '';
  my $ReplaceCfgPtr_s = '';

  $xMachineFam_s = GetMachineFamily();

  # Load the template file
  my $HeaderTemplateFile_s = 'Wdg_Ifx.ht';
    conf_process::Log("Loading template file \"$HeaderTemplateFile_s\".");

  my $Wdg_GenerateFile_s = '';
  open(TEMPLATE, '<' . $dirSource_s . $HeaderTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$HeaderTemplateFile_s\" not found.");
  {
      local $/;
      $Wdg_GenerateFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);


  # Postbuild files
  # Loop over all available PostBuild configurations, means each array index
  #foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph->{GptChannelConfiguration}})
  # Get SettingsConfig information from ECUC values
  #my $temp_ph = $WdgEcucVal->{'WdgSettingsConfig'};
  #my $loop_count_s = 0;

  foreach my $WdgInfix (@{$WdtInfix_p})
  {
    $ReplaceHeadder_s .= '#include '.'"'.$WdgInfix.'.h"';
    $ReplaceHeadder_s .= "\n";
  }

  # Replace the WDG_COMMON_CFG section with the prepared values
  $Wdg_GenerateFile_s =~ s/<\/WDG_INCLUDE_HEADDER\/>/$ReplaceHeadder_s/g;

  foreach my $WdgInfix (@{$WdtInfix_p})
  {
    $ReplaceCfgPtr_s .= "    " . $WdgInfix . "_ConfigType " . '*' . $WdgInfix . "_CfgPtr;\n";
  }

  my @ecucPostBuildCfgs_a = sort(keys(%{$CommonCfgStr_ph}));

  # Create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
  # -> place these macros just before the set of extern declarations
  if (scalar(@ecucPostBuildCfgs_a) > 1)
  {
    foreach my $ecucPostBuildCfg_s (@ecucPostBuildCfgs_a)
    {
      # Get PB variant name into $1
      $ecucPostBuildCfg_s =~ m/^WdgSettingsConfig(.*)$/;

      # Create redefinition macro
      $ReplacePbValue_s .= CreateDefine("Wdg_Config" . $1, $ecucPostBuildCfg_s);
    }
  }
  else
  {
    # Special treatment in case only one PB variant is present
    $ReplacePbValue_s .= CreateDefine("Wdg_Config", $ecucPostBuildCfgs_a[0]);
  }

  $ReplacePbValue_s .= "\n";

  foreach my $ecucPostBuildCfg_s (@ecucPostBuildCfgs_a)
  {
    $ReplacePbValue_s .= "extern Wdg_ConfigType const " . $ecucPostBuildCfg_s . ";\n";
  }

  # Replace the WDG_COMMON_CFG section with the prepared values
  $Wdg_GenerateFile_s =~ s/<\/WDG_CFG_STR\/>\n/$ReplaceCfgPtr_s/g;

  # Replace the WDG_CFG_PB_STR section with the prepared values
  $Wdg_GenerateFile_s =~ s/<\/WDG_CFG_PB_STR\/>/$ReplacePbValue_s/g;

  # Replace the WDG_MACHINE_TYPE section with the prepared values
  $Wdg_GenerateFile_s =~ s/<\/WDG_MACHINE_TYPE\/>/$xMachineFam_s/g;

  # Write the filled out template to the output file
  my $GenFile_s = 'Wdg_Ifx.h';
  conf_process::Log("Writing generated file \"$GenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $GenFile_s, $Wdg_GenerateFile_s);

  # Load the template file
  my $SourceTemplateFile_s = 'Wdg_Ifx.ct';
  conf_process::Log("Loading template file \"$SourceTemplateFile_s\".");

  my $Wdg_GenFile_s = '';
  open(TEMPLATE, '<' . $dirSource_s . $SourceTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$SourceTemplateFile_s\" not found.");
  {
    local $/;
    $Wdg_GenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  my @NonIsr;

  foreach my $ecucPostBuildCfg_s (@ecucPostBuildCfgs_a)
  {
    $ReplaceValue_s .= "Wdg_ConfigType  const " . $ecucPostBuildCfg_s . " =\n";
    $ReplaceValue_s .= "{\n";

    foreach my $eachCfg (@{$CommonCfgStr_ph->{$ecucPostBuildCfg_s}})
    {
      $ReplaceValue_s .=  "    " . '&' . $eachCfg . ",/* Cfg */\n";
      if ($eachCfg =~ /(.*)_ConfigSet(.*)/)
      {
        push(@NonIsr, $1);
      }
    }

    $ReplaceValue_s =~s/,\/\* Cfg \*\/\n$/\/\* Cfg \*\/\n/;
    $ReplaceValue_s .= "};\n";
    $ReplaceValue_s .= "\n";
  }

  # Get the configured machine sub device type from Mcu
  my $ecucCpuType_s = GetMachineSubDev();
  foreach my $eachNonIsr (@NonIsr)
  {
    if ($eachNonIsr =~ /Cpu0/)
    {
        $Wdg_GenFile_s =~ s/<\/WDG_INFIX_NONISR_CPU0\/>/$eachNonIsr/g;
    }
    elsif ($eachNonIsr =~ /Cpu1/)
    {
        $Wdg_GenFile_s =~ s/<\/WDG_INFIX_NONISR_CPU1\/>/$eachNonIsr/g;
    }
    else
    {
        if($ecucCpuType_s eq "MCU_RB_IFX_UC1_DEV2_ALL")
        {
            $Wdg_GenFile_s =~ s/<\/WDG_INFIX_NONISR_CPU2\/>/\/\/ Nothing to do with /g;
        }
    }
    if ($eachNonIsr =~ /Cpu2/)
    {
        $Wdg_GenFile_s =~ s/<\/WDG_INFIX_NONISR_CPU2\/>/$eachNonIsr/g;
    }
    elsif($eachNonIsr =~ /Safety/)
    {
        $Wdg_GenFile_s =~ s/<\/WDG_INFIX_NONISRSAFETY\/>/$eachNonIsr/g;
    }
    else
    {
    }
  }
  #$TomInfo_h{$WdgInfix} = {'TOM_MODULE'=>$WdgTomMod,'TOM_CH'=>$WdgTomCh} if(!exists $TomInfo_h{$WdgInfix});

  # Replace the WDG_COMMON_CFG section with the prepared values
  $Wdg_GenFile_s =~ s/<\/WDG_COMMON_CFG\/>/$ReplaceValue_s/;
  $Wdg_GenFile_s =~ s/<(\/ECUC_CPU_PTYE\/)+>/$ecucCpuType/g;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'Wdg_Ifx.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $Wdg_GenFile_s);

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

    return sprintf( "#define %-51s %s\n", $name_s, $value_s );
}

#**********************************************************************************************************************
# File Generator function
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GenerateCFile: Generates the C file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Infix for the filename and internal usage
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCFile
{
    # Store supplied information
    my $nameAction_s            = $_[0];
    my $dirSource_s             = $_[1];
    my $dirDestination_s        = $_[2];
    my $WdgInfix                = $_[3];

    my $WdtStr_p = \%TimerStr_ch;

    # Load the template file
    my $nameTemplateFile_s = 'rba_WdgIfx_Module.ct';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    my $Wdg_GenFile_s = '';
    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        local $/;
        $Wdg_GenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    my $WdgInfixCCase = $WdgInfix;
    my $WdgInfixUCase = uc $WdgInfix;
    my $WdgId = $WdtStr_p->{$WdgInfix}{'WDT_ID'};
    if ($WdgId eq "0")
    {
        $WdgId = "RBA_WDGIFX_CPU0_WDT";
    }
    elsif ($WdgId eq "1")
    {
        $WdgId = "RBA_WDGIFX_CPU1_WDT";
    }
    elsif ($WdgId eq "2")
    {
        $WdgId = "RBA_WDGIFX_CPU2_WDT";
    }
    elsif ($WdgId eq "4")
    {
        $WdgId = "RBA_WDGIFX_SAFETY_WDT";
    }


    my $WdgWdtCon0 = $WdtStr_p->{$WdgInfix}{'WDT0'};
    my $WdgWdtCon1 = $WdtStr_p->{$WdgInfix}{'WDT1'};
    my $WdgWdtStat = $WdtStr_p->{$WdgInfix}{'WDTS'};

    $Wdg_GenFile_s =~ s/<\/WDG_INFIX_CAMLECASE\/>/$WdgInfixCCase/g;
    $Wdg_GenFile_s =~ s/<(\/WDG_INFIX_UCASE\/)+>/$WdgInfixUCase/g;
    $Wdg_GenFile_s =~ s/<(\/WDT_CON0\/)+>/$WdgWdtCon0/g;
    $Wdg_GenFile_s =~ s/<(\/WDT_CON1\/)+>/$WdgWdtCon1/g;
    $Wdg_GenFile_s =~ s/<(\/WDT_STATUS\/)+>/$WdgWdtStat/g;
    $Wdg_GenFile_s =~ s/<(\/RBA_WDGIFX_WDT_ID\/)+>/$WdgId/g;

        # Write the filled out template to the output file
    my $nameGenFile_s = $WdgInfixCCase.'.c';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $Wdg_GenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateHFile: Generates the H file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Infix for the filename and internal usage
#----------------------------------------------------------------------------------------------------------------------

sub GenerateHFile
{
    # Store supplied information
    my $nameAction_s             = $_[0];
    my $dirSource_s              = $_[1];
    my $dirDestination_s         = $_[2];
    my $WdgInfix                 = $_[3];

    my $WdtStr_p = \%TimerStr_ch;

    my $WdgId = $WdtStr_p->{$WdgInfix}{'WDT_ID'};

    # Load the template file
    my $nameTemplateFile_s = 'rba_WdgIfx_Module.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    my $Wdg_GenFile_s = '';
    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        local $/;
        $Wdg_GenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    my $WdgInfixCCase = $WdgInfix;
    my $WdgInfixUCase = uc $WdgInfix;

    $Wdg_GenFile_s =~ s/<\/WDG_INFIX_CAMLECASE\/>/$WdgInfixCCase/g;
    $Wdg_GenFile_s =~ s/<(\/WDG_INFIX_UCASE\/)+>/$WdgInfixUCase/g;
    $Wdg_GenFile_s =~ s/<(\/WDG_TIMER_ID\/)+>/$WdgId/g;

        # Write the filled out template to the output file
    my $nameGenFile_s = $WdgInfixCCase.'.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $Wdg_GenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateIsrFile: Generates the ISR file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Infix for the filename and internal usage
#----------------------------------------------------------------------------------------------------------------------

sub GenerateIsrFile
{
    # Store supplied information
    my $nameAction_s            = $_[0];
    my $dirSource_s             = $_[1];
    my $dirDestination_s        = $_[2];
    my $WdgInfix                = $_[3];

    my $WdtStr_p = \%TimerStr_ch;

    # Load the template file
    my $nameTemplateFile_s = 'rba_WdgIfx_Module_Isr.ct';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    my $Wdg_GenFile_s = '';
    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        local $/;
        $Wdg_GenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    my $WdgInfixCCase = $WdgInfix;
    my $WdgInfixUCase = uc $WdgInfix;
    my $ReplaceValue_s = $WdtStr_p->{$WdgInfix}{'WDT0'};

    $Wdg_GenFile_s =~ s/<\/WDG_INFIX_CAMLECASE\/>/$WdgInfixCCase/g;
    $Wdg_GenFile_s =~ s/<(\/WDG_INFIX_UCASE\/)+>/$WdgInfixUCase/g;
    $Wdg_GenFile_s =~ s/<(\/WDG_CON0\/)+>/$ReplaceValue_s/g;

        # Write the filled out template to the output file
    my $nameGenFile_s = $WdgInfixCCase.'_Irq.c';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $Wdg_GenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateConfigFiles: Generates the configuration files for the selected module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: EcucValues Hash for the module [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateConfigFiles
{
  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirSource_s       = $_[1];
  my $dirDestination_s  = $_[2];
  my $ecuc_ph           = $_[3];
  my $CommonCfgStr_ph   = $_[4];

  my $WdgShortname = $ecuc_ph->{'Wdg__KEY'}{'content'};

  #WdgGeneral
   my %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);

  # WdgDemEventParameterRefs
  #my %ecucDemEventPara_h = GetDemEventPara($nameAction_s, $ecuc_ph);

  #WdgSettingsConfig
  my @ecucSettingsConfig_a = GetSettingsConfig($nameAction_s, $ecuc_ph);

  #WdgPublishedInformation
  my %ecucPublishedInfo_h = GetPublishedInfo($nameAction_s, $ecuc_ph);

  # Now generate the required files
  # Pre-compile time files
  GenerateCfgH($nameAction_s,  $dirSource_s, $dirDestination_s, \%ecucGeneral_h, \%ecucPublishedInfo_h, \@ecucSettingsConfig_a, $WdgShortname);


  GeneratePBcfgC($nameAction_s,  $dirSource_s, $dirDestination_s, \@ecucSettingsConfig_a, $WdgShortname, $CommonCfgStr_ph);
  GeneratePBcfgH($nameAction_s,  $dirSource_s, $dirDestination_s, \@ecucSettingsConfig_a, $WdgShortname);

}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>