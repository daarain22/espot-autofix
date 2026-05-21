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
    Machine_Name                  => 'JDP',
    Init                          => 'rba_AdcDsJdp_Init(ConfigPtr)',
    DeInit                        => 'rba_AdcDsJdp_DeInit()',
    SetInputSignal                => 'rba_AdcDsJdp_SetInputSignal(Unit, Signal, Ref)',
    SetModulatorClockDivider      => 'rba_AdcDsJdp_SetModulatorClockDivider(Unit, Divider)',
    SetGain                       => 'rba_AdcDsJdp_SetGain(Unit, Gain)',
    SetMuxChannel                 => 'rba_AdcDsJdp_SetMuxChannel(Unit, Channel)',
    SetFilterParameters           => 'rba_AdcDsJdp_SetFilterParameters(Unit, FilterPtr)',
    EnableUnit                    => 'rba_AdcDsJdp_EnableUnit(Unit)',
    DisableUnit                   => 'rba_AdcDsJdp_DisableUnit(Unit)',
    RestartUnit                   => 'rba_AdcDsJdp_RestartUnit(Unit)',
    GetDifferentialSignalPolarity => 'rba_AdcDsJdp_GetDifferentialSignalPolarity(Unit)',
    GetOutputSettlingDelay        => 'rba_AdcDsJdp_GetOutputSettlingDelay(Unit)',
    GetOutputSampleTime           => 'rba_AdcDsJdp_GetOutputSampleTime(Unit)',
    GetAndResetLastError          => 'rba_AdcDsJdp_GetAndResetLastError(Unit)',
    GetWritePointerOffset         => 'rba_AdcDsJdp_GetWritePointerOffset(Unit)',
    StartNewCycle                 => 'rba_AdcDsJdp_StartNewCycle(Unit)',
    FinalizeLastCycle             => 'rba_AdcDsJdp_FinalizeLastCycle(Unit)',
    IsCycleCounterOverflow        => 'rba_AdcDsJdp_IsCycleCounterOverflow(Unit)',
    ClearCycleCounterOverflow     => 'rba_AdcDsJdp_ClearCycleCounterOverflow(Unit)',
    CalibrateGainAndOffset        => 'rba_AdcDsJdp_CalibrateGainAndOffset(Unit)',
    GetGainCorrectionFactor       => 'rba_AdcDsJdp_GetGainCorrectionFactor(Unit)',
    GetImprovedGainCorrFactor     => 'rba_AdcDsJdp_GetImprovedGainCorrectionFactor(Unit)',
    GetOffsetCorrection           => 'rba_AdcDsJdp_GetOffsetCorrection(Unit)',
    GetState                      => 'rba_AdcDsJdp_GetState(Unit)',
    GetCalibrationState           => 'rba_AdcDsJdp_GetCalibrationState(Unit)',
    InitCheck                     => 'rba_AdcDsJdp_InitCheck(ConfigPtr)',
    ClockShortName                => 'F_PLL0',
    OutputSampleRateSelect        => { OSR_333_33kHz => {ModClk => '0', DecRate =>  24},
                                       OSR_250_00kHz => {ModClk => '0', DecRate =>  32},
                                       OSR_200_00kHz => {ModClk => '0', DecRate =>  40},
                                       OSR_166_67kHz => {ModClk => '0', DecRate =>  48},
                                       OSR_142_86kHz => {ModClk => '0', DecRate =>  56},
                                       OSR_125_00kHz => {ModClk => '0', DecRate =>  64},
                                       OSR_111_11kHz => {ModClk => '0', DecRate =>  72},
                                       OSR_100_00kHz => {ModClk => '0', DecRate =>  80},
                                       OSR_90_91kHz  => {ModClk => '0', DecRate =>  88},
                                       OSR_83_33kHz  => {ModClk => '0', DecRate =>  96},
                                       OSR_71_43kHz  => {ModClk => '0', DecRate => 112},
                                       OSR_62_50kHz  => {ModClk => '0', DecRate => 128},
                                       OSR_55_56kHz  => {ModClk => '0', DecRate => 144},
                                       OSR_50_00kHz  => {ModClk => '0', DecRate => 160},
                                       OSR_45_45kHz  => {ModClk => '0', DecRate => 176},
                                       OSR_41_67kHz  => {ModClk => '0', DecRate => 192},
                                       OSR_35_71kHz  => {ModClk => '0', DecRate => 224},
                                       OSR_31_25kHz  => {ModClk => '0', DecRate => 256}},
    FrequencytoClockSetting       => { 400000000 => 25,
                                        80000000 =>  5},
    MSCR                          => { 'PB_00' => '16',     #DS1-P0
                                       'PB_01' => '17',     #DS1-N0
                                       'PB_02' => '18',     #DS0-P0
                                       'PB_03' => '19',     #DS0-N0
                                       'PB_06' => '22',     #DS2-P0
                                       'PB_07' => '23',     #DS2-N0
                                       'PB_12' => '28',     #DS3-P0
                                       'PB_13' => '29',     #DS3-N0
                                       'PB_14' => '30',     #DS3-P1
                                       'PB_15' => '31',     #DS3-N1
                                       'PC_00' => '32',     #DS5-P0
                                       'PC_01' => '33',     #DS5-N0
                                       'PD_13' => '61',     #DS4-N0
                                       'PE_03' => '67',     #DS4-P0
                                       'PG_01' => '97',     #DS3-N3
                                       'PG_02' => '98',     #DS3-P3
                                       'PG_03' => '99',     #DS3-N2
                                       'PG_04' => '100',    #DS3-P2
                                       'PG_05' => '101',    #DS2-N1
                                       'PG_06' => '102',    #DS2-P1
                                       'PR_02' => '243',    #DS6-P0
                                       'PR_03' => '244',    #DS6-N0
                                       'PR_04' => '245',    #DS6-P1
                                       'PR_05' => '246',    #DS6-N1
                                       'PR_08' => '249',    #DS7-P0
                                       'PR_09' => '250',    #DS7-N0
                                       'PR_12' => '253',    #DS8-P0
                                       'PR_13' => '254',    #DS8-N0
                                       'PR_14' => '255',    #DS9-P0
                                       'PR_15' => '256',    #DS9-N0
                                       'PY_00' => '336',    #DS7-P1
                                       'PY_01' => '337'},   #DS7-N1
    UnitNumber                    => 6,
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
