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
package rba_AdcDs_UcMachineInfo;
use strict;
use warnings;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# rba_AdcDs_Get_uCInfo: Subroutine to read micro controller specific values
#
# Parameters:
# none
#----------------------------------------------------------------------------------------------------------------------
sub rba_AdcDs_Get_uCInfo
{
  my %AdcDsSuprtMachineType_ch =
  (
    Machine_Name                  => 'IFX',
    Init                          => 'rba_AdcDsIfx_Init(ConfigPtr)',
    DeInit                        => 'rba_AdcDsIfx_DeInit()',
    SetInputSignal                => 'rba_AdcDsIfx_SetInputSignal(Unit, Signal, Ref)',
    SetModulatorClockDivider      => 'rba_AdcDsIfx_SetModulatorClockDivider(Unit, Divider)',
    SetGain                       => 'rba_AdcDsIfx_SetGain(Unit, Gain)',
    SetMuxChannel                 => 'rba_AdcDsIfx_SetMuxChannel(Unit, Channel)',
    SetFilterParameters           => 'rba_AdcDsIfx_SetFilterParameters(Unit, FilterPtr)',
    EnableUnit                    => 'rba_AdcDsIfx_EnableUnit(Unit)',
    DisableUnit                   => 'rba_AdcDsIfx_DisableUnit(Unit)',
    RestartUnit                   => 'rba_AdcDsIfx_RestartUnit(Unit)',
    GetDifferentialSignalPolarity => 'rba_AdcDsIfx_GetDifferentialSignalPolarity(Unit)',
    GetOutputSettlingDelay        => 'rba_AdcDsIfx_GetOutputSettlingDelay(Unit)',
    GetOutputSampleTime           => 'rba_AdcDsIfx_GetOutputSampleTime(Unit)',
    GetAndResetLastError          => 'rba_AdcDsIfx_GetAndResetLastError(Unit)',
    GetWritePointerOffset         => 'rba_AdcDsIfx_GetWritePointerOffset(Unit)',
    StartNewCycle                 => 'rba_AdcDsIfx_StartNewCycle(Unit)',
    FinalizeLastCycle             => 'rba_AdcDsIfx_FinalizeLastCycle(Unit)',
    IsCycleCounterOverflow        => 'rba_AdcDsIfx_IsCycleCounterOverflow(Unit)',
    ClearCycleCounterOverflow     => 'rba_AdcDsIfx_ClearCycleCounterOverflow(Unit)',
    CalibrateGainAndOffset        => 'rba_AdcDsIfx_CalibrateGainAndOffset(Unit)',
    GetGainCorrectionFactor       => 'rba_AdcDsIfx_GetGainCorrectionFactor(Unit)',
    GetImprovedGainCorrFactor     => 'rba_AdcDsIfx_GetImprovedGainCorrectionFactor(Unit)',
    GetOffsetCorrection           => 'rba_AdcDsIfx_GetOffsetCorrection(Unit)',
    GetState                      => 'rba_AdcDsIfx_GetState(Unit)',
    GetCalibrationState           => 'rba_AdcDsIfx_GetCalibrationState(Unit)',
    InitCheck                     => 'rba_AdcDsIfx_InitCheck(ConfigPtr)',
    ClockShortName                => 'F_SPB',
    OutputSampleRateSelect        => { OSR_333_33kHz => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate =>  60},
                                       OSR_250_00kHz => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate =>  80},
                                       OSR_200_00kHz => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 100},
                                       OSR_166_67kHz => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 120},
                                       OSR_142_86kHz => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 140},
                                       OSR_125_00kHz => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 160},
                                       OSR_111_11kHz => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 180},
                                       OSR_100_00kHz => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 200},
                                       OSR_90_91kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 220},
                                       OSR_83_33kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 240},
                                       OSR_71_43kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 280},
                                       OSR_62_50kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 320},
                                       OSR_55_56kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 360},
                                       OSR_50_00kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 400},
                                       OSR_45_45kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 440},
                                       OSR_41_67kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_4', DecRate => 480},
                                       OSR_35_71kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_8', DecRate => 280},
                                       OSR_31_25kHz  => {ModClk => 'RBA_ADCDSIFX_MCLK_DIV_8', DecRate => 320}},
    PortConnection                => { 'Unit0_Ch0' => 'AN02',      #DS0-P0
                                       'Unit0_Ch1' => 'AN03',      #DS0-N0
                                       'Unit1_Ch0' => 'AN00',      #DS1-P0
                                       'Unit1_Ch1' => 'AN01',      #DS1-N0
                                       'Unit2_Ch0' => 'AN20',      #DS2-P0
                                       'Unit2_Ch1' => 'AN21',      #DS2-N0
                                       'Unit2_Ch2' => 'P40_00',    #DS2-P1
                                       'Unit2_Ch3' => 'P40_01',    #DS2-N1
                                       'Unit3_Ch0' => 'P40_06',    #DS3-P0
                                       'Unit3_Ch1' => 'P40_07',    #DS3-N0
                                       'Unit3_Ch2' => 'P40_08',    #DS3-P1
                                       'Unit3_Ch3' => 'P40_09',    #DS3-N1
                                       'Unit3_Ch4' => 'AN44',      #DS3-P2
                                       'Unit3_Ch5' => 'AN45',      #DS3-N2
                                       'Unit3_Ch6' => 'AN46',      #DS3-P3
                                       'Unit3_Ch7' => 'AN47',      #DS3-N3
                                       'Unit4_Ch0' => 'P00_08',    #DS4-P0
                                       'Unit4_Ch1' => 'P00_07',    #DS4-N0
                                       'Unit5_Ch0' => 'P00_02',    #DS5-P0
                                       'Unit5_Ch1' => 'P00_01' }   #DS5-N0
  );

  return \%AdcDsSuprtMachineType_ch;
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
