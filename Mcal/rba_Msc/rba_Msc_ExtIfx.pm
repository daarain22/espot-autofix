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
# Get register description including bit field positions and lengths
#-----------------------------------------------------------------------------------------------------------------------
sub GetRegDescr
{
  my %xRegDescr_ch =
  (
    FDR =>
    {
      STEP    => {POS =>  0, LEN => 10},
      DM      => {POS => 14, LEN =>  2},
    },
    OCR =>
    {
      CLP     => {POS =>  0, LEN =>  1},
      SLP     => {POS =>  1, LEN =>  1},
      CSLP    => {POS =>  2, LEN =>  1},
      ILP     => {POS =>  3, LEN =>  1},
      CLKCTRL => {POS =>  8, LEN =>  1},
      CSL     => {POS =>  9, LEN =>  2},
      CSH     => {POS => 11, LEN =>  2},
      CSC     => {POS => 13, LEN =>  2},
      SDISEL  => {POS => 16, LEN =>  3},
    },
    USR =>
    {
      UFT     => {POS =>  0, LEN =>  1},
      URR     => {POS =>  1, LEN =>  3},
      PCTR    => {POS =>  4, LEN =>  1},
      SRDC    => {POS =>  5, LEN =>  1},
      UC      => {POS => 16, LEN =>  5},
    }
  );

  return(\%xRegDescr_ch);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get clock
# -> for MSC the used clock is f_SPB
#-----------------------------------------------------------------------------------------------------------------------
sub GetClk
{
  my $ecucMcu_ph;
  my $frqSpb_s = undef;

  # get MCU hash
  $ecucMcu_ph = conf_process::Pop("Mcu");

  # get f_SPB
  foreach my $ecucPbCfg_ph (@{$ecucMcu_ph->{McuModuleConfiguration}})
  {
    foreach my $ecucMcuClkCfg_ph (@{$ecucPbCfg_ph->{McuClockSettingConfig}})
    {
      foreach my $ecucMcuClkRefPnt_ph (@{$ecucMcuClkCfg_ph->{McuClockReferencePoint}})
      {
        if ($ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} eq "F_SPB")
        {
          if (defined($frqSpb_s))
          {
            if ($frqSpb_s != $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content})
            {
              conf_process::Exit("ERROR in configuration script of rba_Msc_ExtIfx:\n" .
                                 "\n" .
                                 "  Found differing configurations of F_SPB in MCU clock configuration.\n" .
                                 "  MSC currently only supports one F_SPB setting accross all PB variants.");
            }
          }
          else
          {
            $frqSpb_s = $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content};
          }
        }
      }
    }
  }

  if (!defined($frqSpb_s))
  {
    conf_process::Exit("ERROR in configuration script of rba_Msc_ExtIfx:\n" .
                       "\n" .
                       "  Could not find configuration of F_SPB in MCU clock configuration.");
  }

  # convert f_SPB from Hz to kHz
  # -> rounding should not be necessary, but to be on the save side round to the next higher value which
  #    will result in lower actual baud rates
  $frqSpb_s = ceil($frqSpb_s / 1000);

  return($frqSpb_s);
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
    my $xDev_ph     = $xGlbCfg_ph->{BootCtrlFwd};
    my $adrHwUnit_s = undef;

    my $strHwUnit_s;
    my $ecucReg_ph;
    my $regFdr_s;
    my $regOcr_s;
    my $regUsr_s;

    # get base address of HW unit from rba_Reg

    # get used HW units
    $strHwUnit_s = $xDev_ph->{HwUnit};

    # get rba_Reg tree from BDOM
    $ecucReg_ph = conf_process::Pop("rba_Reg");

    # search for the MSC HW unit in the rba_Reg tree
    foreach my $xRegModule_ph (@{$ecucReg_ph->{rba_Reg_Module}})
    {
      if ($xRegModule_ph->{rba_Reg_Module__KEY}{content} eq $strHwUnit_s)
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
      conf_process::Exit("ERROR in configuration script of rba_Msc_ExtIfx:\n" .
                         "  Could not find base address for $strHwUnit_s in rba_Reg.");
    }

    # build register values for FDR, OCR and USR
    # -> OCR shall not contain the post port init part
    $regFdr_s = rba_Msc_EcucProc::GetRegVal("FDR", GetRegDescr(), $xDev_ph->{HwUnitCfg}{Regs}{FDR});
    $regOcr_s = rba_Msc_EcucProc::GetRegVal("OCR", GetRegDescr(), $xDev_ph->{HwUnitCfg}{Regs}{OCR},
                                                                  $xDev_ph->{Regs}{OCR});
    $regUsr_s = rba_Msc_EcucProc::GetRegVal("USR", GetRegDescr(), $xDev_ph->{Regs}{USR});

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
          rba_BootCtrl_ScComBaseAdr1 => {content => $adrHwUnit_s},
          rba_BootCtrl_ScComCfg01    => {content => $regFdr_s},
          rba_BootCtrl_ScComCfg02    => {content => $regOcr_s},
          rba_BootCtrl_ScComCfg03    => {content => $regUsr_s},
          rba_BootCtrl_ScComCfg04    => {content => $xDev_ph->{UsDiv}},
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

  # for IFX the HW unit is the effective HW unit
  return($strHwUnit_s);
}



#-----------------------------------------------------------------------------------------------------------------------
# Get translated bit
# -> depending if the device is connected to SRL or SRH a translation of the bit is necessary
# -> 32bit mode:   SRL[15:0]  = GTM_ALTINL[15:0]
#                  SRH[15:0]  = GTM_ALTINH[15:0]
# -> 64bit mode:   SRL[15:0]  = GTM_ALTINL[15:0]
#                  SRLE[15:0] = GTM_ALTINH[15:0]
#                  SRH[15:0]  = GTM_ALTINH[15:0]
#                  SRHE[15:0] = GTM_ALTINL[15:0]
# -> GTM_ALTIN[31:0] = (GTM_ALTINH[15:0] << 16) | GTM_ALTINL[15:0]
#-----------------------------------------------------------------------------------------------------------------------
sub GetTrltBit
{
  my $xBit_s   = $_[0];
  my $strDev_s = $_[1];
  my $xCfg_ph  = $_[2];

  my %xBit_h = ();

  my $strShiftReg_s = $xCfg_ph->{Devs}{$strDev_s}{ShiftReg};
  my $stEna64Bit_s  = $xCfg_ph->{HwUnits}{$xCfg_ph->{Devs}{$strDev_s}{HwUnit}}{Ena64Bit};

  $xBit_h{OrigBit} = $xBit_s;

  if ($stEna64Bit_s)
  {
    # 64 bit mode

    if ($strShiftReg_s eq "SRL")
    {
      $xBit_h{TrltBit} = $xBit_s;

      if ($xBit_s < 16)
      {
        $xBit_h{SrReg}  = "L";
        $xBit_h{RegBit} = $xBit_s;
        $xBit_h{GtmBit} = $xBit_s;
      }
      else
      {
        $xBit_h{SrReg}  = "LE";
        $xBit_h{RegBit} = $xBit_s - 16;
        $xBit_h{GtmBit} = $xBit_s;
      }
    }
    else
    {
      # SRH

      $xBit_h{TrltBit} = $xBit_s + 32;

      if ($xBit_s < 16)
      {
        $xBit_h{SrReg}  = "H";
        $xBit_h{RegBit} = $xBit_s;
        $xBit_h{GtmBit} = $xBit_s + 16;
      }
      else
      {
        $xBit_h{SrReg}  = "HE";
        $xBit_h{RegBit} = $xBit_s - 16;
        $xBit_h{GtmBit} = $xBit_s - 16;
      }
    }
  }
  else
  {
    # 32 bit mode

    if ($strShiftReg_s eq "SRL")
    {
      $xBit_h{TrltBit} = $xBit_s;

      if ($xBit_s < 16)
      {
        $xBit_h{SrReg}  = "L";
        $xBit_h{RegBit} = $xBit_s;
        $xBit_h{GtmBit} = $xBit_s;
      }
      else
      {
        $xBit_h{SrReg}  = "H";
        $xBit_h{RegBit} = $xBit_s - 16;
        $xBit_h{GtmBit} = $xBit_s;
      }
    }
    else
    {
      # SRH

      $xBit_h{TrltBit} = $xBit_s + 16;
      $xBit_h{SrReg}   = "H";
      $xBit_h{RegBit}  = $xBit_s;
      $xBit_h{GtmBit}  = $xBit_s + 16;
    }
  }

  return(\%xBit_h);
}



#-----------------------------------------------------------------------------------------------------------------------
# Build downstream frame
# -> determine data frame configuration
# -> maximum data frame length is 32 (per device)
# -> SRL represents the 1st device in the data frame
# -> SRH represents the 2nd device in the data frame
# -> SRL/SRH nomenclature is taken from IFX
# -> connection of a device to parts of SRL and parts of SRH is no longer supported because
#    - currently no requirement known (has been introduced in Mx17 just because it is supported by the HW)
#    - only supported by IFX HW, implementation on JDP not possible
#    - would complicate things for 64bit support unnecessarily
# -> SRH only configuration is supported (although not available in JDP)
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

      # set default values for DSC register which may be modified below
      $xRegs_ph->{DSC}{TM}     = 1;   # enable data repetition mode (not changed)
      $xRegs_ph->{DSC}{PPD}    = 0;   # set passive phase length to 0 (will result in 2 passive phase bits, not changed)
      $xRegs_ph->{DSC}{ENSELL} = 0;   # disable SRL active phase selection bit
      $xRegs_ph->{DSC}{ENSELH} = 0;   # disable SRH active phase selection bit
      $xRegs_ph->{DSC}{NDBL}   = 0;   # number of SRL bits
      $xRegs_ph->{DSC}{NDBH}   = 0;   # number of SRH bits
      $xRegs_ph->{DSC}{NBC}    = 0;   # number of command frame bits

      # set default values for DSCE register which may be modified below
      # -> pin injection not used, corresponding bit fields are set to 0
      $xRegs_ph->{DSCE}{CDCM}  = 1;   # enable automatic data frame insertion between 2 consecutive command frames
      $xRegs_ph->{DSCE}{EXEN}  = 0;   # disable 64bit extension
      $xRegs_ph->{DSCE}{NDBLE} = 0;   # will add 16 to NDBL if set and 64bit extension is enabled
      $xRegs_ph->{DSCE}{NDBHE} = 0;   # will add 16 to NDBH if set and 64bit extension is enabled

      if (exists($xHwUnit_ph->{SRL}) && !exists($xHwUnit_ph->{SRH}))
      {
        #---------------------------------------------------------------------------------------------------------------
        # 1 device on SRL

        my $strDev1_s = $xHwUnit_ph->{SRL};
        my $xDev1_ph  = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev1_s};
        my $lenDev1_s = $xDev1_ph->{LenData};
        my $strCs1_s  = $xDev1_ph->{Cs};

        # enable SRL active phase selection bit
        $xRegs_ph->{DSC}{ENSELL} = 1;

        # set command frame length
        $xDev1_ph->{Regs}{DSC}{NBC} = $xDev1_ph->{LenCmd};

        # get relevant number of chip select signal
        $strCs1_s =~ s/^CS(\d)$/$1/;

        # set the chip select for SRL part of data frame
        $xRegs_ph->{OCR}{CSL} = $strCs1_s;

        if ($lenDev1_s > 16)
        {
          # set data frame length
          # -> data frame lenght of device is > 16 bit
          # -> use both SRL and SRH
          # -> 64bit extension is not required
          $xRegs_ph->{DSC}{NDBL} = 16;                # the lower 16 bits are in SRL
          $xRegs_ph->{DSC}{NDBH} = $lenDev1_s - 16;   # the remaining bits are in SRH

          # set the same chip select for SRH part of data frame as well
          $xRegs_ph->{OCR}{CSH} = $strCs1_s;

          # set device specific full mask
          # -> this is the mask for all data frame bits regardless if the bits are configured or not
          $xDev1_ph->{FullMask}{DD}{L} = ((2 ** 16) - 1);
          $xDev1_ph->{FullMask}{DD}{H} = ((2 ** ($lenDev1_s - 16)) - 1);

          # translate device specific default init and default shutoff values
          $xDev1_ph->{Val}{DftInit}{L}  = ($xDev1_ph->{DftInit} & $xDev1_ph->{FullMask}{DD}{L});
          $xDev1_ph->{Val}{DftInit}{H}  = (($xDev1_ph->{DftInit} >> 16) & $xDev1_ph->{FullMask}{DD}{H});
          $xDev1_ph->{Val}{DftShOff}{L} = ($xDev1_ph->{DftShOff} & $xDev1_ph->{FullMask}{DD}{L});
          $xDev1_ph->{Val}{DftShOff}{H} = (($xDev1_ph->{DftShOff} >> 16) & $xDev1_ph->{FullMask}{DD}{H});
        }
        else
        {
          # set data frame length
          # -> data frame lenght of device is <= 16 bit
          # -> use SRL only
          # -> 64bit extension is not required
          $xRegs_ph->{DSC}{NDBL} = $lenDev1_s;

          # set device specific full mask
          # -> this is the mask for all data frame bits regardless if the bits are configured or not
          $xDev1_ph->{FullMask}{DD}{L} = ((2 ** $lenDev1_s) - 1);

          # translate device specific default init and default shutoff values
          $xDev1_ph->{Val}{DftInit}{L}  = ($xDev1_ph->{DftInit} & $xDev1_ph->{FullMask}{DD}{L});
          $xDev1_ph->{Val}{DftShOff}{L} = ($xDev1_ph->{DftShOff} & $xDev1_ph->{FullMask}{DD}{L});
        }
      }
      elsif (!exists($xHwUnit_ph->{SRL}) && exists($xHwUnit_ph->{SRH}))
      {
        #---------------------------------------------------------------------------------------------------------------
        # 1 device on SRH

        my $strDev1_s = $xHwUnit_ph->{SRH};
        my $xDev1_ph  = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev1_s};
        my $lenDev1_s = $xDev1_ph->{LenData};
        my $strCs1_s  = $xDev1_ph->{Cs};

        # enable SRH active phase selection bit
        $xRegs_ph->{DSC}{ENSELH} = 1;

        # set command frame length
        $xDev1_ph->{Regs}{DSC}{NBC} = $xDev1_ph->{LenCmd};

        # get relevant number of chip select signal
        $strCs1_s =~ s/^CS(\d)$/$1/;

        # set the chip select for SRH part of data frame
        $xRegs_ph->{OCR}{CSH} = $strCs1_s;

        if ($lenDev1_s > 16)
        {
          # set data frame length
          # -> enable 64bit extension
          # -> NDBHE = 1 will contribute 16 bits (always set here as this is the branch where $lenDev1_s > 16)
          # -> NDBH will hold the remaining bits
          $xRegs_ph->{DSCE}{EXEN}  = 1;
          $xRegs_ph->{DSCE}{NDBHE} = 1;
          $xRegs_ph->{DSC}{NDBH}   = ($lenDev1_s - 16);

          # set device specific full mask
          # -> this is the mask for all data frame bits regardless if the bits are configured or not
          $xDev1_ph->{FullMask}{DD}{H}  = ((2 ** 16) - 1);
          $xDev1_ph->{FullMask}{DD}{HE} = ((2 ** ($lenDev1_s - 16)) - 1);

          # translate device specific default init and default shutoff values
          $xDev1_ph->{Val}{DftInit}{H}   = ($xDev1_ph->{DftInit} & $xDev1_ph->{FullMask}{DD}{H});
          $xDev1_ph->{Val}{DftInit}{HE}  = (($xDev1_ph->{DftInit} >> 16) & $xDev1_ph->{FullMask}{DD}{HE});
          $xDev1_ph->{Val}{DftShOff}{H}  = ($xDev1_ph->{DftShOff} & $xDev1_ph->{FullMask}{DD}{H});
          $xDev1_ph->{Val}{DftShOff}{HE} = (($xDev1_ph->{DftShOff} >> 16) & $xDev1_ph->{FullMask}{DD}{HE});
        }
        else
        {
          # set data frame length
          # -> data frame lenght of device is <= 16 bit
          # -> use SRH only
          # -> 64bit extension is not required
          $xRegs_ph->{DSC}{NDBH} = $lenDev1_s;

          # set device specific full mask
          # -> this is the mask for all data frame bits regardless if the bits are configured or not
          $xDev1_ph->{FullMask}{DD}{H} = ((2 ** $lenDev1_s) - 1);

          # translate device specific default init and default shutoff values
          $xDev1_ph->{Val}{DftInit}{H}  = ($xDev1_ph->{DftInit} & $xDev1_ph->{FullMask}{DD}{H});
          $xDev1_ph->{Val}{DftShOff}{H} = ($xDev1_ph->{DftShOff} & $xDev1_ph->{FullMask}{DD}{H});
        }
      }
      elsif (exists($xHwUnit_ph->{SRL}) && exists($xHwUnit_ph->{SRH}))
      {
        #---------------------------------------------------------------------------------------------------------------
        # 2 devices, 1 on SRL and 1 on SRH

        my $strDev1_s = $xHwUnit_ph->{SRL};
        my $xDev1_ph  = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev1_s};
        my $lenDev1_s = $xDev1_ph->{LenData};
        my $strCs1_s  = $xDev1_ph->{Cs};
        my $strDev2_s = $xHwUnit_ph->{SRH};
        my $xDev2_ph  = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$strDev2_s};
        my $lenDev2_s = $xDev2_ph->{LenData};
        my $strCs2_s  = $xDev2_ph->{Cs};

        # enable SRL and SRH active phase selection bit
        $xRegs_ph->{DSC}{ENSELL} = 1;
        $xRegs_ph->{DSC}{ENSELH} = 1;

        # set command frame length
        $xDev1_ph->{Regs}{DSC}{NBC} = $xDev1_ph->{LenCmd};
        $xDev2_ph->{Regs}{DSC}{NBC} = $xDev2_ph->{LenCmd};

        # get relevant number of chip select signal
        $strCs1_s =~ s/^CS(\d)$/$1/;
        $strCs2_s =~ s/^CS(\d)$/$1/;

        # set the chip select for SRL part of data frame
        $xRegs_ph->{OCR}{CSL} = $strCs1_s;

        # set the chip select for SRH part of data frame
        $xRegs_ph->{OCR}{CSH} = $strCs2_s;

        # 1st device on SRL (and SRLE if necessary)
        if ($lenDev1_s > 16)
        {
          # set data frame length
          # -> enable 64bit extension
          # -> NDBLE = 1 will contribute 16 bits (always set here as this is the branch where $lenDev1_s > 16)
          # -> NDBL will hold the remaining bits
          $xRegs_ph->{DSCE}{EXEN}  = 1;
          $xRegs_ph->{DSCE}{NDBLE} = 1;
          $xRegs_ph->{DSC}{NDBL}   = ($lenDev1_s - 16);

          # set device specific full mask
          # -> this is the mask for all data frame bits regardless if the bits are configured or not
          $xDev1_ph->{FullMask}{DD}{L} = ((2 ** 16) - 1);
          $xDev1_ph->{FullMask}{DD}{LE} = ((2 ** ($lenDev1_s - 16)) - 1);

          # translate device specific default init and default shutoff values
          $xDev1_ph->{Val}{DftInit}{L}   = ($xDev1_ph->{DftInit} & $xDev1_ph->{FullMask}{DD}{L});
          $xDev1_ph->{Val}{DftInit}{LE}  = (($xDev1_ph->{DftInit} >> 16) & $xDev1_ph->{FullMask}{DD}{LE});
          $xDev1_ph->{Val}{DftShOff}{L}  = ($xDev1_ph->{DftShOff} & $xDev1_ph->{FullMask}{DD}{L});
          $xDev1_ph->{Val}{DftShOff}{LE} = (($xDev1_ph->{DftShOff} >> 16) & $xDev1_ph->{FullMask}{DD}{LE});
        }
        else
        {
          # set data frame length
          # -> data frame lenght of device is <= 16 bit
          # -> 64bit extension is not required (but may be enabled by the 2nd device if necessary)
          $xRegs_ph->{DSC}{NDBL} = $lenDev1_s;

          # set device specific full mask
          # -> this is the mask for all data frame bits regardless if the bits are configured or not
          $xDev1_ph->{FullMask}{DD}{L} = ((2 ** $lenDev1_s) - 1);

          # translate device specific default init and default shutoff values
          $xDev1_ph->{Val}{DftInit}{L}  = ($xDev1_ph->{DftInit} & $xDev1_ph->{FullMask}{DD}{L});
          $xDev1_ph->{Val}{DftShOff}{L} = ($xDev1_ph->{DftShOff} & $xDev1_ph->{FullMask}{DD}{L});
        }

        # 2nd device on SRH (and SRHE if necessary)
        if ($lenDev2_s > 16)
        {
          # set data frame length
          # -> enable 64bit extension
          # -> NDBHE = 1 will contribute 16 bits (always set here as this is the branch where $lenDev2_s > 16)
          # -> NDBH will hold the remaining bits
          $xRegs_ph->{DSCE}{EXEN}  = 1;
          $xRegs_ph->{DSCE}{NDBHE} = 1;
          $xRegs_ph->{DSC}{NDBH}   = ($lenDev2_s - 16);

          # set device specific full mask
          # -> this is the mask for all data frame bits regardless if the bits are configured or not
          $xDev2_ph->{FullMask}{DD}{H} = ((2 ** 16) - 1);
          $xDev2_ph->{FullMask}{DD}{HE} = ((2 ** ($lenDev2_s - 16)) - 1);

          # translate device specific default init and default shutoff values
          $xDev2_ph->{Val}{DftInit}{H}   = ($xDev2_ph->{DftInit} & $xDev2_ph->{FullMask}{DD}{H});
          $xDev2_ph->{Val}{DftInit}{HE}  = (($xDev2_ph->{DftInit} >> 16) & $xDev2_ph->{FullMask}{DD}{HE});
          $xDev2_ph->{Val}{DftShOff}{H}  = ($xDev2_ph->{DftShOff} & $xDev2_ph->{FullMask}{DD}{H});
          $xDev2_ph->{Val}{DftShOff}{HE} = (($xDev2_ph->{DftShOff} >> 16) & $xDev2_ph->{FullMask}{DD}{HE});
        }
        else
        {
          # set data frame length
          # -> data frame lenght of device is <= 16 bit
          # -> 64bit extension is not required (but may be enabled by the 1st device if necessary)
          $xRegs_ph->{DSC}{NDBH} = $lenDev2_s;

          # set device specific full mask
          # -> this is the mask for all data frame bits regardless if the bits are configured or not
          $xDev2_ph->{FullMask}{DD}{H} = ((2 ** $lenDev2_s) - 1);

          # translate device specific default init and default shutoff values
          $xDev2_ph->{Val}{DftInit}{H}  = ($xDev2_ph->{DftInit} & $xDev2_ph->{FullMask}{DD}{H});
          $xDev2_ph->{Val}{DftShOff}{H} = ($xDev2_ph->{DftShOff} & $xDev2_ph->{FullMask}{DD}{H});
        }
      }
      else
      {
        conf_process::Exit("ERROR in configuration script of rba_Msc_ExtIfx:\n" .
                           "\n" .
                           "  Internal error: reached unexpected state");
      }

      # 64 bit extension check
      if ($xRegs_ph->{DSCE}{EXEN} == 1)
      {
        # set HW unit specific 64 bit enable
        $xHwUnit_ph->{Ena64Bit} = 1;

        # set global 64 bit enable to indicate that at least 1 HW unit used the 64 bit extension
        $xGlbCfg_ph->{Ena64Bit} = 1;

        # compatibility check for IFX device 3 A step
        if ($xMachineType_s eq "MCU_RB_IFX_UC1_DEV3")
        {
          conf_process::Exit("ERROR in configuration script of rba_Msc_ExtIfx:\n" .
                             "\n" .
                             "  MSC configuration requires 64bit extension which is not available in IFX dev3 A step.");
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
        delete($xRegs_ph->{DSCE}{EXEN});
        delete($xRegs_ph->{DSCE}{NDBLE});
        delete($xRegs_ph->{DSCE}{NDBHE});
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
    my $strCode_s = "";

    # loop over all HW units with upstream buffers
    # -> sort by HW unit to get reproducible code
    foreach my $strHwUnit_s (sort(keys(%{$xGlbCfg_ph->{MaxNrUsFrmsPerHwUnit}})))
    {
      my $nrHwUnit_s = rba_Msc_EcucProc::GetNrHwUnit($strHwUnit_s);

      $strCode_s .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern uint32, rba_Msc_Prv_xDmaUsBufHwUnit${nrHwUnit_s}_au32"
                  . "[$xGlbCfg_ph->{MaxNrUsFrmsPerHwUnit}{$strHwUnit_s}u]);\n";
    }

    $strContent_s  =~ s/<\/RBA_MSC_DMA_US_BUFS\/>/$strCode_s/;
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
          my $xSig_ph     = $xCfg_ph->{$ecucPbCfg_s}{Sigs}{$strSig_s};
          my $strHwUnit_s = $xCfg_ph->{$ecucPbCfg_s}{Devs}{$xSig_ph->{Dev}}{HwUnit};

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
            $strMuxReg_s = "&" . $strHwUnit_s . "." . $xSig_ph->{MuxReg};
            $mskMuxReg_s = $xSig_ph->{Mask}{DSDS};
          }

          # add signal configuration for the current signal
          $strCode_s .= "        // signal $strSig_s (ID $idxSig_s)\n"
                      . "        {\n"
                      . "            &" . $strHwUnit_s . ".$xSig_ph->{DD}{Reg},\n"
                      . "            " . sprintf("0x%08XuL,\n", $xSig_ph->{DD}{Mask})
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
                  . "    // rba_Reg_MSC_tst *  adrHwUnit_pst;\n";
    $strCode_s   .= "    // uint32 *           adrDmaUsBuf_pu32;\n"
                  if ($xGlbCfg_ph->{EnaAsyncMode});
    $strCode_s   .= "    // uint32             regOcrIni_u32;\n"
                  . "    // uint32             regOcrPostPortIni_u32;\n"
                  . "    // uint32             regDd_u32;\n"
                  . "    // uint32             regDsdsl_u32;\n"
                  . "    // uint32             regDsdsh_u32;\n";
    $strCode_s   .= "    // uint32             regDde_u32;\n"
                  . "    // uint32             regDsdsle_u32;\n"
                  . "    // uint32             regDsdshe_u32;\n"
                  if ($xGlbCfg_ph->{Ena64Bit});
    $strCode_s   .= "    // uint32             regDsc_u32;\n"
                  . "    // uint32             regDsce_u32;\n"
                  . "    // uint32             regDss_u32;\n"
                  . "    // uint32             regFdr_u32;\n";
    $strCode_s   .= "    // rba_Dma_Id_ten     idxDma_en;\n"
                  if ($xGlbCfg_ph->{EnaAsyncMode});
    $strCode_s   .= "    // uint8              idxPhyHwUnit_u8;\n"
                  . "\n";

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
                      . "            NULL_PTR,\n";  # invalid marker
          $strCode_s .= "            NULL_PTR,\n"
                      if ($xGlbCfg_ph->{EnaAsyncMode});
          $strCode_s .= "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n";
          $strCode_s .= "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      if ($xGlbCfg_ph->{Ena64Bit});
          $strCode_s .= "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n"
                      . "            0uL,\n";
          $strCode_s .= "            rba_Dma_rba_Msc_HwUnit" . rba_Msc_EcucProc::GetNrHwUnit($strHwUnit_s) . "_Us,\n"
                      if ($xGlbCfg_ph->{EnaAsyncMode});
          $strCode_s .= "            RBA_MSC_IDX_PHY_HWUNIT_INVLD,\n" # invalid marker
                      . "        },\n";
        }
        else
        {
          my $xHwUnit_ph    = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s};
          my $xDevs_ph      = $xCfg_ph->{$ecucPbCfg_s}{Devs};
          my $strDmaUsBuf_s = "NULL_PTR";

          # check if a interim DMA buffer is needed
          # -> in case there are no upstream frames configured for the current HW unit no DMA buffer is requried
          if (exists($xGlbCfg_ph->{MaxNrUsFrmsPerHwUnit}{$strHwUnit_s}))
          {
            $strDmaUsBuf_s = "&rba_Msc_Prv_xDmaUsBufHwUnit" . rba_Msc_EcucProc::GetNrHwUnit($strHwUnit_s) . "_au32[0u]";
          }

          # add HW unit configuration for the current HW unit
          $strCode_s .= "        // HW unit $strHwUnit_s (ID $idxHwUnit_s)\n"
                      . "        {\n"
                      . "            &" . $strHwUnit_s . ",\n";
          $strCode_s .= "            " . $strDmaUsBuf_s . ",\n"
                      if ($xGlbCfg_ph->{EnaAsyncMode});
          $strCode_s .= "            " . rba_Msc_EcucProc::GenOredRegIniVal("MSC", "OCR",
                                                                            $xHwUnit_ph->{Regs}{OCR},
                                                                            "            ") . ",\n"
                      . "            " . rba_Msc_EcucProc::GenOredRegIniVal("MSC", "OCR",
                                                                            $xHwUnit_ph->{Regs}{OCR},
                                                                            $xHwUnit_ph->{Regs}{OCRPostPortIni},
                                                                            "            ") . ",\n"
                      . "            " . sprintf("0x%08XuL,\n", ( ($xHwUnit_ph->{Val}{Init}{H} << 16)
                                                                | $xHwUnit_ph->{Val}{Init}{L}))
                      . "            " . sprintf("0x%08XuL,\n", $xHwUnit_ph->{Val}{DSDS}{L})
                      . "            " . sprintf("0x%08XuL,\n", $xHwUnit_ph->{Val}{DSDS}{H});
          $strCode_s .= "            " . sprintf("0x%08XuL,\n", ( ($xHwUnit_ph->{Val}{Init}{HE} << 16)
                                                                | $xHwUnit_ph->{Val}{Init}{LE}))
                      . "            " . sprintf("0x%08XuL,\n", $xHwUnit_ph->{Val}{DSDS}{LE})
                      . "            " . sprintf("0x%08XuL,\n", $xHwUnit_ph->{Val}{DSDS}{HE})
                      if ($xGlbCfg_ph->{Ena64Bit});
          $strCode_s .= "            " . rba_Msc_EcucProc::GenOredRegIniVal("MSC", "DSC", $xHwUnit_ph->{Regs}{DSC},
                                                                            "            ") . ",\n"
                      . "            " . rba_Msc_EcucProc::GenOredRegIniVal("MSC", "DSCE", $xHwUnit_ph->{Regs}{DSCE},
                                                                            "            ") . ",\n"
                      . "            " . rba_Msc_EcucProc::GenOredRegIniVal("MSC", "DSS", $xHwUnit_ph->{Regs}{DSS},
                                                                            "            ") . ",\n"
                      . "            " . rba_Msc_EcucProc::GenOredRegIniVal("MSC", "FDR", $xHwUnit_ph->{Regs}{FDR},
                                                                            "            ") . ",\n";
          $strCode_s .= "            rba_Dma_rba_Msc_HwUnit" . rba_Msc_EcucProc::GetNrHwUnit($strHwUnit_s) . "_Us,\n"
                      if ($xGlbCfg_ph->{EnaAsyncMode});
          $strCode_s .= "            " . rba_Msc_EcucProc::GetNrHwUnit($strHwUnit_s) . "u,\n"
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
                  . "    // uint32  regOcr_u32;\n"
                  . "    // uint32  regDsc_u32;\n"
                  . "    // uint32  regUsr_u32;\n"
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
                      . "        },\n";
        }
        else
        {
          my $xDevs_ph    = $xCfg_ph->{$ecucPbCfg_s}{Devs};
          my $strHwUnit_s = $xDevs_ph->{$strDev_s}{HwUnit};
          my $xHwUnit_ph  = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s};

          # add device configuration for the current device
          $strCode_s .= "        // device $strDev_s (ID $idxDev_s)\n"
                      . "        {\n"
                      . "            " . rba_Msc_EcucProc::GenOredRegIniVal("MSC", "OCR",
                                                                            $xHwUnit_ph->{Regs}{OCR},
                                                                            $xHwUnit_ph->{Regs}{OCRPostPortIni},
                                                                            $xDevs_ph->{$strDev_s}{Regs}{OCR},
                                                                            "            ") . ",\n"
                      . "            " . rba_Msc_EcucProc::GenOredRegIniVal("MSC", "DSC",
                                                                            $xHwUnit_ph->{Regs}{DSC},
                                                                            $xDevs_ph->{$strDev_s}{Regs}{DSC},
                                                                            "            ") . ",\n"
                      . "            " . rba_Msc_EcucProc::GenOredRegIniVal("MSC", "USR",
                                                                            $xDevs_ph->{$strDev_s}{Regs}{USR},
                                                                            "            ") . ",\n"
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
    $strContent_s =~ s/<\/RBA_MSC_DEV_CFGS\/>/$strCode_s/;
  }

  #---------------------------------------------------------------------------------------------------------------------
  # generate interim DMA upstream buffers
  # -> DMA is only used in asynchronous mode
  if ($xGlbCfg_ph->{EnaAsyncMode})
  {
    my $strCode_s = "// interim DMA upstream buffers\n";

    # loop over all HW units with upstream buffers
    # -> sort by HW unit to get reproducible code
    foreach my $strHwUnit_s (sort(keys(%{$xGlbCfg_ph->{MaxNrUsFrmsPerHwUnit}})))
    {
      my $nrHwUnit_s = rba_Msc_EcucProc::GetNrHwUnit($strHwUnit_s);

      $strCode_s .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint32, rba_Msc_Prv_xDmaUsBufHwUnit${nrHwUnit_s}_au32"
                  . "[$xGlbCfg_ph->{MaxNrUsFrmsPerHwUnit}{$strHwUnit_s}u]);\n";
    }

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

  # default values, currently no configuration required and not available for these parameters
  my %xOcrCfg_ch = (
    PolClk  => "POS",
    PolSo   => "POS",
    PolEn   => "NEG",
    PolSi   => "POS",
    ClkCont => "YES",
  );

  my %xDssCfg_ch = (
    NumPasFrm => 0,
  );

  # constant look-up tables
  my %xPol_ch     = ("POS" => 0, "NEG" => 1);
  my %xInpSeln_ch = ("IN0" => 0, "IN1" => 1, "IN2" => 2, "IN3" => 3);
  my %xClkCont_ch = ("YES" => 1, "NO" => 0);
  my %xUsTyp_ch   = (0 => 0, 12 => 0, 13 => 0, 16 => 1, 17 => 1);
  my %xUsPar_ch   = ("EVEN" => 0, "ODD" => 1);

  # list of available upstream dividers
  # NOTE: In the TriCore manual the list of available dividers is based on the MSC module clock and not the
  #       MSC downstream baud rate.
  #       Therefore the assignment below is not consistent to the one in the TriCore manual since the hash key
  #       represents the divisor based on the downstream baud rate (and not on the MSC module clock).
  my %xUsDiv_ch =
  (
      0 => 0,   # upstream channel disabled
      2 => 1,   # upstream baud rate = f_MSC /   4 = downstream baud rate /   2
      4 => 2,   # upstream baud rate = f_MSC /   8 = downstream baud rate /   4
      8 => 3,   # upstream baud rate = f_MSC /  16 = downstream baud rate /   8
     16 => 4,   # upstream baud rate = f_MSC /  32 = downstream baud rate /  16
     32 => 5,   # upstream baud rate = f_MSC /  64 = downstream baud rate /  32
     64 => 6,   # upstream baud rate = f_MSC / 128 = downstream baud rate /  64
    128 => 7,   # upstream baud rate = f_MSC / 256 = downstream baud rate / 128
  );

  # loop over all post build variants
  # -> sorting is not required but it is done to get a defined processing order
  foreach my $ecucPbCfg_s (sort(keys(%{$xCfg_ph})))
  {
    my $xPb_ph = $xCfg_ph->{$ecucPbCfg_s};

    #-------------------------------------------------------------------------------------------------------------------
    # device independent register values

    # loop over all HW units with configured devices of the current post build variant
    # -> sorting is not required but it is done to get a defined processing order
    foreach my $strHwUnit_s (sort(keys(%{$xPb_ph->{HwUnits}})))
    {
      my $xHwUnit_ph = $xPb_ph->{HwUnits}{$strHwUnit_s};

      my $xRegs_ph = \%{$xHwUnit_ph->{Regs}};

      #-----------------------------------------------------------------------------------------------------------------
      # initialisation value for FDR register

      $xRegs_ph->{FDR}{DM}   = $xHwUnit_ph->{BaudRate}{DM};
      $xRegs_ph->{FDR}{STEP} = $xHwUnit_ph->{BaudRate}{STEP};

      #-----------------------------------------------------------------------------------------------------------------
      # initialisation value for OCR register
      # -> data frame chip select configuration is already done in sub BuildDsFrame()

      # set polarities of all bus signals
      $xRegs_ph->{OCR}{CLP}  = $xPol_ch{$xOcrCfg_ch{PolClk}};
      $xRegs_ph->{OCR}{SLP}  = $xPol_ch{$xOcrCfg_ch{PolSo}};
      $xRegs_ph->{OCR}{CSLP} = $xPol_ch{$xOcrCfg_ch{PolEn}};
      $xRegs_ph->{OCR}{ILP}  = $xPol_ch{$xOcrCfg_ch{PolSi}};

      # set input selection
      $xRegs_ph->{OCR}{SDISEL} = $xInpSeln_ch{$xHwUnit_ph->{InpSeln}};

      # clock control
      # -> put in a separate hash to be able to build an OCR value without and with this bit
      # -> this is required since the clock signal must not be enabled before the Port component is initialized
      $xRegs_ph->{OCRPostPortIni}{CLKCTRL} = $xClkCont_ch{$xOcrCfg_ch{ClkCont}};

      #-----------------------------------------------------------------------------------------------------------------
      # initialisation value for DSS register
      $xRegs_ph->{DSS}{NPTF} = $xDssCfg_ch{NumPasFrm};
    }

    #-------------------------------------------------------------------------------------------------------------------
    # device dependent register values

    # loop over all configured devices of the current post build variant
    # -> sorting is not required but it is done to get a defined processing order
    foreach my $strDev_s (sort(keys(%{$xPb_ph->{Devs}})))
    {
      my $xDev_ph    = $xPb_ph->{Devs}{$strDev_s};
      my $xHwUnit_ph = $xPb_ph->{HwUnits}{$xDev_ph->{HwUnit}};

      my $xRegs_ph = \%{$xDev_ph->{Regs}};

      #-----------------------------------------------------------------------------------------------------------------
      # device specific values for OCR register
      {
        # get chip select
        my $strCs_s = $xDev_ph->{Cs};

        # get relevant number of chip select signal
        $strCs_s =~ s/^CS(\d)$/$1/;

        # set device specific command frame chip select
        $xRegs_ph->{OCR}{CSC} = $strCs_s;
      }

      #-----------------------------------------------------------------------------------------------------------------
      # device specific value for USR register

      $xRegs_ph->{USR}{UFT}  = $xUsTyp_ch{$xDev_ph->{LenUs}};     # set upstream frame type
      $xRegs_ph->{USR}{URR}  = $xUsDiv_ch{$xDev_ph->{UsDiv}};     # set upstream divisor
      $xRegs_ph->{USR}{PCTR} = $xUsPar_ch{$xDev_ph->{UsPar}};     # set upstream parity control
    }
  }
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

      foreach my $strSrReg_s (sort(keys(%{$xDev_ph->{FullMask}{DD}})))
      {
        my $xVal_s;
        my $mskDdDev_s;

        # get device specific DD mask if available
        if (   exists($xDev_ph->{Mask})
            && exists($xDev_ph->{Mask}{DD})
            && exists($xDev_ph->{Mask}{DD}{$strSrReg_s}))
        {
          $mskDdDev_s = $xDev_ph->{Mask}{DD}{$strSrReg_s};
        }
        else
        {
          # in case there are no signals, there is no DD mask
          $mskDdDev_s = 0;

          # as there are no signals, device specific values need initialization
          $xDev_ph->{Val}{Init}{$strSrReg_s}  = 0;
          $xDev_ph->{Val}{ShOff}{$strSrReg_s} = 0;
        }

        # get device specific default init value
        $xVal_s = $xDev_ph->{Val}{DftInit}{$strSrReg_s};

        # apply device specific DD mask
        # -> this masks out the bit positions for which signals are available
        $xVal_s &= ~($mskDdDev_s);

        # add masked device specific default init value to device specific init value
        $xDev_ph->{Val}{Init}{$strSrReg_s} |= $xVal_s;

        # add masked device specific default init value to HW unit specific init value
        $xHwUnit_ph->{Val}{Init}{$strSrReg_s} |= $xVal_s;

        # get device specific default shutoff value
        $xVal_s = $xDev_ph->{Val}{DftShOff}{$strSrReg_s};

        # apply device specific DD mask
        # -> this masks out the bit positions for which signals are available
        $xVal_s &= ~($mskDdDev_s);

        # add masked device specific default shutoff value to device specific shutoff value
        $xDev_ph->{Val}{ShOff}{$strSrReg_s} |= $xVal_s;

        # add masked device specific default shutoff value to HW unit specific shutoff value
        $xHwUnit_ph->{Val}{ShOff}{$strSrReg_s} |= $xVal_s;
      }
    }
  }
}



#-----------------------------------------------------------------------------------------------------------------------
# Calculate module, signal and device specific masks for DD, DSDSL and DSDSH registers and values for Init and ShOff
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
      my $xDsdsVal_s;

      # set init values for the current signal
      $xSig_ph->{Mask}{DSDS} = 0;
      $xSig_ph->{Val}{Init}  = 0;
      $xSig_ph->{Val}{ShOff} = 0;

      # process all bits of current signal
      foreach my $xBit_ph (@{$xSig_ph->{TrltBits}})
      {
        my $strSrReg_s = $xBit_ph->{SrReg};
        my $xRegBit_s  = $xBit_ph->{RegBit};

        # initialize signal based register value if necessary
        $xSig_ph->{SrReg}{$strSrReg_s} = 0 if (!exists($xSig_ph->{SrReg}{$strSrReg_s}));

        # set bit in register value
        $xSig_ph->{SrReg}{$strSrReg_s} |= (1 << $xRegBit_s);

        # set bit in init value
        $xSig_ph->{Val}{Init} |= ($xSig_ph->{Init} << $xRegBit_s);

        # set bit in shut off value
        $xSig_ph->{Val}{ShOff} |= ($xSig_ph->{ShOff} << $xRegBit_s);

        # set bit field in DSDS mask
        $xSig_ph->{Mask}{DSDS} |= (3 << ($xRegBit_s * 2));
      }

      # check restriction for parallel connection
      if (scalar(keys(%{$xSig_ph->{SrReg}})) != 1)
      {
        my $strRegs_s = join(", ", map("SR$_", sort(keys(%{$xSig_ph->{SrReg}}))));

        conf_process::Exit(
          "ERROR in configuration script of rba_Msc_ExtIfx:\n" .
          "\n" .
          "  Signal $strSig_s in PB config $ecucPbCfg_s contains a configuration restriction violation:\n" .
          "    The signal contains parallel connections of bits routed to different shift register parts\n" .
          "    which is currently not possible.\n" .
          "    Used shift register parts: $strRegs_s");
      }

      # get defining part of shift register to build register names below
      # -> at this point exactly one key is present due to above check
      $strSrReg_s = (keys(%{$xSig_ph->{SrReg}}))[0];

      # set DD register and value
      {
        my %xDd_ch =
        (
          L  => {Reg => "DD",  Offs => 0},
          LE => {Reg => "DDE", Offs => 0},
          H  => {Reg => "DD",  Offs => 16},
          HE => {Reg => "DDE", Offs => 16},
        );

        $xSig_ph->{DD}{Reg}  = $xDd_ch{$strSrReg_s}{Reg};
        $xSig_ph->{DD}{Mask} = ($xSig_ph->{SrReg}{$strSrReg_s} << $xDd_ch{$strSrReg_s}{Offs});
      }

      # set multiplexer register used by API rba_Msc_GetMux() and rba_Msc_SetMux()
      # -> additionally set value for DSDSx used below
      if ($xSig_ph->{Src} eq "GPIO")
      {
        # set used multiplexer register to none for DIO signals
        $xSig_ph->{MuxReg} = "none";

        # DSDSx value to select internal signal from DD (DDE)
        $xDsdsVal_s = 0;
      }
      else
      {
        # set used multiplexer register to the corresponding DSDS register for external signals (e.g. from GTM)
        $xSig_ph->{MuxReg} = "DSDS" . $strSrReg_s;

        # DSDSx value to select external signal (e.g. from GTM)
        # -> inverted externel signal is not supported as it is not available on JDP
        $xDsdsVal_s = 0xAAAAAAAA;
      }

      # initialize device specific masks and values if necessary
      $xDev_ph->{Mask}{DD}{$strSrReg_s}   = 0 if (!exists($xDev_ph->{Mask}{DD}{$strSrReg_s}));
      $xDev_ph->{Mask}{DSDS}{$strSrReg_s} = 0 if (!exists($xDev_ph->{Mask}{DSDS}{$strSrReg_s}));
      $xDev_ph->{Val}{Init}{$strSrReg_s}  = 0 if (!exists($xDev_ph->{Val}{Init}{$strSrReg_s}));
      $xDev_ph->{Val}{ShOff}{$strSrReg_s} = 0 if (!exists($xDev_ph->{Val}{ShOff}{$strSrReg_s}));

      # add signal specific masks to device specific masks
      $xDev_ph->{Mask}{DD}{$strSrReg_s}   |= $xSig_ph->{SrReg}{$strSrReg_s};
      $xDev_ph->{Mask}{DSDS}{$strSrReg_s} |= $xSig_ph->{Mask}{DSDS};
      $xDev_ph->{Val}{Init}{$strSrReg_s}  |= $xSig_ph->{Val}{Init};
      $xDev_ph->{Val}{ShOff}{$strSrReg_s} |= $xSig_ph->{Val}{ShOff};

      # add signal specific masks to HW unit specific masks
      # -> values are initialised in CmplHwUnitCfg()
      $xHwUnit_ph->{Mask}{DD}{$strSrReg_s}   |= $xSig_ph->{SrReg}{$strSrReg_s};
      $xHwUnit_ph->{Mask}{DSDS}{$strSrReg_s} |= $xSig_ph->{Mask}{DSDS};
      $xHwUnit_ph->{Val}{Init}{$strSrReg_s}  |= $xSig_ph->{Val}{Init};
      $xHwUnit_ph->{Val}{ShOff}{$strSrReg_s} |= $xSig_ph->{Val}{ShOff};
      $xHwUnit_ph->{Val}{DSDS}{$strSrReg_s}  |= ($xSig_ph->{Mask}{DSDS} & $xDsdsVal_s);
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
      my $xHwUnit_ph = $xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s};

      # add init values for signal related values and masks
      $xHwUnit_ph->{Mask}{DD}{L}    = 0;
      $xHwUnit_ph->{Mask}{DD}{LE}   = 0;
      $xHwUnit_ph->{Mask}{DD}{H}    = 0;
      $xHwUnit_ph->{Mask}{DD}{HE}   = 0;
      $xHwUnit_ph->{Mask}{DSDS}{L}  = 0;
      $xHwUnit_ph->{Mask}{DSDS}{LE} = 0;
      $xHwUnit_ph->{Mask}{DSDS}{H}  = 0;
      $xHwUnit_ph->{Mask}{DSDS}{HE} = 0;
      $xHwUnit_ph->{Val}{DSDS}{L}   = 0;
      $xHwUnit_ph->{Val}{DSDS}{LE}  = 0;
      $xHwUnit_ph->{Val}{DSDS}{H}   = 0;
      $xHwUnit_ph->{Val}{DSDS}{HE}  = 0;
      $xHwUnit_ph->{Val}{Init}{L}   = 0;
      $xHwUnit_ph->{Val}{Init}{LE}  = 0;
      $xHwUnit_ph->{Val}{Init}{H}   = 0;
      $xHwUnit_ph->{Val}{Init}{HE}  = 0;
      $xHwUnit_ph->{Val}{ShOff}{L}  = 0;
      $xHwUnit_ph->{Val}{ShOff}{LE} = 0;
      $xHwUnit_ph->{Val}{ShOff}{H}  = 0;
      $xHwUnit_ph->{Val}{ShOff}{HE} = 0;

      # add HW unit to HW unit config
      # -> required to look up the HW unit, in case a refernece to the HW unit config hash is passed on
      $xHwUnit_ph->{HwUnit} = $strHwUnit_s;

      # calculate module specific best baud rate
      $xHwUnit_ph->{BaudRate} = CalcBaudRate($xCfg_ph->{$ecucPbCfg_s}{HwUnits}{$strHwUnit_s}{BaudRateDes}, GetClk());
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

  # nothing to do for IFX
}



#-----------------------------------------------------------------------------------------------------------------------
# Calculate baud rate
#-----------------------------------------------------------------------------------------------------------------------
sub CalcBaudRate
{
  my $frqBaudRate_s = $_[0];
  my $frqSpb_s      = $_[1];

  #---------------------------------------------------------------------------------------------------------------------
  #
  # f_BR = f_Spb / (2 * (1024 - FDR.STEP))
  #
  # (1024 - FDR.STEP) = f_Spb / (2 * f_BR)
  #
  # FDR.STEP = 1024 - (f_Spb / (2 * f_BR))
  #
  # Only normal divider mode (FDR.DM = 1) may be used for MSC.
  #
  # To be on the save side the resulting baud rate must not be greater than the desired baud rate.
  #
  # The values stored in %xBestBaudRate_h (returned best baud rate configuration) are the actual values which can
  # be used directly to initialise the corresponding register.
  #---------------------------------------------------------------------------------------------------------------------

  my $frqDeMin_s = undef;
  my %xBestBaudRate_h = ();
  my $xStep_s;
  my $frqRes_s;
  my $frqDe_s;

  # calculate FDR.STEP for normal divider mode
  # -> ensure that the resulting baud rate is not higher than the desired baud rate
  #    -> a lower FDR.STEP value results in a lower baud rate
  #    -> use ceil to always get the higher substraction parameter if rounding is required
  $xStep_s  = 1024 - ceil($frqSpb_s / (2 * $frqBaudRate_s));

  # limit FDR.STEP to its physical boundaries (0 - 1023)(0 - 0x3FF)
  $xStep_s = 0    if ($xStep_s < 0);
  $xStep_s = 1023 if ($xStep_s > 1023);

  # calculate resulting frequency for normal divider mode
  $frqRes_s = $frqSpb_s / (2 * (1024 - $xStep_s));

  # calculate baud rate deviation
  $frqDe_s = $frqBaudRate_s - $frqRes_s;

  # set best baud rate
  # -> always use normal divider mode (DM = 1)
  %xBestBaudRate_h =
  (
    DM          => 1,
    STEP        => $xStep_s,
    BaudRateRes => $frqRes_s,
    BaudRateDe  => $frqDe_s,
  );

  return(\%xBestBaudRate_h);
}



#-----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#-----------------------------------------------------------------------------------------------------------------------
{
  1;
}
