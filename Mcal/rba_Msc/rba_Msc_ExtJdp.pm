#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************

package rba_Msc_Ext;  # the package name differs from the file name intentionally
                      # -> in all HW dependent Perl modules the same package name is used
                      # -> therefore in the HW independent code the same function call can be used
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
  # copy possible parameters to local array
  my @xHashKeys_a = @_;

  # in case of a new controller this configuration hash must be checked
  my %xCfg_ch =
  (
    MSC0 =>
    {
      DSPI      => "DSPI_4",          # downstream communication module
      LIN       => "LINFLEXD_14",     # upstream communication module
      DmaTrgSrc => "LINFlexD_14_RX",  # DMA trigger source
    },
    MSC1 =>
    {
      DSPI      => "DSPI_5",          # downstream communication module
      LIN       => "LINFLEXD_15",     # upstream communication module
      DmaTrgSrc => "LINFlexD_15_RX",  # DMA trigger source
    },
    MSC2 =>
    {
      DSPI      => "DSPI_6",          # downstream communication module
      LIN       => "LINFLEXD_16",     # upstream communication module
      DmaTrgSrc => "LINFlexD_16_RX",  # DMA trigger source
    },
    ChipSel =>                        # Chip Enable Selection for command and data frames
    {
      CS0  => 1,                      # CS0 line is selected
      CS1  => 2,                      # CS1 line is selected
      CS2  => 4,                      # CS2 line is selected
      CS3  => 8,                      # CS3 line is selected
      CS4  => 16,                     # CS4 line is selected
      CS5  => 32,                     # CS5 line is selected
      CS6  => 64,                     # CS6 line is selected
      CS7  => 128,                    # CS7 line is selected
    },
  );

  # initialize return value to reference to config hash
  # -> this will be returned in case no parameters are given
  my $xRetVal_s = \%xCfg_ch;

  # resolve hash keys possibly given as parameter
  foreach my $xHashKey_s (@xHashKeys_a)
  {
    if (exists($xRetVal_s->{$xHashKey_s}))
    {
      $xRetVal_s = $xRetVal_s->{$xHashKey_s};
    }
    else
    {
      conf_process::Exit("ERROR in configuration script of rba_Msc_ExtJdp:\n" .
                         "\n" .
                         "  Could not find constant configuration item $xHashKey_s, please contact MCAL support.");
    }
  }

  return($xRetVal_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get register description including bit field positions and lengths
#-----------------------------------------------------------------------------------------------------------------------
sub GetRegDescr
{
  my %xRegDescr_ch =
  (
    CTAR =>
    {
      LSBFE => {POS => 24, LEN => 1},
      CPHA  => {POS => 25, LEN => 1},
      CPOL  => {POS => 26, LEN => 1},
      BR    => {POS =>  0, LEN => 4},
      PBR   => {POS => 16, LEN => 2},
      DBR   => {POS => 31, LEN => 1},
    },
  );

  return(\%xRegDescr_ch);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get clock
# -> the desired clock is specified by the parameter of the sub (DSPI or LIN)
# -> DSPI: for MSC downstream the used modules are DSPI_4, DSPI_5 and DSPI_6 connected to clock f_DSPI_CLK0
# -> LIN:  for MSC upstream the used modules are LINFLEXD_14, LINFLEXD_15 and LINFLEXD_16 connected to clock f_LIN_CLK
#-----------------------------------------------------------------------------------------------------------------------
sub GetClk
{
  my $xClkSel_s = $_[0];

  my $strClk_s;
  my $ecucMcu_ph;
  my $frqClk_s = undef;

  # look up hash to determine desired clock
  my %xClkSelLookUp_ch =
  (
    DSPI => "F_DSPI_CLK0",
    LIN  => "F_LIN_CLK",
  );

  # get desired clock string
  $strClk_s = $xClkSelLookUp_ch{$xClkSel_s};

  # get MCU hash
  $ecucMcu_ph = conf_process::Pop("Mcu");

  # get clock from MCU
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
              conf_process::Exit("ERROR in configuration script of rba_Msc_ExtJdp:\n" .
                                 "\n" .
                                 "  Found differing configurations of $strClk_s in MCU clock configuration.\n" .
                                 "  MSC currently only supports one $strClk_s setting accross all PB variants.");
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
    conf_process::Exit("ERROR in configuration script of rba_Msc_ExtJdp:\n" .
                       "\n" .
                       "  Could not find configuration of $strClk_s in MCU clock configuration.");
  }

  # convert clock from Hz to kHz
  # -> rounding should not be necessary, but to be on the save side round to the next higher value which
  #    will result in lower actual baud rates
  $frqClk_s = ceil($frqClk_s / 1000);

  return($frqClk_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# HW dependet forward
#-----------------------------------------------------------------------------------------------------------------------
sub FwdHwDpdt
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  #---------------------------------------------------------------------------------------------------------------------
  # forward DMA requests, but only if asynchronous mode is enabled
  # -> DMA is only used in asynchronous mode
  if ($xGlbCfg_ph->{EnaAsyncMode})
  {
    # loop over all post build configurations
    # -> to be on the safe side sort by post build name to get reproducible forward requests
    # -> this is most likely superfluous as the receiver of this forward must take care of reproducible code
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      my $strPbCfgVrnt_s = rba_Msc_EcucProc::GetPbCfgVrnt("rba_Msc_ConfigSet", $ecucPbCfg_s);
      my $xPbCfg_ph      = $xCfg_ph->{$ecucPbCfg_s};

      # loop over all configured HW units
      # -> to be on the safe side sort by post build name to get reproducible forward requests
      # -> this is most likely superfluous as the receiver of this forward must take care of reproducible code
      foreach my $strHwUnit_s (sort(keys(%{$xPbCfg_ph->{HwUnits}})))
      {
        # get physical HW unit number from HW unit name
        my $idxPhyHwUnit_s = rba_Msc_EcucProc::GetNrHwUnit($strHwUnit_s);

        my %xDmaChs_h =
        (
          rba_Dma__KEY  => {content => "rba_Dma"},
          rba_Dma_Cfg => {
            rba_Dma_Cfg__KEY => {content => "rba_Dma_Cfg" . $strPbCfgVrnt_s},
            FileRef          => "rba_Msc",
            rba_Dma_Ch =>
            [
              {
                rba_Dma_Ch__KEY  => {content => "rba_Msc_HwUnit" . $idxPhyHwUnit_s . "_Us"},
                rba_Dma_3_TrgSrc => {content => GetConCfg($strHwUnit_s, "DmaTrgSrc")},
              },
            ],
          },
        );

        conf_process::Push(
          "rba_Msc",
          ["rba_Dma"],
          \%xDmaChs_h,
          '/RB/RBA/rba_Dma/EcucModuleDefs'
        );
      }
    }
  }

  #---------------------------------------------------------------------------------------------------------------------
  # forward for BootCtrl
  # -> in case a system chip (e.g. CJ721) is present BootCtrl needs to communicate with this chip
  # -> this is done by the BootCtrl component rba_ScCom (system chip communication)
  # -> all necessary register configuration is derived from the rba_Msc configuration and forwarded to BootCtrl
  if (exists($xGlbCfg_ph->{BootCtrlFwd}))
  {
    my $xDev_ph         = $xGlbCfg_ph->{BootCtrlFwd};
    my $adrDspiHwUnit_s = undef;
    my $adrUartHwUnit_s = undef;

    my $strDspiHwUnit_s;
    my $strUartHwUnit_s;
    my $ecucReg_ph;
    my $regCtarNoFmsz_s;

    # get base address of HW unit from rba_Reg

    # get used HW units
    $strDspiHwUnit_s = GetConCfg($xDev_ph->{HwUnit}, "DSPI");
    $strUartHwUnit_s = GetConCfg($xDev_ph->{HwUnit}, "LIN");

    # get rba_Reg tree from BDOM
    $ecucReg_ph = conf_process::Pop("rba_Reg");

    # search for the DSPI HW unit in the rba_Reg tree
    foreach my $xRegModule_ph (@{$ecucReg_ph->{rba_Reg_Module}})
    {
      if ($xRegModule_ph->{rba_Reg_Module__KEY}{content} eq $strDspiHwUnit_s)
      {
        # found the suitable HW unit
        # -> get base address
        $adrDspiHwUnit_s = hex($xRegModule_ph->{rba_Reg_Module_BaseAddr}{content});

        # stop searching
        last;
      }
    }

    # break if base address has not been found
    if (!defined($adrDspiHwUnit_s))
    {
      conf_process::Exit("ERROR in configuration script of rba_Msc_ExtJdp:\n" .
                         "  Could not find base address for $strDspiHwUnit_s in rba_Reg.");
    }

    # search for the LINFlexD HW unit in the rba_Reg tree
    foreach my $xRegModule_ph (@{$ecucReg_ph->{rba_Reg_Module}})
    {
      if ($xRegModule_ph->{rba_Reg_Module__KEY}{content} eq $strUartHwUnit_s)
      {
        # found the suitable HW unit
        # -> get base address
        $adrUartHwUnit_s = hex($xRegModule_ph->{rba_Reg_Module_BaseAddr}{content});

        # stop searching
        last;
      }
    }

    # break if base address has not been found
    if (!defined($adrUartHwUnit_s))
    {
      conf_process::Exit("ERROR in configuration script of rba_Msc_ExtJdp:\n" .
                         "  Could not find base address for $strUartHwUnit_s in rba_Reg.");
    }

    # build CTAR register value for command frames without CS
    $regCtarNoFmsz_s = rba_Msc_EcucProc::GetRegVal("CTAR", GetRegDescr(), $xDev_ph->{HwUnitCfg}{Regs}{CTARxCmn});

    # forward configuration to BootCtrl
    conf_process::Push(
      "rba_Msc",
      ["rba_BootCtrl"],
      {
        rba_BootCtrl__KEY => {content => "rba_BootCtrl"},
        rba_BootCtrl_ScComCfg =>
        {
          rba_BootCtrl_ScComCfg__KEY => {content => "rba_BootCtrl_ScComCfg"},
          rba_BootCtrl_ScComDevice   => {content => $xDev_ph->{Dev}},
          rba_BootCtrl_ScComBaseAdr1 => {content => $adrDspiHwUnit_s},
          rba_BootCtrl_ScComBaseAdr2 => {content => $adrUartHwUnit_s},
          rba_BootCtrl_ScComCfg01    => {content => $regCtarNoFmsz_s},
          rba_BootCtrl_ScComCfg02    => {content => $xDev_ph->{Regs}{CTARxCmd}{FMSZ}},
          rba_BootCtrl_ScComCfg03    => {content => $xDev_ph->{LinFlexDBaudRate}{LINIBRR}},
          rba_BootCtrl_ScComCfg04    => {content => $xDev_ph->{LinFlexDBaudRate}{LINFBRR}},
          rba_BootCtrl_ScComCfg05    => {content => GetConCfg("ChipSel", $xDev_ph->{Cs})},
          rba_BootCtrl_ScComCfg06    => {content => $xDev_ph->{UsDiv}},
        }
      },
      '/RB/RBA/rba_BootCtrl/EcucModuleDefs'
    );
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Get effective HW unit (the effective HW unit is the HW unit used to deal with MSC)
#-----------------------------------------------------------------------------------------------------------------------
sub GetEfcHwUnit
{
  my $strHwUnit_s = $_[0];

  # for JDP the effective HW unit is a DSPI module
  return(GetConCfg($strHwUnit_s, "DSPI"));
}



#-----------------------------------------------------------------------------------------------------------------------
# Get translated bit
# -> depending if the device is the 1st or 2nd device on the data frame
#-----------------------------------------------------------------------------------------------------------------------
sub GetTrltBit
{
  my $xBit_s   = $_[0];
  my $strDev_s = $_[1];
  my $xCfg_ph  = $_[2];

  my %xBit_h = ();
  my $xTrltBit_s;

  # if device is connected to SRL it is the 1st device and no translation is necessary
  if ($xCfg_ph->{Devs}{$strDev_s}{ShiftReg} eq "SRL")
  {
    $xTrltBit_s = $xBit_s;
  }
  else
  {
    # the device is connected to SRH therefore it is the 2nd device
    # -> add offset which is the data frame length of the 1st device (connected to SRL)

    # get data frame length of the 1st device connected to the same HW unit
    my $strHwUnit_s     = $xCfg_ph->{Devs}{$strDev_s}{HwUnit};
    my $str1stDev_s     = $xCfg_ph->{HwUnits}{$strHwUnit_s}{SRL};
    my $lenData1stDev_s = $xCfg_ph->{Devs}{$str1stDev_s}{LenData};

    # add offset which is the data frame length of the 1st device
    $xTrltBit_s = $xBit_s + $lenData1stDev_s;
  }

  # check if translated bit is located in 64 bit extension
  if ($xTrltBit_s < 32)
  {
    $xBit_h{SrReg}  = 0;  # bit is located in ASDR0 and multiplexed by SSR0
    $xBit_h{RegBit} = $xTrltBit_s;
  }
  else
  {
    $xBit_h{SrReg}  = 1;  # bit is located in ASDR1 and multiplexed by SSR1 (64 bit extension)
    $xBit_h{RegBit} = $xTrltBit_s - 32;
  }

  # build bit info hash
  $xBit_h{OrigBit} = $xBit_s;
  $xBit_h{TrltBit} = $xTrltBit_s;
  $xBit_h{GtmBit}  = $xTrltBit_s;

  return(\%xBit_h);
}



#-----------------------------------------------------------------------------------------------------------------------
# Build downstream frame
# -> determine data frame configuration
# -> maximum data frame length is 32 (per device)
# -> SRL represents the 1st device in the data frame
# -> SRH represents the 2nd device in the data frame
# -> SRL/SRH nomenclature is taken from IFX
# -> SRH only configuration is not supported
#-----------------------------------------------------------------------------------------------------------------------
sub BuildDsFrame
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # get machine type
  my $xMachineType_s = rba_Msc_EcucProc::GetMachineType();

  # loop over all post build variants
  # -> sorting is not required but it is done to get a defined order in error messaging
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    # loop over all HW units with configured devices of the current post build variant
    # -> sorting is not required but it is done to get a defined order in error messaging
    foreach my $strHwUnit_s (sort(keys(%{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}})))
    {
      my $xHwUnit_ph = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s};

      my $xRegs_ph = \%{$xHwUnit_ph->{Regs}};

      # set fixed values for common part of CTARx register
      $xRegs_ph->{CTARxCmn}{CPOL}  = 0; # inactive state of clock is low (fixed for MSC protocol)
      $xRegs_ph->{CTARxCmn}{CPHA}  = 1; # set clock phase for TSB mode
      $xRegs_ph->{CTARxCmn}{LSBFE} = 1; # set LSB first (fixed for MSC protocol)

      # set timing parameters for downstream baud rate
      # -> in ITSB mode PDT and DT are not used and therefore not set
      $xRegs_ph->{CTARxCmn}{DBR} = $xHwUnit_ph->{BaudRate}{DBR};
      $xRegs_ph->{CTARxCmn}{PBR} = $xHwUnit_ph->{BaudRate}{PBR};
      $xRegs_ph->{CTARxCmn}{BR}  = $xHwUnit_ph->{BaudRate}{BR};

      # set fixed values for DSICR0 register
      # -> FMSZ5 is never used and therefore not set (FMSZ5 seems only to be relevant if TSBC = 0)
      $xRegs_ph->{DSICR0}{ITSB}    = 1;  # set interleaved TSB mode (ITSB)
      $xRegs_ph->{DSICR0}{TSBC}    = 1;  # choose Timed Serial Bus (TSB) mode, required for MSC downstream communication
      $xRegs_ph->{DSICR0}{TXSS}    = 0;  # select SDR as signal source (TXSS = 0)
                                         # -> the actual signal source is selected using the SSR multiplexer
      $xRegs_ph->{DSICR0}{DSICTAS} = 6;  # select the clock and transfer attributes register (CTAR)
                                         # -> CTAR6 is always used for data frames

      # set fixed values for DSICR1 register which may be modified below
      $xRegs_ph->{DSICR1}{DSE0}    = 1;  # selection bit for the 1st device is always enabled
      $xRegs_ph->{DSICR1}{DSE1}    = 0;  # selection bit for the 2nd device, may be modified below
      $xRegs_ph->{DSICR1}{DSI64E}  = 0;  # disable 64bit mode, may be modified below
      $xRegs_ph->{DSICR1}{DPCS1_X} = 0;  # init to 0, may be modified below depending on CS of 2nd device

      if (exists($xHwUnit_ph->{SRL}) && !exists($xHwUnit_ph->{SRH}))
      {
        #---------------------------------------------------------------------------------------------------------------
        # 1 device on SRL

        my $strDev1_s = $xHwUnit_ph->{SRL};
        my $xDev1_ph  = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev1_s};
        my $lenDev1_s = $xDev1_ph->{LenData};

        # set command frame lenght and CS for 1st device
        $xDev1_ph->{Regs}{CTARxCmd}{FMSZ} = ($xDev1_ph->{LenCmd} - 1);
        $xRegs_ph->{DSICR0}{DPCSX} = GetConCfg("ChipSel", $xDev1_ph->{Cs});

        if ($lenDev1_s > 16)
        {
          # data frame of device is > 16 bit
          # -> as we want to use the 32 bit mode for now (not the 64 bit mode) special handling is necessary
          # -> dual receiver mode is used but both CS phases are set to the same CS
          # -> the actual data frame length is set by DSICR1_TSBCNT and not by CTARx_FMSZ
          # -> chose 10 for the 1st CS phase defined by CTARx_FMSZ
          #    -> this ensures that both CS phases of the data frame are > 3 (minimum value for CTARx_FMSZ)
          #    -> not sure if this is really necessary for the 2nd CS phase but it is no problem to fulfill
          # -> DSICR0_FMSZ4 is set to 0 as it is not used in 32 bit TSB mode
          $xRegs_ph->{CTARxData}{FMSZ} = 10;
          $xRegs_ph->{DSICR0}{FMSZ4}   = 0;

          # set CS for the 2nd part of the CS phase in dual receiver mode
          # -> use the same CS as for the 1st part
          # -> on the bus this looks like the CS is not changed and the 1st and 2nd CS phase merge to a single CS phase
          $xRegs_ph->{DSICR1}{DPCS1_X} = GetConCfg("ChipSel", $xDev1_ph->{Cs});
        }
        else
        {
          # data frame of device is <= 16 bit
          $xRegs_ph->{CTARxData}{FMSZ} = ($lenDev1_s - 1);  # set bits 0 - 3 of FMSZ
          $xRegs_ph->{DSICR0}{FMSZ4}   = 0;                 # not used in 32 bit TSB mode
        }

        # set device specific full mask
        # -> this is the mask for all data frame bits regardless if the bits are configured or not
        $xDev1_ph->{FullMask}{0} = ((2 ** $lenDev1_s) - 1);

        # translate device specific default init and default shutoff values
        $xDev1_ph->{Val}{DftInit}{0}  = ($xDev1_ph->{DftInit}  & $xDev1_ph->{FullMask}{0});
        $xDev1_ph->{Val}{DftShOff}{0} = ($xDev1_ph->{DftShOff} & $xDev1_ph->{FullMask}{0});

        # set TSBCNT for a single device
        $xRegs_ph->{DSICR1}{TSBCNT} = ($lenDev1_s - 1);

        # set TRGPRD for a single device
        # -> + 1 for 1 selection bit (single device)
        # -> + 2 for 2 passive phase bits
        $xRegs_ph->{DSICR1}{TRGPRD} = ($xRegs_ph->{DSICR1}{TSBCNT} + 1 + 2);
      }
      elsif (!exists($xHwUnit_ph->{SRL}) && exists($xHwUnit_ph->{SRH}))
      {
        #---------------------------------------------------------------------------------------------------------------
        # 1 device on SRH

        conf_process::Exit("ERROR in configuration script of rba_Msc_ExtJdp:\n" .
                           "\n" .
                           "  On HW unit $strHwUnit_s the only present device $xHwUnit_ph->{SRH} is connected as the"
                            . " second device (SRH).\n" .
                           "  However for JDP the first device (SRL) must be present in order to be able to connect"
                            . " a second device.");
      }
      elsif (exists($xHwUnit_ph->{SRL}) && exists($xHwUnit_ph->{SRH}))
      {
        #---------------------------------------------------------------------------------------------------------------
        # 1 device on SRL and 1 device on SRH

        my $strDev1_s = $xHwUnit_ph->{SRL};
        my $xDev1_ph  = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev1_s};
        my $lenDev1_s = $xDev1_ph->{LenData};
        my $strDev2_s = $xHwUnit_ph->{SRH};
        my $xDev2_ph  = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev2_s};
        my $lenDev2_s = $xDev2_ph->{LenData};

        # set command frame lenght and CS for 1st device
        $xDev1_ph->{Regs}{CTARxCmd}{FMSZ} = ($xDev1_ph->{LenCmd} - 1);
        $xRegs_ph->{DSICR0}{DPCSX} = GetConCfg("ChipSel", $xDev1_ph->{Cs});

        # set command frame lenght and CS for 2nd device
        $xDev2_ph->{Regs}{CTARxCmd}{FMSZ} = ($xDev2_ph->{LenCmd} - 1);
        $xRegs_ph->{DSICR1}{DPCS1_X} = GetConCfg("ChipSel", $xDev2_ph->{Cs});

        if ($lenDev1_s > 16)
        {
          # data frame of 1st device is > 16 bit
          $xRegs_ph->{DSICR0}{FMSZ4}   = 1;                         # set bit 4 of FMSZ
          $xRegs_ph->{CTARxData}{FMSZ} = (($lenDev1_s - 16) - 1);   # set bits 0 - 3 of FMSZ

          # enable 64 bit mode
          # -> only in 64 bit mode FMSZ4 is added to the data frame length of the 1st device (for dual receiver mode)
          $xRegs_ph->{DSICR1}{DSI64E} = 1;
        }
        else
        {
          # data frame of 1st device is <= 16 bit
          $xRegs_ph->{DSICR0}{FMSZ4}   = 0;                 # clear bit 4 of FMSZ
          $xRegs_ph->{CTARxData}{FMSZ} = ($lenDev1_s - 1);  # set bits 0 - 3 of FMSZ
        }

        # set device specific full mask for the 1st device
        # -> this is the mask for all data frame bits regardless if the bits are configured or not
        $xDev1_ph->{FullMask}{0} = ((2 ** $lenDev1_s) - 1);

        # translate device specific default init and default shutoff values
        $xDev1_ph->{Val}{DftInit}{0}  = ($xDev1_ph->{DftInit}  & $xDev1_ph->{FullMask}{0});
        $xDev1_ph->{Val}{DftShOff}{0} = ($xDev1_ph->{DftShOff} & $xDev1_ph->{FullMask}{0});

        # enable data selection bit for the 2nd device
        $xRegs_ph->{DSICR1}{DSE1} = 1;

        # build masks and translate default values for the 2nd device
        # -> the 2nd device might be located (partly) in the 64 bit extension registers depending on the
        #    data frame length of the 1st and the 2nd device
        {
          # build 32 bit mask for later usage
          my $msk32_s = ((2 ** 32) - 1);

          # build mask for the second device
          my $mskDev2_s = ((2 ** $lenDev2_s) - 1);

          # limit init and shutoff values for the 2nd device
          my $valDftInit_s  = ($xDev2_ph->{DftInit}  & $mskDev2_s);
          my $valDftShOff_s = ($xDev2_ph->{DftShOff} & $mskDev2_s);

          # check if device is present in lower 32 bits of data frame
          if ($lenDev1_s < 32)
          {
            # device 1 is not fully using the lower 32 bits of the data frame
            # -> device 2 will at least use 1 bit of the lower 32 bits of the data frame

            # set device specific full mask for the lower 32 bits used by the 2nd device
            # -> this is the mask for all data frame bits regardless if the bits are configured or not
            $xDev2_ph->{FullMask}{0} = (($mskDev2_s << $lenDev1_s) & $msk32_s);

            # translate device specific default init and default shutoff values
            $xDev2_ph->{Val}{DftInit}{0}  = (($valDftInit_s  << $lenDev1_s) & $msk32_s);
            $xDev2_ph->{Val}{DftShOff}{0} = (($valDftShOff_s << $lenDev1_s) & $msk32_s);
          }

          # check if device is present in upper 32 bits of data frame
          if (($lenDev1_s + $lenDev2_s) > 32)
          {
            # device 2 will at least use 1 bit of the upper 32 bits of the data frame

            # calculate necessary right shift
            # -> shift right by the number of bits located in the lower 32 bits
            my $nrRightShft_s = (32 - $lenDev1_s);

            # set device specific full mask for the lower 32 bits used by the 2nd device
            # -> this is the mask for all data frame bits regardless if the bits are configured or not
            $xDev2_ph->{FullMask}{1} = (($mskDev2_s >> $nrRightShft_s) & $msk32_s);

            # translate device specific default init and default shutoff values
            $xDev2_ph->{Val}{DftInit}{1}  = (($valDftInit_s  >> $nrRightShft_s) & $msk32_s);
            $xDev2_ph->{Val}{DftShOff}{1} = (($valDftShOff_s >> $nrRightShft_s) & $msk32_s);
          }
        }

        # set TSBCNT for 2 devices
        $xRegs_ph->{DSICR1}{TSBCNT} = (($lenDev1_s + $lenDev2_s) - 1);

        # set TRGPRD for 2 devices
        # -> + 2 for 2 selection bits (2 devices)
        # -> + 2 for 2 passive phase bits
        $xRegs_ph->{DSICR1}{TRGPRD} = ($xRegs_ph->{DSICR1}{TSBCNT} + 2 + 2);

        # enable 64 bit mode if necessary
        # -> the case that the data frame length of the 1st device is > 16 is handled above
        # -> if the complete data frame length (1st + 2nd device) is > 32 then the 64 bit mode is requried in any case
        if (($lenDev1_s + $lenDev2_s) > 32)
        {
          # set 64 bit enable
          $xRegs_ph->{DSICR1}{DSI64E} = 1;
        }
      }
      else
      {
        conf_process::Exit("ERROR in configuration script of rba_Msc_ExtJdp:\n" .
                           "\n" .
                           "  Internal error: reached unexpected state");
      }

      # 64 bit extension check
      if ($xRegs_ph->{DSICR1}{DSI64E} == 1)
      {
        # set HW unit specific 64 bit enable
        $xHwUnit_ph->{Ena64Bit} = 1;

        # set global 64 bit enable to indicate that at least 1 HW unit used the 64 bit extension
        $xGlbCfg_ph->{Ena64Bit} = 1;

        # compatibility check for JDP device 3
        if ($xMachineType_s eq "MCU_RB_JDP_UC1_DEV3")
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc_ExtJdp:\n" .
                             "\n" .
                             "  MSC configuration requires 64bit extension which is not available in JDP dev3.");
        }
      }
      else
      {
        # clear HW unit specific 64 bit enable
        $xHwUnit_ph->{Ena64Bit} = 0;

        # clear global 64 bit enable but only if it is not yet set
        $xGlbCfg_ph->{Ena64Bit} = 0 if (!exists($xGlbCfg_ph->{Ena64Bit}));

        # for backward compatibility reasons remove bits which are introduced with 64bit extension
        # -> default value of unused bits is 0 therefore it is safe to remove them
        delete($xRegs_ph->{DSICR1}{DSI64E});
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

  #---------------------------------------------------------------------------------------------------------------------
  # generate extern declarations for interim DMA upstream buffers
  # -> DMA is only used in asynchronous mode
  if ($xGlbCfg_ph->{EnaAsyncMode})
  {
    my $strCode_s
      = "// -> used for upstream reception in case of upstream frames with address\n"
      . "RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern uint16, rba_Msc_Prv_xDmaUsBuf_au16[RBA_MSC_CFG_NR_HWUNIT_MAX][4u]);\n";

    $strContent_s =~ s/<\/RBA_MSC_DMA_US_BUFS\/>/$strCode_s/;
  }
  else
  {
    my $strCode_s
      = "// -> not used since asynchronous mode is not enabled\n";

    $strContent_s =~ s/<\/RBA_MSC_DMA_US_BUFS\/>/$strCode_s/;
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

  #---------------------------------------------------------------------------------------------------------------------
  # generate signal configuration
  {
    my $strCode_s = "#define  RBA_MSC_START_SEC_CONST_UNSPECIFIED\n"
                  . "#include \"rba_Msc_Cfg_MemMap.h\"\n"
                  . "const rba_Msc_Prv_xSigCfg_tst rba_Msc_Prv_xSigCfg_aacst[rba_Msc_Cfg_nrPbCfg_e]" .
                      "[RBA_MSC_CFG_NR_SIG_MAX] =\n"
                  . "{\n"
                  . "    // volatile uint32 *   adrDataReg_pvu32;\n"
                  . "    // uint32              mskDataReg_u32;\n"
                  . "    // volatile uint32 *   adrMuxReg_pvu32;\n"
                  . "    // uint32              mskMuxReg_u32;\n"
                  . "\n";

    # loop over all post build configurations
    # -> sort by post build name to get a defined order of PB data sets
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      $strCode_s .= "    // signal configuration for post build variant $ecucPbCfg_s\n"
                  . "    {\n";

      # loop over all signals of all post build configurations
      # -> sort by signal ID to get the correct order in the array of signal configuration structures
      foreach my $strSig_s (sort({$xGlbCfg_ph->{Sigs}{$a} <=> $xGlbCfg_ph->{Sigs}{$b}}
                                 keys(%{$xGlbCfg_ph->{Sigs}})))
      {
        my $idxSig_s = $xGlbCfg_ph->{Sigs}{$strSig_s};

        # add dummy signal if the current signal is not configured in this PB variant
        if (!exists($xCfg_ph->{$ecucPbCfg_s}{Sigs}{$strSig_s}))
        {
          $strCode_s .= "        // dummy entry for command $strSig_s (ID $idxSig_s)"
                        . " -> not used in this post build variant\n"
                      . "        {\n"
                      . "            NULL_PTR,\n"
                      . "            0uL,\n"
                      . "            NULL_PTR,\n"
                      . "            0uL,\n"
                      . "        },\n";
        }
        else
        {
          my $xSig_ph         = $xCfg_ph->{$ecucPbCfg_s}{Sigs}{$strSig_s};
          my $strHwUnit_s     = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$xSig_ph->{Dev}}{HwUnit};
          my $strDspiHwUnit_s = GetConCfg($strHwUnit_s, "DSPI");
          my $strSrReg_s      = (keys(%{$xSig_ph->{SrReg}}))[0];

          my $strMuxReg_s;
          my $mskMuxReg_s;

          # get the multiplexer register and the corresponding mask
          if ($xSig_ph->{MuxReg} eq "none")
          {
            # signal is internal only and does not use the multiplexer
            $strMuxReg_s = "NULL_PTR";
            $mskMuxReg_s = 0;
          }
          else
          {
            # assign multiplexer and mask
            # -> add address operator here as NULL_PTR is also a possible value
            $strMuxReg_s = "&" . $strDspiHwUnit_s . "." . $xSig_ph->{MuxReg};
            $mskMuxReg_s = $xSig_ph->{SrReg}{$strSrReg_s};
          }

          # add signal configuration for the current signal
          $strCode_s .= "        // signal $strSig_s (ID $idxSig_s)\n"
                      . "        {\n"
                      . "            &" . $strDspiHwUnit_s . ".ASDR" . $strSrReg_s . ",\n"
                      . "            " . sprintf("0x%08XuL,\n", $xSig_ph->{SrReg}{$strSrReg_s})
                      . "            " . $strMuxReg_s . ",\n"
                      . "            " . sprintf("0x%08XuL,\n", $mskMuxReg_s)
                      . "        },\n";
        }
      }

      # close configuration structure of inner array
      $strCode_s .= "    },\n";
    }

    # close configuration structure of outer array
    $strCode_s .= "};\n"
                . "#define  RBA_MSC_STOP_SEC_CONST_UNSPECIFIED\n"
                . "#include \"rba_Msc_Cfg_MemMap.h\"\n";

    # put generated code into template
    $strContent_s  =~ s/<\/RBA_MSC_SIG_CFGS\/>/$strCode_s/;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate HW unit specific configuration
  {
    my $strCode_s = "#define  RBA_MSC_START_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"rba_Msc_Cfg_MemMap.h\"\n"
                  . "const rba_Msc_Prv_xHwUnitCfg_tst rba_Msc_Prv_xHwUnitCfg_aacst[rba_Msc_Cfg_nrPbCfg_e]" .
                      "[RBA_MSC_CFG_NR_HWUNIT_MAX] =\n"
                  . "{\n"
                  . "    // rba_Reg_DSPI_tst *      adrHwUnit_pst;\n"
                  . "    // rba_Reg_LINFLEXD_tst *  adrUartHwUnit_pst;\n"
                  . "    // uint32                  regMcrIni_u32;\n"
                  . "    // uint32                  regDsicr0_u32;\n"
                  . "    // uint32                  regDsicr1_u32;\n"
                  . "    // uint32                  regDataCtar_u32;\n"
                  . "    // uint32                  regSsr0_u32;\n"
                  . "    // uint32                  regAsdr0_u32;\n";
    $strCode_s   .= "    // uint32                  regSsr1_u32;\n"
                  . "    // uint32                  regAsdr1_u32;\n"
                  if ($xGlbCfg_ph->{Ena64Bit});
    $strCode_s   .= "    // rba_Dma_Id_ten          idxDma_en;\n"
                  if ($xGlbCfg_ph->{EnaAsyncMode});
    $strCode_s   .= "\n";

    # loop over all post build configurations
    # -> sort by post build name to get a defined order of PB data sets
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      $strCode_s .= "    // HW unit configuration for post build variant $ecucPbCfg_s\n"
                  . "    {\n";

      # loop over all HW units of the current post build configurations
      # -> sort by HW unit ID to get the correct order in the array of HW unit configuration structures
      foreach my $strHwUnit_s (sort({$xGlbCfg_ph->{HwUnits}{$a} <=> $xGlbCfg_ph->{HwUnits}{$b}}
                                    keys(%{$xGlbCfg_ph->{HwUnits}})))
      {
        my $idxHwUnit_s = $xGlbCfg_ph->{HwUnits}{$strHwUnit_s};

        # add dummy HW unit if the current HW unit is not configured in this PB variant
        # -> use correct DMA ID also for dummy config to ensure correct enum type and to avoid MISRA warning
        # -> this is not a problem because the DMA IDs are not post build dependend
        if (!exists($xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}))
        {
          $strCode_s .= "        // dummy entry for HW unit $strHwUnit_s (ID $idxHwUnit_s)"
                        . " -> not used in this post build variant\n"
                      . "        {\n"
                      . "            NULL_PTR,\n" # invalid marker
                      . "            NULL_PTR,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n";
          $strCode_s .= "            0uL,\n"
                      . "            0uL,\n"
                      if ($xGlbCfg_ph->{Ena64Bit});
          $strCode_s .= "            rba_Dma_rba_Msc_HwUnit" . rba_Msc_EcucProc::GetNrHwUnit($strHwUnit_s) . "_Us,\n"
                      if ($xGlbCfg_ph->{EnaAsyncMode});
          $strCode_s .= "        },\n";
        }
        else
        {
          my $xHwUnit_ph = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s};
          my $xDevs_ph   = $xCfg_ph->{$ecucPbCfg_s}{Devs};

          # add HW unit configuration for the current HW unit
          $strCode_s .= "        // HW unit $strHwUnit_s (ID $idxHwUnit_s)\n"
                      . "        {\n"
                      . "            &" . GetConCfg($strHwUnit_s, "DSPI") . ",\n"
                      . "            &" . GetConCfg($strHwUnit_s, "LIN") . ",\n"
                      . "            "
                      . rba_Msc_EcucProc::GenOredIniVal(GetRegMcr($xHwUnit_ph),
                                                        "            ") . ",\n"
                      . "            "
                      . rba_Msc_EcucProc::GenOredRegIniVal("DSPI", "DSICR0",
                                                           $xHwUnit_ph->{Regs}{DSICR0},
                                                           "            ") . ",\n"
                      . "            "
                      . rba_Msc_EcucProc::GenOredRegIniVal("DSPI", "DSICR1",
                                                           $xHwUnit_ph->{Regs}{DSICR1},
                                                           "            ") . ",\n"
                      . "            "
                      . rba_Msc_EcucProc::GenOredRegIniVal("DSPI", "CTARx",
                                                           $xHwUnit_ph->{Regs}{CTARxCmn},
                                                           $xHwUnit_ph->{Regs}{CTARxData},
                                                           "            ") . ",\n"
                      . "            " . sprintf("0x%08XuL,\n", $xHwUnit_ph->{Val}{SSR}{0})
                      . "            " . sprintf("0x%08XuL,\n", $xHwUnit_ph->{Val}{Init}{0});
          $strCode_s .= "            " . sprintf("0x%08XuL,\n", $xHwUnit_ph->{Val}{SSR}{1})
                      . "            " . sprintf("0x%08XuL,\n", $xHwUnit_ph->{Val}{Init}{1})
                      if ($xGlbCfg_ph->{Ena64Bit});
          $strCode_s .= "            rba_Dma_rba_Msc_HwUnit" . rba_Msc_EcucProc::GetNrHwUnit($strHwUnit_s) . "_Us,\n"
                      if ($xGlbCfg_ph->{EnaAsyncMode});
          $strCode_s .= "        },\n";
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
    $strContent_s  =~ s/<\/RBA_MSC_HWUNIT_CFGS\/>/$strCode_s/;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate device specific configuration
  {
    my $strCode_s = "#define  RBA_MSC_START_SEC_CONST_FAST_UNSPECIFIED\n"
                  . "#include \"rba_Msc_Cfg_MemMap.h\"\n"
                  . "const rba_Msc_Prv_xDevCfg_tst rba_Msc_Prv_xDevCfg_aacst[rba_Msc_Cfg_nrPbCfg_e]" .
                      "[RBA_MSC_CFG_NR_DEV_MAX] =\n"
                  . "{\n"
                  . "    // uint32  regPushr_u32;\n"
                  . "    // uint32  regCtar_u32;\n"
                  . "    // uint32  regUartcr_u32;\n"
                  . "    // uint32  regLinibrr;\n"
                  . "    // uint8   regLinfbrr;\n"
                  . "    // uint8   nrUsFrmBits_u8;\n"
                  . "\n";

    # loop over all post build configurations
    # -> sort by post build name to get a defined order of PB data sets
    foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
    {
      $strCode_s .= "    // device configuration for post build variant $ecucPbCfg_s\n"
                  . "    {\n";

      # loop over all devices of the current post build configurations
      # -> sort by device ID to get the correct order in the array of device configuration structures
      foreach my $strDev_s (sort({$xGlbCfg_ph->{Devs}{$a} <=> $xGlbCfg_ph->{Devs}{$b}}
                                    keys(%{$xGlbCfg_ph->{Devs}})))
      {
        my $idxDev_s = $xGlbCfg_ph->{Devs}{$strDev_s};

        # add dummy device if the current device is not configured in this PB variant
        if (!exists($xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s}))
        {
          $strCode_s .= "        // dummy entry for device $strDev_s (ID $idxDev_s)"
                        . " -> not used in this post build variant\n"
                      . "        {\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0u,\n"
                      . "            0u,\n"
                      . "        },\n";
        }
        else
        {
          my $xDevs_ph        = $xCfg_ph->{$ecucPbCfg_s}{Devs};
          my $strHwUnit_s     = $xDevs_ph->{$strDev_s}{HwUnit};
          my $strDspiHwUnit_s = GetConCfg($strHwUnit_s, "DSPI");
          my $xHwUnit_ph      = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s};
          my $lenUs_s         = $xDevs_ph->{$strDev_s}{LenUs};

          # add device configuration for the current device
          $strCode_s .= "        // device $strDev_s (ID $idxDev_s)\n"
                      . "        {\n"
                      . "            " . rba_Msc_EcucProc::GenOredIniVal(GetRegPushrDev($xHwUnit_ph,
                                                                                        $xDevs_ph,
                                                                                        $strDev_s),
                                                                         "            ") . ",\n"
                      . "            " . rba_Msc_EcucProc::GenOredRegIniVal("DSPI", "CTARx",
                                                                            $xHwUnit_ph->{Regs}{CTARxCmn},
                                                                            $xDevs_ph->{$strDev_s}{Regs}{CTARxCmd},
                                                                            "            ") . ",\n"
                      . "            " . rba_Msc_EcucProc::GenOredIniVal(GetRegUartcrDev($xHwUnit_ph,
                                                                                         $xDevs_ph,
                                                                                         $strDev_s),
                                                                         "            ") . ",\n"
                      . "            $xDevs_ph->{$strDev_s}{LinFlexDBaudRate}{LINIBRR}uL,\n"
                      . "            $xDevs_ph->{$strDev_s}{LinFlexDBaudRate}{LINFBRR}u,\n"
                      . "            ${lenUs_s}u,\n"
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
    $strContent_s  =~ s/<\/RBA_MSC_DEV_CFGS\/>/$strCode_s/;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate interim DMA upstream buffers
  # -> DMA is only used in asynchronous mode
  if ($xGlbCfg_ph->{EnaAsyncMode})
  {
    my $strCode_s
      = "// interim DMA upstream buffers\n"
      . "// -> used for upstream reception in case of upstream frames with address\n"
      . "RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint16, rba_Msc_Prv_xDmaUsBuf_au16[RBA_MSC_CFG_NR_HWUNIT_MAX][4u]);\n";

    $strContent_s  =~ s/<\/RBA_MSC_DMA_US_BUFS\/>/$strCode_s/;
  }
  else
  {
    my $strCode_s
      = "// interim DMA upstream buffers\n"
      . "// -> not used since asynchronous mode is not enabled\n";

    $strContent_s  =~ s/<\/RBA_MSC_DMA_US_BUFS\/>/$strCode_s/;
  }

  return($strContent_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Build register values to configure HW unit
#-----------------------------------------------------------------------------------------------------------------------
sub BuildRegs
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # nothing to do yet for JDP
  # -> this interface could be used to build the register values from below
}



#-----------------------------------------------------------------------------------------------------------------------
# Get initialisation value for MCR register
#-----------------------------------------------------------------------------------------------------------------------
sub GetRegMcr
{
  my $xHwUnit_ph = $_[0];

  my @regMcr_a = ();

  # set master mode
  push(@regMcr_a, "(1uL << RBA_REG_DSPI_MCR_MSTR_POS)");

  # enable continuous clock
  push(@regMcr_a, "(1uL << RBA_REG_DSPI_MCR_CONT_SCKE_POS)");

  # set DSPI configuration to CSI mode (DSI for data frames, SPI for command frames)
  push(@regMcr_a, "(2uL << RBA_REG_DSPI_MCR_DCONF_POS)");

  # set inactive state of chip select
  # ToDo is it necessary to set inactive state according to configuration?
  push(@regMcr_a, "(255uL << RBA_REG_DSPI_MCR_PCSIS_POS)");

  # enable DSPI clock
  push(@regMcr_a, "(0uL << RBA_REG_DSPI_MCR_MDIS_POS)");

  # clear TX and RX FIFO
  push(@regMcr_a, "(1uL << RBA_REG_DSPI_MCR_CLR_TXF_POS)");
  push(@regMcr_a, "(1uL << RBA_REG_DSPI_MCR_CLR_RXF_POS)");

  # set the HALT bit to prevent start of data frame transmission after initialization
  push(@regMcr_a, "(1uL << RBA_REG_DSPI_MCR_HALT_POS)");

  # return collected init values
  return(\@regMcr_a);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get device specific value for PUSHR register
#-----------------------------------------------------------------------------------------------------------------------
sub GetRegPushrDev
{
  my $xHwUnit_ph = $_[0];
  my $xDevs_ph   = $_[1];
  my $strDev_s   = $_[2];

  my @regPushr_a;

  # get chip select
  my $strCs_s = $xDevs_ph->{$strDev_s}{Cs};

  # get the bit field of chip select signal
  my $bitCs_s = GetConCfg("ChipSel", $strCs_s);

  # set chip select Enable (continuous clock YES/NO)
  push(@regPushr_a, "(0uL << RBA_REG_DSPI_PUSHR_CONT_POS)");

  # select the clock and transfer attributes register (CTAR)
  # -> CTAR7 is always used for command frames
  push(@regPushr_a, "(7uL << RBA_REG_DSPI_PUSHR_CTAS_POS)");

  # set EOQ to indicate the last tranfer in queue
  push(@regPushr_a, "(0uL << RBA_REG_DSPI_PUSHR_EOQ_POS)");

  # set clear tansfer counter
  push(@regPushr_a, "(1uL << RBA_REG_DSPI_PUSHR_CTCNT_POS)");

  # set device specific command frame Chip select
  push(@regPushr_a, "(${bitCs_s}uL << RBA_REG_DSPI_PUSHR_PCS_POS)");

  # return collected init values
  return(\@regPushr_a);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get device specific value for UARTCR register
#-----------------------------------------------------------------------------------------------------------------------
sub GetRegUartcrDev
{
  my $xHwUnit_ph = $_[0];
  my $xDevs_ph   = $_[1];
  my $strDev_s   = $_[2];

  my @regUartCr_a;

  # constant look-up tables
  my %xUsTyp_ch  =
  (
    0   =>          # upstream disabled, choose same bit values as for 12 bit frame type to initialize UARTCR
    {
      WL0  => 1,    # 8 bit data + parity
      WL1  => 0,    # FIFO mode is 8 bit, this bit is also used to determine the upstream frame type (without address)
      WLS  => 0,    # normal UART mode
      SBUR => 1,    # number of stop bits is 2
    },
    12  =>
    {
      WL0  => 1,    # 8 bit data + parity
      WL1  => 0,    # FIFO mode is 8 bit, this bit is also used to determine the upstream frame type (without address)
      WLS  => 0,    # normal UART mode
      SBUR => 1,    # number of stop bits is 2
    },
    13  =>
    {
      WL0  => 1,    # 8 bit data + parity
      WL1  => 0,    # FIFO mode is 8 bit, this bit is also used to determine the upstream frame type (without address)
      WLS  => 0,    # normal UART mode
      SBUR => 2,    # number of stop bits is 3
    },
    16  =>
    {
      WL0  => 0,    # not used as WLS = 1
      WL1  => 1,    # FIFO mode is 16 bit, this bit is also used to determine the upstream frame type (with address)
      WLS  => 1,    # MSC mode: 12 bit data + parity
      SBUR => 1,    # number of stop bits is 2
    },
    17  =>
    {
      WL0  => 0,    # not used as WLS = 1
      WL1  => 1,    # FIFO mode is 16 bit, this bit is also used to determine the upstream frame type (with address)
      WLS  => 1,    # MSC mode: 12 bit data + parity
      SBUR => 2,    # number of stop bits is 3
    },
  );

  my %xUsPar_ch  =
  (
    "EVEN" => 0,
    "ODD"  => 1,
  );

  # get the upstream length
  my $lenUs_s = $xDevs_ph->{$strDev_s}{LenUs};

  # get the upstream parity type
  my $xUsPar_s = $xDevs_ph->{$strDev_s}{UsPar};

  # get the number of stop bits depending on upstream length
  my $xSbur_s = $xUsTyp_ch{$lenUs_s}{SBUR};

  # get machine type needed for handling of LINFlex erratum
  my $xMachineType_s = rba_Msc_EcucProc::GetMachineType();

  # handling of LINFlex erratum e8731
  # -> to give the DMA more time to transfer the last upstream frame to memory the number of stop bits is patched to 1
  # -> this can be done since the driver actively waits for the final stop bits (that was necessary for JDP cut 1)
  # -> this patch is necessary for JDP device 3 cut2, JDP device 4 cut2 and ST device 3+ cut1
  if (   ($xMachineType_s eq "MCU_RB_JDP_UC1_DEV3_C2")
      || ($xMachineType_s eq "MCU_RB_JDP_UC1_DEV4_C2")
      || ($xMachineType_s eq "MCU_RB_ST_UC1_DEV3PLUS_C1"))
  {
    # controller is affected by erratum, set number of stop bits to 1
    $xSbur_s = 0;
  }

  # timeout is handled by software
  push(@regUartCr_a, "(0uL << RBA_REG_LINFLEXD_UARTCR_DTU_POS)");

  # set the device specific stop bits
  push(@regUartCr_a, "(${xSbur_s}uL << RBA_REG_LINFLEXD_UARTCR_SBUR_POS)");

  # enable Rx FIFO mode
  push(@regUartCr_a, "(1uL << RBA_REG_LINFLEXD_UARTCR_RFBM_POS)");

  # set word length and FIFO mode (WL1 = 0 -> 8bit FIFO, WL1 = 1 -> 16bit FIFO)
  push(@regUartCr_a, "($xUsTyp_ch{$lenUs_s}{WL1}uL << RBA_REG_LINFLEXD_UARTCR_WL1_POS)");
  push(@regUartCr_a, "($xUsTyp_ch{$lenUs_s}{WL0}uL << RBA_REG_LINFLEXD_UARTCR_WL0_POS)");
  push(@regUartCr_a, "($xUsTyp_ch{$lenUs_s}{WLS}uL << RBA_REG_LINFLEXD_UARTCR_WLS_POS)");

  # set parity configuration
  # -> enable parity checking
  # -> set parity mode (PC0) according to configuration in rba_Msc_DevUsPar
  # -> PC1 bit is fixed to zero for dynamic parity check
  push(@regUartCr_a, "(0uL << RBA_REG_LINFLEXD_UARTCR_PC1_POS)");
  push(@regUartCr_a, "($xUsPar_ch{$xUsPar_s}uL << RBA_REG_LINFLEXD_UARTCR_PC0_POS)");
  push(@regUartCr_a, "(1uL << RBA_REG_LINFLEXD_UARTCR_PCE_POS)");

  # enable the receiver
  push(@regUartCr_a, "(1uL << RBA_REG_LINFLEXD_UARTCR_RXEN_POS)");

  # set UART mode
  push(@regUartCr_a, "(1uL << RBA_REG_LINFLEXD_UARTCR_UART_POS)");

  # return collected init values
  return(\@regUartCr_a);
}



#-----------------------------------------------------------------------------------------------------------------------
# Apply default values for unused bits in the data frame
#-----------------------------------------------------------------------------------------------------------------------
sub ApplyDftVals
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # loop over all post build variants
  # -> sorting is not required but it is done to get a defined order in error messaging
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    my $xPb_ph = $xCfg_ph->{$ecucPbCfg_s};

    # loop over all configured devices of the current post build variant
    # -> sorting is not required but it is done to get a defined order in error messaging
    foreach my $strDev_s (sort(keys(%{$xPb_ph->{Devs}})))
    {
      my $xDev_ph    = $xPb_ph->{Devs}{$strDev_s};
      my $xHwUnit_ph = $xPb_ph->{HwUnits}{$xDev_ph->{HwUnit}};

      foreach my $strSrReg_s (sort(keys(%{$xDev_ph->{FullMask}})))
      {
        my $xVal_s;
        my $mskDev_s;

        # get device specific mask if available
        if (   exists($xDev_ph->{Mask})
            && exists($xDev_ph->{Mask}{$strSrReg_s}))
        {
          $mskDev_s = $xDev_ph->{Mask}{$strSrReg_s}
        }
        else
        {
          # in case there are no signals, there is no mask
          $mskDev_s = 0;

          # as there are no signals, device specific values need initialization
          $xDev_ph->{Val}{Init}{$strSrReg_s}  = 0;
          $xDev_ph->{Val}{ShOff}{$strSrReg_s} = 0;
        }

        # get device specific default init value
        $xVal_s = $xDev_ph->{Val}{DftInit}{$strSrReg_s};

        # apply device specific DD mask
        # -> this masks out the bit positions for which signals are available
        $xVal_s &= ~($mskDev_s);

        # add masked device specific default init value to device specific init value
        $xDev_ph->{Val}{Init}{$strSrReg_s} |= $xVal_s;

        # add masked device specific default init value to HW unit specific init value
        $xHwUnit_ph->{Val}{Init}{$strSrReg_s} |= $xVal_s;

        # get device specific default shutoff value
        $xVal_s = $xDev_ph->{Val}{DftShOff}{$strSrReg_s};

        # apply device specific DD mask
        # -> this masks out the bit positions for which signals are available
        $xVal_s &= ~($mskDev_s);

        # add masked device specific default shutoff value to device specific shutoff value
        $xDev_ph->{Val}{ShOff}{$strSrReg_s} |= $xVal_s;

        # add masked device specific default shutoff value to HW unit specific shutoff value
        $xHwUnit_ph->{Val}{ShOff}{$strSrReg_s} |= $xVal_s;
      }
    }
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Calculate module, signal and device specific masks for ASDR and SSR registers and values for Init and ShOff
#-----------------------------------------------------------------------------------------------------------------------
sub CalcSigCfg
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # loop over all post build variants
  # -> sorting is not required but it is done to get a defined order in error messaging
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    my $xPb_ph = $xCfg_ph->{$ecucPbCfg_s};

    # loop over all configured signals of the current post build variant
    # -> sorting is not required but it is done to get a defined order in error messaging
    foreach my $strSig_s (sort(keys(%{$xPb_ph->{Sigs}})))
    {
      my $xSig_ph    = $xPb_ph->{Sigs}{$strSig_s};
      my $xDev_ph    = $xPb_ph->{Devs}{$xSig_ph->{Dev}};
      my $xHwUnit_ph = $xPb_ph->{HwUnits}{$xDev_ph->{HwUnit}};

      my $strSrReg_s;

      # set init values for the current signal
      $xSig_ph->{Val}{Init}  = 0;
      $xSig_ph->{Val}{ShOff} = 0;

      # process all bits of current signal
      foreach my $xBit_ph (@{$xSig_ph->{TrltBits}})
      {
        my $strSrReg_s = $xBit_ph->{SrReg};
        my $xRegBit_s  = $xBit_ph->{RegBit};

        # initialize signal and serialization register specific mask if necessary
        $xSig_ph->{SrReg}{$strSrReg_s} = 0 if (!exists($xSig_ph->{SrReg}{$strSrReg_s}));

        # set bit in signal and serialization register specifc mask
        # -> this mask can also be used as mask for ASDR and SSR
        $xSig_ph->{SrReg}{$strSrReg_s} |= (1 << $xRegBit_s);

        # set bit in init value
        $xSig_ph->{Val}{Init} |= ($xSig_ph->{Init} << $xRegBit_s);

        # set bit in shut off value
        $xSig_ph->{Val}{ShOff} |= ($xSig_ph->{ShOff} << $xRegBit_s);
      }

      # check restriction for parallel connection
      if (scalar(keys(%{$xSig_ph->{SrReg}})) != 1)
      {
        my $strRegs_s = join(", ", map("SDR$_", sort(keys(%{$xSig_ph->{SrReg}}))));

        conf_process::Exit(
          "ERROR in configuration script of rba_Msc_ExtJdp:\n" .
          "\n" .
          "  Signal $strSig_s in PB config $ecucPbCfg_s contains a configuration restriction violation:\n" .
          "    The signal contains parallel connections of bits routed to different serialization data registers\n" .
          "    which is currently not possible.\n" .
          "    Used serialization data registers: $strRegs_s");
      }

      # get defining part of the serialization data register to build register names below
      # -> at this point exactly one key is present due to above check
      $strSrReg_s = (keys(%{$xSig_ph->{SrReg}}))[0];

      # set multiplexer register used by API rba_Msc_GetMux() and rba_Msc_SetMux()
      # -> additionally set value for SSRx register
      if ($xSig_ph->{Src} eq "GPIO")
      {
        # set used multiplexer register to none for DIO signals
        $xSig_ph->{MuxReg} = "none";

        # nothing to do for the SSRx register as the default value is GPIO (value from ASDRx)
      }
      else
      {
        # set used multiplexer register to the corresponding SSR register for external signals (e.g. from GTM)
        $xSig_ph->{MuxReg} = "SSR" . $strSrReg_s;

        # set the multiplexer value for the current signal to select the external signals (e.g. from GTM)
        # -> corresponding bits in SSRx must be cleared to achieve this
        # -> the init value of SSRx is 0xFFFFFFFF which selects the values from ASDRx
        # -> the additional mask of 0xFFFFFFFF is used to limit the negated value to 32 bit within Perl
        $xHwUnit_ph->{Val}{SSR}{$strSrReg_s} &= (0xFFFFFFFF & (~($xSig_ph->{SrReg}{$strSrReg_s})));
      }

      # initialize device specific masks and values if necessary
      $xDev_ph->{Mask}{$strSrReg_s}       = 0 if (!exists($xDev_ph->{Mask}{$strSrReg_s}));
      $xDev_ph->{Val}{Init}{$strSrReg_s}  = 0 if (!exists($xDev_ph->{Val}{Init}{$strSrReg_s}));
      $xDev_ph->{Val}{ShOff}{$strSrReg_s} = 0 if (!exists($xDev_ph->{Val}{ShOff}{$strSrReg_s}));

      # add signal specific masks and values to device specific masks and values
      $xDev_ph->{Mask}{$strSrReg_s}       |= $xSig_ph->{SrReg}{$strSrReg_s};
      $xDev_ph->{Val}{Init}{$strSrReg_s}  |= $xSig_ph->{Val}{Init};
      $xDev_ph->{Val}{ShOff}{$strSrReg_s} |= $xSig_ph->{Val}{ShOff};

      # add signal specific masks and values to HW unit specific masks and values
      # -> hash key values are initialised in CmplHwUnitCfg()
      $xHwUnit_ph->{Mask}{$strSrReg_s}       |= $xSig_ph->{SrReg}{$strSrReg_s};
      $xHwUnit_ph->{Val}{Init}{$strSrReg_s}  |= $xSig_ph->{Val}{Init};
      $xHwUnit_ph->{Val}{ShOff}{$strSrReg_s} |= $xSig_ph->{Val}{ShOff};
    }
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Update HW unit configuration hash
#-----------------------------------------------------------------------------------------------------------------------
sub UpdHwUnitCfg
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # loop over all post build variants
  # -> sorting is not required
  foreach my $ecucPbCfg_s (keys(%{$xCfg_ph}))
  {
    # loop over all configured HW units of the current post build variant
    # -> sorting is not required
    foreach my $strHwUnit_s (keys(%{$xCfg_ph->{$ecucPbCfg_s}{HwUnits}}))
    {
      # add init values for signal related values and masks
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Mask}{0}       = 0;
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Mask}{1}       = 0;
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Val}{Init}{0}  = 0;
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Val}{Init}{1}  = 0;
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Val}{ShOff}{0} = 0;
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Val}{ShOff}{1} = 0;
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Val}{SSR}{0}   = 0xFFFFFFFF;
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{Val}{SSR}{1}   = 0xFFFFFFFF;

      # add HW unit to HW unit config
      # -> required to look up the HW unit, in case a refernece to the HW unit config hash is passed on
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{HwUnit} = $strHwUnit_s;

      # calculate module specific best baud rate
      $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{BaudRate}
        = CalcDspiBaudRate($xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{BaudRateDes}, GetClk("DSPI"));
    }
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Update device configuration hash
#-----------------------------------------------------------------------------------------------------------------------
sub UpdDevCfg
{
  my $xCfg_ph    = $_[0];
  my $xGlbCfg_ph = $_[1];

  # loop over all post build variants
  # -> sorting is not required
  foreach my $ecucPbCfg_s (keys(%{$xCfg_ph}))
  {
    # loop over all configured devices of the current post build variant
    # -> sorting is not required
    foreach my $strDev_s (keys(%{$xCfg_ph->{$ecucPbCfg_s}{Devs}}))
    {
      my $xDev_ph    = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev_s};
      my $xHwUnit_ph = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$xDev_ph->{HwUnit}};
      my $xUsDiv_s   = $xDev_ph->{UsDiv};
      my $xDesBaudRate_s;

      # in case no upstream divisor is configured, set it to 64 to be able to calculate a LINFlexD baud rate
      # -> LINFlexD will always be set-up even if the attached device does not support upstream
      # -> the timeout of LINFlexD will be used in any case for the SW interrupt to trigger the handler
      $xUsDiv_s = 64 if ($xUsDiv_s == 0);

      # calculate device specific desired baud rate
      # -> this depends on the resulting downstream baud rate and the upstream divisor
      $xDesBaudRate_s = $xHwUnit_ph->{BaudRate}{BaudRateRes} / $xUsDiv_s;

      # calculate device specific LinFlexD baud rate
      $xDev_ph->{LinFlexDBaudRate} = CalcLinFlexDBaudRate($xDesBaudRate_s, GetClk("LIN"));
    }
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Calculate DSPI baud rate
#-----------------------------------------------------------------------------------------------------------------------
sub CalcDspiBaudRate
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

  # fix DBR (double baud rate) to 0 (no double baud rate supported)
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
# Calculate LINFlexD baud rate
#-----------------------------------------------------------------------------------------------------------------------
sub CalcLinFlexDBaudRate
{
  my $frqBaudRate_s = $_[0];  # desired upstream baud rate in kHz
  my $frqLinFlexD_s = $_[1];  # clock of the LINFlexD module in kHz

  my $xLdiv_s;
  my $xLinibrr_s;
  my $xLinibrrRndUp_s;
  my $xLinibrrRndDwn_s;
  my $xLinfbrrRndUp_s;
  my $xLinfbrrRndDwn_s;
  my $frqResRndUp_s;
  my $frqResRndDwn_s;
  my $frqDeRndUp_s;
  my $frqDeRndDwn_s;
  my %xBestBaudRate_h;

  #---------------------------------------------------------------------------------------------------------------------
  # f_BR = f_LINFlexD / (16 * LDIV)
  #
  # LDIV = f_LINFLexD / (16 * f_BR)
  #
  # LDIV = LINIBRR + (LINFBRR / 16)
  #---------------------------------------------------------------------------------------------------------------------

  # calculate LDIV
  $xLdiv_s = $frqLinFlexD_s / (16 * $frqBaudRate_s);

  # calculate LINIBRR
  # -> this is the truncated integer
  $xLinibrr_s = int($xLdiv_s);

  # calculate LINFBRR with rounding up
  # -> first get the fractional part of LDIV (= LDIV - LINIBRR)
  # -> multiply the fractional part by 16 and round it up to an integer
  # -> if the rounded result is 16, add 1 to LINIBRR and set LINFBRR to 0
  $xLinfbrrRndUp_s = ceil(($xLdiv_s - $xLinibrr_s) * 16);
  $xLinibrrRndUp_s = $xLinibrr_s;
  if ($xLinfbrrRndUp_s == 16)
  {
    $xLinibrrRndUp_s++;
    $xLinfbrrRndUp_s = 0;
  }

  # calculate resulting frequency
  $frqResRndUp_s = $frqLinFlexD_s / (16 * ($xLinibrrRndUp_s + ($xLinfbrrRndUp_s / 16)));

  # calculate LINFBRR with rounding down
  # -> first get the fractional part of LDIV (= LDIV - LINIBRR)
  # -> multiply the fractional part by 16 and round it down to an integer
  # -> the rounded down result for LINFBRR is always lower than 16, therefore no ajustments are necessary
  $xLinfbrrRndDwn_s = int(($xLdiv_s - $xLinibrr_s) * 16);
  $xLinibrrRndDwn_s = $xLinibrr_s;

  # calculate resulting frequency
  $frqResRndDwn_s = $frqLinFlexD_s / (16 * ($xLinibrrRndDwn_s + ($xLinfbrrRndDwn_s / 16)));

  # find lowest deviation
  # -> use absolute deviation to get the lowest deviation possible
  #    -> it is crucial to have a very low deviation because otherwise the upstream may be corrupted
  #    -> as this only affects the receivers baud rate and not the baud rate of the bus itsself
  #       a higher baud rate than the desired baud rate is ok, as long as the deviation is as low as possible
  $frqDeRndUp_s  = abs($frqBaudRate_s - $frqResRndUp_s);
  $frqDeRndDwn_s = abs($frqBaudRate_s - $frqResRndDwn_s);

  # check if rounding up (ceil) or rounding down (floor) has a lower deviation
  if ($frqDeRndUp_s < $frqDeRndDwn_s)
  {
    # set best baud rate with values calculated by rounding up
    %xBestBaudRate_h =
    (
      LINIBRR     => $xLinibrrRndUp_s,
      LINFBRR     => $xLinfbrrRndUp_s,
      BaudRateRes => $frqResRndUp_s,
      BaudRateDe  => $frqDeRndUp_s,
    );
  }
  else
  {
    # set best baud rate with values calculated by rounding down
    %xBestBaudRate_h =
    (
      LINIBRR     => $xLinibrrRndDwn_s,
      LINFBRR     => $xLinfbrrRndDwn_s,
      BaudRateRes => $frqResRndDwn_s,
      BaudRateDe  => $frqDeRndDwn_s,
    );
  }

  return(\%xBestBaudRate_h);
}



#-----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#-----------------------------------------------------------------------------------------------------------------------
{
  1;
}
