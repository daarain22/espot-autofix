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
# Get constant configuration
#-----------------------------------------------------------------------------------------------------------------------
sub GetConCfg
{
  my %xCfg_ch =
  (
    DSPI_0 =>
    {
      Clk => "F_DSPI_CLK1",
    },
    DSPI_1 =>
    {
      Clk => "F_DSPI_CLK1",
    },
    DSPI_2 =>
    {
      Clk => "F_DSPI_CLK1",
    },
    DSPI_3 =>
    {
      Clk => "F_DSPI_CLK1",
    },
    DSPI_4 =>
    {
      Clk => "F_DSPI_CLK0",
    },
    DSPI_5 =>
    {
      Clk => "F_DSPI_CLK0",
    },
    DSPI_6 =>
    {
      Clk => "F_DSPI_CLK0",
    },
    DSPI_12 =>
    {
      Clk => "F_DSPI_CLK1",
    },
  );

  return(\%xCfg_ch);
}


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
        my $strPhyHwUnit_s = GetPhyHwUnitStr($strHwUnit_s);

        my %xDmaChs_h =
        (
          rba_Dma__KEY => {content => "rba_Dma"},
          rba_Dma_Cfg  =>
          {
            rba_Dma_Cfg__KEY => {content => "rba_Dma_Cfg" . $strPbCfgVrnt_s},
            rba_Dma_Ch       =>
            [
              {
                rba_Dma_Ch__KEY  => {content => "Spi_RbHwUnit" . $idxPhyHwUnit_s . "_Tx"},
                rba_Dma_3_TrgSrc => {content => $strPhyHwUnit_s . "_TX"},
              },
              {
                rba_Dma_Ch__KEY  => {content => "Spi_RbHwUnit" . $idxPhyHwUnit_s . "_Rx"},
                rba_Dma_3_TrgSrc => {content => $strPhyHwUnit_s . "_RX"},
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
        if ($strCs_s =~ m/^PORT_([A-Z]+)_(\d+)$/)
        {
          # found emulated CS

          # extract port and pin from match above
          # -> get rid of leading 0 for pin
          my $xPort_s = $1;
          my $xPin_s  = sprintf("%u", $2);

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
                    DioPort__KEY => {content => "Port_" . $xPort_s},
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
                  PortContainer__KEY => {content => "Port_" . $xPort_s},
                  PortPin            =>
                  [
                    {
                      PortPin__KEY               =>  {content => $strSigName_s},
                      PortPinDirection           =>  {content => "PORT_PIN_DIRECTION_OUT"},
                      PortPinDirectionChangeable =>  {content => "false"},
                      PortPinInitialMode         =>  {content => "PORT_PIN_MODE_OUTPUT_DIO"},
                      PortPinLevelValue          =>  {content => $xPortPinLevel_s},
                      PortPinMode                => [{content => "PORT_PIN_MODE_OUTPUT_DIO"},],
                      PortPinRbHwConnector       =>  {content => "PORT_" . $xPort_s . "_" . sprintf("%02u", $xPin_s)},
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

  my %frqHwUnitClk_h;

  #-------------------------------------------------------------------------------------------------------------------
  # get constant configuration
  my $xConCfg_ph = GetConCfg();

  #-------------------------------------------------------------------------------------------------------------------
  # get OS SW interrupt
  {
    my $strErr_s = "";

    # get MCU configuration
    # -> required to get HW unit input clock
    my $ecucOs_ph = conf_process::Pop("Os");

    # loop over all HW units globally configured
    # -> sort by assigned index to get reproducible code
    foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                  keys(%{$xGlbCfg_ph->{HwUnits}})))
    {
      # get physical HW unit number from HW unit name
      my $idxPhyHwUnit_s = Spi_EcucProc::GetPhyHwUnitIdx($strHwUnit_s);

      # build OS ISR task name for the SPI SW interrupt
      my $strOsIsrSwName_s = "OS_Spi_RbHwUnit${idxPhyHwUnit_s}HndlrSw_ISR";

      # initialize OsIsrAddress to an empty sting
      my $strOsIsrAddress_s = "";

      # search for OS ISR task used for SPI SW interrupt
      foreach my $ecucOsIsr_ph (@{$ecucOs_ph->{OsIsr}})
      {
        if ($ecucOsIsr_ph->{OsIsr__KEY}{content} eq $strOsIsrSwName_s)
        {
          # found the SPI SW interrupt
          # -> check if OsIsrAddress is present
          if (exists($ecucOsIsr_ph->{OsIsrAddress}) && exists($ecucOsIsr_ph->{OsIsrAddress}{content}))
          {
            # store the found OsIsrAddress
            $strOsIsrAddress_s = $ecucOsIsr_ph->{OsIsrAddress}{content};
          }

          # no need to continue to search
          last;
        }
      }

      # check if OsIsrAddress is not found for the SPI SW interrupt
      if ($strOsIsrAddress_s eq "")
      {
        $strErr_s .= "  Can not find OsIsrAddress for Spi SW ISR $strOsIsrSwName_s.\n";
      }
      else
      {
        # try to extract the SW interrupt number
        if ($strOsIsrAddress_s =~ m/(\d+)/)
        {
          # store SW interrupt number for the HW unit
          $xGlbCfg_ph->{SwIntrpt}{$strHwUnit_s} = $1;
        }
        else
        {
          $strErr_s .= "  Can not extract SW interrupt number from $strOsIsrAddress_s for $strOsIsrSwName_s.\n";
        }
      }
    }

    # check if errors occured
    if ($strErr_s ne "")
    {
      conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                         $strErr_s . "\n" .
                         "  Please check the OS configuration if the Spi SW ISRs are configured according " .
                           "to the Spi integration manual.");
    }
  }

  #-------------------------------------------------------------------------------------------------------------------
  # get frequency of clock used as protocol clock (e.g. for baud rate generation)
  # -> get it for each HW unit separately as they may be connected to different clocks
  {
    # get MCU configuration
    # -> required to get HW unit input clock
    my $ecucMcu_ph = conf_process::Pop("Mcu");

    # loop over all HW units globally configured
    # -> sort by assigned index to get reproducible code
    foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                  keys(%{$xGlbCfg_ph->{HwUnits}})))
    {
      my $frqClk_s       = undef;
      my $strPhyHwUnit_s = GetPhyHwUnitStr($strHwUnit_s);
      my $strClk_s       = $xConCfg_ph->{$strPhyHwUnit_s}{Clk};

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
                  conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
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
        conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                           "  Could not find configuration of $strClk_s in MCU clock settings config.");
      }

      # convert clock frequency from Hz to kHz
      # -> rounding should not be necessary, but to be on the save side round to the next higher value which
      #    will result in lower actual baud rates
      $frqClk_s = ceil($frqClk_s / 1000);

      # add clock to HW unit dependent clock frequency hash
      $frqHwUnitClk_h{$strPhyHwUnit_s} = $frqClk_s;
    }
  }

  # store HW unit dependent clock frequency hash in global configuration
  $xGlbCfg_ph->{HwUnitClk} = \%frqHwUnitClk_h;

  #---------------------------------------------------------------------------------------------------------------------
  # evaluate expert sample point configuration
  EvalExpSmplPntCfg($xCfg_ph);

  #---------------------------------------------------------------------------------------------------------------------
  # prepare configuration hash for code generation by calculating timings, building HW configuration

  # calculate timings (delays, baud rate)
  # -> the calculated results are added to the configuration hash
  CalcTmngs($xCfg_ph, \%frqHwUnitClk_h);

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

        # extract MTFE value
        # -> example for expected configuration: MTFE = 1
        if ($strExpCfg_s =~ m/^MTFE=(\d)$/)
        {
          my $xMtfe_s = $1;

          # validate if the given value is valid
          if (($xMtfe_s < 0) || ($xMtfe_s > 1))
          {
            # found invalid configuration, give error message
            conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                               "  Value given for expert sample point configuration (SpiRbExpSmplPntCfg) of HW unit"
                               . " $strHwUnit_s in PB variant $ecucPbCfg_s is out of range:\n" .
                               "    MTFE = $xMtfe_s\n" .
                               "  Valid values are:\n" .
                               "    MTFE = [0, 1]\n" .
                               "  Configuration example: MTFE = 1");
          }

          # configured values are valid
          # -> store them in HW unit configuration hash
          $xHwUnitCfg_ph->{SmplPnt}{MTFE} = $xMtfe_s;

          # mark that the sample point configuration is configured
          $xHwUnitCfg_ph->{SmplPnt}{Cfgd} = 1;
        }
        else
        {
          # invalid configuration pattern, give error message
          conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                             "  String given for expert sample point configuration (SpiRbExpSmplPntCfg) of HW unit"
                             . " $strHwUnit_s in PB variant $ecucPbCfg_s does not match the expected pattern:\n" .
                             "    $xHwUnitCfg_ph->{SmplPnt}{ExpCfg}\n" .
                             "  Configuration example: MTFE = 1\n" .
                             "  Valid values are:\n" .
                             "    MTFE = [0, 1]");
        }
      }
      else
      {
        # set default value which disables the modified timing format
        $xHwUnitCfg_ph->{SmplPnt}{MTFE} = 0;

        # mark that the sample point configuration is not configured
        $xHwUnitCfg_ph->{SmplPnt}{Cfgd} = 0;
      }

      #-----------------------------------------------------------------------------------------------------------------
      # validate the restriction
      # -> Modified Timing Format may only be used with leading data shift edge devices (CPHA = 1)

      # check is only necessary if MTFE = 1
      if ($xHwUnitCfg_ph->{SmplPnt}{MTFE} == 1)
      {
        # loop over all devices connected to current HW unit in current post build configuration
        # -> devices are sorted when the list of devices is built
        foreach my $xDev_ph (@{$xHwUnitCfg_ph->{Devs}})
        {
          # check if a trailing data shift edge device is connected (CPHA = 0)
          if ($xDev_ph->{ShiftEdge} eq "TRAILING")
          {
            conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                               "  Modified Timing Format is enabled while a device ($xDev_ph->{Dev}) with trailing"
                               . " data shift edge is connected (CPHA = 0)\n" .
                               "  This is not allowed");
          }
        }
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
      $strCode_s .= "extern void Spi_RbHwUnit${idxPhyHwUnit_s}Hndlr_Isr_Proc(void);\n"
                  . "extern void Spi_RbHwUnit${idxPhyHwUnit_s}Tx_Isr_Proc(void);\n";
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

      # select device config of the 1st job found for this device
      $xDevCfg_pa = $xDevCfgs_pa->[$xDev_ph->{Jobs}[0]{DevCfgIdx}];

      # add device and job used as basis for the configuration
      $strCode_s .= "// -> configuration parameters are based on job $xDev_ph->{Jobs}[0]{Job} "
                  . "of device $xDev_ph->{Dev}\n";

      # generate macros
      $strCode_s .= Spi_EcucProc::GetMacro("SPI_CFG_SHDWN_TRANSMIT_HW_UNIT",
                                           GetPhyHwUnitStr($xDev_ph->{HwUnit}), 60)
                  . Spi_EcucProc::GetMacro("SPI_CFG_SHDWN_TRANSMIT_REG_CTAR",
                                           sprintf("0x%08XuL", $xDevCfg_pa->[0]), 60)
                  . Spi_EcucProc::GetMacro("SPI_CFG_SHDWN_TRANSMIT_REG_PUSHR",
                                           sprintf("0x%08XuL", ($xDevCfg_pa->[1] << 16)), 60);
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
                  . "{\n"
                  . "    // rba_Dma_Id_ten idxRx_en;\n"
                  . "    // rba_Dma_Id_ten idxTx_en;\n"
                  . "    // uint8          nrSwIntrpt_u8;\n";

    # get machine type
    my $xMachineType_s = Spi_EcucProc::GetMachineType();

    # add ST device 3 plus cut1 specific OS core ID element to type info header
    $strCode_s .= "    // uint8          idOsCore_u8;\n" if ($xMachineType_s eq "MCU_RB_ST_UC1_DEV3PLUS_C1");

    $strCode_s .= "\n";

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
                  . "        $xGlbCfg_ph->{SwIntrpt}{$strHwUnit_s}u,\n";

      $strCode_s .= "        OS_CORE_FOR_ISR(OS_Spi_RbHwUnit${idxPhyHwUnit_s}HndlrSw_ISR),\n"
        if ($xMachineType_s eq "MCU_RB_ST_UC1_DEV3PLUS_C1");

      $strCode_s .= "    },\n";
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
                  . "    // rba_Reg_DSPI_tst * adrPhyHwUnit_pst;\n"
                  . "    // uint32             regMcr_u32;\n";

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

          my $regMcs_s = BuildHwUnitCfg($strHwUnit_s, $xPbCfg_ph, $xGlbCfg_ph);

          $strCode_s .= "        // HW unit $strHwUnit_s\n"
                      . "        {\n"
                      . "            &" . GetPhyHwUnitStr($strHwUnit_s) . ",\n"
                      . "            " . sprintf("0x%08XuL,\n" , $regMcs_s)
                      . "        },\n";
        }
        else
        {
          # HW unit is not present
          # -> add stuff values to configuration structure
          # -> the stuff values also indicate that the configuration is invalid

          $strCode_s .= "        // dummy entry for HW unit $strHwUnit_s\n"
                      . "        {\n"
                      . "            NULL_PTR,\n"
                      . "            0uL,\n"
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
                  . "    // uint32          regCtar_u32;\n"
                  . "    // uint16          regPushrCfg_u16;\n";

    # add CS emulation specific configuration if required
    if (exists($xGlbCfg_ph->{EnaCsEmuln}))
    {
      $strCode_s .= "    // uint16          tiTrailDly_u16;\n"
                  . "    // uint16          tiInactDly_u16;\n"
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
        my $idDio_s = $xDevCfg_pa->[4];

        # append a "u" to Dio channel ID if 0 is used for non CS emulation devices
        $idDio_s .= "u" if ($idDio_s eq "0");

        $strCode_s .= "        " . $xDevCfg_pa->[2] . "u,\n"
                    . "        " . $xDevCfg_pa->[3] . "u,\n"
                    . "        " . $idDio_s . ",\n"
                    . "        " . $xDevCfg_pa->[5] . ",\n"
                    . "        " . $xDevCfg_pa->[6] . ",\n"
                    . "        " . $xDevCfg_pa->[7] . ",\n";
      }

      # add transfer type
      $strCode_s .= "        SPI_PRV_TRF_TYP_" . $xDevCfg_pa->[8] . ",\n"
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
                  . "}\n"
                  . "void Spi_RbHwUnit${idxPhyHwUnit_s}Tx_Isr_Proc(void)\n"
                  . "{\n"
                  . "    Spi_PrvHwDpdtPrepTx(SpiConf_SpiHwUnit_${strHwUnit_s});\n"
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
    my $regMcr_s;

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
      conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                         "  Could not find base address of $strPhyHwUnit_s in rba_Reg");
    }

    # SPI in BootCtrl does not use XSPI mode
    # -> clear XSPI bit (bit 3) in MCR value
    $regMcr_s = $xDev_ph->{BootCtrlFwdRegs}{Mcr} & 0xFFFFFFF7;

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
          rba_BootCtrl_ScComCfg01    => {content => $regMcr_s},
          rba_BootCtrl_ScComCfg02    => {content => $xDev_ph->{BootCtrlFwdRegs}{Ctar}},
          rba_BootCtrl_ScComCfg03    => {content => $xDev_ph->{BootCtrlFwdRegs}{PushrCfg}},
        }
      },
      '/RB/RBA/rba_BootCtrl/EcucModuleDefs'
    );
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Build HW unit specific configuration
#
# MCR
# -> MSTR      = 1 (master mode)
# -> CONT_SCKE = 0 (no continous clock)
# -> DCONF     = 0 (SPI mode)
# -> FRZ       = 0 (do not stop if debug mode is entered)
# -> MTFE      = [0, 1] (modified timing format depends on SpiRbExpSmplPntCfg)
# -> PCSSE     = 0 (no PCS strobe)
# -> ROOE      = 0 (in case FIFO is full incoming data is ignored)
# -> PCSISx    = peripheral CS inactive state (depends on SpiCsPolarity)
# -> DOZE      = 0 (no doze mode)
# -> MDIS      = 0 (enable DPSI clocks)
# -> DIS_TXF   = 0 (enable TX FIFO)
# -> DIS_RXF   = 0 (enable RX FIFO)
# -> CLR_TXF   = 1 (flush the TX FIFO)
# -> CLR_RXF   = 1 (flush the RX FIFO)
# -> SMPL_PT   = 0 (sample at the driving SCK edge)
# -> XSPI      = 1 (use XSPI mode for full 32bit support)
# -> FCPCS     = 0 (normal PCS mode)
# -> PES       = 0 (SPI transmission continues on parity error (parity not used))
# -> HALT      = 1 (transfers are stopped -> must be changed to 0 to start a transfer)
#-----------------------------------------------------------------------------------------------------------------------
sub BuildHwUnitCfg
{
  my $strHwUnit_s = $_[0];
  my $xPbCfg_ph   = $_[1];
  my $xGlbCfg_ph  = $_[2];

  my $regMcr_s;
  my $xPcsis_s = 0;
  my $idxPhyHwUnit_s;

  # constant translation hash for bit field MCR.PCSIS
  # -> ATTENTION: the bit value is inverted as the bit field value will be inverted again below
  # -> this is necessary to be get an init value 1 for unused chip selects
  my %xCsPol2InactvPol_ch = (LOW => 0, HIGH => 1);

  # get reference to configuration of the current HW unit
  my $xHwUnit_ph = $xPbCfg_ph->{HwUnits}{$strHwUnit_s};

  # get modified timing format enable setting
  my $xMtfe_s = $xHwUnit_ph->{SmplPnt}{MTFE};

  # ToDo Also consider CS of connected but unused devices

  # loop over all devices connected to current HW unit in current post build configuration
  # -> devices were sorted when the list of devices was built
  foreach my $xDev_ph (@{$xHwUnit_ph->{Devs}})
  {
    # build PCSIS
    # -> hash key NrCs does not exist for dummy CS and CS emulation
    if (exists($xDev_ph->{NrCs}))
    {
      # set CS inactive polarity
      $xPcsis_s |= ($xCsPol2InactvPol_ch{$xDev_ph->{CsPol}} << $xDev_ph->{NrCs});
    }
  }

  # invert PCSIS bit field to get the correct value
  # -> this inversion allows to have an init value of 1 for unused chip selects
  $xPcsis_s = (~$xPcsis_s) & 0xFF;

  # build MCR
  $regMcr_s = (1         << 31)  # MSTR      (master mode)
            | (0         << 30)  # CONT_SCKE (no continous clock)
            | (0         << 28)  # DCONF     (SPI mode)
            | (0         << 27)  # FRZ       (do not stop if debug mode is entered)
            | ($xMtfe_s  << 26)  # MTFE      (modified timing format depends on SpiRbExpSmplPntCfg)
            | (0         << 25)  # PCSSE     (no PCS strobe)
            | (0         << 24)  # ROOE      (in case FIFO is full incoming data is ignored)
            | ($xPcsis_s << 16)  # PCSISx
            | (0         << 15)  # DOZE      (no doze mode)
            | (0         << 14)  # MDIS      (enable DPSI clocks)
            | (0         << 13)  # DIS_TXF   (enable TX FIFO)
            | (0         << 12)  # DIS_RXF   (enable RX FIFO)
            | (1         << 11)  # CLR_TXF   (flush the TX FIFO)
            | (1         << 10)  # CLR_RXF   (flush the RX FIFO)
            | (0         <<  8)  # SMPL_PT   (sample at the driving SCK edge)
            | (1         <<  3)  # XSPI      (use XSPI mode for full 32bit support)
            | (0         <<  2)  # FCPCS     (normal PCS mode)
            | (0         <<  1)  # PES       (SPI transmission continues on parity error (parity not used))
            | (1         <<  0); # HALT      (transfers are stopped -> must be changed to 0 to start a transfer)

  # also store the register values to be available for BootCtrlFwd if applicable
  # -> also ensure that the same configuration applies to all PB variants
  # -> do not compare bit field PCSIS of MCR as it may differ between the PB variants (because of other SPI devices)
  #    -> the first PCSIS value is fine as the BootCtrlFwd device is considered in any case
  if ((exists($xGlbCfg_ph->{BootCtrlFwd})) && ($xGlbCfg_ph->{BootCtrlFwd}{HwUnit} eq $strHwUnit_s))
  {
    my $xDev_ph = $xGlbCfg_ph->{BootCtrlFwd};

    if (!exists($xDev_ph->{BootCtrlFwdRegs}{Mcr}))
    {
      $xDev_ph->{BootCtrlFwdRegs}{Mcr} = $regMcr_s;
    }
    else
    {
      # for comparision set all PCSIS bits on both sides to ignore differences in this bit field
      if (($xDev_ph->{BootCtrlFwdRegs}{Mcr} | (0xFF << 16)) != ($regMcr_s | (0xFF << 16)))
      {
        conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                           "  Inconsistent HW unit configuration found for device $xDev_ph->{Dev} " .
                             "with forward request to BootCtrl:\n" .
                           sprintf("  MCR = 0x%08X != 0x%08X", $xDev_ph->{BootCtrlFwdRegs}{Mcr}, $regMcr_s));
      }
    }
  }

  # return HW unit config
  return($regMcr_s);
}


#-----------------------------------------------------------------------------------------------------------------------
# Build device (job) specific configuration
#
# CTAR
# -> DBR = 0 (no double baud rate)
# -> FMSZ = frame size - 1 (SpiDataWidth)
# -> CPOL = clock polarity (depends on SpiShiftClockIdleLevel)
# -> CPHA = clock phase (depends on SpiDataShiftEdge)
# -> LSBFE = LSB first enable (depends on SpiTransferStart)
# -> PCSSCK = CS to SCK delay prescaler (depends on leading delay)
# -> PASC = after SCK delay prescaler (depends on trailing delay)
# -> PDT = after transfer delay prescaler (depends on inactive delay)
# -> PBR = baud rate prescaler (depends on baud rate)
# -> CSSCK = CS to SCK delay (depends on leading delay)
# -> ASC = after SCK delay (depends on trailing delay)
# -> DT = after transfer delay (depends on inactive delay)
# -> BR = baud rate (depends on baud rate)
#
# PUSHR
# -> CONT = continuous CS enable (depends on SpiRbJobTrsmMod)
# -> CTAS = 0 (only CTAS0 is used and re-programmed before each transfer)
# -> EOQ = set if it is the last word of transfer
# -> CTCNT = 0 (clear transfer counter, not used)
# -> PE = 0 (no parity bit included/checked)
# -> PP = 0 (parity polarity, not used)
# -> PCSx = peripheral CS (depends on SpiCsIdentifier)
# -> TXDATA = tranmit data (16bit, set during transfer)
#-----------------------------------------------------------------------------------------------------------------------
sub BuildDevCfg
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  my %xCpol_ch  = (LOW      => 0, HIGH       => 1); # constant translation hash for bit field CTAR.CPOL
  my %xCpha_ch  = (TRAILING => 0, LEADING    => 1); # constant translation hash for bit field CTAR.CPHA
  my %xLsbfe_ch = (MSB      => 0, LSB        => 1); # constant translation hash for bit field CTAR.LSBFE
  my %xCont_ch  = (SINGLE   => 0, CONTINUOUS => 1); # constant translation hash for bit field PUSHR.CONT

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
      my $regCtar_s;
      my $regPushr_s;
      my $stCsEmuln_s;
      my $idDio_s;
      my $xDioSelLvl_s;
      my $xDioDeSelLvl_s;
      my $tiTrailDly_s;
      my $tiInactDly_s;
      my $xPcs_s;
      my $xFmsz_s;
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
        # found a native CS

        # set the bit corresponding to the CS in the PCS bit field
        $xPcs_s = (1 << $1);

        # store the CS number back into the device configuration hash for generation of MCR.PCSIS bit field
        $xDev_ph->{NrCs} = $1;

        # set CS emulation info to default values which disables the CS emulation
        $stCsEmuln_s    = "FALSE";
        $idDio_s        = 0;
        $xDioSelLvl_s   = "STD_LOW";
        $xDioDeSelLvl_s = "STD_LOW";
        $tiTrailDly_s   = 0;
        $tiInactDly_s   = 0;
      }
      elsif ($strCs_s eq "DUMMY")
      {
        # found dummy CS

        # select no CS for dummy CS
        $xPcs_s = 0;

        # set CS emulation info to default values which disables the CS emulation
        $stCsEmuln_s    = "FALSE";
        $idDio_s        = 0;
        $xDioSelLvl_s   = "STD_LOW";
        $xDioDeSelLvl_s = "STD_LOW";
        $tiTrailDly_s   = 0;
        $tiInactDly_s   = 0;
      }
      elsif ($strCs_s =~ m/^PORT_[A-Z]+_\d+$/)
      {
        # found CS emulation

        # select no native CS for emulated CS
        $xPcs_s = 0;

        # set CS emulation info according to configuration
        $stCsEmuln_s  = "TRUE";
        $idDio_s      = Spi_EcucProc::GetDioCsEmuln($strCs_s, "MacroName");
        $tiTrailDly_s = $xDev_ph->{Dly}{Trail}{Des};
        $tiInactDly_s = $xDev_ph->{Dly}{Inact}{Des};

        # ToDo Add limitation for trail/inact delay because for CS emulation the SW waits actively for these delays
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
        conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                           "  Found invalid CS configuration $strCs_s for device $xDev_ph->{Dev} connected to " .
                             "HW unit $xDev_ph->{HwUnit} in post build variant $ecucPbCfg_s.");
      }

      # check data width
      # -> supported data widths are 4 to 32
      if (($xCh_ph->{DataWidth} < 4) || ($xCh_ph->{DataWidth} > 32))
      {
        conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                           "  Found unsupported data width $xCh_ph->{DataWidth}\n" .
                           "  Supported data widths are 4 to 32.");
      }

      # get transfer type
      $xTrfTyp_s = Spi_EcucProc::GetTrfTyp($xCh_ph, $xGlbCfg_ph);

      # determine bit field CTAR[FMSZ] and 32bit status
      if ($xCh_ph->{DataWidth} <= 16)
      {
        # calculate bit field CTAR[FMSZ], do not enable 32bit mode
        # -> CTAR[FMSZ] = data width - 1
        $xFmsz_s = $xCh_ph->{DataWidth} - 1;
      }
      else
      {
        # calculate bit field CTAR[FMSZ], enable 32bit mode
        # -> resulting data width is (concatenation of CTARE[FMSZE] and CTAR[FMSZ]) + 1
        # -> since data widht is > 16 in this branch, CTARE[FMSZE] is always set (in SW by enabled 32bit mode)
        # -> CTAR[FMSZ] contains the remaining bits after substraction of 16 (by CTARE[FMSZE]) and 1 (because of + 1)
        $xFmsz_s = ($xCh_ph->{DataWidth} - 16) - 1;

        # enable 32bit mode (add DW32 suffix to transfer type)
        $xTrfTyp_s .= "_DW32";
      }

      # build register value for CTAR
      $regCtar_s = 0
        | ($xDev_ph->{BestBaudRate}{DBR}      << 31)  # DBR = 0 (no double baud rate)
        | ($xFmsz_s                           << 27)  # FMSZ = data width - 1 (SpiDataWidth) (spec. handling for 32bit)
        | ($xCpol_ch{$xDev_ph->{ClkIdl}}      << 26)  # CPOL = clock polarity (depends on SpiShiftClockIdleLevel)
        | ($xCpha_ch{$xDev_ph->{ShiftEdge}}   << 25)  # CPHA = clock phase (depends on SpiDataShiftEdge)
        | ($xLsbfe_ch{$xCh_ph->{ShiftDir}}    << 24)  # LSBFE = LSB first enable (depends on SpiTransferStart)
        | ($xDev_ph->{Dly}{Lead}{Calc}{Pre}   << 22)  # PCSSCK = CS to SCK delay prescaler (depends on leading delay)
        | ($xDev_ph->{Dly}{Trail}{Calc}{Pre}  << 20)  # PASC = after SCK delay prescaler (depends on trailing delay)
        | ($xDev_ph->{Dly}{Inact}{Calc}{Pre}  << 18)  # PDT = after transfer delay prescaler (depends on inact. delay)
        | ($xDev_ph->{BestBaudRate}{PBR}      << 16)  # PBR = baud rate prescaler (depends on baud rate)
        | ($xDev_ph->{Dly}{Lead}{Calc}{Main}  << 12)  # CSSCK = CS to SCK delay (depends on leading delay)
        | ($xDev_ph->{Dly}{Trail}{Calc}{Main} <<  8)  # ASC = after SCK delay (depends on trailing delay)
        | ($xDev_ph->{Dly}{Inact}{Calc}{Main} <<  4)  # DT = after transfer delay (depends on inactive delay)
        | ($xDev_ph->{BestBaudRate}{BR}       <<  0); # BR = baud rate (depends on baud rate)

      # build register value for PUSHR
      $regPushr_s = 0
        | ($xCont_ch{$xJob_ph->{TrsmMod}} << 31)  # CONT = continuous CS enable (depends on SpiRbJobTrsmMod)
        | (0                              << 28)  # CTAS = 0 (only CTAS0 is used and re-programmed before each transfer)
        | (0                              << 27)  # EOQ = set during runtime if it is the last word of transfer
        | (0                              << 26)  # CTCNT = 0 (clear transfer counter, not used)
        | (0                              << 25)  # PE = 0 (no parity bit included/checked)
        | (0                              << 24)  # PP = 0 (parity polarity, not used)
        | ($xPcs_s                        << 16)  # PCSx = peripheral CS (depends on SpiCsIdentifier)
        | (0                              <<  0); # TXDATA = tranmit data (16bit, set during transfer)

      # as only the upper 16 bit have a constant value get rid of the lower 16 bit
      # -> done in a separate step to have the correct bit positions above
      $regPushr_s = ($regPushr_s >> 16);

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
        if (!exists($xDev_ph->{BootCtrlFwdRegs}{Ctar}))
        {
          $xDev_ph->{BootCtrlFwdRegs}{Ctar}     = $regCtar_s;
          $xDev_ph->{BootCtrlFwdRegs}{PushrCfg} = $regPushr_s;
        }
        else
        {
          if (   ($xDev_ph->{BootCtrlFwdRegs}{Ctar}     != $regCtar_s)
              || ($xDev_ph->{BootCtrlFwdRegs}{PushrCfg} != $regPushr_s))
          {
            conf_process::Exit("ERROR in configuration script of Spi (JDP part):\n" .
                               "  Inconsistent device configuration found for device $xDev_ph->{Dev} " .
                                 "with forward request to BootCtrl:\n" .
                               sprintf("  CTAR         = 0x%08X != 0x%08X\n", $xDev_ph->{BootCtrlFwdRegs}{Ctar},
                                                                              $regCtar_s) .
                               sprintf("  PUSHR config = 0x%08X != 0x%08X",   $xDev_ph->{BootCtrlFwdRegs}{PushrCfg},
                                                                              $regPushr_s));
          }
        }
      }

      # check if desired device config (CTAR, PUSHR, ...) already exists
      # -> add device config if not yet present
      # -> return index to device config
      # -> use the 1st return parameter which is the "normal" index
      $xJob_ph->{DevCfgIdx} = (Spi_EcucProc::GetMatchingIdx(\@xDevCfgs_a, [$regCtar_s,
                                                                           $regPushr_s,
                                                                           $tiTrailDly_s,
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
#-----------------------------------------------------------------------------------------------------------------------
sub CalcTmngs
{
  my $xCfg_ph         = $_[0];
  my $frqHwUnitClk_ph = $_[1];

  # loop over all post build configurations
  # -> sorting is not essential but done to improve robustness
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all configured devices
    # -> sorting is not essential but done to improve robustness
    # -> calculate device specific delays and baud rate
    foreach my $strDev_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{Devs}})))
    {
      my $xDev_ph        = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s};
      my $strPhyHwUnit_s = GetPhyHwUnitStr($xDev_ph->{HwUnit});
      my $frqDspi_s      = $frqHwUnitClk_ph->{$strPhyHwUnit_s};

      # calculate best baud rate
      $xDev_ph->{BestBaudRate} = CalcBaudRate($xDev_ph->{BaudRate}, $frqDspi_s);

      # calculate leading dealy
      $xDev_ph->{Dly}{Lead}{Calc} = CalcDelay($xDev_ph->{Dly}{Lead}{Des}, $frqDspi_s);

      # calculate trailing dealy
      # -> for JDP (DSPI) the trailing delay starts after the final clock edge which is in the middle of the clock cycle
      # -> for IFX (QSPI) the trailing delay starts after the final clock cycle
      # -> to be consistent to IFX add 1/2 clock cycle (T_Baud / 2) to the desired trailing delay
      # -> store the 1/2 clock cycle in the device configuration hash for report purposes
      $xDev_ph->{Dly}{Trail}{Clk}  = ceil(1000000/($xDev_ph->{BestBaudRate}{BaudRateRes} * 2));
      $xDev_ph->{Dly}{Trail}{Des} += $xDev_ph->{Dly}{Trail}{Clk};
      $xDev_ph->{Dly}{Trail}{Calc} = CalcDelay($xDev_ph->{Dly}{Trail}{Des}, $frqDspi_s);

      # calculate inactive delay
      $xDev_ph->{Dly}{Inact}{Calc} = CalcDelay($xDev_ph->{Dly}{Inact}{Des}, $frqDspi_s);
    }
  }
}


#-----------------------------------------------------------------------------------------------------------------------
# Calculate delays
#-----------------------------------------------------------------------------------------------------------------------
sub CalcDelay
{
  my $tiDly_s   = $_[0];
  my $frqDspi_s = $_[1];

  #---------------------------------------------------------------------------------------------------------------------
  # IMPORTANT:
  #-----------
  # The fomulas below are valid for the effective values of the corresponding bit fields! They differ from the value
  # which is actually programmed to the repective bit field. Example for CS to SCK delay which is the leading dealy:
  #
  # T_CSSCK = T_Lead = (1 / f_DSPI) * CTAR.PCSSCK * CTAR.CSSCK
  # T_CSSCK = T_Lead = (CTAR.PCSSCK * CTAR.CSSCK) / f_DSPI
  #
  # actual values:          -> effective values:
  # PCSSCK = {0; 1; 2; 3}   -> prescaler factor = (PCSSCK * 2) + 1 = {1; 3; 5; 7}
  # CSSCK  = {0; 1; ... 15} -> main factor = {2^(0 + 1); 2^(1 + 1); 2^(2 + 1); ... 2^(15 + 1)} = {2; 4; 8; ... 65536}
  #
  # same applies to trailing and inactive delay
  #---------------------------------------------------------------------------------------------------------------------

  my $xDeMin_s = undef;
  my %xBestDly_h = ();
  my $xPre_s;
  my $xMain_s;
  my $tiCalcDly_s;

  # loop over actual bit field values for the prescaler bit field
  foreach $xPre_s (0 .. 3)
  {
    # loop over actual bit field values for the main scaler bit field
    foreach $xMain_s (0 .. 15)
    {
      # unit transformation:
      #---------------------
      # T_Lead = (CTAR.PCSSCK * CTAR.CSSCK) / f_DSPI                                     | add units
      # T_Lead [ns] = (CTAR.PCSSCK * CTAR.CSSCK) / f_DSPI [kHz]                          | convert to common base unit
      # T_Lead * 10^-9 [s] = (CTAR.PCSSCK * CTAR.CSSCK) / (f_DSPI * 10^3 * (1 / [s]))
      # T_Lead * 10^-9 [s] = (CTAR.PCSSCK * CTAR.CSSCK) [s] / (f_DSPI * 10^3 )           | reduce by [s], expand by 10^9
      # T_Lead = (CTAR.PCSSCK * CTAR.CSSCK * 10^9) / (f_DSPI * 10^3)
      # T_Lead = (CTAR.PCSSCK * CTAR.CSSCK * 10^6) / f_DSPI

      my $xDe_s;

      # calculate delay while transforming the actual bit field values ($xPre_s, $xMain_s) to the effective values
      $tiCalcDly_s = ((($xPre_s * 2) + 1) * (2 ** ($xMain_s + 1)) * 1000 * 1000) / $frqDspi_s;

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
# Calculate best baud rate
#-----------------------------------------------------------------------------------------------------------------------
sub CalcBaudRate
{
  my $frqBaudRate_s = $_[0];
  my $frqDspi_s     = $_[1];

  #---------------------------------------------------------------------------------------------------------------------
  # IMPORTANT:
  #-----------
  # The fomulas below are valid for the effective values of the corresponding bit fields! They differ from the value
  # which is actually programmed to the repective bit field.
  #
  # f_BR = (f_DSPI / CTAR.PBR) * ((1 + CTAR.DBR) / BR)
  #
  # actual values:       -> effective values:
  # PBR = {0; 1; 2; 3}   -> prescaler factor = {2; 3; 5; 7}
  # BR  = {0; 1; ... 15} -> main factor = {2; 4; 6; 8; 16; 32; 64; ... 32768}
  #
  # The values stored in %xBestBaudRate_h (returned best baud rate configuration) are the actual values which can
  # be used directly to initialise the corresponding register.
  #---------------------------------------------------------------------------------------------------------------------

  my $frqDeMin_s = undef;
  my %xBestBaudRate_h = ();

  # look-up table for PBR value (its not linear therefore a simple formula does not work)
  my %xPbr_ch =
  (
    0 => 2,
    1 => 3,
    2 => 5,
    3 => 7
  );

  # look-up table for BR value (its not linear therefore a simple formula does not work)
  my %xBr_ch =
  (
     0 => 2,
     1 => 4,
     2 => 6,
     3 => 8,
     4 => 16,
     5 => 32,
     6 => 64,
     7 => 128,
     8 => 256,
     9 => 512,
    10 => 1024,
    11 => 2048,
    12 => 4096,
    13 => 8192,
    14 => 16384,
    15 => 32768
  );

  # fix DBR (double baud rate) to 0 (no double baud rate supported yet)
  my $xDbr_s = 0;

  # loop over actual bit field values for the prescaler bit field
  # -> start with the highest value first to start with the lowest possible baud rate
  foreach my $xPbr_s (sort({$b <=> $a} keys(%xPbr_ch)))
  {
    # loop over actual bit field values for the main scaler bit field
    # -> start with the highest value first to start with the lowest possible baud rate
    foreach my $xBr_s (sort({$b <=> $a} keys(%xBr_ch)))
    {
      my $frqDe_s;
      my $frqRes_s;

      # calculate resulting baud rate
      # -> f_BR = (f_DSPI / CTAR.PBR) * ((1 + CTAR.DBR) / BR)
      #         = (f_DSPI * (1 + CTAR.DBR)) / (CTAR.PDR * BR)
      $frqRes_s = ($frqDspi_s * (1 + $xDbr_s)) / ($xPbr_ch{$xPbr_s} * $xBr_ch{$xBr_s});

      # calculate baud rate deviation
      # -> do not use absolute deviation to ensure that the actual baudrate is lower or equal to the desired baud rate
      # -> a positive deviation means that the actual baudrate is lower than the desired baud rate
      $frqDe_s = $frqBaudRate_s - $frqRes_s;

      # find lowest deviation and capture best baud rate along with its settings
      # -> the deviation shall be positive or zero to ensure that the actual baudrate is not higher
      #    than the desired baud rate
      # -> only in case of very very low desired baud rates a negative deviation is allowed
      #    -> in that case the lowest possible baud rate is choosen as this is the first baud rate calculated
      if ((!defined($frqDeMin_s)) || (($frqDeMin_s > $frqDe_s) && ($frqDe_s >= 0)))
      {
        $frqDeMin_s = $frqDe_s;

        # store the actual values of the bit fields in the best baud rate hash
        # -> actual values often differ from the effective values, see uC manual for more info
        %xBestBaudRate_h =
        (
          DBR         => $xDbr_s,
          PBR         => $xPbr_s,
          BR          => $xBr_s,
          BaudRateRes => $frqRes_s,
          BaudRateDe  => $frqDe_s,
        );
      }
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

  return("DSPI_" . Spi_EcucProc::GetPhyHwUnitIdx($strHwUnit_s));
}


#-----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#-----------------------------------------------------------------------------------------------------------------------
{
  1;
}
