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
# $Generated_:$
#************************************************************************
#
# $UniqueName:$
# $Component_:$
#
#
#************************************************************************
#</RBHead>

package Adc_UcMachineInfo;
use strict;
use warnings;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# Adc_Get_uCInfo: Subroutine to read micro controller specific values
#
# Parameters:
# none
#----------------------------------------------------------------------------------------------------------------------
sub Adc_Get_uCInfo
{
  my %AdcSuprtMachineType_ch =
  (
    Machine_Name                => 'JDP',
    Init                        => 'rba_AdcJdp_Init(ConfigPtr)',
    SetupResultBuffer           => '(void)(0)',
    DeInit                      => 'rba_AdcJdp_DeInit()',
    StartGroupConversion        => 'rba_AdcJdp_StartGroupConversion(Group)',
    StopGroupConversion         => 'rba_AdcJdp_StopGroupConversion(Group)',
    ReadGroup                   => '(void)(0)',
    EnableHardwareTrigger       => 'rba_AdcJdp_EnableHardwareTrigger(Group)',
    DisableHardwareTrigger      => 'rba_AdcJdp_DisableHardwareTrigger(Group)',
    EnableGroupNotification     => '(void)(0)',
    DisableGroupNotification    => '(void)(0)',
    GetGroupStatus              => '(void)(0)',
    GetStreamLastPointer        => 'rba_AdcJdp_GetStreamLastPointer(Group,PtrToSamplePtr)',
    StartForceLow               => 'rba_AdcJdp_StartForceLow(Signal)',
    StopForceLow                => 'rba_AdcJdp_StopForceLow()',
    GetSafetyCheckResult        => 'rba_AdcJdp_GetSafetyCheckResult()',
    SetChannelConversion        => 'rba_AdcJdp_SetChannelConversion(SigRefPtr,Val)',
    SetupDmaChannel             => 'rba_AdcJdp_SetupDmaChannel(SigNum,Val)',
    SetMuxBufferAddresses       => 'rba_AdcJdp_Prv_SetMuxBufferAddresses(Group)',
    MuxUsedMax                  => '8',
    MuxPortNames                => [  ['ADC_CFG_EMUXPORT_PD_12','ADC_CFG_EMUXPORT_PD_13','ADC_CFG_EMUXPORT_PE_3'], # do not change due to IFX/JDP/ST compatibility
                                      ['ADC_CFG_EMUXPORT_PC_5','ADC_CFG_EMUXPORT_PC_4','ADC_CFG_EMUXPORT_PC_3'],
                                      ['ADC_CFG_EMUXPORT_PI_10','ADC_CFG_EMUXPORT_PI_11','ADC_CFG_EMUXPORT_PI_12'] ],
#   MSCR_predefined             => [  ['60','61','67'], # do not change due to IFX/JDP/ST compatibility
#                                     ['35','36','37'],
#                                     ['138','139','140'] ],
    MSCR                        => { 'ADC_CFG_EMUXPORT_PC_3'  => '35',
                                     'ADC_CFG_EMUXPORT_PC_4'  => '36',
                                     'ADC_CFG_EMUXPORT_PC_5'  => '37',
                                     'ADC_CFG_EMUXPORT_PD_12' => '60',
                                     'ADC_CFG_EMUXPORT_PD_13' => '61',
                                     'ADC_CFG_EMUXPORT_PE_3'  => '67',
                                     'ADC_CFG_EMUXPORT_PI_10' => '138',
                                     'ADC_CFG_EMUXPORT_PI_11' => '139',
                                     'ADC_CFG_EMUXPORT_PI_12' => '140' },
    PortGrp2MuxController       => { 'PORT_GRP_0' => '0',
                                     'PORT_GRP_1' => '0',
                                     'PORT_GRP_2' => '0',
                                     'MUX_0'      => '0' },
    MuxControlPortGroups        => ['ADC_PRV_EMUX0_P1',# do not change due to IFX/JDP/ST compatibility
                                    'ADC_PRV_EMUX0_P0',
                                    'ADC_PRV_EMUX0_P2'],
    NumHwUnits                  => '8',
    NumChannelsPerUnit          => '8',
    UnitIndex                   => { '0' => '0',
                                     '1' => '1',
                                     '2' => '2',
                                     '3' => '3',
                                     '4' => '4',
                                     'B' => '5',
                                     '6' => '6',
                                     '7' => '7' },
    ClockShortName              => 'F_PLL0',
    FrequencyMin                => '7500000',
    FrequencyMax                => '14600000',
  );

  return \%AdcSuprtMachineType_ch;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}

#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
