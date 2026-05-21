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
#    __   __   ___  ___
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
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
#
#************************************************************************
# List Of Changes
#
# $History$
#
#
#************************************************************************
#</RBHead>

package rba_IoExtCj135_Library;

use conf_process;
use strict;
use Storable qw(dclone);    # hold function for recursive copy of deep data storages
use warnings;

my $rbs_s = 76;             # report text block size

# SPI Sequence         Name            Job(s) list          Job               Channel(s) list
my %SpiSeq_h  = ( "Ini_Seq"      => {  "Jobs"   => [ "Ini_Job"      => {  "Channels" => [
                                                                                          "Ini_Cha"      => { "Length" => "11"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Ini"
                                    }
                 ,"Diag_Seq"     => {  "Jobs"   => [ "Diag_Job"     => {  "Channels" => [
                                                                                          "Diag_Cha"     => { "Length" => "8"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Diag"
                                    }
                 ,"Softrst_Seq"  => {  "Jobs"   => [ "Softrst_Job"  => {  "Channels" => [
                                                                                          "Softrst_Cha"  => { "Length" => "3"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Softrst"
                                    }
                 ,"UnSet_Seq"    => {  "Jobs"   => [ "UnSet_Job"    => {  "Channels" => [
                                                                                          "UnSet_Cha"    => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"IpOff_Seq"    => {  "Jobs"   => [ "IpOff_Job"    => {  "Channels" => [
                                                                                          "IpOff_Cha"    => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"RefPat_Seq"   => {  "Jobs"   => [ "RefPat_Job"   => {  "Channels" => [
                                                                                          "RefPat_Cha"   => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"ConfDsp_Seq"  => {  "Jobs"   => [ "ConfDsp_Job"  => {  "Channels" => [
                                                                                          "ConfDsp_Cha"  => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"Trim_Seq"     => {  "Jobs"   => [ "Trim_Job"     => {  "Channels" => [
                                                                                          "Trim_Cha"     => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"SteerPat_Seq" => {  "Jobs"   => [ "SteerPat_Job" => {  "Channels" => [
                                                                                          "SteerPat_Cha" => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"Unbx_Seq"     => {  "Jobs"   => [ "Unbx_Job"     => {  "Channels" => [
                                                                                          "Unb0_Cha"     => { "Length" => "3"  }
                                                                                         ,"Unb1_Cha"     => { "Length" => "3"  }
                                                                                         ,"Unb2_Cha"     => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"Upbx_Seq"     => {  "Jobs"   => [ "Upbx_Job"     => {  "Channels" => [
                                                                                          "Upb0_Cha"     => { "Length" => "3"  }
                                                                                         ,"Upb1_Cha"     => { "Length" => "3"  }
                                                                                         ,"Upb2_Cha"     => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"Up0_Seq"      => {  "Jobs"   => [ "Up0_Job"      => {  "Channels" => [
                                                                                          "Up0Ln_Cha"    => { "Length" => "3"  }
                                                                                         ,"Up0Rch_Cha"   => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"Mode_Seq"     => {  "Jobs"   => [ "Mode_Job"     => {  "Channels" => [
                                                                                          "Mode_Cha"     => { "Length" => "4"  }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Reg"
                                    }
                 ,"RdRam_Seq"    => {  "Jobs"   => [ "RdRam1_Job"   => {  "Channels" => [
                                                                                          "RdRam1_Cha"   => { "Length" => "17" }
                                                                                        ]
                                                                       }

                                                    ,"RdRam2_Job"   => {  "Channels" => [
                                                                                          "RdRam2_Cha"   => { "Length" => "17" }
                                                                                        ]
                                                                       }

                                                    ,"RdRam3_Job"   => {  "Channels" => [
                                                                                          "RdRam3_Cha"   => { "Length" => "17" }
                                                                                        ]
                                                                       }

                                                    ,"RdRam4_Job"   => {  "Channels" => [
                                                                                          "RdRam4_Cha"   => { "Length" => "17" }
                                                                                        ]
                                                                       }
                                                   ]
                                      ,"Target" => "Ram"
                                    }
                );

#######################################################################################################################
# BuildPostBuildData: Builds Post build data
#
# Parameters:
# $_[0]: Reference to the signal configuration hash
# $_[1]: Reference to data set names matrix for shrinked signal configuration hash
# $_[2]: Number of configured data sets for building Postbuild selection indexes according to AUTOSAR V 4.2.1
# $_[3]: Reference to report file string
#
#######################################################################################################################

sub BuildPostBuildData
{
  my $ecuc_ph             = $_[0];
  my $uniqueList_ph       = $_[1];
  my $mumPbSetOrigin_s    = $_[2];
  my $rfile_s             = $_[3];

  my %returnValue_h       = ();
  my %openBraces_h        = ();
  my %openBraces2_h       = ();

  my $intItvlShort_s      = 9490;
  my $intItvlLong_s       = 10490;
  my $countPbDataset_s    = 1;
  my $testPulseConf_s     = 0;
  my $adcConf_s           = 0;
  my $disDiagConf_s       = 0;
  my $slpConf_s           = 0;
  my $numDiaCallBackCfg_s = 0;
  my $cntDiaCallBackOfs_s = 0;
  my $mumPbSet_s          = 0;

  $$rfile_s .= StrForm("Build Post Build Data","tb".$rbs_s);

  # read number of post build data set
  $mumPbSet_s = scalar(@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}});

  # for each post build dataset
  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    # get name of post build data set
    my $namePb_s = $currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content};
    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_BuildPostBuildData", $namePb_s);

    $$rfile_s .= StrForm("Data for variant data set ".$namePbVariant_s,"t".$rbs_s);

    ###################################################################################################################
    # build post build Signal Name tables
    ###################################################################################################################

    # get number of devices configured for this dataset
    my $num_dev_s = scalar @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};

    my $TpTableHeadWritten_s      = 0;
    my $AdcTableHeadWritten_s     = 0;
    my $DiagTableHeadWritten_s    = 0;
    my $SlpSftHeadWritten_s       = 0;
    my $HtrCfgHeadWritten_s       = 0;
    my $num_TestPulseCfg_s        = 0;
    my $num_AdcTriggerCfg_s       = 0;
    my $num_DiagCfg_s             = 0;
    my $num_PwmSlpSftCfg_s        = 0;
    my $descCallBackCfg_s         = "00000000";
    my $stCallBackCfg_s           = 0;
    my %hcDev_h                   = ();
    my %hcChkDev_h                = ();
    my @DiagTestPulseDurActive_a  = ();
    my @DiagTestPulseDurIdle_a    = ();
    my @DiagTestedFlagsAbove_a    = ();
    my @DiagTestedFlagsBelow_a    = ();
    my @AdcTriggerMinPulse_a      = ();
    my @AdcTriggerOffset_a        = ();
    my @DiscDiagChActLtcy_a       = ();
    my @DiscDiagChIdleLtcy_a      = ();
    my @DiscDiagChRetrCnt_a       = ();
    my @DiscDiagOutPrott_a        = ();
    my @SlpSftOfsEnter_a          = ();
    my @SlpSftOfsLeave_a          = ();
    my @HtrCfg_a                  = ();
    my $packLength                = 85;

    # first sort heater to device
    my @sortedStage_a = sort {$a->{rba_IoExtCj135_1HcDevice}{content} cmp $b->{rba_IoExtCj135_1HcDevice}{content}}
                              @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};
    # loop over all devices
    foreach my $powerStage_s (@sortedStage_a)
    {
      # get device name
      my $dev_s = $powerStage_s->{rba_IoExtCj135_1HcDevice}{content};

      # extract decimal number of device
      $dev_s =~ /(\d+)/;
      my $cntNumDev_s = $1;

      # check device configured
      if($cntNumDev_s < $num_dev_s)
      {
        # check device configured
        if(!defined($hcChkDev_h{uc($dev_s)}))
        {
          # set hash value for later check
          $hcChkDev_h{uc($dev_s)} = $cntNumDev_s;
          # save device index
          $hcDev_h{$cntNumDev_s} = $cntNumDev_s;
        }
        else # error device number already used
        {
          $cntNumDev_s ++;

          conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)               \n". ### error
                             "# for dataset ${namePbVariant_s}                   \n". ### error
                             "#                                                  \n". ### error
                             "# Device ${cntNumDev_s} is defined twice !!!       \n". ### error
                             "#                                                  \n"  ### error
                            );
        }
      }
      else # error device number to high
      {
        $cntNumDev_s ++;

        conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                 \n". ### error
                           "# for dataset ${namePbVariant_s}                     \n". ### error
                           "#                                                    \n". ### error
                           "# Device ${cntNumDev_s} is not configured            \n". ### error
                           "# The maximum number of devices is ${num_dev_s} !!!  \n". ### error
                           "#                                                    \n"  ### error
                          );
      }

      # check for ADC Trigger configuration
      if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_ADC_Trigger}{rba_IoExtCj135_HtrPwrStage_ADC_Trigger__KEY}{content})
      {
        push(@AdcTriggerMinPulse_a, $powerStage_s->{rba_IoExtCj135_HtrPwrStage_ADC_Trigger}{rba_IoExtCj135_3AdcTriggerMinPulseLength}{content});
        push(@AdcTriggerOffset_a, $powerStage_s->{rba_IoExtCj135_HtrPwrStage_ADC_Trigger}{rba_IoExtCj135_4AdcTriggerPosition}{content});
        $returnValue_h{"DATA_ADDITIONAL_ADC_TRIGGER_CFG_DEV${cntNumDev_s}"} = "available";
        $num_AdcTriggerCfg_s ++;
      }
      else # else no ADC Trigger configuration -> set default values
      {
        push(@AdcTriggerMinPulse_a, 2000);
        push(@AdcTriggerOffset_a, 1000);
      }

      # check for PWM slope shift configuration Enter area
      if(defined $powerStage_s->{rba_IoExtCj135_9HcSlpSftOfsEnter}{content})
      {
        push(@SlpSftOfsEnter_a, $powerStage_s->{rba_IoExtCj135_9HcSlpSftOfsEnter}{content});
        $num_PwmSlpSftCfg_s ++;
      }
      else # else no PWM slope shift configuration Enter area -> set default values
      {
        push(@SlpSftOfsEnter_a, 60);
      }

      # check for PWM slope shift configuration Leave area
      if(defined $powerStage_s->{rba_IoExtCj135_9HcSlpSftOfsLeave}{content})
      {
        push(@SlpSftOfsLeave_a, $powerStage_s->{rba_IoExtCj135_9HcSlpSftOfsLeave}{content});
        $num_PwmSlpSftCfg_s ++;
      }
      else # else no PWM slope shift configuration Leave area -> set default values
      {
        push(@SlpSftOfsLeave_a, 0);
      }

      my $htrCfgInfo_s = "";

      # check for used power stage
      if(defined $powerStage_s->{rba_IoExtCj135_5HcDeviceSelect}{content})
      {
        my $powerStageType_s = uc($powerStage_s->{rba_IoExtCj135_5HcDeviceSelect}{content});

        if($powerStageType_s eq "CJ950")
        {
          $htrCfgInfo_s = "0x1";
        }
        elsif($powerStageType_s eq "CJ960")
        {
          $htrCfgInfo_s = "0x2";
        }
        elsif($powerStageType_s eq "CJ721")
        {
          $htrCfgInfo_s = "0x3";
        }
        elsif($powerStageType_s eq "VNQ6040")
        {
          $htrCfgInfo_s = "0x4";
        }
        elsif($powerStageType_s eq "DISCRETE")
        {
          $htrCfgInfo_s = "0x5";
        }
      }
      else
      {
        $htrCfgInfo_s = "0xF";
      }

      # check for power stage polarity
      if(defined $powerStage_s->{rba_IoExtCj135_2HcPolarity}{content})
      {
        if($powerStage_s->{rba_IoExtCj135_2HcPolarity}{content} eq "low")
        {
          $htrCfgInfo_s .= "0";
        }
        else
        {
          $htrCfgInfo_s .= "1";
        }
      }
      else
      {
        $htrCfgInfo_s .= "F";
      }

      # push heater power stage configuration info to array
      # (this information is used for API function to inform the UEGO software about the configuration only)
      push(@HtrCfg_a, $htrCfgInfo_s);

      # check for power stage diagnosis configuration
      if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{'rba_IoExtCj135_HtrPwrStage_Diagnosis__KEY'}{content})
      {
        # get device name in lower case letters
        my $deviceSelect_s = lc($powerStage_s->{rba_IoExtCj135_5HcDeviceSelect}{content});

        # change first letter to upper case
        $deviceSelect_s = "\u${deviceSelect_s}";

        my $DiscDiagStageAct_s = 0;

        # check for Discrete Diagnosis configuration
        if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_Diag__KEY}{content})
        {
          if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_2DiagRetriggerCnt}{content})
          {
            push(@DiscDiagChRetrCnt_a, $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_2DiagRetriggerCnt}{content});
          }
          else
          {
            push(@DiscDiagChRetrCnt_a, 0);
          }

          # in case the output protection tag is set to any value -> enable SCB switch off for discrete power stage (low side)
          if(defined $powerStage_s->{rba_IoExtCj135_8HcDeviceOutProtStrat}{content})
          {
            if(uc($powerStage_s->{rba_IoExtCj135_8HcDeviceOutProtStrat}{content}) eq "SWITCHOFF")
            {
              push(@DiscDiagOutPrott_a, "TRUE");
            }
            else
            {
              push(@DiscDiagOutPrott_a, "FALSE");
            }
          }
          else
          {
            push(@DiscDiagOutPrott_a, "FALSE");
          }

          push(@DiscDiagChActLtcy_a, $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_2DiagLtcySigChgActive}{content});
          push(@DiscDiagChIdleLtcy_a, $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_2DiagLtcySigChgIdle}{content});
          $returnValue_h{"DATA_ADDITIONAL_DISCRETE_DIAG_CFG_DEV${cntNumDev_s}"} = "available";
          $num_DiagCfg_s ++;
          # set discrete diagnosis function activated for the selected power stage
          $DiscDiagStageAct_s = 1;
        }
        else # else no discrete diagnosis configuration -> set default values
        {
          push(@DiscDiagChActLtcy_a, 200);
          push(@DiscDiagChIdleLtcy_a, 200);
          push(@DiscDiagChRetrCnt_a, 0);
          push(@DiscDiagOutPrott_a, "FALSE");
        }

        # check if this is not a discrete power stage or if the discrete power stage diagnosis function is activated
        if(  ( uc($deviceSelect_s) !~ "DISCRETE" )
           ||( $DiscDiagStageAct_s == 1 )
          )
        {
          if(!defined($returnValue_h{"DIA_CALL_BACK_TABLE"}))
          {
            $returnValue_h{"DIA_CALL_BACK_TABLE"}  = StrForm("Diagnosis function Call Back Table \n","cb113,0");
            $returnValue_h{"DIA_CALL_BACK_TABLE"} .= "#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
            $returnValue_h{"DIA_CALL_BACK_TABLE"} .= "#include RBA_IOEXTCJ135_MEMMAP_H\n";

            $returnValue_h{"DIA_CALL_BACK_TABLE"} .= "CONST(rba_IoExtCj135_CdrvGetDiagInfo_tst, RBA_IOEXTCJ135_CONST) ".
                                                      "rba_IoExtCj135_CdrvGetDiagInfo_cast[RBA_IOEXTCJ135_NUM_DIA_CALL_BACK]".
                                                      "=\n{\n".tab(1,"{ /* ${namePb_s} Dev_${cntNumDev_s} */\n");
            # set Braces info
            $openBraces2_h{"DIA_CALL_BACK_TABLE"} = "${namePb_s} Dev_${cntNumDev_s}";
          }
          else
          {
            # again set braces info (new $countPbDataset_s)
            $openBraces2_h{"DIA_CALL_BACK_TABLE"} = "${namePb_s} Dev_${cntNumDev_s}";
            # close braces but continue
            handleBraces(\%openBraces2_h,\%returnValue_h,2,'C');
          }

          # check if the internal discrete diagnosis function shall be used
          if($DiscDiagStageAct_s == 1)
          {
            # set internal signal name
            $returnValue_h{"DIA_CALL_BACK_TABLE"} .= tab(2,"rba_IoExtCj135Conf_rba_IoExtCj135_SignalCdrv_rba_IoExtCj135_HtrCtrl${cntNumDev_s},\n");
            # set internal function pointer
            $returnValue_h{"DIA_CALL_BACK_TABLE"} .= tab(2,"&rba_IoExtCj135_CdrvGetDiagInfo,\n");
          }
          else
          {
            # set signal name
            $returnValue_h{"DIA_CALL_BACK_TABLE"} .= tab(2,"rba_IoExt${deviceSelect_s}Conf_rba_IoExt${deviceSelect_s}_SignalCdrv_rba_IoExtCj135_HtrCtrl${cntNumDev_s},\n");
            # set function pointer
            $returnValue_h{"DIA_CALL_BACK_TABLE"} .= tab(2,"&rba_IoExt${deviceSelect_s}_CdrvGetDiagInfo,\n");
          }
          # count number of Callback functions
          $numDiaCallBackCfg_s++;
          # set description (comment) text bit for device number of Callback functions
          substr($descCallBackCfg_s,-($cntNumDev_s + 1),1) = "1";
          # set bit for device number of Callback functions
          $stCallBackCfg_s += (1 << $cntNumDev_s);

          # clear discrete power stage diagnosis function activated flag
          $DiscDiagStageAct_s = 0;
        }

        if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestPulse}{content})
        {
          if (conf_process::GetBoolean($powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestPulse}{content}) == 1)
          {
            if (defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestPulseDurActive}{content})
            {
              # save desired test pulse duration
              push(@DiagTestPulseDurActive_a, $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestPulseDurActive}{content});
              # count number of Test Pulse configurations
              $num_TestPulseCfg_s ++;
            }
            else
            {
              $cntNumDev_s ++;

              conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                 \n". ### error
                                 "# for dataset ${namePbVariant_s}                     \n". ### error
                                 "#                                                    \n". ### error
                                 "# Test pulse is required but the configuration tag   \n". ### error
                                 "# rba_IoExtCj135_DiagTestPulseDurActive              \n". ### error
                                 "# is missing for Device ${cntNumDev_s} !!!           \n". ### error
                                 "#                                                    \n"  ### error
                                );
            }

            if (defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestPulseDurIdle}{content})
            {
              # save desired test pulse duration
              push(@DiagTestPulseDurIdle_a, $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestPulseDurIdle}{content});
            }
            else
            {
              $cntNumDev_s ++;

              conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                 \n". ### error
                                 "# for dataset ${namePbVariant_s}                     \n". ### error
                                 "#                                                    \n". ### error
                                 "# Test pulse is required but the configuration tag   \n". ### error
                                 "# rba_IoExtCj135_DiagTestPulseDurIdle                \n". ### error
                                 "# is missing for Device ${cntNumDev_s} !!!           \n". ### error
                                 "#                                                    \n"  ### error
                                );
            }
          }
          else # else no test pulse required -> set default values
          {
            push(@DiagTestPulseDurActive_a, 250);
            push(@DiagTestPulseDurIdle_a, 250);
          }

          # now check for tested Flag configuration (if present)
          my $readTstedFags_s = "";

          # check above active tested flags
          if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestedFlgAbove}{content})
          {
            # read configured data
            $readTstedFags_s = $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestedFlgAbove}{content};
            # extract number
            $readTstedFags_s =~ /(\d+)/;
            push(@DiagTestedFlagsAbove_a, $1);
          }
          else
          {
            push(@DiagTestedFlagsAbove_a, 0);
          }

          # check below active tested flags
          if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestedFlgBelow}{content})
          {
            # read configured data
            $readTstedFags_s = $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestedFlgBelow}{content};
            # extract number
            $readTstedFags_s =~ /(\d+)/;
            push(@DiagTestedFlagsBelow_a, $1);
          }
          else
          {
            push(@DiagTestedFlagsBelow_a, 0);
          }
        }
        else
        {
          $cntNumDev_s ++;

          conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                 \n". ### error
                             "# for dataset ${namePbVariant_s}                     \n". ### error
                             "#                                                    \n". ### error
                             "# Container for Diagnostic support exists but the    \n". ### error
                             "# configuration Tag rba_IoExtCj135_DiagTestPulse     \n". ### error
                             "# is missing for Device ${cntNumDev_s} !!!           \n". ### error
                             "#                                                    \n"  ### error
                            );
        }
      }
      else # else no test pulse required -> set default values
      {
        push(@DiagTestPulseDurActive_a, 250);
        push(@DiagTestPulseDurIdle_a, 250);
        push(@DiagTestedFlagsAbove_a, 0);
        push(@DiagTestedFlagsBelow_a, 0);
      }
    }

    # build device Index table
    foreach my $currNumDev_s (sort keys %hcDev_h)
    {
      my $currDev_s = $hcDev_h{$currNumDev_s};

      # check for test pulse configuration table
      if($num_TestPulseCfg_s != 0)
      {
        if(!defined($returnValue_h{"RBA_IOEXTCJ135_PB_TP_SIG_DESC"}))
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_TP_SIG_DESC"}  = "/*\n "."*" x 118 . "\n * Constant declaration";
          $returnValue_h{"RBA_IOEXTCJ135_PB_TP_SIG_DESC"} .= "\n "."*" x 118 ."\n */\n\n";
          $returnValue_h{"RBA_IOEXTCJ135_PB_TP_SIG_DESC"} .= "\n#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
          $returnValue_h{"RBA_IOEXTCJ135_PB_TP_SIG_DESC"} .= "#include RBA_IOEXTCJ135_MEMMAP_H\n";

          $returnValue_h{"RBA_IOEXTCJ135_PB_TP_SIG_DESC"} .= StrForm(" This tables define the test pulse".
                                                                     " signals depend on device index".
                                                                     " for the appropriate post build data".
                                                                     " set\n","cb113,0");
          $testPulseConf_s = 1;
        }

        # prevent multiple table head
        if($TpTableHeadWritten_s == 0)
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"}  .= "static CONST(rba_IoExtCj135_tiTstPls_tst, RBA_IOEXTCJ135_CONST) ".
                                                                       "rba_IoExtCj135".lc($namePbVariant_s).
                                                                       "_tiTstPls_cst[RBA_IOEXTCJ135".
                                                                       uc($namePbVariant_s)."_NUM_DEV] =\n{\n";

          $TpTableHeadWritten_s = 1;
        }

        $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"} .= tab(1,"{".$DiagTestPulseDurActive_a[$currDev_s].",");
        $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"} .= tab(1,$DiagTestPulseDurIdle_a[$currDev_s].",");
        $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"} .= tab(1,$DiagTestedFlagsAbove_a[$currDev_s].",");
        $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"} .= tab(1,$DiagTestedFlagsBelow_a[$currDev_s].
                                                                         "} /* Device ${currNumDev_s} */");
        # check if a comma shall be added to the end
        if($currNumDev_s < ($num_dev_s - 1))
        {
            $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"}  .= ",\n";
        }
        else # close table
        {
            $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"}  .= "\n};\n";
        }
      }

      if($num_DiagCfg_s != 0)
      {
        if(!defined($returnValue_h{"RBA_IOEXTCJ135_PB_DIS_DIAG_DESC"}))
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_DIS_DIAG_DESC"} .= "\n#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
          $returnValue_h{"RBA_IOEXTCJ135_PB_DIS_DIAG_DESC"} .= "#include RBA_IOEXTCJ135_MEMMAP_H\n";

          $returnValue_h{"RBA_IOEXTCJ135_PB_DIS_DIAG_DESC"} .= StrForm(" This tables define the discrete diagnosis".
                                                                       " signal latency depend on device index".
                                                                       " for the appropriate post build data".
                                                                       " set\n","cb113,0");
          $disDiagConf_s = 1;
        }

        # prevent multiple table head
        if($DiagTableHeadWritten_s == 0)
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"}  .= "static CONST(rba_IoExtCj135_disDiaData_tst, RBA_IOEXTCJ135_CONST) ".
                                                                     "rba_IoExtCj135".lc($namePbVariant_s).
                                                                     "_disDiaData_cst[RBA_IOEXTCJ135".
                                                                     uc($namePbVariant_s)."_NUM_DEV] =\n{\n";

          $DiagTableHeadWritten_s = 1;
        }

        $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"}  .= tab(1,"{".$DiscDiagChActLtcy_a[$currDev_s].",");
        $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"}  .= tab(1,$DiscDiagChIdleLtcy_a[$currDev_s].",");
        $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"}  .= tab(1,$DiscDiagChRetrCnt_a[$currDev_s].",");
        $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"}  .= tab(1,$DiscDiagOutPrott_a[$currDev_s].
                                                                          "} /* Device ${currNumDev_s} */");


        # check if a comma shall be added to the end
        if($currNumDev_s < ($num_dev_s - 1))
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"}  .= ",\n";
        }
        else # close table
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"}  .= "\n};\n";
        }
      }

      # check for test pulse configuration table
      if($num_AdcTriggerCfg_s != 0)
      {
        if(!defined($returnValue_h{"RBA_IOEXTCJ135_PB_ADC_SIG_DESC"}))
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_ADC_SIG_DESC"} .= "\n#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
          $returnValue_h{"RBA_IOEXTCJ135_PB_ADC_SIG_DESC"} .= "#include RBA_IOEXTCJ135_MEMMAP_H\n";

          $returnValue_h{"RBA_IOEXTCJ135_PB_ADC_SIG_DESC"} .= StrForm(" This tables define the adc trigger".
                                                                      " signals depend on device index".
                                                                      " for the appropriate post build data".
                                                                      " set\n","cb113,0");
          $adcConf_s = 1;
        }

        # prevent multiple table head
        if($AdcTableHeadWritten_s == 0)
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_ADCPLS_TABLE"}  .= "static CONST(rba_IoExtCj135_tiAdcTrig_tst, RBA_IOEXTCJ135_CONST) ".
                                                                     "rba_IoExtCj135".lc($namePbVariant_s).
                                                                     "_tiAdcTrig_cst[RBA_IOEXTCJ135".
                                                                     uc($namePbVariant_s)."_NUM_DEV] =\n{\n";
          $AdcTableHeadWritten_s = 1;
        }

        $returnValue_h{"RBA_IOEXTCJ135_PB_ADCPLS_TABLE"} .= tab(1,"{".$AdcTriggerMinPulse_a[$currDev_s].",");
        $returnValue_h{"RBA_IOEXTCJ135_PB_ADCPLS_TABLE"} .= tab(1,$AdcTriggerOffset_a[$currDev_s].
                                                                 "} /* Device ${currNumDev_s} */");
        # check if a comma shall be added to the end
        if($currNumDev_s < ($num_dev_s - 1))
        {
            $returnValue_h{"RBA_IOEXTCJ135_PB_ADCPLS_TABLE"}  .= ",\n";
        }
        else # close table
        {
            $returnValue_h{"RBA_IOEXTCJ135_PB_ADCPLS_TABLE"}  .= "\n};\n";
        }
      }

      # check for PWM slope shift configuration table
      if($num_PwmSlpSftCfg_s != 0)
      {
        if(!defined($returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_DESC"}))
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_DESC"} .= "\n#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
          $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_DESC"} .= "#include RBA_IOEXTCJ135_MEMMAP_H\n";

          $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_DESC"} .= StrForm(" This tables define the PWM slope".
                                                                      " shift parameters depend on device index".
                                                                      " for the appropriate post build data".
                                                                      " set\n","cb113,0");
          $slpConf_s = 1;
        }

        # prevent multiple table head
        if($SlpSftHeadWritten_s == 0)
        {
          $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_TABLE"}  .= "static CONST(rba_IoExtCj135_tiSftPwm_tst, RBA_IOEXTCJ135_CONST) ".
                                                                        "rba_IoExtCj135".lc($namePbVariant_s).
                                                                        "_tiSlpSft_cst[RBA_IOEXTCJ135".
                                                                        uc($namePbVariant_s)."_NUM_DEV] =\n{\n";
          $SlpSftHeadWritten_s = 1;
        }

        $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_TABLE"}  .= tab(1,"{".$SlpSftOfsEnter_a[$currDev_s].",");
        $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_TABLE"} .= tab(1,$SlpSftOfsLeave_a[$currDev_s].
                                                                          "} /* Device ${currNumDev_s} */");
        # check if a comma shall be added to the end
        if($currNumDev_s < ($num_dev_s - 1))
        {
            $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_TABLE"}  .= ",\n";
        }
        else # close table
        {
            $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_TABLE"}  .= "\n};\n";
        }
      }

      # do the heater configuration table
      if(!defined($returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_DESC"}))
      {
        $returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_DESC"} .= "\n#define  RBA_IOEXTCJ135_START_SEC_CONST_8\n";
        $returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_DESC"} .= "#include RBA_IOEXTCJ135_MEMMAP_H\n";

        $returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_DESC"} .= StrForm(" This tables contains the Heater".
                                                                    " Configuration information depend on device index".
                                                                    " for the appropriate post build\n data set.".
                                                                    " The Upper Nibble of the value is the power".
                                                                    " stage type, the lower nibble is the polarity".
                                                                    " information\n","cb113,0");
      }

      # prevent multiple table head
      if($HtrCfgHeadWritten_s == 0)
      {
        $returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_TABLE"}  .= "static CONST(uint8, RBA_IOEXTCJ135_CONST) ".
                                                              "rba_IoExtCj135".lc($namePbVariant_s).
                                                              "_HtrCfgInfo_cau8[RBA_IOEXTCJ135".
                                                               uc($namePbVariant_s)."_NUM_DEV] =\n{\n";
        $HtrCfgHeadWritten_s = 1;
      }

      $returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_TABLE"}  .= tab(1,$HtrCfg_a[$currDev_s].
                                                                 " /* Device ${currNumDev_s} */");
      # check if a comma shall be added to the end
      if($currNumDev_s < ($num_dev_s - 1))
      {
          $returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_TABLE"}  .= ",\n";
      }
      else # close table
      {
          $returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_TABLE"}  .= "\n};\n";
      }
    }

    ###################################################################################################################
    # build post build data array
    ###################################################################################################################

    # just in case a long pb data set name is used adapt the pack length
    # in case of a configured test pulse, the length of the pack instruction is dependent on test pulse table entry
    if($num_TestPulseCfg_s != 0)
    {
      if(length("&rba_IoExtCj135_${namePbVariant_s}_tiTstPlsDurIdle_cau16[0],") > 85)
      {
        $packLength = length("&rba_IoExtCj135_${namePbVariant_s}_tiTstPlsDurIdle_cau16[0],");
      }
    }
    else # in all other cases the number of devices entry is used for calculation of pack instruction length
    {
      if(length("RBA_IOEXTCJ135".uc($namePbVariant_s)."_NUM_DEV,") > 85)
      {
        $packLength = length("RBA_IOEXTCJ135".uc($namePbVariant_s)."_NUM_DEV,");
      }
    }

    if(!defined($returnValue_h{"RBA_IOEXTCJ135_PB_DATA"}))
    {
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"}  = StrForm("post build data\n","cb113,0");

      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= "CONST(rba_IoExtCj135_Pb_tst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_Pb_cast".
                                                   "[RBA_IOEXTCJ135_NUM_PB]=\n{\n".tab(1,"{ /* [0] Dummy Data Set */\n");

      # build dummy data set to be used in case of PB Init failure (prevent NULL_PTR access)
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,"0,\n").tab(2,"0,\n").tab(2,"1,\n").tab(2,"0,\n").tab(2,"9490,\n").
                                                  tab(2,"10490,\n").tab(2,"NULL_PTR,\n").tab(2,"NULL_PTR,\n").tab(2,"NULL_PTR,\n").
                                                  tab(2,"NULL_PTR,\n").tab(2,"NULL_PTR,\n").tab(2,"NULL_PTR\n");
      # post build selection index header
      $returnValue_h{"RBA_IOEXTCJ135_PB_SEL_INDEX"} = StrForm("usable Postbuild selection indexes\n","cb113,0");
      # post build selection index header
      $returnValue_h{"RBA_IOEXTCJ135_PB_DECLARATION_AR4_2_1"} = StrForm("Postbuild selection indexes according to AUTOSAR V 4.2.1\n","cb113,0");
      # declaration header for header file
      $returnValue_h{"RBA_IOEXTCJ135_PB_DECLARATION"} = StrForm("usable Postbuild selection indexes\n","cb113,0");
    }

    #  set braces info (new $countPbDataset_s)
    $openBraces_h{"RBA_IOEXTCJ135_PB_DATA"} = "[".$countPbDataset_s."] ${namePb_s}";
    # close braces but continue
    handleBraces(\%openBraces_h,\%returnValue_h,2,'C');

    # set maximum device Index
    $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","RBA_IOEXTCJ135".uc($namePbVariant_s)."_NUM_DEV,")
                                                                ."/* Number of Devices    */\n");
    $$rfile_s .= StrForm( "- max number of devices".tab(5,"= RBA_IOEXTCJ135".uc($namePbVariant_s)."_NUM_DEV")
                         ,"nl".$rbs_s.",4"
                        );

    # set configured call back function indicator
    $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}",$stCallBackCfg_s.",")
                                                                ."/* BIT: $descCallBackCfg_s        */\n");

    # Heater Frequency configuration
    # check if a special heater frequency is desired
    if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_4HcPwmFreq}{content})
    {
      # read desired value
       my $HcPwmFreq_s = $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_4HcPwmFreq}{content};
      # extract decimal number
      $HcPwmFreq_s =~ /(\d+)/;

      # store sync PWM SPAN/Multiplier
      my $frequencyMultiplier_s = $1;

      my $infoString_s = "";

      # check desired value
      if($frequencyMultiplier_s == 1)
      {
        $infoString_s = "100Hz";
      }
      elsif($frequencyMultiplier_s == 2)
      {
        $infoString_s = "50Hz ";
      }
      elsif($frequencyMultiplier_s == 5)
      {
        $infoString_s = "20Hz ";
      }
      elsif($frequencyMultiplier_s == 10)
      {
        $infoString_s = "10Hz ";
      }
      else
      {
        conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                 \n". ### error
                           "# for dataset ${namePbVariant_s}                     \n". ### error
                           "#                                                    \n". ### error
                           "# Illegal Heater PWM Multiplier selected             \n". ### error
                           "#                                                    \n"  ### error
                          );
      }

      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack( "A${packLength}",$frequencyMultiplier_s.",")
                                                                ."/* Multiplier for $infoString_s */\n");
    }
    else
    {
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack( "A${packLength}","1,")."/* Default 100Hz        */\n");
    }

    # PWM averaging configuration
    # check if PWM averaging is configuration is available
    if (defined  $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_5HcPwmAvg}{content})
    {
      # read desired value
      my $stAvgFlag_s  = conf_process::GetBoolean($currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_5HcPwmAvg}{content});
      my $infoString_s = "";

      if($stAvgFlag_s == 1)
      {
        $infoString_s = "ON ";
      }
      else
      {
        $infoString_s = "OFF";
      }

      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack( "A${packLength}",$stAvgFlag_s.",")
                                                                ."/* PWM avg switched $infoString_s */\n");
    }
    else
    {
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack( "A${packLength}","0,")."/* Default PWM avg OFF  */\n");
    }

    #check if IRQ configuration exists
    if (defined $currentSet_s->{rba_IoExtCj135_IrqMon}{rba_IoExtCj135_IrqMon__KEY}{content})
    {
      #check if IRQ interval short time exists
      if(defined $currentSet_s->{rba_IoExtCj135_IrqMon}{rba_IoExtCj135_1IrqIntlShort}{content})
      {
        $intItvlShort_s = $currentSet_s->{rba_IoExtCj135_IrqMon}{rba_IoExtCj135_1IrqIntlShort}{content};

        if(($intItvlShort_s > 9985) || ($intItvlShort_s < 0))
        {
          conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                                \n". ### error
                             "#                                                                   \n". ### error
                             "# IRQ Interval Short = ${intItvlShort_s} is outside of range 0-9985 \n". ### error
                             "#                                                                   \n"  ### error
                            );
        }
      }

      #check if IRQ interval long time exists
      if(defined $currentSet_s->{rba_IoExtCj135_IrqMon}{rba_IoExtCj135_2IrqIntlLong}{content})
      {
        $intItvlLong_s = $currentSet_s->{rba_IoExtCj135_IrqMon}{rba_IoExtCj135_2IrqIntlLong}{content};

        if(($intItvlLong_s > 30000) || ($intItvlLong_s < 9995))
        {
          conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                                  \n". ### error
                             "#                                                                     \n". ### error
                             "# IRQ Interval long = ${intItvlLong_s} is outside of range 9995-30000 \n". ### error
                             "#                                                                     \n"  ### error
                            );
        }
      }
    }
    else
    {
      $$rfile_s .= StrForm("No IRQ Monitoring Configuration found. Add default values for Interrupt monitoring ","tb".$rbs_s);
    }

    $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}",$intItvlShort_s.",")
                                                                ."/* min IRQ to IRQ time  */\n");

    $$rfile_s .= StrForm( "- interrupt monitoring time short interval = ".$intItvlShort_s
                         ,"nl".$rbs_s.",4"
                        );

    $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}",$intItvlLong_s.",")
                                                                ."/* max IRQ to IRQ time  */\n");

    $$rfile_s .= StrForm( "- interrupt monitoring time long interval  = ".$intItvlLong_s."\n"
                         ,"nl".$rbs_s.",4"
                        );

    if($num_TestPulseCfg_s != 0)
    {
      # set pointer to Test Pulse duration table active
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","&rba_IoExtCj135".lc($namePbVariant_s)."_tiTstPls_cst[0],")
                                                                  ."/* ptr to act tp tab    */\n");
    }
    else
    {
      # set NULL Pointer
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","NULL_PTR,")
                                                                  ."/* no test pulse config */\n");
    }

    if($num_DiagCfg_s != 0)
    {
      # set pointer to Test Pulse duration table active
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","&rba_IoExtCj135".lc($namePbVariant_s)."_disDiaData_cst[0],")
                                                                  ."/* ptr to diag act ltcy */\n");
    }
    else
    {
      # set NULL Pointer
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","NULL_PTR,")
                                                                  ."/* no dis diag conf     */\n");
    }

    if($num_AdcTriggerCfg_s != 0)
    {
      # set pointer to Test Pulse duration table active
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","&rba_IoExtCj135".lc($namePbVariant_s)."_tiAdcTrig_cst[0],")
                                                                  ."/* ptr to adc min tab   */\n");
    }
    else
    {
      # set NULL Pointer
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","NULL_PTR,")
                                                                  ."/* no adc trigger conf  */\n");
    }

    if($num_PwmSlpSftCfg_s != 0)
    {
      # set pointer to Heater slope shift table
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","&rba_IoExtCj135".lc($namePbVariant_s)."_tiSlpSft_cst[0],")
                                                                  ."/* ptr to slope sft tab */\n");
    }
    else
    {
      # set NULL Pointer
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","NULL_PTR,")
                                                                  ."/* no slope sft conf    */\n");
    }

    # set pointer to Heater Power Stage configuration table
    $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","&rba_IoExtCj135".lc($namePbVariant_s)."_HtrCfgInfo_cau8[0],")
                                                                  ."/* ptr to htr cfg tab   */\n");

    # check if a call back function has been added to the call back function pointer list
    if($cntDiaCallBackOfs_s != $numDiaCallBackCfg_s)
    {
      # set post build data call back pointer
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","&rba_IoExtCj135_CdrvGetDiagInfo_cast[${cntDiaCallBackOfs_s}]")
                                                                  ."/* ptr to dia func tab  */\n");
    }
    else
    {
      # set post build data call back NULL Pointer
      $returnValue_h{"RBA_IOEXTCJ135_PB_DATA"} .= tab(2,pack("A${packLength}","NULL_PTR")
                                                                  ."/* no dia func config   */\n");
    }

    # store last number of call back functions in pointer list
    $cntDiaCallBackOfs_s = $numDiaCallBackCfg_s;

    my $devNumStr_s .= "RBA_IOEXTCJ135".uc($namePbVariant_s);

    $$rfile_s .= StrForm( "- post build variant name  = ".$devNumStr_s."\n"
                         ,"nl".$rbs_s.",4"
                        );

    # post build selection index
    $returnValue_h{"RBA_IOEXTCJ135_PB_SEL_INDEX"} .= "CONST(rba_IoExtCj135_ConfigType, RBA_IOEXTCJ135_CONST) ${namePb_s} = ${countPbDataset_s};\n";

    # declaration for header file
    $returnValue_h{"RBA_IOEXTCJ135_PB_DECLARATION"} .= "extern CONST(rba_IoExtCj135_ConfigType, RBA_IOEXTCJ135_CONST) ${namePb_s};\n";

    if($mumPbSetOrigin_s == 1)
    {
      # redundant define in header file (CSCRM00745803)
      $returnValue_h{"RBA_IOEXTCJ135_PB_DECLARATION_AR4_2_1"} .= pack("A48","#define rba_IoExtCj135_Config")."${namePb_s}\n";
    }

    # redundant define in header file (CSCRM00745803)
    if(length("rba_IoExtCj135_Config${namePbVariant_s},") < 40)
    {
      # declaration for header file
      $returnValue_h{"RBA_IOEXTCJ135_PB_DECLARATION_AR4_2_1"} .= pack("A48","#define rba_IoExtCj135_Config${namePbVariant_s}")."${namePb_s}\n";
    }
    else
    {
      # declaration for header file
      $returnValue_h{"RBA_IOEXTCJ135_PB_DECLARATION_AR4_2_1"} .= "#define rba_IoExtCj135_Config${namePbVariant_s} ${namePb_s};\n";
    }

    # check if other data set "pointers" have to be created with the same post build index
    foreach my $currSubSet_s (@{$uniqueList_ph ->{$namePb_s}})
    {
      if(!defined($returnValue_h{"RBA_IOEXTCJ135_PB_DUPLICATES_DECLARATION"}))
      {
          # post build selection index header
          $returnValue_h{"RBA_IOEXTCJ135_PB_DUPLICATES_DECLARATION"} = StrForm("Duplicate Postbuild selection indexes\n","cb113,0");
      }

      if(length("${currSubSet_s},") < 40)
      {
        # declaration for header file
        $returnValue_h{"RBA_IOEXTCJ135_PB_DUPLICATES_DECLARATION"} .= pack("A48","#define ${currSubSet_s}")."${namePb_s}\n";
      }
      else
      {
        # declaration for header file
        $returnValue_h{"RBA_IOEXTCJ135_PB_DUPLICATES_DECLARATION"} .= "#define ${currSubSet_s} ${namePb_s}\n";
      }

      # extract post build name
      my $nameCurrSubSet_s = GetPostBuildConfigSetID( "rba_IoExtCj135_BuildPostBuildData", $currSubSet_s);

      if(length("rba_IoExtCj135_Config${nameCurrSubSet_s},") < 40)
      {
        # declaration for header file
        $returnValue_h{"RBA_IOEXTCJ135_PB_DECLARATION_AR4_2_1"} .= pack("A48","#define rba_IoExtCj135_Config${nameCurrSubSet_s}")."${namePb_s}\n";
      }
      else
      {
        # declaration for header file
        $returnValue_h{"RBA_IOEXTCJ135_PB_DECLARATION_AR4_2_1"} .= "#define rba_IoExtCj135_Config${nameCurrSubSet_s} ${namePb_s};\n";
      }
    }

    $countPbDataset_s ++;
  }

  # close braces
  handleBraces(\%openBraces_h,\%returnValue_h,2);

  # check if other data set "pointers" has been created with the same post build index (else fill with empty string)
  if(!defined($returnValue_h{"RBA_IOEXTCJ135_PB_DUPLICATES_DECLARATION"}))
  {
    $returnValue_h{"RBA_IOEXTCJ135_PB_DUPLICATES_DECLARATION"} = "";
  }

  if($numDiaCallBackCfg_s > 0)
  {
    # close braces of dia call back table
    handleBraces(\%openBraces2_h,\%returnValue_h,2);
    # add memmap macros
    $returnValue_h{"DIA_CALL_BACK_TABLE"} .= "#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
    $returnValue_h{"DIA_CALL_BACK_TABLE"} .= "#include RBA_IOEXTCJ135_MEMMAP_H\n";
    $returnValue_h{"RBA_IOEXTCJ135_NUMDIACALLBACK"} = AddDefine("_NUM_DIA_CALL_BACK",${numDiaCallBackCfg_s},48);

    # generate the external declaration for the dia call back info table
    $returnValue_h{"RBA_IOEXTCJ135_PB_DIAGINFOTBL_DECLARATION"} = StrForm("External declaration for Diagnosis function Call Back Table\n","cb113,0");
    $returnValue_h{"RBA_IOEXTCJ135_PB_DIAGINFOTBL_DECLARATION"}.= "#define  RBA_IOEXTCJ135_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
    $returnValue_h{"RBA_IOEXTCJ135_PB_DIAGINFOTBL_DECLARATION"}.= "#include RBA_IOEXTCJ135_MEMMAP_H\n\n";
    $returnValue_h{"RBA_IOEXTCJ135_PB_DIAGINFOTBL_DECLARATION"}.=     "extern CONST(rba_IoExtCj135_CdrvGetDiagInfo_tst,".
                      " RBA_IOEXTCJ135_CONST) rba_IoExtCj135_CdrvGetDiagInfo_cast[RBA_IOEXTCJ135_NUM_DIA_CALL_BACK];\n\n";
    $returnValue_h{"RBA_IOEXTCJ135_PB_DIAGINFOTBL_DECLARATION"}.= "#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
    $returnValue_h{"RBA_IOEXTCJ135_PB_DIAGINFOTBL_DECLARATION"}.= "#include RBA_IOEXTCJ135_MEMMAP_H\n";
  }
  else
  {
    # else set empty string to be replaced in template file
    $returnValue_h{"DIA_CALL_BACK_TABLE"}             = "";
    $returnValue_h{"RBA_IOEXTCJ135_NUMDIACALLBACK"}   = "";
    $returnValue_h{"RBA_IOEXTCJ135_PB_DIAGINFOTBL_DECLARATION"} = "";
  }

  if(!defined($returnValue_h{"RBA_IOEXTCJ135_PB_VAR"}))
  {
    $returnValue_h{"RBA_IOEXTCJ135_PB_VAR"}  = StrForm("pointer to post build data structure\n","cb113,0");
  }

  $returnValue_h{"RBA_IOEXTCJ135_PB_VAR"} .= "P2CONST(rba_IoExtCj135_Pb_tst, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST)".
                                              " rba_IoExtCj135_Pb_pcst;";

  # if no test pulse configuration present
  if($testPulseConf_s == 0)
  {
    # remove table entries from template
    $returnValue_h{"RBA_IOEXTCJ135_PB_TP_SIG_DESC"}        = "";
    $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"}  = "";
  }
  else
  {
    # close testpulse tables memory section
    $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"} .= "\n#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
    $returnValue_h{"RBA_IOEXTCJ135_PB_TITSTPLSDUR_TABLE"} .= "#include RBA_IOEXTCJ135_MEMMAP_H\n";
  }

  # if no discrete diagnosis configuration present
  if($disDiagConf_s == 0)
  {
    # remove table entries from template
    $returnValue_h{"RBA_IOEXTCJ135_PB_DIS_DIAG_DESC"}    = "";
    $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"}  = "";
  }
  else
  {
    # close discrete diagnosis tables memory section
    $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"} .=  "\n#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
    $returnValue_h{"RBA_IOEXTCJ135_PB_DISDIAGCH_TABLE"} .=  "#include RBA_IOEXTCJ135_MEMMAP_H\n";
  }

  # if no adc configuration present
  if($adcConf_s == 0)
  {
    # remove table entries from template
    $returnValue_h{"RBA_IOEXTCJ135_PB_ADC_SIG_DESC"}       = "";
    $returnValue_h{"RBA_IOEXTCJ135_PB_ADCPLS_TABLE"} = "";
  }
  else
  {
    # close adc table memory section
    $returnValue_h{"RBA_IOEXTCJ135_PB_ADCPLS_TABLE"} .=  "\n#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
    $returnValue_h{"RBA_IOEXTCJ135_PB_ADCPLS_TABLE"} .=  "#include RBA_IOEXTCJ135_MEMMAP_H\n";
  }

  if($slpConf_s == 0)
  {
    # remove table entries from template
    $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_DESC"}       = "";
    $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_TABLE"} = "";
  }
  else
  {
    # close slope shift tables memory section
    $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_TABLE"} .=  "\n#define  RBA_IOEXTCJ135_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED\n";
    $returnValue_h{"RBA_IOEXTCJ135_PB_PWM_SLPSFT_TABLE"} .=  "#include RBA_IOEXTCJ135_MEMMAP_H\n";
  }

  # close power stage configuration data tables memory section
  $returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_TABLE"} .=  "\n#define  RBA_IOEXTCJ135_STOP_SEC_CONST_8\n";
  $returnValue_h{"RBA_IOEXTCJ135_PB_HTR_CFG_TABLE"} .=  "#include RBA_IOEXTCJ135_MEMMAP_H\n";

  return(%returnValue_h);
}

#######################################################################################################################
# Forward2ExtLib: Pushes Keep Alive data to IoExtLib
#
# Parameters:
# $_[0]: Reference to the signal configuration hash
# $_[1]: Reference to report file string
#
#######################################################################################################################

sub Forward2ExtLib
{
  my $ecuc_ph = $_[0];
  my $rfile_s = $_[1];

  $$rfile_s .= StrForm("Forward DATA to IoExtLib\n","tb".$rbs_s);

  # for each post build dataset
  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    # signal array
    my @signals_a = ();
    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_Forward2IoExtLib"
                                                  ,$currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}
                                                 );

    $$rfile_s .= StrForm("\nPost Build Configuration: ".$namePbVariant_s,"nl".$rbs_s);

    if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
    {
      # sort heater to device
      my @sortedStage_a = sort {$a->{rba_IoExtCj135_1HcDevice}{content} cmp $b->{rba_IoExtCj135_1HcDevice}{content}}
                                @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};

      # loop over all power stages
      foreach my $powerStage_s (@sortedStage_a)
      {
        # get device name
        my $dev_s = $powerStage_s->{rba_IoExtCj135_1HcDevice}{content};
        # extract decimal index of device
        # write device index to signal hash to array
        push @signals_a,{('content' => $dev_s =~ /(\d+)/)},
      }

      # Push of keep alive info
      conf_process::Push(  "rba_IoExtCj135"
                          ,["rba_IoExtLib"]
                          ,{  rba_IoExtLib__KEY      => {content => "rba_IoExtLib"}
                             ,rba_IoExtLib_ConfigSet =>
                              { 'rba_IoExtLib_ConfigSet__KEY' => {content => "rba_IoExtLib_ConfigSet".$namePbVariant_s}
                               ,'rba_IoExtLib_KeepAlive' =>
                                 [
                                   { 'rba_IoExtLib_KeepAlive__KEY' => { 'content' => 'CJ135'}
                                    ,'rba_IoExtLib_IncludeHeader'  => { 'content' => 'rba_IoExtCj135.h'}
                                    ,'rba_IoExtLib_DevNum'         => \@signals_a
                                    ,'rba_IoExtLib_DrvFunc'        => { 'content' => 'rba_IoExtCj135_KeepAliveErrorRun'}
                                    ,'rba_IoExtLib_IniFunc'        => { 'content' => 'rba_IoExtCj135_KeepAliveErrorIni'}
                                   }
                                 ]
                              }
                          ,}
                          ,"/RB/RBA/rba_IoExtLib/EcucModuleDefs"
                        );
    }
    else
    {
      conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                       \n". ### error
                         "#                                                          \n". ### error
                         "# **** Missing Heater Configuration  ****                  \n". ### error
                         "#                                                          \n". ### error
                         "# XML-Tag rba_IoExtCj135_HtrCtrl is missing                \n". ### error
                         "# in Dataset: rba_IoExtCj135_ConfigSet${namePbVariant_s}   \n". ### error
                         "#                                                          \n"  ### error
                        );                                                                ### error
    }
  }
}

#######################################################################################################################
# Forward2Dio: Pushes configuration data to DIO
#
# Parameters:
# $_[0]: Reference to the signal configuration hash
# $_[1]: Reference to report file string
#
#######################################################################################################################

sub Forward2Dio
{
  my $ecuc_ph = $_[0];
  my $rfile_s = $_[1];

  $$rfile_s .= StrForm("Forward DATA to DIO\n","tb".$rbs_s);

  # for each post build dataset
  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    my @signals_a  = ();

    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_Forward2Dio"
                                                  ,$currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}
                                                 );

    $$rfile_s .= StrForm("\nPost Build Configuration: ".$namePbVariant_s,"nl".$rbs_s);

    if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
    {
      my $IrqInpConn_s = uc($currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_1HcSyncInpConn}{content});

      # Create a array of signal hashes to support the structure of parallel connectors
      my @ecucSignalConnectors_a;

      # replace PORT by DIO
      $IrqInpConn_s =~ s/PORT/DIO/;

      my %ecucSignalConnector_ph = ( 'content' => $IrqInpConn_s);
      push(@ecucSignalConnectors_a, \%ecucSignalConnector_ph);

      my %pushDataTogglePin_ph = (
                                   rba_IoMcuDio_SignalDio__KEY      => {content => 'rba_IoExtCj135_Isr_Toggle_Pin'}
                                  ,rba_IoMcuDio_Connector           => \@ecucSignalConnectors_a
                                  ,rba_IoMcuDio_Direction           => {content => "Output"}
                                  ,rba_IoMcuDio_DirectionChangeable => {content => "true"}
                                  ,rba_IoMcuDio_InitState           => {content => "Idle"}
                                 );

      ############################# TEST FOR CORRECT CONFIGURATION ##################################################
      if($IrqInpConn_s !~ m/DIO\_(\d{2}|[A-Z])_(\d{2})/)                                                            #
      {                                                                                                             #
        conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                             #
                           "#                                            \n". ### error                             #
                           "# Device ${IrqInpConn_s} used                \n". ### error                             #
                           "# in connector string is not supported       \n". ### error                             #
                           "# (Error found in Forward to Dio)            \n". ### error                             #
                           "#                                            \n"  ### error                             #
                          );                                                                                        #
      }                                                                                                             #
      ###############################################################################################################
      $$rfile_s .= StrForm("[rba_IoExtCj135_Isr_Toggle_Pin] signal information Forwarded:  "
                          ."\rba_IoExtCj135_1HcSyncInpConn    :  ".$IrqInpConn_s
                          ."\n"
                          ,"tb".$rbs_s);

      push(@signals_a, \%pushDataTogglePin_ph);

      # now check for discrete power stage diagnosis pins
      if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
      {
        # sort heater to device
        my @sortedStage_a = sort {$a->{rba_IoExtCj135_1HcDevice}{content} cmp $b->{rba_IoExtCj135_1HcDevice}{content}}
                                  @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};
        # loop over all devices
        foreach my $powerStage_s (@sortedStage_a)
        {
          # get device name
          my $dev_s = $powerStage_s->{rba_IoExtCj135_1HcDevice}{content};

          # extract decimal number of device for Error report
          $dev_s =~ /(\d+)/;
          my $cntNumDev_s = $1;

          # check if Discrete diagnosis is configured for this Heater Channel
          if((defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_Diag__KEY}{content}))
          {
            my $DiagInpConn_s = uc($powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_1DiagIn}{content});
            # replace PORT by DIO
            $DiagInpConn_s =~ s/PORT/DIO/;

            my @ecucSignalDiagInConnectors_a = ();
            my %ecucSignalDiagInConnector_ph = ( 'content' => $DiagInpConn_s);

            push(@ecucSignalDiagInConnectors_a, \%ecucSignalDiagInConnector_ph);

            my %pushDataDiagIn_ph = (
                                         rba_IoMcuDio_SignalDio__KEY      => {content => 'rba_IoExtCj135_RdDiagIn'.$cntNumDev_s}
                                        ,rba_IoMcuDio_Connector           => \@ecucSignalDiagInConnectors_a
                                        ,rba_IoMcuDio_Direction           => {content => "Input"}
                                        ,rba_IoMcuDio_DirectionChangeable => {content => "false"}
                                        ,rba_IoMcuDio_InitState           => {content => "Idle"}
                                       );

            ############################# TEST FOR CORRECT CONFIGURATION ##################################################
            if($IrqInpConn_s !~ m/DIO\_(\d{2}|[A-Z])_(\d{2})/)                                                            #
            {                                                                                                             #
              conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                             #
                                 "#                                            \n". ### error                             #
                                 "# Device ${DiagInpConn_s} used               \n". ### error                             #
                                 "# in connector string is not supported       \n". ### error                             #
                                 "# (Error found in Forward to Dio)            \n". ### error                             #
                                 "#                                            \n"  ### error                             #
                                );                                                                                        #
            }                                                                                                             #
            ###############################################################################################################
            $$rfile_s .= StrForm("[rba_IoExtCj135_DiagIn${cntNumDev_s}] signal information Forwarded:  "
                                ."\rba_IoExtCj135_1HcSyncInpConn    :  ".$DiagInpConn_s
                                ."\n"
                                ,"tb".$rbs_s);

            push(@signals_a, \%pushDataDiagIn_ph);

            my $DiagVDivOutConn_s = uc($powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_2DiagVDivOut}{content});
            # replace PORT by DIO
            $DiagVDivOutConn_s =~ s/PORT/DIO/;

            my @ecucSignalDiagVDivOutConnectors_a = ();
            my %ecucSignalDiagVDivOutConnector_ph = ( 'content' => $DiagVDivOutConn_s);
            push(@ecucSignalDiagVDivOutConnectors_a, \%ecucSignalDiagVDivOutConnector_ph);

            my %pushDataDiagVDivOut_ph = (
                                           rba_IoMcuDio_SignalDio__KEY      => {content => 'rba_IoExtCj135_DiagVDivOut'.$cntNumDev_s}
                                          ,rba_IoMcuDio_Connector           => \@ecucSignalDiagVDivOutConnectors_a
                                          ,rba_IoMcuDio_Direction           => {content => "Output"}
                                          ,rba_IoMcuDio_DirectionChangeable => {content => "false"}
                                          ,rba_IoMcuDio_InitState           => {content => "Idle"}
                                         );

            ############################# TEST FOR CORRECT CONFIGURATION ##################################################
            if($IrqInpConn_s !~ m/DIO\_(\d{2}|[A-Z])_(\d{2})/)                                                            #
            {                                                                                                             #
              conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                             #
                                 "#                                            \n". ### error                             #
                                 "# Device ${DiagVDivOutConn_s} used           \n". ### error                             #
                                 "# in connector string is not supported       \n". ### error                             #
                                 "# (Error found in Forward to Dio)            \n". ### error                             #
                                 "#                                            \n"  ### error                             #
                                );                                                                                        #
            }                                                                                                             #
            ###############################################################################################################
            $$rfile_s .= StrForm("[rba_IoExtCj135_DiagVDivOut${cntNumDev_s}] signal information Forwarded:  "
                                ."\rba_IoExtCj135_1HcSyncInpConn    :  ".$DiagVDivOutConn_s
                                ."\n"
                                ,"tb".$rbs_s);

            push(@signals_a, \%pushDataDiagVDivOut_ph);
          }
        }
      }

      # push configuration for act post build dataset
      conf_process::Push(   'rba_IoExtCj135'
                          ,['rba_IoMcuDio']
                          ,{
                             rba_IoMcuDio__KEY      => {content => 'rba_IoMcuDio'}
                            ,rba_IoMcuDio_ConfigSet =>
                             {
                               rba_IoMcuDio_ConfigSet__KEY => {content => 'rba_IoMcuDio_ConfigSet'.$namePbVariant_s}
                              ,rba_IoMcuDio_SignalDio      => \@signals_a
                             }
                           }
                           ,'/RB/RBA/rba_IoMcuDio/EcucModuleDefs'
                        );
    }
    else
    {
      conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                       \n". ### error
                         "#                                                          \n". ### error
                         "# **** Missing Heater Configuration  ****                  \n". ### error
                         "#                                                          \n". ### error
                         "# XML-Tag rba_IoExtCj135_HtrCtrl is missing                \n". ### error
                         "# in Dataset: rba_IoExtCj135_ConfigSet${namePbVariant_s}   \n". ### error
                         "#                                                          \n"  ### error
                        );                                                                ### error
    }
  }
}

#######################################################################################################################
# Forward2Gtm: Pushes configuration data to GTM
#
# Parameters:
# $_[0]: Reference to the signal configuration hash
# $_[1]: Reference to report file string
#
# The Forward to GTM is a combination of several Signals.
# 1. The IRQ signal, which has to be configured on the same Port input connection as the HtrCtrl.
# 2. The HtrCtrl signal, is the main configuration for the Lambda Sensors.  There can be a maximum of 4 Sensors.
#    There is only one 'Tim' assigned for the CJ135 and under this 'Tim' are multiple Atom's which are the
#    individual Lambda Sensors.
# 3. ADC Trigger signals (Sync PWM)
# 4. Discrete Power Stage Diagnosis signals (Sync PWM)
# 5. The HcLsuHeater are the individual references to each Lambda Sensor.
#
#######################################################################################################################

sub Forward2Gtm
{
  my $ecuc_ph = $_[0];
  my $rfile_s = $_[1];

  $$rfile_s .= StrForm("Forward DATA to GTM\n","tb".$rbs_s);
  # for each post build dataset
  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    my @pushGtmSyncPwmOut_a = ();
    my @pushGtmTim_a = ();
    my %pushDevTemp_h;
    my %pushDevOut_h;
    my $DiscDiagIsrPushed_s = 0;

    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_Forward2Gtm"
                                                   ,$currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}
                                                 );
    $$rfile_s .= StrForm("\nPost Build Configuration:  ".$namePbVariant_s,"nl".$rbs_s);

    if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
    {
      my $syncPwmSyncInpConn_s = uc($currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_1HcSyncInpConn}{content});
      my $syncPwmTimer_s       = $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_2HcTimer}{content};
      my $syncPwmTimerCh_s     = $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_3HcTimerCh}{content};

      # prepare sync PWM Output period span for long period heating
      # set default value
      my $syncPwmSpan_s = 1;

      # if exists read configuration value
      if(defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_4HcPwmFreq}{content})
      {
        my $HcPwmFreq_s = $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_4HcPwmFreq}{content};
        # extract decimal number
        $HcPwmFreq_s =~ /(\d+)/;
        # store sync PWM SPAN
        $syncPwmSpan_s = $1;
      }

      ############################# TEST FOR CORRECT CONFIGURATION ##################################################
      if($syncPwmSyncInpConn_s !~ m/PORT\_(\d{2}|[A-Z])_(\d{2})/)                                                   #
      {                                                                                                             #
        conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                             #
                           "#                                            \n". ### error                             #
                           "# Device ${syncPwmSyncInpConn_s} used        \n". ### error                             #
                           "# in connector string is not supported       \n". ### error                             #
                           "# (Error found in Forward to GTM)            \n". ### error                             #
                           "#                                            \n"  ### error                             #
                          );                                                                                        #
      }                                                                                                             #
      ############################# PRINT TO REPORT FILE ############################################################
      $$rfile_s .= StrForm("[rba_IoExtCj135_HtrCtrl] signal information Forwarded:  "                               #
                          ."\nrba_IoExtCj135_1HcSyncInpConn  :  ".$syncPwmSyncInpConn_s                             #
                          ."\nrba_IoExtCj135_2HcTimer        :  ".$syncPwmTimer_s                                   #
                          ."\nrba_IoExtCj135_3HcTimerCh      :  ".$syncPwmTimerCh_s                                 #
                          ."\n"                                                                                     #
                          ,"tb".$rbs_s);                                                                            #
      ###############################################################################################################

      # sort heater to device
      my @sortedStage_a = sort {$a->{rba_IoExtCj135_1HcDevice}{content} cmp $b->{rba_IoExtCj135_1HcDevice}{content}}
                                @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};
      # loop over all devices
      foreach my $powerStage_s (@sortedStage_a)
      {
        # get device name
        my $dev_s = $powerStage_s->{rba_IoExtCj135_1HcDevice}{content};

        # extract decimal number of device for Error report
        $dev_s =~ /(\d+)/;
        my $cntNumDev_s = $1;

        my $syncPolarity_s          =    $powerStage_s->{rba_IoExtCj135_2HcPolarity}{content};
        my $syncPwmAtom_s           =    $powerStage_s->{rba_IoExtCj135_3HcPwmAtom}{content};
        my $syncPwmAtomCh_s         =    $powerStage_s->{rba_IoExtCj135_4HcPwmAtomCh}{content};
        my $deviceSelect_s          = lc($powerStage_s->{rba_IoExtCj135_5HcDeviceSelect}{content});

        # change first letter to upper case
        $deviceSelect_s = "\u${deviceSelect_s}";

        my @pushGtmSyncPwmOutConn_a = ();
        my @devConns_pa             = ();

        # check configuration for power stage connection
        # first check if tags are existing (for all stage types but not for discrete)
        if(  !(defined $powerStage_s->{rba_IoExtCj135_6HcDeviceStgPin})
           && (uc($deviceSelect_s) !~ "DISCRETE")
          )
        {
          conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                       \n". ### error
                             "#                                                          \n". ### error
                             "# Device".($cntNumDev_s +1)." @ dataset ${namePbVariant_s} \n". ### error
                             "# Connector for Power Stage Pin is missing                 \n". ### error
                             "#                                                          \n"  ### error
                            );
        }

        # Tag existing or is a discrete power stage
        # check configuration for (Cj950, Cj960, Cj721)
        if($deviceSelect_s =~ m/(Cj950|Cj960|Cj721)/)
        {
          @devConns_pa = sort {$a->{content} cmp $b->{content}} @{$powerStage_s->{rba_IoExtCj135_6HcDeviceStgPin}};

          if((defined $powerStage_s->{rba_IoExtCj135_7HcDeviceToUc}))
          {
            # Ok, select the Port connection to be pushed
            my @additionalDevConns_pa = sort {$a->{content} cmp $b->{content}} @{$powerStage_s->{rba_IoExtCj135_7HcDeviceToUc}};

            # check the connector string validity
            foreach my $devConnToUc_ph (@additionalDevConns_pa)
            {
              my $syncConnToUc_s = uc($devConnToUc_ph->{content});

              if($syncConnToUc_s !~ m/PORT\_(\d{2}|[A-Z])_(\d{2})/)
              {
                conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                          \n". ### error
                                   "#                                                             \n". ### error
                                   "# Device ".($cntNumDev_s + 1)." -> \"${syncConnToUc_s}\" used \n". ### error
                                   "# in Micro controller Connection not supported                \n". ### error
                                   "# for the selected Power Stage: ${deviceSelect_s}             \n". ### error
                                   "#                                                             \n"  ### error
                                  );
              }
            }
            # no exit so push additional connectors to device connector array
            push(@devConns_pa,@additionalDevConns_pa);
          }
        }
        else # Configuration is not for a MSC power stage
        {
          # the check if the micro-controller connection is configured
          if(!(defined $powerStage_s->{rba_IoExtCj135_7HcDeviceToUc}))
          {
            conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                           \n". ### error
                               "#                                                              \n". ### error
                               "# Device ".($cntNumDev_s + 1)." @ dataset ${namePbVariant_s}   \n". ### error
                               "# Micro controller connection is missing for                   \n". ### error
                               "# ${deviceSelect_s} power stage                                \n". ### error
                               "#                                                              \n"  ### error
                              );
          }
          else # OK, configuration is present
          {
            # now check if the number of connectors match (for VNQ6040 only)
            if(uc($deviceSelect_s) !~ "DISCRETE")
            {
              my $numStgPin_s = scalar @{$powerStage_s->{rba_IoExtCj135_6HcDeviceStgPin}};
              my $numToUc_s   = scalar @{$powerStage_s->{rba_IoExtCj135_7HcDeviceToUc}};

              if($numStgPin_s != $numToUc_s)
              {
                conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                          \n". ### error
                                   "#                                                             \n". ### error
                                   "# Device ".($cntNumDev_s + 1)." @ dataset ${namePbVariant_s}  \n". ### error
                                   "# Different number of entries for:                            \n". ### error
                                   "# - Connection of Power Stage Pin and                         \n". ### error
                                   "# - Micro controller Connection                               \n". ### error
                                   "# for ${deviceSelect_s} power stage                           \n". ### error
                                   "#                                                             \n"  ### error
                                  );
              }
            }

            # OK, select the Port connection to be pushed
            @devConns_pa = sort {$a->{content} cmp $b->{content}} @{$powerStage_s->{rba_IoExtCj135_7HcDeviceToUc}};

            # check the connector string validity
            foreach my $devConnToUc_ph (@devConns_pa)
            {
              my $syncConnToUc_s = uc($devConnToUc_ph->{content});

              if($syncConnToUc_s !~ m/PORT\_(\d{2}|[A-Z])_(\d{2})/)
              {
                conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                          \n". ### error
                                   "#                                                             \n". ### error
                                   "# Device ".($cntNumDev_s + 1)." -> \"${syncConnToUc_s}\" used \n". ### error
                                   "# in Micro controller Connection not supported                \n". ### error
                                   "# for the selected Power Stage: ${deviceSelect_s}             \n". ### error
                                   "#                                                             \n"  ### error
                                  );
              }
            }
          }
        }

        # build output connection array
        foreach my $devConn_ph (@devConns_pa)
        {
          # get output connector
          my %pushGtmSyncPwmOutConn_h = (content => uc($devConn_ph->{content}));
          # push connection to array
          push(@pushGtmSyncPwmOutConn_a, \%pushGtmSyncPwmOutConn_h);
          # print to report file
          $$rfile_s .= StrForm("rba_Gtm_SyncPwm_8_OutConn    :  ".uc($devConn_ph->{content}),"t".$rbs_s.",4");
        }

        # build SyncPwmOut structure
        my %pushGtmSyncPwmOut_h = ( rba_Gtm_SyncPwm_Out__KEY   => {content => 'rba_IoExtCj135_HtrCtrl'.$cntNumDev_s}
                                   ,rba_Gtm_SyncPwm_4_Span     => {content => $syncPwmSpan_s}
                                   ,rba_Gtm_SyncPwm_5_Polarity => {content => $syncPolarity_s}
                                   ,rba_Gtm_SyncPwm_6_Atom     => {content => $syncPwmAtom_s}
                                   ,rba_Gtm_SyncPwm_7_AtomCh   => {content => $syncPwmAtomCh_s}
                                   ,rba_Gtm_SyncPwm_8_OutConn  => \@pushGtmSyncPwmOutConn_a
                                  );

        push(@pushGtmSyncPwmOut_a, \%pushGtmSyncPwmOut_h);

          # print to report file
        $$rfile_s .= StrForm( "[rba_IoExtCj135_HtrCtrl".$cntNumDev_s."] signal information Forwarded:"
                             ."\n rba_Gtm_SyncPwm_4_Span       :  ".$syncPwmSpan_s
                             ."\n rba_Gtm_SyncPwm_5_Polarity   :  ".$syncPolarity_s
                             ."\n rba_Gtm_SyncPwm_6_Atom       :  ".$syncPwmAtom_s
                             ."\n rba_Gtm_SyncPwm_7_AtomCh     :  ".$syncPwmAtomCh_s
                             ,"t".$rbs_s.",4");

        # check if a ADC trigger is configured for this Heater Channel
        if((defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_ADC_Trigger}{rba_IoExtCj135_HtrPwrStage_ADC_Trigger__KEY}{content}))
        {
          # read configuration
          my $syncPwmAtomAdcTrig_s       = $powerStage_s->{rba_IoExtCj135_HtrPwrStage_ADC_Trigger}{rba_IoExtCj135_1AdcTriggerAtom}{content};
          my $syncPwmAtomChAdcTrig_s     = $powerStage_s->{rba_IoExtCj135_HtrPwrStage_ADC_Trigger}{rba_IoExtCj135_2AdcTriggerAtomCh}{content};

          # build SyncPwmOut structure
          my %pushGtmSyncPwmOutAdcTrig_h = ( rba_Gtm_SyncPwm_Out__KEY   => {content => 'rba_IoExtCj135_HtrAdcTrig'.$cntNumDev_s}
                                            ,rba_Gtm_SyncPwm_4_Span     => {content => $syncPwmSpan_s}
                                            ,rba_Gtm_SyncPwm_5_Polarity => {content => "low"}
                                            ,rba_Gtm_SyncPwm_6_Atom     => {content => $syncPwmAtomAdcTrig_s}
                                            ,rba_Gtm_SyncPwm_7_AtomCh   => {content => $syncPwmAtomChAdcTrig_s}
                                           );

          push(@pushGtmSyncPwmOut_a, \%pushGtmSyncPwmOutAdcTrig_h);

          # print to report file
          $$rfile_s .= StrForm( "[rba_IoExtCj135_HtrAdcTrig".$cntNumDev_s."] signal information Forwarded:"
                               ."\n rba_Gtm_SyncPwm_4_Span       :  ".$syncPwmSpan_s
                               ."\n rba_Gtm_SyncPwm_5_Polarity   :  "."low"
                               ."\n rba_Gtm_SyncPwm_6_Atom       :  ".$syncPwmAtomAdcTrig_s
                               ."\n rba_Gtm_SyncPwm_7_AtomCh     :  ".$syncPwmAtomChAdcTrig_s
                               ,"t".$rbs_s.",4");
        }

        # check if Discrete diagnosis is configured for this Heater Channel
        if((defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_Diag__KEY}{content}))
        {
          # check if this Sync PWM (for IRQ generation) signal has to be pusehd
          if($DiscDiagIsrPushed_s == 0)
          {
            my $syncPwmAtomDiag_s   ="";
            my $syncPwmAtomChDiag_s ="";

            # check for ATOM configuration
            if(defined $currentSet_s->{rba_IoExtCj135_HtrDiagIrq}{rba_IoExtCj135_DiagTrigIrqAtom}{content})
            {
              if(defined $currentSet_s->{rba_IoExtCj135_HtrDiagIrq}{rba_IoExtCj135_DiagTrigIrqAtomCh}{content})
              {
                # read configuration
                $syncPwmAtomDiag_s   = $currentSet_s->{rba_IoExtCj135_HtrDiagIrq}{rba_IoExtCj135_DiagTrigIrqAtom}{content};
                $syncPwmAtomChDiag_s = $currentSet_s->{rba_IoExtCj135_HtrDiagIrq}{rba_IoExtCj135_DiagTrigIrqAtomCh}{content};
              }
              else
              {
                conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                          \n". ### error
                                   "#                                                             \n". ### error
                                   "# There is a discrete power stage diagnosis configured        \n". ### error
                                   "# in Dataset $namePbVariant_s but no IRQ ATOM Chanel is       \n". ### error
                                   "# selected !                                                  \n". ### error
                                   "# see Discrete Heater Power Stage Diagnosis IRQ Configuration \n". ### error
                                   "#                                                             \n"  ### error
                                  );
              }
            }
            else
            {
              conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                          \n". ### error
                                 "#                                                             \n". ### error
                                 "# There is a discrete power stage diagnosis configured        \n". ### error
                                 "# in Dataset $namePbVariant_s but no IRQ ATOM is set !        \n". ### error
                                 "# see Discrete Heater Power Stage Diagnosis IRQ Configuration \n". ### error
                                 "#                                                             \n"  ### error
                                );
            }

            # build SyncPwmOut structure
            my %pushGtmSyncPwmOutDiag_h = ( rba_Gtm_SyncPwm_Out__KEY     => {content => 'rba_IoExtCj135_DiagIsr'}
                                           ,rba_Gtm_SyncPwm_4_Span       => {content => $syncPwmSpan_s}
                                           ,rba_Gtm_SyncPwm_5_Polarity   => {content => "low"}
                                           ,rba_Gtm_SyncPwm_6_Atom       => {content => $syncPwmAtomDiag_s}
                                           ,rba_Gtm_SyncPwm_7_AtomCh     => {content => $syncPwmAtomChDiag_s}
                                           ,rba_Gtm_SyncPwm_9_Isr        => {content => 'rba_IoExtCj135_DiagHtrStg_ISR'}
                                           ,rba_Gtm_SyncPwm_9a_IsrHeader => {content => 'rba_IoExtCj135.h'}
                                          );

            push(@pushGtmSyncPwmOut_a, \%pushGtmSyncPwmOutDiag_h);

            # show ISR for discrete diagnosis has been pushed
            $DiscDiagIsrPushed_s = 1;

            # print to report file
            $$rfile_s .= StrForm( "[rba_IoExtCj135_DiagIsr] signal information Forwarded:"
                                 ."\n rba_Gtm_SyncPwm_4_Span       :  ".$syncPwmSpan_s
                                 ."\n rba_Gtm_SyncPwm_5_Polarity   :  "."low"
                                 ."\n rba_Gtm_SyncPwm_6_Atom       :  ".$syncPwmAtomDiag_s
                                 ."\n rba_Gtm_SyncPwm_7_AtomCh     :  ".$syncPwmAtomChDiag_s
                                 ."\n rba_Gtm_SyncPwm_9_Isr        :  "."rba_IoExtCj135_DiagHtrStg_ISR"
                                 ."\n rba_Gtm_SyncPwm_9a_IsrHeader :  "."rba_IoExtCj135.h"
                                 ,"t".$rbs_s.",4");
          }


          # now check for Diagnosis input Pin (TIM)
          my $TimDiagIn_s           = $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_1DiagTim}{content};
          my $TimChDiagIn_s         = $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_1DiagTimCh}{content};

          # build Timer input structure
          my %pushGtmTimDiag_h = ( rba_Gtm_Tim__KEY      => {content => 'rba_IoExtCj135_DiagIn'.$cntNumDev_s}
                                  ,rba_Gtm_Tim_2_Module  => {content => $TimDiagIn_s}
                                  ,rba_Gtm_Tim_3_Channel => {content => $TimChDiagIn_s}
                                 );

          push(@pushGtmTim_a, \%pushGtmTimDiag_h);

          # print to report file
          $$rfile_s .= StrForm( "[rba_IoExtCj135_DiagIn".$cntNumDev_s."] signal information Forwarded:"
                               ."\n rba_Gtm_Tim_2_Module    :  ".$TimDiagIn_s
                               ."\n rba_Gtm_Tim_3_Channel   :  ".$TimChDiagIn_s
                               ,"t".$rbs_s.",4");
        }
      }

      $$rfile_s .= StrForm("",,"t".$rbs_s.",4");

      # check if Discrete diagnosis information is available
      if($DiscDiagIsrPushed_s == 1)
      {
        # push data to GTM TIM
        conf_process::Push(  'rba_IoExtCj135'
                            ,['rba_Gtm']
                            ,{
                              rba_Gtm__KEY   => {content => 'rba_Gtm'}
                             ,rba_Gtm_Config =>
                               {
                                 rba_Gtm_Config__KEY => {content => 'rba_Gtm_Config'.$namePbVariant_s}
                                ,'rba_Gtm_Tim'       => \@pushGtmTim_a
                                ,rba_Gtm_Z_Services  => { rba_Gtm_Z_Services__KEY => "rba_Gtm_Z_Services"
                                                         ,rba_Gtm_SyncPwm =>
                                                           [(
                                                              {
                                                                rba_Gtm_SyncPwm__KEY        => {content => 'rba_IoExtCj135_HtrCtrl'}
                                                               ,rba_Gtm_SyncPwm_1_InpConn   => {content => $syncPwmSyncInpConn_s   }
                                                               ,rba_Gtm_SyncPwm_2_Tim       => {content => $syncPwmTimer_s         }
                                                               ,rba_Gtm_SyncPwm_3_TimCh     => {content => $syncPwmTimerCh_s       }
                                                               ,rba_Gtm_SyncPwm_4_SyncEdge  => {content => 'falling'               }
                                                               ,rba_Gtm_SyncPwm_5_Isr       => {content => 'rba_IoExtCj135_ISR'    }
                                                               ,rba_Gtm_SyncPwm_6_IsrHeader => {content => 'rba_IoExtCj135.h'      }
                                                               ,rba_Gtm_SyncPwm_Out         => \@pushGtmSyncPwmOut_a
                                                              }
                                                           )],
                                                        },
                               }
                             }
                             ,'/RB/RBA/rba_Gtm/EcucModuleDefs'
                          );
      }
      else
      {
        # push data to sync PWM
        conf_process::Push(  'rba_IoExtCj135'
                            ,['rba_Gtm']
                            ,{
                              rba_Gtm__KEY   => {content => 'rba_Gtm'}
                             ,rba_Gtm_Config =>
                               {
                                 rba_Gtm_Config__KEY => {content => 'rba_Gtm_Config'.$namePbVariant_s}
                                ,rba_Gtm_Z_Services  => { rba_Gtm_Z_Services__KEY => "rba_Gtm_Z_Services"
                                                         ,rba_Gtm_SyncPwm =>
                                                           [(
                                                              {
                                                                rba_Gtm_SyncPwm__KEY        => {content => 'rba_IoExtCj135_HtrCtrl'}
                                                               ,rba_Gtm_SyncPwm_1_InpConn   => {content => $syncPwmSyncInpConn_s   }
                                                               ,rba_Gtm_SyncPwm_2_Tim       => {content => $syncPwmTimer_s         }
                                                               ,rba_Gtm_SyncPwm_3_TimCh     => {content => $syncPwmTimerCh_s       }
                                                               ,rba_Gtm_SyncPwm_4_SyncEdge  => {content => 'falling'               }
                                                               ,rba_Gtm_SyncPwm_5_Isr       => {content => 'rba_IoExtCj135_ISR'    }
                                                               ,rba_Gtm_SyncPwm_6_IsrHeader => {content => 'rba_IoExtCj135.h'      }
                                                               ,rba_Gtm_SyncPwm_Out         => \@pushGtmSyncPwmOut_a
                                                              }
                                                           )],
                                                        },
                               }
                             }
                             ,'/RB/RBA/rba_Gtm/EcucModuleDefs'
                          );
      }

      if (defined $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_Clk__KEY}{content})
      {
        my $clockOutpConn_s = uc($currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_1ClkOutpConn}{content});

        if($clockOutpConn_s !~ "EXTERNAL")
        {
          my @tmpSignals_a    = ();
          my $clockTimer_s    = "";
          my $clockTimerCh_s  = "";

          if (defined $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_2ClkTimer}{content})
          {
            $clockTimer_s    = $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_2ClkTimer}{content};
          }
          else
          {
            conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                           #
                               "#                                            \n". ### error                           #
                               "# Clock configuration uncompleted            \n". ### error                           #
                               "# Missing Clock Timer configuration          \n". ### error                           #
                               "#                                            \n"  ### error                           #
                              );                                                                                      #
          }

          if (defined $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_3ClkTimerCh}{content})
          {
            $clockTimerCh_s  = $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_3ClkTimerCh}{content};
          }
          else
          {
            conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                           #
                               "#                                            \n". ### error                           #
                               "# Clock configuration uncompleted            \n". ### error                           #
                               "# Missing Clock Timer Channel configuration  \n". ### error                           #
                               "#                                            \n"  ### error                           #
                              );                                                                                      #
          }

          ############################# TEST FOR CORRECT CONFIGURATION ################################################
          if($clockOutpConn_s !~ m/PORT\_(\d{2}|[A-Z])_(\d{2})/)                                                      #
          {                                                                                                           #
            conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                           #
                               "#                                            \n". ### error                           #
                               "# Device ${clockOutpConn_s} used             \n". ### error                           #
                               "# in connector string is not supported       \n". ### error                           #
                               "#                                            \n"  ### error                           #
                              );                                                                                      #
          }                                                                                                           #
          ############################# PRINT TO REPORT FILE ##########################################################
          $$rfile_s .= StrForm("[rba_IoExtCj135_Clock] signal information Forwarded:  "                               #
                              ."\nrba_IoExtCj135_1ClkOutpConn     :  ".$clockOutpConn_s                               #
                              ."\nrba_IoExtCj135_2ClkTimer        :  ".$clockTimer_s                                  #
                              ."\nrba_IoExtCj135_3ClkTimerCh      :  ".$clockTimerCh_s                                #
                              ."\n"                                                                                   #
                              ,"tb".$rbs_s);                                                                          #
          ############################# PUSH TO ARRAY #################################################################
          my %tmpPushData_h = ( rba_Gtm_Tom__KEY       => {content => 'rba_IoExtCj135_Clock'}                         #
                               ,rba_Gtm_Tom_2_Module   => {content => $clockTimer_s}                                  #
                               ,rba_Gtm_Tom_3_Channel  => {content => $clockTimerCh_s}                                #
                               ,rba_Gtm_Tom_5_OutpConn => {content => $clockOutpConn_s}                               #
                              );                                                                                      #
          push(@tmpSignals_a,\%tmpPushData_h);                                                                        #
          ############################# PUSH TO ACTUAL DEVICE #########################################################
          conf_process::Push(  'rba_IoExtCj135'                                                                       #
                              ,['rba_Gtm']                                                                            #
                              ,{                                                                                      #
                                rba_Gtm__KEY   => {content => 'rba_Gtm'}                                              #
                               ,rba_Gtm_Config =>                                                                     #
                                 {                                                                                    #
                                   rba_Gtm_Config__KEY => {content => 'rba_Gtm_Config'.$namePbVariant_s}              #
                                  ,rba_Gtm_Tom         =>  \@tmpSignals_a                                             #
                                 }                                                                                    #
                               }                                                                                      #
                               ,'/RB/RBA/rba_Gtm/EcucModuleDefs'                                                      #
                            );                                                                                        #
          #############################################################################################################
        }
        else
        {
          $$rfile_s .= StrForm( "CLOCK IS NOT CONFIGURED. \nAssuming Clock is configured by another Device.\n"
                               ,"tb".$rbs_s);
        }
      }
      else
      {
        $$rfile_s .= StrForm( "CLOCK IS NOT CONFIGURED. \nAssuming Clock is configured by another Device.\n"
                             ,"tb".$rbs_s);
      }
    }
    else
    {
      $$rfile_s .= StrForm( "No Heater is configured.\n"
                           ,"tb".$rbs_s);
    }
  }
}


#######################################################################################################################
# Forward2IoMcuIcu: Pushes configuration data to rba_IoMcuIcu
#
# Parameters:
# $_[0]: Reference to the signal configuration hash
# $_[1]: Reference to report file string
#
# The Forward to ICU is done for measurement signals for discrete power stage diagnosis only.
#
#######################################################################################################################

sub Forward2IoMcuIcu
{
  my $ecuc_ph = $_[0];
  my $rfile_s = $_[1];

  $$rfile_s .= StrForm("Forward DATA to Icu\n","tb".$rbs_s);

  # for each post build dataset
  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    my @pushIcu_a = ();
    my @pushIoMcuIcu_a = ();
    my $DiscDiagConfigured_s = 0;

    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_Forward2IoMcuIcu"
                                                   ,$currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}
                                                 );
    $$rfile_s .= StrForm("\nPost Build Configuration:  ".$namePbVariant_s,"nl".$rbs_s);

    if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
    {
      # sort heater to device
      my @sortedStage_a = sort {$a->{rba_IoExtCj135_1HcDevice}{content} cmp $b->{rba_IoExtCj135_1HcDevice}{content}}
                                @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};
      # loop over all devices
      foreach my $powerStage_s (@sortedStage_a)
      {
        # get device name
        my $dev_s = $powerStage_s->{rba_IoExtCj135_1HcDevice}{content};

        # extract decimal number of device for Error report
        $dev_s =~ /(\d+)/;
        my $cntNumDev_s = $1;

        # check if Discrete diagnosis is configured for this Heater Channel
        if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_Diag__KEY}{content})
        {
          # now check for ICU Configuration
          my $IcuTiFltIn_s  = $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_1DiagTiFltIn}{content};
          my $InputConnection_s  = $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_Diag}{rba_IoExtCj135_1DiagIn}{content};

          # replace PORT by ICU
          $InputConnection_s =~ s/PORT/ICU/;

          # build input structure
          my %pushoMcuIcuData_h = ( rba_IoMcuIcu_SignalIcu__KEY   => {content => 'rba_IoExtCj135_DiagIn'.$cntNumDev_s}
                                   ,rba_IoMcuIcu_Connector        => {content => $InputConnection_s}
                                   ,rba_IoMcuIcu_DefaultStartEdge => {content => 'ICU_RISING_EDGE'}
                                   ,rba_IoMcuIcu_MeasurementMode  => {content => 'ICU_MODE_SIGNAL_MEASUREMENT'}
                                   ,rba_IoMcuIcu_FilterTime       => {content => $IcuTiFltIn_s}
                                   ,rba_IoMcuIcu_MaxPeriod        => {content => '100000'}
                                   ,rba_IoMcuIcu_MinPeriod        => {content => '9980'}
                                   ,rba_IoMcuIcu_SignalMeasurement =>
                                    {
                                      rba_IoMcuIcu_SignalMeasurement__KEY    => {content => 'rba_IoExtCj135_DiagIn'.$cntNumDev_s.'Measurement'}
                                     ,rba_IoMcuIcu_SignalMeasurementProperty => {content => 'ICU_DUTY_CYCLE'}
                                    }
                                  );

          push(@pushIoMcuIcu_a, \%pushoMcuIcuData_h);

          # build input structure
          my %pushIcuData_h = ( IcuChannel__KEY      => {content => 'rba_IoExtCj135_DiagIn'.$cntNumDev_s}
                               ,IcuRbTimerUnit       => {content => 'GTM_TIM'}
                               ,IcuWakeupCapability  => {content => 'false'}
                              );

          push(@pushIcu_a, \%pushIcuData_h);

          # print to report file
          $$rfile_s .= StrForm( "[rba_IoExtCj135_DiagIn".$cntNumDev_s."] signal information Forwarded:"
                               ."\n rba_IoMcuIcu_Connector         :  ".$InputConnection_s
                               ."\n rba_IoMcuIcu_DefaultStartEdge  :  ICU_RISING_EDGE"
                               ."\n rba_IoMcuIcu_MeasurementMode   :  ICU_MODE_SIGNAL_MEASUREMENT"
                               ."\n rba_IoMcuIcu_FilterTime        :  ".$IcuTiFltIn_s
                               ."\n rba_IoMcuIcu_MaxPeriod         :  100000"
                               ."\n rba_IoMcuIcu_MinPeriod         :  9980"
                               ,"t".$rbs_s.",4");

          # print to report file
          $$rfile_s .= StrForm( "[rba_IoExtCj135_DiagIn".$cntNumDev_s."] signal information Forwarded:"
                               ."\n IcuRbTimerUnit          :  GTM_TIM"
                               ."\n IcuWakeupCapability     :  false"
                               ,"t".$rbs_s.",4");

          # show discrete diagnosis information to be pushed for this data set
          $DiscDiagConfigured_s = 1;
        }
        else
        {
          $$rfile_s .= StrForm( "Discrete diagnosis is not configured for Device${cntNumDev_s}\n"
                               ,"tb".$rbs_s);
        }
      }

      $$rfile_s .= StrForm("",,"t".$rbs_s.",4");

      if($DiscDiagConfigured_s == 1)
      {
        # push data to ICU
        conf_process::Push( 'rba_IoExtCj135'
                           ,["rba_IoMcuIcu"]
                           ,{
                              rba_IoMcuIcu__KEY     => {content => 'rba_IoMcuIcu'}
                             ,rba_IoMcuIcu_ConfigSet =>
                              {
                                rba_IoMcuIcu_ConfigSet__KEY => {content => 'rba_IoMcuIcu_ConfigSet'.$namePbVariant_s}
                               ,rba_IoMcuIcu_SignalIcu      => \@pushIoMcuIcu_a
                              }
                            }
                           ,'/RB/RBA/rba_IoMcuIcu/EcucModuleDefs'
                          );

        # push data to ICU
        conf_process::Push( 'rba_IoExtCj135'
                           ,["Icu"]
                           ,{
                              Icu__KEY     => {content => 'Icu'}
                             ,IcuConfigSet =>
                              {
                                IcuConfigSet__KEY => {content => 'IcuConfigSet'.$namePbVariant_s}
                               ,IcuChannel        => \@pushIcu_a
                              }
                            }
                           ,'/AUTOSAR_Icu/EcucModuleDefs'
                          );

      }
    }
    else
    {
      $$rfile_s .= StrForm( "No Heater is configured.\n"
                           ,"tb".$rbs_s);
    }
  }
}



#######################################################################################################################
# Forward2ExtDevice: Pushes configuration data to either ( Cj950, Cj960, Cj721 or VNQ6040 )
#
# Parameters:
# $_[0]: Reference to the signal configuration hash
# $_[1]: Reference to report file string
#
# This is the Forward to the External Device which will be used to heat the Lambda Sensor.
# The PWM signal will be sent via GTM to MSC to the External Device.
# The only devices which will be supported will be the ones listed above.  If any other device is used,
# it will result in a Perl make error.
#
#######################################################################################################################

sub Forward2ExtDevice
{
  my $ecuc_ph = $_[0];
  my $rfile_s = $_[1];

  $$rfile_s .= StrForm("Forward DATA to External Device\n","tb".$rbs_s);

  # for each post build dataset
  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_Forward2ExtDevice"
                                                  ,$currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}
                                                 );
    $$rfile_s .= StrForm("\nPost Build Configuration:  ".$namePbVariant_s,"nl".$rbs_s);

    if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
    {
      # sort heater to device
      my @sortedStage_a = sort {$a->{rba_IoExtCj135_1HcDevice}{content} cmp $b->{rba_IoExtCj135_1HcDevice}{content}}
                                @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};
      # loop over all power stages
      foreach my $powerStage_s (@sortedStage_a)
      {
        # get device name
        my $dev_s = $powerStage_s->{rba_IoExtCj135_1HcDevice}{content};

        # extract decimal number of device for Error report
        $dev_s =~ /(\d+)/;
        my $cntNumDev_s = $1;

        my $deviceSelect_s = lc($powerStage_s->{rba_IoExtCj135_5HcDeviceSelect}{content});

        # change first letter to upper case
        $deviceSelect_s = "\u${deviceSelect_s}";

        my $syncPwmSyncInpConn_s = "";

        # check type of power stage (a callback function is supported from integrated power stages only)
        if(uc($deviceSelect_s) !~ "DISCRETE")
        {
          # generate the call back function name
          my $callbackName_s = "rba_IoExtCj135_DiagCallback_Dev${cntNumDev_s}";

          if(defined $powerStage_s->{rba_IoExtCj135_6HcDeviceStgPin})
          {
            my @devConns_pa   = sort {$a->{content} cmp $b->{content}} @{$powerStage_s->{rba_IoExtCj135_6HcDeviceStgPin}};
            my @connectors_a  = ();
            my @signals_a     = ();

            foreach my $devConn_ph (@devConns_pa)
            {
              $syncPwmSyncInpConn_s = uc($devConn_ph->{content});

              my $devSelCmp_s = uc($deviceSelect_s);

              # check if device connectors are matching to the selected device
              if($syncPwmSyncInpConn_s !~ m/$devSelCmp_s\_(\d{2})_(\d{2})/)
              {
                conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)                     \n". ### error
                                   "#                                                        \n". ### error
                                   "# Device ${cntNumDev_s} @ dataset ${namePbVariant_s}     \n". ### error
                                   "# Illegal connection ${syncPwmSyncInpConn_s} string used \n". ### error
                                   "# for Device ${deviceSelect_s}                           \n". ### error
                                   "#                                                        \n"  ### error
                                  );
              }

              ############################# PUSH TO ARRAY ###############################################################
              my %pushInpConn_ph = ("content" => $syncPwmSyncInpConn_s);
              push(@connectors_a, \%pushInpConn_ph);

              # only if the Heater power stage Diagnosis is configured
              if (defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_HtrPwrStage_Diagnosis__KEY}{content})
              {
                ############################# PRINT TO REPORT FILE ########################################################
                $$rfile_s .= StrForm( "[rba_IoExtCj135_HtrCtrl".$cntNumDev_s."] signal information Forwarded:   "
                                     ."\n rba_IoExt${deviceSelect_s}_Connector            :  ".$syncPwmSyncInpConn_s
                                     ."\n rba_IoExt${deviceSelect_s}_NotificBeginTx       :  ".$callbackName_s
                                     ."\n rba_IoExt${deviceSelect_s}_NotificationHeader   :  rba_IoExtCj135_HtrStgDiag.h"
                                     ,"t".$rbs_s.",4");
              }
              else
              {
                ############################# PRINT TO REPORT FILE ########################################################
                $$rfile_s .= StrForm( "[rba_IoExtCj135_HtrCtrl".$cntNumDev_s."] signal information Forwarded:   "
                                     ."\n rba_IoExt${deviceSelect_s}_Connector          :  ".$syncPwmSyncInpConn_s
                                     ,"t".$rbs_s.",4");
              }
            } # end of devConn_ph for each

            # only if the Heater power stage Diagnosis is configured
            if (defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_HtrPwrStage_Diagnosis__KEY}{content})
            {
              # check if a configuration for the output protection strategy is available
              if(defined $powerStage_s->{rba_IoExtCj135_8HcDeviceOutProtStrat}{content})
              {
                # read output protection strategy configuration
                my $outProtStrat_s = $powerStage_s->{rba_IoExtCj135_8HcDeviceOutProtStrat}{content};

                ############################# PUSH TO ARRAY ###############################################################
                my %pushExtSignal_h = ( "rba_IoExt${deviceSelect_s}_SignalCdrv__KEY" =>
                                        {content => "rba_IoExtCj135_HtrCtrl".$cntNumDev_s}
                                       ,"rba_IoExt${deviceSelect_s}_Connector"           => \@connectors_a
                                       ,"rba_IoExt${deviceSelect_s}_NotificationBeginTx" => {content => $callbackName_s}
                                       ,"rba_IoExt${deviceSelect_s}_NotificationHeader"  => {content => 'rba_IoExtCj135_HtrStgDiag.h'}
                                       ,"rba_IoExt${deviceSelect_s}_OutProtectStrategy"  => {content => $outProtStrat_s}
                                      );
                push(@signals_a, \%pushExtSignal_h);
              }
              else # push without output protection strategy info
              {
                ############################# PUSH TO ARRAY ###############################################################
                my %pushExtSignal_h = ( "rba_IoExt${deviceSelect_s}_SignalCdrv__KEY" =>
                                        {content => "rba_IoExtCj135_HtrCtrl".$cntNumDev_s}
                                       ,"rba_IoExt${deviceSelect_s}_Connector"           => \@connectors_a
                                       ,"rba_IoExt${deviceSelect_s}_NotificationBeginTx" => {content => $callbackName_s}
                                       ,"rba_IoExt${deviceSelect_s}_NotificationHeader"  => {content => 'rba_IoExtCj135_HtrStgDiag.h'}
                                      );
                push(@signals_a, \%pushExtSignal_h);
              }
            }
            else # push without heater stage diagnosis notification callback
            {
              # check if a configuration for the output protection strategy is available
              if(defined $powerStage_s->{rba_IoExtCj135_8HcDeviceOutProtStrat}{content})
              {
                # read output protection strategy configuration
                my $outProtStrat_s = $powerStage_s->{rba_IoExtCj135_8HcDeviceOutProtStrat}{content};

                ############################# PUSH TO ARRAY ###############################################################
                my %pushExtSignal_h = ( "rba_IoExt${deviceSelect_s}_SignalCdrv__KEY" =>
                                         {content => "rba_IoExtCj135_HtrCtrl".$cntNumDev_s}
                                        ,"rba_IoExt${deviceSelect_s}_Connector"          => \@connectors_a
                                        ,"rba_IoExt${deviceSelect_s}_OutProtectStrategy" => {content => $outProtStrat_s}
                                       );
                push(@signals_a, \%pushExtSignal_h);
              }
              else # push without output protection strategy info
              {
                ############################# PUSH TO ARRAY ###############################################################
                my %pushExtSignal_h = ( "rba_IoExt${deviceSelect_s}_SignalCdrv__KEY" =>
                                         {content => "rba_IoExtCj135_HtrCtrl".$cntNumDev_s}
                                        ,"rba_IoExt${deviceSelect_s}_Connector"          => \@connectors_a
                                       );
                push(@signals_a, \%pushExtSignal_h);
              }
            }

            # push configuration for act post build dataset
            conf_process::Push("rba_IoExtCj135"
                              ,["rba_IoExt${deviceSelect_s}"],
                               ,{
                                  "rba_IoExt${deviceSelect_s}__KEY"     => {content => "rba_IoExt${deviceSelect_s}"}
                                 ,"rba_IoExt${deviceSelect_s}_ConfigSet" =>
                                  {
                                    "rba_IoExt${deviceSelect_s}_ConfigSet__KEY" =>
                                    {content => "rba_IoExt${deviceSelect_s}_ConfigSet".$namePbVariant_s}
                                    ,"rba_IoExt${deviceSelect_s}_SignalCdrv"   =>  \@signals_a
                                  }
                                }
                                ,"/RB/RBA/rba_IoExt${deviceSelect_s}/EcucModuleDefs"
                              );
          }
        }
        else
        {
          $$rfile_s .= StrForm( "Using micro-Controller Port. SIGNAL BEING SENT TO: ".$syncPwmSyncInpConn_s
                               ,"nl".$rbs_s.",4");
        }
      }
    }
  }
}

#######################################################################################################################
# Forward2IoDiagPs: Pushes configuration data to IoDiagPs
#
# Parameters:
# $_[0]: Reference to the signal configuration hash
# $_[1]: Reference to report file string
#
# This Forward is used to configure the Complex Driver Signal at IoDiagPs, to let DIAG know that we will do the
# diagnoses ourselves.  This is only used to re-route the Diagnostic Signal from the External Device to the CJ135.
#
#######################################################################################################################

sub Forward2IoDiagPs
{
  my $ecuc_ph = $_[0];
  my $rfile_s = $_[1];

  $$rfile_s .= StrForm("Forward DATA to IoDiagPs\n","tb".$rbs_s);

  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    my @signals_a = ();

    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_Forward2IoDiagPs"
                                                  ,$currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}
                                                 );
    $$rfile_s .= StrForm("\nPost Build Configuration:  ".$namePbVariant_s,"nl".$rbs_s);

    if(defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
    {
      # sort heater to device
      my @sortedStage_a = sort {$a->{rba_IoExtCj135_1HcDevice}{content} cmp $b->{rba_IoExtCj135_1HcDevice}{content}}
                                @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};
      # loop over all devices
      foreach my $powerStage_s (@sortedStage_a)
      {
        # only if the Heater power stage Diagnosis is configured
        if(defined $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_HtrPwrStage_Diagnosis__KEY}{content})
        {
          # get device name
          my $dev_s            = $powerStage_s->{rba_IoExtCj135_1HcDevice}{content};
          my $tstPulseActive_s = $powerStage_s->{rba_IoExtCj135_HtrPwrStage_Diagnosis}{rba_IoExtCj135_DiagTestPulse}{content};

          # extract decimal number of device for Error report
          $dev_s =~ /(\d+)/;
          my $cntNumDev_s = $1;

          my %pushDiagSignal_ph = ( rba_IoDiagPs_SignalCdrv__KEY  => {content => "rba_IoExtCj135_HtrCtrl".$cntNumDev_s}
                                   ,rba_IoDiagPs_ConnectedTo      => {content => "CJ135_".(uc($dev_s))}
                                   ,rba_IoDiagPs_DiagTestPulse    => {content => $tstPulseActive_s}
                                  );

          push(@signals_a, \%pushDiagSignal_ph);

          $$rfile_s .= StrForm("[rba_IoExtCj135_HtrCtrl".$cntNumDev_s
                              ."]signal information Forwarded:  "
                              ."\nrba_IoDiagPs_ConnectedTo        :  CJ135_".(uc(${dev_s}))
                              ."\n"
                              ,"tb".$rbs_s);
        }
      }

      # check if there is any information in the array
      if(defined ($signals_a[0]))
      {
        # push configuration for act post build dataset
        conf_process::Push(  "rba_IoExtCj135"
                            ,['rba_IoDiagPs'],
                            ,{
                               rba_IoDiagPs__KEY      => {content  => 'rba_IoDiagPs'}
                              ,rba_IoDiagPs_ConfigSet =>
                               {
                                 rba_IoDiagPs_ConfigSet__KEY     => {content => "rba_IoDiagPs_ConfigSet".$namePbVariant_s}
                                ,rba_IoDiagPs_SignalCdrv         =>  \@signals_a
                               }
                              ,rba_IoDiagPs_Device    =>
                               {
                                 rba_IoDiagPs_Device__KEY        => {content => 'CJ135'},
                                ,rba_IoDiagPs_DeviceCompName     => {content => 'rba_IoExtCj135'},
                                ,rba_IoDiagPs_DeviceDescNameCdrv => {content => 'rba_IoExtCj135_Cdrv_st'},
                                ,rba_IoDiagPs_DeviceHeader       => {content => 'rba_IoExtCj135_HtrStgDiag.h'},
                               },
                             }
                            ,'/RB/RBA/rba_IoDiagPs/EcucModuleDefs'
                          );
      }
    }
  }
}

#######################################################################################################################
# Forward2Pwm: Pushes configuration data to PWM
#
# Parameters:
# $_[0]: Reference to the signal configuration hash
# $_[1]: Reference to report file string
#
#######################################################################################################################

sub Forward2Pwm
{
  my $ecuc_ph = $_[0];
  my $rfile_s = $_[1];

  $$rfile_s .= StrForm("Forward DATA to PWM\n","tb".$rbs_s);

  # for each post build dataset
  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    my @ecucSignalConnectors_a;

    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_Forward2Pwm"
                                                  ,$currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}
                                                 );
    $$rfile_s .= StrForm("\nPost Build Configuration:  ".$namePbVariant_s,"nl".$rbs_s);

    if (defined $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_Clk__KEY}{content})
    {
      my $clockOutpConnPwm_s  = uc($currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_1ClkOutpConn}{content});

      if($clockOutpConnPwm_s !~ "EXTERNAL")
      {
        # replace PORT by PWM
        $clockOutpConnPwm_s =~ s/PORT/PWM/;

        my $clockTimer_s    = "";
        my $clockTimerCh_s  = "";

        if (defined $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_2ClkTimer}{content})
        {
          $clockTimer_s    = $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_2ClkTimer}{content};
        }
        else
        {
          conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                           #
                             "#                                            \n". ### error                           #
                             "# Clock configuration uncompleted            \n". ### error                           #
                             "# Missing Clock Timer configuration          \n". ### error                           #
                             "#                                            \n"  ### error                           #
                            );                                                                                      #
        }

        if (defined $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_3ClkTimerCh}{content})
        {
          $clockTimerCh_s  = $currentSet_s->{rba_IoExtCj135_Clk}{rba_IoExtCj135_3ClkTimerCh}{content};
        }
        else
        {
          conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                           #
                             "#                                            \n". ### error                           #
                             "# Clock configuration uncompleted            \n". ### error                           #
                             "# Missing Clock Timer Channel configuration  \n". ### error                           #
                             "#                                            \n"  ### error                           #
                            );                                                                                      #
        }

        ############################# TEST FOR CORRECT CONFIGURATION ##################################################
                                                                                                                      #
        if($clockOutpConnPwm_s !~ m/PWM\_(\d{2}|[A-Z])_(\d{2})/)                                                      #
        {                                                                                                             #
            conf_process::Exit("# ERROR (rba_IoExtCj135_EcucProc.pm)         \n". ### error                           #
                               "#                                            \n". ### error                           #
                               "# Device ${clockOutpConnPwm_s} used          \n". ### error                           #
                               "# in connector string is not supported       \n". ### error                           #
                               "# (Error found in Forward to PWM)            \n". ### error                           #
                               "#                                            \n"  ### error                           #
                              );                                                                                      #
        }                                                                                                             #
        ###############################################################################################################
        $$rfile_s .= StrForm("[rba_IoExtCj135_Clock] signal information Forwarded:  "
                            ."\nrba_IoExtCj135_1ClkOutpConn(PWM) :  ".$clockOutpConnPwm_s
                            ."\nrba_IoExtCj135_2ClkTimer         :  ".$clockTimer_s
                            ."\nrba_IoExtCj135_3ClkTimerCh       :  ".$clockTimerCh_s
                            ."\n"
                            ,"tb".$rbs_s);

        my $PwmRbTimerUnit_s = "GTM_";

        if($clockTimer_s =~ "ATOM")
        {
            $PwmRbTimerUnit_s .= "ATOM";
        }
        else
        {
            $PwmRbTimerUnit_s .= "TOM";
        }

        # Create a array of signal hashes to support the structure of parallel connectors
        my %ecucSignalConnector_ph = ( 'content' => $clockOutpConnPwm_s);

        push(@ecucSignalConnectors_a, \%ecucSignalConnector_ph);

        conf_process::Push( 'rba_IoExtCj135'
                          ,['rba_IoMcuPwm']
                          ,{ rba_IoMcuPwm__KEY      => {content => 'rba_IoMcuPwm'},
                             rba_IoMcuPwm_ConfigSet => { rba_IoMcuPwm_ConfigSet__KEY => {content => 'rba_IoMcuPwm_ConfigSet'.$namePbVariant_s},
                                                         FileRef                     => 'rba_IoExtCj135_Library.pm',
                                                         Module                      => 'rba_IoExtCj135',
                                                         rba_IoMcuPwm_SignalPwm      => [(
                                                                                         { rba_IoMcuPwm_SignalPwm__KEY => 'rba_IoExtCj135_Clock'
                                                                                          ,rba_IoMcuPwm_ChannelClass   => {content => 'PWM_FIXED_PERIOD'}
                                                                                          ,rba_IoMcuPwm_ClockBase      => {content => 'PWM_TIME'}
                                                                                          ,rba_IoMcuPwm_Connector      => \@ecucSignalConnectors_a
                                                                                          ,rba_IoMcuPwm_IdleState      => {content => 'PWM_LOW'}
                                                                                          ,rba_IoMcuPwm_Polarity       => {content => 'PWM_LOW'}
                                                                                          ,rba_IoMcuPwm_InitDutyCycle  => {content => 0x4000}
                                                                                          ,rba_IoMcuPwm_InitPeriod     => {content => 1}
                                                                                          ,rba_IoMcuPwm_InitStrategy   => {content => 'AnyReset'}
                                                                                         }
                                                                                        )]
                                                       }
                          }
                         ,"/RB/RBA/rba_IoMcuPwm/EcucModuleDefs"
                        );

        conf_process::Push( 'rba_IoExtCj135'
                          ,['Pwm']
                          ,{ Pwm__KEY      => {content => 'Pwm'},
                             PwmChannelConfigSet => { PwmChannelConfigSet__KEY => {content => 'PwmChannelConfigSet'.$namePbVariant_s},
                                                      FileRef                     => 'rba_IoExtCj135_Library.pm',
                                                      Module                      => 'rba_IoExtCj135',
                                                      PwmChannel => [(
                                                                      { PwmChannel__KEY  => 'rba_IoExtCj135_Clock'
                                                                       ,PwmRbTimerUnit   => {content => $PwmRbTimerUnit_s}
                                                                      }
                                                                    )]
                                                     }
                            }
                           ,'/AUTOSAR_Pwm/EcucModuleDefs'
                          );
      }
      else
      {
        $$rfile_s .= StrForm( "CLOCK IS NOT CONFIGURED. \nAssuming Clock is configured by another Device.\n"
                             ,"tb".$rbs_s);
      }
    }
    else
    {
      $$rfile_s .= StrForm( "CLOCK IS NOT CONFIGURED. \nAssuming Clock is configured by another Device.\n"
                           ,"tb".$rbs_s);
    }
  }
}

#######################################################################################################################
# ProcessSpiData: Processes the configuration data of SPI
#
# Parameters:
# $_[0]: Reference to the signal configuration hash [IN]
#
# Return: reference to processed SPI configuration Data Hash
#
#######################################################################################################################
sub ProcessSpiData
{
  my $ecuc_ph = $_[0];

  my %SpiSequences_h = ();    # SPI definition storage optimized for further evaluations
  my %SpiTargets_h   = ();    # SPI definition storage optimized for further evaluations
  my %SpiChannels_h  = ();    # SPI Channel definitions storage to prevent multiple instances of channels
  my %SpiJobs_h      = ();    # SPI Job definitions storage to prevent multiple instances of jobs
  my %SpiCfgData_h   = ();    # Processed Spi Configuration Data

  # for each post build dataset
  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    my @pushSpiSeq_a   = ();
    my @pushSpiJob_a   = ();
    my @pushSpiCha_a   = ();
    my @pushSpiDev_a   = ();

    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_Forward2Spi"
                                                  ,$currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}
                                                 );

    # build Assignment string once per cycle only
    my $AssignStr_s =  "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver".$namePbVariant_s."/rba_IoExtCj135_";

    if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
    {
      # sort heater to device
      my @sortedStage_a = sort {$a->{rba_IoExtCj135_1HcDevice}{content} cmp $b->{rba_IoExtCj135_1HcDevice}{content}}
                                @{$currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage}};
      # loop over all devices
      foreach my $powerStage_s (@sortedStage_a)
      {
        # get device name
        my $dev_s = $powerStage_s->{rba_IoExtCj135_1HcDevice}{content};

        my %pushDev_h  = ( SpiExternalDevice__KEY => {content => 'rba_IoExtCj135_'.$dev_s}
                          ,SpiDataShiftEdge       => {content => 'LEADING'}
                          ,SpiRbDevDelayInact     => {content => 220}
                          ,SpiRbDevDelayLead      => {content => 50}
                          ,SpiRbDevDelayTrail     => {content => 150}
                         );

        push(@pushSpiDev_a, \%pushDev_h);

        # for each sequence
        foreach my $currSeq_s (sort keys %SpiSeq_h)
        {
          #Job list for Sequence
          my @currJobSeq_a    = ();
          my $seqDataLength_s = 0;
          my $cpyCurrJob_s    = undef;

          # go to job list (do not sort this array!)
          foreach my $currJob_s (@{$SpiSeq_h{$currSeq_s}{'Jobs'}})
          {
            #channel list for Job
            my @currJobCha_a = ();
            #channel index for Job
            my $chaIdx_s = 0;

            # go to channel list
            if(ref($currJob_s) eq 'HASH')
            {
              my $cpyCurrCha_s = undef;

              # build push array for each channel defined (do not sort this array!)
              foreach my $currCha_s (@{$currJob_s->{'Channels'}})
              {
                if(ref($currCha_s) eq 'HASH')
                {
                  if(defined ($cpyCurrCha_s))
                  {
                    if(!(defined ($SpiChannels_h{"${namePbVariant_s}_${dev_s}_${cpyCurrCha_s}"})))
                    {
                      # build channel list
                      my %pushCha_h = ( SpiChannel__KEY         => {content => "rba_IoExtCj135_${dev_s}_".$cpyCurrCha_s}
                                       ,SpiChannelType          => {content => 'EB'}
                                       ,SpiDataWidth            => {content => 16}
                                       ,SpiDefaultData          => {content => 0xffff}
                                       ,SpiEbMaxLength          => {content => ($currCha_s->{'Length'} + 0)} # + 0 is used to make sure this is a number not a string
                                       ,SpiRbAr41DataBufferType => {content => 1}
                                       ,SpiTransferStart        => {content => 'MSB'}
                                      );

                      push (@pushSpiCha_a, \%pushCha_h);

                      # remember channel is defined
                      $SpiChannels_h{"${namePbVariant_s}_${dev_s}_${cpyCurrCha_s}"} = { "Cha"      => $cpyCurrCha_s
                                                                                       ,"ChLength" => $currCha_s->{'Length'}
                                                                                       ,"Seq"      => $currSeq_s
                                                                                       ,"Target"   => $SpiSeq_h{$currSeq_s}{'Target'}
                                                                                      };
                      $SpiTargets_h{$SpiSeq_h{$currSeq_s}{'Target'}} = $currSeq_s;
                    }

                    # add length of channel to sequence length
                    $seqDataLength_s += $currCha_s->{'Length'};

                    # build channel list for actual job
                    my %pushChaJob_h = ( SpiChannelList__KEY   => {content => "rba_IoExtCj135_${dev_s}_ChList".$cpyCurrCha_s}
                                        ,SpiChannelIndex       => {content => $chaIdx_s}
                                        ,SpiChannelAssignment  => {content => $AssignStr_s.$dev_s."_".$cpyCurrCha_s}
                                       );
                    push (@currJobCha_a, \%pushChaJob_h);

                    #increment channel index
                    $chaIdx_s ++;
                    # clear copy of channel name
                    $cpyCurrCha_s = undef;
                  }
                }
                else
                {
                  # create a copy of channel name
                  $cpyCurrCha_s = $currCha_s;
                }
              }

              if(defined $cpyCurrJob_s)
              {
                if(!(defined ($SpiJobs_h{"${namePbVariant_s}_${dev_s}_${cpyCurrJob_s}"})))
                {
                  # build job list
                  my %pushJob_h = ( SpiJob__KEY           => {content => "rba_IoExtCj135_${dev_s}_".$cpyCurrJob_s}
                                   ,SpiJobEndNotification => {content => 'NULL_PTR'}
                                   ,SpiJobPriority        => {content => 0}
                                   ,SpiRbJobTrsmMod       => {content => 'SINGLE'}
                                   ,SpiDeviceAssignment   => {content => $AssignStr_s.$dev_s}
                                   ,SpiChannelList        => [ @currJobCha_a ]
                                  );
                  push (@pushSpiJob_a, \%pushJob_h);

                  # remember job is defined
                  $SpiJobs_h{"${namePbVariant_s}_${dev_s}_${cpyCurrJob_s}"} = $cpyCurrJob_s;
                }

                # build job list for actual sequence
                my %pushJobSeq_h = ( content => $AssignStr_s.$dev_s."_".$cpyCurrJob_s );
                push (@currJobSeq_a, \%pushJobSeq_h);

                # clear copy of job name
                $cpyCurrJob_s = undef;
              }
            }
            else
            {
              # create a copy of Job name
              $cpyCurrJob_s = $currJob_s;
            }
          }
          # build sequence list
          my %pushDataSeq_h = ( SpiSequence__KEY         => {content => "rba_IoExtCj135_${dev_s}_".$currSeq_s}
                               ,SpiInterruptibleSequence => {content => 'true'}
                               ,SpiSeqEndNotification    => {content => 'NULL_PTR'}
                               ,SpiJobAssignment         => [ @currJobSeq_a ]
                              );
          push (@pushSpiSeq_a, \%pushDataSeq_h);

          $SpiSequences_h{$currSeq_s} = $seqDataLength_s;
        }
      }

      # save push configuration for actual post build dataset
      $SpiCfgData_h{"Pus2Spi_${namePbVariant_s}"} = { SpiDriver__KEY    => {content => 'SpiDriver'.$namePbVariant_s}
                                                     ,FileRef           => 'rba_IoExtCj135_Spi.pm'
                                                     ,SpiSequence       => [ @pushSpiSeq_a ]
                                                     ,SpiJob            => [ @pushSpiJob_a ]
                                                     ,SpiChannel        => [ @pushSpiCha_a ]
                                                     ,SpiExternalDevice => [ @pushSpiDev_a ]
                                                    };
    }
  }

  $SpiCfgData_h{"SpiSequences"} = \%SpiSequences_h;
  $SpiCfgData_h{"SpiTargets"}   = \%SpiTargets_h;
  $SpiCfgData_h{"SpiChannels"}  = \%SpiChannels_h;

  return(\%SpiCfgData_h);
}

#######################################################################################################################
# Forward2Spi: Pushes configuration data to SPI
#
# Parameters:
# $_[0]: Reference to the signal configuration hash [IN]
#
#######################################################################################################################
sub Forward2Spi
{
  my $ecuc_ph = $_[0];

  my $SpiCfgData_ph = ProcessSpiData($ecuc_ph);

  # for each post build dataset
  foreach my $currentSet_s (@{$ecuc_ph->{rba_IoExtCj135_ConfigSet}})
  {
    # get the post build dataset name
    my $namePbVariant_s = GetPostBuildConfigSetID( "rba_IoExtCj135_Forward2Spi"
                                                  ,$currentSet_s->{rba_IoExtCj135_ConfigSet__KEY}{content}
                                                 );
    if (defined $currentSet_s->{rba_IoExtCj135_HtrCtrl}{rba_IoExtCj135_HtrPwrStage})
    {
      # push configuration for actual post build dataset
      conf_process::Push(  "rba_IoExtCj135",
                          ["Spi"],
                          { Spi__KEY  => { content => "Spi" },
                            SpiDriver => $SpiCfgData_ph->{"Pus2Spi_${namePbVariant_s}"},
                          },
                          "/AUTOSAR_Spi/EcucModuleDefs"
                        );
    }
  }
}

#######################################################################################################################
# BuildSpiSeq: Builds the SPI sequences
#
# Parameters:
# $_[0]: Maximum number of devices (over all PB data)
# $_[1]: Processed SPI configuration data
#
#######################################################################################################################
sub BuildSpiSeq
{
  my $maxNumDev_s       = $_[0];
  my $SpiCfgData_ph     = $_[1];
  my %returnValue_h     = ();
  my %writtenCha_h      = ();
  my %openBraces_h      = ();
  my $cFileTargetSeq_s  = "";
  my $cFileTargetCas_s  = "";
  my $initRamBankFunc_s = "";
  my @txTxtF_a          = (); # text format strings dependent on channel is constant or not

  for (my $cntNumDev_s = 0;$cntNumDev_s < $maxNumDev_s; $cntNumDev_s ++)
  {
    ###################################################################################################################
    # build header for SPI INIT function calls
    ###################################################################################################################
    if(!defined($returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"}))
    {
      $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"}  = StrForm("SPI Init function calls\n","cb113,0");

      $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"} .= "FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Spi_Ini".
                                                              "(uint32 idxDev_u32)\n{\n";
      $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"} .= tab(1,"switch(idxDev_u32)\n").tab(1,"{\n");
      $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"} .= tab(2,"case (uint32)${cntNumDev_s}:\n").tab(2,"{\n");
    }
    else
    {
      $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"} .= tab(2,"}\n").tab(2,"break;\n\n");
      $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"} .= tab(2,"case (uint32)${cntNumDev_s}:\n").tab(2,"{\n");
    }

    $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"} .= tab(3,"rba_IoExtCj135_Dev${cntNumDev_s}_Spi_Ini();\n");

    ###################################################################################################################
    # build header for SPI INIT functions
    ###################################################################################################################
    if(!defined($returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"}))
    {
      $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"} = StrForm("SPI Init function\n","cb113,0");
    }

    $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"} .= "FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Dev${cntNumDev_s}".
                                                       "_Spi_Ini(void)\n";
    $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"} .= "{\n".tab(1,"Std_ReturnType   valUnused_uo = E_OK;\n\n");

    ###################################################################################################################
    # build header for RAM bank SPI INIT function calls
    ###################################################################################################################
    if(!defined($returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"}))
    {
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"}  = StrForm( "SPI Ram Bank Init function calls\n"
                                                                         ,"cb113,0");

      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= "FUNC(void, RBA_IOEXTCJ135_CODE)".
                                                                 " rba_IoExtCj135_Set_RamBank(uint32 ";
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= "idxDev_u32, uint8 actBuf_u8)\n{\n";
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(1,"switch(idxDev_u32)\n").tab(1,"{\n");
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(2,"case (uint32)${cntNumDev_s}:\n").tab(2,"{\n");
    }
    else
    {
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(2,"}\n").tab(2,"break;\n\n");
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(2,"case (uint32)${cntNumDev_s}:\n").tab(2,"{\n");
    }

    $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(3,"rba_IoExtCj135_Dev${cntNumDev_s}_Set_RamBank");
    $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= "(actBuf_u8);\n";

    ###################################################################################################################
    # build header for RAM bank SPI INIT functions
    ###################################################################################################################
    if(!defined($returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"}))
    {
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} = StrForm("SPI Ram Bank switch function\n","cb113,0");
    }

    $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} .= "FUNC(void, RBA_IOEXTCJ135_CODE) ".
                                                          "rba_IoExtCj135_Dev${cntNumDev_s}";
    $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} .= "_Set_RamBank(uint8 actBuf_u8)\n";
    $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} .= "{\n".tab(1,"Std_ReturnType valUnused_uo = E_OK;\n\n");

    ###################################################################################################################
    #
    # Continue with building SPI dependent data
    #
    ###################################################################################################################

    $initRamBankFunc_s = tab(1,"(void)valUnused_uo; /* Avoid unused variable warning */\n");

    # for each channel defined in channel hash
    foreach my $currCha_s (sort keys %{$SpiCfgData_ph->{"SpiChannels"}})
    {
      my $currName_s = substr($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Cha'},0,-4);

      # check if channel has been written already
      if(!(defined($writtenCha_h{"${currName_s}_Dev${cntNumDev_s}"})))
      {
        # mark channel as written
        $writtenCha_h{"${currName_s}_Dev${cntNumDev_s}"} = "";

        # get replacement targets from hash
        $cFileTargetSeq_s  = "RBA_IOEXTCJ135_SPI_".uc($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'});
        $cFileTargetCas_s  = $cFileTargetSeq_s."_CAS";
        $cFileTargetSeq_s .= "_SEQS";

        # build channel name
        my $chaName_s = "rba_IoExtCj135_Dev${cntNumDev_s}_${currName_s}";
        # build sequence name
        my $seqName_s = "rba_IoExtCj135_Dev${cntNumDev_s}_".$SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Seq'};

        # build declaration description
        $returnValue_h{$cFileTargetSeq_s} .= StrForm(pack("A79","Declaration for the SPI Channel".
                                                           " ${currName_s}")."[Device ${cntNumDev_s}]\n","cb113,0");
        # declaration of TX channel
        # get type information -> if data is constant means no variant data to be send then the
        # transmit buffer can be located in ROM else transmit buffer needs to be located to RAM
        if($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'} =~ "Reg")
        {
          # build format information to be written in generated C-File
          @txTxtF_a = ( "A43","RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(","au16","RegCh","[0]");
        }
        elsif($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'} =~ "Ram")
        {
          # build format information to be written in generated C-File
          @txTxtF_a = ( "A43","RBA_MEMLAY_USE_RAM_DMA_CONST(const ","cau16","RamCh","");
        }
        else
        {
          # build format information to be written in generated C-File
          @txTxtF_a = ( "A43","RBA_MEMLAY_USE_RAM_DMA_CONST(const ","cau16","RomCh","[0]");
        }

        # declaration of TX buffer
        $returnValue_h{$cFileTargetSeq_s} .= pack($txTxtF_a[0],$txTxtF_a[1]."uint16,");
        $returnValue_h{$cFileTargetSeq_s} .= "rba_IoExtCj135_Dev${cntNumDev_s}_${currName_s}_Tx_".$txTxtF_a[2];
        $returnValue_h{$cFileTargetSeq_s} .= "[RBA_IOEXTCJ135_".uc($currName_s)."_LEN]) =\n";
        $returnValue_h{$cFileTargetSeq_s} .= "{\n".tab(1,"RBA_IOEXTCJ135_".uc($currName_s)."_CHA\n};\n\n");

        if($currName_s !~ "RdRam")
        {
          # declaration of RX buffer
          $returnValue_h{$cFileTargetSeq_s} .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, ".
                                                "${chaName_s}_Rx_au16"."[RBA_IOEXTCJ135_".
                                                uc($currName_s)."_LEN]);\n\n";
        }

        # check if this hash element ($cFileTargetCas_s) exists.
        # If not, then generate the header for the SPI access array
        if(!defined($returnValue_h{$cFileTargetCas_s}))
        {
          $returnValue_h{$cFileTargetCas_s} = StrForm("Generated access pointer list for ".
                                                       "$SpiCfgData_ph->{SpiChannels}{$currCha_s}{'Target'}".
                                                       "_Channel\n","cb113,0");
          # build header of array
          $returnValue_h{$cFileTargetCas_s} .= "CONST(rba_IoExtCj135_".$txTxtF_a[3]."_ctst, RBA_IOEXTCJ135_CONST) ";
          $returnValue_h{$cFileTargetCas_s} .= "rba_IoExtCj135_".$SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'};
          $returnValue_h{$cFileTargetCas_s} .= "Ch_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_";

          if(uc($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'}) !~ "REG")
          {
            $returnValue_h{$cFileTargetCas_s} .= uc($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'})."_CHS_E]=\n";
          }
          else
          {
            $returnValue_h{$cFileTargetCas_s} .= uc($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'})."_CHS]=\n";
          }

          $returnValue_h{$cFileTargetCas_s} .= "{\n".tab(1,"{ /* DEV${cntNumDev_s} */ \n");
          $openBraces_h{$cFileTargetCas_s}   = "DEV".($cntNumDev_s + 1);
        }

        # generate SPI access array
        $returnValue_h{$cFileTargetCas_s} .= " " x8 ."{\n".pack("A70"," " x12 ."RBA_IOEXTCJ135_SEQ_BIT_".
                                              substr(uc($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Seq'}),0,-4).",").
                                              "/* sequence request bit pos */\n";

        if($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'} =~ "Ram")
        {
          $returnValue_h{$cFileTargetCas_s} .=  pack("A70"," " x12 ."&${chaName_s}_Tx_".$txTxtF_a[2]."[0]").
                                                 "/* TX-ROM data pointer      */\n".
                                                 tab(2,"}");

          $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} .= tab(1,"/* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */\n").
                                                               tab(1,"valUnused_uo = Spi_RbSetupEB (\n").
                                                               tab(8,"   SpiConf_SpiChannel_rba_IoExtCj135_Dev${cntNumDev_s}_".$SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Cha'}.",\n").
                                                               tab(8,"   (const Spi_DataBufferType *)&${chaName_s}_Tx_".$txTxtF_a[2]."[0],\n").
                                                               tab(8,"   (Spi_DataBufferType *)&${chaName_s}_Rx_au16".$txTxtF_a[4].",\n").
                                                               tab(8,"   RBA_IOEXTCJ135_".uc($currName_s)."_LEN\n").
                                                               tab(8," );\n");
        }
        else
        {
          #add RX/TX data pointer to structure (what is different for Ram Channels)
          $returnValue_h{$cFileTargetCas_s} .=  pack("A70"," " x12 ."&${chaName_s}_Tx_".$txTxtF_a[2]."[0],").
                                                 "/* TX-ROM data pointer      */\n".
                                                 pack("A70"," " x12 ."&${chaName_s}_Rx_au16".$txTxtF_a[4]).
                                                 "/* RX data pointer          */\n".
                                                 tab(2,"}");
          # generate INIT function
          $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"} .= tab(1,"/* MR12 RULE 11.3 VIOLATION: Casting the SPI buffer pointers is required per design. */\n").
                                                            tab(1,"valUnused_uo = Spi_RbSetupEB (\n").
                                                            tab(8,"   SpiConf_SpiChannel_rba_IoExtCj135_Dev${cntNumDev_s}_".$SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Cha'}.",\n").
                                                            tab(8,"   (const Spi_DataBufferType *)&${chaName_s}_Tx_".$txTxtF_a[2]."[0],\n").
                                                            tab(8,"   (Spi_DataBufferType *)&${chaName_s}_Rx_au16".$txTxtF_a[4].",\n").
                                                            tab(8,"   RBA_IOEXTCJ135_".uc($currName_s)."_LEN\n").
                                                            tab(8," );\n");
        }

        # check for last element in %SpiCfgData_ph->{"SpiChannels"}
        if ($currCha_s eq (( sort keys %{$SpiCfgData_ph->{"SpiChannels"}} )[-1]))
        {
          $returnValue_h{$cFileTargetCas_s} .= "\n";
        }
        else
        {
          $returnValue_h{$cFileTargetCas_s} .= ",\n";
        }
      }
    }

    # RX buffer for RdRam access only
    # to have a single receive buffer for RAM access build this buffer with length of SPI sequence (not with channel length)
    if(!defined($returnValue_h{"RBA_IOEXTCJ135_SPI_RX_RAM"}))
    {
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RX_RAM"}  = StrForm(pack("A79","**** Declaration for the SPI Sequence buffer".
                                                                   " for Ram Access")." [Device ${cntNumDev_s}]\n"
                                                                  ,"cb113,0");
      # build header of array
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RX_RAM"} .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(rba_IoExtCj135_RamBnk_MeasVal_tun,".
                                                      " rba_IoExtCj135_RamBnk_cas[RBA_IOEXTCJ135_MAX_NUM_DEV]".
                                                      "[RBA_IOEXTCJ135_NUMBUF]);\n";
    }

    # generate SPI Sequence list
    foreach my $currSeq_s (sort keys %{$SpiCfgData_ph->{"SpiSequences"}})
    {
      my $currTarget_s = $SpiSeq_h{$currSeq_s}{'Target'};

      # set replacement target for h-file
      $cFileTargetSeq_s = "RBA_IOEXTCJ135_SPI_".uc($currTarget_s)."_SEQ_CAS";

      if(!defined($returnValue_h{$cFileTargetSeq_s}))
      {
        $returnValue_h{$cFileTargetSeq_s}  = StrForm("Generated access list for ${currTarget_s}".
                                                      "_Channel SPI Sequences\n","cb113,0");

        $returnValue_h{$cFileTargetSeq_s} .= "CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) ".
                                              "rba_IoExtCj135_${currTarget_s}Seq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV]".
                                              "[RBA_IOEXTCJ135_NUM_".uc($currTarget_s)."_SEQS_E]".
                                              "=\n{\n".tab(1,"{ /* DEV${cntNumDev_s} */\n");
        $openBraces_h{$cFileTargetSeq_s}   = "DEV".($cntNumDev_s + 1);
      }

      $returnValue_h{$cFileTargetSeq_s} .= " " x8 ."{\n".
                                          pack("A70",tab(3,"RBA_IOEXTCJ135_SEQ_BIT_".substr(uc($currSeq_s),0,-4).",")).
                                               "/* sequence request bit pos */\n".
                                          pack("A69",tab(3,"SpiConf_SpiSequence_rba_IoExtCj135_Dev".
                                               "${cntNumDev_s}_${currSeq_s}")).
                                          pack("A33"," /* ".substr($currSeq_s,0,-4)." SPI Sequence")."*/\n".tab(2,"},\n");
    }

    # close braces
    if($cntNumDev_s < $maxNumDev_s - 1)
    {
      handleBraces(\%openBraces_h,\%returnValue_h,2,'C');
    }
    else
    {
      handleBraces(\%openBraces_h,\%returnValue_h,2);
    }

    # close INIT functions
    $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"}    .= "\n".$initRamBankFunc_s;
    $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"}    .= "}\n\n";

    $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} .= tab(1,"(void)valUnused_uo; /* Avoid unused variable warning */\n");
    $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} .= "}\n\n";
  }

  $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"}    .= tab(2,"}\n").tab(2,"break;\n\n").tab(2,"default:\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"}    .= tab(2,"{\n").tab(3,"/* set DET error */\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"}    .= tab(3,"RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_INI\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"}    .= tab(10,"   ,RBA_IOEXTCJ135_E_DEFAULT_PATH_INI\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"}    .= tab(10,"   ,(uint8)idxDev_u32\n").tab(10,"  )\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC_CALL"}    .= tab(2,"}\n").tab(2,"break;\n").tab(1,"}\n")."}\n";
  $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(2,"}\n").tab(2,"break;\n\n").tab(2,"default:\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(2,"{\n").tab(3,"/* set DET error */\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(3,"RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_RAMBNK\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(10,"   ,RBA_IOEXTCJ135_E_DEFAULT_PATH_SET_RAMBANK\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(10,"   ,(uint8)idxDev_u32\n").tab(10,"  )\n");
  $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC_CALL"} .= tab(2,"}\n").tab(2,"break;\n").tab(1,"}\n")."}\n";

  return(%returnValue_h);
}

#######################################################################################################################
# BuildSpiExternalDeclaration: Builds the SPI external declarations
#
# Parameters:
# $_[0]: Maximum number of Devices
# $_[1]: Processed SPI configuration data
#
#######################################################################################################################
sub BuildSpiExternalDeclaration
{
  my $maxNumDev_s      = $_[0];
  my $SpiCfgData_ph    = $_[1];

  my %returnValue_h    = ();
  my %writtenCha_h     = ();
  my %openBraces_h     = ();
  my $hFileTargetSeq_s = "";
  my $numPreEnum_s     = "  RBA_IOEXTCJ135_NUM_REG_SEQS_E";
  my $numSeq_s         = 0;
  my $numRegCha_s      = 0;
  my @txTxtF_a         = ();  # text format strings dependent on channel is constant or not

  for (my $cntNumDev_s = 0;$cntNumDev_s < $maxNumDev_s; $cntNumDev_s ++)
  {
    if(!defined($returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"}))
    {
      $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"} = StrForm( "External declaration for the SPI Init function\n"
                                                                ,"cb113,0"
                                                               );

      $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"} .= "extern FUNC(void, RBA_IOEXTCJ135_CODE) ".
                                                         "rba_IoExtCj135_Spi_Ini(uint32 idxDev_u32);\n\n"
    }

    $returnValue_h{"RBA_IOEXTCJ135_SPI_INIT_FUNC"} .= "extern FUNC(void, RBA_IOEXTCJ135_CODE) ".
                                                       "rba_IoExtCj135_Dev${cntNumDev_s}_Spi_Ini(void);\n";

    if(!defined($returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"}))
    {
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} = StrForm( "External declaration for the SPI Ram Bank ".
                                                                    "switch function\n"
                                                                   ,"cb113
                                                                   ,0"
                                                                  );

      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} .= "extern FUNC(void, RBA_IOEXTCJ135_CODE) ".
                                                            " " x10 ."rba_IoExtCj135_Set_RamBank(uint32 idxDev_u32,".
                                                            " uint8 actBuf_u8);\n\n";
    }

    $returnValue_h{"RBA_IOEXTCJ135_SPI_RAMBANK_FUNC"} .= "extern FUNC(void, RBA_IOEXTCJ135_CODE) ".
                                                          "rba_IoExtCj135_Dev".
                                                          "${cntNumDev_s}_Set_RamBank(uint8 actBuf_u8);\n";

    # value to build offset for read RAM buffer
    my $rdRamOfs_s = undef;

    # for each channel defined in channel hash
    foreach my $currCha_s (sort keys %{$SpiCfgData_ph->{"SpiChannels"}})
    {
      my $currName_s = substr($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Cha'},0,-4);
      # check if channel has been written already
      if(!(defined($writtenCha_h{"${currName_s}_Dev${cntNumDev_s}"})))
      {
        # get replacement targets from hash
        $hFileTargetSeq_s    = "RBA_IOEXTCJ135_SPI_".uc($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'}."_DECLARATION");

        # build channel name
        my $chaName_s = "rba_IoExtCj135_Dev${cntNumDev_s}_${currName_s}";

        # mark channel as written
        $writtenCha_h{"${currName_s}_Dev${cntNumDev_s}"} = "";

        # get type information (check if constant data) else read target information
        if($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'} =~ "Reg")
        {
          # build format information to be written in generated H-File
          @txTxtF_a = ( "RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern "
                                                            ,"rba_IoExtCj135_RegCh_ctst"
                                                            ,"${chaName_s}_Tx_au16"
                                                            ,34);
        }
        elsif($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'} =~ "Ram")
        {
          # build format information to be written in generated H-File
          @txTxtF_a = ( "RBA_MEMLAY_USE_RAM_DMA_CONST( extern const "
                                                      ,"rba_IoExtCj135_RamCh_ctst"
                                                      ,"${chaName_s}_Tx_cau16"
                                                      ,28);
        }
        else
        {
          # build format information to be written in generated H-File
          @txTxtF_a = ( "RBA_MEMLAY_USE_RAM_DMA_CONST( extern const "
                                                      ,"rba_IoExtCj135_RomCh_ctst"
                                                      ,"${chaName_s}_Tx_cau16"
                                                      ,28);
        }

        # build external declaration (description header text)
        $returnValue_h{$hFileTargetSeq_s} .= StrForm(pack("A79","External declaration for the SPI Sequence".
                                                           " ${currName_s}")."[Device ${cntNumDev_s}]\n","cb113,0");
        # do this only once at device 0
        if($cntNumDev_s == 0)
        {
          # define for length of channel data
          $returnValue_h{"RBA_IOEXTCJ135_GENERAL_DEFINES"} .= AddDefine( uc("_${currName_s}")."_LEN"
                                                                         ,$SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'ChLength'}
                                                                         ,48);
        }

        # declaration of TX buffer
        $returnValue_h{$hFileTargetSeq_s} .= $txTxtF_a[0]."uint16,\n".pack("A${txTxtF_a[3]}"," ")."  ".
                                              $txTxtF_a[2]."[RBA_IOEXTCJ135_".uc($currName_s)."_LEN]\n".
                                              pack("A${txTxtF_a[3]}"," ").");\n\n";

        # special case RdRam (sequence) buffer size:
        # is the size of the whole sequence therefore this is handled separated from this
        if($currName_s !~ "RdRam")
        {
          # declaration of RX buffer
          $returnValue_h{$hFileTargetSeq_s} .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern ".
                                                "uint16,\n".pack("A31"," ")."${chaName_s}_Rx_au16".
                                                "[RBA_IOEXTCJ135_".uc($currName_s)."_LEN]\n".
                                                pack("A29"," ").");\n\n";
        }
        else
        {
          if(!defined($rdRamOfs_s))
          {
            # declaration of #define for RX buffer
            $returnValue_h{$hFileTargetSeq_s} .= "\n".pack("A43","#define ${chaName_s}_Rx_au16 ").
                                                  "rba_IoExtCj135_RamBnk_cas[${cntNumDev_s}][actBuf_u8].rx_au16[0]\n\n";

            # store #define from actual Ram channel to use the defined length in next job
            $rdRamOfs_s = "RBA_IOEXTCJ135_".uc($currName_s)."_LEN";
          }
          else
          {
            # declaration of #define for RX buffer
            $returnValue_h{$hFileTargetSeq_s} .= "\n".pack("A43","#define ${chaName_s}_Rx_au16 ").
                                                  "rba_IoExtCj135_RamBnk_cas[${cntNumDev_s}][actBuf_u8].rx_au16".
                                                  "[${rdRamOfs_s}]\n\n";

            # store #define from actual Ram channel to use the defined length in next job
            $rdRamOfs_s .= " \\\n ".tab(22,"+ RBA_IOEXTCJ135_".uc($currName_s)."_LEN");
          }
        }

        # build typedef enumeration structures
        # do this only once at device 0
        if($cntNumDev_s == 0)
        {
          # set replacement target for h-file
          $hFileTargetSeq_s = "RBA_IOEXTCJ135_SPI_".uc($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'})."_ENUM";

          # build defines for DSP mirror (Register values only)
          if(uc($SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'}) =~ "REG")
          {
            #count registers
            $numRegCha_s ++;

            if(!defined($returnValue_h{"RBA_IOEXTCJ135_DSP_MIRROR_UNION"}))
            {
              # header of union
              $returnValue_h{"RBA_IOEXTCJ135_DSP_MIRROR_UNION"}  = StrForm( "Defines for DSP_MIRROR structure\n"
                                                                            ,"cb113
                                                                            ,0");

              $returnValue_h{"RBA_IOEXTCJ135_DSP_MIRROR_UNION"} .= pack("A39","#define RBA_IOEXTCJ135_DSP_MIRROR");
            }

            $returnValue_h{"RBA_IOEXTCJ135_DSP_MIRROR_UNION"} .= "\\\n".pack("A39",tab( 2,"uint16 ".lc($currName_s)."_u16;"));

            if(!defined($returnValue_h{$hFileTargetSeq_s}))
            {
              # build description header text
              $returnValue_h{$hFileTargetSeq_s} = StrForm("Define of SPI ".$SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'}.
                                                           " Channels\nThis is used in rba_IoExtCj135.h in".
                                                           " enumerator rba_IoExtCj135_RegVal_ten\n","cb113,0");

              $returnValue_h{$hFileTargetSeq_s} .= pack("A46","#define RBA_IOEXTCJ135_REG_CHS").
                                                    pack("A52","/* Defines for Register access")."*/\\\n";
            }

            $returnValue_h{$hFileTargetSeq_s} .= pack("A46",tab(2,"RBA_IOEXTCJ135_CH_".uc($currName_s)."_E,")).
                                                  pack("A6","/* ".($numRegCha_s -1)).
                                                  pack("A46",$currName_s." SPI Channel")."*/\\\n";
          }
          else
          {
            if(!defined($returnValue_h{$hFileTargetSeq_s}))
            {
              # build description header text
              $returnValue_h{$hFileTargetSeq_s} = StrForm("Declaration of SPI ".$SpiCfgData_ph->{"SpiChannels"}{$currCha_s}{'Target'}.
                                                           " Channels\n","cb113,0");
              $returnValue_h{$hFileTargetSeq_s} .= "typedef enum\n{\n";
            }

            $returnValue_h{$hFileTargetSeq_s} .= pack("A46",tab(1,"RBA_IOEXTCJ135_CH_".uc($currName_s)."_E,")).
                                                  pack("A52","/* ".$currName_s." SPI Channel")."*/\n";
          }
        }
      }
    }

    # do this only once at device 0
    if($cntNumDev_s == 0)
    {
      # RX buffer for RdRam access only
      # to have a single receive buffer for RAM access build this buffer with length of SPI sequence
      # (not with channel length)
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAM_DECLARATION"} .= StrForm(pack("A79","**** Declaration for the SPI".
                                                                                  " Sequence buffer length".
                                                                                  " for Ram Access").
                                                                                  "[Device ${cntNumDev_s}]\n","cb113,0");
      # define for length of channel data
      $returnValue_h{"RBA_IOEXTCJ135_GENERAL_DEFINES"} .= AddDefine("_SEQ_RDRAM_LEN", $SpiCfgData_ph->{"SpiSequences"}{"RdRam_Seq"}, 48);

      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAM_DECLARATION"} .= StrForm( "Variables for measurement values of CJ135\n".
                                                                        "The ".$SpiCfgData_ph->{"SpiSequences"}{"RdRam_Seq"}." words of".
                                                                        " measurement values read are stored here.\n"
                                                                       ,"cb113,0");
      # declaration of RX buffer
      $returnValue_h{"RBA_IOEXTCJ135_SPI_RAM_DECLARATION"} .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern rba_IoExtCj135_".
                                                               "RamBnk_MeasVal_tun,\n".
                                                                pack("A31"," ")."rba_IoExtCj135_RamBnk_cas".
                                                                                "[RBA_IOEXTCJ135_MAX_NUM_DEV]".
                                                                                "[RBA_IOEXTCJ135_NUMBUF]);\n\n";
    }
  }

  # close type def enumeration structures and generate type def structures
  foreach my $currTarget_s (sort keys %{$SpiCfgData_ph->{"SpiTargets"}})
  {
    # set replacement target for h-file
    $hFileTargetSeq_s = "RBA_IOEXTCJ135_SPI_".uc($currTarget_s)."_ENUM";

    if($currTarget_s =~ "Reg") # add act mode register as a channel (not transmitted by SPI)
    {
      $returnValue_h{$hFileTargetSeq_s} .= pack("A46",tab(2,"RBA_IOEXTCJ135_REG_ACTMODE_E")).
                                           pack("A6","/* ".($numRegCha_s)).
                                           pack("A46","ACTMODE Register")."*/\n";
    }
    else
    {
      $returnValue_h{$hFileTargetSeq_s} .= tab(1,"RBA_IOEXTCJ135_NUM_".uc($currTarget_s)."_CHS_E\n");
      $returnValue_h{$hFileTargetSeq_s} .= "} rba_IoExtCj135_Spi".$currTarget_s."_Channels_ten;\n";
    }

    # set replacement target for h-file
    $hFileTargetSeq_s = "RBA_IOEXTCJ135_SPI_PROTOTYPE";

    # generate prototype for SPI Sequence list

    $returnValue_h{$hFileTargetSeq_s} .= "extern CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) ".
                                          "rba_IoExtCj135_${currTarget_s}Seq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV]".
                                          "[RBA_IOEXTCJ135_NUM_".uc($currTarget_s)."_SEQS_E];\n";

    if($currTarget_s =~ "Reg")
    {
      # generate prototype for SPI channel pointer list
      $returnValue_h{$hFileTargetSeq_s} .= "extern CONST(rba_IoExtCj135_RegCh_ctst, RBA_IOEXTCJ135_CONST)";
    }
    elsif($currTarget_s =~ "Ram")
    {
      # generate prototype for SPI channel pointer list
      $returnValue_h{$hFileTargetSeq_s} .= "extern CONST(rba_IoExtCj135_RamCh_ctst, RBA_IOEXTCJ135_CONST)";
    }
    else
    {
      # generate prototype for SPI channel pointer list
      $returnValue_h{$hFileTargetSeq_s} .= "extern CONST(rba_IoExtCj135_RomCh_ctst, RBA_IOEXTCJ135_CONST)";
    }

    if(uc($currTarget_s) !~ "REG")
    {
      $returnValue_h{$hFileTargetSeq_s} .= "  rba_IoExtCj135_${currTarget_s}Ch_cas[RBA_IOEXTCJ135_MAX_NUM_DEV]".
                                            "[RBA_IOEXTCJ135_NUM_".uc($currTarget_s)."_CHS_E];\n";
    }
    else
    {
      $returnValue_h{$hFileTargetSeq_s} .= "  rba_IoExtCj135_${currTarget_s}Ch_cas[RBA_IOEXTCJ135_MAX_NUM_DEV]".
                                            "[RBA_IOEXTCJ135_NUM_".uc($currTarget_s)."_CHS];\n";
    }

    foreach my $seq_s (sort keys %{$SpiCfgData_ph->{"SpiSequences"}})
    {
      if(!defined($returnValue_h{"RBA_IOEXTCJ135_SPI_REGSEQ_DEFINE"}))
      {
        $returnValue_h{"RBA_IOEXTCJ135_SPI_REGSEQ_DEFINE"}  = StrForm( "Defines for the SPI Sequences bit position\n"
                                                                      ,"cb113
                                                                      ,0");
      }

      if($currTarget_s eq $SpiSeq_h{$seq_s}{'Target'})
      {

        if($currTarget_s eq "Reg")
        {
          $returnValue_h{"RBA_IOEXTCJ135_SPI_REGSEQ_DEFINE"} .= pack("A117","/* ".substr($seq_s,0,-4)." SPI Sequence")."*/\n";
          $returnValue_h{"RBA_IOEXTCJ135_SPI_REGSEQ_DEFINE"} .= AddDefine( "_SEQ_BIT_".substr(uc($seq_s),0,-4)
                                                                          ,"((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_".substr(uc($seq_s),0,-4)."_E)))"
                                                                          ,45);
        }
        else
        {
          $returnValue_h{"RBA_IOEXTCJ135_SPI_OTHERSEQ_DEFINE"} .= pack("A117","/* ".substr($seq_s,0,-4)." SPI Sequence")."*/\n";
          $returnValue_h{"RBA_IOEXTCJ135_SPI_OTHERSEQ_DEFINE"} .= AddDefine( "_SEQ_BIT_".substr(uc($seq_s),0,-4)
                                                                            ,"((uint32)((uint32)1 << ((uint32)${numPreEnum_s})))"
                                                                            ,45);

          $numPreEnum_s .= "  \\\n".tab(16,"   + (uint32)  RBA_IOEXTCJ135_NUM_".uc($currTarget_s)."_SEQS_E");
        }

        $numSeq_s ++;
      }
    }
  }

  $returnValue_h{"RBA_IOEXTCJ135_GENERAL_DEFINES"} .= "\n".StrForm("Total number of Sequences\n","cb113,0");
  $returnValue_h{"RBA_IOEXTCJ135_GENERAL_DEFINES"} .= AddDefine( "_MAX_NUM_SEQ", $numSeq_s, 48);

  $returnValue_h{"RBA_IOEXTCJ135_GENERAL_DEFINES"} .= "\n".StrForm("Number of Register Channels\n","cb113,0");
  $returnValue_h{"RBA_IOEXTCJ135_GENERAL_DEFINES"} .= AddDefine( "_NUM_REG_CHS", $numRegCha_s, 48);

  # check maximum number of SPI sequences (Bit positions) and exit if data type uint32 would be violated
  if($numSeq_s > 31)
  {
    conf_process::Exit( "\nERROR (RBA_IOEXTCJ135_MAX_NUM_SEQ = ${numSeq_s})\n\n".
                        "Maximum number of SPI Sequences has been exceeded\n".
                        "The maximum number is 31 -> bit position is (1 << Index of Sequence)\n".
                        "so that each bit can fit into uint16 data type \n");
  }

  # generate SPI Sequence list
  foreach my $currSeq_s (sort keys %{$SpiCfgData_ph->{"SpiSequences"}})
  {
    my $target_s = $SpiSeq_h{$currSeq_s}{'Target'};

    # set replacement target for h-file
    $hFileTargetSeq_s = "RBA_IOEXTCJ135_SPI_".uc($target_s)."_SEQ_ENUM";

    if(!defined($returnValue_h{$hFileTargetSeq_s}))
    {
      $returnValue_h{$hFileTargetSeq_s}  = StrForm("Declaration of the SPI Sequence list".
                                                    " for ${target_s} Channels\n","cb113,0");
      $returnValue_h{$hFileTargetSeq_s} .= "typedef enum\n{\n";
      $openBraces_h{$hFileTargetSeq_s}   = $target_s;
    }

    $returnValue_h{$hFileTargetSeq_s} .= pack("A46",tab(1,"RBA_IOEXTCJ135_SEQ_".substr(uc($currSeq_s),0,-4)."_E,")).
                                          pack("A52","/* ".substr($currSeq_s,0,-4)." SPI Sequence")."*/\n";
  }

  # close brackets from SPI access arrays ($hFileTargetSeq_s)
  foreach my $currBrace_s (sort keys %openBraces_h)
  {
    $returnValue_h{$currBrace_s} .= tab(1,"RBA_IOEXTCJ135_NUM_".uc($openBraces_h{$currBrace_s})."_SEQS_E\n").
                                          "} rba_IoExtCj135_Spi".$openBraces_h{$currBrace_s}."_Seq_ten;";
  }

  return(%returnValue_h);
}

#######################################################################################################################
# BuildHeaterValues: Builds the Values used for Heater
#
# Parameters:
# $_[0]: Maximum number of Devices
#
#######################################################################################################################
sub BuildHeaterValues
{
  my $maxNumDev_s   = $_[0];
  my %returnValue_h = ();
  my %openBraces_h  = ();

  # build header for heater config names
  $returnValue_h{"RBA_IOECTCJ135_GTM_HTSIG"} .= StrForm("Gtm Heater signal table for GTM\n","cb113,0");
  $returnValue_h{"RBA_IOECTCJ135_GTM_HTSIG"} .= "CONST(rba_Gtm_SyncPwm_OutId_ten, RBA_IOEXTCJ135_CONST) ";
  $returnValue_h{"RBA_IOECTCJ135_GTM_HTSIG"} .= "rba_IoExtCj135_HtrSig_caen [RBA_IOEXTCJ135_MAX_NUM_DEV]= \n".tab(0,"{\n");

  for (my $cntNumDev_s = 0;$cntNumDev_s < $maxNumDev_s; $cntNumDev_s ++)
  {
    # add name for each device configured
    $returnValue_h{"RBA_IOECTCJ135_GTM_HTSIG"} .= tab(1,"rba_Gtm_SyncPwmOut_rba_IoExtCj135_HtrCtrl".$cntNumDev_s.",\n");
  }
  # set name of tag to be closed (content is void)
  $openBraces_h{"RBA_IOECTCJ135_GTM_HTSIG"} = "";
  # close braces
  handleBraces(\%openBraces_h,\%returnValue_h,1);

  return(%returnValue_h);
}

#######################################################################################################################
# BuildAdcTriggerValues: Builds the Values used for ADC trigger
#
# Parameters:
# $_[0]: Maximum number of Devices
#
#######################################################################################################################
sub BuildAdcTriggerValues
{
  my $maxNumDev_s   = $_[0];
  my $adcTrigCfg_pa = $_[1];
  my $adcTrigCfg_s  = 0;
  my %returnValue_h = ();
  my %openBraces_h  = ();

  # check if ADC trigger is configured
  for (my $cntNumDev_s = 0;$cntNumDev_s < $maxNumDev_s; $cntNumDev_s ++)
  {
    if($adcTrigCfg_pa->[$cntNumDev_s] == 1)
    {
      # show ADC configuration is available
      $adcTrigCfg_s = 1;
      # stop loop
      last;
    }
  }

  if($adcTrigCfg_s == 1)
  {
    # build header for ADC config names
    $returnValue_h{"RBA_IOEXTCJ135_GTM_ADCSIG"} .= StrForm("Gtm Adc Trigger signal table for GTM\n","cb113,0");
    $returnValue_h{"RBA_IOEXTCJ135_GTM_ADCSIG"} .= "CONST(rba_Gtm_SyncPwm_OutId_ten, RBA_IOEXTCJ135_CONST) ";
    $returnValue_h{"RBA_IOEXTCJ135_GTM_ADCSIG"} .= "rba_IoExtCj135_AdcTrigSig_caen [RBA_IOEXTCJ135_MAX_NUM_DEV]= \n".tab(0,"{\n");

    for (my $cntNumDev_s = 0;$cntNumDev_s < $maxNumDev_s; $cntNumDev_s ++)
    {
      if($adcTrigCfg_pa->[$cntNumDev_s] == 1)
      {
        # add name for each device configured
        $returnValue_h{"RBA_IOEXTCJ135_GTM_ADCSIG"} .= tab(1,"rba_Gtm_SyncPwmOut_rba_IoExtCj135_HtrAdcTrig".$cntNumDev_s.",\n");
      }
      else
      {
        $returnValue_h{"RBA_IOEXTCJ135_GTM_ADCSIG"} .= tab(1,"RBA_GTM_NUM_SYNCPWMOUT_E,\n");
      }
    }
    # set name of tag to be closed (content is void)
    $openBraces_h{"RBA_IOEXTCJ135_GTM_ADCSIG"} = "";
    # close braces
    handleBraces(\%openBraces_h,\%returnValue_h,1);
  }
  return(%returnValue_h);
}

#######################################################################################################################
# BuildDisDiagValues: Builds the Values used for Discrete Diagnosis
#
# Parameters:
# $_[0]: Maximum number of Devices
#
#######################################################################################################################
sub BuildDisDiagValues
{
  my $maxNumDev_s   = $_[0];
  my $diagCfg_pa    = $_[1];
  my $diagCfg_s     = 0;
  my %returnValue_h = ();
  my %openBraces_h  = ();

  # check if adc trigger is configured
  for (my $cntNumDev_s = 0;$cntNumDev_s < $maxNumDev_s; $cntNumDev_s ++)
  {
    if($diagCfg_pa->[$cntNumDev_s] == 1)
    {
      # show discrete diagnosis configuration is available
      $diagCfg_s = 1;
      # stop loop
      last;
    }
  }

  if($diagCfg_s == 1)
  {
    # build header for discrete power stage diagnosis call back functions
    $returnValue_h{"RBA_IOEXTCJ135_DISDIAG_CALLBACK"} .= StrForm("discrete power stage diagnosis call back table\n","cb113,0");
    $returnValue_h{"RBA_IOEXTCJ135_DISDIAG_CALLBACK"} .= "CONST(rba_IoExtCj135_DiagCallback_tst, RBA_IOEXTCJ135_CONST) ";
    $returnValue_h{"RBA_IOEXTCJ135_DISDIAG_CALLBACK"} .= "rba_IoExtCj135_DisDiag_CallBack_cauo [RBA_IOEXTCJ135_MAX_NUM_DEV]= \n".tab(0,"{\n");

    # build header for discrete power stage diagnosis ICU DIAG signal
    $returnValue_h{"RBA_IOEXTCJ135_ICU_DISDIAGSIG"} .= StrForm("rba_IoMcuIcu discrete power stage diagnosis signal table\n","cb113,0");
    $returnValue_h{"RBA_IOEXTCJ135_ICU_DISDIAGSIG"} .= "CONST(rba_IoSigIcu_idSignal_tu16, RBA_IOEXTCJ135_CONST) ";
    $returnValue_h{"RBA_IOEXTCJ135_ICU_DISDIAGSIG"} .= "rba_IoExtCj135_DisDiagSig_cauo [RBA_IOEXTCJ135_MAX_NUM_DEV]= \n".tab(0,"{\n");

    # build header for discrete power stage diagnosis DIO DIAG signal in
    $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN"} .= StrForm("Io Mcu Dio discrete power stage diagnosis signal table\n","cb113,0");
    $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN"} .= "CONST(rba_IoSigDio_idSignal_tu16, RBA_IOEXTCJ135_CONST) ";
    $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN"} .= "rba_IoExtCj135_DisDiagSigRdDiagIn_cauo [RBA_IOEXTCJ135_MAX_NUM_DEV]= \n".tab(0,"{\n");

    # build header for discrete power stage diagnosis DIO voltage divider
    $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT"} .= StrForm("Io Mcu Dio discrete power stage diagnosis voltage divider signal table\n","cb113,0");
    $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT"} .= "CONST(rba_IoSigDio_idSignal_tu16, RBA_IOEXTCJ135_CONST) ";
    $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT"} .= "rba_IoExtCj135_DisDiagSigVDivOut_cauo [RBA_IOEXTCJ135_MAX_NUM_DEV]= \n".tab(0,"{\n");

    for (my $cntNumDev_s = 0;$cntNumDev_s < $maxNumDev_s; $cntNumDev_s ++)
    {
      if($diagCfg_pa->[$cntNumDev_s] == 1)
      {
        # add name for each device configured
        $returnValue_h{"RBA_IOEXTCJ135_DISDIAG_CALLBACK"}        .= tab(1,"{&rba_IoExtCj135_DiagCallback_Dev".$cntNumDev_s."},\n");
        $returnValue_h{"RBA_IOEXTCJ135_ICU_DISDIAGSIG"}          .= tab(1,"rba_IoMcuIcuConf_rba_IoMcuIcu_SignalIcu_rba_IoExtCj135_DiagIn".$cntNumDev_s.",\n");
        $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN"}      .= tab(1,"rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtCj135_RdDiagIn".$cntNumDev_s.",\n");
        $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT"} .= tab(1,"rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtCj135_DiagVDivOut".$cntNumDev_s.",\n");
      }
      else
      {
        $returnValue_h{"RBA_IOEXTCJ135_DISDIAG_CALLBACK"}        .= tab(1,"{NULL_PTR},\n");
        $returnValue_h{"RBA_IOEXTCJ135_ICU_DISDIAGSIG"}          .= tab(1,"ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS,\n");
        $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN"}      .= tab(1,"RBA_IOMCUDIO_PORT_PIN_ID_UNKNOWN,\n");
        $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT"} .= tab(1,"RBA_IOMCUDIO_PORT_PIN_ID_UNKNOWN,\n");
      }
    }
    # set name of tag to be closed (content is void)
    $openBraces_h{"RBA_IOEXTCJ135_DISDIAG_CALLBACK"} = "";
    $openBraces_h{"RBA_IOEXTCJ135_ICU_DISDIAGSIG"} = "";
    $openBraces_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN"} = "";
    $openBraces_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT"} = "";
    # close braces
    handleBraces(\%openBraces_h,\%returnValue_h,1);
  }
  return(%returnValue_h);
}

#######################################################################################################################
# BuildHeaterExternal: Builds the external declarations for Heater
#
# Parameters:
# $_[0]: Maximum number of Devices
#
#######################################################################################################################
sub BuildHeaterExternals
{
  my $maxNumDev_s    = $_[0];
  my %returnValue_h  = ();

  # external declaration for table with GTM access names
  $returnValue_h{"RBA_IOECTCJ135_GTM_HTSIG"} .= "extern CONST(rba_Gtm_SyncPwm_OutId_ten, RBA_IOEXTCJ135_CONST) ";
  $returnValue_h{"RBA_IOECTCJ135_GTM_HTSIG"} .= " rba_IoExtCj135_HtrSig_caen [RBA_IOEXTCJ135_MAX_NUM_DEV];";

  return(%returnValue_h);
}

#######################################################################################################################
# BuildAdcCfgExternal: Builds the external declarations for ADC Trigger configuration
#
# Parameters:
# $_[0]: Maximum number of Devices
#
#######################################################################################################################
sub BuildAdcCfgExternals
{
  my $maxNumDev_s    = $_[0];
  my %returnValue_h  = ();

  # external declaration for table with GTM access names
  $returnValue_h{"RBA_IOEXTCJ135_GTM_ADCSIG"} .= "extern CONST(rba_Gtm_SyncPwm_OutId_ten, RBA_IOEXTCJ135_CONST) ";
  $returnValue_h{"RBA_IOEXTCJ135_GTM_ADCSIG"} .= " rba_IoExtCj135_AdcTrigSig_caen [RBA_IOEXTCJ135_MAX_NUM_DEV];";

  return(%returnValue_h);
}

#######################################################################################################################
# BuildDisDiagCfgExternals: Builds the external declarations for Discrete Diagnosis configuration
#
# Parameters:
# $_[0]: Maximum number of Devices
#
#######################################################################################################################
sub BuildDisDiagCfgExternals
{
  my $maxNumDev_s    = $_[0];
  my %returnValue_h  = ();

  # external declaration for table with diagnosis call back function names
  $returnValue_h{"RBA_IOEXTCJ135_DISDIAG_CALLBACK"} .= "extern CONST(rba_IoExtCj135_DiagCallback_tst, RBA_IOEXTCJ135_CONST) ";
  $returnValue_h{"RBA_IOEXTCJ135_DISDIAG_CALLBACK"} .= " rba_IoExtCj135_DisDiag_CallBack_cauo [RBA_IOEXTCJ135_MAX_NUM_DEV];";

  # external declaration for table with ICU Signal names diagnosis input
  $returnValue_h{"RBA_IOEXTCJ135_ICU_DISDIAGSIG"} .= "extern CONST(rba_IoSigIcu_idSignal_tu16, RBA_IOEXTCJ135_CONST) ";
  $returnValue_h{"RBA_IOEXTCJ135_ICU_DISDIAGSIG"} .= " rba_IoExtCj135_DisDiagSig_cauo [RBA_IOEXTCJ135_MAX_NUM_DEV];";

  # external declaration for table with DIO Signal names diagnosis input
  $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN"} .= "extern CONST(rba_IoSigDio_idSignal_tu16, RBA_IOEXTCJ135_CONST) ";
  $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGIN"} .= " rba_IoExtCj135_DisDiagSigRdDiagIn_cauo [RBA_IOEXTCJ135_MAX_NUM_DEV];";

  # external declaration for table with DIO Signal names for voltage divider
  $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT"} .= "extern CONST(rba_IoSigDio_idSignal_tu16, RBA_IOEXTCJ135_CONST) ";
  $returnValue_h{"RBA_IOEXTCJ135_IOMCUDIO_DISDIAGVDIVOUT"} .= " rba_IoExtCj135_DisDiagSigVDivOut_cauo [RBA_IOEXTCJ135_MAX_NUM_DEV];";

  return(%returnValue_h);
}

#######################################################################################################################
# Helper methods
#######################################################################################################################

#######################################################################################################################
# handleBraces: Fit braces for N-Dimensional declarations of arrays
#
# Parameters:
# $_[0]: Hash with open braces contains names of tags to be closed
# $_[1]: Hash with returnValue contains data to be modified
# $_[2]: Number of braces
# $_[3]: Mode 'C' = continue else close
#
#######################################################################################################################
sub handleBraces
{
  my $openBraces_h  = $_[0];
  my $returnValue_h = $_[1];
  my $numBraces_s   = $_[2];
  my $mode_s        = $_[3];
  my $numTab_s      = $numBraces_s - 1;

  if(defined($openBraces_h) and defined($returnValue_h) and defined($numBraces_s))
  {
    foreach my $currBrace_s (sort keys %{$openBraces_h})
    {
      # do format stuff
      if(substr( $returnValue_h->{$currBrace_s}
                ,length($returnValue_h->{$currBrace_s}) - 2
                ,length($returnValue_h->{$currBrace_s}) - 1) =~ ",")
      {
        # remove last comma from member
        $returnValue_h->{$currBrace_s}  = substr( $returnValue_h->{$currBrace_s}
                                                  ,0
                                                  ,length($returnValue_h->{$currBrace_s}) - 2)."\n";
      }

      my $modeChk_s = 0;

      if(defined($mode_s))
      {
        if(uc($mode_s) =~ 'C')
        {
          # close actual brace
          $returnValue_h->{$currBrace_s} .= tab($numTab_s,"},\n");
          # open new brace
          $returnValue_h->{$currBrace_s} .= tab($numTab_s,"{ /* ".$openBraces_h->{$currBrace_s}." */\n");
          $modeChk_s = 1;
        }
      }

      # if close requested
      if($modeChk_s == 0)
      {
        # check if open braces exist
        for (my $i = $numBraces_s; $i > 0; $i--)
        {
          # close brace
          $returnValue_h->{$currBrace_s} .= tab($i - 1,"}");
          # check if a line feed is necessary
          if($i > 1)
          {
            # add line feed
            $returnValue_h->{$currBrace_s} .= "\n";
          }
        }
        # add line feed and semicolon to the end
        $returnValue_h->{$currBrace_s} .= ";\n";
      }
    }
  }
}

#######################################################################################################################
# tab: set tab spaces
#
# Parameters:
# $_[0]: Number of tabs
# $_[1]: String after tab
#
#######################################################################################################################
sub tab
{
  my $numTab_s = $_[0];
  my $string_s = $_[1];

  if($numTab_s > 0)
  {
    return(pack("A".($numTab_s * 4),"").$string_s);
  }
  else
  {
    return($string_s);
  }
}

#######################################################################################################################
# GetPostBuildConfigSetID: Extracts the individual ID from the post build configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
#
# Example:
# Input:   "IoExtCj135_Config_4cyl"
# Returns: "_4cyl"
#######################################################################################################################
sub GetPostBuildConfigSetID
{
  my $nameAction_s           = $_[0];
  my $postBuildDataSetName_s = $_[1];
  my $nameConfigSetID_s      = '';

  $postBuildDataSetName_s =~ /[A-Za-z0-9_]*ConfigSet(\_[A-Za-z0-9_]+)/;

  if(!defined $1)
  {
    $postBuildDataSetName_s =~ /[A-Za-z0-9_]*(ConfigSet)$/;

    if($1 eq "ConfigSet")
    {
      $nameConfigSetID_s = '';
    }
    else
    {
      conf_process::Exit("ERROR ($nameAction_s): $postBuildDataSetName_s is not".
                         " a valid PostBuild configuration name!");
    }
  }
  else
  {
    $nameConfigSetID_s = $1;
  }
  return $nameConfigSetID_s;
}

#######################################################################################################################
#
# AddDefine
#
# \param   [0]  Name of define
# \param   [1]  Name of function/value
# \param   [2]  Size of Define Block
#
# \return  $define
#
#######################################################################################################################
sub AddDefine
{
  my $nameOfDefine_s   = $_[0]; # Define to be created
  my $nameOfFunction_s = $_[1]; # Value of define
  my $sizeOfDefine_s   = $_[2]; # Format information

  my $ctChPk_s = "A${sizeOfDefine_s}";    #number of chars for report text format

  return (pack($ctChPk_s,"#define "."RBA_IOEXTCJ135".$nameOfDefine_s).$nameOfFunction_s."\n");
}

#######################################################################################################################
#
# StrForm
#
# This function formats text only
#
# \param [0] string/array to be added -> (empty lines can be added by line feed "\n" for string only)
#            In case an Table shall be generated an reference to array containing table data
#            has to be passed here. Structure: @array([$rowcontent1], .. , [$rowcontentN])
#            The row content has to be separated by ",". To enter a empty line to the array an
#            string with one blank has to be added -> [" "].
#            To plot a horizontal line between values a empty string has to be entered -> [""].
#            Note: for strings only: If a empty line shall be added to the bottom of a block there
#            is a blank "\n " required after linefeed "\n ".
#            If the block needs to be closed "\n" has to be added at the end of string.
#
#        [1] Optional Format "[t, tb, c, cb] + length,tab size"
#            Example: "cb80,5" => text block in C-File style with 5 char tab
#
#                   t  => text with head line +--------------+
#                                             text
#
#                                             +--------------+
#                   tb => text block          | text         |
#                                             +--------------+
#
#                   c  => text with head line /*------------*/
#                                             text
#
#                                             /*------------*/
#                   cb => text block          /* text       */
#                                             /*------------*/
#
#                   nl => no head line        text
#
#                   + length of text block -> (optional format information if a block shall be plotted)
#
#######################################################################################################################

sub StrForm()
{
  my $str2add_s     = $_[0];
  my $formatInfo_s  = $_[1];
  my @row_size_a    = ();
  my $length_s      = undef;
  my $tabChar_s     = "";
  my $string_s      = "";
  my $sufix_s       = "";
  my $prefix_s      = "";
  my $line_sufix_s  = "";
  my $line_prefix_s = "";
  my $maxNumRows_s  = 0;
  my $packWidth_s   = 0;

  if(defined $formatInfo_s)
  {
    my @string_a = split(/,/,$formatInfo_s);

    if($string_a[0] ne "")
    {
      $formatInfo_s = $string_a[0];
      $string_s = uc $formatInfo_s;
      $string_s =~ s/\s//g;
      $string_s =~ s/\D//g;

      if($string_s ne "")
      {
        $length_s = int($string_s);
      }
      else
      {
        $length_s = undef;
      }
    }

    if(defined $string_a[1])
    {
      $tabChar_s = " " x int($string_a[1]);
      $length_s  = $length_s - length($tabChar_s);
    }
  }

  #check if a table shall be plotted
  if(ref($str2add_s) eq 'ARRAY')
  {
    # evaluate size of cells (1D array)
    foreach my $row_s (@{$str2add_s})
    {
      my $rowcount_s = 0;

      # get single cells from column
      my @row_a = split(/,/,$row_s);

      # check if Tab size needs to be calculated based on length information
      if((defined $length_s) and ($length_s > 0))
      {
        if((uc $formatInfo_s) =~ "C")
        {
          $formatInfo_s  = "CB".$length_s;
        }
        else
        {
          $formatInfo_s  = "TB".$length_s;
        }

        $rowcount_s = @row_a;

        # check if the next column has more rows as last one
        if (($rowcount_s > 1) and ($maxNumRows_s < $rowcount_s))
        {
          # remember number of rows
          $maxNumRows_s = $rowcount_s;

          # calculate size of rows
          my $rowLength_s = $length_s / $maxNumRows_s;

          # check if divisible without remainder or calculate remainder
          my $remainder_s = $length_s % $maxNumRows_s;

          for (my $i=0; $i<$rowcount_s; $i++)
          {
            if($i == 0) # in case of first row add divisible part of half reminder - 2
            {
              $row_size_a[$i] = int($rowLength_s) + int($remainder_s / 2)  - 2;
            }
            elsif ($i == ($rowcount_s - 1)) # in case of last row add divisible part of half reminder - 1
            {
              $row_size_a[$i] = int($rowLength_s) + $remainder_s - int($remainder_s / 2) - 1;
            }
            else  # else add corrected length to row size
            {
              $row_size_a[$i] = int($rowLength_s - 3);
            }
          }
        }
      }
      else
      {
        # check number of single row characters
        foreach my $myRow_s (@row_a)
        {
          # remove empty chars
          $myRow_s =~s/[" ",\n]//g;

          #check if field is defined already
          if(defined($row_size_a[$rowcount_s]))
          {
            # check if new value is bigger than old value
            if($row_size_a[$rowcount_s] < length($myRow_s))
            {
              $row_size_a[$rowcount_s] = length($myRow_s);
            }
          }
          else # else generate table entry
          {
            $row_size_a[$rowcount_s] = length($myRow_s);
          }

          # increment row counter
          $rowcount_s ++;
        }
      }
    }

    my $tab2add_s = "";

    foreach my $tab2add_a (@{$str2add_s})
    {
      # get row descriptors
      my $num_rows_s = @row_size_a;
      my @rows_a = split(/,/, ($tab2add_a));

      if($num_rows_s > 0)
      {
        $length_s = 3;

        for (my $j=0;$j<$num_rows_s;$j++)
        {
          # calculate length
          $packWidth_s = $row_size_a[$j] + 3;

          if(defined $rows_a[$j])
          {
            $rows_a[$j] =~s/[" ",\n]//g;

            if($j == 0) # handle first row of table
            {
              # in case a horizontal line shall be drawn
              if(($rows_a[$j] eq "-") and (!(defined $rows_a[$j + 1])))
              {
                for (my $y=0;$y<$num_rows_s;$y++)
                {
                  if($y == 0)
                  {
                    $tab2add_s .= $rows_a[$j] x ($row_size_a[$y] + 1)."|";
                  }
                  elsif ($y == ($num_rows_s - 1))
                  {
                    $tab2add_s .= $rows_a[$j] x ($row_size_a[$y] + 1)."\n";
                  }
                  else
                  {
                    $tab2add_s .= $rows_a[$j] x ($row_size_a[$y] + 2)."|";
                  }
                }
                # stop outer loop
                last; #$j = $num_rows_s;
              }
              else
              {
                $packWidth_s -= 2;
                $tab2add_s .= pack("A${packWidth_s}","$rows_a[$j]");
              }
            }
            else
            {
              $tab2add_s .= pack("A${packWidth_s}","| $rows_a[$j]");
            }
          }
          else
          {
            $tab2add_s .= pack("A${packWidth_s}","|");
          }

          $length_s += $packWidth_s;

          if($j == ($num_rows_s - 1))
          {
            $tab2add_s .= "\n";
          }
        }
      }
    }

    # copy table to desired string value
    $str2add_s = $tab2add_s;

    if(!(defined $formatInfo_s))
    {
      $formatInfo_s  = "TB".($length_s - 4);
    }
    else
    {
      $string_s = uc $formatInfo_s;
      $string_s =~ s/\D//g;
      if($string_s eq "")
      {
        $formatInfo_s.= ($length_s - 4);
      }
    }
  }

  if(defined $formatInfo_s)
  {
    my $tablength_s =  length($tabChar_s);
    $string_s = uc $formatInfo_s;
    $string_s =~ s/\s//g;

    if($string_s =~ "CB")
    {
      $string_s =~ s/\D//g;
      $length_s      = int($string_s) + 2 - $tablength_s;
      $packWidth_s   = $length_s + 2 + $tablength_s;
      $sufix_s       = "*/";
      $prefix_s      = "/*";
      $line_sufix_s  = "*/";
      $line_prefix_s = "/*";
    }
    elsif($string_s =~ "C")
    {
      $string_s =~ s/\D//g;
      $length_s      = int($string_s) + 2 - $tablength_s;
      $packWidth_s   = $length_s + 4 + $tablength_s;
      $sufix_s       = "*/";
      $prefix_s      = "/*";
    }
    elsif($string_s =~ "TB")
    {
      $string_s =~ s/\D//g;
      $length_s    = int($string_s) + 2 - $tablength_s;
      $packWidth_s = $length_s + 1 + $tablength_s;
      $sufix_s       = "+";
      $prefix_s      = "+";
      $line_sufix_s  = "|";
      $line_prefix_s = "|";
    }
    elsif($string_s =~ "NL")
    {
      $string_s =~ s/\D//g;
      $length_s    = int($string_s) + 2 - $tablength_s;
      $packWidth_s = $length_s + 2 + $tablength_s;
      $sufix_s     = undef;
    }
    else
    {
      $string_s =~ s/\D//g;
      $length_s    = int($string_s) + 2 - $tablength_s;
      $packWidth_s = $length_s + 2 + $tablength_s;
      $sufix_s       = "+";
      $prefix_s      = "+";
    }
  }

  $string_s = "";

  # check if block length is defined
  if(defined $length_s)
  {
    if(($str2add_s ne "\n") and (defined $sufix_s))
    {
      $string_s .= $tabChar_s.$prefix_s."-" x ($length_s) .$sufix_s."\n";
    }

    # split multiple lines
    my @linecontent_a = split(/\n/, $str2add_s);

    # add lines to string file
    foreach my $line (@linecontent_a)
    {
      if($line_prefix_s eq "")
      {
        $string_s .= pack("A${packWidth_s}",$tabChar_s.$line_prefix_s.$line).$line_sufix_s."\n";
      }
      else
      {
        $string_s .= pack("A${packWidth_s}",$tabChar_s.$line_prefix_s." ".$line).$line_sufix_s."\n";
      }
    }

    if(($str2add_s =~ /\n$/) and (defined $sufix_s))
    {
      $string_s .= $tabChar_s.$prefix_s."-" x ($length_s) .$sufix_s."\n\n";
    }
    else
    {
      if($str2add_s =~ /\n$/)
      {
        $string_s .= "\n";
      }
    }
  }
  else
  {
    $string_s .= $str2add_s;
  }

  return($string_s);
}

#######################################################################################################################
#
#  Function  ShrinkHash
#  This function Shrink a config hash.
#  The input parameter config hash is shrinked to necessary data sets only
#  Identical data sets are deleted and a list of data set names with same content is generated as return value
#
# Parameters:
# $_[0]: config hash reference (used as modified return value also)
# $_[1]: config set name
# $_[2]: unique Data set names List
#
# return value: shrinked config hash
#
#######################################################################################################################

sub ShrinkHash
{
  my $ecuc_s        = $_[0];  # config hash reference
  my $configSet_s   = $_[1];  # config set name
  my $uniqueList_s  = $_[2];  # sub set list
  my $retVal_s      = ();
  my $ecucMerged_s  = ();     # merged config hash (return value)

  # pre-fill hash with global values
  foreach my $currentConfigHash_s (keys %{$ecuc_s})
  {
    # check if current config hash key is a global key
    if($currentConfigHash_s ne $configSet_s)
    {
      if(ref $ecuc_s->{$currentConfigHash_s} eq 'HASH')
      {
        # add this global key to the merged hash copy
        $ecucMerged_s->{$currentConfigHash_s} = \%{$ecuc_s->{$currentConfigHash_s}};
      }
      else
      {
        # if ref is no HASH than it has to be an ARRAY
        # add this global key to the merged hash copy
        $ecucMerged_s->{$currentConfigHash_s} = \@{$ecuc_s->{$currentConfigHash_s}};
      }
    }
  }

  # loop over config set and copy the hash values based on merged data set naming list
  foreach my $currentConfigSet_s (@{$ecuc_s->{$configSet_s}})
  {
    # check if data set name is in merged list
    if(defined($uniqueList_s->{$currentConfigSet_s->{$configSet_s."__KEY"}{content}}))
    {
      # push data set to new Perl hash reference
      push(@{$ecucMerged_s->{$configSet_s}},$currentConfigSet_s);
    }
  }
  return $ecucMerged_s;
}

#======================================================================================================================
# anonymous function
#======================================================================================================================
{
  return(1);
}
