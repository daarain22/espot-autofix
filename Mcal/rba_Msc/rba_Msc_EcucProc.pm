#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************

package rba_Msc_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;



#-----------------------------------------------------------------------------------------------------------------------
# Get constant configuration
#-----------------------------------------------------------------------------------------------------------------------
sub GetConCfg
{
  my %xCfg_ch =
  (
    UsLen =>
    {
       0 => { Typ => "N/A",     NrStopBits => 0},
      12 => { Typ => "Data",    NrStopBits => 2},
      13 => { Typ => "Data",    NrStopBits => 3},
      16 => { Typ => "AdrData", NrStopBits => 2},
      17 => { Typ => "AdrData", NrStopBits => 3},
    },
    UsPar =>
    {
      "EVEN" => 0,
      "ODD"  => 1,
    },
    UsDiv =>
    {
        0 => defined,   # upstream channel disabled
        2 => defined,   # upstream baud rate = downstream baud rate /   2
        4 => defined,   # upstream baud rate = downstream baud rate /   4
        8 => defined,   # upstream baud rate = downstream baud rate /   8
       16 => defined,   # upstream baud rate = downstream baud rate /  16
       32 => defined,   # upstream baud rate = downstream baud rate /  32
       64 => defined,   # upstream baud rate = downstream baud rate /  64
      128 => defined,   # upstream baud rate = downstream baud rate / 128
    },
  );

  return(\%xCfg_ch);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get on or off
#-----------------------------------------------------------------------------------------------------------------------
sub GetOnOff
{
  my %strOnOff_ch = (0 => "off", 1 => "on");

  return($strOnOff_ch{$_[0]});
}



#-----------------------------------------------------------------------------------------------------------------------
# Get STD_ON or STD_OFF
#-----------------------------------------------------------------------------------------------------------------------
sub GetStdOnOff
{
  my %strStdOnOff_ch = (0 => "STD_OFF", 1 => "STD_ON");

  return($strStdOnOff_ch{$_[0]});
}



#-----------------------------------------------------------------------------------------------------------------------
# Get machine family
#-----------------------------------------------------------------------------------------------------------------------
sub GetMachineFam
{
  my $ecucMcu_ph = conf_process::Pop("Mcu");
  my $xMachineFam_s;

  if (   (exists($ecucMcu_ph->{McuRbCpuInformation}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content})))
  {
    $xMachineFam_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of rba_Msc: CPU info (machine family) not found.");
  }

  return($xMachineFam_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get machine type
#-----------------------------------------------------------------------------------------------------------------------
sub GetMachineType
{
  my $ecucMcu_ph = conf_process::Pop("Mcu");
  my $xMachineType_s;

  if (   (exists($ecucMcu_ph->{McuRbCpuInformation}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content})))
  {
    $xMachineType_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of rba_Msc: CPU info (machine type) not found.");
  }

  return($xMachineType_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to forward configuration info
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#-----------------------------------------------------------------------------------------------------------------------
sub Forward
{
  my $strPathCSources_s = $_[1][0];
  my $strPathCHeaders_s = $_[1][1];
  my $strPathReports_s  = $_[1][6];
  my $strPathSelf_s     = $_[2];

  #---------------------------------------------------------------------------------------------------------------------
  # require HW dependent Perl modules depending on machine family type

  {
    # get machine family
    my $xMachineFam_s = GetMachineFam();

    if ($xMachineFam_s eq "MCU_RB_IFX_UC1")
    {
      # require IFX extension Perl module
      # -> interfaces of the extension Perl module can be called using the syntax rba_Msc_Ext::...
      require($strPathSelf_s . "rba_Msc_ExtIfx.pm");
    }
    elsif ($xMachineFam_s eq "MCU_RB_JDP_UC1")
    {
      # require JDP extension Perl module
      # -> interfaces of the extension Perl module can be called using the syntax rba_Msc_Ext::...
      require($strPathSelf_s . "rba_Msc_ExtJdp.pm");
    }
    else
    {
      conf_process::Exit("ERROR in configuration script of rba_Msc: Machine family type $xMachineFam_s not supported.");
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # get configuration
  (my $xCfg_ph, my $xGlbCfg_ph) = EvlCfg();

  #---------------------------------------------------------------------------------------------------------------------
  # check if configuration is not present
  if ($xGlbCfg_ph->{ConfigIsPresent} == 0)
  {
    # there is no configuration present
    # -> there is nothing to forward
    return();
  }

  #---------------------------------------------------------------------------------------------------------------------
  # forward output connections to GTM
  {
    my @xGtmCfg_a = ();

    # loop over all post build variants
    # -> sorting is done to get a defined forwarding sequence to GTM (might not be required but does not harm)
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      my @xGtmTomCfg_a = ();

      # loop over all signal short names of the current post build variant
      # -> sorting is done to get a defined forwarding sequence to GTM (might not be required but does not harm)
      foreach my $strSig_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{Sigs}})))
      {
        my $xSig_ph     = $xCfg_ph->{$ecucPbCfg_s}{Sigs}{$strSig_s};
        my $strDev_s    = $xSig_ph->{Dev};
        my $strHwUnit_s = rba_Msc_Ext::GetEfcHwUnit($xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s}{HwUnit});

        # check if output connection needs to be forwarded to GTM
        if ($xSig_ph->{Src} =~ m/PWMOUT/)
        {
          my %xGtmTomCfg_h = ();

          # add signal name to hash to be forwarded
          if (defined($xSig_ph->{AltvGtm}))
          {
            # since alternative GTM signal is present use it
            $xGtmTomCfg_h{rba_Gtm_Tom__KEY}{content} = $xSig_ph->{AltvGtm};
          }
          else
          {
            # no alternative GTM signal found -> use MSC signal name
            $xGtmTomCfg_h{rba_Gtm_Tom__KEY}{content} = $strSig_s;
          }

          # loop over all bits assigned to current signal
          foreach my $xBit_s (sort(map($_->{GtmBit}, @{$xSig_ph->{TrltBits}})))
          {
            # add output connection to hash to be forwarded
            push(@{$xGtmTomCfg_h{rba_Gtm_Tom_5_OutpConn}}, { content => $strHwUnit_s . "_" . $xBit_s });
          }

          # add GTM TOM config to list of configs
          push(@xGtmTomCfg_a, \%xGtmTomCfg_h);
        }
      }

      # check if data for forwarding is present
      if (scalar(@xGtmTomCfg_a) > 0)
      {
        # add GTM config to list of configs
        push(@xGtmCfg_a, {rba_Gtm_Config__KEY => {content => "rba_Gtm_Config"
                                                           . GetPbCfgVrnt("rba_Msc_ConfigSet", $ecucPbCfg_s)},
                          rba_Gtm_Tom         => \@xGtmTomCfg_a});
      }
    }

    # check if data for forwarding is present
    if (scalar(@xGtmCfg_a) > 0)
    {
      # forward signal output connections to GTM
      conf_process::Push(
        "rba_Msc",
        ["rba_Gtm"],
        {
          rba_Gtm__KEY => { content => "rba_Gtm"},
          rba_Gtm_Config => \@xGtmCfg_a
        },
        '/RB/RBA/rba_Gtm/EcucModuleDefs'
      );
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # forward HW dependent stuff

  rba_Msc_Ext::FwdHwDpdt($xCfg_ph, $xGlbCfg_ph);
}



#-----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#-----------------------------------------------------------------------------------------------------------------------
sub Generate
{
  my $strPathCSources_s = $_[1][0];
  my $strPathCHeaders_s = $_[1][1];
  my $strPathReports_s  = $_[1][6];
  my $strPathSelf_s     = $_[2];

  #---------------------------------------------------------------------------------------------------------------------
  # require HW dependent Perl modules depending on machine family type

  {
    # get machine family
    my $xMachineFam_s = GetMachineFam();

    if ($xMachineFam_s eq "MCU_RB_IFX_UC1")
    {
      # require IFX extension Perl module
      # -> interfaces of the extension Perl module can be called using the syntax rba_Msc_Ext::...
      require($strPathSelf_s . "rba_Msc_ExtIfx.pm");
    }
    elsif ($xMachineFam_s eq "MCU_RB_JDP_UC1")
    {
      # require JDP extension Perl module
      # -> interfaces of the extension Perl module can be called using the syntax rba_Msc_Ext::...
      require($strPathSelf_s . "rba_Msc_ExtJdp.pm");
    }
    else
    {
      conf_process::Exit("ERROR in configuration script of rba_Msc: Machine family type $xMachineFam_s not supported.");
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # get configuration
  (my $xCfg_ph, my $xGlbCfg_ph) = EvlCfg();

  #---------------------------------------------------------------------------------------------------------------------
  # check if configuration is not present
  if ($xGlbCfg_ph->{ConfigIsPresent} == 0)
  {
    # generate empty files to reflect the missing MSC configuration
    # -> these files must be generated because they are specified as output artifacts in the static BAMF

    my $strContent_s = <<EOT;
/*
 ***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************

 This file has intentionally no active content because there seems to be no MSC configuration.
 To have content in this file configure at least one MSC device and connect it to a HW unit and chip select.
*/
EOT

    # generate empty files
    conf_process::GenerateFile($strPathCHeaders_s . "rba_Msc_Cfg_Prv.h",  $strContent_s);
    conf_process::GenerateFile($strPathCSources_s . "rba_Msc_PBcfg.c",    $strContent_s);
    conf_process::GenerateFile($strPathReports_s .  "rba_Msc_Report.txt", $strContent_s);

    # generate config header with basic content
    # -> add types used by other with default setting
    conf_process::GenerateFile(
      $strPathCHeaders_s . "rba_Msc_Cfg.h",
      $strContent_s
      . "\n"
      . "#ifndef RBA_MSC_CFG_H\n"
      . "#define RBA_MSC_CFG_H\n"
      . "\n"
      . "// enum type for post build initialization\n"
      . "typedef enum\n"
      . "{\n"
      . "    rba_Msc_Cfg_nrPbCfg_e\n"
      . "} rba_Msc_ConfigType;\n"
      . "\n"
      . "// type def for MSC command index\n"
      . "typedef uint8 rba_Msc_idxCmd_tuo;\n"
      . "\n"
      . "// type def for MSC command value\n"
      . "typedef uint8 rba_Msc_xCmdVal_tuo;\n"
      . "\n"
      . "// type def for MSC signal index\n"
      . "typedef uint8 rba_Msc_idxSig_tuo;\n"
      . "\n"
      . "#endif\n"
    );

    return();
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate rba_Msc_Cfg.h
  {
    my $strTmpltFile_s = "rba_Msc_Cfg.ht";
    my $strGenFile_s   = "rba_Msc_Cfg.h";
    my $strContent_s;

    conf_process::Log("Loading template file \"$strTmpltFile_s\".");

    open(TMPLT, '<' . $strPathSelf_s . $strTmpltFile_s)
      or conf_process::Exit("ERROR in configuration script of rba_Msc: Template file \"$strTmpltFile_s\" not found.");
    {
      # read entire file at once
      local $/;
      $strContent_s = <TMPLT>;
    }
    close(TMPLT);

    #-------------------------------------------------------------------------------------------------------------------
    # generate general macros
    {
      my $strCode_s = "// general macros\n";

      # add macro to enable all MSC code, because MSC configuration is present
      $strCode_s .= "#define RBA_MSC_CFG_MSC_IS_CONFIGURED\n";

      # add macros for DET, asynchronous mode and monitoring level
      $strCode_s .= GetMacro("RBA_MSC_CFG_DEV_ERR_DET", GetStdOnOff($xGlbCfg_ph->{DevErrDet}));
      $strCode_s .= GetMacro("RBA_MSC_CFG_ASYNC_MODE",  GetStdOnOff($xGlbCfg_ph->{EnaAsyncMode}));
      $strCode_s .= GetMacro("RBA_MSC_CFG_MON_LVL",     $xGlbCfg_ph->{MonLvl} . "u");

      # add macro with maximum number of upstream frames
      $strCode_s .= GetMacro("RBA_MSC_CFG_NR_US_FRMS_ALL_MAX", $xGlbCfg_ph->{MaxNrUsFrmsAll} . "u");

      # add macro with number of priority levels
      # -> the hash key PrioMax contains the maximum priority used in the system
      # -> as priority starts at 0 (used as array index) the number of priorities is the maximum priority + 1
      $strCode_s .= GetMacro("RBA_MSC_CFG_NR_PRIO_MAX", ($xGlbCfg_ph->{PrioMax} + 1) . "u");

      # add 64 bit extension macro if enabled
      if ($xGlbCfg_ph->{Ena64Bit})
      {
        $strCode_s .= "#define RBA_MSC_CFG_ENA_64_BIT_EXTN\n";
      }

      # add macro for monitoring of maximum command latency if enabled
      if ($xGlbCfg_ph->{EnaMonMaxCmdLtcy})
      {
        $strCode_s .= "#define RBA_MSC_CFG_MON_MAX_CMD_LTCY\n";
      }

      $strContent_s =~ s/<\/RBA_MSC_GNRL_MACROS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate HW unit IDs
    {
      my $strCode_s = "// HW unit IDs\n";

      # sort by HW unit ID to get a defined order in the generated code
      foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                    keys(%{$xGlbCfg_ph->{HwUnits}})))
      {
        $strCode_s .= GetMacro("RBA_MSC_CFG_HWUNIT_" . $strHwUnit_s, $xGlbCfg_ph->{HwUnits}{$strHwUnit_s} . "u");
      }

      # add macro with maximum number of HW units
      $strCode_s .= GetMacro("RBA_MSC_CFG_NR_HWUNIT_MAX",  $xGlbCfg_ph->{MaxNrHwUnits} . "u");

      $strContent_s =~ s/<\/RBA_MSC_HWUNIT_IDS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate device IDs
    {
      my $strCode_s = "// device IDs\n";

      # sort by device ID to get a defined order in the generated code
      foreach my $strDev_s (sort({$xGlbCfg_ph->{Devs}{$a} <=> $xGlbCfg_ph->{Devs}{$b}} keys(%{$xGlbCfg_ph->{Devs}})))
      {
        $strCode_s .= GetMacro("rba_MscConf_rba_Msc_Dev_" . $strDev_s, $xGlbCfg_ph->{Devs}{$strDev_s} . "u");
      }

      # add macro with maximum number of devices
      $strCode_s .= GetMacro("RBA_MSC_CFG_NR_DEV_MAX", $xGlbCfg_ph->{MaxNrDevs} . "u");

      $strContent_s =~ s/<\/RBA_MSC_DEV_IDS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate command IDs
    {
      my $strCode_s = "// command IDs\n";

      # sort by command ID to get a defined order in the generated code
      foreach my $strCmd_s (sort({$xGlbCfg_ph->{Cmds}{$a} <=> $xGlbCfg_ph->{Cmds}{$b}} keys(%{$xGlbCfg_ph->{Cmds}})))
      {
        $strCode_s .= GetMacro("rba_MscConf_rba_Msc_Cmd_" . $strCmd_s, $xGlbCfg_ph->{Cmds}{$strCmd_s} . "u");
      }

      # add macro with maximum number of commands
      $strCode_s .= GetMacro("RBA_MSC_CFG_NR_CMD_MAX", $xGlbCfg_ph->{MaxNrCmds} . "u");

      $strContent_s =~ s/<\/RBA_MSC_CMD_IDS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate signal IDs
    {
      my $strCode_s = "// signal IDs\n";

      # sort by signal ID to get a defined order in the generated code
      foreach my $strSig_s (sort({$xGlbCfg_ph->{Sigs}{$a} <=> $xGlbCfg_ph->{Sigs}{$b}} keys(%{$xGlbCfg_ph->{Sigs}})))
      {
        $strCode_s .= GetMacro("rba_MscConf_rba_Msc_Sig_" . $strSig_s, $xGlbCfg_ph->{Sigs}{$strSig_s} . "u");
      }

      # add macro with maximum number of signals
      $strCode_s .= GetMacro("RBA_MSC_CFG_NR_SIG_MAX", $xGlbCfg_ph->{MaxNrSigs} . "u");

      $strContent_s =~ s/<\/RBA_MSC_SIG_IDS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate data types (rba_Msc_ConfigType, rba_Msc_idxCmd_tuo, rba_Msc_xCmdVal_tuo, rba_Msc_idxSig_tuo)
    {
      my $strCode_s = "";

      # generate enum type for post build initialization
      $strCode_s .= "// enum type for post build initialization\n"
                  . "typedef enum\n"
                  . "{\n";

      # loop over all post build configurations
      # -> sort by post build name to get a defined order of PB data sets
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        $strCode_s .= "    rba_Msc_Cfg_${ecucPbCfg_s}_e,\n";
      }

      $strCode_s .= "    rba_Msc_Cfg_nrPbCfg_e\n"
                  . "} rba_Msc_ConfigType;\n\n";

      # generate type def for MSC command index
      # -> may be uint8 or uint16 depending on the number of commands
      $strCode_s .= "// type def for MSC command index\n"
                  . "typedef " . GetDataTypeForValue($xGlbCfg_ph->{MaxNrCmds}) . " rba_Msc_idxCmd_tuo;\n\n";

      # generate type def for MSC command value
      # -> may be uint8, uint16 or uint32 depending on command frame size
      $strCode_s .= "// type def for MSC command value\n"
                  . "typedef " . GetDataTypeForBitNr($xGlbCfg_ph->{MaxLenCmd}) . " rba_Msc_xCmdVal_tuo;\n\n";

      # generate type def for MSC signal index
      # -> may be uint8 or uint16 depending on the number of signals
      $strCode_s .= "// type def for MSC signal index\n"
                  . "typedef " . GetDataTypeForValue($xGlbCfg_ph->{MaxNrSigs}) . " rba_Msc_idxSig_tuo;\n\n";

      # replace generated code in template
      $strContent_s =~ s/<\/RBA_MSC_TYPE_DEFS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate extern declarations for PB configuration structures
    {
      my $strCode_s = "#define  RBA_MSC_START_SEC_CONST_SLOW_UNSPECIFIED\n"
                    . "#include \"rba_Msc_Cfg_MemMap.h\"\n";

      # loop over all post build configurations
      # -> sort by post build name to get reproducible code
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        $strCode_s .= "extern const rba_Msc_ConfigType $ecucPbCfg_s;\n"
      }

      $strCode_s .= "#define  RBA_MSC_STOP_SEC_CONST_SLOW_UNSPECIFIED\n"
                  . "#include \"rba_Msc_Cfg_MemMap.h\"\n";

      $strContent_s =~ s/<\/RBA_MSC_EXPORTS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate redefinition macro required for PostBuildSelectable configuration approach according to AR4.2.1
    {
      my $strCode_s =
        "// redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1\n";

      # get all post build configurations
      # -> sort by post build name to get reproducible code
      my @ecucPbCfg_a = sort(keys(%{$xCfg_ph}));

      # check if only 1 post build configuration is available
      # -> at this point it is ensured that at least 1 post build configuration is available
      if (scalar(@ecucPbCfg_a) == 1)
      {
        # special treatment in case only 1 post build configuration is available
        # -> do not add the predefined variant short name
        $strCode_s .= GetMacro("rba_Msc_Config", $ecucPbCfg_a[0]);
      }
      else
      {
        # loop over all post build configurations
        # -> sort is already applied to array
        foreach my $ecucPbCfg_s (@ecucPbCfg_a)
        {
          $strCode_s .= GetMacro("rba_Msc_Config" . GetPbCfgVrnt("rba_Msc_ConfigSet", $ecucPbCfg_s), $ecucPbCfg_s);
        }
      }

      $strContent_s =~ s/<\/RBA_MSC_PBCFG_REDEF\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # write the filled in template to the output file

    conf_process::Log("Writing generated file \"$strGenFile_s\".");
    conf_process::GenerateFile($strPathCHeaders_s . $strGenFile_s, $strContent_s);
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate rba_Msc_Cfg_Prv.h
  {
    my $strTmpltFile_s = "rba_Msc_Cfg_Prv.ht";
    my $strGenFile_s   = "rba_Msc_Cfg_Prv.h";
    my $strContent_s;

    conf_process::Log("Loading template file \"$strTmpltFile_s\".");

    open(TMPLT, '<' . $strPathSelf_s . $strTmpltFile_s)
      or conf_process::Exit("ERROR in configuration script of rba_Msc: Template file \"$strTmpltFile_s\" not found.");
    {
      # read entire file at once
      local $/;
      $strContent_s = <TMPLT>;
    }
    close(TMPLT);

    #-------------------------------------------------------------------------------------------------------------------
    # generate ISR wrapper prototypes
    # -> they are only needed if asynchronous mode is enabled
    if ($xGlbCfg_ph->{EnaAsyncMode})
    {
      my $strCode_s = "#define  RBA_MSC_START_SEC_CODE_FAST\n"
                    . "#include \"rba_Msc_Cfg_MemMap.h\"\n";

      # loop over all HW units globally configured
      # -> sort by assigned index to get reproducable code
      foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                    keys(%{$xGlbCfg_ph->{HwUnits}})))
      {
        # get HW unit number from HW unit name
        my $nrHwUnit_s = GetNrHwUnit($strHwUnit_s);

        # add prototype for ISR wrapper
        $strCode_s .= "extern void rba_Msc_HwUnit${nrHwUnit_s}_Isr_Proc(void);\n";
      }

      $strCode_s .= "#define  RBA_MSC_STOP_SEC_CODE_FAST\n"
                  . "#include \"rba_Msc_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s =~ s/<\/RBA_MSC_ISR_WRP\/>/$strCode_s/;
    }
    else
    {
      my $strCode_s = "// -> not present since asynchronous mode is not enabled\n";

      # put generated code into template
      $strContent_s =~ s/<\/RBA_MSC_ISR_WRP\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate extern declartions for notification functions
    {
      my $strCode_s = "";

      foreach my $strNotif_s (GetAllNotif($xCfg_ph))
      {
        $strCode_s .= "extern void $strNotif_s(void);\n";
      }

      if ($strCode_s eq "")
      {
        $strCode_s = "// -> there are no notification functions configured\n";
      }

      $strContent_s =~ s/<\/RBA_MSC_EXT_NOTIF\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # add HW dependent header
    $strContent_s = rba_Msc_Ext::GenHwDpdtHeader($strContent_s, $xCfg_ph, $xGlbCfg_ph);

    # write the filled in template to the output file
    conf_process::Log("Writing generated file \"$strGenFile_s\".");
    conf_process::GenerateFile($strPathCHeaders_s . $strGenFile_s, $strContent_s);
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate rba_Msc_PBcfg.c
  {
    my $strTmpltFile_s = "rba_Msc_PBcfg.ct";
    my $strGenFile_s   = "rba_Msc_PBcfg.c";
    my $strContent_s;

    conf_process::Log("Loading template file \"$strTmpltFile_s\".");

    open(TMPLT, '<' . $strPathSelf_s . $strTmpltFile_s)
      or conf_process::Exit("ERROR in configuration script of rba_Msc: Template file \"$strTmpltFile_s\" not found.");
    {
      # read entire file at once
      local $/;
      $strContent_s = <TMPLT>;
    }
    close(TMPLT);

    #-------------------------------------------------------------------------------------------------------------------
    # generate command configuration
    {
      my $strCode_s = "#define  RBA_MSC_START_SEC_CONST_FAST_UNSPECIFIED\n"
                    . "#include \"rba_Msc_Cfg_MemMap.h\"\n"
                    . "const rba_Msc_Prv_xCmdCfg_tst rba_Msc_Prv_xCmdCfg_aacst[rba_Msc_Cfg_nrPbCfg_e]" .
                        "[RBA_MSC_CFG_NR_CMD_MAX] =\n"
                    . "{\n"
                    . "    // void                (* xCmdEndNotif_pfct)(void);\n"
                    . "    // uint8 *             xUsBuf_pu8;\n"
                    . "    // rba_Msc_xCmdVal_tuo xCmdInitVal_uo;\n"
                    . "    // uint8               nrUsFrmMax_u8;\n"
                    . "    // uint8               idxPrio_u8;\n"
                    . "    // uint8               idxDev_u8;\n"
                    . "    // uint8               idxHwUnit_u8;\n"
                    . "\n";

      # loop over all post build configurations
      # -> sort by post build name to get a defined order of PB data sets
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        $strCode_s .= "    // command configuration for post build variant $ecucPbCfg_s\n"
                    . "    {\n";

        # loop over all commands of all post build configurations
        # -> sort by command ID to get the correct order in the array of command configuration structures
        foreach my $strCmd_s (sort({$xGlbCfg_ph->{Cmds}{$a} <=> $xGlbCfg_ph->{Cmds}{$b}}
                                   keys(%{$xGlbCfg_ph->{Cmds}})))
        {
          my $idxCmd_s = $xGlbCfg_ph->{Cmds}{$strCmd_s};

          # add dummy command if the current command is not configured in this PB variant
          if (!exists($xCfg_ph->{$ecucPbCfg_s}{Cmds}{$strCmd_s}))
          {
            $strCode_s .= "        // dummy entry for command $strCmd_s (ID $idxCmd_s)"
                          . " -> not used in this post build variant\n"
                        . "        {\n"
                        . "            NULL_PTR,\n"
                        . "            NULL_PTR,\n"
                        . "            0u,\n"
                        . "            0u,\n"
                        . "            0u,\n"
                        . "            RBA_MSC_CFG_NR_DEV_MAX,\n"
                        . "            RBA_MSC_CFG_NR_HWUNIT_MAX,\n"
                        . "        },\n";
          }
          else
          {
            my $xCmd_ph     = $xCfg_ph->{$ecucPbCfg_s}{Cmds}{$strCmd_s};
            my $strDev_s    = $xCmd_ph->{Dev};
            my $strHwUnit_s = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s}{HwUnit};
            my $strNotif_s  = $xCmd_ph->{Notif};
            my $strUsBuf_s  = "NULL_PTR";

            # add & before notification pointer if its not NULL_PTR
            $strNotif_s = "&" . $strNotif_s if ($strNotif_s ne "NULL_PTR");

            # set upstream buffer if required
            $strUsBuf_s = "&rba_Msc_Prv_xUsBuf_au8[$xCmd_ph->{IdxUsBuf}u]" if ($xCmd_ph->{NrUsFrms} > 0);

            # add command configuration for the current command
            $strCode_s .= "        // command $strCmd_s (ID $idxCmd_s)\n"
                        . "        {\n"
                        . "            $strNotif_s,\n"
                        . "            $strUsBuf_s,\n"
                        . "            " . sprintf("0x%04Xu,\n", $xCmd_ph->{InitVal})
                        . "            $xCmd_ph->{NrUsFrms}u,\n"
                        . "            $xCmd_ph->{Prio}u,\n"
                        . "            rba_MscConf_rba_Msc_Dev_" . $strDev_s . ",\n"
                        . "            RBA_MSC_CFG_HWUNIT_" . $strHwUnit_s . ",\n"
                        . "        },\n";
          }
        }

        # close configuration structure of inner array
        $strCode_s .= "    },\n";
      }

      # close configuration structure of outer array
      $strCode_s .= "};\n"
                  . "#define  RBA_MSC_STOP_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"rba_Msc_Cfg_MemMap.h\"\n";


      # put generated code into template
      $strContent_s =~ s/<\/RBA_MSC_CMD_CFGS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate rba_Msc_ConfigType configuration
    {
      my $strCode_s = "#define  RBA_MSC_START_SEC_CONST_SLOW_UNSPECIFIED\n"
                    . "#include \"rba_Msc_Cfg_MemMap.h\"\n";

      # loop over all post build configurations
      # -> sort by post build name to get reproducible code
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
         $strCode_s .= "const rba_Msc_ConfigType $ecucPbCfg_s = rba_Msc_Cfg_${ecucPbCfg_s}_e;\n";
      }

      $strCode_s .= "#define  RBA_MSC_STOP_SEC_CONST_SLOW_UNSPECIFIED\n"
                  . "#include \"rba_Msc_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s =~ s/<\/RBA_MSC_PB_CFGS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate ISR wrappers
    # -> they are only needed if asynchronous mode is enabled
    if ($xGlbCfg_ph->{EnaAsyncMode})
    {
      my $strCode_s = "// ISR wrappers needed to call the same ISR code with a parameter for each HW unit\n"
                    . "#define  RBA_MSC_START_SEC_CODE_FAST\n"
                    . "#include \"rba_Msc_Cfg_MemMap.h\"\n";

      # loop over all HW units globally configured
      # -> sort by assigned index to get reproducable code
      foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                    keys(%{$xGlbCfg_ph->{HwUnits}})))
      {
        # get HW unit number from HW unit name
        my $nrHwUnit_s = GetNrHwUnit($strHwUnit_s);

        # add code for ISR wrapper
        $strCode_s .= "\n"
                    . "// ISR wrapper for $strHwUnit_s\n"
                    . "void rba_Msc_HwUnit${nrHwUnit_s}_Isr_Proc(void)\n"
                    . "{\n"
                    . "    rba_Msc_Prv_Hndlr(RBA_MSC_CFG_HWUNIT_MSC${nrHwUnit_s});\n"
                    . "}\n";
      }

      $strCode_s .= "#define  RBA_MSC_STOP_SEC_CODE_FAST\n"
                  . "#include \"rba_Msc_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s =~ s/<\/RBA_MSC_ISR_WRP\/>/$strCode_s/;
    }
    else
    {
      my $strCode_s = "// ISR wrappers not present since asynchronous mode is not enabled\n";

      # put generated code into template
      $strContent_s =~ s/<\/RBA_MSC_ISR_WRP\/>/$strCode_s/;
    }


    #-------------------------------------------------------------------------------------------------------------------
    # add HW dependent code
    $strContent_s = rba_Msc_Ext::GenHwDpdtCode($strContent_s, $xCfg_ph, $xGlbCfg_ph);

    # write the filled in template to the output file
    conf_process::Log("Writing generated file \"$strGenFile_s\".");
    conf_process::GenerateFile($strPathCSources_s . $strGenFile_s, $strContent_s);
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate report
  {
    my $strGenFile_s = "rba_Msc_Report.txt";
    my $strReport_s  = GenReport($xCfg_ph, $xGlbCfg_ph);

    # write the output file
    conf_process::Log("Writing generated file \"$strGenFile_s\".");
    conf_process::GenerateFile($strPathReports_s . $strGenFile_s, $strReport_s);
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Get macro
#-----------------------------------------------------------------------------------------------------------------------
sub GetMacro
{
  my $strMacro_s   = $_[0];
  my $strValue_s   = $_[1];
  my $strComment_s = $_[2];

  my $strReturn_s;

  if (defined($strComment_s))
  {
    $strReturn_s = sprintf("#define %-51s %-10s %s\n", $strMacro_s, $strValue_s, $strComment_s);
  }
  else
  {
    $strReturn_s = sprintf("#define %-63s %s\n", $strMacro_s, $strValue_s);
  }

  return($strReturn_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Report generation
#-----------------------------------------------------------------------------------------------------------------------
sub GenReport
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];
  my $strReport_s;

  #---------------------------------------------------------------------------------------------------------------------
  # add header to report and sequence info file

  $strReport_s = "#" x 100 . "\n"
               . "#\n"
               . "# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART\n"
               . "#\n"
               . "#" x 100 . "\n"
               . "#\n"
               . "#    __   __   ___  __\n"
               . "#   /_ / /  / /__  /    /__/\n"
               . "#  /__/ /__/ __ / /__  /  /\n"
               . "#\n"
               . "#\n"
               . "#" x 100 . "\n\n\n";

  # build header for rba_Msc report file
  $strReport_s .= "\n\n"
                . "Report file for rba_Msc\n"
                . "=" x 100 . "\n"
                . "(auto generated by configuration script rba_Msc_EcucProc.pm)\n\n\n\n\n\n";

  #---------------------------------------------------------------------------------------------------------------------
  # check if MSC handler/driver is not used

  if (!defined($xGlbCfg_ph))
  {
    $strReport_s .= "+" . "-" x 99 . "\n"
                  . "| MSC handler/driver is not configured and therefore not used\n"
                  . "+" . "-" x 99 . "\n";
  }
  else
  {
    #-------------------------------------------------------------------------------------------------------------------
    # add general configuration info to report file

    $strReport_s .= "+" . "-" x 99 . "\n"
                  . "| General configuration\n"
                  . "+" . "-" x 99 . "\n"
                  . "|\n"
                  . "| development error detection.......: " . GetOnOff($xGlbCfg_ph->{DevErrDet}) . "\n"
                  . "| asynchronous mode.................: " . GetOnOff($xGlbCfg_ph->{EnaAsyncMode}) . "\n"
                  . "| monitor maximum command latency...: " . GetOnOff($xGlbCfg_ph->{EnaMonMaxCmdLtcy}) . "\n"
                  . "| monitoring level..................: $xGlbCfg_ph->{MonLvl}\n"
                  . "|\n"
                  . "| number of post build variants.....: " . scalar(keys(%{$xCfg_ph})) . "\n"
                  . "| maximum number of HW units........: $xGlbCfg_ph->{MaxNrHwUnits}\n"
                  . "| maximum number of commands........: $xGlbCfg_ph->{MaxNrCmds}\n"
                  . "| maximum number of signals.........: $xGlbCfg_ph->{MaxNrSigs}\n"
                  . "| maximum number of devices.........: $xGlbCfg_ph->{MaxNrDevs}\n"
                  . "|\n"
                  . "+" . "-" x 99 . "\n";

    #-------------------------------------------------------------------------------------------------------------------
    # build post build specific configuration info table

    my %xOverview_h     = ();
    my %lenRowMax_h     = ();
    my %lenColMax_h     = ();
    my $lenConnRowMax_s = undef;

    # loop over all post build configurations
    # -> use sorted manner to ensure reproducable output
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      #-----------------------------------------------------------------------------------------------------------------
      # build connection overview
      {
        my @xConnOverview_a = ();

        foreach my $strHwUnit_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}})))
        {
          my @xDevList_a = sort(@{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Devs}});

          # add line separator in case this is not the first device
          push(@xConnOverview_a, "") if (scalar(@xConnOverview_a) != 0);

          push(@xConnOverview_a, "$strHwUnit_s");

          while (my $strDev_s = shift(@xDevList_a))
          {
            my $strCs_s       = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s}{Cs};
            my $strShiftReg_s = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s}{ShiftReg};

            push(@xConnOverview_a, " |");
            push(@xConnOverview_a, " +--[$strCs_s]-- $strDev_s ($strShiftReg_s)");
          }
        }

        $lenConnRowMax_s = GetLenRowMax($lenConnRowMax_s, \@xConnOverview_a);
        $lenColMax_h{$ecucPbCfg_s} = GetLenColMax($lenColMax_h{$ecucPbCfg_s}, \@xConnOverview_a);

        $xOverview_h{$ecucPbCfg_s}{Conn} = \@xConnOverview_a;
      }

      #-----------------------------------------------------------------------------------------------------------------
      # build device overview

      foreach my $strDev_s (sort(keys(%{$xGlbCfg_ph->{Devs}})))
      {
        my $idxDev_s       = $xGlbCfg_ph->{Devs}{$strDev_s};
        my @xDevOverview_a = ();

        if (exists($xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s}))
        {
          my @xCmdList_a = sort(@{$xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s}{CmdList}});
          my @xSigList_a = sort(@{$xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s}{SigList}});
          my $strTree_s  = "|";

          push(@xDevOverview_a, "(D$idxDev_s) $strDev_s");

          $strTree_s = " " if (scalar(@xSigList_a) == 0);

          if (scalar(@xCmdList_a) > 0)
          {
            push(@xDevOverview_a, " |");
            push(@xDevOverview_a, " +-- commands");
            push(@xDevOverview_a, " $strTree_s    |");

            foreach my $strCmd_s (@xCmdList_a)
            {
              push(@xDevOverview_a, " $strTree_s    +-- (C$xGlbCfg_ph->{Cmds}{$strCmd_s}) $strCmd_s");
            }
          }

          $strTree_s = " ";

          if (scalar(@xSigList_a) > 0)
          {
            push(@xDevOverview_a, " |");
            push(@xDevOverview_a, " +-- signals");
            push(@xDevOverview_a, " $strTree_s    |");

            foreach my $strSig_s (@xSigList_a)
            {
              push(@xDevOverview_a, " $strTree_s    +-- (S$xGlbCfg_ph->{Sigs}{$strSig_s}) $strSig_s");
            }
          }
        }
        else
        {
          push(@xDevOverview_a, "(D$idxDev_s) not configured");
        }

        $lenRowMax_h{$strDev_s}    = GetLenRowMax($lenRowMax_h{$strDev_s},    \@xDevOverview_a);
        $lenColMax_h{$ecucPbCfg_s} = GetLenColMax($lenColMax_h{$ecucPbCfg_s}, \@xDevOverview_a);

        $xOverview_h{$ecucPbCfg_s}{Devs}{$strDev_s} = \@xDevOverview_a;
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # add post build specific configuration info table to report file

    {
      my @xOverview_a = ();

      # loop over all post build configurations
      # -> use sorted manner to ensure reproducable output
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        my $idxRow_s = 0;
        my $lenCol_s = $lenColMax_h{$ecucPbCfg_s};

        $xOverview_a[$idxRow_s++] .= "+--" . "-" x $lenCol_s;
        $xOverview_a[$idxRow_s++] .= "|  " . " " x $lenCol_s;
        $xOverview_a[$idxRow_s++] .= sprintf("| %-*s ", $lenCol_s, $ecucPbCfg_s);
        $xOverview_a[$idxRow_s++] .= "|  " . " " x $lenCol_s;
        $xOverview_a[$idxRow_s++] .= "+==" . "=" x $lenCol_s;
        $xOverview_a[$idxRow_s++] .= "|  " . " " x $lenCol_s;

        for (my $i = 0; $i < $lenConnRowMax_s; $i++)
        {
          my $strLine_s = $xOverview_h{$ecucPbCfg_s}{Conn}[$i];

          $strLine_s = "" if (!defined($strLine_s));

          $xOverview_a[$idxRow_s++] .= sprintf("| %-*s ", $lenCol_s, $strLine_s);
        }

        $xOverview_a[$idxRow_s++] .= "|  " . " " x $lenCol_s;
        $xOverview_a[$idxRow_s++] .= "+==" . "=" x $lenCol_s;

        foreach my $strDev_s (sort(keys(%{$xOverview_h{$ecucPbCfg_s}{Devs}})))
        {
          $xOverview_a[$idxRow_s++] .= "|  " . " " x $lenCol_s;

          for (my $i = 0; $i < $lenRowMax_h{$strDev_s}; $i++)
          {
            my $strLine_s = $xOverview_h{$ecucPbCfg_s}{Devs}{$strDev_s}[$i];

            $strLine_s = "" if (!defined($strLine_s));

            $xOverview_a[$idxRow_s++] .= sprintf("| %-*s ", $lenCol_s, $strLine_s);
          }

          $xOverview_a[$idxRow_s++] .= "|  " . " " x $lenCol_s;
          $xOverview_a[$idxRow_s++] .= "+--" . "-" x $lenCol_s;
        }
      }

      $strReport_s .= "\n\n\n";

      foreach my $strLine_s (@xOverview_a)
      {
        if ($strLine_s =~ m/[=\-]$/)
        {
          $strReport_s .= $strLine_s . "+\n";
        }
        else
        {
          $strReport_s .= $strLine_s . "|\n";
        }
      }
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # add backlog containing dump of internal variables for debugging purposes

  $strReport_s .= "\n\n\n\n"
                . "+" . "-" x 99 . "\n"
                . "| Backlog\n"
                . "+" . "-" x 99 . "\n\n";

  # use deep copy in data dumper to resolve all references at place
  # -> this makes the backlog more readable
  $Data::Dumper::Deepcopy = 1;
  $Data::Dumper::Sortkeys = 1;
  $strReport_s .= Data::Dumper->Dump([$xCfg_ph, $xGlbCfg_ph], ["xCfg_ph", "xGlbCfg_ph"]);
  $Data::Dumper::Sortkeys = 0;
  $Data::Dumper::Deepcopy = 0;

  return($strReport_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get the maximum number of rows of a table cell
#-----------------------------------------------------------------------------------------------------------------------
sub GetLenRowMax
{
  my $lenRowMax_s = $_[0];
  my $xTblCell_pa = $_[1];

  if (defined($lenRowMax_s) && ($lenRowMax_s > scalar(@{$xTblCell_pa})))
  {
    return($lenRowMax_s);
  }
  else
  {
    return(scalar(@{$xTblCell_pa}));
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Get the maximum length of a table cell
#-----------------------------------------------------------------------------------------------------------------------
sub GetLenColMax
{
  my $lenColMax_s = $_[0];
  my $xTblCell_pa = $_[1];

  foreach my $strTblCell_s (@{$xTblCell_pa})
  {
    if ((!defined($lenColMax_s)) || ($lenColMax_s < length($strTblCell_s)))
    {
      $lenColMax_s = length($strTblCell_s);
    }
  }

  return($lenColMax_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Assign PB IDs
#-----------------------------------------------------------------------------------------------------------------------
sub AsgnPbIds
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  my $idxPb_s = 0;

  # loop over all post build variants
  # -> sorting is required to get a defined order of PB IDs
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    $xGlbCfg_ph->{PbIds}{$ecucPbCfg_s} = $idxPb_s;
    $idxPb_s++;
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Calculate upstream buffer index for each command with upstream frames
#-----------------------------------------------------------------------------------------------------------------------
sub CalcUsBufIdx
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # initialize global maximum number of upstream frames
  $xGlbCfg_ph->{MaxNrUsFrmsAll} = 0;

  # loop over all post build variants
  # -> sorting is not required but it is done to get a defined order in error messaging
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    my $xPb_ph = $xCfg_ph->{$ecucPbCfg_s};
    my $idxUsBuf_s = 0;

    # loop over all configured commands of the current post build variant
    # -> sorting required to get a defined order within the upstream buffer
    foreach my $strCmd_s (sort(keys(%{$xPb_ph->{Cmds}})))
    {
      my $nrUsFrms_s = $xPb_ph->{Cmds}{$strCmd_s}{NrUsFrms};

      # in case there are no upstream frames continue with next command
      next if ($nrUsFrms_s == 0);

      # assign index of common upstream buffer to command
      # -> this index refelcts the base of the commands upstream buffer
      $xPb_ph->{Cmds}{$strCmd_s}{IdxUsBuf} = $idxUsBuf_s;

      # forward index of common upstream buffer by number of upstream frames
      $idxUsBuf_s += $nrUsFrms_s;

      # build maximum number of upstream frames per HW unit (of all post build variants)
      # -> this is required to create the HW unit specific DMA buffer which holds all upstream frames of one command
      {
        # get HW unit of current command
        my $strHwUnit_s = $xPb_ph->{Devs}{$xPb_ph->{Cmds}{$strCmd_s}{Dev}}{HwUnit};

        if (!defined($xGlbCfg_ph->{MaxNrUsFrmsPerHwUnit}{$strHwUnit_s}))
        {
          # first occurence of HW unit, initialize ma
          $xGlbCfg_ph->{MaxNrUsFrmsPerHwUnit}{$strHwUnit_s} = $nrUsFrms_s;
        }
        else
        {
          # find maximum number of upstream frames per HW unit (of all post build variants)
          if ($xGlbCfg_ph->{MaxNrUsFrmsPerHwUnit}{$strHwUnit_s} < $nrUsFrms_s)
          {
            $xGlbCfg_ph->{MaxNrUsFrmsPerHwUnit}{$strHwUnit_s} = $nrUsFrms_s;
          }
        }
      }
    }

    # upstream buffer for current PB variant is complete
    # -> number of all upstream frames is the index (as it points to the next upstream buffer section)
    # -> find maximum accross all PB variants
    $xGlbCfg_ph->{MaxNrUsFrmsAll} = $idxUsBuf_s if ($xGlbCfg_ph->{MaxNrUsFrmsAll} < $idxUsBuf_s);
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Translate bits
#-----------------------------------------------------------------------------------------------------------------------
sub TrltBits
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # loop over all post build variants
  # -> sorting is not required but it is done to get a defined order in error messaging
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all signal short names of the current post build variant
    # -> sorting is not required but it is done to get a defined order in error messaging
    foreach my $strSig_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{Sigs}})))
    {
      my $xSig_ph      = $xCfg_ph->{$ecucPbCfg_s}{Sigs}{$strSig_s};
      my $strDev_s     = $xSig_ph->{Dev};
      my $xDev_ph      = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s};
      my $xHwUnit_ph   = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$xDev_ph->{HwUnit}};
      my $lenDataFrm_s = $xDev_ph->{LenData};
      my $xBits_s      = $xSig_ph->{Bits};
      my $xBitList_pa  = $xSig_ph->{BitList};

      # take care of outdated configuration tag rba_Msc_SigBits
      if (defined($xBits_s))
      {
        my $xBitsFlt_s;

        # create a filtered version of the configured MSC bits (remove internal whitespaces and trailing commas)
        $xBitsFlt_s = $xBits_s;
        $xBitsFlt_s =~ s/\s+//g;
        $xBitsFlt_s =~ s/,+$//;

        # split MSC bits into single bits and process them
        foreach my $xBit_s (split(/,/, $xBitsFlt_s))
        {
          my $xTrltBit_ph;
          my $xTrltBit_s;

          # remove leading '0's (01 -> 1)
          $xBit_s =~ s/^0*(\d+)$/$1/;

          # check if found bit is invalid
          if (($xBit_s !~ m/\d+/) || ($xBit_s < 0) || ($xBit_s >= $lenDataFrm_s))
          {
            conf_process::Exit(
              "ERROR in configuration script of rba_Msc:\n" .
              "\n" .
              "  ../rba_Msc_Sig/rba_Msc_SigBits\n" .
              "  of signal $strSig_s in PB config $ecucPbCfg_s contains invalid bit configuration: $xBits_s\n" .
              "\n" .
              "  Signal bits configured for device $strDev_s must be separated by commas (,)"
                . " and within range 0 - " . ($lenDataFrm_s - 1) . ".\n" .
              "  Currently testing bit $xBit_s.");
          }

          # translate bit
          $xTrltBit_ph = rba_Msc_Ext::GetTrltBit($xBit_s, $strDev_s, $xCfg_ph->{$ecucPbCfg_s});
          $xTrltBit_s  = $xTrltBit_ph->{TrltBit};

          # add signal info to translate bit hash
          $xTrltBit_ph->{Sig} = $strSig_s;

          # add translated bit info hash to the signals bit list
          push(@{$xSig_ph->{TrltBits}}, $xTrltBit_ph);

          # check if translated bit is already configured
          if (exists($xHwUnit_ph->{TrltBits}{$xTrltBit_s}))
          {
            my $strSigPrev_s = $xHwUnit_ph->{TrltBits}{$xTrltBit_s}{Sig};
            my $xOrigBit_s   = $xHwUnit_ph->{TrltBits}{$xTrltBit_s}{OrigBit};

            conf_process::Exit(
              "ERROR in configuration script of rba_Msc:\n" .
              "\n" .
              "  ../rba_Msc_Sig/rba_Msc_SigBits\n" .
              "  of signal $strSig_s in PB config $ecucPbCfg_s contains configuration of bit $xTrltBit_s " .
                "(translated from bit $xBit_s).\n" .
              "\n" .
              "  This bit is already configured to signal $strSigPrev_s (translated from bit $xOrigBit_s).");
          }

          # add bit info hash to the HW unit specific translated bits hash to mark it as used
          $xHwUnit_ph->{TrltBits}{$xTrltBit_s} = $xTrltBit_ph;
        }
      }

      # process bits configured in rba_Msc_SigBit
      foreach my $xBitOrig_s (@{$xBitList_pa})
      {
        my $xBit_s = $xBitOrig_s;   # copy is required to have original bit config for error message

        my $xTrltBit_ph;
        my $xTrltBit_s;

        # remove leading '0's (01 -> 1)
        $xBit_s =~ s/^0*(\d+)$/$1/;

        # check if found bit is invalid
        if (($xBit_s !~ m/\d+/) || ($xBit_s < 0) || ($xBit_s >= $lenDataFrm_s))
        {
          conf_process::Exit(
            "ERROR in configuration script of rba_Msc:\n" .
            "\n" .
            "  ../rba_Msc_Sig/rba_Msc_SigBit\n" .
            "  of signal $strSig_s in PB config $ecucPbCfg_s contains invalid bit configuration: $xBitOrig_s\n" .
            "\n" .
            "  Signal bits configured for device $strDev_s must be within range 0 - " . ($lenDataFrm_s - 1) . ".\n" .
            "  Currently testing bit $xBit_s.");
        }

        # translate bit
        $xTrltBit_ph = rba_Msc_Ext::GetTrltBit($xBit_s, $strDev_s, $xCfg_ph->{$ecucPbCfg_s});
        $xTrltBit_s  = $xTrltBit_ph->{TrltBit};

        # add signal info to translate bit hash
        $xTrltBit_ph->{Sig} = $strSig_s;

        # add translated bit info hash to the signals bit list
        push(@{$xSig_ph->{TrltBits}}, $xTrltBit_ph);

        # check if translated bit is already configured
        if (exists($xHwUnit_ph->{TrltBits}{$xTrltBit_s}))
        {
          my $strSigPrev_s = $xHwUnit_ph->{TrltBits}{$xTrltBit_s}{Sig};
          my $xOrigBit_s   = $xHwUnit_ph->{TrltBits}{$xTrltBit_s}{OrigBit};

          conf_process::Exit(
            "ERROR in configuration script of rba_Msc:\n" .
            "\n" .
            "  ../rba_Msc_Sig/rba_Msc_SigBit\n" .
            "  of signal $strSig_s in PB config $ecucPbCfg_s contains configuration of bit $xTrltBit_s"
              . " (translated from bit $xBit_s).\n" .
            "\n" .
            "  This bit is already configured to signal $strSigPrev_s (translated from bit $xOrigBit_s).");
        }

        # add bit info hash to the HW unit specific translated bits hash to mark it as used
        $xHwUnit_ph->{TrltBits}{$xTrltBit_s} = $xTrltBit_ph;
      }

      # check if there are no bits configured at all
      if (!exists($xSig_ph->{TrltBits}))
      {
        conf_process::Exit(
          "ERROR in configuration script of rba_Msc:\n" .
          "\n" .
          "  ../rba_Msc_Sig/rba_Msc_SigBit\n" .
          "  of signal $strSig_s in PB config $ecucPbCfg_s does not contain any valid MSC bit.");
      }
    }
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Check device connections
# -> check if all configured devices are also connected
# -> check if device to data frame configuration (shift register confiuration) is valid
#-----------------------------------------------------------------------------------------------------------------------
sub ChkDevConn
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # loop over all post build variants
  # -> sorting is not required but it is done to get a defined order in error messaging
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # set pointer to post build specific config hash
    my $xPbCfg_ph = $xCfg_ph->{$ecucPbCfg_s};

    # loop over all configured devices of the current post build variant
    # -> sorting is not required but it is done to get a defined order in error messaging
    foreach my $strDev_s (sort(keys(%{$xPbCfg_ph->{Devs}})))
    {
      if (!exists($xPbCfg_ph->{Conns}{$strDev_s}))
      {
        conf_process::Exit(
          "ERROR in configuration script of rba_Msc:\n" .
          "\n" .
          "  Device $strDev_s in PB config $ecucPbCfg_s is not connected.");
      }

      # get HW unit and shift register for easier use
      my $strHwUnit_s   = $xPbCfg_ph->{Conns}{$strDev_s}{HwUnit};
      my $strShiftReg_s = $xPbCfg_ph->{Conns}{$strDev_s}{ShiftReg};

      # check if shift register is already used
      # -> only 1 device per shift register is possible
      if (exists($xPbCfg_ph->{HwUnits}{$strHwUnit_s}{$strShiftReg_s}))
      {
        my %strShiftReg_ch   = (SRL => "first device (SRL)", SRH => "second device (SRH)");
        my $strHwUnitConn_s  = $strShiftReg_ch{$strShiftReg_s} . " on " . $strHwUnit_s;
        my $strDevConflict_s = $xPbCfg_ph->{HwUnits}{$strHwUnit_s}{$strShiftReg_s};

        conf_process::Exit(
          "ERROR in configuration script of rba_Msc:\n" .
          "\n" .
          "  Device $strDev_s of PB config $ecucPbCfg_s is connected as the $strHwUnitConn_s.\n" .
          "  However device $strDevConflict_s is already connected as the $strHwUnitConn_s.");
      }
      else
      {
        # mark the shift register as being used
        $xPbCfg_ph->{HwUnits}{$strHwUnit_s}{$strShiftReg_s} = $strDev_s;
      }

      # add connection info to device
      $xPbCfg_ph->{Devs}{$strDev_s}{HwUnit}    = $strHwUnit_s;
      $xPbCfg_ph->{Devs}{$strDev_s}{ShiftReg}  = $strShiftReg_s;
      $xPbCfg_ph->{Devs}{$strDev_s}{Cs}        = $xPbCfg_ph->{Conns}{$strDev_s}{Cs};
      $xPbCfg_ph->{Devs}{$strDev_s}{HwUnitCfg} = $xPbCfg_ph->{HwUnits}{$strHwUnit_s};

      # add device to HW unit config
      push(@{$xPbCfg_ph->{HwUnits}{$strHwUnit_s}{Devs}}, $strDev_s);

      # add desired baud rate to HW unit config
      # -> it is ensured that all devices connected to the same HW unit run with the same baud rate
      $xPbCfg_ph->{HwUnits}{$strHwUnit_s}{BaudRateDes} = $xPbCfg_ph->{Conns}{$strDev_s}{BaudRate};

      # add input selection to HW unit config
      # -> it is ensured that all devices connected to the same HW unit will use the same input connection
      $xPbCfg_ph->{HwUnits}{$strHwUnit_s}{InpSeln} = $xPbCfg_ph->{Conns}{$strDev_s}{InpSeln};
    }
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Check BootCtrlFwd constrains
# -> only one device may have the setting rba_Msc_DevBootCtrlFwd = true
# -> all PB configs of this device must be identical
#-----------------------------------------------------------------------------------------------------------------------
sub ChkBootCtrlFwd
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # loop over all post build variants
  # -> sorting is not required but it is done to get a defined order in error messaging
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all configured devices of the current post build variant
    # -> sorting is not required but it is done to get a defined order in error messaging
    foreach my $strDev_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{Devs}})))
    {
      my $xDev_ph = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s};

      # check if BootCtrlFwd is requested for the current device
      if ($xDev_ph->{BootCtrlFwd})
      {
        if (exists($xGlbCfg_ph->{BootCtrlFwd}))
        {
          if ($strDev_s ne $xGlbCfg_ph->{BootCtrlFwd}{Dev})
          {
            conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                               "  rba_Msc_DevBootCtrlFwd is set to true for device $strDev_s ($ecucPbCfg_s)"
                                 . " and $xGlbCfg_ph->{BootCtrlFwd}{Dev} ($xGlbCfg_ph->{BootCtrlFwd}{PbCfg}).\n" .
                               "  This is not allowed as only one device may have rba_Msc_DevBootCtrlFwd set to true!");
          }
          elsif (   ($xDev_ph->{LenUs}    != $xGlbCfg_ph->{BootCtrlFwd}{LenUs})
                 || ($xDev_ph->{UsDiv}    != $xGlbCfg_ph->{BootCtrlFwd}{UsDiv})
                 || ($xDev_ph->{LenCmd}   != $xGlbCfg_ph->{BootCtrlFwd}{LenCmd})
                 || ($xDev_ph->{Cs}       ne $xGlbCfg_ph->{BootCtrlFwd}{Cs})
                 || ($xDev_ph->{HwUnit}   ne $xGlbCfg_ph->{BootCtrlFwd}{HwUnit})
                 || (   $xDev_ph->{HwUnitCfg}{InpSeln}
                     ne $xGlbCfg_ph->{BootCtrlFwd}{HwUnitCfg}{InpSeln})
                 || (   $xDev_ph->{HwUnitCfg}{BaudRate}{BaudRateRes}
                     != $xGlbCfg_ph->{BootCtrlFwd}{HwUnitCfg}{BaudRate}{BaudRateRes}))
          {
            conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                               "  rba_Msc_DevBootCtrlFwd is set to true for device $strDev_s in PB config"
                                 . " $ecucPbCfg_s and $xGlbCfg_ph->{BootCtrlFwd}{PbCfg}.\n" .
                               "  The device configuration differs in these PB configurations which is not allowed!");
          }
        }
        else
        {
          # store the BootCtrl forward device in the global config hash
          $xGlbCfg_ph->{BootCtrlFwd} = $xDev_ph;
        }
      }
    }
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Check minum upstream baud rate constraint
#-----------------------------------------------------------------------------------------------------------------------
sub ChkMinUsBaudRate
{
  my $xCfg_ph = $_[0];

  # loop over all post build variants
  # -> sorting is not required but it is done to get a defined order in error messaging
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all configured devices of the current post build variant
    # -> sorting is not required but it is done to get a defined order in error messaging
    foreach my $strDev_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{Devs}})))
    {
      my $xDev_ph    = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s};
      my $xHwUnit_ph = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$xDev_ph->{HwUnit}};

      if (defined($xDev_ph->{MinUsBr}))
      {
        # minimum upstream baud rate is configured
        # -> check if constraint is met

        # calculate expected upstream baud rate as send by the external device
        # -> this only depends on the downstream baud rate as the device uses the downstream clock to generate
        #    the upstream clock by dividing it by the upstream divisor
        # -> in case the upstream baud rate is calculated separately (like for JDP) it has no impact here even
        #    if the actual upstream baud rate differs from the desired upstream baud rate since this baud rate
        #    is only used for the receiver (JDP: LINFlexD) but has no impact on the sender (external device)
        my $xUsBr_s = $xHwUnit_ph->{BaudRate}{BaudRateRes} / $xDev_ph->{UsDiv};

        # check if minumum upstream baud rate is greater than the expected upstream baud rate
        if ($xDev_ph->{MinUsBr} > $xUsBr_s)
        {
          conf_process::Exit(
            "ERROR in configuration script of rba_Msc:\n" .
            "  The minumum upstream baud rate ($xDev_ph->{MinUsBr}kHz) of device $strDev_s configured by\n" .
            "  ../rba_Msc_Dev/rba_Msc_DevMinUsBaudRate\n" .
            "  in PB config $ecucPbCfg_s is higher than the actual upstream baud rate (${xUsBr_s}kHz).");
        }
      }
    }
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Evaluate configuration and return PB specific and global config hashes
#-----------------------------------------------------------------------------------------------------------------------
sub EvlCfg
{
  # get configuration
  (my $xCfg_ph, my $xGlbCfg_ph) = GetCfg();

  # check if configuration is present
  if ($xGlbCfg_ph->{ConfigIsPresent} == 1)
  {
    # config is present, proceed with the next steps to evaluate configuration

    # assign PB IDs
    AsgnPbIds($xCfg_ph, $xGlbCfg_ph);

    # check device connections and add connection info to devices
    ChkDevConn($xCfg_ph, $xGlbCfg_ph);

    # calculate upstream buffer index for each command with upstream frames
    CalcUsBufIdx($xCfg_ph, $xGlbCfg_ph);

    # assign IDs to devices, commands, signals and HW units
    # -> here it is also ensured that at least one dummy ID is present
    GenrIds($xCfg_ph, $xGlbCfg_ph);

    # find maximum command priority used
    # -> it is stored in the global config hash
    CalcPrioMax($xCfg_ph, $xGlbCfg_ph);

    # update HW unit configuration hash
    rba_Msc_Ext::UpdHwUnitCfg($xCfg_ph, $xGlbCfg_ph);

    # update device configuration hash
    rba_Msc_Ext::UpdDevCfg($xCfg_ph, $xGlbCfg_ph);

    # check for minimum upstream baud rate
    ChkMinUsBaudRate($xCfg_ph, $xGlbCfg_ph);

    # check constraints for BootCtrlFwd
    ChkBootCtrlFwd($xCfg_ph, $xGlbCfg_ph);

    # build downstream frame
    rba_Msc_Ext::BuildDsFrame($xCfg_ph, $xGlbCfg_ph);

    # translate signal bits according to data frame configuration
    TrltBits($xCfg_ph, $xGlbCfg_ph);

    # calculate signal configuration (masks and values)
    rba_Msc_Ext::CalcSigCfg($xCfg_ph, $xGlbCfg_ph);

    # prepare HW unit register values
    rba_Msc_Ext::BuildRegs($xCfg_ph, $xGlbCfg_ph);

    # apply default values (requires calculated signal configuration)
    rba_Msc_Ext::ApplyDftVals($xCfg_ph, $xGlbCfg_ph);
  }

  return($xCfg_ph, $xGlbCfg_ph);
}



#-----------------------------------------------------------------------------------------------------------------------
# Calculate the overall maximum priority
#-----------------------------------------------------------------------------------------------------------------------
sub CalcPrioMax
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  my $idxPrioMax_s = 0;

  # loop over all post build variants
  # -> sorting is not required but it is done anyways
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    my $xPb_ph = $xCfg_ph->{$ecucPbCfg_s};

    # loop over all configured commands of the current post build variant
    # -> sorting is not required but it is done anyways
    foreach my $strCmd_s (sort(keys(%{$xPb_ph->{Cmds}})))
    {
      # find maximum priority
      $idxPrioMax_s = $xPb_ph->{Cmds}{$strCmd_s}{Prio} if ($idxPrioMax_s < $xPb_ph->{Cmds}{$strCmd_s}{Prio});
    }
  }

  # store maximum prio in global hash
  $xGlbCfg_ph->{PrioMax} = $idxPrioMax_s;
}



#-----------------------------------------------------------------------------------------------------------------------
# Generate initialisation value as a string which consits of a list of ORed values
#-----------------------------------------------------------------------------------------------------------------------
sub GenOredIniVal
{
  my $xVals_pa    = $_[0];
  my $strIndent_s = $_[1];
  my $strVal_s;

  # more than one value to OR?
  if (scalar(@{$xVals_pa}) > 1)
  {
    # yes, join all values with an OR sign while being nicely aligned
    $strVal_s = "(  " . join("\n" . $strIndent_s . " | ", @{$xVals_pa}) . ")";
  }
  elsif (scalar(@{$xVals_pa}) > 0)
  {
    # no, but more than none, so exactly one value -> just assign it
    $strVal_s = $xVals_pa->[0];
  }

  return($strVal_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Generate register initialisation value from register hashes
# -> returns a string which consits of a list of the ORed values
# -> same parameters as GetRegArray() plus last parameter is indentation
#-----------------------------------------------------------------------------------------------------------------------
sub GenOredRegIniVal
{
  my @xParam_a = @_;

  # get indentation from parameter list, it is the last parameter
  my $strIndent_s = pop(@xParam_a);

  my $xVals_pa;
  my $strVal_s;

  # get array of bit field values for the register
  $xVals_pa = GetRegArray(@xParam_a);

  # more than one value to OR?
  if (scalar(@{$xVals_pa}) > 1)
  {
    # yes, join all values with an OR sign while being nicely aligned
    $strVal_s = "(  " . join("\n" . $strIndent_s . " | ", @{$xVals_pa}) . ")";
  }
  elsif (scalar(@{$xVals_pa}) > 0)
  {
    # no, but more than none, so exactly one value -> just assign it
    $strVal_s = $xVals_pa->[0];
  }

  return($strVal_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Generate IDs for devices, commands, signals and HW units
#-----------------------------------------------------------------------------------------------------------------------
sub GenrIds
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  foreach my $xTyp_s ("Dev", "Cmd", "Sig", "HwUnit")
  {
    my $nrId_s = 0;

    # create the plural type which is used as a container key
    my $xTyps_s = $xTyp_s . "s";

    # collect all short names of all post build variants
    # -> sorting not required as sorting will be done when the IDs are assigned
    foreach my $ecucPbCfg_s (keys(%{$xCfg_ph}))
    {
      # loop over all short names of the current post build variant
      # -> sorting not required as sorting will be done when the IDs are assigned
      foreach my $strShortName_s (keys(%{$xCfg_ph->{$ecucPbCfg_s}{$xTyps_s}}))
      {
        # add the name to the global configuration structure
        $xGlbCfg_ph->{$xTyps_s}{$strShortName_s} = undef;
      }
    }

    # check if there are no IDs present
    if (!exists($xGlbCfg_ph->{$xTyps_s}))
    {
      # no IDs found -> add dummy ID
      $xGlbCfg_ph->{$xTyps_s}{DmyIdToFillInCfg} = undef;
    }

    # assign IDs
    # -> loop over all short names
    # -> use sorted manner to ensure reproducable ID assignment
    foreach my $strShortName_s (sort(keys(%{$xGlbCfg_ph->{$xTyps_s}})))
    {
      # assign ID
      $xGlbCfg_ph->{$xTyps_s}{$strShortName_s} = $nrId_s;
      $nrId_s++;
    }

    # store maximum number of IDs
    $xGlbCfg_ph->{"MaxNr${xTyps_s}"} = $nrId_s;
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Get register array from a register defined in a hash
# -> from a hash like this
#    %xReg_h = ( BIT1 => 1, BITFIELD1 => 12, BIT2 => 0);
#    build an array like this
#    @xReg_a = ("(1 << RBA_REG_MSC_STRREG_BIT1_POS)",
#               "(12 << RBA_REG_MSC_STRREG_BITFIELD1_POS)",
#               "(0 << RBA_REG_MSC_STRREG_BIT2_POS)");
#    here: HW unit = MSC, register = STRREG
# -> the interface does not include the functionality of GenOredIniVal() intentionally
# -> this allows to combine several register hashes before creating the ORed initilasation value
# -> support more than one input hash, hashes will be merged, last hash wins in case of multiple defined bit fields
#-----------------------------------------------------------------------------------------------------------------------
sub GetRegArray
{
  my @xReg_aph    = @_;

  # remove the first two parameters from the parameter list
  # -> the remaining parameters are pointers to hashes with regiser definishions
  my $strHwUnit_s = shift(@xReg_aph);
  my $strReg_s    = shift(@xReg_aph);

  my %xReg_h = ();
  my @xReg_a = ();

  # merge all register definitions
  # -> in case a bit field is defined more than once the bit field value of the last register definition hash in
  #    the input parameter list will win
  foreach my $xReg_ph (@xReg_aph)
  {
    foreach my $strBitField_s (sort(keys(%{$xReg_ph})))
    {
      $xReg_h{$strBitField_s} = $xReg_ph->{$strBitField_s};
    }
  }

  # build output array from the merged register definition hash
  foreach my $strBitField_s (sort(keys(%xReg_h)))
  {
    my $xVal_s = $xReg_h{$strBitField_s};

    push(@xReg_a, "(" . $xVal_s . "uL << RBA_REG_" . $strHwUnit_s . "_" . $strReg_s . "_" . $strBitField_s . "_POS)");
  }

  return(\@xReg_a);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get register value from a register defined in a hash
# -> from a hash like this
#    %xReg_h = ( BIT1 => 1, BITFIELD1 => 12, BIT2 => 0);
#    build the resulting integer value
# -> support more than one input hash, hashes will be merged, last hash wins in case of multiple defined bit fields
#-----------------------------------------------------------------------------------------------------------------------
sub GetRegVal
{
  my @xReg_aph    = @_;

  # remove the first two parameters from the parameter list
  # -> the remaining parameters are pointers to hashes with regiser definishions
  my $strReg_s      = shift(@xReg_aph);
  my $xRegBitPos_ph = shift(@xReg_aph);

  my %xReg_h    = ();
  my $xRegVal_s = 0;

  # merge all register definitions
  # -> in case a bit field is defined more than once the bit field value of the last register definition hash in
  #    the input parameter list will win
  foreach my $xReg_ph (@xReg_aph)
  {
    foreach my $strBitField_s (sort(keys(%{$xReg_ph})))
    {
      $xReg_h{$strBitField_s} = $xReg_ph->{$strBitField_s};
    }
  }

  # build register value from the merged register definition hash
  foreach my $strBitField_s (sort(keys(%xReg_h)))
  {
    if (!exists($xRegBitPos_ph->{$strReg_s}{$strBitField_s}))
    {
      conf_process::Exit(
        "ERROR in configuration script of rba_Msc:\n" .
        "  No bit position and length found for bit field $strBitField_s of register $strReg_s.");
    }

    # add bit field to register value
    $xRegVal_s |= ($xReg_h{$strBitField_s} << $xRegBitPos_ph->{$strReg_s}{$strBitField_s}{POS});
  }

  return($xRegVal_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get boolean value
#-----------------------------------------------------------------------------------------------------------------------
sub GetBoolean
{
  my $strInput_s = $_[0];

  if (!defined($strInput_s))
  {
    return(0);
  }
  elsif ($strInput_s =~ m/^([01])$/)
  {
    return($1);
  }
  elsif (uc($strInput_s) eq "TRUE")
  {
    return(1);
  }
  else
  {
    return(0);
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Get all configured notification funcitons
#-----------------------------------------------------------------------------------------------------------------------
sub GetAllNotif
{
  my $xCfg_ph = $_[0];

  my %xNotif_h = ();

  # loop over all post build configurations
  foreach my $ecucPbCfg_s (keys(%{$xCfg_ph}))
  {
    # loop over all commands in current post build configuration
    foreach my $strCmd_s (keys(%{$xCfg_ph->{$ecucPbCfg_s}{Cmds}}))
    {
      if ($xCfg_ph->{$ecucPbCfg_s}{Cmds}{$strCmd_s}{Notif} ne "NULL_PTR")
      {
        # collect notification function if it is not a NULL_PTR
        # -> using a hash automatically removes duplicates
        $xNotif_h{$xCfg_ph->{$ecucPbCfg_s}{Cmds}{$strCmd_s}{Notif}} = defined;
      }
    }
  }

  # return sorted list of all notification functions
  return(sort(keys(%xNotif_h)));
}



#-----------------------------------------------------------------------------------------------------------------------
# Get number of HW unit
#-----------------------------------------------------------------------------------------------------------------------
sub GetNrHwUnit
{
  my $strHwUnit_s = $_[0];

  my $nrHwUnit_s;

  if ($strHwUnit_s =~ m/^MSC(\d+)$/)
  {
    $nrHwUnit_s = $1;
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                       "\n" .
                       "  Invalid HW unit name $strHwUnit_s. Can not extract HW unit number.");
  }

  return($nrHwUnit_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get postbuild configuration variant
#-----------------------------------------------------------------------------------------------------------------------
sub GetPbCfgVrnt
{
  my $strPbCntnr_s     = $_[0];
  my $strPbShortName_s = $_[1];

  my $strPbCfgVrnt_s;

  if ($strPbShortName_s =~ m/^$strPbCntnr_s(.*)$/)
  {
    $strPbCfgVrnt_s = $1;
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                       "\n" .
                       "  Invalid postbuild shortname $strPbShortName_s for container $strPbCntnr_s");
  }

  return($strPbCfgVrnt_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# GetCfg()
#
# Reads the EcucValues for MSC configuration into an internal configuration hash.
#-----------------------------------------------------------------------------------------------------------------------
sub GetCfg
{
  my %xCfg_h    = ();
  my %xGlbCfg_h = (ConfigIsPresent => 0);

  #---------------------------------------------------------------------------------------------------------------------
  # get constant configuration
  # -> this will be used for validation
  my $xConCfg_ph = GetConCfg();

  #---------------------------------------------------------------------------------------------------------------------
  # get rba_Msc branch of configuration tree
  my $ecucMsc_ph = conf_process::Pop("rba_Msc");

  #---------------------------------------------------------------------------------------------------------------------
  # in case there is no configuration available return immediately
  # -> if there is a general container present but no post build container it is also considered to be no configuration
  if ((!defined($ecucMsc_ph)) || (!exists($ecucMsc_ph->{rba_Msc_ConfigSet})))
  {
    return(\%xCfg_h, \%xGlbCfg_h);
  }

  #---------------------------------------------------------------------------------------------------------------------
  # get general configuration
  $xGlbCfg_h{DevErrDet}        = GetBoolean(GetRqrdPrm($ecucMsc_ph->{rba_Msc_General}, "rba_Msc_DevErrDet"));
  $xGlbCfg_h{EnaAsyncMode}     = GetBoolean(GetOptnPrm($ecucMsc_ph->{rba_Msc_General}, "rba_Msc_EnaAsyncMode", 1));
  $xGlbCfg_h{EnaMonMaxCmdLtcy} = GetBoolean(GetOptnPrm($ecucMsc_ph->{rba_Msc_General}, "rba_Msc_EnaMonMaxCmdLtcy", 0));
  $xGlbCfg_h{MonLvl}           = GetOptnPrm($ecucMsc_ph->{rba_Msc_General}, "rba_Msc_MonLvl", 0);

  #---------------------------------------------------------------------------------------------------------------------
  # loop over all post build configurations
  # -> sort by post build short name to get a defined order
  foreach my $ecucPbCfg_ph (sort({$a->{rba_Msc_ConfigSet__KEY}{content} cmp $b->{rba_Msc_ConfigSet__KEY}{content}}
                                 @{$ecucMsc_ph->{rba_Msc_ConfigSet}}))
  {
    my $ecucPbCfg_s        = $ecucPbCfg_ph->{rba_Msc_ConfigSet__KEY}{content};
    my $ecucPbCfgFileRef_s = $ecucPbCfg_ph->{FileRef};

    #-------------------------------------------------------------------------------------------------------------------
    # get device configurations
    if (exists($ecucPbCfg_ph->{rba_Msc_Dev}))
    {
      # loop over all device configurations
      # -> sort by short name to get a defined order
      foreach my $ecucDev_ph (sort({$a->{rba_Msc_Dev__KEY}{content} cmp $b->{rba_Msc_Dev__KEY}{content}}
                                   @{$ecucPbCfg_ph->{rba_Msc_Dev}}))
      {
        my %xDevCfg_h  = ();
        my $strDev_s   = $ecucDev_ph->{rba_Msc_Dev__KEY}{content};
        my $xFileRef_s = $ecucDev_ph->{FileRef};

        # get parameters
        $xDevCfg_h{Dev}     = $strDev_s;
        $xDevCfg_h{FileRef} = $xFileRef_s;
        $xDevCfg_h{PbCfg}   = $ecucPbCfg_s;

        # get parameters
        $xDevCfg_h{BootCtrlFwd} = GetBoolean(GetOptnPrm($ecucDev_ph, "rba_Msc_DevBootCtrlFwd", 0));
        $xDevCfg_h{DftInit}     = GetOptnPrm($ecucDev_ph, "rba_Msc_DevDftInit", 0);
        $xDevCfg_h{DftShOff}    = GetOptnPrm($ecucDev_ph, "rba_Msc_DevDftShOff", 0);
        $xDevCfg_h{LenCmd}      = GetOptnPrm($ecucDev_ph, "rba_Msc_DevLenCmd", 0);
        $xDevCfg_h{LenData}     = GetRqrdPrm($ecucDev_ph, "rba_Msc_DevLenData", "device $strDev_s");
        $xDevCfg_h{LenUs}       = GetOptnPrm($ecucDev_ph, "rba_Msc_DevLenUs", 0);
        $xDevCfg_h{MinUsBr}     = GetOptnPrm($ecucDev_ph, "rba_Msc_DevMinUsBaudRate", undef);
        $xDevCfg_h{UsDiv}       = GetOptnPrm($ecucDev_ph, "rba_Msc_DevUsDiv", 0);
        $xDevCfg_h{UsPar}       = GetOptnPrm($ecucDev_ph, "rba_Msc_DevUsPar", "EVEN");

        # check data frame length limitation
        # -> limited by JDP HW implementation
        # -> limitation must be fulfilled for all supported controllers
        if (($xDevCfg_h{LenData} < 4) || ($xDevCfg_h{LenData} > 32))
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                             "\n" .
                             "  The device $strDev_s has an unsupported data frame length:\n" .
                             "  rba_Msc_DevLenData = $xDevCfg_h{LenData}\n\n" .
                             "  Supported data frame lengths: 4 - 32");
        }

        # check command frame length limitation
        # -> limited by JDP implementation
        # -> limitation must be fulfilled for all supported controllers
        if (($xDevCfg_h{LenCmd} != 0) && (($xDevCfg_h{LenCmd} < 4) || ($xDevCfg_h{LenCmd} > 16)))
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                             "\n" .
                             "  The device $strDev_s has an unsupported command frame length:\n" .
                             "  rba_Msc_DevLenCmd = $xDevCfg_h{LenCmd}\n\n" .
                             "  Supported command frame lengths: 0, 4 - 16");
        }

        # check if upstream frame length is supported
        if (!exists($xConCfg_ph->{UsLen}{$xDevCfg_h{LenUs}}))
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                             "\n" .
                             "  The device $strDev_s has an unsupported upstream frame length:\n" .
                             "  rba_Msc_DevLenUs = $xDevCfg_h{LenUs}\n\n" .
                             "  Supported upstream frame lengths: " .
                             join(", ", sort({$a <=> $b} keys(%{$xConCfg_ph->{UsLen}}))));
        }

        # check if upstream frame parity type is supported
        if (!exists($xConCfg_ph->{UsPar}{$xDevCfg_h{UsPar}}))
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                             "\n" .
                             "  The device $strDev_s has an unsupported upstream frame parity type:\n" .
                             "  rba_Msc_DevUsPar = $xDevCfg_h{UsPar}\n\n" .
                             "  Supported upstream frame parity types: " .
                             join(", ", sort(keys(%{$xConCfg_ph->{UsPar}}))));
        }

        # check if upstream divisor is supported
        if (!exists($xConCfg_ph->{UsDiv}{$xDevCfg_h{UsDiv}}))
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                             "\n" .
                             "  The device $strDev_s has an unsupported upstream divisor:\n" .
                             "  rba_Msc_DevUsDiv = $xDevCfg_h{UsDiv}.\n\n" .
                             "  Supported upstream divisors: " .
                             join(", ", sort({$a <=> $b} keys(%{$xConCfg_ph->{UsDiv}}))));
        }

        # check upstream configuration plausibility
        # -> if upstream is used it is essential that the command length, upstream frame length and upstream divisor
        #    are configured to a value != 0, otherwise upstream is not possible
        if (   (($xDevCfg_h{LenUs} + $xDevCfg_h{UsDiv}) != 0)
            && (($xDevCfg_h{LenCmd} == 0) || ($xDevCfg_h{LenUs} == 0) || ($xDevCfg_h{UsDiv}) == 0))
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                             "\n" .
                             "  The device $strDev_s has an unplausible upstream configuration:\n" .
                             "    Command frame length..: rba_Msc_DevLenCmd = $xDevCfg_h{LenCmd}\n" .
                             "    Upstream frame length.: rba_Msc_DevLenUs  = $xDevCfg_h{LenUs}\n" .
                             "    Upstream divisor......: rba_Msc_DevUsDiv  = $xDevCfg_h{UsDiv}\n\n" .
                             "  Either rba_Msc_DevLenUs and rba_Msc_DevUsDiv must be set to 0 (no upstream used) "
                               . "or all of the above must be set to a valid setting != 0 (upstream is used).");
        }

        # find global maximal command frame length
        if ((!exists($xGlbCfg_h{MaxLenCmd})) || ($xGlbCfg_h{MaxLenCmd} < $xDevCfg_h{LenCmd}))
        {
          $xGlbCfg_h{MaxLenCmd} = $xDevCfg_h{LenCmd};
        }

        # initialise command and signal lists
        $xDevCfg_h{CmdList} = [];
        $xDevCfg_h{SigList} = [];

        # add device to device hash
        $xCfg_h{$ecucPbCfg_s}{Devs}{$strDev_s} = \%xDevCfg_h;

        # set global marker that configuration is present
        # -> if at least one device is requested a valid configuration set must be present
        $xGlbCfg_h{ConfigIsPresent} = 1;
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get command configurations
    if (exists($ecucPbCfg_ph->{rba_Msc_Cmd}))
    {
      # loop over all command configurations
      # -> sort by short name to get a defined order
      foreach my $ecucCmd_ph (sort({$a->{rba_Msc_Cmd__KEY}{content} cmp $b->{rba_Msc_Cmd__KEY}{content}}
                                   @{$ecucPbCfg_ph->{rba_Msc_Cmd}}))
      {
        my %xCmd_h     = ();
        my $strCmd_s   = $ecucCmd_ph->{rba_Msc_Cmd__KEY}{content};
        my $xFileRef_s = $ecucCmd_ph->{FileRef};

        my $strDev_s;

        # get parameters
        $xCmd_h{Cmd}      = $strCmd_s;
        $xCmd_h{FileRef}  = $xFileRef_s;
        $strDev_s         = GetRqrdPrm($ecucCmd_ph, "rba_Msc_CmdDev", "command $strCmd_s");
        $xCmd_h{Dev}      = $strDev_s;
        $xCmd_h{InitVal}  = GetOptnPrm($ecucCmd_ph, "rba_Msc_CmdInit", 0);
        $xCmd_h{Notif}    = GetOptnPrm($ecucCmd_ph, "rba_Msc_CmdNotif", "NULL_PTR");
        $xCmd_h{NrUsFrms} = GetOptnPrm($ecucCmd_ph, "rba_Msc_CmdNrUsFrms", 0);
        $xCmd_h{Prio}     = GetOptnPrm($ecucCmd_ph, "rba_Msc_CmdPrio", 0);

        # check if device is configured
        if (!exists($xCfg_h{$ecucPbCfg_s}{Devs}{$strDev_s}))
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                             "\n" .
                             "  The command $strCmd_s is connected to device $strDev_s which is not configured.");
        }

        # if the command has upstream frames check if the device supports upstream frames
        if (($xCmd_h{NrUsFrms} > 0) && ($xCfg_h{$ecucPbCfg_s}{Devs}{$strDev_s}{LenUs} == 0))
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                             "\n" .
                             "  The command $strCmd_s required upstream frames but is connected to device $strDev_s"
                               . " which does not support upstream frames.");
        }

        # if the command has upstream frames check if the number of upstream frames complies to limitation
        # -> upstream frames with address field are always send in packets of 4 frames with 4 different addresses
        # -> this is required for IFX as upstream frames with addresses are distributed in the different UD registers
        if (   ($xCmd_h{NrUsFrms} > 0)
            && ($xConCfg_ph->{UsLen}{$xCfg_h{$ecucPbCfg_s}{Devs}{$strDev_s}{LenUs}}{Typ} eq "AdrData")
            && ($xCmd_h{NrUsFrms} != 4))
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                             "\n" .
                             "  The command $strCmd_s is connected to device $strDev_s which only supports upstream" .
                               " frames with address (frame length $xCfg_h{$ecucPbCfg_s}{Devs}{$strDev_s}{LenUs}).\n" .
                             "  Therefore all commands with upstream must have exactly 4 upstream frames.");
        }

        # add command to device specific command list
        push(@{$xCfg_h{$ecucPbCfg_s}{Devs}{$strDev_s}{CmdList}}, $strCmd_s);

        # add command to config hash
        $xCfg_h{$ecucPbCfg_s}{Cmds}{$strCmd_s} = \%xCmd_h;
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get device connections (deprecated, only present for backward compatibility)
    if (exists($ecucPbCfg_ph->{rba_Msc_Conn}))
    {
      # check if there is a HW unit configuration present as well
      # -> it is not supported to have rba_Msc_Conn and rba_Msc_HwUnit at the same time
      if (exists($ecucPbCfg_ph->{rba_Msc_HwUnit}))
      {
        conf_process::Exit(
          "ERROR in configuration script of rba_Msc:\n" .
          "\n" .
          "  In post build variant $ecucPbCfg_s the deprecated connection configuration container rba_Msc_Conn\n" .
          "  and the new HW unit configuration container rba_Msc_HwUnit are used at the same time.\n" .
          "  This is not supported!\n" .
          "  Please update the MSC configuration to only use the new HW unit configuration container rba_Msc_HwUnit.");
      }

      # local hash to validate consistency of baud rate and input selection configuration
      my %xConnHwUnits_h = ();

      # loop over all device connections
      # -> sort by short name to get a defined order
      foreach my $ecucConn_ph (sort({$a->{rba_Msc_Conn__KEY}{content} cmp $b->{rba_Msc_Conn__KEY}{content}}
                                    @{$ecucPbCfg_ph->{rba_Msc_Conn}}))
      {
        my $strHwUnit_s;
        my %xConn_h = ();

        # get short name of the container which is the device to connect
        my $strDev_s = $ecucConn_ph->{rba_Msc_Conn__KEY}{content};

        $xConn_h{Dev}      = $strDev_s;
        $xConn_h{PbCfg}    = $ecucPbCfg_s;
        $xConn_h{BaudRate} = GetOptnPrm($ecucConn_ph, "rba_Msc_ConnBaudRate", 20000); # default baud rate is 20MHz
        $xConn_h{Cs}       = GetRqrdPrm($ecucConn_ph, "rba_Msc_ConnCs", "device $strDev_s");
        $strHwUnit_s       = GetRqrdPrm($ecucConn_ph, "rba_Msc_ConnHwUnit", "device $strDev_s");
        $xConn_h{HwUnit}   = $strHwUnit_s;
        $xConn_h{InpSeln}  = GetOptnPrm($ecucConn_ph, "rba_Msc_ConnInpSeln", "IN0");
        $xConn_h{ShiftReg} = GetRqrdPrm($ecucConn_ph, "rba_Msc_ConnShiftReg", "device $strDev_s");

        # remove whitespaces from shift register configuration, make it upper case
        # -> not necessary but done and kept for integrators comfort
        # -> do not do this in future as guessing the right configuration is not good practise
        $xConn_h{ShiftReg} = uc($xConn_h{ShiftReg});
        $xConn_h{ShiftReg} =~ s/\s+//g;

        # add connection to config hash
        $xCfg_h{$ecucPbCfg_s}{Conns}{$strDev_s} = \%xConn_h;

        # validate configuration of baud rate and input selection
        # -> these configuration items must be the same for all configured and connected devices on the same HW unit
        # -> hash key {HwUnits} can not be used here as there is a chance that the current device is not used
        #    -> if none of the devices connected to a HW unit are used the HW unit shall not be used
        #    -> a new local hash %xConnHwUnits_h is introduced to validate the configuration constraints also for
        #       connected but possibly not configured devices
        #    -> when the device is found to be used (at a later point) the baud rate and input selection configuration
        #       will be copied to the device config info
        if (exists($xConnHwUnits_h{$strHwUnit_s}))
        {
          # check baud rate
          if ($xConnHwUnits_h{$strHwUnit_s}{BaudRate} != $xConn_h{BaudRate})
          {
            conf_process::Exit(
              "ERROR in configuration script of rba_Msc:\n" .
              "\n" .
              "  In post build variant $ecucPbCfg_s there are several device connections (rba_Msc_Conn) to"
                . " HW unit $strHwUnit_s with different baud rate settings.\n" .
              "  The baud rate must be the same for the same HW unit in the same PB variant." .
              "  It is recommended to use the new configuration container rba_Msc_HwUnit to connect MSC devices.");
          }

          # check input selection
          if ($xConnHwUnits_h{$strHwUnit_s}{InpSeln} ne $xConn_h{InpSeln})
          {
            conf_process::Exit(
              "ERROR in configuration script of rba_Msc:\n" .
              "\n" .
              "  In post build variant $ecucPbCfg_s there are several device connections (rba_Msc_Conn) to"
                . " HW unit $strHwUnit_s with different input selections.\n" .
              "  The input selection must be the same for the same HW unit in the same PB variant." .
              "  It is recommended to use the new configuration container rba_Msc_HwUnit to connect MSC devices.");
          }
        }
        else
        {
          # set HW unit specific info for baud rate and input selection
          $xConnHwUnits_h{$strHwUnit_s}{BaudRate} = $xConn_h{BaudRate};
          $xConnHwUnits_h{$strHwUnit_s}{InpSeln}  = $xConn_h{InpSeln};
        }

        # check if shift register configuration is invalid
        # -> as this configuration parameter is a string, validation is necessary
        # -> SRL/SRH nomenclature is taken from IFX
        # -> connection of a device to parts of SRL and parts of SRH is no longer supported because
        #    - currently no requirement known (has been introduced in Mx17 just because it is supported by the HW)
        #    - only supported by IFX HW, implementation on JDP not possible
        #    - would complicate things for 64bit support unnecessarily
        if (($xConn_h{ShiftReg} ne "SRL") && ($xConn_h{ShiftReg} ne "SRH"))
        {
          conf_process::Exit(
            "ERROR in configuration script of rba_Msc:\n" .
            "\n" .
            "  ../rba_Msc_Conn/rba_Msc_ConnShiftReg\n" .
            "  of device $strDev_s in PB config $ecucPbCfg_s contains invalid data: $xConn_h{ShiftReg}\n" .
            "  List of valid entries: SRL or SRH\n" .
            "  It is recommended to use the new configuration container rba_Msc_HwUnit to connect MSC devices.");
        }
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get HW unit configuration
    # -> to allow easy compatibility with the old connection configuration container rba_Msc_Conn the internal data
    #    structure is not yet optimized for the new HW unit configuration container
    # -> this optimization could be done at a later stage, when the backward compatibility to rba_Msc_Conn is removed
    if (exists($ecucPbCfg_ph->{rba_Msc_HwUnit}))
    {
      # loop over all HW unit configurations
      # -> sort by short name to get a defined order
      foreach my $ecucHwUnit_ph (sort({$a->{rba_Msc_HwUnit__KEY}{content} cmp $b->{rba_Msc_HwUnit__KEY}{content}}
                                      @{$ecucPbCfg_ph->{rba_Msc_HwUnit}}))
      {
        my $strHwUnit_s;
        my $xBaudRate_s;
        my $strInpSeln_s;

        # get short name of the container which is the HW unit
        $strHwUnit_s = $ecucHwUnit_ph->{rba_Msc_HwUnit__KEY}{content};

        # get optional baud rate and input selection
        $xBaudRate_s  = GetOptnPrm($ecucHwUnit_ph, "rba_Msc_HwUnitBaudRate", 20000);  # default baud rate is 20MHz
        $strInpSeln_s = GetOptnPrm($ecucHwUnit_ph, "rba_Msc_HwUnitInpSeln", "IN0");

        # if chip select configuration containers are present ...
        if (exists($ecucHwUnit_ph->{rba_Msc_HwUnitCs}))
        {
          # ... loop over all configured chip selects
          # -> sort by short name to get a defined order
          foreach my $ecucHwUnitCs_ph (sort({    $a->{rba_Msc_HwUnitCs__KEY}{content}
                                             cmp $b->{rba_Msc_HwUnitCs__KEY}{content}}
                                            @{$ecucHwUnit_ph->{rba_Msc_HwUnitCs}}))
          {
            my $strCs_s;
            my $strDev_s;
            my %xConn_h = ();
            my %strShiftReg_ch = (FIRST => "SRL", SECOND => "SRH");

            # get short name of the container which is the chip select
            $strCs_s = $ecucHwUnitCs_ph->{rba_Msc_HwUnitCs__KEY}{content};

            # fill in the internal connection configuration hash with the HW unit connection info for the current device
            $strDev_s          = GetRqrdPrm($ecucHwUnitCs_ph, "rba_Msc_HwUnitCsDev", "chip select $strCs_s");
            $xConn_h{Dev}      = $strDev_s;
            $xConn_h{PbCfg}    = $ecucPbCfg_s;
            $xConn_h{BaudRate} = $xBaudRate_s;
            $xConn_h{Cs}       = $strCs_s;
            $xConn_h{HwUnit}   = $strHwUnit_s;
            $xConn_h{InpSeln}  = $strInpSeln_s;
            $xConn_h{ShiftReg} = $strShiftReg_ch{GetRqrdPrm($ecucHwUnitCs_ph,
                                                            "rba_Msc_HwUnitCsFrmPos",
                                                            "chip select $strCs_s")};
            # add connection to config hash
            $xCfg_h{$ecucPbCfg_s}{Conns}{$strDev_s} = \%xConn_h;
          }
        }
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get signal configuration
    if (exists($ecucPbCfg_ph->{rba_Msc_Sig}))
    {
      # loop over all signal connections
      # -> sort by short name to get a defined order
      foreach my $ecucSig_ph (sort({$a->{rba_Msc_Sig__KEY}{content} cmp $b->{rba_Msc_Sig__KEY}{content}}
                                   @{$ecucPbCfg_ph->{rba_Msc_Sig}}))
      {
        my %xSig_h = ();

        # get short name
        my $strSig_s = $ecucSig_ph->{rba_Msc_Sig__KEY}{content};

        my $strDev_s;

        $xSig_h{Sig}      = $strSig_s;
        $xSig_h{PbCfg}    = $ecucPbCfg_s;
        $xSig_h{AltvGtm}  = GetOptnPrm($ecucSig_ph, "rba_Msc_SigAltvGtm", undef);
        $xSig_h{Bits}     = GetOptnPrm($ecucSig_ph, "rba_Msc_SigBits", undef);
        $xSig_h{BitList}  = GetOptnList($ecucSig_ph, "rba_Msc_SigBit");
        $strDev_s         = GetRqrdPrm($ecucSig_ph, "rba_Msc_SigDev", "signal $strSig_s");
        $xSig_h{Dev}      = $strDev_s;
        $xSig_h{Init}     = GetBoolean(GetOptnPrm($ecucSig_ph, "rba_Msc_SigInit", 0));
        $xSig_h{ShOff}    = GetBoolean(GetOptnPrm($ecucSig_ph, "rba_Msc_SigShOff", 0));
        $xSig_h{Src}      = GetRqrdPrm($ecucSig_ph, "rba_Msc_SigSrc", "signal $strSig_s");

        # check if device is configured
        if (!exists($xCfg_h{$ecucPbCfg_s}{Devs}{$strDev_s}))
        {
            conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                               "\n" .
                               "  The signal $strSig_s is connected to device $strDev_s which is not configured.");
        }

        # add signal to device specific signal list
        push(@{$xCfg_h{$ecucPbCfg_s}{Devs}{$strDev_s}{SigList}}, $strSig_s);

        # add signal configuration to config hash
        $xCfg_h{$ecucPbCfg_s}{Sigs}{$strSig_s} = \%xSig_h;
      }
    }
  }

  return(\%xCfg_h, \%xGlbCfg_h);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get optional list
#-----------------------------------------------------------------------------------------------------------------------
sub GetOptnList
{
  my $refEcucCfg_ph = $_[0];
  my $keyEcucCfg_s  = $_[1];

  my @xList_a = ();

  if (exists($refEcucCfg_ph->{$keyEcucCfg_s}))
  {
    foreach my $xHash_ph(@{$refEcucCfg_ph->{$keyEcucCfg_s}})
    {
      push(@xList_a, $xHash_ph->{content});
    }
  }

  return(\@xList_a);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get optional parameter
#-----------------------------------------------------------------------------------------------------------------------
sub GetOptnPrm
{
  my $refEcucCfg_ph = $_[0];
  my $keyEcucCfg_s  = $_[1];
  my $xDefault_s    = $_[2];

  if (exists($refEcucCfg_ph->{$keyEcucCfg_s}) && defined($refEcucCfg_ph->{$keyEcucCfg_s}{content}))
  {
    return($refEcucCfg_ph->{$keyEcucCfg_s}{content});
  }
  else
  {
    return($xDefault_s);
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Get required parameter (lower and upper multiplicity = 1)
# -> this interface is introduced due to the lack of BCTs proper validation of multiplicities to give the user at
#    least a somewhat meaningful error message in case a required parameter is not present
#-----------------------------------------------------------------------------------------------------------------------
sub GetRqrdPrm
{
  my $refEcucCfg_ph = $_[0];
  my $keyEcucCfg_s  = $_[1];
  my $strAddInfo_s  = $_[2];

  if (defined($strAddInfo_s))
  {
    $strAddInfo_s = " of " . $strAddInfo_s;
  }
  else
  {
    $strAddInfo_s = "";
  }

  if ((!exists($refEcucCfg_ph->{$keyEcucCfg_s})) || (!defined($refEcucCfg_ph->{$keyEcucCfg_s}{content})))
  {
    conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                       "\n" .
                       "  The required parameter $keyEcucCfg_s$strAddInfo_s is not configured.\n" .
                       "  This error message will be replaced by BCTs multiplicity check...");
  }

  return($refEcucCfg_ph->{$keyEcucCfg_s}{content});
}



#-----------------------------------------------------------------------------------------------------------------------
# Get data type for bit number
# -> returns the least unsigned data type required to represent the given bit number
#-----------------------------------------------------------------------------------------------------------------------
sub GetDataTypeForBitNr
{
  my $nrBit_s = $_[0];
  my $strDataType_s;

  # check if number of bits is out of range
  # -> 0 is accepted to get the smallest data type in case no bits are requested
  if (($nrBit_s < 0) || ($nrBit_s > 32))
  {
    conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                       "\n" .
                       "  Internal error in GetDataTypeForBitNr():\n" .
                       "  The parameter number of bits is out of range: $nrBit_s");
  }
  elsif ($nrBit_s <= 8)
  {
    $strDataType_s = "uint8";
  }
  elsif ($nrBit_s <= 16)
  {
    $strDataType_s = "uint16";
  }
  else
  {
    $strDataType_s = "uint32";
  }

  return($strDataType_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get data type for value
# -> returns the least unsigned data type required to represent the given value
#-----------------------------------------------------------------------------------------------------------------------
sub GetDataTypeForValue
{
  my $xVal_s = $_[0];
  my $strDataType_s;

  if (($xVal_s < 0) || ($xVal_s > 0xFFFFFFFF))
  {
    conf_process::Exit("ERROR in configuration script of rba_Msc:\n" .
                       "\n" .
                       "  Internal error in GetDataTypeForValue():\n" .
                       "  The parameter value is out of range: $xVal_s");
  }
  elsif ($xVal_s < (2 ** 8))
  {
    $strDataType_s = "uint8";
  }
  elsif ($xVal_s < (2 ** 16))
  {
    $strDataType_s = "uint16";
  }
  else
  {
    $strDataType_s = "uint32";
  }

  return($strDataType_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#-----------------------------------------------------------------------------------------------------------------------
{
  1;
}
