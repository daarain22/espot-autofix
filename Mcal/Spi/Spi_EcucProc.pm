#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************

package Spi_EcucProc;

use strict;
use warnings;
use conf_process;
use Data::Dumper;
use Storable;


#-----------------------------------------------------------------------------------------------------------------------
# Forward
# -> called by the configuration framework to allow ECUC processors to generate output files
#-----------------------------------------------------------------------------------------------------------------------
sub Forward
{
  my $strPathSelf_s = $_[2];

  #---------------------------------------------------------------------------------------------------------------------
  # require HW dependent Perl modules depending on machine family type

  {
    # get machine family
    my $xMachineFam_s = GetMachineFam();

    if ($xMachineFam_s eq "MCU_RB_IFX_UC1")
    {
      # require IFX extension Perl module
      # -> interfaces of the extension Perl module can be called using the syntax rba_Msc_Ext::...
      require($strPathSelf_s . "Spi_ExtIfx.pm");
    }
    elsif ($xMachineFam_s eq "MCU_RB_JDP_UC1")
    {
      # require JDP extension Perl module
      # -> interfaces of the extension Perl module can be called using the syntax rba_Msc_Ext::...
      require($strPathSelf_s . "Spi_ExtJdp.pm");
    }
    else
    {
      conf_process::Exit("ERROR in configuration script of Spi: Machine family type $xMachineFam_s not supported.");
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # get configuration
  (my $xCfg_ph, my $xGlbCfg_ph) = GetCfg();

  #---------------------------------------------------------------------------------------------------------------------
  # check if configuration is present
  # -> configuration is considered to be present if at least one sequence is configured
  if ($xGlbCfg_ph->{NumSeqsMax} == 0)
  {
    # there is no configuration present
    # -> there is nothing to forward
    return();
  }

  #---------------------------------------------------------------------------------------------------------------------
  # forward HW dependent stuff
  Spi_Ext::FwdHwDpdt($xCfg_ph, $xGlbCfg_ph);
}


#-----------------------------------------------------------------------------------------------------------------------
# Generate
# -> called by the configuration framework to allow ECUC processors to generate output files
#-----------------------------------------------------------------------------------------------------------------------
sub Generate
{
  my $strPathCSources_s = $_[1][0];
  my $strPathCHeaders_s = $_[1][1];
  my $strPathReports_s  = $_[1][6];
  my $strPathDumps_s    = $_[1][7];
  my $strPathSelf_s     = $_[2];

  my $strErrorLog_s = "";

  #---------------------------------------------------------------------------------------------------------------------
  # require HW dependent Perl modules depending on machine family type

  {
    # get machine family
    my $xMachineFam_s = GetMachineFam();

    if ($xMachineFam_s eq "MCU_RB_IFX_UC1")
    {
      # require IFX extension Perl module
      # -> interfaces of the extension Perl module can be called using the syntax rba_Msc_Ext::...
      require($strPathSelf_s . "Spi_ExtIfx.pm");
    }
    elsif ($xMachineFam_s eq "MCU_RB_JDP_UC1")
    {
      # require JDP extension Perl module
      # -> interfaces of the extension Perl module can be called using the syntax rba_Msc_Ext::...
      require($strPathSelf_s . "Spi_ExtJdp.pm");
    }
    else
    {
      conf_process::Exit("ERROR in configuration script of Spi: Machine family type $xMachineFam_s not supported.");
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # get configuration

  (my $xCfg_ph, my $xGlbCfg_ph) = GetCfg();

  #---------------------------------------------------------------------------------------------------------------------
  # check if configuration is present
  # -> configuration is considered to be present if at least one sequence is configured
  if ($xGlbCfg_ph->{NumSeqsMax} == 0)
  {
    # generate empty files to reflect the missing SPI configuration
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

 This file has intentionally no active content because there seems to be no SPI configuration.
 To have content in this file configure at least one SPI sequence along with attached job(s) and channel(s) as well as
 the related device which must be properly connected to a HW unit and chip select.
*/
EOT

    # generate empty files
    conf_process::GenerateFile($strPathCHeaders_s . "Spi_Cfg.h", $strContent_s
                                                               . "\n"
                                                               . "// add include protection to satisfy QAC\n"
                                                               . "#ifndef SPI_CFG_H\n"
                                                               . "#define SPI_CFG_H\n"
                                                               . "#endif\n");
    conf_process::GenerateFile($strPathCHeaders_s . "Spi_Cfg_Prv.h",  $strContent_s);
    conf_process::GenerateFile($strPathCSources_s . "Spi_PBcfg.c",    $strContent_s);
    conf_process::GenerateFile($strPathReports_s .  "Spi_Report.txt", $strContent_s);

    return();
  }

  #---------------------------------------------------------------------------------------------------------------------
  # evaluate HW dependent configuration

  Spi_Ext::EvalHwDpdtCfg($xCfg_ph, $xGlbCfg_ph);

  #---------------------------------------------------------------------------------------------------------------------
  # generate Spi_Cfg.h
  {
    my $strTemplateFile_s = "Spi_Cfg.ht";
    my $strGenFile_s      = "Spi_Cfg.h";
    my $strContent_s;

    conf_process::Log("Loading template file \"$strTemplateFile_s\".");

    open(TEMPLATE, '<' . $strPathSelf_s . $strTemplateFile_s)
      or conf_process::Exit("ERROR in configuration script of Spi: Template file \"$strTemplateFile_s\" not found.");
    {
      # read entire file at once
      local $/;
      $strContent_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    #-------------------------------------------------------------------------------------------------------------------
    # generate general macros
    {
      my %xStdLut_ch = ( 0 => "STD_OFF", 1 => "STD_ON");
      my $strCode_s = "// general configuration macros\n";

      # macro to enable all SPI code, because SPI configuration is present
      $strCode_s .= "#define SPI_CFG_RB_SPI_IS_CONFIGURED\n";

      # macro to enable shutdown transmit code
      if (exists($xGlbCfg_ph->{ShDwnTrans}))
      {
        $strCode_s .= "#define SPI_CFG_RB_SHDWN_TRANSMIT_API\n";
      }

      # generate macro for CS emulation if required
      if (exists($xGlbCfg_ph->{EnaCsEmuln}) && ($xGlbCfg_ph->{EnaCsEmuln} == 1))
      {
        $strCode_s .= "#define SPI_CFG_ENA_CS_EMULN\n";
      }

      # generate macros for used transfer types to enable the corresponding C code
      if (defined($xGlbCfg_ph->{UsedTrfTyps}{Uint8}) && ($xGlbCfg_ph->{UsedTrfTyps}{Uint8} == 1))
      {
        $strCode_s .= "#define SPI_CFG_ENA_TRF_TYP_UINT8\n";
      }
      if (defined($xGlbCfg_ph->{UsedTrfTyps}{Uint16}) && ($xGlbCfg_ph->{UsedTrfTyps}{Uint16} == 1))
      {
        $strCode_s .= "#define SPI_CFG_ENA_TRF_TYP_UINT16\n";
      }
      if (defined($xGlbCfg_ph->{UsedTrfTyps}{Uint32}) && ($xGlbCfg_ph->{UsedTrfTyps}{Uint32} == 1))
      {
        $strCode_s .= "#define SPI_CFG_ENA_TRF_TYP_UINT32\n";
      }

      # other configuration macros
      $strCode_s .= GetMacro("SPI_CANCEL_API",                $xStdLut_ch{$xGlbCfg_ph->{CnclApi}});
      $strCode_s .= GetMacro("SPI_HW_STATUS_API",             $xStdLut_ch{$xGlbCfg_ph->{HwStApi}});
      $strCode_s .= GetMacro("SPI_VERSION_INFO_API",          $xStdLut_ch{$xGlbCfg_ph->{VersInfoApi}});
      $strCode_s .= GetMacro("SPI_DEV_ERROR_DETECT",          $xStdLut_ch{$xGlbCfg_ph->{DevErrDet}});
      $strCode_s .= GetMacro("SPI_INTERRUPTIBLE_SEQ_ALLOWED", $xStdLut_ch{$xGlbCfg_ph->{IntrSeqAllwd}});
      $strCode_s .= GetMacro("SPI_CHANNEL_BUFFERS_ALLOWED",   $xGlbCfg_ph->{ChBufAllwd} . "u");
      $strCode_s .= GetMacro("SPI_LEVEL_DELIVERED",           $xGlbCfg_ph->{LvlDlvrd} . "u");
      $strCode_s .= GetMacro("SPI_CFG_ENA_ERLY_NOTIF",        $xStdLut_ch{$xGlbCfg_ph->{EnaErlyNotif}});
      $strCode_s .= GetMacro("SPI_CFG_ENA_32_BIT",            $xStdLut_ch{$xGlbCfg_ph->{Ena32Bit}});
      $strCode_s .= GetMacro("SPI_CFG_AR41_BUF_TYP",          $xStdLut_ch{$xGlbCfg_ph->{Ar41BufTyp}});

      # monitoring macros
      $strCode_s .= "#define SPI_CFG_MEASURE_END_NOTIF_RUNTIME" if ($xGlbCfg_ph->{MonEndNotifRunTime});
      $strCode_s .= "#define SPI_CFG_MON_MAX_SEQ_LTCY"          if ($xGlbCfg_ph->{MonMaxSeqLtcy});
      $strCode_s .= "#define SPI_CFG_TRACE"                     if ($xGlbCfg_ph->{MonTrace});

      $strContent_s  =~ s/<\/SPI_GENERAL_MACROS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate sequence IDs
    {
      my $strCode_s = "// sequence IDs\n"
                    . "/* MR12 RULE 1.3, 5.2 VIOLATION:\n"
                    . "   According to compiler team all our compilers distinguish at least 256 characters. */\n";

      foreach my $strSeq_s (sort({$xGlbCfg_ph->{Seqs}{$a} <=> $xGlbCfg_ph->{Seqs}{$b}} keys(%{$xGlbCfg_ph->{Seqs}})))
      {
        $strCode_s .= GetMacro("SpiConf_SpiSequence_" . $strSeq_s, $xGlbCfg_ph->{Seqs}{$strSeq_s} . "u", 100);
      }

      $strContent_s  =~ s/<\/SPI_SEQUENCE_IDS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate job IDs
    {
      my $strCode_s = "// job IDs\n"
                    . "/* MR12 RULE 1.3, 5.2 VIOLATION:\n"
                    . "   According to compiler team all our compilers distinguish at least 256 characters. */\n";

      foreach my $strJob_s (sort({$xGlbCfg_ph->{Jobs}{$a} <=> $xGlbCfg_ph->{Jobs}{$b}} keys(%{$xGlbCfg_ph->{Jobs}})))
      {
        $strCode_s .= GetMacro("SpiConf_SpiJob_" . $strJob_s, $xGlbCfg_ph->{Jobs}{$strJob_s} . "u", 100);
      }

      $strContent_s  =~ s/<\/SPI_JOB_IDS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate channel IDs
    {
      my $strCode_s = "// channel IDs\n"
                    . "/* MR12 RULE 1.3, 5.2 VIOLATION:\n"
                    . "   According to compiler team all our compilers distinguish at least 256 characters. */\n";

      foreach my $strCh_s (sort({$xGlbCfg_ph->{Chs}{$a} <=> $xGlbCfg_ph->{Chs}{$b}} keys(%{$xGlbCfg_ph->{Chs}})))
      {
        $strCode_s .= GetMacro("SpiConf_SpiChannel_" . $strCh_s, $xGlbCfg_ph->{Chs}{$strCh_s} . "u", 100);
      }

      $strContent_s  =~ s/<\/SPI_CHANNEL_IDS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate HW unit IDs
    {
      my $strCode_s = "// HW unit IDs\n";

      foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                           keys(%{$xGlbCfg_ph->{HwUnits}})))
      {
        $strCode_s .= GetMacro("SpiConf_SpiHwUnit_" . $strHwUnit_s, $xGlbCfg_ph->{HwUnits}{$strHwUnit_s} . "u");
      }

      $strContent_s  =~ s/<\/SPI_HWUNIT_IDS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate macors with maximum number of sequences, jobs and channels
    {
      my $strCode_s = "";

      $strCode_s .= GetMacro("SPI_ABS_MAX_SEQUENCE", $xGlbCfg_ph->{NumSeqsMax} . "u"
                                                   , "//!< Define the absolute maximum number of sequences.")
                  . GetMacro("SPI_ABS_MAX_JOB"     , $xGlbCfg_ph->{NumJobsMax} . "u"
                                                   , "//!< Define the absolute maximum number of jobs.")
                  . GetMacro("SPI_ABS_MAX_CHANNEL" , $xGlbCfg_ph->{NumChsMax} . "u"
                                                   , "//!< Define the absolute maximum number of channels.")
                  . GetMacro("SPI_ABS_MAX_HWUNIT"  , $xGlbCfg_ph->{NumHwUnitsMax} . "u"
                                                   , "//!< Define the absolute maximum number of HW units.");

      $strContent_s  =~ s/<\/SPI_ABS_MAX_MACROS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate Spi_DataType and Spi_ConfigType
    {
      my $strCode_s = "";

      # generate Spi_DataType
      $strCode_s .= "// data type definition for the SPI transmit/receive word to be used to define Tx and Rx buffers\n"
                  . "typedef $xGlbCfg_ph->{DataType} Spi_DataType;\n\n";

      # generate Spi_DftDataType
      $strCode_s .= "// data type definition for the SPI transmit default data\n"
                  . "typedef $xGlbCfg_ph->{DftDataType} Spi_DftDataType;\n\n";

      # generate Spi_ConfigType
      $strCode_s .= "// post build configuration type\n"
                  . "typedef enum\n"
                  . "{\n";

      # loop over all post build configurations
      # -> sort by post build name to get reproducible code
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        $strCode_s .= "    Spi_Cfg_${ecucPbCfg_s}_e,\n";
      }

      $strCode_s .= "    Spi_Cfg_nrPbCfg_e\n"
                  . "} Spi_ConfigType;\n";

      $strContent_s  =~ s/<\/SPI_TYPE_DEFS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate extern declarations for PB configuration structures
    {
      my $strCode_s = "#define  SPI_START_SEC_CONST_SLOW_UNSPECIFIED\n"
                    . "#include \"Spi_Cfg_MemMap.h\"\n";

      # loop over all post build configurations
      # -> sort by post build name to get reproducible code
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        $strCode_s .= "extern const Spi_ConfigType $ecucPbCfg_s;\n"
      }

      $strCode_s .= "#define  SPI_STOP_SEC_CONST_SLOW_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

      $strContent_s  =~ s/<\/SPI_EXPORTS\/>/$strCode_s/;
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
        $strCode_s .= GetMacro("Spi_Config", $ecucPbCfg_a[0]);
      }
      else
      {
        # loop over all post build configurations
        # -> sort is already applied to array
        foreach my $ecucPbCfg_s (@ecucPbCfg_a)
        {
          $strCode_s .= GetMacro("Spi_Config" . GetPbCfgVrnt("SpiDriver", $ecucPbCfg_s), $ecucPbCfg_s);
        }
      }

      $strContent_s  =~ s/<\/SPI_PBCFG_REDEF\/>/$strCode_s/;
    }

    # write the filled in template to the output file
    conf_process::Log("Writing generated file \"$strGenFile_s\".");
    conf_process::GenerateFile($strPathCHeaders_s . $strGenFile_s, $strContent_s);
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate Spi_Cfg_Prv.h
  {
    my $strTemplateFile_s = "Spi_Cfg_Prv.ht";
    my $strGenFile_s      = "Spi_Cfg_Prv.h";
    my $strContent_s;

    conf_process::Log("Loading template file \"$strTemplateFile_s\".");

    open(TEMPLATE, '<' . $strPathSelf_s . $strTemplateFile_s)
      or conf_process::Exit("ERROR in configuration script of Spi: Template file \"$strTemplateFile_s\" not found.");
    {
      # read entire file at once
      local $/;
      $strContent_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    #-------------------------------------------------------------------------------------------------------------------
    # generate extern declartions for end notification functions
    {
      my $strCode_s = "";

      # loop over all end notification functions
      # -> sorting is not required here as GetAllEndNotif returns a sorted array
      foreach my $strEndNotif_s (GetAllEndNotif($xCfg_ph))
      {
        $strCode_s .= "extern void $strEndNotif_s(void);\n";
      }

      if ($strCode_s eq "")
      {
        $strCode_s = "// -> there are no end notification functions configured\n";
      }

      $strContent_s  =~ s/<\/SPI_EXT_END_NOTIF\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # add HW dependent header
    $strContent_s = Spi_Ext::GenHwDpdtHeader($strContent_s, $xCfg_ph, $xGlbCfg_ph);

    # write the filled in template to the output file
    conf_process::Log("Writing generated file \"$strGenFile_s\".");
    conf_process::GenerateFile($strPathCHeaders_s . $strGenFile_s, $strContent_s);
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate Spi_PBcfg.c
  {
    my $strTemplateFile_s = "Spi_PBcfg.ct";
    my $strGenFile_s      = "Spi_PBcfg.c";
    my $strContent_s;

    conf_process::Log("Loading template file \"$strTemplateFile_s\".");

    open(TEMPLATE, '<' . $strPathSelf_s . $strTemplateFile_s)
      or conf_process::Exit("ERROR in configuration script of Spi: Template file \"$strTemplateFile_s\" not found.");
    {
      # read entire file at once
      local $/;
      $strContent_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    #-------------------------------------------------------------------------------------------------------------------
    # generate channel lists
    {
      my $strCode_s = "";

      # build channel lists
      my $xChLists_pa = BuildChLists($xCfg_ph);

      # make a flat list from the list of channel lists
      $xChLists_pa = GetFlatList($xChLists_pa);

      $strCode_s .= "#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n"
                  . "const Spi_ChannelType Spi_Prv_xChList_acuo[" . scalar(@{$xChLists_pa}) . "u] =\n"
                  . "{\n"
                  . "    " . join(",\n    ", map($_ . "u", @{$xChLists_pa})) . ",\n"
                  . "};\n"
                  . "#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s  =~ s/<\/SPI_CH_LISTS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate job lists
    {
      my $strCode_s = "";

      # build job lists
      my $xJobLists_pa = BuildJobLists($xCfg_ph);

      # make a flat list from the list of job lists
      $xJobLists_pa = GetFlatList($xJobLists_pa);

      $strCode_s .= "#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n"
                  . "const Spi_JobType Spi_Prv_xJobList_acuo[" . scalar(@{$xJobLists_pa}) . "u] =\n"
                  . "{\n"
                  . "    " . join(",\n    ", map($_ . "u", @{$xJobLists_pa})) . ",\n"
                  . "};\n"
                  . "#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s  =~ s/<\/SPI_JOB_LISTS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate dependent sequences lists
    {
      my $strCode_s = "";

      # build dependent sequences lists
      my $xDpdtSeqLists_pa = BuildDpdtSeqLists($xCfg_ph);

      # make a flat list from the list of dependent sequences lists
      $xDpdtSeqLists_pa = GetFlatList($xDpdtSeqLists_pa);

      $strCode_s .= "#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n"
                  . "const Spi_SequenceType Spi_Prv_xDpdtSeqList_acuo[" . scalar(@{$xDpdtSeqLists_pa}) . "u] =\n"
                  . "{\n"
                  . "    " . join(",\n    ", map({ $_ eq "SPI_ABS_MAX_SEQUENCE" ? ($_) : ($_ . "u") }
                                                 @{$xDpdtSeqLists_pa})) . ",\n"
                  . "};\n"
                  . "#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s  =~ s/<\/SPI_DPDT_SEQ_LISTS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate channel configuration
    {
      my $strCode_s = "#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED\n"
                    . "#include \"Spi_Cfg_MemMap.h\"\n"
                    . "const Spi_NumberOfDataType Spi_Prv_xChCfg_aacou[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_CHANNEL] =\n"
                    . "{";

      # loop over all post build configurations
      # -> sort by post build name is required to get a defined order of PB data sets
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        $strCode_s .= "\n"
                    . "    // channel configuration for post build variant $ecucPbCfg_s\n"
                    . "    {\n";

        # loop over all channels of all post build configurations
        # -> sort by channel ID to get the correct order in the channel configuration array
        foreach my $strCh_s (sort({$xGlbCfg_ph->{Chs}{$a} <=> $xGlbCfg_ph->{Chs}{$b}}
                                   keys(%{$xGlbCfg_ph->{Chs}})))
        {
          # set default value for maximum channel length in case channel is not configured
          my $lenMax_s = 0;

          # get channel index
          my $idxCh_s  = $xGlbCfg_ph->{Chs}{$strCh_s};

          # check if the current channel is configured in the current PB variant
          if (exists($xCfg_ph->{$ecucPbCfg_s}{Chs}{$strCh_s}))
          {
            # channel is configured, get maximum length of channel (number of SPI words)
            $lenMax_s = $xCfg_ph->{$ecucPbCfg_s}{Chs}{$strCh_s}{MaxLen};
          }

          # add code for channel to array
          $strCode_s .= "        " . sprintf("%-7s // channel $strCh_s (ID $idxCh_s)\n", "${lenMax_s}u,");
        }

        # close configuration structure of inner array
        $strCode_s .= "    },\n";
      }

      # close configuration structure of outer array
      $strCode_s .= "};\n"
                  . "#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s  =~ s/<\/SPI_CH_CFGS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate job configuration
    {
      my $strCode_s = "#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED\n"
                    . "#include \"Spi_Cfg_MemMap.h\"\n"
                    . "const Spi_Prv_xJobCfg_tst Spi_Prv_xJobCfg_aacst[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_JOB] =\n"
                    . "{\n"
                    . "    // void (* xJobEndNotif_pfct)(void);\n"
                    . "    // Spi_DftDataType             xDftData_uo;\n"
                    . "    // uint16                      idxChList_u16;\n"
                    . "    // uint8                       nrChs_u8;\n"
                    . "    // uint8                       idxPrio_u8;\n"
                    . "    // Spi_HWUnitType              idxHwUnit_u8;\n"
                    . "    // uint8                       idxDevCfg_u8;\n";

      # loop over all post build configurations
      # -> sort by post build name is required to get a defined order of PB data sets
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        $strCode_s .= "\n"
                    . "    // job configuration for post build variant $ecucPbCfg_s\n"
                    . "    {\n";

        # loop over all jobs of all post build configurations
        # -> sort by job ID to get the correct order in the array of job configuration structures
        foreach my $strJob_s (sort({$xGlbCfg_ph->{Jobs}{$a} <=> $xGlbCfg_ph->{Jobs}{$b}}
                                   keys(%{$xGlbCfg_ph->{Jobs}})))
        {
          my $idxJob_s = $xGlbCfg_ph->{Jobs}{$strJob_s};

          # check if the current job is configured in the current PB variant
          if (exists($xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s}))
          {
            # job is configured
            # -> add valid entry in the job configuration

            my $strEndNotif_s;
            my $xJob_ph = $xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s};

            # add address operator in front of end notification function pointer if applicable
            $strEndNotif_s = $xJob_ph->{EndNotif};
            $strEndNotif_s = "&" . $strEndNotif_s if ($strEndNotif_s ne "NULL_PTR");

            # add job configuration
            # -> use default data of the 1st channel
            $strCode_s .= "        // job $strJob_s (ID $idxJob_s)\n"
                        . "        {\n"
                        . "            $strEndNotif_s,\n"
                        . "            " . sprintf("0x%08Xu,\n",
                                                   $xCfg_ph->{$ecucPbCfg_s}{Chs}{$xJob_ph->{ChList}->[0]}{DftData})
                        . "            $xJob_ph->{ChListIdx}u,\n"
                        . "            " . scalar(@{$xJob_ph->{ChList}}) . "u,\n"
                        . "            $xJob_ph->{Prio}u,\n"
                        . "            $xGlbCfg_ph->{HwUnits}{$xJob_ph->{DevCfg}{HwUnit}}u,\n"
                        . "            $xJob_ph->{DevCfgIdx}u,\n"
                        . "        },\n";
          }
          else
          {
            # job is not configured in the current PB variant
            # -> add dummy entry to fill in the array element of the current job ID
            # -> this also marks the job as not configured for DET checks
            $strCode_s .= "        // dummy entry for job $strJob_s (ID $idxJob_s)\n"
                        . "        {\n"
                        . "            NULL_PTR,\n"
                        . "            0u,\n"
                        . "            0u,\n"
                        . "            0u,\n"
                        . "            0u,\n"
                        . "            0u,\n"
                        . "            SPI_CFG_NUM_DEV_CFG,\n"
                        . "        },\n";
          }
        }

        # close configuration structure of inner array
        $strCode_s .= "    },\n";
      }

      # close configuration structure of outer array
      $strCode_s .= "};\n"
                  . "#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s  =~ s/<\/SPI_JOB_CFGS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate sequence configuration
    {
      my %strTrueFalse_ch = ( 0 => "FALSE", 1 => "TRUE");

      my $strCode_s = "#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED\n"
                    . "#include \"Spi_Cfg_MemMap.h\"\n"
                    . "const Spi_Prv_xSeqCfg_tst Spi_Prv_xSeqCfg_aacst[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_SEQUENCE] =\n"
                    . "{\n"
                    . "    // void (* xSeqEndNotif_pfct)(void);\n"
                    . "    // uint16                      idxDpdtSeqList_u16;\n"
                    . "    // uint16                      idxJobList_u16;\n"
                    . "    // uint8                       nrJobs_u8;\n"
                    . "    // boolean                     stIntrptSeq_b;\n";

      # loop over all post build configurations
      # -> sort by post build name is required to get a defined order of PB data sets
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        $strCode_s .= "\n"
                    . "    // sequence configuration for post build variant $ecucPbCfg_s\n"
                    . "    {\n";

        # loop over all sequences of all post build configurations
        # -> sort by sequence ID to get the correct order in the array of sequence configuration structures
        foreach my $strSeq_s (sort({$xGlbCfg_ph->{Seqs}{$a} <=> $xGlbCfg_ph->{Seqs}{$b}}
                                   keys(%{$xGlbCfg_ph->{Seqs}})))
        {
          my $idxSeq_s = $xGlbCfg_ph->{Seqs}{$strSeq_s};

          # check if the current sequence is configured in the current PB variant
          if (exists($xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}))
          {
            # sequence is configured
            # -> add valid entry in the sequence configuration

            my $strEndNotif_s;
            my $xSeq_ph = $xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s};

            # add address operator in front of end notification function pointer if applicable
            $strEndNotif_s = $xSeq_ph->{EndNotif};
            $strEndNotif_s = "&" . $strEndNotif_s if ($strEndNotif_s ne "NULL_PTR");

            # add sequence configuration for the current ID
            $strCode_s .= "        // sequence $strSeq_s (ID $idxSeq_s)\n"
                        . "        {\n"
                        . "            $strEndNotif_s,\n"
                        . "            $xSeq_ph->{DpdtSeqListIdx}u,\n"
                        . "            $xSeq_ph->{JobListIdx}u,\n"
                        . "            " . scalar(@{$xSeq_ph->{JobList}}) . "u,\n"
                        . "            $strTrueFalse_ch{$xSeq_ph->{Intr}}\n"
                        . "        },\n";
          }
          else
          {
            # sequence is not configured in the current PB variant
            # -> add dummy entry to fill in the array element of the current sequence ID
            # -> this also marks the sequence as not configured for DET checks
            $strCode_s .= "        // dummy entry for sequence $strSeq_s (ID $idxSeq_s)\n"
                        . "        {\n"
                        . "            NULL_PTR,\n"
                        . "            0u,\n"
                        . "            0u,\n"
                        . "            0u,\n"
                        . "            FALSE\n"
                        . "        },\n";
          }
        }

        # close configuration structure of inner array
        $strCode_s .= "    },\n";
      }

      # close configuration structure of outer array
      $strCode_s .= "};\n"
                  . "#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s  =~ s/<\/SPI_SEQ_CFGS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # generate Spi_ConfigType configuration
    {
      my $strCode_s = "#define  SPI_START_SEC_CONST_SLOW_UNSPECIFIED\n"
                    . "#include \"Spi_Cfg_MemMap.h\"\n";

      # loop over all post build configurations
      # -> sort by post build name is required to get a defined order of PB data sets
      foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
      {
        $strCode_s .= "const Spi_ConfigType $ecucPbCfg_s = Spi_Cfg_${ecucPbCfg_s}_e;\n";
      }

      $strCode_s .= "#define  SPI_STOP_SEC_CONST_SLOW_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

      # put generated code into template
      $strContent_s  =~ s/<\/SPI_PB_CFGS\/>/$strCode_s/;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # add HW dependent code
    $strContent_s = Spi_Ext::GenHwDpdtCode($strContent_s, $xCfg_ph, $xGlbCfg_ph);

    # write the filled in template to the output file
    conf_process::Log("Writing generated file \"$strGenFile_s\".");
    conf_process::GenerateFile($strPathCSources_s . $strGenFile_s, $strContent_s);
  }

  #---------------------------------------------------------------------------------------------------------------------
  # forward HW dependent configuration to BootCtrl
  # -> done at this point because the needed register values are calculated in Spi_Ext::EvalHwDpdtCfg()
  #    and in Spi_Ext::GenHwDpdtCode()

  Spi_Ext::BootCtrlFwd($xCfg_ph, $xGlbCfg_ph);

  #---------------------------------------------------------------------------------------------------------------------
  # generate report
  {
    my $strGenFile_s = "Spi_Report.txt";
    my $strReport_s  = GenReport($xCfg_ph, $xGlbCfg_ph);

    # write the output file
    conf_process::Log("Writing generated file \"$strGenFile_s\".");
    conf_process::GenerateFile($strPathReports_s . $strGenFile_s, $strReport_s);
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate storable object of internal hash to be able to use this hash in offline tools
  # -> storable keeps internal hash references working which is not possible with Data Dumper
  store($xCfg_ph, $strPathDumps_s . "Spi_DumpCfgHash.bin");

  #---------------------------------------------------------------------------------------------------------------------
  # exit in case errors where found
  if ($strErrorLog_s ne "")
  {
    conf_process::Exit($strErrorLog_s);
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Get all end notifications configured (for sequences and jobs) as a sorted list
#-----------------------------------------------------------------------------------------------------------------------
sub GetAllEndNotif
{
  my $xCfg_ph = $_[0];

  my %xEndNotif_h = ();

  # loop over all post build configurations
  # -> sorting is not required at this point as the final list of end notification functions will be sorted on return
  foreach my $ecucPbCfg_s (keys(%{$xCfg_ph}))
  {
    # loop over all jobs in current post build configuration
    # -> sorting is not required at this point as the final list of end notification functions will be sorted on return
    foreach my $strJob_s (keys(%{$xCfg_ph->{$ecucPbCfg_s}{Jobs}}))
    {
      if ($xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s}{EndNotif} ne "NULL_PTR")
      {
        # collect end notification function if it is not a NULL_PTR
        # -> using a hash automatically removes duplicates
        $xEndNotif_h{$xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s}{EndNotif}} = defined;
      }
    }

    # loop over all sequences in current post build configuration
    # -> sorting is not required at this point as the final list of end notification functions will be sorted on return
    foreach my $strSeq_s (keys(%{$xCfg_ph->{$ecucPbCfg_s}{Seqs}}))
    {
      if ($xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}{EndNotif} ne "NULL_PTR")
      {
        # collect end notification function if it is not a NULL_PTR
        # -> using a hash automatically removes duplicates
        $xEndNotif_h{$xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}{EndNotif}} = defined;
      }
    }
  }

  # return sorted list of all end notification functions
  return(sort(keys(%xEndNotif_h)));
}


#-----------------------------------------------------------------------------------------------------------------------
# Build channel lists referenced by jobs
# -> this function and its called sub-functions assume that the referenced channels exist
# -> this is validated during reading of the configuration
#-----------------------------------------------------------------------------------------------------------------------
sub BuildChLists
{
  my $xCfg_ph = $_[0];

  my @xChLists_a = ();

  # loop over all post build configurations
  # -> use sorted manner to ensure reproducable output
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all jobs in current post build configuration
    # -> use sorted manner to ensure reproducable output
    foreach my $strJob_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{Jobs}})))
    {
      # build list of channel IDs of the channels assigned to the current job
      my @xSearchList_a = map({$xCfg_ph->{$ecucPbCfg_s}{Chs}{$_}{Id}}
                              @{$xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s}{ChList}});

      # get and store index to channel list in job configuration info
      # -> use the 2nd return parameter which is the index to the flat list used for the channel lists
      $xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s}{ChListIdx} = (GetMatchingIdx(\@xChLists_a, \@xSearchList_a))[1];
    }
  }

  # return reference to list of channel lists for further processing by caller
  return(\@xChLists_a);
}


#-----------------------------------------------------------------------------------------------------------------------
# Build jobs lists referenced by sequences
# -> this function and its called sub-functions assume that the referenced jobs exist
# -> this is validated during reading of the configuration
#-----------------------------------------------------------------------------------------------------------------------
sub BuildJobLists
{
  my $xCfg_ph = $_[0];

  my @xJobLists_a = ();

  # loop over all post build configurations
  # -> use sorted manner to ensure reproducable output
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all sequences in current post build configuration
    # -> use sorted manner to ensure reproducable output
    foreach my $strSeq_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{Seqs}})))
    {
      # build list of job IDs of the jobs assigned to the current sequence
      my @xSearchList_a = map({$xCfg_ph->{$ecucPbCfg_s}{Jobs}{$_}{Id}}
                              @{$xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}{JobList}});

      # get and store index to job list in sequence configuration info
      # -> use the 2nd return parameter which is the index to the flat list used for the job lists
      $xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}{JobListIdx} = (GetMatchingIdx(\@xJobLists_a, \@xSearchList_a))[1];
    }
  }

  # return reference to list of job lists for further processing by caller
  return(\@xJobLists_a);
}


#-----------------------------------------------------------------------------------------------------------------------
# Build dependent sequence lists referenced by sequences
# -> this function and its called sub-functions assume that the referenced jobs exist
# -> this is validated during reading of the configuration
#-----------------------------------------------------------------------------------------------------------------------
sub BuildDpdtSeqLists
{
  my $xCfg_ph = $_[0];

  # initialize dependent sequence list with SPI_ABS_MAX_SEQUENCE to have at least one entry
  # -> this also allows to use index 0 as a marker that there are no dependent sequences
  # -> note that @xDpdtSeqLists_a is a list of lists, hence the usage of the anonymous array within the array init
  my @xDpdtSeqLists_a = (["SPI_ABS_MAX_SEQUENCE"]);

  # loop over all post build configurations
  # -> use sorted manner to ensure reproducable output
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all sequences in current post build configuration
    # -> use sorted manner to ensure reproducable output
    foreach my $strSeq_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{Seqs}})))
    {
      my %xDpdtSeqs_h = ();
      my @xSearchList_a;

      # search for dependent sequences
      # -> build a hash which keys reflect the sequences which have a job dependency to the current sequence
      # -> use the job specific array "UsdBySeqs" which contains a list of all sequences which are using the job
      #    -> this list is built during evaluation of the SPI configuration
      # -> sorting is not required here as only a hash is built which has no defined order

      # loop over all jobs of the current sequence
      foreach my $strJob_s (@{$xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}{JobList}})
      {
        # loop over all sequences using the current job
        foreach my $strUsdSeq_s (@{$xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s}{UsdBySeqs}})
        {
          # skip sequence for which the dependecy is generated for
          next if ($strSeq_s eq $strUsdSeq_s);

          # add sequence used by job to dependent sequences hash
          # -> to automatically remove duplicates the hash key is used to collect the dependent sequences
          # -> duplicates can occur in case 2 or more jobs are used by the same 2 or more sequences
          $xDpdtSeqs_h{$strUsdSeq_s} = defined;
        }
      }

      # in case dependent sequences are found create a dependent sequences list
      if (scalar(keys(%xDpdtSeqs_h)) > 0)
      {
        # build list of sequence IDs of the dependent sequences
        # -> sorting is required to get a defined list of the IDs of the dependent sequences
        @xSearchList_a = sort({$a <=> $b} map({$xCfg_ph->{$ecucPbCfg_s}{Seqs}{$_}{Id}} keys(%xDpdtSeqs_h)));

        # add end marker to dependent sequences list
        push(@xSearchList_a, "SPI_ABS_MAX_SEQUENCE");

        # get and store index to dependent sequences list in sequence configuration info
        # -> use the 2nd return parameter which is the index to the flat list used for the dependent sequence lists
        $xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}{DpdtSeqListIdx} = (GetMatchingIdx(\@xDpdtSeqLists_a,
                                                                                    \@xSearchList_a))[1];
      }
      else
      {
        # there are no dependent sequences
        # -> set index to 0 which corresponds to "no dependent sequences"
        $xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}{DpdtSeqListIdx} = 0;
      }
    }
  }

  # return reference to list of dependent sequence lists for further processing by caller
  return(\@xDpdtSeqLists_a);
}


#-----------------------------------------------------------------------------------------------------------------------
# Prepare AUTOSAR configuration (add IDs)
#-----------------------------------------------------------------------------------------------------------------------
sub Prepare
{
  my $strErrorLog_s = "";
  my $ecucSpi_ph;

  # get SPI branch of configuration tree
  $ecucSpi_ph = conf_process::Pop("Spi");

  # if at least one post build configuration is present, generate IDs and forward RB specific tags to AUTOSAR tags
  if (exists($ecucSpi_ph->{SpiDriver}))
  {
    GenrIds($ecucSpi_ph->{SpiDriver}, \$strErrorLog_s);

    FwdRbToAr($ecucSpi_ph->{SpiDriver}, \$strErrorLog_s);
  }

  # exit in case errors where found
  if ($strErrorLog_s ne "")
  {
    conf_process::Exit($strErrorLog_s);
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Generate IDs
# -> IDs are pre-compile
# -> same short name in different post build data sets must have same ID (ensured during ID generation)
#-----------------------------------------------------------------------------------------------------------------------
sub GenrIds
{
  my $ecucPbCfgs_pa  = $_[0];
  my $strErrorLog_ps = $_[1];

  my %xIdByShortName_h = ();
  my %xShortNameById_h = ();

  my @xSelfFwd_a = ();

  my @strCntnrWithIds_ca = ("SpiChannel", "SpiJob", "SpiSequence");

  #---------------------------------------------------------------------------------------------------------------------
  # collect existing IDs and short names

  # loop over all post build configurations
  # -> sort by post build short name to get a defined order of error messaging
  # -> this code is only reached if at least one post build variant is present, no additional check is required
  foreach my $ecucPbCfg_ph (sort({$a->{SpiDriver__KEY}{content} cmp $b->{SpiDriver__KEY}{content}} @{$ecucPbCfgs_pa}))
  {
    my $ecucPbCfg_s        = $ecucPbCfg_ph->{SpiDriver__KEY}{content};
    my $ecucPbCfgFileRef_s = $ecucPbCfg_ph->{FileRef};

    # iterate over all containers with IDs
    # -> order is defined by list of containers with IDs
    foreach my $strCntnr_s (@strCntnrWithIds_ca)
    {
      # if container is not present continue with the next container
      next if (!exists($ecucPbCfg_ph->{$strCntnr_s}));

      # iterate over all configured containers
      # -> sort by container short name to get a defined order of error messaging
      foreach my $xCntnr_ph (sort({$a->{$strCntnr_s . "__KEY"}{content} cmp $b->{$strCntnr_s . "__KEY"}{content}}
                                  @{$ecucPbCfg_ph->{$strCntnr_s}}))
      {
        # get short name
        my $strShortName_s = $xCntnr_ph->{$strCntnr_s . "__KEY"}{content};

        # check if ID is configured
        if (exists($xCntnr_ph->{$strCntnr_s . "Id"}) && defined($xCntnr_ph->{$strCntnr_s . "Id"}{content}))
        {
          my $nrId_s = $xCntnr_ph->{$strCntnr_s . "Id"}{content};

          # check if ID is already used for a different short name
          if (   (exists($xShortNameById_h{$strCntnr_s}{$nrId_s}))
              && ($xShortNameById_h{$strCntnr_s}{$nrId_s} ne $strShortName_s))
          {
            ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                                . "\n"
                                . "  ID $nrId_s configured for container $strCntnr_s with short name $strShortName_s " .
                                    "is already used for $xShortNameById_h{$strCntnr_s}{$nrId_s}.\n"
                                . "    PB config set: $ecucPbCfg_s\n"
                                . "\n"
                                . "  Recommended solution:\n"
                                . "    Remove configured ID -> it will be assigned automatically.\n\n";
          }
          # check if short name has already a different ID configured
          elsif (   (exists($xIdByShortName_h{$strCntnr_s}{$strShortName_s}))
                 && ($xIdByShortName_h{$strCntnr_s}{$strShortName_s} != $nrId_s))
          {
            ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                                . "\n"
                                . "  Configured ID of container $strCntnr_s with short name $strShortName_s " .
                                    "is not unique: $nrId_s and $xIdByShortName_h{$strCntnr_s}{$strShortName_s}\n"
                                . "    PB config set: $ecucPbCfg_s\n"
                                . "\n"
                                . "  Recommended solution:\n"
                                . "    Remove configured ID -> it will be assigned automatically.\n\n";
          }
          else
          {
            # mark ID as used and assign it to short name (collect short name)
            $xShortNameById_h{$strCntnr_s}{$nrId_s} = $strShortName_s;
            $xIdByShortName_h{$strCntnr_s}{$strShortName_s} = $nrId_s;
          }
        }
        else
        {
          # collect short name
          # -> as ID is not configured set it to undef for later assignment
          $xIdByShortName_h{$strCntnr_s}{$strShortName_s} = undef;
        }
      }
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # assign IDs (if not configured)

  # iterate over all containers with IDs
  # -> order is defined by list of containers with IDs
  foreach my $strCntnr_s (@strCntnrWithIds_ca)
  {
    # if container is not present continue with the next container
    next if (!exists($xIdByShortName_h{$strCntnr_s}));

    # sort by the short name to get a defined order for IDs which are generated
    foreach my $strShortName_s (sort(keys(%{$xIdByShortName_h{$strCntnr_s}})))
    {
      my $nrNxtId_s = 0;

      # check if ID is not configured
      if (!defined($xIdByShortName_h{$strCntnr_s}{$strShortName_s}))
      {
        # no ID assigned yet
        # -> find next free ID
        while (exists($xShortNameById_h{$strCntnr_s}{$nrNxtId_s}))
        {
          $nrNxtId_s++;
        }

        # mark ID as used and assign it to short name
        $xShortNameById_h{$strCntnr_s}{$nrNxtId_s} = $strShortName_s;
        $xIdByShortName_h{$strCntnr_s}{$strShortName_s} = $nrNxtId_s;
      }
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # check if there are gaps in IDs

  # iterate over all containers with IDs
  # -> order is defined by list of containers with IDs
  foreach my $strCntnr_s (@strCntnrWithIds_ca)
  {
    # if container is not present continue with the next container
    next if (!exists($xShortNameById_h{$strCntnr_s}));

    # get numerically sorted list of IDs
    my @xIds_a = sort({$a <=> $b} keys(%{$xShortNameById_h{$strCntnr_s}}));

    # loop while there are IDs present and the last ID is greater than the number of IDs (+1)
    # -> there is a gap in IDs
    while ((scalar(@xIds_a) > 0) && (scalar(@xIds_a) != ($xIds_a[-1] + 1)))
    {
      # get ID causing a gap
      # -> remove it from the list of IDs to check the remaining IDs in the next loop
      my $xId_s = pop(@xIds_a);

      ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                          . "\n"
                          . "  Configured ID $xId_s of container $strCntnr_s with short name " .
                              "$xShortNameById_h{$strCntnr_s}{$xId_s} causes a gap in the ID numbering.\n"
                          . "\n"
                          . "  Recommended solution:\n"
                          . "    Remove configured ID -> it will be assigned automatically.\n\n";
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # forward IDs (if not configured)

  # loop over all post build configurations
  # -> sort by post build short name to get a defined order of error messaging
  foreach my $ecucPbCfg_ph (sort({$a->{SpiDriver__KEY}{content} cmp $b->{SpiDriver__KEY}{content}} @{$ecucPbCfgs_pa}))
  {
    my $ecucPbCfg_s        = $ecucPbCfg_ph->{SpiDriver__KEY}{content};
    my $ecucPbCfgFileRef_s = $ecucPbCfg_ph->{FileRef};
    my %xSelfFwdPb_h       = ();

    # iterate over all containers with IDs
    # -> order is defined by list of containers with IDs
    foreach my $strCntnr_s (@strCntnrWithIds_ca)
    {
      # if container is not present continue with the next container
      next if (!exists($ecucPbCfg_ph->{$strCntnr_s}));

      # iterate over all configured containers
      # -> sort by container short name to get a defined forwarding order
      foreach my $xCntnr_ph (sort({$a->{$strCntnr_s . "__KEY"}{content} cmp $b->{$strCntnr_s . "__KEY"}{content}}
                                  @{$ecucPbCfg_ph->{$strCntnr_s}}))
      {
        # check if ID is not configured
        if (!(exists($xCntnr_ph->{$strCntnr_s . "Id"}) && defined($xCntnr_ph->{$strCntnr_s . "Id"}{content})))
        {
          my %xId_h = ();

          # get short name
          my $strShortName_s = $xCntnr_ph->{$strCntnr_s . "__KEY"}{content};

          # add short name and ID
          $xId_h{$strCntnr_s . "__KEY"}{content} = $strShortName_s;
          $xId_h{$strCntnr_s . "Id"}{content}    = $xIdByShortName_h{$strCntnr_s}{$strShortName_s};

          # add to forward data
          push(@{$xSelfFwdPb_h{$strCntnr_s}}, \%xId_h);
        }
      }
    }

    # complete forward hash for current post build variant if any forward requests are present
    if (scalar(keys(%xSelfFwdPb_h)) > 0)
    {
      # add post build variant key
      $xSelfFwdPb_h{SpiDriver__KEY} = {content => $ecucPbCfg_s};

      push(@xSelfFwd_a, \%xSelfFwdPb_h);
    }
  }

  # complete forward hash and forward if any forward requests are present
  if (scalar(@xSelfFwd_a) > 0)
  {
    conf_process::Push(
      "Spi",
      ["Spi"],
      {
        Spi__KEY  => {content => "Spi"},
        SpiDriver => \@xSelfFwd_a
      },
      '/AUTOSAR_Spi/EcucModuleDefs'
    );
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Forward RB to AUTOSAR
# -> translate and forward RB specific SPI configuration to AR SPI configuration
#-----------------------------------------------------------------------------------------------------------------------
sub FwdRbToAr
{
  my $ecucPbCfgs_pa  = $_[0];
  my $strErrorLog_ps = $_[1];

  my @xSelfFwd_a   = ();
  my %numHwUnits_h = ();

  my $xRbHwUnitCfg_ph = GetRbHwUnitCfg($ecucPbCfgs_pa, $strErrorLog_ps);

  # loop over all post build configurations
  # -> sort by post build short name to get a defined order of forwarding and error messaging
  # -> this code is only reached if at least one post build variant is present, no additional check is required
  foreach my $ecucPbCfg_ph (sort({$a->{SpiDriver__KEY}{content} cmp $b->{SpiDriver__KEY}{content}} @{$ecucPbCfgs_pa}))
  {
    my $ecucPbCfg_s        = $ecucPbCfg_ph->{SpiDriver__KEY}{content};
    my $ecucPbCfgFileRef_s = $ecucPbCfg_ph->{FileRef};

    my @xExtDev_a = ();

    # if SpiExternalDevice container is not present in current PB config continue with the next PB config
    next if (!exists($ecucPbCfg_ph->{SpiExternalDevice}));

    # iterate over all configured external devices
    # -> sort by container short name to get a defined order of forwarding and error messaging
    foreach my $ecucSpiDevCfg_ph (sort({$a->{SpiExternalDevice__KEY}{content} cmp $b->{SpiExternalDevice__KEY}{content}}
                                       @{$ecucPbCfg_ph->{SpiExternalDevice}}))
    {
      # get short name
      my $strDev_s = $ecucSpiDevCfg_ph->{SpiExternalDevice__KEY}{content};

      my %xExtDev_h = ();

      # check if the SPI external device is configured in RB specific HwUnit configuration
      # -> the SpiExternalDevice container is extended by properties configured in the RB specific HwUnit configuration
      # -> in case a property is already set it is checked for consistency
      # -> use "exists" on PB config first to prevent implicit creation of the hash key
      if (   exists($xRbHwUnitCfg_ph->{$ecucPbCfg_s})
          && exists($xRbHwUnitCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s}))
      {
        # get device specific chip select configuration
        my $xCsCfg_ph = $xRbHwUnitCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s};

        # if no baud rate is configured ...
        if (!exists($ecucSpiDevCfg_ph->{SpiBaudrate}))
        {
          # ... use the default baudrate
          $xExtDev_h{SpiBaudrate}{content} = $xCsCfg_ph->{DftBaudRate};
        }

        # check and set chip select
        if (   exists($ecucSpiDevCfg_ph->{SpiCsIdentifier})
            && ($ecucSpiDevCfg_ph->{SpiCsIdentifier}{content} ne $xCsCfg_ph->{Cs}))
        {
          ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                              . "\n"
                              . "  Chip select identifier configuration mismatch for device $strDev_s:\n"
                              . "    PB config set: $ecucPbCfg_s\n"
                              . "    SpiRbHwUnitCfg short name: $xCsCfg_ph->{HwUnit}\n"
                              . "      SpiRbCsCfg short name: $xCsCfg_ph->{Cs}\n"
                              . "    SpiExternalDevice short name: $strDev_s\n"
                              . "      SpiCsIdentifier: $ecucSpiDevCfg_ph->{SpiCsIdentifier}{content}\n"
                              . "\n"
                              . "  Recommended solution:\n"
                              . "    Remove conflicting SpiExternalDevice configuration and use SpiRbHwUnitCfg.\n\n";
        }
        else
        {
          $xExtDev_h{SpiCsIdentifier}{content} = $xCsCfg_ph->{Cs};
        }

        # check and set CS active polarity
        if (   exists($ecucSpiDevCfg_ph->{SpiCsPolarity})
            && ($ecucSpiDevCfg_ph->{SpiCsPolarity}{content} ne $xCsCfg_ph->{CsActvPol}))
        {
          ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                              . "\n"
                              . "  Chip select polarity configuration mismatch for device $strDev_s:\n"
                              . "    PB config set: $ecucPbCfg_s\n"
                              . "    SpiRbHwUnitCfg short name: $xCsCfg_ph->{HwUnit}\n"
                              . "      SpiRbCsCfg short name: $xCsCfg_ph->{Cs}\n"
                              . "        SpiRbCsActvPol: $xCsCfg_ph->{CsActvPol}\n"
                              . "    SpiExternalDevice short name: $strDev_s\n"
                              . "      SpiCsPolarity: $ecucSpiDevCfg_ph->{SpiCsPolarity}{content}\n"
                              . "\n"
                              . "  Recommended solution:\n"
                              . "    Remove conflicting SpiExternalDevice configuration and use SpiRbHwUnitCfg.\n\n";
        }
        else
        {
          $xExtDev_h{SpiCsPolarity}{content} = $xCsCfg_ph->{CsActvPol};
        }

        # check and set CS selection setting
        if (   exists($ecucSpiDevCfg_ph->{SpiCsSelection})
            && ($ecucSpiDevCfg_ph->{SpiCsSelection}{content} ne "CS_VIA_PERIPHERAL_ENGINE"))
        {
          ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                              . "\n"
                              . "  Chip select selection configuration mismatch for device $strDev_s:\n"
                              . "    PB config set: $ecucPbCfg_s\n"
                              . "    SpiExternalDevice short name: $strDev_s\n"
                              . "      SpiCsSelection: $ecucSpiDevCfg_ph->{SpiCsSelection}{content}\n"
                              . "\n"
                              . "  Recommended solution:\n"
                              . "    Remove conflicting SpiExternalDevice configuration and use SpiRbHwUnitCfg.\n\n";
        }
        else
        {
          $xExtDev_h{SpiCsSelection}{content} = "CS_VIA_PERIPHERAL_ENGINE";
        }

        # check and set CS enable setting
        if (   exists($ecucSpiDevCfg_ph->{SpiEnableCs})
            && (GetBoolean($ecucSpiDevCfg_ph->{SpiEnableCs}{content}) != 1))
        {
          ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                              . "\n"
                              . "  Chip select enable configuration mismatch for device $strDev_s:\n"
                              . "    PB config set: $ecucPbCfg_s\n"
                              . "    SpiExternalDevice short name: $strDev_s\n"
                              . "      SpiEnableCs: $ecucSpiDevCfg_ph->{SpiEnableCs}{content}\n"
                              . "\n"
                              . "  Recommended solution:\n"
                              . "    Remove conflicting SpiExternalDevice configuration and use SpiRbHwUnitCfg.\n\n";
        }
        else
        {
          $xExtDev_h{SpiEnableCs}{content} = 1;
        }

        # check and set HW unit
        if (   exists($ecucSpiDevCfg_ph->{SpiHwUnit})
            && ($ecucSpiDevCfg_ph->{SpiHwUnit}{content} ne $xCsCfg_ph->{HwUnit}))
        {
          ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                              . "\n"
                              . "  HW unit configuration mismatch for device $strDev_s:\n"
                              . "    PB config set: $ecucPbCfg_s\n"
                              . "    SpiRbHwUnitCfg short name: $xCsCfg_ph->{HwUnit}\n"
                              . "    SpiExternalDevice short name: $strDev_s\n"
                              . "      SpiHwUnit: $ecucSpiDevCfg_ph->{SpiHwUnit}{content}\n"
                              . "\n"
                              . "  Recommended solution:\n"
                              . "    Remove conflicting SpiExternalDevice configuration and use SpiRbHwUnitCfg.\n\n";
        }
        else
        {
          $xExtDev_h{SpiHwUnit}{content} = $xCsCfg_ph->{HwUnit};

          # mark the HW unit also in the hash to count the number of used HW units
          $numHwUnits_h{$xCsCfg_ph->{HwUnit}} = 1;
        }

        # check and set clock idle level
        if (   exists($ecucSpiDevCfg_ph->{SpiShiftClockIdleLevel})
            && ($ecucSpiDevCfg_ph->{SpiShiftClockIdleLevel}{content} ne $xCsCfg_ph->{ClkIdlPol}))
        {
          ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                              . "\n"
                              . "  Clock idle level configuration mismatch for device $strDev_s:\n"
                              . "    PB config set: $ecucPbCfg_s\n"
                              . "    SpiRbHwUnitCfg short name: $xCsCfg_ph->{HwUnit}\n"
                              . "      SpiRbCsCfg short name: $xCsCfg_ph->{Cs}\n"
                              . "        SpiRbClkIdlPol: $xCsCfg_ph->{ClkIdlPol}\n"
                              . "    SpiExternalDevice short name: $strDev_s\n"
                              . "      SpiShiftClockIdleLevel: $ecucSpiDevCfg_ph->{SpiShiftClockIdleLevel}{content}\n"
                              . "\n"
                              . "  Recommended solution:\n"
                              . "    Remove conflicting SpiExternalDevice configuration and use SpiRbHwUnitCfg.\n\n";
        }
        else
        {
          $xExtDev_h{SpiShiftClockIdleLevel}{content} = $xCsCfg_ph->{ClkIdlPol};
        }
      }

      # if the HW unit is configured in SpiExternalDevice, mark it in the HW unit count hash
      if (exists($ecucSpiDevCfg_ph->{SpiHwUnit}))
      {
        $numHwUnits_h{$ecucSpiDevCfg_ph->{SpiHwUnit}{content}} = 1;
      }

      # in case there are any external device tags set add short name (key value) and add to list of external devices
      if (scalar(keys(%xExtDev_h)) > 0)
      {
        $xExtDev_h{SpiExternalDevice__KEY}{content} = $strDev_s;

        push(@xExtDev_a, \%xExtDev_h);
      }
    }

    # complete forward hash for current post build variant if any forward requests are present
    # and add to list of PB configurations
    if (scalar(@xExtDev_a) > 0)
    {
      push(@xSelfFwd_a,
           {
             SpiDriver__KEY    => {content => $ecucPbCfg_s},
             SpiExternalDevice => \@xExtDev_a
           });
    }
  }

  # complete forward hash and forward if any forward requests are present
  if (scalar(@xSelfFwd_a) > 0)
  {
    conf_process::Push(
      "Spi",
      ["Spi"],
      {
        Spi__KEY  => {content => "Spi"},
        SpiDriver => \@xSelfFwd_a
      },
      '/AUTOSAR_Spi/EcucModuleDefs'
    );
  }

  # publish the number of used HW units
  # -> done to satisfy AUTOSAR, not sure who will use this info
  conf_process::Push(
    "Spi",
    ["Spi"],
    {
      Spi__KEY  => {content => "Spi"},
      SpiPublishedInformation =>
      [
        {
          SpiPublishedInformation__KEY => {content => "SpiPublishedInformation"},
          SpiMaxHwUnit                 => {content => scalar(keys(%numHwUnits_h))}
        }
      ]
    },
    '/AUTOSAR_Spi/EcucModuleDefs'
  );
}


#-----------------------------------------------------------------------------------------------------------------------
# Read RB specific configuration into global hashes
#-----------------------------------------------------------------------------------------------------------------------
sub GetRbHwUnitCfg
{
  my $ecucPbCfgs_pa  = $_[0];
  my $strErrorLog_ps = $_[1];

  my %xHwUnitCfgAll_h = ();

  # loop over all post build configurations
  # -> sort by post build short name to get a defined order of forwarding and error messaging
  # -> this code is only reached if at least one post build variant is present, no additional check is required
  foreach my $ecucPbCfg_ph (sort({$a->{SpiDriver__KEY}{content} cmp $b->{SpiDriver__KEY}{content}} @{$ecucPbCfgs_pa}))
  {
    my $ecucPbCfg_s        = $ecucPbCfg_ph->{SpiDriver__KEY}{content};
    my $ecucPbCfgFileRef_s = $ecucPbCfg_ph->{FileRef};

    my %xDevCon_h = ();

    #-------------------------------------------------------------------------------------------------------------------
    # read HW unit config and device connection

    # check if at least one HW unit is configured
    if (exists($ecucPbCfg_ph->{SpiRbHwUnitCfg}))
    {
      # iterate over all configured HW unit configurations
      # -> sort by container short name to get a defined order of error messaging
      foreach my $ecucSpiRbHwUnitCfg_ph (sort({    $a->{SpiRbHwUnitCfg__KEY}{content}
                                               cmp $b->{SpiRbHwUnitCfg__KEY}{content}}
                                              @{$ecucPbCfg_ph->{SpiRbHwUnitCfg}}))
      {
        my %xHwUnitCfg_h = ();

        my $strHwUnit_s = $ecucSpiRbHwUnitCfg_ph->{SpiRbHwUnitCfg__KEY}{content};

        my $xDftBaudRate_s = GetRqrdPrm($ecucSpiRbHwUnitCfg_ph, "SpiRbDftBaudRate", "HW unit $strHwUnit_s");

        # check if at least one chip select is configured
        if (exists($ecucSpiRbHwUnitCfg_ph->{SpiRbCsCfg}))
        {
          # iterate over all configured chip selects
          # -> sort by container short name to get a defined order of error messaging
          foreach my $ecucSpiRbCsCfg_ph (sort({$a->{SpiRbCsCfg__KEY}{content} cmp $b->{SpiRbCsCfg__KEY}{content}}
                                              @{$ecucSpiRbHwUnitCfg_ph->{SpiRbCsCfg}}))
          {
            my %xCsCfg_h = ();

            my $strCs_s = $ecucSpiRbCsCfg_ph->{SpiRbCsCfg__KEY}{content};

            if (exists($xHwUnitCfg_h{$strCs_s}))
            {
              ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                                  . "\n"
                                  . "  Chip select $strCs_s is already connected to HW unit $strHwUnit_s\n"
                                  . "  Multiple configuration of the same chip select is not supportet!\n\n";
            }
            else
            {
              $xCsCfg_h{Cs}          = $strCs_s;
              $xCsCfg_h{PbCfg}       = $ecucPbCfg_s;
              $xCsCfg_h{HwUnit}      = $strHwUnit_s;
              $xCsCfg_h{DftBaudRate} = $xDftBaudRate_s;

              $xCsCfg_h{ClkIdlPol} = GetRqrdPrm($ecucSpiRbCsCfg_ph, "SpiRbClkIdlPol", "chip select $strCs_s");
              $xCsCfg_h{CsActvPol} = GetRqrdPrm($ecucSpiRbCsCfg_ph, "SpiRbCsActvPol", "chip select $strCs_s");

              if (exists($ecucSpiRbCsCfg_ph->{SpiRbCsDev}))
              {
                # iterate over all connected devices
                # -> sort by device name to get a defined order of devices in the device list
                foreach my $ecucSpiRbCsDev_ph (sort(@{$ecucSpiRbCsCfg_ph->{SpiRbCsDev}}))
                {
                  my $strDev_s = $ecucSpiRbCsDev_ph->{content};

                  if (exists($xDevCon_h{$strDev_s}))
                  {
                    ${$strErrorLog_ps} .= "ERROR in configuration script of Spi:\n"
                                        . "\n"
                                        . "  Device $strDev_s is already connected to HW unit "
                                          . "$xDevCon_h{$strDev_s}{HwUnit}\n\n";
                  }
                  else
                  {
                    push(@{$xCsCfg_h{Devs}}, $strDev_s);

                    $xDevCon_h{$strDev_s}   = \%xCsCfg_h;
                    $xHwUnitCfg_h{$strCs_s} = \%xCsCfg_h;
                  }
                }
              }
            }
          }
        }

        $xHwUnitCfgAll_h{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s} = \%xHwUnitCfg_h;
      }
    }

    $xHwUnitCfgAll_h{$ecucPbCfg_s}{Devs} = \%xDevCon_h;
  }

  return(\%xHwUnitCfgAll_h)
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

  # build header for SPI report file
  $strReport_s .= "\n\n"
                . "Report file for the common part of the SPI handler/driver\n"
                . "=" x 100 . "\n"
                . "(auto generated by configuration script Spi_EcucProc.pm)\n\n\n\n\n\n";

  #---------------------------------------------------------------------------------------------------------------------
  # check if SPI handler/driver is not used

  if (!defined($xGlbCfg_ph))
  {
    $strReport_s .= "+" . "-" x 99 . "\n"
                  . "| SPI handler/driver is not configured and therefore not used\n"
                  . "+" . "-" x 99 . "\n";
  }
  else
  {
    my %strOnOff_ch = (0 => "off", 1 => "on");
    my %strYesNo_ch = (0 => "no",  1 => "yes");

    #-------------------------------------------------------------------------------------------------------------------
    # add general configuration info to report file

    $strReport_s .= "+" . "-" x 99 . "\n"
                  . "| General configuration\n"
                  . "+" . "-" x 99 . "\n"
                  . "|\n"
                  . "| level delivered...................: $xGlbCfg_ph->{LvlDlvrd}\n"
                  . "| channel buffers allowed...........: $xGlbCfg_ph->{ChBufAllwd}\n"
                  . "| development error detection.......: $strOnOff_ch{$xGlbCfg_ph->{DevErrDet}}\n"
                  . "| interruptible sequences allowed...: $strYesNo_ch{$xGlbCfg_ph->{IntrSeqAllwd}}\n"
                  . "|\n"
                  . "| API Spi_Cancel()..................: $strOnOff_ch{$xGlbCfg_ph->{CnclApi}}\n"
                  . "| API Spi_GetHWUnitStatus().........: $strOnOff_ch{$xGlbCfg_ph->{HwStApi}}\n"
                  . "| API Spi_GetVersionInfo()..........: $strOnOff_ch{$xGlbCfg_ph->{VersInfoApi}}\n"
                  . "|\n"
                  . "| number of post build variants.....: " . scalar(keys(%{$xCfg_ph})) . "\n"
                  . "| maximum number of HW units........: $xGlbCfg_ph->{NumHwUnitsMax}\n"
                  . "| maximum number of sequences.......: $xGlbCfg_ph->{NumSeqsMax}\n"
                  . "| maximum number of jobs............: $xGlbCfg_ph->{NumJobsMax}\n"
                  . "| maximum number of channels........: $xGlbCfg_ph->{NumChsMax}\n"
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
          my @xCsList_a = sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{DevsByCs}}));

          push(@xConnOverview_a, "$strHwUnit_s");

          while (my $strCs_s = shift(@xCsList_a))
          {
            my $strTree_s = "|";

            push(@xConnOverview_a, " |");
            push(@xConnOverview_a, " +-- $strCs_s");

            $strTree_s = " " if (scalar(@xCsList_a) == 0);

            push(@xConnOverview_a, " $strTree_s    |");

            foreach my $xDev_ph (@{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{DevsByCs}{$strCs_s}})
            {
              push(@xConnOverview_a, " $strTree_s    +-- $xDev_ph->{Dev}");
            }
          }
        }

        $lenConnRowMax_s = GetLenRowMax($lenConnRowMax_s, \@xConnOverview_a);
        $lenColMax_h{$ecucPbCfg_s} = GetLenColMax($lenColMax_h{$ecucPbCfg_s}, \@xConnOverview_a);

        $xOverview_h{$ecucPbCfg_s}{Conn} = \@xConnOverview_a;
      }

      #-----------------------------------------------------------------------------------------------------------------
      # build sequence overview

      foreach my $strSeq_s (sort(keys(%{$xGlbCfg_ph->{Seqs}})))
      {
        my $idxSeq_s       = $xGlbCfg_ph->{Seqs}{$strSeq_s};
        my @xSeqOverview_a = ();

        if (exists($xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}))
        {
          my @xJobList_a = @{$xCfg_ph->{$ecucPbCfg_s}{Seqs}{$strSeq_s}{JobList}};

          push(@xSeqOverview_a, "(S$idxSeq_s) $strSeq_s");

          while (my $strJob_s = shift(@xJobList_a))
          {
            my $strTree_s = "|";

            push(@xSeqOverview_a, " |");
            push(@xSeqOverview_a, " +-- (J$xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s}{Id}) $strJob_s " .
                                    "(device $xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s}{Dev})");

            $strTree_s = " " if (scalar(@xJobList_a) == 0);

            push(@xSeqOverview_a, " $strTree_s    |");

            foreach my $strCh_s (@{$xCfg_ph->{$ecucPbCfg_s}{Jobs}{$strJob_s}{ChList}})
            {
              push(@xSeqOverview_a, " $strTree_s    +-- (C$xCfg_ph->{$ecucPbCfg_s}{Chs}{$strCh_s}{Id}) $strCh_s");
            }
          }
        }
        else
        {
          push(@xSeqOverview_a, "(S$idxSeq_s) not configured");
        }

        $lenRowMax_h{$strSeq_s}    = GetLenRowMax($lenRowMax_h{$strSeq_s},    \@xSeqOverview_a);
        $lenColMax_h{$ecucPbCfg_s} = GetLenColMax($lenColMax_h{$ecucPbCfg_s}, \@xSeqOverview_a);

        $xOverview_h{$ecucPbCfg_s}{Seqs}{$strSeq_s} = \@xSeqOverview_a;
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

        foreach my $strSeq_s (sort(keys(%{$xOverview_h{$ecucPbCfg_s}{Seqs}})))
        {
          $xOverview_a[$idxRow_s++] .= "|  " . " " x $lenCol_s;

          for (my $i = 0; $i < $lenRowMax_h{$strSeq_s}; $i++)
          {
            my $strLine_s = $xOverview_h{$ecucPbCfg_s}{Seqs}{$strSeq_s}[$i];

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

  # use sort keys in data dumper
  # -> this makes the backlog more readable and comparable
  # -> do not use deep copy to resolve all references at place because too much data is duplicated
  #    causing a huge report file
  $Data::Dumper::Sortkeys = 1;
  $strReport_s .= Data::Dumper->Dump([$xCfg_ph, $xGlbCfg_ph], ["xCfg_ph", "xGlbCfg_ph"]);
  $Data::Dumper::Sortkeys = 0;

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
# Get configuration
# -> calling build action requires BAMF settings:
#    Input Data, AR_OBJECT, /AUTOSAR_Spi/EcucModuleDefs/Spi/SpiDriver
#    Input Data, AR_OBJECT, /AUTOSAR_Mcu/EcucModuleDefs/Mcu/McuModuleConfiguration/McuClockSettingConfig
# -> input parameter helps to remind the developer to check for the correct BAMF setting
#-----------------------------------------------------------------------------------------------------------------------
sub GetCfg
{
  my $ecucSpi_ph;
  my %xCfg_h    = ();
  my %xGlbCfg_h =
  (
    Ar41BufTyp    => 0,
    NumChsMax     => 0,
    NumJobsMax    => 0,
    NumSeqsMax    => 0,
    NumHwUnitsMax => 0,
    HwUnits       => {},
  );

  #---------------------------------------------------------------------------------------------------------------------
  # get SPI configuration from BDOM

  # get SPI branch of configuration tree
  $ecucSpi_ph = conf_process::Pop("Spi");

  #---------------------------------------------------------------------------------------------------------------------
  # in case there is no configuration available return immediately
  # -> also return at this point if there is no Spi_Driver container present which holds the PB configuration
  if (   !defined($ecucSpi_ph)
      || !exists($ecucSpi_ph->{SpiDriver}))
  {
    return(\%xCfg_h, \%xGlbCfg_h);
  }

  #---------------------------------------------------------------------------------------------------------------------
  # get general configuration

  $xGlbCfg_h{CnclApi}            = GetBoolean(GetRqrdPrm($ecucSpi_ph->{SpiGeneral}, "SpiCancelApi"));
  $xGlbCfg_h{HwStApi}            = GetBoolean(GetRqrdPrm($ecucSpi_ph->{SpiGeneral}, "SpiHwStatusApi"));
  $xGlbCfg_h{VersInfoApi}        = GetBoolean(GetRqrdPrm($ecucSpi_ph->{SpiGeneral}, "SpiVersionInfoApi"));

  $xGlbCfg_h{DevErrDet}          = GetBoolean(GetRqrdPrm($ecucSpi_ph->{SpiGeneral}, "SpiDevErrorDetect"));

  $xGlbCfg_h{IntrSeqAllwd}       = GetBoolean(GetRqrdPrm($ecucSpi_ph->{SpiGeneral}, "SpiInterruptibleSeqAllowed"));

  $xGlbCfg_h{ChBufAllwd}         = GetRqrdPrm($ecucSpi_ph->{SpiGeneral}, "SpiChannelBuffersAllowed");

  $xGlbCfg_h{LvlDlvrd}           = GetRqrdPrm($ecucSpi_ph->{SpiGeneral}, "SpiLevelDelivered");

  $xGlbCfg_h{DataTypeCfg}        = GetOptnPrm($ecucSpi_ph->{SpiGeneral}, "SpiRbDataType", "AUTO");

  $xGlbCfg_h{EnaErlyNotif}       = GetBoolean(GetOptnPrm($ecucSpi_ph->{SpiGeneral}, "SpiRbEnaErlyNotif", 0));

  $xGlbCfg_h{MonEndNotifRunTime} = GetBoolean(GetOptnPrm($ecucSpi_ph->{SpiGeneral}, "SpiRbMonEndNotifRunTime", 0));
  $xGlbCfg_h{MonMaxSeqLtcy}      = GetBoolean(GetOptnPrm($ecucSpi_ph->{SpiGeneral}, "SpiRbMonMaxSeqLtcy", 0));
  $xGlbCfg_h{MonTrace}           = GetBoolean(GetOptnPrm($ecucSpi_ph->{SpiGeneral}, "SpiRbMonTrace", 0));

  #---------------------------------------------------------------------------------------------------------------------
  # enable/disable asynchronous mode depending on SpiLevelDelivered
  if (($xGlbCfg_h{LvlDlvrd} == 1) || ($xGlbCfg_h{LvlDlvrd} == 2))
  {
    $xGlbCfg_h{EnaAsyncMode} = 1;
  }
  else
  {
    $xGlbCfg_h{EnaAsyncMode} = 0;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # loop over all post build configurations

  foreach my $ecucPbCfg_ph (@{$ecucSpi_ph->{SpiDriver}})
  {
    my $ecucPbCfg_s        = $ecucPbCfg_ph->{SpiDriver__KEY}{content};
    my $ecucPbCfgFileRef_s = $ecucPbCfg_ph->{FileRef};

    my %xHwUnits_h = ();
    my %xDevs_h    = ();
    my %xChs_h     = ();
    my %xJobs_h    = ();
    my %xSeqs_h    = ();

    #-------------------------------------------------------------------------------------------------------------------
    # get external device configuration

    if (exists($ecucPbCfg_ph->{SpiExternalDevice}))
    {
      # sort by short name (device name) to get a defined order
      # -> sorting is required to get a defined list of devices in the HW unit specific list of devices
      foreach my $ecucSpiDevCfg_ph (sort({$a->{SpiExternalDevice__KEY}{content} cmp
                                          $b->{SpiExternalDevice__KEY}{content}}
                                         @{$ecucPbCfg_ph->{SpiExternalDevice}}))
      {
        my $strHwUnit_s;
        my $strCs_s;
        my %xDevCfg_h = ();

        # get short name
        my $strDev_s = $ecucSpiDevCfg_ph->{SpiExternalDevice__KEY}{content};

        $xDevCfg_h{Dev}             = $strDev_s;
        $xDevCfg_h{PbCfg}           = $ecucPbCfg_s;
        $xDevCfg_h{BaudRate}        = GetOptnPrm($ecucSpiDevCfg_ph, "SpiBaudrate", undef);
        $strCs_s                    = GetOptnPrm($ecucSpiDevCfg_ph, "SpiCsIdentifier", undef);
        $xDevCfg_h{Cs}              = $strCs_s;
        $xDevCfg_h{CsPol}           = GetOptnPrm($ecucSpiDevCfg_ph, "SpiCsPolarity", undef);
        $xDevCfg_h{CsSel}           = GetRqrdPrm($ecucSpiDevCfg_ph, "SpiCsSelection", "device $strDev_s");
        $xDevCfg_h{ShiftEdge}       = GetRqrdPrm($ecucSpiDevCfg_ph, "SpiDataShiftEdge", "device $strDev_s");
        $xDevCfg_h{EnaCs}           = GetBoolean(GetRqrdPrm($ecucSpiDevCfg_ph, "SpiEnableCs", "device $strDev_s"));
        $strHwUnit_s                = GetRqrdPrm($ecucSpiDevCfg_ph, "SpiHwUnit", "device $strDev_s");
        $xDevCfg_h{HwUnit}          = $strHwUnit_s;
        $xDevCfg_h{BootCtrlFwd}     = GetBoolean(GetOptnPrm($ecucSpiDevCfg_ph, "SpiRbBootCtlFwd", 0));
        $xDevCfg_h{Dly}{Inact}{Dev} = GetRqrdPrm($ecucSpiDevCfg_ph, "SpiRbDevDelayInact", "device $strDev_s");
        $xDevCfg_h{Dly}{Lead}{Dev}  = GetRqrdPrm($ecucSpiDevCfg_ph, "SpiRbDevDelayLead", "device $strDev_s");
        $xDevCfg_h{Dly}{Trail}{Dev} = GetRqrdPrm($ecucSpiDevCfg_ph, "SpiRbDevDelayTrail", "device $strDev_s");
        $xDevCfg_h{ShDwnTrans}      = GetBoolean(GetOptnPrm($ecucSpiDevCfg_ph, "SpiRbShDwnTransmit", 0));
        $xDevCfg_h{ClkIdl}          = GetRqrdPrm($ecucSpiDevCfg_ph, "SpiShiftClockIdleLevel", "device $strDev_s");

        # check if the required parameters SpiBaudrate, SpiBaudrate and SpiCsPolarity are present
        # -> they are handled as optional above to be able to give a better error message for the integrator
        if ((!defined($xDevCfg_h{BaudRate})) || (!defined($xDevCfg_h{Cs})) || (!defined($xDevCfg_h{CsPol})))
        {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  Spi->$ecucPbCfg_s: Device $strDev_s is not properly connected.\n" .
                               "  Please check HW unit configuration container SpiRbHwUnitCfg if device $strDev_s" .
                                 " is properly connected to a HW unit and chip select.");
        }

        # store device config in internal hash
        $xDevs_h{$strDev_s} = \%xDevCfg_h;

        # validate that all devices connected to the same CS have the same active polarity and clock level
        if (exists($xHwUnits_h{$strHwUnit_s}{Css}{$strCs_s}))
        {
          if (   ($xHwUnits_h{$strHwUnit_s}{Css}{$strCs_s}{CsPol}  ne $xDevCfg_h{CsPol})
              || ($xHwUnits_h{$strHwUnit_s}{Css}{$strCs_s}{ClkIdl} ne $xDevCfg_h{ClkIdl}))
          {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  Spi->$ecucPbCfg_s: CS polarity or clock idle level of device $strDev_s connected to" .
                                 "  $strCs_s on HW unit $strHwUnit_s\n" .
                               "  differs from the other devices connected to this CS (" .
                                 join(", ", @{$xHwUnits_h{$strHwUnit_s}{Css}{$strCs_s}{Devs}}) . ")\n\n" .
                               "  This is not allowed as all devices connected to the same CS must have the same" .
                                 " CS polarity and clock idle level!");
          }

          push(@{$xHwUnits_h{$strHwUnit_s}{Css}{$strCs_s}{Devs}}, $strDev_s);
        }
        else
        {
          # 1st device on this CS
          # -> set initial values for this CS
          $xHwUnits_h{$strHwUnit_s}{Css}{$strCs_s}{CsPol}   = $xDevCfg_h{CsPol};
          $xHwUnits_h{$strHwUnit_s}{Css}{$strCs_s}{ClkIdl}  = $xDevCfg_h{ClkIdl};
          @{$xHwUnits_h{$strHwUnit_s}{Css}{$strCs_s}{Devs}} = ($strDev_s);
        }

        # add device config hash to HW unit specific list of devices
        # -> the list of devices is sorted by the device name because the outer foreach-loop is sorted
        push(@{$xHwUnits_h{$strHwUnit_s}{Devs}}, \%xDevCfg_h);

        # add device config hash to HW unit specific list of devices grouped by chip select
        # -> the list of devices is sorted by the device name because the outer foreach-loop is sorted
        # -> this list is used for easy look-up of CS usage per HW unit
        push(@{$xHwUnits_h{$strHwUnit_s}{DevsByCs}{$xDevCfg_h{Cs}}}, \%xDevCfg_h);

        # add HW unit to global configuration
        # -> the ID will be assigned after all HW units of all PB variants are collected
        $xGlbCfg_h{HwUnits}{$strHwUnit_s} = undef;
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get channel configuration

    if (exists($ecucPbCfg_ph->{SpiChannel}))
    {
      # sort by ID to get a defined order
      foreach my $ecucSpiChCfg_ph (sort({$a->{SpiChannelId}{content} <=> $b->{SpiChannelId}{content}}
                                        @{$ecucPbCfg_ph->{SpiChannel}}))
      {
        my %xChCfg_h = ();

        # get short name and ID
        my $strCh_s = $ecucSpiChCfg_ph->{SpiChannel__KEY}{content};
        my $numId_s = $ecucSpiChCfg_ph->{SpiChannelId}{content};

        $xChCfg_h{Ch}         = $strCh_s;
        $xChCfg_h{PbCfg}      = $ecucPbCfg_s;
        $xChCfg_h{Id}         = $numId_s;
        $xChCfg_h{BufTyp}     = GetRqrdPrm($ecucSpiChCfg_ph, "SpiChannelType", "channel $strCh_s");
        $xChCfg_h{DataWidth}  = GetRqrdPrm($ecucSpiChCfg_ph, "SpiDataWidth", "channel $strCh_s");
        $xChCfg_h{MaxLen}     = GetRqrdPrm($ecucSpiChCfg_ph, "SpiEbMaxLength", "channel $strCh_s");
        $xChCfg_h{ShiftDir}   = GetRqrdPrm($ecucSpiChCfg_ph, "SpiTransferStart", "channel $strCh_s");
        $xChCfg_h{DftData}    = GetOptnPrm($ecucSpiChCfg_ph, "SpiDefaultData", 0);
        $xChCfg_h{Ar41BufTyp} = GetBoolean(GetOptnPrm($ecucSpiChCfg_ph, "SpiRbAr41DataBufferType", 0));

        # check global contraint that buffer type is external buffer (EB)
        if ($xChCfg_h{BufTyp} ne "EB")
        {
          conf_process::Exit("ERROR in configuration script of Spi:\n" .
                             "\n" .
                             "  Spi->$ecucPbCfg_s: SpiChannelType != EB for channel $strCh_s," .
                             " SPI currently only support external buffers");
        }

        # add name and ID to global channel hash
        $xGlbCfg_h{Chs}{$strCh_s} = $numId_s;

        # update global maximum number of channels
        $xGlbCfg_h{NumChsMax} = ($numId_s + 1) if ($xGlbCfg_h{NumChsMax} <= $numId_s);

        # if AR4.1 buffer type is used enable it globally
        $xGlbCfg_h{Ar41BufTyp} = 1 if ($xChCfg_h{Ar41BufTyp});

        # store channel config in internal hash
        $xChs_h{$strCh_s} = \%xChCfg_h;
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get job configuration

    if (exists($ecucPbCfg_ph->{SpiJob}))
    {
      # sort by ID to get a defined order
      foreach my $ecucSpiJobCfg_ph (sort({$a->{SpiJobId}{content} <=> $b->{SpiJobId}{content}}
                                         @{$ecucPbCfg_ph->{SpiJob}}))
      {
        my %xJobCfg_h     = ();
        my $idxCh_s       = undef;
        my $xDataWidth_s  = undef;
        my $xShiftDir_s   = undef;
        my $xDftData_s    = undef;
        my $xAr41BufTyp_s = undef;

        # get short name and ID
        my $strJob_s = $ecucSpiJobCfg_ph->{SpiJob__KEY}{content};
        my $numId_s  = $ecucSpiJobCfg_ph->{SpiJobId}{content};

        $xJobCfg_h{Job}      = $strJob_s;
        $xJobCfg_h{PbCfg}    = $ecucPbCfg_s;
        $xJobCfg_h{Id}       = $numId_s;
        $xJobCfg_h{Prio}     = GetRqrdPrm($ecucSpiJobCfg_ph, "SpiJobPriority", "job $strJob_s");
        $xJobCfg_h{Dev}      = GetChkShortRef($ecucSpiJobCfg_ph->{SpiDeviceAssignment}{content}, $ecucPbCfg_s);
        $xJobCfg_h{EndNotif} = GetOptnPrm($ecucSpiJobCfg_ph, "SpiJobEndNotification", "NULL_PTR");
        $xJobCfg_h{TrsmMod}  = GetOptnPrm($ecucSpiJobCfg_ph, "SpiRbJobTrsmMod", "CONTINUOUS");

        # get channel list sorted by channel index
        foreach my $ecucSpiJobCh_ph (sort({$a->{SpiChannelIndex}{content} <=> $b->{SpiChannelIndex}{content}}
                                          @{$ecucSpiJobCfg_ph->{SpiChannelList}}))
        {
          # get channel name out of reference
          my $strCh_s = GetChkShortRef($ecucSpiJobCh_ph->{SpiChannelAssignment}{content}, $ecucPbCfg_s);

          # check if SpiChannelIndex is in an anscending order
          if (defined($idxCh_s))
          {
            if ($idxCh_s >= $ecucSpiJobCh_ph->{SpiChannelIndex}{content})
            {
              conf_process::Exit("ERROR in configuration script of Spi:\n" .
                                 "\n" .
                                 "  Spi->$ecucPbCfg_s: SpiChannelIndex for channel $strCh_s of job $strJob_s" .
                                 " is not in an ascending order");
            }
          }
          $idxCh_s = $ecucSpiJobCh_ph->{SpiChannelIndex}{content};

          # check if the referenced channel is configured
          if (!exists($xChs_h{$strCh_s}))
          {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  Spi->$ecucPbCfg_s: SpiChannelAssignment for job $strJob_s" .
                               " contains an unknown channel $strCh_s");
          }

          # cross check if all channels have the same attributes:
          # - data width
          # - shift direction (transfer start)
          # - default data
          # - buffer data type (old or new, default is old)
          #   (0 := old := Spi_DataType (AR4.0), 1 := new := Spi_DataBufferType (AR4.1))
          # -> these attributes are stored in the job configuration

          # check if all channels of a job have the same data width
          if (defined($xDataWidth_s))
          {
            if ($xDataWidth_s != $xChs_h{$strCh_s}{DataWidth})
            {
              conf_process::Exit("ERROR in configuration script of Spi:\n" .
                                 "\n" .
                                 "  Spi->$ecucPbCfg_s: SpiDataWidth for channel $strCh_s of job $strJob_s" .
                                 " is not consistant with other channels of this job");
            }
          }
          else
          {
            $xDataWidth_s = $xChs_h{$strCh_s}{DataWidth};
          }

          # check if all channels of a job have the same shift direction (transfer start)
          if (defined($xShiftDir_s))
          {
            if ($xShiftDir_s ne $xChs_h{$strCh_s}{ShiftDir})
            {
              conf_process::Exit("ERROR in configuration script of Spi:\n" .
                                 "\n" .
                                 "  Spi->$ecucPbCfg_s: SpiTransferStart for channel $strCh_s of job $strJob_s" .
                                 " is not consistant with other channels of this job");
            }
          }
          else
          {
            $xShiftDir_s = $xChs_h{$strCh_s}{ShiftDir};
          }

          # check if all channels of a job have the same default data
          if (defined($xDftData_s))
          {
            if ($xDftData_s != $xChs_h{$strCh_s}{DftData})
            {
              conf_process::Exit("ERROR in configuration script of Spi:\n" .
                                 "\n" .
                                 "  Spi->$ecucPbCfg_s: SpiDefaultData for channel $strCh_s of job $strJob_s" .
                                 " is not consistant with other channels of this job");
            }
          }
          else
          {
            $xDftData_s = $xChs_h{$strCh_s}{DftData};
          }

          # check if all channels of a job have the same buffer type
          if (defined($xAr41BufTyp_s))
          {
            if ($xAr41BufTyp_s != $xChs_h{$strCh_s}{Ar41BufTyp})
            {
              conf_process::Exit("ERROR in configuration script of Spi:\n" .
                                 "\n" .
                                 "  Spi->$ecucPbCfg_s: SpiRbAr41DataBufferType for channel $strCh_s of job $strJob_s" .
                                 " is not consistant with other channels of this job");
            }
          }
          else
          {
            $xAr41BufTyp_s = $xChs_h{$strCh_s}{Ar41BufTyp};
          }

          # all checks passed
          # -> add the channel to the jobs channel list
          push(@{$xJobCfg_h{ChList}}, $strCh_s);

          # add the job to the channel configuration to get a list of jobs using this channel
          push(@{$xChs_h{$strCh_s}{UsdByJobs}}, $strJob_s);
        }

        # check if at least one channel is assigned to the job
        if (scalar(@{$xJobCfg_h{ChList}}) == 0)
        {
          conf_process::Exit("ERROR in configuration script of Spi:\n" .
                             "\n" .
                             "  Spi->$ecucPbCfg_s: There are no channels assigned to job $strJob_s");
        }

        # check if more than 255 channels are assigned to the job
        # -> implementation limits to 255 channels per job and 255 jobs per sequence
        if (scalar(@{$xJobCfg_h{ChList}}) > 255)
        {
          conf_process::Exit("ERROR in configuration script of Spi:\n" .
                             "\n" .
                             "  Spi->$ecucPbCfg_s: Number of channels (" . scalar(@{$xJobCfg_h{ChList}}) .
                             ") assigned to job $strJob_s exceeds limitation to 255 channels per job");
        }

        # check if assigned device exists
        if (!exists($xDevs_h{$xJobCfg_h{Dev}}))
        {
          conf_process::Exit("ERROR in configuration script of Spi:\n" .
                             "\n" .
                             "  Spi->$ecucPbCfg_s: SpiDeviceAssignment for job $strJob_s" .
                             " contains an unknown device $xJobCfg_h{Dev}");
        }

        # add reference to device config hash for direct lookup
        $xJobCfg_h{DevCfg} = $xDevs_h{$xJobCfg_h{Dev}};

        # add job to device config hash for direct lookup
        push(@{$xDevs_h{$xJobCfg_h{Dev}}{Jobs}}, \%xJobCfg_h);

        # add name and ID to global job hash
        $xGlbCfg_h{Jobs}{$strJob_s} = $numId_s;

        # update global maximum number of jobs
        $xGlbCfg_h{NumJobsMax} = ($numId_s + 1) if ($xGlbCfg_h{NumJobsMax} <= $numId_s);

        # store job config in internal hash
        $xJobs_h{$strJob_s} = \%xJobCfg_h;
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get sequence configuration

    if (exists($ecucPbCfg_ph->{SpiSequence}))
    {
      # sort by ID to get a defined order
      foreach my $ecucSpiSeqCfg_ph (sort({$a->{SpiSequenceId}{content} <=> $b->{SpiSequenceId}{content}}
                                         @{$ecucPbCfg_ph->{SpiSequence}}))
      {
        my %xSeqCfg_h = ();
        my $strPrevJob_s = undef;

        # get short name and ID
        my $strSeq_s = $ecucSpiSeqCfg_ph->{SpiSequence__KEY}{content};
        my $numId_s  = $ecucSpiSeqCfg_ph->{SpiSequenceId}{content};

        $xSeqCfg_h{Seq}      = $strSeq_s;
        $xSeqCfg_h{PbCfg}    = $ecucPbCfg_s;
        $xSeqCfg_h{Id}       = $numId_s;
        $xSeqCfg_h{Intr}     = GetBoolean(GetRqrdPrm($ecucSpiSeqCfg_ph, "SpiInterruptibleSequence", "seq. $strSeq_s"));
        $xSeqCfg_h{EndNotif} = GetOptnPrm($ecucSpiSeqCfg_ph, "SpiSeqEndNotification", "NULL_PTR");

        # initialize job list to an empty array
        $xSeqCfg_h{JobList} = [];

        # get job list in the order as provided
        foreach my $ecucSpiSeqJob_ph (@{$ecucSpiSeqCfg_ph->{SpiJobAssignment}})
        {
          # get job name out of reference
          my $strJob_s = GetChkShortRef($ecucSpiSeqJob_ph->{content}, $ecucPbCfg_s);

          # check if the referenced job is configured
          if (!exists($xJobs_h{$strJob_s}))
          {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  Spi->$ecucPbCfg_s: SpiJobAssignment for sequence $strSeq_s" .
                               " contains an unknown job $strJob_s");
          }

          # check priority of jobs which must be decreasing (prio(job1) >= prio(job2))
          # -> priority definition: 0 = lowest ... 3 = highest priority
          # -> same priority is OK
          if (defined($strPrevJob_s))
          {
            # there has been a previous job attached to the same sequence
            # -> check priority constraint between jobs
            if ($xJobs_h{$strPrevJob_s}{Prio} < $xJobs_h{$strJob_s}{Prio})
            {
              conf_process::Exit("ERROR in configuration script of Spi:\n" .
                                 "\n" .
                                 "  Spi->$ecucPbCfg_s: SpiJobAssignment for sequence $strSeq_s contains" .
                                 " a job priority constraint violation\n" .
                                 "\n" .
                                 "  The priority of jobs attached to a sequence must be decreasing.\n" .
                                 "  (First job with highest priority followed by jobs with same or lower priority.)");
            }
          }

          # update previous job
          $strPrevJob_s = $strJob_s;

          # add the job to the sequences job list
          push(@{$xSeqCfg_h{JobList}}, $strJob_s);

          # add the sequence to the job configuration to get a list of sequences using this job
          push(@{$xJobs_h{$strJob_s}{UsdBySeqs}}, $strSeq_s);
        }

        # check if at least one job is assigned to the sequence
        if (scalar(@{$xSeqCfg_h{JobList}}) == 0)
        {
          conf_process::Exit("ERROR in configuration script of Spi:\n" .
                             "\n" .
                             "  Spi->$ecucPbCfg_s: There are no jobs assigned to sequence $strSeq_s");
        }

        # check if more than 255 jobs are assigned to the sequence
        # -> implementation limits to 255 channels per job and 255 jobs per sequence
        if (scalar(@{$xSeqCfg_h{JobList}}) > 255)
        {
          conf_process::Exit("ERROR in configuration script of Spi:\n" .
                             "\n" .
                             "  Spi->$ecucPbCfg_s: Number of jobs (" . scalar(@{$xSeqCfg_h{JobList}}) .
                             ") assigned to sequence $strSeq_s exceeds limitation to 255 jobs per sequence");
        }

        # add name and ID to global sequence hash
        $xGlbCfg_h{Seqs}{$strSeq_s} = $numId_s;

        # update global maximum number of sequences
        $xGlbCfg_h{NumSeqsMax} = ($numId_s + 1) if ($xGlbCfg_h{NumSeqsMax} <= $numId_s);

        # store sequence config in internal hash
        $xSeqs_h{$strSeq_s} = \%xSeqCfg_h;
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # get HW unit configuration
    # -> here only parameters which are not added to SpiExternalDevice by Spi_Prepare are evaluated

    if (exists($ecucPbCfg_ph->{SpiRbHwUnitCfg}))
    {
      # sort by short name to get a defined order
      foreach my $ecucSpiRbHwUnitCfg_ph (sort({    $a->{SpiRbHwUnitCfg__KEY}{content}
                                               cmp $b->{SpiRbHwUnitCfg__KEY}{content}}
                                         @{$ecucPbCfg_ph->{SpiRbHwUnitCfg}}))
      {
        # get short name of HW unit
        my $strHwUnit_s = $ecucSpiRbHwUnitCfg_ph->{SpiRbHwUnitCfg__KEY}{content};

        # in case the HW unit is actually used by a device...
        if (exists($xHwUnits_h{$strHwUnit_s}))
        {
          # ...get the HW unit configuration parameters which are not added to SpiExternalDevice by Spi_Prepare

          # get optional input selection parameter
          # -> use undef as default as the real default value will be handled during generation
          # -> this way the default handling is done at one location only
          my $xInpSeln_s = GetOptnPrm($ecucSpiRbHwUnitCfg_ph, "SpiRbInpSeln", undef);

          # set input selection in HW unit config hash in case the input selection is defined
          $xHwUnits_h{$strHwUnit_s}{InpSeln} = $xInpSeln_s if (defined($xInpSeln_s));

          # get optional delay offsets
          # -> default values are not applied here on purpose since SpiRbHwUnitCfg is optional and therefore it may
          #    not be present for all used SPI buses, however the default values shall be applied for all used buses
          $xHwUnits_h{$strHwUnit_s}{OffsInact} = GetOptnPrm($ecucSpiRbHwUnitCfg_ph, "SpiRbOffsDelayInact", undef);
          $xHwUnits_h{$strHwUnit_s}{OffsLead}  = GetOptnPrm($ecucSpiRbHwUnitCfg_ph, "SpiRbOffsDelayLead",  undef);
          $xHwUnits_h{$strHwUnit_s}{OffsTrail} = GetOptnPrm($ecucSpiRbHwUnitCfg_ph, "SpiRbOffsDelayTrail", undef);

          # get optional expert sample point configuration
          # -> default values are not applied here on purpose because they are uC specific
          $xHwUnits_h{$strHwUnit_s}{SmplPnt}{ExpCfg} = GetOptnPrm($ecucSpiRbHwUnitCfg_ph, "SpiRbExpSmplPntCfg", undef);
        }
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # add delay offsets to all used devices

    foreach my $strDev_s (sort(keys(%xDevs_h)))
    {
      # set default values for delay offsets as defined by the uc1 HW team
      # -> these delays are intended to compensate delays due to layout, capacitive load, driver strength ...
      my $tiOffsInact_s = 120;
      my $tiOffsLead_s  = 200;
      my $tiOffsTrail_s = 250;

      # get HW unit
      my $strHwUnit_s = $xDevs_h{$strDev_s}{HwUnit};

      # use configured values for delay offsets if present
      $tiOffsInact_s = $xHwUnits_h{$strHwUnit_s}{OffsInact} if (defined($xHwUnits_h{$strHwUnit_s}{OffsInact}));
      $tiOffsLead_s  = $xHwUnits_h{$strHwUnit_s}{OffsLead}  if (defined($xHwUnits_h{$strHwUnit_s}{OffsLead}));
      $tiOffsTrail_s = $xHwUnits_h{$strHwUnit_s}{OffsTrail} if (defined($xHwUnits_h{$strHwUnit_s}{OffsTrail}));

      # store the used offset in the device hash for report purposes
      $xDevs_h{$strDev_s}{Dly}{Inact}{Offs} = $tiOffsInact_s;
      $xDevs_h{$strDev_s}{Dly}{Lead}{Offs}  = $tiOffsLead_s;
      $xDevs_h{$strDev_s}{Dly}{Trail}{Offs} = $tiOffsTrail_s;

      # calculate the resulting delay and store it in the device hash
      $xDevs_h{$strDev_s}{Dly}{Inact}{Des} = $tiOffsInact_s + $xDevs_h{$strDev_s}{Dly}{Inact}{Dev};
      $xDevs_h{$strDev_s}{Dly}{Lead}{Des}  = $tiOffsLead_s  + $xDevs_h{$strDev_s}{Dly}{Lead}{Dev};
      $xDevs_h{$strDev_s}{Dly}{Trail}{Des} = $tiOffsTrail_s + $xDevs_h{$strDev_s}{Dly}{Trail}{Dev};
    }

    #-------------------------------------------------------------------------------------------------------------------
    # validate shut down transmit device
    # -> only one device may have this setting (SpiRbShDwnTransmit = true)
    # -> all PB configs of this device must be identical
    # -> the device must be connected to a native CS (controlled by the SPI HW unit) or DUMMY

    foreach my $strDev_s (sort(keys(%xDevs_h)))
    {
      my $xDev_ph = $xDevs_h{$strDev_s};

      if ($xDev_ph->{ShDwnTrans})
      {
        if (exists($xGlbCfg_h{ShDwnTrans}))
        {
          if ($strDev_s ne $xGlbCfg_h{ShDwnTrans}{Dev})
          {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  SpiRbShDwnTransmit is set to true for SpiExternalDevice $strDev_s ($ecucPbCfg_s)" .
                                 " and $xGlbCfg_h{ShDwnTrans}{Dev} ($xGlbCfg_h{ShDwnTrans}{PbCfg})\n\n" .
                               "  This is not allowed as only one device may have SpiRbShDwnTransmit set to true!");
          }
          elsif (   ($xDev_ph->{BaudRate}        != $xGlbCfg_h{ShDwnTrans}{BaudRate})
                 || ($xDev_ph->{Cs}              ne $xGlbCfg_h{ShDwnTrans}{Cs})
                 || ($xDev_ph->{CsPol}           ne $xGlbCfg_h{ShDwnTrans}{CsPol})
                 || ($xDev_ph->{CsSel}           ne $xGlbCfg_h{ShDwnTrans}{CsSel})
                 || ($xDev_ph->{ShiftEdge}       ne $xGlbCfg_h{ShDwnTrans}{ShiftEdge})
                 || ($xDev_ph->{EnaCs}           != $xGlbCfg_h{ShDwnTrans}{EnaCs})
                 || ($xDev_ph->{HwUnit}          ne $xGlbCfg_h{ShDwnTrans}{HwUnit})
                 || ($xDev_ph->{BootCtrlFwd}     != $xGlbCfg_h{ShDwnTrans}{BootCtrlFwd})
                 || ($xDev_ph->{Dly}{Inact}{Des} != $xGlbCfg_h{ShDwnTrans}{Dly}{Inact}{Des})
                 || ($xDev_ph->{Dly}{Lead}{Des}  != $xGlbCfg_h{ShDwnTrans}{Dly}{Lead}{Des})
                 || ($xDev_ph->{Dly}{Trail}{Des} != $xGlbCfg_h{ShDwnTrans}{Dly}{Trail}{Des})
                 || ($xDev_ph->{ShDwnTrans}      != $xGlbCfg_h{ShDwnTrans}{ShDwnTrans})
                 || ($xDev_ph->{ClkIdl}          ne $xGlbCfg_h{ShDwnTrans}{ClkIdl}))
          {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  SpiRbShDwnTransmit is set to true for SpiExternalDevice $strDev_s in PB config" .
                                 " $ecucPbCfg_s and $xGlbCfg_h{ShDwnTrans}{PbCfg}.\n\n" .
                               "  The device configuration differs in these PB configurations which is not allowed!");
          }
        }
        else
        {
          # check CS
          # -> must be native or DUMMY
          if (($xDev_ph->{Cs} !~ m/^CS\d+$/) && ($xDev_ph->{Cs} ne "DUMMY"))
          {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  SpiRbShDwnTransmit is set to true for SpiExternalDevice $strDev_s in PB config" .
                                 " $ecucPbCfg_s.\n\n" .
                               "  However the device is not connected to a native chip select which is requried!");
          }

          # store the shut down transmit device in the global config hash
          $xGlbCfg_h{ShDwnTrans} = $xDev_ph;
        }
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # validate BootCtrl forward device
    # -> only one device may have this setting (SpiRbBootCtlFwd = true)
    # -> all PB configs of this device must be identical
    # -> the device must be connected to a native CS (controlled by the SPI HW unit) or DUMMY

    foreach my $strDev_s (sort(keys(%xDevs_h)))
    {
      my $xDev_ph = $xDevs_h{$strDev_s};

      if ($xDev_ph->{BootCtrlFwd})
      {
        if (exists($xGlbCfg_h{BootCtrlFwd}))
        {
          if ($strDev_s ne $xGlbCfg_h{BootCtrlFwd}{Dev})
          {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  SpiRbBootCtlFwd is set to true for SpiExternalDevice $strDev_s ($ecucPbCfg_s)" .
                                 " and $xGlbCfg_h{BootCtrlFwd}{Dev} ($xGlbCfg_h{BootCtrlFwd}{PbCfg})\n\n" .
                               "  This is not allowed as only one device may have SpiRbBootCtlFwd set to true!");
          }
          elsif (   ($xDev_ph->{BaudRate}        != $xGlbCfg_h{BootCtrlFwd}{BaudRate})
                 || ($xDev_ph->{Cs}              ne $xGlbCfg_h{BootCtrlFwd}{Cs})
                 || ($xDev_ph->{CsPol}           ne $xGlbCfg_h{BootCtrlFwd}{CsPol})
                 || ($xDev_ph->{CsSel}           ne $xGlbCfg_h{BootCtrlFwd}{CsSel})
                 || ($xDev_ph->{ShiftEdge}       ne $xGlbCfg_h{BootCtrlFwd}{ShiftEdge})
                 || ($xDev_ph->{EnaCs}           != $xGlbCfg_h{BootCtrlFwd}{EnaCs})
                 || ($xDev_ph->{HwUnit}          ne $xGlbCfg_h{BootCtrlFwd}{HwUnit})
                 || ($xDev_ph->{BootCtrlFwd}     != $xGlbCfg_h{BootCtrlFwd}{BootCtrlFwd})
                 || ($xDev_ph->{Dly}{Inact}{Des} != $xGlbCfg_h{BootCtrlFwd}{Dly}{Inact}{Des})
                 || ($xDev_ph->{Dly}{Lead}{Des}  != $xGlbCfg_h{BootCtrlFwd}{Dly}{Lead}{Des})
                 || ($xDev_ph->{Dly}{Trail}{Des} != $xGlbCfg_h{BootCtrlFwd}{Dly}{Trail}{Des})
                 || ($xDev_ph->{ShDwnTrans}      != $xGlbCfg_h{BootCtrlFwd}{ShDwnTrans})
                 || ($xDev_ph->{ClkIdl}          ne $xGlbCfg_h{BootCtrlFwd}{ClkIdl}))
          {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  SpiRbBootCtlFwd is set to true for SpiExternalDevice $strDev_s in PB config" .
                                 " $ecucPbCfg_s and $xGlbCfg_h{BootCtrlFwd}{PbCfg}.\n\n" .
                               "  The device configuration differs in these PB configurations which is not allowed!");
          }
        }
        else
        {
          # check CS
          # -> must be native or DUMMY
          if (($xDev_ph->{Cs} !~ m/^CS\d+$/) && ($xDev_ph->{Cs} ne "DUMMY"))
          {
            conf_process::Exit("ERROR in configuration script of Spi:\n" .
                               "\n" .
                               "  SpiRbBootCtlFwd is set to true for SpiExternalDevice $strDev_s in PB config" .
                                 " $ecucPbCfg_s.\n\n" .
                               "  However the device is not connected to a native chip select which is requried!");
          }

          # store the BootCtrl forward device in the global config hash
          $xGlbCfg_h{BootCtrlFwd} = $xDev_ph;
        }
      }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # store gathered configuration for the current post build variant

    $xCfg_h{$ecucPbCfg_s}{HwUnits} = \%xHwUnits_h;
    $xCfg_h{$ecucPbCfg_s}{Devs}    = \%xDevs_h;
    $xCfg_h{$ecucPbCfg_s}{Chs}     = \%xChs_h;
    $xCfg_h{$ecucPbCfg_s}{Jobs}    = \%xJobs_h;
    $xCfg_h{$ecucPbCfg_s}{Seqs}    = \%xSeqs_h;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # assign HW unit ID
  {
    my $numId_s = 0;

    # loop over all HW units found in all PB variants
    foreach my $strHwUnit_s (sort({$a cmp $b} keys(%{$xGlbCfg_h{HwUnits}})))
    {
      # assign ID
      $xGlbCfg_h{HwUnits}{$strHwUnit_s} = $numId_s;

      $numId_s++;
    }

    # assign number of IDs
    # -> as $numId_s++ is done last in foreach loop $numId_s contains the number of IDs and not the last ID
    $xGlbCfg_h{NumHwUnitsMax} = $numId_s;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # get and check SPI data type
  # -> result is published in %xGlbCfg_h
  # -> only call it, if a sequence is present because otherwise there may be no data to calculate the SPI data type

  GetChkDataType(\%xCfg_h, \%xGlbCfg_h) if ($xGlbCfg_h{NumSeqsMax} > 0);

  return(\%xCfg_h, \%xGlbCfg_h);
}


#-----------------------------------------------------------------------------------------------------------------------
# Get machine family
# -> calling build action requires BAMF setting:
#    Input Data, AR_OBJECT, /AUTOSAR_Mcu/EcucModuleDefs/Mcu/McuModuleConfiguration/McuClockSettingConfig
# -> input parameter helps to remind the developer to check for the correct BAMF setting
#-----------------------------------------------------------------------------------------------------------------------
sub GetMachineFam
{
  my $ecucMcu_ph = conf_process::Pop("Mcu");
  my $xMachineFam_s;

  # get machine family
  if (   (exists($ecucMcu_ph->{McuRbCpuInformation}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content})))
  {
    $xMachineFam_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of Spi: CPU info (machine family) not found.");
  }

  return($xMachineFam_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Get machine type
# -> calling build action requires BAMF setting:
#    Input Data, AR_OBJECT, /AUTOSAR_Mcu/EcucModuleDefs/Mcu/McuModuleConfiguration/McuClockSettingConfig
# -> input parameter helps to remind the developer to check for the correct BAMF setting
#-----------------------------------------------------------------------------------------------------------------------
sub GetMachineType
{
  my $ecucMcu_ph = conf_process::Pop("Mcu");
  my $xMachineType_s;

  # get machine type
  if (   (exists($ecucMcu_ph->{McuRbCpuInformation}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content})))
  {
    $xMachineType_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of Spi: CPU info (machine type) not found.");
  }

  return($xMachineType_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Get the short reference while checking if the reference complies to the expected value and post build data set
# -> valid example: /RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver/Cy123
#-----------------------------------------------------------------------------------------------------------------------
sub GetChkShortRef
{
  my $xRef_s   = $_[0];
  my $xPbCfg_s = $_[1];

  if ($xRef_s =~ m/\/RB\/UBK\/Project\/EcucModuleConfigurationValuess\/Spi(.*)/)
  {
    my $strPbCfgRef_s = $1;

    if ($strPbCfgRef_s =~ m/\/$xPbCfg_s\/(.*)/)
    {
      return($1);
    }
  }

  return("InvalidReference");
}


#-----------------------------------------------------------------------------------------------------------------------
# Get matching indices
#-----------------------------------------------------------------------------------------------------------------------
sub GetMatchingIdx
{
  my $xLists_pa      = $_[0];
  my $xSearchList_pa = $_[1];

  my $idxFlatList_s = 0;

  GET_MATCHING_IDX_LOOP: for (my $idxList_s = 0; $idxList_s < scalar(@{$xLists_pa}); $idxList_s++)
  {
    # add number of elements in sub-list to flat list index
    # -> done here to be ready in case the "next" statements will forward to the next sub-list
    # -> will be substracted again below in case the matching sub-list is found
    $idxFlatList_s += scalar(@{$xLists_pa->[$idxList_s]});

    # skip if size of list does not match
    next GET_MATCHING_IDX_LOOP if (scalar(@{$xSearchList_pa}) != scalar(@{$xLists_pa->[$idxList_s]}));

    for (my $idxSubList_s = 0; $idxSubList_s < scalar(@{$xSearchList_pa}); $idxSubList_s++)
    {
      # next outer loop in case an element does not match
      # -> use string compare (using quotes and "ne") to be able to compare strings and numbers
      next GET_MATCHING_IDX_LOOP if ("$xSearchList_pa->[$idxSubList_s]" ne "$xLists_pa->[$idxList_s]->[$idxSubList_s]");
    }

    # found a matching list
    # -> substract the number of elements in the matching sub-list to point to the 1st element (see above)
    $idxFlatList_s -= scalar(@{$xLists_pa->[$idxList_s]});

    # return index of this list along with the index for the corresponding flat list
    return($idxList_s, $idxFlatList_s);
  }

  # when this line is reached no matching list was found
  # -> add the new sub-list to the complete list
  push(@{$xLists_pa}, $xSearchList_pa);

  # return index of matching list which is the number of lists - 1, also return the flat list index
  return((scalar(@{$xLists_pa}) - 1), $idxFlatList_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Get flat list
# -> translate a list of lists into a single flat list
#-----------------------------------------------------------------------------------------------------------------------
sub GetFlatList
{
  my $xLists_pa = $_[0];

  return([map({@{$_}} @{$xLists_pa})]);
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
    conf_process::Exit("ERROR in configuration script of Spi:\n" .
                       "\n" .
                       "  The required parameter $keyEcucCfg_s$strAddInfo_s is not configured.\n" .
                       "  This error message will be replaced by BCTs multiplicity check...");
  }

  return($refEcucCfg_ph->{$keyEcucCfg_s}{content});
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
    conf_process::Exit("ERROR in configuration script of Spi:\n" .
                       "\n" .
                       "  Invalid postbuild shortname $strPbShortName_s for container $strPbCntnr_s");
  }

  return($strPbCfgVrnt_s);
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
# Get macro
#-----------------------------------------------------------------------------------------------------------------------
sub GetMacro
{
  my $strMacro_s   = $_[0];
  my $strValue_s   = $_[1];
  my $strComment_s = $_[2];

  my $xIndent_s = 40;     # default indentation of 40 characters for macros

  my $strReturn_s;

  # in case parameter 3 is a plain number use it for indentation
  if (defined($strComment_s) && ($strComment_s =~ m/^\d+$/))
  {
    $xIndent_s = $strComment_s;

    # clear comment
    $strComment_s = undef;
  }

  # adjust indentation value to consider "#define" and the surrounding spaces
  $xIndent_s -= 9;

  if (defined($strComment_s))
  {
    $strReturn_s = sprintf("#define %-${xIndent_s}s %-11s %s\n", $strMacro_s, $strValue_s, $strComment_s);
  }
  else
  {
    $strReturn_s = sprintf("#define %-${xIndent_s}s %s\n", $strMacro_s, $strValue_s);
  }

  return($strReturn_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Get physical HW unit index
#-----------------------------------------------------------------------------------------------------------------------
sub GetPhyHwUnitIdx
{
  my $strHwUnit_s = $_[0];

  # reduce string with HW unit to index
  # -> this index is the physical index which will be used in C to access the HwUnit register array
  $strHwUnit_s =~ s/^SPI(\d+)$/$1/;

  return($strHwUnit_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Get signal name for Dio used for CS emulation
#-----------------------------------------------------------------------------------------------------------------------
sub GetDioCsEmuln
{
  my $strCs_s   = $_[0];
  my $strType_s = $_[1];
  my $strRet_s  = "";

  if ($strType_s eq "ShortName")
  {
    $strRet_s = "SpiCsEmuln_" . $strCs_s;
  }
  elsif ($strType_s eq "MacroName")
  {
    $strRet_s = "DioConf_DioChannel_SpiCsEmuln_" . $strCs_s;
  }
  else
  {
    conf_process::Exit("INTERNAL ERROR in configuration script of Spi:\n" .
                       "\n" .
                       "  Invalid type parameter $strType_s for interface GetDioCsEmuln found");
  }

  return($strRet_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Get transfer type to be used for internal data transfer
#-----------------------------------------------------------------------------------------------------------------------
sub GetTrfTyp
{
  my $xCh_ph     = $_[0];
  my $xGlbCfg_ph = $_[1];

  my $xDataWidth_s;
  my $xTrfTyp_s;

  if ($xCh_ph->{Ar41BufTyp})
  {
    # AR4.1 data buffer type is used
    # -> set data width to the channels data width
    $xDataWidth_s = $xCh_ph->{DataWidth};
  }
  else
  {
    # AR4.0 data buffer type is used
    # -> set data width to the size of Spi_DataType
    $xDataWidth_s = $xGlbCfg_ph->{MaxDataWidth};
  }

  # determine transfer type depending on the data width
  if ($xDataWidth_s <= 8)
  {
    # uint8 casting and 8bit DMA transfer will be used
    $xTrfTyp_s = "UINT8";

    # globally mark that 8bit transfer type is used
    $xGlbCfg_ph->{UsedTrfTyps}{Uint8} = 1;
  }
  elsif ($xDataWidth_s <= 16)
  {
    # uint16 casting and 16bit DMA transfer will be used
    $xTrfTyp_s = "UINT16";

    # globally mark that 16bit transfer type is used
    $xGlbCfg_ph->{UsedTrfTyps}{Uint16} = 1;
  }
  else
  {
    # uint32 casting and 32bit DMA transfer will be used
    $xTrfTyp_s = "UINT32";

    # globally mark that 32bit transfer type is used
    $xGlbCfg_ph->{UsedTrfTyps}{Uint32} = 1;
  }

  return($xTrfTyp_s);
}

#-----------------------------------------------------------------------------------------------------------------------
# Get and check SPI data type
#-----------------------------------------------------------------------------------------------------------------------
sub GetChkDataType
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  if ($xGlbCfg_ph->{DataTypeCfg} eq "AUTO")
  {
    # automatic assignment of Spi_DataType
    # -> find maximum data width of all channels
    # -> separate for new and old data buffer type

    my $xDataWidthMax_s = 0;
    my $xAr41BufTypDataWidthMax_s = 0;

    # loop over all post build configurations
    # -> sorting is not required but does not harm as well
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      my $xChs_ph = $xCfg_ph->{$ecucPbCfg_s}{Chs};

      # loop over all channels in current post build configuration
      # -> sorting is not required but does not harm as well
      foreach my $strCh_s (sort(keys(%{$xChs_ph})))
      {
        # find maximum data width of all channels depending on new or old data buffer type
        if ($xChs_ph->{$strCh_s}{Ar41BufTyp})
        {
          if ($xAr41BufTypDataWidthMax_s < $xChs_ph->{$strCh_s}{DataWidth})
          {
            $xAr41BufTypDataWidthMax_s = $xChs_ph->{$strCh_s}{DataWidth};
          }
        }
        else
        {
          if ($xDataWidthMax_s < $xChs_ph->{$strCh_s}{DataWidth})
          {
            $xDataWidthMax_s = $xChs_ph->{$strCh_s}{DataWidth};
          }
        }
      }
    }

    # assign data type to be used for Spi_DataType (AR4.0)
    if ($xDataWidthMax_s <= 8)
    {
      $xGlbCfg_ph->{DataType}     = "uint8";
      $xGlbCfg_ph->{MaxDataWidth} = 8;
    }
    elsif ($xDataWidthMax_s <= 16)
    {
      $xGlbCfg_ph->{DataType}     = "uint16";
      $xGlbCfg_ph->{MaxDataWidth} = 16;
    }
    else
    {
      $xGlbCfg_ph->{DataType}     = "uint32";
      $xGlbCfg_ph->{MaxDataWidth} = 32;
    }

    # store maximum data width of channels using SpiDataBufferType (AR4.1)
    $xGlbCfg_ph->{MaxDataWidthAr41BufTyp} = $xAr41BufTypDataWidthMax_s;
  }
  else
  {
    # check if configured data type fits to data width of all channels

    my $strErrorLog_s             = "";
    my $xAr41BufTypDataWidthMax_s = 0;

    # constant lookup table for max data width and C data type per configured data type
    my %xDataWidth_ch = (UINT8 => 8,       UINT16 => 16,       UINT32 => 32);
    my %xDataType_ch  = (UINT8 => "uint8", UINT16 => "uint16", UINT32 => "uint32");

    # get maximum data width for configured SPI data type
    my $xDataWidthMax_s = $xDataWidth_ch{$xGlbCfg_ph->{DataTypeCfg}};

    # loop over all post build configurations
    # -> use sorted manner to get defined order of error messaging
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      my $xChs_ph = $xCfg_ph->{$ecucPbCfg_s}{Chs};

      # loop over all channels in current post build configuration
      # -> use sorted manner to get defined order of error messaging
      foreach my $strCh_s (sort(keys(%{$xChs_ph})))
      {
        # depending on AR4.1 or AR4.0 buffer data type ...
        if ($xChs_ph->{$strCh_s}{Ar41BufTyp})
        {
          # ... find maximum data with for AR4.1 buffer data type ...
          if ($xAr41BufTypDataWidthMax_s < $xChs_ph->{$strCh_s}{DataWidth})
          {
            $xAr41BufTypDataWidthMax_s = $xChs_ph->{$strCh_s}{DataWidth};
          }
        }
        else
        {
          # ... or check if the current channels data width is higher than the configured maximum data width
          if ($xCfg_ph->{$ecucPbCfg_s}{Chs}{$strCh_s}{DataWidth} > $xDataWidthMax_s)
          {
            $strErrorLog_s .= "ERROR in configuration script of Spi:\n"
                            . "\n"
                            . "  Channel $strCh_s of post build variant $ecucPbCfg_s has a configured data width of "
                              . "$xCfg_ph->{$ecucPbCfg_s}{Chs}{$strCh_s}{DataWidth}\n"
                            . "  This does not work with the configured SPI data type which is "
                              . "$xDataType_ch{$xGlbCfg_ph->{DataTypeCfg}}\n"
                            . "  Please check and update your channel configuration or the configured data type "
                              . "(see Spi->SpiGeneral->SpiRbDataType)\n\n";
          }
        }
      }
    }

    # in case an error has been found, exit
    if ($strErrorLog_s ne "")
    {
      conf_process::Exit($strErrorLog_s);
    }

    # assign data type and maximum data width
    $xGlbCfg_ph->{DataType}     = $xDataType_ch{$xGlbCfg_ph->{DataTypeCfg}};
    $xGlbCfg_ph->{MaxDataWidth} = $xDataWidth_ch{$xGlbCfg_ph->{DataTypeCfg}};

    # store maximum data width of new buffer type channels
    $xGlbCfg_ph->{MaxDataWidthAr41BufTyp} = $xAr41BufTypDataWidthMax_s;
  }

  # determine default data type for SPI default data and enable 32bit support if necessary
  # -> the default data type must be able to hold default data for AR4.0 and AR4.1 data buffers
  # -> use maximum of both
  {
    my $xDataWidthMax_s;

    # find maximum data width
    if ($xGlbCfg_ph->{MaxDataWidth} > $xGlbCfg_ph->{MaxDataWidthAr41BufTyp})
    {
      $xDataWidthMax_s = $xGlbCfg_ph->{MaxDataWidth};
    }
    else
    {
      $xDataWidthMax_s = $xGlbCfg_ph->{MaxDataWidthAr41BufTyp};
    }

    # assign data type to be used for Spi_DftDataType and enable 32bit support if necessary
    if ($xDataWidthMax_s <= 8)
    {
      $xGlbCfg_ph->{DftDataType} = "uint8";
      $xGlbCfg_ph->{Ena32Bit}    = 0;
    }
    elsif ($xDataWidthMax_s <= 16)
    {
      $xGlbCfg_ph->{DftDataType} = "uint16";
      $xGlbCfg_ph->{Ena32Bit}    = 0;
    }
    else
    {
      $xGlbCfg_ph->{DftDataType} = "uint32";
      $xGlbCfg_ph->{Ena32Bit}    = 1;
    }
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#-----------------------------------------------------------------------------------------------------------------------
{
  1;
}
