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
    Machine_Name                => 'IFX',
    Init                        => 'rba_AdcIfx_Init(ConfigPtr)',
    SetupResultBuffer           => '(void)(0)',
    DeInit                      => 'rba_AdcIfx_DeInit()',
    StartGroupConversion        => 'rba_AdcIfx_StartGroupConversion(Group)',
    StopGroupConversion         => 'rba_AdcIfx_StopGroupConversion(Group)',
    ReadGroup                   => '(void)(0)',
    EnableHardwareTrigger       => 'rba_AdcIfx_EnableHardwareTrigger(Group)',
    DisableHardwareTrigger      => 'rba_AdcIfx_DisableHardwareTrigger(Group)',
    EnableGroupNotification     => '(void)(0)',
    DisableGroupNotification    => '(void)(0)',
    GetGroupStatus              => '(void)(0)',
    GetStreamLastPointer        => 'rba_AdcIfx_GetStreamLastPointer(Group,PtrToSamplePtr)',
    StartForceLow               => 'rba_AdcIfx_StartForceLow(Signal)',
    StopForceLow                => 'rba_AdcIfx_StopForceLow()',
    GetSafetyCheckResult        => 'rba_AdcIfx_GetSafetyCheckResult()',
    SetChannelConversion        => 'rba_AdcIfx_SetChannelConversion(SigRefPtr,Val)',
    SetupDmaChannel             => 'rba_AdcIfx_SetupDmaChannel(SigNum,Val)',
    SetMuxBufferAddresses       => 'rba_AdcIfx_Prv_SetMuxBufferAddresses(Group)',
    MuxUsedMax                  => '8',
    MuxPortNames                => [  ['P00P06_EMUX10','P00P07_EMUX11','P00P08_EMUX12'],
                                      ['P02P06_EMUX00','P02P07_EMUX01','P02P08_EMUX02'],
                                      ['P33P01_EMUX02','P33P02_EMUX01','P33P03_EMUX00'],
                                      ['P33P04_EMUX12','P33P05_EMUX11','P33P06_EMUX10'] ],
    MuxChannels2DmaChannels     => { '0' => '0',
                                     '1' => '1',
                                     '2' => '2',
                                     '3' => '4',
                                     '4' => '4',
                                     '5' => '8',
                                     '6' => '8',
                                     '7' => '8',
                                     '8' => '8' },
    DmaChannelList              => ['rba_AdcIfx_Mux0'],
    PortGrp2MuxController       => { 'PORT_GRP_0' => '1',
                                     'PORT_GRP_1' => '0',
                                     'PORT_GRP_2' => '0',
                                     'PORT_GRP_3' => '1',
                                     'MUX_0'      => '0',
                                     'MUX_1'      => '1' },
    MuxControlPortGroups        => ['ADC_PRV_EMUX1_P0',
                                    'ADC_PRV_EMUX0_P0',
                                    'ADC_PRV_EMUX0_P1',
                                    'ADC_PRV_EMUX1_P1'],
    NumHwUnits                  => '8',
    NumChannelsPerUnit          => '8',
    UnitIndex                   => { '0' => '0',
                                     '1' => '1',
                                     '2' => '2',
                                     '3' => '3',
                                     '4' => '4',
                                     '5' => '5',
                                     '6' => '6',
                                     '7' => '7',
                                     'B' => '100'},
    ClockShortName              => 'F_SPB',
    FrequencyMin                => '2000000',
    FrequencyMax                => '20000000',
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
