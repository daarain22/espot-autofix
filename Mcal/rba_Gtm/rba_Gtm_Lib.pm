#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#
####################################################################################################
# The script provides library functions for all Perl scripts of component rba_Gtm
#
#
# Author: CDG-SMT/ESS2 - Geß
####################################################################################################
package rba_Gtm_Lib;
require Exporter;

use conf_process;
use strict;
use warnings;
use Data::Dumper;

#=======================================================================================================================
# validate 32 bit integer
#
# parameters: 0: raw integer (decimal or hex)
# return:     0: undef (if raw integer is invalid)
#                decimal value of given raw integer
#=======================================================================================================================
sub Get32BitIntgr
{
  my $xRawIntgr_s = $_[0];
  my $xIntgr_s = undef;

  # remove internal whitespaces
  $xRawIntgr_s =~ s/\s+//g;

  # get possible hex value
  if ($xRawIntgr_s =~ m/^0x([0-9a-f]{1,8})$/i)
  {
    $xIntgr_s = hex($1);
  }
  # get decimal value
  elsif ($xRawIntgr_s =~ m/^(\d+)$/)
  {
    $xIntgr_s = $1;
  }

  # check if 32bit range is exceeded
  if (defined($xIntgr_s) && ($xIntgr_s > 0xFFFFFFFF))
  {
    $xIntgr_s = undef;
  }

  return($xIntgr_s);
}

#---------------------------------------------------------------------------------------------------
# GetAruAddress: Returns the ARU address of a given GTM ressource
#
# Parameters:      [0]: GTM ressource, e.g. TIM0_CH7 or ATOM3_CH2
#                                      DPLL_CH15
#                                      BRC_CH3
#
# return: ARU address number.
#---------------------------------------------------------------------------------------------------
sub GetAruAddress($)
{
  my $xTimer_s = uc($_[0]);
  my $xType_s;
  my $numMod_s;
  my $numChan_s;
  my $xRet_s;
  my %adAruLut_h;

  # fill base address look-up table
  %adAruLut_h = ( TIM  => { Base => 0x001, Length =>  8 },
                  DPLL => { Base => 0x039, Length => 24 },
                  F2A  => { Base => 0x051, Length =>  8 },
                  FIFO => { Base => 0x051, Length =>  8 },
                  BRC  => { Base => 0x061, Length => 22 },
                  MCS  => { Base => 0x077, Length => 24 },
                  ATOM => { Base => 0x11F, Length =>  8 },
                );
  # three addresses need special treatment
  if ($xTimer_s =~ m/^ARU_/)
  {
    $xRet_s = 0x0   if ($xTimer_s eq "ARU_ACCESS");
    $xRet_s = 0x1FE if ($xTimer_s eq "ARU_EMPTY_ADDR");
    $xRet_s = 0x1FF if ($xTimer_s eq "ARU_FULL_ADDR");
  }
  else
  {
    # extract necessary info: source type, source index and sub- (or channel-) index
    # input e.g.: TIM2_CH6 results in $1=TIM, $2=2 and $3=6
    $xTimer_s  =~ m/^(\D+|\D\d\D)(\d*)_\D+(\d+)$/;
    $xType_s   = $1;
    $numMod_s  = $2;
    $numChan_s = $3;
    # special treatment for DPLL and BRC ($numMod_s not present in this case)
    $numMod_s = 0 if ($numMod_s eq "");
    # calculate ARU address
    $xRet_s =   $adAruLut_h{$xType_s}{Base}
              + ($numMod_s * $adAruLut_h{$xType_s}{Length})
              + $numChan_s;
  }
  return $xRet_s;
}

# GetCpuType() returns the MCU provided CPU type information
sub GetCpuType
{
  my $xMcu_ph;
  my %xCpuType_h;
  $xMcu_ph = conf_process::Pop("Mcu");

  # read Mcu information and fill hash
  #define MCU_RB_MACHINE_FAM             MCU_RB_IFX_UC1
  #define MCU_RB_MACHINE_TYPE            MCU_RB_IFX_UC1_DEV3
  #define MCU_RB_MACHINE_SUBTYPE         MCU_RB_IFX_UC1_DEV3_PRE
  $xCpuType_h{FullString} = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};
  $xCpuType_h{Family}     = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
  $xCpuType_h{Device}     = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineDev}{content};
  $xCpuType_h{Type}       = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};
  $xCpuType_h{SubType}    = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};

#  if ($xCpuType_h{Device} eq "MCU_RB_ST_UC1_DEV3PLUS_ALL" )
#  {
#    $xCpuType_h{FullString} = "MCU_RB_JDP_UC1_DEV3_C2_BGA_292";
#    $xCpuType_h{Family}     = "MCU_RB_JDP_UC1";
#    $xCpuType_h{Device}     = "MCU_RB_JDP_UC1_DEV3_ALL";
#    $xCpuType_h{Type}       = "MCU_RB_JDP_UC1_DEV3_C2";
#    $xCpuType_h{SubType}    = "MCU_RB_JDP_UC1_DEV3_C2_BGA_292";
#  }

#  # treat IFX Dev3 B as IFX Dev3 A
#  if (  ( $xCpuType_h{Type} eq "MCU_RB_IFX_UC1_DEV3_B" )
#  {
#    $xCpuType_h{Type}       = "MCU_RB_IFX_UC1_DEV3";
#    $xCpuType_h{SubType}    = "MCU_RB_IFX_UC1_DEV3_LQFP";
#    $xCpuType_h{FullString} = "MCU_RB_IFX_UC1_DEV3_LQFP";
#  }
  # return complete hash
  return %xCpuType_h;
}


# GetNum is used to extract a number from a string (i.e removes all non-number characters)
sub GetNum ($)
{
  my $xString_s = $_[0];
  $xString_s =~ s/\D+//g;
  return $xString_s;
}


#---------------------------------------------------------------------------------------------------
# GetPbVarForPush: Returns the reqired short name string when pushing to another module
#
# Parameters:      [0]: target module name, currently supported: Mcu, Port, rba_Gtm, rba_Dma
#                  [1]: __KEY short name of own module including Pb variant,
#                       here always rba_Gtm_Config_abc with abc = post build variant
#
# return: Hash containing all output registers pre-filled with 0x0.
#---------------------------------------------------------------------------------------------------
sub GetPbVarForPush
{
  my $xTarget_s = $_[0];
  my $xPbVar_s  = $_[1];
  my %xPbString_h;
  my $xReturn_s;

  %xPbString_h = (
                   Dio     => "DioConfig",
                   Mcu     => "McuModuleConfiguration",
                   Port    => "PortConfigSet",
                   rba_Dma => "rba_Dma_Cfg",
                   rba_Gtm => "rba_Gtm_Config",
                 );
  # get multiple container name of target package
  $xReturn_s = $xPbString_h{$xTarget_s};
  # match Pb variant extention, must be something like '_4Cyl'
  $xPbVar_s =~ m/^rba_Gtm_Config(.*)$/;
  # attach extention to target packet name
  $xReturn_s .= $1;

  return $xReturn_s;
}

#-------------------------------------------------------------------------------------------------
# Get Sys clock
# -> for GTM the used clock is f_GTM
#-------------------------------------------------------------------------------------------------
sub GetSysClk
{
  my $ecucMcu_ph;
  my $frqSpb_s = undef;

  # get MCU hash
  $ecucMcu_ph = conf_process::Pop("Mcu");

  # get f_GTM
  foreach my $ecucPbCfg_ph (@{$ecucMcu_ph->{McuModuleConfiguration}})
  {
    foreach my $ecucMcuClkCfg_ph (@{$ecucPbCfg_ph->{McuClockSettingConfig}})
    {
      foreach my $ecucMcuClkRefPnt_ph (@{$ecucMcuClkCfg_ph->{McuClockReferencePoint}})
      {
        if ($ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} eq "F_GTM")
        {
          if (defined($frqSpb_s))
          {
            if ($frqSpb_s != $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content})
            {
              conf_process::Exit("ERROR in configuration script of rba_Gtm:\n" .
                                 "\n" .
                                 "  Found differing configurations of F_GTM in MCU clock configuration.\n" .
                                 "  rba_Gtm currently only supports one F_GTM setting accross all Pb variants.");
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
    conf_process::Exit("ERROR in configuration script of rba_Gtm:\n" .
                       "\n" .
                       "  Could not find configuration of F_GTM in MCU clock configuration.");
  }

  return($frqSpb_s);
}


# RmWs: returns given string after removing whitespaces from it
sub RmWs ($)
{
  my $xString_s = $_[0];
  $xString_s  =~ s/\s+//g;
  return $xString_s;
}

####################################################################################################
# Anonymous function
####################################################################################################
{
  1;
}
