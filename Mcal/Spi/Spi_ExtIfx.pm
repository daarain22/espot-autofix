#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************

package Spi_Ext;

use strict;
use warnings;
use conf_process;
use Data::Dumper;
use POSIX qw(ceil);


#-----------------------------------------------------------------------------------------------------------------------
# CAUTION: This script contains knowledge of HW registers.
#-----------------------------------------------------------------------------------------------------------------------

#-----------------------------------------------------------------------------------------------------------------------
# HW dependet forward
#-----------------------------------------------------------------------------------------------------------------------
sub FwdHwDpdt
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  #---------------------------------------------------------------------------------------------------------------------
  # forward DMA channel requests, but only if asynchronous mode is enabled
  # -> DMA is only used in asynchronous mode
  if ($xGlbCfg_ph->{EnaAsyncMode})
  {
    # loop over all post build configurations
    # -> to be on the safe side sort by post build name to get reproducible forward requests
    # -> this is most likely superfluous as the receiver of this forward must take care of reproducible code
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      my $strPbCfgVrnt_s = Spi_EcucProc::GetPbCfgVrnt("SpiDriver", $ecucPbCfg_s);
      my $xPbCfg_ph      = $xCfg_ph->{$ecucPbCfg_s};

      # loop over all configured HW units
      # -> to be on the safe side sort by HW unit to get reproducible forward requests
      # -> this is most likely superfluous as the receiver of this forward must take care of reproducible code
      foreach my $strHwUnit_s (sort(keys(%{$xPbCfg_ph->{HwUnits}})))
      {
        # get physical HW unit number from HW unit name
        my $idxPhyHwUnit_s = Spi_EcucProc::GetPhyHwUnitIdx($strHwUnit_s);

        my %xDmaChs_h =
        (
          rba_Dma__KEY => {content => "rba_Dma"},
          rba_Dma_Cfg  =>
          {
            rba_Dma_Cfg__KEY => {content => "rba_Dma_Cfg" . $strPbCfgVrnt_s},
            rba_Dma_Ch       =>
            [
              {
                rba_Dma_Ch__KEY => {content => "Spi_RbHwUnit" . $idxPhyHwUnit_s . "_Tx"},
              },
              {
                rba_Dma_Ch__KEY => {content => "Spi_RbHwUnit" . $idxPhyHwUnit_s . "_Tx2"},
              },
              {
                rba_Dma_Ch__KEY => {content => "Spi_RbHwUnit" . $idxPhyHwUnit_s . "_Rx"},
              },
            ],
          },
        );

        conf_process::Push(
          "Spi",
          ["rba_Dma"],
          \%xDmaChs_h,
          '/RB/RBA/rba_Dma/EcucModuleDefs'
        );
      }
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # forward Dio and Port requests for CS emulation

  # loop over all post build configurations
  # -> to be on the safe side sort by post build name to get reproducible forward requests
  # -> this is most likely superfluous as the receiver of this forward must take care of reproducible code
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    my $strPbCfgVrnt_s = Spi_EcucProc::GetPbCfgVrnt("SpiDriver", $ecucPbCfg_s);
    my $xPbCfg_ph      = $xCfg_ph->{$ecucPbCfg_s};

    # loop over all configured HW units
    # -> to be on the safe side sort by HW unit to get reproducible forward requests
    # -> this is most likely superfluous as the receiver of this forward must take care of reproducible code
    foreach my $strHwUnit_s (sort(keys(%{$xPbCfg_ph->{HwUnits}})))
    {
      # loop over all configured CS
      # -> to be on the safe side sort by CS to get reproducible forward requests
      # -> this is most likely superfluous as the receiver of this forward must take care of reproducible code
      foreach my $strCs_s (sort(keys(%{$xPbCfg_ph->{HwUnits}{$strHwUnit_s}{DevsByCs}})))
      {
        # check if CS emulation is found
        if ($strCs_s =~ m/^PORT_(\d+)_(\d+)$/)
        {
          # found emulated CS

          # extract port and pin from match above
          # -> get rid of leading 0 for port and pin
          my $xPort_s = sprintf("%u", $1);
          my $xPin_s  = sprintf("%u", $2);

          # create strings of port and pin with leading zero
          my $strPort_s = sprintf("%02u", $xPort_s);
          my $strPin_s  = sprintf("%02u", $xPin_s);

          # get signal name
          # -> the Dio signal name will also used as the PortPin short name
          my $strSigName_s = Spi_EcucProc::GetDioCsEmuln($strCs_s, "ShortName");

          # forward to Dio
          {
            my %xDio_h =
            (
              Dio__KEY  => {content => "Dio"},
              DioConfig =>
              {
                DioConfig__KEY => {content => "DioConfig" . $strPbCfgVrnt_s},
                DioPort        =>
                [
                  {
                    DioPort__KEY => {content => "Port_" . $strPort_s},
                    DioRbHwPort  => {content => $xPort_s},
                    DioChannel   =>
                    [
                      {
                        DioChannel__KEY => {content => $strSigName_s},
                        DioRbHwPin      => {content => $xPin_s},
                      },
                    ],
                  },
                ],
              },
            );

            conf_process::Push(
              "Spi",
              ["Dio"],
              \%xDio_h,
              '/AUTOSAR_Dio/EcucModuleDefs'
            );
          }

          # forward to Port
          # -> necessary to ensure correct initialization level
          {
            my $xPortPinLevel_s;
            my %xPort_h;

            # get initialization level
            if ($xPbCfg_ph->{HwUnits}{$strHwUnit_s}{Css}{$strCs_s}{CsPol} eq "LOW")
            {
              $xPortPinLevel_s = "PORT_PIN_LEVEL_HIGH";
            }
            else
            {
              $xPortPinLevel_s = "PORT_PIN_LEVEL_LOW";
            }

            # build forward hash for Port
            %xPort_h =
            (
              Port__KEY     => {content => "Port"},
              PortConfigSet =>
              {
                PortConfigSet__KEY => {content => "PortConfigSet" . $strPbCfgVrnt_s},
                PortContainer      =>
                {
                  PortContainer__KEY => {content => "Port_" . $strPort_s},
                  PortPin            =>
                  [
                    {
                      PortPin__KEY               =>  {content => $strSigName_s},
                      PortPinDirection           =>  {content => "PORT_PIN_DIRECTION_OUT"},
                      PortPinDirectionChangeable =>  {content => "false"},
                      PortPinInitialMode         =>  {content => "PORT_PIN_MODE_OUTPUT_DIO"},
                      PortPinLevelValue          =>  {content => $xPortPinLevel_s},
                      PortPinMode                => [{content => "PORT_PIN_MODE_OUTPUT_DIO"},],
                      PortPinRbHwConnector       =>  {content => "PORT_" . $strPort_s . "_" . $strPin_s},
                    },
                  ]
                }
              }
            );

            # push config to Port
            conf_process::Push(
              "Spi",
              ["Port"],
              \%xPort_h,
              '/AUTOSAR_Port/EcucModuleDefs'
            );
          }
        }
      }
    }
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Evaluate HW dependent configuration
#-----------------------------------------------------------------------------------------------------------------------
sub EvalHwDpdtCfg
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  my $frqClk_s = undef;

  #---------------------------------------------------------------------------------------------------------------------
  # get frequency of clock used as protocol clock (e.g. for baud rate generation)
  {
    # get MCU configuration
    # -> required to get HW unit input clock
    my $ecucMcu_ph = conf_process::Pop("Mcu");

    # set clock string to F_BAUD2 which is the input clock for the QSPI HW units
    my $strClk_s = "F_BAUD2";

    # search for the clock in the clock tree
    # -> it is expected that all PB variants and all McuClockSettingConfigs have the same clock setting
    foreach my $ecucPbCfg_ph (@{$ecucMcu_ph->{McuModuleConfiguration}})
    {
      foreach my $ecucMcuClkCfg_ph (@{$ecucPbCfg_ph->{McuClockSettingConfig}})
      {
        foreach my $ecucMcuClkRefPnt_ph (@{$ecucMcuClkCfg_ph->{McuClockReferencePoint}})
        {
          if ($ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} eq $strClk_s)
          {
            if (defined($frqClk_s))
            {
              if ($frqClk_s != $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content})
              {
                conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                                   "  Found differing configurations of $strClk_s in MCU clock settings config.\n" .
                                   "  SPI currently only supports one $strClk_s setting accross all PB variants.");
              }
            }
            else
            {
              $frqClk_s = $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content};
            }
          }
        }
      }
    }

    if (!defined($frqClk_s))
    {
      conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                         "  Could not find configuration of $strClk_s in MCU clock settings config.");
    }
  }

  # convert clock frequency from Hz to kHz
  # -> rounding should not be necessary, but to be on the save side round to the next higher value which
  #    will result in lower actual baud rates
  $frqClk_s = ceil($frqClk_s / 1000);

  # store clock frequency in global configuration
  $xGlbCfg_ph->{HwUnitClk} = $frqClk_s;

  #---------------------------------------------------------------------------------------------------------------------
  # evaluate expert sample point configuration
  EvalExpSmplPntCfg($xCfg_ph);

  #---------------------------------------------------------------------------------------------------------------------
  # prepare configuration hash for code generation by calculating timings, building HW configuration

  # calculate timings (delays, baud rate)
  # -> the calculated results are added to the configuration hash
  CalcTmngs($xCfg_ph, $frqClk_s);

  # build device configuration
  # -> returned is a list of device configs in global configuration hash ($xGlbCfg_ph->{DevCfgs})
  # -> indices referencing to device configs are added to the job configuration hash to access the device config
  # -> if CS emulation is used EnaCsEmuln is set to 1 in $xGlbCfg_ph
  BuildDevCfg($xCfg_ph, $xGlbCfg_ph);
}


#-----------------------------------------------------------------------------------------------------------------------
# Evaluate expert sample point configuration
#-----------------------------------------------------------------------------------------------------------------------
sub EvalExpSmplPntCfg
{
  my $xCfg_ph = $_[0];

  # loop over all post build configurations
  # -> sorting is not essential but done to improve robustness
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all configured HW units
    # -> sorting is not essential but done to improve robustness
    foreach my $strHwUnit_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}})))
    {
      my $xHwUnitCfg_ph = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s};

      # check if an expert sample point configuration is present and not empty
      if (defined($xHwUnitCfg_ph->{SmplPnt}{ExpCfg}) && ($xHwUnitCfg_ph->{SmplPnt}{ExpCfg} ne ""))
      {
        my $strExpCfg_s = $xHwUnitCfg_ph->{SmplPnt}{ExpCfg};

        # remove whitespaces to simplify match pattern below
        $strExpCfg_s =~ s/\s+//g;

        # extract A, B, C values
        # -> example for expected configuration: A = 1, B = 1, C = 0
        if ($strExpCfg_s =~ m/^A=(\d),B=(\d),C=(\d)$/)
        {
          my $xA_s = $1;
          my $xB_s = $2;
          my $xC_s = $3;

          # validate if the given values are within range
          if (   (($xA_s < 1) || ($xA_s > 4))
              || (($xB_s < 0) || ($xB_s > 3))
              || (($xC_s < 0) || ($xC_s > 3)))
          {
            # found invalid configuration, give error message
            conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                               "  Values given for expert sample point configuration (SpiRbExpSmplPntCfg) of HW unit"
                               . " $strHwUnit_s in PB variant $ecucPbCfg_s are out of range:\n" .
                               "    A = $xA_s\n" .
                               "    B = $xB_s\n" .
                               "    C = $xC_s\n" .
                               "  Valid values are:\n" .
                               "    A = [1 ... 4] (Note: actual bit field value is A - 1)\n" .
                               "    B = [0 ... 3]\n" .
                               "    C = [0 ... 3]\n" .
                               "  Configuration example: A = 1, B = 1, C = 0");
          }

          # configured values are valid
          # -> store them in HW unit configuration hash
          $xHwUnitCfg_ph->{SmplPnt}{A} = $xA_s;
          $xHwUnitCfg_ph->{SmplPnt}{B} = $xB_s;
          $xHwUnitCfg_ph->{SmplPnt}{C} = $xC_s;

          # mark that the sample point configuration is configured
          $xHwUnitCfg_ph->{SmplPnt}{Cfgd} = 1;
        }
        else
        {
          # invalid configuration pattern, give error message
          conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                             "  String given for expert sample point configuration (SpiRbExpSmplPntCfg) of HW unit"
                             . " $strHwUnit_s in PB variant $ecucPbCfg_s does not match the expected pattern:\n" .
                             "    $xHwUnitCfg_ph->{SmplPnt}{ExpCfg}\n" .
                             "  Configuration example: A = 1, B = 1, C = 0\n" .
                             "  Valid values are:\n" .
                             "    A = [1 ... 4] (Note: actual bit field value is A - 1)\n" .
                             "    B = [0 ... 3]\n" .
                             "    C = [0 ... 3]");
        }
      }
      else
      {
        # mark that the sample point configuration is not configured
        $xHwUnitCfg_ph->{SmplPnt}{Cfgd} = 0;
      }
    }
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Generate HW dependent header
#-----------------------------------------------------------------------------------------------------------------------
sub GenHwDpdtHeader
{
  my $strContent_s = $_[0];
  my $xCfg_ph      = $_[1];
  my $xGlbCfg_ph   = $_[2];

  # get device config list from global configuration hash
  my $xDevCfgs_pa = $xGlbCfg_ph->{DevCfgs};

  #---------------------------------------------------------------------------------------------------------------------
  # generate configuration macros for low level driver
  {
    my $strCode_s = "";

    # generate macros
    $strCode_s .= Spi_EcucProc::GetMacro("SPI_CFG_NUM_DEV_CFG", scalar(@{$xDevCfgs_pa}) . "u", 60);

    # put generated code into template
    $strContent_s =~ s/<\/SPI_CFG_MACROS\/>/$strCode_s/;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate ISR wrapper prototypes
  # -> they are only needed if asynchronous mode is enabled
  if ($xGlbCfg_ph->{EnaAsyncMode})
  {
    my $strCode_s = "#define  SPI_START_SEC_CODE_FAST\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

    # loop over all HW units globally configured
    # -> sort by assigned index to get reproducible code
    foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                  keys(%{$xGlbCfg_ph->{HwUnits}})))
    {
      # get physical HW unit number from HW unit name
      my $idxPhyHwUnit_s = Spi_EcucProc::GetPhyHwUnitIdx($strHwUnit_s);

      # add prototype for ISR wrappers
      $strCode_s .= "extern void Spi_RbHwUnit${idxPhyHwUnit_s}Hndlr_Isr_Proc(void);\n";
    }

    $strCode_s .= "#define  SPI_STOP_SEC_CODE_FAST\n"
                . "#include \"Spi_Cfg_MemMap.h\"\n";

    # put generated code into template
    $strContent_s =~ s/<\/SPI_ISR_WRP\/>/$strCode_s/;
  }
  else
  {
    my $strCode_s = "// -> not present since asynchronous mode is not enabled\n";

    # put generated code into template
    $strContent_s =~ s/<\/SPI_ISR_WRP\/>/$strCode_s/;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate macros for shutdown transmit API
  {
    my $strCode_s = "";

    if (exists($xGlbCfg_ph->{ShDwnTrans}))
    {
      my $xDev_ph = $xGlbCfg_ph->{ShDwnTrans};
      my $idxEcon_s;
      my $xDevCfg_pa;

      # calculate index of ECON register
      # -> ECON[x] (with x = [0-7]) is used for SLSO[x] and SLSO[x + 8]
      $idxEcon_s = $xDev_ph->{NumSlso} % 8;

      # select device config of the 1st job found for this device
      $xDevCfg_pa = $xDevCfgs_pa->[$xDev_ph->{Jobs}[0]{DevCfgIdx}];

      # add device and job used as basis for the configuration
      $strCode_s .= "// -> configuration parameters are based on job $xDev_ph->{Jobs}[0]{Job} "
                      . "of device $xDev_ph->{Dev}\n";

      # generate macros
      $strCode_s .= Spi_EcucProc::GetMacro("SPI_CFG_SHDWN_TRANSMIT_PHY_HW_UNIT",
                                           Spi_EcucProc::GetPhyHwUnitIdx($xDev_ph->{HwUnit}) . "u", 60)
                  . Spi_EcucProc::GetMacro("SPI_CFG_SHDWN_TRANSMIT_REG_IDX_ECON",
                                           $idxEcon_s . "u", 60)
                  . Spi_EcucProc::GetMacro("SPI_CFG_SHDWN_TRANSMIT_REG_BACON",
                                           sprintf("0x%08XuL", $xDevCfg_pa->[0]), 60)
                  . Spi_EcucProc::GetMacro("SPI_CFG_SHDWN_TRANSMIT_REG_ECON",
                                           sprintf("0x%08XuL", $xDevCfg_pa->[1]), 60);
    }
    else
    {
      $strCode_s .= "// -> not configured\n";
    }

    # put generated code into template
    $strContent_s =~ s/<\/SPI_SHDWN_TRANS\/>/$strCode_s/;
  }

  return($strContent_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Generate HW dependent code
#-----------------------------------------------------------------------------------------------------------------------
sub GenHwDpdtCode
{
  my $strContent_s = $_[0];
  my $xCfg_ph      = $_[1];
  my $xGlbCfg_ph   = $_[2];

  # get device config list from global configuration hash
  my $xDevCfgs_pa = $xGlbCfg_ph->{DevCfgs};

  #---------------------------------------------------------------------------------------------------------------------
  # generate global HW unit configuration independent of PB configuration
  # -> this configuration structure is only needed if asynchronous mode is enabled
  if ($xGlbCfg_ph->{EnaAsyncMode})
  {
    my $strCode_s = "#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n"
                  . "const Spi_Prv_xGlbHwUnitCfg_tst Spi_Prv_xGlbHwUnitCfg_acst[SPI_ABS_MAX_HWUNIT] =\n"
                  . "{\n";

    # loop over all HW units globally configured
    # -> sort by assigned index as this index will be used to access the HW unit configuration
    foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                  keys(%{$xGlbCfg_ph->{HwUnits}})))
    {
      # get physical HW unit number from HW unit name
      my $idxPhyHwUnit_s = Spi_EcucProc::GetPhyHwUnitIdx($strHwUnit_s);

      $strCode_s .= "    // HW unit $strHwUnit_s\n"
                  . "    {\n"
                  . "        rba_Dma_Spi_RbHwUnit${idxPhyHwUnit_s}_Rx,\n"
                  . "        rba_Dma_Spi_RbHwUnit${idxPhyHwUnit_s}_Tx,\n"
                  . "        rba_Dma_Spi_RbHwUnit${idxPhyHwUnit_s}_Tx2,\n"
                  . "    },\n";
    }

    # close configuration structure
    $strCode_s .= "};\n"
                . "#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED\n"
                . "#include \"Spi_Cfg_MemMap.h\"\n";

    # put generated code into template
    $strContent_s =~ s/<\/SPI_GLB_HW_UNIT_CFG\/>/$strCode_s/;
  }
  else
  {
    my $strCode_s = "// -> not present since asynchronous mode is not enabled\n";

    # put generated code into template
    $strContent_s =~ s/<\/SPI_GLB_HW_UNIT_CFG\/>/$strCode_s/;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate HW unit configuration
  {
    my $strCode_s = "#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n"
                  . "const Spi_Prv_xHwUnitCfg_tst Spi_Prv_xHwUnitCfg_aacst[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_HWUNIT] =\n"
                  . "{\n"
                  . "    // uint32      regGlobalcon_u32;\n"
                  . "    // uint32      regSsoc_u32;\n"
                  . "    // uint8       regPiselMris_u8;\n"
                  . "    // uint8       idxPhyHwUnit_u8;\n";

    # loop over all post build configurations
    # -> sort by post build name is required to get a defined order of PB data sets
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      my $xPbCfg_ph = $xCfg_ph->{$ecucPbCfg_s};

      $strCode_s .= "\n"
                  . "    // HW unit configuration for post build variant $ecucPbCfg_s\n"
                  . "    {\n";

      # loop over all HW units globally configured
      # -> sort by assigned index as this index will be used to access the HW unit configuration
      foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                    keys(%{$xGlbCfg_ph->{HwUnits}})))
      {
        # check if HW unit is present in current PB configuration
        if (exists($xPbCfg_ph->{HwUnits}{$strHwUnit_s}))
        {
          # HW unit is present
          # -> calculate and add initialisation values to configuration structure

          (my $regGlobalcon_s, my $regSsoc_s, my $regPiselMris_s)
            = BuildHwUnitCfg($strHwUnit_s, $xPbCfg_ph, $xGlbCfg_ph);

          $strCode_s .= "        // HW unit $strHwUnit_s\n"
                      . "        {\n"
                      . "            " . sprintf("0x%08XuL,\n" , $regGlobalcon_s)
                      . "            " . sprintf("0x%08XuL,\n" , $regSsoc_s)
                      . "            " . sprintf("0x%02Xu,\n" , $regPiselMris_s)
                      . "            " . Spi_EcucProc::GetPhyHwUnitIdx($strHwUnit_s) . "u,\n"
                      . "        },\n";
        }
        else
        {
          # HW unit is not present
          # -> add stuff values to configuration structure
          # -> the stuff values also indicate that the configuration is invalid

          $strCode_s .= "        // dummy entry for HW unit $strHwUnit_s\n"
                      . "        {\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0u,\n"
                      . "            SPI_PRV_IDX_PHY_HWUNIT_INVLD,\n"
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
    $strContent_s =~ s/<\/SPI_HW_UNIT_CFGS\/>/$strCode_s/;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate job related and device specific HW configuration
  {
    my %xDevsByDevCfgIdx_h = ();
    my $idxDevCfg_s        = 0;

    my $strCode_s = "#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n"
                  . "const Spi_Prv_xDevCfg_tst Spi_Prv_xDevCfg_acst[SPI_CFG_NUM_DEV_CFG] =\n"
                  . "{\n"
                  . "    // uint32          regBacon_u32;\n"
                  . "    // uint16          regEcon_u16;\n";

    # add CS emulation specific configuration if required
    if (exists($xGlbCfg_ph->{EnaCsEmuln}))
    {
      $strCode_s .= "    // uint16          tiInactDly_u16;\n"
                  . "    // Dio_ChannelType idDio_u16;\n"
                  . "    // Dio_LevelType   xDioSelLvl_u8;\n"
                  . "    // Dio_LevelType   xDioDeSelLvl_u8;\n"
                  . "    // boolean         stCsEmuln_b;\n";
    }

    # add transfer type
    $strCode_s   .= "    // uint8           xTrfTyp_u8;\n"
                  . "\n";

    # build list of devices per device configuration index
    %xDevsByDevCfgIdx_h = map({$_->{DevCfgIdx} => {$_->{Dev} => defined}}
                              map({(values(%{$xCfg_ph->{$_}{Jobs}}))} keys(%{$xCfg_ph})));

    # loop accross all device configurations
    foreach my $xDevCfg_pa (@{$xDevCfgs_pa})
    {
      $strCode_s .= "    // device configuration index $idxDevCfg_s used by "
                            . join(", ", sort(keys(%{$xDevsByDevCfgIdx_h{$idxDevCfg_s}}))) . "\n"
                  . "    {\n"
                  . "        " . sprintf("0x%08XuL,\n", $xDevCfg_pa->[0])
                  . "        " . sprintf("0x%04Xu,\n", $xDevCfg_pa->[1]);

      # add CS emulation specific configuration if required
      if (exists($xGlbCfg_ph->{EnaCsEmuln}))
      {
        my $idDio_s = $xDevCfg_pa->[3];

        # append a "u" to Dio channel ID if 0 is used for non CS emulation devices
        $idDio_s .= "u" if ($idDio_s eq "0");

        $strCode_s .= "        " . $xDevCfg_pa->[2] . "u,\n"
                    . "        " . $idDio_s . ",\n"
                    . "        " . $xDevCfg_pa->[4] . ",\n"
                    . "        " . $xDevCfg_pa->[5] . ",\n"
                    . "        " . $xDevCfg_pa->[6] . ",\n";
      }

      # add transfer type
      $strCode_s .= "        SPI_PRV_TRF_TYP_" . $xDevCfg_pa->[7] . ",\n"
                  . "    },\n";

      $idxDevCfg_s++;
    }

    # close configuration structure
    $strCode_s .= "};\n"
                . "#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED\n"
                . "#include \"Spi_Cfg_MemMap.h\"\n";

    # put generated code into template
    $strContent_s =~ s/<\/SPI_DEV_CFGS\/>/$strCode_s/;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate ISR wrappers
  # -> they are only needed if asynchronous mode is enabled
  if ($xGlbCfg_ph->{EnaAsyncMode})
  {
    my $strCode_s = "#define  SPI_START_SEC_CODE_FAST\n"
                  . "#include \"Spi_Cfg_MemMap.h\"\n";

    # loop over all HW units globally configured
    # -> sort by assigned index to get reproducible code
    foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                  keys(%{$xGlbCfg_ph->{HwUnits}})))
    {
      # get physical HW unit number from HW unit name
      my $idxPhyHwUnit_s = Spi_EcucProc::GetPhyHwUnitIdx($strHwUnit_s);

      # add code for ISR wrapper
      $strCode_s .= "\n"
                  . "// ISR wrappers for $strHwUnit_s\n"
                  . "void Spi_RbHwUnit${idxPhyHwUnit_s}Hndlr_Isr_Proc(void)\n"
                  . "{\n"
                  . "    Spi_PrvHndlr(SpiConf_SpiHwUnit_${strHwUnit_s});\n"
                  . "}\n";
    }

    $strCode_s .= "\n"
                . "#define  SPI_STOP_SEC_CODE_FAST\n"
                . "#include \"Spi_Cfg_MemMap.h\"\n";

    # put generated code into template
    $strContent_s =~ s/<\/SPI_ISR_WRP\/>/$strCode_s/;
  }
  else
  {
    my $strCode_s = "// -> not present since asynchronous mode is not enabled\n";

    # put generated code into template
    $strContent_s =~ s/<\/SPI_ISR_WRP\/>/$strCode_s/;
  }

  return($strContent_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Forward to BootCtrl
#-----------------------------------------------------------------------------------------------------------------------
sub BootCtrlFwd
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # forward is only done in case a device exists with BootCtrlFwd activated
  if (exists($xGlbCfg_ph->{BootCtrlFwd}))
  {
    my $xDev_ph     = $xGlbCfg_ph->{BootCtrlFwd};
    my $adrHwUnit_s = undef;

    # get base address of HW unit from rba_Reg

    # build physical HW unit string
    my $strPhyHwUnit_s = GetPhyHwUnitStr($xDev_ph->{HwUnit});

    # get rba_Reg tree from BDOM
    my $ecucReg_ph = conf_process::Pop("rba_Reg");

    # search for the physical HW unit in the rba_Reg tree
    foreach my $xRegModule_ph (@{$ecucReg_ph->{rba_Reg_Module}})
    {
      if ($xRegModule_ph->{rba_Reg_Module__KEY}{content} eq $strPhyHwUnit_s)
      {
        # found the suitable HW unit
        # -> get base address
        $adrHwUnit_s = hex($xRegModule_ph->{rba_Reg_Module_BaseAddr}{content});

        # stop searching
        last;
      }
    }

    # break if base address has not been found
    if (!defined($adrHwUnit_s))
    {
      conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                         "  Could not find base address of $strPhyHwUnit_s in rba_Reg");
    }

    # forward configuration to BootCtrl
    conf_process::Push(
      "Spi",
      ["rba_BootCtrl"],
      {
        rba_BootCtrl__KEY => {content => "rba_BootCtrl"},
        rba_BootCtrl_ScComCfg =>
        {
          rba_BootCtrl_ScComCfg__KEY => {content => "rba_BootCtrl_ScComCfg"},
          rba_BootCtrl_ScComDevice   => {content => $xDev_ph->{Dev}},
          rba_BootCtrl_ScComBaseAdr1 => {content => $adrHwUnit_s},
          rba_BootCtrl_ScComCfg01    => {content => $xDev_ph->{BootCtrlFwdRegs}{Globalcon}},
          rba_BootCtrl_ScComCfg02    => {content => $xDev_ph->{BootCtrlFwdRegs}{Ssoc}},
          rba_BootCtrl_ScComCfg03    => {content => $xDev_ph->{BootCtrlFwdRegs}{Bacon}},
          rba_BootCtrl_ScComCfg04    => {content => $xDev_ph->{BootCtrlFwdRegs}{Econ}},
          rba_BootCtrl_ScComCfg05    => {content => $xDev_ph->{BootCtrlFwdRegs}{Pisel}},
        }
      },
      '/RB/RBA/rba_BootCtrl/EcucModuleDefs'
    );
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Build HW unit specific configuration
#
# GLOBALCON
# -> MS = 0
# -> EN = 1
# -> SRF = 1
# -> SI = 0
# -> TQ depends on the baud rate of all devices connected to a HW unit
#
# SSOC
# -> contains enable bit and polarity for SLSOs for all devices connected to a HW unit
# -> depends on CS and its polarity (SpiExternalDevice, SpiCsIdentifier, SpiCsPolarity)
#
# PISEL
# -> MRIS (master receive input select) depends on configuration
# -> all other
#-----------------------------------------------------------------------------------------------------------------------
sub BuildHwUnitCfg
{
  my $strHwUnit_s = $_[0];
  my $xPbCfg_ph   = $_[1];
  my $xGlbCfg_ph  = $_[2];

  my $regGlobalcon_s;
  my $xTQ_s     = undef;
  my $regSsoc_s = 0;
  my $regPiselMris_s;
  my $idxPhyHwUnit_s;


  # constant translation hash for bit field SSOC.AOL
  my %xSsocAol_ch = (LOW => 0, HIGH => 1);
  # constant translation hash for bit field PISEL.MRIS
  my %xPiselMris_ch = (INP_A => 0, INP_B => 1, INP_C => 2, INP_D => 3, INP_E => 4, INP_F => 5, INP_G => 6, INP_H => 7);

  # get reference to configuration of the current HW unit
  my $xHwUnit_ph = $xPbCfg_ph->{HwUnits}{$strHwUnit_s};

  # ToDo Also consider CS of connected but unused devices

  # loop over all devices connected to current HW unit in current post build configuration
  # -> devices were sorted when the list of devices was built
  foreach my $xDev_ph (@{$xHwUnit_ph->{Devs}})
  {
    # get name of current device
    my $strDev_s = $xDev_ph->{Dev};

    # double check TQ
    # -> must be the same for all devices connected to a HW unit
    if (!defined($xTQ_s))
    {
      $xTQ_s = $xDev_ph->{BestBaudRate}{TQ};
    }
    elsif ($xTQ_s != $xDev_ph->{BestBaudRate}{TQ})
    {
      conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                         "  TQ is not consistant for device $strDev_s conntected to $strHwUnit_s");
    }

    # build SSOC
    # -> do not consider CS15 as this CS is used for dummy CS and CS emulation
    # -> "used" means that CS15 is used internally to have a defined BACON.CS value and a correponding ECON register
    if ((exists($xDev_ph->{NumSlso})) && ($xDev_ph->{NumSlso} != 15))
    {
      $regSsoc_s |= (1                               << ($xDev_ph->{NumSlso} + 16))  # activate used SLSO lines
                  | ($xSsocAol_ch{$xDev_ph->{CsPol}} << ($xDev_ph->{NumSlso} +  0)); # set their polarity
    }
  }

  # build GLOBALCON
  $regGlobalcon_s = (0      << 28)  # RESETS -> set to 0 here as they are triggered separately where applicable
                  | (0      << 27)  # AREN -> not used
                  | (0      << 25)  # MS -> select normal master mode
                  | (1      << 24)  # EN -> request RUN mode
                  | (0      << 22)  # STIP -> not used
                  | (1      << 21)  # SRF -> stop on full RxFIFO
                  | (0      << 16)  # STROBE -> not used
                  | (0      << 15)  # DEL0 -> use internal CS demux
                  | (0      << 14)  # LB -> disable loop-back
                  | (0      << 10)  # ToDo Define EXPECT
                  | (0      <<  9)  # SI -> disable status injection
                  | ($xTQ_s <<  0); # TQ

  # build PISEL (only lower 3 bit are used containing MRIS, all other bit fields are not used and may be set to 0)
  if (exists($xHwUnit_ph->{InpSeln}) && defined($xHwUnit_ph->{InpSeln}))
  {
    $regPiselMris_s = $xPiselMris_ch{$xHwUnit_ph->{InpSeln}};
  }
  else
  {
    # use the default value which is 0 and corresponds to input A
    $regPiselMris_s = 0;
  }

  # also store the register values to be available for BootCtrlFwd if applicable
  # -> also ensure that the same configuration applies to all PB variants
  # -> for SSOC take the first version as it may differ between the PB variants (different other SPI devices)
  #    -> the first SSOC value is fine as the BootCtrlFwd device is considered in any case
  if ((exists($xGlbCfg_ph->{BootCtrlFwd})) && ($xGlbCfg_ph->{BootCtrlFwd}{HwUnit} eq $strHwUnit_s))
  {
    my $xDev_ph = $xGlbCfg_ph->{BootCtrlFwd};

    if (!exists($xDev_ph->{BootCtrlFwdRegs}{Globalcon}))
    {
      $xDev_ph->{BootCtrlFwdRegs}{Globalcon} = $regGlobalcon_s;
      $xDev_ph->{BootCtrlFwdRegs}{Ssoc}      = $regSsoc_s;
      $xDev_ph->{BootCtrlFwdRegs}{Pisel}     = $regPiselMris_s;
    }
    else
    {
      if (   ($xDev_ph->{BootCtrlFwdRegs}{Globalcon} != $regGlobalcon_s)
          || ($xDev_ph->{BootCtrlFwdRegs}{Pisel}     != $regPiselMris_s))
      {
        conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                           "  Inconsistent HW unit configuration found for device $xDev_ph->{Dev} " .
                             "with forward request to BootCtrl:\n" .
                           sprintf("  GLOBALCON = 0x%08X != 0x%08X\n", $xDev_ph->{BootCtrlFwdRegs}{Globalcon},
                                                                       $regGlobalcon_s) .
                           sprintf("  PISEL     = 0x%08X != 0x%08X",   $xDev_ph->{BootCtrlFwdRegs}{Pisel},
                                                                       $regPiselMris_s));
      }
    }
  }

  # return HW unit config
  return($regGlobalcon_s, $regSsoc_s, $regPiselMris_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Build device (job) specific configuration
#
# BACON
# -> CS (channel select) depends on configured chip select (SpiExternalDevice, SpiCsIdentifier)
# -> DL (data length) depends on configured data width (SpiChannel, SpiDataWidth)
# -> BYTE = 0
# -> MSB depends on configured transfer start/shift direction (SpiChannel, SpiTransferStart)
# -> TRAIL, TPRE depends on configured trailing delay (SpiExternalDevice, SpiRbDevDelayTrail)
# -> LEAD, LPRE depends on configured leading delay (SpiExternalDevice, SpiRbDevDelayLead)
# -> IDLE, IPRE depends on configured inactive delay (SpiExternalDevice, SpiRbDevDelayInact)
# -> LAST depends on configured transmission mode (SpiJob, SpiRbJobTrsmMod)
#
# ECON
# -> PAREN = 0
# -> CPOL (clock polarity) depends on configured clock polarity (SpiExternalDevice, SpiShiftClockIdleLevel)
# -> CPH (clock phase) depends on configured data shift edge (SpiExternalDevice, SpiDataShiftEdge)
# -> C, B, A, Q depends on baud rate (SpiExternalDevice, SpiBaudrate)
#-----------------------------------------------------------------------------------------------------------------------
sub BuildDevCfg
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  my %xBaconMsb_ch  = (LSB        => 0, MSB     => 1);  # constant translation hash for bit field BACON.MSB
  my %xBaconLast_ch = (CONTINUOUS => 0, SINGLE  => 1);  # constant translation hash for bit field BACON.LAST
  my %xEconCpol_ch  = (LOW        => 0, HIGH    => 1);  # constant translation hash for bit field ECON.CPOL
  my %xEconCph_ch   = (TRAILING   => 0, LEADING => 1);  # constant translation hash for bit field ECON.CPH

  my @xDevCfgs_a = ();

  # loop over all post build configurations
  # -> sorting is required to get a defined order of HW configurations (stored in @xHwCfgs_a)
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    my $xPbCfg_ph = $xCfg_ph->{$ecucPbCfg_s};

    # loop over all jobs in current post build configuration
    # -> sorting is required to get a defined order of HW configurations (stored in @xHwCfgs_a)
    foreach my $strJob_s (sort(keys(%{$xPbCfg_ph->{Jobs}})))
    {
      my $strCs_s;
      my $regBacon_s;
      my $regEcon_s;
      my $stCsEmuln_s;
      my $idDio_s;
      my $xDioSelLvl_s;
      my $xDioDeSelLvl_s;
      my $tiInactDly_s;
      my $xTrfTyp_s;

      # get reference to configuration of the current job
      my $xJob_ph = $xPbCfg_ph->{Jobs}{$strJob_s};

      # get reference to configuration of the used device
      my $xDev_ph = $xPbCfg_ph->{Devs}{$xJob_ph->{Dev}};

      # get reference to configuration of the 1st channel of the current job
      # -> for resource optimization the following settings of this channel will be attached to the job configuration
      #    - data width
      #    - shift direction (transfer start)
      #    - default data
      #    - buffer data type (old or new, default is old)
      #      (0 := old := Spi_DataType (AR4.0), 1 := new := Spi_DataBufferType (AR4.1))
      # -> validations in Spi_EcucProc::GetCfg() ensure that these settings are the same for all channels of a job
      my $xCh_ph = $xPbCfg_ph->{Chs}{$xJob_ph->{ChList}[0]};

      # get chip select
      $strCs_s = $xDev_ph->{Cs};

      # ToDo Check validity of CS at some point. This must be done HW specific as CS is a HW specific item.

      # evaluate chip select
      if ($strCs_s =~ m/^CS(\d+)$/)
      {
        # found a native CS (called SLSO = Slave Select Output)

        # store the SLSO number back into the device configuration hash for later usage
        $xDev_ph->{NumSlso} = $1;

        # set CS emulation info to default values which disables the CS emulation
        $stCsEmuln_s    = "FALSE";
        $idDio_s        = 0;
        $xDioSelLvl_s   = "STD_LOW";
        $xDioDeSelLvl_s = "STD_LOW";
        $tiInactDly_s   = 0;
      }
      elsif ($strCs_s eq "DUMMY")
      {
        # found dummy CS

        # select CS15 for dummy CS
        # -> this CS is not present in current devices and used for dummy CS and CS emulation
        # -> a CS value is required as the CS bitfield in BACON must have a suitable value
        # -> store the SLSO number in the device configuration hash for later usage
        $xDev_ph->{NumSlso} = 15;

        # set CS emulation info to default values which disables the CS emulation
        $stCsEmuln_s    = "FALSE";
        $idDio_s        = 0;
        $xDioSelLvl_s   = "STD_LOW";
        $xDioDeSelLvl_s = "STD_LOW";
        $tiInactDly_s   = 0;
      }
      elsif ($strCs_s =~ m/^PORT_\d+_\d+$/)
      {
        # found CS emulation

        # select CS15 for emulated CS
        # -> this CS is not present in current devices and used for dummy CS and CS emulation
        # -> a CS value is required as the CS bitfield in BACON must have a suitable value
        # -> store the SLSO number in the device configuration hash for later usage
        $xDev_ph->{NumSlso} = 15;

        # set CS emulation info according to configuration
        $stCsEmuln_s  = "TRUE";
        $idDio_s      = Spi_EcucProc::GetDioCsEmuln($strCs_s, "MacroName");
        $tiInactDly_s = $xDev_ph->{Dly}{Inact}{Des};

        # ToDo Add limitation for inact delay because for CS emulation the SW waits actively for the delay
        # -> currently not critical as CS emulation is limited to H bridges per agreement with the HW team
        # -> H bridges have low delays (<<1us)

        # set selection and deselection levels
        if ($xDev_ph->{CsPol} eq "LOW")
        {
          $xDioSelLvl_s   = "STD_LOW";
          $xDioDeSelLvl_s = "STD_HIGH";
        }
        else
        {
          $xDioSelLvl_s   = "STD_HIGH";
          $xDioDeSelLvl_s = "STD_LOW";
        }

        # store HW unit specific info about CS emulation for later look-up
        $xPbCfg_ph->{HwUnits}{$xDev_ph->{HwUnit}}{CsEmulnDevs}{$xDev_ph->{Dev}} = $xDev_ph;

        # globally enable CS emulation
        $xGlbCfg_ph->{EnaCsEmuln} = 1;
      }
      else
      {
        # found invalid CS
        conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                           "  Found invalid CS configuration $strCs_s for device $xDev_ph->{Dev} connected to " .
                             "HW unit $xDev_ph->{HwUnit} in post build variant $ecucPbCfg_s.");
      }

      # check data width
      # -> supported data widths are 4 to 32
      if (($xCh_ph->{DataWidth} < 4) || ($xCh_ph->{DataWidth} > 32))
      {
        conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                           "  Found unsupported data width $xCh_ph->{DataWidth}\n" .
                           "  Supported data widths are 4 to 32.");
      }

      # get transfer type
      $xTrfTyp_s = Spi_EcucProc::GetTrfTyp($xCh_ph, $xGlbCfg_ph);

      # build register value for BACON
      # ToDo Check if UINT = 1 actually disables the interrrupt or if that is an error in the manual
      $regBacon_s = ($xDev_ph->{NumSlso}                 << 28)  # CS
                  | (($xCh_ph->{DataWidth} - 1)          << 23)  # DL
                  | (0                                   << 22)  # BYTE -> use bits not bytes
                  | ($xBaconMsb_ch{$xCh_ph->{ShiftDir}}  << 21)  # MSB
                  | (1                                   << 20)  # UINT -> disable user interrupt
                  | (0                                   << 19)  # PARTYP -> not used, choose 0
                  | ($xDev_ph->{Dly}{Trail}{Calc}{Main}  << 16)  # TRAIL
                  | ($xDev_ph->{Dly}{Trail}{Calc}{Pre}   << 13)  # TPRE
                  | ($xDev_ph->{Dly}{Lead}{Calc}{Main}   << 10)  # LEAD
                  | ($xDev_ph->{Dly}{Lead}{Calc}{Pre}    <<  7)  # LPRE
                  | ($xDev_ph->{Dly}{Inact}{Calc}{Main}  <<  4)  # IDLE
                  | ($xDev_ph->{Dly}{Inact}{Calc}{Pre}   <<  1)  # IPRE
                  | ($xBaconLast_ch{$xJob_ph->{TrsmMod}} <<  0); # LAST

      # build register value for ECON
      $regEcon_s  = (0                                   << 14)  # PAREN -> disable parity check
                  | ($xEconCpol_ch{$xDev_ph->{ClkIdl}}   << 13)  # CPOL
                  | ($xEconCph_ch{$xDev_ph->{ShiftEdge}} << 12)  # CPH
                  | ($xDev_ph->{BestBaudRate}{C}         << 10)  # C
                  | ($xDev_ph->{BestBaudRate}{B}         <<  8)  # B
                  | ($xDev_ph->{BestBaudRate}{A}         <<  6)  # A
                  | ($xDev_ph->{BestBaudRate}{Q}         <<  0); # Q

      # check if the current device shall be used by BootCtrl
      # -> if yes store the register values to be forwarded
      if ($xDev_ph->{BootCtrlFwd})
      {
        # ToDo Improve this implementation
        #      Problem: BootCtrl can handle only one configuraiton and only allows TrsmMod "Single".
        #      However the current SPI implementation allows different TrsmMod, DataWidth and ShiftDir for each job.
        #      Think about moving the job property DataWidth and ShiftDir to the device as this is really a
        #      device constraint.
        #      It is no problem for the current implementation of CY327 as all jobs of CY327 comply to the restrictions
        #      of the BootCtrl SPI driver.
        if (!exists($xDev_ph->{BootCtrlFwdRegs}{Bacon}))
        {
          $xDev_ph->{BootCtrlFwdRegs}{Bacon} = $regBacon_s;
          $xDev_ph->{BootCtrlFwdRegs}{Econ}  = $regEcon_s;
        }
        else
        {
          if (   ($xDev_ph->{BootCtrlFwdRegs}{Bacon} != $regBacon_s)
              || ($xDev_ph->{BootCtrlFwdRegs}{Econ}  != $regEcon_s))
          {
            conf_process::Exit("ERROR in configuration script of Spi (IFX part):\n" .
                               "  Inconsistent device configuration found for device $xDev_ph->{Dev} " .
                                 "with forward request to BootCtrl:\n" .
                               sprintf("  BACON = 0x%08X != 0x%08X\n", $xDev_ph->{BootCtrlFwdRegs}{Bacon},
                                                                       $regBacon_s) .
                               sprintf("  ECON  = 0x%08X != 0x%08X",   $xDev_ph->{BootCtrlFwdRegs}{Econ},
                                                                       $regEcon_s));
          }
        }
      }

      # check if desired device config (BACON, ECON) already exists
      # -> add device config if not yet present
      # -> return index to device config
      # -> use the 1st return parameter which is the "normal" index
      $xJob_ph->{DevCfgIdx} = (Spi_EcucProc::GetMatchingIdx(\@xDevCfgs_a, [$regBacon_s,
                                                                           $regEcon_s,
                                                                           $tiInactDly_s,
                                                                           $idDio_s,
                                                                           $xDioSelLvl_s,
                                                                           $xDioDeSelLvl_s,
                                                                           $stCsEmuln_s,
                                                                           $xTrfTyp_s]))[0];
    }
  }

  # store list of device configs in global configuration hash
  $xGlbCfg_ph->{DevCfgs} = \@xDevCfgs_a;
}


#-----------------------------------------------------------------------------------------------------------------------
# Calculate timings
# -> find the best baudrate and delays for all devices
# -> use same GLOBALCON.TQ for all devices on the same SPI bus
# -> store result in configuration hash
#-----------------------------------------------------------------------------------------------------------------------
sub CalcTmngs
{
  my $xCfg_ph   = $_[0];
  my $frqQspi_s = $_[1];

  # loop over all post build configurations
  # -> sorting is not essential but done to improve robustness
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all configured devices
    # -> sorting is not essential but done to improve robustness
    # -> calculate device specific delays
    foreach my $strDev_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{Devs}})))
    {
      my $xDev_ph = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s};

      # calculate leading dealy
      $xDev_ph->{Dly}{Lead}{Calc} = CalcDelay($xDev_ph->{Dly}{Lead}{Des}, $frqQspi_s);

      # calculate trailing dealy
      $xDev_ph->{Dly}{Trail}{Calc} = CalcDelay($xDev_ph->{Dly}{Trail}{Des}, $frqQspi_s);

      # calculate inactive delay
      # -> inactive delay corresponds to IDLEA + IDLEB = 2 * IDLE as IDLEA = IDLEB
      # -> the register values stored in the returning hash can directly be programmed to IPRE and IDLE
      # -> rounding up is used to be on the save side that is a greater delay than the desired delay
      $xDev_ph->{Dly}{Inact}{Calc} = CalcDelay(ceil($xDev_ph->{Dly}{Inact}{Des} / 2), $frqQspi_s);

      # update the calculated resulting inactive delay and deviation to reflect the actual values
      # -> since the calculation is done on half the desired inactive delay the resulting values must be doubled
      $xDev_ph->{Dly}{Inact}{Calc}{DlyRes} *= 2;
      $xDev_ph->{Dly}{Inact}{Calc}{DlyDe}  *= 2;
    }

    # loop over all HW units
    # -> sorting is not essential but done to improve robustness
    # -> find HW unit specific TQ
    # -> calculate device specific baud rates
    foreach my $strHwUnit_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}})))
    {
      my $xDeSumPosMin_s = undef;
      my $xDeSumNegMin_s = undef;
      my $xTQ_s = 1;  # $xTQ_s holds the effective value of TQ and not the actual value of the bit field GLOBALCON.TQ
                      # -> effective value = GLOBALCON.TQ + 1

      do
      {
        my $xDeSumPos_s = 0;
        my $xDeSumNeg_s = 0;
        my @xBestBaudRates_a = ();

        foreach my $xDev_ph (@{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Devs}})
        {
          # calculate best baud rate for current device and current TQ
          my $xBestBaudRate_ph = CalcABCQ($xDev_ph->{BaudRate},
                                          $xTQ_s,
                                          $frqQspi_s,
                                          $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s});

          # sum up baud rate deviations
          # -> separate between negative and positive deviations
          if ($xBestBaudRate_ph->{BaudRateDe} < 0)
          {
            $xDeSumNeg_s += $xBestBaudRate_ph->{BaudRateDe};
          }
          else
          {
            $xDeSumPos_s += $xBestBaudRate_ph->{BaudRateDe};
          }

          # store best baud rate for later reference
          push(@xBestBaudRates_a, $xBestBaudRate_ph);
        }

        # find lowest sum of baud rate deviations
        # -> in case negative deviations are found it is essential to minimize the sum of negative deviations
        #    but also minimize the sum of positive deviations (with lower prio than the negatvie deviations)
        # -> in case no negative deviations are found minimize the sum of positive deviations
        # -> goal is to have no negative deviations if possible
        if (   (!defined($xDeSumPosMin_s))
            || (($xDeSumNegMin_s == 0) && ($xDeSumPos_s <  $xDeSumPosMin_s))
            || (($xDeSumNegMin_s <  0) && ($xDeSumNeg_s >  $xDeSumNegMin_s))
            || (($xDeSumNegMin_s <  0) && ($xDeSumNeg_s == $xDeSumNegMin_s) && ($xDeSumPos_s < $xDeSumPosMin_s)))
        {
          $xDeSumPosMin_s = $xDeSumPos_s;
          $xDeSumNegMin_s = $xDeSumNeg_s;

          # update best baud rate settings in device configuration hash
          foreach my $xDev_ph (@{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Devs}})
          {
            $xDev_ph->{BestBaudRate} = shift(@xBestBaudRates_a);
          }
        }

        $xTQ_s++;
      }
      # loop while the deviations are both not 0 and not all possible TQs are used to find the best baud rate
      while ((($xDeSumNegMin_s != 0) || ($xDeSumPosMin_s != 0)) && ($xTQ_s <= 256));
    }
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Calculate delays
#-----------------------------------------------------------------------------------------------------------------------
sub CalcDelay
{
  my $tiDly_s   = $_[0];
  my $frqQspi_s = $_[1];

  #---------------------------------------------------------------------------------------------------------------------
  # IMPORTANT:
  #-----------
  # The fomulas below are valid for the effective values of the corresponding bit fields! They differ from the value
  # which is actually programmed to the repective bit field. Example for the leading dealy:
  #
  # T_Lead = T_QSPI * BACON.LPRE * BACON.LEAD
  # T_Lead = (BACON.LPRE * BACON.LEAD) / f_QSPI
  #
  # actual values:       -> effective values:
  # LPRE = {0; 1; ... 7} -> prescaler factor = {4^0; 4^1; 4^2; ... 4^7} = {1; 4; 16; 64; 256; 1024; 4096; 16384}
  # LEAD = {0; 1; ... 7} -> main factor = {1; 2; 3; ... 8}
  #
  # same applies to trailing delay
  # inactive delay corresponds to IDLEA + IDLEB = 2 * IDLE as IDLEA = IDLEB
  # -> this is handled by the caller of this sub by calling it with half of the desired delay value
  #---------------------------------------------------------------------------------------------------------------------

  my $xDeMin_s = undef;
  my %xBestDly_h = ();
  my $xPre_s;
  my $xMain_s;
  my $tiCalcDly_s;

  # loop over actual bit field values for the prescaler bit field
  foreach $xPre_s (0 .. 7)
  {
    # loop over actual bit field values for the main scaler bit field
    foreach $xMain_s (0 .. 7)
    {
      # unit transformation:
      #---------------------
      # T_Lead = (BACON.LPRE * BACON.LEAD) / f_QSPI                                     | add units
      # T_Lead [ns] = (BACON.LPRE * BACON.LEAD) / f_QSPI [kHz]                          | convert to common base unit
      # T_Lead * 10^-9 [s] = (BACON.LPRE * BACON.LEAD) / (f_QSPI * 10^3 * (1 / [s]))
      # T_Lead * 10^-9 [s] = (BACON.LPRE * BACON.LEAD) [s] / (f_QSPI * 10^3 )           | reduce by [s], expand by 10^9
      # T_Lead = (BACON.LPRE * BACON.LEAD * 10^9) / (f_QSPI * 10^3)
      # T_Lead = (BACON.LPRE * BACON.LEAD * 10^6) / f_QSPI

      my $xDe_s;

      # calculate delay while transforming the actual bit field values ($xPre_s, $xMain_s) to the effective values
      $tiCalcDly_s = ((4 ** $xPre_s) * ($xMain_s + 1) * 1000 * 1000) / $frqQspi_s;

      # skip if calculated delay is lower than the desired delay
      next if ($tiCalcDly_s < $tiDly_s);

      # calculate deviation
      $xDe_s = $tiCalcDly_s - $tiDly_s;

      # find lowest deviation of delay
      if ((!defined($xDeMin_s)) || ($xDeMin_s > $xDe_s))
      {
        $xDeMin_s = $xDe_s;

        # store the actual values of the bit fields in the best delay hash
        # -> actual values often differ from the effective values, see uC manual for more info
        %xBestDly_h =
        (
          Pre    => $xPre_s,
          Main   => $xMain_s,
          DlyRes => $tiCalcDly_s,
          DlyDe  => $xDe_s,
        );
      }
    }
  }

  # if lowest deviation is not defined at this point there is no delay which is greater than the desired delay
  # -> use maximum delay which was the last loop cycle
  if (!defined($xDeMin_s))
  {
    # store the actual values of the bit fields in the best delay hash
    # -> actual values often differ from the effective values, see uC manual for more info
    %xBestDly_h =
    (
      Pre    => $xPre_s,
      Main   => $xMain_s,
      DlyRes => $tiCalcDly_s,
      DlyDe  => ($tiCalcDly_s - $tiDly_s),
    );
  }

  return(\%xBestDly_h);
}


#-----------------------------------------------------------------------------------------------------------------------
# Calculate best baud rate for a given TQ
#-----------------------------------------------------------------------------------------------------------------------
sub CalcABCQ
{
  my $frqBaudRate_s = $_[0];
  my $xTQ_s         = $_[1];
  my $frqQspi_s     = $_[2];
  my $xHwUnitCfg_ph = $_[3];

  #---------------------------------------------------------------------------------------------------------------------
  # IMPORTANT:
  #-----------
  # The fomulas below are valid for the effective values of the corresponding bit fields! They differ from the value
  # which is actually programmed to the repective bit field.
  # Example: Effective value of 2 for A results in an actually programmed value of 1.
  # Please have a look at the register descriptions in the uC manual for more details.
  #
  # The values stored in %xBestBaudRate_h (returned best baud rate configuration) are the actual values which can
  # be used directly to initialise the corresponding register.
  #---------------------------------------------------------------------------------------------------------------------

  # baud rate calculation
  #-----------------------
  #   _______         _
  # _/       \_______/
  #  |       |   |   |
  #  |   A   | B | C |
  #              ^
  #              sample point
  #
  # B allows shifting of the sample point, with B = 0 the sample point is at the falling clock edge:
  #   _______         _
  # _/       \_______/
  #  |       |       |
  #  |   A   |   C   |
  #          ^
  #          sample point
  #
  # T_BaudRate = T_QSPI * TQ * Q * (A + B + C)
  # (1 / f_BaudRate) = (1 / f_QSPI) * TQ * Q * (A + B + C)
  # Q = f_QSPI / (f_BaudRate * TQ * (A + B + C))

  # prerequisites
  #---------------
  # 50% duty cycle -> A = C, B = 0
  # f_BaudRate and f_QSPI must have the same unit (kHz)
  # the resulting baud rate must not be higher than the desired baud rate
  # HW unit restriction: Q * (A + B + C) >= 4
  # Q = {1; 2; 3; ... 64}

  my $frqDeMin_s = undef;
  my %xBestBaudRate_h;
  my @xABC_a;

  # set possible combinations for A, B and C
  # -> this depends on a present expert sample point configuration
  if ($xHwUnitCfg_ph->{SmplPnt}{Cfgd})
  {
    # expert sample point configuration is present
    # -> use it as the only alternative
    @xABC_a = ({A => $xHwUnitCfg_ph->{SmplPnt}{A},
                B => $xHwUnitCfg_ph->{SmplPnt}{B},
                C => $xHwUnitCfg_ph->{SmplPnt}{C}});
  }
  else
  {
    # expert sample point configuration is not present
    # -> use all possible combinations of A, B and C which result in a 50% duty cycle with sample point at trailing edge
    # -> A = C, B = 0
    @xABC_a = ({A => 1, B => 0, C => 1},
               {A => 2, B => 0, C => 2},
               {A => 3, B => 0, C => 3});
  }

  # loop over all possible combinations for A, B and C
  foreach my $xABC_ph (@xABC_a)
  {
    my $xQ_s;
    my $xABC_s;
    my $frqDe_s;
    my $frqRes_s;

    # calculate sum of A, B and C
    $xABC_s = $xABC_ph->{A} + $xABC_ph->{B} + $xABC_ph->{C};

    # calculate Q
    $xQ_s = $frqQspi_s / ($frqBaudRate_s * $xTQ_s * $xABC_s);

    # round Q towards the higher value to ensure that the resulting baud rate is not higher than the desired baud rate
    # -> higher Q -> higher T_BaudRate -> lower f_BaudRate
    $xQ_s = ceil($xQ_s);

    # check HW unit restriction
    # -> increment Q until the restriction is met
    while (($xQ_s * $xABC_s) < 4)
    {
      $xQ_s++;
    }

    # limit Q to 64 as this is the max Q value
    $xQ_s = 64 if ($xQ_s > 64);

    # calculate resulting baud rate
    $frqRes_s = $frqQspi_s / ($xTQ_s * $xQ_s * $xABC_s);

    # calculate baud rate deviation
    # -> do not use absolute deviation to ensure that the actual baudrate is lower or equal to the desired baud rate
    # -> a positive deviation means that the actual baudrate is lower than the desired baud rate
    $frqDe_s = $frqBaudRate_s - $frqRes_s;

    # find lowest deviation and capture best baud rate along with its settings
    # -> positive deviations are always better than negative deviations
    # -> in case only negative deviations are found the deviation nearest to 0 shall be used
    if (   (!defined($frqDeMin_s))
        || (($frqDeMin_s < 0) && ($frqDe_s > $frqDeMin_s))
        || (($frqDeMin_s > 0) && ($frqDe_s >= 0) && ($frqDe_s < $frqDeMin_s)))
    {
      $frqDeMin_s = $frqDe_s;

      # store the actual values of the bit fields in the best baud rate hash
      # -> actual values often differ from the effective values, see uC manual for more info
      %xBestBaudRate_h =
      (
        TQ          => ($xTQ_s - 1),
        Q           => ($xQ_s - 1),
        A           => ($xABC_ph->{A} - 1),
        B           => $xABC_ph->{B},
        C           => $xABC_ph->{C},
        BaudRateRes => $frqRes_s,
        BaudRateDe  => $frqDe_s,
      );
    }
  }

  return(\%xBestBaudRate_h);
}


#-----------------------------------------------------------------------------------------------------------------------
# Get physical HW unit as string
#-----------------------------------------------------------------------------------------------------------------------
sub GetPhyHwUnitStr
{
  my $strHwUnit_s = $_[0];

  return("QSPI" . Spi_EcucProc::GetPhyHwUnitIdx($strHwUnit_s));
}


#-----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#-----------------------------------------------------------------------------------------------------------------------
{
  1;
}
