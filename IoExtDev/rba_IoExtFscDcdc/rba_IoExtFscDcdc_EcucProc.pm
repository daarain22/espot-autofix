#! /usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtFscDcdc_EcucProc;

use conf_process;
use strict;
use warnings;
use Data::Dumper;


########################################################################################################################
#
#  1. get configuration data
#  2. get General
#  3. get HwConf
#  --> detect mode
#  4. get Rules
#  --> copy data to each dcdc
#  5. get SignalParameter
#  6. get SignalCurrcomp
#  --> validate all parameter and curromp data
#  8. get Interrupt
#
#  --> %Database_h hold all configured data (validated)
#
#  9. main loop to generate all data out of the given configuration
# 10. push collected data to FscSrv
#
########################################################################################################################

my $Phase_s = 'FORWARD';
my %Database_h;
$Database_h{FORWARD} = ();
$Database_h{GENERATE} = ();

########################################################################################################################
#
# PreSets
#
# This routine holds internally predefined values
#
# \param   [0]  Pointer to database
#
########################################################################################################################
sub PreSets
{
  my $loDb_ph = $_[0];

  $loDb_ph->{COMP_CC}      = 'rba_IoExtFscDcdc';
  $loDb_ph->{COMP_SHO}     = 'Dcdc';
  $loDb_ph->{COMP_USHO}    = 'DCDC';
  $loDb_ph->{COMP_UC}      = uc($loDb_ph->{COMP_CC});
  $loDb_ph->{CONST}        = {
                                DriverRouting   => 'sequencer',
                                DriverInvert    => 'no',
                                DacSettlingTime => '2334', #ns
                                RegControlSplit => 'enable',
                                SmartStart      => 'disable',
                                DacOffCompPre   => '72',   #ticks
                                DacSwitchTime   => '1000', #ns
                                Cnt3Pre         => '16',   #ticks
                                Cnt4Pre         => '1',    #ticks
                                RegStatusReset  => 'reset',
                              };
  $loDb_ph->{DACFBK}       = {
                                VSENSE4   => {
                                                NEG => 'cur4n',
                                                HI  => 'cur4h',
                                                LO  => 'cur4l',
                                             },
                                VSENSE5   => {
                                                NEG => 'cur56n',
                                                HI  => 'cur56h',
                                                LO  => 'cur56l',
                                             },
                                VSENSE6   => {
                                                NEG => 'cur56n',
                                                HI  => 'cur56h',
                                                LO  => 'cur56l',
                                             },
                              };
  $loDb_ph->{PARAM}        = {
                                ACT             => { Desc     => "bit-coded status information of the DCDC converter, 0 means off, 1 means on (Bit 0: DCDC 0 ; Bit 1: DCDC 1",
                                                     Category => "variable",
                                                     Mandatory=> "true",
                                                     Type     => "ACT",
                                                     InitBuf  => "true",
                                                     ItfFct   => ["InitVar", "SetVar", "GetVar"],
                                                     AdrOffs  => "RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ<SEQ>_CH<CH>"
                                                   },
                                CHRGCURRMAX     => { Desc     => "maximal charge current for DCDC coil",
                                                     Category => "variable",
                                                     Mandatory=> "true",
                                                     Type     => "CURRENT",
                                                     Method   => "false",
                                                     InitBuf  => "false",
                                                     ItfFct   => ["InitVar", "SetVar", "GetVar"],
                                                     IoSigAlias=> "RBA_IOSIGFSC_DCDC_CHRGCURRH"
                                                   },
                                CHRGCURRMIN     => { Desc     => "minimal charge current for DCDC coil",
                                                     Category => "variable",
                                                     Mandatory=> "true",
                                                     Type     => "CURRENT",
                                                     Method   => "false",
                                                     InitBuf  => "false",
                                                     ItfFct   => ["InitVar", "SetVar", "GetVar"],
                                                     IoSigAlias=> "RBA_IOSIGFSC_DCDC_CHRGCURRL"
                                                   },
                                CHRGCURR        => { Desc     => "minimal and maximum charge current for DCDC coil",
                                                     Category => "variable",
                                                     Mandatory=> "false",
                                                     Type     => "CURRENT",
                                                     Internal => "true",
                                                     InitBuf  => "true"
                                                   },
                                SETPNTVOLT      => { Desc     => "setpoint voltage for DCDC operations",
                                                     Category => "variable",
                                                     Mandatory=> "true",
                                                     Type     => "VOLTAGE",
                                                     InitBuf  => "true",
                                                     ItfFct   => ["InitVar", "SetVar", "GetVar"]
                                                   },
                                SETPNTVOLTMAX   => { Desc     => "maximum allowed setpoint voltage for DCDC operations",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "VOLTAGE",
                                                     Min      => 5000,
                                                     Max      => 65000,
                                                     InitBuf  => "false",
                                                   },
                                PWMACT          => { Desc     => "Information of the PWM activation for DCDC converter ( 1 = PWM mode for DCDC is Active; 0 not active)",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "ENUM",
                                                     Values   => {0 => 0, 1 => 1},
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetVar"],
                                                     IoSigAlias=> "RBA_IOSIGFSC_DCDC_PWMMODE"
                                                   },
                                PWMCHRGTMACT    => { Desc     => "PWM On period, used for PWM mode of regulation during booster phase",
                                                     Category => "variable",
                                                     Mandatory=> "true",
                                                     Type     => "TIM_TIME",
                                                     Prescaler=> 1,
                                                     Min      => 0,
                                                     Max      => 10922,
                                                     InitBuf  => "true",
                                                     ItfFct   => ["InitVar", "SetVar", "GetVar"],
                                                     IoSigAlias=> "RBA_IOSIGFSC_DCDC_FIXCHRGTMACT"
                                                   },
                                PWMCHRGTMDEACT  => { Desc     => "PWM Off period, used for PWM mode of regulation during booster phase",
                                                     Category => "variable",
                                                     Mandatory=> "true",
                                                     Type     => "TIM_TIME",
                                                     Prescaler=> 1,
                                                     Min      => 0,
                                                     Max      => 10922,
                                                     InitBuf  => "true",
                                                     ItfFct   => ["InitVar", "SetVar", "GetVar"],
                                                     IoSigAlias=> "RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT"
                                                   },
                                BSTCURMAX1      => { Desc     => "Max current while single booster phase of injection",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "BOOSTCURRENT",
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetVar"]
                                                   },
                                BSTCURMAX2      => { Desc     => "Max current while double booster phase of injection",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "BOOSTCURRENT",
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetVar"]
                                                   },
                                PWRUPTIMEMAX    => { Desc     => "Power up max time, if DCDC is not active within this time then the error bit is set",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "TIME_MS",
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetVar"]
                                                   },
                                DRVENCTRL       => { Desc     => "Drive Enable behaviour of DCDC convert (dependent/independent)",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "ENUM",
                                                     Values   => {0 => 0, 1 => 1},
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetVar"]
                                                   },
                                SLEWRLSON       => { Desc     => "Driver slew-rate LSx switch ON (1500000,300000,50000,25000)V/ns",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "ENUM",
                                                     Values   => {25000 => 3, 50000 => 2, 300000 => 1, 1500000 => 0},
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetVar"]
                                                   },
                                SLEWRLSOFF      => { Desc     => "Driver slew-rate LSx switch OFF (1500000,300000,50000,25000)V/ns",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "ENUM",
                                                     Values   => {25000 => 3, 50000 => 2, 300000 => 1, 1500000 => 0},
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetVar"]
                                                   },
                                BMFTYPE         => { Desc     => "Boost voltage measurement filter type (reset/decrease)",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "ENUM",
                                                     Values   => {0 => 0, 1 => 1},
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetVar"]
                                                   },
                                BMFTIM          => { Desc     => "Boost voltage measurement filter time in (ns)",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "TIME",
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetVar"]
                                                   },
                                DIAGBSTVOLT     => { Desc     => "Boost voltage diagnosis threshold (mV)",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "VOLTAGE",
                                                     InitBuf  => "false"
                                                   },
                                SWITCHDELAY     => { Desc     => "Delay time for switching of async mode on / current thresholds (ns)",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "TIM_TIME",
                                                     Prescaler=> 1,
                                                     InitBuf  => "false"
                                                   },
                                ASYNCMODE       => { Desc     => "Defines Dcdc control mode",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "ENUM",
                                                     Values   => {0 => 0, 1 => 1, 2 => 2},
                                                     InitBuf  => "false"
                                                   },
                                ASYNCVDSTIMEOUT => { Desc     => "Vds timeout value used for async vds mode (ns)",
                                                     Category => "constant",
                                                     Mandatory=> "true",
                                                     Type     => "TIME",
                                                     InitBuf  => "false",
                                                   },
                                ASYNCVDSDIAGTIMEOUT => { Desc     => "Diagnosis timeout value used for async vds external mode (ns)",
                                                         Category => "constant",
                                                         Mandatory=> "false",
                                                         Type     => "TIME",
                                                         InitBuf  => "false",
                                                       },
                                SOFTSLEWRLSON   => { Desc     => "Driver slew-rate LSx switch ON value for soft start in async_vds modes (1500000,300000,50000,25000)V/ns",
                                                     Category => "constant",
                                                     Mandatory=> "false",
                                                     Type     => "ENUM",
                                                     Values   => {25000 => 3, 50000 => 2, 300000 => 1, 1500000 => 0},
                                                     InitBuf  => "false",
                                                   },
                                SOFTSLEWRLSOFF  => { Desc     => "Driver slew-rate LSx switch OFF value for soft start in async_vds modes (1500000,300000,50000,25000)V/ns",
                                                     Category => "constant",
                                                     Mandatory=> "false",
                                                     Type     => "ENUM",
                                                     Values   => {25000 => 3, 50000 => 2, 300000 => 1, 1500000 => 0},
                                                     InitBuf  => "false",
                                                   },
                                SOFTSLEWDELAY   => { Desc     => "Time which is waited after first switching of FET before normal slew-rate is reactivated (ns)",
                                                     Category => "constant",
                                                     Mandatory=> "false",
                                                     Type     => "TIM_TIME",
                                                     Prescaler=> 1,
                                                     Min      => 500,
                                                     Max      => 2000,
                                                     InitBuf  => "false",
                                                   },
                                DIAG            => { Desc     => "No Parameter. Index to get diagnosis information",
                                                     Category => "variable",
                                                     Mandatory=> "false",
                                                     Type     => "NONE",
                                                     Internal => "true",
                                                     InitBuf  => "false",
                                                     AdrOffs  => "RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ<SEQ>_CH<CH>"
                                                   },
                                CHRGCURRMIN_TOLR=> { Desc     => "tolerance for minimal charge current",
                                                     Category => "config",
                                                     Mandatory=> "false",
                                                     Type     => "CURRENT",
                                                     Internal => "true",
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetConfig"],
                                                     IoSigAlias=> "RBA_IOSIGFSC_DCDC_CHRGCURRL_TOLR"
                                                   },
                                CHRGCURRMAX_TOLR=> { Desc     => "tolerance for maximum charge current",
                                                     Category => "config",
                                                     Mandatory=> "false",
                                                     Type     => "CURRENT",
                                                     Internal => "true",
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetConfig"],
                                                     IoSigAlias=> "RBA_IOSIGFSC_DCDC_CHRGCURRH_TOLR"
                                                   },
                                SETPNTVOLT_TOLR => { Desc     => "tolerance for setpoint voltage",
                                                     Category => "config",
                                                     Mandatory=> "false",
                                                     Type     => "VOLTAGE",
                                                     Internal => "true",
                                                     InitBuf  => "false",
                                                     ItfFct   => ["GetConfig"]
                                                   }
                            };
}

my %Report_h = ();

sub Forward
{
  my %DIR_h;

########################################################################################################################
#    we will be called with path  names like c:\mdg1\......
#    MakePathPortable then create names like c:/mdg1/......
#    but they cannot used for the copy command and the assiccompiler call
#
#    $DIR_h{p_csources}  = conf_process::MakePathPortable($_[1][0]);
#    $DIR_h{p_headers}   = conf_process::MakePathPortable($_[1][1]);
#    $DIR_h{p_reports}   = conf_process::MakePathPortable($_[1][6]);
#    $DIR_h{p_dumps}     = conf_process::MakePathPortable($_[1][7]);
#    $DIR_h{p_scripts}   = conf_process::MakePathPortable($_[2]);

  $DIR_h{headers}     = $_[1][1];
  $DIR_h{csources}    = $_[1][0];
  $DIR_h{reports}     = $_[1][6];
  $DIR_h{dumps}       = $_[1][7];
  $DIR_h{scripts}     = $_[2];

  my $loDb_ph = \%{$Database_h{$Phase_s}};
  PreSets($loDb_ph);

  require $DIR_h{scripts} . $loDb_ph->{COMP_CC}.'_Library.pm';
  require $DIR_h{scripts} . $loDb_ph->{COMP_CC}.'_Forward.pm';

  rba_IoExtFscDcdc_Library::requireLibs();

  my $files_ph = {};

  # Microcode files
  $files_ph->{leadin} = {content => "", filename => '', template => $loDb_ph->{COMP_CC}.'_UcLeadin.ct', path => ''};
  $files_ph->{main}   = {content => "", filename => '', template => $loDb_ph->{COMP_CC}.'_UcMain.ct', path => ''};
  $files_ph->{diag}   = {content => "", filename => '', template => $loDb_ph->{COMP_CC}.'_UcDiag.ct', path => ''};
  $files_ph->{sw}     = {content => "", filename => '', template => $loDb_ph->{COMP_CC}.'_UcSw.ct', path => ''};
  $files_ph->{error}  = {content => "", filename => '', template => $loDb_ph->{COMP_CC}.'_UcError.ct', path => ''};

  # Get file content
  foreach my $type_s (sort keys %$files_ph)
  {
    if ($files_ph->{$type_s}{template} ne '')
    {
      $files_ph->{$type_s}{content} = conf_process::GetFileContent($loDb_ph->{COMP_CC}, $DIR_h{scripts}."/".$files_ph->{$type_s}{template});
      rba_IoExtFscDcdc_Library::Report(\%Report_h, "LOG_R", "Loaded template file ".$files_ph->{$type_s}{template}) if ('FORWARD' eq $Phase_s);
    }
  }

  conf_process::Log("Starting $loDb_ph->{COMP_CC}_EvalConfig");

  #---------------------------------------------------------------------------------------------------------------------
  # Get the ECUC values for this module
  #---------------------------------------------------------------------------------------------------------------------
  my $ecuc_ph = conf_process::Pop($loDb_ph->{COMP_CC});

  if (defined $ecuc_ph)
  {
    ######################################################################################################################
    #
    # Check structure of configuration and store values to internal hash
    #
    ######################################################################################################################

    CfgCheckGeneral($loDb_ph, $ecuc_ph);
    rba_IoExtFscDcdc_Library::Report(\%Report_h, "LOG_R", "Checked general section of configuration successfully") if ('FORWARD' eq $Phase_s);
    if (!(exists $ecuc_ph->{rba_IoExtFscDcdc_ConfigSet}))
    {
      rba_IoExtFscDcdc_Library::ErrMsg(undef,                                                      ### error
                                       undef,                                                      ### error
                                       "ARXML-Container $loDb_ph->{COMP_CC}_ConfigSet is missing", ### error
                                       "minimum 1 required"                                        ### error
                                      );                                                           ### error
    }

    #---------------------------------------------------------------------------------------------------------------------
    # check post build configuration
    #---------------------------------------------------------------------------------------------------------------------

    $loDb_ph->{nbrConfigSets} = scalar @{$ecuc_ph->{rba_IoExtFscDcdc_ConfigSet}};

    $loDb_ph->{maxAllUnit} = -1;   # hold the highest units number over all config sets
    my $loCfgIdx_s = 0;

    # Loop over all config sets
    foreach my $currentCfg_ph (sort {$a->{rba_IoExtFscDcdc_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscDcdc_ConfigSet__KEY}{content}} @{$ecuc_ph->{rba_IoExtFscDcdc_ConfigSet}})
    {
      #-------------------------------------------------------------------------------------------------------------------
      # get name of config set and extension (e.g rba_IoExtFscDcdcConfigSet_4cyl and 4Cyl)
      #-------------------------------------------------------------------------------------------------------------------

      my $CfgName_s = $currentCfg_ph->{rba_IoExtFscDcdc_ConfigSet__KEY}{content};
      my $CfgNameExt_s  = "";

      if($CfgName_s =~ /^rba_IoExtFscDcdc_ConfigSet$/)
      {
        $CfgNameExt_s = "";
      }
      elsif ( $CfgName_s =~ /^rba_IoExtFscDcdc_ConfigSet(_.+)$/ )
      {
        $CfgNameExt_s = $1;
      }
      else
      {
        rba_IoExtFscDcdc_Library::ErrMsg($CfgName_s,                                                                         ### error
                                 undef,                                                                                      ### error
                                 "Not a valid PostBuild configuration name!",                                                ### error
                                 "Valid names are: rba_IoExtFscDcdc_ConfigSet or rba_IoExtFscDcdc_ConfigSet<PostbuildName>", ### error
                                 " "                                                                                         ### error
                                );
      }

      $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name}        = $CfgName_s;
      $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{extension}   = $CfgNameExt_s;
      $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit}  = 0;
      $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{numUnit}  = 0;


      #-------------------------------------------------------------------------------------------------------------------
      # Check HW config
      #-------------------------------------------------------------------------------------------------------------------
      if ((exists $currentCfg_ph->{rba_IoExtFscDcdc_HwConf}) and (defined $currentCfg_ph->{rba_IoExtFscDcdc_HwConf}))
      {
        foreach my $currentSeq_ph (sort {$a->{rba_IoExtFscDcdc_HwConf__KEY}{content} cmp $b->{rba_IoExtFscDcdc_HwConf__KEY}{content}} @{$currentCfg_ph->{rba_IoExtFscDcdc_HwConf}})
        {
          CfgCheckHW($loDb_ph, $currentSeq_ph, $loCfgIdx_s);
        }

        if( !defined ($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{UsedUnits}[0]) || scalar(@{$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{UsedUnits}}) != $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{numUnit} )
        {
          rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},               ### error
                                           undef,                                                    ### error
                                           "Signal numbers do not start at zero OR",                 ### error
                                           "not all signals defined",                                ### error
                                           " "                                                       ### error
                                          );
        }
        rba_IoExtFscDcdc_Library::Report(\%Report_h, "LOG_R", "Checked section HW configuration of configuration set $loCfgIdx_s successfully") if ('FORWARD' eq $Phase_s);
      }
      else
      {
        $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units} = undef;
        $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit}  = -1;
      }

      if ($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit}  != -1)
      {
        #-----------------------------------------------------------------------------------------------------------------
        # add the DCDC specific interrupt
        #-----------------------------------------------------------------------------------------------------------------
        if ((exists $currentCfg_ph->{rba_IoExtFscDcdc_Interrupt}) and (defined $currentCfg_ph->{rba_IoExtFscDcdc_Interrupt}))
        {
          foreach my $currentDcdc_ph (sort {$a->{rba_IoExtFscDcdc_Interrupt__KEY}{content} cmp $b->{rba_IoExtFscDcdc_Interrupt__KEY}{content}} @{$currentCfg_ph->{rba_IoExtFscDcdc_Interrupt}})
          {
            CfgCheckInterrupt($loDb_ph, $currentDcdc_ph, $loCfgIdx_s);
          }
          rba_IoExtFscDcdc_Library::Report(\%Report_h, "LOG_R", "Checked section interrupt of configuration set $loCfgIdx_s successfully") if ('FORWARD' eq $Phase_s);
        }

        #-----------------------------------------------------------------------------------------------------------------
        # add the DCDC specific parameter and check them
        #-----------------------------------------------------------------------------------------------------------------
        if ((exists $currentCfg_ph->{rba_IoExtFscDcdc_Signal}) and (defined $currentCfg_ph->{rba_IoExtFscDcdc_Signal}))
        {
          foreach my $currentDcdc_ph (sort {$a->{rba_IoExtFscDcdc_Signal__KEY}{content} cmp $b->{rba_IoExtFscDcdc_Signal__KEY}{content}} @{$currentCfg_ph->{rba_IoExtFscDcdc_Signal}})
          {
            CfgCheckSignal($loDb_ph, $currentDcdc_ph, $loCfgIdx_s);
          }
          rba_IoExtFscDcdc_Library::Report(\%Report_h, "LOG_R", "Checked section signal of configuration set $loCfgIdx_s successfully") if ('FORWARD' eq $Phase_s);
        }
        else
        {
          rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                               ### error
                                           undef,                                     ### error
                                           "Signal container missing",                ### error
                                           " ",                                       ### error
                                           "INFO: Found hardware configuration",      ### error
                                           "      rba_IoExtFscDcdc_HwConfSignal but", ### error
                                           "      no matching signal configuration",  ### error
                                           "      rba_IoExtFscDcdc_Signal."           ### error
                                          );
        }
      }

      rba_IoExtFscDcdc_Library::ReportCfgSet($loDb_ph, \%Report_h, $loCfgIdx_s) if ('FORWARD' eq $Phase_s);
      #-----------------------------------------------------------------------------------------------------------------
      # increment the index of the configuration set
      #-----------------------------------------------------------------------------------------------------------------
      $loCfgIdx_s++;
    }

    ######################################################################################################################
    #
    # Processing of configuration: Checks and value calculation, forwarding to FscSrv
    #
    ######################################################################################################################

    #---------------------------------------------------------------------------------------------------------------------
    # plausibility check of dcdc modes (basic, master, slave)
    # each slave must be configured with the device number behind the master
    #---------------------------------------------------------------------------------------------------------------------
    foreach my $loCfgIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}})
    {
      if ($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit}  != -1)
      {
        foreach my $loUnitIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}})
        {
          # get the sequencer name which is use by this DCDC
          my $devchseq_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{DevChSeq};
          $devchseq_s =~ m/DEV(\d+)CH(\d+)SEQ(\d+)/;
          my $dev_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dev} = $1;
          my $ch_s  = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Ch}  = $2;
          my $seq_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Seq} = $3;

          rba_IoExtFscDcdc_Forward::FwdDevSeq($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);

          # check if master and slave pair is complete
          # -> each master must be followed by a slave
          if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode}  eq "SLAVE")
          {
            my $numOfLinkedMaster_s = 0;
            foreach my $loTmpUnit_s (keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}})
            {
              if ($loUnitIdx_s eq $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loTmpUnit_s}{Link})
              {
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Link} = $loTmpUnit_s;
                $numOfLinkedMaster_s++;
              }
            }
            if ($numOfLinkedMaster_s != 1)
            {
              rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                                            ### error
                                               $loUnitIdx_s." (SLAVE)",                                                                ### error
                                               "MASTER/SLAVE pair not complete",                                                       ### error
                                               "Missing MASTER/SLAVE reference or SLAVE used for several MASTER at DCDC".$loUnitIdx_s, ### error
                                               " ",                                                                                    ### error
                                               "INFO: each DCDC which hold the tag",                                                   ### error
                                               "      rba_IoExtFscDcdc_HwConfSignalEnable",                                            ### error
                                               "      is part of MASTER/SLAVE pair.",                                                  ### error
                                               " ",                                                                                    ### error
                                               "      The distinction is done with the tag",                                           ### error
                                               "      rba_IoExtFscDcdc_HwConfSignalLSFet.",                                            ### error
                                               "      MASTER hold LsFet",                                                              ### error
                                               "      SLAVE  must not hold LsFet"                                                      ### error
                                              );
            }
          }

          if (exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp})
          {
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{RegVal}  =
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{PhyVal} * 1000;  # Gain in 10^-3
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{RegVal} =
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal};        # Shunt impedance still in mOhm
          }

          foreach my $Parameter_s ('DIAG', 'CERR')
          {
            $loDb_ph->{Interfaces}{$Parameter_s.'_'.$loUnitIdx_s}{SignalType}{'GetDiag'} = 'GetDiag';
            $loDb_ph->{Interfaces}{$Parameter_s.'_'.$loUnitIdx_s}{SignalAlias} = 'RBA_IOSIGFSC_DCDC_'.$loUnitIdx_s.'_'.$Parameter_s;
          }

          # check parameter of each BASC and MASTER config
          if (($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "BASIC") ||
              ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "MASTER")
             )
          {
            my $Name_s;
            my $Category_s;

            $loDb_ph->{CfgSetIndep}{basicMastUnits}{$loUnitIdx_s} = $loUnitIdx_s;

            #---------------------------------------------------------------------------------------------------------------
            # check VARIABLE
            #---------------------------------------------------------------------------------------------------------------
            #Sort order is important. ACT must be evaluated after SETPNTVOLT.
            foreach my $Parameter_s (sort {$b cmp $a} keys %{$loDb_ph->{PARAM}})
            {
              CfgCheckParameter($loDb_ph, $loCfgIdx_s, $loUnitIdx_s, $Parameter_s);
            }

            foreach my $Parameter_s (sort {$b cmp $a} keys %{$loDb_ph->{PARAM}})
            {
              if ($loDb_ph->{PARAM}{$Parameter_s}{Category} eq "config")
              {
                if ($loDb_ph->{PARAM}{$Parameter_s}{Type} eq "VOLTAGE")
                {
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Parameter_s}{RegVal} =
                  rba_IoExtFscSrv_Library::DacTolr_mV();
                }
                elsif ($loDb_ph->{PARAM}{$Parameter_s}{Type} eq "CURRENT")
                {
                  $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Parameter_s}{RegVal} =
                    rba_IoExtFscSrv_Library::DacTolr_mA($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal} / 1000,
                                                        $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{PhyVal});
                }
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Parameter_s}{PhyVal} = 1;
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Parameter_s}{Category} = "config";
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Parameter_s}{Callback} = "NULL_PTR";
              }
            }

            #---------------------------------------------------------------------------------------------------------------

            if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "MASTER")
            {
              my $loSlaveUnit_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Link};

              CfgCheckParameter($loDb_ph, $loCfgIdx_s, $loSlaveUnit_s, 'SWITCHDELAY');

              if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SWITCHDELAY}{PhyVal} < $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loSlaveUnit_s}{ParameterSlave}{SWITCHDELAY}{PhyVal})
              {
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SWITCHDELAY}{PhyVal} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loSlaveUnit_s}{ParameterSlave}{SWITCHDELAY}{PhyVal};
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SWITCHDELAY}{RegVal} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loSlaveUnit_s}{ParameterSlave}{SWITCHDELAY}{RegVal};
              }
            }

            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{CHRGCURR}{RegVal} = ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{CHRGCURRMAX}{RegVal} << 8) +
                                                                                                 $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{CHRGCURRMIN}{RegVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{CHRGCURR}{PhyVal} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{CHRGCURRMAX}{PhyVal}.'/'.
                                                                                                 $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{CHRGCURRMIN}{PhyVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{CHRGCURR}{Category} = "variable";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{CHRGCURR}{Callback} = "NULL_PTR";

            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{DIAG}{RegVal} = 0;
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{DIAG}{PhyVal} = 0;
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{DIAG}{Category} = "variable";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{DIAG}{Callback} = "NULL_PTR";

            #---------------------------------------------------------------------------------------------------------------
            # R E G I S T E R
            #---------------------------------------------------------------------------------------------------------------
            RegBasicMaster($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);


            #---------------------------------------------------------------------------------------------------------------
            #  add code depending on the DCDC mode (BASIC,MASTER)
            #---------------------------------------------------------------------------------------------------------------

            my $RegVal_s;
            #---------------------------------------------------------------------------------------------------------------
            # D I A G  /  S W  /  E R R O R
            #---------------------------------------------------------------------------------------------------------------
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{DIAG}{CodeString}   = $files_ph->{diag}{content};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{DIAG}{CodeDesc}     = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "Diagnosis interrupt handler");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{DIAG}{CodeEntry}    = "Dcdc_ISR_ADiag";

            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{SW}{CodeString}     = $files_ph->{sw}{content};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{SW}{CodeDesc}       = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "Sw interrupt handler");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{SW}{CodeEntry}      = "Dcdc_ISR_SW";

            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{ERROR}{CodeString}  = $files_ph->{error}{content};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{ERROR}{CodeDesc}    = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "Error interrupt handler");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{ERROR}{CodeEntry}   = "Dcdc_ISR_Error";

            #---------------------------------------------------------------------------------------------------------------
            # L E A D I N
            #---------------------------------------------------------------------------------------------------------------
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} = $files_ph->{leadin}{content};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeDesc}   = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "Leadin part");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeEntry}  = "none";

            #---------------------------------------------------------------------------------------------------------------
            # add the config dependend part to the leadin
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                      "* Current acquisition amplification for DC-DC Converter                *\n".
                                                                      rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_GAIN_PLAIN", "gain".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{PhyVal}).
                                                                      "*                                                                      *\n";
            #---------------------------------------------------------------------------------------------------------------
            # add the offset compensation timings
            my $Time_s = 31 * (72 / rba_IoExtFscSrv_Library::GetDeviceClock());
            my $Tick_s = rba_IoExtFscSrv_Library::us2TimerTicks($Time_s);
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                      "* Offset compensation timing                                           *\n".
                                                                      rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_OFFSETCMPTIMEMAX", $Tick_s).
                                                                      "*                                                                      *\n";
            #---------------------------------------------------------------------------------------------------------------
            # add the power up timings
            $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{PWRUPTIMEMAX}{RegVal};

            #---------------------------------------------------------------------------------------------------------------
            # add the boost currents
            $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{BSTCURMAX1}{RegVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                      "* boost currents                                                       *\n".
                                                                      rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_BSTCURMAX1", $RegVal_s);

            $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{BSTCURMAX2}{RegVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_BSTCURMAX2", $RegVal_s).
                                                                      "*                                                                      *\n";
            #---------------------------------------------------------------------------------------------------------------
            # add the disable window time
            $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SWITCHDELAY}{RegVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                      "* Disable time                                                         *\n".
                                                                      rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_DISBL_WIN", $RegVal_s).
                                                                      "*                                                                      *\n";
            #---------------------------------------------------------------------------------------------------------------
            # add the defect dcdc threshold (used for boost voltage diagnosis)
            $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{DIAGBSTVOLT}{RegVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                      "* Voltage threshold for boost voltage diagnosis                        *\n".
                                                                      rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_DEFECT_THRESHOLD", $RegVal_s).
                                                                      "*                                                                      *\n";
            #---------------------------------------------------------------------------------------------------------------
            # add the maximum allowed dcdc threshold (SETPNTVOLT limitation in uCode (used for boost voltage)
            $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SETPNTVOLTMAX}{RegVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                      "* Voltage threshold for boost voltage limitation                       *\n".
                                                                      rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_SETPNTVOLTMAX", $RegVal_s).
                                                                      "*                                                                      *\n";
            #---------------------------------------------------------------------------------------------------------------
            # add the delay time which has to be elapsed before dac output is valid
            # BMFTIM + DAC settling time + comparator switching time
            $RegVal_s = rba_IoExtFscSrv_Library::us2TimerTicksPreScaler((($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{BMFTIM}{PhyVal} +
                                                                         $loDb_ph->{CONST}{DacSwitchTime} + $loDb_ph->{CONST}{DacSettlingTime}) / 1000), 1);
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                      "* Time until dac value is valid                                        *\n".
                                                                      rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_DAC_WAIT_TIME", $RegVal_s).
                                                                      "*                                                                      *\n";
            #---------------------------------------------------------------------------------------------------------------
            # add the timeout time for vdstimeout
            $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCVDSTIMEOUT}{RegVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                      "* Timeout used for resonant converter mode                             *\n".
                                                                      rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_ASYNC_VDS_TIMEOUT", $RegVal_s).
                                                                      "*                                                                      *\n";

            #---------------------------------------------------------------------------------------------------------------
            # M A I N
            #---------------------------------------------------------------------------------------------------------------
            my $loLsFet_s = lc $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{LsFet};
            my $loLsFetUc_s = uc $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{LsFet};

            my $loCurDacXHXNeg_s = 'INVALID';
            my $loCurDac_s = 'INVALID';
            my $loDacNumber_s = 'INVALID';
            if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Sense} =~ m/VSENSE(\d)/)
            {
              $loCurDacXHXNeg_s = 'reg_Dac'.$1.'h'.$1.'n';
              $loCurDac_s = 'cur'.$1.'h';
              $loDacNumber_s = $1;
            }

            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CodeDefine}{DCDC_DAC}{CodeDefineAction} = 'dactarget';
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CodeDefine}{DCDC_DAC}{CodeDefineValue} = 'ch'.$ch_s.'seq'.$seq_s.'_vsense'.$loDacNumber_s;
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CodeDefine}{DCDC_DACREG}{CodeDefineAction} = 'dacregsrc';
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CodeDefine}{DCDC_DACREG}{CodeDefineValue} = 'ch'.$ch_s.'seq'.$seq_s.'_vsense'.$loDacNumber_s;

            my $loCodeMain_s = $files_ph->{main}{content};
            $loCodeMain_s =~ s/<\/DCDC_OUT\/>/$loLsFet_s/g;
            $loCodeMain_s =~ s/<\/DCDC_OUT_UC\/>/$loLsFetUc_s/g;
            $loCodeMain_s =~ s/<\/DCDC_DAC\/>/RBA_IOEXTFSCSRV_DCDC_DAC/g;
            $loCodeMain_s =~ s/<\/DCDC_DACREG\/>/RBA_IOEXTFSCSRV_DCDC_DACREG/g;
            $loCodeMain_s =~ s/<\/DCDC_DACREG_XHXN\/>/$loCurDacXHXNeg_s/g;

            # Selection of microcode variant depending on configured values
            # For a master unit the additional microcode for master/slave handling has to be activated
            if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "BASIC")
            {
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_MASTERSLAVE_ACTIVE}  =  "DISABLE";
            }
            if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "MASTER")
            {
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_MASTERSLAVE_ACTIVE}  =  "ENABLE";
            }

            # Activation/deactivation of pwm microcode depending on configuration value
            if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{PWMACT}{PhyVal} eq "1")
            {
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_PWM_ACTIVE}  =  "ENABLE";
            }
            if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{PWMACT}{PhyVal} eq "0")
            {
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_PWM_ACTIVE}  =  "DISABLE";
            }

            # Activation/deactivation of async vds mode depending on configuration value
            if (($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCMODE}{PhyVal} eq "2") &&
                ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{PWMACT}{PhyVal} eq "0"))
            {
               $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_ASYNCVDS_MODE}  =  "DISABLE";
               $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_ASYNC_EXT_ACTIVE}  =  "ENABLE";
               $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_ASYNCSOFTSTART}  =  "ENABLE";

              # Check optional parameters
              if (!(exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SOFTSLEWDELAY}{RegVal}))
              {
                rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                                            ### error
                                                 $loUnitIdx_s,                                                                           ### error
                                                 "Delay for reactivation of normal slew-rate after soft start (SOFTSLEWDELAY) missing"   ### error
                                                );
              }
              if (!(exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCVDSDIAGTIMEOUT}{RegVal}))
              {
                rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                                            ### error
                                                 $loUnitIdx_s,                                                                           ### error
                                                 "Diagnosis timeout value (ASYNCVDSDIAGTIMEOUT) missing"                                 ### error
                                                );
              }
              # add delay for soft start
              $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SOFTSLEWDELAY}{RegVal};
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                                                 "* Delay used for soft start in resonant converter mode                 *\n".
                                                                                                 rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_SOFTSTART_DELAY", $RegVal_s).
                                                                                                 "*                                                                      *\n";
              # add diagnosis timeout
              $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCVDSDIAGTIMEOUT}{RegVal};
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                                                 "* Delay used for diagnosis timeout in in resonant converter mode       \n".
                                                                                                 rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_ASYNC_VDS_DIAGTIMEOUT", $RegVal_s).
                                                                                                 "*                                                                      *\n";
            }
            elsif ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCMODE}{PhyVal} eq "1")
            {
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_ASYNCVDS_MODE}  =  "ENABLE";
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_ASYNC_EXT_ACTIVE}  =  "DISABLE";
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_ASYNCSOFTSTART}  =  "ENABLE";

              # If async_vds mode is enabled additional configuration has to be provided to enable and use
              # the timeout feature. Note: normally this can be always activated but to be compatible with
              # emgs625 changes are pushed only if async mode is enabled.
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{uc($loLsFet_s)}{DriverTimeoutVds} = 
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCVDSTIMEOUT}{PhyVal};
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{uc($loLsFet_s)}{DriverDcdcFdbk} = $loCurDac_s;
              # Always use highspeed comparator for async mode
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{uc($loLsFet_s)}{DriverComparatorVds} = "highspeed";
              # Low side vds monitor has to be set to 2,5 volts when highspeed comparator mode is used
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{uc($loLsFet_s)}{DriverThresholdVds} = "e_2500";

              # Check optional parameters
              if (!(exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SOFTSLEWDELAY}{RegVal}))
              {
                rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                                            ### error
                                                 $loUnitIdx_s,                                                                           ### error
                                                 "Delay for reactivation of normal slew-rate after soft start (SOFTSLEWDELAY) missing"   ### error
                                                );
              }
              # add delay for soft start
              $RegVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SOFTSLEWDELAY}{RegVal};
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{LEADIN}{CodeString} .= "* -------------------------------------------------------------------- *\n".
                                                                                                 "* Delay used for soft start in resonant converter mode                 *\n".
                                                                                                 rba_IoExtFscDcdc_Library::uCodeDefines("DCDC_SOFTSTART_DELAY", $RegVal_s).
                                                                                                 "*                                                                      *\n";
            }
            elsif ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCMODE}{PhyVal} eq "0")
            {
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_ASYNCVDS_MODE}  =  "DISABLE";
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_ASYNC_EXT_ACTIVE}  =  "DISABLE";
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}{DCDC_ASYNCSOFTSTART}  =  "DISABLE";
            }
            else
            {
              rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                                            ### error
                                               $loUnitIdx_s,                                                                           ### error
                                               "Configuration not supported",                                                          ### error
                                               "PWM mode 'on' and ASYNCMODE 'async_vds_ext' cannot be active at the same time.",       ### error
                                              );
            }

            # Call the rba_IoExtFscSrv helper function to select the variants
            rba_IoExtFscSrv_Library::SelectVariant( \$loCodeMain_s,
                                                    \$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{MAIN}{CodeString},
                                                    \%{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Variant}},
                                                    "# DCDC".$loUnitIdx_s." select variant inside the main code part \n"
                                                  );
            rba_IoExtFscSrv_Library::CountCodeLines(\$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{MAIN}{CodeString},
                                                    \$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{MAIN}{CodeString},
                                                    \%{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Count}},
                                                    "# DCDC".$loUnitIdx_s." counting code size inside the main code part \n");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{MAIN}{CodeDesc}  = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "Main part");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{MAIN}{CodeEntry} = "Dcdc__Init";

            foreach my $sectionCount_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Count}})
            {
              my $countVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Count}{$sectionCount_s};
              $sectionCount_s =~ s/DCDC_COUNT_(.*)/$1/;
              if (exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$sectionCount_s})
              {
                my $regVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$sectionCount_s}{RegVal};

                if ($regVal_s < $countVal_s)
                {
                  $regVal_s = 0;
                }
                else
                {
                  $regVal_s = $regVal_s - $countVal_s;
                }
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$sectionCount_s}{RegVal} = $regVal_s;
              }
            }

            #---------------------------------------------------------------------------------------------------------------
            # F L A G
            #---------------------------------------------------------------------------------------------------------------
            my $flag_s;
            #---------------------------------------------------------------------------------------------------------------
            # Flag MulBoostActv
            $flag_s = "MulBoostActv";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagDesc} = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, $devchseq_s." BoostActive");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagType} = "flagbit";
            #---------------------------------------------------------------------------------------------------------------
            # Flag AsyncModeEna
            $flag_s = "AsyncModeEna";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagDesc} = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, $devchseq_s." DcdcEnable");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagType} = "flagbit";
            #---------------------------------------------------------------------------------------------------------------

            # Flag AsyncResStaCtrl only necessary for resonant converter with external comparator / voltage divider
            if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCMODE}{PhyVal} eq "2")
            {
              $flag_s = "AsyncResStaCtrl";
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagDesc} = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, $devchseq_s." ResonantConverterStatePin");
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagType} = "input";
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagPolarity} = "inv";
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagName} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{StatePin};
            }

            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            # D R A M   B L O C K
            # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Block}{Name} = $loDb_ph->{COMP_USHO};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Block}{Desc} = "DRAM Variables for $loDb_ph->{COMP_USHO} functionality";

            #---------------------------------------------------------------------------------------------------------------
            # D R A M  and the corresponding M E T H O D
            #---------------------------------------------------------------------------------------------------------------

            my $dir_s;
            #---------------------------------------------------------------------------------------------------------------
            $Name_s = "CHRGCURR";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Class}       = "parameter";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Conv}        = "mA2Dac8Val";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Desc}        = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "Charge current min and max");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Para}{gain}  = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{PhyVal}*1000;
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Para}{shunt} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{PhyVal}      = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Name_s}{PhyVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{RegVal}      = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Name_s}{RegVal};

            $Name_s = "SETPNTVOLT";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Class}       = "parameter";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Conv}        = "mVBoost2Dac8Val";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Desc}        = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "Set point voltage");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{PhyVal}      = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Name_s}{PhyVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{RegVal}      = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Name_s}{RegVal};


            $Name_s = "PWMCHRGTMACT";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Class}       = "parameter";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Conv}        = "nS2TicksPrescaler";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Desc}        = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "PWM on phase");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Para}{prescaler}  = $loDb_ph->{PARAM}{$Name_s}{Prescaler};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{PhyVal}      = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Name_s}{PhyVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{RegVal}      = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Name_s}{RegVal};

            $Name_s = "PWMCHRGTMDEACT";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Class}       = "parameter";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Conv}        = "nS2TicksPrescaler";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Desc}        = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "PWM off phase");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{Para}{prescaler}  = $loDb_ph->{PARAM}{$Name_s}{Prescaler};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{PhyVal}      = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Name_s}{PhyVal};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$Name_s}{RegVal}      = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Name_s}{RegVal};

            #---------------------------------------------------------------------------------------------------------------
            # add the addres to each DRAM method buffer (use same loop as in the LEADIN setup (use RBA_IOEXTFSCDCDC_DEV0CH1SEQ0_Cyl4)
            my $idx = 0;
            foreach my $Name_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}})
            {
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AdrOffs}{$Name_s}{Addr}    = "RBA_IOEXTFSCSRV_DRAMWORD_ADDR_".
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Block}{Name}."_".$Name_s."_DEV".$dev_s."CH".$ch_s.
                $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{extension};
              $idx++;
            }

            #rba_IoExtFscDcdc_Forward::FwdDram($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);

            foreach my $Signal_var_s (sort keys %{$loDb_ph->{PARAM}})
            {
              if (exists $loDb_ph->{PARAM}{$Signal_var_s}{AdrOffs})
              {
                # Get adress offset
                my $loAdrOffs = $loDb_ph->{PARAM}{$Signal_var_s}{AdrOffs};

                # Replace template tags if any
                $loAdrOffs =~ s/<SEQ>/$seq_s/;
                $loAdrOffs =~ s/<CH>/$ch_s/;
                $loAdrOffs =~ s/<EXT>/$devchseq_s.$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{extension}/;

                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AdrOffs}{$Signal_var_s}{Addr}    = $loAdrOffs;
              }
            }

            #---------------------------------------------------------------------------------------------------------------
            # M E T H O D S which ar not created until now
            #---------------------------------------------------------------------------------------------------------------
            my $Method_s;
            #---------------------------------------------------------------------------------------------------------------
            #  Method : init the Control Register
            $Name_s = "Init";
            $dir_s  = "write";
            foreach my $Signal_var_s (sort keys %{$loDb_ph->{PARAM}})
            {
              if (($loDb_ph->{PARAM}{$Signal_var_s}{Category} eq "variable") && ($loDb_ph->{PARAM}{$Signal_var_s}{InitBuf} eq "true"))
              {
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s."_".$Signal_var_s}{Dir}{$dir_s}{Nbr}     = 1;
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s."_".$Signal_var_s}{Dir}{$dir_s}{BufName} = "rba_IoExtFscDcdc_MethodInitBuf_ast[$loUnitIdx_s][RBA_IOEXTFSCDCDC_PARAMETER_".$Signal_var_s."_IDX].regVal_u16";
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s."_".$Signal_var_s}{Dir}{$dir_s}{BufFile} = "rba_IoExtFscDcdc.h";
                $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s."_".$Signal_var_s}{Dir}{$dir_s}{Desc}    = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, $devchseq_s." Method to ".(lc $dir_s)." the ".$Signal_var_s." init data");
              }
            }

            #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            $Name_s = "Get";
            $dir_s = "read";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{Nbr}     = 1;
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{BufName} = "rba_IoExtFscDcdc_MethodGetBuf_ast[$loUnitIdx_s].regVal_u16";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{BufFile} = "rba_IoExtFscDcdc.h";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{Desc}    = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, $devchseq_s." Method to ".(lc $dir_s)." DRAM variable".$Name_s);

            #- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
            $Name_s = "Set";
            $dir_s = "write";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{Nbr}     = 1;
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{BufName} = "rba_IoExtFscDcdc_MethodSetBuf_ast[$loUnitIdx_s].regVal_u16";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{BufFile} = "rba_IoExtFscDcdc.h";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{Desc}    = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, $devchseq_s." Method to ".(lc $dir_s)." DRAM variable".$Name_s);

            #---------------------------------------------------------------------------------------------------------------
            #  Method : read diagnosis
            $Name_s = "DIAG";
            $dir_s = "read";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{Nbr}     = 1;
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{BufName} = "rba_IoExtFscDcdc_Unit_ast[".$loUnitIdx_s."].xDiag_st.regVal_u16";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{BufFile} = "rba_IoExtFscDcdc.h";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$Name_s}{Dir}{$dir_s}{Desc}    = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, $devchseq_s." Method to ".(lc $dir_s)."status register to get diagnosis");

            rba_IoExtFscDcdc_Forward::FwdCode($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);

            #rba_IoExtFscDcdc_Forward::FwdBlock($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);
            rba_IoExtFscDcdc_Forward::FwdDramBlock($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);
          } # if(  ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "BASIC")....

          #-------------------------------------------------------------------------------------------------#
          #                                                                                                 #
          #    M   M   A    SSS  TTTTT EEEEE  RRRR        addons to the basic config                        #
          #    MM MM  A A  S       T   E      R   R                                                         #
          #    M M M A   A S       T   E      R   R                                                         #
          #    M   M AAAAA  SSS    T   EEE    RRRR                                                          #
          #    M   M A   A     S   T   E      R R                                                           #
          #    M   M A   A     S   T   E      R  R                                                          #
          #    M   M A   A  SSS    T   EEEEE  R   R                                                         #
          #                                                                                                 #
          #-------------------------------------------------------------------------------------------------#
          if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "MASTER")
          {
            #---------------------------------------------------------------------------------------------------------------
            # F L A G S
            #---------------------------------------------------------------------------------------------------------------
            my $flag_s;
            #---------------------------------------------------------------------------------------------------------------
            # Flag configured as OUTPUT for Slave DCDC
            $flag_s = "AsyncModeEna_Asic2";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagDesc} = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "[Master] ".$devchseq_s." Slave PWM request to MASTER via input pin");
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagType} = "input";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{FlagName} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{EnaPin};
          }

          #-------------------------------------------------------------------------------------------------#
          #                                                                                                 #
          #     SSS  L       A   V   V EEEEE                                                                #
          #    S     L      A A  V   V E                                                                    #
          #    S     L     A   A V   V E                                                                    #
          #     SSS  L     AAAAA V   V EEE                                                                  #
          #        S L     A   A V   V E                                                                    #
          #        S L     A   A  V V  E                                                                    #
          #     SSS  LLLLL A   A   V   EEEEE                                                                #
          #                                                                                                 #
          #-------------------------------------------------------------------------------------------------#
          if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "SLAVE")
          {
            my $loMaster_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Link};

            # CurrentComperator
            my $loCurrDac_s;
            if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Sense} =~ m/VSENSE(\d)/)
            {
              $loCurrDac_s = $1;
            }

            # dacXneg
            foreach my $loDac_s ("Dac".$loCurrDac_s."neg")
            {
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loDac_s}{CurrCompFilterLen} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loMaster_s}{CurrComp}{TIME}{PhyVal};
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loDac_s}{CurrCompFilterType} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loMaster_s}{CurrComp}{TYPE}{PhyVal};
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loDac_s}{CurrCompFilterGain} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loMaster_s}{CurrComp}{GAIN}{RawVal};
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loDac_s}{CurrCompFilterResistance} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loMaster_s}{CurrComp}{SHUNT}{PhyVal};
              $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loDac_s}{CurrCompValue} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loMaster_s}{Parameter}{BSTCURMAX1}{PhyVal};
            }

            #---------------------------------------------------------------------------------------------------------------
            # F L A G S
            #---------------------------------------------------------------------------------------------------------------
            # Flag configured as OUTPUT for Slave DCDC
            my $flag = "AsyncModeEna";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag}{FlagDesc} = rba_IoExtFscDcdc_Library::Description($loUnitIdx_s, "[Slave] ".$devchseq_s." PWM request to MASTER via output pin ". $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{EnaPin});
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag}{FlagType} = "output";
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag}{FlagName} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{EnaPin};
          } #slave

          foreach my $Method_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AdrOffs}} )
          {
            $loDb_ph->{AdrOffs}{"RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_".$Method_s."_ADR_OFFS"}{Addr} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AdrOffs}{$Method_s}{Addr};

          } # method

          # provide used current comperator to rba_IoExtFscInjS
          foreach my $faultCurrent_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CommonName}{faultcurrent}})
          {
            # Generate microcde defines for rba_IoExtFscInjS which will be provided to rba_IoExtFscInjS by the common leadin function of rba_IoExtFscSrv
            my $loDac_s = $loDb_ph->{DACFBK}{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Sense}}{NEG};
            my $loName_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CommonName}{faultcurrent}{$faultCurrent_s}{Name};
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CommonLeadin}{$faultCurrent_s} = rba_IoExtFscDcdc_Library::uCodeDefines($loName_s.'_nHi', $loDac_s).
                                                                                         rba_IoExtFscDcdc_Library::uCodeDefines($loName_s.'_nLo', '_'.$loDac_s);
            # For each dac rba_IoExtFscInjS needs access rights. Because rba_IoExtFscInjS doesn't know the used dac we push the access rights to rba_IoExtFscSrv
            foreach my $loDest_s (@{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CommonName}{faultcurrent}{$faultCurrent_s}{Dest}})
            {
              rba_IoExtFscDcdc_Forward::FwdCurrCompInjs($loDb_ph, $loCfgIdx_s, $loUnitIdx_s, $loDest_s);
            }
          }

          # Forward the microcode to rba_IoExtFscSrv
          rba_IoExtFscDcdc_Forward::FwdCommonLeadin($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);

          # Forward all elements to rba_IoExtFscSrv
          foreach my $Method_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}} )
          {
            rba_IoExtFscDcdc_Forward::FwdMethod($loDb_ph, $loCfgIdx_s, $loUnitIdx_s, $Method_s);
          }
          rba_IoExtFscDcdc_Forward::FwdDiag($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);
          rba_IoExtFscDcdc_Forward::FwdFlag($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);
          rba_IoExtFscDcdc_Forward::FwdInt($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);
          rba_IoExtFscDcdc_Forward::FwdDriver($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);
          rba_IoExtFscDcdc_Forward::FwdBoostComp($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);
          rba_IoExtFscDcdc_Forward::FwdCurrComp($loDb_ph, $loCfgIdx_s, $loUnitIdx_s);
        } #units

        foreach my $Parameter_s ('DIAG', 'CERR')
        {
          $loDb_ph->{Interfaces}{$Parameter_s}{SignalType}{'GetDiag'} = 'GetDiag';
          $loDb_ph->{Interfaces}{$Parameter_s}{SignalAlias} = 'RBA_IOSIGFSC_DCDC_'.$Parameter_s;
        }

        # Add sequencer information which is forwarded for rba_IoExtFscInjs to sequencer array
        # for rba_IoExtFscSrv forwarding
        foreach my $loInjsSeq_ph (@{$loDb_ph->{Fwd4Injs}[$loCfgIdx_s]{Seq}})
        {
            push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}} , $loInjsSeq_ph;
        }

        if ($Phase_s eq "FORWARD")
        {
          rba_IoExtFscDcdc_Forward::PushToSrv($loDb_ph, \%Report_h, $loCfgIdx_s);
          rba_IoExtFscDcdc_Library::Report(\%Report_h, "LOG_R", "Pushed information for configuration set $loCfgIdx_s successfully to rba_IoExtFscSrv");
        }
      }
      foreach my $Parameter_s (sort {$b cmp $a}keys %{$loDb_ph->{PARAM}})
      {
        my $loUnitCntr_s = 0;
        my $loParamCntr_s = 0;
        foreach my $loUnitIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}})
        {
          if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} ne "SLAVE")
          {
            $loUnitCntr_s++;
            if (exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Parameter_s} and
                defined $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{$Parameter_s}
               )
            {
              $loParamCntr_s++;
            }
          }

          # Add interface for parameter
          foreach my $loItfFct_s (@{$loDb_ph->{PARAM}{$Parameter_s}{ItfFct}})
          {
            $loDb_ph->{Interfaces}{$Parameter_s.'_'.$loUnitIdx_s}{SignalType}{$loItfFct_s} = $loItfFct_s;
          }

          if (scalar @{$loDb_ph->{PARAM}{$Parameter_s}{ItfFct}} > 0)
          {
            if (exists $loDb_ph->{PARAM}{$Parameter_s}{IoSigAlias} &&
                defined $loDb_ph->{PARAM}{$Parameter_s}{IoSigAlias})
            {
              $loDb_ph->{Interfaces}{$Parameter_s.'_'.$loUnitIdx_s}{SignalAlias} = $loDb_ph->{PARAM}{$Parameter_s}{IoSigAlias}.'_'.$loUnitIdx_s;
            }
            else
            {
              $loDb_ph->{Interfaces}{$Parameter_s.'_'.$loUnitIdx_s}{SignalAlias} = 'RBA_IOSIGFSC_DCDC_'.$Parameter_s.'_'.$loUnitIdx_s;
            }
          }
        }
        if ($loParamCntr_s == $loUnitCntr_s)
        {
          $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{ParameterList}{$Parameter_s} = $Parameter_s;
        }
      }
    } #cfg sets

    if ($loDb_ph->{maxAllUnit}  != -1)
    {
      #Sort order is important. ACT must be evaluated after SETPNTVOLT.
      foreach my $Parameter_s (sort {$b cmp $a} keys %{$loDb_ph->{PARAM}})
      {
        # Add interface for parameter
        foreach my $loItfFct_s (@{$loDb_ph->{PARAM}{$Parameter_s}{ItfFct}})
        {
          $loDb_ph->{Interfaces}{$Parameter_s}{SignalType}{$loItfFct_s} = $loItfFct_s;
        }

        if (scalar @{$loDb_ph->{PARAM}{$Parameter_s}{ItfFct}} > 0)
        {
          if (exists $loDb_ph->{PARAM}{$Parameter_s}{IoSigAlias} &&
              defined $loDb_ph->{PARAM}{$Parameter_s}{IoSigAlias})
          {
            $loDb_ph->{Interfaces}{$Parameter_s}{SignalAlias} = $loDb_ph->{PARAM}{$Parameter_s}{IoSigAlias};
          }
          else
          {
            $loDb_ph->{Interfaces}{$Parameter_s}{SignalAlias} = 'RBA_IOSIGFSC_DCDC_'.$Parameter_s;
          }
        }
      }

      rba_IoExtFscDcdc_Forward::FwdInterface($loDb_ph);
      if ($Phase_s eq "FORWARD")
      {
        rba_IoExtFscDcdc_Forward::PushToIoSigFsc($loDb_ph, \%Report_h);
      }
    }
  }
  else
  {
    $loDb_ph->{maxAllUnit} = -1;
  }
  conf_process::Log("End $loDb_ph->{COMP_CC}_EvalConfig");
}

########################################################################################################################
#
# CfgCheckGeneral
#
# This routine checks general section of configuration
#
# \param   [0]  Pointer to database
#          [1]  Pointer to configuration hash
#
########################################################################################################################
sub CfgCheckGeneral
{
  my $loDb_ph = $_[0];
  my $loEcuc_ph     = $_[1];

  #---------------------------------------------------------------------------------------------------------------------
  # check config container ( at this point this containers must be available )
  #---------------------------------------------------------------------------------------------------------------------
  if (!(exists $loEcuc_ph->{rba_IoExtFscDcdc_General}))
  {
    rba_IoExtFscDcdc_Library::ErrMsg(undef,                                                ### error
                                     undef,                                                ### error
                                     "ARXML-Container rba_IoExtFscDcdc_General is missing" ### error
                                    );
  }

  #---------------------------------------------------------------------------------------------------------------------
  # check general container( at this point this containers must be available )
  #---------------------------------------------------------------------------------------------------------------------
  if (!(exists $loEcuc_ph->{rba_IoExtFscDcdc_General}{rba_IoExtFscDcdc_DevErrorDetect}))
  {
    rba_IoExtFscDcdc_Library::ErrMsg(undef,                                               ### error
                                     undef,                                               ### error
                                     "XML-Tag rba_IoExtFscDcdc_DevErrorDetect is missing" ### error
                                    );
  }
  $loDb_ph->{CfgSetIndep}{devErrorDetect} = $loEcuc_ph->{rba_IoExtFscDcdc_General}{rba_IoExtFscDcdc_DevErrorDetect}{content};

  #---------------------------------------------------------------------------------------------------------------------
  if (!(exists $loEcuc_ph->{rba_IoExtFscDcdc_General}{rba_IoExtFscDcdc_VersionInfoApi}))
  {
    rba_IoExtFscDcdc_Library::ErrMsg(undef,                                               ### error
                                     undef,                                               ### error
                                     "XML-Tag rba_IoExtFscDcdc_VersionInfoApi is missing" ### error
                                    );
  }
  $loDb_ph->{CfgSetIndep}{versionInfoApi} = $loEcuc_ph->{rba_IoExtFscDcdc_General}{rba_IoExtFscDcdc_VersionInfoApi}{content};

  if ('FORWARD' eq $Phase_s)
  {
    rba_IoExtFscDcdc_Library::Report(\%Report_h, "GENERALCFG_R", "+----------------------------------------------------------------------------------------------------------");
    rba_IoExtFscDcdc_Library::Report(\%Report_h, "GENERALCFG_R", "| General configuration parameters");
    rba_IoExtFscDcdc_Library::Report(\%Report_h, "GENERALCFG_R", "+----------------------------------------------------------------------------------------------------------");
    rba_IoExtFscDcdc_Library::Report(\%Report_h, "GENERALCFG_R", "| Development error detection: ".$loDb_ph->{CfgSetIndep}{devErrorDetect});
    rba_IoExtFscDcdc_Library::Report(\%Report_h, "GENERALCFG_R", "| Version info API: ".$loDb_ph->{CfgSetIndep}{versionInfoApi});
    rba_IoExtFscDcdc_Library::Report(\%Report_h, "GENERALCFG_R", "+----------------------------------------------------------------------------------------------------------");
  }
}

########################################################################################################################
#
# CfgCheckHW
#
# This routine checks the HW section of a configuration set
#
# \param   [0]  Pointer to database
#          [1]  Pointer to hw configuration
#          [2]  Index of current configuration set
#
########################################################################################################################
sub CfgCheckHW
{
  my $loDb_ph    = $_[0];
  my $loHW_ph    = $_[1];
  my $loCfgIdx_s = $_[2];

  my $Seq_s = $loHW_ph->{rba_IoExtFscDcdc_HwConf__KEY}{content};

  # check number of DCDC per sequencer (must be 1)
  # The check is required because this container is an array although we do not need this.
  # But this is necessary to be able to take the same container format like other fsc components
  if (scalar @{$loHW_ph->{rba_IoExtFscDcdc_HwConfSignal}} != 1)
  {
    rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},                          ### error
                                     undef,                                                               ### error
                                     "Only one DCDC per sequencer allowed",                               ### error
                                     " ",                                                                 ### error
                                     "Sequencer  :".$Seq_s,                                               ### error
                                     "DCDC count :".(scalar @{$loHW_ph->{rba_IoExtFscDcdc_HwConfSignal}}) ### error
                                    );
  }

  # loop over all dcdc
  foreach my $currentDcdc_ph (sort {$a->{rba_IoExtFscDcdc_HwConfSignal__KEY}{content} cmp $b->{rba_IoExtFscDcdc_HwConfSignal__KEY}{content}} @{$loHW_ph->{rba_IoExtFscDcdc_HwConfSignal}})
  {
    #-------------------------------------------------------------------------------------------------------------------
    # get name of the HW Conf (is available)
    #-------------------------------------------------------------------------------------------------------------------
    $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignal__KEY}{content} =~ m/DCDC(\d+)/;
    my $loUnitIdx_s = $1;
    @{$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{UsedUnits}}[$loUnitIdx_s] = $loUnitIdx_s;
    $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{numUnit}++;

    #-------------------------------------------------------------------------------------------------------------------
    # detect number of involved devices - by searching the highest device number
    #-------------------------------------------------------------------------------------------------------------------
    if ($loUnitIdx_s > $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit})
    {
      $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit} = $loUnitIdx_s;
    }
    if ($loUnitIdx_s > $loDb_ph->{maxAllUnit})
    {
      $loDb_ph->{maxAllUnit} = $loUnitIdx_s;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # read LsFet of the HW Conf ( not for Slave)
    #-------------------------------------------------------------------------------------------------------------------
    my $LsFet_s  =  "None";
    if (exists $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalLSFet})
    {
      if (!($currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalLSFet}{content} =~ m/LS[7-8]/))
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},            ### error
                                       $loUnitIdx_s,                                            ### error
                                       "rba_IoExtFscDcdc_HwConfSignalLSFet is invalid",         ### error
                                       " ",                                                     ### error
                                       "RULES",                                                 ### error
                                       "Sequencer :".$Seq_s                                     ### error
                                      );
      }
      $LsFet_s  =  $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalLSFet}{content};
    }

    #-------------------------------------------------------------------------------------------------------------------
    # read Sense (must be available)
    #-------------------------------------------------------------------------------------------------------------------
    if (!(exists $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalSense}) or
        !($currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalSense}{content} =~ m/VSENSE[4-6]/)
        )
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},              ### error
                                       $loUnitIdx_s,                                            ### error
                                       "rba_IoExtFscDcdc_HwConfSignalSense missing or invalid", ### error
                                       " ",                                                     ### error
                                       "RULES",                                                 ### error
                                       "Sequencer :".$Seq_s                                     ### error
                                      );
    }
    my $Sense_s  =  $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalSense}{content};


    #-------------------------------------------------------------------------------------------------------------------
    # read StatePin (optional only for resonant converter with external voltage divider / comparator)
    #-------------------------------------------------------------------------------------------------------------------
    my $StatePin_s = "None";
    if (exists $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalState})
    {
      $StatePin_s  =  $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalState}{content};
    }

    #-------------------------------------------------------------------------------------------------------------------
    # read EnablePin (optional only for Master/Slave)
    #-------------------------------------------------------------------------------------------------------------------
    my $EnablePin_s = "None";
    if (exists $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalEnable})
    {
      $EnablePin_s  =  $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalEnable}{content};
    }

    #-------------------------------------------------------------------------------------------------------------------
    #  detect DCDC mode (depends on Config of the ENAPIN and LSFET)
    #-------------------------------------------------------------------------------------------------------------------
    my $Mode_s;
    if ($EnablePin_s eq "None" )
    {
      $Mode_s = "BASIC";
    }
    else
    {
      if ( $LsFet_s =~ "None" )
      {
        $Mode_s = "SLAVE";
      }
      else
      {
        $Mode_s = "MASTER";
      }
    }

    my $Link_s  = "None";
    if ($Mode_s eq "MASTER")
    {
      #-------------------------------------------------------------------------------------------------------------------
      # read link (must be available for master)
      #-------------------------------------------------------------------------------------------------------------------
      if (!(exists $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalLnkSig}) or
          !(defined $currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalLnkSig})
          )
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},               ### error
                                         $loUnitIdx_s,                                             ### error
                                         "rba_IoExtFscDcdc_HwConfSignalLnkSig missing or invalid", ### error
                                         " ",                                                      ### error
                                         "RULES",                                                  ### error
                                         "Sequencer :".$Seq_s                                      ### error
                                        );
      }

      my $linkedSlaveCnt_s = 0;
      foreach my $loLinkSig_s (@{$currentDcdc_ph->{rba_IoExtFscDcdc_HwConfSignalLnkSig}})
      {
        if ($loLinkSig_s->{content} =~ m/DCDC(\d+)/)
        {
          $linkedSlaveCnt_s++;
          $Link_s  =  $1;
        }
      }
      if ($linkedSlaveCnt_s != 1)
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},               ### error
                                         $loUnitIdx_s,                                             ### error
                                         "rba_IoExtFscDcdc_HwConfSignalLnkSig missing or invalid", ### error
                                         " ",                                                      ### error
                                         "RULES",                                                  ### error
                                         "Sequencer :".$Seq_s                                      ### error
                                        );
      }
    }


    #-------------------------------------------------------------------------------------------------------------------
    #  store config data
    #-------------------------------------------------------------------------------------------------------------------
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{DevChSeq} = $Seq_s;
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{LsFet}    = $LsFet_s;              # None for SLAVE
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Sense}    = $Sense_s;
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{EnaPin}   = $EnablePin_s;          # None for BASIC
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{StatePin} = $StatePin_s;           # None for async mode
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode}     = $Mode_s;
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Link}     = $Link_s;               # None for BASIC and SLAVE
  }
}

########################################################################################################################
#
# CfgCheckInterrupt
#
# This routine checks the interrupt section of configuration set
#
# \param   [0]  Pointer to database
#          [1]  Pointer to interrupt configuration hash
#          [2]  Index of current configuration set
#
########################################################################################################################
sub CfgCheckInterrupt
{
  my $loDb_ph = $_[0];
  my $loDcdc_ph     = $_[1];
  my $loCfgIdx_s    = $_[2];

  my $Interrupt_s = $loDcdc_ph->{rba_IoExtFscDcdc_Interrupt__KEY}{content};

  if (!(($Interrupt_s eq "CRC")   ||
        ($Interrupt_s eq "SPI")   ||
        ($Interrupt_s eq "DRVEN")
       )
     )
  {
    rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},       ### error
                                     undef,                                            ### error
                                     "rba_IoExtFscDcdc_Interrupt hold wrong value",    ### error
                                     " ",                                              ### error
                                     "please use CRC, SPI,",                           ### error
                                     "           DRVEN",                               ### error
                                     "Interrupt: ".$Interrupt_s                        ### error
                                    );
  }

  #---------------------------------------------------------------------------------------------------------------------
  # get callback config if available
  #---------------------------------------------------------------------------------------------------------------------
  if (!(exists $loDcdc_ph->{rba_IoExtFscDcdc_InterruptCallbackFunction}) || ($loDcdc_ph->{rba_IoExtFscDcdc_InterruptCallbackFunction}{content} eq ''))
  {
    rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},                    ### error
                                     undef,                                                         ### error
                                     "rba_IoExtFscDcdc_InterruptCallbackFunction missing or empty", ### error
                                     " ",                                                           ### error
                                     "Interrupt: ".$Interrupt_s                                     ### error
                                    );
  }
  my $Callback_s =  $loDcdc_ph->{rba_IoExtFscDcdc_InterruptCallbackFunction}{content};

  if (!(exists $loDcdc_ph->{rba_IoExtFscDcdc_InterruptCallbackHeaderfile}) || ($loDcdc_ph->{rba_IoExtFscDcdc_InterruptCallbackHeaderfile}{content} eq ''))
  {
    rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},                      ### error
                                     undef,                                                           ### error
                                     "rba_IoExtFscDcdc_InterruptCallbackHeaderfile missing or empty", ### error
                                     " ",                                                             ### error
                                     "Interrupt: ".$Interrupt_s                                       ### error
                                    );
  }
  my $File_s =  $loDcdc_ph->{rba_IoExtFscDcdc_InterruptCallbackHeaderfile}{content};

  #---------------------------------------------------------------------------------------------------------------------
  # add check interrupt to each device of the config set
  #---------------------------------------------------------------------------------------------------------------------
  foreach my $loUnitIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}})
  {
    if ((exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$Interrupt_s}) &&
        (($Callback_s  ne $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$Interrupt_s}{Func}) ||
         ($File_s      ne $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$Interrupt_s}{File})
        )
       )
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},       ### error
                                       $loUnitIdx_s,                                     ### error
                                       "interrupt already configured with other values", ### error
                                       " ",                                              ### error
                                       "please remove one configuration",                ### error
                                       "or",                                             ### error
                                       "align them",                                     ### error
                                       " ",                                              ### error
                                       "Interrupt: ".$Interrupt_s,                       ### error
                                       " ",                                              ### error
                                       "new configuration",                              ### error
                                       "Callback : ".$Callback_s,                        ### error
                                       "File     : ".$File_s,                            ### error
                                       " ",                                              ### error
                                       "existing configuration",                         ### error
                                       "Callback : ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$Interrupt_s}{Func},
                                       "File     : ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$Interrupt_s}{File}
                                      );
    }
    #-------------------------------------------------------------------------------------------------------------------
    # add values
    #-------------------------------------------------------------------------------------------------------------------
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$Interrupt_s}{Func} = $Callback_s;
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$Interrupt_s}{File} = $File_s;
  }
}

########################################################################################################################
#
# CfgCheckSignal
#
# This routine checks the signal section of a configuration set
#
# \param   [0]  Pointer to database
#          [1]  Pointer to signal configuration hash
#          [2]  Index of current configuration set
#
########################################################################################################################
sub CfgCheckSignal
{
  my $loDb_ph    = $_[0];
  my $loDcdc_ph  = $_[1];
  my $loCfgIdx_s = $_[2];

  my $loUnitIdx_s;

  # Check if unit/signal name is valid
  if ($loDcdc_ph->{rba_IoExtFscDcdc_Signal__KEY}{content} =~ m/DCDC(\d+)/)
  {
    $loUnitIdx_s = $1;
  }
  else
  {
    rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},                             ### error
                                     undef,                                                                  ### error
                                     "rba_IoExtFscDcdc_Signal__KEY does not match nameing convention DCDCx", ### error
                                     " ",                                                                    ### error
                                     "Parameter: ".$loDcdc_ph->{rba_IoExtFscDcdc_Signal__KEY}{content},      ### error
                                    );
  }

  # Check if rba_IoExtFscDcdc_HwConfSignal assigned to this signal is found
  if (!(exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}))
  {
    rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},                             ### error
                                     $loUnitIdx_s,                                                           ### error
                                     "found rba_IoExtFscDcdc_Signal container, but",                         ### error
                                     "rba_IoExtFscDcdc_HwConfSignal is missing",                             ### error
                                     " ",                                                                    ### error
                                     "Parameter: ".$loDcdc_ph->{rba_IoExtFscDcdc_Signal__KEY}{content},      ### error
                                    );
  }

  if ( exists $loDcdc_ph->{rba_IoExtFscDcdc_SignalPara} )
  {
    my $loParamStore_s = 'Parameter';
    if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "SLAVE")
    {
      $loParamStore_s = 'ParameterSlave';
    }

    foreach my $currentPara_ph (sort {$a->{rba_IoExtFscDcdc_SignalPara__KEY}{content} cmp $b->{rba_IoExtFscDcdc_SignalPara__KEY}{content}} @{$loDcdc_ph->{rba_IoExtFscDcdc_SignalPara}})
    {
      #-----------------------------------------------------------------------------------------------------------------
      # get name of the parameter (is available)
      #-----------------------------------------------------------------------------------------------------------------
      my $Name_s    = $currentPara_ph->{rba_IoExtFscDcdc_SignalPara__KEY}{content};
      if (!(exists $loDb_ph->{PARAM}{$Name_s}))
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},           ### error
                                         $loUnitIdx_s,                                         ### error
                                         "rba_IoExtFscDcdc_SignalPara__KEY holds wrong value", ### error
                                         " ",                                                  ### error
                                         "Parameter: ".$Name_s                                 ### error
                                        );
      }

      #-----------------------------------------------------------------------------------------------------------------
      # get value of the parameter (must be available)
      #-----------------------------------------------------------------------------------------------------------------
      if (!(exists $currentPara_ph->{rba_IoExtFscDcdc_SignalParaValue}))
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},       ### error
                                         $loUnitIdx_s,                                     ### error
                                         "rba_IoExtFscDcdc_SignalParaValue missing",       ### error
                                         " ",                                              ### error
                                         "Parameter: ".$Name_s                             ### error
                                        );
      }
      my $PhyVal_s   = $currentPara_ph->{rba_IoExtFscDcdc_SignalParaValue}{content};
      #-----------------------------------------------------------------------------------------------------------------
      # get category of the parameter (must be available)
      #-----------------------------------------------------------------------------------------------------------------
      if (!(exists $currentPara_ph->{rba_IoExtFscDcdc_SignalParaCategory}))
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},       ### error
                                         $loUnitIdx_s,                                     ### error
                                         "rba_IoExtFscDcdc_SignalParaCategory missing",    ### error
                                         " ",                                              ### error
                                         "Parameter: ".$Name_s                             ### error
                                        );
      }
      my $Categoy_s = $currentPara_ph->{rba_IoExtFscDcdc_SignalParaCategory}{content};

      #-----------------------------------------------------------------------------------------------------------------
      # get callback config (optional)
      #-----------------------------------------------------------------------------------------------------------------
      my $Callback_s = "NULL_PTR";   #default
      my $File_s     = "none";   #default

      if (exists $currentPara_ph->{rba_IoExtFscDcdc_SignalParaCallbackHeaderfile})
      {
        if (!(exists $currentPara_ph->{rba_IoExtFscDcdc_SignalParaCallbackFunction}))
        {
          rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},               ### error
                                           $loUnitIdx_s,                                             ### error
                                           "rba_IoExtFscDcdc_SignalParaCallbackFunction missing",    ### error
                                           " ",                                                      ### error
                                           "please configure the callback function ",                ### error
                                           "or remove the configured include file",                  ### error
                                           " ",                                                      ### error
                                           "SIGNAL ",                                                ### error
                                           "Parameter: ".$Name_s                                     ### error
                                          );
        }
      }

      if (exists $currentPara_ph->{rba_IoExtFscDcdc_SignalParaCallbackFunction})
      {
        $Callback_s = $currentPara_ph->{rba_IoExtFscDcdc_SignalParaCallbackFunction}{content};

        if (!(exists $currentPara_ph->{rba_IoExtFscDcdc_SignalParaCallbackHeaderfile}))
        {
          rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},               ### error
                                           $loUnitIdx_s,                                             ### error
                                           "rba_IoExtFscDcdc_SignalParaCallbackHeaderfile missing",  ### error
                                           " ",                                                      ### error
                                           "please configure the include file which",                ### error
                                           "hold the extern decleration of the used",                ### error
                                           "callback function",                                      ### error
                                           " ",                                                      ### error
                                           "SIGNAL ",                                                ### error
                                           "Parameter: ".$Name_s,                                    ### error
                                           "Callback : ".$Callback_s                                 ### error
                                          );
        }
        $File_s = $currentPara_ph->{rba_IoExtFscDcdc_SignalParaCallbackHeaderfile}{content};
      }

      #-----------------------------------------------------------------------------------------------------------------
      # check values if parameter configured before with other values
      #-----------------------------------------------------------------------------------------------------------------
      if ((exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s})  &&
          (($PhyVal_s    != $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{PhyVal}) ||
           ($Categoy_s   ne $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{Category}) ||
           ($Callback_s  ne $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{Callback}) ||
           ($File_s      ne $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{File})
          )
         )
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},       ### error
                                         $loUnitIdx_s,                                     ### error
                                         "parameter already configured with other values", ### error
                                         " ",                                              ### error
                                         "please remove one configuration",                ### error
                                         "or",                                             ### error
                                         "align them",                                     ### error
                                         " ",                                              ### error
                                         "Parameter:".$Name_s,                             ### error
                                         " ",                                              ### error
                                         "new configuration",                              ### error
                                         "Value    : ".$PhyVal_s,                          ### error
                                         "Category : ".$Categoy_s,                         ### error
                                         "Callback : ".$Callback_s,                        ### error
                                         "File     : ".$File_s,                            ### error
                                         " ",                                              ### error
                                         "existing configuration",                         ### error
                                         "Value    : ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{PhyVal},
                                         "Category : ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{Category},
                                         "Callback : ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{Callback},
                                         "File     : ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{File}
                                        );
      }
      #-----------------------------------------------------------------------------------------------------------------
      # add values
      #-----------------------------------------------------------------------------------------------------------------
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{PhyVal}   = $PhyVal_s;
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{Category} = $Categoy_s;
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{Callback} = $Callback_s;
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$Name_s}{File}     = $File_s;
    } # foreach
  } # if

  #---------------------------------------------------------------------------------------------------------------------
  # check common names
  #---------------------------------------------------------------------------------------------------------------------
  if (exists $loDcdc_ph->{rba_IoExtFscDcdc_SignalCommonName})
  {
    foreach my $loSignalCommonName_ph (@{$loDcdc_ph->{rba_IoExtFscDcdc_SignalCommonName}})
    {
      if (!(exists $loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonName__KEY}{content}) or
          !(defined $loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonName__KEY}{content}) or
          ($loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonName__KEY}{content} eq '')
         )
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},                ### error
                                         $loUnitIdx_s,                                              ### error
                                         "rba_IoExtFscDcdc_SignalCommonName__KEY missing or empty", ### error
                                         " ",                                                       ### error
                                         "please configure the configuration tag"                   ### error
                                        );
      }
      my $loCommonName_s = $loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonName__KEY}{content};

      if (!(exists $loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonNameType}) or
          !(defined $loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonNameType}))
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},       ### error
                                         $loUnitIdx_s,                                     ### error
                                         "rba_IoExtFscDcdc_SignalCommonNameType missing",  ### error
                                         " ",                                              ### error
                                         "please configure the configuration tag"          ### error
                                        );
      }
      my $loCommonNameType_s = $loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonNameType}{content};

      # if more than one request type is supported a cross check has to be done
      if ($loCommonNameType_s ne "faultcurrent")
      {
        rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},              ### error
                                         $loUnitIdx_s,                                            ### error
                                         "rba_IoExtFscDcdc_SignalCommonNameType has wrong value", ### error
                                         "wrong     :".$loCommonNameType_s,                       ### error
                                         " ",                                                     ### error
                                         "Allowed   : faultcurrent"                               ### error
                                        );
      }
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CommonName}{$loCommonNameType_s}{$loCommonName_s}{Name} = $loCommonName_s;

      if ($loCommonNameType_s eq "faultcurrent")
      {
        if (!(exists $loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonNameDest}) or
            !(defined $loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonNameDest}))
        {
          rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},         ### error
                                           $loUnitIdx_s,                                       ### error
                                           "rba_IoExtFscDcdc_SignalCommonNameDest is missing", ### error
                                           " ",                                                ### error
                                           "please configure the configuration tag"            ### error
                                          );
        }

        if (1 > scalar @{$loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonNameDest}})
        {
          rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},              ### error
                                           $loUnitIdx_s,                                            ### error
                                           "rba_IoExtFscDcdc_SignalCommonNameDest has no elements", ### error
                                           " ",                                                     ### error
                                           "please configure the configuration tag / elements"      ### error
                                          );
        }

        foreach my $loCommonNameDest_ph (@{$loSignalCommonName_ph->{rba_IoExtFscDcdc_SignalCommonNameDest}})
        {
          push (@{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CommonName}{$loCommonNameType_s}{$loCommonName_s}{Dest}}, $loCommonNameDest_ph->{content});
        }
      }
    }

    if (1 != scalar keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CommonName}{faultcurrent}})
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},                                                       ### error
                                       $loUnitIdx_s,                                                                                     ### error
                                       "Wrong number of communication request (rba_IoExtFscDcdc_SignalCommonName) of type faultcurrent", ### error
                                       " ",                                                                                              ### error
                                       "please add/remove a configuration tag"                                                           ### error
                                      );
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # add the DCDC specific Currcomp and check them
  #---------------------------------------------------------------------------------------------------------------------
  if (exists $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp})
  {
    #-------------------------------------------------------------------------------------------------------------------
    # get type
    #-------------------------------------------------------------------------------------------------------------------
    if (!(exists $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrCompFilterType}))
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},          ### error
                                       $loUnitIdx_s,                                        ### error
                                       "rba_IoExtFscDcdc_SignalCurrCompFilterType missing", ### error
                                       " ",                                                 ### error
                                       "please configure the configuration tag"             ### error
                                      );
    }
    my $TypePhyVal_s = $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrCompFilterType}{content};
    if ((!($TypePhyVal_s =~ m/reset/)) && (!($TypePhyVal_s =~ m/decrease/)))
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},                    ### error
                                       $loUnitIdx_s,                                                  ### error
                                       "rba_IoExtFscDcdc_SignalCurrCompFilterType  hold wrong value", ### error
                                       "wrong     :".$TypePhyVal_s,                                   ### error
                                       " ",                                                           ### error
                                       "Allowed   : reset,decrease",                                  ### error
                                      );
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get time
    #-------------------------------------------------------------------------------------------------------------------
    if (!(exists $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrCompFilterLen}))
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},         ### error
                                       $loUnitIdx_s,                                       ### error
                                       "rba_IoExtFscDcdc_SignalCurrCompFilterLen missing", ### error
                                       " ",                                                ### error
                                       "please configure the configuration tag"            ### error
                                       );
    }
    my $TimePhyVal_s = $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrCompFilterLen}{content};

    #-------------------------------------------------------------------------------------------------------------------
    # get gain
    #-------------------------------------------------------------------------------------------------------------------
    my $GainPhyVal_s;
    my $GainRawVal_s;
    if (!(exists $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrCompGain}))
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},       ### error
                                       $loUnitIdx_s,                                     ### error
                                       "rba_IoExtFscDcdc_SignalCurrCompGain missing",    ### error
                                       " ",                                              ### error
                                       "please configure the configuration tag"          ### error
                                      );
    }
    if ($loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrCompGain}{content} =~ m/^a_(\d{1,2})_(\d{1,2})$/)
    {
      $GainPhyVal_s = $1.".".$2;
      $GainRawVal_s = $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrCompGain}{content};
    }
    else
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},                ### error
                                       $loUnitIdx_s,                                              ### error
                                       "rba_IoExtFscDcdc_SignalCurrCompGain  hold wrong value",   ### error
                                       " ",                                                       ### error
                                       "wrong content  :".$loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrCompGain}{content},
                                       " ",                                                       ### error
                                       "Please use the official config tool. This will give you", ### error
                                       "a selection of possible values"                           ### error
                                      );
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get shunt
    #-------------------------------------------------------------------------------------------------------------------
    if (!(exists $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrcompResistance}))
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},          ### error
                                       $loUnitIdx_s,                                        ### error
                                       "rba_IoExtFscDcdc_SignalCurrcompResistance missing", ### error
                                       " ",                                                 ### error
                                       "please configure the configuration tag"             ### error
                                      );
    }
    my $ShuntPhyVal_s = $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp}{rba_IoExtFscDcdc_SignalCurrcompResistance}{content};

    #-------------------------------------------------------------------------------------------------------------------
    # check if parameter configured before with other values
    #-------------------------------------------------------------------------------------------------------------------
    if ((exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}) &&
        (($TimePhyVal_s  ne $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TIME}{PhyVal}) ||   # string 5 bit format
         ($TypePhyVal_s  ne $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TYPE}{PhyVal}) ||   # string 1 bit format
         ($GainPhyVal_s  != $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{PhyVal}) ||   # value
         ($ShuntPhyVal_s != $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal})     # value
        )
       )
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},       ### error
                                       $loUnitIdx_s,                                     ### error
                                       "currcomp already configured with other values",  ### error
                                       " ",                                              ### error
                                       "please remove one configuration",                ### error
                                       "or",                                             ### error
                                       "align them",                                     ### error
                                       " ",                                              ### error
                                       "new configuration",                              ### error
                                       "Time     :".$TimePhyVal_s,                       ### error
                                       "Type     :".$TypePhyVal_s,                       ### error
                                       "Gain     :".$GainPhyVal_s,                       ### error
                                       "Shunt    :".$ShuntPhyVal_s,                      ### error
                                       " ",                                              ### error
                                       "existing configuration",                         ### error
                                       "Value    :".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TIME}{PhyVal},
                                       "Category :".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TYPE}{PhyVal},
                                       "Callback :".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{PhyVal},
                                       "File     :".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal}
                                      );
    }
    #-------------------------------------------------------------------------------------------------------------------
    # add values
    #-------------------------------------------------------------------------------------------------------------------
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TIME}{PhyVal}  = $TimePhyVal_s;
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TYPE}{PhyVal}  = $TypePhyVal_s;
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{PhyVal}  = $GainPhyVal_s;
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{RawVal}  = $GainRawVal_s;
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal} = $ShuntPhyVal_s;
  } # if ( exists $loDcdc_ph->{rba_IoExtFscDcdc_SignalCurrComp})
  else
  {
    if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} ne "SLAVE")
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name},       ### error
                                       $loUnitIdx_s,                                     ### error
                                       "rba_IoExtFscDcdc_SignalCurrComp missing",        ### error
                                       " ",                                              ### error
                                       "please configure the configuration container"    ### error
                                      );
    }
  }
}

########################################################################################################################
#
# CfgCheckParameter
#
# This routine checks the parameter section of a configuration set
#
# \param   [0]  Pointer to database
#          [1]  Pointer to signal configuration hash
#          [2]  Index of current configuration set
#
########################################################################################################################
sub CfgCheckParameter
{
  my $loDb_ph = $_[0];
  my $loCfgIdx_s    = $_[1];
  my $loUnitIdx_s   = $_[2];
  my $loParameter_s = $_[3];

  # Basic / master parameters are stored in parameter section in database
  my $loParamStore_s = 'Parameter';
  if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "SLAVE")
  {
    # Slave parameters are stored in specific slave parameter section in database
    $loParamStore_s = 'ParameterSlave';
  }

  # Check  if parameter category is correct and if the value is inside the correct range
  if ((!(exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}))
     )
  {
    # Special handling for internal parameters: Internal parameters are derived from configurable parameters and don't lead to a user identifyable abort
    # Special handling for optional parameters: Optional parameters are only checked if configured. If functionality is used which needs those parameters
    # the script will abort in a later stage.
    if (((!(exists $loDb_ph->{PARAM}{$loParameter_s}{Internal})) && 
          ((!(exists $loDb_ph->{PARAM}{$loParameter_s}{Mandatory})) ||
          (exists $loDb_ph->{PARAM}{$loParameter_s}{Mandatory} && $loDb_ph->{PARAM}{$loParameter_s}{Mandatory} ne "false"))) ||
        ((exists $loDb_ph->{PARAM}{$loParameter_s}{Internal} && $loDb_ph->{PARAM}{$loParameter_s}{Internal} ne "true") &&
          ((!(exists $loDb_ph->{PARAM}{$loParameter_s}{Mandatory})) ||
          (exists $loDb_ph->{PARAM}{$loParameter_s}{Mandatory} && $loDb_ph->{PARAM}{$loParameter_s}{Mandatory} ne "false"))) ||
        ((!(exists $loDb_ph->{PARAM}{$loParameter_s}{Mandatory})) ||
         (exists $loDb_ph->{PARAM}{$loParameter_s}{Mandatory} && $loDb_ph->{PARAM}{$loParameter_s}{Mandatory} ne "false"))
    )
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                                                                    ### error
                                       $loUnitIdx_s,                                                                                                   ### error
                                       "parameter ".$loParameter_s." missing",                                                                         ### error
                                       " ",                                                                                                            ### error
                                       "Parameter: ".$loParameter_s                                                                                    ### error
                                      );
    }
  }
  else
  {
    # Check  if parameter category is correct and if the value is inside the correct range
    if (($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{Category} ne $loDb_ph->{PARAM}{$loParameter_s}{Category}) ||
      (exists $loDb_ph->{PARAM}{$loParameter_s}{Min} &&
       ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal} < $loDb_ph->{PARAM}{$loParameter_s}{Min})
      ) ||
      (exists $loDb_ph->{PARAM}{$loParameter_s}{Max} &&
       ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal} > $loDb_ph->{PARAM}{$loParameter_s}{Max})
      ) ||
      (exists $loDb_ph->{PARAM}{$loParameter_s}{Values} &&
       (!exists $loDb_ph->{PARAM}{$loParameter_s}{Values}{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal}})
      )
    )
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                                                                    ### error
                                       $loUnitIdx_s,                                                                                                   ### error
                                       "parameter ".$loParameter_s." missing, not ".$loDb_ph->{PARAM}{$loParameter_s}{Category},                       ### error
                                       "or value out of range",                                                                                        ### error
                                       "Value: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal},       ### error
                                       " ",                                                                                                            ### error
                                       "Parameter: ".$loParameter_s                                                                                    ### error
                                      );
    }
  
    # Check callback includes
    if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{File} ne "none")
    {
      my $locFile_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{File};
      $loDb_ph->{CfgSetIndep}{callbackIncludes}{$locFile_s} = $locFile_s;
    }

    # Conversions of the different parameter types
    # Type voltage applies to setpntvoltage
    if ($loDb_ph->{PARAM}{$loParameter_s}{Type} eq "VOLTAGE")
    {
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} =
        rba_IoExtFscSrv_Library::mVBoost2DacVal($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal});
    }
    # Type act applies to ACT interface
    elsif ($loDb_ph->{PARAM}{$loParameter_s}{Type} eq "ACT")
    {
      # Compare of ACT values is only done after first unit of config set is evaluated, because we compare with the first value
      if (exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{ACT} and defined $loDb_ph->{CfgSets}{$loCfgIdx_s}{ACT})
      {
        # This check is done because ACT hast to be equal for all signals because it is bit coded and therefore can be seen as a global parameter
        if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{ACT} != $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal})
        {
          rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                                                                    ### error
                                           $loUnitIdx_s,                                                                                                   ### error
                                           "parameter ".$loParameter_s." must be identical for all signals",                                               ### error
                                           "Value: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal},       ### error
                                           "Existing value: ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{ACT},                                                       ### error
                                           " ",                                                                                                            ### error
                                           "Parameter: ".$loParameter_s                                                                                    ### error
                                          );
        }
      }
      # First unit, store its ACT value in the internal database
      else
      {
        $loDb_ph->{CfgSets}{$loCfgIdx_s}{ACT} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal};
      }

      # Convert bit coded ACT value into control register representation
      if(($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal} & (1 << $loUnitIdx_s)) == (1 << $loUnitIdx_s))
      {
        $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} = 0; # ACT = 1
      }
      else
      {
        $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} = 1; # ACT = 0
      }
    }
    # Type applies to all current related parameters
    elsif ($loDb_ph->{PARAM}{$loParameter_s}{Type} eq "CURRENT")
    {
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} =
        rba_IoExtFscSrv_Library::mA2Dac8Val($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal},
                                            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal},
                                            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{PhyVal}*1000
                                           );
    }
    # Special current: current which is evaluated by rba_IoExtFscInjS
    elsif ($loDb_ph->{PARAM}{$loParameter_s}{Type} eq "BOOSTCURRENT")
    {
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} =
        rba_IoExtFscSrv_Library::mABoost2Dac4Val($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal},
                                                 $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal}
                                                );
    }
    # Type is used for timing related parameters
    elsif ($loDb_ph->{PARAM}{$loParameter_s}{Type} eq "TIME")
    {
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} =
      int(((rba_IoExtFscSrv_Library::GetSequencerClock() * $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal} ) / 1000 ) - 1);
      if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} < 0)
      {
        $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} = 0;
      }
    }
    # Type is used to convert from ns to ms
    elsif ($loDb_ph->{PARAM}{$loParameter_s}{Type} eq "TIME_MS")
    {
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} =
      int(($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal} ) / 1000000 );
    }
    # Type applies to timer related timings
    elsif ($loDb_ph->{PARAM}{$loParameter_s}{Type} eq "TIM_TIME")
    {
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} =
       rba_IoExtFscSrv_Library::us2TimerTicksPreScaler(($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal} / 1000),
         $loDb_ph->{PARAM}{$loParameter_s}{Prescaler});
    }
    # Enumeration type
    elsif ($loDb_ph->{PARAM}{$loParameter_s}{Type} eq "ENUM")
    {
      $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{RegVal} =
        $loDb_ph->{PARAM}{$loParameter_s}{Values}{
          $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{$loParamStore_s}{$loParameter_s}{PhyVal}
        };
    }
    # Parameter type not supported
    else
    {
      rba_IoExtFscDcdc_Library::ErrMsg(undef,                                                            ### error
                                       undef,                                                            ### error
                                       "Unknown parameter type ".$loDb_ph->{PARAM}{$loParameter_s}{Type} ### error
                                      );
    }
  }
}

########################################################################################################################
#
# RegBasicMaster
#
# This routine calculates the register values for a configuration set and a unit in basic or master mode
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub RegBasicMaster
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  # Driver
  my $loLsFet_s = uc($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{LsFet});
  if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{DRVENCTRL}{PhyVal} == 0)
  {
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{$loLsFet_s}{DriverDisDrvEn} = "yes";
  }
  else
  {
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{$loLsFet_s}{DriverDisDrvEn} = "no";
  }

  $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{$loLsFet_s}{DriverSlewRising} = 'e_'.$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SLEWRLSON}{PhyVal};
  $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{$loLsFet_s}{DriverSlewFalling} = 'e_'.$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SLEWRLSOFF}{PhyVal};

  if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCMODE}{PhyVal} == 2)
  {
    if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{StatePin} eq "None")
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                        ### error
                                       $loUnitIdx_s,                                                       ### error
                                       "rba_IoExtFscDcdc_HwConfSignalState missing or empty"               ### error
                                      );
    }
    my $loStatePin_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{StatePin};
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltDriver}{$loLsFet_s}{DCDC_SEQ} = "sequencer";
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltDriver}{$loLsFet_s}{"DCDC_".uc($loStatePin_s)} = $loStatePin_s;
  }

  if (($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCMODE}{PhyVal} == 1) ||
      ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{ASYNCMODE}{PhyVal} == 2))
  {
    # Check optional parameters
    if (!(exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SOFTSLEWRLSOFF}{PhyVal}) ||
        !(exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SOFTSLEWRLSON}{PhyVal}))
    {
      rba_IoExtFscDcdc_Library::ErrMsg($loCfgIdx_s,                                                        ### error
                                       $loUnitIdx_s,                                                       ### error
                                       "Slewrates for soft start (SOFTSLEWRLSOFF/SOFTSLEWRLSON) missing"   ### error
                                      );
    }

    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltSlewrate}{$loLsFet_s}{DCDC_NORMAL}{Rising} = 'e_'.$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SLEWRLSON}{PhyVal};
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltSlewrate}{$loLsFet_s}{DCDC_NORMAL}{Falling} = 'e_'.$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SLEWRLSOFF}{PhyVal};
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltSlewrate}{$loLsFet_s}{DCDC_SOFT}{Rising} = 'e_'.$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SOFTSLEWRLSON}{PhyVal};
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltSlewrate}{$loLsFet_s}{DCDC_SOFT}{Falling} = 'e_'.$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{SOFTSLEWRLSOFF}{PhyVal};
  }

  # BoostComperator
  my $loBoostCmp_s = "DacBoost";
  $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{BoostComp}{$loBoostCmp_s}{BoostCompFilterLen} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{BMFTIM}{PhyVal};

  if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Parameter}{BMFTYPE}{PhyVal} == 0)
  {
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{BoostComp}{$loBoostCmp_s}{BoostCompFilterType} = "reset";
  }
  else
  {
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{BoostComp}{$loBoostCmp_s}{BoostCompFilterType} = "decrease";
  }

  # CurrentComperator
  my $loCurrDac_s;
  if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Sense} =~ m/VSENSE(\d)/)
  {
    $loCurrDac_s = $1;
  }

  # dacXh, dacXl, dacXneg
  foreach my $loDac_s ("Dac".$loCurrDac_s."h", "Dac".$loCurrDac_s."l", "Dac".$loCurrDac_s."neg")
  {
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loDac_s}{CurrCompFilterLen} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TIME}{PhyVal};
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loDac_s}{CurrCompFilterType} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{TYPE}{PhyVal};
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loDac_s}{CurrCompFilterGain} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{RawVal};
    $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loDac_s}{CurrCompFilterResistance} = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{PhyVal};
  }
}

########################################################################################################################
#
# Generate
#
# This routine checks general section of configuration
#
# \param   [0]  Pointer to database
#          [1]  Pointer to configuration hash
#
########################################################################################################################
sub Generate
{
  my %DIR_h;
  $DIR_h{headers}     = $_[1][1];
  $DIR_h{csources}    = $_[1][0];
  $DIR_h{reports}     = $_[1][6];
  $DIR_h{dumps}       = $_[1][7];
  $DIR_h{scripts}     = $_[2];

  $Phase_s = 'GENERATE';
  Forward($_[0], $_[1], $_[2]);

  my $files_ph = {};
  my $report_ph = {};

  my $loDb_ph = \%{$Database_h{$Phase_s}};
  PreSets($loDb_ph);

  require $DIR_h{scripts}.$loDb_ph->{COMP_CC}.'_Library.pm';
  require $DIR_h{scripts}.$loDb_ph->{COMP_CC}.'_Codegen.pm';

  rba_IoExtFscDcdc_Library::requireLibs();

  $files_ph->{report} = {content => "\n", filename => $loDb_ph->{COMP_CC}.'_Report.txt',
                         template => $loDb_ph->{COMP_CC}.'_Report.rt', path => $DIR_h{reports}};

  # Normal files
  $files_ph->{pbcfgh} = {content => "", filename => $loDb_ph->{COMP_CC}.'_PBcfg.h', template => $loDb_ph->{COMP_CC}.'_PBcfg.ht',
                         path => $DIR_h{headers}};
  $files_ph->{pbcfgc} = {content => "", filename => $loDb_ph->{COMP_CC}.'_PBcfg.c', template => $loDb_ph->{COMP_CC}.'_PBcfg.ct',
                         path => $DIR_h{csources}};

  # Get file content
  foreach my $type_s (sort keys %$files_ph)
  {
    if ($files_ph->{$type_s}{template} ne '')
    {
      $files_ph->{$type_s}{content} = conf_process::GetFileContent($loDb_ph->{COMP_CC}, $DIR_h{scripts}."/".$files_ph->{$type_s}{template});
      rba_IoExtFscDcdc_Library::Report(\%Report_h, "LOG_R", "Loaded template file ".$files_ph->{$type_s}{template});
    }
  }

  conf_process::Log("Starting $loDb_ph->{COMP_CC}_GenerateCode");

  rba_IoExtFscDcdc_Library::MergeSignals($loDb_ph);
  rba_IoExtFscDcdc_Library::MergeFctPtrTables($loDb_ph);
  rba_IoExtFscDcdc_Codegen::CodegenGeneral($loDb_ph);
  rba_IoExtFscDcdc_Codegen::CodegenSignal($loDb_ph);
  rba_IoExtFscDcdc_Codegen::CodegenFctPtrFct($loDb_ph);
  rba_IoExtFscDcdc_Codegen::CodegenFctPtrParTable($loDb_ph);
  rba_IoExtFscDcdc_Codegen::CodegenFctPtrItfTable($loDb_ph);

  foreach my $loCfgIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}})
  {
    rba_IoExtFscDcdc_Codegen::CodegenConfigSet($loDb_ph, $loCfgIdx_s);
    rba_IoExtFscDcdc_Codegen::CodegenUnits($loDb_ph, $loCfgIdx_s);
  }

  rba_IoExtFscDcdc_Codegen::CodegenUnitMethods($loDb_ph);

  rba_IoExtFscDcdc_Codegen::CodegenInterface($loDb_ph);

  #---------------------------------------------------------------------------------------------------------------------
  # 6 generate the files
  #---------------------------------------------------------------------------------------------------------------------
  foreach my $type_s (sort keys %$files_ph)
  {
    if ($type_s eq "report")
    {
      foreach my $templateTag_s ( sort { $a cmp $b } keys %Report_h)
      {
        $files_ph->{$type_s}{content}     =~ s/<\/$templateTag_s\/>/$Report_h{$templateTag_s}/g;
      }
    }
    else
    {
      foreach my $templateTag_s ( sort { $a cmp $b } keys %{$loDb_ph->{cCode}})
      {
        $files_ph->{$type_s}{content}     =~ s/<\/$templateTag_s\/>/$loDb_ph->{cCode}{$templateTag_s}/g;
      }
    }

    # Replace empty tags with empty string
    $files_ph->{$type_s}{content}     =~ s/<\/[A-Z_]+_[CHR]\/>//g;

    if ($files_ph->{$type_s}{filename} ne '')
    {
      conf_process::GenerateFile($files_ph->{$type_s}{path}.$files_ph->{$type_s}{filename}, $files_ph->{$type_s}{content});
    }
  }

  conf_process::Log("End $loDb_ph->{COMP_CC}_GenerateCode");
}

#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
  return(1);
}

