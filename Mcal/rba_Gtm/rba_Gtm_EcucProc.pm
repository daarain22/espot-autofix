#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#
####################################################################################################
# Script used to generate configuration files for MCAL rba_Gtm module:
# - rba_Gtm_PBcfg.h
# - rba_Gtm_Priv.h
# - rba_Gtm_PBcfg.c
# - rba_Gtm_Report.txt
# - and others
#
# The script checks if the configuration is valid and if resources are used multiple times.
#
#
# Author: CDG-SMT/ESA1 - Geß
####################################################################################################
package rba_Gtm_EcucProc;
require Exporter;

use conf_process;
use POSIX "fmod";

use strict;
use warnings;
use Data::Dumper;
use Storable qw(dclone);       # used for recursive copy of deep data storages
use File::Copy;

####################################################################################################
# Constant values
####################################################################################################
use constant MAXUINT24         => 16777215;           # = 0x00FFFFFF
use constant RBA_GTM_CH_UNUSED => 268435456;          # = 0x10000000

####################################################################################################
# Forward method
####################################################################################################


####################################################################################################
# Handle generation process of specified array of files.
#
# Function is used to handle generation process of files which have to be generated for this module.
#
# \param   none
# \return  void
# \retval  none
####################################################################################################
sub Forward
{
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_scripts_s  = $_[2];
  my $path_Reports_s  = $_[1][5];

  my $xGtm_ph;
  my %xConfig_h;          # main input hash
  my @xPbVars;
  my %locGtm_ch;
  my %xCpuType_ch;

  require "$path_scripts_s/rba_Gtm_Lib.pm";

  # get machine type information
  %xCpuType_ch = rba_Gtm_Lib::GetCpuType();
  # IFX requires
  require "$path_scripts_s/rba_Gtm_ifx_dev2.pm"   if ( $xCpuType_ch{Device} eq "MCU_RB_IFX_UC1_DEV2_ALL" );
  require "$path_scripts_s/rba_Gtm_ifx_dev3.pm"   if ( $xCpuType_ch{Device} eq "MCU_RB_IFX_UC1_DEV3_ALL" );
  require "$path_scripts_s/rba_Gtm_ifx_dev4.pm"   if ( $xCpuType_ch{Device} eq "MCU_RB_IFX_UC1_DEV4_ALL" );
  # JDP requires
  require "$path_scripts_s/rba_Gtm_jdp_dev2.pm"     if ( $xCpuType_ch{Device} eq "MCU_RB_JDP_UC1_DEV2_ALL" );
  require "$path_scripts_s/rba_Gtm_JdpDev2_Siul.pm" if ( $xCpuType_ch{Device} eq "MCU_RB_JDP_UC1_DEV2_ALL" );
  require "$path_scripts_s/rba_Gtm_jdp_dev3.pm"     if ( $xCpuType_ch{Device} eq "MCU_RB_JDP_UC1_DEV3_ALL" );
  require "$path_scripts_s/rba_Gtm_JdpDev3_Siul.pm" if ( $xCpuType_ch{Device} eq "MCU_RB_JDP_UC1_DEV3_ALL" );
  require "$path_scripts_s/rba_Gtm_JdpDev4.pm"      if ( $xCpuType_ch{Device} eq "MCU_RB_JDP_UC1_DEV4_ALL" );
  require "$path_scripts_s/rba_Gtm_JdpDev4_Siul.pm" if ( $xCpuType_ch{Device} eq "MCU_RB_JDP_UC1_DEV4_ALL" );
  # ST requires
  require "$path_scripts_s/rba_Gtm_StDev3Plus.pm"          if ( $xCpuType_ch{Device} eq "MCU_RB_ST_UC1_DEV3PLUS_ALL" );
  require "$path_scripts_s/rba_Gtm_StDev3PlusCut1_Siul.pm" if ( $xCpuType_ch{Device} eq "MCU_RB_ST_UC1_DEV3PLUS_ALL" );

  # Get the ECUC values for this module
  $xGtm_ph = conf_process::Pop("rba_Gtm");

  # create list of all Pb variants: @xPbVars
  foreach my $outerKey_s (@{$xGtm_ph->{'rba_Gtm_Config'}})
  {
    my $xPbVar_s = $outerKey_s->{'rba_Gtm_Config__KEY'}{'content'};
    push @xPbVars, $xPbVar_s;
  }
  # initialise GTM look-up table
  %locGtm_ch             = rba_Gtm_ActMachineType::InitNumCheckHash(\@xPbVars);
  %{$locGtm_ch{CpuType}} = %xCpuType_ch;
  # read configuration data, build up main hash
  %xConfig_h = CreateMainHash($xGtm_ph, \%locGtm_ch, \%xCpuType_ch, $path_scripts_s, $path_Reports_s);

  # forward information to other modules
  Communicate(\%xConfig_h, \%locGtm_ch, \%xCpuType_ch, $path_scripts_s);

  # generate special report file containing the main hash
  conf_process::GenerateFile($path_Reports_s."rba_Gtm_MainHash.txt",
                             "%locGtm_ch:\n" . Dumper( \%locGtm_ch ) .
                             "\n%xConfig_h:\n" . Dumper( \%xConfig_h ));

  # now check if there were errors in configuration, exit if yes
  # outer loop through all Pb variants
  {
    my %xErrMod_h = ();
    my @xErrMsg_a = ();

    # scan %xConfig_h for faulty configuration
    foreach my $xPbVar_s (keys %{$xConfig_h{Pb}})
    {
      # loop through the list of modules
      for my $xModule_s ("Tim", "Tom", "Atom", "Mcs", "Cmp", "Fifo", "Spe")
      {
        # special handling of Mcs because of its different hash structure
        if ( $xModule_s eq "Mcs" )
        {
          # inner loop through all configured TIMs in current Pb variant
          foreach my $xChan_s (keys %{$xConfig_h{Pb}{$xPbVar_s}{$xModule_s}{Chan}})
          {
            my $hashref_s = $xConfig_h{Pb}{$xPbVar_s}{$xModule_s}{Chan}{$xChan_s};
            # check if channel is faulty
            if ( $hashref_s->{Status} eq "faulty" )
            {
              # Enter module name into list and exit
              $xErrMod_h{$xModule_s} = 1;
              # collect error message(s)
              push @xErrMsg_a, @{$hashref_s->{Error}};
            }
          }
        }
        else
        {
          # inner loop through all configured modules in current Pb variant
          foreach my $xChan_s (keys %{$xConfig_h{Pb}{$xPbVar_s}{$xModule_s}})
          {
            my $hashref_s = $xConfig_h{Pb}{$xPbVar_s}{$xModule_s}{$xChan_s};
            # check if channel is faulty
            if ( $hashref_s->{Status} eq "faulty" )
            {
              # Enter module name into list and exit
              $xErrMod_h{$xModule_s} = 1;
              # collect error message(s)
              push @xErrMsg_a, @{$hashref_s->{Error}};
            }
          }
        }
      }
    }
    # now check list of faulty modules
    if ( scalar keys %xErrMod_h > 0 )
    {
      my $xErrMsg_s;
      $xErrMsg_s = "[rba_Gtm]: There are errors in " . keys(%xErrMod_h) . " GTM module";
      $xErrMsg_s .= "(s)" if (scalar keys (%xErrMod_h));
      # create list of erroneous modules (replacing the last ',' by an 'and'
      $xErrMsg_s .= "(";
      $xErrMsg_s .= join(', ',  keys %xErrMod_h);
      $xErrMsg_s =~ s/(.*),\s(.*)$/$1 and $2/ if ( $xErrMsg_s =~ m/,/ );
      $xErrMsg_s .= "). Errors are also listed in the appropropriate report files:\n";
      # extract error messages
      for my $msg (@xErrMsg_a)
      {
         $xErrMsg_s .= "-------------------------------------------------\n";
         $xErrMsg_s .= $msg;
         $xErrMsg_s .= "-------------------------------------------------\n";
      }
      $xErrMsg_s .= "\n";
      # finally call  conf_process::Exit
      conf_process::Exit($xErrMsg_s);
    }
  }
} # sub Forward()

sub Communicate(\%\%\%$)
{
  my $ptrInp_ph      = $_[0];
  my $ptrGtm_pch     = $_[1];
  my $ptrCpuType_pch = $_[2];
  my $path_scripts_s = $_[3];

#  my $rba_GtmConfig_ph   = $ptrInp_ph->{'rba_Gtm_Config'};
#  my $rba_GtmGeneral_ph  = $ptrInp_ph->{'rba_Gtm_General'};

  # process post build configuration part
  foreach my $PbVar_s (keys %{$ptrInp_ph->{Pb}})
  {
    # loop over all ECLK configurations in current Pb variant
    for (my $idxExtClk_s = 0; $idxExtClk_s < $ptrGtm_pch->{EXTCLK}{Outputs}; $idxExtClk_s++ )
    {
      my %xPortCfgSet_h;
      my  $xOutClk_s = $ptrInp_ph->{Pb}{$PbVar_s}{"EClk$idxExtClk_s"};
      # if no ECLK is configured it is initialised with '0# in main hash, so skip it if == 0
      if ($xOutClk_s ne "0")
      {
        my $xConnector_s;
        my $xContainerKey_s;
        # get port string
        $xConnector_s = rba_Gtm_ActMachineType::GetEclkConn($idxExtClk_s);
        # build PortContainer__KEY based on $xConnector_s
        $xConnector_s =~ m/PORT_(.+)_\d+/;
        $xContainerKey_s = "Port_".$1;

          # build up a single Port container (contents depend on machine family)
          if ( $ptrCpuType_pch->{Family} eq "MCU_RB_IFX_UC1" )
          {
            %xPortCfgSet_h =
            (
              PortConfigSet__KEY  => {content => rba_Gtm_Lib::GetPbVarForPush("Port", $PbVar_s)},
              PortContainer =>
              {
                PortContainer__KEY => {content => $xContainerKey_s},
                FileRef            => "rba_Gtm_EcucProc.pm",
                PortPin =>
                {
                  PortPin__KEY         => {content => "GTM_ECLK$idxExtClk_s"},
                  PortPinRbHwConnector => {content => $xConnector_s},
                  PortPinDirection     => {content => "PORT_PIN_DIRECTION_OUT"},
                  PortPinInitialMode   => {content => "PORT_PIN_MODE_OUTPUT_GTM"},
                  PortPinMode          => [ {content => "PORT_PIN_MODE_OUTPUT_GTM"} ],
                },
              },
            );
          }
          else
          {
            my $numMscr_s;
            $numMscr_s = 88 if ( $idxExtClk_s == 0 );
            $numMscr_s = 15 if ( $idxExtClk_s == 1 );
            $numMscr_s = 42 if ( $idxExtClk_s == 2 );
            %xPortCfgSet_h =
            (
              PortConfigSet__KEY  => {content => rba_Gtm_Lib::GetPbVarForPush("Port", $PbVar_s)},
              PortContainer =>
              {
                PortContainer__KEY => {content => $xContainerKey_s},
                FileRef            => "rba_Gtm_EcucProc.pm",
                PortPin =>
                {
                  PortPin__KEY         => {content => "GTM_ECLK$idxExtClk_s"},
                  PortPinRbHwConnector => {content => $xConnector_s},
                  PortPinDirection     => {content => "PORT_PIN_DIRECTION_OUT"},
                  PortPinInitialMode   => {content => "PORT_PIN_MODE_OUTPUT_GTM_MSCR${numMscr_s}_SSS4"},
                  PortPinMode          => [ {content => "PORT_PIN_MODE_OUTPUT_GTM_MSCR${numMscr_s}_SSS4"} ],
                },
              },
            );
          }
          # dispatch push to Port->PortConfigSet
          conf_process::Push("rba_Gtm",
                                       ["Port"],
                                       {
                                        'Port__KEY'     => {'content' => 'Port'},
                                        'PortConfigSet' => {%xPortCfgSet_h},
                                       },
                                       '/AUTOSAR_Port/EcucModuleDefs'
                            );
      }
    }

    # inner loop through all configured TIMs in current Pb variant, sorted by channel name
    foreach my $xTimChanId_s (keys %{$ptrInp_ph->{Pb}{$PbVar_s}{Tim}})
    {
      # get reference for comfortable access
      my $TimChanRef_s = $ptrInp_ph->{Pb}{$PbVar_s}{Tim}{$xTimChanId_s};
      # skip channel processing in case of errors
      next if ($TimChanRef_s->{Status} ne "clean");
      # check if an input is configured
      if ($TimChanRef_s->{Input} ne 'none')
      {
        my $xConn_s = $TimChanRef_s->{Input};
        my $idxPort_s;
        my $idxPin_s;
        my %xPortCfgSet_h;

        # check if a PORT connection is required
        # in case of a port configuration a push to Port is necessary for all machine types
        if ( $xConn_s =~ m/^P.+_\d+$/ )
        {
          # match port and pin number
          $xConn_s   =~ m/^P(ORT_)?(.+)_(\d+)$/;
          $idxPort_s = $2;
          $idxPin_s  = $3;
          # build up a single Port container (contents depend on machine family)
          if ( $ptrCpuType_pch->{Family} eq "MCU_RB_IFX_UC1" )
          {
            %xPortCfgSet_h =
            (
              PortConfigSet__KEY  => {content => rba_Gtm_Lib::GetPbVarForPush("Port", $PbVar_s)},
              PortContainer =>
              {
                PortContainer__KEY => {content => "Port_$idxPort_s"},
                FileRef            => "rba_Gtm_EcucProc.pm",
                PortPin =>
                {
                  PortPin__KEY         => {content => $xTimChanId_s},
                  PortPinRbHwConnector => {content => sprintf("PORT_%02d_%02d", $idxPort_s, $idxPin_s)},
                  PortPinDirection     => {content => "PORT_PIN_DIRECTION_IN"},
                  PortPinInitialMode   => {content => "PORT_PIN_MODE_INPUT_GTM"},
                  PortPinMode          => [ {content => "PORT_PIN_MODE_INPUT_GTM"} ],
                },
              },
            );
          }
          else
          {
            my $locTim_s     = $TimChanRef_s->{Module};
            my $locTimChan_s = $TimChanRef_s->{Channel};
            my %locConn_h;
            # get input connection data
            $locTim_s =~ s/CH//g;
            %locConn_h = rba_Gtm_ActMachineType::GetTimInpData($locTim_s,
                                                               $locTimChan_s,
                                                               $xConn_s,
                                                               $path_scripts_s
                                                              );
            # build up Port hash
            %xPortCfgSet_h =
            (
              PortConfigSet__KEY  => {content => rba_Gtm_Lib::GetPbVarForPush("Port", $PbVar_s)},
              PortContainer =>
              {
                PortContainer__KEY => {content => "Port_$idxPort_s"},
                FileRef            => "rba_Gtm_EcucProc.pm",
                PortPin =>
                {
                  PortPin__KEY         => {content => $xTimChanId_s},
                  PortPinRbHwConnector => {content => sprintf("PORT_${idxPort_s}_%02d", $idxPin_s)},
                  PortPinDirection     => {content => "PORT_PIN_DIRECTION_IN"},
                  PortPinInitialMode   => {content => "PORT_PIN_MODE_INPUT_GTM_MSCR${locConn_h{Reg}}_SSS$locConn_h{Val}"},
                  PortPinMode          => [ {content => "PORT_PIN_MODE_INPUT_GTM_MSCR${locConn_h{Reg}}_SSS$locConn_h{Val}"} ],
#                  PortPinInitialMode   => {content => "PORT_PIN_MODE_INPUT_GTM"},
#                  PortPinMode          => [ {content => "PORT_PIN_MODE_INPUT_GTM"} ],
                },
              },
            );
          }
          # dispatch push to Port->PortConfigSet
          conf_process::Push("rba_Gtm",
                             ["Port"],
                             {
                                 'Port__KEY'     => {'content' => 'Port'},
                                 'PortConfigSet' => {%xPortCfgSet_h},
                             },
                             '/AUTOSAR_Port/EcucModuleDefs'
                            );
        }
        # nothing to push for AUX_IN connections
        elsif ($xConn_s =~ m/AUX_IN/)
        {
          # nothing to do here
        }
        # for other than Port & AUX_IN connections a push to Port is only necessary for JDP / ST devices
        # (could be SARADC, ADCDS, CICTRL etc. )
        else
        {
          if ( $ptrCpuType_pch->{Family} eq "MCU_RB_JDP_UC1")
          {
            # exclude CICTRL connections
            if ( $xConn_s !~ m/CICTRL/ )
            {
              my %locConn_h;
              my $xTim_s     = $TimChanRef_s->{Module};
              my $xTimChan_s = $TimChanRef_s->{Channel};
              my $xModule_s  = $xConn_s;                       # for push to Port
              # remove 'CH'
#              $xTimChan_s    =~ s/CH//;
              # Dev4 covers Dev also
              %locConn_h = rba_Gtm_ActMachineType::GetTimInpData($xTim_s,
                                                                 $xTimChan_s,
                                                                 $xConn_s,
                                                                 $path_scripts_s
                                                                );
              # build Module string for Port (e.g. SDADC5_WLT to SARADC_5)
              $xConn_s =~ s/(\D+\d+)_(\w+)/$1/;

              # build up Port hash
              %xPortCfgSet_h =
              (
                PortConfigSet__KEY  => {content => rba_Gtm_Lib::GetPbVarForPush("Port", $PbVar_s)},
                PortRbMuxContainer =>
                {
                  PortRbMuxContainer__KEY => {content => "GTM_${xTim_s}_$xTimChan_s"},
                  FileRef                 => "rba_Gtm_EcucProc.pm",
                  PortRbMuxSignalDesc     => {content => $xTimChanId_s },
                  PortRbMuxSource         => {content => "MSCR$locConn_h{Reg}" },
                  PortRbMuxSourceFunction => {content => "SSS$locConn_h{Val}" },
                },
              );
              # dispatch push to Port->PortConfigSet
              conf_process::Push("rba_Gtm",
                                 ["Port"],
                                 {
                                     'Port__KEY'     => {'content' => 'Port'},
                                     'PortConfigSet' => {%xPortCfgSet_h},
                                 },
                                 '/AUTOSAR_Port/EcucModuleDefs'
                                );
            }
          }
        }
      }

    }

    my @xTimerId_a = ("Tom", "Atom");

    # inner loop through all configured TOMs/ATOMs in current Pb variant, sorted by channel name
    foreach my $xTimerId_s (@xTimerId_a)
    {
      # inner loop through all configured TOMs in current Pb variant, sorted by channel name
      foreach my $xTomChan_s (keys %{$ptrInp_ph->{Pb}{$PbVar_s}{$xTimerId_s}})
      {
        # get reference for comfortable access
        my $TomChanRef_s = $ptrInp_ph->{Pb}{$PbVar_s}{$xTimerId_s}{$xTomChan_s};
        # skip channel processing in case of errors
        next if ($TomChanRef_s->{Status} ne "clean");
        # check if at least one output is configured
        if ( scalar (@{$TomChanRef_s->{Output}}) != 0 )
        {
          # loop through all array of all output connections
          foreach my $refOutput_s (@{$TomChanRef_s->{Output}})
          {
            my $xConn_s = $refOutput_s->{Conn};
            my $idxPort_s;
            my $idxPin_s;
            my %xPortCfgSet_h;

            my $locSource_s = $TomChanRef_s->{Module} . "_" . $TomChanRef_s->{Channel};
            my %locConn_h;
            # get connection info from function GetOutputConnection
            $locSource_s =~ s/CH//g;
            %locConn_h = rba_Gtm_ActMachineType::GetOutputConnection($locSource_s, $xConn_s, $ptrCpuType_pch, $path_scripts_s);
#print "$locSource_s -> $xConn_s:\n";
#print Dumper (\%locConn_h);

            # distinquish between the two machine families
            if ( $ptrCpuType_pch->{Family} eq "MCU_RB_IFX_UC1" )
            {
              # check if a port connection is required
              if ( $xConn_s =~ m/^P.+_\d+$/ )
              {
                # match port and pin number
                $xConn_s   =~ m/^P(ORT_)?(.+)_0?(\d+)$/;
                $idxPort_s = $2;
                $idxPin_s  = $3;
                # build up a single Port container
                %xPortCfgSet_h =
                (
                  PortConfigSet__KEY  => {content => rba_Gtm_Lib::GetPbVarForPush("Port", $PbVar_s)},
                  PortContainer =>
                  {
                    PortContainer__KEY => {content => "Port_$idxPort_s"},
                    FileRef            => "rba_Gtm_EcucProc.pm",
                    PortPin =>
                    {
                      PortPin__KEY         => {content => "${xTomChan_s}_P${idxPort_s}_$idxPin_s"},
                      PortPinRbHwConnector => {content => sprintf("PORT_%02d_%02d", $idxPort_s, $idxPin_s)},
                      PortPinDirection     => {content => "PORT_PIN_DIRECTION_OUT"},
                      PortPinInitialMode   => {content => "PORT_PIN_MODE_OUTPUT_GTM"},
                      PortPinMode          => [ {content => "PORT_PIN_MODE_OUTPUT_GTM"} ],
                    },
                  },
                );
                # dispatch push to Port->PortConfigSet
                conf_process::Push("rba_Gtm",
                                   ["Port"],
                                   {
                                       'Port__KEY'     => {'content' => 'Port'},
                                       'PortConfigSet' => {%xPortCfgSet_h},
                                   },
                                   '/AUTOSAR_Port/EcucModuleDefs'
                                  );
              }
              else
              {
                # no push-actions necessary for other connections on IFX side
              }
            }
            # else part for family MCU_RB_JDP_UC1 / MCU_RB_ST_UC1
            else
            {
              # check if a port connection is required
              if ( $xConn_s =~ m/^P.+_\d+N?$/ )
              {
                my $suffix_s = "";
                # match port and pin number
                $xConn_s   =~ m/^P(ORT_)?(.+)_0?(\d+)(N?)$/;
                $idxPort_s = $2;
                $idxPin_s  = $3;
                $suffix_s  = $4 if (defined $4);

                # a Port connection requires a 'PortContainer'
                %xPortCfgSet_h =
                (
                  PortConfigSet__KEY  => {content => rba_Gtm_Lib::GetPbVarForPush("Port", $PbVar_s)},
                  PortContainer =>
                  {
                    PortContainer__KEY => {content => "Port_$idxPort_s"},
                    FileRef            => "rba_Gtm_EcucProc.pm",
                    PortPin =>
                    {
                      PortPin__KEY         => {content => "${xTomChan_s}_P${idxPort_s}_$idxPin_s$suffix_s"},
                      PortPinRbHwConnector => {content => sprintf("PORT_${idxPort_s}_%02d", $idxPin_s)},
                      PortPinDirection     => {content => "PORT_PIN_DIRECTION_OUT"},
                      PortPinInitialMode   => {content => "PORT_PIN_MODE_OUTPUT_GTM_MSCR${locConn_h{Reg}}_SSS$locConn_h{Val}"},
                      PortPinMode          => [ {content => "PORT_PIN_MODE_OUTPUT_GTM_MSCR${locConn_h{Reg}}_SSS$locConn_h{Val}"} ],
                    },
                  },
                );

              }
              else
              {
                # other, internal connections (ADC, DSPI, ..) require a 'PortRbMuxContainer'
                # adapt old SDADC names (Port requires an '_' in the container name)
                $xConn_s =~ s/^SDADC(\d+|B)/SDADC_$1/ if ($xConn_s =~ m/^SDADC/);
                %xPortCfgSet_h =
                (
                  PortConfigSet__KEY  => {content => rba_Gtm_Lib::GetPbVarForPush("Port", $PbVar_s)},
                  PortRbMuxContainer =>
                  {
                    PortRbMuxContainer__KEY => {content => $xConn_s},
                    FileRef                 => "rba_Gtm_EcucProc.pm",
                    PortRbMuxSignalDesc     => {content => "$xTomChan_s ($locSource_s)" },
                    PortRbMuxSource         => {content => "MSCR$locConn_h{Reg}" },
                    PortRbMuxSourceFunction => {content => "SSS$locConn_h{Val}" },
                  },
                );
              }
              # dispatch push to Port->PortConfigSet
              conf_process::Push("rba_Gtm",
                                 ["Port"],
                                 {
                                     'Port__KEY'     => {'content' => 'Port'},
                                     'PortConfigSet' => {%xPortCfgSet_h},
                                 },
                                 '/AUTOSAR_Port/EcucModuleDefs'
                                );
            }
          }
        }
      }
    } # end loop Tom, Atom
  }# end loop over $PbVar_s
}

####################################################################################################
# Handle generation process of specified array of files.
#
# Function is used to handle generation process of files which have to be generated for this module.
#
# \param   none
# \return  void
# \retval  none
####################################################################################################
sub Generate
{
  my $path_csources_s  = $_[1][0];
  my $path_headers_s   = $_[1][1];
  my $path_scripts_s   = $_[2];
  my $path_Reports_s   = $_[1][5];

  my $xGtm_ph;
  my %xCpuType_h;
  my @xPbVars;
  my %xConfig_h;          # main input hash
  my %locGtm_ch;          # global GTM look-up table
  my %xGlobOut_h;         # global configuration output hash
  my %xTimOut_h;          # TIM output hash
  my %xTimLut_h;          # TIM signal name look-up table

  my %xTomOut_h;          # TOM output hash
  my %xTomLut_h;          # TOM signal name look-up table

  my %xAtomOut_h;         # ATOM output hash
  my %xAtomLut_h;         # ATOM signal name look-up table

  my %xBrcLut_h;          # BRC look-up table
  my %xBrcOutLut_h;       # BRC output look-up table

  my %xFifoLut_h;         # FIFO look-up table
  my %xFifoOut_h;         # FIFO output table

  my %xCmpLut_h;          # CMP look-up table
  my %xSpeLut_h;          # SPE look-up table

  my %xMcsOut_h;          # MCS output hash
  my %xMcsLut_h;          # MCS signal name look-up table
  my $logMcsAsm_s   = "\nMCS assembly output:\n-------------------\n";

  my %xOutConn_h;

  my $dataPBcfgHt_s   = "";
  my $dataCfgHt_s     = "";
  my $dataPrvHt_s     = "";
  my $dataPBcfgCt_s   = "";
  my $xReport_s       = "\n";


  conf_process::Log("Begin: rba_Gtm Generate phase\n");
  conf_process::Log("path_csources_s:$path_csources_s\n");
  conf_process::Log("path_headers_s:$path_headers_s\n");
  conf_process::Log("path_scripts_s:$path_scripts_s\n");
  conf_process::Log("path_Reports_s:$path_Reports_s\n");

  # Get the ECUC values for this module
  $xGtm_ph = conf_process::Pop("rba_Gtm");

  require "$path_scripts_s/rba_Gtm_Lib.pm";

  # get machine type information
  %xCpuType_h = rba_Gtm_Lib::GetCpuType();

  require "$path_scripts_s/rba_Gtm_ifx_dev2.pm"   if ( $xCpuType_h{Device} eq "MCU_RB_IFX_UC1_DEV2_ALL" );
  require "$path_scripts_s/rba_Gtm_ifx_dev3.pm"   if ( $xCpuType_h{Device} eq "MCU_RB_IFX_UC1_DEV3_ALL" );
  require "$path_scripts_s/rba_Gtm_ifx_dev4.pm"   if ( $xCpuType_h{Device} eq "MCU_RB_IFX_UC1_DEV4_ALL" );
  require "$path_scripts_s/rba_Gtm_jdp_dev2.pm"   if ( $xCpuType_h{Device} eq "MCU_RB_JDP_UC1_DEV2_ALL" );
  require "$path_scripts_s/rba_Gtm_jdp_dev3.pm"   if ( $xCpuType_h{Device} eq "MCU_RB_JDP_UC1_DEV3_ALL" );
  require "$path_scripts_s/rba_Gtm_JdpDev4.pm"    if ( $xCpuType_h{Device} eq "MCU_RB_JDP_UC1_DEV4_ALL" );
  require "$path_scripts_s/rba_Gtm_StDev3Plus.pm" if ( $xCpuType_h{Device} eq "MCU_RB_ST_UC1_DEV3PLUS_ALL" );


  # For test purposes write the generated hash as text to a file
  conf_process::CreateDumpFile("$path_Reports_s/rba_Gtm_Dump.txt", "rba_Gtm");

  # create list of all Pb variants: @xPbVars
  foreach my $xKey_s (@{$xGtm_ph->{'rba_Gtm_Config'}})
  {
    my $xPbVar_s = $xKey_s->{'rba_Gtm_Config__KEY'}{'content'};
    push @xPbVars, $xPbVar_s;
  }

  # initialise GTM look-up table
  %locGtm_ch             = rba_Gtm_ActMachineType::InitNumCheckHash(\@xPbVars);
  %{$locGtm_ch{CpuType}} = %xCpuType_h;

#print Dumper (\%locGtm_ch);

  # read configuration data, build up main hash
  %xConfig_h = CreateMainHash($xGtm_ph, \%locGtm_ch, \%xCpuType_h, $path_scripts_s, $path_Reports_s);
#  @xPbVars   = keys (%{$xConfig_h{Pb}});

  # open configuration templates
  $dataPBcfgHt_s = conf_process::GetFileContent("rba_Gtm", $path_scripts_s."rba_Gtm_PBcfg.ht");
  $dataCfgHt_s   = conf_process::GetFileContent("rba_Gtm", $path_scripts_s."rba_Gtm_Cfg.ht");
  $dataPrvHt_s   = conf_process::GetFileContent("rba_Gtm", $path_scripts_s."rba_Gtm_Cfg_Prv.ht");
  $dataPBcfgCt_s = conf_process::GetFileContent("rba_Gtm", $path_scripts_s."rba_Gtm_PBcfg.ct");

  # generate special report file containing the main hash
#  conf_process::GenerateFile($path_Reports_s."rba_Gtm_MainHash.txt",
#                             "%locGtm_ch:\n" . Dumper( \%locGtm_ch ) .
#                             "\n%xConfig_h:\n" . Dumper( \%xConfig_h ));

  ###############################
  #       General Config        #
  ###############################
  {
    # get clock frequencies from main hash
    my $xInClk_s;
    my $xOutClk_s;
    my $xCmuRegs_s = "";

    # calculate GCLK settings based on configuration
    {
      $xInClk_s  = ConvertFreqToHz($xConfig_h{General}{SysClock});
      $xOutClk_s = ConvertFreqToHz($xConfig_h{General}{GlobClock});
      # pre-initialise output hash based on SYSCLK and GCLK
      %xGlobOut_h = InitGlobOutHash($xInClk_s, $xOutClk_s);

      # calculate FDR values  ToutClk = NUM / DEN * Tinclk,  NUM > DEN
      # this is already done in InitGlobOutHash()!
#      ($xGlobOut_h{CMU}{GCLK}{DEN},
#       $xGlobOut_h{CMU}{GCLK}{NUM},
#       $xGlobOut_h{CMU}{GCLK}{Dev},) = CalcFdrSettings($xInClk_s, $xOutClk_s);
      # calculate GCLK T(ns)
      $xGlobOut_h{CMU}{GCLK}{Tns} = 1000000000 / $xOutClk_s;
    }

    # check for configured clock bus lines, process them
#    my $idxClk_s;
    for ( my $idxClk_s = 0; $idxClk_s <= 7; $idxClk_s++ )
    {
      if ( defined($xConfig_h{General}{"Clk$idxClk_s"}) )
      {
        my $locFreq_s = RmWs($xConfig_h{General}{"Clk$idxClk_s"});
#print "\n locFreq_s: $idxClk_s $locFreq_s ($xOutClk_s)\n";
        # check if a direct divider value is given
        if ( $locFreq_s =~ m/^DIV_(\d+)$/ )
        {
          my $temp = $1;
          $xGlobOut_h{CMU}{CLK}{$idxClk_s}{CTRL} = $temp - 1;    # substract 1!
          $xGlobOut_h{CMU}{CLK}{$idxClk_s}{Tns}  = $temp * $xGlobOut_h{CMU}{GCLK}{Tns};
          $xGlobOut_h{CMU}{CLK}{$idxClk_s}{Dvtn} = 0;
        }
#        elsif ( $locFreq_s =~ m/^(\d+(?:\.|,)?\d*)(\D?Hz)$/ )
        elsif ( $locFreq_s =~ m/^(\d+(?:\.|,)?\d*)$/ )
        {
          my $xDvtn_s;     # deviataion
          my $ratDvdr_s;   # divider

          # remove unit
          $locFreq_s = ConvertFreqToHz($locFreq_s);
          $xGlobOut_h{CMU}{CLK}{$idxClk_s}{f_in} = $locFreq_s;
          # calculate divider
          $ratDvdr_s = int($xOutClk_s / $locFreq_s);
          # try to match the frequency based on GCLK
          if ( fmod($xOutClk_s, $locFreq_s) != 0 )
          {
            # pick closest value
#print "$locFreq_s, $xOutClk_s, $ratDvdr_s\n";
            $xDvtn_s = abs($locFreq_s - ($xOutClk_s / $ratDvdr_s));
#print "xDvtn_s(+-0): $ratDvdr_s ($xDvtn_s) / (-1)".abs($locFreq_s - ($xOutClk_s / ($ratDvdr_s-1)))
#                                        ." / (+1)".abs($locFreq_s - ($xOutClk_s / ($ratDvdr_s+1)))."\n";
            if (  ($ratDvdr_s > 1)
               && (abs($locFreq_s - ($xOutClk_s / ($ratDvdr_s-1))) < $xDvtn_s)
               )
            {
              $xDvtn_s = abs($locFreq_s - ($xOutClk_s / ($ratDvdr_s-1)));
              $ratDvdr_s = $ratDvdr_s - 1;
#print "ratDvdr_s(-): $ratDvdr_s ($xDvtn_s)\n";
            }
            if ( abs($locFreq_s - ($xOutClk_s / ($ratDvdr_s+1))) < $xDvtn_s )
            {
              $xDvtn_s = abs($locFreq_s - ($xOutClk_s / ($ratDvdr_s+1)));
              $ratDvdr_s = $ratDvdr_s + 1;
#print "ratDvdr_s(+): $ratDvdr_s ($xDvtn_s)\n";
            }
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{CTRL} = $ratDvdr_s - 1;
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{Tns}  = $ratDvdr_s * $xGlobOut_h{CMU}{GCLK}{Tns};
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{Dvtn} = $xDvtn_s;
          }
          else
          {
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{CTRL} = ($xOutClk_s / $locFreq_s) - 1;
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{Tns}  = ($xOutClk_s / $locFreq_s) * $xGlobOut_h{CMU}{GCLK}{Tns};
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{Dvtn} = 0;
          }
        }
        elsif ( $locFreq_s eq "SUB_INC" )
        {
            # set CLKx_SEL bit in CTRL register
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{CTRL} = 0x01000000;
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{Tns}  = "DPLL";
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{Dvtn} = "na";
            $xGlobOut_h{CMU}{CLK}{$idxClk_s}{f_in} = "DPLL";
        }
        # set enable mask accordingly
        $xGlobOut_h{CMU}{Ena} |= 2 << (2*$idxClk_s);
      }
    }
    # FXCLK configuration
    if ( $xConfig_h{General}{FxClkSrc} eq "disable" )
    {
      $xGlobOut_h{CMU}{FXCLK} = 0;
    }
    elsif ( $xConfig_h{General}{FxClkSrc} eq "CmuGClk" )
    {
      $xGlobOut_h{CMU}{FXCLK} = 0;
    }
    elsif ( $xConfig_h{General}{FxClkSrc} =~ m/CmuClk_(\d)/ )
    {
      $xGlobOut_h{CMU}{FXCLK} = $1 + 1;
    }

    # Enable FXCLK for TOMs if they are not disabled by configuration
    $xGlobOut_h{CMU}{Ena} |= 2 << 22 if ( $xConfig_h{General}{FxClkSrc} ne "disable" );
  }

  #####################################
  #      ECLK: fill output hash       #
  #####################################
  {
    foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
    {
      my $idxExtClk_s;
      my $xInClk_s;
      my $xOutClk_s;
      # loop over all ECLK configurations
      for ( $idxExtClk_s = 0; $idxExtClk_s < $locGtm_ch{EXTCLK}{Outputs}; $idxExtClk_s++ )
      {
#       print "$xPbVar_s EClk$idxExtClk_s input: $xConfig_h{Pb}{$xPbVar_s}{\"EClk$idxExtClk_s\"}\n";

        # extract value from main hash, calculate FDR settings and store them into Out hash
        # take double of the sys clock because: TCMU_ECLK[z]=2*(ECLK[z]_NUM/ECLK[z]_DEN)*TSYS_CLK
        $xInClk_s  = $xConfig_h{General}{SysClock};
        $xOutClk_s = $xConfig_h{Pb}{$xPbVar_s}{"EClk$idxExtClk_s"};
        # check if dividers are given
        if ( $xOutClk_s =~ m/DIV_(\d+)_(\d+)/ )
        {
          $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$idxExtClk_s}{NUM} = $1;
          $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$idxExtClk_s}{DEN} = $2;
          $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$idxExtClk_s}{Dev} = 0;
          # set enable mask accordingly
          $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{Ena} |= ( 2 << (16 + 2*$idxExtClk_s) );
        }
        else
        {
          # else calculate dividers based on the given input/output frequencies
          unless ($xOutClk_s == 0)
          {
            ($xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$idxExtClk_s}{NUM},
             $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$idxExtClk_s}{DEN},
             $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$idxExtClk_s}{Dev}) = CalcEclkValues($xInClk_s, $xOutClk_s);
            # set enable mask accordingly
            $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{Ena} |= ( 2 << (16 + 2*$idxExtClk_s) );
          }
          else
          {
            $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$idxExtClk_s}{NUM} = 0;
            $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$idxExtClk_s}{DEN} = 0;
            $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$idxExtClk_s}{Dev} = 0;
            $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{Ena} |= 0;
          }
        }
      }
    }
  }

  ##############################
  #      (A)TOM OutConn        #
  ##############################
  # pre-initialise %xOutConn_h for IFX machine types
  if ($xCpuType_h{Family} eq "MCU_RB_IFX_UC1")
  {
    foreach my $PbVar_s (sort {$a cmp $b} @xPbVars)
    {
      # create a set of output registers for each Pb variant
      %{$xOutConn_h{$PbVar_s}} = rba_Gtm_ActMachineType::InitOutConnHash();
    }
  }

  ##############################
  #            TIM             #
  ##############################

  # TODO move that into a function
  # build up TIM out hash containing all init data, pre-fill with zeros.
  # this hash will be used to generate configuration C-structure
  foreach my $PbVar_s (sort {$a cmp $b} @xPbVars)
  {
    my $cntTim_s;
    my $cntTimCh_s;
    for ($cntTim_s = 0; $cntTim_s < $locGtm_ch{TIM}{Modules}; $cntTim_s++)
    {
      for ($cntTimCh_s = 0; $cntTimCh_s < $locGtm_ch{TIM}{Channels}; $cntTimCh_s++)
      {
        my @TimRegs_a = (RBA_GTM_CH_UNUSED, 0x0, 0x0, 0x0);
        push (@{$xTimOut_h{$PbVar_s}{"TIM$cntTim_s"}{Chans}{"CH$cntTimCh_s"}}, @TimRegs_a);
        $xTimOut_h{$PbVar_s}{"TIM$cntTim_s"}{User}{"CH$cntTimCh_s"}  = 'unused';
        $xTimOut_h{$PbVar_s}{"TIM$cntTim_s"}{Input}{"CH$cntTimCh_s"} = 'none';
        $xTimOut_h{$PbVar_s}{"TIM$cntTim_s"}{MainRef}{"CH$cntTimCh_s"} = 'none';
      }
      # create TIMx_IN_SRC and TIMx_AUX_IN_SRC register for AUX_IN connections
      $xTimOut_h{$PbVar_s}{"TIM$cntTim_s"}{TIMx_IN_SRC}     = 0x0;
      $xTimOut_h{$PbVar_s}{"TIM$cntTim_s"}{TIMx_AUX_IN_SRC} = 0x0;
      # IFX only: create TIMxSEL register
      $xTimOut_h{$PbVar_s}{"TIM$cntTim_s"}{"TIM${cntTim_s}INSEL"} = 0x0;
      # IFX only: create DSADCINSEL registers (used in TIM0 - TIM2 only, but generated for every TIM)
      $xTimOut_h{$PbVar_s}{"TIM$cntTim_s"}{DSADCINSEL} = 0x0;
    }
  }

  # loop over configured TIMs in all Pb variants in global hash
  # fill TIM specific output hash $xTimOut_h
  # outer loop through all Pb variants
  foreach my $PbVar_s (keys %{$xConfig_h{Pb}})
  {
    # inner loop through all configured TIMs in current Pb variant, sorted by channel name
    foreach my $xTimChan_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$PbVar_s}{Tim}})
    {
      # get reference for shorter access
      my $hashref_s    = $xConfig_h{Pb}{$PbVar_s}{Tim}{$xTimChan_s};
      my $locTim_s     = $hashref_s->{Module};
      my $locCtrl_s    = 0;
      my $locFltRe_s   = 0;
      my $locFltFe_s   = 0;
      my $locTdu_s     = 0;
      my $locTimChan_s = $hashref_s->{Channel};
      my $locInput_s   = undef;

      $locCtrl_s  = $hashref_s->{Ctrl};
      $locFltRe_s = $hashref_s->{FltRe} if ($hashref_s->{FltRe} ne "none");
      $locFltFe_s = $hashref_s->{FltFe} if ($hashref_s->{FltFe} ne "none");
      $locTdu_s   = $hashref_s->{Tdu}   if ($hashref_s->{Tdu}   ne "none");
      $locInput_s = $hashref_s->{Input} if ($hashref_s->{Input} ne "none");

      # take care for a configured input connection, no output for JDP devices here (->SIUL)
#      if ($xCpuType_h{Family} eq "MCU_RB_IFX_UC1")
      {
        if ( defined ($locInput_s) )
        {
          my $locChsel_s;
          my %dataInp_h;
          # match channel number
          $locTimChan_s =~ m/(\d)$/;
          # check if additional INSEL reisters need to be set before TIMINSEL (DSADCis IFX only!)
          if ( $locInput_s =~ m/DSADC/ )
          {
            my $xInsel_s = rba_Gtm_Lib::GetNum($locInput_s) << (rba_Gtm_Lib::GetNum($locTimChan_s) * 4);
            $xTimOut_h{$PbVar_s}{$locTim_s}{DSADCINSEL} |= $xInsel_s;
            # get TIMINSEL bitfield value
            %dataInp_h = rba_Gtm_ActMachineType::GetTimInpData($locTim_s,
                                                               $locTimChan_s,
                                                               $locInput_s,
                                                               $path_scripts_s
                                                              );
            # shift to appropriate position and merge bitfield into register
            $xTimOut_h{$PbVar_s}{$locTim_s}{"$dataInp_h{Reg}"} |= $dataInp_h{Val} << $dataInp_h{Pos};
            $xTimOut_h{$PbVar_s}{$locTim_s}{Input}{$locTimChan_s} = $locInput_s;
          }
          # process AUX_IN special connections
          elsif ( $locInput_s =~ m/AUX_IN_(TOM|ATOM)/ )
          {
            my $Xom_s = $1;
            $xTimOut_h{$PbVar_s}{$locTim_s}{TIMx_IN_SRC} |= (0x6 << (rba_Gtm_Lib::GetNum($locTimChan_s) * 4));
            # set approprioate bit to '1' if selcted source is ATOM; TOM defaults to '0', so no action in case of TOM
            if ($Xom_s eq "ATOM")
            {
              $xTimOut_h{$PbVar_s}{$locTim_s}{TIMx_AUX_IN_SRC} |= (0x1 << rba_Gtm_Lib::GetNum($locTimChan_s));
            }
          }
          # process normal connections, exclude CICTRL channels
          elsif ( $locInput_s !~ m/CICTRL/ )
          {
            # get input data
            %dataInp_h = rba_Gtm_ActMachineType::GetTimInpData($locTim_s, $locTimChan_s, $locInput_s, $path_scripts_s);
            # shift to appropriate position and merge bitfield into register
            $xTimOut_h{$PbVar_s}{$locTim_s}{"$dataInp_h{Reg}"} |= $dataInp_h{Val} << $dataInp_h{Pos};
            $xTimOut_h{$PbVar_s}{$locTim_s}{Input}{$locTimChan_s} = $locInput_s;
          }
        }
      }
      # enter list into %xTimOut_h
      $xTimOut_h{$PbVar_s}{$locTim_s}{Chans}{$locTimChan_s}[0] = $locCtrl_s;
      $xTimOut_h{$PbVar_s}{$locTim_s}{Chans}{$locTimChan_s}[1] = $locFltRe_s;
      $xTimOut_h{$PbVar_s}{$locTim_s}{Chans}{$locTimChan_s}[2] = $locFltFe_s;
      $xTimOut_h{$PbVar_s}{$locTim_s}{Chans}{$locTimChan_s}[3] = $locTdu_s;
      $xTimOut_h{$PbVar_s}{$locTim_s}{User}{$locTimChan_s}     = $xTimChan_s;
      $xTimOut_h{$PbVar_s}{$locTim_s}{MainRef}{$locTimChan_s}  = $hashref_s;
      # fill TIM Pb look-up table
      $xTimLut_h{$xTimChan_s}{$PbVar_s} = $locTim_s."_".$locTimChan_s;
    }
  }
  # generate TIM output dumpfile
  conf_process::GenerateFile($path_Reports_s."rba_Gtm_xTimOut_h.txt",
                             "%xGlobOut_h:\n" . Dumper( \%xGlobOut_h ) .
                             "%xTimLut_h:\n" . Dumper( \%xTimLut_h ) .
                             "%xTimOut_h:\n" . Dumper( \%xTimOut_h ));

  ##############################
  #            TOM             #
  ##############################
  # TODO move that into a function
  # build up TOM out hash containing all init data, pre-fill with zeros.
  # this hash will be used to generate configuration C-structure
  foreach my $PbVar_s (sort {$a cmp $b} @xPbVars)
  {
    my $cntTom_s;
    my $cntTomCh_s;
#    print STDOUT "PbVar_s: $PbVar_s\n";
    for ($cntTom_s = 0; $cntTom_s < $locGtm_ch{TOM}{Modules}; $cntTom_s++)
    {
      for ($cntTomCh_s = 0; $cntTomCh_s < $locGtm_ch{TOM}{Channels}; $cntTomCh_s++)
      {
        # initialise registers: CHx_CTRL,          CHx_CN0, Chx_CM0  CHx_SR0, CHx_CM1, CHx_SR1
        my @TomRegs_a =       ( RBA_GTM_CH_UNUSED, 0x0,     0x0,     0x0,     0x0,     0x0 );
        push (@{$xTomOut_h{$PbVar_s}{"TOM$cntTom_s"}{Chans}{"CH$cntTomCh_s"}}, @TomRegs_a);
        $xTomOut_h{$PbVar_s}{"TOM$cntTom_s"}{User}{"CH$cntTomCh_s"}    = 'unused';
        $xTomOut_h{$PbVar_s}{"TOM$cntTom_s"}{MainRef}{"CH$cntTomCh_s"} = 'none';
      }
    }
  }

  # loop over configured TOMs in all Pb variants in global hash
  # fill TOM specific output hash $xTomOut_h
  # outer loop through all Pb variants
  foreach my $PbVar_s (keys %{$xConfig_h{Pb}})
  {
    my %locHash_h = %{$xConfig_h{Pb}{$PbVar_s}{Tom}};
    # inner loop through all configured TOMs in current Pb variant, sorted by channel name
    foreach my $xTomChan_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$PbVar_s}{Tom}})
    {
      # get reference for shorter access
      my $hashref_s     = $xConfig_h{Pb}{$PbVar_s}{Tom}{$xTomChan_s};
      my $locTom_s      = $hashref_s->{Module};
      my $locCtrl_s     = $hashref_s->{Ctrl};
      my $locCn0_s      = $hashref_s->{Cn0};
      my $locCm0_s      = $hashref_s->{Cm0};
      my $locSr0_s      = $hashref_s->{Sr0};
      my $locCm1_s      = $hashref_s->{Cm1};
      my $locSr1_s      = $hashref_s->{Sr1};
      my $locTomChan_s  = $hashref_s->{Channel};
      my @locOutput_a   = @{$hashref_s->{Output}};

      # not allowed for hexadecimal value, conversion needed
      $locCtrl_s = conf_process::GetInteger32Bit($locCtrl_s);
      # loop through all configured output connections
      # if no connection is required this hash is empty and no looping is done
      # only required for IFX controllers (JDP connections are pushed)
      # Important: TOMs need to be precessed before ATOMs because they have no alternative MSC routings!
      if ($xCpuType_h{Family} eq "MCU_RB_IFX_UC1")
      {
        foreach my $xHashRef_s (@locOutput_a)
        {
          # extract hash which represents one output connection
          my %hash_h = %{$xHashRef_s};
          my $each_s = each %hash_h;      # each in scalar context!
          # check if a connection is configured at all
          if ( $each_s !~ m/none/ )
          {
            my $locConn_s = $hash_h{Conn};
            my %locConn_h;
            # check if it is a MSC or another connection
            if ( $hash_h{Conn} =~ m/MSC/ )
            {
              my $xReturn_s = "";
              # SetMscOutConn for MSC connections
              $xReturn_s = SetMscOutConn("${locTom_s}_$locTomChan_s", $hash_h{Conn}, $PbVar_s, \%xOutConn_h );
              # check if connection request was successfull
              if ( $xReturn_s ne "" )
              {
                # generate error message
                push @{$hashref_s->{Error}}, ($xReturn_s);
                # mark channel as faulty
                $hashref_s->{Status} = "faulty";
                last;
              }
            }
            # this part covers Port
            elsif ( $hash_h{Conn} =~ m/PORT/ )
            {
              # get connection info (the error check is done in Forward step)
              %locConn_h = rba_Gtm_ActMachineType::GetOutputConnection("${locTom_s}_$locTomChan_s", $locConn_s, \%xCpuType_h, $path_scripts_s);
              # set output register accordingly
              $xOutConn_h{$PbVar_s}{Regs}{$locConn_h{Reg}} |= $locConn_h{Val} << $locConn_h{Pos};
            }
            # this part covers ADC & DSADC
            else
            {
              # get connection info (the error check is done in Forward step)
              %locConn_h = rba_Gtm_ActMachineType::GetOutputConnection("${locTom_s}_$locTomChan_s", $locConn_s, \%xCpuType_h, $path_scripts_s);
              # check if there is already a connection established
              if (exists($xOutConn_h{$PbVar_s}{Conns}{$locConn_s}{Orgn}))
              {
                # generate error message
                push @{$hashref_s->{Error}}, (
                       " Error in TOM configuration of channel $xTomChan_s\n" .
                       " Post build variant: $PbVar_s\n" .
                       " The desired output connection is already in use by: \n" .
                       " $xOutConn_h{$PbVar_s}{Conns}{$locConn_s}{Orgn}.\n");
                # mark channel as faulty
                $hashref_s->{Status} = "faulty";
              }
              else
              {
                # set output register accordingly
                $xOutConn_h{$PbVar_s}{Regs}{$locConn_h{Reg}}  |= $locConn_h{Val} << $locConn_h{Pos};
                $xOutConn_h{$PbVar_s}{Conns}{$locConn_s}{Orgn} = "${locTom_s}_$locTomChan_s ($xTomChan_s)";
              }
            }
          }
          else
          {
            # continue if no connection is configured
            next;
          }
        }
      }
      # enter list into %xTomOut_h
      $xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$locTomChan_s}[0] = $locCtrl_s;
      $xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$locTomChan_s}[1] = $locCn0_s;
      $xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$locTomChan_s}[2] = $locCm0_s;
      $xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$locTomChan_s}[3] = $locSr0_s;
      $xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$locTomChan_s}[4] = $locCm1_s;
      $xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$locTomChan_s}[5] = $locSr1_s;
      $xTomOut_h{$PbVar_s}{$locTom_s}{User}{$locTomChan_s}     = $xTomChan_s;
      $xTomOut_h{$PbVar_s}{$locTom_s}{MainRef}{$locTomChan_s}  = $hashref_s;

      # TODO: Interrupt request (rba_Gtm_Tom_1_Irq)

#      print "$xTomChan_s Channel: $hashref_s->{Channel}\n";
      # fill TOM Pb look-up table
      $xTomLut_h{$xTomChan_s}{$PbVar_s} = $locTom_s."_".$locTomChan_s;
    }
  }

  conf_process::GenerateFile($path_Reports_s."rba_Gtm_xTomOut_h.txt",
                             "%xTomLut_h:\n" . Dumper( \%xTomLut_h ) .
                             "\n%xTomOut_h:\n" . Dumper( \%xTomOut_h ));

  ##############################
  #           ATOM             #
  ##############################
  # TODO move that into a function
  # build up ATOM out hash containing all init data, pre-fill with zeros.
  # this hash will be used to generate configuration C-structure
  foreach my $PbVar_s (sort {$a cmp $b} @xPbVars)
  {
    my $cntAtom_s;
    my $cntAtomCh_s;
#    print STDOUT "PbVar_s: $PbVar_s\n";
    for ($cntAtom_s = 0; $cntAtom_s < $locGtm_ch{ATOM}{Modules}; $cntAtom_s++)
    {
      for ($cntAtomCh_s = 0; $cntAtomCh_s < $locGtm_ch{ATOM}{Channels}; $cntAtomCh_s++)
      {
        # initialised registers: CHx_CTRL,           CHx_CN0, Chx_CM0  CHx_SR0, CHx_CM1, CHx_SR1, CHx_RDADDR
        my @AtomRegs_a =        ( RBA_GTM_CH_UNUSED, 0x0,     0x0,     0x0,     0x0,     0x0,     0x0);
        push (@{$xAtomOut_h{$PbVar_s}{"ATOM$cntAtom_s"}{Chans}{"CH$cntAtomCh_s"}}, @AtomRegs_a);
        $xAtomOut_h{$PbVar_s}{"ATOM$cntAtom_s"}{User}{"CH$cntAtomCh_s"}    = 'unused';
        $xAtomOut_h{$PbVar_s}{"ATOM$cntAtom_s"}{MainRef}{"CH$cntAtomCh_s"} = 'none';
      }
    }
  }

  # loop over configured ATOMs in all Pb variants in main hash
  # fill ATOM specific output hash %xAtomOut_h
  # outer loop through all Pb variants
  foreach my $PbVar_s (keys %{$xConfig_h{Pb}})
  {
    # inner loop through all configured ATOMs in current Pb variant, sorted by channel name
    # this loop does only %xAtomOut_h handling, connections are handled below (IFX only)
    foreach my $xAtomChan_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$PbVar_s}{Atom}})
    {
        # get reference for shorter access
        my $hashref_s     = $xConfig_h{Pb}{$PbVar_s}{Atom}{$xAtomChan_s};
        my $locAtom_s     = $hashref_s->{Module};
        my $locCtrl_s     = $hashref_s->{Ctrl};
        my $locCn0_s      = $hashref_s->{Cn0};
        my $locCm0_s      = $hashref_s->{Cm0};
        my $locSr0_s      = $hashref_s->{Sr0};
        my $locCm1_s      = $hashref_s->{Cm1};
        my $locSr1_s      = $hashref_s->{Sr1};
        my $locAtomChan_s = $hashref_s->{Channel};
        my @locOutput_a   = @{$hashref_s->{Output}};
        # not allowed for hexadecimal value, conversion needed
        $locCtrl_s = rba_Gtm_Lib::Get32BitIntgr($locCtrl_s);
        # enter list into %xAtomOut_h
        $xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$locAtomChan_s}[0] = $locCtrl_s;
        $xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$locAtomChan_s}[1] = $locCn0_s;
        $xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$locAtomChan_s}[2] = $locCm0_s;
        $xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$locAtomChan_s}[3] = $locSr0_s;
        $xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$locAtomChan_s}[4] = $locCm1_s;
        $xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$locAtomChan_s}[5] = $locSr1_s;
        $xAtomOut_h{$PbVar_s}{$locAtom_s}{User}{$locAtomChan_s}     = $xAtomChan_s;
        $xAtomOut_h{$PbVar_s}{$locAtom_s}{MainRef}{$locAtomChan_s}  = $hashref_s;

        # TODO: Interrupt request (rba_Gtm_Tom_1_Irq)

        # fill ATOM Pb look-up table
        $xAtomLut_h{$xAtomChan_s}{$PbVar_s} = $locAtom_s."_".$locAtomChan_s;
    }

    # processing connections here is only required for IFX controllers (JDP connections are pushed)
    if ($xCpuType_h{Family} eq "MCU_RB_IFX_UC1")
    {
      # loop multiple times through all ATOMs to cover IFX MSC connection restrictions
      # it is required to process the MSC2 connections before all other MSC connections (if this would not be
      # required the whole loop could be removed)
      # the processing order of non-MSC connections is don't-care
      # Important: TOMs need to be precessed before ATOMs!
      for my $target ("MSC2", "MSC1", "MSC0", "PORT", "ADC", "DSADC")
      {
        # inner loop through all configured ATOMs in current Pb variant, sorted by channel name
        foreach my $xAtomChan_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$PbVar_s}{Atom}})
        {
          # get reference for shorter access
          my $hashref_s     = $xConfig_h{Pb}{$PbVar_s}{Atom}{$xAtomChan_s};
          my @locOutput_a   = @{$hashref_s->{Output}};
          my $locAtom_s     = $hashref_s->{Module};
          my $locAtomChan_s = $hashref_s->{Channel};

          # loop through all configured output connections
          # if no connection is required this hash is empty and no looping is done
          foreach my $xHashRef_s (@locOutput_a)
          {
            # extract hash which represents one output connection
            my %hash_h = %{$xHashRef_s};
            my $locConn_s = $hash_h{Conn};
            my %locConn_h;
            # check if it is a MSC or another connection
            if ( $locConn_s =~ m/MSC/ )
            {
              my $xReturn_s = "";
              # SetMscOutConn for MSC connections
              # do this only if the connection target matches the current loop to avoid double processing
              if ($locConn_s =~ m/$target/)
              {
                $xReturn_s = SetMscOutConn("${locAtom_s}_$locAtomChan_s", $locConn_s, $PbVar_s, \%xOutConn_h );
              }
              # check if connection request was successfull
              if ( $xReturn_s ne "" )
              {
                # generate error message
                push @{$hashref_s->{Error}}, ($xReturn_s);
                # mark channel as faulty
                $hashref_s->{Status} = "faulty";
                last;
              }
            }
            else
            {
              # get connection info (the error check is done in Forward step)
              # do this only if the connection target matches the current loop to avoid double processing
              if ($locConn_s =~ m/^$target/)
              {
#print "$locConn_s\n";
                %locConn_h = rba_Gtm_ActMachineType::GetOutputConnection("${locAtom_s}_$locAtomChan_s", $locConn_s, \%xCpuType_h, $path_scripts_s);
                # check if connection target is already in use (for ADC & DSADC)
                if ($target =~ m/ADC/)
                {
                  my $locReg_s = ($xOutConn_h{$PbVar_s}{Regs}{$locConn_h{Reg}} & (0xF << $locConn_h{Pos})) >> $locConn_h{Pos};
                  # check if there is already a connection established
                  if (exists($xOutConn_h{$PbVar_s}{Conns}{$locConn_s}{Orgn}))
                  {
                    # generate error message
                    push @{$hashref_s->{Error}}, (
                           " Error in ATOM configuration of channel $xAtomChan_s\n" .
                           " Post build variant: $PbVar_s\n" .
                           " The desired output connection is already in use by: \n" .
                           " $xOutConn_h{$PbVar_s}{Conns}{$locConn_s}{Orgn}.\n");
                    # mark channel as faulty
                    $hashref_s->{Status} = "faulty";

                  }
                  else
                  {
                    # set output register accordingly, set bit 4 (occupy bit)
                    $xOutConn_h{$PbVar_s}{Regs}{$locConn_h{Reg}}  |= $locConn_h{Val} << $locConn_h{Pos};
                    $xOutConn_h{$PbVar_s}{Conns}{$locConn_s}{Orgn} = "${locAtom_s}_$locAtomChan_s ($xAtomChan_s)";
                  }
                }
                # other (i.e. Port) connections are checked after pushing by Port
                else
                {
                  # set output register accordingly, set bit 4 (occupy bit)
                  $xOutConn_h{$PbVar_s}{Regs}{$locConn_h{Reg}}  |= $locConn_h{Val} << $locConn_h{Pos};
                  $xOutConn_h{$PbVar_s}{Conns}{$locConn_s}{Orgn} = "${locAtom_s}_$locAtomChan_s ($xAtomChan_s)";
                }
              }
            }
          }
        }
      }
    }
  }
  # generate some hashes into files
  conf_process::GenerateFile($path_Reports_s."rba_Gtm_xAtomOut_h.txt",
                             "%xAtomLut_h:\n" . Dumper( \%xAtomLut_h ) .
                             "\n%xAtomOut_h:\n" . Dumper( \%xAtomOut_h ));

  ##############################
  #            BRC             #
  ##############################
  {
    # outer loop through all Pb variants
    foreach my $PbVar_s (keys %{$xConfig_h{Pb}})
    {
      my $cntBrcSrc_s  = 0;
      my $cntBrcDest_s = 0;
      # inner loop through all configured BRCs in current Pb variant, sorted by channel name
      foreach my $xBrcId_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$PbVar_s}{Brc}})
      {
        # fill BRC Pb look-up table
        $xBrcLut_h{$xBrcId_s}{$PbVar_s} = $cntBrcSrc_s;
        # increment source counter
        $cntBrcSrc_s++;
        # initialise
        $xConfig_h{Pb}{$PbVar_s}{Brc}{$xBrcId_s}{regDest} = 0;
        # create BRC source specific array containing all output IDs with corresponding ARU address
        # loop through all ouput/destination IDs
        foreach my $xOutId_s (@{$xConfig_h{Pb}{$PbVar_s}{Brc}{$xBrcId_s}{DestId}})
        {
          # enter output ID to look-up table
          $xBrcOutLut_h{$xOutId_s}{$PbVar_s} = $cntBrcDest_s;
          # also add info about the parent BRC channel Id
          $xBrcOutLut_h{$xOutId_s}{Ch} = $xBrcId_s;
          # create enable mask for this channel
          $xConfig_h{Pb}{$PbVar_s}{Brc}{$xBrcId_s}{regDest} |= 1 << $cntBrcDest_s;
          # increment destination counter
          $cntBrcDest_s++;
        }
      }
      # check if there are too many BRC channeles in this Pb variant
      if ($cntBrcSrc_s > $locGtm_ch{BRC}{Channels})
      {
        conf_process::Exit("----------------------------------------------------\n" .
                           " Error in GTM - BRC configuration \n" .
                           " Too many BRC channels configured. \n" .
                           " A maximum number of $locGtm_ch{BRC}{Channels} is supported but  \n" .
                           " there are $cntBrcSrc_s channels configured in $PbVar_s. \n" .
                           "---------------------------------------------------- \n\n");
      }
      # check if there are too many BRC outputs in this Pb variant
      if ($cntBrcDest_s > $locGtm_ch{BRC}{Outputs})
      {
        conf_process::Exit("----------------------------------------------------\n" .
                           " Error in GTM - BRC configuration \n" .
                           " Too many BRC output/destination channels configured. \n" .
                           " A maximum number of $locGtm_ch{BRC}{Outputs} is supported but  \n" .
                           " there are $cntBrcDest_s channels configured in $PbVar_s. \n" .
                           "---------------------------------------------------- \n\n");
      }
    }
    # dump look-up tables
    conf_process::GenerateFile($path_Reports_s."rba_Gtm_xBrcOut_h.txt",
                               "%xBrcLut_h:\n" . Dumper( \%xBrcLut_h ) .
                               "\n%xBrcOutLut_h:\n" . Dumper( \%xBrcOutLut_h ));
  }

  #############################
  #           FIFO            #
  #############################
  {
    # pre-initialise %xFifoOut_h
    foreach my $PbVar_s (keys %{$xConfig_h{Pb}})
    {
      for my $Module ( 0 .. (-1 + $locGtm_ch{FIFO}{Modules}))
      {
        $xFifoOut_h{$PbVar_s}{"FIFO$Module"}{idxRam} = 0;
      }
    }

    # outer loop through all Pb variants
    foreach my $PbVar_s (keys %{$xConfig_h{Pb}})
    {
      # inner loop through all configured FIFOs
      foreach my $idFifo_s (keys %{$xConfig_h{Pb}{$PbVar_s}{Fifo}})
      {
        # get required RAM size
        my $numSize_s  = $xConfig_h{Pb}{$PbVar_s}{Fifo}{$idFifo_s}{Size};          # 1 .. 1024
        my $Module_s   = $xConfig_h{Pb}{$PbVar_s}{Fifo}{$idFifo_s}{Module};        # FIFO0, FIFO1
        my $Channel_s  = $xConfig_h{Pb}{$PbVar_s}{Fifo}{$idFifo_s}{Channel};       # CH0 .. CH7
        my $idxRam_s   = $xFifoOut_h{$PbVar_s}{$Module_s}{idxRam};
        # now determine start and end address for this channel based on the current RAM index of this module
        $xFifoOut_h{$PbVar_s}{$Module_s}{$Channel_s}{Start} = $idxRam_s;
        $xFifoOut_h{$PbVar_s}{$Module_s}{$Channel_s}{End}   = $idxRam_s + ($numSize_s-1);
        # don't forget to adjust the RAM index
        $xFifoOut_h{$PbVar_s}{$Module_s}{idxRam} = $idxRam_s + $numSize_s;
        # fill FIFO Pb look-up table
        $xFifoLut_h{$idFifo_s}{$PbVar_s} = "${Module_s}_$Channel_s";

        # for FIFO writes to ATOM place the FIFO ARU address in the RDADDR register of ATOM
        if (  ($xConfig_h{Pb}{$PbVar_s}{Fifo}{$idFifo_s}{RwTargetType} eq "Atom")
           && ($xConfig_h{Pb}{$PbVar_s}{Fifo}{$idFifo_s}{AruDir}       eq "WRITE")
           )
        {
          my $AruConn_s = $xConfig_h{Pb}{$PbVar_s}{Fifo}{$idFifo_s}{AruConn};
          # extract ATOM ID
          $AruConn_s =~ s/ARU_ATOM_WRITE_(.*)/$1/;
          # resolve ATOM name to module and number
          my $xAtom_s   = $xAtomLut_h{$AruConn_s}{$PbVar_s};
          my $numAtom_s;
          my $numAtomChan_s;
          $xAtom_s =~ m/(.+)_(.+)/;
          $numAtom_s = $1;
          $numAtomChan_s = $2,
          # set RDADDR initial value
          $xAtomOut_h{$PbVar_s}{$numAtom_s}{Chans}{$numAtomChan_s}[6] = $xConfig_h{Pb}{$PbVar_s}{Fifo}{$idFifo_s}{AruAdr};
        }
      }
    }
    # dump look-up tables
    conf_process::GenerateFile($path_Reports_s."rba_Gtm_xFifoOut_h.txt",
                               "%xFifoLut_h:\n" . Dumper( \%xFifoLut_h ) .
                               "\n%xFifoOut_h:\n" . Dumper( \%xFifoOut_h ));
  }
  #############################
  #        FIFO output        #
  #############################
  {
    my $xFifoEnums_s   = "";   # enumeration list of all FIFO signal Ids
    my $xFifoDef_s     = "";   # channel configuration present macros
    my $xFifoLut_s     = "";   # FIFO look-up table

    # fill look-up table as some channels might be only present in one Pb variant
    # generate FIFO loop-up table to symbolically access FIFO channels
    $xFifoLut_s .= "const struct FifoChan_st rba_Gtm_FifoRslvr_acst[RBA_GTM_NUM_FIFOIDS_E][RBA_GTM_NUM_PB_VRNT_E] =\n";
    $xFifoLut_s .= "{\n";
    $xFifoLut_s .= "    //". "   Mod,   Ch,   ARU   RAM   RAM    "x$locGtm_ch{Num}{Pb} . "\n";
    $xFifoLut_s .= "    //". "               comm, Strt,  End    "x$locGtm_ch{Num}{Pb} . "\n";

    # enumeration list of Fifo channels and outputs
    $xFifoEnums_s .= "typedef enum\n".
                    "{\n";

    # loop through all Fifo Ids
    foreach my $idFifo_s (sort {$a cmp $b} keys %xFifoLut_h)
    {
      $xFifoLut_s    .= "    { ";
      $xFifoEnums_s  .= "    rba_Gtm_Fifo_$idFifo_s,\n";
      $xFifoDef_s    .= "#define RBA_GTM_FIFO_" . uc($idFifo_s) . "_CONF\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        # if FIFO Id is not configured in this variant add 0xFF to indicate that
        if ( !exists($xFifoLut_h{$idFifo_s}{$xPbVar_s}) )
        {
          $xFifoLut_s .= sprintf("{ %4s, %4s, %#5x, %4s, %4s }, ",
                                 0xFF,
                                 0xFF,
                                 0x1FF,
                                 1025,
                                 1025);
        }
        else
        {
          my $adrFifoRead = 0x1FE;
          my $xFifoCh_s   = $xFifoLut_h{$idFifo_s}{$xPbVar_s};
          my $FifoMod;
          my $FifoCh;
          my $adrStart;
          my $adrEnd;

          $xFifoCh_s =~ m/^(FIFO\d)_(CH\d)$/;
          $FifoMod  = $1;
          $FifoCh   = $2;
          $adrStart = $xFifoOut_h{$xPbVar_s}{$FifoMod}{$FifoCh}{Start};
          $adrEnd   = $xFifoOut_h{$xPbVar_s}{$FifoMod}{$FifoCh}{End};
          # get configured ARU address if it's a read (else it defaulte to 0x1FE)
          if ($xConfig_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{AruDir} eq "READ")
          {
            $adrFifoRead = $xConfig_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{AruAdr};
          }
          # write C-table entry
          $xFifoLut_s .= sprintf("{ %4s, %4s, %#5x, %4s, %4s }, ",
                                 rba_Gtm_Lib::GetNum($FifoMod),
                                 rba_Gtm_Lib::GetNum($FifoCh),
                                 $adrFifoRead,
                                 $adrStart,
                                 $adrEnd);
        }
      }
      $xFifoLut_s  .= "},    // $idFifo_s\n";
    }
    $xFifoLut_s    .= "};\n";
    $xFifoEnums_s  .= "    RBA_GTM_NUM_FIFOIDS_E,\n";
    $xFifoEnums_s  .= "    RBA_GTM_FIFO_INVALID_E\n";
    $xFifoEnums_s  .= "} rba_Gtm_FifoId_ten;\n\n";

    $xFifoEnums_s .= "#define RBA_GTM_NUM_FIFOIDS " . scalar keys (%xFifoLut_h) . "\n\n";

    # replace all FIFO placeholders in h- and c-template
    {
      my %xReplacement_h;
      $xReplacement_h{RBA_GTM_PB_FIFO_LOOKUP}    = \$xFifoLut_s;
      $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, \%xReplacement_h);
      %xReplacement_h = ();
      $xReplacement_h{RBA_GTM_PB_FIFO_ENUMS}  = \$xFifoEnums_s;
      $xReplacement_h{RBA_GTM_PB_FIFO_MACROS} = \$xFifoDef_s;
      $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, \%xReplacement_h);
    }
  }

  ##############################
  #            CMP             #
  ##############################
  {
    my $xCmpEnums_s = "";   # enumeration list of all CMP signal Ids
    my $xCmpDef_s   = "";   # CMP channel configuretion present macros
    my $xCmpLut_s   = "";   # CMP look-up table
    my $xCmpCfg_s   = "";   # storage for CMP C-array

    # fill look-up table: outer loop through all Pb variants
    foreach my $PbVar_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}})
    {
      # inner loop through all configured CMPs in current Pb variant, sorted by channel name
      foreach my $xCmpId_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$PbVar_s}{Cmp}})
      {
        # fill CMP Pb look-up table
        $xCmpLut_h{$xCmpId_s}{$PbVar_s} = $xConfig_h{Pb}{$PbVar_s}{Cmp}{$xCmpId_s}{Idx};
      }
    }
    # add number of configured CMPs
    $xCmpDef_s .= "#define RBA_GTM_NUM_CMPIDS " . keys (%xCmpLut_h) . "\n\n";
    # generate TIM loop-up table to symbolically access TIM channels
    $xCmpLut_s   .= "const uint8 rba_Gtm_CmpRslvr_acu8[RBA_GTM_NUM_CMPIDS_E][RBA_GTM_NUM_PB_VRNT_E] =\n";
    $xCmpLut_s   .= "{\n";
    $xCmpEnums_s .= "typedef enum\n".
                    "{\n";
    # loop through all Cmp Ids
    foreach my $xCmpId_s (sort {$a cmp $b} keys %xCmpLut_h)
    {
      $xCmpLut_s   .= "    { ";
      $xCmpEnums_s .= "    rba_Gtm_Cmp_$xCmpId_s,\n";
      $xCmpDef_s   .= "#define  RBA_GTM_CMP_" . uc($xCmpId_s) . "_CONF\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        # if Cmp Id is not configured in this variant ad a NULL_PTR to indicate that
        if ( !exists($xCmpLut_h{$xCmpId_s}{$xPbVar_s}) )
        {
          # fill look-up table in case channel is not present in current Pb variant
          $xCmpLut_h{$xCmpId_s}{$xPbVar_s} = "NULL_PTR" ;
          $xCmpLut_s .= "0xFF, ";
        }
        else
        {
          $xCmpLut_s .= "$xCmpLut_h{$xCmpId_s}{$xPbVar_s},  ";
        }
      }
      $xCmpLut_s  .= " },     // $xCmpId_s\n";
    }
    $xCmpLut_s .= "};\n";
    $xCmpEnums_s .= "    RBA_GTM_NUM_CMPIDS_E,\n";
    $xCmpEnums_s .= "    RBA_GTM_CMP_INVALID_E\n";
    $xCmpEnums_s .= "} rba_Gtm_CmpId_ten;\n";

    $dataPBcfgHt_s =~ s/<\/RBA_GTM_PB_CMP_ENUMS\/>/$xCmpEnums_s/;
    $dataPBcfgHt_s =~ s/<\/RBA_GTM_PB_CMP_MACROS\/>/$xCmpDef_s/;
    $dataPBcfgCt_s =~ s/<\/RBA_GTM_PB_CMP_LOOKUP\/>/$xCmpLut_s/;
  }

  ##############################
  #            SPE             #
  ##############################
  {
    my $xSpeEnums_s = "";   # enumeration list of all SPE signal Ids
    my $xSpeDef_s   = "";   # SPE channel configuretion present macros
    my $xSpeLut_s   = "";   # SPE look-up table

    # fill look-up table: outer loop through all Pb variants
    foreach my $PbVar_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}})
    {
      # inner loop through all configured SPEs in current Pb variant, sorted by channel name
      foreach my $xSpeId_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$PbVar_s}{Spe}})
      {
        # fill SPE Pb look-up table
        $xSpeLut_h{$xSpeId_s}{$PbVar_s} = rba_Gtm_Lib::GetNum($xConfig_h{Pb}{$PbVar_s}{Spe}{$xSpeId_s}{Module});
      }
    }
    # add number of configured SPEs
    $xSpeDef_s .= "#define RBA_GTM_NUM_SPEIDS " . keys (%xSpeLut_h) . "\n\n";
    # generate SPE loop-up table to symbolically access TIM channels
    $xSpeLut_s   .= "const struct SpeChan_st rba_Gtm_SpeRslvr_acst[RBA_GTM_NUM_SPEIDS_E][RBA_GTM_NUM_PB_VRNT_E] =\n";
    $xSpeLut_s   .= "{\n";
    $xSpeEnums_s .= "typedef enum\n".
                    "{\n";
    # loop through all Spe Ids
    foreach my $xSpeId_s (sort {$a cmp $b} keys %xSpeLut_h)
    {
      $xSpeLut_s   .= "    { ";
      $xSpeEnums_s .= "    rba_Gtm_Spe_$xSpeId_s,\n";
      $xSpeDef_s   .= "#define  RBA_GTM_SPE_" . uc($xSpeId_s) . "_CONF\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        # if Spe Id is not configured in this variant ad a NULL_PTR to indicate that
        if ( !exists($xSpeLut_h{$xSpeId_s}{$xPbVar_s}) )
        {
          # fill look-up table in case channel is not present in current Pb variant
          $xSpeLut_h{$xSpeId_s}{$xPbVar_s} = "NULL_PTR" ;
          $xSpeLut_s .= "{ 255u, 0x00000000u }, ";
        }
        else
        {
          #$xSpeLut_s .= $xSpeLut_h{$xSpeId_s}{$xPbVar_s};
          $xSpeLut_s .= sprintf("{%4su, 0x%08Xu }, ",
                                $xSpeLut_h{$xSpeId_s}{$xPbVar_s},
                                $xConfig_h{Pb}{$xPbVar_s}{Spe}{$xSpeId_s}{Ctrl}
                               );
        }
      }
      $xSpeLut_s  .= " },     // $xSpeId_s\n";
    }
    $xSpeLut_s .= "};\n";
    $xSpeEnums_s .= "    RBA_GTM_NUM_SPEIDS_E,\n";
    $xSpeEnums_s .= "    RBA_GTM_SPE_INVALID_E\n";
    $xSpeEnums_s .= "} rba_Gtm_SpeId_ten;\n";

    $dataPBcfgHt_s =~ s/<\/RBA_GTM_PB_SPE_ENUMS\/>/$xSpeEnums_s/;
    $dataPBcfgHt_s =~ s/<\/RBA_GTM_PB_SPE_MACROS\/>/$xSpeDef_s/;
    $dataPBcfgCt_s =~ s/<\/RBA_GTM_PB_SPE_CONF\/>/$xSpeLut_s/;
  }

  conf_process::GenerateFile($path_Reports_s."rba_Gtm_MiscOut_h.txt",
                             "%locGtm_ch:\n" . Dumper( \%locGtm_ch ) .
                             "%xCmpLut_h:\n" . Dumper( \%xCmpLut_h ) .
                             "%xSpeLut_h:\n" . Dumper( \%xSpeLut_h ));

  ##############################
  #            MCS             #
  ##############################
  # TODO move that into a function
  # build up MCS out hash containing all necessary data
  foreach my $PbVar_s (sort {$a cmp $b} @xPbVars)
  {
    my $cntMcs_s;
    my $cntMcsCh_s;
    for ($cntMcs_s = 0; $cntMcs_s < $locGtm_ch{MCS}{Modules}; $cntMcs_s++)
    {
      for ($cntMcsCh_s = 0; $cntMcsCh_s < $locGtm_ch{MCS}{Channels}; $cntMcsCh_s++)
      {
        $xMcsOut_h{$PbVar_s}{"MCS$cntMcs_s"}{Chans}{"Ch$cntMcsCh_s"}{Name}   = 'unused';
        $xMcsOut_h{$PbVar_s}{"MCS$cntMcs_s"}{Chans}{"Ch$cntMcsCh_s"}{VarPtr} = 0x0;
        $xMcsOut_h{$PbVar_s}{"MCS$cntMcs_s"}{MainRef}{"Ch$cntMcsCh_s"} = 'none';
      }
      $xMcsOut_h{$PbVar_s}{"MCS$cntMcs_s"}{cntAruAdr}        = 0;
      $xMcsOut_h{$PbVar_s}{"MCS$cntMcs_s"}{Source}           = "";
      $xMcsOut_h{$PbVar_s}{"MCS$cntMcs_s"}{SmallestUsedChan} = 8;
      @{$xMcsOut_h{$PbVar_s}{"MCS$cntMcs_s"}{Structure}}     = ();
    }
  }

  # loop over configured MCS channels in all Pb variants in main hash
  # fill MCS specific output hash %xMcsOut_h
  # outer loop through all Pb variants
  foreach my $xPbVar_s (keys %{$xConfig_h{Pb}})
  {
    # inner loop through all configured MCS channels in current Pb variant, sorted by channel name
    foreach my $xMcsChan_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Chan}})
    {
      # get reference for shorter access
      my $hashref_s    = $xConfig_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xMcsChan_s};
      my $numMod_s     = $hashref_s->{Module};
      my $xChannel_s   = $hashref_s->{Channel};
      my $xFunction_s  = $hashref_s->{Function};
      my $swtMulInst_s = $xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{MulInst};
      # update start label
      if ($xChannel_s < $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{SmallestUsedChan})
      {
        $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{SmallestUsedChan} = $xChannel_s;
      }

      # loop through all variables
      foreach my $xVar_s (sort {$a cmp $b} keys %{$hashref_s->{Vars}})
      {
        # extract hash which represents one output connection
        #my %hash_h = %{$xHashRef_s};
        my $xValue_s = $hashref_s->{Vars}{$xVar_s};    #$hash_h{Var};
          # check if variable is an array, treat it seperately
#          if ( $xVar_s =~ m/^(.*)\[(\d+)\]/ )
#          {
#            for (my $cntArr_s = 0; $cntArr_s < $2; $cntArr_s++)
#            {
#              # remove [..]
#              $xVar_s =~ s/^(.*)\[(\d+)\]/$1/;
#              $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{Chans}{"Ch$xChannel_s"}{Vars}{$xVar_s} = $xValue_s;
#            }
#          }
#        else
        {
          # check if an ARU address needs to be replaced
          if ( $xValue_s =~ m/^ARU_TIM_READ_(.*)/ )
          {
            # first, get actual TIM channel
            $xValue_s = $xTimLut_h{$1}{$xPbVar_s};
            # then resolve to ARU address
            $xValue_s = rba_Gtm_Lib::GetAruAddress($xValue_s);
          }
          if ( $xValue_s =~ m/^ARU_ATOM_READ_(.*)/ )
          {
            $xValue_s = $xAtomLut_h{$1}{$xPbVar_s};
            $xValue_s = rba_Gtm_Lib::GetAruAddress($xValue_s);
          }
          if ( $xValue_s =~ m/^ARU_BRC_READ_(.*)/ )
          {
            $xValue_s = rba_Gtm_Lib::GetAruAddress("BRC_CH0") + $xBrcOutLut_h{$1}{$xPbVar_s};
          }
          if ( $xValue_s =~ m/^ARU_([A-Z]+)_WRITE_(.*)/ )
          {
            # the MCS write slot address is stored here: $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{cntAruAdr}
            my $cntAruAdr_s   = $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{cntAruAdr};
            my $WriteTarget_s = $1;
            my $TargetId_s    = $2;
            # take value from MCS write address counter, directly calculte actual address
            #           MCA base + consecutive MCS internal address (is incremented) + MCS module offset                                +
            # $xValue_s = ((119 + $cntAruAdr_s + ($numMod_s * 24)) << 5) | $cntAruAdr_s;
            $xValue_s = (119 + $cntAruAdr_s + ($numMod_s * 24));
            $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{cntAruAdr}++;
            # in case of ATOM target write address value into RDADDR register
            if ( $WriteTarget_s eq "ATOM" )
            {
              # resolve ATOM name to module and number
              my $xAtom_s   = $xAtomLut_h{$TargetId_s}{$xPbVar_s};
              my $numAtom_s;
              my $numAtomChan_s;
              $xAtom_s =~ m/(.+)_(.+)/;
              $numAtom_s = $1;
              $numAtomChan_s = $2,
              # set RDADDR initial value
              $xAtomOut_h{$xPbVar_s}{$numAtom_s}{Chans}{$numAtomChan_s}[6] = $xValue_s;
            }
            # or internal and external address into $xValue_s
            $xValue_s = ($xValue_s << 5) | $cntAruAdr_s;
          }
          # add to output hash
          $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{Chans}{"Ch$xChannel_s"}{Vars}{$xVar_s} = $xValue_s;
        }
      }
      # loop through all channel specific arrays
      foreach my $xVar_s (sort {$a cmp $b} keys %{$hashref_s->{Arrs}})
      {
        # extrace size value
        my $xSize_s = $hashref_s->{Arrs}{$xVar_s};
        # directly add to output hash
        $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{Chans}{"Ch$xChannel_s"}{Arrs}{$xVar_s} = $xSize_s;
      }
      # if it is a multiple instance funtion check if it has global variables
      if ( $swtMulInst_s eq "yes" )
      {
        # loop through all global variables
        foreach my $xVarName_s (sort {$a cmp $b}
                                keys %{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{GlobVars}})
        {
          # place them in the GlobVar hash in %xMcsOut_h
          $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{GlobVars}{$xFunction_s}{$xVarName_s} =
                         $xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{GlobVars}{$xVarName_s};
        }
      }
      # write output hash
      $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{Chans}{"Ch$xChannel_s"}{Name} = $xMcsChan_s;
      $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{Chans}{"Ch$xChannel_s"}{Func} = $xFunction_s;
      $xMcsOut_h{$xPbVar_s}{"MCS$numMod_s"}{MainRef}{"Ch$xChannel_s"}     = $hashref_s;
#      $xMcsOut_h{"MCS$numMod_s"}{"Ch$xChannel_s"}{SrcPath} = $xSrcPath_s;
#      @{$xMcsOut_h{"MCS$numMod_s"}{"Ch$xChannel_s"}{Vars}} = @locVars_a;

      # fill MCS Pb look-up table
      $xMcsLut_h{Chan}{$xMcsChan_s}{$xPbVar_s}{Func}   = $xFunction_s;
      $xMcsLut_h{Chan}{$xMcsChan_s}{$xPbVar_s}{HwMod}  = "MCS${numMod_s}";
      $xMcsLut_h{Chan}{$xMcsChan_s}{$xPbVar_s}{HwChan} = "Ch$xChannel_s";
      if (!(exists $xMcsLut_h{Func}{$xFunction_s}))
      {
        $xMcsLut_h{Func}{$xFunction_s} = 1;
      }
      else
      {
        $xMcsLut_h{Func}{$xFunction_s}++;
      }
    }

    # second inner loop through all present MCS modules to take care for module specific settings
    foreach my $xMcsModule_s (sort {$a cmp $b} keys %{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Module}})
    {
      # take care for scheduling configuration
      my $Sched_s = $xConfig_h{Pb}{$xPbVar_s}{Mcs}{Module}{$xMcsModule_s}{Scheduling};

      if ( $Sched_s eq "Accelerated" )
      {
        $xMcsOut_h{$xPbVar_s}{$xMcsModule_s}{Ctrl} = 0x0;
      }
      else
      {
        $xMcsOut_h{$xPbVar_s}{$xMcsModule_s}{Ctrl} = 0x1;
      }
    }
  }


  ######################################
  #          Pb Lookup:output          #
  ######################################
  {
    my $xPbEnum_s   = "";
    my $xPbLookup_s = "";
    my $xPbExt_s    = "";
    my $xPbReDef_s  = "";
    my $comment_s   = "redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1";
    my @xPbVar_a    = sort {$a cmp $b} @{$locGtm_ch{Pb}{Vars}};
    my @data_a      = ();

    # generate enum list of all configured Pb variants
    $xPbEnum_s   .= "typedef enum\n" .
                    "{\n";
    # scan all variants
    foreach my $xPbVar_s (@xPbVar_a)
    {
      $xPbEnum_s   .= "    ${xPbVar_s}_E,\n";
      $xPbLookup_s .= "rba_Gtm_ConfigType const ${xPbVar_s} = ${xPbVar_s}_E;\n";
      $xPbExt_s    .= "extern rba_Gtm_ConfigType const ${xPbVar_s};\n";
    }
    $xPbEnum_s   .= "    RBA_GTM_NUM_PB_VRNT_E\n" .
                    "} rba_Gtm_ConfigType;\n";

    # create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
    if (scalar(@xPbVar_a) > 1)
    {
      # create a @data_a member for each Pb variant
      foreach my $value_s (@xPbVar_a)
      {
        push @data_a, ["rba_Gtm_Config" . ExtractPostBuildName($value_s), $value_s];
      }
    }
    else
    {
      # special treatment in case only one PB variant is present (as per AUTOSAR requirement)
      push @data_a, ["rba_Gtm_Config", $xPbVar_a[0]];
    }
    # call conf_process::GetCDefine to generate all macros
    $xPbReDef_s = conf_process::GetCDefine($comment_s, ["unused", "unused"], \@data_a);
    # generate rba_Gtm_ConfigType

    # substitue placeholders in $xContentHt_s
    $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, {RBA_GTM_PB_PBENUMS   => \$xPbEnum_s});
    $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, {RBA_GTM_PB_REDEFS    => \$xPbReDef_s});
    $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, {RBA_GTM_PB_EXTERNALS => \$xPbExt_s});
    # substitue placeholders in $xContentHt_s
    $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, {RBA_GTM_PB_LOOKUP => \$xPbLookup_s});
  }

  ######################################
  #            TIM:output              #
  ######################################
  {
    my $xTimEnums_s = "";   # enumeration list of all TIM signal Ids
    my $xTimDef_s   = "";   # timer configuration present macros
    my $xTimLut_s   = "";   # TIM look-up table
    my $xTimCfg_s   = "";   # storage for TIM C-array

    # fill look-up table as some channels might be only present in one Pb variant
    # generate TIM loop-up table to symbolically access TIM channels
    $xTimLut_s .= "struct TimChan_st const rba_Gtm_TimRslvr_acst[RBA_GTM_NUM_TIMIDS_E][RBA_GTM_NUM_PB_VRNT_E] =\n";
    $xTimLut_s .= "{\n";

    $xTimEnums_s .= "typedef enum\n".
                    "{\n";
    # loop through all Tim Ids
    foreach my $xTimId_s (sort {$a cmp $b} keys %xTimLut_h)
    {
      $xTimLut_s   .= "    { ";
      $xTimEnums_s .= "    rba_Gtm_Tim_$xTimId_s,\n";
      $xTimDef_s   .= "#define  RBA_GTM_TIM_" . uc($xTimId_s) . "_CONF\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        # if TIM Id is not configured in this variant ad a NULL_PTR to indicate that
        if ( !exists($xTimLut_h{$xTimId_s}{$xPbVar_s}) )
        {
          $xTimLut_h{$xTimId_s}{$xPbVar_s} = "NULL_PTR" ;
          $xTimLut_s .= "{ 0xFF, 0xFF }, ";
        }
        else
        {
          my $xTimCh_s = $xTimLut_h{$xTimId_s}{$xPbVar_s};
          $xTimCh_s =~ m/^TIM(\d)_CH(\d)$/;
          $xTimLut_s .= "{ $1, $2 },       ";
        }
      }
      $xTimLut_s  .= " },     // $xTimId_s\n";
    }
    $xTimLut_s .= "};\n";
    $xTimEnums_s .= "    RBA_GTM_NUM_TIMIDS_E,\n";
    $xTimEnums_s .= "    RBA_GTM_TIM_INVALID_E\n";
    $xTimEnums_s .= "} rba_Gtm_TimId_ten;\n";

    # generate TIM initialisation array (registers CTRL, FLT_RE, FLT_FE, TDU) & TIMINSEL
    $xTimCfg_s .= "rba_Gtm_TimModCfg_tst const rba_Gtm_TimCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_TIM_MODULES] =\n";
    $xTimCfg_s .= "{\n";

    # outer loop through each pb variant
    foreach my $PbVar_s (sort {$a cmp $b} keys %xTimOut_h)
    {
      my $cntTim_s;
      $xTimCfg_s .= "    // $PbVar_s\n";
      $xTimCfg_s .= "    {\n";

      # loop through each TIM module
      foreach my $locTim_s (sort keys %{$xTimOut_h{$PbVar_s}})
  #    for ($cntTim_s = 0; $cntTim_s < $locGtm_ch{TIM}{Modules}; $cntTim_s++)
      {
        $xTimCfg_s .= "        // $locTim_s rba_Gtm_TimModCfg_tst\n";
        $xTimCfg_s .= "        {\n";
        $xTimCfg_s .= "            {\n";
        # loop through all TIM channels within a module
        foreach my $TimChan_s (sort keys %{$xTimOut_h{$PbVar_s}{$locTim_s}{Chans}})
        {
#                       sprintf("%s %#10.1x, %#10.1x, %#10.1x, %#10.1x, %#10.1x, %#10.1x },  %s",
          $xTimCfg_s .= sprintf("%s %#11.1x, %#11.1x, %#11.1x, %#11.1x }, %s",
                                 "                {",
                                 "$xTimOut_h{$PbVar_s}{$locTim_s}{Chans}{$TimChan_s}[0]",
                                 "$xTimOut_h{$PbVar_s}{$locTim_s}{Chans}{$TimChan_s}[1]",
                                 "$xTimOut_h{$PbVar_s}{$locTim_s}{Chans}{$TimChan_s}[2]",
                                 "$xTimOut_h{$PbVar_s}{$locTim_s}{Chans}{$TimChan_s}[3]",
                                 "// $locTim_s\_$TimChan_s");
          if ( $xTimOut_h{$PbVar_s}{$locTim_s}{User}{$TimChan_s} ne 'unused' )
          {
            $xTimCfg_s .= ", user: $xTimOut_h{$PbVar_s}{$locTim_s}{User}{$TimChan_s}";
          }
          $xTimCfg_s .= "\n";
        }
        $xTimCfg_s .= "            },\n";
        # TIMx_AUX_IN_SRC
        $xTimCfg_s .= " "x12 . sprintf("0x%08XuL, // TIMx_AUX_IN_SRC\n", $xTimOut_h{$PbVar_s}{$locTim_s}{TIMx_AUX_IN_SRC});
        # TIMx_IN_SRC
        $xTimCfg_s .= " "x12 . sprintf("0x%08XuL, // TIMx_IN_SRC\n", $xTimOut_h{$PbVar_s}{$locTim_s}{TIMx_IN_SRC});
        # routing registers only exist in IFX machine types
        if ($xCpuType_h{Family} eq "MCU_RB_IFX_UC1")
        {
          # place the TIMINSEL register content
          $xTimCfg_s .= " "x12 . sprintf("0x%08XuL, // TIMINSEL\n", $xTimOut_h{$PbVar_s}{$locTim_s}{"${locTim_s}INSEL"});
          # place the DSADCINSEL register content
          $xTimCfg_s .= " "x12 . sprintf("0x%08XuL  // DSADCINSEL\n", $xTimOut_h{$PbVar_s}{$locTim_s}{DSADCINSEL});
        }
        else
        {
          # nothing to be done for JDP / ST here
          # place an empty array for now
#          $xTimCfg_s .= " "x12 . "{0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}\n";
        }
        $xTimCfg_s .= "        },\n";
      }
      $xTimCfg_s .= "    }, // end $PbVar_s\n";
    }
    $xTimCfg_s .= "};\n";
    # replace all placeholders in h- and c-template
    {
      my %xReplacement_h;
      $xReplacement_h{RBA_GTM_PB_TIM_REGS}   = \$xTimCfg_s;
      $xReplacement_h{RBA_GTM_PB_TIM_LOOKUP} = \$xTimLut_s;
      $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, \%xReplacement_h);
      %xReplacement_h = ();
      $xReplacement_h{RBA_GTM_PB_TIM_ENUMS}  = \$xTimEnums_s;
      $xReplacement_h{RBA_GTM_PB_TIM_MACROS} = \$xTimDef_s;
      $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, \%xReplacement_h);
    }
  }

  ######################################
  #            TOM:output              #
  ######################################
  {
    my $xTomEnums_s = "";    # enumeration list of all TOM signal Ids
    my $xTomDef_s   = "";    # timer configuration present macros
    my $xTomLut_s   = "";    # TOM look-up table
    my $xTomCfg_s  = "";     # storage for TOM C-array

    # fill look-up table as some channels might be only present in one Pb variant
    # generate TOM loop-up table to symbolically access TOM channels
    $xTomLut_s .= "struct TomChan_st const rba_Gtm_TomRslvr_acst[RBA_GTM_NUM_TOMIDS_E][RBA_GTM_NUM_PB_VRNT_E] =\n";
    $xTomLut_s .= "{ //  ";
    # quickly loop through all existing Pb variants to generate row descriptor
    foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
    {
      $xTomLut_s .= sprintf("%-16s", $xPbVar_s.",");
    }
    $xTomLut_s .= "\n";
    $xTomEnums_s .= "typedef enum\n".
                    "{\n";
    # loop through all Tom Ids
    foreach my $xTomId_s (sort {$a cmp $b} keys %xTomLut_h)
    {
      $xTomLut_s   .= "    { ";
      $xTomEnums_s .= "    rba_Gtm_Tom_$xTomId_s,\n";
      $xTomDef_s   .= "#define RBA_GTM_TOM_" . uc($xTomId_s) . "_CONF\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        # if TOM Id is not configured in this variant ad a NULL_PTR to indicate this
        if ( !exists($xTomLut_h{$xTomId_s}{$xPbVar_s}) )
        {
          $xTomLut_h{$xTomId_s}{$xPbVar_s} = "NULL_PTR" ;
          $xTomLut_s .= "{ 0xFF, 0xFF }, ";
          #$xTomLut_s .= "NULL_PTR,           ";
        }
        else
        {
          my $xTomCh_s = $xTomLut_h{$xTomId_s}{$xPbVar_s};
          $xTomCh_s =~ m/^TOM(\d)_CH(\d+)$/;
          $xTomLut_s .= sprintf("{ %#1s, %#2s },      ", "$1", "$2");
          #$xTomLut_s .= "&GTM.$xTomLut_h{$xTomId_s}{$xPbVar_s}\_CTRL, ";
        }
      }
      $xTomLut_s  .= " },    // $xTomId_s\n";
    }
    $xTomLut_s .= "};\n";
    $xTomEnums_s .= "    RBA_GTM_NUM_TOMIDS_E,\n";
    $xTomEnums_s .= "    RBA_GTM_TOM_INVALID_E\n";
    $xTomEnums_s .= "} rba_Gtm_TomId_ten;\n";


# rba_Gtm_TomChanCfg_tst

    # generate TOM initialisation array (registers CTRL, Cn0, Cm0, Sr0, Cm1, Sr1)
    $xTomCfg_s .= "rba_Gtm_TomChanCfg_tst const rba_Gtm_TomCfg_acst[RBA_GTM_NUM_PB_VRNT_E]".
                                                                  "[RBA_GTM_NUM_TOM_MODULES]".
                                                                  "[RBA_GTM_NUM_TOM_CHANS] =\n";
    $xTomCfg_s .= "{\n";
    # outer loop through each pb variant
    foreach my $PbVar_s (sort {$a cmp $b} keys %xTomOut_h)
    {
      $xTomCfg_s .= "    // $PbVar_s\n";
      $xTomCfg_s .= "    {\n";

      # loop through each TOM module
      foreach my $locTom_s (sort keys %{$xTomOut_h{$PbVar_s}})
      {
        $xTomCfg_s .= "        // $locTom_s:    CTRL,        CN0,        CM0,        SR0,        CM1,        SR1\n";
        $xTomCfg_s .= "        {\n";
        # loop through all TOM channel within a module, sort ascending (channel) numbers 0 .. 15
        foreach my $TomChan_s (sort {($a =~ /.(\d+)$/)[0] <=> ($b =~ /.(\d+)$/)[0]}
                               keys %{$xTomOut_h{$PbVar_s}{$locTom_s}{Chans}})
        {
          $xTomCfg_s .= sprintf("%s %#10.1x, %#10.1x, %#10.1x, %#10.1x, %#10.1x, %#10.1x },  %s",
                                 "            {",
                                 "$xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[0]",
                                 "$xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[1]",
                                 "$xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[2]",
                                 "$xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[3]",
                                 "$xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[4]",
                                 "$xTomOut_h{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[5]",
                                 "// $locTom_s\_$TomChan_s");
          if ( $xTomOut_h{$PbVar_s}{$locTom_s}{User}{$TomChan_s} ne 'unused' )
          {
            $xTomCfg_s .= ", user: $xTomOut_h{$PbVar_s}{$locTom_s}{User}{$TomChan_s}";
          }
          $xTomCfg_s .= "\n";
        }
        $xTomCfg_s .= "        },\n";
      }
      $xTomCfg_s .= "    }, // end $PbVar_s\n";
    }
    $xTomCfg_s .= "};\n";

    # replace all placeholders in h- and c-template
    {
      my %xReplacement_h;
      $xReplacement_h{RBA_GTM_PB_TOM_LOOKUP} = \$xTomLut_s;
      $xReplacement_h{RBA_GTM_PB_TOM_REGS}   = \$xTomCfg_s;
      $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, \%xReplacement_h);
      %xReplacement_h = ();
      $xReplacement_h{RBA_GTM_PB_TOM_ENUMS}  = \$xTomEnums_s;
      $xReplacement_h{RBA_GTM_PB_TOM_MACROS} = \$xTomDef_s;
      $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, \%xReplacement_h);
    }
  }

  ######################################
  #           ATOM:output              #
  ######################################
  {
    my $xAtomEnums_s = "";   # enumeration list of all ATOM signal Ids
    my $xAtomDef_s   = "";   # timer configuration present macros
    my $xAtomLut_s   = "";   # ATOM look-up table
    my $xAtomCfg_s   = "";   # storage for ATOM C-array

    # fill look-up table as some channels might be only present in one Pb variant
    # generate ATOM loop-up table to symbolically access ATOM channels
    $xAtomLut_s .= "struct AtomChan_st const rba_Gtm_AtomRslvr_acst[RBA_GTM_NUM_ATOMIDS_E][RBA_GTM_NUM_PB_VRNT_E] =\n";
    $xAtomLut_s .= "{\n";

    $xAtomEnums_s .= "typedef enum\n".
                    "{\n";
    # loop through all Atom Ids
    foreach my $xAtomId_s (sort {$a cmp $b} keys %xAtomLut_h)
    {
      $xAtomLut_s   .= "    { ";
      $xAtomEnums_s .= "    rba_Gtm_Atom_$xAtomId_s,\n";
      $xAtomDef_s   .= "#define RBA_GTM_ATOM_" . uc($xAtomId_s) . "_CONF\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        # if ATOM Id is not configured in this variant ad a NULL_PTR to indicate that
        if ( !exists($xAtomLut_h{$xAtomId_s}{$xPbVar_s}) )
        {
          $xAtomLut_h{$xAtomId_s}{$xPbVar_s} = "NULL_PTR";
          $xAtomLut_s .= "{ 0xFF, 0xFF }, ";
          #$xAtomLut_s .= "NULL_PTR,           ";
        }
        else
        {
          my $xAtomCh_s = $xAtomLut_h{$xAtomId_s}{$xPbVar_s};
          $xAtomCh_s =~ m/^ATOM(\d)_CH(\d+)$/;
          $xAtomLut_s .= "{ $1, $2 },      ";
          #$xAtomLut_s .= "&GTM.$xAtomLut_h{$xAtomId_s}{$xPbVar_s}\_CTRL, ";
        }
      }
      $xAtomLut_s  .= " },    // $xAtomId_s\n";
    }
    $xAtomLut_s .= "};\n";
    $xAtomEnums_s .= "    RBA_GTM_NUM_ATOMIDS_E,\n";
    $xAtomEnums_s .= "    RBA_GTM_ATOM_INVALID_E\n";
    $xAtomEnums_s .= "} rba_Gtm_AtomId_ten;\n";


# rba_Gtm_AtomChanCfg_tst

    # generate ATOM initialisation array (registers CTRL, Cn0, Cm0, Sr0, Cm1, Sr1)
    $xAtomCfg_s .= "rba_Gtm_AtomChanCfg_tst const rba_Gtm_AtomCfg_acst[RBA_GTM_NUM_PB_VRNT_E]".
                                                                  "[RBA_GTM_NUM_ATOM_MODULES]".
                                                                  "[RBA_GTM_NUM_ATOM_CHANS] =\n";
    $xAtomCfg_s .= "{\n";

    # outer loop through each pb variant
    foreach my $PbVar_s (sort {$a cmp $b} keys %xAtomOut_h)
    {
      $xAtomCfg_s .= "    // $PbVar_s\n";
      $xAtomCfg_s .= "    {\n";

      # loop through each ATOM module
      foreach my $locAtom_s (sort keys %{$xAtomOut_h{$PbVar_s}})
      {
        $xAtomCfg_s .= "        // $locAtom_s:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR\n";
        $xAtomCfg_s .= "        {\n";
        # loop through all ATOM channels within a module, sort ascending (channel) numbers 0 .. 7
        foreach my $AtomChan_s (sort {($a =~ /.(\d+)$/)[0] <=> ($b =~ /.(\d+)$/)[0]}
                               keys %{$xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}})
        {
          $xAtomCfg_s .= sprintf("%s %#10.1x, %#10.1x, %#10.1x, %#10.1x, %#10.1x, %#10.1x, %#10.1x },  %s",
                                 "            {",
                                 "$xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$AtomChan_s}[0]",
                                 "$xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$AtomChan_s}[1]",
                                 "$xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$AtomChan_s}[2]",
                                 "$xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$AtomChan_s}[3]",
                                 "$xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$AtomChan_s}[4]",
                                 "$xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$AtomChan_s}[5]",
                                 "$xAtomOut_h{$PbVar_s}{$locAtom_s}{Chans}{$AtomChan_s}[6]",
                                 "// $locAtom_s\_$AtomChan_s");
          if ( $xAtomOut_h{$PbVar_s}{$locAtom_s}{User}{$AtomChan_s} ne 'unused' )
          {
            $xAtomCfg_s .= ", user: $xAtomOut_h{$PbVar_s}{$locAtom_s}{User}{$AtomChan_s}";
          }
          $xAtomCfg_s .= "\n";
        }
        $xAtomCfg_s .= "        },\n";
      }
      $xAtomCfg_s .= "    }, // end $PbVar_s\n";
    }
    $xAtomCfg_s .= "};\n";

    # replace all placeholders in h- and c-template
    {
      my %xReplacement_h;
      $xReplacement_h{RBA_GTM_PB_ATOM_LOOKUP} = \$xAtomLut_s;
      $xReplacement_h{RBA_GTM_PB_ATOM_REGS}   = \$xAtomCfg_s;
      $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, \%xReplacement_h);
      %xReplacement_h = ();
      $xReplacement_h{RBA_GTM_PB_ATOM_ENUMS}  = \$xAtomEnums_s;
      $xReplacement_h{RBA_GTM_PB_ATOM_MACROS} = \$xAtomDef_s;
      $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, \%xReplacement_h);
    }
  }

  ##############################
  #         BRC:output         #
  ##############################
  {
    my $xBrcEnums_s   = "";   # enumeration list of all BRC signal Ids
    my $xBrcDef_s     = "";   # channel configuration present macros
    my $xBrcLut_s     = "";   # BRC look-up table
    my $xBrcOutLut_s  = "";   # BRC output /destination look-up table
    my $xBrcOutEnums_s = "";  # enumeration list of all BRC outrput Ids
    my $xBrcOutDef_s   = "";  # output configuration present macros

    # fill look-up table as some channels might be only present in one Pb variant
    # generate BRC loop-up table to symbolically access BRC channels
    $xBrcLut_s .= "const struct BrcChan_st rba_Gtm_BrcRslvr_acst[RBA_GTM_NUM_BRCIDS_E][RBA_GTM_NUM_PB_VRNT_E] =\n";
    $xBrcLut_s .= "{\n";
    $xBrcLut_s .= "    // ". "DEST,       SRC,    IDX     "x$locGtm_ch{Num}{Pb} . "\n";
    # this si the Brc output look-up table, it holds the individula ARU address (offset) of each output channel
    $xBrcOutLut_s .= "const uint8 rba_Gtm_BrcOutRslvr_acu8[RBA_GTM_NUM_BRCOUTIDS_E][RBA_GTM_NUM_PB_VRNT_E] =\n";
    $xBrcOutLut_s .= "{\n";
    # enumeration list of Brc channels and outputs
    $xBrcEnums_s .= "typedef enum\n".
                    "{\n";
    # enumeration list of all BRC output Ids
    $xBrcOutEnums_s .= "typedef enum\n".
                       "{\n";

    # loop through all Brc Ids
    foreach my $xBrcId_s (sort {$a cmp $b} keys %xBrcLut_h)
    {
      $xBrcLut_s    .= "    { ";
      $xBrcEnums_s  .= "    rba_Gtm_Brc_$xBrcId_s,\n";
      $xBrcDef_s    .= "#define RBA_GTM_BRC_" . uc($xBrcId_s) . "_CONF\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        # if BRC Id is not configured in this variant add 0xFF to indicate that
        if ( !exists($xBrcLut_h{$xBrcId_s}{$xPbVar_s}) )
        {
          $xBrcLut_s .= "{0x00000000, 0x01FE, 0xFF}, ";
        }
        else
        {
          my $ADDR_s = 0;
          $ADDR_s = 0x800 if ( $xConfig_h{Pb}{$xPbVar_s}{Brc}{$xBrcId_s}{Mode} eq "MTM");
          $xBrcLut_s .= sprintf("{0x%08X, 0x%04X, 0x%02X}, ",
                                $xConfig_h{Pb}{$xPbVar_s}{Brc}{$xBrcId_s}{regDest},
                                $xConfig_h{Pb}{$xPbVar_s}{Brc}{$xBrcId_s}{SrcAdr},
                                $xBrcLut_h{$xBrcId_s}{$xPbVar_s}
                               );
        }
      }
      $xBrcLut_s  .= "},    // $xBrcId_s\n";
    }
    $xBrcLut_s    .= "};\n";
    $xBrcEnums_s  .= "    RBA_GTM_NUM_BRCIDS_E,\n";
    $xBrcEnums_s  .= "    RBA_GTM_BRC_INVALID_E\n";
    $xBrcEnums_s  .= "} rba_Gtm_BrcId_ten;\n";

    # loop through all BrcOut Ids
    foreach my $xBrcOutId_s (sort {$a cmp $b} keys %xBrcOutLut_h)
    {
      $xBrcOutLut_s   .= "    {";
      $xBrcOutEnums_s .= "    rba_Gtm_BrcOut_$xBrcOutId_s,\n";
      $xBrcOutDef_s   .= "#define RBA_GTM_BRCOUT_" . uc($xBrcOutId_s) . "_CONF\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        # do the same for the output/destiantion look-up
        if ( !exists($xBrcOutLut_h{$xBrcOutId_s}{$xPbVar_s}) )
        {
          $xBrcOutLut_s .= sprintf("%5s,", 255);
        }
        else
        {
          $xBrcOutLut_s .= sprintf("%5s,", rba_Gtm_Lib::GetAruAddress("BRC_CH$xBrcOutLut_h{$xBrcOutId_s}{$xPbVar_s}"));
        }
      }
      $xBrcOutLut_s  .= " },    // $xBrcOutId_s\n";
    }
    $xBrcOutLut_s .= "};\n";
    $xBrcOutEnums_s .= "    RBA_GTM_NUM_BRCOUTIDS_E,\n";
    $xBrcOutEnums_s .= "    RBA_GTM_BRCOUT_INVALID_E\n";
    $xBrcOutEnums_s .= "} rba_Gtm_BrcOutId_ten;\n";

    # replace all BRC placeholders in h- and c-template
    {
      my %xReplacement_h;
      $xReplacement_h{RBA_GTM_PB_BRC_LOOKUP}    = \$xBrcLut_s;
      $xReplacement_h{RBA_GTM_PB_BRCOUT_LOOKUP} = \$xBrcOutLut_s;
      $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, \%xReplacement_h);
      %xReplacement_h = ();
      $xReplacement_h{RBA_GTM_PB_BRC_ENUMS}  = \$xBrcEnums_s;
      $xReplacement_h{RBA_GTM_PB_BRC_MACROS} = \$xBrcDef_s;
      $xReplacement_h{RBA_GTM_PB_BRC_OUTENUMS}  = \$xBrcOutEnums_s;
      $xReplacement_h{RBA_GTM_PB_BRC_OUTMACROS} = \$xBrcOutDef_s;
      $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, \%xReplacement_h);
    }
  }

  ##################################
  #          MCS:output            #
  ##################################
  {
    my $xMcsEnums_s  = "typedef enum\n{\n";     # enumeration list of all MCS signal Ids
    my $xMcsDef_s    = "";   # timer configuration present macros
    my $xMcsCfg_s    = "";    # storage for MCS C-array
    my $xMcsRamC_s   = "#include \"rba_Gtm.h\"\n#include \"rba_Gtm_Cfg_Prv.h\"\n\n";
    my $xMcsRamH_s   = "";           # collector for MCS-ASM generated header files
    my $xMcsRamExt_s = "";           # external declarations for RAM structures
    my $xMcsRamOffs_s = "";          # MCS RAM offset table
    my $xLinkerMacro_s = "";         # linker macros (MCS monitoring)
    my $idxMcs_s;
    my $xModType_s  = "\n";
    my $xFuncListGlob_s = " ";
    my $xMcsLut_s .= "struct McsChan_st const rba_Gtm_McsRslvr_acst[RBA_GTM_NUM_MCSIDS_E][RBA_GTM_NUM_PB_VRNT_E] =\n{\n";
    my $cntPbVar_s = 0;
    require "${path_scripts_s}/rba_Gtm_Mcs.pm";
    # generate empty zip file
#    `zip ${path_Reports_s}rba_Gtm_McsFiles`;
    # outer loop through each pb variant
    foreach my $xPbVar_s (sort {$a cmp $b} keys %xMcsOut_h)
    {
      # process all MCS modules seperately
      for ($idxMcs_s = 0; $idxMcs_s < $locGtm_ch{MCS}{Modules}; $idxMcs_s++ )
      {
        my $xFuncList_s = "";        # used to check if function code is already present
        # open template for MCS module
        my $dataMcs_s = conf_process::GetFileContent("rba_Gtm", $path_scripts_s."rba_Gtm_Mcs.ht");
        # loop through all channels in ascending order
        foreach my $xRef_s (sort {$a cmp $b} keys %{$xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}})
        {
          my $xFunc_s;
          my $xChanName_s = $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{Name};
          my $xFuncPath_s;
          my $swtMulInst_s;
          my $xSuffix_s = "";
          my $locVars_s = "";
          my $locOffsMacros_s = "\n";
          my $numChan_s = rba_Gtm_Lib::GetNum($xRef_s);
          # check if channel is used
          if ( $xChanName_s ne "unused" )
          {
            $xFunc_s      = $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{Func};
            $swtMulInst_s = $xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{MulInst};
            $xFuncPath_s  = $xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{SrcPath};
            # place the jump table entry
            $dataMcs_s =~ s/<\/CH${numChan_s}_VECTOR\/>/jmp $xFunc_s/;
#print "MCS$idxMcs_s, $xPbVar_s, $xFunc_s, $xRef_s, $swtMulInst_s\n ";
            # process local variables sorted alphabetically
            {
              # consider that multiple instance channels need their variables modified
              # attention: modification of the variable name must not be done for functions which do not support
              #            multiple instances because these functions must be able to use direct addressing of the
              #            configured variable (names)
              $xSuffix_s = "_$numChan_s" if ($swtMulInst_s eq 'yes');
              # place start of block label, also in $xMcsOut_h
              $locVars_s .= $xChanName_s."_StartVars:\n";
              # pre-init r5 with data set pointer
              $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{r5} =
                  "4 * LABEL_".uc($xPbVar_s)."_MCS${idxMcs_s}RAM_ACU32_".uc($xChanName_s)."_STARTVARS";
              # pre-init r7 with stackpointer if necessary (consider stack usage in variable name!)
              if ( $xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{Stack} eq "yes" )
              {
                $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{r7} =
                  "4 * LABEL_".uc($xPbVar_s)."_MCS${idxMcs_s}RAM_ACU32_XSTACK_CH${numChan_s}_0$xSuffix_s";
              }
              else
              {
                $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{r7} = 0;
              }
              # loop through all local variables
              foreach my $locVar_s (sort {lc($a) cmp lc($b)} keys %{$xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{Vars}} )
              {
                my $locValue_s = $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{Vars}{$locVar_s};
                # check if variable is an array, treat it seperately
                if ( $locVar_s =~ m/^(.*)\[(\d+)\]/ )
                {
                  my $idxArr_s = $2;
                  # the stack-array also needs special treatment
                  if ($locVar_s =~ m/xStack/)
                  {
                    for (my $cntArr_s = 0; $cntArr_s < $idxArr_s; $cntArr_s++)
                    {
                      # remove [..]
                      $locVar_s =~ s/^(.*)\[\d+\]/$1/;
                      $locVars_s .= $locVar_s.$cntArr_s.$xSuffix_s.":     .var $locValue_s\n";
#                      $locOffsMacros_s .= ".define ${locVar_s}${cntArr_s}_OFFS     (${locVar_s}${cntArr_s}$xSuffix_s - ${xChanName_s}_StartVars)\n";
                    }
                    # only create an access macro for the first element of the stack array
                    $locOffsMacros_s .= ".define xStack0_OFFS     (${locVar_s}0$xSuffix_s - ${xChanName_s}_StartVars)\n";
                  }
                  else
                  {
                    # process normally
                    for (my $cntArr_s = 0; $cntArr_s < $idxArr_s; $cntArr_s++)
                    {
                      # remove [..]
                      $locVar_s =~ s/^(.*)\[\d+\]/$1/;
                      $locVars_s .= $locVar_s.$cntArr_s.$xSuffix_s.":     .var $locValue_s\n";
                      $locOffsMacros_s .= ".define ${locVar_s}${cntArr_s}_OFFS     (${locVar_s}${cntArr_s}$xSuffix_s - ${xChanName_s}_StartVars)\n";
                    }
                  }
                }
                else
                {
                  $locVars_s .= $locVar_s.$xSuffix_s.":     .var $locValue_s\n";
                  $locOffsMacros_s .= ".define ${locVar_s}_OFFS     (${locVar_s}$xSuffix_s - ${xChanName_s}_StartVars)\n";
                }
              }
              # loop through all channel specific arrays (if present)
              if (exists($xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{Arrs}))
              {
                foreach my $locArr_s (sort {lc($a) cmp lc($b)} keys %{$xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{Arrs}} )
                {
                  my $locSize_s = $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xRef_s}{Arrs}{$locArr_s};
                  # generate array start label
                  $locVars_s .= $xChanName_s . "_" . $locArr_s . "_Start:\n";
                  # process normally
                  for (my $cntArr_s = 0; $cntArr_s < $locSize_s; $cntArr_s++)
                  {
                    # generate *.mcs file contents
                    $locVars_s .= $locArr_s.$cntArr_s.$xSuffix_s.":     .var 0\n";
                    $locOffsMacros_s .= ".define ${locArr_s}${cntArr_s}_OFFS     (${locArr_s}${cntArr_s}$xSuffix_s - ${xChanName_s}_StartVars)\n";
                  }
                }
              }
              $locVars_s .= "\n";
              $dataMcs_s =~ s/<\/CH${numChan_s}_LOCAL_VARS\/>/$locVars_s/;
            }
            # process source code and generate variable offsets for function instances
            {
              my $locInpFile_s;
#print "xFuncList_s: $xFuncList_s / xFunc_s: $xFunc_s\n";
              # if function code is already present, skip (multiple instances need only one instance of code!)
              if ( $xFuncList_s !~ m/$xFunc_s/ )
              {
                # read input file
                $locInpFile_s = conf_process::GetFileContent("rba_Gtm", $xFuncPath_s);
                # remove all comments
#                $locInpFile_s =~ s/^(.*);+.*$/$1/gm;
                # remove blank lines
                $locInpFile_s =~ s/^\n$//gm;
                # remove trailing whitespaces
                $locInpFile_s =~ s/\s+$//gm;
                # place code in the output file
                $dataMcs_s =~ s/<\/CH${numChan_s}_SOURCE\/>/$locInpFile_s/;
                $xFuncList_s .= " $xFunc_s";
                $dataMcs_s =~ s/<\/CH${numChan_s}_MACROS\/>/$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{MFContent}$locOffsMacros_s/;
              }
              else
              {
                $dataMcs_s =~ s/<\/CH${numChan_s}_MACROS\/>//;
                $dataMcs_s =~ s/<\/CH${numChan_s}_SOURCE\/>//;
              }
            }
          }
          else
          {
            $dataMcs_s =~ s/<\/CH${numChan_s}_VECTOR\/>/nop ; Channel${numChan_s} not configured/;
            $dataMcs_s =~ s/<\/CH${numChan_s}_LOCAL_VARS\/>//;
            $dataMcs_s =~ s/<\/CH${numChan_s}_MACROS\/>//;
            $dataMcs_s =~ s/<\/CH${numChan_s}_SOURCE\/>//;
          }
        } # end loop through all channels 0 .. 7
        # replace mnemonics
        {
          # replace mn_mwrl24(<rX>, <LIT16>) by
          # in GTM version < v.1.5.5:
          # mwr24    <rX>  <LIT16>
          # in GTM versions > v.3.0.3:
          # mwrl     <rX>  <LIT16>
          if ($locGtm_ch{GTM}{Rvsn} < 300)
          {
            $dataMcs_s =~ s/^\s*mn_mwrl24\s*\((acb|r\d),\s+(\w+)\).*\n/mwr24 $1 $2\n/mg;
          }
          else
          {
            $dataMcs_s =~ s/^\s*mn_mwrl24\s*\((acb|r\d),\s+(\w+)\).*\n/mwrl $1 $2\n/mg;
          }
          # replace mn_lvfri(<rX>, myVal) by
          # movl    <rX>  myVal_OFFS
          # add     <rX>  r5
          # mrdi    <rX>  (<rX>)
          $dataMcs_s =~ s/^\s*mn_lvfri\s*\((r\d),\s+(\w+)\).*\n/movl $1 $2_OFFS\nadd  $1 r5\nmrdi $1 ($1)\n/mg;
          # replace mn_svtri(<rX>, <rY>, myVal) by
          # movl    <rY>  myVal_OFFS
          # add     <rY>  r5
          # mwri    <rX>  (<rY>)
          $dataMcs_s =~ s/^\s*mn_svtri\s*\((acb|r\d),\s+(r\d),\s+(\w+)\).*\n/movl $2 $3_OFFS\nadd  $2 r5\nmwri $1 ($2)\n/mg;
          # replace mn_irv1(<rX>, <rY>, myVal) by
          # movl    <rY>  myVal_OFFS
          # add     <rY>  r5
          # mrdi    <rX>  (<rY>)
          # addl    <rX>  1
          # mwri    <rX>  (<rY>)
          $dataMcs_s =~ s/^\s*mn_irv1\s*\((r\d),\s+(r\d),\s+(\w+)\).*\n/movl $2 $3_OFFS\nadd  $2 r5\nmrdi $1 ($2)\naddl $1 1\nmwri $1 \($2)\n/mg;
          # replace mn_drv1(<rX>, <rY>, myVal) by
          # movl    <rY>  myVal_OFFS
          # add     <rY>  r5
          # mrdi    <rX>  (<rY>)
          # subl    <rX>  1
          # mwri    <rX>  (<rY>)
          $dataMcs_s =~ s/^\s*mn_drv1\s*\((r\d),\s+(r\d),\s+(\w+)\).*\n/movl $2 $3_OFFS\nadd  $2 r5\nmrdi $1 ($2)\nsubl $1 1\nmwri $1 \($2)\n/mg;
        }
        # generate global variables
        {
          my $xGlobVars_s = "";
          # outer loop over the function
          foreach my $xFunction_s (sort {$a cmp $b} keys %{$xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{GlobVars}})
          {
            $xGlobVars_s .= "${xFunction_s}_GlobVars:\n";
            # inner loop over all function global variables
            foreach my $xVarName_s (sort {$a cmp $b} keys %{$xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{GlobVars}{$xFunction_s}})
            {
              $xGlobVars_s .= $xVarName_s.":     .var ".$xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{GlobVars}{$xFunction_s}{$xVarName_s}."\n";
            }

          }
          $dataMcs_s =~ s/<\/GLOBAL_VARS\/>/$xGlobVars_s/;
        }
        # generate the MCS file
        {
          my $xHFile_s   = "${path_csources_s}${xPbVar_s}_Mcs${idxMcs_s}.h";
          my $xCFile_s   = "${path_csources_s}${xPbVar_s}_Mcs${idxMcs_s}.c";
          my $xMcsFile_s = "${path_csources_s}${xPbVar_s}_Mcs${idxMcs_s}.mcs";
          my $genHeader_s;
          my $TotalRamSize_s;
          # generate assembler file
          conf_process::GenerateFile($xMcsFile_s, $dataMcs_s);
          # call the MCS assembler for each generated file
          $logMcsAsm_s .= "assembling ${xPbVar_s}_Mcs${idxMcs_s}.mcs:";
          $logMcsAsm_s .= rba_Gtm_Mcs::McsAsm("${xPbVar_s}_Mcs${idxMcs_s}.mcs",
                                              $path_csources_s,
                                              $path_scripts_s,
                                              $path_Reports_s,
                                              $xPbVar_s,
                                              $idxMcs_s,
                                              \%xCpuType_h);
          # print output in case of a compiler error
          unless (-e $xHFile_s)
          {
            print "\n$logMcsAsm_s\n";
            # this might be due to a problem with the built in .org 4096,
            # so remove it and try again (pretend the assembly has failed due to code size issues)
            $TotalRamSize_s = 6150;
          }
          else
          {
            # parse generated C-file, extract array and put it into $xMcsRam_s
            $genHeader_s = conf_process::GetFileContent("rba_Gtm", $xHFile_s);
            # match RAM size, check if it is less than 6 kB (6140 = 0x174C which is the default -adrmax value)
            $genHeader_s =~ m/^#define\sSIZE_RBA_GTM_.+\s+\(\s*(\d+)\)\s+.+/m;
            $TotalRamSize_s = $1;
          }
          # now check code size, if code size is larger than 6k
          if ( $TotalRamSize_s > 6140 )
          {
            # try without code offset
            $dataMcs_s =~ s/\.org\s4096/; offset removed because too large code section/g;
            # generate assembler file
            conf_process::GenerateFile($xMcsFile_s, $dataMcs_s);
            # call the MCS assembler for each generated file
            $logMcsAsm_s .= "assembling ${xPbVar_s}_Mcs${idxMcs_s}.mcs:";
            $logMcsAsm_s .= rba_Gtm_Mcs::McsAsm("${xPbVar_s}_Mcs${idxMcs_s}.mcs",
                                                $path_csources_s,
                                                $path_scripts_s,
                                                $path_Reports_s,
                                                $xPbVar_s,
                                                $idxMcs_s,
                                                \%xCpuType_h);
            # print output in case of a compiler error
            unless (-e $xHFile_s)
            {
              print "\n$logMcsAsm_s\n";
            }
            # parse generated C-file, extract array and put it into $xMcsRam_s
            $genHeader_s = conf_process::GetFileContent("rba_Gtm", $xHFile_s);
            # match RAM size, check if it is less than 6 kB (6 x 1024 = 6144)
            $genHeader_s =~ m/^#define\sSIZE_RBA_GTM_.+\s+\(\s*(\d+)\)\s+.+/m;
            # if it is still larger than 6 Kb (6140 = 0x174C which is the default -adrmax value) ...
            if ( $1 > 6140 )
            {
              conf_process::Exit("----------------------------------------------------\n" .
                                 " Error in GTM - MCS configuration \n" .
                                 " Code size overflow in MCS Module $idxMcs_s (code > 2 kB). \n" .
                                 " Please move one ore mode channel programs to other modules  \n" .
                                 " in order to reduce code size in MCS module $idxMcs_s (Current size $1 Byte). \n" .
                                 "---------------------------------------------------- \n\n");
            }
          }
          # merge all (compiler-)generated header file
          $xMcsRamH_s .= $genHeader_s;
#          $xMcsRamH_s .= "extern uint32 const rba_Gtm_${xPbVar_s}_Mcs${idxMcs_s}Ram_acu32[];\n\n";
          # add generated array to common MCS *.c file (also create MemMap stuff)
          $xMcsRamC_s .= "#define RBA_MEMLAY_START_SEC_PBVAR${cntPbVar_s}_MCS${idxMcs_s}\n".
                         "#include \"rba_Gtm_MemMap.h\"\n";
          $xMcsRamC_s .= "/* MR12 RULE 13.4 VIOLATION: unmodified MCS-assembler generated file contents */\n";
          $xMcsRamC_s .= conf_process::GetFileContent("rba_Gtm", $xCFile_s);
          $xMcsRamC_s .= "#define RBA_MEMLAY_STOP_SEC_PBVAR${cntPbVar_s}_MCS${idxMcs_s}\n".
                         "#include \"rba_Gtm_MemMap.h\"\n";
          $xMcsRamExt_s .= "#define RBA_MEMLAY_START_SEC_PBVAR${cntPbVar_s}_MCS${idxMcs_s}\n";
          $xMcsRamExt_s .= "#include \"rba_Gtm_MemMap.h\"\n";
          $xMcsRamExt_s .= "extern uint32 const ${xPbVar_s}_Mcs${idxMcs_s}Ram_acu32[SIZE_".uc($xPbVar_s)."_MCS${idxMcs_s}RAM_ACU32/4];\n";
          $xMcsRamExt_s .= "#define RBA_MEMLAY_STOP_SEC_PBVAR${cntPbVar_s}_MCS${idxMcs_s}\n";
          $xMcsRamExt_s .= "#include \"rba_Gtm_MemMap.h\"\n\n";
          # create makros for linker file, generated into friends header
          $xLinkerMacro_s .= "#if (SIZE_".uc($xPbVar_s)."_MCS${idxMcs_s}RAM_ACU32 > 32)\n";
          if ( $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{SmallestUsedChan} < 8 )
          {
            my $numChan_s  = $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{SmallestUsedChan};
            my $StartLabel = uc($xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{"Ch$numChan_s"}{Func});
            $xLinkerMacro_s .= "#define RBA_GTM_OFFSET_MCS${idxMcs_s}_PBVAR${cntPbVar_s} (4 * LABEL_".uc(${xPbVar_s})."_MCS${idxMcs_s}RAM_ACU32_$StartLabel)\n";
          }
          else
          {
            $xLinkerMacro_s .= "#define RBA_GTM_OFFSET_MCS${idxMcs_s}_PBVAR${cntPbVar_s} (4 * LABEL_".uc(${xPbVar_s})."_MCS${idxMcs_s}RAM_ACU32_RBA_GTM_STARTCODEGLOBAL)\n";
          }
          $xLinkerMacro_s .= "#else\n";
          $xLinkerMacro_s .= "#define RBA_GTM_OFFSET_MCS${idxMcs_s}_PBVAR${cntPbVar_s}    0\n";
          $xLinkerMacro_s .= "#endif\n\n";
          # zip mcs source file
#          `zip ${path_Reports_s}rba_Gtm_McsFiles $xMcsFile_s`;
          # delete temporary c, h & mcs files (try until unlink returns 1 for one successfully deleted file)
          while ((unlink $xHFile_s)   == 0) {};
          while ((unlink $xCFile_s)   == 0) {};
          while ((unlink $xMcsFile_s) == 0) {};
        }
      }
      # raise post build variant counter
      $cntPbVar_s++;
    }
    # generate MCS RAM c&h-file, modify array declarations first
    $xMcsRamC_s =~ s/unsigned long/uint32 const/g;
    # add a 'u' at the end of every hex number to be Misra compilant
    # this adds a comma after the last array entry which is not a problem for the compiler
    $xMcsRamC_s =~ s/(0x[0-9A-F]{1,8})(?:,)?/$1u,/mg;
    conf_process::GenerateFile($path_csources_s."rba_Gtm_Mcs_RamDef.c", $xMcsRamC_s);
#    conf_process::GenerateFile($path_csources_s."rba_Gtm_Mcs_RamDef.h", $xMcsRamH_s);
    # generate Mcs look-up table to access channel specific data
    # loop through xMcsOut_h and process all channels
    # outer loop through each pb variant
    foreach my $xChanName_s (sort {$a cmp $b} keys %{$xMcsLut_h{Chan}})
    {
      my %tmpFunc_h;
      $xMcsLut_s .= "    // $xChanName_s\n";
      $xMcsLut_s .= "    {\n";
      $xMcsEnums_s .= "    rba_Gtm_Mcs_$xChanName_s,\n";
      $xMcsDef_s   .= "#define RBA_GTM_MCS_CHAN_" . uc($xChanName_s) . "_CONF\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        # if MCS Id is not configured in this variant ad a NULL_PTR to indicate that
        if ( !exists($xMcsLut_h{Chan}{$xChanName_s}{$xPbVar_s}) )
        {
          $xMcsLut_s .= "        { 0xFF, 0xFF, 0xF, 0xF },\n";
        }
        else
        {
          my $xMcsMod_s     = $xMcsLut_h{Chan}{$xChanName_s}{$xPbVar_s}{HwMod};
          my $xMcsChan_s    = $xMcsLut_h{Chan}{$xChanName_s}{$xPbVar_s}{HwChan};
          my $xFunc_s       = $xMcsLut_h{Chan}{$xChanName_s}{$xPbVar_s}{Func};
          my $numVars_s     = keys(%{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{Vars}});
          my $numGlobVars_s = keys(%{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{GlobVars}});
          # if function has local variables
          if ( $numVars_s > 0 )
          {
            $xMcsLut_s .= "        { LABEL_".uc($xPbVar_s)."_${xMcsMod_s}RAM_ACU32_".uc($xChanName_s)."_STARTVARS, ";
          }
          else
          {
            $xMcsLut_s .= "        { 0xFF, ";
          }
          # if function has global variables
          if ( $numGlobVars_s > 0 )
          {
            $xMcsLut_s .= "LABEL_".uc($xPbVar_s)."_${xMcsMod_s}RAM_ACU32_".uc($xFunc_s)."_GLOBVARS, ";
          }
          else
          {
            $xMcsLut_s .= "0xFF, ";
          }
          # add MCS module index
          $xMcsLut_s .= rba_Gtm_Lib::GetNum($xMcsMod_s) . ", ";
          # add MCS channel index
          $xMcsLut_s .= rba_Gtm_Lib::GetNum($xMcsChan_s) . "},\n";
        }
      }
      $xMcsLut_s .= "    },\n";
    }
    # generate function macros
    foreach my $xFunc_s (keys %{$xMcsLut_h{Func}})
    {
      $xMcsDef_s .= "#define RBA_GTM_MCS_FUNC_" . uc($xFunc_s) . "_CONF $xMcsLut_h{Func}{$xFunc_s}\n";
    }

    # final bracket of Mcs look-up table / enum list
    $xMcsLut_s   .= "};\n";
    $xMcsEnums_s .= "    RBA_GTM_NUM_MCSIDS_E,\n";
    $xMcsEnums_s .= "    RBA_GTM_MCS_INVALID_E\n";
    $xMcsEnums_s .= "} rba_Gtm_McsId_ten;\n\n";

    $xMcsEnums_s .= "#define RBA_GTM_NUM_MCSIDS " . scalar keys (%{$xMcsLut_h{Chan}}) . "\n";

    # generate function specific typedefs, outer loop through each pb variant
    foreach my $xPbVar_s (keys %xMcsOut_h)
    {
      # loop through all configured functions
      foreach my $xFunc_s (keys %{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}})
      {
        # check if function is already processed
        if ( $xFuncListGlob_s !~ m/$xFunc_s/ )
        {
          # extract number of variables / global variables. Scalar context
          my $numVars_s     = keys(%{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{Vars}});
          my $numGlobVars_s = keys(%{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{GlobVars}});
          # check if function has local variables
          if ( $numVars_s > 0 )
          {
            $xModType_s .= "// variables of function ${xFunc_s}\n";
            $xModType_s .= "typedef struct\n{\n";
            # loop through all function local variables
            foreach my $xVar_s (sort {lc($a) cmp lc($b)} keys %{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{Vars}})
            {
              $xModType_s .= "    volatile uint32 $xVar_s;\n";
            }
            $xModType_s .= "} rba_Gtm_${xFunc_s}_tst;\n\n";
          }
          # check if function has global variables
          if ( $numGlobVars_s > 0 )
          {
            $xModType_s .= "// global variables of function ${xFunc_s}\n";
            $xModType_s .= "typedef struct\n{\n";
            # loop through all function local variables
            foreach my $xVar_s (keys %{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunc_s}{GlobVars}})
            {
              $xModType_s .= "    volatile uint32 $xVar_s;\n";
            }
            $xModType_s .= "} rba_Gtm_${xFunc_s}_Glob_tst;\n\n";
          }
          $xFuncListGlob_s .= "$xFunc_s ";
        }
      }
    }
    # build up Mcs configuration structure
    {
      $xMcsCfg_s .= "rba_Gtm_McsCfg_tst const rba_Gtm_McsCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_MCS_MODULES] =\n{\n";
      # loop through all existing Pb varaints
      foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
      {
        $xMcsCfg_s .= "    // $xPbVar_s\n    {\n";
        # process all MCS modules seperately
        for ($idxMcs_s = 0; $idxMcs_s < $locGtm_ch{MCS}{Modules}; $idxMcs_s++ )
        {
          $xMcsCfg_s .= " "x8 . "// MCS$idxMcs_s\n" . " "x8 . "{\n";
          $xMcsCfg_s .= " "x12 . "&${xPbVar_s}_Mcs${idxMcs_s}Ram_acu32[0],\n";
          $xMcsCfg_s .= " "x12 . "SIZE_".uc($xPbVar_s)."_MCS${idxMcs_s}RAM_ACU32,\n";
          $xMcsCfg_s .= " "x12 . "$xMcsOut_h{$xPbVar_s}{\"MCS$idxMcs_s\"}{Ctrl},\n";
          $xMcsCfg_s .= " "x12 . "{\n";
          # loop through out hash (ascending order!) to check if a r5 init needs to be done
          foreach my $xCh_s (sort {$a cmp $b} keys %{$xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}})
          {
            if ( $xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xCh_s}{Name} ne "unused" )
            {
              # generate dataR5_u32 and dataR7_u32, add channel name as comment
              $xMcsCfg_s .= " "x16 . "{ (uint32)($xMcsOut_h{$xPbVar_s}{\"MCS$idxMcs_s\"}{Chans}{$xCh_s}{r5}),";
              $xMcsCfg_s .= " $xMcsOut_h{$xPbVar_s}{\"MCS$idxMcs_s\"}{Chans}{$xCh_s}{r7} },";
              $xMcsCfg_s .= "  // ".$xMcsOut_h{$xPbVar_s}{"MCS$idxMcs_s"}{Chans}{$xCh_s}{Name}."\n";
            }
            else
            {
              $xMcsCfg_s .= " "x16 . "{0uL, 0uL},\n";
            }
          }
          $xMcsCfg_s .= " "x12 . "},\n";
          $xMcsCfg_s .= " "x8 . "},\n";
        }
        $xMcsCfg_s .= "    },\n";
      }
      $xMcsCfg_s .= "};\n";
    }
    # create list of all core offsets
    {
      $xMcsRamOffs_s .= "const uint16 rba_Gtm_McsCodeOffs_acu16[RBA_GTM_NUM_MCS_MODULES][RBA_GTM_NUM_PB_VRNT_E] =\n";          # MCS RAM offset table
      $xMcsRamOffs_s .= "{\n";
      # loop over all MCS modules (length of table)
      for my $i (0 .. ($locGtm_ch{MCS}{Modules}-1))
      {
        $xMcsRamOffs_s .= "    { ";
        for (0 .. ($locGtm_ch{Num}{Pb}-1))
        {
          $xMcsRamOffs_s .= "(uint16)(RBA_GTM_OFFSET_MCS${i}_PBVAR$_), ";
        }
        $xMcsRamOffs_s .= "}, \n";
      }
      # close array
      $xMcsRamOffs_s .= "};\n\n";
    }

    # create A2l helper file
    {
      # loop through all Pb variants
      foreach my $xPbVar_s (keys %xMcsOut_h)
      {
        # loop through all MCS modules
        foreach my $xMcsModule_s (keys %{$xMcsOut_h{$xPbVar_s}})
        {
          my $xMcsModNum_s = rba_Gtm_Lib::GetNum($xMcsModule_s);
          my $dataA2lHelper_s = "";
          # loop through all channels within module
          foreach my $xChX_s (sort {$a cmp $b} keys %{$xMcsOut_h{$xPbVar_s}{$xMcsModule_s}{Chans}})
          {
            # get channel short name
            my $xChName_s = $xMcsOut_h{$xPbVar_s}{$xMcsModule_s}{Chans}{$xChX_s}{Name};
            # skip if channel is unused
            next if ($xChName_s eq "unused");
            # read assembly log file to get MCS variable addresses
            my $xAsmLog_s = conf_process::GetFileContent("rba_Gtm", "$path_Reports_s\\${xPbVar_s}_Mcs$xMcsModNum_s.txt");

            # now loop through all variables and then through all channel specific arrays
            # accomplish this by following two nested loops
            for my $VarType_s ("Vars", "Arrs")
            {
              foreach my $xVar_s (sort {lc($a) cmp lc($b)} keys %{$xConfig_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChName_s}{$VarType_s}})
              {
                my $ArrSize_s = 0;
                my $adrVar_s;
                # if variable is an array, discard [\d+] and replace by the first element '0'
                if ($xVar_s =~ m/.+\[\d+\]/)
                {
                  $xVar_s    =~ m/(.+)\[(\d+)\]/;
                  $xVar_s    = $1. "0";
                  $ArrSize_s = $2;
                }
                # in case of channel specific arrays the size is directly given as value of the variable key
                if ($VarType_s eq "Arrs")
                {
                  $ArrSize_s = $xConfig_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChName_s}{Arrs}{$xVar_s};
                  # as it is an array also add the '0' suffix
                  $xVar_s    = $xVar_s . "0";
                }
                # scan logfile to extract variable address (offset!)
                # keep in mind: the channel suffix (?:_${xMcsChan_s})? is optional because single instance functions/channels don't have it
                $xChX_s    = rba_Gtm_Lib::GetNum($xChX_s);
                $xAsmLog_s =~ m/\s+\[(0x[0-9A-F]{1,8})\](.+)?${xVar_s}(?:_${xChX_s})?:.+/;
                $adrVar_s  = $1;
                # now add all offsets                   MCS0 base  + MCS module offset
                $adrVar_s = hex($adrVar_s);
                $adrVar_s += $locGtm_ch{GTM}{Address} + 0x00038000 + $xMcsModNum_s * 0x8000;
                # now generate A2l snippet
                $dataA2lHelper_s .= "/* $xMcsModule_s.Ch$xChX_s: $xChName_s */\n";
                $dataA2lHelper_s .=   "/begin MEASUREMENT\n"
                                    . "    $xVar_s\n"
                                    . "    \"$xVar_s\"\n"
                                    . "    ULONG\n"
                                    . "    OneToOne\n"
                                    . "    1\n"
                                    . "    100.\n"
                                    . "    0.\n"
                                    . "    4294967295.\n"
                                    . "    FORMAT \"%13.7\"\n";
                $dataA2lHelper_s .=   "    ARRAY_SIZE $ArrSize_s\n" if ($ArrSize_s > 0);
                $dataA2lHelper_s .=   "    ECU_ADDRESS " . sprintf("0x%08X", $adrVar_s) . "\n"
                                    . "/end MEASUREMENT\n\n"
              }
            }
          }
          # generate one file for each MCS module
          conf_process::GenerateFile($path_Reports_s."${xPbVar_s}_A2l_Mcs${xMcsModNum_s}.txt",
                                     $dataA2lHelper_s);
        }
      }
    }

    # generate MCS RAM access structures
    conf_process::GenerateFile($path_csources_s."rba_Gtm_Mcs_RamDef.h",
                               "#ifndef RBA_GTM_MCS_RAMDEF_H\n".
                               "#define RBA_GTM_MCS_RAMDEF_H\n\n".
                               "#if (!(defined LINK_RUN))\n".
                               $xModType_s."\n".
                               "#endif\n\n".
                               $xMcsRamH_s.
                               "#endif\n");
    # generate friends header to be included in group.inv
    conf_process::GenerateFile($path_csources_s."rba_Gtm_group_inv.h",
                               "#ifndef RBA_GTM_GROUP_INV_H\n".
                               "#define RBA_GTM_GROUP_INV_H\n\n".
                               "#include \"rba_Gtm_Mcs_RamDef.h\"\n\n".
                               "#if (!(defined(LINK_RUN)))\n".
                               "#include \"rba_Reg.h\"\n".
                               "#include RBA_REG_GTM_H\n".
                               "#include \"rba_Gtm_Types.h\"\n".
                               "#include \"rba_Gtm_Cfg.h\"\n".
                               "#include \"rba_Gtm_PBcfg.h\"\n".
                               "#endif\n\n".
                               "/* This file is exclusively used in group.inv and rba_Gtm_McsMon.c */\n".
                               "/* Define offset of MCS code in assembled array, for each module in each Pb variant */\n".
                               $xLinkerMacro_s."\n".
                               "#if (!(defined(LINK_RUN)))\n".
                               "extern const volatile uint32 rba_Gtm_McsChks_acu32[RBA_GTM_NUM_MCS_MODULES][RBA_GTM_NUM_PB_VRNT_E];\n".
                               "#endif\n\n".
                               "#endif\n");

    # replace all placeholders in h- and c-template
    $dataPrvHt_s   = SubstitutePlaceholders($dataPrvHt_s,   {RBA_GTM_MCSRAMDEF_EXT  => \$xMcsRamExt_s});
    $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, {RBA_GTM_PB_MCS_CONF    => \$xMcsCfg_s});
    $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, {RBA_GTM_PB_MCS_LOOKUP  => \$xMcsLut_s});
    $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, {RBA_GTM_PB_MCSMON_CONF => \$xMcsRamOffs_s});
    $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, {RBA_GTM_PB_MCS_ENUMS   => \$xMcsEnums_s});
    $dataPBcfgHt_s = SubstitutePlaceholders($dataPBcfgHt_s, {RBA_GTM_PB_MCS_MACROS  => \$xMcsDef_s});
  }

  ##############################
  #      (A)TOM OutConn        #
  ##############################
  if ($xCpuType_h{Family} eq "MCU_RB_IFX_UC1")
  {
    my $xOutConn_s = "";
    $xOutConn_s .= "rba_Gtm_OutConn_tst const rba_Gtm_OutConn_acst[RBA_GTM_NUM_PB_VRNT_E] =\n" .
                   "{\n";
    # outer loop through all Pb variants
    foreach my $xPbVar_s (sort {$a cmp $b} keys %xOutConn_h)
    {
      my $xSet_s;
      my $xMsc_s;
      my $xTOut_s;
      $xOutConn_s .= "    // $xPbVar_s\n" .
                     "    {\n";

      $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // ADCTRIG0OUT0\n", $xOutConn_h{$xPbVar_s}{Regs}{ADCTRIG0OUT0});
      $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // ADCTRIG1OUT0\n", $xOutConn_h{$xPbVar_s}{Regs}{ADCTRIG1OUT0});
      # not existing in IFX Dev2
      if (exists($xOutConn_h{$xPbVar_s}{Regs}{ADCTRIG0OUT1}))
      {
        $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // ADCTRIG0OUT1\n", $xOutConn_h{$xPbVar_s}{Regs}{ADCTRIG0OUT1});
        $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // ADCTRIG1OUT1\n", $xOutConn_h{$xPbVar_s}{Regs}{ADCTRIG1OUT1});
      }
      $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // DSADCOUTSEL00\n", $xOutConn_h{$xPbVar_s}{Regs}{DSADCOUTSEL00});
      $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // DSADCOUTSEL10\n", $xOutConn_h{$xPbVar_s}{Regs}{DSADCOUTSEL10});
      # only existing in IFX Dev4
      if (exists($xOutConn_h{$xPbVar_s}{Regs}{DSADCOUTSEL01}))
      {
        $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // DSADCOUTSEL01\n", $xOutConn_h{$xPbVar_s}{Regs}{DSADCOUTSEL01});
        $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // DSADCOUTSEL11\n", $xOutConn_h{$xPbVar_s}{Regs}{DSADCOUTSEL11});
      }
      # loop through all MSCIN connection registers
      $xOutConn_s .= "        {\n";
      for ($xMsc_s = 0; $xMsc_s < $locGtm_ch{Num}{Msc}; $xMsc_s++)
      {
          $xOutConn_s .= "            { ";
          $xOutConn_s .= sprintf("0x%08Xu, ", $xOutConn_h{$xPbVar_s}{Regs}{"MSC${xMsc_s}INLCON"});
          $xOutConn_s .= sprintf("0x%08Xu", $xOutConn_h{$xPbVar_s}{Regs}{"MSC${xMsc_s}INHCON"});
          $xOutConn_s .= " },   // MSC${xMsc_s}INLCON, MSC${xMsc_s}INHCON\n";
      }
      $xOutConn_s .= "        },\n";
      # loop through all MSCSET connection registers
      $xOutConn_s .= "        {\n";
      for ($xSet_s = 1; $xSet_s <= $locGtm_ch{Num}{MscSet}; $xSet_s++)
      {
          $xOutConn_s .= "            { { ";
          $xOutConn_s .= sprintf("0x%08Xu, ", $xOutConn_h{$xPbVar_s}{Regs}{"MSCSET${xSet_s}CON0"});
          $xOutConn_s .= sprintf("0x%08Xu, ", $xOutConn_h{$xPbVar_s}{Regs}{"MSCSET${xSet_s}CON1"});
          $xOutConn_s .= sprintf("0x%08Xu, ", $xOutConn_h{$xPbVar_s}{Regs}{"MSCSET${xSet_s}CON2"});
          $xOutConn_s .= sprintf("0x%08Xu", $xOutConn_h{$xPbVar_s}{Regs}{"MSCSET${xSet_s}CON3"});
          $xOutConn_s .= " } },   // MSCSET${xSet_s}CON0 .. MSCSET${xSet_s}CON3\n";
      }
      $xOutConn_s .= "        },\n";
      $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // PSI5OUTSEL0\n", $xOutConn_h{$xPbVar_s}{Regs}{PSI5OUTSEL0});
      $xOutConn_s .= " "x8 . sprintf("0x%08Xu,  // PSI5SOUTSEL\n", $xOutConn_h{$xPbVar_s}{Regs}{PSI5SOUTSEL});
      # loop through all TOUT registers
      $xOutConn_s .= "        {\n";
      for ($xTOut_s = 0; $xTOut_s < $locGtm_ch{Num}{TOutSel}; $xTOut_s++)
      {
          $xOutConn_s .= " "x12 . sprintf("0x%08Xu,", $xOutConn_h{$xPbVar_s}{Regs}{"TOUTSEL$xTOut_s"});
          $xOutConn_s .= "   // TOUTSEL${xTOut_s}\n";
      }
      $xOutConn_s .= "        },\n";
      $xOutConn_s .= " "x8 . sprintf("0x%08Xu   // TTCANOUTSEL\n", $xOutConn_h{$xPbVar_s}{Regs}{TTCANOUTSEL});

#      foreach my $xReg_s (sort {$a cmp $b} keys %{$xOutConn_h{$xPbVar_s}{Regs}})
#      {
#        $xOutConn_s .= " "x8 . sprintf("0x%08X, // %s\n", $xOutConn_h{$xPbVar_s}{Regs}{$xReg_s}, $xReg_s);
#      }
      $xOutConn_s .= "    },\n";
    }
    $xOutConn_s .= "};\n";

    # substitue placeholders in $xContentHt_s
    $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, {RBA_GTM_OUTCONN_REGS => \$xOutConn_s});
  }
  else
  {
    # in case of non-IFX controllers rba_Gtm_OutConn_acst is not required
    $dataPBcfgCt_s =~ s/<\/RBA_GTM_OUTCONN_REGS\/>//;
  }

  #####################################
  #        ECLK Config: Output        #
  #####################################
  if ($locGtm_ch{EXTCLK}{Outputs} != 0)
  {
    my $locEClkStruct_s .= "rba_Gtm_EClk_tst const rba_Gtm_EClk_acst[RBA_GTM_NUM_PB_VRNT_E] =\n{\n";
    # outer loop through Pb variants
    foreach my $xPbVar_s (sort {$a cmp $b} @xPbVars)
    {
      $locEClkStruct_s .= "    {\n        { ";
      for (my $i = 0; $i < $locGtm_ch{EXTCLK}{Outputs}; $i++ )
      # create ECLK array
      {
        $locEClkStruct_s .= "{$xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$i}{NUM}, $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{$i}{DEN}}, ";
      }
      # finalise array
      $locEClkStruct_s .= "},\n";
      # generate enable mask
      $locEClkStruct_s .= " "x8 . sprintf("0x%08X,\n", $xGlobOut_h{Pb}{$xPbVar_s}{ECLK}{Ena});
      $locEClkStruct_s .= "    },\n";
    }
    $locEClkStruct_s .= "};\n";

#print $locEClkStruct_s. "\n";
    $dataPBcfgCt_s =~ s/<\/RBA_GTM_PB_ECLK_LOOKUP\/>/$locEClkStruct_s/;
  }
  else
  {
    # don't generate anything here
    $dataPBcfgCt_s =~ s/<\/RBA_GTM_PB_ECLK_LOOKUP\/>//;
  }


  #######################################
  #       General Config: Output        #
  #######################################
  {
    my $locCmuMacros_s  = "";
    my $locCmuStruct_s  = "";
    my $locEClkStruct_s = "";
    my $locNumCheck_s   = "";
    my %xReplacement_h;
    my $idx;

    # generate SYSCLK info
    $locCmuMacros_s .= "/* SYSCLK */\n";
    $locCmuMacros_s .= sprintf("%-30s %14su %s\n",
                               "#define RBA_GTM_SYSCLK_F_HZ",
                               $xConfig_h{General}{SysClock},
                               "// Hz SYSCLK frequency",
                              );
    $locCmuMacros_s .= sprintf("%-30s %14su %s\n",
                               "#define RBA_GTM_SYSCLK_F_MHZ",
                               ($xConfig_h{General}{SysClock})/1000000,
                               "// MHz SYSCLK frequency",
                              );
    # generate GCLK macro
    $locCmuMacros_s .= "/* GCLK */\n";
    $locCmuMacros_s .= sprintf("%-30s %14su %s\n",
                               "#define RBA_GTM_GCLK_F_HZ",
                               (1/$xGlobOut_h{CMU}{GCLK}{Tns})*1000000000,
                               "// Hz GCLK frequency",
                              );
    $locCmuMacros_s .= sprintf("%-30s %14su %s\n",
                               "#define RBA_GTM_GCLK_F_MHZ",
                               (1/$xGlobOut_h{CMU}{GCLK}{Tns})*1000,
                               "// MHz GCLK frequency",
                              );
    # generate CMU structure
    $locCmuStruct_s .= "rba_Gtm_Cmu_tst const rba_Gtm_Cmu_cst = \n" .
                      "{\n";
    $locCmuStruct_s .= "    " . sprintf("0x%08X,", $xGlobOut_h{CMU}{Ena});
    $locCmuStruct_s .= " "x8 . "// CMU_CLK_EN register value\n";
    $locCmuStruct_s .= "    " . sprintf("0x%08X,", $xGlobOut_h{CMU}{GCLK}{NUM});
    $locCmuStruct_s .= " "x8 . "// GCLK numerator\n";
    $locCmuStruct_s .= "    " . sprintf("0x%08X,", $xGlobOut_h{CMU}{GCLK}{DEN});
    $locCmuStruct_s .= " "x8 . "// GCLK denominator\n";
    # loop over normal clocks, create an array
    $locCmuStruct_s .= "    {\n";
    foreach my $idx (sort keys %{$xGlobOut_h{CMU}{CLK}})
    {
      $locCmuStruct_s .= " "x8 . sprintf("0x%08X,", $xGlobOut_h{CMU}{CLK}{$idx}{CTRL});
      $locCmuStruct_s .= "    // CLK$idx, T = $xGlobOut_h{CMU}{CLK}{$idx}{Tns} ns, Dvtn: $xGlobOut_h{CMU}{CLK}{$idx}{Dvtn}\n";
      # check if a timing macro can be generated
      if ( ( $xGlobOut_h{CMU}{CLK}{$idx}{Tns} !~ m/DPLL/ ) && ( $xGlobOut_h{CMU}{CLK}{$idx}{Tns} ne '0' ) )
      {
        $locCmuMacros_s .= "/* CLK$idx */\n";
        $locCmuMacros_s .= sprintf("%-30s %14s %s\n",
                                   "#define RBA_GTM_CLK${idx}_T_NS",
                                   $xGlobOut_h{CMU}{CLK}{$idx}{Tns},
                                   "// ns CLK$idx cycle period duration",
                                  );
        $locCmuMacros_s .= sprintf("%-30s %14su %s\n",
                                   "#define RBA_GTM_CLK${idx}_F_HZ",
                                   1000000000/$xGlobOut_h{CMU}{CLK}{$idx}{Tns},
                                   "// Hz CLK$idx frequency",
                                  );
        $locCmuMacros_s .= sprintf("%-30s %14su %s\n",
                                   "#define RBA_GTM_CLK${idx}_DIV",
                                   1 + $xGlobOut_h{CMU}{CLK}{$idx}{CTRL},
                                   "// divider value",
                                  );
      }
    }
    $locCmuStruct_s .= "    },\n";
    $locCmuMacros_s .= "\n";

    # check if a TBU setting is configured, take values from main hash!
    {
      my $xTbuMacro_s = "";
      my $TBU_CHEN    = 0x0;
      for ( my $idxTbu_s = 0; $idxTbu_s <= ($locGtm_ch{TBU}{Modules}-1); $idxTbu_s++ )
      {
        my $TbuXSrc  = $xConfig_h{General}{"Ts${idxTbu_s}Src"};
        my $TbuXMode = $xConfig_h{General}{"Ts${idxTbu_s}Mode"};
        # check for not configured TBU lines
        $TbuXSrc  = 0 if ($TbuXSrc eq "none");
        $TbuXMode = 0 if ($TbuXMode eq "none");
        # generate macros
        $xTbuMacro_s .= "#define RBA_GTM_TBU${idxTbu_s}_CLKSRC   ${TbuXSrc}u\n";
        $xTbuMacro_s .= "#define RBA_GTM_TBU${idxTbu_s}_T_NS     RBA_GTM_CLK${TbuXSrc}_T_NS\n";
        $xTbuMacro_s .= "#define RBA_GTM_TBU${idxTbu_s}_F_HZ     RBA_GTM_CLK${TbuXSrc}_F_HZ\n";
        $xTbuMacro_s .= "#define RBA_GTM_TBU${idxTbu_s}_DIV      RBA_GTM_CLK${TbuXSrc}_DIV\n";
        $xTbuMacro_s .= "#define RBA_GTM_TBU${idxTbu_s}_MODE     ${TbuXMode}u\n";
        # enable channel
        if ( $xConfig_h{General}{"Ts${idxTbu_s}Enbl"} != 0 )
        {
          $TBU_CHEN |= 2 << ($idxTbu_s * 2);
        }
      }
      $xTbuMacro_s .= "#define RBA_GTM_TBU_CHEN      ".sprintf("0x%08X\n", $TBU_CHEN);
      $dataCfgHt_s = SubstitutePlaceholders($dataCfgHt_s, {RBA_GTM_TBU_MACROS => \$xTbuMacro_s});
    }

#    # loop over external clocks
#    $locCmuStruct_s .= "    {\n";
#    foreach my $idx (sort keys %{$xGlobOut_h{CMU}{ECLK}})
#    {
#      $locCmuStruct_s .= " "x8 . "{ " . sprintf("0x%08X, ", $xGlobOut_h{CMU}{ECLK}{$idx}{NUM});
#      $locCmuStruct_s .= sprintf("0x%08X", $xGlobOut_h{CMU}{ECLK}{$idx}{DEN}) . " },";
#      $locCmuStruct_s .= " "x8 . "// ECLK$idx numerator / denominator\n";
#    }
#    $locCmuStruct_s .= "    }\n";
    $locCmuStruct_s .= "};\n";

    $locCmuMacros_s .= "#define RBA_GTM_CMU_CLK_EN      ".sprintf("0x%08X\n", $xGlobOut_h{CMU}{Ena});
    $locCmuMacros_s .= "#define RBA_GTM_CMU_FXCLK_CTRL  ".sprintf("0x%08X\n", $xGlobOut_h{CMU}{FXCLK});
#    $locCmuMakos_s .= "#define RBA_GTM_CMU_NUM      ".sprintf("0x%08X\n", $xGlobOut_h{CMU}{GCLK}{NUM});
#    $locCmuMakos_s .= "#define RBA_GTM_CMU_DEN      ".sprintf("0x%08X\n", $xGlobOut_h{CMU}{GCLK}{DEN});
#    $locCmuMakos_s .= "#define RBA_GTM_CLK_0_CTRL   ".sprintf("0x%08X\n", $xGlobOut_h{CMU}{CLK}{0}{CTRL});

    # generate macros of all GTM module numbers
    $locNumCheck_s .= "#define RBA_GTM_NUM_TIM_MODULES  ".sprintf("%4su\n", $locGtm_ch{TIM}{Modules});
    $locNumCheck_s .= "#define RBA_GTM_NUM_TIM_CHANS    ".sprintf("%4su\n", $locGtm_ch{TIM}{Channels});
    $locNumCheck_s .= "#define RBA_GTM_NUM_TOM_MODULES  ".sprintf("%4su\n", $locGtm_ch{TOM}{Modules});
    $locNumCheck_s .= "#define RBA_GTM_NUM_TOM_CHANS    ".sprintf("%4su\n", $locGtm_ch{TOM}{Channels});
    $locNumCheck_s .= "#define RBA_GTM_NUM_ATOM_MODULES ".sprintf("%4su\n", $locGtm_ch{ATOM}{Modules});
    $locNumCheck_s .= "#define RBA_GTM_NUM_ATOM_CHANS   ".sprintf("%4su\n", $locGtm_ch{ATOM}{Channels});
    $locNumCheck_s .= "#define RBA_GTM_NUM_MCS_MODULES  ".sprintf("%4su\n", $locGtm_ch{MCS}{Modules});
    $locNumCheck_s .= "#define RBA_GTM_NUM_MCS_CHANS    ".sprintf("%4su\n", $locGtm_ch{MCS}{Channels});
    $locNumCheck_s .= "#define RBA_GTM_NUM_BRC_MODULES  ".sprintf("%4su\n", $locGtm_ch{BRC}{Modules});
    $locNumCheck_s .= "#define RBA_GTM_NUM_BRC_SRC      ".sprintf("%4su\n", $locGtm_ch{BRC}{Channels});
    $locNumCheck_s .= "#define RBA_GTM_NUM_BRC_DEST     ".sprintf("%4su\n", $locGtm_ch{BRC}{Outputs});
    $locNumCheck_s .= "#define RBA_GTM_NUM_FIFO_MODULES ".sprintf("%4su\n", $locGtm_ch{FIFO}{Modules});
    $locNumCheck_s .= "#define RBA_GTM_NUM_FIFO_CHANS   ".sprintf("%4su\n", $locGtm_ch{FIFO}{Channels});
    $locNumCheck_s .= "#define RBA_GTM_NUM_SPE_MODULES  ".sprintf("%4su\n", $locGtm_ch{SPE}{Modules});
    $locNumCheck_s .= "#define RBA_GTM_NUM_ECLK         ".sprintf("%4su\n", $locGtm_ch{EXTCLK}{Outputs});
#    $locNumCheck_s .= "#define RBA_GTM_NUM_PB_VRNTS     $locGtm_ch{Num}{Pb}\n";
    # place the stuff in rba_Gtm_Cfg.h
    $dataCfgHt_s     = SubstitutePlaceholders($dataCfgHt_s,     {RBA_GTM_GENERAL => \$locNumCheck_s});
    # generate internal macros for (A)TOM output connection
    $locNumCheck_s = "";
    if ($xCpuType_h{Family} eq "MCU_RB_IFX_UC1")
    {
      $locNumCheck_s .= "/* macros for (A)TOM output connection register init */\n";
      $locNumCheck_s .= "#define RBA_GTM_NUM_MSC      $locGtm_ch{Num}{Msc}u    // number of connected MSCs\n";
      $locNumCheck_s .= "#define RBA_GTM_NUM_MSCSET   $locGtm_ch{Num}{MscSet}u    // number of MSC connection nodes (SETs)\n";
      $locNumCheck_s .= "#define RBA_GTM_NUM_TOUTSEL  $locGtm_ch{Num}{TOutSel}u   // number of Port output registers \n";
    }
    # build replacement hash
    $xReplacement_h{RBA_GTM_PB_NUMCHECK}   = \$locNumCheck_s;
    $xReplacement_h{RBA_GTM_CMU_REGISTERS} = \"";
    # substitue placeholders in $xContentHt_s
    $dataCfgHt_s   = SubstitutePlaceholders($dataCfgHt_s,   {RBA_GTM_CLK_MACROS => \$locCmuMacros_s});
    $dataPrvHt_s   = SubstitutePlaceholders($dataPrvHt_s,   \%xReplacement_h);
    $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, {RBA_GTM_CMU_REGS  => \$locCmuStruct_s});
    $dataPBcfgCt_s = SubstitutePlaceholders($dataPBcfgCt_s, {RBA_GTM_ECLK_REGS => \$locEClkStruct_s});

    # take care for error detection configuration
    {
      my $locMacro_s;
      if ( $xConfig_h{General}{ActErrDet} != 0 )
      {
        $locMacro_s = "#define RBA_GTM_DEV_ERROR_DETECT STD_ON\n\n";
      }
      else
      {
        $locMacro_s = "#define RBA_GTM_DEV_ERROR_DETECT STD_OFF\n\n";
      }
      $dataPrvHt_s = SubstitutePlaceholders($dataPrvHt_s, {RBA_GTM_ACTERRDET => \$locMacro_s});
    }
    # generate GTM revision macro
    {
      my $locMacro_s = "#define RBA_GTM_REVISION $locGtm_ch{GTM}{Rvsn}\n\n";
      $dataCfgHt_s = SubstitutePlaceholders($dataCfgHt_s, {RBA_GTM_RVSN => \$locMacro_s});
    }
    # take care for RF_PROT setting
    {
      my $locMacro_s;
      if ( $xConfig_h{General}{ForcInt} != 0 )
      {
        $locMacro_s = "#define RBA_GTM_FORCINT STD_ON\n\n";
      }
      else
      {
        $locMacro_s = "#define RBA_GTM_FORCINT STD_OFF\n\n";
      }
      $dataCfgHt_s = SubstitutePlaceholders($dataCfgHt_s, {RBA_GTM_FORCINT => \$locMacro_s});
    }
    # take care for MSK_WR_RSP setting
    {
      my $locMacro_s;
      if ( $xConfig_h{General}{MskWrRsp} != 0 )
      {
        $locMacro_s = "#define RBA_GTM_MSK_WR_RSP STD_ON\n\n";
      }
      else
      {
        $locMacro_s = "#define RBA_GTM_MSK_WR_RSP STD_OFF\n\n";
      }
      $dataCfgHt_s = SubstitutePlaceholders($dataCfgHt_s, {RBA_GTM_MSK_WR_RSP => \$locMacro_s});
    }

    # generate ARU round trip time factor
    $dataCfgHt_s =~ s/<\/RBA_GTM_ARU_RTT_FACTOR\/>/#define RBA_GTM_ARU_RTT_FACTOR $locGtm_ch{ARU}{RttFactor}\n/;

  }

  # generate report files
  conf_process::GenerateFile($path_Reports_s."rba_Gtm_OutConn.txt", Dumper( \%xOutConn_h ));
  # generate MCS report file
  conf_process::GenerateFile($path_Reports_s."rba_Gtm_McsOut.txt",
                             "\%xMcsLut_h:".Dumper( \%xMcsLut_h ) .
                             "\%xMcsOut_h:".Dumper( \%xMcsOut_h ) .
                             $logMcsAsm_s
                            );
#  conf_process::GenerateFile($path_Reports_s."rba_Gtm_Report.txt",  $xReport_s);
  conf_process::Log("rba_Gtm: End Generate phase");
  {
    my $xReport_s = "\n";
    $xReport_s = GenerateTimHtmlReport(\%xTimOut_h, \%locGtm_ch);
    conf_process::GenerateFile($path_Reports_s."rba_Gtm_TimReport.html", $xReport_s);
    $xReport_s = GenerateATomHtmlReport(\%xTomOut_h, \%locGtm_ch);
    conf_process::GenerateFile($path_Reports_s."rba_Gtm_TomReport.html", $xReport_s);
    $xReport_s = GenerateATomHtmlReport(\%xAtomOut_h, \%locGtm_ch);
    conf_process::GenerateFile($path_Reports_s."rba_Gtm_AtomReport.html", $xReport_s);
    $xReport_s = GenerateMcsHtmlReport(\%xMcsOut_h, \%locGtm_ch, \%xConfig_h);
    conf_process::GenerateFile($path_Reports_s."rba_Gtm_McsReport.html", $xReport_s);
    $xReport_s = GenerateCmuHtmlReport(\%xGlobOut_h, \%locGtm_ch, \%xConfig_h);
    conf_process::GenerateFile($path_Reports_s."rba_Gtm_CmuReport.html", $xReport_s);
    $xReport_s = GenerateCmpHtmlReport(\%xCmpLut_h, \%locGtm_ch, \%xConfig_h);
    conf_process::GenerateFile($path_Reports_s."rba_Gtm_CmpReport.html", $xReport_s);
  }

  # generate special report file containing the main hash a second time
  conf_process::GenerateFile($path_Reports_s."rba_Gtm_MainHash2.txt",
                             "\n%xConfig_h:\n" . Dumper( \%xConfig_h ));

  # generate h- and c-file based on generated configuration strings
  conf_process::GenerateFile($path_csources_s."rba_Gtm_Cfg.h",     $dataCfgHt_s);
  conf_process::GenerateFile($path_csources_s."rba_Gtm_PBcfg.h",   $dataPBcfgHt_s);
  conf_process::GenerateFile($path_csources_s."rba_Gtm_Cfg_Prv.h", $dataPrvHt_s);
  conf_process::GenerateFile($path_csources_s."rba_Gtm_PBcfg.c",   $dataPBcfgCt_s);

  # now check if there were errors in configuration, exit if yes
  # outer loop through all Pb variants
  {
    my %xErrMod_h = ();
    my @xErrMsg_a = ();

    # scan %xConfig_h for faulty configuration
    foreach my $xPbVar_s (keys %{$xConfig_h{Pb}})
    {
      # loop through the list of modules
      for my $xModule_s ("Tim", "Tom", "Atom", "Mcs", "Cmp", "Fifo")
      {
        # special handling of Mcs because of its different hash structure
        if ( $xModule_s eq "Mcs" )
        {
          # inner loop through all configured MCS channels in current Pb variant
          foreach my $xChan_s (keys %{$xConfig_h{Pb}{$xPbVar_s}{$xModule_s}{Chan}})
          {
            my $hashref_s = $xConfig_h{Pb}{$xPbVar_s}{$xModule_s}{Chan}{$xChan_s};
            # check if channel is faulty
            if ( $hashref_s->{Status} eq "faulty" )
            {
              # Enter module name into list and exit
              $xErrMod_h{$xModule_s} = 1;
              # collect error message(s)
              push @xErrMsg_a, @{$hashref_s->{Error}};
            }
          }
          # inner loop through all configured MCS functions in current Pb variant
          foreach my $xChan_s (keys %{$xConfig_h{Pb}{$xPbVar_s}{$xModule_s}{Func}})
          {
            my $hashref_s = $xConfig_h{Pb}{$xPbVar_s}{$xModule_s}{Func}{$xChan_s};
            # check if channel is faulty
            if ( $hashref_s->{Status} eq "faulty" )
            {
              # Enter module name into list and exit
              $xErrMod_h{$xModule_s} = 1;
              # collect error message(s)
              push @xErrMsg_a, @{$hashref_s->{Error}};
            }
          }
        }
        else
        {
          # inner loop through all configured modules in current Pb variant
          foreach my $xChan_s (keys %{$xConfig_h{Pb}{$xPbVar_s}{$xModule_s}})
          {
            my $hashref_s = $xConfig_h{Pb}{$xPbVar_s}{$xModule_s}{$xChan_s};
            # check if channel is faulty

            if ( $hashref_s->{Status} eq "faulty" )
            {
              # Enter module name into list and exit
              $xErrMod_h{$xModule_s} = 1;
              # collect error message(s)
              push @xErrMsg_a, @{$hashref_s->{Error}};
            }
          }
        }
      }
    }
    # now check list of faulty modules
    if ( scalar keys %xErrMod_h > 0 )
    {
      my $xErrMsg_s;
      $xErrMsg_s = "[rba_Gtm]: There are errors in " . keys(%xErrMod_h) . " GTM module";
      $xErrMsg_s .= "(s)" if (scalar keys (%xErrMod_h));
      # create list of erroneous modules (replacing the last ',' by an 'and'
      $xErrMsg_s .= "(";
      $xErrMsg_s .= join(', ',  keys %xErrMod_h);
      $xErrMsg_s =~ s/(.*),\s(.*)$/$1 and $2/ if ( $xErrMsg_s =~ m/,/ );
      $xErrMsg_s .= "). Errors are also listed in the appropropriate report files:\n";
      # extract error messages
      for my $msg (@xErrMsg_a)
      {
         $xErrMsg_s .= "-------------------------------------------------\n";
         $xErrMsg_s .= $msg;
         $xErrMsg_s .= "-------------------------------------------------\n";
      }
      $xErrMsg_s .= "\n";
      # finally call  conf_process::Exit
      conf_process::Exit($xErrMsg_s);
    }
  }

} # end 'Generate' function


#---------------------------------------------------------------------------------------------------
# CreateMainHash
# $_[0]: complete configuration hash of rba_Gtm
# $_[1]: Gtm constant (look-up) hash
# $_[2]: machine type information
#
# Creats main (input) hash containing all rba_Gtm configuration data.
#
# return: hash of all configuration data
#---------------------------------------------------------------------------------------------------
sub CreateMainHash ()
{
  my $xEcuc_ph       = $_[0];
  my $ptrGtm_pch     = $_[1];
  my $ptrCpuType_pch = $_[2];
  my $path_scripts_s = $_[3];
  my $path_Reports_s = $_[4];
  my @McsSrcFilePath_a = conf_process::GetArtefacts();

#  print Dumper ( \@McsSrcFilePath_a );

  my %xResult_h;
  my %xRslvr_h;
  # Get general information from ECUC values
  my $rba_GtmConfig_ph  = undef;
  my $rba_GtmGeneral_ph = undef;
  my %xPbVariant_h = ();
  my %locGtm_ch;

#  %locGtm_ch = rba_Gtm_ActMachineType::InitNumCheckHash($ptrCpuType_pch);

  $rba_GtmConfig_ph   = $xEcuc_ph->{'rba_Gtm_Config'};
  $rba_GtmGeneral_ph  = $xEcuc_ph->{'rba_Gtm_General'};

  ##################################
  #        rba_Gtm_General         #
  ##################################
  {
    my $swtActErrDet_s      = 0;
    my $swtForcInt_s        = 0;
    my $swtMskWrRsp_s       = 0;
    my $swtVersionInfoApi_s = 0;
    my $xSysClock_s         = "50Mhz";
    my $xGlobCLock_s        = "40MHz";

    # read rba_Gtm_ActErrDet parameter if defined
    if ( defined($rba_GtmGeneral_ph->{rba_Gtm_ActErrDet}{content}) )
    {
      $swtActErrDet_s = conf_process::GetBoolean($rba_GtmGeneral_ph->{rba_Gtm_ActErrDet}{content});
    }
    # read rba_Gtm_ForcInt parameter if defined
    if ( defined($rba_GtmGeneral_ph->{rba_Gtm_ForcInt}{content}) )
    {
      $swtForcInt_s = conf_process::GetBoolean($rba_GtmGeneral_ph->{rba_Gtm_ForcInt}{content});
    }
    # read rba_Gtm_MskWrRsp parameter if defined
    if ( defined($rba_GtmGeneral_ph->{rba_Gtm_MskWrRsp}{content}) )
    {
      $swtMskWrRsp_s = conf_process::GetBoolean($rba_GtmGeneral_ph->{rba_Gtm_MskWrRsp}{content});
    }
    # read rba_Gtm_VersionInfoApi parameter if defined
    if ( defined($rba_GtmGeneral_ph->{rba_Gtm_VersionInfoApi}{content}) )
    {
      $swtVersionInfoApi_s = conf_process::GetBoolean($rba_GtmGeneral_ph->{rba_Gtm_VersionInfoApi}{content});
    }
    # read sytsem and global clock settings if configured
    if ( defined($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{rba_Gtm_Cmu_01_SysClock}{content}) )
    {
      $xSysClock_s = RmWs($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{rba_Gtm_Cmu_01_SysClock}{content});
      # check if 'auto' is selected
      if ($xSysClock_s eq "auto")
      {
        $xSysClock_s = rba_Gtm_Lib::GetSysClk();
      }
      $xSysClock_s =~ s/^(\D+)_(\d+)$/$2$1/;    # MHz_40 -> 40MHz
      $xSysClock_s = ConvertFreqToHz($xSysClock_s);
    }
    if ( defined($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{rba_Gtm_Cmu_02_GlobalClock}{content}) )
    {
      $xGlobCLock_s = RmWs($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{rba_Gtm_Cmu_02_GlobalClock}{content});
      $xGlobCLock_s =~ s/^(\D+)_(\d+)$/$2$1/;    # MHz_40 -> 40MHz
      $xGlobCLock_s = ConvertFreqToHz($xGlobCLock_s);
    }
    # read CLK configurations if present
    for ( my $idxClk_s = 0; $idxClk_s <= 7; $idxClk_s++ )
    {
      my $locClk_s;
      if ( defined($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{"rba_Gtm_Cmu_1${idxClk_s}_Clk$idxClk_s"}{content}) )
      {
        $locClk_s = RmWs($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{"rba_Gtm_Cmu_1${idxClk_s}_Clk$idxClk_s"}{content});
        # check configured value
        if ( $locClk_s =~ m/^(\d+(?:\.|,)?\d*)(\D?Hz)$/ )
        {
#print "Clk$idxClk_s: $locClk_s ";
          # remove unit, convert to Hz
          $locClk_s = ConvertFreqToHz($locClk_s);

#print "-> $locClk_s \n";
          # check if frequency is <= configured GCLK value
          if ( $locClk_s > $xGlobCLock_s )
          {
            conf_process::Exit("ERROR in component rba_Gtm:\n".
                               "Class:       Invalid CMU clock configuration\n".
                               "Location:    Configuration item rba_Gtm_Cmu_1${idxClk_s}_Clk$idxClk_s\n".
                               "Description: Configured frequency ($locClk_s Hz) is larger than configured ".
                                                                        "CMU GCLK frequency ($xGlobCLock_s Hz)\n".
                               "             Choose a value smaller or equal to CMU GCLK\n");
          }
        }
        elsif ( $locClk_s =~ m/^DIV_(\d+)$/ )
        {
          # direct divider is given, do nothig in this case here
        }
        elsif ( $locClk_s =~ m/^SUB_INC$/ )
        {
          # switch to SUB_INCx is configured, only allowed on clock line 6 & 7
          if ( $idxClk_s !~ m/6|7/ )
          {
            conf_process::Exit("ERROR in component rba_Gtm:\n".
                               "Class:       Invalid CMU clock configuration\n".
                               "Location:    Configuration item rba_Gtm_Cmu_1${idxClk_s}_Clk$idxClk_s\n".
                               "Description: The configured value SUB_INC is only allowed for clock lines 6 & 7!\n".
                               "             Choose clock line six or seven or change value of tag rba_Gtm_Cmu_1${idxClk_s}_Clk$idxClk_s\n");
          }
        }
        else
        {
          conf_process::Exit("ERROR in component rba_Gtm:\n".
                             "Class:       Invalid CMU clock configuration\n".
                             "Location:    Configuration item rba_Gtm_Cmu_1${idxClk_s}_Clk$idxClk_s\n".
                             "Description: The tag contents <$locClk_s> are unknown!\n".
                             "             Configure tag value according to documentation.\n");
        }
        # store value
        $xResult_h{General}{"Clk$idxClk_s"} = $locClk_s;
      }
    }
    # check FXCLK configuration
    if ( defined($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{rba_Gtm_Cmu_03_FxClkSrc}{content}) )
    {
      my $xSel_s = RmWs($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{rba_Gtm_Cmu_03_FxClkSrc}{content});
#      my %validVars_h = (CmuGClk
      if ($xSel_s !~ m/CmuClk_[0-7]|CmuGClk|disable/)
      {
        conf_process::Exit("ERROR in component rba_Gtm:\n".
                           "Class:       Invalid enum contents\n".
                           "Location:    Gtm Cmu FxClk configuration\n".
                           "Description: Invalid input string for configuration tag rba_Gtm_Cmu_03_FxClkSrc: \"$xSel_s\"\n".
                           "             Valid strings are CmuClk_0 .. CmuClk_7, CmuGClk or disable\n");
      }
      $xResult_h{General}{FxClkSrc} = $xSel_s;
    }
    else
    {
      # set default value (Clk0 = 40 MHz)
      $xResult_h{General}{FxClkSrc} = "CmuClk_0";
    }
    # read TBU configuration if present
    {
      my $xTsXSrc_s;
      my $xTsXRsln_s;
      my $xTsXMode_s;
      my $xTsXEnbl_s;
      my $idxTbu_s;
      # process TBU0-2 in a loop
      for $idxTbu_s ( 0 .. ($ptrGtm_pch->{TBU}{Modules}-1) )
      {
        # set to default values specified in ParamDef (because EcuWorks does not do so)
        $xTsXEnbl_s = "true";
        $xTsXEnbl_s = "false" if ($idxTbu_s == 1);
        # check data
        if (  defined($rba_GtmGeneral_ph->{rba_Gtm_Tbu}{"rba_Gtm_Tbu_${idxTbu_s}a_Ts${idxTbu_s}Src"}{content})
           && defined($rba_GtmGeneral_ph->{rba_Gtm_Tbu}{"rba_Gtm_Tbu_${idxTbu_s}b_Ts${idxTbu_s}Mode"}{content})
           )
        {
          $xTsXSrc_s  = $rba_GtmGeneral_ph->{rba_Gtm_Tbu}{"rba_Gtm_Tbu_${idxTbu_s}a_Ts${idxTbu_s}Src"}{content};
          $xTsXSrc_s  =~ s/\D//g;        # remove letters
          $xTsXMode_s = $rba_GtmGeneral_ph->{rba_Gtm_Tbu}{"rba_Gtm_Tbu_${idxTbu_s}b_Ts${idxTbu_s}Mode"}{content};
          $xTsXMode_s =~ s/\D//g;        # remove letters
          # set default value depending on TBU index
          $xTsXEnbl_s = "true" if ($idxTbu_s == 0);
          if (defined($rba_GtmGeneral_ph->{rba_Gtm_Tbu}{"rba_Gtm_Tbu_${idxTbu_s}c_Ts${idxTbu_s}Enbl"}{content}))
          {
            $xTsXEnbl_s = $rba_GtmGeneral_ph->{rba_Gtm_Tbu}{"rba_Gtm_Tbu_${idxTbu_s}c_Ts${idxTbu_s}Enbl"}{content};
          }
          $xTsXEnbl_s = conf_process::GetBoolean($xTsXEnbl_s);
          # store vales to main hash
          $xResult_h{General}{"Ts${idxTbu_s}Src"}  = $xTsXSrc_s;
          $xResult_h{General}{"Ts${idxTbu_s}Mode"} = $xTsXMode_s;
          $xResult_h{General}{"Ts${idxTbu_s}Enbl"} = $xTsXEnbl_s;
        }
        else
        {
          $xResult_h{General}{"Ts${idxTbu_s}Src"}  = "none";
          $xResult_h{General}{"Ts${idxTbu_s}Mode"} = "none";
          $xResult_h{General}{"Ts${idxTbu_s}Enbl"} = 0;
        }
      }
    }
    # read EXTCLK configurations if present
    {
      my $idxExtClk_s;
      for ($idxExtClk_s = 0; $idxExtClk_s < $ptrGtm_pch->{EXTCLK}{Outputs}; $idxExtClk_s++ )
      {
        my $xExtClk_s;
        # check if value is configured
        if ( defined($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{"rba_Gtm_Cmu_2${idxExtClk_s}_ExtClk$idxExtClk_s"}{content}) )
        {
          # read value, remove whitespaces and convert it to Hz and store it in return hash
          $xExtClk_s = RmWs($rba_GtmGeneral_ph->{rba_Gtm_Cmu}{"rba_Gtm_Cmu_2${idxExtClk_s}_ExtClk$idxExtClk_s"}{content});
          $xExtClk_s = ConvertFreqToHz($xExtClk_s);
          $xResult_h{General}{"ExtClock$idxExtClk_s"} = $xExtClk_s;
        }
      }
    }
    # write to result hash
    $xResult_h{General}{ActErrDet}      = $swtActErrDet_s;
    $xResult_h{General}{ForcInt}        = $swtForcInt_s;
    $xResult_h{General}{MskWrRsp}       = $swtMskWrRsp_s;
    $xResult_h{General}{VersionInfoApi} = $swtVersionInfoApi_s;
    $xResult_h{General}{SysClock}       = $xSysClock_s;
    $xResult_h{General}{GlobClock}      = $xGlobCLock_s;
  }

  ##################################
  #         rba_Gtm_Config         #
  ##################################
  foreach my $outerKey_s (@{$rba_GtmConfig_ph})
  {
    my $xPbVar_s          = $outerKey_s->{'rba_Gtm_Config__KEY'}{'content'};
    my $xConfig_Module_s  = $outerKey_s->{'Module'};
    my $xConfig_FileRef_s = $outerKey_s->{'FileRef'};
    my %xChanCheck_h;                      # check for doubled configured resources
    my %xBrcOutIds_h;                      # list of all output IDs to check for uniqueness

    conf_process::Log("Pbs variant name: $xPbVar_s");

    ###########################
    #          ECLK           #
    ###########################
    # Loop over all available ECLK configuration sets
    for my $i (0,1,2)
    {
      if ( exists($outerKey_s->{rba_Gtm_EClk}->{"rba_Gtm_EClk_$i"}) )
      {
        my $temp = $outerKey_s->{rba_Gtm_EClk}->{"rba_Gtm_EClk_$i"}{content};
        # if no direct dividers are given convert input frequency to Hz
        if ($temp !~ m/DIV/i)
        {
          $temp = ConvertFreqToHz($temp);
        }
        # enter to input hash
        $xResult_h{Pb}{$xPbVar_s}{"EClk$i"} = $temp;
      }
      else
      {
        #enter to input hash
        $xResult_h{Pb}{$xPbVar_s}{"EClk$i"} = 0;
      }
    }

    ###########################
    #          TIM            #
    ###########################
    # Loop over all available TIM configuration sets
    foreach my $key (@{$outerKey_s->{'rba_Gtm_Tim'}})
    {
      # read configuration data and remove whitespaces where not needed
      my $xShortName_s = RmWs($key->{'rba_Gtm_Tim__KEY'}{'content'});
      my $xModRef_s    = $key->{'Module'};
      my $xFileRef_s   = $key->{'FileRef'};
      my $xModule_s    = RmWs($key->{'rba_Gtm_Tim_2_Module'}{'content'});
      my $xChannel_s   = RmWs($key->{'rba_Gtm_Tim_3_Channel'}{'content'});
      my $xCtrl_s      = RmWs($key->{'rba_Gtm_Tim_4_Ctrl'}{'content'});
      my %dataInp_h;
      my $xInput_s     = "none";
      my $xTdu_s       = "none";
      my $xFltRe_s     = "none";
      my $xFltFe_s     = "none";
      my $xIrq_s       = "none";
      my @Error_a      = ();

      $xCtrl_s = rba_Gtm_Lib::Get32BitIntgr($xCtrl_s);

      # check for completeness
      if ( ($xModule_s eq "") || ($xChannel_s eq "") || ($xCtrl_s eq "") )
      {
        # generate error message
        push @Error_a, (
               " Error in TIM configuration (PbVar $xPbVar_s):\n" .
               " At least one of the mandatory tags of channel $xShortName_s is empty:\n" .
               " rba_Gtm_Tim_2_Module:  $xModule_s\n" .
               " rba_Gtm_Tim_3_Channel: $xChannel_s\n" .
               " rba_Gtm_Tim_4_Ctrl:    $xCtrl_s\n");
      }
      # check for double defined channels
      unless (exists ($xRslvr_h{$xPbVar_s}{TIM}{$xModule_s}{$xChannel_s}))
      {
        # if not, create entry
        $xRslvr_h{$xPbVar_s}{TIM}{$xModule_s}{$xChannel_s} = $xShortName_s;
      }
      else
      {
        # if yes, generate error message
        push @Error_a, (
               " Error in TIM configuration (PbVar $xPbVar_s):\n" .
               " The configured channel number ($xModule_s / $xChannel_s) of $xShortName_s\n" .
               " is already occupied by $xRslvr_h{$xPbVar_s}{TIM}{$xModule_s}{$xChannel_s}\n");
      }

      # take care for optional items
      # check if rba_Gtm_Tim_5_InpConn is configured
      $xInput_s = RmWs($key->{'rba_Gtm_Tim_5_InpConn'}{'content'}) if ( exists($key->{'rba_Gtm_Tim_5_InpConn'}) );
      # check if the connection is possible (if present)
      unless ( $xInput_s eq "none" )
      {
        # AUX_IN is treated separately, keep $xInput_s = AUX_IN in this case
        unless ($xInput_s =~ m/AUX_IN/)
        {
          # get connection data
          %dataInp_h = rba_Gtm_ActMachineType::GetTimInpData($xModule_s, $xChannel_s, $xInput_s, $path_scripts_s);
          # %dataInp_h is unfilled if the connection is not possible
          if ( scalar keys %dataInp_h == 0 )
          {
            # before throwing an error try to use CICTRL feature:
            # if connection is not possible check if the configured input is connectible to the preceeding TIM
            my $xChanNew_s = $xChannel_s;
            $xChanNew_s =~ s/\D+(\d+)/$1/;
            $xChanNew_s -= 1;
            $xChanNew_s = 7 if ($xChanNew_s <= -1);
            $xChanNew_s = "CH$xChanNew_s";

            # get connection data
            %dataInp_h = rba_Gtm_ActMachineType::GetTimInpData($xModule_s,
                                                               $xChanNew_s,
                                                               $xInput_s,
                                                               $path_scripts_s);

            # %dataInp_h is unfilled if the connection is not possible at all
            if ( scalar keys %dataInp_h == 0 )
            {
              # generate error message
              push @Error_a, (
                        "Connection probelm in $xModule_s.$xChannel_s:\n".
                        "Short Name:  $xShortName_s\n".
                        "Pb Variant:  $xPbVar_s\n".
                        "Description: $xInput_s cannot be connected to ${xModule_s}_${xChannel_s}\n".
                        "Hint:        Verify configuration with port assignment list\n");
            }
            else
            {
              # there is a request to connect the input of the previous TIM
              # set CICTRL bit in CTRL register
              $xCtrl_s |= 0x40;
              # remove configured input from further processing (no push to port etc.)
              $xInput_s = "CICTRL";
            }
          }
        }
      }
      # check if rba_Gtm_Tim_6_TduTout is configured
      $xTdu_s   = RmWs($key->{'rba_Gtm_Tim_6_Tdu'}{'content'}) if ( exists($key->{'rba_Gtm_Tim_6_Tdu'}) );
      # check if rba_Gtm_Tim_7_FltRe is configured
      $xFltRe_s = RmWs($key->{'rba_Gtm_Tim_7_FltRe'}{'content'}) if ( exists($key->{'rba_Gtm_Tim_7_FltRe'}) );
      # check if rba_Gtm_Tim_8_FltFe is configured
      $xFltFe_s = RmWs($key->{'rba_Gtm_Tim_8_FltFe'}{'content'}) if ( exists($key->{'rba_Gtm_Tim_8_FltFe'}) );
      # check if rba_Gtm_Tim_9_Irq is configured
      $xIrq_s   = RmWs($key->{'rba_Gtm_Tim_9_Irq'}{'content'}) if ( exists($key->{'rba_Gtm_Tim_9_Irq'}) );

      # remove leading TIM_ string
      $xChannel_s =~ s/^\D+_CH(\d)/CH$1/g;
      # check for valid TIM module number
      if ( rba_Gtm_Lib::GetNum($xModule_s) > ($ptrGtm_pch->{TIM}{Modules} - 1) )
      {
        push @Error_a, (
               " Error in TIM configuration (PbVar $xPbVar_s):\n" .
               " The configuration of \'$xShortName_s\' holds a wrong TIM module number:\n" .
               " TIM module number:         $xModule_s\n" .
               " maximum TIM module number: " . ($ptrGtm_pch->{TIM}{Modules}-1) . "\n");
      }

      # Add current Tim to result hash
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{Module}        = $xModule_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{Channel}       = $xChannel_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{Ctrl}          = $xCtrl_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{Input}         = $xInput_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{InputIfx}      = $dataInp_h{IfxPort};
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{Tdu}           = $xTdu_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{FltRe}         = $xFltRe_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{FltFe}         = $xFltFe_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{Irq}           = $xIrq_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{PbVariant}     = $xPbVar_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{PbCfg_Module}  = $xConfig_Module_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{PbCfg_FileRef} = $xConfig_FileRef_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{FileRef}       = $xFileRef_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{ModRef}        = $xModRef_s;
      $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{Status}        = "clean";
      if ( scalar @Error_a != 0 )
      {
        @{$xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{Error}} = @Error_a;
        $xResult_h{Pb}{$xPbVar_s}{Tim}{$xShortName_s}{Status}   = "faulty";
        $xResult_h{Faulty}{TIM} = 1;
      }
    }
    ##############################
    #          (A)TOM            #
    ##############################
    # Loop over all available configurations sets depending on parameter $_[1]
    foreach my $key (@{$outerKey_s->{'rba_Gtm_Tom'}})
    {
      my $xShortName_s = RmWs($key->{'rba_Gtm_Tom__KEY'}{'content'});
      my $xModRef_s    = $key->{'Module'};
      my $xFileRef_s   = $key->{'FileRef'};
      my $xModule_s    = RmWs($key->{'rba_Gtm_Tom_2_Module'}{'content'});
      my $xChannel_s   = RmWs($key->{'rba_Gtm_Tom_3_Channel'}{'content'});
      my $xCtrl_s      = RmWs($key->{'rba_Gtm_Tom_4a_Ctrl'}{'content'});
      my $xCn0_s       = RmWs($key->{'rba_Gtm_Tom_4b_Cn0'}{'content'});
      my $xCm0_s       = RmWs($key->{'rba_Gtm_Tom_4c_Cm0'}{'content'});
      my $xSr0_s       = RmWs($key->{'rba_Gtm_Tom_4d_Sr0'}{'content'});
      my $xCm1_s       = RmWs($key->{'rba_Gtm_Tom_4e_Cm1'}{'content'});
      my $xSr1_s       = RmWs($key->{'rba_Gtm_Tom_4f_Sr1'}{'content'});
#      my $idxDtmMod_s  = 0xFF;
#      my $idxDtmCh_s   = 0xFF;
      my @xOutput_a    = ();
#      my $xDtmRqrd_s   = 0;
      my $xIrq_s       = "none";
      my %xIrq_h       = (Type => "none",
                          Id   => "none");
      # distingush between TOM and ATOM
      my $locXom_s = "Tom";                      # camel case Tom / Atom
      my $locXOM_s;                              # upper case TOM / ATOM
      $locXom_s = "Atom" if ( $xModule_s =~ m/ATOM/ );
      $locXOM_s = uc($locXom_s);

      conf_process::Log(" rba_Gtm_Tom_ShortName_s: $xShortName_s\n");

      # pre-set status
      $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Status} = "clean";
      # check for completeness
      if (    ($xModule_s  eq "")
           || ($xChannel_s eq "")
           || ($xCtrl_s    eq "")
           || ($xCn0_s     eq "")
           || ($xCm0_s     eq "")
           || ($xSr0_s     eq "")
           || ($xCm1_s     eq "")
           || ($xSr1_s     eq "")
         )
      {
        # generate error message
        push @{$xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}->{Error}}, (
               " Error in GTM $locXom_s configuration (PbVar $xPbVar_s):\n" .
               " At least one of the mandatory tags of channel $xShortName_s is empty:\n" .
               " rba_Gtm_Tom_2_Module:  $xModule_s\n" .
               " rba_Gtm_Tom_3_Channel: $xChannel_s\n" .
               " rba_Gtm_Tom_4a_Ctrl:   $xCtrl_s\n" .
               " rba_Gtm_Tom_4b_Cn0:    $xCn0_s\n" .
               " rba_Gtm_Tom_4b_Cm0:    $xCm0_s\n" .
               " rba_Gtm_Tom_4b_Sr0:    $xSr0_s\n" .
               " rba_Gtm_Tom_4e_Cm1:    $xCm1_s\n" .
               " rba_Gtm_Tom_4b_Sr1:    $xSr1_s\n" .
               " Skipped further processing of channel $xShortName_s.\n");
        # set status to faulty
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Status} = "faulty";
      }
      # check module & channel number
      {
        my $numChan_s;
        my $numMod_s;
        # extract module and channel number
        $xChannel_s =~ m/CH(\d+)/;
        $numChan_s  = $1;
        $xModule_s  =~ m/\D+(\d+)/;
        $numMod_s   = $1;

        # do the module numer check
        if ( $numMod_s >= $ptrGtm_pch->{$locXOM_s}{Modules} )
        {
          push @{$xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Error}}, (
                 "Error in $locXOM_s configuration (PbVar $xPbVar_s):\n" .
                 "Module number must not exceed " . ($ptrGtm_pch->{$locXOM_s}{Modules}-1) .
                 " because $ptrCpuType_pch->{Type} only contains $ptrGtm_pch->{$locXOM_s}{Modules} $locXOM_s modules.\n" .
                 "Valid range is [${locXOM_s}0 .. $locXOM_s" . ($ptrGtm_pch->{$locXOM_s}{Modules}-1) . "]\n" .
                 "Channel configuration: <$xShortName_s> configured on " . $xModule_s . "_" . $xChannel_s . "\n" .
                 "Configuration source(s): $xFileRef_s.\n");
          # set status
          $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Status} = "faulty";
        }
        # do the channel number check
        if ( $numChan_s >= $ptrGtm_pch->{$locXOM_s}{Channels} )
        {
          push @{$xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Error}}, (
                 "Error in $locXOM_s configuration (PbVar $xPbVar_s):\n" .
                 "Channel number must not exceed " . ($ptrGtm_pch->{$locXOM_s}{Channels}-1) .
                 " because $ptrCpuType_pch->{Type} only contains $ptrGtm_pch->{$locXOM_s}{Channels} $locXOM_s channels per module.\n" .
                 "Valid range is [CH0 .. CH" . ($ptrGtm_pch->{$locXOM_s}{Channels}-1) . "]\n" .
                 "Channel configuration: <$xShortName_s> configured on " . $xModule_s . "_" . $xChannel_s . "\n" .
                 "Configuration source(s): $xFileRef_s.\n");
          # set status
          $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Status} = "faulty";
        }
      }
      # check for double defined channels
      unless (exists ($xRslvr_h{$xPbVar_s}{$locXom_s}{$xModule_s}{$xChannel_s}))
      {
        # if not, create entry
        $xRslvr_h{$xPbVar_s}{$locXom_s}{$xModule_s}{$xChannel_s} = $xShortName_s;
      }
      else
      {
        # if yes, generate error message
        push @{$xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}->{Error}}, (
               " Error in $locXom_s configuration (PbVar $xPbVar_s):\n" .
               " The configured channel number ($xModule_s / $xChannel_s) of $xShortName_s\n" .
               " is already occupied by $xRslvr_h{$xPbVar_s}{$locXom_s}{$xModule_s}{$xChannel_s}\n");
        # set status to faulty
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Status} = "faulty";
      }
      # check if an output connection is configured
      if ( exists($key->{'rba_Gtm_Tom_5_OutpConn'}) )
      {
        my %locConn_h;
        # loop through all configured output connections
        foreach my $xKey_s (@{$key->{'rba_Gtm_Tom_5_OutpConn'}})
        {
          my $xConn_s    = RmWs($xKey_s->{content});
          my $xFileRef_s = $xKey_s->{FileRef};
          # normalise Port notation
          $xConn_s =~ s/P(\D)_(\d+)/PORT_$1_$2/ if ( $xConn_s =~ m/^P(\D)_(\d+)$/ );
          # check if connection is possible
#          if ( $xConn_s !~ m/SDADC|SARADC|DSPI|TTCAN|PSI5|MSC/ )
          # MSC connections are checked seperately
          if ( $xConn_s !~ m/MSC/ )
          {
# Parameters: $_[0]: Origin (ATOM0_CH6 or TOM2_CH10)
#             $_[1]: Connection (PA_06 or P11_09)
#             $_[2]: Machine type hash
#             $_[3]: Path to scripts directory
            %locConn_h = rba_Gtm_ActMachineType::GetOutputConnection("${xModule_s}_$xChannel_s",
                                                                     $xConn_s,
                                                                     $ptrCpuType_pch,
                                                                     $path_scripts_s);

            # check if the connection is valid
            if ( ($locConn_h{Val} eq "") || ($locConn_h{Pos} eq "") )
            {
              # generate error message
              push @{$xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}->{Error}}, (
                     " Error in $locXom_s configuration of channel $xShortName_s\n" .
                     " Post build variant: $xPbVar_s\n" .
                     " The configured output connection cannot be established:\n" .
                     " $xModule_s.$xChannel_s to $xConn_s\n" .
                     " Skipped further processing of channel $xShortName_s.\n");
              # set status to faulty
              $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Status} = "faulty";
#              next;
            }
          }
          # add to local array
          push (@xOutput_a, {Conn => $xConn_s, FileRef => $xFileRef_s, IfxPort => $locConn_h{IfxPort}});
        }
      }
      else
      {
        # indicate that there is no output connection configured
#        push (@xOutput_s, {none => "none"});
      }

#      # check if a tag rba_Gtm_Tom_6_DtmRqrd is configured
#      if ( exists($key->{'rba_Gtm_Tom_6_DtmRqrd'}) )
#      {
#        $xDtmRqrd_s = conf_process::GetBoolean($key->{'rba_Gtm_Tom_6_DtmRqrd'}{content});
#      }
#      my $locDtmMod_s;
#      my $locDtmCh_s;
#
#      # calculate DTM index, distinguish between TOM and ATOM
#      if ($locXom_s eq "Tom")
#      {
#        $locDtmMod_s = 4 * rba_Gtm_Lib::GetNum($xModule_s) + int(rba_Gtm_Lib::GetNum($xChannel_s) / 4);
#        $locDtmCh_s  = rba_Gtm_Lib::GetNum($xChannel_s) % 4;
#      }
#      else
#      {
#        $locDtmMod_s = 4 * rba_Gtm_Lib::GetNum($xModule_s) + int(rba_Gtm_Lib::GetNum($xChannel_s) / 4) + 24;
#        $locDtmCh_s  = rba_Gtm_Lib::GetNum($xChannel_s) % 4;
#      }
#      # now check if there is actually a DTM connected to the (A)TOM
#      if (exists($ptrGtm_pch->{DTM}{Instances}{$locDtmMod_s}))
#      {
#        $idxDtmMod_s = $locDtmMod_s;
#        $idxDtmCh_s  = $locDtmCh_s;
#      }
#
#      # if a DTM is required, check if the configured (A)TOM supports this
#      # now check in look-up table if DTM is existing
#      if ( ($xDtmRqrd_s == 1) && (!(exists($ptrGtm_pch->{DTM}{Instances}{$idxDtmMod_s}))) )
#      {
#        # generate error message
#        push @{$xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}->{Error}}, (
#               " Error in $locXom_s configuration of channel $xShortName_s\n" .
#               " Post build variant: $xPbVar_s\n" .
#               " According to configuration a DTM is required but the currently \n" .
#               " selected $locXom_s ($xModule_s.$xChannel_s) does not have a DTM connected.\n");
#        # set status to faulty
#        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Status} = "faulty";
#      }

      # check if an interrupt is requested
      if ( exists($key->{'rba_Gtm_Tom_1_Irq'}) )
      {
        $xIrq_s       = $key->{'rba_Gtm_Tom_1_Irq'};
        $xIrq_h{Id}   = RmWs($key->{'rba_Gtm_Tom_1_Irq'}{rba_Gtm_Tom_IrqId}{content});
        $xIrq_h{Type} = RmWs($key->{'rba_Gtm_Tom_1_Irq'}{rba_Gtm_Tom_IrqType}{content});
      }
      # write values to hash
      {
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Module}        = $xModule_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Channel}       = $xChannel_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Ctrl}          = $xCtrl_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Cn0}           = $xCn0_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Cm0}           = $xCm0_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Sr0}           = $xSr0_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Cm1}           = $xCm1_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Sr1}           = $xSr1_s;
#        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{DtmMod}        = $idxDtmMod_s;
#        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{DtmCh}         = $idxDtmCh_s;
        @{$xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Output}}     = @xOutput_a;
#        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{DtmRqrd}       = $xDtmRqrd_s;
        %{$xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{Irq}}        = %xIrq_h;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{PbVariant}     = $xPbVar_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{PbCfg_Module}  = $xConfig_Module_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{PbCfg_FileRef} = $xConfig_FileRef_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{FileRef}       = $xFileRef_s;
        $xResult_h{Pb}{$xPbVar_s}{$locXom_s}{$xShortName_s}{ModRef}        = $xModRef_s;
      }
    }

    ###########################
    #           CMP           #
    ###########################
    # Loop over all available CMP configuration sets
    CMP_MAIN:foreach my $key (@{$outerKey_s->{'rba_Gtm_Cmp'}})
    {
      my $xShortName_s = $key->{'rba_Gtm_Cmp__KEY'}{'content'};
      my $xCmpId1_s    = $key->{'rba_Gtm_Cmp_Id1'}{'content'};
      my $xCmpId2_s    = $key->{'rba_Gtm_Cmp_Id2'}{'content'};
      my %Ids_h;
      my $idxCh1;
      my $idxCh2;
      my $idxMod1;
      my $idxMod2;
      my $idxChmin;
      $Ids_h{$xCmpId1_s} = undef;
      $Ids_h{$xCmpId2_s} = undef;
      # pre-set status to clean
      $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Status} = "clean";

      # check if $xCmpId1_s is TOM or ATOM
      for my $i ("Tom", "Atom")
      {
        # check for $xCmpId1_s
        if (exists $xResult_h{Pb}{$xPbVar_s}{$i}{$xCmpId1_s})
        {
          $Ids_h{$xCmpId1_s} = $i;
        }
        # check for $xCmpId2_s
        if (exists $xResult_h{Pb}{$xPbVar_s}{$i}{$xCmpId2_s})
        {
          $Ids_h{$xCmpId2_s} = $i;
        }
      }
      # check if timer modules are identical (if both are found)
      if ( (defined $Ids_h{$xCmpId1_s}) && (defined $Ids_h{$xCmpId2_s}) )
      {
        if ( $Ids_h{$xCmpId1_s} ne $Ids_h{$xCmpId2_s} )
        {
          # generate error message
          push @{$xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}->{Error}}, (
                 " Error in CMP configuration of channel $xShortName_s\n" .
                 " Post build variant: $xPbVar_s\n" .
                 " The given IDs are not of the same timer class (TOM or ATOM)\n" .
                 " $xCmpId1_s is $Ids_h{$xCmpId1_s}.\n".
                 " $xCmpId2_s is $Ids_h{$xCmpId2_s}.\n");
          # set status to faulty
          $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Status} = "faulty";
          # continue with next item to avoid cascading errors
          next CMP_MAIN;
        }
      }
      else
      {
        # check if both IDs are known
        foreach my $Id (keys (%Ids_h))
        {
          if (!defined $Ids_h{$Id})
          {
            # generate error message
            push @{$xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}->{Error}}, (
                   " Error in CMP configuration of channel $xShortName_s\n" .
                   " Post build variant: $xPbVar_s\n" .
                   " The given ID $Id seems not to be a TOM or ATOM short name.\n");
            # set status to faulty
            $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Status} = "faulty";
          }
        }
        # continue with next item to avoid cascading errors
        next CMP_MAIN;
      }
      $idxCh1  = rba_Gtm_Lib::GetNum($xResult_h{Pb}{$xPbVar_s}{$Ids_h{$xCmpId1_s}}{$xCmpId1_s}{Channel});
      $idxCh2  = rba_Gtm_Lib::GetNum($xResult_h{Pb}{$xPbVar_s}{$Ids_h{$xCmpId2_s}}{$xCmpId2_s}{Channel});
      $idxMod1 = rba_Gtm_Lib::GetNum($xResult_h{Pb}{$xPbVar_s}{$Ids_h{$xCmpId1_s}}{$xCmpId1_s}{Module});
      $idxMod2 = rba_Gtm_Lib::GetNum($xResult_h{Pb}{$xPbVar_s}{$Ids_h{$xCmpId2_s}}{$xCmpId2_s}{Module});
      # now check if both timers ar neighbours with correct alignment
      {
        # check differences
        if (($idxMod1 - $idxMod2) != 0)
        {
          # generate error message
          push @{$xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}->{Error}}, (
                 " Error in CMP configuration of channel $xShortName_s\n" .
                 " Post build variant: $xPbVar_s\n" .
                 " The two comparison partners are not located within the same timer module.\n");
          # set status to faulty
          $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Status} = "faulty";
          # continue with next item to avoid cascading errors
          next CMP_MAIN;
        }
        if (abs($idxCh1 - $idxCh2) > 1)
        {
          # generate error message
          push @{$xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}->{Error}}, (
                 " Error in CMP configuration of channel $xShortName_s\n" .
                 " Post build variant: $xPbVar_s\n" .
                 " The two comparison partners are not direct neighbours.\n");
          # set status to faulty
          $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Status} = "faulty";
          # continue with next item to avoid cascading errors
          next CMP_MAIN;
        }
        # check if the pair is correctly aligned
        $idxChmin = $idxCh1;
        $idxChmin = $idxCh2 if ($idxCh2 < $idxChmin);
        if ( ($idxChmin/2) != int($idxChmin/2) )
        {
          # generate error message
          push @{$xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}->{Error}}, (
                 " Error in CMP configuration of channel $xShortName_s\n" .
                 " Post build variant: $xPbVar_s\n" .
                 " The two comparison partners have wrong alignment.\n" .
                 " The lower channel index must be an even channel number.\n");
          # set status to faulty
          $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Status} = "faulty";
        }
      }
      # check if module and channel are connectable to CMP unit
      if (   ( ($Ids_h{$xCmpId1_s} eq "Tom")  && ($idxMod2 > 1)                     )
          || ( ($Ids_h{$xCmpId1_s} eq "Tom")  && (($idxMod2 == 1) && ($idxCh2 > 7)) )
          || ( ($Ids_h{$xCmpId1_s} eq "Atom") && ($idxMod1 > 2)                     )
         )
      {
        # generate error message
        push @{$xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}->{Error}}, (
               " Error in CMP configuration of channel $xShortName_s\n" .
               " Post build variant: $xPbVar_s\n" .
               " The referenced timers are located on modules which are not connectable to CMP unit.\n" .
               " Possible timers: ATOM[0,1,2].CH[0-7]\n" .
               "                  TOM[0].CH[0-15]\n" .
               "                  TOM[1].CH[0-7]\n\n" .
               " actual location: ".uc($Ids_h{$xCmpId1_s})."\[$idxMod1\].CH$idxCh1 ($xCmpId1_s) and\n" .
               "                  ".uc($Ids_h{$xCmpId2_s})."\[$idxMod2\].CH$idxCh2 ($xCmpId2_s)\n");
        # set status to faulty
        $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Status} = "faulty";
      }
      # now try to find the matching CMP channel and check if the channel is available
      my $idxCmpCh;
      if ($Ids_h{$xCmpId1_s} eq "Tom")
      {
        # $idxChmin is always even!
        $idxCmpCh = ($idxChmin/2) + ($idxMod1 * 8);
        $idxCmpCh += 12;   # TOM specific offset, TOA ranges from 12 .. 23
      }
      else
      {
        # ATOM ranges from 0 .. 11
        $idxCmpCh = ($idxChmin/2) + ($idxMod1 * 4);
      }
      # add new CMP channel
      $xRslvr_h{$xPbVar_s}{CMP}{$Ids_h{$xCmpId1_s}}{$idxCmpCh} = $xShortName_s;

      $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Id1}  = $xCmpId1_s;
      $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Id2}  = $xCmpId2_s;
      $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Type} = $Ids_h{$xCmpId1_s};
      $xResult_h{Pb}{$xPbVar_s}{Cmp}{$xShortName_s}{Idx}  = $idxCmpCh;
    }

    ###########################
    #          BRC            #
    ###########################
    # process BRC before MCS to allow ARU_BRC_READ_(.*) variables
    # process BRC after TIM to guarantee that source check is running
    # Loop over all available BRC configuration sets
    foreach my $key_s (@{$outerKey_s->{'rba_Gtm_Brc'}})
    {
      my $xShortName_s = RmWs($key_s->{'rba_Gtm_Brc__KEY'}{'content'});
      my $xSigSrc_s    = RmWs($key_s->{'rba_Gtm_Brc_1_Src'}{'content'});
      my $swtMode_s;
      my $xSrcType_s;
      my $xSrcId_s;
      # inital status 'clean'
      $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{Status} = "clean";

      # read optional tag rba_Gtm_Brc_2_Mode, default is DCM
      if ( exists($key_s->{rba_Gtm_Brc_2_Mode}) )
      {
        $swtMode_s = $key_s->{rba_Gtm_Brc_2_Mode}->{content};
      }
      else
      {
        $swtMode_s = "DCM";
      }
      $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{Mode} = $swtMode_s;

      # spilt $xSigSrc_s into Type and Id
      # $1 is an ungreedy match because it must not match further than the first '_'
      $xSigSrc_s =~ m/^(\w+?)_(.+)/;
      $xSrcType_s = $1;
      $xSrcId_s   = $2;

      # distinguish between the different ARU signal sources
      SWITCH:
      {
        # check configured DPLL source
        if ( $xSrcType_s eq "DPLL" )
        {
          # this source is always valid
          # get source ARU address
          $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{SrcAdr} = rba_Gtm_Lib::GetAruAddress("DPLL_$xSrcId_s");
          last SWITCH;
        }
        # check configured TIM source
        if ( $xSrcType_s eq "TIM" )
        {
          # check if a TIM with ID $xSrcId_s is existing in this Pb variant
          unless ( defined($xResult_h{Pb}{$xPbVar_s}{Tim}{$xSrcId_s}) )
          {
            push @{$xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}->{Error}}, (
                   "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                   "Where:       BRC channel $xShortName_s, channel source configuration\n".
                   "Description: Configured TIM channel name ($xSrcId_s) not existing.\n".
                   "Hint:        Maybe the TIM channel ($xSrcId_s) configuration has been forgotten or typo in shortname.\n");
            $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{Status} = "faulty";
          }
          # get source ARU address
          $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{SrcAdr} =
          rba_Gtm_Lib::GetAruAddress("$xResult_h{Pb}{$xPbVar_s}{Tim}{$xSrcId_s}{Module}_$xResult_h{Pb}{$xPbVar_s}{Tim}{$xSrcId_s}{Channel}");
          last SWITCH;
        }
        # ARU_ACCESS, ARU_EMPTY_ADDR, ARU_FULL_ADDR
        if ( $xSrcType_s eq "ARU" )
        {
          # this source is always valid
          # get source ARU address
          $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{SrcAdr} = rba_Gtm_Lib::GetAruAddress($xSigSrc_s);
          last SWITCH;
        }
      }
      # finally modify Addr based on BRC mode configuration: BRC_MODE = 1 for maximum throughput mode (MTM)
      $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{SrcAdr} |= 0x1000 if ($swtMode_s eq "MTM");

      # create array of destination IDs
      foreach my $key (@{$key_s->{'rba_Gtm_Brc_3_OutId'}})
      {
        my $xOutId_s = $key->{content};
        # output IDs must be unique!
        if (exists $xBrcOutIds_h{$xOutId_s})
        {
          # generate error message & set status to faulty
          push @{$xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}->{Error}}, (
                 "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                 "Where:       BRC channel $xShortName_s, Output ID : $xOutId_s\n".
                 "Description: Output ID is not uniqe. Same output ID used in BRC channel $xBrcOutIds_h{$xOutId_s}\n".
                 "Hint:        BRC output IDs must be unique.\n");
          $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{Status} = "faulty";
        }
        else
        {
          # add new output ID to %xBrcOutIds_h (with group ID for useful error messages)
          $xBrcOutIds_h{$xOutId_s} = $xShortName_s;
          push @{$xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{DestId}}, $xOutId_s;
        }
      }
      # fill input hash
      $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{SrcId}   = $xSrcId_s;
      $xResult_h{Pb}{$xPbVar_s}{Brc}{$xShortName_s}{SrcType} = $xSrcType_s;
    }

    ###########################
    #          MCS            #
    ###########################
    # Loop over all available function declarations in main hash
    foreach my $key_s (@{$outerKey_s->{'rba_Gtm_Mcs'}->{rba_Gtm_Mcs_FuncDecl}})
    {
      my $refFuncDecl_s = $key_s;
      my $xFuncName_s   = $key_s->{rba_Gtm_Mcs_FuncDecl__KEY}->{content};
      my $swtMulInst_s  = $key_s->{rba_Gtm_Mcs_1_Inst}->{content};
      my $xDataPtrReg_s = "r5";
      my $swtStack_s    = "no";
      my $xSrcFile_s    = $key_s->{rba_Gtm_Mcs_9_SrcPath}->{content};
      my $xSrcPath_s    = "undefined";
      my $xIrq_s        = "none";
      my $xMacroFile_s  = "none";
      my $xHeaderFile_s = "";
      # set status to clean at first
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Status} = "clean";
      # get optional configuration parameters
      if ( exists($key_s->{rba_Gtm_Mcs_2_BasePtr}) )
      {
        $xDataPtrReg_s = $key_s->{rba_Gtm_Mcs_2_BasePtr}->{content};
      }
      # check if rba_Gtm_Mcs_5_Stack is configured
      if ( exists($key_s->{rba_Gtm_Mcs_5_Stack}) )
      {
        $swtStack_s = $key_s->{rba_Gtm_Mcs_5_Stack}->{content};
      }
      # check if one or more variable is configured
      if ( exists($key_s->{'rba_Gtm_Mcs_3_Var'}) )
      {
        # loop through all configured variables
        foreach my $xKey1_s (@{$key_s->{'rba_Gtm_Mcs_3_Var'}})
        {
          my $xVar_s     = RmWs($xKey1_s->{content});
          my $xFileRef_s = $xKey1_s->{FileRef};
          # check if variable has a numerical init value
          if ( $xVar_s =~ m/^(.*)=((0x)?\d*)$/ )
          {
            $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Vars}{$1} = $2;
          }
          # check if variable holds an ARU address
          elsif ( $xVar_s =~ m/^(.*)=(ARU_.*)$/ )
          {
            $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Vars}{$1} = $2;
          }
#          # check if variable is an array, treat it seperately
#          if ( $xVar_s =~ m/^(.*)\[(\d+)\]/ )
#          {
#            for (my $cntArr_s = 0; $cntArr_s < $2; $cntArr_s++)
#            {
#              # remove [..]
#              $xVar_s =~ s/^(.*)\[(\d+)\]/$1/;
#              $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Vars}{$xVar_s.$cntArr_s} = 0;
#            }
#          }
          else
          {
            # add to variable hash, init with zero (is overwritten if variable is initialised)
            $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Vars}{$xVar_s} = 0;
          }
        }
      }
      # check if one or more channel specific array is configured (function->rba_Gtm_Mcs_8_ChArray)
      if ( exists($key_s->{'rba_Gtm_Mcs_8_ChArray'}) )
      {
        # loop through all configured variables
        foreach my $xKey1_s (@{$key_s->{'rba_Gtm_Mcs_8_ChArray'}})
        {
          my $xArr_s = RmWs($xKey1_s->{content});
          # add to variable hash, add default size as value
          $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Arrs}{$xArr_s} = 1;
          # as each of these arrays also needs a variable containing its size, directly create it
          $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Vars}{"${xArr_s}_Size"} = 1;
          $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Vars}{"${xArr_s}_Adr"}  = 0;
        }
      }
      # check if one or more global variable is configured
      if ( exists($key_s->{'rba_Gtm_Mcs_4_VarGlob'}) )
      {
        # loop through all configured variables
        foreach my $xKey1_s (@{$key_s->{'rba_Gtm_Mcs_4_VarGlob'}})
        {
          my $xVar_s     = RmWs($xKey1_s->{content});
          my $xVarName_s;
          my $xValue_s;
          # exteract variable name ($1 left side) and optional init value ($2 right side)
          $xVar_s     =~ m/^([^=]+)=?(.*)$/;
          $xVarName_s = $1;
          $xValue_s   = $2;
          $xValue_s   = 0 if ( $xValue_s eq "" );
          $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{GlobVars}{$xVarName_s} = $xValue_s;
        }
      }
      else
      {
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{GlobVars} = ();
      }
      # check rba_Gtm_Mcs_6_Irq parameter
      if ( exists($key_s->{rba_Gtm_Mcs_6_Irq}) )
      {
        $xIrq_s = RmWs($key_s->{rba_Gtm_Mcs_6_Irq}->{content});
      }
      # check rba_Gtm_Mcs_7_Macros parameter
      if ( exists($key_s->{rba_Gtm_Mcs_7_Macros}) )
      {
        $xMacroFile_s = RmWs($key_s->{rba_Gtm_Mcs_7_Macros}->{content});
        # now check if file is in file-list
        foreach my $McsFilePath_s (@McsSrcFilePath_a)
        {
          if ($McsFilePath_s =~ m/.+(?:\\|\/)$xMacroFile_s/)
          {
            $xSrcPath_s = $McsFilePath_s;
            last;
          }
        }
      }
      # check for errors (configured file not found in provided list)
      if ($xMacroFile_s ne "none")
      {
        if ($xSrcPath_s eq "undefined")
        {
          # generate error message & set status to faulty
          push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}->{Error}}, (
                 "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                 "location: MCS function $xFuncName_s configuration\n".
                 "Could not find specified macro include file: $xMacroFile_s\n" .
                 "Possible reasons:\n" .
                 "- typo in function configuration, tag rba_Gtm_Mcs_7_Macros\n" .
                 "- macro file does not comply to naming convention: <*_Mcs.h>\n" .
                 " Hint: Only configure the source file name without full path!\n");
          $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Status} = "faulty";
        }
        else
        {
          my $temp_s = "";
          # modify the file contents to include them in the final *.mcs file
          $xHeaderFile_s = conf_process::GetFileContent("rba_Gtm", $xSrcPath_s);
          # remove C-style comments (simple way)
          $xHeaderFile_s =~ s/\/\*.*?\*\///gs;
          # remove C++ style comments
          $xHeaderFile_s =~ s/\/\/.*?$//gm;
          # remove include protection
          $xHeaderFile_s =~ s/#ifndef\s+(\w+)//;
          $xHeaderFile_s =~ s/#define\s+$1//o;
          $xHeaderFile_s =~ s/#endif//;
          # finally replace #define by .define
          $xHeaderFile_s =~ s/#\s*define/.define/gm;
          # compress empty lines
          # get file contents as array for better looping
          my @xHeaderFile_a = split("\n", $xHeaderFile_s);
          for my $line_s (@xHeaderFile_a)
          {
            $temp_s .= $line_s."\n" if ($line_s ne "");
          }
          $xHeaderFile_s = $temp_s;
        }
      }
      # re-set $xSrcPath_s to 'undefined'
      $xSrcPath_s = "undefined";
      # check parameter rba_Gtm_Mcs_9_SrcPath
      # extract file name from probably given file path: extract all letters after the last '/' or '\'
      $xSrcFile_s =~ s/(?:.+(?:\\|\/))?(\w+)\.mcs/$1/;
      # try to find the matching file path in the source file array
      foreach my $McsFilePath_s (@McsSrcFilePath_a)
      {
        if ($McsFilePath_s =~ m/.+(?:\\|\/)$xSrcFile_s\.mcs/)
        {
          $xSrcPath_s = $McsFilePath_s;
          last;
        }
      }
      # check for errors (configured file not found in provided list)
      if ($xSrcPath_s eq "undefined")
      {
        # generate error message & set status to faulty
        push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}->{Error}}, (
               "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
               "location: MCS function $xFuncName_s configuration\n".
               "Could not find specified mcs source file: $xSrcFile_s\n" .
               "Possible reasons:\n" .
               "- typo in function configuration\n" .
               "- source file is not known to BCT\n" .
               " Hint: It is sufficient to configure the source file name without full path!\n");
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Status} = "faulty";
      }
      # fill input hash
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{MulInst}    = $swtMulInst_s;
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{DataPtrReg} = $xDataPtrReg_s;
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{SrcPath}    = $xSrcPath_s;
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Stack}      = $swtStack_s;
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{cntInst}    = 0;
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{Irq}        = $xIrq_s;
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{MacroFile}  = $xMacroFile_s;
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFuncName_s}{MFContent}  = $xHeaderFile_s;
    } # end rba_Gtm_Mcs_FuncDecl loop

    # Loop over all available channel requests
    foreach my $key_s (@{$outerKey_s->{'rba_Gtm_Mcs'}->{rba_Gtm_Mcs_ChanReq}})
    {
      #my @xVars_s       = ();
      my $xChanName_s   = $key_s->{rba_Gtm_Mcs_ChanReq__KEY}->{content};
      my $xModule_s     = rba_Gtm_Lib::GetNum($key_s->{rba_Gtm_Mcs_1_Module}->{content});    # number only
      my $xChannel_s    = rba_Gtm_Lib::GetNum($key_s->{rba_Gtm_Mcs_2_Channel}->{content});   # number only
      my $xFunction_s   = $key_s->{rba_Gtm_Mcs_3_Function}->{content};

      # set status to clean at first
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "clean";

      # check for valid module number (channel is limited to CH7 by drop-down selection)
      if ( $xModule_s >= $ptrGtm_pch->{MCS}{Modules} )
      {
        push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Error}}, (
               "Error in MCS configuration (PbVar $xPbVar_s):\n" .
               "Channel number must not exceed " . ($ptrGtm_pch->{MCS}{Channels}-1) .
               " because $ptrCpuType_pch->{Type} only contains $ptrGtm_pch->{MCS}{Modules} MCS modules.\n" .
               "Channel configuration: <$xChanName_s> configured on " . $xModule_s . "_" . $xChannel_s . "\n");
        # set status
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
      }

      # check if a function with the configured function nama is configured
      unless ( defined($xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}) )
      {
        # generate error message & set status to faulty
        push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
               "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
               "Where:       MCS channel $xChanName_s\n".
               "Description: Referenced Function <$xFunction_s> is unknown.\n".
               "Hint:        Possible typo in channel request or missing funcion declaration.\n");
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
      }
      # check if source path is given
      if ( $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{SrcPath} eq "undefined" )
      {
        # generate error message & set status to faulty
        push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
               "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
               "Where:       MCS channel $xChanName_s\n".
               "Description: Referenced Function <$xFunction_s> source file not found.\n".
               "             check tag rba_Gtm_Mcs_9_SrcPath in rba_Gtm_Mcs_FuncDecl of <$xFunction_s>.\n");
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
      }
      # check if all required tags are present
      if (    ($xModule_s   eq "")
           || ($xChannel_s  eq "")
           || ($xFunction_s eq "")
         )
      {
        # generate error message & set status to faulty
        push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
               "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
               "location: MCS channel $xChanName_s configuration\n".
               "At least one of the mandatory tags of channel request $xChanName_s is empty:\n" .
               " rba_Gtm_Mcs_1_Module:   $xModule_s\n" .
               " rba_Gtm_Mcs_2_Channel:  $xChannel_s\n" .
               " rba_Gtm_Mcs_3_Function: $xFunction_s\n" .
               " Hint: blank space after colon means tag is not configured!\n");
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
#        next;
      }
      # check if MCS channel is already configured
      unless ( exists ($xChanCheck_h{$xModule_s}{$xChannel_s}) )
      {
        # enter channel info to hash
        $xChanCheck_h{$xModule_s}{$xChannel_s} = $xChanName_s;
      }
      else
      {
        # mark channel as faulty
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
        push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Error}}, (
               " Error in MCS channel configuration (PbVar: $xPbVar_s).\n" .
               " The configured MCS module / channel of MCS channel $xChanName_s (MCS$xModule_s.$xChannel_s)\n" .
               " is already occupied by: $xChanCheck_h{$xModule_s}{$xChannel_s}\n"
              );
      }

      # raise instance counter of referenced function
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{cntInst}++;
      # then check if function supports multiple instances
      if (  ( $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{MulInst} eq "no" )
         && ( $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{cntInst} > 1 ) )
      {
        # generate error message & set status to faulty
        push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
               "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
               "Where:       MCS channel $xChanName_s\n".
               "Description: Referenced Function <$xFunction_s> does not support multiple instances\n".
               "             but there are more than one channel requests for it.\n".
               "Hint:        Possible typo in channel request 'Funcion Name'.\n");
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
      }

      # copy function variables into channel hash (use dclone for deep copy)
      %{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Vars}} =
                                              %{ dclone(\%{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{Vars}}) };
      # if the function requires channel specific arrays copy them into channel
      # the actual size will be configured in the channel tag rba_Gtm_Mcs_6_ChArray
      if (exists($xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{Arrs}))
      {
        %{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Arrs}} =
                                              %{ dclone(\%{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{Arrs}}) };
      }

      # get (optional) function variables
      # check if one or more variable is configured
      if ( exists($key_s->{'rba_Gtm_Mcs_4_VarDef'}) )
      {
        # loop through all configured variables
        foreach my $xKey1_s (@{$key_s->{'rba_Gtm_Mcs_4_VarDef'}})
        {
          my $xVar_s     = RmWs($xKey1_s->{content});
          my $xVarName_s;
          my $xVarCont_s;
          my $xFileRef_s = $xKey1_s->{FileRef};
          # add to local array
          #push (@xVars_s, $xVar_s);
          # exteract variable name and init value
          $xVar_s     =~ m/^(.+)=(.+)$/;
          $xVarName_s = $1;
          $xVarCont_s = $2;
          # check for valid contents
          # check if variable is existing in function declaration
          unless (defined($xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{Vars}{$xVarName_s}))
          {
            # generate error message & set status to faulty
            push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
                   "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                   "Where:       MCS channel $xChanName_s, Varible: $xVarName_s\n".
                   "Description: Variable $xVarName_s is not defined in function declaration.\n".
                   "Hint:        Possible typo in channel request or missing declaration.\n");
            $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
          }
          # check if TIM channel is configured
          if ( $xVarCont_s =~ m/^ARU_TIM_READ_(.*)/ )
          {
            # search for TIM channel name in main hash
            unless ( defined($xResult_h{Pb}{$xPbVar_s}{Tim}{$1}) )
            {
              # generate error message & set status to faulty
              push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
                     "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                     "Where:       MCS channel $xChanName_s, Varible: $xVarName_s\n".
                     "Description: Configured TIM channel read address name ($1) not existing.\n".
                     "Hint:        Maybe the TIM channel ($1) configuration has been forgotten or typo in shortname.\n");
              $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
            }
          }
          # check if source is a BRC output channel
          elsif ( $xVarCont_s =~ m/^ARU_BRC_READ_(.*)/ )
          {
            my $BrcOut_s = $1;
#            my $Brc_s    = $xBrcOutLut_h{$BrcOut_s};
            # search for BRC channel name in main hash
            # check OUT name (is stored in an array, thus grep is used)
            unless  (defined($xBrcOutIds_h{$BrcOut_s}))
            {
                # generate error message & set status to faulty
                push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
                       "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                       "Where:       MCS channel $xChanName_s, Varible: $xVarName_s\n".
                       "Description: Configured BRC out channel ($BrcOut_s) not existing.\n".
                       "Hint:        Maybe the BRC channel configuration has been forgotten or a typo.\n");
                $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
            }
          }
          elsif ( $xVarCont_s =~ m/^ARU_ATOM_(READ|WRITE)_(.*)/ )
          {
            # search for ATOM channel name in main hash
            unless ( defined($xResult_h{Pb}{$xPbVar_s}{Atom}{$2}) )
            {
              # generate error message & set status to faulty
              push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
                      "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                      "Where:       MCS channel $xChanName_s, Varible: $xVarName_s\n".
                      "Description: Configured ".lc($1)." address ATOM channel name ($2) not existing.\n".
                      "Hint:        Maybe the ATOM channel ($1) configuration has been forgotten or typo in shortname.\n");
              $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
            }
          }
          # anything else besids numbers is an error
          elsif ( $xVarCont_s !~ m/^(0x)?([0-9a-fA-F]+)$/ )
          {
            # generate error message & set status to faulty
            push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
                   "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                   "Where:       MCS channel $xChanName_s, Varible: $xVarName_s\n".
                   "Description: Variable $xVarName_s has invalid contents: $xVarCont_s.\n".
                   "Hint:        Besids numbers only symbolic ARU addresses are allowed as variable contents.\n");
            $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
          }
          else
          {
            # numbers are ok
          }

          # TODO: check if variable is already present / is configured in func.decl.
          $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Vars}{$xVarName_s} = $xVarCont_s;
          #push (@xVars_s, {Var => $xVar_s, FileRef => $xFileRef_s});
        }
      }
      # check if a channel specific array is configured (channel -> rba_Gtm_Mcs_6_ChArray)
      if ( exists($key_s->{'rba_Gtm_Mcs_6_ChArray'}) )
      {
        # loop through all configured variables
        foreach my $xKey1_s (@{$key_s->{'rba_Gtm_Mcs_6_ChArray'}})
        {
          my $xVar_s     = RmWs($xKey1_s->{content});
          my $xArrName_s;
          my $xArrSize_s;
          # exteract array name and array size
          $xVar_s     =~ m/^(.+)\[(\d+)\].*$/;
          $xArrName_s = $1;
          $xArrSize_s = $2;

          # check if array is configured in the function declaration
          unless (exists($xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Arrs}{$xArrName_s}))
          {
            # generate error message & set status to faulty
            push @{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}->{Error}}, (
                   "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                   "Where:       MCS channel $xChanName_s, channel specific array: $xArrName_s\n".
                   "Description: No array configuration found in function declaration.\n".
                   "Hint:        A channel specific array needs an appropriate configuration in the function declaration.\n");
            $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Status} = "faulty";
          }
          # enter to result hash
          $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Arrs}{$xArrName_s} = $xArrSize_s;
        }
      }

      # go through all channel specific arrays and fill the two special variables
      # this is done here (seperately) in case an array has no channel request configuration (and therefore defaults to size '1')
      foreach my $xArrName_s (keys %{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Arrs}})
      {
        my $xArrSize_s = $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Arrs}{$xArrName_s};
        # also fill size variable specially created for this array
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Vars}{"${xArrName_s}_Size"} = $xArrSize_s;
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Vars}{"${xArrName_s}_Adr"}  = "${xChanName_s}_${xArrName_s}_Start";
      }

      # add a stack variable if referenced function requires stack
      if ( $xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s}{Stack} eq "yes" )
      {
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Vars}{"xStack_ch${xChannel_s}_\[8\]"} = 0;
      }

      # build up out hash
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Module}   = $xModule_s;
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Channel}  = $xChannel_s;
      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Function} = $xFunction_s;
#      $xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{FuncRef}  = \$xResult_h{Pb}{$xPbVar_s}{Mcs}{Func}{$xFunction_s};
      #@{$xResult_h{Pb}{$xPbVar_s}{Mcs}{Chan}{$xChanName_s}{Vars}}  = @xVars_s;
    }

    # check if a module shall be switched to accelerated scheduling
    for my $i (0 .. ($ptrGtm_pch->{MCS}{Modules}-1))
    {
      if (exists ($outerKey_s->{'rba_Gtm_Mcs'}->{rba_Gtm_Mcs_ModuleSettings}->{"rba_Gtm_Mcs_${i}_SchedMcs$i"}))
      {
        # get contents
        my $Mode_s = $outerKey_s->{'rba_Gtm_Mcs'}->{rba_Gtm_Mcs_ModuleSettings}->{"rba_Gtm_Mcs_${i}_SchedMcs$i"}->{content};
        # add to main hash
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Module}{"MCS$i"}{Scheduling} = $Mode_s;
      }
      else
      {
        # add RoudRobin as default value
        $xResult_h{Pb}{$xPbVar_s}{Mcs}{Module}{"MCS$i"}{Scheduling} = "RoundRobin";
      }
    }

    ###########################
    #          FIFO           #
    ###########################
    {
      # used to check required RAM size in each module
      my %numRamSize_h;
      # init RAM size to zero for each module
      for my $i (0 .. ($ptrGtm_pch->{FIFO}{Modules}-1))
      {
          $numRamSize_h{"FIFO$i"} = 0;
      }
      # Loop over all available FIFO configuration sets
      foreach my $key_s (@{$outerKey_s->{'rba_Gtm_Fifo'}})
      {
        my $idFifo_s   = $key_s->{'rba_Gtm_Fifo__KEY'}{'content'};
        my $xModule_s  = $key_s->{'rba_Gtm_Fifo_1_Module'}{'content'};
        my $xChannel_s = $key_s->{'rba_Gtm_Fifo_2_Channel'}{'content'};
        my $numSize_s  = $key_s->{'rba_Gtm_Fifo_3_Size'}{'content'};
        my $idIrq_s    = "none";
        my $adrAru_s   = 0x1FE;
        my $AruDir_s   = "READ";
        my $AruConn_s  = "none";
        my $RwTargetType = "none";
        # inital status 'clean'
        $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Status} = "clean";
        $numRamSize_h{$xModule_s} += $numSize_s;

        # check rba_Gtm_Fifo_1_Module
        $xModule_s =~ m/FIFO(\d)/;
        if ($1 >= $ptrGtm_pch->{FIFO}{Modules})
        {
          # generate error message & set status to faulty
          push @{$xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}->{Error}}, (
                 "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                 "Where:       FIFO channel $idFifo_s, configuration tag rba_Gtm_Fifo_1_Module\n".
                 "Description: Configured FIFO channels module is invalid for $ptrGtm_pch->{CpuType}{Type}.\n".
                 "             Maximum FIFO module number is ".($ptrGtm_pch->{FIFO}{Modules}-1)."\n");
          $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Status} = "faulty";
        }

        # check for double defined FIFO channels
        unless (exists ($xRslvr_h{$xPbVar_s}{Fifo}{$xModule_s}{$xChannel_s}))
        {
          # if not, create entry
          $xRslvr_h{$xPbVar_s}{Fifo}{$xModule_s}{$xChannel_s} = $idFifo_s;
        }
        else
        {
          # if yes, generate error message
          push @{$xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}->{Error}}, (
                 " rba_Gtm: Error in FIFO configuration (PbVar $xPbVar_s):\n" .
                 " The configured channel number ($xModule_s / $xChannel_s) of $idFifo_s\n" .
                 " is already occupied by $xRslvr_h{$xPbVar_s}{Fifo}{$xModule_s}{$xChannel_s}\n");
          # set status to faulty
          $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Status} = "faulty";
        }

        # read optional tag rba_Gtm_Fifo_4_AruConn
        if ( exists($key_s->{rba_Gtm_Fifo_4_AruConn}) )
        {
          # get tag content
          $AruConn_s = $key_s->{rba_Gtm_Fifo_4_AruConn}->{content};

          # check if TIM channel is configured
          if ( $AruConn_s =~ m/^ARU_TIM_READ_(.*)/ )
          {
            my $idTim_s = $1;
            $RwTargetType = "Tim";
            # search for TIM channel name in main hash
            if ( defined($xResult_h{Pb}{$xPbVar_s}{Tim}{$idTim_s}) )
            {
              my $TimMod = $xResult_h{Pb}{$xPbVar_s}{Tim}{$idTim_s}{Module};
              my $TimCh  = $xResult_h{Pb}{$xPbVar_s}{Tim}{$idTim_s}{Channel};
              # in case TIM_READ the contents must be the TIM channel's ARU address
              $adrAru_s  = rba_Gtm_Lib::GetAruAddress("${TimMod}_$TimCh");
            }
            else
            {
              # generate error message & set status to faulty
              push @{$xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}->{Error}}, (
                     "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                     "Where:       FIFO channel $idFifo_s, configuration tag rba_Gtm_Fifo_4_AruConn\n".
                     "Description: Configured TIM channel read address name ($idTim_s) not existing.\n".
                     "Hint:        Maybe the TIM channel ($idTim_s) configuration has been forgotten or typo in shortname.\n");
              $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Status} = "faulty";
            }
          }
          elsif ( $AruConn_s =~ m/^ARU_ATOM_(READ|WRITE)_(.*)/ )
          {
            $AruDir_s    = $1;
            my $idAtom_s = $2;
            $RwTargetType = "Atom";
            # search for ATOM channel name in main hash
            if ( defined($xResult_h{Pb}{$xPbVar_s}{Atom}{$idAtom_s}) )
            {
              my $AtomMod = $xResult_h{Pb}{$xPbVar_s}{Atom}{$idAtom_s}{Module};
              my $AtomCh  = $xResult_h{Pb}{$xPbVar_s}{Atom}{$idAtom_s}{Channel};
              # distinguish between READ and WRITE
              if ($AruDir_s eq "READ")
              {
                # in case ATOM_READ the contents must be the ATOM channel's ARU address
                $adrAru_s = rba_Gtm_Lib::GetAruAddress("${AtomMod}_$AtomCh");
              }
              else
              {
                # in case of ATOM_WRITE the contents must be the FIFO channel's own ARU address
                $adrAru_s = rba_Gtm_Lib::GetAruAddress("${xModule_s}_$xChannel_s");
              }
            }
            else
            {
              # generate error message & set status to faulty
              push @{$xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}->{Error}}, (
                     "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                     "Where:       FIFO channel $idFifo_s, configuration tag rba_Gtm_Fifo_4_AruConn\n".
                     "Description: Configured ATOM channel read/write address name ($idAtom_s) not existing.\n".
                     "Hint:        Maybe the ATOM channel ($idAtom_s) configuration has been forgotten or typo in shortname.\n");
              $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Status} = "faulty";
            }
          }
          else
          {
            # this tag has unknown content
            push @{$xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}->{Error}}, (
                   "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                   "Where:       FIFO channel $idFifo_s, configuration tag rba_Gtm_Fifo_4_AruConn\n".
                   "Description: The tag contains an invalid/unknown string.\n".
                   "Hint:        Valid content is ARU_ATOM_READ_<idAtom> or ARU_TIM_READ_<idTim>.\n");
            $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Status} = "faulty";
          }
        }

        # read optional tag rba_Gtm_Fifo_3_Isr, default is DCM
        if ( exists($key_s->{rba_Gtm_Fifo_5_Isr}) )
        {
          $idIrq_s = $key_s->{rba_Gtm_Fifo_5_Isr}->{content};
        }

        # check size of a single FIFO channel
        # hint: this error is overruled by the total required RAM check (below)
        #       thus it will never show up as error message.
        if ($numSize_s > $ptrGtm_pch->{FIFO}{Mem})
        {
          # generate error message & set status to faulty
          push @{$xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}->{Error}}, (
                 "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                 "Where:       FIFO channel $idFifo_s\n".
                 "Description: FIFO size must not be larger than 1024 entries.\n".
                 "             Configured size of this channel is $numSize_s.\n");
          $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Status} = "faulty";
        }
        # fill input hash
        $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Module}  = $xModule_s;
        $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Channel} = $xChannel_s;
        $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Size}    = $numSize_s;
        $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{AruConn} = $AruConn_s;
        $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{AruAdr}  = $adrAru_s;
        $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{AruDir}  = $AruDir_s;
        $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{Irq}     = $idIrq_s;
        $xResult_h{Pb}{$xPbVar_s}{Fifo}{$idFifo_s}{RwTargetType} = $RwTargetType;
      }
      # check total required RAM size in each module
      for my $i (0 .. ($ptrGtm_pch->{FIFO}{Modules}-1))
      {
        if ( $numRamSize_h{"FIFO$i"} > ($ptrGtm_pch->{FIFO}{Mem}) )
        {
          conf_process::Exit("ERROR in component rba_Gtm, post build variant $xPbVar_s:\n".
                             "The configured FIFO channels in module FIFO$i require too much RAM.\n".
                             "There is a maximum of $ptrGtm_pch->{FIFO}{Mem} RAM words available per FIFO instance\n".
                             "The currently required RAM is $numRamSize_h{\"FIFO$i\"} words");
        }
      }
    }

    ###########################
    #           SPE           #
    ###########################
    {
      # Loop over all available SPE configuration sets
      foreach my $key_s (@{$outerKey_s->{'rba_Gtm_Spe'}})
      {
        my $idSpe_s    = $key_s->{'rba_Gtm_Spe__KEY'}{'content'};
        my $xModule_s  = $key_s->{'rba_Gtm_Spe_1_Module'}{'content'};
        my $regCtrl_s  = $key_s->{'rba_Gtm_Spe_2_Ctrl'}{'content'};
        my $idTimInp_s = "none";
        # inital status 'clean'
        $xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}{Status} = "clean";

        # check rba_Gtm_Spe_1_Module
        $xModule_s =~ m/SPE(\d)/;
        if ($1 >= $ptrGtm_pch->{SPE}{Modules})
        {
          # generate error message & set status to faulty
          push @{$xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}->{Error}}, (
                 "ERROR in component rba_Gtm (Pb variant: $xPbVar_s):\n".
                 "Where:       SPE channel $idSpe_s, configuration tag rba_Gtm_Spe_1_Module\n".
                 "Description: Configured SPE module number is invalid for $ptrGtm_pch->{CpuType}{Type}.\n".
                 "             Maximum SPE module number is ".($ptrGtm_pch->{SPE}{Modules}-1)."\n");
          $xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}{Status} = "faulty";
        }

        # check for double defined SPE channels
        unless (exists ($xRslvr_h{$xPbVar_s}{Spe}{$xModule_s}))
        {
          # if not, create entry
          $xRslvr_h{$xPbVar_s}{Spe}{$xModule_s} = $idSpe_s;
        }
        else
        {
          # if yes, generate error message
          push @{$xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}->{Error}}, (
                 " rba_Gtm: Error in SPE configuration (PbVar $xPbVar_s):\n" .
                 " The configured module number ($xModule_s) of $idSpe_s\n" .
                 " is already occupied by $xRslvr_h{$xPbVar_s}{Spe}{$xModule_s}\n");
          # set status to faulty
          $xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}{Status} = "faulty";
        }

        # check configuration tag rba_Gtm_Spe_3_TimInput
        if (exists ($key_s->{'rba_Gtm_Spe_3_TimInput'}{'content'}))
        {
          $idTimInp_s = $key_s->{'rba_Gtm_Spe_3_TimInput'}{'content'};
          # tag content must be a valid TIM short name, cross-check this in main hash
          if ( !(exists($xResult_h{Pb}{$xPbVar_s}{Tim}{$idTimInp_s})) )
          {
            # if no, generate error message
            push @{$xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}->{Error}}, (
                   " rba_Gtm: Error in SPE configuration (PbVar $xPbVar_s):\n" .
                   " The referenced TIM ($idTimInp_s) does not \n" .
                   " exist in the current Pb variant\n");
            # set status to faulty
            $xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}{Status} = "faulty";
          }
          else
          {
            # get TIM module and channel number and check if it can be connected to the current SPE module
            my %SpeInp_h = (
                             SPE0 => { 'TIM0' => { 'CH0' => 0, 'CH1' => 0, 'CH2' => 0 },
                                       'TIM1' => { 'CH0' => 1, 'CH1' => 1, 'CH2' => 1 } },
                             SPE1 => { 'TIM0' => { 'CH3' => 0, 'CH4' => 0, 'CH5' => 0 },
                                       'TIM1' => { 'CH3' => 1, 'CH4' => 1, 'CH5' => 1 } },
                             SPE2 => { 'TIM2' => { 'CH0' => 0, 'CH1' => 0, 'CH2' => 0 } },
                             SPE3 => { 'TIM2' => { 'CH3' => 0, 'CH4' => 0, 'CH5' => 0 } },
                           );
            my $idxTimMod_s = $xResult_h{Pb}{$xPbVar_s}{Tim}{$idTimInp_s}{Module};
            my $idxTimCh_s  = $xResult_h{Pb}{$xPbVar_s}{Tim}{$idTimInp_s}{Channel};

            # try to resolve TIM_SEL
            if ( !(exists($SpeInp_h{$xModule_s}{$idxTimMod_s}{$idxTimCh_s})) )
            {
              # if no, generate error message
              push @{$xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}->{Error}}, (
                     " rba_Gtm: Error in SPE configuration (PbVar $xPbVar_s):\n" .
                     " The referenced ${idxTimMod_s}_$idxTimCh_s ($idTimInp_s) cannot be connected to \n" .
                     " configured SPE module $xModule_s.\n");
              # set status to faulty
              $xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}{Status} = "faulty";
            }
            # adjust TIM_SEL bitfield in CTRL register
            $regCtrl_s &= ~0x00000040;
            $regCtrl_s |= $SpeInp_h{$xModule_s}{$idxTimMod_s}{$idxTimCh_s} << 6;
          }
        }
        # fill input/main hash
        $xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}{Module}   = $xModule_s;
        $xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}{Ctrl}     = $regCtrl_s;
        $xResult_h{Pb}{$xPbVar_s}{Spe}{$idSpe_s}{IdTimInp} = $idTimInp_s;
      }
    }

    # finally, create an empty entry if no FIFO, BRC, TIM, TOM or ATOM is configured
    if ( !exists($xResult_h{Pb}{$xPbVar_s}{Brc}) )
    {
      %{$xResult_h{Pb}{$xPbVar_s}{Brc}} = ();
    }
    if ( !exists($xResult_h{Pb}{$xPbVar_s}{Tim}) )
    {
      %{$xResult_h{Pb}{$xPbVar_s}{Tim}} = ();
    }
    if ( !exists($xResult_h{Pb}{$xPbVar_s}{Tom}) )
    {
      %{$xResult_h{Pb}{$xPbVar_s}{Tom}} = ();
    }
    if ( !exists($xResult_h{Pb}{$xPbVar_s}{Atom}) )
    {
      %{$xResult_h{Pb}{$xPbVar_s}{Atom}} = ();
    }
    if ( !exists($xResult_h{Pb}{$xPbVar_s}{Fifo}) )
    {
      %{$xResult_h{Pb}{$xPbVar_s}{Fifo}} = ();
    }
  }

    # generate MCS report file
  conf_process::GenerateFile($path_Reports_s."rba_Gtm_Rslvr.txt",
                             "\%xRslvr_h:".Dumper( \%xRslvr_h )
                            );

  return %xResult_h;
}

#---------------------------------------------------------------------------------------------------
# SubstitutePlaceholders: Replaces placeholders in a text string with given text strings.
#
# Parameters:
# $_[0]: Text containing placeholders to be raplaced
# $_[1]: Hash containing placeholder string as key and replacemant string as value.
#---------------------------------------------------------------------------------------------------
sub SubstitutePlaceholders ($\%)
{
  my $xText_s         = $_[0];
  my $xReplacemant_ph = $_[1];

  # replace placeholders by configuration values passed via $_[1]
  foreach my $xPlaceholder_s (keys %{$xReplacemant_ph})
  {
    $xText_s =~ s/<\/$xPlaceholder_s\/>/${$xReplacemant_ph->{$xPlaceholder_s}}/;
  }
  return $xText_s;
}


sub CalcEclkValues
{
  my $frqInput_s   = $_[0];
  my $frqOutput_s  = $_[1];
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];
  my $den          = 0;
  my $num          = 0;
  my $interim      = $frqInput_s;
  my $xDev_s       = 0;
  my %best_h;

  $best_h{NUM} = 1;
  $best_h{DEN} = 1;
  $best_h{Dev} = 1000000;

  # check frequency
  if ( $frqOutput_s > $frqInput_s )
   {
    conf_process::Exit("ERROR in component rba_Gtm:\n".
                       "Class:       Internal\n".
                       "Location:    $nameAction_s\n".
                       "Description: Output frequency ($frqOutput_s) larger than input frequency ($frqInput_s)\n".
                       "Hint:        Check setting of ECLK fractional divider configuration\n");
  }
  # brute force NUM & DEN, keep DEN at '1' for fast processing
  while ( ($interim != $frqOutput_s) && ($den < MAXUINT24) )
  {
    $den++;
    $num = 0;
    while ( ($interim != $frqOutput_s) && ($num < MAXUINT24) )
    {
      $num++;
      # calculate interim output value
      $interim = ($frqInput_s * $den) / ( 2 * $num);
      # check for best values
      $xDev_s = abs($frqOutput_s - $interim);
      if ( $xDev_s  < $best_h{Dev} )
      {
        $best_h{NUM} = $num;
        $best_h{DEN} = $den;
        $best_h{Dev} = $xDev_s
      }
      # for even faster processing break inner loop as soon as
      #  $interim gets smaller than $frqOutput_s
      last if ($interim < $frqOutput_s);
    }
  }
  # return best result
  return ($best_h{NUM}, $best_h{DEN}, $best_h{Dev});
}


#---------------------------------------------------------------------------------------------------
# CalcFdrSettings: Calculates NOM and DEN register settings of a GTM ECLK fractional divider.
#
# Parameters:
# $_[0]: Input frequency in Hz
# $_[1]: Output frequency in Hz
#
# Input frequency must always be larger or equal to output frequency!
#
# return: List containing NUM and DEN value
#---------------------------------------------------------------------------------------------------
sub CalcFdrSettings
{
  my $frqInput_s   = $_[0];
  my $frqOutput_s  = $_[1];
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];
  my $top          = 1;
  my $bot          = 1;
  my $interim      = 1;
  my $float        = $frqOutput_s / $frqInput_s;
  my $xDev_s       = 0;
  my %best_h;

  $best_h{NUM} = 1;
  $best_h{DEN} = 1;
  $best_h{Dev} = 1000000;

  # check frequency
  if ( $frqOutput_s > $frqInput_s )
   {
    conf_process::Exit("ERROR in component rba_Gtm:\n".
                       "Class:       Internal\n".
                       "Location:    $nameAction_s\n".
                       "Description: Output frequency ($frqOutput_s) larger than input frequency ($frqInput_s)\n".
                       "Hint:        Check setting of a fractional divider configuration\n");
  }
  # determine NUM & DEN values based in output and input frequency
  # do an approximation starting with NUM = 1 and DEN = 1
  while ($interim != $float)
  {
    if ($interim < $float)
    {
      $top += 1;
    }
    else
    {
      $bot += 1;
      $top = int($float * $bot);
    }
    $interim = $top / $bot;
    $xDev_s = abs($float - $interim);
    # check for best values
    if ( $xDev_s  < $best_h{Dev} )
    {
      $best_h{NUM} = $top;
      $best_h{DEN} = $bot;
      $best_h{Dev} = $xDev_s
    }
    # check if any of the two gets larger than MAXUINT24
    if ( ($top > MAXUINT24) || ($bot > MAXUINT24) )
    {
      # return best values so far
      $top    = $best_h{NUM};
      $bot    = $best_h{DEN};
      $xDev_s = $best_h{Dev};
      last;
    }
  }
  # exchange DEN and NUM because calculation is done with frequency whereas
  #  demanded values are based on times
  #       DEN,  NUM,  Deviation
  return ($top, $bot, $xDev_s);
}

#---------------------------------------------------------------------------------------------------
# ConvertFreqToHz: Converts a given frequency value (with optional unit) into
#                  normalised fequency in [Hz].
# List of valid units: Hz, kHz, MHz
#
# Parameters:
# $_[0]: Input frequency in Hz, accepts dot or comma.
#
# Input frequency without unit is treated as Hz!
#
# return: frequency in [Hz] as plain number without unit.
#---------------------------------------------------------------------------------------------------
sub ConvertFreqToHz ($)
{
  my $frqInput_s  = lc($_[0]);
  my $frqReturn_s = undef;

  $frqInput_s =~ s/\s//g;           # remove disturbing whitespaces
  $frqInput_s =~ s/,/\./g;          # replace comma by a dot
  # check if theres no unit, if not add a 'hz'
  if ( $frqInput_s =~ m/^(\d+\.?\d*)$/ )
  {
    $frqInput_s = $1."hz";
  }
  # match numbers and letters (unit) into $1 and $2
  $frqInput_s =~ m/^(\d+\.?\d*)(\D?hz)$/;
#  $frqInput_s =~ m/^([0-9]{1,10})(\D*)$/;
  # adjust return frequency
  $frqReturn_s = $1              if ( $2 eq "hz" );
  $frqReturn_s = ($1 * 1000)     if ( $2 eq "khz" );
  $frqReturn_s = ($1 * 1000000)  if ( $2 eq "mhz" );

  return $frqReturn_s;
}


#---------------------------------------------------------------------------------------------------
# SetMscOutConn: Sets all necessary bits to connect a TOM or ATOM module to a MSC bit
#
# Parameters:    $_[0]: Connection source like ATOM0_3 or TOM2_0
#                $_[1]: Connection target like P10_6 or MSC0_5
#                $_[2]: Pb variant name
#                $_[3]: pointer to %xOutConn_h
#
# Important: There is no check if there are multiple connections to a single MSC bit because all MSC
#            connection data is received from rba_Msc module which does this check already!
#
# return: Error message string if no connection could be established
#---------------------------------------------------------------------------------------------------
sub SetMscOutConn ($$$$)
{
  my $locOrgn_s     = $_[0];       # Like ATOM0_CH3 or TOM2_CH0
  my $locConn_s     = $_[1];       # like P10_6 or MSC0_5
  my $locPbVar_s    = $_[2];       # post build variant
  my $locOutConn_ph = $_[3];       # pointer to %xOutConn_h
  my $locModule_s;
  my $locModNum_s;
  my $locModBit_s;
  my $locMscInCon_s;               # MSCxINyCON register name string
  my $locSetRegister_s;            # complete SET register content
  my $locSetNum_s;                 # SEt numkber 1 .. 4
  my $xSetOutLine_s;
  my $xSetConReg_s;
  my $xSetConPos_s;
  my $xErrMsg_s = "";
  my $numXomMod;

  $locOrgn_s =~ m/^(\D+)(\d)_CH(\d+)/;
  $numXomMod = $2;

#  print "Input:       $locOrgn_s, $locConn_s, $locPbVar_s\n";

  # match module, module number and and bit number
  $locConn_s =~ m/^(\D+)(\d)_(\d+)$/;
  $locModule_s = $1;
  $locModNum_s = $2;
  $locModBit_s = $3;

#  print "after match: $locModule_s, $locModNum_s, $locModBit_s\n";

  # determine SET output line which directly depends on MSC bit
  $xSetOutLine_s = $locModBit_s % 16;
  # determine SET register index and position inside this register
  $xSetConReg_s = int($xSetOutLine_s / 4);
  $xSetConPos_s = ($xSetOutLine_s % 4) * 8;

  # targeting MSC2 has certain restrictions
  # bits  0 ..15 can only be connected via SET1 and SET3
  # bits 16 ..31 can only be connected via SET1, SET3, SET5 and SET6

  # seperate handling for TOM and ATOM
  if ( $locOrgn_s =~ m/^TOM/ )
  {
    my $numTomMod;
    # derive SET number from TOM module number
    $locOrgn_s =~ m/^(\D+)(\d)_CH(\d+)/;
    $numTomMod = $2;
    $locSetNum_s = $numTomMod + 1 + int($numTomMod/3);  # TOM0 -> SET1, TOM1 -> SET2, TOM2 -> SET3
                                                        # TOM3 -> SET5(!)
                                                        # TOM4 -> no MSC connection possible
    # get matching set register (which might already have connection values)
    $locSetRegister_s = $$locOutConn_ph{$locPbVar_s}{Regs}{"MSCSET${locSetNum_s}CON$xSetConReg_s"};

#     print "MSCSET${locSetNum_s}CON$xSetConReg_s / $xSetConPos_s / " .
#                             sprintf ("0x%08X", (0xFF << $xSetConPos_s)) . ": " .
#                             sprintf ("0x%08X: ", $locSetRegister_s) .
#                             sprintf ("0x%08X\n", ($locSetRegister_s & (0xFF << $xSetConPos_s)));

    # now check connection restrictions
    if (                                                  # SET1 can be connected anywhere
          (($locSetNum_s == 2) && ($locModNum_s == 2))    # SET2 cannot be connected to MSC2 at all
                                                          # SET3 can be connected anywhere
       || (($locSetNum_s == 4) && ($locModNum_s == 2))    # SET4 cannot be connected to MSC2 at all
       || (($locSetNum_s == 5) && ($locModNum_s != 2))    # SET5 can only be connected to MSC2 bits 16 ..31
       || (($locSetNum_s == 5) && ($locModBit_s < 16))    # SET5 can only be connected to MSC2 bits 16 ..31
       )
    {
      $xErrMsg_s = "----------------------------------------------------------------------- \n" .
                   " Error in TOM output connection request (PbVar $locPbVar_s): \n" .
                   " The connection from $locOrgn_s to $locConn_s can not be established \n" .
                   " due to hardware limitations. \n" .
                   "----------------------------------------------------------------------- \n";
    }

    # check if the target SET line is already configured
    if ( ($locSetRegister_s & (0xFF << $xSetConPos_s)) == 0x0 )
    {
      my $locSelVal_s;
      # line is available, get SELx bitfield value
      $locSelVal_s = rba_Gtm_ActMachineType::GetSetInputSel("SET${locSetNum_s}", $locOrgn_s);
#      print "locSelVal_s: " . sprintf ("0x%08X\n", $locSelVal_s);
      # as SELx bitfield value might be '0', add a marker to bit 7
      $locSelVal_s |= 1 << 7;
#      print "locSelVal_s ($xSetConPos_s): " . sprintf ("0x%08X\n", $locSelVal_s);
      # write bitfiled to SET register (local copy)
      $locSetRegister_s |= ($locSelVal_s << $xSetConPos_s);
    }
    else
    {
      $xErrMsg_s = "----------------------------------------------------------------------- \n" .
                   " Error in TOM output connection request (PbVar $locPbVar_s): \n" .
                   " The connection from $locOrgn_s to $locConn_s could not be established \n" .
                   " because another connection is blocking the SET$locSetNum_s output line $xSetOutLine_s.\n" .
                   " Conflicting connection origin: " .
                     $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{Orgn} . " to " .
                     $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{Trgt} . ".\n" .
                   "----------------------------------------------------------------------- \n";
    }
  }
  # ATOM part
  elsif ( $locOrgn_s =~ m/ATOM/ )
  {
    my $xSetSel_s;
    my $xTimerSel_s;

    # connections to MSC2 (not only from ATOM 5, 6, 7 and 8) need special treatment
    # MSC2 is only present in DEV4 so far
    if ($locModNum_s == 2) # ( ($numXomMod =~ m/5|6|7|8/) )
    {
      # determine initial SET number depending on ATOM number
      # - important fact: SET2 and SET4 cannot be connected to MSC2 at all!
      # - ATOM5, 6 & 8 only have one SET connection possibility
      # - there is no alternative routing possibility if routinmg fails
      # - It is not feasible to check the second connection possibility for ATOM6 connections because
      #    if the first route is blocked then the MSC2[16..31] connection bit is already in use!
      #    This is because SET5 and SET6 can only be connected to MSC2 [16..31]
      SWITCH:
      {
        if ($numXomMod == 8)                          { $locSetNum_s = 6; last SWITCH; }
        if ($numXomMod == 7)                          { $locSetNum_s = 6; last SWITCH; }
        if ($numXomMod == 6)                          { $locSetNum_s = 5; last SWITCH; }
        if ($numXomMod == 5)                          { $locSetNum_s = 5; last SWITCH; }
        if (($numXomMod == 4) && ($locModBit_s < 16)) { $locSetNum_s = 3; last SWITCH; }
        if (($numXomMod == 4) && ($locModBit_s > 15)) { $locSetNum_s = 6; last SWITCH; }
        if ($numXomMod == 3)                          { $locSetNum_s = 3; last SWITCH; }
        if ($numXomMod == 2)                          { $locSetNum_s = 1; last SWITCH; }
        # ATOM1 cannot be connected to MSC2
        if ($numXomMod == 0)                          { $locSetNum_s = 1; last SWITCH; }
      }
      # break on not supported connections
      if (  (($numXomMod =~ m/5|6|7|8/) && ($locModBit_s < 16))
#         || ($locModNum_s != 2)
         || ($numXomMod == 1)
         )
      {
        $xErrMsg_s = "----------------------------------------------------------------------- \n" .
                     " Error in ATOM output connection request (PbVar $locPbVar_s): \n" .
                     " The connection from $locOrgn_s to $locConn_s can not be established \n" .
                     " due to hardware limitations. \n" .
                     "----------------------------------------------------------------------- \n";
      }
      # get initial SET register contents
      $locSetRegister_s = $$locOutConn_ph{$locPbVar_s}{Regs}{"MSCSET${locSetNum_s}CON$xSetConReg_s"};

      # check if this connection is unused (i.e. if the bitfield is == 0)
      if ( ($locSetRegister_s & (0xFF << $xSetConPos_s)) == 0x0 )
      {
        # line is available
        my $locSelVal_s;
        # get value of SEL bitfield
        $locSelVal_s = rba_Gtm_ActMachineType::GetSetInputSel("SET$locSetNum_s", $locOrgn_s);
        # as SELx bitfield value might be '0', add a marker to bit 7
        $locSelVal_s |= 1 << 7;
        # or new values into local copy of SET registe
        $locSetRegister_s |= ($locSelVal_s << $xSetConPos_s);
      }
      else
      {
        $xErrMsg_s = "----------------------------------------------------------------------- \n" .
                     " Error in ATOM output connection request (PbVar $locPbVar_s): \n" .
                     " The connection from $locOrgn_s to $locConn_s could not be established \n" .
                     " because another connection is blocking the SET$locSetNum_s output line $xSetOutLine_s.\n" .
                     " Conflicting connection origin: " .
                       $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{Orgn} . " to " .
                       $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{Trgt} . ".\n" .
                     "----------------------------------------------------------------------- \n";
      }
    }
    # catch some impossible connections: ATOM6/7/8 can only be connected to MSC2 (bits 16 .. 31)
    # break on other connections to MSC0 & MSC1
    elsif ( ($numXomMod =~ m/6|7|8/) && ($locModNum_s != 2) )
    {
      $xErrMsg_s = "----------------------------------------------------------------------- \n" .
                   " Error in ATOM output connection request (PbVar $locPbVar_s): \n" .
                   " The connection from $locOrgn_s to $locConn_s can not be established \n" .
                   " due to hardware limitations (ATOM6/7/8 are limited to MSC2). \n" .
                   "----------------------------------------------------------------------- \n";
    }
    else
    {
      # determine initial SET number depending on ATOM number and MSC bus index
      # start with a lower SET (precondition is that TOMs are processed before ATOMs!)
      SWITCH:
      {
#       if ($locAtom_s == 8) already handled
#       if ($locAtom_s == 7) already handled
#       if ($locAtom_s == 6) already handled
#       it is not feasible to check the second connection possibility for ATOM6 connections because
#       if the first route is blocked then the MSC2[16..31] connection bit is already in use!
#       This is because SET5 and SET6 can only be connected to MSC2 [16..31]
        if ($numXomMod == 5) { $locSetNum_s = 4; last SWITCH; }
        if ($numXomMod == 4) { $locSetNum_s = 3; last SWITCH; }
        if ($numXomMod == 3) { $locSetNum_s = 2; last SWITCH; }
        if ($numXomMod == 2) { $locSetNum_s = 1; last SWITCH; }
        if ($numXomMod == 1) { $locSetNum_s = 2; last SWITCH; }
        if ($numXomMod == 0) { $locSetNum_s = 1; last SWITCH; }
      }

      # get initial SET register contents
      $locSetRegister_s = $$locOutConn_ph{$locPbVar_s}{Regs}{"MSCSET${locSetNum_s}CON$xSetConReg_s"};

      # check if this connection is unused (i.e. if the bitfield is == 0)
      if ( ($locSetRegister_s & (0xFF << $xSetConPos_s)) == 0x0 )
      {
        my $locSelVal_s;
        # line is available
        $locSelVal_s = rba_Gtm_ActMachineType::GetSetInputSel("SET$locSetNum_s", $locOrgn_s);
        # as SELx bitfield value might be '0', add a marker to bit 7
        $locSelVal_s |= 1 << 7;
        # or new values into local copy of SET registe
        $locSetRegister_s |= ($locSelVal_s << $xSetConPos_s);
      }
      else
      {
        # prepare error mesage if second connection fails, too
        my %xErr_h = ( SET_NUM      => $locSetNum_s,
                       SET_REG      => "MSCSET${locSetNum_s}CON$xSetConReg_s",
                       SET_REG_CONT => $locSetRegister_s,
                       SET_POS      => $xSetConPos_s,
                       ORIGIN       => $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{Orgn} );
        # determine second SET number depending on ATOM number
        SWITCH:
        {
#         if ($locAtom_s == 8) already handled
#         if ($locAtom_s == 7) already handled
#         if ($locAtom_s == 6) already handled
#         if ($locAtom_s == 5) already handled
#         if ($numXomMod == 4) already handled (ATOM4 has no alternative route to MSC0/1)
          if ($numXomMod == 3) { $locSetNum_s = 3; last SWITCH; }
          if ($numXomMod == 2) { $locSetNum_s = 4; last SWITCH; }
          if ($numXomMod == 1) { $locSetNum_s = 4; last SWITCH; }
          if ($numXomMod == 0) { $locSetNum_s = 4; last SWITCH; }
        }
        # get new SET register contents
        $locSetRegister_s = $$locOutConn_ph{$locPbVar_s}{Regs}{"MSCSET${locSetNum_s}CON$xSetConReg_s"};
        # now check if the second possible connection is unused (last chance)
        if ( ($locSetRegister_s & (0xFF << $xSetConPos_s)) == 0x0 )
        {
          my $locSelVal_s;
          # line is available
          $locSelVal_s = rba_Gtm_ActMachineType::GetSetInputSel("SET$locSetNum_s", $locOrgn_s);
          # as SELx bitfield value might be '0', add a marker to bit 7
          $locSelVal_s |= 1 << 7;
          # or new values into local copy of SET registe
          $locSetRegister_s |= ($locSelVal_s << $xSetConPos_s);
        }
        else
        {
          $xErrMsg_s = "----------------------------------------------------------------------- \n" .
                       " Error in ATOM output connection request (PbVar $locPbVar_s): \n" .
                       " The connection from $locOrgn_s to $locConn_s could not be established \n" .
                       " because both possible connection routes are blocked:\n" .
                       " First connection:\n" .
                       "  Source: $xErr_h{ORIGIN} via SET$xErr_h{SET_NUM}.Out$xSetOutLine_s\n" .
                       "  Register info: $xErr_h{SET_REG} = " . sprintf("0x%08X\n", $xErr_h{SET_REG_CONT}) .
                       " Second connection:\n" .
                       "  Source: " . $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{Orgn} .
                       " via SET$locSetNum_s.Out$xSetOutLine_s\n" .
                       "  Register info: $xErr_h{SET_REG} = " . sprintf("0x%08X\n", $xErr_h{SET_REG_CONT}) .
                       "----------------------------------------------------------------------- \n";
        }
      }
    }
  }

#print "$locOrgn_s: MSCSET${locSetNum_s}CON$xSetConReg_s: " . sprintf ("0x%08X\n", $locSetRegister_s);

  # write back new SET register contents
  $$locOutConn_ph{$locPbVar_s}{Regs}{"MSCSET${locSetNum_s}CON$xSetConReg_s"} = $locSetRegister_s;

  # set appropriate MSCxINyCON register (second MUX in signal path)
  $locMscInCon_s = GetMSCxINyCON($locConn_s);
#print "InxCON: $locMscInCon_s |= ($locSetNum_s - 1) << (($locModBit_s % 16) * 2)\n";
#print "InxCON: $locMscInCon_s |= " . sprintf ("0x%08X\n", ((($locSetNum_s % 4) - 1) << (($locModBit_s % 16) * 2)));

  # calculate value for MSCxINLCON (MSCxINHCON) register, special treatment for MSC2, SET3, SET5 & SET6
  my $ConVal_s = $locSetNum_s - 1;
  $ConVal_s = 3 if ($locSetNum_s == 5);
  $ConVal_s = 2 if ($locSetNum_s == 6);
  # SET3 is connected to MUX input 1 for MSC2 MUX registers
  $ConVal_s = 1 if ( ($locSetNum_s == 3) && ($locModNum_s == 2) );

  $$locOutConn_ph{$locPbVar_s}{Regs}{$locMscInCon_s} |= $ConVal_s << (($locModBit_s % 16) * 2);
  # store connection source info for error messages
  $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{Orgn} = $locOrgn_s;
  $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{Trgt} = $locConn_s;
  $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{InConReg} = $locMscInCon_s;
  $$locOutConn_ph{$locPbVar_s}{Conns}{"SET$locSetNum_s"}{"Out$xSetOutLine_s"}{InConVal} =
                                                   sprintf("0x%08X", $ConVal_s << (($locModBit_s % 16) * 2));
  return $xErrMsg_s;
}

#---------------------------------------------------------------------------------------------------
# GetMSCxINyCON: Determines the MSCxINyCON register depending on given output connection
#
# Parameters:    $_[0]   MSC connection target like MSC0_12
#
# return: MSCxINyCON register to be configured.
#---------------------------------------------------------------------------------------------------
sub GetMSCxINyCON ($)
{
  my $xConn_s = $_[0];
  my $xMscBus_s;
  my $xMscBit_s;
  my $RegReturn_s = undef;

  $xConn_s =~ m/^MSC(\d)_(\d+)$/;
  $xMscBus_s = $1;
  $xMscBit_s = $2;

#  print "GetMSCxINyCON: $xConn_s: 1:$xMscBus_s 2:$xMscBit_s\n";

  SWITCH:
  {
    if ($xMscBit_s <= 15) { $RegReturn_s = "MSC${xMscBus_s}INLCON"; last SWITCH }
    if ($xMscBit_s >= 16) { $RegReturn_s = "MSC${xMscBus_s}INHCON"; last SWITCH }
  }
  return $RegReturn_s;
}

#---------------------------------------------------------------------------------------
# InitGlobOutHash: Inits global output hash.
#                   If the given GTM main frequency is 40 or 80 Mhz this function initialises
#                   the two default clock bus lines as follows:
#                   CLK0 with 40 MHz
#                   CLK2 with 2,5 MHz
#                   Regardless thie chosen main frequency the two clock bus lines 6 & 7
#                   are initialised to DPLL outputs.
#
# Parameters: $_[0]   Gtm input frequency (fSYS)
#             $_[1]   Gtm main frequency
#
# return: pre-filled output hash.
#---------------------------------------------------------------------------------------
sub InitGlobOutHash ($$)
{
  my $xSysClock_s  = $_[0];
  my $xGlobClock_s = $_[1];
  my %xGlobOut_h;
  my $xDiviver_s;

  $xGlobOut_h{CMU}{GCLK}{SysClk} = $xSysClock_s;
  $xGlobOut_h{CMU}{GCLK}{Gclk}   = $xGlobClock_s;

  $xGlobOut_h{CMU}{Ena} = 0x0;
  # calculate FDR values  TclkX = NUM / DEN * Tsysclk,  NUM > DEN
  ($xGlobOut_h{CMU}{GCLK}{DEN},
   $xGlobOut_h{CMU}{GCLK}{NUM},
   $xGlobOut_h{CMU}{GCLK}{Dev}) = CalcFdrSettings($xSysClock_s, $xGlobClock_s);

  # calculate divider settings for common clock bus lines
  # do this only if the chosen GTM clock is suitable, else do nothing
  # clock 0: 40 MHz
  if ( ($xGlobClock_s % 40000000) == 0 )
  {
    $xGlobOut_h{CMU}{CLK}{0}{CTRL} = ($xGlobClock_s / 40000000) - 1;
    $xGlobOut_h{CMU}{CLK}{0}{Tns}  = 25;
    $xGlobOut_h{CMU}{CLK}{0}{Dvtn} = 0;
    $xGlobOut_h{CMU}{CLK}{0}{f_in}  = 40000000;
    $xGlobOut_h{CMU}{Ena} |= 2 << 0;
  }
  else
  {
    $xGlobOut_h{CMU}{CLK}{0}{CTRL} = 0x0;
    $xGlobOut_h{CMU}{CLK}{0}{Tns}  = 0;
    $xGlobOut_h{CMU}{CLK}{0}{Dvtn} = "na";
    $xGlobOut_h{CMU}{CLK}{0}{f_in} = 0;
  }
  # clock 1: no default
  $xGlobOut_h{CMU}{CLK}{1}{CTRL} = 0x00000000;
  $xGlobOut_h{CMU}{CLK}{1}{Tns}  = 0;
  $xGlobOut_h{CMU}{CLK}{1}{Dvtn} = "na";
  $xGlobOut_h{CMU}{CLK}{1}{f_in}  = 0;
  # clock 2: 2,5 MHz
  if ( ($xGlobClock_s % 2500000) == 0 )
  {
    $xGlobOut_h{CMU}{CLK}{2}{CTRL} = ($xGlobClock_s / 2500000) - 1;
    $xGlobOut_h{CMU}{CLK}{2}{Tns}  = 400;
    $xGlobOut_h{CMU}{CLK}{2}{Dvtn} = 0;
    $xGlobOut_h{CMU}{CLK}{2}{f_in}  = 2500000;
    $xGlobOut_h{CMU}{Ena} |= 2 << 4;
  }
  else
  {
    $xGlobOut_h{CMU}{CLK}{2}{CTRL} = 0x0;
    $xGlobOut_h{CMU}{CLK}{2}{Tns}  = 0;
    $xGlobOut_h{CMU}{CLK}{2}{Dvtn} = "na";
    $xGlobOut_h{CMU}{CLK}{2}{f_in}  = 0;
  }
  $xGlobOut_h{CMU}{CLK}{3}{CTRL} = 0x0;
  $xGlobOut_h{CMU}{CLK}{3}{Tns}  = 0;
  $xGlobOut_h{CMU}{CLK}{3}{Dvtn} = 0;
  $xGlobOut_h{CMU}{CLK}{3}{f_in} = 0;
  $xGlobOut_h{CMU}{CLK}{4}{CTRL} = 0x0;
  $xGlobOut_h{CMU}{CLK}{4}{Tns}  = 0;
  $xGlobOut_h{CMU}{CLK}{4}{Dvtn} = 0;
  $xGlobOut_h{CMU}{CLK}{4}{f_in} = 0;
  $xGlobOut_h{CMU}{CLK}{5}{CTRL} = 0x0;
  $xGlobOut_h{CMU}{CLK}{5}{Tns}  = 0;
  $xGlobOut_h{CMU}{CLK}{5}{Dvtn} = 0;
  $xGlobOut_h{CMU}{CLK}{5}{f_in} = 0;
  $xGlobOut_h{CMU}{CLK}{6}{CTRL} = 0x01000000;
  $xGlobOut_h{CMU}{CLK}{6}{Tns}  = "DPLL";
  $xGlobOut_h{CMU}{CLK}{6}{Dvtn} = "na";
  $xGlobOut_h{CMU}{CLK}{6}{f_in} = "DPLL";
  $xGlobOut_h{CMU}{CLK}{7}{CTRL} = 0x01000000;
  $xGlobOut_h{CMU}{CLK}{7}{Tns}  = "DPLL";
  $xGlobOut_h{CMU}{CLK}{7}{Dvtn} = "na";
  $xGlobOut_h{CMU}{CLK}{7}{f_in} = "DPLL";
#  $xGlobOut_h{CMU}{ECLK}{0}{NUM} = 0x00000000;
#  $xGlobOut_h{CMU}{ECLK}{0}{DEN} = 0x00000000;
#  $xGlobOut_h{CMU}{ECLK}{1}{NUM} = 0x00000000;
#  $xGlobOut_h{CMU}{ECLK}{1}{DEN} = 0x00000000;
#  $xGlobOut_h{CMU}{ECLK}{2}{NUM} = 0x00000000;
#  $xGlobOut_h{CMU}{ECLK}{2}{DEN} = 0x00000000;
  return %xGlobOut_h;
}

# RmWs: returns given string after removing whitespaces from it
sub RmWs ($)
{
  my $xString_s = $_[0];
  $xString_s  =~ s/\s+//g;
  return $xString_s;
}


sub GenerateNavigationColumn
{
    my $xOutput_s .= <<EOT;
      <td class="oben"> <!-- begin: menue column -->
        <table width="90%" border="0">
          <tr><td class="mitte">
           <pre><a href="rba_Gtm_CmuReport.html">Clock System</a></pre><br>
          </td></tr>
          <tr><td class="mitte">
           <pre><a href="rba_Gtm_TimReport.html">TIM Report</a></pre><br>
          </td></tr>
          <tr><td class="mitte">
            <pre><a href="rba_Gtm_TomReport.html">TOM Report</a></pre><br>
          </td></tr>
          <tr><td class="mitte">
            <pre><a href="rba_Gtm_AtomReport.html">ATOM Report</a></pre><br>
          </td></tr>
          <tr><td class="mitte">
            <pre><a href="rba_Gtm_McsReport.html">MCS Report</a></pre><br>
          </td></tr>
          <tr><td class="mitte">
            <pre><a href="rba_Gtm_CmpReport.html">CMP Report</a></pre><br>
          </td></tr>
        </table>
      </td> <!-- end: menue column -->
<!--
<style>
div.floating-menu {position:fixed;background:#EEEEEE;border:1px solid #ffcc00;width:150px;}
div.floating-menu a, div.floating-menu h3 {display:block;margin:0 0.5em;}
</style>
<div class="floating-menu">
<h3>Navigation</h3>
<a href="rba_Gtm_CmuReport.html">Clock System</a>
<a href="rba_Gtm_TimReport.html">TIM Report</a>
<a href="rba_Gtm_TomReport.html">TOM Report</a>
<a href="rba_Gtm_AtomReport.html">ATOM Report</a>
<a href="rba_Gtm_McsReport.html">MCS Report</a>
<a href="rba_Gtm_CmpReport.html">CMP Report</a>
</div>
-->
EOT
  return $xOutput_s;
}

sub GenerateTimHtmlReport ($)
{
  my $xTimOut_ph = $_[0];
  my $locGtm_ph  = $_[1];
  my $xOutput_s  = "";
  my $xMainRef_ph;

  # start html <head>
  $xOutput_s .= "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\">\n";
  $xOutput_s .= "<html>\n" .
                "<head>\n" .
                "  <meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">\n" .
                "  <title>TIM Configuration</title>\n" .
                "  <style type=\"text/css\">\n" .
                "    body              { background-color:#EEEEEE; margin-left:100px; }\n" .
                "    *                 { color:black; }\n" .
                "    tr                { background-color:#EEEEEE; } /* grey */\n" .
                "    tr[status=yes]    { background-color:#CCFFCC; } /* green */\n" .
                "    tr[status=unused] { background-color:#DDDD99; } /* yellow */\n" .
                "    tr[status=faulty] { background-color:#FFCCCC; } /* red */\n" .
                "    .oben-links       { background-color:#CCCCCC; }\n" .
                "    .oben             { vertical-align:top; background-color:#CCCCCC; }\n" .
                "    .mitte            { vertical-align:middle; background-color:#CCCCCC; }\n" .
                "  </style>\n".
                "</head>\n";

  # create outer table containing menue structure
  $xOutput_s .= "  <!-- outer table for menue structure -->\n"
              . "  <table border=\"0\" cellspacing=\"10\" cellpadding=\"20\" frame=\"void\">\n"
              . "   <caption class=\"oben-links\">rba_Gtm reports ($locGtm_ph->{CpuType}{Type})</caption>\n"
              . "    <tr>\n";
  $xOutput_s .= GenerateNavigationColumn();
  $xOutput_s .= "<td> <!-- begin: report column -->\n";

  # start html <body>
  $xOutput_s .= "<body>\n" .
                "<table border=\"0\" cellspacing=\"10\" cellpadding=\"20\" frame=\"void\">\n" .
                "  <caption>TIM Configuration</caption>\n";
  # create outer table with number of rows equal to number of Pb variants
  $xOutput_s .= "  <tr>\n";
#  $xOutput_s .= "    <th width=\"30\" class=\"mitte\">Menue</th>\n";
  # first loop through all Pb variants to create table head
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xTimOut_ph})
  {
    $xOutput_s .= "    <th width=\"300\">$PbVar_s</th>\n";
  }
  $xOutput_s .= "  </tr>\n  <tr> <!-- main outer table -->\n";
  # generate Menue column
#  $xOutput_s .= "    <td class=\"oben\">\n" .
#                "    <body>\n" .
#                "    <table width=\"90%\" border=\"0\">\n" .
#                "      <tr><td class=\"mitte\">\n" .
#                "       <pre><a href=\"rba_Gtm_TimReport.html\">TIM Report</a></pre><br>\n" .
#                "      </td></tr>\n" .
#                "      <tr><td class=\"mitte\">\n" .
#                "        <pre><a href=\"rba_Gtm_TomReport.html\">TOM Report</a></pre><br>\n" .
#                "      </td></tr>\n" .
#                "      <tr><td class=\"mitte\">\n" .
#                "        <pre><a href=\"rba_Gtm_AtomReport.html\">ATOM Report</a></pre><br>\n" .
#                "      </td></tr>\n" .
#                "    </table>\n" .
#                "    </body>\n" .
#                "  </td>\n";
  # second / outer loop through each Pb variant
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xTimOut_ph})
  {
    $xOutput_s .= "  <td> <!-- begin loop/column $PbVar_s -->\n";
    $xOutput_s .= "<body>\n" .
                  "<table width=\"90%\" border=\"1\">\n";
    $xOutput_s .= "  <tr>\n" .
                  "    <th>Input</th>\n" .
                  "    <th>TIM Channel</th>\n" .
                  "    <th>User</th>\n" .
                  "  </tr>\n";
    # loop through each TIM module
    foreach my $locTim_s (sort keys %{$xTimOut_ph->{$PbVar_s}})
    #    for ($cntTim_s = 0; $cntTim_s < $locGtm_ch{TIM}{Modules}; $cntTim_s++)
    {
      # enter TIM module name as sub-header
      $xOutput_s .= "  <tr align=\"center\">\n" .
                    "    <td colspan=\"4\">$locTim_s</th>\n" .
                    "  </tr>";
      # loop through all TIM channels within a module
      foreach my $TimChan_s (sort keys %{$xTimOut_ph->{$PbVar_s}{$locTim_s}{Chans}})
      {
        my $FileRef_s;
        my $used_s       = "unused";
        my $xStatus_s    = "clean";
        my $xShortName_s = {%{$xTimOut_ph}}->{$PbVar_s}{$locTim_s}{User}{$TimChan_s};
        $used_s          = "yes" if ($xShortName_s ne "unused");
        $xMainRef_ph = {%{$xTimOut_ph}}->{$PbVar_s}{$locTim_s}{MainRef}{$TimChan_s};
        $xStatus_s   = {%{$xMainRef_ph}}->{Status} if ( $xMainRef_ph ne "none" );
        $used_s      = "faulty" if ( $xStatus_s eq "faulty" );
        # mask internal 'used' bit of CTRL register
        my $regCtrl_s = {%{$xTimOut_ph}}->{$PbVar_s}{$locTim_s}{Chans}{$TimChan_s}[0];
        $regCtrl_s &= 0x03FFFFFF if ($used_s eq "unused");
        # fill html table
        # input row
        unless ($xMainRef_ph eq "none")
        {
          my $Input_s = {%{$xMainRef_ph}}->{Input};
          my $InputIfx_s;
          if ( ($Input_s =~ m/PORT/) && ($locGtm_ph->{CpuType}{Family} eq "MCU_RB_JDP_UC1") )
          {
            $InputIfx_s = {%{$xMainRef_ph}}->{InputIfx};
            $xOutput_s .= "  <tr status=\"$used_s\">\n" .
                          "    <td><pre onMouseover=\"this.innerHTML=\'P$InputIfx_s\'\"\n" .
                          "             onMouseout=\"this.innerHTML=\'$Input_s\'\">$Input_s</pre>\n" .
                          "    </td>\n";
          }
          else
          {
            $xOutput_s .= "  <tr status=\"$used_s\">\n" .
                          "    <td><pre>" . {%{$xMainRef_ph}}->{Input} . "</pre></td>\n";
          }
        }
        else
        {
          $xOutput_s .= "  <tr status=\"$used_s\">\n" .
                        "    <td><pre>none</pre></td>\n";
        }
        # register row
        $xOutput_s .= "    <td><pre>${locTim_s}_$TimChan_s<br>" .
#                      "CTRL:     " . {%{$xTimOut_ph}}->{$PbVar_s}{$locTim_s}{Chans}{$TimChan_s}[0] . "\n" .
                      "CTRL:     " . sprintf("0x%08X\n", $regCtrl_s) .
                      "FLT_RE:   " . sprintf("0x%06X\n", {%{$xTimOut_ph}}->{$PbVar_s}{$locTim_s}{Chans}{$TimChan_s}[1]) .
                      "FLT_FE:   " . sprintf("0x%06X\n", {%{$xTimOut_ph}}->{$PbVar_s}{$locTim_s}{Chans}{$TimChan_s}[2]) .
                      "TDU_TOUT: " . sprintf("0x%06X</td>\n", {%{$xTimOut_ph}}->{$PbVar_s}{$locTim_s}{Chans}{$TimChan_s}[3]);
        # user row, check if a link can be provided
        if ( $xMainRef_ph ne "none" )
        {
          $FileRef_s  = {%{$xMainRef_ph}}->{FileRef};
          $xOutput_s .= "    <td>\n";
          # check if something is wrong with the signal
          if ( $used_s eq "faulty" )
          {
            my $locError_s = "";
            foreach my $idxArr_s (@{{%{$xMainRef_ph}}->{Error}})
            {
              $locError_s .= $idxArr_s;
              $locError_s .= "\n";
            }
            # substitute linebreaks by '\n' string for the java script output
            $locError_s =~ s/\n/\\n/g;
            # generate function for error button
            $xOutput_s .= "<script type=\"text/javascript\">\n" .
                          "function ${PbVar_s}_$xShortName_s()\n" .
                          "{\n" .
                          "  alert(\"$locError_s\");\n" .
                          "}\n" .
                          "</script>\n";
            # generate button
            $xOutput_s .= "      <form name=\"Formular\" action=\"\">\n" .
                          "        <input type=\"button\" value=\"Show error\" onclick=\"${PbVar_s}_$xShortName_s()\">\n" .
                          "      </form>\n";
          }
          $xOutput_s .= "      <pre><a href=\"../../$FileRef_s\">$xShortName_s</a>\n" .
                        "      </pre>\n" .
                        "    </td>\n";
        }
        else
        {
          $xOutput_s .= "    <td><pre>" . {%{$xTimOut_ph}}->{$PbVar_s}{$locTim_s}{User}{$TimChan_s} . "</pre></td>\n";
        }
        $xOutput_s .= "  </tr>\n";
      }
    }
    $xOutput_s .= "</table>\n\n" .
                  "</body></td> <!-- end loop $PbVar_s -->\n";
  }
  $xOutput_s .= "</tr></table>\n\n" .
                "        </td> <!-- end: report column --> \n" .
                "      </tr>  <!-- single row of outer table -->\n" .
                "    </table> <!-- outer table for menue structure -->\n\n" .
                "</body>\n" .
                "</html>\n";
}

sub GenerateATomHtmlReport ($)
{
  my $xTomOut_ph = $_[0];
  my $locGtm_ph  = $_[1];
  my $xOutput_s  = "";
  my $xMainRef_ph;
  my $xCellType_s = "Tom";

  # check if it is TOM or ATOM
  foreach my $PbVar_s (keys %{$xTomOut_ph})
  {
    foreach my $locTom_s (%{{%{$xTomOut_ph}}->{$PbVar_s}})
    {
      $xCellType_s = "Atom" if ( $locTom_s =~ m/ATOM/ );
      last;
    }
    last;
  }

  # start html <head>
  $xOutput_s .= "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\">\n";
  $xOutput_s .= "<html>\n" .
                "<head>\n" .
                "  <meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">\n" .
                "  <title>$xCellType_s Configuration</title>\n" .
                "  <style type=\"text/css\">\n" .
                "    body              { background-color:#EEEEEE; margin-left:100px; }\n" .
                "    *                 { color:black; }\n" .
                "    tr                { background-color:#EEEEEE; } /* grey */\n" .
                "    tr[status=yes]    { background-color:#CCFFCC; } /* green */\n" .
                "    tr[status=unused] { background-color:#DDDD99; } /* yellow */\n" .
                "    tr[status=faulty] { background-color:#FFCCCC; } /* red */\n" .
                "    .oben             { vertical-align:top; background-color:#CCCCCC; }\n" .
                "    .mitte            { vertical-align:middle; background-color:#CCCCCC; }\n" .
                "  </style>\n" .
                "</head>\n";
  # start html <body>
  $xOutput_s .= "<body>\n";
  # create outer table containing menue structure
  $xOutput_s .= "  <!-- outer table for menue structure -->\n"
              . "  <table border=\"0\" cellspacing=\"10\" cellpadding=\"20\" frame=\"void\">\n"
              . "   <caption class=\"oben-links\">rba_Gtm reports ($locGtm_ph->{CpuType}{Type})</caption>\n"
              . "    <tr>\n";
  $xOutput_s .= GenerateNavigationColumn();
  $xOutput_s .= "<td> <!-- begin: report column -->\n";

  # start report
  $xOutput_s .= "<table border=\"0\" cellspacing=\"10\" cellpadding=\"20\" frame=\"void\">\n" .
                "  <caption>$xCellType_s Configuration</caption>\n";
  # create outer table with number of rows equal to number of Pb variants
  $xOutput_s .= "  <tr>\n";
  # first loop through all Pb variants to create table head
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xTomOut_ph})
  {
    $xOutput_s .= "    <th width=\"300\">$PbVar_s</th>\n";
  }
  $xOutput_s .= "  </tr>\n  <tr> <!-- main outer table (row 2) -->\n";
#  # generate Menue column
#  $xOutput_s .= "    <td class=\"ver-top\">\n" .
#                "    <body>\n" .
#                "    <table width=\"90%\" border=\"0\">\n" .
#                "      <tr><td class=\"mitte\">\n" .
#                "       <pre><a href=\"rba_Gtm_TimReport.html\">TIM Report</a></pre><br>\n" .
#                "      </td></tr>\n" .
#                "      <tr><td class=\"mitte\">\n" .
#                "        <pre><a href=\"rba_Gtm_TomReport.html\">TOM Report</a></pre><br>\n" .
#                "      </td></tr>\n" .
#                "      <tr><td class=\"mitte\">\n" .
#                "        <pre><a href=\"rba_Gtm_AtomReport.html\">ATOM Report</a></pre><br>\n" .
#                "      </td></tr>\n" .
#                "    </table>\n" .
#                "    </body>\n" .
#                "  </td>\n";
  # second / outer loop through each Pb variant
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xTomOut_ph})
  {
    $xOutput_s .= "    <td> <!-- begin loop/column $PbVar_s -->\n";
    $xOutput_s .= "      <table width=\"90%\" border=\"1\">\n";
    $xOutput_s .= "        <tr>\n" .
                  "          <th>User</th>\n" .
                  "          <th>$xCellType_s Channel</th>\n" .
                  "          <th>Output(s)</th>\n" .
                  "          <th>Irq</th>\n" .
                  "        </tr>\n";
    # loop through each (A)Tom module
    foreach my $locTom_s (sort keys %{{%{$xTomOut_ph}}->{$PbVar_s}})
    #    for ($cntTom_s = 0; $cntTom_s < $locGtm_ch{Tom}{Modules}; $cntTom_s++)
    {
      my $xIsrPresent_s = "no";
      # enter Tom module name as sub-header
      $xOutput_s .= "        <tr align=\"center\">\n" .
                    "          <th colspan=\"3\">$locTom_s</th>\n" .
                    "        </tr>\n";
      # loop through all Tom channels within a module, sort in naturally ascending order
      foreach my $TomChan_s (sort {($a =~ m/\D+(\d+)/)[0] <=> ($b =~ m/\D+(\d+)/)[0]}
                             keys %{{%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}})
      {
        my $FileRef_s;
        my $used_s       = "unused";
        my $xStatus_s    = "clean";
        my $xShortName_s = {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{User}{$TomChan_s};
        $used_s          = "yes" if ($xShortName_s ne "unused");
        $xMainRef_ph = {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{MainRef}{$TomChan_s};
        $xStatus_s   = {%{$xMainRef_ph}}->{Status} if ( $xMainRef_ph ne "none" );
        $used_s      = "faulty" if ( $xStatus_s eq "faulty" );
        # mask internal 'used' bit of CTRL register
        my $regCtrl_s = {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[0];
        $regCtrl_s &= 0x00FFFFFF if ($used_s eq "unused");
        # fill html table
        $xOutput_s .= "        <tr status=\"$used_s\">\n";
        # user row, check if a link can be provided
        if ( $xMainRef_ph ne "none" )
        {
          $FileRef_s  = {%{$xMainRef_ph}}->{FileRef};
          $xOutput_s .= "          <td>";
          # check if something is wrong with the signal
          if ( $used_s eq "faulty" )
          {
            my $locError_s = "";
            foreach my $idxArr_s (@{{%{$xMainRef_ph}}->{Error}})
            {
              $locError_s .= $idxArr_s;
              $locError_s .= "\n";
            }
            # substitute linebreaks by '\n' string for the java script output
            $locError_s =~ s/\n/\\n/g;
            # generate function for error button
            $xOutput_s .= "\n" . " "x12  . "<script type=\"text/javascript\">\n" .
                          " "x14  . "function ${PbVar_s}_$xShortName_s()\n" .
                          " "x14  . "{\n" .
                          " "x16 . "  alert(\"$locError_s\");\n" .
                          " "x14  . "}\n" .
                          " "x12  . "</script>\n";
            # generate button
            $xOutput_s .= " "x12  . "<form name=\"Formular\" action=\"\">\n" .
                          " "x14  . "<input type=\"button\" value=\"Show error\" onclick=\"${PbVar_s}_$xShortName_s()\">\n" .
                          " "x12  . "</form>\n";
          }
          $xOutput_s .= "<pre><a href=\"../../$FileRef_s\">$xShortName_s</a></pre></td>\n";
        }
        else
        {
          $xOutput_s .= "          <td><pre>" . {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{User}{$TomChan_s} . "</pre></td>\n";
        }
        # register row
        $xOutput_s .= "          <td><pre>${locTom_s}_$TomChan_s<br>" .
                      "CTRL:  " . sprintf("0x%08X<br>", $regCtrl_s) .
                      "CN0:   " . sprintf("0x%06X<br>", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[1]) .
                      "CM0:   " . sprintf("0x%06X<br>", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[2]) .
                      "CM1:   " . sprintf("0x%06X<br>", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[3]) .
                      "SR0:   " . sprintf("0x%06X<br>", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[4]) .
                      "SR1:   " . sprintf("0x%06X</pre></td>\n", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[5]);
#        $xOutput_s .= "    <td><pre>${locTom_s}_$TomChan_s</pre>\n";
#        unless ($xShortName_s eq "unused")
#        {
#          my $xRegs_s .= "CTRL:  " . sprintf("0x%06X\\n", $regCtrl_s) .
#                         "CN0:   " . sprintf("0x%06X\\n", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[1]) .
#                         "CM0:   " . sprintf("0x%06X\\n", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[2]) .
#                         "CM1:   " . sprintf("0x%06X\\n", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[3]) .
#                         "SR0:   " . sprintf("0x%06X\\n", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[4]) .
#                         "SR1:   " . sprintf("0x%06X\\n", {%{$xTomOut_ph}}->{$PbVar_s}{$locTom_s}{Chans}{$TomChan_s}[5]);
#          $xOutput_s .= " "x6  . "<script type=\"text/javascript\">\n" .
#                        " "x8  . "function ${PbVar_s}_${xShortName_s}_Regs()\n" .
#                        " "x8  . "{\n" .
#                        " "x10 . "  alert(\"$xRegs_s\");\n" .
#                        " "x8  . "}\n" .
#                        " "x6  . "</script>\n";
#          # generate button
#          $xOutput_s .= "      <form name=\"Formular\" action=\"\">\n" .
#                        "        <input type=\"button\" value=\"Show registers\" onclick=\"${PbVar_s}_${xShortName_s}_Regs()\">\n" .
#                        "      </form>\n";
#        }
        # output row, check if output connections are present
        if ( $used_s ne 'unused' )
        {
          if (scalar (@{$xMainRef_ph->{Output}}) != 0)
          {
             $xOutput_s .= "          <td>";
             # loop through all configured output connections
             foreach my $xOutRef_s (@{$xMainRef_ph->{Output}})
             {
               my $xConn_s = $xOutRef_s->{Conn};
               # check if a Ifx port name can be provided
               if ( ($xConn_s =~ m/PORT/) && ($locGtm_ph->{CpuType}{Family} eq "MCU_RB_JDP_UC1") )
               {
                 my $IfxPort_s = $xOutRef_s->{IfxPort};
                 $xOutput_s .= "<pre onMouseover=\"this.innerHTML=\'P$IfxPort_s\'\"\n" .
                               "     onMouseout=\"this.innerHTML=\'$xConn_s\'\">$xConn_s</pre><br>\n";
               }
               else
               {
                 $xOutput_s .= "<pre>$xConn_s</pre><br>";
               }
             }
             $xOutput_s .= "</td>\n";
          }
          else
          {
            $xOutput_s .= "          <td><pre>none</pre></td>\n";
          }
        }
        else
        {
          $xOutput_s .= "          <td><pre>none</pre></td>\n";
        }
        # IRQ row
        {
          unless ( $xMainRef_ph eq "none"  )
          {
            unless ( ${$xMainRef_ph->{Irq}}{Type} eq "none" )
            {
               $xOutput_s .= "          <td>${$xMainRef_ph->{Irq}}{Id}<br>";
               $xOutput_s .= "(Shareable: ${$xMainRef_ph->{Irq}}{Type})<br>";
               # check if two ISR share one node
               # do this only for odd ATom numbers
               if ( (rba_Gtm_Lib::GetNum($TomChan_s) % 2) == 1 )
               {
                 # now check if the predecessor also has a ISR configured
                 if ($xIsrPresent_s eq "yes")
                 {
                   # add comment to report
                   $xOutput_s .= "    Hint for the project integrator:<br>" .
                                 " Create an OS Task containing this and the previous ISR!</td>\n";
                 }
                 else
                 {
                   $xOutput_s .= "</td>\n";
                 }
               }
               else
               {
                 # for even ATom cells set marker
                 $xIsrPresent_s = "yes";
                 $xOutput_s .= "</td>\n";
               }
            }
            else
            {
              $xOutput_s    .= "          <td><pre>none</pre></td>\n";
              $xIsrPresent_s = "no";
            }
          }
          else
          {
            $xOutput_s    .= "          <td><pre>none</pre></td>\n";
            $xIsrPresent_s = "no";
          }
        }
        $xOutput_s .= "        </tr>\n";
      }
    }
    $xOutput_s .= "      </table>\n" .
                  "    </td>\n";
  }
  $xOutput_s .= "          </tr></table>\n\n" .
                "        </td> <!-- end: report column --> \n" .
                "      </tr>  <!-- single row of outer table -->\n" .
                "    </table> <!-- outer table for menue structure -->\n\n" .
                "  </body>\n" .
                "</html>\n";
}

sub GenerateMcsHtmlReport ()
{
  my $xMcsOut_ph = $_[0];
  my $locGtm_ph  = $_[1];
  my $xMain_ph   = $_[2];
  my $xOutput_s  = "";
  my $xMainRef_ph;

  # start html <head>
  $xOutput_s .= "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\">\n";
  $xOutput_s .= "<html>\n" .
                "  <head>\n" .
                "    <meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">\n" .
                "    <title>MCS Configuration</title>\n" .
                "    <style type=\"text/css\">\n" .
                "      body              { background-color:#EEEEEE; margin-left:100px; }\n" .
                "      *                 { color:black; }\n" .
                "      tr                { background-color:#EEEEEE; } /* grey */\n" .
                "      tr[status=yes]    { background-color:#CCFFCC; } /* green */\n" .
                "      tr[status=unused] { background-color:#DDDD99; } /* yellow */\n" .
                "      tr[status=faulty] { background-color:#FFCCCC; } /* red */\n" .
                "      .oben-links       { background-color:#CCCCCC; }\n" .
                "      .oben             { vertical-align:top; background-color:#CCCCCC; }\n" .
                "      .mitte            { vertical-align:middle; background-color:#CCCCCC; }\n" .
                "    </style>\n".
                "  </head>\n";
  # create outer table containing menue structure
  $xOutput_s .= "  <!-- outer table for menue structure -->\n"
              . "  <table border=\"0\" cellspacing=\"10\" cellpadding=\"20\" frame=\"void\">\n"
              . "   <caption class=\"oben-links\">rba_Gtm reports ($locGtm_ph->{CpuType}{Type})</caption>\n"
              . "    <tr>\n";
  $xOutput_s .= GenerateNavigationColumn();
  $xOutput_s .= "<td> <!-- begin: report column -->\n";

  # start html <body>
  $xOutput_s .= "  <table border=\"0\" cellspacing=\"10\" cellpadding=\"20\" frame=\"void\">\n" .
                "    <caption>MCS Configuration</caption>\n";
  # create outer table with number of rows equal to number of Pb variants
  $xOutput_s .= "    <tr>\n";
  # first loop through all Pb variants to create table head
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xMcsOut_ph})
  {
    $xOutput_s .= "      <th width=\"300\">$PbVar_s</th>\n";
  }
  $xOutput_s .= "    </tr>\n";
  $xOutput_s .= "    <tr> <!-- main outer table -->\n";
  # second / outer loop through each Pb variant
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xMcsOut_ph})
  {
    $xOutput_s .= "      <td> <!-- begin loop/column $PbVar_s -->\n";
    $xOutput_s .= "        <table width=\"90%\" border=\"1\">\n";
    $xOutput_s .= "          <tr>\n" .
                  "            <th>Channel</th>\n" .
                  "            <th>User name</th>\n" .
                  "            <th>Function</th>\n" .
                  "          </tr>\n";
    # loop through each MCS module
    foreach my $locMcs_s (sort keys %{{%{$xMcsOut_ph}}->{$PbVar_s}})
    {
      # enter MCS module name as sub-header
      $xOutput_s .= "          <tr align=\"center\">\n" .
                    "            <th colspan=\"3\">$locMcs_s</th>\n" .
                    "          </tr>\n";
      # loop through all MCS channels within a module
      foreach my $xMcsChan_s (sort keys %{{%{$xMcsOut_ph}}->{$PbVar_s}{$locMcs_s}{Chans}})
      {
        my $used_s       = "unused";
        my $xStatus_s    = "clean";
        my $xShortName_s = {%{$xMcsOut_ph}}->{$PbVar_s}{$locMcs_s}{Chans}{$xMcsChan_s}{Name};
        $used_s          = "yes" if ($xShortName_s ne "unused");
        $xMainRef_ph = {%{$xMcsOut_ph}}->{$PbVar_s}{$locMcs_s}{MainRef}{$xMcsChan_s};
        $xStatus_s   = {%{$xMainRef_ph}}->{Status} if ( $xMainRef_ph ne "none" );
        $used_s      = "faulty" if ( $xStatus_s eq "faulty" );
        # fill html table
        # channel number row
        unless ($xMainRef_ph eq "none")
        {
          $xOutput_s .= "          <tr status=\"$used_s\">\n" .
                        "            <td><pre>$xMcsChan_s</pre></td>\n";
        }
        else
        {
          $xOutput_s .= "          <tr status=\"$used_s\">\n" .
                        "            <td><pre>$xMcsChan_s</pre></td>\n";
        }
        # user row, check if a link can be provided
        if ( $xMainRef_ph ne "none" )
        {
          $xOutput_s .= "          <td>\n";
          # check if something is wrong with the signal
          if ( $used_s eq "faulty" )
          {
            my $locError_s = "";
            my $Button_s = "Show error";
            # collect error messages into a single string
            foreach my $idxArr_s (@{{%{$xMainRef_ph}}->{Error}})
            {
              $locError_s .= $idxArr_s . "\n";
            }
            # alter button text in case there is more than one error
            if (scalar (@{{%{$xMainRef_ph}}->{Error}}) > 1)
            {
              $Button_s = "Show ".scalar (@{{%{$xMainRef_ph}}->{Error}})." errors";
            }
            # substitute linebreaks by '\n' string for the java script output
            $locError_s =~ s/\n/\\n/g;
            # generate function for error button
            $xOutput_s .= "              <script type=\"text/javascript\">\n" .
                          "                function ${PbVar_s}_$xShortName_s()\n" .
                          "                {\n" .
                          "                  alert(\"$locError_s\");\n" .
                          "                }\n" .
                          "              </script>\n";
            # generate button
            $xOutput_s .= "              <form name=\"Formular\" action=\"\">\n" .
                          "                <input type=\"button\" value=\"$Button_s\" onclick=\"${PbVar_s}_$xShortName_s()\">\n" .
                          "              </form>\n";
          }
          $xOutput_s .= "              <pre>$xShortName_s</pre>\n" .
                        "            </td>\n";
        }
        else
        {
          $xOutput_s .= "            <td><pre>none</pre></td>\n";
        }
        # function row
        unless ($xMainRef_ph eq "none")
        {
          $xOutput_s .= "            <td><pre>" . {%{$xMainRef_ph}}->{Function} . "</pre></td>\n";
        }
        else
        {
          $xOutput_s .= "            <td><pre>none</pre></td>\n";
        }
        $xOutput_s .= "          </tr>\n";
      }
      # add one line for each MCS module with general info
      $xOutput_s .= "          <tr>\n" .
                    "            <td>General</td>\n" .
                    "            <td colspan=\"2\">ARU write address count: ".{%{$xMcsOut_ph}}->{$PbVar_s}{$locMcs_s}{cntAruAdr} . "<br>\n".
                    "            Scheduling mode: " . $xMain_ph->{Pb}{$PbVar_s}{Mcs}{Module}{$locMcs_s}{Scheduling} . "</td>\n" .
                    "          </tr>\n";
    }
    $xOutput_s .= "        </table>\n";
    # generate list of all configured functtions
    $xOutput_s .= "        <br> List of all configured Functions:\n";
    # loop through all MCS channels within a module
    # loop through each MCS module
    $xOutput_s .= "        <ul>\n";
    foreach my $xMcsFunc_s (sort keys %{$xMain_ph->{Pb}{$PbVar_s}{Mcs}{Func}})
    {
      $xOutput_s .= "          <li>$xMcsFunc_s</li>\n";
    }
    $xOutput_s .= "        </ul>\n";

    $xOutput_s .= "      </td> <!-- end loop $PbVar_s -->\n";
  }
  $xOutput_s .= "    </tr>\n  </table>\n\n" .
                "      </td> <!-- end: report column --> \n" .
                "    </tr>  <!-- single row of outer table -->\n" .
                "  </table> <!-- outer table for menue structure -->\n\n" .
                "</html>\n";
}

sub GenerateCmpHtmlReport()
{
  my $xCmpOut_ph = $_[0];
  my $locGtm_ph  = $_[1];
  my $xMain_ph   = $_[2];
  my $xOutput_s  = "";
  my $xMainRef_ph;

  # start html <head>
  $xOutput_s .= "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\">\n";
  $xOutput_s .= "<html>\n" .
                "  <head>\n" .
                "    <meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">\n" .
                "    <title>CMP Configuration</title>\n" .
                "    <style type=\"text/css\">\n" .
                "      body              { background-color:#EEEEEE; margin-left:100px; }\n" .
                "      *                 { color:black; }\n" .
                "      tr                { background-color:#EEEEEE; } /* grey */\n" .
                "      tr[status=yes]    { background-color:#CCFFCC; } /* green */\n" .
                "      tr[status=unused] { background-color:#DDDD99; } /* yellow */\n" .
                "      tr[status=faulty] { background-color:#FFCCCC; } /* red */\n" .
                "      td                { background-color:#EEEEEE; } /* grey */\n" .
                "      td[status=yes]    { background-color:#CCFFCC; } /* green */\n" .
                "      td[status=unused] { background-color:#DDDD99; } /* olive */\n" .
                "      td[status=faulty] { background-color:#FFCCCC; } /* red */\n" .
                "      .oben-links       { background-color:#CCCCCC; }\n" .
                "      .oben             { vertical-align:top; background-color:#CCCCCC; }\n" .
                "      .mitte            { vertical-align:middle; background-color:#CCCCCC; }\n" .
                "    </style>\n".
                "  </head>\n";

  # create outer table containing menue structure
  $xOutput_s .= "  <!-- outer table for menue structure -->\n"
              . "  <table border=\"0\" cellspacing=\"10\" cellpadding=\"20\" frame=\"void\">\n"
              . "   <caption class=\"oben-links\">rba_Gtm reports ($locGtm_ph->{CpuType}{Type})</caption>\n"
              . "    <tr>\n";
  $xOutput_s .= GenerateNavigationColumn();
  $xOutput_s .= "<td> <!-- begin: report column -->\n";

  # start html <body>
  $xOutput_s .= "  <body>\n";
  $xOutput_s .= "  <h4>CMP Configuration</h4>";
  $xOutput_s .= "  <table border=\"1\">\n" .
                "    <caption>List of all configured CMP channels</caption>\n";
  $xOutput_s .= "    <tr>\n";
  # now loop through all Pb variants to genetate a row for each variant
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xMain_ph->{Pb}})
  {
    $xOutput_s .= "      <th width=\"300\">$PbVar_s</th>\n";
  }
  $xOutput_s .= "    </tr>\n";
  $xOutput_s .= "    <tr>\n";
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xMain_ph->{Pb}})
  {
    $xOutput_s .= "      <td>\n";
    # now check if there is a CMP unit configured in this Pb variant
    foreach my $idCmp_s (sort {$a cmp $b} keys %{$xCmpOut_ph})
    {
      if ($xCmpOut_ph->{$idCmp_s}{$PbVar_s} ne "NULL_PTR")
      {
        my $idCmp1_s = $xMain_ph->{Pb}{$PbVar_s}{Cmp}{$idCmp_s}{Id1};
        my $idCmp2_s = $xMain_ph->{Pb}{$PbVar_s}{Cmp}{$idCmp_s}{Id2};
        my $Type     = "AWBC";
        $Type = "TWBC" if ($xMain_ph->{Pb}{$PbVar_s}{Cmp}{$idCmp_s}{Type} eq "Tom");
        my $Idx      = $xMain_ph->{Pb}{$PbVar_s}{Cmp}{$idCmp_s}{Idx};
        $Idx -= 12 if ($xMain_ph->{Pb}{$PbVar_s}{Cmp}{$idCmp_s}{Type} eq "Tom");
        my $lenCmp   = length($idCmp_s);
        my $lenSrc   = length($idCmp1_s);
        $lenSrc      = length($idCmp2_s) if (length($idCmp2_s) > $lenSrc);
        my $rest1    = abs(length($idCmp1_s) - $lenSrc);
        my $rest2    = abs(length($idCmp2_s) - $lenSrc);
        my $fill     = $lenCmp - 8;
        $fill--    if ($Idx > 9);
        $fill = 0  if ($fill < 0);
        # generate drawing
        $xOutput_s .= "        <pre>\n"
                    . "  "." " x $lenSrc."       +-"."-" x $lenCmp."-+\n"
                    . "  "." " x $lenSrc."       | <b>$Type$Idx</b>   "." "x$fill." |\n"
                    . "+-"."-" x $lenSrc."-+     +-"."-" x $lenCmp."-+\n"
                    . "| $idCmp1_s"." "x $rest1." |-----+ "." " x $lenCmp." |\n"
                    . "+-"."-" x $lenSrc."-+     | "." " x $lenCmp." |\n"
                    . "  "." " x $lenSrc."       | $idCmp_s |\n"
                    . "+-"."-" x $lenSrc."-+     | "." " x $lenCmp." |\n"
                    . "| $idCmp2_s"." "x $rest2." |-----+ "." " x $lenCmp." |\n"
                    . "+-"."-" x $lenSrc."-+     +-"."-" x $lenCmp."-+\n"
                    . "        </pre>\n";
      }
    }
    $xOutput_s .= "      </td>\n";
  }
  $xOutput_s .= "    </tr>\n";
  $xOutput_s .= "  </table>\n";
  $xOutput_s .= "    </body>\n" .
                "      </td> <!-- end: report column --> \n" .
                "    </tr>  <!-- single row of outer table -->\n" .
                "  </table> <!-- outer table for menue structure -->\n\n" .
                "</html>\n";
}


sub GenerateCmuHtmlReport()
{
  my $xClockOut_ph = $_[0];
  my $locGtm_ph  = $_[1];
  my $xMain_ph   = $_[2];
  my $xOutput_s  = "";
  my $xMainRef_ph;
  my $Sysclk_s     = $xClockOut_ph->{CMU}{GCLK}{SysClk};
  my $Gclk_s       = $xClockOut_ph->{CMU}{GCLK}{Gclk};

  # start html <head>
  $xOutput_s .= "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\">\n";
  $xOutput_s .= "<html>\n" .
                "  <head>\n" .
                "    <meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">\n" .
                "    <title>Clock Bus System Configuration</title>\n" .
                "    <style type=\"text/css\">\n" .
                "      body              { background-color:#EEEEEE; margin-left:100px; }\n" .
                "      *                 { color:black; }\n" .
                "      tr                { background-color:#EEEEEE; } /* grey */\n" .
                "      tr[status=yes]    { background-color:#CCFFCC; } /* green */\n" .
                "      tr[status=unused] { background-color:#DDDD99; } /* yellow */\n" .
                "      tr[status=faulty] { background-color:#FFCCCC; } /* red */\n" .
                "      td                { background-color:#EEEEEE; } /* grey */\n" .
                "      td[status=yes]    { background-color:#CCFFCC; } /* green */\n" .
                "      td[status=active] { background-color:#CCFFCC; } /* green */\n" .
                "      td[status=unused] { background-color:#DDDD99; } /* olive */\n" .
                "      td[status=inactive] { background-color:#DDDD99; } /* olive */\n" .
                "      td[status=faulty] { background-color:#FFCCCC; } /* red */\n" .
                "      .oben-links       { background-color:#CCCCCC; }\n" .
                "      .oben             { vertical-align:top; background-color:#CCCCCC; }\n" .
                "      .mitte            { vertical-align:middle; background-color:#CCCCCC; }\n" .
                "    </style>\n".
                "  </head>\n";

  # create outer table containing menue structure
  $xOutput_s .= "  <!-- outer table for menue structure -->\n"
              . "  <table border=\"0\" cellspacing=\"10\" cellpadding=\"20\" frame=\"void\">\n"
              . "   <caption class=\"oben-links\">rba_Gtm reports ($locGtm_ph->{CpuType}{Type})</caption>\n"
              . "    <tr>\n";
  $xOutput_s .= GenerateNavigationColumn();
  $xOutput_s .= "      <td> <!-- begin: report column -->\n";

  # start html <body>
  $xOutput_s .= "      <body>\n";
  $xOutput_s .= "        <h3>Clock Bus System Configuration</h3>\n" .
                "        <h4>GTM Global Clock</h4>\n";
  $xOutput_s .= "        <table border=\"0\">\n" .
                "          <tr>\n" .
                "            <td>\n" .
                "              <table border=\"0\">\n" .
                "                <tr>\n" .
                "                  <td>GTM Input Frequency:</td><td align=\"right\">$xClockOut_ph->{CMU}{GCLK}{SysClk} Hz</td>\n" .
                "                </tr>\n" .
                "                <tr>\n" .
                "                  <td>GTM GCLK Frequency:</td><td align=\"right\">$xClockOut_ph->{CMU}{GCLK}{Gclk} Hz</td>\n" .
                "                </tr>\n" .
                "                <tr>\n" .
                "                  <td>fractional divider settings:</td><td>NUM = $xClockOut_ph->{CMU}{GCLK}{NUM}, DEN = $xClockOut_ph->{CMU}{GCLK}{DEN}</td>\n" .
                "                </tr>\n" .
                "              </table>\n" .
                "            </td>\n" .
                "            <td> </td>\n" .
                "          </tr>\n" .
                "        </table>\n";
  # chapter TBU configuration
  $xOutput_s .= "        <h4>TBU Configuration</h4>\n";
  $xOutput_s .= "        <table border=\"1\">\n";
  # loop through all TBU modlues
  for my $idxTbu ( 0 .. ($locGtm_ph->{TBU}{Modules}-1) )
  {
    my $TsXEnbl = $xMain_ph->{General}{"Ts${idxTbu}Enbl"};
    my $TsXMode = $xMain_ph->{General}{"Ts${idxTbu}Mode"};
    my $TsXSrc  = "-";
    my $stEnbl_s = "disabled";
    $TsXSrc = "CMU_CLK".$xMain_ph->{General}{"Ts${idxTbu}Src"} if ($TsXMode ne "none");
    $stEnbl_s = "enabled" if  ($TsXEnbl == 1);
    # generate table, TBU0 needs special treatment due to different text output
    if ($idxTbu == 0)
    {
      if ($TsXMode ne "none")
      {
        $xOutput_s .= "          <tr>\n" .
                      "            <td>TBU_CH$idxTbu source:<br>TBU_TS0x resolution:</td><td align=\"left\">$TsXSrc<br>Bits 26 .. 3</td><td>$stEnbl_s</td>\n" .
                      "          </tr>\n" if ($TsXMode == 1);
        $xOutput_s .= "          <tr>\n" .
                      "            <td>TBU_CH$idxTbu source:<br>TBU_TS0x resolution:</td><td align=\"left\">$TsXSrc<br>Bits 23 .. 0</td><td>$stEnbl_s</td>\n" .
                      "          </tr>\n" if ($TsXMode == 0);
      }
      else
      {
        $xOutput_s .= "          <tr>\n" .
                      "            <td>TBU_CH$idxTbu source:</td><td align=\"right\">$TsXSrc</td><td>$stEnbl_s</td>\n" .
                      "          </tr>\n";
      }
    }
    else
    {
      if ($TsXMode ne "none")
      {
        $xOutput_s .= "          <tr>\n" .
                      "            <td>TBU_CH$idxTbu source:<br>TBU_TS0$idxTbu mode:</td><td align=\"left\">$TsXSrc<br>forward backward counter</td><td>$stEnbl_s</td>\n" .
                      "          </tr>\n" if ($TsXMode == 1);
        $xOutput_s .= "          <tr>\n" .
                      "            <td>TBU_CH$idxTbu source:<br>TBU_TS0$idxTbu mode:</td><td align=\"left\">$TsXSrc<br>free running counter</td><td>$stEnbl_s</td>\n" .
                      "          </tr>\n" if ($TsXMode == 0);
      }
      else
      {
        $xOutput_s .= "          <tr>\n" .
                      "            <td>TBU_CH$idxTbu source:</td><td align=\"right\">$TsXSrc</td><td>$stEnbl_s</td>\n" .
                      "          </tr>\n";
      }
    }
  }
  $xOutput_s .= "        </table>\n";
  # chapter CMU configuration
  $xOutput_s .= "        <h4>CMU Configuration</h4>\n";
  $xOutput_s .= "        <table border=\"1\">\n";
  $xOutput_s .= "          <tr><td>Clock Source</td><td>Frequency</td><td>Status</td></tr>\n";
  # now loop through all CMP lines
  for my $idxClk_s (0 .. 7)
  {
    my $time      = $xClockOut_ph->{CMU}{CLK}{$idxClk_s}{Tns};
    my $deviation = $xClockOut_ph->{CMU}{CLK}{$idxClk_s}{Dvtn};
    my $divider   = 1 + $xClockOut_ph->{CMU}{CLK}{$idxClk_s}{CTRL};
    my $frequency = $Gclk_s / $divider;
    my $status    = "inactive";

    # DPLL connected lines
    if ($time eq "DPLL")
    {
      $frequency = "DPLL";
      $deviation = "na";
    }
    # set status
    $status = "active" if ($time ne "0");

    $xOutput_s .= "          <tr>\n" .
                  "            <td><pre>CMU_CLK$idxClk_s</pre></td>\n" .
                  "            <td><pre>Freq[Hz]:  $frequency<br>".
                                       "T[ns]:     $time<br>".
                                       "Divider:   $divider<br>".
                                       "Dev:       $deviation";
    if ( ($deviation eq "0") || ($deviation eq "na") )
    {
      $xOutput_s .= "</td>\n";
    }
    else
    {
      $xOutput_s .= "<br>f_in[Hz]:  $xClockOut_ph->{CMU}{CLK}{$idxClk_s}{f_in}</pre></td>\n";
    }
    $xOutput_s .= "            <td status=\"$status\"><pre>$status</pre></td>\n" .
                  "          </tr>\n";
  }
  $xOutput_s .= "        </table>\n";
  # chapter FXCLK configuration
  $xOutput_s .= "        <h4>FXCLK Configuration</h4>\n";
  $xOutput_s .= "        <P>selected FXCLK source is: CMU_CLK" . ($xClockOut_ph->{CMU}{FXCLK}-1) . "</P>\n";

  # chapter ECLK configuration
  $xOutput_s .= "        <!-- chapter ECLK configuration -->\n";
  $xOutput_s .= "        <h4>ECLK Configuration</h4>\n";
  $xOutput_s .= "        <table border=\"1\">\n"
             .  "          <tr>\n"
             .  "            <tr><th colspan=\"40\">ECLK</th></tr>\n" ;
  # now loop through all Pb variants to genetate a row for each variant
  my $numPb_s = 0;
  $xOutput_s .= "            <tr>";
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xClockOut_ph->{Pb}})
  {
    $numPb_s++;
    $xOutput_s .= "<td colspan=\"3\">$PbVar_s</td>";
    # avoid gegerating a blank row at the end
    last if ($numPb_s == $locGtm_ph->{Num}{Pb});
    $xOutput_s .= "<td><!--blank--> </td>";
  }
  $xOutput_s .= "</tr>\n";
  # generate headlines, three for each Pb variant
  $numPb_s = 0;
  $xOutput_s .= "            <tr>";
  foreach my $PbVar_s (sort {$a cmp $b} keys %{$xClockOut_ph->{Pb}})
  {
    $numPb_s++;
    $xOutput_s .= "<td>Channel</td><td>Frequency</td><td>Status</td>";
    # avoid gegerating a blank row at the end
    last if ($numPb_s == $locGtm_ph->{Num}{Pb});
    $xOutput_s .= "<td><!--blank--> </td>";
  }
  $xOutput_s .= "</tr>\n";
  $xOutput_s .= "          </tr>\n";
  # now check if the cells were configured, else generate default entries
#  $xOutput_s .= "          <tr>\n";
  for my $idxEclk_s (0 .. ($locGtm_ph->{EXTCLK}{Outputs}-1))
  {
    $numPb_s = 0;
    $xOutput_s .= "          <tr>\n";
    # loop through all existing ECLKs
    foreach my $PbVar_s (sort {$a cmp $b} keys %{$xClockOut_ph->{Pb}})
    {
      my $NUM =    $xClockOut_ph->{Pb}{$PbVar_s}{ECLK}{$idxEclk_s}{NUM};
      my $DEN =    $xClockOut_ph->{Pb}{$PbVar_s}{ECLK}{$idxEclk_s}{DEN};
      my $Dev =    $xClockOut_ph->{Pb}{$PbVar_s}{ECLK}{$idxEclk_s}{Dev};
      my $freq =   0;
      my $status = "active";
      $numPb_s++;
      $freq   = ($Sysclk_s * $DEN) / (2 * $NUM) if ($NUM != 0);
      $status = "inactive" if (($NUM == 0) && ($DEN == 0));

      $xOutput_s .= "            <td status=\"$status\"><pre>ECLK$idxEclk_s</pre></td>\n"
                 .  "            <td status=\"$status\"><pre>$freq Hz<br>NUM:   $NUM<br>DEN:   $DEN<br>Dev:   $Dev</pre></td>\n"
                 .  "            <td status=\"$status\"><pre>$status</pre></td>\n";
      last if ($numPb_s == $locGtm_ph->{Num}{Pb});
      $xOutput_s .= "            <td><!--blank--> </td>";
    }
    $xOutput_s .= "          </tr>\n";
  }
  $xOutput_s .= "        </table>\n";

  # chapter global settings
  $xOutput_s .= "        <h4>Global settings</h4>\n";
  $xOutput_s .= "        <P>DET is: switched off<br>"                if ($xMain_ph->{General}{ActErrDet} == 0);
  $xOutput_s .= "        <P>DET is: switched on<br>"                 if ($xMain_ph->{General}{ActErrDet} == 1);
  $xOutput_s .= "        RF_PROT is: switched on by default<br>"  if ($xMain_ph->{General}{ForcInt} == 0);
  $xOutput_s .= "        RF_PROT is: switched off<br>"            if ($xMain_ph->{General}{ForcInt} == 1);
  $xOutput_s .= "        AEI_STATUS is: passed to controller<br>" if ($xMain_ph->{General}{MskWrRsp} == 0);
  $xOutput_s .= "        AEI_STATUS is: supressed<br>"            if ($xMain_ph->{General}{MskWrRsp} == 1);
  # finish document
  $xOutput_s .= "      </body>\n" .
                "      </td> <!-- end: report column --> \n" .
                "    </tr>  <!-- single row of outer table -->\n" .
                "  </table> <!-- outer table for menue structure -->\n\n" .
                "</html>\n";
}


#----------------------------------------------------------------------------------------------------------------------
# ExtractPostBuildName: Extracts the individual name from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: post build dataset name [IN]
#
# Example:
# Input:   "rba_Gtm_Config_4cyl" or "rba_Gtm_Config"
# Returns: The name suffix or "" if name is correct, otherwise conf process exits.
#----------------------------------------------------------------------------------------------------------------------
sub ExtractPostBuildName
{
  my $DataSetName_s  = $_[0];
  my $PBName_s;

  if ($DataSetName_s =~ /^rba_Gtm_Config$/)
  {
      $PBName_s = "";
  }
  elsif ($DataSetName_s =~ /^rba_Gtm_Config(_.+)$/)
  {
      $PBName_s = $1;
  }
  else
  {
      conf_process::Exit( "ERROR: $DataSetName_s is not a valid PostBuild configuration name!\n".
                          "Valid names are: rba_Gtm_Config or rba_Gtm_Config_<PostbuildName>");
  }

  return $PBName_s;
}


####################################################################################################
# Anonymous function
####################################################################################################
{
  1;
}

__END__
