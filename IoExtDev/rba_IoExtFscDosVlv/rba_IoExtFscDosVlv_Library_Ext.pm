#! /usr/bin/perl -w
####################################################################################################
#   __   __   ___  ___
#  /_ / /  / /__  /    /__ /
# /__/ /__/ __ / /__  /   /
#
# ROBERT BOSCH GMBH
# STUTTGART
#
# Alle Rechte vorbehalten - All rights reserved
####################################################################################################

package rba_IoExtFscDosVlv_Library;

use conf_process;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
#
# GetDefaultConfig
#
# This routine initialises the given hash ref $cfg_ph with all settings required by a config set
#
####################################################################################################
sub GetDefaultConfig
{
  my $cfg_ph = $_[0];

  # global limits:
  $cfg_ph->{MAX_CH_PER_DEV}           = 3;    # eMGS device has max 3 channels
  $cfg_ph->{MAX_CFG_SET}              = 256;  # c code uses uint8 as index
  $cfg_ph->{MAX_DEVS}                 = 8;    # see c function rba_IoExtFscDosVlv_GetCErr
  $cfg_ph->{SEQ_PER_CH}               = 2;    # eMGS device has 2 seq per channel

  # general stuff:
  $cfg_ph->{COMP_CC} =                 "rba_IoExtFscDosVlv";            # CamelCase
  $cfg_ph->{COMP_SH} =                 "DosVlv";                        # ShortName
  $cfg_ph->{COMP_UC} =                 uc($cfg_ph->{COMP_CC});          # UPPERCASE
  $cfg_ph->{COMP_LC} =                 lc($cfg_ph->{COMP_CC});          # lowercase
  $cfg_ph->{SRV_CC} =                  "rba_IoExtFscSrv";               # CamelCase
  $cfg_ph->{IOSIG_CC} =                "rba_IoSigFsc";                  # CamelCase
  $cfg_ph->{IOSIG_UC} =                uc($cfg_ph->{IOSIG_CC});         # UPPERCASE
  $cfg_ph->{SIGNAL_PFX} =              uc($cfg_ph->{COMP_SH});          # Prefix for signals
  $cfg_ph->{CFG_NULL_PTR} =            "NULL_PTR";

  # filenames FN_
  $cfg_ph->{FN_MYSELF} =               $cfg_ph->{COMP_CC}."_Process.pm";
  $cfg_ph->{FN_SPIMETHOD_H} =          $cfg_ph->{COMP_CC}.".h";
  $cfg_ph->{FN_HASH_INPUT} =           $cfg_ph->{COMP_CC}."_Input.txt";
  $cfg_ph->{FN_HASH_CONFIG} =          $cfg_ph->{COMP_CC}."_Config.txt";
  $cfg_ph->{FN_HASH_OUTPUT} =          $cfg_ph->{COMP_CC}."_Output.txt";
  $cfg_ph->{FN_REPORT} =               $cfg_ph->{COMP_CC}."_Report.txt";
  $cfg_ph->{FN_CFG_C} =                $cfg_ph->{COMP_CC}."_Cfg.c";
  $cfg_ph->{FN_CFG_H} =                $cfg_ph->{COMP_CC}."_Cfg.h";
  $cfg_ph->{FN_PBCFG_C} =              $cfg_ph->{COMP_CC}."_PBcfg.c";
  $cfg_ph->{FN_PBCFG_H} =              $cfg_ph->{COMP_CC}."_PBcfg.h";

  # Microcode parts
  $cfg_ph->{UCODE_PARTS} =
  {
    LEADIN => { FILE  => $cfg_ph->{COMP_CC}."_UcLeadIn.ct", ENTRY => undef                 },
    MAIN =>   { FILE  => $cfg_ph->{COMP_CC}."_UcMain.ct",   ENTRY => "FscDosVlv_Main"      },
    DIAG =>   { FILE  => $cfg_ph->{COMP_CC}."_UcDiag.ct",   ENTRY => "FscDosVlv_ISR_ADiag" },
    ERROR =>  { FILE  => $cfg_ph->{COMP_CC}."_UcError.ct",  ENTRY => "FscDosVlv_ISR_Error" },
    SW    =>  { FILE  => $cfg_ph->{COMP_CC}."_UcSw.ct",     ENTRY => "FscDosVlv_ISR_SW"    },
  };

  # SPI methods
  $cfg_ph->{SPI_METHODS} =
  {
    # spi methods - pushed per signal:
    M_GETSTATUSREG => { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufGetStatusReg_au16[%d]",
                        M_CBK    => $cfg_ph->{COMP_CC}."_GetStatusRegCbk",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}."%d_GETSTATUSREG",
                        M_COUNT  => 1,
                        M_DIR    => "read",
                        M_TYPE   => "m_type_sig" },
    M_SETSIGNALPARA =>{ M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufSetSignalPara_au16[%d]",
                        M_CBK    => $cfg_ph->{COMP_CC}."_SetSignalParaCbk",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}."%d_SETSIGNALPARA",
                        M_COUNT  => 1,
                        M_DIR    => "write",
                        M_TYPE   => "m_type_sig" },
    M_GETSIGNALPARA =>{ M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufGetSignalPara_au16[%d]",
                        M_CBK    => $cfg_ph->{COMP_CC}."_GetSignalParaCbk",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}."%d_GETSIGNALPARA",
                        M_COUNT  => 1,
                        M_DIR    => "read",
                        M_TYPE   => "m_type_sig" },
    M_SETSIGNALDSET =>{ M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufSetSignalDSet_ast[%d]",
                        M_CBK    => $cfg_ph->{COMP_CC}."_SetSignalDSetCbk",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}."%d_SETDSET",
                        M_COUNT  => undef,
                        M_DIR    => "write",
                        M_TYPE   => "m_type_sig_dset" },
    M_GETSIGNALDSET =>{ M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufGetSignalDSet_ast[%d]",
                        M_CBK    => $cfg_ph->{COMP_CC}."_GetSignalDSetCbk",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}."%d_GETDSET",
                        M_COUNT  => undef,
                        M_DIR    => "read",
                        M_TYPE   => "m_type_sig_dset" },
    M_DRAMINIT =>     { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufDRamInit_au16[%d]",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}."%d_INITDRAM",
                        M_COUNT  => undef,
                        M_DIR    => "write",
                        M_TYPE   => "m_type_dram_init" },
  };

  # prefix used by srv for spi methods and register defines
  $cfg_ph->{CFG_SRV_PFX} =              "RBA_IOEXTFSCSRV_";
  $cfg_ph->{CFG_SRV_SPIMETH_PFX} =      $cfg_ph->{CFG_SRV_PFX}."METHODID_";
  $cfg_ph->{CFG_SRV_REGISTER_PFX} =     $cfg_ph->{CFG_SRV_PFX}."REGADDR_";
  $cfg_ph->{CFG_SRV_DRAMBASE_FRM} =     $cfg_ph->{CFG_SRV_PFX}."DRAMBASE_%s_%s%s";      # DRAMBASE_DosVlv_DEVCH_CFGSETPOSTFIX

  $cfg_ph->{ARRDEF_DOSVLV_SIGNAL_INFO_ARRAY} = "static const $cfg_ph->{COMP_CC}_xSignalInfo_tst $cfg_ph->{COMP_CC}_xSignalInfo_cast [$cfg_ph->{COMP_UC}_NUM_SIGNALS] = ";
  $cfg_ph->{ARRDEF_DOSVLV_DRAM_INIT_CONTENT_ARRAY} = "static const uint16 $cfg_ph->{COMP_CC}_xInitDRamSig%d_cau16 [%d] = ";
  $cfg_ph->{ARRDEF_DOSVLV_XPARAINFO_ARRAY} = "static const $cfg_ph->{COMP_CC}_ParaInfo_tst $cfg_ph->{COMP_CC}_xParaInfoSig%d_cast [$cfg_ph->{COMP_UC}_NUM_PARA] = ";
  $cfg_ph->{ARRDEF_DOSVLV_XPARACONST_ARRAY} = "static const sint32 $cfg_ph->{COMP_CC}_xParaConstSig%d_cas32 [$cfg_ph->{COMP_UC}_NUM_PARA_CONST_%d] = ";
  $cfg_ph->{ARRDEF_DOSVLV_XPARAVARGRPADDR_ARRAY} = "static const uint8 $cfg_ph->{COMP_CC}_xParaVarGrpAddrSig%d_cau8 [$cfg_ph->{COMP_UC}_NUM_PARA_VARGRP_%d] = ";
  $cfg_ph->{ARRDEF_DOSVLV_XPARAVARADDR_ARRAY} = "static const uint8 $cfg_ph->{COMP_CC}_xParaVarAddrSig%d_cau8 [$cfg_ph->{COMP_UC}_NUM_PARA_VAR_%d] = ";
  $cfg_ph->{ARRDEF_DOSVLV_XPARACBK_ARRAY} = "static const $cfg_ph->{COMP_CC}_ParaCbk_tpfct $cfg_ph->{COMP_CC}_xParaCbk_catpfct [$cfg_ph->{COMP_UC}_NUM_PARA_CBK] = ";

  # Converter rules for push data
  $cfg_ph->{PUSH_DATA_CONV} =
  {
    CurrCompGain => "number_to_enum_literal",
    DriverSlewFalling => "number_to_enum_literal",
    DriverSlewRising => "number_to_enum_literal",
    DriverThresholdVsrc => "number_to_enum_literal",
    DriverThresholdVds => "number_to_enum_literal",
    OaGain => "number_to_enum_literal",
    OaPairGain => "number_to_enum_literal"
  };

  $cfg_ph->{CONV_ARBOOL} = {
    '1'     => 'STD_ON',
    'true'  => 'STD_ON',
    'True'  => 'STD_ON',
    'TRUE'  => 'STD_ON',
    '0'     => 'STD_OFF',
    'false' => 'STD_OFF',
    'False' => 'STD_OFF',
    'FALSE' => 'STD_OFF',
  };#

  # CONV_VDSREFHS used for hsX_output_config_register init via rba_IoExtFscSrv
  $cfg_ph->{CONV_VDSREFHS} = {
    'VBoost'   => 'VBatt',
    'VBatt'    => 'VBatt',
    'Drain_HS' => 'HS',
  };

  # CONV_VDSREFHS_UC used for VBatt / VBoost selection via microcode command selfbk
  $cfg_ph->{CONV_VDSREFHS_UC} = {
    'VBoost'   => 'boost',
    'VBatt'    => 'bat',
    'Drain_HS' => 'bat',
  };

  ##################################################################
  # Target of all following arrays is $cfg_ph->{LOC_PARA_IN}
  # The splitting in different arrays is only done to enhance
  # readability, because the scope is changing for each target
  #

  ##################################################################
  # Array 1
  # Parameters from EcuCValues / ConfHash / BCT (= Bosch Configuration Framework)
  # Configuration data received by push-data from BCT/Autosar Workbench
  #
  # Columns:
  # IMPORTANCE => configuration via BCT mandatory or optional
  # CONFTYPE => which update type is allowed by configuration? ct_const, ct_varconst, ct_var, ct_other (neither VARIABLE nor CONST), ct_ignore (configuration of parameter will be ignored)
  # TARGET => ta_dram,ta_cdefine(c only),ta_ucdefine(microcode only),ta_define(c+microcode),ta_none(perl internal value),undef(will be mapped by locator depending on configured CATEGORY)
  # INTERFACE => if_var (c interface for CATEGORY VAR+CATEGORY CONST parameters),if_config (c interface for non-BCT-parameters),if_none (there is no c-interface)
  #           => if_int (stored in C array but no interface), if_dset (special interface for whole dataset)
  # MINVAL/MAXVAL => value limits, undef: will not be checked against min/max
  # UNIT => for report / parameter xml file / c interfaces
  # CONV => scheme for converting SETVAL(value from BCT or fixed value) => INTVAL (=converted internal value)
  # Will be added later: CBFUNC, CBHEADER, HISTORY (calculations or movements of value are documented here)
  # Note: ALL columns except NAME can be global (-> directly under key NAME) or signal specific (-> sub-hash SIGVAL)
  #
  my @parConf_a = (
  ['NAME'                     ,'IMPORTANCE','CONFTYPE' ,'TARGET' ,'INTERFACE','MINVAL','MAXVAL','UNIT' ,'CONV'         ,'COMMENT'],
  # Diagnosis
  ['DiagSetAdFdbkFilterLen_HS','mandatory' ,'ct_other' ,'ta_none'    ,'if_none',167   ,10667    ,'ns'  ,'conv_ns2ticks',"Filtering time for debouncing of feedback signal HS"],
  ['DiagSetAdFdbkFilterLen_LS','mandatory' ,'ct_other' ,'ta_none'    ,'if_none',167   ,10667    ,'ns'  ,'conv_ns2ticks',"Filtering time for debouncing of feedback signal LS"],
  ['DiagSetAdFdbkFilterTyp_HS','mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef    , undef,'conv_OneToOne',"Filter type for debouncing of feedback signal HS"],
  ['DiagSetAdFdbkFilterTyp_LS','mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef    , undef,'conv_OneToOne',"Filter type for debouncing of feedback signal LS"],
  ['DiagSetAdFdbkDsblWin_HS'  ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',667   ,21833    ,'ns'  ,'conv_ns2ticks',"Disable window for the check of the auto-diagnosis feedback signals HS"],
  ['DiagSetAdFdbkDsblWin_LS'  ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',667   ,21833    ,'ns'  ,'conv_ns2ticks',"Disable window for the check of the auto-diagnosis feedback signals LS"],
  ['DiagSetAdFdbkThresVds_HS' ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',0     ,3500     ,'mV'  ,'conv_OneToOne',"Vds threshold for automatic diagnosis HS"],
  ['DiagSetAdFdbkThresVds_LS' ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',0     ,3500     ,'mV'  ,'conv_OneToOne',"Vds threshold for automatic diagnosis LS"],
  ['DiagSetBdFdbkThresVds_HS' ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',0     ,3500     ,'mV'  ,'conv_OneToOne',"Vds threshold for bias diagnosis HS"],
  ['DiagSetBdFdbkThresVds_LS' ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',0     ,3500     ,'mV'  ,'conv_OneToOne',"Vds threshold for bias diagnosis LS"],
  ['DiagSetBdFdbkThresVsrc_HS','mandatory' ,'ct_other' ,'ta_none'    ,'if_none',0     ,3500     ,'mV'  ,'conv_OneToOne',"Vsrc threshold for bias diagnosis LS"],
  ['DiagSetBdMinTimAct'       ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',1000  ,10922500, 'ns'  ,'conv_ns2ticks',"Minimum time since end of actuation for bias diagnosis release"],
  ['TacSetSCHSLSActTimMax'    ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',1000  ,10922500, 'ns'  ,'conv_ns2ticks',"Maximum actuation time for SCHSLS test"],
  ['TacSetSCHSLSCoolDwnTim'   ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',2667  ,174762667,'ns'  ,'conv_ns2ticks',"Time to let the FETs cool down prior SCHSLS test"],
  # CurrComp
  ['SignalCurrCompResistance' ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef   ,'mOhm' ,'conv_mOhm2Ohm',"Resistance of shunt resistor (not used in microcode)"],
  ['SignalCurrCompFilterLen'  ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',167   ,5167    ,'ns'   ,'conv_ns2ticks',"Filtering time for the current feedback signal - 167ns"],
  ['SignalCurrCompFilterType' ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_OneToOne',"Filter type for the current feedback signal"],
  # SelDiag / SelTac
  ['SignalSelDiag'            ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_OneToOne',"Signal specific selection of diagnostic dataset"],
  ['SignalSelTac'             ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_OneToOne',"Signal specific selection of test actuation dataset"],
  # Gain
  ['OGAIN0'                   ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_gain'    ,"Gain of DiffAmp for valve current during opening phase, value 0"],
  ['OGAIN1'                   ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_gain'    ,"Gain of DiffAmp for valve current during opening phase, value 1"],
  ['HGAIN0'                   ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_gain'    ,"Gain of DiffAmp for valve current during hold phase, value 0"],
  ['HGAIN1'                   ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_gain'    ,"Gain of DiffAmp for valve current during hold phase, value 1"],
  ['FWGAIN'                   ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_gain'    ,"Gain of DiffAmp for valve current during free wheeling phase"],
  # Para
  ['OPERIOD'                  ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_int' ,20000 ,10922500,'ns'   ,'conv_ns2ticks',"Time period of opening phase PWM"],
  ['OOAGAIN0'                 ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_OneToOne',"Analog output gain during opening phase, value 0"],
  ['OOAGAIN1'                 ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_OneToOne',"Analog output gain during opening phase, value 1"],
  ['HOAGAIN0'                 ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_OneToOne',"Analog output gain during hold phase, value 0"],
  ['HOAGAIN1'                 ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_OneToOne',"Analog output gain during hold phase, value 1"],
  ['FWOAGAIN'                 ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_OneToOne',"Analog output gain during free wheeling phase"],
  ['SLEWRHS'                  ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none',undef ,undef   ,'mv/us','conv_OneToOne',"Driver slew rate HS battery FET"],
  ['SLEWRLS'                  ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none',undef ,undef   ,'mv/us','conv_OneToOne',"Driver slew rate LS FET"],
  ['ACTDLYLSHS'               ,'mandatory' ,'ct_const' ,'ta_ucdefine','if_none',833   ,42500   ,'ns'   ,'conv_ns2ticks',"Delay between switching on lowside and battery highside"],
  ['DACTDLYHSLS'              ,'mandatory' ,'ct_const' ,'ta_ucdefine','if_none',833   ,42500   ,'ns'   ,'conv_ns2ticks',"Delay between switching off battery highside and lowside"],
  ['PRLNGTH'                  ,'mandatory' ,'ct_const' ,'ta_ucdefine','if_none',10000 ,10922500,'ns'   ,'conv_ns2ticks',"Duration of the PreRun phase = from start signal active to HS on"],
  ['VDSREFHS'                 ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none',undef ,undef   , undef ,'conv_VDSREFHS',"VDS reference voltage for HS"],
  # General
  ['DevErrorDetect'           ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef,undef    , undef ,'conv_arbool'  ,"Enables/disables the detection and notification of development errors"],
  ['VersionInfoApi'           ,'mandatory' ,'ct_other' ,'ta_none'    ,'if_none',undef,undef    , undef ,'conv_arbool'  ,"Enables/disables the GetVersionInfo() API"],
  # Dataset uncompressed from config
  ['DSet_FDLNGTH'             ,'mandatory' ,'ct_var'   ,'ta_dram'    , undef   ,10000,10922500,'ns'    ,'conv_ns2ticks',"Duration of fast decay phase"],
  ['DSet_FWLNGTH'             ,'mandatory' ,'ct_var'   ,'ta_dram'    , undef   ,10000,10922500,'ns'    ,'conv_ns2ticks',"Duration of free wheeling phase"],
  ['DSet_GAINSEL'             ,'mandatory' ,'ct_var'   ,'ta_dram'    , undef   ,0    ,1       , undef  ,'conv_OneToOne',"Selection of gain value"],
  ['DSet_HCURH'               ,'mandatory' ,'ct_var'   ,'ta_none'    , undef   ,undef,undef   ,'mA'    ,'conv_mA2DAC'  ,"Hold phase upper current limit for 2 point governor"],
  ['DSet_HCURL'               ,'mandatory' ,'ct_var'   ,'ta_none'    , undef   ,undef,undef   ,'mA'    ,'conv_mA2DAC'  ,"Hold phase lower current limit for 2 point governor"],
  ['DSet_ODUTY'               ,'mandatory' ,'ct_var'   ,'ta_none'    , undef   ,10   ,100     ,'%'     ,'conv_OneToOne',"Duty cycle of opening phase"],
  ['DSet_OLNGTH'              ,'mandatory' ,'ct_var'   ,'ta_dram'    , undef   ,10000,10922500,'ns'    ,'conv_ns2ticks',"Duration of opening phase"],
  );

  ##################################################################
  # Array 2
  # Internal parameters, located as Constant/to CRAM
  # Target is also $cfg_ph->{LOC_PARA_IN}
  #
  # Additional columns:
  # UCTYPE => if located as microcode constant, is it uc_gain or uc_hex8 or uc_hex16 value? for uc_hex16, also _HI and _LO values (8 bit each) will be generated
  #
  # ACTDLYLSHS_MIN                Minimum length (EOC=0) from LS-on -> HS-on
  # ACTDLYLSHS_OFS                Correction from LS-on -> HS-on
  # DACTDLYHSLS_MIN               Minimum length (EOC=0) from HS-off -> LS-off
  # DACTDLYHSLS_OFS               Correction from HS-off -> LS-off
  # DSet_FDLNGTH_OFS:             Correction from HS Off -> LS On in freehweel
  # DSet_FWLNGTH_OFS:             Correction from Ls On -> Ls Off
  # DSet_OLNGTH_OFS:              Correction from HS On in PWM / DC Mode -> HS Off in hold
  # DiagSetAdFdbkDsblWin_HS_OFS:  Correction from HS-on -> access fbk
  # DiagSetBdMinTimAct_OFS:       Correction from LS-off -> access fbk
  # TacSetSCHSLSActTimMax_OFS:    Correction fromLS-on -> LS/HS-off
  # TacSetSCHSLSCoolDwnTim_OFS:   Correction from start edge -> LS-on
  # DLYLSOFFCOMP_OFS:             Correction from LS-off -> OC-on
  # PRLNGTH_OFS:                  Correction from start edge -> LS-on
  # FDLSOFF_OFS:                  Correction from start edge -> LS-off  + DACTDLYHSLS + 3 max jitter
  # START_OFS:                    Reaction time of microcore for genStart and interrupts
  # STOP_OFS:                     Reaction time of microcore for genStart and interrupts
  # OPERIOD_OFS:                  Correction for PWM periods (one for On/Off phases together)
  #
  my @parIntConst_a = (
  ['NAME'                       ,'SETVAL','TARGET'     ,'UCTYPE'    ,'INTERFACE'   ,'COMMENT'],
  # Runtime correction of timing parameters: _OFS and _MIN value are counted in code
  ['ACTDLYLSHS_MIN'             , 5        ,'ta_none'    , undef      , 'if_none'    ,"Minimum delay between LS-on and HS-on"],
  ['ACTDLYLSHS_OFS'             , 4        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for LS-on/HS-on delay"],
  ['DACTDLYHSLS_MIN'            , 2        ,'ta_none'    , undef      , 'if_none'    ,"Minimum delay between HS-off and LS-off"],
  ['DACTDLYHSLS_OFS'            , 1        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for HS-off/LS-off delay"],
  ['DSet_FDLNGTH_OFS'           , 5        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for FDLNGTH"],
  ['DSet_FWLNGTH_OFS'           , 1        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for FWLNGTH"],
  ['DSet_OLNGTH_OFS'            , 2        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for OLNGTH"],
  ['DiagSetAdFdbkDsblWin_HS_OFS', 4        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DiagSetAdFdbkDsblWin_HS"],
  ['DiagSetBdMinTimAct_OFS'     , 12       ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DiagSetBdMinTimAct"],
  ['TacSetSCHSLSActTimMax_OFS'  , 1        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for TacSetSCHSLSActTimMax"],
  ['TacSetSCHSLSCoolDwnTim_OFS' , 20       ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for TacSetSCHSLSCoolDwnTim"],
  ['DLYLSOFFCOMP_OFS'           , 18       ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DLYLSOFFCOMP"],
  ['PRLNGTH_OFS'                , 17       ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for PRLNGTH"],
  ['FDLSOFF_OFS'                , 7        ,'ta_none'    , undef      , 'if_none'    ,"Execution time from start signal off to FastDecay"],
  ['START_OFS'                  , 3        ,'ta_none'    , undef      , 'if_none'    ,"Delay between activation of start signal and execution of first command"],
  ['STOP_OFS'                   , 3        ,'ta_none'    , undef      , 'if_none'    ,"Delay between deactivation of start signal and execution of first command"],
  ['OPERIOD_OFS'                , 2        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for OPERIOD"],
  # Runtime correction of timing parameters: _EOC will be calculated, it is the corrected "End of count" value used by microcode
  ['ACTDLYLSHS_EOC'             , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for ACTDLYLSHS"],
  ['DACTDLYHSLS_EOC'            , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for DACTDLYHSLS"],
  ['DLYLSOFFCOMP_EOC'           , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for DLYLSOFFCOMP"],
  ['PRLNGTH_EOC'                , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for PRLNGTH"],
  ['DiagSetAdFdbkDsblWin_HS_EOC', undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for DiagSetAdFdbkDsblWin_HS"],
  ['DiagSetBdMinTimAct_EOC'     , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for DiagSetBdMinTimAct"],
  ['TacSetSCHSLSActTimMax_EOC'  , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for TacSetSCHSLSActTimMax"],
  ['TacSetSCHSLSCoolDwnTim_EOC' , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for TacSetSCHSLSCoolDwnTim"],
  # Calculated values which are not configurable, but have an interface:
  ['FDLSOFF'                    , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Time from start deactive to LS off"],
  ['PRETIM'                     , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Prerun length in nanoseconds"],
  ['HCURL_0_TOLR'               , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member HCURL for Gain 0"],
  ['HCURH_0_TOLR'               , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member HCURH for Gain 0"],
  ['HCURL_1_TOLR'               , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member HCURL for Gain 1"],
  ['HCURH_1_TOLR'               , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member HCURH for Gain 1"],
  ['OLNGTH_TOLR'                , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member OLNGTH"],
  ['ODUTY_TOLR'                 , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member ODUTY"],
  ['FDLNGTH_TOLR'               , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member FDLNGTH"],
  ['FWLNGTH_TOLR'               , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member FWLNGTH"],
  # Calculated values which are not configurable, internal:
  ['DLYLSOFFCOMP'               , undef    ,undef        , undef      , undef        ,"[Calculated] Delay ls off to offset compensation on"],
  # Gain and shunt with factor 1000 for C interface usage:
  ['RSHUNT_C_FACTOR'            , undef    ,'ta_cdefine' , undef      , 'if_int'     ,"[Calculated] CurrCompResistance * 1000"],
  ['HGAIN0_C_FACTOR'            , undef    ,'ta_cdefine' , undef      , 'if_int'     ,"[Calculated] HGAIN0 * 1000"],
  ['HGAIN1_C_FACTOR'            , undef    ,'ta_cdefine' , undef      , 'if_int'     ,"[Calculated] HGAIN1 * 1000"],
  ['FWGAIN_C_FACTOR'            , undef    ,'ta_none'    , undef      , 'if_none'    ,"[Calculated] FWGAIN * 1000"],
  ['GAINOFFCOMP_C_FACTOR'       , undef    ,'ta_none'    , undef      , 'if_none'    ,"[Calculated] GAINOFFCOMP * 1000"],
  ['OGAIN0_C_FACTOR'            , undef    ,'ta_none'    , undef      , 'if_none'    ,"[Calculated] OGAIN0 * 1000"],
  ['OGAIN1_C_FACTOR'            , undef    ,'ta_none'    , undef      , 'if_none'    ,"[Calculated] OGAIN1 * 1000"],
  ['COUNTER3_PRESCALER'         , 1        ,'ta_cdefine' , undef      , 'if_none'    ,"Prescaler for Timer 3"],
  ['COUNTER4_PRESCALER'         , 16       ,'ta_cdefine' , undef      , 'if_none'    ,"Prescaler for Timer 4"],
  ['TacSetSCHSLSCoolDwnTim_CNT' , 4        ,'ta_none'    , undef      , 'if_none'    ,"TacSetSCHSLSCoolDwnTim uses counter 4"],
  # OPERIOD_EOC will be calculated, it is the corrected "End of count" for C interface usage:
  ['OPERIOD_EOC'                , undef    ,'ta_cdefine' ,'uc_hex16'  , 'if_int'     ,"[Calculated] EOC value for OPERIOD"],
  # Additional calculated microcode internal values:
  ['GAINOFFCOMP'                , undef    ,'ta_ucdefine','uc_gain'   , 'if_none'    ,"[Calculated] Gain of DiffAmp for current sense input during offset compensation"],
  # set the uc type only:
  ['OGAIN0'                     , undef    , undef       ,'uc_gain'   , undef        , undef],
  ['OGAIN1'                     , undef    , undef       ,'uc_gain'   , undef        , undef],
  ['HGAIN0'                     , undef    , undef       ,'uc_gain'   , undef        , undef],
  ['HGAIN1'                     , undef    , undef       ,'uc_gain'   , undef        , undef],
  ['FWGAIN'                     , undef    , undef       ,'uc_gain'   , undef        , undef],
  );

  ###################################################################
  # Array 3
  # Internal parameters, located in DRAM
  # This is the definition of DRAM parameters and grouping of these parameters
  #
  # Additional columns:
  # GRP => grouping for location in dram, all parameters with the same group will be located together, the order is defined by sort, c structs will be generated
  # DRAMHI => if defined, this is a 16 bit parameter which is configured by two configured 8 bit values, DRAMHI / DRAMLO are the source parameters to be combined in this 16 bit value
  # DRAMLO => see DRAMHI
  #
  my @parIntDRAM_a = (
  ['NAME'                       ,'SETVAL','TARGET'     ,'GRP'     ,'INTERFACE'  ,'DRAMHI'     ,'DRAMLO'    ,'DRAMSPLT'  ,'COMMENT'],
  # Sequencer specific diag results / proc data / measurement data
  ['Cnt_ctNormalAct'            , 0        ,'ta_dram'    ,'Cnt'     ,'if_none'  , undef       , undef      , undef      ,"Normal actuation counter"],
  ['Cnt_ctDiagInt'              , 0        ,'ta_dram'    ,'Cnt'     ,'if_none'  , undef       , undef      , undef      ,"Diagnostic int counter"],
  ['Cnt_ctTestAct'              , 0        ,'ta_dram'    ,'Cnt'     ,'if_none'  , undef       , undef      , undef      ,"Test actuation counter"],
  # Dataset PWM EOC value
  ['DSet_OPON_EOC'              , 0        ,'ta_dram'    ,'DSet'    ,'if_dset'  , undef       , undef      ,'DSet_ODUTY',"EOC value for opening PWM on phase"],
  ['DSet_OPOFF_EOC'             , 0        ,'ta_dram'    ,'DSet'    ,'if_dset'  , undef       , undef      ,'DSet_ODUTY',"EOC value for opening PWM off phase"],
  ['DSet_HCURH_HCURL'           , 0        ,'ta_dram'    ,'DSet'    ,'if_dset'  ,'DSet_HCURH','DSet_HCURL' , undef      ,"Hold phase current limits for 2 point governor"],
  # Dataset compressed
  ['DSet_FDLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet'    ,'if_dset'  , undef       , undef      , undef      ,"Duration of fast decay phase"],
  ['DSet_FWLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet'    ,'if_dset'  , undef       , undef      , undef      ,"Duration of free wheeling phase"],
  ['DSet_OLNGTH_EOC'            , 0        ,'ta_dram'    ,'DSet'    ,'if_dset'  , undef       , undef      , undef      ,"Duration of opening phase"],
  ['DSet_GAINSEL'               , 0        ,'ta_dram'    ,'DSet'    ,'if_dset'  , undef       , undef      , undef      ,"Selection of gain value"],
 );

  ###################################################################
  # Array 4
  # Internal parameters, located in DRAM
  # This is the defintion of the c interfaces for the group parameters
  #
  # Additional columns:
  # Cxxxy where xxx=STRUCT=>name of the generated struct, xxx=TYPE=>c type of the struct member, xxx=NAME=>name of the struct member, y=P=>PHYS, y=H=>HEX
  #
  my @parIntCStruct_a = (
  ['NAME'                 , 'CSTRUCTP'        , 'CTYPEP', 'CNAMEP'            , 'CSTRUCTH'       , 'CTYPEH', 'CNAMEH'            ],
  ['DSet_FDLNGTH_EOC'     , 'xDatasetPhys_tst', 'uint32', 'tiFastDecay_u32'   , 'xDatasetHex_tst', 'uint16', 'tiFastDecay_u16'   ],
  ['DSet_FWLNGTH_EOC'     , 'xDatasetPhys_tst', 'uint32', 'tiFreeWheeling_u32', 'xDatasetHex_tst', 'uint16', 'tiFreeWheeling_u16'],
  ['DSet_OLNGTH_EOC'      , 'xDatasetPhys_tst', 'uint32', 'tiOpening_u32'     , 'xDatasetHex_tst', 'uint16', 'tiOpening_u16'     ],
  ['DSet_HCURH'           , 'xDatasetPhys_tst', 'sint32', 'iHoldMax_s32'      , 'xDatasetHex_tst', 'uint16', 'iHoldMaxMin_u16'   ],
  ['DSet_HCURL'           , 'xDatasetPhys_tst', 'sint32', 'iHoldMin_s32'      , 'xDatasetHex_tst', 'uint16', 'iHoldMaxMin_u16'   ],
  ['DSet_GAINSEL'         , 'xDatasetPhys_tst', 'uint16', 'xGainSel_u16'      , 'xDatasetHex_tst', 'uint16', 'xGainSel_u16'      ],
  ['DSet_OPON_EOC'        ,  undef            ,  undef ,   undef              , 'xDatasetHex_tst', 'uint16', 'ratOpeningOn_u16'  ],
  ['DSet_OPOFF_EOC'       ,  undef            ,  undef ,   undef              , 'xDatasetHex_tst', 'uint16', 'ratOpeningOff_u16' ],
  ['DSet_ODUTY'           , 'xDatasetPhys_tst', 'uint8' , 'ratOpening_u8'     ,  undef           ,  undef  ,  undef              ],
  );

  #################################################################
  # create $cfg_ph->{LOC_PARA_IN} hash from @parInt*_a and @parConf_a
  # the tables are splitted for better readabilty
  # if we had one big table we would have a lot of "undef"s
  my $column_pa;
  foreach my $parm_pa (\@parConf_a,\@parIntDRAM_a,\@parIntCStruct_a,\@parIntConst_a)
  {
    $column_pa = undef;
    foreach my $row_pa (@{$parm_pa}) # process row 1..n
    {
      if   (! defined $column_pa) { $column_pa = $row_pa } # fetch head line = row 0 for column names
      else { for my $i (1..@{$column_pa}-1)                # process column 1..n
             { $cfg_ph->{'LOC_PARA_IN'}{$row_pa->[0]}{$column_pa->[$i]} = $row_pa->[$i] if defined $row_pa->[$i] }
           }
    }
  }
}

####################################################################################################
#
# ProcessConfigSet
#
# This routine is called once per config set and does all the rba_IoExtFscDosVlv processing including
# the generation of C code, microcode and pushdata, which will be stored in $out_ph
#
# In this and each sub function:
# $inp_ph is our input => conf hash by EcucValues files and push data by other modules
# $cfg_ph is our database with all configuration data, it includes signal specific information
# $out_ph holds all generated data => code and pushdata
#
# Data flow: $inp_ph -> $cfg_ph -> $out_ph
#
####################################################################################################
sub ProcessConfigSet
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];
  my $out_ph = $_[2];

  #-------------------------------------------------------------------------------------------
  # Decode the config
  #-------------------------------------------------------------------------------------------
  DecodeHWConfig                ($inp_ph, $cfg_ph); # Generate number of signals, etc., must be first!
  DecodeParameters              ($inp_ph, $cfg_ph); # Decode all parameters from config and check if values are valid
  DecodeInterrupts              ($inp_ph, $cfg_ph); # Decode interrupt settings from config

  #-------------------------------------------------------------------------------------------
  # Process the config
  #-------------------------------------------------------------------------------------------
  ProcessParameters             ($cfg_ph); # Do special things, e.g. set functional variants or relocate from eMGS dataram to coderam
  LocateParameters              ($cfg_ph); # *Locator* all changes to LOC_PARA_IN should be done at this point
  CheckUCodeGrpOrder            ($cfg_ph); # Microcode uses e.g. dataset group order, this will abort the build if order is changed

  #-------------------------------------------------------------------------------------------
  # Generate code
  #-------------------------------------------------------------------------------------------
  GenerateUCodeHWConfig         ($cfg_ph, $out_ph); # Generate microcode leadin with powerstage definition
  GenerateUCodeParameters       ($cfg_ph, $out_ph); # Generate microcode leadin with constants and dram adresses
  GenerateCSignalArrays         ($cfg_ph, $out_ph); # Generate c code with signal information
  GenerateCInterfaces           ($cfg_ph, $out_ph); # Generate c code for IoSigFsc interfaces
  GenerateCParameterInfo        ($cfg_ph, $out_ph); # Generate c code for parameter structure (used by interfaces)
  GenerateCDRamStructs          ($cfg_ph, $out_ph); # Generate c code structs for using dram groups (used by interfaces)
  GenerateCDRamInitArrays       ($cfg_ph, $out_ph); # Generate c code to init dram at startup via SPI
  GenerateCCommonDefines        ($cfg_ph, $out_ph); # Generate c code defines, e.g. NUM_SIGNALS

  #-------------------------------------------------------------------------------------------
  # Generate report
  #-------------------------------------------------------------------------------------------
  GenerateReport                ($cfg_ph, $out_ph);

  #-------------------------------------------------------------------------------------------
  # Prepare the microcode which will be pushed to SRV
  #-------------------------------------------------------------------------------------------
  GenerateMicrocode             ($cfg_ph, $out_ph);

  #-------------------------------------------------------------------------------------------
  # Generate the remaining push data and convert all data to autosar format
  #-------------------------------------------------------------------------------------------
  GeneratePushDataInterfaces    ($cfg_ph);
  GeneratePushDataDramBlock     ($cfg_ph);
  GeneratePushDataHWConfig      ($cfg_ph);
  GeneratePushDataMethods       ($cfg_ph);
  GeneratePushDataOAOut         ($cfg_ph);
}

####################################################################################################
#
# DecodeHWConfig
#
# This routine is called once per config set, takes $inp_ph as input, fills $cfg_ph with signal array
#
####################################################################################################
sub DecodeHWConfig
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];

  # Init the output values
  $cfg_ph->{NUM_DEVS}          = 0;
  $cfg_ph->{NUM_SIGNALS}       = 0;
  $cfg_ph->{CFG_SIGNAL}        = [];

  ###########################################################
  # reorganize HwConf for access with signal number
  my %hwconf_h;
  my @sequencers_a = @{ $inp_ph->{rba_IoExtFscDosVlv_HwConf} };
  foreach my $seq_ph ( @sequencers_a )
  {
    my $signals_pa = $seq_ph->{rba_IoExtFscDosVlv_HwConfSignal};

    if (scalar @{$signals_pa} != 1)
    {
      # we need a 1..n relation for seq -> signal to have shortname for signal
      # but we need to check for 1..1 relation
      rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                          "# Tag rba_IoExtFscDosVlv_HwConfSignal:\n".
                          "# Please configure one signal per sequencer!\n" );
    }
    else
    {
      my $signal_ph = $signals_pa->[0]; # 1:1 relation
      my $signal_s = $signal_ph->{'rba_IoExtFscDosVlv_HwConfSignal__KEY'}{'content'};
      my $seq_s = $seq_ph->{'rba_IoExtFscDosVlv_HwConf__KEY'}{'content'};
      if ($signal_s =~ /$cfg_ph->{SIGNAL_PFX}(\d+)/)
      {
        $hwconf_h{$1}{HASH} = $signal_ph;
        $hwconf_h{$1}{DEVCHSEQ}  = $seq_s;
        $cfg_ph->{NUM_SIGNALS} ++;
      }
      else
      {
        rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                            "# Tag rba_IoExtFscDosVlv_HwConfSignal:\n".
                            "# Please configure signals with prefix ".$cfg_ph->{SIGNAL_PFX}."\n".
                            "# e.g. ".$cfg_ph->{SIGNAL_PFX}."0\n" );
      }
    }
  }

  ###########################################################
  # Check signal number are continuous
  for (my $sigIdx_s = 0; $sigIdx_s < $cfg_ph->{NUM_SIGNALS}; $sigIdx_s++ )
  {
    if (not defined $hwconf_h{$sigIdx_s})
    {
      rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                          "# Tag rba_IoExtFscDosVlv_HwConfSignal:\n".
                          "# Signal ".$cfg_ph->{SIGNAL_PFX}.$sigIdx_s." not defined\n".
                          "# Signal numbers have to be continuous!\n" );
    }
  }

  ###########################################################
  # Filling CFG_SIGNAL
  foreach my $sigIdx_s (sort (keys (%hwconf_h)))
  {
    my $signal_ph  = $hwconf_h{$sigIdx_s}{HASH};
    my $devchseq_s = $hwconf_h{$sigIdx_s}{DEVCHSEQ};

    # Check if signal is not yet defined
    if ( defined($cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"}) )
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                         "# Conflict in configuration of \"rba_IoExtFscDosVlv_HwConf__KEY\".\n".
                         "# Signal \"$sigIdx_s\" has been assigned to different sequencers:\n".
                         "# 1. To ".$cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"}."\n".
                         "# 2. To $devchseq_s\n".
                         "# All sequencers must have unique signal numbers!\n"
                        );
    }

    # Build separate dev ch seq strings
    $devchseq_s =~ m/DEV(\d+)CH(\d+)SEQ(\d+)/;
    my $dev_s   =  $1;
    my $ch_s    =  $2;
    my $seq_s   =  $3;
    my $devch_s =  "DEV".$dev_s."CH".$ch_s;

    # Calculate number of devices
    if ( ($dev_s + 1) > $cfg_ph->{NUM_DEVS} ) { $cfg_ph->{NUM_DEVS} = ($dev_s + 1) };

    # Constraint by c function rba_IoExtFscDosVlv_GetCErr
    if ( $cfg_ph->{NUM_DEVS} > $cfg_ph->{MAX_DEVS} )
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                         "# There is a maximum of $cfg_ph->{MAX_DEVS} devices supported,\n".
                         "# but at least $cfg_ph->{NUM_DEVS} devices are defined!\n"
                        );
    }

    # Store information in signal array
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NUM"}      = $sigIdx_s;
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"}     = $cfg_ph->{SIGNAL_PFX}.$sigIdx_s;
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEV"}      = $dev_s;
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"CH" }      = $ch_s;
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"SEQ"}      = $seq_s;
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCH"}    = $devch_s;
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"} = $devchseq_s;
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"LS"}       = GetNumFromConfTerm ( $signal_ph, "rba_IoExtFscDosVlv_HwConfSignalLSFet","LS" );
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"HS"}       = GetNumFromConfTerm ( $signal_ph, "rba_IoExtFscDosVlv_HwConfSignalHSFet","HS" );
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"START"}    = GetNumFromConfTerm ( $signal_ph, "rba_IoExtFscDosVlv_HwConfSignalStart","Start" );
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DAC"}      = GetNumFromConfTerm ( $signal_ph, "rba_IoExtFscDosVlv_HwConfSignalSense","VSENSE" );
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"AOUT"}     = GetNumFromConfTerm ( $signal_ph, "rba_IoExtFscDosVlv_HwConfSignalAOut","OA" );

    # Check if correct DAC is used, because microcode always uses sssc.
    # sssc assignment:
    # Seq0, channel 1 dac1
    # Seq1, channel 1 dac2
    # Seq0, channel 2 dac3
    # Seq1, channel 2 dac4
    # Seq0, channel 3 dac5
    # Seq1, channel 3 dac6
    my $whatDACshouldbe_s = ($ch_s-1) * $cfg_ph->{SEQ_PER_CH} + $seq_s + 1;
    if ( $whatDACshouldbe_s != $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DAC"} )
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                         "# In tag rba_IoExtFscDosVlv_HwConfSignalSense for $devchseq_s:\n".
                         "# FscDosVlv does not support free assignment of the SENSE input!\n".
                         "# The number of the SENSE is hard-assigned the channel/sequencer!\n".
                         "# For sequencer ".$seq_s." of channel ".$ch_s.
                         " the SENSE must be ".$whatDACshouldbe_s.", but you configured ".
                          $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DAC"}."!\n"
                        );
    }
  }
}

####################################################################################################
#
# DecodeParameters
#
# This routine:
# - is called once per config set and takes $inp_ph as input
# - is part of the eMGS dataram/coderam locator for parameters
# - processes all parameters from conf hash and evaluates them against the parameter definition
#   $cfg_ph->{LOC_PARA_IN}
# - converts the parameters according conversion rule with range check
# - allocates the parameters to cram or dram
# - sets functional variants according to the parameters
#
####################################################################################################
sub DecodeParameters
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];

  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $sigName_s = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};

    #############################################################################
    # Find signal specific configuration
    my $signal_ph = undef;

    if (!exists($inp_ph->{rba_IoExtFscDosVlv_Signal}))
    {
      rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                        "# Tag rba_IoExtFscDosVlv_Signal missing!\n" );
    }

    my @signal_a = @{ $inp_ph->{rba_IoExtFscDosVlv_Signal} };
    foreach my $sigLoop_ph ( @signal_a )
    {
      if ($sigLoop_ph->{'rba_IoExtFscDosVlv_Signal__KEY'}{'content'} eq $sigName_s)
      {
        $signal_ph = $sigLoop_ph;
      }
    }

    if (!defined($signal_ph))
    {
      rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                        "# In rba_IoSigFsc config, there is a signal $sigName_s,\n".
                                        "# but in rba_IoExtFscDosVlv_Signal config, the signal is missing! Please add $sigName_s!\n");
    }

    #############################################################################
    # Collect configuration data from different locations and handle them at once
    my %confDataInput_h;
    # Group 'SignalPara'
    if (exists($signal_ph->{rba_IoExtFscDosVlv_SignalPara}))
    {
      foreach my $singlePara_ph ( @{ $signal_ph->{rba_IoExtFscDosVlv_SignalPara} } )
      {
         my $value_s = $singlePara_ph->{'rba_IoExtFscDosVlv_SignalParaValue'}{'content'};
         if (defined $value_s)
         {
           $confDataInput_h {$singlePara_ph->{'rba_IoExtFscDosVlv_SignalPara__KEY'}{'content'}} =
           { 'SETVAL' => $value_s,
             'CBFUNC'   => $singlePara_ph->{'rba_IoExtFscDosVlv_SignalParaCallbackFunction'}{'content'},
             'CBHEADER' => $singlePara_ph->{'rba_IoExtFscDosVlv_SignalParaCallbackHeaderfile'}{'content'},
             'CATEGORY' => $singlePara_ph->{'rba_IoExtFscDosVlv_SignalParaCategory'}{'content'} };
         }
      }
    }
    # Group 'SignalDSet'
    if (exists($signal_ph->{rba_IoExtFscDosVlv_SignalDSet}))
    {
      my $dSet_ph = $signal_ph->{rba_IoExtFscDosVlv_SignalDSet};
      foreach my $dSetPara_ph ( @{ $dSet_ph->{ rba_IoExtFscDosVlv_SignalDSetPara} } )
      {
         my $value_s = $dSetPara_ph->{'rba_IoExtFscDosVlv_SignalDSetParaValue'}{'content'};
         if (defined $value_s)
         {
           $confDataInput_h {"DSet_" . $dSetPara_ph->{'rba_IoExtFscDosVlv_SignalDSetPara__KEY'}{'content'}} =
           { 'SETVAL' => $value_s,
             'CBFUNC'   => $dSet_ph->{'rba_IoExtFscDosVlv_SignalDSetCallbackFunction'}{'content'},
             'CBHEADER' => $dSet_ph->{'rba_IoExtFscDosVlv_SignalDSetCallbackHeaderfile'}{'content'},
             'CATEGORY' => $dSet_ph->{'rba_IoExtFscDosVlv_SignalDSetCategory'}{'content'} };
         }
      }
    }
    # Group 'SignalCurrComp'
    if (exists($signal_ph->{rba_IoExtFscDosVlv_SignalCurrComp}))
    {
      my $currComp_ph = $signal_ph->{rba_IoExtFscDosVlv_SignalCurrComp};
      $confDataInput_h {'SignalCurrCompResistance'}   = {'SETVAL'=>$currComp_ph->{rba_IoExtFscDosVlv_SignalCurrCompResistance}{content}};
      $confDataInput_h {'SignalCurrCompFilterLen'}    = {'SETVAL'=>$currComp_ph->{rba_IoExtFscDosVlv_SignalCurrCompFilterLen}{content}};
      $confDataInput_h {'SignalCurrCompFilterType'}   = {'SETVAL'=>$currComp_ph->{rba_IoExtFscDosVlv_SignalCurrCompFilterType}{content}};
      foreach my $gain_ph ( @{ $currComp_ph->{ rba_IoExtFscDosVlv_SignalCurrCompGain} } )
      {
         my $value_s = $gain_ph->{'rba_IoExtFscDosVlv_SignalCurrCompGainValue'}{'content'};
         if (defined $value_s)
         {
           $confDataInput_h {$gain_ph->{'rba_IoExtFscDosVlv_SignalCurrCompGain__KEY'}{'content'}} = { 'SETVAL' => $value_s };
         }
      }
    }

    # Dataset & Tacset selection
    $confDataInput_h {'SignalSelDiag'} = {'SETVAL'=>$signal_ph->{rba_IoExtFscDosVlv_SignalSelDiag}{content}};
    $confDataInput_h {'SignalSelTac'}  = {'SETVAL'=>$signal_ph->{rba_IoExtFscDosVlv_SignalSelTac}{content}};

    # Do selection of diag / tac dataset
    my $diagSet_ph = undef;
    my $tacSet_ph = undef;

    if (   defined($confDataInput_h {'SignalSelDiag'})
        && defined($confDataInput_h {'SignalSelTac'}) )
    {
      my $diagSets_pa = $inp_ph->{rba_IoExtFscDosVlv_DiagSet};
      foreach my $ref_ph (@{$diagSets_pa})
      {
        $diagSet_ph = $ref_ph if $confDataInput_h {'SignalSelDiag'}{'SETVAL'} eq $ref_ph->{rba_IoExtFscDosVlv_DiagSet__KEY}{content};
      }
      my $tacSets_pa = $inp_ph->{rba_IoExtFscDosVlv_TacSet};
      foreach my $ref_ph (@{$tacSets_pa})
      {
        $tacSet_ph = $ref_ph if $confDataInput_h {'SignalSelTac'}{'SETVAL'} eq $ref_ph->{rba_IoExtFscDosVlv_TacSet__KEY}{content};
      }
    }

    # Check that we have valid datasets
    if (   !defined($diagSet_ph)
        || !defined($tacSet_ph) )
    {
      rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                        "# Tag rba_IoExtFscDosVlv_SignalSelDiag and rba_IoExtFscDosVlv_SignalSelTac\n".
                                        "# do not point to a valid diagset or tacset for the signal $sigName_s !\n");
    }

    # Extract ad / bd diagset feedbacks
    foreach my $tag_s ("rba_IoExtFscDosVlv_DiagSetAd", "rba_IoExtFscDosVlv_DiagSetBd")
    {
      my $adFdbk_pa = $diagSet_ph->{$tag_s}{$tag_s."Fdbk"};
      foreach my $ref_ph (@{$adFdbk_pa})
      {
        my $driver_s = $ref_ph->{$tag_s."Fdbk__KEY"}{content};
        foreach my $key_s (sort keys %{$ref_ph})
        {
          if (!($key_s =~ /Module|FileRef|__KEY/))
          {
            my $name_s = $key_s;
            $name_s =~ s/rba_IoExtFscDosVlv_//;
            $name_s .= "_".$driver_s;
            $confDataInput_h{$name_s} = {'SETVAL'=>$ref_ph->{$key_s}{content}};
          }
        }
      }
    }

    # Extract single diagnosis parameters
    $confDataInput_h {'DiagSetBdMinTimAct'}     = {'SETVAL'=>$diagSet_ph->{rba_IoExtFscDosVlv_DiagSetBd}{rba_IoExtFscDosVlv_DiagSetBdMinTimAct}{content}};
    $confDataInput_h {'TacSetSCHSLSActTimMax'}  = {'SETVAL'=>$tacSet_ph->{rba_IoExtFscDosVlv_TacSetSCHSLS}{rba_IoExtFscDosVlv_TacSetSCHSLSActTimMax}{content}};
    $confDataInput_h {'TacSetSCHSLSCoolDwnTim'} = {'SETVAL'=>$tacSet_ph->{rba_IoExtFscDosVlv_TacSetSCHSLS}{rba_IoExtFscDosVlv_TacSetSCHSLSCoolDwnTim}{content}};

    # Global
    $confDataInput_h {'DevErrorDetect'} = {'SETVAL'=>$inp_ph->{rba_IoExtFscDosVlv_General}{rba_IoExtFscDosVlv_DevErrorDetect}{content}};
    $confDataInput_h {'VersionInfoApi'} = {'SETVAL'=>$inp_ph->{rba_IoExtFscDosVlv_General}{rba_IoExtFscDosVlv_VersionInfoApi}{content}};

    #############################################################################
    # Check each configured value
    foreach my $confDataInputName_s (sort keys %confDataInput_h)
    {
        my $confDataInput_ph      = $confDataInput_h      {$confDataInputName_s}; # actual configuration
        my $confDataCheck_ph      = $cfg_ph->{LOC_PARA_IN}{$confDataInputName_s}; # reference configuration for check
        my $confDataOutput_ph     = $cfg_ph->{LOC_PARA_IN}{$confDataInputName_s}{SIGVAL}[$sigIdx_s] = {}; # output

        if (!defined ($confDataCheck_ph))
        {
          rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                          "# Configuration of parameter $confDataInputName_s is not possible, parameter is unknown!\n" );
        }
        else
        {
            my $category_s = $confDataInput_ph->{CATEGORY};
            my $conftype_s = $confDataCheck_ph->{CONFTYPE};
            my $target_s = undef;

            # copy category to parameter hash, we need this information, if target eq 'ta_none'
            $confDataOutput_ph->{CATEGORY} = $category_s;

            # if we have no CONFTYPE, this thing is not configurable at all.. exit!
            if (!defined $conftype_s)
            {
               rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in DecodeParameters()\n".
                                              "# It is not possible to configure parameter $confDataInputName_s!\n" );
            }
            else
            {
              ### check case CONSTANT ###
              if ($conftype_s eq 'ct_const')
              {
                if (!defined $category_s)
                {
                  rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                  "# Parameter $confDataInputName_s has no category, please set category to CONSTANT!\n" );
                }
                elsif ($category_s eq "CONSTANT")
                {
                  # use ta_define to have ta_ucdefine + ta_cdefine for getvar interface!
                  $target_s = 'ta_define';
                }
                else
                {
                  rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                  "# It is not possible to set parameter $confDataInputName_s to category VARIABLE!\n" );
                }
              }
              ### check case VARIABLE ###
              elsif ($conftype_s eq 'ct_var')
              {
                if (!defined $category_s)
                {
                  rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                  "# Parameter $confDataInputName_s has no category, please set category to VARIABLE!\n" );
                }
                elsif ($category_s eq "VARIABLE")
                {
                  # use ta_dram to allocate in dram and for getvar interface!
                  $target_s = 'ta_dram';
                }
                else
                {
                  rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                  "# It is not possible to set parameter $confDataInputName_s to category CONSTANT!\n" );
                }
              }
              ### check case CONST OR VARIABLE ###
              elsif ($conftype_s eq 'ct_varconst')
              {
                if (!defined $category_s)
                {
                  rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                  "# Parameter $confDataInputName_s has no category, please set category to VARIABLE or CONST!\n" );
                }
                elsif ($category_s eq "VARIABLE")
                {
                  # use ta_dram to allocate in dram and for getvar interface!
                  $target_s = 'ta_dram';
                }
                elsif ($category_s eq "CONSTANT")
                {
                  # use ta_define to have ta_ucdefine + ta_cdefine for getvar interface!
                  $target_s = 'ta_define';
                }
              }
              ### parameter will not be allocated ###
              elsif ($conftype_s eq 'ct_ignore' || $conftype_s eq 'ct_other')
              {
                # nothing to do
              }
            }

            # only redefine target if not predefined!
            if (!defined $confDataCheck_ph->{TARGET}) { $confDataOutput_ph->{TARGET} = $target_s; }

            # check static min / max values
            if (  (defined ($confDataCheck_ph->{MINVAL}) && $confDataInput_ph->{SETVAL} < $confDataCheck_ph->{MINVAL})
               || (defined ($confDataCheck_ph->{MAXVAL}) && $confDataInput_ph->{SETVAL} > $confDataCheck_ph->{MAXVAL}) )
            {
               rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in DecodeParameters()\n".
                                  "# Parameter $confDataInputName_s of value $confDataInput_ph->{SETVAL} is not within limits\n".
                                  "# Min: $confDataCheck_ph->{MINVAL}\n".
                                  "# Max: $confDataCheck_ph->{MAXVAL}\n"
                                  );
            }

            # copy the configured value
            $confDataOutput_ph->{FOUND} = 'yes';
            $confDataOutput_ph->{SETVAL} = $confDataInput_ph->{SETVAL};

            # default values for callbacks:
            $confDataOutput_ph->{CBFUNC} = $cfg_ph->{CFG_NULL_PTR};
            $confDataOutput_ph->{CBHEADER} = "";

            # check configured callback information
            if (    defined($confDataInput_ph->{CBFUNC})
                 && defined($confDataInput_ph->{CBHEADER})
               )
            {
                # Make sure that there is no empty string!
                if (    ($confDataInput_ph->{CBFUNC} ne "")
                     && ($confDataInput_ph->{CBHEADER} ne "")
                   )
                {
                  $confDataOutput_ph->{CBFUNC}   = $confDataInput_ph->{CBFUNC};
                  $confDataOutput_ph->{CBHEADER} = $confDataInput_ph->{CBHEADER};
                }
                else
                {
                   rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in DecodeParameters()\n".
                                      "# In configuration of parameter $confDataInputName_s:\n".
                                      "# Either CallbackFunction tag or CallbackHeaderfile tag is an empty string!\n".
                                      "# Please remove configuration of theses tags if not needed!\n" );
                }
            }
        }
      }

    #############################################################################
    # Check if there are unconfigured mandatory values
    my @confDataMissing;
    foreach my $confDataCheckName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      my $impIn_s  = $cfg_ph->{LOC_PARA_IN}{$confDataCheckName_s}{IMPORTANCE};
      my $found_s = "no";
      if (defined $cfg_ph->{LOC_PARA_IN}{$confDataCheckName_s}{SIGVAL})
      {
        $found_s = $cfg_ph->{LOC_PARA_IN}{$confDataCheckName_s}{SIGVAL}[$sigIdx_s]{FOUND};
      }
      # all mandatory should now be 'found'
      if ( defined $impIn_s && $impIn_s eq 'mandatory' && $found_s ne 'yes')
      {
        push (@confDataMissing, $confDataCheckName_s . "->" . $cfg_ph->{LOC_PARA_IN}{$confDataCheckName_s}{COMMENT});
      }
    }
    if (@confDataMissing)
    {
       rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in DecodeParameters()\n".
                          "# The following parameters are mandatory, but missing for signal $sigIdx_s:\n".
                          "# ".join ("\n# ", @confDataMissing)."\n" );
    }

    #######################################################################
    # Convert all parameters using {UNIT}
    # We need to convert these parameters first since they are necessary to convert
    # current values with unit [mA]. It's ok to convert them twice.
    my @paraPrio = ('SignalCurrCompResistance',
                    'DSet_GAINSEL',
                    'HGAIN0',
                    'HGAIN1');

    # Loop over all parameters, parameters with name from @paraPrio are converted first
    foreach my $paraInputName_s ((@paraPrio, keys %{$cfg_ph->{LOC_PARA_IN}}))
    {
      # Get reference to parameter description hash
      my $paraIn_ph  = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};
      my $paraSig_ph = $paraIn_ph;

      # If signal specific is available, use it
      $paraSig_ph = $paraIn_ph->{SIGVAL}[$sigIdx_s] if (defined $paraIn_ph->{SIGVAL});

      # We only convert parameters with a value
      my $setValue_s = $paraSig_ph->{SETVAL};
      next if (!defined $setValue_s);

      # If no conversion is given, we use 'conv_OneToOne'
      my $conv_s = $paraIn_ph->{CONV};
      if (not defined $conv_s) {$conv_s = 'conv_OneToOne'; $paraIn_ph->{CONV} = $conv_s};

      # Get conversion parameters for current values with unit [mA]
      my $para1_s = undef;
      my $para2_s = undef;
      if ($conv_s =~ /conv_mA2DAC/)
      {
        my $res_s = $cfg_ph->{LOC_PARA_IN}{SignalCurrCompResistance}{SIGVAL}[$sigIdx_s]{INTVAL};
        my $gainsel_s = $cfg_ph->{LOC_PARA_IN}{DSet_GAINSEL}{SIGVAL}[$sigIdx_s]{INTVAL};
        my $hgain0_s = $cfg_ph->{LOC_PARA_IN}{HGAIN0}{SIGVAL}[$sigIdx_s]{INTVAL};
        my $hgain1_s = $cfg_ph->{LOC_PARA_IN}{HGAIN1}{SIGVAL}[$sigIdx_s]{INTVAL};
        $para1_s = $res_s;
        $para2_s = $hgain0_s if 0 == $gainsel_s;
        $para2_s = $hgain1_s if 1 == $gainsel_s;
      }

      # Convert phys value to code value
      my $codeValue_s = ConvPhysToCodeValue ($cfg_ph, $paraInputName_s, $setValue_s, $conv_s, $para1_s, $para2_s);

      # Convert code value back to phys value to see the effects of conversion
      my $backValue_s = ConvCodeToPhysValue ($cfg_ph, $paraInputName_s, $codeValue_s, $conv_s, $para1_s, $para2_s);

      ###########################
      # Generate history string
      # Re-construct the source for {HISTORY}
      my $source_s = undef;
      $source_s = "Config value"   if (    defined $paraIn_ph->{IMPORTANCE});
      $source_s = "Internal value" if (not defined $paraIn_ph->{IMPORTANCE});

      # Get the unit of the parameter for {HISTORY}
      my $unit_s = $paraIn_ph->{UNIT};
      if (! defined $unit_s) { $unit_s = "" }
      $paraSig_ph->{HISTORY} = "[DecodePar] $source_s $setValue_s $unit_s";
      if ($conv_s eq "conv_ns2ticks")
      {
        # Convert code value to hex
        my $codeValueHex_s = sprintf ("0x%04x",$codeValue_s);
        $paraSig_ph->{HISTORY} .= " => $codeValue_s = $codeValueHex_s";
        # Give information about possible rounding problems
        if ($setValue_s != $backValue_s)
        {
          $paraSig_ph->{HISTORY} .= " ( = ".$backValue_s." ".$unit_s." )";
        }
      }
      else
      {
        # there should be no rounding problem since value is not numeric
        $paraSig_ph->{HISTORY} .= " => ".$codeValue_s;
      }
        $paraSig_ph->{HISTORY} .= " (".$conv_s.")";
      # End of history string
      ###########################

      # Save results
      $paraSig_ph->{INTVAL} = $codeValue_s;
    }
    # End of Convert
    #######################################################################
  }
}

####################################################################################################
#
# DecodeInterrupts
#
# This routine:
# - is called once per config set and takes $inp_ph as input
# - just copies the interrupt configuration conf data to rba_IoExtFscSrv conf data
#
####################################################################################################
sub DecodeInterrupts
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];

  #######################################################################
  # interrupt config: copy directly to SRV pushdata
  my $int_pa = $inp_ph->{rba_IoExtFscDosVlv_Interrupt};

  if (defined ($int_pa))
  {
    my @interrupt_a = @{ $int_pa };

    foreach my $int_ph ( @interrupt_a )
    {
      my $name_s = $int_ph->{rba_IoExtFscDosVlv_Interrupt__KEY}{content};
      my $header_s = $int_ph->{rba_IoExtFscDosVlv_InterruptCallbackHeaderfile}{content};
      my $callback_s = $int_ph->{rba_IoExtFscDosVlv_InterruptCallbackFunction}{content};
      if ( !defined ($header_s)   || $header_s    eq "" ||
           !defined ($callback_s) || $callback_s  eq ""    )
      {
        rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in DecodeConfigInterrupts()\n".
                            "# In configuration of parameter $name_s:\n".
                            "# Either CALLBACK_FUNCTION tag or CALLBACK_HEADERFILE tag is empty! This cannot work!\n"
                          );
      }
      foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
      {
        # same config for all sequencers
        my $devchseq_s = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"};
        $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Int_KG}{$name_s}{IntFile} = $header_s;
        $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Int_KG}{$name_s}{IntFunc} = $callback_s;
      }
    }
  }
}

####################################################################################################
#
# ProcessParameters
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - it processes the values of the parameters (all are valid at this point)
#   and calculates intermediate data, e.g. End Of Count (_EOC) values for microcode timers
#
####################################################################################################
sub ProcessParameters
{
  my $cfg_ph = $_[0];

  # Loop over all signal specific parameters
  foreach my $sigIdx_s (0..@{$cfg_ph->{"CFG_SIGNAL"}}-1)
  {

    #######################################################################
    # Put two 8 bit dram values to one 16 bit dram location
    # e.g. for dataset currents
    # Loop over all parameters, search for DRAMHI, DRAMLO
    foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};
      my $paraHi_s = $paraIn_ph->{DRAMHI};
      my $paraLo_s  = $paraIn_ph->{DRAMLO};

      if ( defined $paraHi_s && defined $paraLo_s )
      {
        # Get reference to parameter description hash
        my $paraInHi_ph = $cfg_ph->{LOC_PARA_IN}{$paraHi_s};
        my $paraInLo_ph = $cfg_ph->{LOC_PARA_IN}{$paraLo_s};

        # Merge parameter info
        foreach my $key_s ('UNIT','CONV')
        {
          $paraIn_ph->{$key_s} = $paraInHi_ph->{$key_s}."/".$paraInLo_ph ->{$key_s}
        }

        if (defined $paraInHi_ph->{SIGVAL} && defined $paraInLo_ph->{SIGVAL})
        {
          # Create merged "SIGVAL" values
          my $paraInSig_ph = $paraIn_ph->{SIGVAL}[$sigIdx_s] = {};

          # Get reference to parameter description hash
          my $paraInHiSig_ph = $paraInHi_ph->{SIGVAL}[$sigIdx_s];
          my $paraInLoSig_ph = $paraInLo_ph->{SIGVAL}[$sigIdx_s];

          # Merge parameter info
          foreach my $key_s ('HISTORY','SETVAL')
          {
            $paraInSig_ph->{$key_s} = $paraInHiSig_ph->{$key_s}."/".$paraInLoSig_ph ->{$key_s}
          }

          # Copy callback info
          foreach my $key_s ('CBFUNC','CBHEADER')
          {
            $paraInSig_ph->{$key_s} = $paraInHiSig_ph->{$key_s}
          }

          # Compress and write new value
          $paraInSig_ph->{'INTVAL'} = (($paraInHiSig_ph->{'INTVAL'} & 0xFF) << 8)
                                       | ($paraInLoSig_ph->{'INTVAL'} & 0xFF);

          $paraInSig_ph->{'TARGET'} = 'ta_dram';
        }
      }
    }
    # End two 8 bit to one 16 bit relocation
    #######################################################################

    #######################################################################
    # Offset compensation gain
    # Search the biggest gain value and set it as offset compensation gain value
    my $maxGain_s = 0;
    # Loop over all parameters
    foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      # Get reference to parameter description hash
      my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};

      if ( defined ($paraIn_ph->{CONV}) && $paraIn_ph->{CONV} eq 'conv_gain' )
      {
        if (defined ($paraIn_ph->{SIGVAL})
          &&defined ($paraIn_ph->{SIGVAL}[$sigIdx_s]{INTVAL})
                  && $paraIn_ph->{SIGVAL}[$sigIdx_s]{INTVAL} > $maxGain_s)
        {
            $maxGain_s = $paraIn_ph->{SIGVAL}[$sigIdx_s]{INTVAL};
        }
      }
    }
    $cfg_ph->{LOC_PARA_IN}{GAINOFFCOMP}{SIGVAL}[$sigIdx_s]{INTVAL} = $maxGain_s;
    $cfg_ph->{LOC_PARA_IN}{GAINOFFCOMP}{CONV} = "conv_gain";
    # End offset compensation gain
    #######################################################################

    #######################################################################
    # Delay between LS off and offset compensation on
    my $paraSig_ph = $cfg_ph->{LOC_PARA_IN}{DLYLSOFFCOMP}{SIGVAL}[$sigIdx_s] //= {}; # only if not defined..
    my $dsblWin_s = $cfg_ph->{LOC_PARA_IN}{DiagSetAdFdbkDsblWin_LS}{SIGVAL}[$sigIdx_s]{SETVAL};
    my $bdMinTim_s = $cfg_ph->{LOC_PARA_IN}{DiagSetBdMinTimAct}{SIGVAL}[$sigIdx_s]{SETVAL};
    $paraSig_ph->{SETVAL} = $dsblWin_s;
    $paraSig_ph->{INTVAL} = ConvPhysToCodeValue($cfg_ph,"DLYLSOFFCOMP",$dsblWin_s,"conv_ns2ticks");
    $paraSig_ph->{HISTORY}  = sprintf("[DlyLSOffComp] DsblWinLs %d ns", $dsblWin_s);
    $paraSig_ph->{TARGET}   = 'ta_ucdefine';
    # Check that DsblWin is less than BdMinTim because of microcode constraints (should never occur)
    if ( $dsblWin_s >= $bdMinTim_s )
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ProcessParameters(), signal $sigIdx_s\n".
                                       "# DiagSetAdFdbkDsblWin_LS has to be less than DiagSetBdMinTimAct!\n" );
    }
    # End delay between LS off and offset compensation on
    #######################################################################

    #######################################################################
    # Opening phase duty cycle -> EOC values for PWM on (OPON) and PWM off (OPOFF)
    my $oPeriod_s = $cfg_ph->{LOC_PARA_IN}{OPERIOD   }{SIGVAL}[$sigIdx_s]{INTVAL};   # config, mandatory
    my $oDuty_s   = $cfg_ph->{LOC_PARA_IN}{DSet_ODUTY}{SIGVAL}[$sigIdx_s]{INTVAL};   # config, mandatory
    my $cbk_s     = $cfg_ph->{LOC_PARA_IN}{DSet_ODUTY}{SIGVAL}[$sigIdx_s]{CBFUNC};   # config, mandatory
    my $header_s  = $cfg_ph->{LOC_PARA_IN}{DSet_ODUTY}{SIGVAL}[$sigIdx_s]{CBHEADER}; # config, mandatory
    if ( 0 == $oDuty_s )
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ProcessParameters(), signal $sigIdx_s\n".
                                       "# Parameter DSet_ODUTY = 0 will lead to wrong PWM output, and is not allowed!\n" );
    }
    my $onTicks_s  = int (      ($oDuty_s / 100) * $oPeriod_s);
    my $offTicks_s = int (((100-$oDuty_s) / 100) * $oPeriod_s);
    my $hist_s   = sprintf("[PWM] period timer ticks %d = 0x%04x, duty cycle %d %% => on ticks %d = 0x%04x, off ticks %d = 0x%04x",
                            $oPeriod_s,$oPeriod_s,$oDuty_s,$onTicks_s,$onTicks_s,$offTicks_s,$offTicks_s);
    $cfg_ph->{LOC_PARA_IN}{ DSet_OPON_EOC}{SIGVAL}[$sigIdx_s]{INTVAL}   = $onTicks_s;
    $cfg_ph->{LOC_PARA_IN}{DSet_OPOFF_EOC}{SIGVAL}[$sigIdx_s]{INTVAL}   = $offTicks_s;
    $cfg_ph->{LOC_PARA_IN}{ DSet_OPON_EOC}{SIGVAL}[$sigIdx_s]{TARGET}   = "ta_dram";
    $cfg_ph->{LOC_PARA_IN}{DSet_OPOFF_EOC}{SIGVAL}[$sigIdx_s]{TARGET}   = "ta_dram";
    $cfg_ph->{LOC_PARA_IN}{ DSet_OPON_EOC}{SIGVAL}[$sigIdx_s]{HISTORY}  = $hist_s;
    $cfg_ph->{LOC_PARA_IN}{DSet_OPOFF_EOC}{SIGVAL}[$sigIdx_s]{HISTORY}  = $hist_s;
    $cfg_ph->{LOC_PARA_IN}{ DSet_OPON_EOC}{SIGVAL}[$sigIdx_s]{CBFUNC}   = $cbk_s;
    $cfg_ph->{LOC_PARA_IN}{DSet_OPOFF_EOC}{SIGVAL}[$sigIdx_s]{CBFUNC}   = $cbk_s;
    $cfg_ph->{LOC_PARA_IN}{ DSet_OPON_EOC}{SIGVAL}[$sigIdx_s]{CBHEADER} = $header_s;
    $cfg_ph->{LOC_PARA_IN}{DSet_OPOFF_EOC}{SIGVAL}[$sigIdx_s]{CBHEADER} = $header_s;
    # End offset compensation gain
    #######################################################################

    #######################################################################
    # Distribute resistance         + gain          to uCode
    #  and      (resistance * 1000) + (gain * 1000) to c-code
    foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      # Get reference to parameter description hash
      my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};

      if (defined $paraIn_ph->{SIGVAL} && defined $paraIn_ph->{SIGVAL}[$sigIdx_s])
      {
        my $paraInSig_ph = $paraIn_ph->{SIGVAL}[$sigIdx_s];

        if ( defined ($paraIn_ph->{CONV}) && $paraIn_ph->{CONV} eq 'conv_gain')
        {
          # put normal gain value to microcode
          $paraInSig_ph->{TARGET} = 'ta_ucdefine';

          # put gain value with factor 1000 to c-code
          $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_C_FACTOR"}{SIGVAL}[$sigIdx_s]{INTVAL} = ($paraInSig_ph->{INTVAL} * 1000);
          $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_C_FACTOR"}{SIGVAL}[$sigIdx_s]{TARGET} = 'ta_cdefine';
        }
        if ( $paraInputName_s eq 'SignalCurrCompResistance' )
        {
          # put resistance value with factor 1000 to c-code
          $cfg_ph->{LOC_PARA_IN}{"RSHUNT_C_FACTOR"}{SIGVAL}[$sigIdx_s]{INTVAL} = ($paraInSig_ph->{INTVAL} * 1000);
          $cfg_ph->{LOC_PARA_IN}{"RSHUNT_C_FACTOR"}{SIGVAL}[$sigIdx_s]{TARGET} = 'ta_cdefine';
        }
      }
    }
    #######################################################################

    #######################################################################
    # Calculate tolerances of parameters
    my $timeTolr_s     = rba_IoExtFscSrv_Library::TicksTolr_ns(1);
    my $hgain0_s = $cfg_ph->{LOC_PARA_IN}{HGAIN0}{SIGVAL}[$sigIdx_s]{INTVAL};
    my $hgain1_s = $cfg_ph->{LOC_PARA_IN}{HGAIN1}{SIGVAL}[$sigIdx_s]{INTVAL};
    my $holdCurTolr0_s = rba_IoExtFscSrv_Library::DacTolr_mA
    ( $cfg_ph->{LOC_PARA_IN}{SignalCurrCompResistance}{SIGVAL}[$sigIdx_s]{INTVAL},$hgain0_s );
    my $holdCurTolr1_s = rba_IoExtFscSrv_Library::DacTolr_mA
    ( $cfg_ph->{LOC_PARA_IN}{SignalCurrCompResistance}{SIGVAL}[$sigIdx_s]{INTVAL},$hgain1_s );
    $cfg_ph->{LOC_PARA_IN}{HCURL_0_TOLR}{SIGVAL}[$sigIdx_s]{INTVAL} = $holdCurTolr0_s;
    $cfg_ph->{LOC_PARA_IN}{HCURH_0_TOLR}{SIGVAL}[$sigIdx_s]{INTVAL} = $holdCurTolr0_s;
    $cfg_ph->{LOC_PARA_IN}{HCURL_1_TOLR}{SIGVAL}[$sigIdx_s]{INTVAL} = $holdCurTolr1_s;
    $cfg_ph->{LOC_PARA_IN}{HCURH_1_TOLR}{SIGVAL}[$sigIdx_s]{INTVAL} = $holdCurTolr1_s;
    $cfg_ph->{LOC_PARA_IN}{OLNGTH_TOLR} {SIGVAL}[$sigIdx_s]{INTVAL} = $timeTolr_s;
    $cfg_ph->{LOC_PARA_IN}{ODUTY_TOLR}  {SIGVAL}[$sigIdx_s]{INTVAL} = 1; # percent
    $cfg_ph->{LOC_PARA_IN}{FDLNGTH_TOLR}{SIGVAL}[$sigIdx_s]{INTVAL} = $timeTolr_s;
    $cfg_ph->{LOC_PARA_IN}{FWLNGTH_TOLR}{SIGVAL}[$sigIdx_s]{INTVAL} = $timeTolr_s;
    # End of tolerances
    #######################################################################

    #######################################################################
    # EOC correction for all timing para which have an offset para _OFS
    foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      # Get reference to parameter description hash
      my $paraIn_ph  = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};
      my $paraEoc_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_EOC"};
      my $paraOfs_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_OFS"};
      my $paraCnt_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_CNT"};

      if (defined $paraOfs_ph && defined $paraIn_ph->{SIGVAL})
      {
        # calculate EOC (end of count) value for timer values
        # _EOC value includes runtime correction of microcode
        my $correctedCodeVal_s = $paraIn_ph->{SIGVAL}[$sigIdx_s]{INTVAL} - $paraOfs_ph->{INTVAL};

        # Do prescaler correction if necessary
        my $prescaler_s = 1;
        if (defined $paraCnt_ph) {$prescaler_s = $cfg_ph->{LOC_PARA_IN}{"COUNTER".$paraCnt_ph->{SETVAL}."_PRESCALER"}{SETVAL}; }
        # Round ( for positive numbers only )
        my $correctedCodeValPre_s = int (( $correctedCodeVal_s / $prescaler_s ) + 0.5 );

        # Do limitation to 16 bit values
        $correctedCodeValPre_s = 0 if $correctedCodeValPre_s < 0;
        $correctedCodeValPre_s = 65535 if $correctedCodeValPre_s > 65535;

        # Build history string for parameter
        my $correctedPhyVal_s = ConvCodeToPhysValue($cfg_ph,$paraInputName_s,$correctedCodeVal_s,"conv_ns2ticks");
        my $history_s   = sprintf("[EndOfCount] conf %d ns = %d ticks => offset %d ticks => corrected ticks %d = %d ns, prescaler %d => resulting ticks %d = 0x%x",
                        $paraIn_ph->{SIGVAL}[$sigIdx_s]{SETVAL}, $paraIn_ph->{SIGVAL}[$sigIdx_s]{INTVAL},
                        $paraOfs_ph->{SETVAL}, $correctedCodeVal_s, $correctedPhyVal_s, $prescaler_s, $correctedCodeValPre_s, $correctedCodeValPre_s);

        # Build runtime correction value _OFS
        $paraOfs_ph->{INTVAL} = int ( ( $paraOfs_ph->{INTVAL} / $prescaler_s ) + 0.5 );
        $paraOfs_ph->{HISTORY} .= " (divided by prescaler ".$prescaler_s.")";

        if (defined $paraEoc_ph) 
        {
          $paraEoc_ph->{SIGVAL}[$sigIdx_s]{INTVAL} = $correctedCodeValPre_s;
          # Overtake common attributes
          foreach my $key_s ('UNIT','CONV','INTERFACE')
          {
            $paraEoc_ph->{$key_s} = $paraIn_ph->{$key_s};
          }
          # Overtake signal specific attributes
          foreach my $key_s ('HISTORY','CBFUNC','CBHEADER')
          {
            $paraEoc_ph->{SIGVAL}[$sigIdx_s]{$key_s} = $paraIn_ph->{SIGVAL}[$sigIdx_s]{$key_s};
          }

          # Do copy / move action dending on $paraIn_ph->{TARGET} = target from parameter table
          if (   defined $paraIn_ph->{TARGET}
                      && $paraIn_ph->{TARGET} eq 'ta_dram')
          {
            # write signal specific target (overrides target from parameter table)
            $paraIn_ph->{SIGVAL}[$sigIdx_s]{TARGET} = 'ta_none';
            $paraEoc_ph->{SIGVAL}[$sigIdx_s]{TARGET} = 'ta_dram';
          }
          else
          {
            # write signal specific target (overrides target from parameter table)
            $paraIn_ph->{SIGVAL}[$sigIdx_s]{TARGET} = 'ta_none';
            $paraEoc_ph->{SIGVAL}[$sigIdx_s]{TARGET} = 'ta_define';
          }
          # Append history
          $paraEoc_ph->{SIGVAL}[$sigIdx_s]{HISTORY} .= " ". $history_s;
        }
	  }
    }
    #######################################################################

    #######################################################################
    # Create PRETIM [ns] to satisfy GETCONFIG interfaces
    {
      my $paraLngth_ph  = $cfg_ph->{LOC_PARA_IN}{PRLNGTH}{SIGVAL}[$sigIdx_s];
      my $paraTim_ph = $cfg_ph->{LOC_PARA_IN}{PRETIM}{SIGVAL}[$sigIdx_s] = {};
      $paraTim_ph->{INTVAL} = sprintf ("%d", $paraLngth_ph->{SETVAL});
      $paraTim_ph->{HISTORY} = "[Calculated] code value of PRETIM represents the physical value of PRLNGTH in nanoseconds";
    }
    #######################################################################

    #######################################################################
    # Fine tuning for PRLNGTH + additional checks!
    {
      ############################################
      # Build minimum prerun length: Code run time..
      my $mindelay_s  = $cfg_ph->{LOC_PARA_IN}{PRLNGTH_OFS}{SETVAL};
      # + LS-HS Delay
      if(  $cfg_ph->{LOC_PARA_IN}{ACTDLYLSHS}{SIGVAL}[$sigIdx_s]{INTVAL}
         > $cfg_ph->{LOC_PARA_IN}{ACTDLYLSHS_MIN}{SETVAL})
      {
          $mindelay_s += $cfg_ph->{LOC_PARA_IN}{ACTDLYLSHS}{SIGVAL}[$sigIdx_s]{INTVAL};
      }
      else
      {
          $mindelay_s += $cfg_ph->{LOC_PARA_IN}{ACTDLYLSHS_MIN}{SETVAL};
      }
      # + Start delay
      $mindelay_s += $cfg_ph->{LOC_PARA_IN}{START_OFS}{SETVAL};
      my $mindelayPhys_s = ConvCodeToPhysValue($cfg_ph,"PRLNGTH__STEP1",$mindelay_s,"conv_ns2ticks");
      ############################################

      ############################################
      # Check if the configured time is less than the $mindelay_s
      if ( $cfg_ph->{LOC_PARA_IN}{PRLNGTH}{SIGVAL}[$sigIdx_s]{INTVAL} < $mindelay_s )
      {
          rba_IoExtFscDosVlv_EcucProc::Exit("ERROR: configuration value of Pre-Run time (PRLNGTH) is less than the code runtime: ".
                             $cfg_ph->{LOC_PARA_IN}{PRLNGTH}{SETVAL}."ns < ".$mindelayPhys_s."ns");
      }
      ############################################

      ############################################
      # Calculate the EOC value (timer ticks)
      my $counterCodeVal_s = $cfg_ph->{LOC_PARA_IN}{PRLNGTH}{SIGVAL}[$sigIdx_s]{INTVAL} - $mindelay_s;
      my $counterPhyVal_s = ConvCodeToPhysValue($cfg_ph,"PRLNGTH__STEP2",$counterCodeVal_s,"conv_ns2ticks");
      my $paraEoc_ph = $cfg_ph->{LOC_PARA_IN}{"PRLNGTH_EOC"}{SIGVAL}[$sigIdx_s];
      $paraEoc_ph->{INTVAL} = $counterCodeVal_s;
      ############################################

      ############################################
      # Write history string
      # Do not append in this case, because there is already an EOC
      # correction which may not be valid for this parameter!
      $paraEoc_ph->{HISTORY} = sprintf("[Prerun] min delay = %d ns => conf = %d ns => add delay = %d ns = %d ticks",
                               $mindelayPhys_s, $cfg_ph->{LOC_PARA_IN}{PRLNGTH}{SIGVAL}[$sigIdx_s]{SETVAL}, $counterPhyVal_s, $counterCodeVal_s);
    }
    #######################################################################

    #######################################################################
    # Create FDLSOFF to satisfy GETCONFIG interface
    {
      # Build minimum delay: Code run time..
      # Get the minimum HS-LS deactivation time for FD
      my $dactdlyhsls_min_s = $cfg_ph->{LOC_PARA_IN}{DACTDLYHSLS_MIN}{SETVAL};
      my $delayCodeVal_s = $cfg_ph->{LOC_PARA_IN}{FDLSOFF_OFS}{SETVAL};
      # + HS-LS Delay
      if($cfg_ph->{LOC_PARA_IN}{DACTDLYHSLS}{SIGVAL}[$sigIdx_s]{INTVAL} > $dactdlyhsls_min_s)
      {
          $delayCodeVal_s += $cfg_ph->{LOC_PARA_IN}{DACTDLYHSLS}{SIGVAL}[$sigIdx_s]{INTVAL};
      }
      else
      {
          $delayCodeVal_s += $dactdlyhsls_min_s;
      }
      # + interrupt latency
      $delayCodeVal_s += $cfg_ph->{LOC_PARA_IN}{STOP_OFS}{SETVAL};
      ############################################

      ############################################
      # Write history string
      my $delayPhyVal_s = ConvCodeToPhysValue($cfg_ph,"FDLSOFF",$delayCodeVal_s,"conv_ns2ticks");
      my $history_s   = sprintf("[Calculated] %d ns => %d timer ticks = 0x%x", $delayPhyVal_s, $delayCodeVal_s, $delayCodeVal_s);

      my $para_ph = $cfg_ph->{LOC_PARA_IN}{"FDLSOFF"}{SIGVAL}[$sigIdx_s] = {};
      $para_ph->{INTVAL} = sprintf ("%d", $delayPhyVal_s);
      $para_ph->{HISTORY} .= " ". $history_s;
    }
    #######################################################################

  } # foreach my $sigIdx_s
}

####################################################################################################
#
# LocateParameters
#
# This routine:
# - is the eMGS coderam / dataram locator
# - is called once per config set and takes $cfg_ph as input
# - should be called very late in the script
#   after calling this function there should be no changes to parameter values
#
####################################################################################################
sub LocateParameters
{
  my $cfg_ph = $_[0];

  # Locator output
  $cfg_ph->{LOC_PARA_OUT_DRAM} = [];
  $cfg_ph->{LOC_PARA_OUT_CDEFINE} = [];
  $cfg_ph->{LOC_PARA_OUT_UCDEFINE} = [];

  #######################################################################
  # Locator:
  # Copy the converted value and the target (ta_dram,ta_ucdefine..) to a new hash LOC_PARA_OUT_X
  #   - Target 'ta_ucdefine' or 'ta_dram': copy values for each channel {DEVxCHy}, since each channel can have its own values
  #   - Target 'ta_none' or cdefines: copy values for all channels
  #   - Remove sequencer specific parameters, if sequencer not used in a channel
  # Set functional variants to select wheter CONST or VAR is used for a parameter

  # Loop over all parameters
  foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    # Error: Value already located?
    my $error_s = 0;

    # Loop over all signal specific parameters
    foreach my $sigIdx_s (0..@{$cfg_ph->{"CFG_SIGNAL"}}-1)
    {
      my $devch_s   = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCH"};
      my $sigName_s = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};
      my $paraInputNameHi_s  = $paraInputName_s . "_HI";
      my $paraInputNameLo_s  = $paraInputName_s . "_LO";

      # Get reference to parameter description hash
      my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};

      # Try to get signal specific value, default: global
      my $paraInSig_ph = $paraIn_ph;
      if (defined $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{SIGVAL})
      {
        $paraInSig_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{SIGVAL}[$sigIdx_s];
      }

      # We only locate parameters with a value
      my $confValue_ph = $paraInSig_ph->{INTVAL};
      next if (!defined $confValue_ph);

      # Get signal specific target
      my $target_s = $paraInSig_ph->{TARGET};
      if (not defined $target_s)
      {
        # Get global target
        $target_s = $paraIn_ph->{TARGET};
        if (not defined $target_s)
        {
          # at this point, all targets should be defined!
          rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR: locator: target missing for para $paraInputName_s.\n" );
        }
      }

      # Default: we assume value is not channel specific -> scalar
      my $confValue_s = $confValue_ph;

      # Checks and hi/lo value generation for microcode constants
      if (defined ($paraIn_ph->{UCTYPE}) && ($target_s eq 'ta_define' || $target_s eq 'ta_ucdefine'))
      {
        # Check if uc_hex8 value can be stored
        if ($paraIn_ph->{UCTYPE} eq 'uc_hex8' && ($confValue_s < 0 || $confValue_s > 255))
        {
          rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in LocateParameters()\n".
                             "# The binary representation in parameter $paraInputName_s exceeds 8 bit range\n" );
        }
        # Check if uc_hex16 value can be stored
        if ($paraIn_ph->{UCTYPE} eq 'uc_hex16' && ($confValue_s < 0 || $confValue_s > 65535))
        {
          rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in LocateParameters()\n".
                             "# The binary representation in parameter $paraInputName_s exceeds 16 bit range\n" );
        }
        # Generate hi / lo values for microcode for hex16
        if ($paraIn_ph->{UCTYPE} eq 'uc_hex16')
        {
            $cfg_ph->{LOC_PARA_OUT_UCDEFINE}[$sigIdx_s]{$paraInputNameHi_s}{CODEVALUE} = $confValue_s >> 8;
            $cfg_ph->{LOC_PARA_IN}{$paraInputNameHi_s}{UCTYPE}='uc_hex8';
            $cfg_ph->{LOC_PARA_IN}{$paraInputNameHi_s}{COMMENT}="[Calculated] High byte of 16 bit value $paraInputName_s";
            $cfg_ph->{LOC_PARA_OUT_UCDEFINE}[$sigIdx_s]{$paraInputNameLo_s}{CODEVALUE} = $confValue_s & 0x00FF;
            $cfg_ph->{LOC_PARA_IN}{$paraInputNameLo_s}{UCTYPE}='uc_hex8';
            $cfg_ph->{LOC_PARA_IN}{$paraInputNameLo_s}{COMMENT}="[Calculated] Low  byte of 16 bit value $paraInputName_s";
        }
      }
      # Locate and check location error (should never occur if order Decode -> Process -> Locate is always OK)
      if ($target_s eq 'ta_dram')
      {
        $error_s = 1 if (defined $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$paraInputName_s});
        $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$paraInputName_s}{CODEVALUE} = $confValue_s;
      }
      if ($target_s eq 'ta_define' || $target_s eq 'ta_ucdefine')
      {
        $error_s = 1 if (defined $cfg_ph->{LOC_PARA_OUT_UCDEFINE}[$sigIdx_s]{$paraInputName_s});
        $cfg_ph->{LOC_PARA_OUT_UCDEFINE}[$sigIdx_s]{$paraInputName_s}{CODEVALUE} = $confValue_s;
      }
      if ($target_s eq 'ta_define' || $target_s eq 'ta_cdefine')
      {
        $error_s = 1 if (defined $cfg_ph->{LOC_PARA_OUT_CDEFINE}[$sigIdx_s]{$paraInputName_s});
        $cfg_ph->{LOC_PARA_OUT_CDEFINE}[$sigIdx_s]{$paraInputName_s}{CODEVALUE} = $confValue_s;
      }
      if ($error_s)
      {
        rba_IoExtFscDosVlv_EcucProc::Exit( "# ERROR in LocateParameters()\n".
                            "# Parameter $paraInputName_s was already located (signal $sigIdx_s)! \n".
                            "# Please do not change LOC_PARA_OUT_X, just change LOC_PARA_IN!\n" );
      }

      # Generate functional variants for parameters which can be CONST *or* VAR..
      # for EOC values we take the parent for CONST / VAR check :(
      my $paraInputBaseName_s = $paraInputName_s;
      $paraInputBaseName_s =~ s/_EOC//;
      my $checkPara_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputBaseName_s};
      my $conftype_s   = $checkPara_ph->{CONFTYPE};
      if (   defined $target_s
          && defined $conftype_s
          && $target_s   ne "ta_none"
          && $conftype_s eq "ct_varconst")
      {
        if ( $target_s eq "ta_dram" )
        {
          $cfg_ph->{CFG_FNCVAR}[$sigIdx_s]{"FSCDOSVLV_FNCVAR_".uc($paraInputName_s)."_CONST"} = "DISABLE";
        }
        else
        {
          $cfg_ph->{CFG_FNCVAR}[$sigIdx_s]{"FSCDOSVLV_FNCVAR_".uc($paraInputName_s)."_CONST"} = "ENABLE";
        }
      }
    } # foreach my $sigIdx_s
  }
  # End of Locator
  #######################################################################

  #######################################################################
  # Index generation with grouping
  # Note:
  # This is NOT signal specific, it is ok to use signal 0 for target,
  # since there is at least one signal when component rba_IoExtFscDosVlv is used

  #####
  # Create a temporary hash %groups_h like:
  #  { 'DSet0' => { 'DSet0_BCURH_BCURL',
  #                 'DSet0_BLNGTH',
  #                 'DSet0_HCURH_HCURL',
  #                 'DSet0_PCURH_PCURL',
  #                 'DSet0_PLNGTH',
  #                 'DSet0_NOFBCYCL' {,
  #     'DSet1' => { ... } , ...         }
  #   The parameters in the group will be sorted alphabetically.
  #   This will help us a lot.
  my %groups_h;
  foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    my $group_s  = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{GRP};
    my $target_s = undef;
    if (defined $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{SIGVAL})
    {
      $target_s = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{SIGVAL}[0]{TARGET};
    }
    if (! defined $target_s)
    {
      $target_s = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{TARGET};
    }
    if (defined $group_s && defined $target_s && $target_s eq 'ta_dram')
    {
      push (@{$groups_h{$group_s}},$paraInputName_s);
      @{$groups_h{$group_s}} = sort (@{$groups_h{$group_s}});
    }
  }

  #####
  # Generate a hash for describing the order of groupmembers $cfg_ph->{LOC_GRP_ORDER}
  # And check that all groups have the same size and the same content
  # This is necessary because we generate structs in C for access to the groups
  foreach my $group_s (sort keys %groups_h)
  {
    # Store reference group for each group by omitting any numbers
    my $grpBase_s = $group_s;
    $grpBase_s =~ s/\d+/0/g;
    if (not defined $cfg_ph->{LOC_GRP_ORDER}{$grpBase_s})
    {
      $cfg_ph->{LOC_GRP_ORDER}{$grpBase_s} = $groups_h{$group_s};
    }
    else
    {
      # reference group exists -> compare
      my $max1_s = @{$groups_h{$group_s}};
      my $max2_s = @{$cfg_ph->{LOC_GRP_ORDER}{$grpBase_s}};
      if ($max1_s != $max2_s)
      {
        rba_IoExtFscDosVlv_EcucProc::Exit("# $group_s does not have the same size as other groups from same type\n");
      }
      foreach my $idx_s (0..$max1_s-1)
      {
        my $left_s = @{$groups_h{$group_s}}[$idx_s];
        my $right_s = @{$cfg_ph->{LOC_GRP_ORDER}{$grpBase_s}}[$idx_s];
        $left_s =~ s/\d+//g;
        $right_s =~ s/\d+//g;
        if ($left_s ne $right_s)
        {
          rba_IoExtFscDosVlv_EcucProc::Exit("# $group_s does not have the same content as other groups from same type\n");
        }
      }
    }
  }

  #####
  # Generate DRAM addresses for all DRAM parameters
  # Loop over all signal specific parameters
  my $idxDramBuf_s = 0;
  foreach my $sigIdx_s (0..@{$cfg_ph->{"CFG_SIGNAL"}}-1)
  {
    my $devch_s   = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCH"};
    my $sigName_s = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};
    my $maxIndex_s = 0;

    # Store the start adress of signal dram in dram init buffer
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DRAMBUFIDX"} = $idxDramBuf_s;

    # Locate inner the groups (e.g. DSetx), sorted by group name
    foreach my $grpName_s (sort keys (%groups_h))
    {
      foreach my $grpIdx_s ( 0..@{$groups_h{$grpName_s}}-1 )
      {
        my $grpPara_s = @{$groups_h{$grpName_s}}[$grpIdx_s];
        # if this paramater was located (= is used) -> assign index
        if (defined $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$grpPara_s})
        {
          $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$grpPara_s}{DRAMADDR} = $maxIndex_s++;
          $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$grpPara_s}{GRPIDX} = $grpIdx_s;
          $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$grpPara_s}{GRPNAME} = $grpName_s;
        }
      }
    }

    # Loop over all non-grouped parameters
    foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      # if this paramater was located (= is used) and does not have an index already -> assign index
      if (   defined ($cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$paraInputName_s})
         && !defined $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$paraInputName_s}{DRAMADDR} )
      {
        $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$paraInputName_s}{DRAMADDR} = $maxIndex_s++;
      }
    }

    # Store DRAM size for this signal
    $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DRAMSIZE"} = $maxIndex_s;

    # Increment index of start adress of signal dram in dram init buffer by DRAMSIZE
    $idxDramBuf_s += $maxIndex_s;
  }

  #####
  # Generate hashes for parameter interface generation
  # Loop over all signal specific parameters
  my $paraInfo_ph = $cfg_ph->{LOC_PARA_OUT_INTF} = {};
  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $sigName_s = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};

    ########################################################
    # Generate parameter lists and association to parameter type
    # See rba_IoExtFscDosVlv_ParaType_ten
    foreach my $name_s (sort keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]})
    {
      # Case 1: VAR parameter, VAR interface
      my $interface_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{INTERFACE};
      if ( defined $interface_s && $interface_s eq 'if_var' )
      {
        $paraInfo_ph->{$name_s}[$sigIdx_s]{TYPE} = "VAR_INTF_VAR";
      }
      # Case 2: VAR parameter, DSET interface
      my $group_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{GRP};
      if ( defined $interface_s && $interface_s eq 'if_dset' )
      {
        $paraInfo_ph->{$group_s}[$sigIdx_s]{TYPE} = "VARGRP_INTF_DSET";
      }
    }
    foreach my $name_s (sort keys %{$cfg_ph->{LOC_PARA_OUT_CDEFINE}[$sigIdx_s]})
    {
      # Case 3: CONST parameter, CONFIG interface
      my $interface_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{INTERFACE};
      if ( defined $interface_s && $interface_s eq 'if_config' )
      {
        $paraInfo_ph->{$name_s}[$sigIdx_s]{TYPE} = "CONST_INTF_CONFIG";
      }
      # Case 4: CONST parameter, VAR interface
      if ( defined $interface_s && $interface_s eq 'if_var' )
      {
        $paraInfo_ph->{$name_s}[$sigIdx_s]{TYPE} = "CONST_INTF_VAR";
      }
      # Case 5: CONST parameter, no external interface
      if ( defined $interface_s && $interface_s eq 'if_int' )
      {
        $paraInfo_ph->{$name_s}[$sigIdx_s]{TYPE} = "CONST_INTF_INT";
      }
    }
    foreach my $name_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      # Case 6: act interface
      my $interface_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{INTERFACE};
      my $category_s  = $cfg_ph->{LOC_PARA_IN}{$name_s}{CATEGORY};

      # Case 7: special interfaces
      if ( defined $interface_s
       &&  $interface_s ne 'if_none'
       &&  $interface_s ne 'if_int'
       &&  $interface_s ne 'if_var'
       &&  $interface_s ne 'if_config'
       &&  $interface_s ne 'if_dset' )
      {
        $paraInfo_ph->{$name_s}[$sigIdx_s]{TYPE} = "OTHER";
      }
    }
    # Also add the invalid one
    $paraInfo_ph->{INVALID}[$sigIdx_s]{TYPE} = "INVALID";
  } # foreach my $sigIdx_s

  # Fill empty interface types with "INVALID"
  my $idx_s = 0;
  foreach my $name_s ( sort keys %{$cfg_ph->{LOC_PARA_OUT_INTF}} )
  {
    my $type_pa = $paraInfo_ph->{$name_s};
    foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
    {
      $type_pa->[$sigIdx_s]{TYPE} = "INVALID" if (not defined $type_pa->[$sigIdx_s]);
      $type_pa->[$sigIdx_s]{CBFUNC} = $cfg_ph->{CFG_NULL_PTR};
    }
  }

  #####
  # Generate Interface callback description
  # Loop over all signal specific parameters
  my $paraCbk_ph = $cfg_ph->{LOC_PARA_OUT_CBK} = {};
  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    ########################################################
    # Generate the association between Callback and Parameter/Group
    foreach my $name_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      my $cbFunc_s;
      if (defined $cfg_ph->{LOC_PARA_IN}{$name_s}{SIGVAL})
      {
        $cbFunc_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{SIGVAL}[$sigIdx_s]{CBFUNC};
      }
      my $group_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{GRP};

      # Default is null pointer
      $cbFunc_s = $cfg_ph->{CFG_NULL_PTR} if not defined $cbFunc_s;

      # Check if this parameter is actually used in our configuration
      if ( defined ($paraInfo_ph->{$name_s}) )
      {
          # CONST, VAR, CONFIG parameters
          $paraCbk_ph->{$cbFunc_s}[$sigIdx_s]{$name_s} = 'used';
          $paraInfo_ph->{$name_s}[$sigIdx_s]{CBFUNC} = $cbFunc_s;
      }
      # Check if this var group is actually used in our configuration
      if (   defined $group_s
          && defined $paraInfo_ph->{$group_s})
      {
          # VARGRP parameters
          $paraCbk_ph->{$cbFunc_s}[$sigIdx_s]{$group_s} = 'used';
          $paraInfo_ph->{$group_s}[$sigIdx_s]{CBFUNC} = $cbFunc_s;
      }
    }
  }
}

####################################################################################################
#
# CheckUCodeGrpOrder
#
# Microcode uses dataset group order; but the group order is dynamic, it is sorted alphabetically
# by input parameter.
# This function will abort the build if order was changed, so that the developer is forced
# to maintain the sync between perl and microcode group order.
#
####################################################################################################
sub CheckUCodeGrpOrder
{
  my $cfg_ph = $_[0];

  my $uCodeGrpOrder_ph = {
                        'DSet' => [
                                    #0
                                    'DSet_FDLNGTH_EOC',
                                    #1
                                    'DSet_FWLNGTH_EOC',
                                    #2
                                    'DSet_GAINSEL',
                                    #3
                                    'DSet_HCURH_HCURL',
                                    #4
                                    'DSet_OLNGTH_EOC',
                                    #5
                                    'DSet_OPOFF_EOC',
                                    #6
                                    'DSet_OPON_EOC',
                                  ]
                      };

  foreach my $group_s (sort keys %{$cfg_ph->{LOC_GRP_ORDER}})
  {
    if (defined ($uCodeGrpOrder_ph->{$group_s}))
    {
      if (@{$uCodeGrpOrder_ph->{$group_s}} != @{$cfg_ph->{LOC_GRP_ORDER}{$group_s}})
      {
        rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in CheckUCodeGrpOrder()\n".
                           "# Group $group_s does not have the same size as used in microcode implementation\n".
                           "# Please adjust microcode and variable \$uCodeGrpOrder_ph in function CheckUCodeGrpOrder()\n"
                          );
      }
      foreach my $paraIdx_s (0..@{$uCodeGrpOrder_ph->{$group_s}}-1)
      {
        if ($uCodeGrpOrder_ph->{$group_s}[$paraIdx_s] ne $cfg_ph->{LOC_GRP_ORDER}{$group_s}[$paraIdx_s])
        {
          rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in CheckUCodeGrpOrder()\n".
                             "# Group $group_s does not have the same order as used in microcode implementation\n".
                             "# Please adjust microcode and variable \$uCodeGrpOrder_ph in function CheckUCodeGrpOrder()\n"
                            );
        }
      }
    }
  }
}


####################################################################################################
#
# GenerateUCodeHWConfig
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates microcode content in $out_ph, which is based on the hardware configuration
#
####################################################################################################
sub GenerateUCodeHWConfig
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $sig_ph      = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s];
    my $devchseq_s  = $sig_ph->{"DEVCHSEQ"};
    my $devch_s     = $sig_ph->{"DEVCH"};
    my $sigName_s   = $sig_ph->{"NAME"};
    my $hs_s        = $sig_ph->{"HS"};
    my $ls_s        = $sig_ph->{"LS"};

    # VDSREFHS: use CONV_VDSREFHS_UC conversion for microcode selfbk command: VBoost / VBatt
    my $vdsRefHsIn_s = $cfg_ph->{LOC_PARA_IN}{VDSREFHS}{SIGVAL}[$sigIdx_s]{SETVAL};
    my $vdsRefHsOut_s = $cfg_ph->{CONV_VDSREFHS_UC}{$vdsRefHsIn_s};

    my $ucode_s = "";
    $ucode_s .=   "* --------------------------------------------------------------------------------------------------- *\n";
    $ucode_s .=   "* I/O output config for $sigName_s\n";
    $ucode_s .=   "* Predrivers\n";
    $ucode_s .=   "\#define  FSCDOSVLV_CONST_".$sigIdx_s."_OUT_HS     hs" . $hs_s            .";\n";
    $ucode_s .=   "\#define  FSCDOSVLV_CONST_".$sigIdx_s."_OUT_LS     ls" . $ls_s            .";\n";
    $ucode_s .=   "* Bias current sources\n";
    $ucode_s .=   "\#define  FSCDOSVLV_CONST_".$sigIdx_s."_BIAS_HS    hs" . $hs_s            .";\n";
    $ucode_s .=   "\#define  FSCDOSVLV_CONST_".$sigIdx_s."_BIAS_LS    ls" . $ls_s            .";\n";
    $ucode_s .=   "* Vds and Vsrc feedbacks of high side and low side\n";
    $ucode_s .=   "\#define  FSCDOSVLV_CONST_".$sigIdx_s."_THVDS_HS   hs" . $hs_s            . "v;\n";
    $ucode_s .=   "\#define  FSCDOSVLV_CONST_".$sigIdx_s."_THVSRC_HS  hs" . $hs_s            . "s;\n";
    $ucode_s .=   "\#define  FSCDOSVLV_CONST_".$sigIdx_s."_THVDS_LS   ls" .$ls_s            . "v;\n";
    $ucode_s .=   "* Vds high side reference voltage input\n";
    $ucode_s .=   "\#define  FSCDOSVLV_CONST_".$sigIdx_s."_REFVDS_HS  " .$vdsRefHsOut_s   . ";\n";
    $ucode_s .=   "* --------------------------------------------------------------------------------------------------- *\n\n";
    $out_ph->{UCODE_GEN}{DOSVLV_UCODE_HWCFG}[$sigIdx_s] = $ucode_s;
  }
}

####################################################################################################
#
# GenerateUCodeParameters
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates microcode content in $out_ph, which defines all constant parameter values
# - generates microcode content with dram layout, relative and absolute address info for micro code
#
####################################################################################################
sub GenerateUCodeParameters
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $sig_ph      = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s];
    my $devchseq_s  = $sig_ph->{"DEVCHSEQ"};
    my $devch_s     = $sig_ph->{"DEVCH"};
    my $sigName_s   = $sig_ph->{"NAME"};

    my $config_s = "";
    $config_s  = "* --------------------------------------------------------------------------------------------------- *\n";
    $config_s .= "* Generated Constants for $sigName_s on $devchseq_s\n";
    foreach my $para_s (sort( keys( %{$cfg_ph->{LOC_PARA_IN}} ) ))
    {
      if (defined $cfg_ph->{LOC_PARA_OUT_UCDEFINE}[$sigIdx_s]{$para_s})
      {
        my $codeval_s = $cfg_ph->{LOC_PARA_OUT_UCDEFINE}[$sigIdx_s]{$para_s}{CODEVALUE};
        my $type_s    = $cfg_ph->{LOC_PARA_IN}{$para_s}{UCTYPE};
        my $desc_s    = $cfg_ph->{LOC_PARA_IN}{$para_s}{COMMENT};
        my $hist_s;
        if (defined $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL})
        { $hist_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL}[$sigIdx_s]{HISTORY}; }

        $type_s = 'undefined' if not defined $type_s;
        $hist_s = '' if not defined $hist_s;
        $desc_s = '' if not defined $desc_s;

        if ( $type_s eq "uc_hex8" || $type_s eq "uc_hex16" )
        {
          $codeval_s = sprintf("%02xh", $codeval_s);
        }
        elsif ( $type_s eq "uc_gain" )
        {
          $codeval_s = sprintf("gain%s", $codeval_s);
        }
        else
        {
          rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in GenerateUCodeParameters()\n".
                             "# In constant \"$para_s\":\n".
                             "# Constant type \"$type_s\" is not supported!\n"
                            );
        }

        $config_s .= sprintf("#define FSCDOSVLV_CONST_%s_%-30s %10s; * %s\n",$sigIdx_s,uc($para_s),$codeval_s,$desc_s." ".$hist_s);
      }

    }
    $config_s .= "* --------------------------------------------------------------------------------------------------- *\n";
    $out_ph->{UCODE_GEN}{DOSVLV_UCODE_CONSTANTS}[$sigIdx_s] = $config_s;
  }
}


####################################################################################################
#
# GenerateCSignalArrays
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates c-code content in $out_ph, with arrays holding signal specific info
#
####################################################################################################
sub GenerateCSignalArrays
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  ############################
  # Signal info array
  my $signalInfo_s  = $cfg_ph->{ARRDEF_DOSVLV_SIGNAL_INFO_ARRAY}."\n{\n";
  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $dev_s                   = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEV"};
    my $ch_s                    = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"CH"};
    my $seq_s                   = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"SEQ"};
    my $devch_s                 = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCH"};
    my $sigName_s               = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};
    my $xDramSize_s             = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DRAMSIZE"};
    my $xDramBufIdx_s           = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DRAMBUFIDX"};
    my $idxSpiMethSetPara_s     = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_SETSIGNALPARA}{M_ID},$cfg_ph->{CFG_SRV_SPIMETH_PFX},$sigIdx_s);
    my $idxSpiMethGetPara_s     = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_GETSIGNALPARA}{M_ID},$cfg_ph->{CFG_SRV_SPIMETH_PFX},$sigIdx_s);
    my $idxSpiMethGetStReg_s    = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_GETSTATUSREG}{M_ID} ,$cfg_ph->{CFG_SRV_SPIMETH_PFX},$sigIdx_s);
    my $idxSpiMethSetDSet_s     = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_SETSIGNALDSET}{M_ID},$cfg_ph->{CFG_SRV_SPIMETH_PFX},$sigIdx_s);
    my $idxSpiMethGetDSet_s     = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_GETSIGNALDSET}{M_ID},$cfg_ph->{CFG_SRV_SPIMETH_PFX},$sigIdx_s);
    my $idxSpiMethInit_s        = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_DRAMINIT}{M_ID}     ,$cfg_ph->{CFG_SRV_SPIMETH_PFX},$sigIdx_s);
    my $adrCbkSpiMethSetPara_s  = sprintf("&%sSig%d",$cfg_ph->{SPI_METHODS}{M_SETSIGNALPARA}{M_CBK},$sigIdx_s);
    my $adrCbkSpiMethGetPara_s  = sprintf("&%sSig%d",$cfg_ph->{SPI_METHODS}{M_GETSIGNALPARA}{M_CBK},$sigIdx_s);
    my $adrCbkSpiMethGetStReg_s = sprintf("&%sSig%d",$cfg_ph->{SPI_METHODS}{M_GETSTATUSREG}{M_CBK} ,$sigIdx_s);
    my $adrCbkSpiMethSetDSet_s  = sprintf("&%sSig%d",$cfg_ph->{SPI_METHODS}{M_SETSIGNALDSET}{M_CBK},$sigIdx_s);
    my $adrCbkSpiMethGetDSet_s  = sprintf("&%sSig%d",$cfg_ph->{SPI_METHODS}{M_GETSIGNALDSET}{M_CBK},$sigIdx_s);
    my $xAdrStatusReg_s         = sprintf($cfg_ph->{CFG_SRV_REGISTER_PFX}."STATUS_REG_SEQ%d_CH%d",$seq_s, $ch_s);
    my $xAdrCtrlReg_s           = sprintf($cfg_ph->{CFG_SRV_REGISTER_PFX}."CTRL_REG_SEQ%d_CH%d",$seq_s, $ch_s);
    my $srvSuffix_s             = $out_ph->{AAA_CFGSET_SUFFIX};
    $srvSuffix_s                =~ s/_ConfigSet//i;
    my $xDRamBaseAddr_s         = sprintf ($cfg_ph->{CFG_SRV_DRAMBASE_FRM},$sigName_s,$devch_s,$srvSuffix_s);
    my $constEmpty  = 1;
    my $varEmpty    = 1;
    my $varGrpEmpty = 1;
    foreach my $name_s (sort keys %{$cfg_ph->{LOC_PARA_OUT_INTF}})
    {
      if ($cfg_ph->{LOC_PARA_OUT_INTF}{$name_s}[$sigIdx_s]{TYPE} =~ /CONST_INTF/) {$constEmpty  = 0};
      if ($cfg_ph->{LOC_PARA_OUT_INTF}{$name_s}[$sigIdx_s]{TYPE} =~ /VAR_INTF/)   {$varEmpty    = 0};
      if ($cfg_ph->{LOC_PARA_OUT_INTF}{$name_s}[$sigIdx_s]{TYPE} =~ /VARGRP_INTF/){$varGrpEmpty = 0};
    }

    # Generate signal dram init array name
    my $xDramInitContent_s = $cfg_ph->{ARRDEF_DOSVLV_DRAM_INIT_CONTENT_ARRAY};
    $xDramInitContent_s =~ s/.+($cfg_ph->{COMP_CC}\S+).+/$1/s; # extract the word rba_IoExtFscDosVlv..._cau16
    $xDramInitContent_s = sprintf($xDramInitContent_s,$sigIdx_s);

    # Generate signal parameter info array name
    my $xParaInfo_s = $cfg_ph->{ARRDEF_DOSVLV_XPARAINFO_ARRAY};
    $xParaInfo_s =~ s/.+($cfg_ph->{COMP_CC}\S+).+/$1/s; # extract the word rba_IoExtFscDosVlv..._cau16
    $xParaInfo_s = sprintf($xParaInfo_s,$sigIdx_s,$sigIdx_s);

    # Generate signal const array name (optional)
    my $xParaConst_s = $cfg_ph->{ARRDEF_DOSVLV_XPARACONST_ARRAY};
    $xParaConst_s =~ s/.+($cfg_ph->{COMP_CC}\S+).+/$1/s; # extract the word rba_IoExtFscDosVlv..._cau16
    $xParaConst_s = sprintf($xParaConst_s,$sigIdx_s,$sigIdx_s);
    $xParaConst_s = $cfg_ph->{CFG_NULL_PTR} if $constEmpty;

    # Generate signal var address array name (optional)
    my $xParaVarAddr_s = $cfg_ph->{ARRDEF_DOSVLV_XPARAVARADDR_ARRAY};
    $xParaVarAddr_s =~ s/.+($cfg_ph->{COMP_CC}\S+).+/$1/s; # extract the word rba_IoExtFscDosVlv..._cau16
    $xParaVarAddr_s = sprintf($xParaVarAddr_s,$sigIdx_s,$sigIdx_s);
    $xParaVarAddr_s = $cfg_ph->{CFG_NULL_PTR} if $varEmpty;

    # Generate signal var group address array name (optional)
    my $xParaVarGrpAddr_s = $cfg_ph->{ARRDEF_DOSVLV_XPARAVARGRPADDR_ARRAY};
    $xParaVarGrpAddr_s =~ s/.+($cfg_ph->{COMP_CC}\S+).+/$1/s; # extract the word rba_IoExtFscDosVlv..._cau16
    $xParaVarGrpAddr_s = sprintf($xParaVarGrpAddr_s,$sigIdx_s,$sigIdx_s);
    $xParaVarGrpAddr_s = $cfg_ph->{CFG_NULL_PTR} if $varGrpEmpty;

    $signalInfo_s .= ",\n" if ( $sigIdx_s != 0 );
    $signalInfo_s .= "    {\n".
        "       ".sprintf("%-50s /* rba_IoExtFscSrv_MethodId_ten            idxSpiMethSetDSet_en;        */\n", $idxSpiMethSetDSet_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscSrv_MethodId_ten            idxSpiMethGetDSet_en;        */\n", $idxSpiMethGetDSet_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscSrv_MethodId_ten            idxSpiMethSetPara_en;        */\n", $idxSpiMethSetPara_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscSrv_MethodId_ten            idxSpiMethGetPara_en;        */\n", $idxSpiMethGetPara_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscSrv_MethodId_ten            idxSpiMethInit_en;           */\n", $idxSpiMethInit_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscSrv_MethodId_ten            idxSpiMethGetStReg_en;       */\n", $idxSpiMethGetStReg_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethSetDSet_tpfct;  */\n", $adrCbkSpiMethSetDSet_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethGetDSet_tpfct;  */\n", $adrCbkSpiMethGetDSet_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethSetPara_tpfct;  */\n", $adrCbkSpiMethSetPara_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethGetPara_tpfct;  */\n", $adrCbkSpiMethGetPara_s.",").
        "       ".sprintf("%-50s /* rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethGetStReg_tpfct; */\n", $adrCbkSpiMethGetStReg_s.",").
        "       ".sprintf("%-50s /* const uint16 *                          xDramInitContent_pcau16;     */\n", $xDramInitContent_s.",").
        "       ".sprintf("%-50s /* const rba_IoExtFscDosVlv_ParaInfo_tst * xParaInfo_pcast;             */\n", $xParaInfo_s.",").
        "       ".sprintf("%-50s /* const sint32 *                          xParaConst_pcas32;           */\n", $xParaConst_s.",").
        "       ".sprintf("%-50s /* const uint8 *                           xParaVarAddr_pcau8;          */\n", $xParaVarAddr_s.",").
        "       ".sprintf("%-50s /* const uint8 *                           xParaVarGrpAddr_pcau8;       */\n", $xParaVarGrpAddr_s.",").
        "       ".sprintf("%-50s /* uint16                                  xAdrStatusReg_u16;           */\n", $xAdrStatusReg_s.",").
        "       ".sprintf("%-50s /* uint16                                  xDRamBaseAddr_u16;           */\n", $xDRamBaseAddr_s.",").
        "       ".sprintf("%-50s /* uint16                                  xDramSize_u16;               */\n", $xDramSize_s.",").
        "       ".sprintf("%-50s /* uint16                                  idxDRamInitBufStart_u16;     */\n", $xDramBufIdx_s.",").
        "       ".sprintf("%-50s /* uint8                                   idxDev_u8;                   */\n", $dev_s.",").
        "       ".sprintf("%-50s /* uint8                                   idxCh_u8;                    */\n", $ch_s.",").
        "       ".sprintf("%-50s /* uint8                                   idxSeq_u8;                   */\n", $seq_s).
        "    }";
  }
  $signalInfo_s .= "\n};\n";
  $out_ph->{C_ARRAYS}{DOSVLV_SIGNAL_INFO_ARRAY} = $signalInfo_s;
}

####################################################################################################
#
# GenerateCInterfaces
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates c-code content in $out_ph, which implements the external c interfaces
#
####################################################################################################
sub GenerateCInterfaces
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  # Build first macro interface level
  $out_ph->{C_DEFINES}{DOSVLV_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_SetVar(signal_e, XVALUE_S32)"}      = $cfg_ph->{COMP_UC}."_SETVAR_##signal_e(XVALUE_S32)";
  $out_ph->{C_DEFINES}{DOSVLV_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_GetVar(signal_e, XDEST_PS32)"}      = $cfg_ph->{COMP_UC}."_GETVAR_##signal_e(XDEST_PS32)";
  $out_ph->{C_DEFINES}{DOSVLV_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_InitVar(signal_e, XVALUE_S32)"}     = $cfg_ph->{COMP_UC}."_INITVAR_##signal_e(XVALUE_S32)";
  $out_ph->{C_DEFINES}{DOSVLV_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_GetConfig(para_e, XDEST_PS32)"}     = $cfg_ph->{COMP_UC}."_GETCONFIG_##para_e(XDEST_PS32)";
  $out_ph->{C_DEFINES}{DOSVLV_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_SetDSet(signal_e, XVALUE_S32)"}     = $cfg_ph->{COMP_UC}."_SETDSET_##signal_e(XVALUE_S32)";
  $out_ph->{C_DEFINES}{DOSVLV_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_GetDSet(signal_e, XDEST_PS32)"}     = $cfg_ph->{COMP_UC}."_GETDSET_##signal_e(XDEST_PS32)";
  $out_ph->{C_DEFINES}{DOSVLV_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_InitDSet(signal_e, XVALUE_S32)"}    = $cfg_ph->{COMP_UC}."_INITDSET_##signal_e(XVALUE_S32)";
  $out_ph->{C_DEFINES}{DOSVLV_SIGNAL_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_GetDiag(signal_e, XDEST_PU32)"} = $cfg_ph->{COMP_UC}."_GETDIAG_##signal_e(XDEST_PU32)";


  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    # Build parameter callback includes
    my $includes_ph = $out_ph->{C_INCLUDES}{DOSVLV_INCLUDES} //= {}; # only if not defined..
    foreach my $name_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      my $cbHeader_s;
      $cbHeader_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{SIGVAL}[$sigIdx_s]{CBHEADER} if ($cfg_ph->{LOC_PARA_IN}{$name_s}{SIGVAL});

      if (defined $cbHeader_s && $cbHeader_s ne "")
      {
        if (!defined $includes_ph->{$cbHeader_s}) {$includes_ph->{$cbHeader_s} = "$name_s"}
        else {$includes_ph->{$cbHeader_s} .= ",$name_s"};
      }
    }

    # Build parameter function calls
    foreach my $fType_s ("Set","Get","Init")
    {
      foreach my $name_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
      {
        # Skip _EOC, for interface names we only use the original parameters
        next if ($name_s =~ s/_EOC//);

        # Get reference to parameter description hash
        my $paraIn_ph      = $cfg_ph->{LOC_PARA_IN}{$name_s};
        my $interface_s    = $paraIn_ph->{INTERFACE};
        my $group_s        = $paraIn_ph->{GRP};
        my $intfParaName_s = uc($name_s);
        my $paraIdx_s      = "";
        my $funcName_s     = "";
        my $fTypeSfx_s     = "";
        my $macroParType_s = "";

        if ( defined ($interface_s) && $interface_s ne 'if_none' && $interface_s ne 'if_int' )
        {
          if ( $interface_s eq 'if_dset' )
          {
            $funcName_s = "Dataset";
            $intfParaName_s = "DSET";
            $paraIdx_s = "(uint8)".$cfg_ph->{COMP_UC}."_PARA_IDX_DSET,";
            $macroParType_s = "ST";
            $fTypeSfx_s = uc ($interface_s);
            $fTypeSfx_s =~ s/^IF_//;
          }
          elsif ( $interface_s eq 'if_config' || $interface_s eq 'if_var' )
          {
            $funcName_s = "Parameter";
            $macroParType_s = "S32";
            if (defined $cfg_ph->{LOC_PARA_IN}{$name_s}{TARGET})
            {
              # If there is a _EOC value for this parameter, use it, it will be
              #    corrected by static c code to original value and back
              if (defined $cfg_ph->{LOC_PARA_IN}{$name_s."_EOC"})
              {
                $paraIdx_s = "(uint8)".$cfg_ph->{COMP_UC}."_PARA_IDX_".uc($name_s)."_EOC,";
              }
              else
              {
                $paraIdx_s = "(uint8)".$cfg_ph->{COMP_UC}."_PARA_IDX_".uc($name_s).",";
              }
            }
            else
            {
              # if there is no locator target, we have no value to set/get or init
              # -> return E_NOT_OK (we force this by passing IDX_INVALID)
              $paraIdx_s = "(uint8)".$cfg_ph->{COMP_UC}."_PARA_IDX_INVALID,";
            }
            $fTypeSfx_s = uc ($interface_s);
            $fTypeSfx_s =~ s/^IF_//;
          }
          else
          {
            rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in GenerateCInterfaces()\n".
                               "# Interface type: $interface_s not supported\n" );
          }
          if( not ($interface_s eq 'if_config' && $fType_s ne "Get") ) # Exclude SetConfig InitConfig
          {
            my $defines_ph = $out_ph->{C_DEFINES}{DOSVLV_PARA_INTERFACE_DEFINES};
            my $macroPar_s = "XVALUE_".$macroParType_s;
            $macroPar_s = "XDEST_P".$macroParType_s if ($fType_s eq "Get");
            $defines_ph->{$cfg_ph->{COMP_UC}."_".uc($fType_s).$fTypeSfx_s."_".$cfg_ph->{SIGNAL_PFX}."_".$sigIdx_s."_".$intfParaName_s."($macroPar_s)"} =
                $cfg_ph->{COMP_CC}."_".$fType_s.$funcName_s."($sigIdx_s, $paraIdx_s $macroPar_s)";
          }
        }
      }
    }

    # Build GetDiag function calls
    $out_ph->{C_DEFINES}{DOSVLV_SIGNAL_INTERFACE_DEFINES}{$cfg_ph->{COMP_UC}."_GETDIAG_".$cfg_ph->{SIGNAL_PFX}."_".$sigIdx_s."_DIAG(XDEST_PU32)"}
      = $cfg_ph->{COMP_CC}."_GetSigDiag($sigIdx_s, XDEST_PU32) /* signal specific diagnostic information  */";

  } # foreach my $sigIdx_s

  # Build GetCErr function calls
  for (my $idxDev_s = 0; $idxDev_s < $cfg_ph->{NUM_DEVS}; $idxDev_s++)
  {
      $out_ph->{C_DEFINES}{DOSVLV_SIGNAL_INTERFACE_DEFINES}{$cfg_ph->{COMP_UC}."_GETDIAG_".$cfg_ph->{SIGNAL_PFX}."_".$idxDev_s."_CERR(XDEST_PU32)"}
        = $cfg_ph->{COMP_CC}."_GetCErr($idxDev_s, XDEST_PU32) /* chip specific common error, e.g SPI transmission error */";
  }

  # Generate signal specific callback wrapper for SPI methods; for internal use in interface functions
  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $defH_s;
    my $defC_s;

    foreach my $key_s (sort(keys(%{$cfg_ph->{SPI_METHODS}})))
    {
      my $cbk_s = $cfg_ph->{SPI_METHODS}{$key_s}{M_CBK};
      if (defined $cbk_s)
      {
        $defH_s .= "extern void ". $cbk_s. "Sig".$sigIdx_s." (void);\n";
        $defC_s .= "void ". $cbk_s. "Sig".$sigIdx_s." (void) {".$cbk_s."(".$sigIdx_s.");}\n";
      }
    }

    # For C_DEFINITIONS, the PBS merger takes the superset, if KEY and VALUE is equal
    # Use this feature to build a superset of signal callbacks over all PBS config sets
    $out_ph->{C_DEFINITIONS}{"DOSVLV_SIGNAL_CALLBACK_DEFINITION_H"."_".$sigIdx_s} = $defH_s;
    $out_ph->{C_DEFINITIONS}{"DOSVLV_SIGNAL_CALLBACK_DEFINITION_C"."_".$sigIdx_s} = $defC_s;
  }
}

####################################################################################################
#
# GenerateCParameterInfo
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates c-code content in $out_ph, with arrays containing parameter info
#   (one set for each config set, since parameter attributes linke update type might be different!)
#
####################################################################################################
sub GenerateCParameterInfo
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  ###############################################################################################
  # Sort keys for parameters and callbacks
  # Move "INVALID" and "NULL_PTR" to index '0' for fail safe implementation
  my @intfKeys_a = sort keys %{$cfg_ph->{LOC_PARA_OUT_INTF}};
  my @cbkKeys_a  = sort keys %{$cfg_ph->{LOC_PARA_OUT_CBK}};
  for my $i (0..@intfKeys_a-1) {if ($intfKeys_a[$i] eq "INVALID")              {splice (@intfKeys_a,$i,1); last;}};
  for my $i (0..@cbkKeys_a-1)  {if ($cbkKeys_a[$i] eq $cfg_ph->{CFG_NULL_PTR}) {splice (@cbkKeys_a,$i,1);  last;}};
  my $paraList_pa    = [ ("INVALID"              , @intfKeys_a) ];
  my $paraListCbk_pa = [ ($cfg_ph->{CFG_NULL_PTR}, @cbkKeys_a) ];

  ###############################################################################################
  # Distribute parameters with interface to different C-arrays
  my $paraListConst_pa;
  my $paraListVar_pa;
  my $paraListVarGrp_pa;
  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    $paraListConst_pa->[$sigIdx_s] = [];
    $paraListVar_pa->[$sigIdx_s] = [];
    $paraListVarGrp_pa->[$sigIdx_s] = [];
    foreach my $name_s (@{$paraList_pa})
    {
      push (@{$paraListConst_pa->[$sigIdx_s]}, $name_s)  if $cfg_ph->{LOC_PARA_OUT_INTF}{$name_s}[$sigIdx_s]{TYPE} =~ /CONST_INTF/;
      push (@{$paraListVar_pa->[$sigIdx_s]}, $name_s)    if $cfg_ph->{LOC_PARA_OUT_INTF}{$name_s}[$sigIdx_s]{TYPE} =~ /VAR_INTF/;
      push (@{$paraListVarGrp_pa->[$sigIdx_s]}, $name_s) if $cfg_ph->{LOC_PARA_OUT_INTF}{$name_s}[$sigIdx_s]{TYPE} =~ /VARGRP_INTF/;
    }
  }

  ########################################################
  # Generate index defines
  foreach my $i (0..@{$paraList_pa}-1)
  {
    $out_ph->{C_DEFINES}{DOSVLV_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_PARA_IDX_".uc($paraList_pa->[$i])} = $i;
  }

  ########################################################
  # Generate array sizes
  $out_ph->{C_DEFINES}{DOSVLV_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA"}     = @{$paraList_pa};    # same size for all signals
  $out_ph->{C_DEFINES}{DOSVLV_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA_CBK"} = @{$paraListCbk_pa}; # same size for all signals
  my $varAllSig_s = 0;
  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    $out_ph->{C_DEFINES}{DOSVLV_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA_VAR_".$sigIdx_s}    = @{$paraListVar_pa->[$sigIdx_s]};
    $out_ph->{C_DEFINES}{DOSVLV_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA_VARGRP_".$sigIdx_s} = @{$paraListVarGrp_pa->[$sigIdx_s]};
    $out_ph->{C_DEFINES}{DOSVLV_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA_CONST_".$sigIdx_s}  = @{$paraListConst_pa->[$sigIdx_s]};
    $varAllSig_s += @{$paraListVar_pa->[$sigIdx_s]};
  }

  # We use this define to switch off / on the variable parameter code (necessary to improve c-code code coverage measurement)
  $out_ph->{C_DEFINES}{DOSVLV_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA_VAR_ALLSIG"} = $varAllSig_s;

  ############################################
  # Generate signal specific arrays
  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    ############################################
    # Generate ParaInfo array
    # Add signal number to array definition
    my $xParaInfo_s = sprintf ($cfg_ph->{ARRDEF_DOSVLV_XPARAINFO_ARRAY}."\n{\n", $sigIdx_s);

    # Loop over all parameters with an interface
    foreach my $name_s (@{$paraList_pa})
    {
      my $type_s = $cfg_ph->{LOC_PARA_OUT_INTF}{$name_s}[$sigIdx_s]{TYPE};
      my $cbk_s = $cfg_ph->{LOC_PARA_OUT_INTF}{$name_s}[$sigIdx_s]{CBFUNC};
      my $typeOut_s = $cfg_ph->{COMP_UC}."_PARA_TYPE_".uc($type_s);
      my $unitOut_s =  $cfg_ph->{COMP_UC}."_UNIT_NONE";
      my $valueIdxOut_s = 0;
      my $cbkIdxOut_s = -1;

      # Generate C-Unit, only NS is used.. its no need to put it to LOC_PARA_IN table (maybe later..)
      if (defined($cfg_ph->{LOC_PARA_IN}{$name_s}{UNIT})
               && $cfg_ph->{LOC_PARA_IN}{$name_s}{UNIT} eq "ns") { $unitOut_s = $cfg_ph->{COMP_UC}."_UNIT_NS" }

      # Generate Type index for Const (-> ConstArray)
      foreach my $constIdx_s (0..@{$paraListConst_pa->[$sigIdx_s]}-1)
      {
        if ($paraListConst_pa->[$sigIdx_s][$constIdx_s] eq $name_s) {$valueIdxOut_s = $constIdx_s; last;}
      }
      # Generate Type index for VarGrp (-> VarGrpAddr)
      foreach my $varGrpIdx_s (0..@{$paraListVarGrp_pa->[$sigIdx_s]}-1)
      {
        if ($paraListVarGrp_pa->[$sigIdx_s][$varGrpIdx_s] eq $name_s) {$valueIdxOut_s = $varGrpIdx_s; last;}
      }
      # Generate Type index for Var (-> VarAddr + VarRuntimeOffs)
      foreach my $varIdx_s (0..@{$paraListVar_pa->[$sigIdx_s]}-1)
      {
        if ($paraListVar_pa->[$sigIdx_s][$varIdx_s] eq $name_s) {$valueIdxOut_s = $varIdx_s; last;}
      }
      # Generate Callback index
      {
        # $paraListCbk_pa gives order/index of callback functions
        for my $cbkIdx_s (0..@{$paraListCbk_pa}-1)
        {
          if ($cbk_s eq $paraListCbk_pa->[$cbkIdx_s])
          {
            # Callback found the first time?
            if (-1 == $cbkIdxOut_s) {$cbkIdxOut_s = $cbkIdx_s; last;}
            # Callback found again -> error
            else
            {
              rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in GenerateCParameterInfo()\n".
                                 "# $name_s has more than one callback function!\n" );
            }
          }
        }
      }
      if (-1 == $cbkIdxOut_s)
      {
        rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in GenerateCParameterInfo()\n".
                                         "# $name_s should have at least NULL_PTR as callback ptr!\n" );
      }
      # Generate Runtime Offset
      my $xRTOffsOut_s = 0;
      my $ofsName_s = $name_s;
      # If this is a end of count value, search for the offset, else we stay at 0 since there is no correction
      if ($ofsName_s =~ s/_EOC$/_OFS/ && defined $cfg_ph->{LOC_PARA_IN}{$ofsName_s})
      {
        $xRTOffsOut_s = $cfg_ph->{LOC_PARA_IN}{$ofsName_s}{SETVAL};
      }

      # Generate initialisation for array member rba_IoExtFscDosVlv_ParaInfo_tst
      $xParaInfo_s .= "    {\n";
      $xParaInfo_s.= sprintf ( "        %-50s /* %-10s %25s */\n", $typeOut_s.","     , "xType_en", $name_s);
      $xParaInfo_s.= sprintf ( "        %-50s /* %-10s %25s */\n", $unitOut_s.","     , "xUnit_en", "");
      $xParaInfo_s.= sprintf ( "        %-50s /* %-25s %10s */\n", $xRTOffsOut_s.","  , "xRTOffset_s16", "");
      $xParaInfo_s.= sprintf ( "        %-50s /* %-25s %10s */\n", $valueIdxOut_s."," , "xValueIdx_u8", "");
      $xParaInfo_s.= sprintf ( "        %-50s /* %-25s %10s */\n", $cbkIdxOut_s       , "xCallbackIdx_u8", "");
      $xParaInfo_s .= "    }";
      $xParaInfo_s .= "," if( $name_s ne @{$paraList_pa}[-1] );
      $xParaInfo_s .= "\n";
    } # foreach my $name_s
    $xParaInfo_s .= "};\n";
    $out_ph->{C_ARRAYS}{"DOSVLV_XPARAINFO_ARRAY_".$sigIdx_s} = $xParaInfo_s;

    #############################################
    # Generate ParaConst array
    # Add signal number to array definition
    if (@{$paraListConst_pa->[$sigIdx_s]} > 0)
    {
      my $xParaConst_s = sprintf ($cfg_ph->{ARRDEF_DOSVLV_XPARACONST_ARRAY}."\n{\n",$sigIdx_s,$sigIdx_s);
      foreach my $name_s (@{$paraListConst_pa->[$sigIdx_s]})
      {
        my $value_s = $cfg_ph->{LOC_PARA_OUT_CDEFINE}[$sigIdx_s]{$name_s}{CODEVALUE};
        # Cosmetics / MISRA
        my $comma_s = " ";
        $comma_s = "," if( $name_s ne $paraListConst_pa->[$sigIdx_s][-1] );
        $xParaConst_s .= sprintf("    %-8s /* %-20s */\n",$value_s.$comma_s,$name_s);
      }
      $xParaConst_s .= "};\n";
      $out_ph->{C_ARRAYS}{"DOSVLV_XPARACONST_ARRAY_".$sigIdx_s} = $xParaConst_s;
    }

    ########################################################
    # Generate ParaVarAddr arrays
    # Add signal number to array definition
    if (@{$paraListVar_pa->[$sigIdx_s]} > 0)
    {
      my $xParaVarMap_s = sprintf ($cfg_ph->{ARRDEF_DOSVLV_XPARAVARADDR_ARRAY}."\n{\n",$sigIdx_s,$sigIdx_s);
      foreach my $name_s (@{$paraListVar_pa->[$sigIdx_s]})
      {
        # Simple parameter location
        my $location_s = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$name_s}{DRAMADDR};

        # Cosmetics / MISRA
        my $comma_s = " ";
        $comma_s = "," if( $name_s ne $paraListVar_pa->[$sigIdx_s][-1] );
        $xParaVarMap_s .= sprintf("    %-5s /* %-20s */\n",$location_s.$comma_s,$name_s);
      }
      $xParaVarMap_s .= "};\n";
      $out_ph->{C_ARRAYS}{"DOSVLV_XPARAVARADDR_ARRAY_".$sigIdx_s} = $xParaVarMap_s;
    }

    ########################################################
    # Generate ParaVarGrpAddr arrays
    if (@{$paraListVarGrp_pa->[$sigIdx_s]} > 0)
    {
      my $xParaVarGrpMap_s = sprintf ($cfg_ph->{ARRDEF_DOSVLV_XPARAVARGRPADDR_ARRAY}."\n{\n",$sigIdx_s, $sigIdx_s);
      foreach my $name_s (@{$paraListVarGrp_pa->[$sigIdx_s]})
      {
        my $location_s;

        # Group location -> search for first group member
        foreach my $searchName_s (keys %{$cfg_ph->{LOC_PARA_IN}})
        {
          my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$searchName_s};
          my $paraOut_ph = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$searchName_s};
          if ( defined $paraIn_ph->{GRP}
            && $paraIn_ph->{GRP} eq $name_s # ..which is a group in this case
            && $paraOut_ph->{GRPIDX} == 0)
          {
            $location_s = $paraOut_ph->{DRAMADDR};
          }
        }
        # Cosmetics / MISRA
        my $comma_s = " ";
        $comma_s = "," if( $name_s ne $paraListVarGrp_pa->[$sigIdx_s][-1] );
        $xParaVarGrpMap_s .= sprintf("    %-5s /* %-20s */\n",$location_s.$comma_s,$name_s);
      }
      $xParaVarGrpMap_s .= "};\n";
      $out_ph->{C_ARRAYS}{"DOSVLV_XPARAVARGRPADDR_ARRAY_".$sigIdx_s} = $xParaVarGrpMap_s;
    }
  } # foreach my $sigIdx_s

  ##################################################################################
  # Generate ParaCbk array (one for all signals, there is at least NULL_PTR)
  my $xParaCbk_s = $cfg_ph->{ARRDEF_DOSVLV_XPARACBK_ARRAY}."\n{\n";
  foreach my $name_s (@{$paraListCbk_pa})
  {
    # Cosmetics / MISRA
    my $comma_s = " ";
    $comma_s = "," if( $name_s ne $paraListCbk_pa->[-1] );
    # Add & operator for callback functions
    my $deref_s = " ";
    $deref_s = "&" if ($name_s ne $cfg_ph->{CFG_NULL_PTR});
    $xParaCbk_s .= sprintf("    %-50s\n",$deref_s.$name_s.$comma_s);
  }
  $xParaCbk_s .= "};\n";
  $out_ph->{C_ARRAYS}{"DOSVLV_XPARACBK_ARRAY"} = $xParaCbk_s;
}

####################################################################################################
#
# GenerateCDRamStructs
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates c-code content in $out_ph, with arrays containing access information
#   for eMGS dram paramaters
#
####################################################################################################
sub GenerateCDRamStructs
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  #####
  # We use the locator output, so that we have exact the same order
  foreach my $structType_s ('P', 'H') # Phys-struct, Hex-struct
  {
    # Use same order as locator
    foreach my $group_s (sort keys %{$cfg_ph->{LOC_GRP_ORDER}})
    {
      my $structStr_s = "typedef struct {\n";
      my $structName_s;

      # These are necessary to check, if we generated all struct members
      my $maxPara_s = @{$cfg_ph->{LOC_GRP_ORDER}{$group_s}};
      my $numPara_s = 0;

      # Avoid double entries for DRAMSPLT
      my $uniq_ph = {};

      # Loop over all parameters from this group as located in DRAM
      foreach my $para_s (@{$cfg_ph->{LOC_GRP_ORDER}{$group_s}})
      {
        # To do list for generator
        my @paraQueue_a;

        # Get reference to parameter description hash
        my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$para_s};
        $structName_s = $paraIn_ph->{'CSTRUCT'.$structType_s};

        # If these two are defined, we have to generate srtuct members for two 8 bit values
        my $paraHi_s    = $paraIn_ph->{DRAMHI};
        my $paraLo_s    = $paraIn_ph->{DRAMLO};
        my $paraSplit_s = $paraIn_ph->{DRAMSPLT};

        #next if not defined $structName_s;

        # One 16 bit value config -> two 16 bit values microcode
        if ( $structType_s eq "P" && defined $paraSplit_s )
        {
          $structName_s = $cfg_ph->{LOC_PARA_IN}{$paraSplit_s}{'CSTRUCT'.$structType_s};
          # Push only if not already present
          if (! defined $uniq_ph->{$paraSplit_s})
          {
            push (@paraQueue_a, $paraSplit_s);
            $uniq_ph->{$paraSplit_s} = '';
          }
          else
          {
            # Since we now have one struct member less than expected:
            $maxPara_s--;
          }
        }
        # Two 16 bit values config -> one 16 bit value microcode
        elsif ( defined $paraHi_s && defined $paraLo_s )
        {
          my $cNameHi_s = $cfg_ph->{LOC_PARA_IN}{$paraHi_s}{'CNAME'.$structType_s};
          my $cNameLo_s = $cfg_ph->{LOC_PARA_IN}{$paraLo_s}{'CNAME'.$structType_s};
          # If both have to be located to the struct -> do it
          if (defined $cNameHi_s && defined $cNameLo_s)
          {
            if ( $cNameHi_s ne $cNameLo_s )
            {
              # there is a separate struct member fo HI and LO dram values, generate both
              push (@paraQueue_a, $paraLo_s);
              push (@paraQueue_a, $paraHi_s);
              # Since we now have one additional struct member:
              $maxPara_s++;
            }
            else
            {
              # names equal.. this is the case for two 8 bit values combined in 16 bit
              # we only have one struct member here (usually 16 bit)
              push (@paraQueue_a, $paraLo_s);
            }
          }
        }
        # One 16 bit value config -> one 16 bit value microcode
        else
        {
          push (@paraQueue_a, $para_s);
        }

        # Now we now what parameters to process, @paraQueue_a might also be empty ;)
        foreach my $paraProc_s (@paraQueue_a)
        {
          # Use CTYPEH, CTYPEP, CNAMEH, CNAMEP depending on $structType_s
          my $para_ph   = $cfg_ph->{LOC_PARA_IN}{$paraProc_s};
          my $type_s    = $para_ph->{'CTYPE'.$structType_s};
          my $name_s    = $para_ph->{'CNAME'.$structType_s};
          my $comment_s = $para_ph->{'COMMENT'};

          if ( defined $type_s && defined $name_s && defined $comment_s )
          {
            $structStr_s .= sprintf("    %-6s %-20s /* %-80s */\n",$para_ph->{'CTYPE'.$structType_s}
                                                                  ,$para_ph->{'CNAME'.$structType_s}.";"
                                                                  ,$para_ph->{'COMMENT'});
            $numPara_s++;
          }
        }
      }
      # If at least one struct member available -> check that all members are available
      if ($numPara_s != 0 && $maxPara_s != $numPara_s)
      {
        rba_IoExtFscDosVlv_EcucProc::Exit("# DRAM group $group_s: we should generate a struct to access\n".
                           "#                      this DRAM group, but not all parameters\n".
                           "#                      of LOC_PARA_IN have a CSTRUCTH/CSTRUCTH\n" );
      }
      if ($numPara_s > 0)
      {
        $structStr_s .= "} ".$cfg_ph->{COMP_CC}."_".$structName_s.";\n";
        $out_ph->{C_DEFINITIONS}{DOSVLV_DRAM_STRUCTS_DEFINITION} .= $structStr_s . "\n";
      }
    }
  }
}

####################################################################################################
#
# GenerateCDRamInitArrays
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates c-code content in $out_ph, with arrays containing init values for each signal dram
#
####################################################################################################
sub GenerateCDRamInitArrays
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  my $totalSize_s = 0;

  # Generate FLASH content for dram init per signal (will be modified during runtime + copied to RAM buffer)
  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $devch_s         = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCH"};
    my $devchseq_s      = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"};
    my $sigName_s       = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};
    my $dramSize_s      = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DRAMSIZE"};

    # Create array declaration:
    my $dramcontentinit_s = sprintf ($cfg_ph->{ARRDEF_DOSVLV_DRAM_INIT_CONTENT_ARRAY}."\n{\n", $sigIdx_s, $dramSize_s);

    # Create array content:
    foreach my $key_s
    ( sort { $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$a}{DRAMADDR} <=> $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$b}{DRAMADDR} }
      keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]} )
    {
      # Get attributes for this paramater
      my $location_s   = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$key_s}{DRAMADDR};
      my $value_s      = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$key_s}{CODEVALUE};
      my $comment_s    = $cfg_ph->{LOC_PARA_IN}{$key_s}{COMMENT};

      # Only add a colon, if this is not the last line
      my $colon_s = " "; $colon_s = "," if ( $location_s < ($dramSize_s - 1) );

      # Generate array value
      $dramcontentinit_s .= sprintf("    0x%04x%s    /* %d:0x%02x : %-25s %-70s */\n", $value_s, $colon_s, $sigIdx_s, $location_s, $key_s, $comment_s );
    }

    # Generate maximum buffer size for RAM buffer over all signals
    $totalSize_s += $dramSize_s;

    # End array and continue with next array = next signal
    $dramcontentinit_s .= "};\n";
    $out_ph->{C_ARRAYS}{"DOSVLV_DRAM_INIT_CONTENT_ARRAY"."_".$sigIdx_s } = $dramcontentinit_s;
  }

  # Generate maximum buffer size define for dram init RAM buffer
  $out_ph->{C_DEFINES}{DOSVLV_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_DRAMINITWORDS"} = $totalSize_s;
}


####################################################################################################
#
# GenerateCCommonDefines
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates common defines for c-code in $out_ph
#
####################################################################################################
sub GenerateCCommonDefines
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  # All signals have the same INTVAL + we have at least one signal -> use [0]
  my $det_s = $cfg_ph->{LOC_PARA_IN}{DevErrorDetect}{SIGVAL}[0]{INTVAL};
  my $vin_s = $cfg_ph->{LOC_PARA_IN}{VersionInfoApi}{SIGVAL}[0]{INTVAL};

  # common defines required by autosar
  $out_ph->{C_DEFINES}{DOSVLV_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_CFG_MODULE_ACTIVE"} = "STD_ON";
  $out_ph->{C_DEFINES}{DOSVLV_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_CFG_DEV_ERROR_DETECT"} = $det_s;
  $out_ph->{C_DEFINES}{DOSVLV_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_CFG_VERSION_INFO_API"} = $vin_s;

  # generate signal info
  $out_ph->{C_DEFINES}{DOSVLV_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_SIGNAL_0"} = 0;
  $out_ph->{C_DEFINES}{DOSVLV_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_SIGNALS"} = $cfg_ph->{NUM_SIGNALS};

  # generate chip count (= maximum device index of devices using this component)
  $out_ph->{C_DEFINES}{DOSVLV_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_DEVS"} = $cfg_ph->{NUM_DEVS};
}

####################################################################################################
#
# GeneratePushDataInterfaces
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates push data for IoSigFsc
#
####################################################################################################
sub GeneratePushDataInterfaces
{
  my $cfg_ph = $_[0];

  my $signals_ph = $cfg_ph->{PUSH_IOSIG}{Subcmp_KG}{$cfg_ph->{COMP_CC}}{Signal_KG} //= {}; # only if not defined..

  # Mapping internal representation to IoSig representation
  my $convPara_ph =
  {
    'Get'.'_'.'if_config'   => "GetConfig",
    'Get'.'_'.'if_dset'     => "GetDSet",
    'Get'.'_'.'if_var'      => "GetVar",
    'Set'.'_'.'if_dset'     => "SetDSet",
    'Set'.'_'.'if_var'      => "SetVar",
    'Init'.'_'.'if_dset'    => "InitDSet",
    'Init'.'_'.'if_var'     => "InitVar",
  };

  # Hash used to detect if push data for SignalType is unique
  my %sigTypUniq_h;

  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $devch_s         = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCH"};
    my $devchseq_s      = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"};
    my $sigName_s       = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};

    # Build signal specific push data for IoSigFsc
    foreach my $fType_s ("Set","Get","Init")
    {
      foreach my $name_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
      {
        # Skip _EOC, for interface names we only use the original parameters
        next if ($name_s =~ /_EOC/);

        # Get reference to parameter description hash
        my $paraIn_ph      = $cfg_ph->{LOC_PARA_IN}{$name_s};
        my $interface_s    = $paraIn_ph->{INTERFACE};
        my $group_s        = $paraIn_ph->{GRP};
        my $signalName_s   = uc($name_s);
        my $signalType_s   = undef;

        # only use parameters to generate interface push data ..
        # - which have an interface
        # - which are mapped in convPara_ph
        if (defined $interface_s)
        {
          $signalType_s = $convPara_ph->{$fType_s . "_" . $interface_s};
        }
        if (defined $signalType_s)
        {
          if ( $interface_s eq 'if_dset' )
          {
            $signalName_s = "DSET";
          }

          $signalName_s = $cfg_ph->{SIGNAL_PFX} . "_" . $sigIdx_s . "_" . $signalName_s;
          $signals_ph->{$signalName_s}{SignalType} //= []; # only if not defined..
          # make SignalType's unique (push only once per SignalType)
          if ( ! defined $sigTypUniq_h{$signalName_s}{$signalType_s} )
          {
            push (@{$signals_ph->{$signalName_s}{SignalType}}, $convPara_ph->{$fType_s . "_" . $interface_s});
            $sigTypUniq_h{$signalName_s}{$signalType_s} = 1;
          }
        }
      }
    }

    my $signalName_s = $cfg_ph->{SIGNAL_PFX} . "_" . $sigIdx_s . "_DIAG";
    $signals_ph->{$signalName_s}{SignalType} //= []; # only if not defined..
    push (@{$signals_ph->{$signalName_s}{SignalType}}, "GetDiag");
  }

  # Build GetCErr signals
  for (my $idxDev_s = 0; $idxDev_s < $cfg_ph->{NUM_DEVS}; $idxDev_s++)
  {
    my $signalName_s = $cfg_ph->{SIGNAL_PFX} . "_" .$idxDev_s . "_CERR";
    $signals_ph->{$signalName_s}{SignalType} //= []; # only if not defined..
    push (@{$signals_ph->{$signalName_s}{SignalType}}, "GetDiag");
  }
}

####################################################################################################
#
# GeneratePushDataDramBlock
#
# This routine generates all required push data with focus on dram block
# -> $cfg_ph->{PUSH_SRV}
#
####################################################################################################
sub GeneratePushDataDramBlock
{
  my $cfg_ph = $_[0];

  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $devch_s         = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCH"};
    my $devchseq_s      = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"};
    my $sigName_s       = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};

    # Create the DRAM block
    my $dramBlock_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{DramBlock_KG}{$sigName_s} //= {}; # only if not defined..

    foreach my $para_s (sort keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]})
    {
      my $offset_s    = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$para_s}{DRAMADDR};
      my $codeValue_s = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$para_s}{CODEVALUE};
      my $grpIdx_s    = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$para_s}{GRPIDX};
      my $grpName_s   = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$para_s}{GRPNAME};
      my $conv_s      = $cfg_ph->{LOC_PARA_IN}{$para_s}{CONV};
      my $class_s     = $cfg_ph->{LOC_PARA_IN}{$para_s}{CLASS};
      my $paraSig_ph  = undef;
      if (defined $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL})
      {
        $paraSig_ph = $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL}[$sigIdx_s];
      }

      # Build comment + history string
      my $desc_s = "";
      $desc_s .= $cfg_ph->{LOC_PARA_IN}{$para_s}{COMMENT} if defined $cfg_ph->{LOC_PARA_IN}{$para_s}{COMMENT};
      $desc_s .= " ". $paraSig_ph->{HISTORY} if defined $paraSig_ph->{HISTORY};

      if (not defined $offset_s)
      {
        rba_IoExtFscDosVlv_EcucProc::Exit("# GeneratePushData: for $para_s, DRAMADDR is missing, but must be pushed as rba_IoExtFscSrv_Dram__KEY! \n");
      }
      if (not defined $codeValue_s)
      {
        rba_IoExtFscDosVlv_EcucProc::Exit("# GeneratePushData: for $para_s, CODEVALUE is missing, but must be pushed as rba_IoExtFscSrv_DramRegVal! \n");
      }

      my %srvConv_h = (
        "conv_OneToOne"            => "one2one",
        "conv_mA2DAC/conv_mA2DAC"  => "mA2Dac8Val", # shunt[mOhm], gain[10^-3]
        "conv_mA2DAC"              => "mA2Dac8Val", # shunt[mOhm], gain[10^-3]
        "conv_ns2ticks"            => "nS2Ticks" );
      my $srvConv_s = $srvConv_h{$conv_s};

      $desc_s         = "-"         if not defined $desc_s;
      $srvConv_s      = "one2one"   if not defined $srvConv_s;
      $class_s        = "parameter" if not defined $class_s;
      $offset_s       = "o_" . $offset_s; # BCT error fixed: literal can not start with number

      # Get conversion parameters for current values with unit [mA]
      my $para1_s = undef;
      my $para2_s = undef;
      if ($conv_s =~ /conv_mA2DAC/)
      {
        my $res_s = $cfg_ph->{LOC_PARA_IN}{SignalCurrCompResistance}{SIGVAL}[$sigIdx_s]{INTVAL};
        my $gainsel_s = $cfg_ph->{LOC_PARA_IN}{DSet_GAINSEL}{SIGVAL}[$sigIdx_s]{INTVAL};
        my $hgain0_s = $cfg_ph->{LOC_PARA_IN}{HGAIN0}{SIGVAL}[$sigIdx_s]{INTVAL};
        my $hgain1_s = $cfg_ph->{LOC_PARA_IN}{HGAIN1}{SIGVAL}[$sigIdx_s]{INTVAL};
        $para1_s = $res_s;
        $para2_s = $hgain0_s if 0 == $gainsel_s;
        $para2_s = $hgain1_s if 1 == $gainsel_s;
      }

      my $phyVal_s = ConvCodeToPhysValue ($cfg_ph, $para_s, $codeValue_s, $conv_s, $para1_s, $para2_s);

      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordClass} = $class_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordConvMethod} = $srvConv_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordDesc} = $desc_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordIntVal} = $codeValue_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordPhyVal} = $phyVal_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordName} = $para_s;
      if (defined $grpName_s && defined $grpIdx_s && $grpIdx_s == 0) # mark the beginning of a group
      {
        $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordNameAlias} = $grpName_s;
      }

      # the conversion info is for rba_IoExtFscSrv xml output file
      # mA2Dac8Val is the only conversion which needs parameters
      # push conversion parameters info for mA2Dac8Val
      # (might be single current or double current value)
      if ( $srvConv_s eq "mA2Dac8Val" )
      {
        if (not defined $para1_s || not defined $para2_s)
        {
          rba_IoExtFscDosVlv_EcucProc::Exit("# GeneratePushDataDramBlock: resistance of shunt or gain missing for mA2Dac8Val conversion method \n");
        }
        my $par_ph = $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordConvParameter_KG} //= {}; # only if not defined..
        $par_ph->{shunt} = { DramBlockWordConvParameterValue => $para1_s * 1000}; # shunt[mOhm]
        $par_ph->{gain}  = { DramBlockWordConvParameterValue => $para2_s * 1000}; # gain[10^-3]
      }
    }
  }
}


####################################################################################################
#
# GeneratePushDataHWConfig
#
# This routine generates all required push data with focus on hardware config
# -> $cfg_ph->{PUSH_SRV}
#
####################################################################################################
sub GeneratePushDataHWConfig
{
  my $cfg_ph = $_[0];

  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $dev_s           = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEV"};
    my $devchseq_s      = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"};
    my $sigName_s       = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};

    # Push predriver config
    foreach my $type_s ("HS","LS")
    {
      # Push general driver definitions for LS and HS
      my $drv_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Driver_KG}{$type_s.$cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{$type_s}} //= {}; # only if not defined..
      $drv_ph->{DriverSlewFalling}      = $cfg_ph->{LOC_PARA_IN}{"SLEWR".$type_s}{SIGVAL}[$sigIdx_s]{INTVAL};
      $drv_ph->{DriverSlewRising}       = $cfg_ph->{LOC_PARA_IN}{"SLEWR".$type_s}{SIGVAL}[$sigIdx_s]{INTVAL};
      $drv_ph->{DriverInvert}           = 'no';
      $drv_ph->{DriverDrvEnSensitivity} = 'yes';
      $drv_ph->{DriverBias}             = 'weak';
      $drv_ph->{DriverDesc}             = "$sigName_s PreDriver for $type_s";
      $drv_ph->{DriverRouting}          = 'sequencer';
      if ($type_s eq "HS")
      {
        $drv_ph->{DriverGroundRef} //= []; # only if not defined..
        push (@{$drv_ph->{DriverGroundRef}}, "LS".$cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"LS"});

        # VDSREFHS: use CONV_VDSREFHS conversion (=>INTVAL) for register init
        $drv_ph->{DriverVdsRef} = $cfg_ph->{LOC_PARA_IN}{VDSREFHS}{SIGVAL}[$sigIdx_s]{INTVAL};
      }

      # Push diagnosis values for LS and HS
      $drv_ph->{DriverDiagSetAdFdbkVdsErrtabOnAT}   = 1; # fixed value required by microcode implementation
      $drv_ph->{DriverDiagSetAdFdbkVdsErrtabOnBT}   = 0; # fixed value required by microcode implementation
      $drv_ph->{DriverDiagSetAdFdbkVdsErrtabOffAT}  = 0; # fixed value required by microcode implementation
      $drv_ph->{DriverDiagSetAdFdbkVdsErrtabOffBT}  = 0; # fixed value required by microcode implementation
      $drv_ph->{DriverDiagDsblWin}                  = $cfg_ph->{LOC_PARA_IN}{"DiagSetAdFdbkDsblWin_"  .$type_s}{SIGVAL}[$sigIdx_s]{SETVAL};
      $drv_ph->{DriverDiagFilterLength}             = $cfg_ph->{LOC_PARA_IN}{"DiagSetAdFdbkFilterLen_".$type_s}{SIGVAL}[$sigIdx_s]{SETVAL};
      $drv_ph->{DriverDiagFilterType}               = $cfg_ph->{LOC_PARA_IN}{"DiagSetAdFdbkFilterTyp_".$type_s}{SIGVAL}[$sigIdx_s]{INTVAL};
      # use bias diagnosis (Bd) thresholds for init, because idle diag is first usage, avoid switch of thresholds
      $drv_ph->{DriverThresholdVds}                 = $cfg_ph->{LOC_PARA_IN}{"DiagSetBdFdbkThresVds_" .$type_s}{SIGVAL}[$sigIdx_s]{INTVAL};
      if ($type_s eq "HS")
      {
        $drv_ph->{DriverThresholdVsrc}              = $cfg_ph->{LOC_PARA_IN}{"DiagSetBdFdbkThresVsrc_".$type_s}{SIGVAL}[$sigIdx_s]{INTVAL};

        # Ad error table for Vsrc feedback not used, but we need to set feedback sense for bias diagnosis
        $drv_ph->{DriverDiagSetAdFdbkVsrcErrtabOnAT}   = 0;
        $drv_ph->{DriverDiagSetAdFdbkVsrcErrtabOnBT}   = 0;
        $drv_ph->{DriverDiagSetAdFdbkVsrcErrtabOffAT}  = 0;
        $drv_ph->{DriverDiagSetAdFdbkVsrcErrtabOffBT}  = 0;
      }

      # Push volt levels for diagnosis thresholds to rba_IoExtFscSrv to create microcode defines
      # This is device specific (625/3325) so we can not do it by ourself
      foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
      {
        if ($paraInputName_s =~ /Thres/i && $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{UNIT} =~ /mV/i)
        {
          my $ucValue_s = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{SIGVAL}[$sigIdx_s]{INTVAL};
          my $ucName_s = $sigName_s . "_" . $paraInputName_s;
          $ucName_s =~ s/DiagSet//; # Remove senseless stuff
          $ucName_s =~ s/Fdbk//;    # Remove senseless stuff
          $ucName_s = uc($ucName_s);

          my $define_ph =  $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{LEADIN}{CodeDefine_KG}{$ucName_s} //= {}; # only if not defined..
          $define_ph->{CodeDefineAction} = "threshold_v_gen";
          $define_ph->{CodeDefineValue} = $ucValue_s;
        }
      }
    }

    # Push my own DAC
    my $dac_s  = "Dac".$cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DAC"}; # Dac1..Dac6
    my $dac_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{CurrComp_KG}{$dac_s} //= {}; # only if not defined..
    $dac_ph->{CurrCompFilterLen} =$cfg_ph->{LOC_PARA_IN}{"SignalCurrCompFilterLen"} {SIGVAL}[$sigIdx_s]{SETVAL}; # use orig. conf value for pushing to Srv
    $dac_ph->{CurrCompFilterType}=$cfg_ph->{LOC_PARA_IN}{"SignalCurrCompFilterType"}{SIGVAL}[$sigIdx_s]{SETVAL}; # use orig. conf value for pushing to Srv

    # Reset behaviour for status register and auto diag register
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{RegErrReset}     = 'reset';   # required by microcode implementation
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{RegStatusReset}  = 'reset';   # required by microcode implementation: diaginfo is reset on read, ommit read-modify-write problem
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{RegControlSplit} = 'enable';  # required by microcode implementation: so we can use higher 8 bits internally in microcode
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{DacSettlingTime} = 2334;      # default 2334 ns (all Fsc comps use the same setting -> dac_settling_time)
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{DacOffCompPre}   = 0x48;      # 3us offset comp period (T_ck_ofscmp_per) wanted -> 0x48 * 24MHz = 3us
                                                                           # time to wait after "stoc off" until LS on / set GAIN:
                                                                           # at least 2 * T_ck_ofscmp_per = 6 us -> prerun phase is 20 us -> OK

    # Push Conter 3+4 prescaler
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Cnt3Pre} = $cfg_ph->{LOC_PARA_IN}{"COUNTER3_PRESCALER"}{SETVAL}; # required by microcode implementation
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Cnt4Pre} = $cfg_ph->{LOC_PARA_IN}{"COUNTER4_PRESCALER"}{SETVAL}; # required by microcode implementation

    # Push device diag entry
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Diag} = [ "DOSVLV_".$dev_s."_CERR" ]; # paramdef 0..* -> array!

    # Push signal description (used for hw-testsoftware xml file of rba_IoExtFscSrv)
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Signal} = $sigName_s;

    # Push start signal
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{SmartStart} = 'disable'; # not necessary because only 1 start signal per sequencer
    my $startFlag_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Flag_KG}{$sigName_s."_Start"} //= {}; # only if not defined..
    $startFlag_ph->{FlagDesc} = 'used by '.$cfg_ph->{COMP_CC}.' as external trigger signal';
    $startFlag_ph->{FlagName} = 'Start'.$cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"START"};
    $startFlag_ph->{FlagPolarity} = 'inv';  # Start signal is inverted
    $startFlag_ph->{FlagType} = 'flagpin';  # Start signal is special function input
    $startFlag_ph->{FlagState} = 'active';  # Start signal sensitive at startup
  }
}

####################################################################################################
#
# GeneratePushDataMethods
#
# This routine generates all required push data with focus on (spi-) methods
# -> $cfg_ph->{PUSH_SRV}
#
####################################################################################################
sub GeneratePushDataMethods
{
  my $cfg_ph = $_[0];

  foreach my $sigIdx_s (0..@{$cfg_ph->{CFG_SIGNAL}}-1)
  {
    my $devchseq_s   = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"};
    my $dramSize_s   = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DRAMSIZE"};
    my $drambufIdx_s = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DRAMBUFIDX"};

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # D O   T H E   M E T H O D S
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    foreach my $key_s (sort(keys(%{$cfg_ph->{SPI_METHODS}})))
    {
      my $id_s     = $cfg_ph->{SPI_METHODS}{$key_s}{M_ID};
      my $buf_s    = $cfg_ph->{SPI_METHODS}{$key_s}{M_BUFFER};
      my $dir_s    = $cfg_ph->{SPI_METHODS}{$key_s}{M_DIR};
      my $type_s   = $cfg_ph->{SPI_METHODS}{$key_s}{M_TYPE};
      my $header_s = $cfg_ph->{SPI_METHODS}{$key_s}{M_HEADER};
      my $count_s  = $cfg_ph->{SPI_METHODS}{$key_s}{M_COUNT};

      # Generate the full id of this method including devchseq string and optional signal index
      $id_s = sprintf($id_s, $sigIdx_s);

      # Generate index and other stuff for different method types:
      if    ($type_s eq "m_type_sig")
      {
        $buf_s = sprintf($buf_s,$sigIdx_s)
      }
      elsif ($type_s eq "m_type_sig_dset")
      {
        $buf_s = sprintf($buf_s,$sigIdx_s);
        $count_s = @{$cfg_ph->{LOC_GRP_ORDER}{"DSet"}};
      }
      elsif ($type_s eq "m_type_dram_init")
      {
        # For DRAM signal init method, we use the index of the first word in the init buffer + the signal dram size
        $buf_s = sprintf($buf_s,$drambufIdx_s);
        $count_s = $dramSize_s;
      }
      else
      {
        rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in GeneratePushData()\n".
                           "# Type $type_s of method $key_s is unknown!\n");
      }

      my $method_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Method_KG}{$id_s} //= {}; # only if not defined..
      $method_ph->{MethodBufFile} = $header_s;
      $method_ph->{MethodBufName} = $buf_s;
      $method_ph->{MethodDir} = $dir_s;
      $method_ph->{MethodNbr} = $count_s;
    }
  }
}



####################################################################################################
#
# GeneratePushDataOAOut
#
# This routine generates all required push data with focus on OA out settings
# -> $cfg_ph->{PUSH_SRV}
#
####################################################################################################
sub GeneratePushDataOAOut
{
  my $cfg_ph = $_[0];
  my $measMode_s;

  foreach my $sigIdx_s (0..@{$cfg_ph->{"CFG_SIGNAL"}}-1)
  {
    my $devchseq_s = $cfg_ph->{"CFG_SIGNAL"}[$sigIdx_s]{"DEVCHSEQ"};
    my $aOut_s     = $cfg_ph->{"CFG_SIGNAL"}[$sigIdx_s]{"AOUT"};
    my $oaSource_s = $cfg_ph->{"CFG_SIGNAL"}[$sigIdx_s]{"DAC"};
    my $sigName_s  = $cfg_ph->{"CFG_SIGNAL"}[$sigIdx_s]{"NAME"};
    $oaSource_s = "OA_Cur".$oaSource_s;

    # This is the *register initialisation*
    my $oa_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Oa_KG}{"OA".$aOut_s} //= {}; # only if not defined..
    $oa_ph->{OaGain}   = $cfg_ph->{LOC_PARA_IN}{FWOAGAIN}{SIGVAL}[$sigIdx_s]{INTVAL};
    $oa_ph->{OaSource} = $oaSource_s;

    # This *pair* is used to switch gain during runtime
    my $oaP_ph = $oa_ph->{OaPair_KG}{$sigName_s."_O0"} //= {}; # only if not defined..
    $oaP_ph->{OaPairGain}   = $cfg_ph->{LOC_PARA_IN}{OOAGAIN0}{SIGVAL}[$sigIdx_s]{INTVAL};
    $oaP_ph->{OaPairSource} =  $oaSource_s;

    # This *pair* is used to switch gain during runtime
    $oaP_ph = $oa_ph->{OaPair_KG}{$sigName_s."_O1"} //= {}; # only if not defined..
    $oaP_ph->{OaPairGain}   = $cfg_ph->{LOC_PARA_IN}{OOAGAIN1}{SIGVAL}[$sigIdx_s]{INTVAL};
    $oaP_ph->{OaPairSource} =  $oaSource_s;

    # This *pair* is used to switch gain during runtime
    $oaP_ph = $oa_ph->{OaPair_KG}{$sigName_s."_H0"} //= {}; # only if not defined..
    $oaP_ph->{OaPairGain}   = $cfg_ph->{LOC_PARA_IN}{HOAGAIN0}{SIGVAL}[$sigIdx_s]{INTVAL};
    $oaP_ph->{OaPairSource} =  $oaSource_s;

    # This *pair* is used to switch gain during runtime
    $oaP_ph = $oa_ph->{OaPair_KG}{$sigName_s."_H1"} //= {}; # only if not defined..
    $oaP_ph->{OaPairGain}   = $cfg_ph->{LOC_PARA_IN}{HOAGAIN1}{SIGVAL}[$sigIdx_s]{INTVAL};
    $oaP_ph->{OaPairSource} =  $oaSource_s;

    # This *pair* is used to switch gain during runtime
    $oaP_ph = $oa_ph->{OaPair_KG}{$sigName_s."_FW"} //= {}; # only if not defined..
    $oaP_ph->{OaPairGain}   = $cfg_ph->{LOC_PARA_IN}{FWOAGAIN}{SIGVAL}[$sigIdx_s]{INTVAL};
    $oaP_ph->{OaPairSource} =  $oaSource_s;
  }
  # End Measurement parameters
  #######################################################################
}

####################################################################################################
#
# ConvPDRecursive
#
# This routine:
# - converts a given hash from internal push data to autosar pushdata
#
# Internal format of push data has some advantages against external format:
# - Each function can merge data directly without parsing arrays and search for maximum index or for same shortnames
# - Keyed groups marked with "_KG"
# - Data define takes less code and is better readable
# - FileRef and Module redundant data, not stored in internal format
#
# Internal format:
#
#'HS2' => {
#           'DriverRouting' => 'sequencer',
#           'DriverVdsRef' => [
#                               #0
#                               'LS1',
#                               #1
#                               'LS2',
#                               #2
#                               'LS3',
#                             ]
#         },
#....
#'DramBlockWord_KG' => {
#                    '32' => {
#                              'DramBlockWordClass' => 'parameter',
#                              'DramBlockWordConv' => 'ns2tick',
#                              'DramBlockWordDesc' => '[Calculated] EOC value for FD1ACTMEASDLY',
#                              'DramBlockWordIntVal' => 19,
#                              'DramBlockWordName' => 'FD1ACTMEASDLY_EOC',
#                              'DramBlockWordPhyUnit' => 'ns',
#                              'DramBlockWordPhyVal' => '3166.67'
#                            },
#
# External (autosar) format:
#
#'Driver' => [
#              #0
#              {
#                'DriverRouting' => {
#                                     'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                     'Module' => 'rba_IoExtFscDosVlv',
#                                     'content' => 'sequencer'
#                                   },
#                'DriverVdsRef' => [
#                                    #0
#                                    {
#                                      'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscDosVlv',
#                                      'content' => 'LS1'
#                                    },
#                                    #1
#                                    {
#                                      'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscDosVlv',
#                                      'content' => 'LS2'
#                                    },
#                                    #2
#                                    {
#                                      'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscDosVlv',
#                                      'content' => 'LS3'
#                                    }
#                                  ],
#                'rba_IoExtFscSrv_Driver__KEY' => 'HS2'
#              },
#            ]
#....
#'DramBlockWord' => [
#           #0
#           {
#             'DramBlockWordClass' => {
#                                       'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                       'Module' => 'rba_IoExtFscDosVlv',
#                                       'content' => 'parameter'
#                                     },
#             'DramBlockWordConv' => {
#                                      'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscDosVlv',
#                                      'content' => 'ns2tick'
#                                    },
#             'DramBlockWordDesc' => {
#                                      'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscDosVlv',
#                                      'content' => '[Calculated] EOC value for FD1ACTMEASDLY'
#                                    },
#             'DramBlockWordIntVal' => {
#                                        'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                        'Module' => 'rba_IoExtFscDosVlv',
#                                        'content' => 19
#                                      },
#             'DramBlockWordName' => {
#                                      'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscDosVlv',
#                                      'content' => 'FD1ACTMEASDLY_EOC'
#                                    },
#             'DramBlockWordPhyUnit' => {
#                                         'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                         'Module' => 'rba_IoExtFscDosVlv',
#                                         'content' => 'ns'
#                                       },
#             'DramBlockWordPhyVal' => {
#                                        'FileRef' => 'rba_IoExtFscDosVlv_EcucProc.pm',
#                                        'Module' => 'rba_IoExtFscDosVlv',
#                                        'content' => '3166.67'
#                                      },
#             'rba_IoExtFscSrv_DramBlockWord__KEY' => '32'
#           },
#
####################################################################################################
sub ConvPDRecursive
{
  my $cfg_ph = $_[0];
  my $comp_s = $_[1];
  my $inData_ph = $_[2];
  my $key_s = $_[3];
  my $outData_ph = $_[4];

  # Handle hash, a hash can hold multiple keys, each with:
  # a.) container / keyed group with key-postfix "_KG" (autosar: multiplicity n..*)
  # b.) arrays (of hash, discrete values, keyed groups..)
  # c.) substructrue without key-postfix "_KG" (autosar: multiplicity 0..1)
  # d.) discrete values: subhash with "{content =>" only
  if ( ref $inData_ph eq 'HASH' )
  {
    foreach my $key_s (sort keys %{$inData_ph})
    {
      if ($key_s =~ s/_KG$//)
      {
        # a.) keyed group
        my $container_pa = $outData_ph->{$comp_s."_".$key_s} = [];
        foreach my $shortName_s (sort keys %{$inData_ph->{$key_s."_KG"}})
        {
          push (@{$container_pa}, {});             # create anonymous hash reference at end of array
          my $container_ph = @{$container_pa}[-1]; # get reference to the newly created anonymous hash
          $container_ph->{$comp_s."_".$key_s."__KEY"} = { 'content' => $shortName_s };
          $container_ph->{"FileRef"} = $cfg_ph->{FN_MYSELF};
          $container_ph->{"Module"}  = $cfg_ph->{COMP_CC};
          # hashref, can itself hold hashref, array or discrete values (content) -> recursive call
          ConvPDRecursive ( $cfg_ph, $comp_s, $inData_ph->{$key_s."_KG"}{$shortName_s}, undef, $container_ph );
        }
      }
      else
      {
        my $content_ph;
        if ( ref $inData_ph->{$key_s} eq "ARRAY" )
        {
          # b.) array
          $content_ph = $outData_ph->{$comp_s."_".$key_s} = [];
        }
        else
        {
          # c.) sub structure -or-
          # d.) disctrete values (input: "{content =>")
          $content_ph = $outData_ph->{$comp_s."_".$key_s} = {};
        }
        ConvPDRecursive ( $cfg_ph, $comp_s, $inData_ph->{$key_s}, $key_s, $content_ph );

        #######
        # Cosmetics: remove microcode from config.txt, it is enough to have it in output.txt:
        if ($key_s eq "CodeString") {$inData_ph->{$key_s} = "REMOVED to decrease report file size";}
        #######
      }
    }
  }
  # Handle array
  elsif ( ref $inData_ph eq "ARRAY" )
  {
    foreach my $entry_s (@{$inData_ph})
    {
      push (@{$outData_ph}, {});             # create anonymous hash reference at end of array
      my $container_ph = @{$outData_ph}[-1]; # get reference to the newly created anonymous hash
      $container_ph->{content}   = ConvPDContent($cfg_ph, $key_s, $entry_s);
      $container_ph->{"FileRef"} = $cfg_ph->{FN_MYSELF};
      $container_ph->{"Module"}  = $cfg_ph->{COMP_CC};
    }
  }
  # Handle discrete value
  elsif ( ref $inData_ph eq "" )
  {
    $outData_ph->{content}   = ConvPDContent($cfg_ph, $key_s, $inData_ph);
    $outData_ph->{"FileRef"} = $cfg_ph->{FN_MYSELF};
    $outData_ph->{"Module"}  = $cfg_ph->{COMP_CC};
  }
}

####################################################################################################
#
# ConvPDContent
#
# Helper subfunction for ConvertPushData to convert the contents according autosar, if necessary
#
####################################################################################################
sub ConvPDContent
{
  my $cfg_ph    = $_[0];
  my $key_s     = $_[1];
  my $content_s = $_[2];

  if ( defined $cfg_ph->{PUSH_DATA_CONV}{$key_s} )
  {
    if ( $cfg_ph->{PUSH_DATA_CONV}{$key_s} eq "number_to_enum_literal" )
    {
      # since autosar does not allow numbers and decimal points in enum literals,
      # apply rule: 2.3 => e_2_3 1250 => e_1250
      # to have a unified format, we omit more than one zero after decimal point
      # e.g. 1.200000 => e_1_20 1.0000000000 => e_1_0
      if ($content_s =~ /\./)
      {
        $content_s =~ s/\./_/;
        $content_s =~ s/0+$/0/;
      }
      $content_s = "e_" . $content_s;
    }

    if ( $cfg_ph->{PUSH_DATA_CONV}{$key_s} eq "volt_to_enum_literal" )
    {
      # apply rule: 250mV => e_250 1.25V => e_1250
      $content_s =~ s/mV//;
      if ($content_s =~ /(\d+\.\d+)V/)
      {
        $content_s = $1 * 1000;
      }
      $content_s = "e_" . $content_s;
    }
  }

  return $content_s;
}

####################################################################################################
#
# GenerateReport
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates the module report in $out_ph
#
####################################################################################################
sub GenerateReport
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  my $report_s;

  foreach my $sigIdx_s (0..@{$cfg_ph->{"CFG_SIGNAL"}}-1)
  {
    # Configuration for each signal
    my $sigName_s = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};
    $report_s .= "  Report for Signal $sigName_s\n";

    #############################
    # Hardware configuration
    $report_s .= "    Hardware configuration\n";
    $report_s .= sprintf("      %-26s %-12s\n", "CONF", "VALUE");
    foreach my $key_s (sort (keys (%{$cfg_ph->{CFG_SIGNAL}[$sigIdx_s]})))
    {
      # Hide redundant info
      if ($key_s ne 'NAME' && $key_s ne 'DEVCH' && $key_s ne 'DEVCHSEQ')
      {
        $report_s .= sprintf("      %-26s %-12s\n",$key_s,$cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{$key_s});
      }
    }
    $report_s .= "\n";

    #############################
    # Parameter configuration
    $report_s .= "    Parameter configuration\n";
    $report_s .= sprintf("      %-26s %-12s %-70s\n", "CONF", "VALUE", "COMMENT");
    foreach my $para_s (sort (keys (%{$cfg_ph->{LOC_PARA_IN}})))
    {
      if (defined ($cfg_ph->{LOC_PARA_IN}{$para_s}{IMPORTANCE}) &&
           $para_s ne 'VersionInfoApi' && $para_s ne 'DevErrorDetect' )
      {
        my $setVal_s;
        my $intVal_s;
        my $hist_s;
        my $unit_s = "";
        if (defined $cfg_ph->{LOC_PARA_IN}{$para_s}{UNIT})
        {
          $unit_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{UNIT};
        }
        if (defined $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL})
        {
          $setVal_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL}[$sigIdx_s]{SETVAL};
          $intVal_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL}[$sigIdx_s]{INTVAL};
          $hist_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL}[$sigIdx_s]{HISTORY};
        }
        elsif (defined $cfg_ph->{LOC_PARA_IN}{$para_s}{SETVAL})
        {
          $setVal_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{SETVAL};
          $intVal_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{INTVAL};
          $hist_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{HISTORY};
        }
        my $val_s = $setVal_s;
        # Hide ugly autosar convention for gain (e.g. a_5_79)
        $val_s = $intVal_s if $cfg_ph->{LOC_PARA_IN}{$para_s}{CONV} eq "conv_gain";
        my $comment_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{COMMENT};
        $report_s .= sprintf("      %-26s %-12s %-70s %-40s\n",$para_s,$val_s." ".$unit_s,$comment_s,$hist_s);
      }
    }
    $report_s .= "\n";

    # DRAM layout
    $report_s .= "    DRAM Layout\n";
    $report_s .= sprintf("      %-25s %-4s %-6s %-70s\n", "NAME", "OFFS", "VALUE", "COMMENT");
    foreach my $para_s
    ( sort { $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$a}{DRAMADDR} <=> $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$b}{DRAMADDR} }
      keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]} )
    {
      # Get attributes for this paramater
      my $location_s   = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$para_s}{DRAMADDR};
      my $codeValue_s  = $cfg_ph->{LOC_PARA_OUT_DRAM}[$sigIdx_s]{$para_s}{CODEVALUE};
      my $comment_s    = $cfg_ph->{LOC_PARA_IN}{$para_s}{COMMENT};
      my $history_s    = undef;
      if (defined $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL})
      {
        $history_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL}[$sigIdx_s]{HISTORY};
      }
      $report_s .= sprintf("      %-25s 0x%02x 0x%04x ", $para_s, $location_s, $codeValue_s );
      $report_s .= sprintf("%-50s ", $comment_s ) if defined $comment_s;
      $report_s .= sprintf("%-50s ", $history_s ) if defined $history_s;
      $report_s .= "\n";
    }
    $report_s .= "\n";

    # Constants
    $report_s .= "    Constants\n";
    $report_s .= sprintf("      %-40s %-6s %-70s\n", "NAME", "VALUE", "COMMENT");
    foreach my $para_s ( sort keys %{$cfg_ph->{LOC_PARA_OUT_UCDEFINE}[$sigIdx_s]} )
    {
      # Get attributes for this paramater
      my $codeValue_s  = $cfg_ph->{LOC_PARA_OUT_UCDEFINE}[$sigIdx_s]{$para_s}{CODEVALUE};
      my $comment_s    = $cfg_ph->{LOC_PARA_IN}{$para_s}{COMMENT};
      my $conv_s       = $cfg_ph->{LOC_PARA_IN}{$para_s}{CONV};
      my $history_s    = undef;
      if (defined $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL})
      {
        $history_s = $cfg_ph->{LOC_PARA_IN}{$para_s}{SIGVAL}[$sigIdx_s]{HISTORY};
      }
      $conv_s = "" if not defined $conv_s;
      $report_s .= sprintf("      %-40s 0x%04x ", $para_s, $codeValue_s ) if ($conv_s ne "conv_gain");
      $report_s .= sprintf("      %-40s  %5s "  , $para_s, $codeValue_s ) if ($conv_s eq "conv_gain");
      $report_s .= sprintf("%-70s ", $comment_s ) if defined $comment_s;
      $report_s .= sprintf("%-70s ", $history_s ) if defined $history_s;
      $report_s .= "\n";
    }
    $report_s .= "\n";
  }
  $out_ph->{T_REPORT}{DOSVLV_REPORT} = $report_s;
}

####################################################################################################
#
# GenerateMicrocode
#
# This routine:
# - generates the microcode based on templates stored in the file system
# - Main and ISR templates are adjusted to our needs with variant handling and constant defines
# - </tags/> are replaced by generated ucode
# - all </SIGNAME/> definitions are replaced by signal name e.g. DOSVLV0
# - all jump targets are made unique across DGDIs channel
# - stores the microcode as push data for rba_IoExtFscSrv in $out_ph
#
####################################################################################################
sub GenerateMicrocode
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  # Loop over all signal specific parameters
  foreach my $sigIdx_s (0..@{$cfg_ph->{"CFG_SIGNAL"}}-1)
  {
    my $devchseq_s = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"DEVCHSEQ"};
    my $sigName_s  = $cfg_ph->{CFG_SIGNAL}[$sigIdx_s]{"NAME"};

    # Read in all Microcode templates; copy content because it is are changed for each signal
    my $ucode_ph = {};
    foreach my $part_s (sort keys (%{$cfg_ph->{UCODE_PARTS}}))
    {
      $ucode_ph->{$part_s} =
        conf_process::GetFileContent($cfg_ph->{COMP_CC},$cfg_ph->{PATH_MYSELF}."/".$cfg_ph->{UCODE_PARTS}{$part_s}{FILE});
    }

    # Build the set of variants for this signal
    my $signalVariants_ph = {};
    if (defined $cfg_ph->{CFG_FNCVAR})
    {
      foreach my $key_s (keys(%{$cfg_ph->{CFG_FNCVAR}[$sigIdx_s]}))
      {
        $signalVariants_ph->{$sigName_s."_".$key_s} = $cfg_ph->{CFG_FNCVAR}[$sigIdx_s]{$key_s};
      }
    }

    # Collect all jump labels
    my $jumpLabels_pa = [];
    foreach my $part_s (sort keys (%{$ucode_ph}))
    {
      GetJumpLables($ucode_ph->{$part_s}, $jumpLabels_pa);
    }

    # Process all microcode templates
    foreach my $part_s (sort keys (%{$ucode_ph}))
    {
      # Replace all </tags/> by generated ucode
      foreach my $name_s (keys %{$out_ph->{UCODE_GEN}})
      {
        if (ref $out_ph->{UCODE_GEN}{$name_s} eq 'ARRAY'
          && defined $out_ph->{UCODE_GEN}{$name_s}[$sigIdx_s])
        {
          $ucode_ph->{$part_s} =~ s/<\/$name_s\/>/$out_ph->{UCODE_GEN}{$name_s}[$sigIdx_s]/g;
        }
        else
        {
          $ucode_ph->{$part_s} =~ s/<\/$name_s\/>/$out_ph->{UCODE_GEN}{$name_s}/g;
        }
      }

      # Select microcode variants
      my $ucode_s;
      rba_IoExtFscSrv_Library::SelectVariant (
          \$ucode_ph->{$part_s},
          \$ucode_s,
          $signalVariants_ph,
          "# $cfg_ph->{COMP_CC} trying to process ".$part_s." chunk\n" );

      # Do signal name substitutions, jump labels first
      RenameJumpLabels(\$ucode_s, $jumpLabels_pa, "_".$sigIdx_s);

      # Now, do remaining substitutions
      $ucode_s =~ s/\<\/SIGNAME\/\>/$sigName_s/g;
      $ucode_s =~ s/\<\/SIGIDX\/\>/$sigIdx_s/g;

      # Create push data
      $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{$part_s}{CodeString}  = $ucode_s;
      if (defined $cfg_ph->{UCODE_PARTS}{$part_s}{ENTRY})
      {
        # Do signal name substitution for entry
        my $codeEntry_s = $cfg_ph->{UCODE_PARTS}{$part_s}{ENTRY}."_".$sigIdx_s;
        $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{$part_s}{CodeEntry} = $codeEntry_s;
      }
    } # foreach my $part_s
  } # foreach my $sigIdx_s
}

####################################################################################################
#
# GetNumFromConfTerm
#
# This routine:
# - checks term if it contains the given prefix and a number and return the number
# - gives error message if it does not
#
# \param   [0]  conf hash
#          [1]  name of the tag in the hash which contains the content
#          [2..n] valid prefix(es) for the term
#
# \return  number of conf term
# \retval  number of conf term
#
####################################################################################################
sub GetNumFromConfTerm
{
    my ($prefix_s, $number_s) = SplitConfTerm(@_); # will exit, when prefix not found
    return $number_s;
}

####################################################################################################
#
# SplitConfTerm
#
# This routine:
# - splits term in prefix and number e.g. "HS2" in something like "HS" and "2"
# - exits when Term is not found
#
# \param   [0]  conf hash
#          [1]  name of the tag in the hash which contains the content
#          [2..n] valid prefix(es) for the term
#
# \return  prefix and number
# \retval  prefix and number
#
####################################################################################################
sub SplitConfTerm
{
    my $hash_ph    = shift; # first parameter
    my $tagname_s  = shift; # second parameter
    my $expected_s = ""; #string for error message

    # check remaining array entries = prefixes
    if (@_ == 0)
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# Config error: no prefix given\n");
    }

    foreach (@_) # second .. n-th parameter
    {
      if ( $hash_ph->{$tagname_s}{content} =~ m/^($_)(\d{1})/ )
      {
        return( $1, $2 );
      }
      $expected_s .= " or " if (length($expected_s) > 0);
      $expected_s .= "\"$_..\"";
    }

    # nothing found -> panic!
    rba_IoExtFscDosVlv_EcucProc::Exit("# Config error: $tagname_s does not like to be \"$hash_ph->{$tagname_s}{content}\"!\n".
                       "# It would rather be something like $expected_s!\n"
                      );
}

####################################################################################################
#
# GetJumpLables
#
# Extract all jump labels from the given microcode and return them in the given array
#
# \param    [0] Microcode string
#           [1] Pointer to array of jump labels
#
# \return   -
#
####################################################################################################
sub GetJumpLables
{
    my $code_s    = $_[0];  # Microcode string
    my $labels_pa = $_[1];  # Pointer to array of jump labels

    # Loop through all lines of microcode
    foreach my $line_s (split(/\n/, $code_s))
    {
        # Do not get jump labels from comments, remove comments
        # \*    -> Comment starts with '*'
        # .*?$  -> Match the rest of the line
        $line_s =~ s/\*.*?$//;

        # Extract jump label
        # ^\s*      -> There may be white spaces in front of the jump label
        # [^\s*:]+  -> White space, '*' and ':' must not occur in the label name
        # :         -> Jump label is terminated by ':'
        if($line_s =~ /^\s*([^\s*:]+):/)
        {
            # Push label name to given array
            push @{$labels_pa}, $1;
        }
    }
}

####################################################################################################
#
# RenameJumpLabels
#
# Add the given extension to all jump labels in microcode
#
# \param    [0] Pointer to Microcode string
#           [1] Pointer to array of jump labels
#           [2] Extension to be added to the jump labels
#
# \return   -
#
####################################################################################################
sub RenameJumpLabels
{
    my $code_ps    = $_[0];  # Pointer to Microcode string
    my $labels_pa  = $_[1];  # Pointer to array of jump labels
    my $labelExt_s = $_[2];  # Extension to be added to the jump labels

    # Get extension size for space removal
    my $labelExtSize_s = length ($labelExt_s);

    # Loop through all jump labels
    foreach my $oldLabel_s (@{$labels_pa})
    {
        # Add extension to label name
        my $newLabel_s = $oldLabel_s.$labelExt_s;

        # Replace the old label name with the new one
        # [\n\s*]                  -> In front the label is delimited by \n, white space or '*'
        # ${oldLabel_s}            -> Old label name
        # [\n\s*:;]                -> At the end the label is delimited by \n, white space, '*', ':' or ';'
        #  {0,${labelExtSize_s}}   -> Remove up to x spaces for the extension
        $$code_ps =~ s/([\n\s*])${oldLabel_s}([\n\s*:;]) {0,${labelExtSize_s}}/$1${newLabel_s}$2/g;
    }
}

####################################################################################################
#
# ConvCodeToPhysValue
#
# This routine:
# - converts a paramerer from code value to physical value
#
# \param   [0]  $cfg_ph as described above
# \param   [1]  name of the parameter
# \param   [2]  code value
# \param   [3]  conversion rule string
#
# \return  physical value
# \retval  physical value
#
####################################################################################################
sub ConvCodeToPhysValue
{
  my $cfg_ph       = $_[0];
  my $name_s       = $_[1];
  my $codeValue_s  = $_[2];
  my $conv_s       = $_[3];
  my $para1_s      = $_[4];
  my $para2_s      = $_[5];

  my $conversion_ph = $cfg_ph->{uc($conv_s)};
  my $physValue_s = undef;

  if (defined $conversion_ph)
  {
    my %reverseConv_h = reverse (%{$conversion_ph});
    $physValue_s = $reverseConv_h{$codeValue_s};
    if (!defined $physValue_s)
    {
      my $values_s = join ("; ",sort(keys(%reverseConv_h)));
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvCodeToPhysValue: invalid value $codeValue_s of $name_s!\n".
                         "# Possible values are: $values_s\n");
    }
  }
  elsif ( $conv_s eq 'conv_ns2ticks')
  {
    $physValue_s = sprintf ("%.2f", rba_IoExtFscSrv_Library::TimerTicks2usPreScaler( $codeValue_s, 1 ) * 1000);
  }
  elsif ( $conv_s eq 'conv_mOhm2Ohm')
  {
    $physValue_s = $codeValue_s * 1000;
  }
  elsif ( $conv_s eq 'conv_mA2DAC')
  {
    if (!defined $para1_s || !defined $para2_s)
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvCodeToPhysValue: for conv_mA2DAC conversion, there have to be 2 parameters \n");
    }
    $physValue_s = sprintf ("%.1f", rba_IoExtFscSrv_Library::Dac8Val2Ampere( $codeValue_s, $para1_s, $para2_s) * 1000);
  }
  elsif ( $conv_s eq 'conv_mA2DAC/conv_mA2DAC' )
  {
    if (!defined $para1_s || !defined $para2_s)
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvCodeToPhysValue: for conv_mA2DAC/conv_mA2DAC conversion, there have to be 2 parameters \n");
    }
    my $codeValueHex_s = sprintf ("0x%04x", $codeValue_s);
    if ( $codeValueHex_s =~ /^0x([a-f0-9]{2})([a-f0-9]{2})$/i )
    {
      $physValue_s = sprintf ("%.1f", rba_IoExtFscSrv_Library::Dac8Val2Ampere( hex($1), $para1_s, $para2_s) * 1000);
      $physValue_s .= "/".sprintf ("%.1f", rba_IoExtFscSrv_Library::Dac8Val2Ampere( hex($2), $para1_s, $para2_s) * 1000);
    }
    else
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvCodeToPhysValue: Conversion $conv_s of parameter $name_s: value $codeValueHex_s is not a valid 16 bit hex value! \n");
    }
  }
  elsif ( $conv_s eq 'conv_OneToOne' ||  $conv_s eq 'conv_gain' )
  {
    $physValue_s = $codeValue_s;
  }
  else
  {
    rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvCodeToPhysValue: Conversion $conv_s of parameter $name_s not yet supported \n");
  }

  return $physValue_s;
}

####################################################################################################
#
# ConvPhysToCodeValue
#
# This routine:
# - converts a paramerer from physical value to code value
#
# \param   [0]  $cfg_ph as described above
# \param   [1]  name of the parameter
# \param   [2]  physical value
# \param   [3]  conversion rule string
#
# \return  code value
# \retval  code value
#
####################################################################################################
sub ConvPhysToCodeValue
{
  my $cfg_ph       = $_[0];
  my $name_s       = $_[1];
  my $physValue_s  = $_[2];
  my $conv_s       = $_[3];
  my $para1_s      = $_[4];
  my $para2_s      = $_[5];

  ########################
  # For currents we have to get resistance and gain values
  # Since we converted resistance and gain values first, we can safely use their INTVAL's
  my $conversion_ph = $cfg_ph->{uc($conv_s)};
  my $codeValue_s = undef;

  if (defined $conversion_ph)
  {
    $codeValue_s = $conversion_ph->{$physValue_s};
    if (!defined $codeValue_s)
    {
      my $values_s = join ("; ",sort(keys(%{$conversion_ph})));
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvPhysToCodeValue: invalid value $physValue_s of $name_s!\n".
                         "# Possible values are: $values_s\n");
    }
  }
  elsif ( $conv_s eq 'conv_ns2ticks')
  {
    $codeValue_s = rba_IoExtFscSrv_Library::us2TimerTicks( $physValue_s / 1000 );
  }
  elsif ( $conv_s eq 'conv_mOhm2Ohm')
  {
    $codeValue_s = $physValue_s / 1000;
  }
  elsif ( $conv_s eq 'conv_mA2DAC' )
  {
    if (!defined $para1_s || !defined $para2_s)
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvPhysToCodeValue: for conv_mA2DAC conversion, there have to be 2 parameters \n");
    }
    $codeValue_s = rba_IoExtFscSrv_Library::Ampere2Dac8Val( $physValue_s / 1000, $para1_s, $para2_s);
  }
  elsif ( $conv_s eq 'conv_mA2DAC/conv_mA2DAC' )
  {
    if (!defined $para1_s || !defined $para2_s)
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvPhysToCodeValue: for conv_mA2DAC/conv_mA2DAC conversion, there have to be 2 parameters \n");
    }
    if ( $physValue_s =~ /(\d+)\/(\d+)/ )
    {
        $codeValue_s = rba_IoExtFscSrv_Library::Ampere2Dac8Val( $1 / 1000, $para1_s, $para2_s);
        $codeValue_s .= "/".rba_IoExtFscSrv_Library::Ampere2Dac8Val( $2 / 1000, $para1_s, $para2_s);
    }
    else
    {
      rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvPhysToCodeValue: Conversion $conv_s of parameter $name_s: no slash / found! \n");
    }
  }
  elsif ( $conv_s eq 'conv_gain')
  {
    $codeValue_s = $physValue_s;
    # a_5_79 => 5.79
    $codeValue_s =~ s/a_//;
    $codeValue_s =~ s/_/./;
  }
  elsif ( $conv_s eq 'conv_OneToOne')
  {
    $codeValue_s = $physValue_s;
  }
  else
  {
    rba_IoExtFscDosVlv_EcucProc::Exit("# ERROR in ConvPhysToCodeValue: Conversion $conv_s of parameter $name_s not yet supported \n");
  }

  return $codeValue_s;
}

####################################################################################################
# anonymous function
####################################################################################################
return 1;
