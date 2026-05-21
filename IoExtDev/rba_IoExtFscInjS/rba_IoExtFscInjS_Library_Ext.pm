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

package rba_IoExtFscInjS_Library;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use Storable qw(dclone);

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
  $cfg_ph->{MAX_SIG_PER_BANK}         = 4;    #uCode only supports 4 signals!
  $cfg_ph->{MAX_CH_PER_DEV}           = 3;    #eMGS device has max 3 channels
  $cfg_ph->{MAX_DATASET}              = 4;    #uCode only supports 4 datasets!
  $cfg_ph->{MAX_CFG_SET}              = 256;  # c code uses uint8 as index
  $cfg_ph->{MAX_DEVS}                 = 8;    # see c function rba_IoExtFscInjS_GetCErr
  $cfg_ph->{MAX_SIG_TOTAL}            = 8;    # we can have up to 8 injectors
  $cfg_ph->{MAX_PARAINFO_INDEX}       = 256;  # see rba_IoExtFscInjS_ParaInfo_tst
  $cfg_ph->{SEQ_PER_CH}               = 2;    #eMGS device has 2 seq per channel
  $cfg_ph->{BITS_PER_DSETSEL_CONF}    = 4;
  $cfg_ph->{BITS_PER_DSETSEL_INJ}     = 2;

  # general stuff:
  $cfg_ph->{COMP_CC} =                 "rba_IoExtFscInjS";              # CamelCase
  $cfg_ph->{COMP_SH} =                 "InjS";                          # ShortName
  $cfg_ph->{COMP_UC} =                 uc($cfg_ph->{COMP_CC});          # UPPERCASE
  $cfg_ph->{COMP_LC} =                 lc($cfg_ph->{COMP_CC});          # lowercase
  $cfg_ph->{SRV_CC} =                  "rba_IoExtFscSrv";               # CamelCase
  $cfg_ph->{DCDC_CC} =                 "rba_IoExtFscDcdc";              # CamelCase
  $cfg_ph->{IOSIG_CC} =                "rba_IoSigFsc";                  # CamelCase
  $cfg_ph->{IOSIG_UC} =                uc($cfg_ph->{IOSIG_CC});         # UPPERCASE
  $cfg_ph->{IOSIG_PFX} =               "INJ_";                          # Prefix for IoSig signals
  $cfg_ph->{OS_PROC}               = [ $cfg_ph->{COMP_CC}."_Proc_IniEnd",
                                       $cfg_ph->{COMP_CC}."_DiagProc_Ini",
                                       $cfg_ph->{COMP_CC}."_DiagProc" ];
  $cfg_ph->{CFG_NULL_PTR} =            "NULL_PTR";

  # filenames FN_
  # input files:
  $cfg_ph->{FN_MYSELF} =               $cfg_ph->{COMP_CC}."_Process.pm";
  $cfg_ph->{FN_CONFRULES} =            ""; # not used
  $cfg_ph->{FN_TPL_UCODE_LEADIN} =     $cfg_ph->{COMP_CC}."_UcLeadIn.ct";
  $cfg_ph->{FN_TPL_UCODE_MAIN} =       $cfg_ph->{COMP_CC}."_UcMain.ct";
  $cfg_ph->{FN_TPL_UCODE_ISR_ADIAG} =  $cfg_ph->{COMP_CC}."_UcDiag.ct";
  $cfg_ph->{FN_TPL_UCODE_ISR_CLOCK} =  $cfg_ph->{COMP_CC}."_UcError.ct";
  $cfg_ph->{FN_TPL_UCODE_ISR_SOFTW} =  $cfg_ph->{COMP_CC}."_UcSw.ct";
  $cfg_ph->{FN_SPIMETHOD_H} =          $cfg_ph->{COMP_CC}.".h";
  # generated files:
  $cfg_ph->{FN_HASH_INPUT_LOG} =       $cfg_ph->{COMP_CC}."_InputLog.txt";
  $cfg_ph->{FN_HASH_INPUT} =           $cfg_ph->{COMP_CC}."_Input.txt";
  $cfg_ph->{FN_HASH_INPUT_PRE} =       $cfg_ph->{COMP_CC}."_InputPreProc.txt";
  $cfg_ph->{FN_HASH_INPUT_POST} =      $cfg_ph->{COMP_CC}."_InputPostProc.txt";
  $cfg_ph->{FN_HASH_CONFIG} =          $cfg_ph->{COMP_CC}."_Config.txt";
  $cfg_ph->{FN_HASH_OUTPUT} =          $cfg_ph->{COMP_CC}."_Output.txt";
  $cfg_ph->{FN_REPORT} =               $cfg_ph->{COMP_CC}."_Report.txt";
  $cfg_ph->{FN_CFG_C} =                $cfg_ph->{COMP_CC}."_Cfg.c";
  $cfg_ph->{FN_CFG_H} =                $cfg_ph->{COMP_CC}."_Cfg.h";
  $cfg_ph->{FN_PBCFG_C} =              $cfg_ph->{COMP_CC}."_PBcfg.c";
  $cfg_ph->{FN_PBCFG_H} =              $cfg_ph->{COMP_CC}."_PBcfg.h";

  # Labels in Microcode
  $cfg_ph->{CFG_UC_ENTRY_MAIN} =        "FscInjS_Main";
  $cfg_ph->{CFG_UC_ENTRY_ISR_ADIAG} =   "FscInjS_ISR_ADiag";
  $cfg_ph->{CFG_UC_ENTRY_ISR_CLOCK} =   "FscInjS_ISR_Clock";
  $cfg_ph->{CFG_UC_ENTRY_ISR_SOFTW} =   "FscInjS_ISR_SoftW";

  $cfg_ph->{SPI_METHODS} =
  {
    # spi methods - pushed per bank / sequencer:
    M_SETDIAGDATA =>  { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufSetDiagData_u16",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_SETDIAGDATA",
                        M_COUNT  => 1,
                        M_DIR    => "write",
                        M_TYPE   => "m_type_seq"},
    M_GETDIAGDATA =>  { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufGetDiagData_st",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_GETDIAGDATA",
                        M_COUNT  => undef,
                        M_DIR    => "read",
                        M_TYPE   => "m_type_seq_diag" },
    M_GETSTATUSREG => { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufGetStatusReg_u16",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_GETSTATUSREG",
                        M_COUNT  => 1,
                        M_DIR    => "read",
                        M_TYPE   => "m_type_seq" },
    M_SETCTRLREG =>   { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufSetCtrlReg_u16",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_SETCTRLREG",
                        M_COUNT  => 1,
                        M_DIR    => "write",
                        M_TYPE   => "m_type_seq" },
    M_SETBANKPARA =>  { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufSetBankPara_au16[%d]",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_SETBANKPARA",
                        M_COUNT  => 1,
                        M_DIR    => "write",
                        M_TYPE   => "m_type_seq" },
    M_GETBANKPARA =>  { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufGetBankPara_au16[%d]",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_GETBANKPARA",
                        M_COUNT  => 1,
                        M_DIR    => "read",
                        M_TYPE   => "m_type_seq" },
    M_GETTICOUNTER => { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufGetTiCounter_u16",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_GETTICOUNTER",
                        M_COUNT  => 1,
                        M_DIR    => "read",
                        M_TYPE   => "m_type_seq" },

    # spi methods - pushed per channel / draminst:
    M_SETGLOBPARA =>  { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufSetGlobPara_u16",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_SETGLOBPARA_DRAMINST%d",
                        M_COUNT  => 1,
                        M_DIR    => "write",
                        M_TYPE   => "m_type_draminst" },
    M_GETGLOBPARA =>  { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufGetGlobPara_au16[%d]",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_GETGLOBPARA_DRAMINST%d",
                        M_COUNT  => 1,
                        M_DIR    => "read",
                        M_TYPE   => "m_type_draminst" },
    M_SETGLOBDSET =>  { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufSetGlobDSet_st",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_SETGLOBDSET_DRAMINST%d",
                        M_COUNT  => undef,
                        M_DIR    => "write",
                        M_TYPE   => "m_type_draminst_dset" },
    M_GETGLOBDSET =>  { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufGetGlobDSet_ast[%d]",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_GETGLOBDSET_DRAMINST%d",
                        M_COUNT  => undef,
                        M_DIR    => "read",
                        M_TYPE   => "m_type_draminst_dset" },
    M_INIT =>         { M_BUFFER => $cfg_ph->{COMP_CC}."_xComBufDRamInit_au16[%d]",
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => "FSCINJS_%s_INIT_DRAMINST%d",
                        M_COUNT  => undef,
                        M_DIR    => "write",
                        M_TYPE   => "m_type_draminst_init" },
  };

  # prefix used by srv for spi methods and register defines
  $cfg_ph->{CFG_SRV_PFX} =              "RBA_IOEXTFSCSRV_";
  $cfg_ph->{CFG_SRV_SPIMETH_PFX} =      $cfg_ph->{CFG_SRV_PFX}."METHODID_";
  $cfg_ph->{CFG_SRV_REGISTER_PFX} =     $cfg_ph->{CFG_SRV_PFX}."REGADDR_";
  $cfg_ph->{CFG_SRV_DRAMBASE_FRM} =     $cfg_ph->{CFG_SRV_PFX}."DRAMBASE_".$cfg_ph->{COMP_SH}."_%s%s";      # DRAMBASE_InjS_NAME_DEVCH_CFGSETPOSTFIX

  $cfg_ph->{ARRDEF_INJS_INJECTOR_INFO_ARRAY} = "static const $cfg_ph->{COMP_CC}_xInjectorInfo_tst $cfg_ph->{COMP_CC}_xInjectorInfo_cast [$cfg_ph->{COMP_UC}_NUM_INJECTORS] = ";
  $cfg_ph->{ARRDEF_INJS_BANK_INFO_ARRAY} = "static const $cfg_ph->{COMP_CC}_xBankInfo_tst $cfg_ph->{COMP_CC}_xBankInfo_cast [$cfg_ph->{COMP_UC}_NUM_BANKS] = ";
  $cfg_ph->{ARRDEF_INJS_DRAM_INSTANCE_INFO_ARRAY} = "static const $cfg_ph->{COMP_CC}_xDRamInstInfo_tst $cfg_ph->{COMP_CC}_xDRamInstInfo_cast [$cfg_ph->{COMP_UC}_NUM_DRAMINSTS] = ";
  $cfg_ph->{ARRDEF_INJS_USED_CHANNEL_INFO_ARRAY} = "static const $cfg_ph->{COMP_CC}_xUsedChannelInfo_tst $cfg_ph->{COMP_CC}_xUsedChannelInfo_cast [$cfg_ph->{COMP_UC}_NUM_USED_CHANNELS] = ";
  $cfg_ph->{ARRDEF_INJS_DRAM_INIT_CONTENT_ARRAY} = "static const uint16 $cfg_ph->{COMP_CC}_xInitDRamInst%d_cau16 [%s] = ";
  $cfg_ph->{ARRDEF_INJS_XPARAINFO_ARRAY} = "static const $cfg_ph->{COMP_CC}_ParaInfo_tst $cfg_ph->{COMP_CC}_xParaInfo_cast [$cfg_ph->{COMP_UC}_NUM_PARA] = ";
  $cfg_ph->{ARRDEF_INJS_XPARACONST_ARRAY} = "static const sint32 $cfg_ph->{COMP_CC}_xParaConst_cas32 [$cfg_ph->{COMP_UC}_NUM_PARA_CONST] = ";
  $cfg_ph->{ARRDEF_INJS_XPARAVARGRPADDR_ARRAY} = "static const uint8 $cfg_ph->{COMP_CC}_xParaVarGrpAddrDRamInst%d_cau8 [$cfg_ph->{COMP_UC}_NUM_PARA_VARGRP] = ";
  $cfg_ph->{ARRDEF_INJS_XPARAVARADDR_ARRAY} = "static const uint8 $cfg_ph->{COMP_CC}_xParaVarAddrDRamInst%d_cau8 [$cfg_ph->{COMP_UC}_NUM_PARA_VAR] = ";
  $cfg_ph->{ARRDEF_INJS_XPARACBK_ARRAY} = "static const $cfg_ph->{COMP_CC}_ParaCbk_tpfct $cfg_ph->{COMP_CC}_xParaCbk_catpfct [$cfg_ph->{COMP_UC}_NUM_PARA_CBK] = ";

  # Converter rules for push data
  $cfg_ph->{PUSH_DATA_CONV} =
  {
    CurrCompGain => "number_to_enum_literal",
    DriverSlewFalling => "number_to_enum_literal",
    DriverSlewRising => "number_to_enum_literal",
    DriverThresholdVsrc => "number_to_enum_literal",
    DriverThresholdVds => "number_to_enum_literal",
    MeasFuncAtt => "number_to_enum_literal",
    MeasFuncHpFc => "number_to_enum_literal",
    MeasFuncHpGain => "number_to_enum_literal",
    MeasFuncHpOffset => "volt_to_enum_literal",
    OaGain => "number_to_enum_literal",
    OaPairGain => "number_to_enum_literal"
  };

  # default settings for functional variants, will be updated
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_DATASET_BY_STATE"} =      "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_HOLD_BY_STATE"} =         "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_PRERUN_DELAY0"} =         "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_PRERUN_DELAY1"} =         "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_PRERUN_DELAY2"} =         "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_PRERUN_DELAY3"} =         "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_PRERUN_DELAY4"} =         "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_VCC"} =                   "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_FDTOHOLD"} =              "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_FWTOHOLD"} =              "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_MEAS_ACTIVE"} =           "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_BOOSTDOWN_HSOFF"} =       "ENABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_PREDIAG"} =               "ENABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_DIAG_HSBATT"} =           "DISABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_SCBAT2"} =                "ENABLE";
  $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_SCGND2"} =                "ENABLE";

  $cfg_ph->{CONV_MEASMODE} = {
    'NONE' => 'NONE',
    'CVO'  => 'CVO',
    'VCC'  => 'VCC',
  };

  $cfg_ph->{CONV_DSETCTRL} = {
    'STATE' => 'STATE',
    'SPI'   => 'SPI',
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
  # INTERFACE => if_var (c interface for CATEGORY VAR+CATEGORY CONST parameters),if_config (c interface for non-BCT-parameters),if_none (there is no c-interface), and special interfaces like if_act,if_dset,...
  # MINVAL/MAXVAL => value limits, undef: will not be checked against min/max
  # UNIT => for report / parameter xml file / c interfaces
  # CONV => scheme for converting SETVAL(value from BCT or fixed value) => INTVAL (=converted internal value)
  # Will be added later: CBFUNC, CBHEADER, HISTORY (calculations or movements of value are documented here)
  #
  my @parConf_a = (
  ['NAME'               ,'IMPORTANCE','CONFTYPE','TARGET','INTERFACE','MINVAL','MAXVAL','UNIT','CONV'    ,'COMMENT'],
  # Para / MeasPara
  ['ACTDLYHSBS'         ,'mandatory','ct_const','ta_ucdefine','if_var'  ,667  ,42500   ,'ns'   ,'conv_ns2ticks',"Delay between switching on battery highside and booster highside"],
  ['ACTDLYLSHS'         ,'mandatory','ct_const','ta_ucdefine','if_none' ,833  ,42500   ,'ns'   ,'conv_ns2ticks',"Delay between switching on lowside and battery highside"],
  ['CURRISEMIN'         ,'mandatory','ct_const','ta_ucdefine','if_none' ,4167 ,10922500,'ns'   ,'conv_ns2ticks',"Min duration of BoostIn phase during which BCURH must not be reached"],
  ['DACTDLYBSHS'        ,'mandatory','ct_const','ta_ucdefine','if_none' ,1000 ,42500   ,'ns'   ,'conv_ns2ticks',"Delay between switching off booster highside and battery highside"],
  ['DACTDLYHSLS'        ,'mandatory','ct_const','ta_ucdefine','if_var'  ,1000 ,42500   ,'ns'   ,'conv_ns2ticks',"Delay between switching off battery highside and lowside"],
  ['FD1ACTMEASDLY'      ,'mandatory','ct_varconst', undef    ,'if_var'  ,1000 ,42500   ,'ns'   ,'conv_ns2ticks',"In FastDecay phase 1: cyclic LS-on duration for current measurement"],
  ['FD1MEASDLY'         ,'mandatory','ct_varconst', undef    ,'if_var'  ,2167 ,10922500,'ns'   ,'conv_ns2ticks',"In FastDecay phase 1: first FastDecay time (LS off duaration)"],
  ['FD1MEASLSOFF'       ,'mandatory','ct_varconst', undef    ,'if_var'  ,1000 ,10922500,'ns'   ,'conv_ns2ticks',"In FastDecay phase 1: cyclic FastDecay time (LS off duaration)"],
  ['FD1SKIP'            ,'mandatory','ct_varconst', undef    ,'if_var'  ,0    ,1       , undef ,'conv_OneToOne',"Skip fast decay one phase"],
  ['FD2ENDVSRC'         ,'mandatory','ct_const'   ,'ta_none' ,'if_none' ,0    ,3500    ,'mV'   ,'conv_OneToOne',"Vsrc threshold which is used to detect end of actuation in FD2 and enable Dcdc 2 level control"],
  ['FD2LNGTH'           ,'mandatory','ct_varconst', undef    ,'if_var'  ,12333,10922500,'ns'   ,'conv_ns2ticks',"Duration of FastDecay at end of injection from LS-off to DCDC enable"],
  ['MEASLNGTH'          ,'mandatory','ct_varconst', undef    ,'if_var'  ,4175 ,10922500,'ns'   ,'conv_ns2ticks',"Duration of CVO/VCC measurement window"],
  ['PRLNGTH'            ,'mandatory','ct_const','ta_ucdefine','if_none' ,9500 ,10922500,'ns'   ,'conv_ns2ticks',"Duration of the PreRun phase = from start signal active to HS on"],
  ['ACT'                ,'mandatory','ct_varconst','ta_none' ,'if_act'  ,0    ,255     , undef ,'conv_OneToOne',"The activation status for the cylinders"],
  ['GAINMEAS'           ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_gain'    ,"Gain of DiffAmp for the measurement function"],
  ['STRTLNGTHGAINSWITCH','mandatory','ct_const','ta_ucdefine','if_none' ,0    ,10922500,'ns'   ,'conv_ns2ticks',"Injection time threshold for switching from OAGAIN1 to OAGAIN2"],
  ['BHSEN'              ,'mandatory','ct_const','ta_none'    ,'if_none' ,0    ,1       , undef ,'conv_OneToOne',"Battery highside during BoostDown switched on"],
  ['FD2HSON'            ,'optional' ,'ct_const','ta_none'    ,'if_none' ,0    ,1       , undef ,'conv_OneToOne',"Battery highside during FD2 switched on; FD2HSON = 1 not supported anymore"],
  ['DIFFAMPATT'         ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"DiffAmp attenuation"],
  ['DSETSEL'            ,'mandatory','ct_var'  ,'ta_none'    ,'if_dsel' ,undef,undef   , undef ,'conv_OneToOne',"Dataset selection of the injector of this bank/sequencer"],
  ['HP1FREQ'            ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"High pass 1 frequency"],
  ['HP1AMP'             ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"High pass 1 amplification"],
  ['HP1OFFS'            ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"High pass 1 offset"],
  ['HP2FREQ'            ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"High pass 2 frequency"],
  ['HP2OFFS'            ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"High pass 2 offset"],
  ['MEASMODE'           ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_measmode',"Measurement mode"],
  ['OA1SEL'             ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"Analog output select 1"],
  ['OA2SEL'             ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"Analog output select 2"],
  ['OA3SEL'             ,'optional' ,'ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"Analog output select 3"],
  ['OAGAIN1'            ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"Analog output gain,injection time  < STRTLNGTHGAINSWITCH"],
  ['OAGAIN2'            ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"Analog output gain,injection time >= STRTLNGTHGAINSWITCH"],
  ['KEEPOAON'           ,'mandatory','ct_const','ta_none'    ,'if_none' ,0    ,1       , undef ,'conv_OneToOne',"Don't switch OAx-Pin to tri-state after measurement"],
  ['TICOUNTER'          ,'optional' ,'ct_var'  ,'ta_none'    ,'if_ticnt',0    ,0       , undef ,'conv_OneToOne',"Injection duration counter (always initialized to zero!)"],
  ['SLEWRBS'            ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   ,'mv/µs','conv_OneToOne',"Driver slew rate HS booster FET"],
  ['SLEWRHS'            ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   ,'mv/µs','conv_OneToOne',"Driver slew rate HS battery FET"],
  ['SLEWRLS'            ,'mandatory','ct_const','ta_none'    ,'if_none' ,undef,undef   ,'mv/µs','conv_OneToOne',"Driver slew rate LS FET"],
  # Datasets uncompressed from config
  ['DSet0_BCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Boost phase current limit for 2 point governor"],
  ['DSet0_BCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Boost phase current limit for 2 point governor"],
  ['DSet0_PCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Pull phase current limit for 2 point governor"],
  ['DSet0_PCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Pull phase current limit for 2 point governor"],
  ['DSet0_HCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Hold phase current limit for 2 point governor"],
  ['DSet0_HCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Hold phase current limit for 2 point governor"],
  ['DSet0_BLNGTH'       ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,10922500,'ns'   ,'conv_ns2ticks',"Duration of boost phase"],
  ['DSet0_PLNGTH'       ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,10922500,'ns'   ,'conv_ns2ticks',"Duration of pull phase"],
  ['DSet0_NOFBCYCL'     ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,255     , undef ,'conv_OneToOne',"Number of boost cycles, 0 if the boost phase is time controlled"],
  ['DSet1_BCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Boost phase current limit for 2 point governor"],
  ['DSet1_BCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Boost phase current limit for 2 point governor"],
  ['DSet1_PCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Pull phase current limit for 2 point governor"],
  ['DSet1_PCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Pull phase current limit for 2 point governor"],
  ['DSet1_HCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Hold phase current limit for 2 point governor"],
  ['DSet1_HCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Hold phase current limit for 2 point governor"],
  ['DSet1_BLNGTH'       ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,10922500,'ns'   ,'conv_ns2ticks',"Duration of boost phase"],
  ['DSet1_PLNGTH'       ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,10922500,'ns'   ,'conv_ns2ticks',"Duration of pull phase"],
  ['DSet1_NOFBCYCL'     ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,255     , undef ,'conv_OneToOne',"Number of boost cycles, 0 if the boost phase is time controlled"],
  ['DSet2_BCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Boost phase current limit for 2 point governor"],
  ['DSet2_BCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Boost phase current limit for 2 point governor"],
  ['DSet2_PCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Pull phase current limit for 2 point governor"],
  ['DSet2_PCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Pull phase current limit for 2 point governor"],
  ['DSet2_HCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Hold phase current limit for 2 point governor"],
  ['DSet2_HCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Hold phase current limit for 2 point governor"],
  ['DSet2_BLNGTH'       ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,10922500,'ns'   ,'conv_ns2ticks',"Duration of boost phase"],
  ['DSet2_PLNGTH'       ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,10922500,'ns'   ,'conv_ns2ticks',"Duration of pull phase"],
  ['DSet2_NOFBCYCL'     ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,255     , undef ,'conv_OneToOne',"Number of boost cycles, 0 if the boost phase is time controlled"],
  ['DSet3_BCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Boost phase current limit for 2 point governor"],
  ['DSet3_BCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Boost phase current limit for 2 point governor"],
  ['DSet3_PCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Pull phase current limits for 2 point governor"],
  ['DSet3_PCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Pull phase current limits for 2 point governor"],
  ['DSet3_HCURL'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Hold phase current limits for 2 point governor"],
  ['DSet3_HCURH'        ,'mandatory','ct_var'  ,'ta_none'    , undef    ,undef,undef   ,'mA'   ,'conv_mA2DAC'  ,"Hold phase current limits for 2 point governor"],
  ['DSet3_BLNGTH'       ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,10922500,'ns'   ,'conv_ns2ticks',"Duration of boost phase"],
  ['DSet3_PLNGTH'       ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,10922500,'ns'   ,'conv_ns2ticks',"Duration of pull phase"],
  ['DSet3_NOFBCYCL'     ,'mandatory','ct_var'  ,'ta_dram'    , undef    ,0    ,255     , undef ,'conv_OneToOne',"Number of boost cycles, 0 if the boost phase is time controlled"],
  # others:
  ['CurrCompResistance' ,'mandatory','ct_other','ta_none'    ,'if_none' ,undef,undef   ,'mOhm' ,'conv_mOhm2Ohm',"Resistance of shunt resistor (not used in microcode)"],
  ['CurrCompFilterLen'  ,'mandatory','ct_other','ta_none'    ,'if_none' ,167  ,5167    ,'ns'   ,'conv_ns2ticks',"Filtering time for the current feedback signal - 167ns"],
  ['CurrCompFilterType' ,'mandatory','ct_other','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_OneToOne',"Filter type for the current feedback signal"],
  ['GAINBOOST'          ,'mandatory','ct_other','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_gain'    ,"Gain of DiffAmp for injector current during the boost phase"],
  ['GAINHOLD'           ,'mandatory','ct_other','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_gain'    ,"Gain of DiffAmp for injector current during hold phase"],
  ['GAINPULL'           ,'mandatory','ct_other','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_gain'    ,"Gain of DiffAmp for injector current during pull phase"],
  ['DSetCtrl'           ,'mandatory','ct_other','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_dsetctrl',"DSetSel + Pull-Phase timing controlled by state signal?"],
  ['DevErrorDetect'     ,'optional' ,'ct_other','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_arbool'  ,"Enables/disables the detection and notification of development errors"],
  ['VersionInfoApi'     ,'optional' ,'ct_other','ta_none'    ,'if_none' ,undef,undef   , undef ,'conv_arbool'  ,"Enables/disables the GetVersionInfo() API"],
  ['MEASSMPL'           ,'optional' ,'ct_ignore',undef       ,undef     ,undef,undef   , undef , undef         ,undef], # configuration of this parameter will be ignored
  ['PRSMPL1'            ,'optional' ,'ct_ignore',undef       ,undef     ,undef,undef   , undef , undef         ,undef], # configuration of this parameter will be ignored
  ['PRSMPL2'            ,'optional' ,'ct_ignore',undef       ,undef     ,undef,undef   , undef , undef         ,undef], # configuration of this parameter will be ignored
  );

  ##################################################################
  # Array 2
  # Internal parameters, located as Constant/to CRAM
  # Target is also $cfg_ph->{LOC_PARA_IN}
  #
  # Additional columns:
  # UCTYPE => if located as microcode constant, is it uc_gain or uc_hex8 or uc_hex16 value? for uc_hex16, also _HI and _LO values (8 bit each) will be generated
  #

  ##################################################################
  # Runtime compensation values (*_OFS)
  #
  # ACTDLYHSBS_OFS = 1 + 1 = 2
  # Time from HS-on until timer is set to 0:
  #   BeginOfAct: 1
  #   BoostUp:    1
  # Time from expired timer until BS-on:
  #   BeginOfAct: 1
  #   BoostUp:    1
  # Minimum code runtime from HS-on to BS-on:
  #   BeginOfAct: 4
  #   BoostUp:    3
  #
  # ACTDLYLSHS_OFS = 0 + 2 = 2
  # Time from LS-on until timer is set to 0:   0
  # Time from expired timer until HS-on:       2
  # Minimum code runtime from LS-on to HS-on:  5
  #
  # CURRISEMIN_OFS = 10
  # Time from BS-on until timer is set to 0:   10
  # Current is checked the last time when the timer reaches EOC.
  # Worst case code runtime until current is checked the first time: 25
  #
  # DACTDLYBSHS_OFS = 4 + 1 = 5
  # Time from BS-off until timer is set to 0:   4
  # Time from expired timer until HS-off:       1
  # Minimum code runtime from BS-off to HS-off: 6
  #
  # DACTDLYHSLS_OFS = 4 + 1 = 5
  # Time from HS-off until timer is set to 0:
  #   FD1: 4
  #   FD2: 3
  # Time from expired timer until LS-off:
  #   FD1: 1
  #   FD2: 1
  # Minimum code runtime from HS-off to LS-off:
  #   FD1: 6
  #   FD2: 5
  #
  # FD1ACTMEASDLY_OFS = 3 + 2 = 5
  # Time from LS-on until timer is set to 0:   3
  # Time from expired timer until LS-off:      2
  # Minimum code runtime from LS-on to LS-off: 6
  #
  # FD1MEASDLY_OFS = 10 + 1 = 11
  # Time from LS-off until timer is set to 0:  10
  # Time from expired timer until LS-on:        1
  # Minimum code runtime from LS-off to LS-on: 13
  #
  # FD1MEASLSOFF_OFS = 4 + 1 = 5
  # Time from LS-off until timer is set to 0:  4
  # Time from expired timer until LS-on:       1
  # Minimum code runtime from LS-off to LS-on: 6
  #
  # FD2LNGTH_OFS = 16 + 2 + 1 = 19
  # Time from LS-off until timer is set to 0:  13 + 3 = 16
  # Inactive timer phase after reaching FD2ENDVSRCDELAY: 2
  # Time from expired timer until DCDC-on:               1
  #
  # FD2ENDVSRCDELAY = DACTDLYHSLS + 16 + 6 = DACTDLYHSLS + 22
  # HS-LS switch off delay:                     DACTDLYHSLS
  # Time from LS-off until timer is set to 0:   13 + 3 = 16
  # Time from expired timer to check of HS-Vsrc feedback: 6
  #
  # FD2LSOFF = STOP_OFS + DACTDLYHSLS + 3
  # Interrupt latency (reaction on edge of start signal): STOP_OFS
  # Code runtime until HS-off in interrupt service routine:      3
  # HS-LS switch off delay:                             ACTDLYHSLS
  #
  # MEASLNGTH_OFS = 19 + 5 = 24
  # Time from LS-off until timer is set to 0:      13 + 6 = 19
  # Time from expired timer until OA-output is switched off: 5
  #
  # TICOUNTER_OFS = 16 - 6 = 10
  # Time from LS-off until timer is stopped:            13 + 3 = 16
  # Delay between BS-on and injection duration timer is set to 0: 6
  #
  # DLYLSOFFCOMP_OFS = 5 + 1 = 6
  # Time from LS-off until timer is set to 0:                  5
  # Time from expired timer until offset comp. is switched on: 1
  #
  # MEASSMPL = STOP_OFS + DACTDLYHSLS + 33
  # Interrupt latency (reaction on edge of start signal): STOP_OFS
  # Code runtime until HS-off in interrupt service routine:      3
  # HS-LS switch off delay:                            DACTDLYHSLS
  # Time from LS-off until state signal is sampled:   13 + 17 = 30
  #
  # PRLNGTH = START_OFS + ACTDLYLSHS + PRLNGTH_OFS + x
  # Reaction delay on edge of start signal: START_OFS
  # Code runtime PRLNGTH_OFS:               49
  # Additional waiting time x < 4 ticks:    enable functional variant PRERUN_DELAYx
  # Additional waiting time x >= 4 ticks:   4 + PRLNGTH_EOC
  # LS-HS switch on delay:                  ACTDLYLSHS
  #
  # PRSMPL1 = START_OFS + PRSMPL1_OFS
  # Reaction delay on edge of start signal: START_OFS
  # Code runtime time PRSMPL1_OFS:          2
  #
  # PRSMPL2 = START_OFS + PRSMPL2_OFS
  # Reaction delay on edge of start signal: START_OFS
  # Code runtime time PRSMPL1_OFS:          38
  #
  # STRTLNGTHGAINSWITCH_OFS = 6 - 16 = -10
  # Injection duration: X = t(LS off) - t(BS on)
  # Delay between BS-on and injection duration timer is set to 0:         6
  # Time from end of injection (LS-off) until timer is stopped: 13 + 3 = 16

  my @parIntConst_a = (
  ['NAME'                       ,'SETVAL'  ,'TARGET'     ,'UCTYPE'    ,'INTERFACE'   ,'COMMENT'],
  # Runtime correction of timing parameters: _OFS and _MIN value are counted in code
  ['ACTDLYHSBS_MIN'             , 4        ,'ta_none'    , undef      , 'if_none'    ,"Minimum delay between HS-on and BS-on"],
  ['ACTDLYHSBS_OFS'             , 2        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for HS-on/BS-on delay"],
  ['ACTDLYLSHS_MIN'             , 5        ,'ta_none'    , undef      , 'if_none'    ,"Minimum delay between LS-on and HS-on"],
  ['ACTDLYLSHS_OFS'             , 2        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for LS-on/HS-on delay"],
  ['CURRISEMIN_OFS'             , 11       ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for CURRISEMIN"],
  ['DACTDLYBSHS_MIN'            , 6        ,'ta_none'    , undef      , 'if_none'    ,"Minimum delay between BS-off and HS-off"],
  ['DACTDLYBSHS_OFS'            , 5        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for BS-off/HS-off delay"],
  ['DACTDLYHSLS_MIN'            , 6        ,'ta_none'    , undef      , 'if_none'    ,"Minimum delay between HS-off and LS-off"],
  ['DACTDLYHSLS_OFS'            , 5        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for HS-off/LS-off delay"],
  ['FD1ACTMEASDLY_OFS'          , 5        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for FD1ACTMEASDLY"],
  ['FD1MEASDLY_OFS'             , 11       ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for FD1MEASDLY"],
  ['FD1MEASLSOFF_OFS'           , 5        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for FD1MEASLSOFF"],
  ['FD2LNGTH_OFS'               , 19       ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for FD2LNGTH"],
  ['FD2ENDVSRCDELAY_OFS'        , 22       ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for FD2DELAYENDVSRC"],
  ['FD2LSOFF_OFS'               , 3        ,'ta_none'    , undef      , 'if_none'    ,"Time from start deactive to LS off"],
  ['MEASLNGTH_OFS'              , 24       ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for MEASLNGTH"],
  ['DLYLSOFFCOMP_OFS'           , 6        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DLYLSOFFCOMP"],
  ['MEASSMPL_OFS'               , 33       ,'ta_none'    , undef      , 'if_none'    ,"Counted microcode instructions,delay of state sample for measurement"],
  ['PRLNGTH_OFS'                , 49       ,'ta_none'    , undef      , 'if_none'    ,"Execution time of PreRun until LS on"],
  ['PRSMPL1_OFS'                , 2        ,'ta_none'    , undef      , 'if_none'    ,"Counted microcode instructions,delay of state sample for data set select bit 1"],
  ['PRSMPL2_OFS'                , 38       ,'ta_none'    , undef      , 'if_none'    ,"Counted microcode instructions,delay of state sample for data set select bit 2"],
  ['START_OFS'                  , 3        ,'ta_none'    , undef      , 'if_none'    ,"Delay between activation of start signal and execution of first command"],
  ['STOP_OFS'                   , 3        ,'ta_none'    , undef      , 'if_none'    ,"Delay between deactivation of start signal and execution of first command"],
  ['STRTLNGTHGAINSWITCH_OFS'    , -10      ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for STRTLNGTHGAINSWITCH"],
  ['DSetX_PLNGTH_FD1SKIPVAR_OFS', 3        ,'ta_none'    , undef      , 'if_none'    ,"Additional Offset of EOC value for DSetX_PLNGTH, FD1SKIP=VARIABLE"],
  ['DSet0_BLNGTH_OFS'           , 1        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DSet0_BLNGTH"],
  ['DSet0_PLNGTH_OFS'           , 2        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DSet0_PLNGTH"],
  ['DSet1_BLNGTH_OFS'           , 1        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DSet1_BLNGTH"],
  ['DSet1_PLNGTH_OFS'           , 2        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DSet1_PLNGTH"],
  ['DSet2_BLNGTH_OFS'           , 1        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DSet2_BLNGTH"],
  ['DSet2_PLNGTH_OFS'           , 2        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DSet2_PLNGTH"],
  ['DSet3_BLNGTH_OFS'           , 1        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DSet3_BLNGTH"],
  ['DSet3_PLNGTH_OFS'           , 2        ,'ta_none'    , undef      , 'if_none'    ,"Offset of EOC value for DSet3_PLNGTH"],
  ['TICOUNTER_OFS'              , 10       ,'ta_ucdefine','uc_hex8'   , 'if_none'    ,"[Calculated] TiCounter runtime correction"],
  # Runtime correction of timing parameters: _EOC will be calculated, it is the corrected "End of count" value used by microcode
  ['ACTDLYHSBS_EOC'             , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for ACTDLYHSBS"],
  ['ACTDLYLSHS_EOC'             , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for ACTDLYLSHS"],
  ['CURRISEMIN_EOC'             , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for CURRISEMIN"],
  ['DACTDLYBSHS_EOC'            , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for DACTDLYBSHS"],
  ['DACTDLYHSLS_EOC'            , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for DACTDLYHSLS"],
  ['DACTDLYHSLS_FD2_EOC'        , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for DACTDLYHSLS_FD2"],
  ['FD1ACTMEASDLY_EOC'          , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for FD1ACTMEASDLY"],
  ['FD1MEASDLY_EOC'             , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for FD1MEASDLY"],
  ['FD1MEASLSOFF_EOC'           , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for FD1MEASLSOFF"],
  ['FD2LNGTH_EOC'               , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for FD2LNGTH"],
  ['MEASLNGTH_EOC'              , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for MEASLNGTH"],
  ['DLYLSOFFCOMP_EOC'           , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for DLYLSOFFCOMP"],
  ['PRLNGTH_EOC'                , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for PRLNGTH"],
  ['STRTLNGTHGAINSWITCH_EOC'    , undef    , undef       ,'uc_hex16'  , 'if_none'    ,"[Calculated] EOC value for STRTLNGTHGAINSWITCH"],
  ['FD2ENDVSRCDELAY_EOC'        , undef    , undef       ,'uc_hex8'   , 'if_none'    ,"[Calculated] EOC value for FD2DELAYENDVSRC"],
  # Calculated values which are not configurable, but have an interface:
  ['FD2LSOFF'                   , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Time from start deactive to LS off"],
  ['MEASSMPL'                   , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Time between activation of start signal and sampling of the state signal for measurement activation"],
  ['PRSMPL1'                    , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Time between activation of start signal and first sampling of the state signal for data set selection"],
  ['PRSMPL2'                    , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Time between activation of start signal and second sampling of the state signal for data set selection"],
  ['PRETIM'                     , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Prerun length in microseconds"],
  ['FD1ACTMEASDLY_TOLR'         , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of parameter FD1ACTMEASDLY"],
  ['FD1MEASDLY_TOLR'            , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of parameter FD1MEASDLY"],
  ['FD1MEASLSOFF_TOLR'          , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of parameter FD1MEASLSOFF"],
  ['FD2LNGTH_TOLR'              , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of parameter FD2LNGTH"],
  ['MEASLNGTH_TOLR'             , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of parameter MEASLNGTH"],
  ['IBOOSTMIN_TOLR'             , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member IBOOSTMIN"],
  ['IBOOSTMAX_TOLR'             , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member IBOOSTMAX"],
  ['IPULLMIN_TOLR'              , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member IPULLMIN"],
  ['IPULLMAX_TOLR'              , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member IPULLMAX"],
  ['IHOLDMIN_TOLR'              , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member IHOLDMIN"],
  ['IHOLDMAX_TOLR'              , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member IHOLDMAX"],
  ['TIBOOST_TOLR'               , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member TIBOOST"],
  ['TIPULL_TOLR'                , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] Tolerance of dataset member TIPULL"],
  # Calculated values which are not configurable, internal:
  ['DLYLSOFFCOMP'               , undef    ,undef        , undef      , undef        ,"[Calculated] Delay ls off to offset compensation on"],
  ['PDPSTM'                     , undef    ,undef        , undef      , undef        ,"[Calculated] PDPSTM value of microcode for pre run length check"],
  # Just generate the interface, the rest is done in c code:
  ['DIAG_ACT'                   , undef    , undef       , undef      , 'if_diagact' ,"The diagnosis activation status for the cylinders"],
  # Diag test id's:
  ['DIAG_TESTID_PREDIAG'        , 0x08     ,'ta_define'  ,'uc_hex8'   , 'if_none'    ,"Pre diagnosis error detected"],
  ['DIAG_TESTID_AUTODIAG'       , 0x10     ,'ta_define'  ,'uc_hex8'   , 'if_none'    ,"Auto diagnosis error detected"],
  ['DIAG_TESTID_BOOSTGRAD'      , 0x20     ,'ta_define'  ,'uc_hex8'   , 'if_none'    ,"BoostIn gradient too steep"],
  ['DIAG_TESTID_DCDC'           , 0x30     ,'ta_define'  ,'uc_hex8'   , 'if_none'    ,"DCDC current fault"],
  ['DIAG_TESTID_SCGND'          , 0x40     ,'ta_define'  ,'uc_hex8'   , 'if_none'    ,"Short circuit to ground detected"],
  ['DIAG_TESTID_SCBAT'          , 0x50     ,'ta_define'  ,'uc_hex8'   , 'if_none'    ,"Short circuit to battery detected"],
  ['DIAG_TESTID_SCHSLS'         , 0x60     ,'ta_define'  ,'uc_hex8'   , 'if_none'    ,"Short over load (HS-LS) detected"],
  ['DIAG_TESTID_OL'             , 0x70     ,'ta_define'  ,'uc_hex8'   , 'if_none'    ,"Open load detected"],
  # Parameters with fixed value:
  ['FD2ENDVSRCDELAY'            , 90       , undef       , undef      , 'if_none'    ,"Fixed delay between LS off in FD2 and end of actuation detection"], # 90 ticks = 15 us
  # Additional calculated current measurement stuff:
  ['RSHUNT_C_FACTOR'            , undef    ,'ta_cdefine' , undef      , 'if_none'    ,"[Calculated] CurrCompResistance * 1000"],
  ['GAINPULL_C_FACTOR'          , undef    ,'ta_cdefine' , undef      , 'if_none'    ,"[Calculated] GAINPULL * 1000"],
  ['GAINHOLD_C_FACTOR'          , undef    ,'ta_cdefine' , undef      , 'if_none'    ,"[Calculated] GAINHOLD * 1000"],
  ['GAINBOOST_C_FACTOR'         , undef    ,'ta_cdefine' , undef      , 'if_none'    ,"[Calculated] GAINBOOST * 1000"],
  ['GAINMEAS_C_FACTOR'          , undef    ,'ta_cdefine' , undef      , 'if_none'    ,"[Calculated] GAINMEAS * 1000"],
  ['GAINOFFCOMP_C_FACTOR'       , undef    ,'ta_cdefine' , undef      , 'if_none'    ,"[Calculated] GAINOFFCOMP * 1000"],
  ['PLNGTH_C_OFFSET'            , undef    ,'ta_cdefine' , undef      , 'if_none'    ,"[Calculated] Runtime compensation for EOC value DSetX_PLNGTH"],
  ['BLNGTH_C_OFFSET'            , undef    ,'ta_cdefine' , undef      , 'if_none'    ,"[Calculated] Runtime compensation for EOC value DSetX_BLNGTH"],
  ['COUNTER3_PRESCALER'         , 16       ,'ta_cdefine' , undef      , 'if_none'    ,"Prescaler for Timer 3"],
  ['COUNTER4_PRESCALER'         , 1        ,'ta_cdefine' , undef      , 'if_none'    ,"Prescaler for Timer 4"],
  ['TICOUNTER_CNT'              , 3        ,'ta_none'    , undef      , 'if_none'    ,"TICOUNTER uses counter 3 (for prescaler calculation)"],
  ['STRTLNGTHGAINSWITCH_CNT'    , 3        ,'ta_none'    , undef      , 'if_none'    ,"STRTLNGTHGAINSWITCH uses counter 3 (for prescaler calculation)"],
  ['GAINOFFCOMP'                , undef    ,'ta_ucdefine','uc_gain'   , 'if_none'    ,"[Calculated] Current amplification gain for offset compensation phase"],
  # Calculated and extended by HWConfig:
  ['BANK_INJ0'                  , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] For IoSigFsc interface: injector to BANK number assignment"],
  ['DEV_NUM_INJ0'               , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] For IoSigFsc interface: injector to DEV number assignment"],
  ['ALLINJ_BANK0'               , undef    ,'ta_cdefine' , undef      , 'if_config'  ,"[Calculated] For IoSigFsc interface: bitmasks for each bank e.g. bitX of bitmask = 1 -> injector X available on this bank"],
  # Set the UCTPYE only for:
  ['GAINMEAS'                   , undef    , undef       ,'uc_gain'   , undef        , undef],
  ['GAINBOOST'                  , undef    , undef       ,'uc_gain'   , undef        , undef],
  ['GAINHOLD'                   , undef    , undef       ,'uc_gain'   , undef        , undef],
  ['GAINPULL'                   , undef    , undef       ,'uc_gain'   , undef        , undef],
  ['FD1SKIP'                    , undef    , undef       ,'uc_hex8'   , undef        , undef],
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
  ['NAME'                       ,'SETVAL'  ,'TARGET'     ,'GRP'     ,'INTERFACE','DRAMHI'     ,'DRAMLO'     ,'COMMENT'],
  # Sequencer specific diag results / proc data / measurement data
  ['Seq0_DSetSel'               , 0        ,'ta_dram'    ,'Seq0'    , undef     , undef       , undef       ,"Seq0 DataSet select"],
  ['Seq0_ctAct'                 , 0        ,'ta_dram'    ,'Seq0'    , undef     , undef       , undef       ,"Seq0 Actuation counter"],
  ['Seq0_ctDiagInt'             , 0        ,'ta_dram'    ,'Seq0'    , undef     , undef       , undef       ,"Seq0 Diagnostic int counter"],
  ['Seq0_ctTst'                 , 0        ,'ta_dram'    ,'Seq0'    , undef     , undef       , undef       ,"Seq0 Test actuation counter"],
  ['Seq0_tiAct'                 , 0        ,'ta_dram'    ,'Seq0'    , undef     , undef       , undef       ,"Seq0 Sum of injection duration TiCounter"],
  ['Seq1_DSetSel'               , 0        ,'ta_dram'    ,'Seq1'    , undef     , undef       , undef       ,"Seq1 DataSet select"],
  ['Seq1_ctAct'                 , 0        ,'ta_dram'    ,'Seq1'    , undef     , undef       , undef       ,"Seq1 Actuation counter"],
  ['Seq1_ctDiagInt'             , 0        ,'ta_dram'    ,'Seq1'    , undef     , undef       , undef       ,"Seq1 Diagnostic int counter"],
  ['Seq1_ctTst'                 , 0        ,'ta_dram'    ,'Seq1'    , undef     , undef       , undef       ,"Seq1 Test actuation counter"],
  ['Seq1_tiAct'                 , 0        ,'ta_dram'    ,'Seq1'    , undef     , undef       , undef       ,"Seq1 Sum of injection duration TiCounter"],
  ['Seq0Diag_Status'            , 0        ,'ta_dram'    ,'Seq0Diag', undef     , undef       , undef       ,"Seq0 Diag Status word"],
  ['Seq0Diag_TestResult1'       , 0        ,'ta_dram'    ,'Seq0Diag', undef     , undef       , undef       ,"Seq0 Diag Timstamp 1"],
  ['Seq0Diag_TestResult2'       , 0        ,'ta_dram'    ,'Seq0Diag', undef     , undef       , undef       ,"Seq0 Diag Timstamp 2"],
  ['Seq0Diag_TestResult3'       , 0        ,'ta_dram'    ,'Seq0Diag', undef     , undef       , undef       ,"Seq0 Diag Timstamp 3"],
  ['Seq1Diag_Status'            , 0        ,'ta_dram'    ,'Seq1Diag', undef     , undef       , undef       ,"Seq1 Diag Status word"],
  ['Seq1Diag_TestResult1'       , 0        ,'ta_dram'    ,'Seq1Diag', undef     , undef       , undef       ,"Seq1 Diag Timstamp 1"],
  ['Seq1Diag_TestResult2'       , 0        ,'ta_dram'    ,'Seq1Diag', undef     , undef       , undef       ,"Seq1 Diag Timstamp 2"],
  ['Seq1Diag_TestResult3'       , 0        ,'ta_dram'    ,'Seq1Diag', undef     , undef       , undef       ,"Seq1 Diag Timstamp 3"],
  # Datasets compressed
  ['DSet0_BCURH_BCURL'          , 0        ,'ta_dram'    ,'DSet0'   ,'if_dset'  ,'DSet0_BCURH','DSet0_BCURL',"Boost phase current limits for 2 point governor"],
  ['DSet0_PCURH_PCURL'          , 0        ,'ta_dram'    ,'DSet0'   ,'if_dset'  ,'DSet0_PCURH','DSet0_PCURL',"Pull phase current limits for 2 point governor"],
  ['DSet0_HCURH_HCURL'          , 0        ,'ta_dram'    ,'DSet0'   ,'if_dset'  ,'DSet0_HCURH','DSet0_HCURL',"Hold phase current limits for 2 point governor"],
  ['DSet0_BLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet0'   ,'if_dset'  , undef       , undef       ,"Duration of boost phase"],
  ['DSet0_PLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet0'   ,'if_dset'  , undef       , undef       ,"Duration of pull phase"],
  ['DSet0_NOFBCYCL'             , 0        ,'ta_dram'    ,'DSet0'   ,'if_dset'  , undef       , undef       ,"Number of boost cycles, or 0 if the boost phase is time controlled"],
  ['DSet1_BCURH_BCURL'          , 0        ,'ta_dram'    ,'DSet1'   ,'if_dset'  ,'DSet1_BCURH','DSet1_BCURL',"Boost phase current limits for 2 point governor"],
  ['DSet1_PCURH_PCURL'          , 0        ,'ta_dram'    ,'DSet1'   ,'if_dset'  ,'DSet1_PCURH','DSet1_PCURL',"Pull phase current limits for 2 point governor"],
  ['DSet1_HCURH_HCURL'          , 0        ,'ta_dram'    ,'DSet1'   ,'if_dset'  ,'DSet1_HCURH','DSet1_HCURL',"Hold phase current limits for 2 point governor"],
  ['DSet1_BLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet1'   ,'if_dset'  , undef       , undef       ,"Duration of boost phase"],
  ['DSet1_PLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet1'   ,'if_dset'  , undef       , undef       ,"Duration of pull phase"],
  ['DSet1_NOFBCYCL'             , 0        ,'ta_dram'    ,'DSet1'   ,'if_dset'  , undef       , undef       ,"Number of boost cycles, or 0 if the boost phase is time controlled"],
  ['DSet2_BCURH_BCURL'          , 0        ,'ta_dram'    ,'DSet2'   ,'if_dset'  ,'DSet2_BCURH','DSet2_BCURL',"Boost phase current limits for 2 point governor"],
  ['DSet2_PCURH_PCURL'          , 0        ,'ta_dram'    ,'DSet2'   ,'if_dset'  ,'DSet2_PCURH','DSet2_PCURL',"Pull phase current limits for 2 point governor"],
  ['DSet2_HCURH_HCURL'          , 0        ,'ta_dram'    ,'DSet2'   ,'if_dset'  ,'DSet2_HCURH','DSet2_HCURL',"Hold phase current limits for 2 point governor"],
  ['DSet2_BLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet2'   ,'if_dset'  , undef       , undef       ,"Duration of boost phase"],
  ['DSet2_PLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet2'   ,'if_dset'  , undef       , undef       ,"Duration of pull phase"],
  ['DSet2_NOFBCYCL'             , 0        ,'ta_dram'    ,'DSet2'   ,'if_dset'  , undef       , undef       ,"Number of boost cycles, or 0 if the boost phase is time controlled"],
  ['DSet3_BCURH_BCURL'          , 0        ,'ta_dram'    ,'DSet3'   ,'if_dset'  ,'DSet3_BCURH','DSet3_BCURL',"Boost phase current limits for 2 point governor"],
  ['DSet3_PCURH_PCURL'          , 0        ,'ta_dram'    ,'DSet3'   ,'if_dset'  ,'DSet3_PCURH','DSet3_PCURL',"Pull phase current limits for 2 point governor"],
  ['DSet3_HCURH_HCURL'          , 0        ,'ta_dram'    ,'DSet3'   ,'if_dset'  ,'DSet3_HCURH','DSet3_HCURL',"Hold phase current limits for 2 point governor"],
  ['DSet3_BLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet3'   ,'if_dset'  , undef       , undef       ,"Duration of boost phase"],
  ['DSet3_PLNGTH_EOC'           , 0        ,'ta_dram'    ,'DSet3'   ,'if_dset'  , undef       , undef       ,"Duration of pull phase"],
  ['DSet3_NOFBCYCL'             , 0        ,'ta_dram'    ,'DSet3'   ,'if_dset'  , undef       , undef       ,"Number of boost cycles, or 0 if the boost phase is time controlled"],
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
  ['NAME'                 , 'CSTRUCTP'        , 'CTYPEP', 'CNAMEP'       , 'CSTRUCTH'       , 'CTYPEH', 'CNAMEH'          ],
  ['DSet0_BCURH'          , 'xDatasetPhys_tst', 'sint32', 'iBoostMax_s32', 'xDatasetHex_tst', 'uint16', 'iBoostMaxMin_u16'],
  ['DSet0_BCURL'          , 'xDatasetPhys_tst', 'sint32', 'iBoostMin_s32', 'xDatasetHex_tst', 'uint16', 'iBoostMaxMin_u16'],
  ['DSet0_PCURH'          , 'xDatasetPhys_tst', 'sint32', 'iPullMax_s32' , 'xDatasetHex_tst', 'uint16', 'iPullMaxMin_u16' ],
  ['DSet0_PCURL'          , 'xDatasetPhys_tst', 'sint32', 'iPullMin_s32' , 'xDatasetHex_tst', 'uint16', 'iPullMaxMin_u16' ],
  ['DSet0_HCURH'          , 'xDatasetPhys_tst', 'sint32', 'iHoldMax_s32' , 'xDatasetHex_tst', 'uint16', 'iHoldMaxMin_u16' ],
  ['DSet0_HCURL'          , 'xDatasetPhys_tst', 'sint32', 'iHoldMin_s32' , 'xDatasetHex_tst', 'uint16', 'iHoldMaxMin_u16' ],
  ['DSet0_BLNGTH_EOC'     , 'xDatasetPhys_tst', 'uint32', 'tiBoost_u32'  , 'xDatasetHex_tst', 'uint16', 'tiBoost_u16'     ],
  ['DSet0_PLNGTH_EOC'     , 'xDatasetPhys_tst', 'uint32', 'tiPull_u32'   , 'xDatasetHex_tst', 'uint16', 'tiPull_u16'      ],
  ['DSet0_NOFBCYCL'       , 'xDatasetPhys_tst', 'uint8' , 'numBoost_u8'  , 'xDatasetHex_tst', 'uint16', 'numBoost_u16'    ],
  ['Seq0Diag_Status'      ,  undef            ,  undef  ,  undef         , 'xDiagData_tst'  , 'uint16', 'stTestAct_u16'   ],
  ['Seq0Diag_TestResult1' ,  undef            ,  undef  ,  undef         , 'xDiagData_tst'  , 'uint16', 'xTestResult1_u16'],
  ['Seq0Diag_TestResult2' ,  undef            ,  undef  ,  undef         , 'xDiagData_tst'  , 'uint16', 'xTestResult2_u16'],
  ['Seq0Diag_TestResult3' ,  undef            ,  undef  ,  undef         , 'xDiagData_tst'  , 'uint16', 'xTestResult3_u16'],
  );

  #################################################################
  # create $cfg_ph->{LOC_PARA_IN} hash from @parInt*_a and @parConf_a
  # the tables are splitted for better readabilty
  # if we had one big table we would have a lot of "undef"s
  my $column_pa;
  foreach my $parm_pa (\@parConf_a,\@parIntDRAM_a,\@parIntCStruct_a,\@parIntConst_a)
  {
    $column_pa = undef;
    foreach my $row_pa (@{$parm_pa})
    {
      if   (! defined $column_pa) { $column_pa = $row_pa } # fetch head line = row 0 for column names
      else { for my $i (1..@{$column_pa}-1)                # process row 1..n
             { $cfg_ph->{'LOC_PARA_IN'}{$row_pa->[0]}{$column_pa->[$i]} = $row_pa->[$i] if defined $row_pa->[$i] }
           }
    }
  }
}

####################################################################################################
#
# ProcessConfigSet
#
# This routine is called once per config set and does all the rba_IoExtFscInjS processing including
# the generation of C code, microcode and pushdata, which will be stored in $out_ph
#
# In this and each sub function:
# $inp_ph is our input => conf hash by EcucValues files and push data by other modules
# $cfg_ph is our database with all configuration data, it includes bank and injector information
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
  DecodeHWConfig                ($inp_ph, $cfg_ph); # Generate number of banks, number of draminsts, etc., must be first!
  DecodeParameters              ($inp_ph, $cfg_ph); # Decode all parameters from config and check if values are valid
  DecodeInterrupts              ($inp_ph, $cfg_ph); # Decode interrupt settings from config

  #-------------------------------------------------------------------------------------------
  # Call diagnosis submodule
  #-------------------------------------------------------------------------------------------
  SubmoduleDiag                 ($inp_ph, $cfg_ph, $out_ph); # Generate code + push data for diagnosis

  #-------------------------------------------------------------------------------------------
  # Process the config
  #-------------------------------------------------------------------------------------------
  ProcessParameters             ($cfg_ph); # Do special things, e.g. set functional variants or relocate from eMGS dataram to coderam
  ProcessParaMeas               ($cfg_ph); # The same as above, for measurement parameters
  LocateParameters              ($cfg_ph); # *Locator* all changes to LOC_PARA_IN should be done at this point

  #-------------------------------------------------------------------------------------------
  # Generate code
  #-------------------------------------------------------------------------------------------
  GenerateUCodeHWConfig         ($cfg_ph, $out_ph); # Generate microcode leadin with powerstage definition
  GenerateUCodeParameters       ($cfg_ph, $out_ph); # Generate microcode leadin with constants and dram adresses
  GenerateCInfoArrays           ($cfg_ph, $out_ph); # Generate c code with bank,injector,draminstance information
  GenerateCInterfaces           ($cfg_ph, $out_ph); # Generate c code for IoSigFsc interfaces
  GenerateCParameterInfo        ($cfg_ph, $out_ph); # Generate c code for parameter structure (used by interfaces)
  GenerateCDRamStructs          ($cfg_ph, $out_ph); # Generate c code structs for using dram groups (used by interfaces)
  GenerateCDRamInitArrays       ($cfg_ph, $out_ph); # Generate c code to init dram at startup via SPI
  GenerateCCommonDefines        ($cfg_ph, $out_ph); # Generate c code defines, e.g. NUM_BANKS or NUM_DRAMINSTS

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
  GeneratePushDataFlags         ($cfg_ph);
  GeneratePushDataHWConfig      ($cfg_ph);
  GeneratePushDataMethods       ($cfg_ph);
  GeneratePushDataCodeDefines   ($cfg_ph);
  GeneratePushDataDcdc          ($cfg_ph);
}

####################################################################################################
#
# DecodeHWConfig
#
# This routine is called once per config set and takes $inp_ph as input, fills $cfg_ph
# with bank and injector array, assigns dram instances to channels
#
####################################################################################################
sub DecodeHWConfig
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];

  # Init the output values
  $cfg_ph->{NUM_DEVS}          = 0;
  $cfg_ph->{NUM_BANKS}         = 0;
  $cfg_ph->{NUM_INJECTORS}     = 0;
  $cfg_ph->{NUM_DRAMINSTS}     = 0;
  $cfg_ph->{NUM_USED_CHANNELS} = 0;
  $cfg_ph->{CFG_BANK}          = [];
  $cfg_ph->{CFG_INJECTOR}      = [];
  $cfg_ph->{CFG_USED_CHANNEL}  = {};

  ###########################################################
  # Sort HwConf by bank number
  my @sequencers_a = @{ $inp_ph->{rba_IoExtFscInjS_HwConf} };
  my %sequencers_h;
  foreach my $seq_ph ( @sequencers_a )
  {
    my $numBank_s = GetNumFromConfTerm( $seq_ph, "rba_IoExtFscInjS_HwConfBank", "Bank" );

    if (exists $sequencers_h{$numBank_s})
    {
      rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                          "# Tag rba_IoExtFscInjS_HwConfBank:\n".
                          "# Bank ".$numBank_s." defined more than once\n".
                          "# Please make sure, that bank numbers are unique!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
    }
    else
    {
      $sequencers_h{$numBank_s} = $seq_ph;
      $cfg_ph->{NUM_BANK}++;
    }
  }
  ###########################################################
  # Check bank number are continuous
  for (my $numBank_s = 0; $numBank_s < $cfg_ph->{NUM_BANK}; $numBank_s++ )
  {
    if (not defined $sequencers_h{$numBank_s})
    {
      rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                          "# Tag rba_IoExtFscInjS_HwConfBank:\n".
                          "# Bank ".$numBank_s." not defined\n".
                          "# Bank numbers have to be continuous!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
    }
  }

  ###########################################################
  # Filling CFG_BANK, Outer loop: banks
  foreach my $numBank_s (sort (keys (%sequencers_h)))
  {
    my $seq_ph = $sequencers_h{$numBank_s};
    my $devchseq_s  = $seq_ph->{"rba_IoExtFscInjS_HwConf__KEY"}{content};

    # Check if this bank is not yet occupied
    if ( defined($cfg_ph->{CFG_BANK}[$numBank_s]{"DEVCHSEQ"}) )
    {
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                         "# Conflict in configuration of \"rba_IoExtFscInjS_HwConf__KEY\".\n".
                         "# The bank number \"$numBank_s\" has been assigned to different sequencers:\n".
                         "# 1. To ".$cfg_ph->{CFG_BANK}[$numBank_s]{"DEVCHSEQ"}."\n".
                         "# 2. To $devchseq_s\n".
                         "# All sequencers must have unique bank numbers!\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                        );
    }

    # Build separate dev ch seq strings
    $devchseq_s =~ m/DEV(\d{1})CH(\d{1})SEQ(\d{1})/;
    my $dev_s   =  $1;
    my $ch_s    =  $2;
    my $seq_s   =  $3;
    my $devch_s =  "DEV".$dev_s."CH".$ch_s;

    # Calculate number of devices
    if ( ($dev_s + 1) > $cfg_ph->{NUM_DEVS} ) { $cfg_ph->{NUM_DEVS} = ($dev_s + 1) };

    # Constraint by c function rba_IoExtFscDosVlv_GetCErr
    if ( $cfg_ph->{NUM_DEVS} > $cfg_ph->{MAX_DEVS} )
    {
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                         "# There is a maximum of $cfg_ph->{MAX_DEVS} devices supported,\n".
                         "# but at least $cfg_ph->{NUM_DEVS} devices are defined!\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                        );
    }

    ####################################################################
    # Filling CFG_USED_CHANNEL, define a DRAMINST_IDX index for each new channel
    if ( !exists($cfg_ph->{CFG_USED_CHANNEL}{$devch_s}) )
    {
      # init
      $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DEV"}              = $dev_s;
      $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"CH"}               = $ch_s;
      $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DEVCH"}            = $devch_s;
      $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_IDX"}     = $cfg_ph->{NUM_DRAMINSTS};
      $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"BANKSEQ0"}         = -1; # invalid bank number
      $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"BANKSEQ1"}         = -1; # invalid bank number

      # The "DRamInstance reference sequencer":
      # We need to know at least one sequencer which runs FscInjS on this channel
      # If there are 2 FscInjS sequencers on this channel, we take just anyone of them
      # But we need to avoid to address a wrong sequencer on the right channel ;)
      $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"REFSEQ"} = $seq_s;
      # Note: there is only one DRAM data for both sequencers of one channel
      # The REFSEQ defines which sequencer is used to communicate the DRAM data of the Channel
      $cfg_ph->{NUM_DRAMINSTS}++;

      # We also count the channels, used by InjS
      $cfg_ph->{NUM_USED_CHANNELS}++;
    }
    # remember which sequencers are used in this channel
    $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"BANKSEQ".$seq_s} = $numBank_s;

    # Check if this sequencer is not occupied by a different bank
    foreach my $checkbanknum_s (0..@{$cfg_ph->{CFG_BANK}}-1)
    {
      if ( defined($cfg_ph->{CFG_BANK}[$checkbanknum_s]{"DEVCHSEQ"})
               && ($cfg_ph->{CFG_BANK}[$checkbanknum_s]{"DEVCHSEQ"} eq $devchseq_s) )
      {
        rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                           "# The ressource $devchseq_s has been allocated twice!\n".
                           "# 1. by Bank number $checkbanknum_s\n".
                           "# 2. by Bank number $numBank_s\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                          );
      }
    }

    # Bank is valid -> store information in bank array
    $cfg_ph->{CFG_BANK}[$numBank_s]{"DEVCHSEQ"} = $devchseq_s;
    $cfg_ph->{CFG_BANK}[$numBank_s]{"DEVCH"}    = $devch_s;
    $cfg_ph->{CFG_BANK}[$numBank_s]{"NUM"}      = $numBank_s;
    $cfg_ph->{CFG_BANK}[$numBank_s]{"DEV"}      = $dev_s;
    $cfg_ph->{CFG_BANK}[$numBank_s]{"CH" }      = $ch_s;
    $cfg_ph->{CFG_BANK}[$numBank_s]{"SEQ"}      = $seq_s;
    $cfg_ph->{CFG_BANK}[$numBank_s]{"DRAMINST_IDX"} = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_IDX"};

    ###########################################################
    # Sort HwConfSignal by signal number
    my @signals_a = @{ $seq_ph->{rba_IoExtFscInjS_HwConfSignal} };
    my %signals_h;
    foreach my $sig_ph (@signals_a)
    {
      my $idxSigConf_s = GetNumFromConfTerm ( $sig_ph, "rba_IoExtFscInjS_HwConfSignal__KEY",  "INJS" );
      if (exists $signals_h{$idxSigConf_s})
      {
        rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                            "# Tag rba_IoExtFscInjS_HwConfSignal__KEY:\n".
                            "# INJS".$idxSigConf_s." defined more than once\n".
                            "# Please make sure, that signal numbers are unique!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
      }
      else
      {
          $signals_h{$idxSigConf_s} = $sig_ph;
      }
    }

    ###########################################################
    # Filling CFG_BANK, Inner loop: signals = injectors
    my $idxSigBank_s  = 0;
    # Important: Sort numerically! SIGNAL_0 must be the lowest INJS signal on this bank and
    #            SIGNAL_x the highest, where x = the number of signals on this bank!
    #            C-code of diagnosis relies on that!
    foreach my $idxSigTotal_s (sort { $a <=> $b } keys (%signals_h))
    {
      my $sig_ph = $signals_h{$idxSigTotal_s};

      my ($lsType_s,$lsNum_s) = SplitConfTerm      ( $sig_ph, "rba_IoExtFscInjS_HwConfSignalLSFet","LS" );
      my ($hsType_s,$hsNum_s) = SplitConfTerm      ( $sig_ph, "rba_IoExtFscInjS_HwConfSignalHSFet","HS" );
      my ($bsType_s,$bsNum_s) = SplitConfTerm      ( $sig_ph, "rba_IoExtFscInjS_HwConfSignalBSFet","HS","LS" );
      my $start_s             = GetNumFromConfTerm ( $sig_ph, "rba_IoExtFscInjS_HwConfSignalStart","Start" );
      my $dac_s               = GetNumFromConfTerm ( $sig_ph, "rba_IoExtFscInjS_HwConfSignalSense","VSENSE" );
      my $oaOut_s             = $sig_ph->{rba_IoExtFscInjS_HwConfSignalAOut}{content};
      my $flagNum_s           = $sig_ph->{rba_IoExtFscInjS_HwConfSignalState}{content}; # SRV checks valid range

      # make sure the state signal for this bank is present
      if (not defined $flagNum_s)
      {
        rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
               "# Tag HwConfSignalState is mandatory but is missing for bank $numBank_s!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
      }

      # check oa out signal
      if (defined $oaOut_s && not $oaOut_s =~ s/^OA//i)
      {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
               "# Tag HwConfSignalAOut has to be in format OA1..OAn!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
      }

      # Search one DCDCx signal for this bank in linked signals
      my $dcdcSig_s = undef;
      my $lnkSig_pa = $sig_ph->{rba_IoExtFscInjS_HwConfSignalLnkSig};
      if (ref $lnkSig_pa eq "ARRAY")
      {
        foreach my $lnkSig_ph (@{$lnkSig_pa})
        {
          my $lnkSig_s = $lnkSig_ph->{content};
          if ($lnkSig_s =~ /^dcdc\d+$/i)
          {
            $dcdcSig_s = $lnkSig_s if not defined $dcdcSig_s;
            if ($dcdcSig_s ne $lnkSig_s)
            {
              rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                     "# There is more than one DCDCx signal in HwConfSignalLnkSig for bank $numBank_s!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
            }
          }
        }
      }

      if (not defined $dcdcSig_s)
      {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                 "# There is no DCDCx signal in HwConfSignalLnkSig for bank $numBank_s!\n".
                 "# Setting a DCDCx signal for each INJSx signal is mandatory! \n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
      }

      my $ls_s = $lsType_s.$lsNum_s;
      my $hs_s = $hsType_s.$hsNum_s;
      my $bs_s = $bsType_s.$bsNum_s;

      # Fill the signal specific parameters for each signal:
      $cfg_ph->{CFG_BANK}[$numBank_s]{"LS_".$idxSigBank_s} = $ls_s;
      $cfg_ph->{CFG_BANK}[$numBank_s]{"LSNUM_".$idxSigBank_s} = $lsNum_s;
      $cfg_ph->{CFG_BANK}[$numBank_s]{"LSTYPE_".$idxSigBank_s} = $lsType_s;
      $cfg_ph->{CFG_BANK}[$numBank_s]{"SIGNAL_".$idxSigBank_s} = $idxSigTotal_s;
      $cfg_ph->{CFG_BANK}[$numBank_s]{"START_".$idxSigBank_s } = $start_s;

      # Take the first signal on a bank as reference for the bank specific parameters...
      if ($idxSigBank_s == 0)
      {
        $cfg_ph->{CFG_BANK}[$numBank_s]{"HSTYPE"} = $hsType_s;
        $cfg_ph->{CFG_BANK}[$numBank_s]{"HSNUM"} = $hsNum_s;
        $cfg_ph->{CFG_BANK}[$numBank_s]{"HS"} = $hs_s;
        $cfg_ph->{CFG_BANK}[$numBank_s]{"BSTYPE"} = $bsType_s;
        $cfg_ph->{CFG_BANK}[$numBank_s]{"BSNUM"} = $bsNum_s;
        $cfg_ph->{CFG_BANK}[$numBank_s]{"BS"} = $bs_s;
        $cfg_ph->{CFG_BANK}[$numBank_s]{"DAC"} = $dac_s;
        $cfg_ph->{CFG_BANK}[$numBank_s]{"STATE"} = $flagNum_s;
        $cfg_ph->{CFG_BANK}[$numBank_s]{"AOUT"} = $oaOut_s;
        $cfg_ph->{CFG_BANK}[$numBank_s]{"DCDCSIG"} = $dcdcSig_s
      }
      # ...and check if all further signals of the same bank use the same settings!
      else
      {
        if (    (           $hs_s ne $cfg_ph->{CFG_BANK}[$numBank_s]{"HS"}                  )
             || (           $bs_s ne $cfg_ph->{CFG_BANK}[$numBank_s]{"BS"}                  )
             || (          $dac_s ne $cfg_ph->{CFG_BANK}[$numBank_s]{"DAC"}                 )
             || (      $flagNum_s ne $cfg_ph->{CFG_BANK}[$numBank_s]{"STATE"}               )
             || (      $dcdcSig_s ne $cfg_ph->{CFG_BANK}[$numBank_s]{"DCDCSIG"}             )
             || ( ! defined $oaOut_s &&     defined $cfg_ph->{CFG_BANK}[$numBank_s]{"AOUT"} )
             || (   defined $oaOut_s &&   ! defined $cfg_ph->{CFG_BANK}[$numBank_s]{"AOUT"} )
             || (   defined $oaOut_s && $oaOut_s ne $cfg_ph->{CFG_BANK}[$numBank_s]{"AOUT"} )
           )
        {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                             "# In rba_IoExtFscInjS_HwConfSignal structure:\n".
                             "# All signals of a rba_IoExtFscInjS_HwConf instance must use the same settings for   \n".
                             "# - Battery Highside    (rba_IoExtFscInjS_HwConfSignalHSFet) \n".
                             "# - Booster Highside    (rba_IoExtFscInjS_HwConfSignalBSFet) \n".
                             "# - Current sense input (rba_IoExtFscInjS_HwConfSignalSense) \n".
                             "# - State signal        (rba_IoExtFscInjS_HwConfSignalState) \n".
                             "# - Analog output       (rba_IoExtFscInjS_HwConfSignalAOut)  \n".
                             "# - Dcdc signal         (rba_IoExtFscInjS_HwConfSignalLnkSig)\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                            );
        }
        # Check that all signals of the bank are configured monotonically increasing!
        if ($cfg_ph->{CFG_BANK}[$numBank_s]{"SIGNAL_".($idxSigBank_s - 1)} != ($idxSigTotal_s - 1))
        {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                             "# All signals on a bank should be monotonically increasing\n".
                             "#     Allowed: Bank0 = INJS0,INJS1  Bank1 = INJS2,INJS3 \n".
                             "# Not allowed: Bank0 = INJS0,INJS2  Bank1 = INJS1,INJS3 \n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                            );
        }
      }

      # Check if correct DAC is used
      my $whatDACshouldbe_s = (($cfg_ph->{CFG_BANK}[$numBank_s]{"CH"}-1)) * $cfg_ph->{SEQ_PER_CH} + $cfg_ph->{CFG_BANK}[$numBank_s]{"SEQ"} + 1;
      if ( $whatDACshouldbe_s != $cfg_ph->{CFG_BANK}[$numBank_s]{"DAC"} )
      {
        rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                           "# In tag rba_IoExtFscInjS_HwConfSignalSense for $devchseq_s:\n".
                           "# FscInjs does not support free assignment of the SENSE input!\n".
                           "# The number of the SENSE is assigned by hardware to the channel/sequencer!\n".
                           "# For sequencer ".$cfg_ph->{CFG_BANK}[$numBank_s]{"SEQ"}." of channel ".$cfg_ph->{CFG_BANK}[$numBank_s]{"CH"}.
                           " the SENSE must be ".$whatDACshouldbe_s.", but you configured ".$cfg_ph->{CFG_BANK}[$numBank_s]{"DAC"}."!\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                          );
      }
      $idxSigBank_s++;
    } # foreach

    # check if this bank has not more signals than MAX_SIG_PER_BANK
    if ( $idxSigBank_s > $cfg_ph->{MAX_SIG_PER_BANK} )
    {
      rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                          "# In bank ".$numBank_s." there are ".$idxSigBank_s." signals defined.\n".
                          "# DGDI-s microcode only supports ".$cfg_ph->{MAX_SIG_PER_BANK}." signals per bank!\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                        );
    }

    $cfg_ph->{CFG_BANK}[$numBank_s]{"NUMINJ"} = $idxSigBank_s;
    $numBank_s ++;
    $cfg_ph->{NUM_BANKS} ++;
  }

  # Copy DCDCSIG to CFG_USED_CHANNEL and generate FAULTCURRFBK name
  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    my $devch_s = $cfg_ph->{CFG_BANK}[$idxBank_s]{DEVCH};
    my $dcdcSig_s = $cfg_ph->{CFG_BANK}[$idxBank_s]{DCDCSIG};
    my $comReqName_s = $cfg_ph->{COMP_CC} . "_FaultCurrentFbk_" . $dcdcSig_s;

    # Check, that both sequencers on the same channel use the same Dcdc signal
    if (not defined $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DCDCSIG"})
    {
      $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DCDCSIG"} = $dcdcSig_s;
    }
    if ( $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DCDCSIG"} ne $dcdcSig_s)
    {
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GeneratePushDataDcdc()\n".
                                     "# Two different Dcdc signals configured on $devch_s!\n".
                                     "# Dcdc signal should be the same on the whole device.\n".
                                     "# Please use at least the same Dcdc signal for both sequencers on a channel.\n".
                                     "# This is a restriction of the microcode.\n", $cfg_ph->{AAA_CFGSET_SUFFIX});
    }

    # Store the name channel-wise in CFG_USED_CHANNEL, used in microcode substitution later
    $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"FAULTCURRFBK"} = $comReqName_s;
  }

  ######################################################################
  # Convert CFG_BANK to CFG_INJECTOR (same information, just other view)
  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    foreach my $i (0..($cfg_ph->{MAX_SIG_PER_BANK})-1)
    {
      if ( exists( $cfg_ph->{CFG_BANK}[$idxBank_s]{"SIGNAL_".$i} ) )
      {
        my $signum_s = $cfg_ph->{CFG_BANK}[$idxBank_s]{"SIGNAL_".$i};
        # Check that all signals are only used once over all banks!
        if (defined $cfg_ph->{CFG_INJECTOR}[ $signum_s ])
        {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                             "# Signal $signum_s on bank $idxBank_s is already defined on a different bank.\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                            );
        }
        $cfg_ph->{CFG_INJECTOR}[ $signum_s ] =
                                       {  "BANK"      => $cfg_ph->{CFG_BANK}[$idxBank_s]{"NUM"},
                                          "DEV"       => $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEV"},
                                          "CH"        => $cfg_ph->{CFG_BANK}[$idxBank_s]{"CH"},
                                          "SEQ"       => $cfg_ph->{CFG_BANK}[$idxBank_s]{"SEQ"},
                                          "DEVCH"     => $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCH"},
                                          "DEVCHSEQ"  => $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"},
                                          "HS"        => $cfg_ph->{CFG_BANK}[$idxBank_s]{"HS"},
                                          "HSNUM"     => $cfg_ph->{CFG_BANK}[$idxBank_s]{"HSNUM"},
                                          "HSTYPE"    => $cfg_ph->{CFG_BANK}[$idxBank_s]{"HSTYPE"},
                                          "BS"        => $cfg_ph->{CFG_BANK}[$idxBank_s]{"BS"},
                                          "BSNUM"     => $cfg_ph->{CFG_BANK}[$idxBank_s]{"BSNUM"},
                                          "BSTYPE"    => $cfg_ph->{CFG_BANK}[$idxBank_s]{"BSTYPE"},
                                          "LS"        => $cfg_ph->{CFG_BANK}[$idxBank_s]{"LS_".$i},
                                          "LSNUM"     => $cfg_ph->{CFG_BANK}[$idxBank_s]{"LSNUM_".$i},
                                          "LSTYPE"    => $cfg_ph->{CFG_BANK}[$idxBank_s]{"LSTYPE_".$i},
                                          "START"     => $cfg_ph->{CFG_BANK}[$idxBank_s]{"START_".$i},
                                          "SIGNAL"    => "$i",
                                    };
        $cfg_ph->{NUM_INJECTORS}++;
      }
    }
  }

  # For each signal, we have to store the bitposition in start register, to be used by ACT interface
  # Also store the mask for the whole channel, to be sure not to overwrite QCV and DCDC bits ;)
  for (my $i = 0; $i < $cfg_ph->{NUM_INJECTORS}; $i++)
  {
    # Sequencer 0: Start1..Start8 = Bit 0..7 ; Sequencer 1: Start1..Start8 = Bit 8..15
    my $bitpos_s = ($cfg_ph->{CFG_INJECTOR}[$i]{"START"} - 1) + (8 * $cfg_ph->{CFG_INJECTOR}[$i]{"SEQ"});
    $cfg_ph->{CFG_INJECTOR}[$i]{"STARTREG_BITPOS"} = $bitpos_s;

    # copy the index in the used channel info to injector info; used by act interface
    # will also use "sort keys" (devch) later, so the index is the same
    my $j = 0;
    foreach my $devch_s ( sort keys %{$cfg_ph->{CFG_USED_CHANNEL}} )
    {
      $cfg_ph->{CFG_INJECTOR}[$i]{"USED_CHANNEL_IDX"} = $j if ( $cfg_ph->{CFG_INJECTOR}[$i]{"DEVCH"} eq $devch_s );
      $j++
    }

    # Remember bitmask of all injectors of the whole channel for channel info array
    my $bitmask_s = (1 << $bitpos_s);
    $cfg_ph->{CFG_USED_CHANNEL}{$cfg_ph->{CFG_INJECTOR}[$i]{"DEVCH"}}{STARTREG_BITMASK} |= $bitmask_s;
  }

  ######################################################################
  # Generate constants for HAL interface (-> complex driver): injector to BANK number and DEV number assignment
  foreach my $idxInjector_s (0..($cfg_ph->{NUM_INJECTORS})-1)
  {
    my $bank_ph = $cfg_ph->{LOC_PARA_IN}{"BANK_INJ".$idxInjector_s} = {};
    my $dev_ph = $cfg_ph->{LOC_PARA_IN}{"DEV_NUM_INJ".$idxInjector_s} = {};
    $bank_ph->{SETVAL}=$cfg_ph->{CFG_INJECTOR}[$idxInjector_s]{"BANK"};
    $bank_ph->{INTERFACE}='if_config';
    $bank_ph->{TARGET}='ta_cdefine';
    $dev_ph->{SETVAL}=$cfg_ph->{CFG_INJECTOR}[$idxInjector_s]{"DEV"};
    $dev_ph->{INTERFACE}='if_config';
    $dev_ph->{TARGET}='ta_cdefine';
  }
  # Generate constants for HAL interface (-> complex driver):
  # bitmasks for each bank e.g. bitX of bitmask = 1: injector X available on this bank
  foreach my $idxBank_s (0..($cfg_ph->{NUM_BANKS})-1)
  {
    my $mask_ph = $cfg_ph->{LOC_PARA_IN}{"ALLINJ_BANK".$idxBank_s} = {};
    my $bitmask_s = 0;
    foreach my $idxSignal_s (0..($cfg_ph->{MAX_SIG_PER_BANK})-1)
    {
      if (defined ($cfg_ph->{CFG_BANK}[$idxBank_s]{"SIGNAL_".$idxSignal_s}))
      {
        $bitmask_s |= (1 << ($cfg_ph->{CFG_BANK}[$idxBank_s]{"SIGNAL_".$idxSignal_s}));
      }
    }
    $mask_ph->{SETVAL}=sprintf("0x%02x",$bitmask_s);
    $mask_ph->{INTERFACE}='if_config';
    $mask_ph->{TARGET}='ta_cdefine';
  }


  ######################################################################
  # Check that all bank numbers are continuous and start at 0
  if( !defined ($cfg_ph->{CFG_BANK}[0]) || @{$cfg_ph->{CFG_BANK}} != $cfg_ph->{NUM_BANKS} )
  {
    rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                        "# Bank numbers do not start at zero OR not all banks defined\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
  }

  ######################################################################
  # Check that all signal (injector) numbers are continuous and start at 0
  if( !defined ($cfg_ph->{CFG_INJECTOR}[0]) || @{$cfg_ph->{CFG_INJECTOR}} != $cfg_ph->{NUM_INJECTORS} ) {
    rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                        "# Signal numbers do not start at zero OR not all signals defined\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
  }

  ######################################################################
  # Check that amount of signal (injector) is not too high
  if( $cfg_ph->{NUM_INJECTORS} > $cfg_ph->{MAX_SIG_TOTAL} ) {
    rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeHWConfig()\n".
                        "# There are $cfg_ph->{NUM_INJECTORS} signals defined, but we support only $cfg_ph->{MAX_SIG_TOTAL} signals\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
  }

  ######################################################################
  # It is not allowed to mix different HS / BS diode setups on the same channel!
  # Supporting both setups on the same channel would mean to add conditional jumps to microcode
  # -> timing would change and RAM usage would increase, which is critical for InjS
  my %lsboostDevch_s;
  # first, search all channels with LS predriver for BS FET (LS->BS)
  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    if ($cfg_ph->{CFG_BANK}[$idxBank_s]{"BSTYPE"} eq "LS")
    {
      $lsboostDevch_s {$cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCH"}} = 1;
    }
  }
  # now check if we have LS->BS and HS->BS on the same channel -> if we find one, exit
  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    if ( $cfg_ph->{CFG_BANK}[$idxBank_s]{"BSTYPE"} ne "LS"
        && defined($lsboostDevch_s {$cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCH"}}) )
    {
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                         "# The configuration of at least one bank defines to use LS predriver\n".
                         "# for BS FET. For those banks, the HS diodes are connected in a\n".
                         "# different way, so we need a special microcode variant for diagnosis\n".
                         "# and measurement. The microcode of two InjS instances is shared in\n".
                         "# a channel and this is why it is not supported to mix this bank type\n".
                         "# (LS predriver -> BS FET) with a normal one (HS predriver -> BS FET).\n".
                         "# Hint: Check in rba_IoSigFsc, which BSFET setting contain \"LSx\".\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                        );
    }
  }

  ######################################################################
  # Check that each bank with >= 3 injectors has a strong hs bias current source
  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    # check if configuration is allowed
    if ( $cfg_ph->{CFG_BANK}[$idxBank_s]{"NUMINJ"} >= 3 )
    {
      # Strong Bias is only available to hs2 and hs4 - make sure that not a wrong hs is configured!
      if ( ($cfg_ph->{CFG_BANK}[$idxBank_s]{"BS"} ne "HS2") && ($cfg_ph->{CFG_BANK}[$idxBank_s]{"BS"} ne "HS4") )
      {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeHWConfig()\n".
                             "# In sequencer ".$cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"}.":\n".
                             "# The Booster highside ".$cfg_ph->{CFG_BANK}[$idxBank_s]{"BS"}." is supposed to have a Strong Bias Source,\n".
                             "# but Strong Bias is only available for HS2 and HS4!\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                            );
      }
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

  #############################################################################
  # Collect configuration data from different locations and handle them at once
  my %confDataInput_h;
  # Group 'Para'
  if (exists($inp_ph->{rba_IoExtFscInjS_Para}))
  {
    foreach my $singlePara_ph ( @{ $inp_ph->{rba_IoExtFscInjS_Para} } )
    {
       if (defined $singlePara_ph->{'rba_IoExtFscInjS_ParaValue'}{'content'})
       {
         $confDataInput_h {$singlePara_ph->{'rba_IoExtFscInjS_Para__KEY'}{'content'}} =
         { 'SETVAL' => $singlePara_ph->{'rba_IoExtFscInjS_ParaValue'}{'content'},
           'CBFUNC'   => $singlePara_ph->{'rba_IoExtFscInjS_ParaCallbackFunction'}{'content'},
           'CBHEADER' => $singlePara_ph->{'rba_IoExtFscInjS_ParaCallbackHeaderfile'}{'content'},
           'CATEGORY' => $singlePara_ph->{'rba_IoExtFscInjS_ParaCategory'}{'content'} };
       }
    }
  }
  # Group 'MeasPara'
  if (exists($inp_ph->{rba_IoExtFscInjS_MeasPara}))
  {
    foreach my $singleMeasPara_ph ( @{ $inp_ph->{rba_IoExtFscInjS_MeasPara} } )
    {
       if (defined $singleMeasPara_ph->{'rba_IoExtFscInjS_MeasParaValue'}{'content'})
       {
         $confDataInput_h {$singleMeasPara_ph->{'rba_IoExtFscInjS_MeasPara__KEY'}{'content'}} =
         { 'SETVAL' => $singleMeasPara_ph->{'rba_IoExtFscInjS_MeasParaValue'}{'content'},
           'CBFUNC'   => $singleMeasPara_ph->{'rba_IoExtFscInjS_MeasParaCallbackFunction'}{'content'},
           'CBHEADER' => $singleMeasPara_ph->{'rba_IoExtFscInjS_MeasParaCallbackHeaderfile'}{'content'},
           'CATEGORY' => $singleMeasPara_ph->{'rba_IoExtFscInjS_MeasParaCategory'}{'content'} };
       }
    }
  }
  # Group 'DSet'
  if (exists($inp_ph->{rba_IoExtFscInjS_DSet}))
  {
    foreach my $dSet_ph ( @{ $inp_ph->{rba_IoExtFscInjS_DSet} } )
    {
      my $dSetPrefix_s = $dSet_ph->{'rba_IoExtFscInjS_DSet__KEY'}{'content'};
      my $dSetCBFUNC_s = $dSet_ph->{'rba_IoExtFscInjS_DSetCallbackFunction'}{'content'};
      my $dSetCBHEADER_s = $dSet_ph->{'rba_IoExtFscInjS_DSetCallbackHeaderfile'}{'content'};
      my $dSetCATEGORY_s = $dSet_ph->{'rba_IoExtFscInjS_DSetCategory'}{'content'};
      $dSetPrefix_s =~ s/(DSet)?(\d+)/DSet$2/i; # add some tolerance
      foreach my $dSetPara_ph ( @{ $dSet_ph->{ rba_IoExtFscInjS_DSetPara} } )
      {
         if (defined $dSetPara_ph->{'rba_IoExtFscInjS_DSetParaValue'}{'content'})
         {
           $confDataInput_h {$dSetPrefix_s . "_" . $dSetPara_ph->{'rba_IoExtFscInjS_DSetPara__KEY'}{'content'}} =
           { 'SETVAL' => $dSetPara_ph->{'rba_IoExtFscInjS_DSetParaValue'}{'content'},
             'CBFUNC'   => $dSetCBFUNC_s,
             'CBHEADER' => $dSetCBHEADER_s,
             'CATEGORY' => $dSetCATEGORY_s };
          }
      }
    }
  }
  # Single parameters
  $confDataInput_h {'CurrCompResistance'}   = {'SETVAL'=>$inp_ph->{rba_IoExtFscInjS_CurrComp}{rba_IoExtFscInjS_CurrCompResistance}{content}};
  $confDataInput_h {'CurrCompFilterLen'}    = {'SETVAL'=>$inp_ph->{rba_IoExtFscInjS_CurrComp}{rba_IoExtFscInjS_CurrCompFilterLen}{content}};
  $confDataInput_h {'CurrCompFilterType'}   = {'SETVAL'=>$inp_ph->{rba_IoExtFscInjS_CurrComp}{rba_IoExtFscInjS_CurrCompFilterType}{content}};
  $confDataInput_h {'GAINBOOST'}            = {'SETVAL'=>$inp_ph->{rba_IoExtFscInjS_CurrComp}{rba_IoExtFscInjS_CurrCompGainBoost}{content}};
  $confDataInput_h {'GAINPULL'}             = {'SETVAL'=>$inp_ph->{rba_IoExtFscInjS_CurrComp}{rba_IoExtFscInjS_CurrCompGainPull}{content}};
  $confDataInput_h {'GAINHOLD'}             = {'SETVAL'=>$inp_ph->{rba_IoExtFscInjS_CurrComp}{rba_IoExtFscInjS_CurrCompGainHold}{content}};
  $confDataInput_h {'DSetCtrl'}             = {'SETVAL'=>$inp_ph->{rba_IoExtFscInjS_DSetCtrl}{content}};
  $confDataInput_h {'DevErrorDetect'}       = {'SETVAL'=>$inp_ph->{rba_IoExtFscInjS_General}{rba_IoExtFscInjS_DevErrorDetect}{content}};
  $confDataInput_h {'VersionInfoApi'}       = {'SETVAL'=>$inp_ph->{rba_IoExtFscInjS_General}{rba_IoExtFscInjS_VersionInfoApi}{content}};

  # Set importance of measurment parameters to 'optional' depending on MEASMODE
  my $paraOpt_ph =
  {
    'VCC' =>  ['DIFFAMPATT','HP1FREQ','HP1AMP','HP1OFFS','HP2FREQ','HP2OFFS'],
    'NONE' => ['DIFFAMPATT','HP1FREQ','HP1AMP','HP1OFFS','HP2FREQ','HP2OFFS','MEASLNGTH','STRTLNGTHGAINSWITCH','OA1SEL','OA2SEL','OA3SEL','OAGAIN1','OAGAIN2','KEEPOAON','GAINMEAS']
  };
  my $para_pa = $paraOpt_ph->{$confDataInput_h{MEASMODE}->{SETVAL}};
  if ( defined $para_pa )
  {
    foreach my $measParaOpt_s (@{$para_pa})
    {
      $cfg_ph->{LOC_PARA_IN}{$measParaOpt_s}{IMPORTANCE} = 'optional';
    }
  }

  #############################################################################
  # Check each configured value
  foreach my $confDataInputName_s (keys %confDataInput_h)
  {
      my $confDataInput_ph      = $confDataInput_h      {$confDataInputName_s}; # actual configuration
      my $confDataCheck_ph      = $cfg_ph->{LOC_PARA_IN}{$confDataInputName_s}; # reference configuration for check

      if (!defined ($confDataCheck_ph))
      {
        rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                        "# Configuration of parameter $confDataInputName_s is not possible, parameter is unknown!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
      }
      else
      {
          my $category_s = $confDataInput_ph->{CATEGORY};
          my $conftype_s = $confDataCheck_ph->{CONFTYPE};
          my $target_s = undef;

          # copy category to parameter hash, we need this information, if target eq 'ta_none'
          $confDataCheck_ph->{CATEGORY} = $category_s;

          # if we have no CONFTYPE, this thing is not configurable at all.. exit!
          if (!defined $conftype_s)
          {
             rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeParameters()\n".
                                            "# It is not possible to configure parameter $confDataInputName_s!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
          }
          else
          {
            ### check case CONSTANT ###
            if ($conftype_s eq 'ct_const')
            {
              if (!defined $category_s)
              {
                rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                "# Parameter $confDataInputName_s has no category, please set category to CONSTANT!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
              }
              elsif ($category_s eq "CONSTANT")
              {
                # use ta_define to have ta_ucdefine + ta_cdefine for getvar interface!
                $target_s = 'ta_define';
              }
              else
              {
                rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                "# It is not possible to set parameter $confDataInputName_s to category VARIABLE!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
              }
            }
            ### check case VARIABLE ###
            elsif ($conftype_s eq 'ct_var')
            {
              if (!defined $category_s)
              {
                rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                "# Parameter $confDataInputName_s has no category, please set category to VARIABLE!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
              }
              elsif ($category_s eq "VARIABLE")
              {
                # use ta_dram to allocate in dram and for getvar interface!
                $target_s = 'ta_dram';
              }
              else
              {
                rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                "# It is not possible to set parameter $confDataInputName_s to category CONSTANT!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
              }
            }
            ### check case CONST OR VARIABLE ###
            elsif ($conftype_s eq 'ct_varconst')
            {
              if (!defined $category_s)
              {
                rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeParameters()\n".
                                                "# Parameter $confDataInputName_s has no category, please set category to VARIABLE or CONST!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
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

          # only overwrite if not predefined!
          if (!defined $confDataCheck_ph->{TARGET}){ $confDataCheck_ph->{TARGET} = $target_s; }

          # check static min / max values
          if (  (defined ($confDataCheck_ph->{MINVAL}) && $confDataInput_ph->{SETVAL} < $confDataCheck_ph->{MINVAL})
             || (defined ($confDataCheck_ph->{MAXVAL}) && $confDataInput_ph->{SETVAL} > $confDataCheck_ph->{MAXVAL}) )
          {
             rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeParameters()\n".
                                "# Parameter $confDataInputName_s of value $confDataInput_ph->{SETVAL} is not within limits\n".
                                "# Min: $confDataCheck_ph->{MINVAL}\n".
                                "# Max: $confDataCheck_ph->{MAXVAL}\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                                );
          }

          # copy the configured value
          $confDataCheck_ph->{IMPORTANCE} = 'found';
          $confDataCheck_ph->{SETVAL} = $confDataInput_ph->{SETVAL};

          # default values for callbacks:
          $confDataCheck_ph->{CBFUNC} = $cfg_ph->{CFG_NULL_PTR};
          $confDataCheck_ph->{CBHEADER} = "";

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
                $confDataCheck_ph->{CBFUNC} = $confDataInput_ph->{CBFUNC};
                $confDataCheck_ph->{CBHEADER} = $confDataInput_ph->{CBHEADER};
              }
              else
              {
                 rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeParameters()\n".
                                    "# In configuration of parameter $confDataInputName_s:\n".
                                    "# Either CallbackFunction tag or CallbackHeaderfile tag is an empty string!\n".
                                    "# Please remove configuration of theses tags if not needed!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
              }
          }
      }
  }

  #############################################################################
  # Check if there are unconfigured mandatory values
  my @confDataMissing;
  foreach my $confDataCheckName_s (keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    my $imp_s = $cfg_ph->{LOC_PARA_IN}{$confDataCheckName_s}{IMPORTANCE};
    # all mandatory should now be 'found'
    if ( defined $imp_s && $imp_s eq 'mandatory')
    {
      push (@confDataMissing, $confDataCheckName_s . "->" . $cfg_ph->{LOC_PARA_IN}{$confDataCheckName_s}{COMMENT});
    }
  }
  if (@confDataMissing)
  {
     rba_IoExtFscInjS_EcucProc::Exit("# ERROR in DecodeParameters()\n".
                        "# The following parameters are mandatory, but missing:\n".
                        "# ".join ("\n# ", @confDataMissing)."\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
  }

  #######################################################################
  # Parameters are parsed as valid, now set functional variants
  my $dsetctrl_s = $cfg_ph->{LOC_PARA_IN}{DSetCtrl}{SETVAL};
  if ( defined $dsetctrl_s )
  {
    if ($dsetctrl_s eq "STATE")
    {
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_DATASET_BY_STATE"} = "ENABLE";
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_HOLD_BY_STATE"} = "ENABLE";
    }
    else
    {
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_DATASET_BY_STATE"} = "DISABLE";
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_HOLD_BY_STATE"} = "DISABLE";
    }
  }
  my $bhsen_s = $cfg_ph->{LOC_PARA_IN}{BHSEN}{SETVAL};
  if ( defined ( $bhsen_s )  )
  {
    if ( $bhsen_s == 1 )
    {
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_BOOSTDOWN_HSOFF"} = "DISABLE";
    }
    else
    {
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_BOOSTDOWN_HSOFF"} = "ENABLE";
    }
  }

  #######################################################################
  # Convert all parameters using {UNIT}
  # We need to convert these parameters first since they are necessary to convert
  # current values with unit [mA]. It's ok to convert them twice.
  my @paraPrio = ('CurrCompResistance',
                  'GAINBOOST',
                  'GAINHOLD',
                  'GAINPULL',);

  # Loop over all parameters, parameters with name from @paraPrio are converted first
  foreach my $paraInputName_s ((@paraPrio, keys %{$cfg_ph->{LOC_PARA_IN}}))
  {
    # Get reference to parameter description hash
    my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};

    # We only convert parameters with a value
    my $setValue_s = $paraIn_ph->{SETVAL};
    next if (!defined $setValue_s);

    # If no conversion is given, we use 'conv_OneToOne'
    my $conv_s = $paraIn_ph->{CONV};
    if (not defined $conv_s) {$conv_s = 'conv_OneToOne'; $paraIn_ph->{CONV} = $conv_s};

    # Convert phys value to code value
    my $codeValue_s = ConvPhysToCodeValue ($cfg_ph, $paraInputName_s, $setValue_s, $conv_s);

    # Convert code value back to phys value to see the effects of conversion
    my $backValue_s = ConvCodeToPhysValue ($cfg_ph, $paraInputName_s, $codeValue_s, $conv_s);

    ###########################
    # Generate history string
    # Re-construct the source for {HISTORY}
    my $source_s = undef;
    $source_s = "Config value"   if (    defined $paraIn_ph->{IMPORTANCE});
    $source_s = "Internal value" if (not defined $paraIn_ph->{IMPORTANCE});

    # Get the unit of the parameter for {HISTORY}
    my $unit_s = $paraIn_ph->{UNIT};
    if (! defined $unit_s) { $unit_s = "" }
    $paraIn_ph->{HISTORY} = "[DecodePar] $source_s $setValue_s $unit_s";
    if (IsNumeric($codeValue_s) && IsNumeric($setValue_s) && IsNumeric($backValue_s))
    {
      # Convert code value to hex if value is numeric
      my $codeValueHex_s = sprintf ("0x%04x",$codeValue_s);
      $paraIn_ph->{HISTORY} .= " => $codeValue_s = $codeValueHex_s";
      # Give information about possible rounding problems
      if ($setValue_s != $backValue_s)
      {
        $paraIn_ph->{HISTORY} .= " ( = ".$backValue_s." ".$unit_s." )";
      }
    }
    else
    {
      # there should be no rounding problem since value is not numeric
      $paraIn_ph->{HISTORY} .= " => ".$codeValue_s;
    }
    # End of history string
    ###########################

    # Save results
    $paraIn_ph->{INTVAL} = $codeValue_s;
  }
  # End of Convert
  #######################################################################
}

####################################################################################################
#
# DecodeInterrupts
#
# This routine:
# - is called once per config set and takes $inp_ph as input
# - just copies the interrupt configuration conf data to FscSrv conf data
#
####################################################################################################
sub DecodeInterrupts
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];

  #######################################################################
  # interrupt config: copy directly to SRV pushdata
  my $int_pa = $inp_ph->{rba_IoExtFscInjS_Interrupt};

  if (defined ($int_pa))
  {
    my @interrupt_a = @{ $int_pa };

    foreach my $int_ph ( @interrupt_a )
    {
      my $name_s = $int_ph->{rba_IoExtFscInjS_Interrupt__KEY}{content};
      my $header_s = $int_ph->{rba_IoExtFscInjS_InterruptCallbackHeaderfile}{content};
      my $callback_s = $int_ph->{rba_IoExtFscInjS_InterruptCallbackFunction}{content};
      if ( !defined ($header_s)   || $header_s    eq "" ||
           !defined ($callback_s) || $callback_s  eq ""    )
      {
        rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in DecodeConfigInterrupts()\n".
                            "# In configuration of parameter $name_s:\n".
                            "# Either CALLBACK_FUNCTION tag or CALLBACK_HEADERFILE tag is empty! This cannot work!\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                          );
      }
      foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
      {
        # same config for all sequencers
        my $devchseq_s = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"};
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

  #######################################################################
  # FD2HSON = 1 is not supported anymore; was removed in requirements
  if ( $cfg_ph->{LOC_PARA_IN}{FD2HSON}{INTVAL} == 1 )
  {
    rba_IoExtFscInjS_EcucProc::Exit( "# Configuration error\n".
                        "# FD2HSON = 1 is not supported.\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                      );
  }
  #######################################################################

  #######################################################################
  # FD1SKIP: we remove Freehweeling or Fastdecay code, if not needed
  if ( $cfg_ph->{LOC_PARA_IN}{FD1SKIP}{CATEGORY} eq 'CONSTANT' )
  {
    if ( $cfg_ph->{LOC_PARA_IN}{FD1SKIP}{INTVAL} == 1 )
    {
      $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_FDTOHOLD"} = "DISABLE";
      $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_FWTOHOLD"} = "ENABLE";
    }
    else
    {
      $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_FDTOHOLD"} = "ENABLE";
      $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_FWTOHOLD"} = "DISABLE";
    }
  }
  else
  {
      $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_FDTOHOLD"} = "ENABLE";
      $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_FWTOHOLD"} = "ENABLE";
  }
  #######################################################################

  #######################################################################
  # Runtime compensation for EOC values of DSetX
  foreach my $paraInputName_s (keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    # Correct the PLNGTH_OFS: add ACTDLYHSBS and DACTDLYHSLS, since pull time
    # is defined by: "start signal low" to "low side off in FD1"
    # Also add delay DSetX_PLNGTH_FD1SKIPVAR_OFS, if FD1SKIP is variable
    if ($paraInputName_s =~ /DSet\d+_PLNGTH_OFS/)
    {
      my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};
      $paraIn_ph->{INTVAL} += $cfg_ph->{LOC_PARA_IN}{ACTDLYHSBS}{INTVAL};
      $paraIn_ph->{INTVAL} += $cfg_ph->{LOC_PARA_IN}{DACTDLYHSLS}{INTVAL};
      if ( $cfg_ph->{LOC_PARA_IN}{FD1SKIP}{CATEGORY} eq 'VARIABLE' )
      {
        $paraIn_ph->{INTVAL} += $cfg_ph->{LOC_PARA_IN}{DSetX_PLNGTH_FD1SKIPVAR_OFS}{INTVAL};
      }
      $paraIn_ph->{HISTORY}  = sprintf("[DSetX_PLNGTH_OFS] Add ACTDLYHSBS + DACTDLYHSLS (+ CheckFD1Skip?) %d ticks -> %d ticks",
                                          $paraIn_ph->{SETVAL},
                                          $paraIn_ph->{INTVAL});
    }
    # Generate values for C-Defines
    $cfg_ph->{LOC_PARA_IN}{"BLNGTH_C_OFFSET"}{INTVAL} = ($cfg_ph->{LOC_PARA_IN}{"DSet0_BLNGTH_OFS"}{INTVAL});
    $cfg_ph->{LOC_PARA_IN}{"PLNGTH_C_OFFSET"}{INTVAL} = ($cfg_ph->{LOC_PARA_IN}{"DSet0_PLNGTH_OFS"}{INTVAL});
  }
  #######################################################################

  #######################################################################
  # Reason for this check: if the start signal gets active before the BS/HS Vsrc threshold could
  # be set to PD level, the PD-min timer must prevent the execution of prediagnosis
  if ( $cfg_ph->{LOC_PARA_IN}{"PRLNGTH"}{SETVAL} + $cfg_ph->{LOC_PARA_IN}{"FD2LNGTH"}{SETVAL}
     > $cfg_ph->{LOC_PARA_IN}{"PDPSTM"}{SETVAL} )
  {
    rba_IoExtFscInjS_EcucProc::Exit( "# Configuration error\n".
       "# PRLNGTH + FD2LNGTH must be less than PDMintimAct\n".
       "# PDMintimAct: ".$cfg_ph->{LOC_PARA_IN}{"PDPSTM"}{SETVAL}." ns\n".
       "# FD2LNGTH: ".$cfg_ph->{LOC_PARA_IN}{"FD2LNGTH"}{SETVAL}." ns\n".
       "# PRLNGTH: ".$cfg_ph->{LOC_PARA_IN}{"PRLNGTH"}{SETVAL}." ns\n" );
  }
  #######################################################################

  #######################################################################
  # Put two 8 bit dram values to one 16 bit dram location
  # e.g. for dataset currents
  # Loop over all parameters, search for DRAMHI, DRAMLO
  foreach my $paraInputName_s (keys %{$cfg_ph->{LOC_PARA_IN}})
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
      foreach my $key_s ('HISTORY','UNIT','CONV','SETVAL')
      {
        $paraIn_ph->{$key_s} = $paraInHi_ph->{$key_s}."/".$paraInLo_ph ->{$key_s}
      }

      # Copy callback info
      foreach my $key_s ('CBFUNC','CBHEADER')
      {
        $paraIn_ph->{$key_s} = $paraInHi_ph->{$key_s}
      }

      # Compress and write new value
      $paraIn_ph->{'INTVAL'} = (($paraInHi_ph->{'INTVAL'} & 0xFF) << 8)
                                | ($paraInLo_ph->{'INTVAL'} & 0xFF);

      $paraIn_ph->{'TARGET'} = 'ta_dram';
    }
  }
  # End two 8 bit to one 16 bit relocation
  #######################################################################

  #######################################################################
  # Distribute DSETSEL to different banks
  my @dSetSelBank_a;

  # Calculate bitmasks and number of bits
  my $maskDSBankSignals_s = (2 ** $cfg_ph->{BITS_PER_DSETSEL_INJ}) - 1;
  my $numBitsDSBankSignals_s = $cfg_ph->{BITS_PER_DSETSEL_INJ};
  my $numBitsDSAllInj_s = $cfg_ph->{BITS_PER_DSETSEL_CONF};

  # DSETSEL holds all cylinders
  # but we have to split it apart for each sequencer, as each sequencer has max. $cfg_ph->{MAX_SIG_PER_BANK} signals
  my $dSetSelAll_s = $cfg_ph->{LOC_PARA_IN}{DSETSEL}{INTVAL};

  # Convert hex to decimal, if needed
  if ($dSetSelAll_s =~ /0x(\d+)/) { $dSetSelAll_s = hex ($1); }

  for ( my $i = 0; $i < $cfg_ph->{NUM_INJECTORS} ; $i++ )
  {
    my $idxRelNum_s = $cfg_ph->{CFG_INJECTOR}[$i]{"SIGNAL"};  # relative number of the injector in the bank
    my $idxBank_s   = $cfg_ph->{CFG_INJECTOR}[$i]{"BANK"};    # bank number
    my $idxSeq_s    = $cfg_ph->{CFG_INJECTOR}[$i]{"SEQ"};     # sequencer number
    my $devch_s     = $cfg_ph->{CFG_INJECTOR}[$i]{"DEVCH"};   # devch string

    # Get the injectors dataset selector bits from the code word: 4bits per injector
    my $dSetSelInj_s  = ( $dSetSelAll_s >> ($i*$numBitsDSAllInj_s) );

    # The dataset selector must not be greater than 3 (=2bits) as microcode only supports $cfg_ph->{MAX_SIG_PER_BANK} datasets
    $dSetSelInj_s &= $maskDSBankSignals_s;

    # Encode the new dataset selector bits in the Microcode compatible format
    $dSetSelInj_s  = $dSetSelInj_s << ($idxRelNum_s*$numBitsDSBankSignals_s);

    ################################
    # Generate bank specific DSETSEL
    # If it is still a single value we have to replace it with devch specific value-hash
    if ( ref $cfg_ph->{LOC_PARA_IN}{"Seq".$idxSeq_s."_DSetSel"}{INTVAL} ne 'HASH' )
    {
      delete $cfg_ph->{LOC_PARA_IN}{"Seq".$idxSeq_s."_DSetSel"}{INTVAL};
      $cfg_ph->{LOC_PARA_IN}{"Seq".$idxSeq_s."_DSetSel"}{INTVAL} = {};
    }
    # If this is the first time write, init bitfield with 0
    if (!defined $cfg_ph->{LOC_PARA_IN}{"Seq".$idxSeq_s."_DSetSel"}{INTVAL}{$devch_s})
    {
      $cfg_ph->{LOC_PARA_IN}{"Seq".$idxSeq_s."_DSetSel"}{INTVAL}{$devch_s} = 0;
    }
    # And finally, generate the value
    $dSetSelBank_a[$idxBank_s] = ($cfg_ph->{LOC_PARA_IN}{"Seq".$idxSeq_s."_DSetSel"}{INTVAL}{$devch_s} |= $dSetSelInj_s);
  }

  foreach my $idxSeq_s (0..1)
  {
    # Write history string ...
    my $history_s =  sprintf ("[DSetSel] all injectors 0x%08x", $dSetSelAll_s);
    foreach my $idxBank_s (0..$#dSetSelBank_a)
    {
      $history_s .= sprintf ("; Bank%d",$idxBank_s);
      foreach my $idxSig_s (0..$cfg_ph->{MAX_SIG_PER_BANK}-1)
      {
        $history_s .= sprintf (" Sig%d=>%d",$idxSig_s,(($dSetSelBank_a[$idxBank_s] >> ($idxSig_s * $numBitsDSBankSignals_s)) & $maskDSBankSignals_s));
      }
    }
    # ... will be overwritten several times but the final one is the one with all information
    $cfg_ph->{LOC_PARA_IN}{"Seq".$idxSeq_s."_DSetSel"}{HISTORY} = $history_s;
  }
  # End DSETSEL
  #######################################################################

  #######################################################################
  # Offset compensation gain
  # Search the biggest gain value and set it as offset compensation gain value
  my $maxGain_s = 0;
  # Loop over all parameters
  foreach my $paraInputName_s (keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    # Get reference to parameter description hash
    my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};

    if ( defined ($paraIn_ph->{CONV}) && $paraIn_ph->{CONV} eq 'conv_gain' )
    {
      if (defined ($paraIn_ph->{INTVAL})
                && $paraIn_ph->{INTVAL} > $maxGain_s)
      {
          $maxGain_s = $paraIn_ph->{INTVAL};
      }
    }
  }
  $cfg_ph->{LOC_PARA_IN}{GAINOFFCOMP}{INTVAL} = $maxGain_s;
  # End offset compensation gain
  #######################################################################

  #######################################################################
  # Delay between LS off and offset compensation on for VCC
  # We need the maximal time of all LS disable windows
  # Disable window should be the same for all LS in a ECU, but to be sure..
  my $maxDsblWinLs_s = 0;
  foreach my $idxInjector_s (0..($cfg_ph->{NUM_INJECTORS})-1)
  {
    my $dsblWinLs_s = $cfg_ph->{CFG_INJECTOR}[$idxInjector_s]{DSBLWINLS};
    if ( not defined $dsblWinLs_s )
    {
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR in ProcessParameters()\n".
                                     "# Lowside " . $cfg_ph->{CFG_INJECTOR}[$idxInjector_s]{LS} . " does not have a disable window. \n".
                                     "# This is mandatory and needed to calculate the time between LS off and offset compensation on (stoc on). \n".
                                     "# Hint: LS disable windows are configured with rba_IoExtFscInjS_DiagSetAdFdbkDsblWin.\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
    }
    $maxDsblWinLs_s = $dsblWinLs_s if ($maxDsblWinLs_s < $dsblWinLs_s);
  }
  if ( 0 == $maxDsblWinLs_s )
  {
    rba_IoExtFscInjS_EcucProc::Exit("# ERROR in ProcessParameters()\n".
                                   "# The max value of LS disable windows is used as delay between LS off and offset compensation on (stoc on).\n".
                                   "# This value is zero, which should not occur. Are disable window lengths set for all low sides?\n".
                                   "# Hint: LS disable windows are configured with rba_IoExtFscInjS_DiagSetAdFdbkDsblWin.\n" );
  }
  my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{DLYLSOFFCOMP};
  $paraIn_ph->{SETVAL} = $maxDsblWinLs_s;
  $paraIn_ph->{INTVAL} = ConvPhysToCodeValue($cfg_ph,"DLYLSOFFCOMP",$maxDsblWinLs_s,"conv_ns2ticks");
  $paraIn_ph->{HISTORY}  = sprintf("[DlyLSOffComp] MaxDsblWinLs %d ns", $maxDsblWinLs_s);
  $paraIn_ph->{TARGET}   = 'ta_ucdefine';
  # End delay between LS off and offset compensation
  #######################################################################

  #######################################################################
  # Distribute resistance         + gain          to uCode
  #  and      (resistance * 1000) + (gain * 1000) to c-code
  foreach my $paraInputName_s (keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    # Get reference to parameter description hash
    my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};

    if ( defined ($paraIn_ph->{CONV}) && $paraIn_ph->{CONV} eq 'conv_gain' && defined ($paraIn_ph->{INTVAL}) )
    {
      # put normal gain value to microcode
      $paraIn_ph->{TARGET} = 'ta_ucdefine';

      # put gain value with factor 1000 to c-code
      $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_C_FACTOR"}{INTVAL} = ($paraIn_ph->{INTVAL} * 1000);
      $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_C_FACTOR"}{TARGET} = 'ta_cdefine';
    }
    if ( $paraInputName_s eq 'CurrCompResistance' )
    {
      # put resistance value with factor 1000 to c-code
      $cfg_ph->{LOC_PARA_IN}{"RSHUNT_C_FACTOR"}{INTVAL} = ($paraIn_ph->{INTVAL} * 1000);
      $cfg_ph->{LOC_PARA_IN}{"RSHUNT_C_FACTOR"}{TARGET} = 'ta_cdefine';
    }
  }
  #######################################################################

  #######################################################################
  # Calculate tolerances of FscInjS parameters
  my $timeTolr_s     = rba_IoExtFscSrv_Library::TicksTolr_ns(1);
  my $boostCurTolr_s = rba_IoExtFscSrv_Library::DacTolr_mA( $cfg_ph->{LOC_PARA_IN}{CurrCompResistance}{INTVAL},
                                                            $cfg_ph->{LOC_PARA_IN}{GAINBOOST}{INTVAL} );
  my $pullCurTolr_s  = rba_IoExtFscSrv_Library::DacTolr_mA( $cfg_ph->{LOC_PARA_IN}{CurrCompResistance}{INTVAL},
                                                            $cfg_ph->{LOC_PARA_IN}{GAINPULL}{INTVAL} );
  my $holdCurTolr_s  = rba_IoExtFscSrv_Library::DacTolr_mA( $cfg_ph->{LOC_PARA_IN}{CurrCompResistance}{INTVAL},
                                                            $cfg_ph->{LOC_PARA_IN}{GAINHOLD}{INTVAL} );
  $cfg_ph->{LOC_PARA_IN}{FD1ACTMEASDLY_TOLR}{INTVAL} = $timeTolr_s;
  $cfg_ph->{LOC_PARA_IN}{FD1MEASDLY_TOLR}{INTVAL}    = $timeTolr_s;
  $cfg_ph->{LOC_PARA_IN}{FD1MEASLSOFF_TOLR}{INTVAL}  = $timeTolr_s;
  $cfg_ph->{LOC_PARA_IN}{FD2LNGTH_TOLR}{INTVAL}      = $timeTolr_s;
  $cfg_ph->{LOC_PARA_IN}{MEASLNGTH_TOLR}{INTVAL}     = $timeTolr_s;
  $cfg_ph->{LOC_PARA_IN}{IBOOSTMIN_TOLR}{INTVAL}     = $boostCurTolr_s;
  $cfg_ph->{LOC_PARA_IN}{IBOOSTMAX_TOLR}{INTVAL}     = $boostCurTolr_s;
  $cfg_ph->{LOC_PARA_IN}{IPULLMIN_TOLR}{INTVAL}      = $pullCurTolr_s;
  $cfg_ph->{LOC_PARA_IN}{IPULLMAX_TOLR}{INTVAL}      = $pullCurTolr_s;
  $cfg_ph->{LOC_PARA_IN}{IHOLDMIN_TOLR}{INTVAL}      = $holdCurTolr_s;
  $cfg_ph->{LOC_PARA_IN}{IHOLDMAX_TOLR}{INTVAL}      = $holdCurTolr_s;
  $cfg_ph->{LOC_PARA_IN}{TIBOOST_TOLR}{INTVAL}       = $timeTolr_s;
  $cfg_ph->{LOC_PARA_IN}{TIPULL_TOLR}{INTVAL}        = $timeTolr_s;
  # End of tolerances
  #######################################################################

  #######################################################################
  # FD2ENDVSRCDELAY_OFS only considers code runtime since LS-off
  # => add HS->LS shut-off delay for time since HS-off
  $cfg_ph->{LOC_PARA_IN}{FD2ENDVSRCDELAY_OFS}{INTVAL} +=
    $cfg_ph->{LOC_PARA_IN}{DACTDLYHSLS}{INTVAL};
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

    if (defined $paraOfs_ph && defined $paraIn_ph->{INTVAL})
    {
      # calculate EOC (end of count) value for timer values
      # _EOC value includes runtime correction of microcode
      my $correctedCodeVal_s = $paraIn_ph->{INTVAL} - $paraOfs_ph->{INTVAL};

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
                      $paraIn_ph->{SETVAL}, $paraIn_ph->{INTVAL},
                      $paraOfs_ph->{SETVAL}, $correctedCodeVal_s, $correctedPhyVal_s, $prescaler_s, $correctedCodeValPre_s, $correctedCodeValPre_s);

      # Build runtime correction value _OFS
      $paraOfs_ph->{INTVAL} = int ( ( $paraOfs_ph->{INTVAL} / $prescaler_s ) + 0.5 );
      $paraOfs_ph->{HISTORY} .= " (divided by prescaler ".$prescaler_s.")";

      if (defined $paraEoc_ph) 
      {
        $paraEoc_ph->{INTVAL} = $correctedCodeValPre_s;
        # Overtake common attributes
        foreach my $key_s ('HISTORY','UNIT','CONV','INTERFACE', 'CBFUNC', 'CBHEADER')
        {
          $paraEoc_ph->{$key_s} = $paraIn_ph->{$key_s};
        }

        # Do copy / move action dending on $paraIn_ph->{TARGET} = target from parameter table
        if (   defined $paraIn_ph->{TARGET}
                    && $paraIn_ph->{TARGET} eq 'ta_dram')
        {
          # write signal specific target (overrides target from parameter table)
          $paraIn_ph->{TARGET} = 'ta_none';
          $paraEoc_ph->{TARGET} = 'ta_dram';
        }
        else
        {
          # write signal specific target (overrides target from parameter table)
          $paraIn_ph->{TARGET} = 'ta_none';
          $paraEoc_ph->{TARGET} = 'ta_define';
        }
        # Append history
        $paraEoc_ph->{HISTORY} .= " ". $history_s;
      }
    }
  }
  #######################################################################

  #######################################################################
  # Fine tuning for PRLNGTH + additional checks!
  {
    ############################################
    # Build minimum prerun length: Code run time..
    my $mindelay_s  = $cfg_ph->{LOC_PARA_IN}{PRLNGTH_OFS}{INTVAL};
    # + LS-HS Delay
    if(  $cfg_ph->{LOC_PARA_IN}{ACTDLYLSHS}{INTVAL}
       > $cfg_ph->{LOC_PARA_IN}{ACTDLYLSHS_MIN}{INTVAL})
    {
        $mindelay_s += $cfg_ph->{LOC_PARA_IN}{ACTDLYLSHS}{INTVAL};
    }
    else
    {
        $mindelay_s += $cfg_ph->{LOC_PARA_IN}{ACTDLYLSHS_MIN}{INTVAL};
    }
    # + Start delay
    $mindelay_s += $cfg_ph->{LOC_PARA_IN}{START_OFS}{INTVAL};
    my $mindelayPhys_s = ConvCodeToPhysValue($cfg_ph,"PRLNGTH__STEP1",$mindelay_s,"conv_ns2ticks");
    ############################################

    ############################################
    # Check if the configured time is less than the $mindelay_s
    if ( $cfg_ph->{LOC_PARA_IN}{PRLNGTH}{INTVAL} < $mindelay_s )
    {
        rba_IoExtFscInjS_EcucProc::Exit("ERROR: configuration value of Pre-Run time (PRLNGTH) is less than the code runtime: ".
                           $cfg_ph->{LOC_PARA_IN}{PRLNGTH}{SETVAL}."ns < ".$mindelayPhys_s."ns", $cfg_ph->{AAA_CFGSET_SUFFIX});
    }
    ############################################

    ############################################
    # Calculate the wait time in code in Ticks
    # 0..3 ticks: just activate functional variants with NOP
    # >= 4 ticks: 4 NOPs + activate timer
    my $totalCodeVal_s = $cfg_ph->{LOC_PARA_IN}{PRLNGTH}{INTVAL} - $mindelay_s;
    my $totalPhyVal_s = ConvCodeToPhysValue($cfg_ph,"PRLNGTH__STEP2",$totalCodeVal_s,"conv_ns2ticks");
    my $counterCodeVal_s = 0;
    if( $totalCodeVal_s < 4)
    {
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_PRERUN_DELAY".$totalCodeVal_s} = "ENABLE";
    }
    else
    {
        $counterCodeVal_s = $totalCodeVal_s - 4;
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_PRERUN_DELAY4"} = "ENABLE";
    }
    ############################################

    my $paraEoc_ph = $cfg_ph->{LOC_PARA_IN}{"PRLNGTH_EOC"};
    $paraEoc_ph->{INTVAL} = $counterCodeVal_s;

    # Write history string
    # Do not append in this case, because there is already an EOC
    # correction which may not be valid for this parameter!
    $paraEoc_ph->{HISTORY} = sprintf("[Prerun] min delay = %d ns => conf = %d ns => add delay = %d ns = %d ticks => use %d timer ticks + %d ticks delay by FNCVAR",
                             $mindelayPhys_s, $cfg_ph->{LOC_PARA_IN}{PRLNGTH}{SETVAL}, $totalPhyVal_s, $totalCodeVal_s, $counterCodeVal_s, $totalCodeVal_s-$counterCodeVal_s);
  }
  #######################################################################

  #######################################################################
  # Create PRETIM [µs] to satisfy GETCONFIG interfaces
  {
    my $paraLngth_ph  = $cfg_ph->{LOC_PARA_IN}{PRLNGTH};
    my $paraTim_ph = $cfg_ph->{LOC_PARA_IN}{PRETIM};
    $paraTim_ph->{INTVAL} = sprintf ("%d", $paraLngth_ph->{SETVAL} / 1000);
    $paraTim_ph->{HISTORY} = "[Calculated] code value of PRETIM represents the physical value of PRLNGTH in microseconds";
  }
  #######################################################################

  #######################################################################
  # Create FD2LSOFF MEASSMPL PRSMPL1 PRSMPL2 to satisfy GETCONFIG interfaces
  #
  my $dactdlyhsls_min_s = $cfg_ph->{LOC_PARA_IN}{DACTDLYHSLS_MIN}{INTVAL};

  foreach my $parm_s ( ("FD2LSOFF","MEASSMPL") )
  {
    ############################################
    # Build minimum delay: Code run time..
    my $delayCodeVal_s = $cfg_ph->{LOC_PARA_IN}{$parm_s."_OFS"}{INTVAL};
    # + HS-LS Delay
    if($cfg_ph->{LOC_PARA_IN}{DACTDLYHSLS}{INTVAL} > $dactdlyhsls_min_s)
    {
        $delayCodeVal_s += $cfg_ph->{LOC_PARA_IN}{DACTDLYHSLS}{INTVAL};
    }
    else
    {
        $delayCodeVal_s += $dactdlyhsls_min_s;
    }
    # + interrupt latency
    $delayCodeVal_s += $cfg_ph->{LOC_PARA_IN}{STOP_OFS}{INTVAL};
    ############################################

    # Write history string
    my $delayPhyVal_s = ConvCodeToPhysValue($cfg_ph,$parm_s,$delayCodeVal_s,"conv_ns2ticks");
    my $history_s   = sprintf("[Calculated] %d ns => %d timer ticks = 0x%x", $delayPhyVal_s, $delayCodeVal_s, $delayCodeVal_s);

    my $para_ph = $cfg_ph->{LOC_PARA_IN}{$parm_s};
    $para_ph->{INTVAL} = sprintf ("%d", $delayPhyVal_s);
    $para_ph->{HISTORY} .= " ". $history_s;
  }
  foreach my $parm_s ( ("PRSMPL1","PRSMPL2") )
  {
    ############################################
    # Build minimum delay: Code run time..
    my $delayCodeVal_s = $cfg_ph->{LOC_PARA_IN}{$parm_s."_OFS"}{INTVAL};
    #+ start delay
    $delayCodeVal_s += $cfg_ph->{LOC_PARA_IN}{"START_OFS"}{INTVAL};
    ############################################

    # Write history string
    my $delayPhyVal_s  = ConvCodeToPhysValue($cfg_ph,$parm_s,$delayCodeVal_s,"conv_ns2ticks");
    my $history_s   = sprintf("[Calculated] %d ns => %d timer ticks = 0x%x", $delayPhyVal_s, $delayCodeVal_s, $delayCodeVal_s);

    my $para_ph = $cfg_ph->{LOC_PARA_IN}{$parm_s};
    $para_ph->{INTVAL} = sprintf ("%d", $delayPhyVal_s);
    $para_ph->{HISTORY} .= " ". $history_s;
  }
  #######################################################################
}

####################################################################################################
#
# ProcessParaMeas
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - it processes the values of the measurement parameters (all are valid at this point)
#   and calculates intermediate data, e.g. register values and functional variants
#
####################################################################################################
sub ProcessParaMeas
{
  my $cfg_ph = $_[0];
  my $measMode_s;

  # MEASMODE is mandatory
  $measMode_s = $cfg_ph->{LOC_PARA_IN}{MEASMODE}{INTVAL};

  # Skip if measurment function is not used
  if ( $measMode_s ne "NONE")
  {
    # Enable measurement function
    $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_MEAS_ACTIVE"} = "ENABLE";

    foreach my $idxBank_s (0..@{$cfg_ph->{"CFG_BANK"}}-1)
    {
      my $seq_s      = $cfg_ph->{"CFG_BANK"}[$idxBank_s]{"SEQ"};
      my $devch_s    = $cfg_ph->{"CFG_BANK"}[$idxBank_s]{"DEVCH"};
      my $devchseq_s = $cfg_ph->{"CFG_BANK"}[$idxBank_s]{"DEVCHSEQ"};
      my $aOut_s     = $cfg_ph->{"CFG_BANK"}[$idxBank_s]{"AOUT"};

      if (not defined $aOut_s)
      {
        rba_IoExtFscInjS_EcucProc::Exit("# ERROR in ProcessParaMeas()\n".
                                       "# Measurement function is active, but OAx pin is not configured\n".
                                       "# in rba_IoSigFsc hardware preset! \n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
      }

      #######################################################################
      # Build the content of measfunc1 for each signal
      my $hs_measfunc_s = 0;
      if ($cfg_ph->{"CFG_BANK"}[$idxBank_s]{"BSTYPE"} eq "LS")
      {
        # 3 cylinder 3 bank 1 asic project: uses LS predriver to drive BS FET
        # The diodes between HS and BS are connected a different way
        # set measfunc register the right way (HS instead of BS)..
        $hs_measfunc_s = $cfg_ph->{"CFG_BANK"}[$idxBank_s]{"HS"};
      }
      else
      {
        # default case..
        $hs_measfunc_s = $cfg_ph->{"CFG_BANK"}[$idxBank_s]{"BS"};
      }

      if ( $measMode_s eq "CVO")
      {
        # Voltage measurement
        $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{MeasFunc_KG}{autosar}{MeasFuncSelect} = "diff_LSHS";
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_VCC"} = "DISABLE";

        foreach my $i (0..($cfg_ph->{"CFG_BANK"}[$idxBank_s]{"NUMINJ"})-1)
        {
          my $ls_measfunc_s = $cfg_ph->{"CFG_BANK"}[$idxBank_s]{"LS_".$i};
          my $mfP_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{MeasFunc_KG}{autosar}{MeasFuncPair_KG}{"SEQ".$seq_s."SIG".$i} //= {}; # only if not defined..
          $mfP_ph->{MeasFuncPairHs} = $hs_measfunc_s;
          $mfP_ph->{MeasFuncPairLs} = $ls_measfunc_s;
        }

        # Value pair to switch to OaOut pin to GND
        my $mfP_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{MeasFunc_KG}{autosar}{MeasFuncPair_KG}{"SEQ".$seq_s."GND"} //= {}; # only if not defined..
        $mfP_ph->{MeasFuncPairHs} = "AGND";
        $mfP_ph->{MeasFuncPairLs} = "AGND";

        my $valDiffAmpAtt_s = $cfg_ph->{LOC_PARA_IN}{DIFFAMPATT}{INTVAL};
        if ( defined $valDiffAmpAtt_s )
        {
          $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{MeasFunc_KG}{autosar}{MeasFuncAtt} = $valDiffAmpAtt_s;
        }
      }
      elsif ( $measMode_s eq "VCC")
      {
        # Current measurement
        $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{MeasFunc_KG}{autosar}{MeasFuncSelect} = "OA_CurX";
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_VCC"} = "ENABLE";
      }

      my $valHp1Amp_s  = $cfg_ph->{LOC_PARA_IN}{HP1AMP}{INTVAL};
      my $valHp1Freq_s = $cfg_ph->{LOC_PARA_IN}{HP1FREQ}{INTVAL};
      my $valHp1Offs_s = $cfg_ph->{LOC_PARA_IN}{HP1OFFS}{INTVAL};
      if ( defined $valHp1Freq_s && defined $valHp1Offs_s )
      {
        my $mfHp1_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{MeasFunc_KG}{autosar}{MeasFuncHp_KG}{HP1} //= {}; # only if not defined..
        $mfHp1_ph->{MeasFuncHpFc} = $valHp1Freq_s;
        $mfHp1_ph->{MeasFuncHpOffset} = $valHp1Offs_s;
        if ( defined $valHp1Amp_s )
        {
          $mfHp1_ph->{MeasFuncHpGain} = $valHp1Amp_s;
        }
      }

      my $valHp2Freq_s = $cfg_ph->{LOC_PARA_IN}{HP2FREQ}{INTVAL};
      my $valHp2Offs_s = $cfg_ph->{LOC_PARA_IN}{HP2OFFS}{INTVAL};
      if ( defined $valHp2Freq_s && defined $valHp2Offs_s )
      {
        my $mfHp2_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{MeasFunc_KG}{autosar}{MeasFuncHp_KG}{HP2} //= {}; # only if not defined..
        $mfHp2_ph->{MeasFuncHpFc} = $valHp2Freq_s;
        $mfHp2_ph->{MeasFuncHpOffset} = $valHp2Offs_s;
      }

      # Check that OAxSEL is configured if OAx is used by this bank
      my $valOaSel_s;
      $valOaSel_s = $cfg_ph->{LOC_PARA_IN}{"OA1SEL"}{INTVAL} if ($aOut_s == 1);
      $valOaSel_s = $cfg_ph->{LOC_PARA_IN}{"OA2SEL"}{INTVAL} if ($aOut_s == 2);
      $valOaSel_s = $cfg_ph->{LOC_PARA_IN}{"OA3SEL"}{INTVAL} if ($aOut_s == 3);
      if (not defined $valOaSel_s)
      {
        rba_IoExtFscInjS_EcucProc::Exit("# ERROR in ProcessParaMeas()\n".
                                       "# Configuration tag \"OA".$aOut_s."SEL\" needed but not configured!\n".
                                       "# This means usage of OA".$aOut_s." pin is configured in rba_IoSigFsc hardware preset,\n".
                                       "# but there are no settings for measurement in rba_IoExtFscInjS!\n".
                                       "# Hint: check MEASPARA!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
      }

      # OAGAIN1 means OAGAIN setting for short injection time (=ti1), used for OA1/OA2
      # Parameter is mandatory if MEASMODE != NONE
      my $valOaGainTi1_s = $cfg_ph->{LOC_PARA_IN}{OAGAIN1}{INTVAL};

      # OAGAIN2 means OAGAIN setting for long injection time (=ti2), used for OA1/OA2
      # Parameter is mandatory if MEASMODE != NONE
      my $valOaGainTi2_s = $cfg_ph->{LOC_PARA_IN}{OAGAIN2}{INTVAL};

      # This is the *register initialisation* which will be overwritten by microcode
      my $oa_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Oa_KG}{"OA".$aOut_s} //= {}; # only if not defined..
      $oa_ph->{OaGain}   = $valOaGainTi1_s; # will also be set by microcode
      $oa_ph->{OaSource} = "HighImp"; # switch pin to tristate

      # This *pair* is used to get the OA adress for this sequencer ( gain + source unused )
      my $oaP_ph = $oa_ph->{OaPair_KG}{"SEQ".$seq_s} //= {}; # only if not defined..
      $oaP_ph->{OaPairGain}   = $valOaGainTi1_s;
      $oaP_ph->{OaPairSource} =  $valOaSel_s;

      # This *pair* is used to switch off the OA output after measurement
      $oaP_ph = $oa_ph->{OaPair_KG}{"SEQ".$seq_s."OFF"} //= {}; # only if not defined..
      if ( $cfg_ph->{LOC_PARA_IN}{KEEPOAON}{INTVAL} == 0 )
      {
        # KEEPOAON = 0
        $oaP_ph->{OaPairGain}   = $valOaGainTi1_s;
        $oaP_ph->{OaPairSource} = "HighImp"; # switch pin to tristate
      }
      else
      {
        # KEEPOAON = 1
        if ( $valOaGainTi1_s != $valOaGainTi2_s )
        {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in ProcessParaMeas()\n".
                                         "# OAGAIN1 and OAGAIN2 require identical configurations if KEEPOAON is enabled!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
        }
        # OAOUT is not switched off after measurement, keep old value
        $oaP_ph->{OaPairGain}   = $valOaGainTi1_s;
        $oaP_ph->{OaPairSource} = $valOaSel_s;
      }

      # This *pair* is used to switch gain for short injection time
      $oaP_ph = $oa_ph->{OaPair_KG}{"SEQ".$seq_s."TI1"} //= {}; # only if not defined..
      $oaP_ph->{OaPairGain}   = $valOaGainTi1_s;
      $oaP_ph->{OaPairSource} =  $valOaSel_s;

      # This *pair* is used to switch gain for long injection time
      $oaP_ph = $oa_ph->{OaPair_KG}{"SEQ".$seq_s."TI2"} //= {}; # only if not defined..
      $oaP_ph->{OaPairGain}   = $valOaGainTi2_s;
      $oaP_ph->{OaPairSource} =  $valOaSel_s;
    }
  }

  # End Measurement parameters
  #######################################################################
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
  $cfg_ph->{LOC_PARA_OUT_DRAM} = {};
  $cfg_ph->{LOC_PARA_OUT_CDEFINE} = {};
  $cfg_ph->{LOC_PARA_OUT_UCDEFINE} = {};

  #######################################################################
  # Locator:
  # Copy the converted value and the target (ta_dram,ta_ucdefine..) to a new hash LOC_PARA_OUT_X
  #   - Target 'ta_ucdefine' or 'ta_dram': copy values for each channel {DEVxCHy}, since each channel can have its own values
  #   - Target 'ta_none' or cdefines: copy values for all channels
  #   - Remove sequencer specific parameters, if sequencer not used in a channel
  # Set functional variants to select wheter CONST or VAR is used for a parameter

  # Loop over all parameters
  foreach my $paraInputName_s (keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    # Get reference to parameter description hash
    my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s};

    # We only locate parameters with a value
    my $confValue_ph = $paraIn_ph->{INTVAL};
    next if (!defined $confValue_ph);

    # Get the target
    my $target_s = $paraIn_ph->{TARGET};
    if (not defined $target_s)
    {
      # at this point, all targets should be defined!
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR: locator: target missing for para $paraInputName_s.\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
    }

    # Error: Value already located?
    my $error_s = 0;

    # Default: we assume value is not channel specific -> scalar
    my $confValue_s = $confValue_ph;

    # Locate the parameters
    foreach my $devch_s (keys %{$cfg_ph->{CFG_USED_CHANNEL}})
    {
      # Search for parameters, which are only used by a single sequencer,
      # -> If found, we can remove them for the given channel
      my $seq0Used_s = ($cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{BANKSEQ0} >= 0);
      my $seq1Used_s = ($cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{BANKSEQ1} >= 0);
      if ( (!$seq0Used_s && ($paraInputName_s =~ /seq0/i))
        || (!$seq1Used_s && ($paraInputName_s =~ /seq1/i)) )
      {
        next; # skip this parameter for this channel
      }

      # Check if $paraIn_ph->{INTVAL} is channel specific -> hashref
      if ((ref $confValue_ph) eq 'HASH')
      {
        $confValue_s = $confValue_ph->{$devch_s};
      }

      # Checks and hi/lo value generation for microcode constants
      if (defined ($paraIn_ph->{UCTYPE}) && ($target_s eq 'ta_define' || $target_s eq 'ta_ucdefine'))
      {
        # Check if uc_hex8 value can be stored
        if ($paraIn_ph->{UCTYPE} eq 'uc_hex8' && ($confValue_s < 0 || $confValue_s > 255))
        {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in LocateParameters()\n".
                             "# The binary representation in parameter $paraInputName_s exceeds 8 bit range\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
        }
        # Check if uc_hex16 value can be stored
        if ($paraIn_ph->{UCTYPE} eq 'uc_hex16' && ($confValue_s < 0 || $confValue_s > 65535))
        {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in LocateParameters()\n".
                             "# The binary representation in parameter $paraInputName_s exceeds 16 bit range\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
        }
        # Generate hi / lo values for microcode for hex16
        if ($paraIn_ph->{UCTYPE} eq 'uc_hex16')
        {
            $cfg_ph->{LOC_PARA_OUT_UCDEFINE}{$devch_s}{$paraInputName_s."_HI"}{CODEVALUE} = $confValue_s >> 8;
            $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_HI"}{UCTYPE}='uc_hex8';
            $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_HI"}{COMMENT}="[Calculated] High byte of 16 bit value $paraInputName_s";
            $cfg_ph->{LOC_PARA_OUT_UCDEFINE}{$devch_s}{$paraInputName_s."_LO"}{CODEVALUE} = $confValue_s & 0x00FF;
            $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_LO"}{UCTYPE}='uc_hex8';
            $cfg_ph->{LOC_PARA_IN}{$paraInputName_s."_LO"}{COMMENT}="[Calculated] Low  byte of 16 bit value $paraInputName_s";
        }
      }

      if ($target_s eq 'ta_dram')
      {
        $error_s = 1 if (defined $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$paraInputName_s});
        $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$paraInputName_s}{CODEVALUE} = $confValue_s;
      }
      if ($target_s eq 'ta_define' || $target_s eq 'ta_ucdefine')
      {
        $error_s = 1 if (defined $cfg_ph->{LOC_PARA_OUT_UCDEFINE}{$devch_s}{$paraInputName_s});
        $cfg_ph->{LOC_PARA_OUT_UCDEFINE}{$devch_s}{$paraInputName_s}{CODEVALUE} = $confValue_s;
      }
    }

    if ($target_s eq 'ta_define' || $target_s eq 'ta_cdefine')
    {
      $error_s = 1 if (defined $cfg_ph->{LOC_PARA_OUT_CDEFINE}{$paraInputName_s});
      $cfg_ph->{LOC_PARA_OUT_CDEFINE}{$paraInputName_s}{CODEVALUE} = $confValue_s;
    }

    if ($error_s)
    {
      rba_IoExtFscInjS_EcucProc::Exit( "# ERROR in LocateParameters()\n".
                          "# Parameter $paraInputName_s was already located! \n".
                          "# Please do not change LOC_PARA_OUT_X, just change LOC_PARA_IN!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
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
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_".uc($paraInputName_s)."_CONST"} = "DISABLE";
      }
      else
      {
        $cfg_ph->{CFG_FNCVAR}{"FSCINJS_FNCVAR_".uc($paraInputName_s)."_CONST"} = "ENABLE";
      }
    }
  }
  # End of Locator
  #######################################################################

  #######################################################################
  # Index generation with grouping

  #####
  # Create a temporary hash %groups_h like:
  #  { 'DSet0' => { 'DSet0_BCURH_BCURL',
  #                 'DSet0_BLNGTH_EOC',
  #                 'DSet0_HCURH_HCURL',
  #                 'DSet0_PCURH_PCURL',
  #                 'DSet0_PLNGTH_EOC',
  #                 'DSet0_NOFBCYCL' {,
  #     'DSet1' => { ... } , ...         }
  #   The parameters in the group will be sorted alphabetically.
  #   This will help us a lot.
  my %groups_h;
  foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    my $group_s  = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{GRP};
    my $target_s = $cfg_ph->{LOC_PARA_IN}{$paraInputName_s}{TARGET};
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
        rba_IoExtFscInjS_EcucProc::Exit("# $group_s does not have the same size as other groups from same type\n", $cfg_ph->{AAA_CFGSET_SUFFIX});
      }
      foreach my $idx_s (0..$max1_s-1)
      {
        my $left_s = @{$groups_h{$group_s}}[$idx_s];
        my $right_s = @{$cfg_ph->{LOC_GRP_ORDER}{$grpBase_s}}[$idx_s];
        $left_s =~ s/\d+//g;
        $right_s =~ s/\d+//g;
        if ($left_s ne $right_s)
        {
          rba_IoExtFscInjS_EcucProc::Exit("# $group_s does not have the same content as other groups from same type\n", $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
      }
    }
  }

  #####
  # Generate location for each parameter in a given channel
  my $startAddrInst_s = 0;
  foreach my $devch_s
  ( sort { $cfg_ph->{CFG_USED_CHANNEL}{$a}{DRAMINST_IDX} <=> $cfg_ph->{CFG_USED_CHANNEL}{$b}{DRAMINST_IDX} }
    keys %{$cfg_ph->{CFG_USED_CHANNEL}} )
  {
    my $maxIndex_s = 0;
    # First locate the groups, sorted by group name
    foreach my $grpName_s (sort keys (%groups_h))
    {
      foreach my $grpIdx_s ( 0..@{$groups_h{$grpName_s}}-1 )
      {
        my $grpPara_s = @{$groups_h{$grpName_s}}[$grpIdx_s];
        # if this paramater was located (= is used) -> assign index
        if (defined $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$grpPara_s})
        {
          $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$grpPara_s}{DRAMADDR} = $maxIndex_s++;
          $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$grpPara_s}{GRPIDX} = $grpIdx_s;
          $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$grpPara_s}{GRPNAME} = $grpName_s;
        }
      }
    }

    # Loop over all non-grouped parameters
    foreach my $paraInputName_s (sort keys %{$cfg_ph->{LOC_PARA_IN}})
    {
      # if this paramater was located (= is used) and does not have an index already -> assign index
      if (   defined ($cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$paraInputName_s})
         && !defined $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$paraInputName_s}{DRAMADDR} )
      {
        $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$paraInputName_s}{DRAMADDR} = $maxIndex_s++;
      }
    }

    # store size of dram instance (1 instance per channel)
    $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_SIZE"} = $maxIndex_s;
    # store the start adress of dram instance in dram init buffer
    $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_INITBUF_IDX"} = $startAddrInst_s;
    $startAddrInst_s += $maxIndex_s;
  }
  #######################################################################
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
  my $ucode_s = "";
  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    # Enable absolute variant for this bank
    my $dev_s      = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEV"};
    my $ch_s       = $cfg_ph->{CFG_BANK}[$idxBank_s]{"CH"};
    my $seq_s      = $cfg_ph->{CFG_BANK}[$idxBank_s]{"SEQ"};
    my $devchseq_s = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"};
    my $xSeqID_s   = "FSCINJS_ABSVAR_".$devchseq_s;
    if (exists($cfg_ph->{CFG_ABSVAR}{$xSeqID_s}))
    {
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GenerateUCodeHWConfig()\n".
                         "# Sequencer $devchseq_s is assigned to different banks!\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                        );
    }
    $cfg_ph->{CFG_ABSVAR}{$xSeqID_s} = "ENABLE";

    $ucode_s .=   "\n";
    $ucode_s .=   "* --------------------------------------------------------------------------------------------------- *\n";
    $ucode_s .=   "#variant begin $xSeqID_s\n";
    $ucode_s .=   "* IO config for Sequencer $seq_s on Channel $ch_s of Device $dev_s\n";
    $ucode_s .=   "*                                                                                                     *\n";
    $ucode_s .=   "* Battery Highside and Booster Highside                                                               *\n";
    $ucode_s .=   "\#define   out_Seq"  .$seq_s. "HSBatt    "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"HS"})      . ";\n";
    $ucode_s .=   "\#define   out_Seq"  .$seq_s. "HSBoost   "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"BS"})      . ";\n";
    $ucode_s .=   "*                                                                                                     *\n";

    if ($cfg_ph->{CFG_BANK}[$idxBank_s]{"BSTYPE"} eq "LS")
    {
      # 3 cylinder 3 bank 1 asic project: uses LS predriver to drive BS FET
      # The diodes between HS and BS are connected a different way
      # -> leave HSBoost VDS / VSRC feedbacks out of IOConfig
      $ucode_s .=   "* VDS and VSrc feedbacks of Battery Highside                                                          *\n";
      $ucode_s .=   "\#define   vth_Seq"  .$seq_s. "HSBatt    "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"HS"})      . "v;\n";
      $ucode_s .=   "\#define   sth_Seq"  .$seq_s. "HSBatt    "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"HS"})      . "s;\n";
    }
    else
    {
      # default case..
      $ucode_s .=   "* VDS and VSrc feedbacks of Battery Highside and Booster Highside                                     *\n";
      $ucode_s .=   "\#define   vth_Seq"  .$seq_s. "HSBatt    "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"HS"})      . "v;\n";
      $ucode_s .=   "\#define   sth_Seq"  .$seq_s. "HSBatt    "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"HS"})      . "s;\n";
      $ucode_s .=   "\#define   vth_Seq"  .$seq_s. "HSBoost   "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"BS"})      . "v;\n";
      $ucode_s .=   "\#define   sth_Seq"  .$seq_s. "HSBoost   "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"BS"})      . "s;\n";
    }

    foreach my $i (0..($cfg_ph->{MAX_SIG_PER_BANK})-1)
    {
      $cfg_ph->{CFG_ABSVAR}{$xSeqID_s."SIG".$i} = "DISABLE";
    }

    foreach my $i (0..($cfg_ph->{CFG_BANK}[$idxBank_s]{"NUMINJ"})-1)
    {
      $ucode_s .=   "*                                                                                                     *\n";
      $ucode_s .=   "* Injector ".$i." Lowside                                                                                  *\n";
      $ucode_s .=   "\#define   out_Seq"  .$seq_s. "Sig".$i."LS    "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"LS_".$i})    . ";\n";
      $ucode_s .=   "\#define   vth_Seq"  .$seq_s. "Sig".$i."LS    "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"LS_".$i})    . "v;\n";
      $ucode_s .=   "\#define  bias_Seq"  .$seq_s. "Sig".$i."LS    "    . lc($cfg_ph->{CFG_BANK}[$idxBank_s]{"LS_".$i})    . ";\n";
      $ucode_s .=   "\#define  strt_Seq"  .$seq_s. "Sig".$i."      start" . $cfg_ph->{CFG_BANK}[$idxBank_s]{"START_".$i} . ";\n";
      $cfg_ph->{CFG_ABSVAR}{$xSeqID_s."SIG".$i} = "ENABLE";
    }

    my $biasHs_s;
    if ($cfg_ph->{CFG_BANK}[$idxBank_s]{"BSTYPE"} eq "LS")
    {
      # 3 cylinder 3 bank 1 asic project: uses LS predriver to drive BS FET
      # The diodes between HS and BS are connected a different way
      # -> use HS Bias instead of BS Bias..
      $biasHs_s = $cfg_ph->{CFG_BANK}[$idxBank_s]{"HS"};
    }
    else
    {
      # default case..
      $biasHs_s = $cfg_ph->{CFG_BANK}[$idxBank_s]{"BS"};
    }

    $ucode_s .=   "*                                                                                                     *\n";
    $ucode_s .=   "* Bias current source for HSBoost (weak and strong)                                                   *\n";
    $ucode_s .=   "\#define  bias_Seq"  .$seq_s. "HSstrong        "    . lc($biasHs_s)      . "s;\n";
    $ucode_s .=   "\#define  bias_Seq"  .$seq_s. "HSweak          "    . lc($biasHs_s)      . ";\n";
    $ucode_s .=   "*                                                                                                     *\n";
    $ucode_s .=   "#variant end   $xSeqID_s\n";
    $ucode_s .=   "* --------------------------------------------------------------------------------------------------- *\n\n";
  }
  $out_ph->{UCODE_GEN}{INJS_UCODE_HWCFG} = $ucode_s;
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

  # Constant parameters
  foreach my $devch_s (keys %{$cfg_ph->{CFG_USED_CHANNEL}})
  {
    my $config_s = "";
    $config_s  = "* --------------------------------------------------------------------------------------------------- *\n";
    $config_s .= "* Generated Constants\n";
    foreach my $para_s (sort( keys( %{$cfg_ph->{LOC_PARA_OUT_UCDEFINE}{$devch_s}} ) ))
    {
      my $codeval_s = $cfg_ph->{LOC_PARA_OUT_UCDEFINE}{$devch_s}{$para_s}{CODEVALUE};
      my $type_s    = $cfg_ph->{LOC_PARA_IN}{$para_s}{UCTYPE};
      my $desc_s    = $cfg_ph->{LOC_PARA_IN}{$para_s}{COMMENT};
      my $hist_s    = $cfg_ph->{LOC_PARA_IN}{$para_s}{HISTORY};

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
        rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GenerateUCodeParameters()\n".
                           "# In constant \"$para_s\":\n".
                           "# Constant type \"$type_s\" is not supported!\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                          );
      }

      $config_s .= sprintf("#define FSCINJS_CONST_%-30s %10s; * %s\n", $para_s,$codeval_s,$desc_s." ".$hist_s);
    }
    $config_s .= "* --------------------------------------------------------------------------------------------------- *\n";
    $out_ph->{UCODE_GEN}{INJS_UCODE_CONSTANTS}{$devch_s} = $config_s;
  }

  # DRAM parameters
  foreach my $devch_s (keys %{$cfg_ph->{CFG_USED_CHANNEL}})
  {
    my $config_s = "";
    $config_s  = "* --------------------------------------------------------------------------------------------------- *\n";
    $config_s .= "* Relative offset of dram group members\n";

    # Relative addresses of dram group members
    foreach my $grp_s (sort( keys( %{$cfg_ph->{LOC_GRP_ORDER}} ) ))
    {
      foreach my $grpIdx_s (0..@{$cfg_ph->{LOC_GRP_ORDER}{$grp_s}}-1)
      {
        my $ofsName_s = @{$cfg_ph->{LOC_GRP_ORDER}{$grp_s}}[$grpIdx_s];
        # Remove groupname from _ofs_ define
        $ofsName_s =~ s/$grp_s//;
        $ofsName_s =~ s/^_//;
        $grpIdx_s = sprintf("%02xh", $grpIdx_s);
        $config_s .= sprintf("#define FSCINJS_DRAM_OFS_%-30s %10s; * Offset of this parameter in DRAM group \n",$ofsName_s,$grpIdx_s);
      }
    }

    $config_s .= "* --------------------------------------------------------------------------------------------------- *\n";
    $out_ph->{UCODE_GEN}{INJS_UCODE_DRAMLAYOUT}{$devch_s} = $config_s;
  }
}


####################################################################################################
#
# GenerateCInfoArrays
#
# This routine:
# - is called once per config set and takes $cfg_ph as input
# - generates c-code content in $out_ph, with arrays holding bank-, injector- and draminstance-info
#
####################################################################################################
sub GenerateCInfoArrays
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  ############################
  # Injector info array
  my $injInfo_s  = $cfg_ph->{ARRDEF_INJS_INJECTOR_INFO_ARRAY}."\n{\n";
  for (my $i = 0; $i < $cfg_ph->{NUM_INJECTORS}; $i++)
  {
    $injInfo_s .= ",\n" if ( $i != 0 );
    $injInfo_s .=  "    {\n".
                   "       ".sprintf("%-3s /* uint16 idxStartRegBitPos_u16 */\n", $cfg_ph->{CFG_INJECTOR}[$i]{"STARTREG_BITPOS"}.",").
                   "       ".sprintf("%-3s /* uint8  idxUsedCh_u8          */\n", $cfg_ph->{CFG_INJECTOR}[$i]{"USED_CHANNEL_IDX"}.",").
                   "       ".sprintf("%-3s /* uint8  idxBank_u8            */\n", $cfg_ph->{CFG_INJECTOR}[$i]{"BANK"}.",").
                   "       ".sprintf("%-3s /* uint8  idxRelNum_u8          */\n", $cfg_ph->{CFG_INJECTOR}[$i]{"SIGNAL"}  ).
                   "    }";
  }
  $injInfo_s .= "\n};\n";
  $out_ph->{C_ARRAYS}{INJS_INJECTOR_INFO_ARRAY} = $injInfo_s;

  ######################################################################
  # Channel info array
  my $channelInfoArray_s = $cfg_ph->{ARRDEF_INJS_USED_CHANNEL_INFO_ARRAY}."\n{\n";
  my $i = 1;
  foreach my $devch_s (sort keys %{$cfg_ph->{CFG_USED_CHANNEL}})
  {
    $channelInfoArray_s .=  "    {\n".
                            "       ".sprintf("0x%04x, /* uint16 startRegMask_u16 */\n", $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{'STARTREG_BITMASK'}).
                            "       ".sprintf("%-6s  /* uint8  idxDev_u8       */\n", $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{'DEV'}.",").
                            "       ".sprintf("%-6s  /* uint8  idxCh_u8        */\n", $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{'CH'}  ).
                            "    }";
    $channelInfoArray_s .= "," if not $i++ >= $cfg_ph->{NUM_USED_CHANNELS};
    $channelInfoArray_s .= "\n";
  };
  $channelInfoArray_s .= "};\n";
  $out_ph->{C_ARRAYS}{INJS_USED_CHANNEL_INFO_ARRAY} = $channelInfoArray_s;

  ############################
  # Bank info array
  my $bankInfo_s  = $cfg_ph->{ARRDEF_INJS_BANK_INFO_ARRAY}."\n{\n";
  for (my $i = 0; $i < $cfg_ph->{NUM_BANKS}; $i++)
  {
    my $dev_s      = $cfg_ph->{CFG_BANK}[$i]{"DEV"};
    my $ch_s       = $cfg_ph->{CFG_BANK}[$i]{"CH"};
    my $seq_s      = $cfg_ph->{CFG_BANK}[$i]{"SEQ"};
    my $devch_s    = $cfg_ph->{CFG_BANK}[$i]{"DEVCH"};
    my $devchseq_s = $cfg_ph->{CFG_BANK}[$i]{"DEVCHSEQ"};

    my $setBankParaName_s  = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_SETBANKPARA}{M_ID} ,$cfg_ph->{CFG_SRV_SPIMETH_PFX},$devchseq_s);
    my $getBankParaName_s  = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_GETBANKPARA}{M_ID} ,$cfg_ph->{CFG_SRV_SPIMETH_PFX},$devchseq_s);
    my $getStatusRegName_s = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_GETSTATUSREG}{M_ID},$cfg_ph->{CFG_SRV_SPIMETH_PFX},$devchseq_s);
    my $setCtrlRegName_s   = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_SETCTRLREG}{M_ID}  ,$cfg_ph->{CFG_SRV_SPIMETH_PFX},$devchseq_s);
    my $getDiagDataName_s  = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_GETDIAGDATA}{M_ID} ,$cfg_ph->{CFG_SRV_SPIMETH_PFX},$devchseq_s);
    my $setDiagDataName_s  = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_SETDIAGDATA}{M_ID} ,$cfg_ph->{CFG_SRV_SPIMETH_PFX},$devchseq_s);
    my $getTiCounterName_s = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_GETTICOUNTER}{M_ID},$cfg_ph->{CFG_SRV_SPIMETH_PFX},$devchseq_s);
    # Get relative signal index of last injector of the bank
    my $firstSig_s = $cfg_ph->{CFG_BANK}[$i]{"SIGNAL_0"};
    my $lastSig_s  = $cfg_ph->{CFG_BANK}[$i]{"SIGNAL_".($cfg_ph->{CFG_BANK}[$i]{"NUMINJ"} - 1)};

    # Get relative DSetSel dram address:
    my $dsetSelDramPara_s;
    $dsetSelDramPara_s = "Seq0_DSetSel" if $cfg_ph->{CFG_BANK}[$i]{"SEQ"} == 0;
    $dsetSelDramPara_s = "Seq1_DSetSel" if $cfg_ph->{CFG_BANK}[$i]{"SEQ"} == 1;
    my $dsetSelDramAddr_s = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$dsetSelDramPara_s}{DRAMADDR};

    # Get relative SeqXDiag_Status dram address:
    my $diagStatusDramPara_s;
    $diagStatusDramPara_s = "Seq0Diag_Status" if $cfg_ph->{CFG_BANK}[$i]{"SEQ"} == 0;
    $diagStatusDramPara_s = "Seq1Diag_Status" if $cfg_ph->{CFG_BANK}[$i]{"SEQ"} == 1;
    my $diagStatusDramAddr_s = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$diagStatusDramPara_s}{DRAMADDR};

    # Get relative TiCounter dram address:
    my $tiCounterDramPara_s;
    $tiCounterDramPara_s = "Seq0_tiAct" if $cfg_ph->{CFG_BANK}[$i]{"SEQ"} == 0;
    $tiCounterDramPara_s = "Seq1_tiAct" if $cfg_ph->{CFG_BANK}[$i]{"SEQ"} == 1;
    my $tiCounterDramAddr_s = 0;
    if (exists $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$tiCounterDramPara_s})
    {
      $tiCounterDramAddr_s = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$tiCounterDramPara_s}{DRAMADDR};
    }

    # Get relative group SeqXDiag dram address:
    my $diagDataDramGroup_s;
    $diagDataDramGroup_s = "Seq0Diag" if $cfg_ph->{CFG_BANK}[$i]{"SEQ"} == 0;
    $diagDataDramGroup_s = "Seq1Diag" if $cfg_ph->{CFG_BANK}[$i]{"SEQ"} == 1;
    my $diagDataDramAddr_s = undef; # will produce warning, if not group found..

    foreach my $name_s (keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}})
    {
      my $para_ph = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$name_s};
      if (    defined $para_ph->{GRPIDX} && $para_ph->{GRPIDX} == 0 # the first entry in the group == the start address of the group
           && $cfg_ph->{LOC_PARA_IN}{$name_s}{GRP} eq $diagDataDramGroup_s )
      {
        $diagDataDramAddr_s = $para_ph->{DRAMADDR};
      }
    }

    # Prepare status and control register defines
    my $statusRegAddr_s = sprintf($cfg_ph->{CFG_SRV_REGISTER_PFX}."STATUS_REG_SEQ%d_CH%d",$seq_s, $ch_s);
    my $ctrlRegAddr_s = sprintf($cfg_ph->{CFG_SRV_REGISTER_PFX}."CTRL_REG_SEQ%d_CH%d",$seq_s, $ch_s);

    $bankInfo_s .= ",\n" if ( $i != 0 );
    $bankInfo_s .= "    {\n".
                   "       ".sprintf("%-60s /* uint16                     xAdrStatusReg_u16         */\n", $statusRegAddr_s.",").
                   "       ".sprintf("%-60s /* uint16                     xAdrCtrlReg_u16           */\n", $ctrlRegAddr_s.",").
                   "       ".sprintf("%-60s /* uint16                     xRelAdrDiagData_u16       */\n", $diagDataDramAddr_s.",").
                   "       ".sprintf("%-60s /* uint16                     xRelAdrDiagStatus_u16     */\n", $diagStatusDramAddr_s.",").
                   "       ".sprintf("%-60s /* uint16                     xRelAdrDSetSel_u16        */\n", $dsetSelDramAddr_s.",").
                   "       ".sprintf("%-60s /* uint16                     xRelAdrTiCounter_u16      */\n", $tiCounterDramAddr_s.",").
                   "       ".sprintf("%-60s /* uint8                      idxDev_u8                 */\n", $cfg_ph->{CFG_BANK}[$i]{"DEV"}.",").
                   "       ".sprintf("%-60s /* uint8                      idxCh_u8                  */\n", $cfg_ph->{CFG_BANK}[$i]{"CH"}.",").
                   "       ".sprintf("%-60s /* uint8                      idxSeq_u8                 */\n", $cfg_ph->{CFG_BANK}[$i]{"SEQ"}.",").
                   "       ".sprintf("%-60s /* uint8                      idxDRamInstInfo_u8        */\n", $cfg_ph->{CFG_BANK}[$i]{"DRAMINST_IDX"}.",").
                   "       ".sprintf("%-60s /* uint8                      idxFirstSig_u8            */\n", $firstSig_s.",").
                   "       ".sprintf("%-60s /* uint8                      idxLastSig_u8             */\n", $lastSig_s.",").
                   "       ".sprintf("%-60s /* rba_IoExtFscSrv_MethodId_t idxSpiMethSetBankPara_en  */\n", $setBankParaName_s.",").
                   "       ".sprintf("%-60s /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetBankPara_en  */\n", $getBankParaName_s.",").
                   "       ".sprintf("%-60s /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetStReg_en     */\n", $getStatusRegName_s.",").
                   "       ".sprintf("%-60s /* rba_IoExtFscSrv_MethodId_t idxSpiMethSetCrReg_en     */\n", $setCtrlRegName_s.",").
                   "       ".sprintf("%-60s /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetDiagData_en  */\n", $getDiagDataName_s.",").
                   "       ".sprintf("%-60s /* rba_IoExtFscSrv_MethodId_t idxSpiMethSetDiagData_en  */\n", $setDiagDataName_s.",").
                   "       ".sprintf("%-60s /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetTiCounter_en */\n", $getTiCounterName_s).
                   "    }";
  }
  $bankInfo_s .= "\n};\n";
  $out_ph->{C_ARRAYS}{INJS_BANK_INFO_ARRAY} = $bankInfo_s;

  ############################
  # DRamInst info array
  my $found_s;
  my $dramInstInfo_s  = $cfg_ph->{ARRDEF_INJS_DRAM_INSTANCE_INFO_ARRAY}."\n{\n";
  for ( my $i = 0; $i < $cfg_ph->{NUM_DRAMINSTS}; $i++ )
  {
    $found_s = 0;
    foreach my $devch_s ( sort( keys(%{$cfg_ph->{CFG_USED_CHANNEL}}) ) )
    {
      # NOTE: A DRam Instance is related to a certain channel
      #       For every channel, there is extactly one DRam Instance (the two sequencer share the DRAM range)
      if ( $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_IDX"} == $i )
      {
        # The "reference sequencer" is a sequencer from which we know that it runs FscInjS on this channel
        # There might be two sequencers, but that doesn't matter.
        # What we need to avoid is to address the wrong sequencer
        my $dev_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DEV"};
        my $ch_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"CH"};
        my $devch_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DEVCH"};
        my $refseq_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"REFSEQ"};
        my $dramInstSize_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_SIZE"};
        my $devchrefseq_s = $devch_s."SEQ".$refseq_s;
        my $srvSuffix_s = $out_ph->{AAA_CFGSET_SUFFIX};
        $srvSuffix_s =~ s/_ConfigSet//i;
        my $dramBaseAddr = sprintf ($cfg_ph->{CFG_SRV_DRAMBASE_FRM},$devch_s,$srvSuffix_s);
        my $dramInitBufIdx_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_INITBUF_IDX"};

        # Generate dram inst init array name
        my $dramInitArrayName = $cfg_ph->{ARRDEF_INJS_DRAM_INIT_CONTENT_ARRAY};
        $dramInitArrayName =~ s/.+($cfg_ph->{COMP_CC}\S+).+/$1/s; # extract the word rba_IoExtFscInjS..._cau16
        $dramInitArrayName =~ s/\%d/$i/; # fill number for DramInst0..DramInst1..

        # Generate dram inst var address array name
        my $dramVarArrayName = $cfg_ph->{ARRDEF_INJS_XPARAVARADDR_ARRAY};
        $dramVarArrayName =~ s/.+($cfg_ph->{COMP_CC}\S+).+/$1/s; # extract the word rba_IoExtFscInjS..._cau16
        $dramVarArrayName =~ s/\%d/$i/; # fill number for DramInst0..DramInst1..

        # Generate dram inst var group address array name
        my $dramVarGrpArrayName = $cfg_ph->{ARRDEF_INJS_XPARAVARGRPADDR_ARRAY};
        $dramVarGrpArrayName =~ s/.+($cfg_ph->{COMP_CC}\S+).+/$1/s; # extract the word rba_IoExtFscInjS..._cau16
        $dramVarGrpArrayName =~ s/\%d/$i/; # fill number for DramInst0..DramInst1..

        # for push, we only use ID_SPIMETH_SETGLOBDSET, but for accessing method in C, we have to append CFG_SRV_SPIMETH_PFX
        my $spimethsetglobdsetname_s = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_SETGLOBDSET}{M_ID}, $cfg_ph->{CFG_SRV_SPIMETH_PFX}, $devchrefseq_s, $i);
        my $spimethgetglobdsetname_s = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_GETGLOBDSET}{M_ID}, $cfg_ph->{CFG_SRV_SPIMETH_PFX}, $devchrefseq_s, $i);
        my $spimethsetglobparaname_s = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_SETGLOBPARA}{M_ID}, $cfg_ph->{CFG_SRV_SPIMETH_PFX}, $devchrefseq_s, $i);
        my $spimethgetglobparaname_s = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_GETGLOBPARA}{M_ID}, $cfg_ph->{CFG_SRV_SPIMETH_PFX}, $devchrefseq_s, $i);
        my $spimethinitname_s        = sprintf("%s".$cfg_ph->{SPI_METHODS}{M_INIT}{M_ID},        $cfg_ph->{CFG_SRV_SPIMETH_PFX}, $devchrefseq_s, $i);

        $dramInstInfo_s .= ",\n" if ( $i != 0 );

        $dramInstInfo_s .= "    /* DRAM Instance $i on $devch_s using SEQ".$refseq_s." */ \n".
                           "    {\n".
                           "       ".sprintf("%-70s /* xDramInstInitContent_pcau16 */ \n" ,$dramInitArrayName.",").
                           "       ".sprintf("%-70s /* xParaVarAddr_pcau8          */ \n" ,$dramVarArrayName.",").
                           "       ".sprintf("%-70s /* xParaVarGrpAddr_pcau8       */ \n" ,$dramVarGrpArrayName.",").
                           "       ".sprintf("%-70s /* xDRamInstBaseAddr_u16       */ \n" ,$dramBaseAddr.",").
                           "       ".sprintf("%-70s /* idxDRamInstInitBufStart_u16 */ \n" ,$dramInitBufIdx_s.",").
                           "       ".sprintf("%-70s /* xDramInstSize_u16           */ \n" ,$dramInstSize_s.",").
                           "       ".sprintf("%-70s /* idxDev_u8                   */ \n" ,$dev_s.",").
                           "       ".sprintf("%-70s /* idxCh_u8                    */ \n" ,$ch_s.",").
                           "       ".sprintf("%-70s /* idxSpiMethGlobSetDSet_en    */ \n" ,$spimethsetglobdsetname_s.",").
                           "       ".sprintf("%-70s /* idxSpiMethGlobGetDSet_en    */ \n" ,$spimethgetglobdsetname_s.",").
                           "       ".sprintf("%-70s /* idxSpiMethGlobSetPara_en    */ \n" ,$spimethsetglobparaname_s.",").
                           "       ".sprintf("%-70s /* idxSpiMethGlobGetPara_en    */ \n" ,$spimethgetglobparaname_s.",").
                           "       ".sprintf("%-70s /* idxSpiMethInit_en           */ \n" ,$spimethinitname_s).
                           "    }";
        $found_s = 1;
      }
    }
    if ( $found_s == 0)
    {
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GenerateCInfoArrays()\n".
                         "# The number of configured channels is $cfg_ph->{NUM_DRAMINSTS},\n".
                         "# but there is no config for channel $i!\n", $cfg_ph->{AAA_CFGSET_SUFFIX}
                        );
    }
  }
  $dramInstInfo_s .= "\n};\n";
  $out_ph->{C_ARRAYS}{INJS_DRAM_INSTANCE_INFO_ARRAY} = $dramInstInfo_s;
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
  $out_ph->{C_DEFINES}{INJS_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_SetVar(signal_e, XVALUE_S32)"}   = $cfg_ph->{COMP_UC}."_SETVAR_##signal_e(XVALUE_S32)";
  $out_ph->{C_DEFINES}{INJS_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_GetVar(signal_e, XDEST_PS32)"}   = $cfg_ph->{COMP_UC}."_GETVAR_##signal_e(XDEST_PS32)";
  $out_ph->{C_DEFINES}{INJS_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_InitVar(signal_e, XVALUE_S32)"}  = $cfg_ph->{COMP_UC}."_INITVAR_##signal_e(XVALUE_S32)";
  $out_ph->{C_DEFINES}{INJS_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_GetConfig(para_e, XDEST_PS32)"}  = $cfg_ph->{COMP_UC}."_GETCONFIG_##para_e(XDEST_PS32)";
  $out_ph->{C_DEFINES}{INJS_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_SetDSet(signal_e, XVALUE_S32)"}  = $cfg_ph->{COMP_UC}."_SETDSET_##signal_e(XVALUE_S32)";
  $out_ph->{C_DEFINES}{INJS_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_GetDSet(signal_e, XDEST_PS32)"}  = $cfg_ph->{COMP_UC}."_GETDSET_##signal_e(XDEST_PS32)";
  $out_ph->{C_DEFINES}{INJS_PARA_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_InitDSet(signal_e, XVALUE_S32)"} = $cfg_ph->{COMP_UC}."_INITDSET_##signal_e(XVALUE_S32)";
  $out_ph->{C_DEFINES}{INJS_INJECTOR_INTERFACE_DEFINES}{$cfg_ph->{COMP_CC}."_GetDiag(signal_e, XDEST_PU32)"}  = $cfg_ph->{COMP_UC}."_GETDIAG_##signal_e(XDEST_PU32)";

  # Build parameter callback includes
  my $includes_ph = $out_ph->{C_INCLUDES}{INJS_INCLUDES} = {};
  foreach my $name_s (keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    my $cbHeader_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{CBHEADER};

    if (defined $cbHeader_s && $cbHeader_s ne "")
    {
      if (!defined $includes_ph->{$cbHeader_s}) {$includes_ph->{$cbHeader_s} = "$name_s"}
      else {$includes_ph->{$cbHeader_s} .= ",$name_s"};
    }
  }

  # Build parameter function calls
  foreach my $fType_s ("Set","Get","Init")
  {
    foreach my $name_s (keys %{$cfg_ph->{LOC_PARA_IN}})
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
      my $fTypeSfx_s     = "VAR";
      my $macroParType_s = "S32";

      if ( defined ($interface_s) && $interface_s ne 'if_none' )
      {
        if ( $interface_s eq 'if_dset' )
        {
          $funcName_s = "GlobalDataset";
          my ($dSetNum_s) = $group_s =~ /DSet(\d+)/;
          $intfParaName_s = "DSET_".$dSetNum_s;
          $paraIdx_s = "(uint8)".$cfg_ph->{COMP_UC}."_PARA_IDX_DSET".$dSetNum_s.",";
          $macroParType_s = "ST";
          $fTypeSfx_s = uc ($interface_s);
          $fTypeSfx_s =~ s/^IF_//;
        }
        elsif ( $interface_s eq 'if_config' || $interface_s eq 'if_var' )
        {
          $funcName_s = "GlobalParameter";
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
        elsif ( $interface_s eq 'if_act' )
        {
          $funcName_s = "Act";
        }
        elsif ( $interface_s eq 'if_ticnt' )
        {
          $funcName_s = "TiCounter";
        }
        elsif ( $interface_s eq 'if_diagact' )
        {
          $funcName_s = "DiagAct";
        }
        elsif ( $interface_s eq 'if_dsel' )
        {
          $funcName_s = "GlobDSetSel";
        }
        else
        {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GenerateCInterfaces()\n".
                             "# Interface type: $interface_s not supported\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
        }
        if( not ($interface_s eq 'if_config' && $fType_s ne "Get") ) # Exclude SetConfig InitConfig
        {
          my $defines_ph = $out_ph->{C_DEFINES}{INJS_PARA_INTERFACE_DEFINES};
          my $macroPar_s = "XVALUE_".$macroParType_s;
          $macroPar_s = "XDEST_P".$macroParType_s if ($fType_s eq "Get");
          $defines_ph->{$cfg_ph->{COMP_UC}."_".uc($fType_s).$fTypeSfx_s."_".$intfParaName_s."($macroPar_s)"} =
              $cfg_ph->{COMP_CC}."_".$fType_s.$funcName_s."($paraIdx_s $macroPar_s)";
        }
      }
    }
  }

  # Build GetInjDiag function calls
  for (my $i = 0; $i < $cfg_ph->{NUM_INJECTORS}; $i++)
  {
      $out_ph->{C_DEFINES}{INJS_INJECTOR_INTERFACE_DEFINES}{$cfg_ph->{COMP_UC}."_GETDIAG_DIAG_".$i."(XDEST_PU32)"}
        = $cfg_ph->{COMP_CC}."_GetInjDiag($i, XDEST_PU32) /* cylinder specific diagnostic information  */";
  }

  # Build GetCErr function calls
  for (my $i = 0; $i < $cfg_ph->{NUM_DEVS}; $i++)
  {
      $out_ph->{C_DEFINES}{INJS_INJECTOR_INTERFACE_DEFINES}{$cfg_ph->{COMP_UC}."_GETDIAG_CERR_".$i."(XDEST_PU32)"}
        = $cfg_ph->{COMP_CC}."_GetCErr($i, XDEST_PU32) /* chip specific common error, e.g SPI transmission error */";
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

  ########################################################
  # Generate parameter lists and association to parameter type
  # See rba_IoExtFscInjS_ParaType_ten
  my %paraVar_h;
  my %paraVarGrp_h;
  foreach my $devch_s (keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}})
  {
    foreach my $name_s (keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}})
    {
      # Case 1: VAR parameter, VAR interface
      my $interface_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{INTERFACE};
      if ( defined $interface_s && $interface_s eq 'if_var' )
      {
        $paraVar_h{$name_s} = "VAR_INTF_VAR";
      }
      # Case 2: VAR parameter, DSET interface
      my $group_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{GRP};
      if ( defined $interface_s && $interface_s eq 'if_dset' )
      {
        $paraVarGrp_h{$group_s} = "VARGRP_INTF_DSET";
      }
    }
  }
  my %paraConst_h;
  foreach my $name_s (keys %{$cfg_ph->{LOC_PARA_OUT_CDEFINE}})
  {
    # Case 3: CONST parameter, CONFIG interface
    my $interface_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{INTERFACE};
    if ( defined $interface_s && $interface_s eq 'if_config' )
    {
      $paraConst_h{$name_s} = "CONST_INTF_CONFIG";
    }
    # Case 4: CONST parameter, VAR interface
    if ( defined $interface_s && $interface_s eq 'if_var' )
    {
      $paraConst_h{$name_s} = "CONST_INTF_VAR";
    }
  }
  my %paraOther_h;
  foreach my $name_s (keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    # Case 5: act interface
    my $interface_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{INTERFACE};
    my $category_s  = $cfg_ph->{LOC_PARA_IN}{$name_s}{CATEGORY};
    if ( defined $interface_s &&  $interface_s eq 'if_act' )
    {
      # Default is variable if ACT is not configured (but ACT is mandatory..)
      if ( (not defined $category_s) || $category_s eq 'VARIABLE' )
      {
        $paraOther_h{$name_s} = "VAR_INTF_ACT";
      }
      elsif ( $category_s eq 'CONSTANT' )
      {
        $paraOther_h{$name_s} = "CONST_INTF_ACT";
      }
    }

    # Case 6: special interfaces
    if ( defined $interface_s
     &&  $interface_s ne 'if_none'
     &&  $interface_s ne 'if_var'
     &&  $interface_s ne 'if_config'
     &&  $interface_s ne 'if_act'
     &&  $interface_s ne 'if_dset' )
    {
      $paraOther_h{$name_s} = "OTHER";
    }
  }
  # Put all parameters in one hash for ease of access, also add the invalid one
  my %para_h = ( "INVALID"=>"INVALID", %paraVarGrp_h, %paraVar_h, %paraConst_h, %paraOther_h );

  ########################################################
  # Generate the association between Callback and Parameter/Group
  my %paraCbk_h;
  foreach my $name_s (keys %{$cfg_ph->{LOC_PARA_IN}})
  {
    my $cbFunc_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{CBFUNC};
    my $group_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{GRP};

    # Default is null pointer
    $cbFunc_s = $cfg_ph->{CFG_NULL_PTR} if not defined $cbFunc_s;

    # Check if this parameter is actually used in our configuration
    if ( defined ($para_h{$name_s}) )
    {
        # CONST, VAR, CONFIG parameters
        $paraCbk_h{$cbFunc_s}{$name_s} = 1;
    }
    # Check if this var group is actually used in our configuration
    if ( defined $group_s && defined $para_h{$group_s} )
    {
        # VARGRP parameters
        $paraCbk_h{$cbFunc_s}{$group_s} = 1;
    }
  }

  ########################################
  # Generate order of arrays = lists
  # For generating things, we always these arrays, not the hashes!
  # This way, the order is always the same!
  my @paraListCbk_a = sort keys %paraCbk_h;
  my @paraListVar_a = sort keys %paraVar_h;
  my @paraListVarGrp_a = sort keys %paraVarGrp_h;
  my @paraListConst_a = sort keys %paraConst_h;
  my @paraListOther_a = sort keys %paraOther_h;
  # The first parameter with index 0 is invalid
  my @paraList_a = ( "INVALID", @paraListVarGrp_a, @paraListVar_a, @paraListConst_a, @paraListOther_a );

  ########################################
  # Generate defines
  foreach my $idx_s (0..$#paraList_a)
  {
    $out_ph->{C_DEFINES}{INJS_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_PARA_IDX_".uc($paraList_a[$idx_s])} = $idx_s;
  }
  $out_ph->{C_DEFINES}{INJS_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA"}        = (scalar @paraList_a);
  $out_ph->{C_DEFINES}{INJS_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA_VAR"}    = (scalar @paraListVar_a);
  $out_ph->{C_DEFINES}{INJS_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA_VARGRP"} = (scalar @paraListVarGrp_a);
  $out_ph->{C_DEFINES}{INJS_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA_CONST"}  = (scalar @paraListConst_a);
  $out_ph->{C_DEFINES}{INJS_PARA_IDX_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_PARA_CBK"}    = (scalar @paraListCbk_a);
  # Make sure, everything fits into struct rba_IoExtFscInjS_ParaInfo_tst (max 256 => 0..255)
  if ( @paraListVar_a >= $cfg_ph->{MAX_PARAINFO_INDEX}
    || @paraListVarGrp_a >= $cfg_ph->{MAX_PARAINFO_INDEX}
    || @paraListConst_a >= $cfg_ph->{MAX_PARAINFO_INDEX}
    || @paraListCbk_a >= $cfg_ph->{MAX_PARAINFO_INDEX} )
  {
    rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GenerateCParameterInfo()\n".
                       "# Index does not fit in rba_IoExtFscInjS_ParaInfo_tst:\n".
                       "# Parameters var: @paraListVar_a vargrp: @paraListVarGrp_a".
                                 " const: @paraListConst_a callbacks: @paraListCbk_a\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
  }

  ############################
  # Generate ParaInfo array
  my $xParaInfo_s = $cfg_ph->{ARRDEF_INJS_XPARAINFO_ARRAY}."\n{\n";
  foreach my $idx_s (0..$#paraList_a)
  {
    my $name_s = $paraList_a[$idx_s];
    my $type_s = $para_h{$name_s};
    my $typeOut_s = $cfg_ph->{COMP_UC}."_PARA_TYPE_".uc($type_s);
    my $unitOut_s =  $cfg_ph->{COMP_UC}."_UNIT_NONE";
    my $valueIdxOut_s = 0;
    my $cbkIdxOut_s = 0;

    # Generate C-Unit, only NS is used.. its no need to put it to LOC_PARA_IN table (maybe later..)
    if (defined($cfg_ph->{LOC_PARA_IN}{$name_s}{UNIT})
             && $cfg_ph->{LOC_PARA_IN}{$name_s}{UNIT} eq "ns") { $unitOut_s = $cfg_ph->{COMP_UC}."_UNIT_NS" }

    # Generate Type index for Const (-> ConstArray)
    foreach my $constIdx_s (0..$#paraListConst_a)
    {
      if ($paraListConst_a[$constIdx_s] eq $name_s) {$valueIdxOut_s = $constIdx_s}
    }
    # Generate Type index for VarGrp (-> VarGrpAddr)
    foreach my $varGrpIdx_s (0..$#paraListVarGrp_a)
    {
      if ($paraListVarGrp_a[$varGrpIdx_s] eq $name_s) {$valueIdxOut_s = $varGrpIdx_s}
    }
    # Generate Type index for Var (-> VarAddr + VarRuntimeOffs)
    foreach my $varIdx_s (0..$#paraListVar_a)
    {
      if ($paraListVar_a[$varIdx_s] eq $name_s) {$valueIdxOut_s = $varIdx_s}
    }
    # Generate Callback index
    {
      # @paraListCbk_a gives order/index of callback functions
      for my $cbkIdx_s (0..$#paraListCbk_a)
      {
        # paraCbk_h gives parameter associated with callbacks
        foreach my $paraName_s (keys %{$paraCbk_h{$paraListCbk_a[$cbkIdx_s]}})
        {
          if ($paraName_s eq $name_s)
          {
            # Callback found the first time?
            if (0 == $cbkIdxOut_s) { $cbkIdxOut_s = $cbkIdx_s; last }
            # Callback found again -> error
            else
            {
              rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GenerateCParameterInfo()\n".
                                 "# $paraName_s has more than one callback function!\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
            }
          }
        }
      }
    }

    # Generate Runtime Offset
    my $xRTOffsOut_s = 0;
    my $ofsName_s = $name_s;
    # If this is a end of count value, search for the offset, else we stay at 0 since there is no correction
    if ($ofsName_s =~ s/_EOC$/_OFS/ && defined $cfg_ph->{LOC_PARA_IN}{$ofsName_s})
    {
      $xRTOffsOut_s = $cfg_ph->{LOC_PARA_IN}{$ofsName_s}{SETVAL};
    }

    # Generate initialisation for array member rba_IoExtFscInjS_ParaInfo_tst
    $xParaInfo_s .= "    {\n";
    $xParaInfo_s.= sprintf ( "        %-45s /* %-10s %25s */\n", $typeOut_s.","     , "xType_en", "[$idx_s] $name_s");
    $xParaInfo_s.= sprintf ( "        %-45s /* %-10s %25s */\n", $unitOut_s.","     , "xUnit_en", "");
    $xParaInfo_s.= sprintf ( "        %-45s /* %-25s %10s */\n", $xRTOffsOut_s.","  , "xRTOffset_s16", "");
    $xParaInfo_s.= sprintf ( "        %-45s /* %-25s %10s */\n", $valueIdxOut_s."," , "xValueIdx_u8", "");
    $xParaInfo_s.= sprintf ( "        %-45s /* %-25s %10s */\n", $cbkIdxOut_s       , "xCallbackIdx_u8", "");
    $xParaInfo_s .= "    }";
    $xParaInfo_s .= "," if( $name_s ne $paraList_a[-1] );
    $xParaInfo_s .= "\n";
  }
  $xParaInfo_s .= "};\n";
  $out_ph->{C_ARRAYS}{INJS_XPARAINFO_ARRAY} = $xParaInfo_s;

  ############################
  # Generate ParaCbk array
  my $xParaCbk_s = $cfg_ph->{ARRDEF_INJS_XPARACBK_ARRAY}."\n{\n";
  foreach my $name_s (@paraListCbk_a)
  {
    my $list_s = join ",\n"." "x58, sort keys %{$paraCbk_h{$name_s}};
    $list_s = "parameter w/o cbk" if ($name_s eq $cfg_ph->{CFG_NULL_PTR});
    # Cosmetics / MISRA
    my $comma_s = " ";
    $comma_s = "," if( $name_s ne $paraListCbk_a[-1] );
    # Add & operator for callback functions
    my $deref_s = " ";
    $deref_s = "&" if ($name_s ne $cfg_ph->{CFG_NULL_PTR});
    $xParaCbk_s .= sprintf("    %-50s /* %-20s */\n",$deref_s.$name_s.$comma_s,$list_s);
  }
  $xParaCbk_s .= "};\n";
  $out_ph->{C_ARRAYS}{INJS_XPARACBK_ARRAY} = $xParaCbk_s;

  ############################
  # Generate ParaConst array
  my $xParaConst_s = $cfg_ph->{ARRDEF_INJS_XPARACONST_ARRAY}."\n{\n";
  foreach my $name_s (@paraListConst_a)
  {
    my $value_s = $cfg_ph->{LOC_PARA_OUT_CDEFINE}{$name_s}{CODEVALUE};
    # Cosmetics / MISRA
    my $comma_s = " ";
    $comma_s = "," if( $name_s ne $paraListConst_a[-1] );
    $xParaConst_s .= sprintf("    %-5s /* %-20s */\n",$value_s.$comma_s,$name_s);
  }
  $xParaConst_s .= "};\n";
  $out_ph->{C_ARRAYS}{INJS_XPARACONST_ARRAY} = $xParaConst_s;

  ########################################################
  # Generate ParaVarAddr arrays, one for each DRAMINST
  foreach my $devch_s (keys %{$cfg_ph->{CFG_USED_CHANNEL}})
  {
    my $draminst_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{DRAMINST_IDX};
    my $xParaVarMap_s = sprintf ($cfg_ph->{ARRDEF_INJS_XPARAVARADDR_ARRAY}."\n{\n", $draminst_s);
    $xParaVarMap_s .= "    /* No variable parameters with interface */\n" if (@paraListVar_a == 0);
    foreach my $name_s (@paraListVar_a)
    {
      my $location_s;

      # Simple parameter location
      $location_s = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$name_s}{DRAMADDR};

      # Cosmetics / MISRA
      my $comma_s = " ";
      $comma_s = "," if( $name_s ne $paraListVar_a[-1] );
      $xParaVarMap_s .= sprintf("    %-5s /* %-20s */\n",$location_s.$comma_s,$name_s);
    }
    $xParaVarMap_s .= "};\n";
    $out_ph->{C_ARRAYS}{"INJS_XPARAVARADDR_ARRAY"."_".$draminst_s} = $xParaVarMap_s;
  }

  ########################################################
  # Generate ParaVarGrpAddr arrays, one for each DRAMINST
  foreach my $devch_s (keys %{$cfg_ph->{CFG_USED_CHANNEL}})
  {
    my $draminst_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{DRAMINST_IDX};
    my $xParaVarGrpMap_s = sprintf ($cfg_ph->{ARRDEF_INJS_XPARAVARGRPADDR_ARRAY}."\n{\n", $draminst_s);
    $xParaVarGrpMap_s .= "    /* No variable parameter groups with interface */\n" if (@paraListVarGrp_a == 0);
    foreach my $name_s (@paraListVarGrp_a)
    {
      my $location_s;

      # Group location -> search for first group member
      foreach my $searchName_s (keys %{$cfg_ph->{LOC_PARA_IN}})
      {
        my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$searchName_s};
        my $paraOut_ph = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$searchName_s};
        if ( defined $paraIn_ph->{GRP}
          && $paraIn_ph->{GRP} eq $name_s # ..which is a group in this case
          && $paraOut_ph->{GRPIDX} == 0)
        {
          $location_s = $paraOut_ph->{DRAMADDR};
        }
      }
      # Cosmetics / MISRA
      my $comma_s = " ";
      $comma_s = "," if( $name_s ne $paraListVarGrp_a[-1] );
      $xParaVarGrpMap_s .= sprintf("    %-5s /* %-20s */\n",$location_s.$comma_s,$name_s);
    }
    $xParaVarGrpMap_s .= "};\n";
    $out_ph->{C_ARRAYS}{"INJS_XPARAVARGRPADDR_ARRAY"."_".$draminst_s} = $xParaVarGrpMap_s;
  }

  ########################################################
  # Generate defines for parameters without interface
  foreach my $name_s (keys %{$cfg_ph->{LOC_PARA_OUT_CDEFINE}})
  {
    # Case 3: CONST parameter, CONFIG interface
    my $interface_s = $cfg_ph->{LOC_PARA_IN}{$name_s}{INTERFACE};
    if ( defined $interface_s && $interface_s eq 'if_none' )
    {
      $out_ph->{C_DEFINES}{INJS_PARA_DEFINES}{$cfg_ph->{COMP_UC}."_".uc($name_s)}
        = $cfg_ph->{LOC_PARA_OUT_CDEFINE}{$name_s}{CODEVALUE};
    }
  }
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
    foreach my $group_s (keys %{$cfg_ph->{LOC_GRP_ORDER}})
    {
      my $structStr_s = "typedef struct {\n";
      my $structName_s;

      # These are necessary to check, if we generated all struct members
      my $maxPara_s = @{$cfg_ph->{LOC_GRP_ORDER}{$group_s}};
      my $numPara_s = 0;

      # Loop over all parameters from this group as located in DRAM
      foreach my $para_s (@{$cfg_ph->{LOC_GRP_ORDER}{$group_s}})
      {
        # To do list for generator
        my @paraQueue_a;

        # Get reference to parameter description hash
        my $paraIn_ph = $cfg_ph->{LOC_PARA_IN}{$para_s};
        $structName_s = $paraIn_ph->{'CSTRUCT'.$structType_s};

        # If these two are defined, we have to generate srtuct members for two 8 bit values
        my $paraHi_s  = $paraIn_ph->{DRAMHI};
        my $paraLo_s  = $paraIn_ph->{DRAMLO};

        # We usually process 16 bit values, that's easy..
        if ( defined $structName_s )
        {
          push (@paraQueue_a, $para_s);
        }
        # If c struct member is not defined for 16 bit, search for two 8 bit members..
        elsif (defined $paraHi_s && defined $paraLo_s)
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
              $maxPara_s ++;
            }
            else
            {
              # names equal.. this is the case for two 8 bit values combined in 16 bit
              # we only have one struct member here (usually 16 bit)
              push (@paraQueue_a, $paraLo_s);
            }
          }
        }

        # Now we now what parameters to process, @paraQueue_a might also be empty ;)
        foreach my $paraProc_s (@paraQueue_a)
        {
          my $paraTodo_ph = $cfg_ph->{LOC_PARA_IN}{$paraProc_s};

          # use CTYPEH, CTYPEP, CNAMEH, CNAMEP depending on $structType_s
          if ( defined $paraTodo_ph->{'CTYPE'.$structType_s}
            && defined $paraTodo_ph->{'CNAME'.$structType_s}
            && defined $paraTodo_ph->{'COMMENT'} )
          {
            $structStr_s .= sprintf("    %-6s %-20s /* %-80s */\n",$paraTodo_ph->{'CTYPE'.$structType_s}
                                                                  ,$paraTodo_ph->{'CNAME'.$structType_s}.";"
                                                                  ,$paraTodo_ph->{'COMMENT'});
            $numPara_s++;
          }
        }
      }
      # if at least one struct member available -> check that all members are available
      if ($numPara_s != 0 && $maxPara_s != $numPara_s)
      {
        rba_IoExtFscInjS_EcucProc::Exit("# DRAM group $group_s: we should generate a struct to access\n".
                           "#                      this DRAM group, but not all parameters\n".
                           "#                      of LOC_PARA_IN have a CSTRUCTH/CSTRUCTH\n", $cfg_ph->{AAA_CFGSET_SUFFIX} );
      }
      if ($numPara_s > 0)
      {
        $structStr_s .= "} ".$cfg_ph->{COMP_CC}."_".$structName_s.";\n";
        $out_ph->{C_DEFINITIONS}{INJS_DRAM_STRUCTS_DEFINITION} .= $structStr_s . "\n";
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
# - generates c-code content in $out_ph, with arrays containing init values for each dram instance
#
####################################################################################################
sub GenerateCDRamInitArrays
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  my $totalSize = 0;

  # Generate FLASH content for dram init (will be modified during runtime + copied to RAM buffer)
  # Sort channels to create dram instance arrays in this order: DRamInst0 ... DRamInst1 ...
  foreach my $devch_s
  ( sort { $cfg_ph->{CFG_USED_CHANNEL}{$a}{DRAMINST_IDX} <=> $cfg_ph->{CFG_USED_CHANNEL}{$b}{DRAMINST_IDX} }
    keys %{$cfg_ph->{CFG_USED_CHANNEL}} )
  {
    # Create array declaration:
    my $dramInstIdx_s  = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{DRAMINST_IDX};
    my $dramInstSize_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{DRAMINST_SIZE};
    my $dramcontentinit_s .= sprintf ($cfg_ph->{ARRDEF_INJS_DRAM_INIT_CONTENT_ARRAY}."\n{\n", $dramInstIdx_s, $dramInstSize_s);

    # Create array content:
    foreach my $key_s
    ( sort { $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$a}{DRAMADDR} <=> $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$b}{DRAMADDR} }
      keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}} )
    {
      # Get attributes for this paramater
      my $value_s    = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$key_s}{CODEVALUE};
      my $location_s = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$key_s}{DRAMADDR};
      my $comment_s  = $cfg_ph->{LOC_PARA_IN}{$key_s}{COMMENT};

      # Only add a colon, if this is not the last line
      my $colon_s = " "; $colon_s = "," if ( $location_s < ($dramInstSize_s - 1) );

      # Generate array value
      $dramcontentinit_s .= sprintf("    0x%04x%s    /* %d:0x%02x : %-25s %-70s */\n", $value_s, $colon_s, $dramInstIdx_s, $location_s, $key_s, $comment_s );
    }

    $totalSize += $dramInstSize_s;

    # End array and continue with next array = next channel = next dram instance
    $dramcontentinit_s .= "};\n";
    $out_ph->{C_ARRAYS}{"INJS_DRAM_INIT_CONTENT_ARRAY"."_".$dramInstIdx_s } = $dramcontentinit_s;
  }

  # Generate define for dram init size
  $out_ph->{C_DEFINES}{INJS_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_DRAMINITWORDS"} = $totalSize;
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

  my $det_s   = $cfg_ph->{LOC_PARA_IN}{DevErrorDetect}{INTVAL};
  my $vin_s   = $cfg_ph->{LOC_PARA_IN}{VersionInfoApi}{INTVAL};

  # reflects the default value in paramdef and can be removed as soon as BCT supports default values
  $vin_s   = "STD_ON"  if not defined $vin_s;
  $det_s   = "STD_OFF" if not defined $det_s;

  # common defines required by autosar
  $out_ph->{C_DEFINES}{INJS_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_CFG_MODULE_ACTIVE"} = "STD_ON";
  $out_ph->{C_DEFINES}{INJS_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_CFG_DEV_ERROR_DETECT"} = $det_s;
  $out_ph->{C_DEFINES}{INJS_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_CFG_VERSION_INFO_API"} = $vin_s;

  # generate bank, injector, dram limits
  $out_ph->{C_DEFINES}{INJS_BANK_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_BANKS"} = $cfg_ph->{NUM_BANKS};
  $out_ph->{C_DEFINES}{INJS_INJECTOR_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_INJECTORS"} = $cfg_ph->{NUM_INJECTORS};
  $out_ph->{C_DEFINES}{INJS_DRAM_INSTANCE_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_DRAMINSTS"} = $cfg_ph->{NUM_DRAMINSTS};
  $out_ph->{C_DEFINES}{INJS_DRAM_INSTANCE_DEFINES}{$cfg_ph->{COMP_UC}."_DRAMINST0"} = '0u';
  $out_ph->{C_DEFINES}{INJS_DRAM_INSTANCE_DEFINES}{$cfg_ph->{COMP_UC}."_BANK0"} = '0u';
  $out_ph->{C_DEFINES}{INJS_DRAM_INSTANCE_DEFINES}{$cfg_ph->{COMP_UC}."_INJ0"} = '0u';

  # generate chip count and (InjS-used) channel count
  $out_ph->{C_DEFINES}{INJS_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_DEVS"} = $cfg_ph->{NUM_DEVS};
  $out_ph->{C_DEFINES}{INJS_COMMON_DEFINES}{$cfg_ph->{COMP_UC}."_NUM_USED_CHANNELS"} = $cfg_ph->{NUM_USED_CHANNELS};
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
    'Get'.'_'.'if_act'      => "GetVar",
    'Get'.'_'.'if_ticnt'    => "GetVar",
    'Get'.'_'.'if_dsel'     => "GetVar",
    'Get'.'_'.'if_diagact'  => "GetVar",
    'Set'.'_'.'if_dset'     => "SetDSet",
    'Set'.'_'.'if_var'      => "SetVar",
    'Set'.'_'.'if_act'      => "SetVar",
    'Set'.'_'.'if_ticnt'    => "SetVar",
    'Set'.'_'.'if_dsel'     => "SetVar",
    'Set'.'_'.'if_diagact'  => "SetVar",
    'Init'.'_'.'if_dset'    => "InitDSet",
    'Init'.'_'.'if_var'     => "InitVar",
    'Init'.'_'.'if_act'     => "InitVar",
    'Init'.'_'.'if_ticnt'   => "InitVar",
    'Init'.'_'.'if_dsel'    => "InitVar"
  };

  # Hash used to detect if push data for SignalType is unique
  my %sigTypUniq_h;

  # Build signal specific push data for IoSigFsc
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
        # special case for DSET_x -> use group name as signal name
        if ( $interface_s eq 'if_dset' )
        {
          my ($dSetNum_s) = $group_s =~ /DSet(\d+)/;
          $signalName_s = "DSET_".$dSetNum_s;
        }

        $signals_ph->{$signalName_s}{SignalAlias} = $cfg_ph->{IOSIG_UC} . "_". $cfg_ph->{IOSIG_PFX} . $signalName_s;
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

  # Build GetInjDiag signals
  for (my $i = 0; $i < $cfg_ph->{NUM_INJECTORS}; $i++)
  {
    my $signalName_s = "DIAG_".$i;
    $signals_ph->{$signalName_s}{SignalType} //= []; # only if not defined..
    push (@{$signals_ph->{$signalName_s}{SignalType}}, "GetDiag");
    $signals_ph->{$signalName_s}{SignalAlias} = $cfg_ph->{IOSIG_UC} . "_". $cfg_ph->{IOSIG_PFX} . $signalName_s;
  }

  # Build GetCErr signals
  for (my $i = 0; $i < $cfg_ph->{NUM_DEVS}; $i++)
  {
    my $signalName_s = "CERR_".$i;
    $signals_ph->{$signalName_s}{SignalType} //= []; # only if not defined..
    push (@{$signals_ph->{$signalName_s}{SignalType}}, "GetDiag");
    # old style complex driver interface - 0_CERR has to be provided but is not allowed as AUTOSAR/BCT shortname -> use alias feature
    $signals_ph->{$signalName_s}{SignalAlias} = $cfg_ph->{IOSIG_UC} . "_". $cfg_ph->{IOSIG_PFX} . $i . "_CERR";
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

  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    my $devch_s         = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCH"};
    my $devchseq_s      = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"};

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # D O   T H E   D R A M   B L O C K
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    my $dramBlock_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{DramBlock_KG}{$cfg_ph->{COMP_SH}} //= {}; # only if not defined..
    foreach my $name_s (keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}} )
    {
      my $offset_s    = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$name_s}{DRAMADDR};
      my $codeValue_s = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$name_s}{CODEVALUE};
      my $grpIdx_s    = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$name_s}{GRPIDX};
      my $grpName_s   = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$name_s}{GRPNAME};
      my $conv_s      = $cfg_ph->{LOC_PARA_IN}{$name_s}{CONV};
      my $class_s     = $cfg_ph->{LOC_PARA_IN}{$name_s}{CLASS};
      my $desc_s      = $cfg_ph->{LOC_PARA_IN}{$name_s}{COMMENT};
         $desc_s .=" ". $cfg_ph->{LOC_PARA_IN}{$name_s}{HISTORY};
      if (not defined $offset_s)
      {
        rba_IoExtFscInjS_EcucProc::Exit("# GeneratePushDataDramBlock: DRAMADDR is missing, but must be pushed as rba_IoExtFscSrv_Dram__KEY! \n", $cfg_ph->{AAA_CFGSET_SUFFIX});
      }
      if (not defined $codeValue_s)
      {
        rba_IoExtFscInjS_EcucProc::Exit("# GeneratePushDataDramBlock: CODEVALUE is missing, but must be pushed as rba_IoExtFscSrv_DramRegVal! \n", $cfg_ph->{AAA_CFGSET_SUFFIX});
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
      my $phyVal_s = ConvCodeToPhysValue ($cfg_ph, $name_s, $codeValue_s, $conv_s);

      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordClass} = $class_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordConvMethod} = $srvConv_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordDesc} = $desc_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordIntVal} = $codeValue_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordPhyVal} = $phyVal_s;
      $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordName} = $name_s;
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
        ########################
        # For currents we have to get resistance and gain values
        # Since we converted resistance and gain values first, we can safely use their INTVAL's
        my $resistance_s = undef;
        my $gain_s = undef;
        if ($name_s =~ /DSet\d+_([PHB])CUR([LH])/)   #Pull Hold Boost / Low High
        {
          $resistance_s = $cfg_ph->{LOC_PARA_IN}{CurrCompResistance}{INTVAL} * 1000;
          $gain_s = $cfg_ph->{LOC_PARA_IN}{GAINPULL}{INTVAL} * 1000  if $1 eq 'P';
          $gain_s = $cfg_ph->{LOC_PARA_IN}{GAINHOLD}{INTVAL} * 1000  if $1 eq 'H';
          $gain_s = $cfg_ph->{LOC_PARA_IN}{GAINBOOST}{INTVAL} * 1000 if $1 eq 'B';
        }
        if (not defined $resistance_s || not defined $gain_s)
        {
          rba_IoExtFscInjS_EcucProc::Exit("# GeneratePushDataDramBlock: resistance of shunt or gain missing for mA2Dac8Val conversion method \n", $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
        my $par_ph = $dramBlock_ph->{DramBlockWord_KG}{$offset_s}{DramBlockWordConvParameter_KG} //= {}; # only if not defined..
        $par_ph->{shunt} = { DramBlockWordConvParameterValue => $resistance_s };
        $par_ph->{gain}  = { DramBlockWordConvParameterValue => $gain_s };
      }
    }
  }
}

####################################################################################################
#
# GeneratePushDataFlags
#
# This routine generates all required push data with focus on (flagbus-) flags
# -> $cfg_ph->{PUSH_SRV}
#
####################################################################################################
sub GeneratePushDataFlags
{
  my $cfg_ph = $_[0];

  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    my $devchseq_s      = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"};
    my $seq_s           = $cfg_ph->{CFG_BANK}[$idxBank_s]{"SEQ"};
    my $bankNum_s       = $cfg_ph->{CFG_BANK}[$idxBank_s]{"NUM"};

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # D O   T H E   F L A G S
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    my %flags_h;
    $flags_h{"MulBoostActv"} = "1=This bank is in boost phase";
    $flags_h{"AsyncModeEna"} = "0=DCDC off; 1=DCDC on";
    $flags_h{"FscInjSbegin"} = "0=$cfg_ph->{COMP_SH} has initialized flag_MulBoostActv (for EDC17 compatibility)";
    foreach my $name_s (sort(keys(%flags_h)))
    {
      my $desc_s = $flags_h{$name_s};
      my $flag_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Flag_KG}{$name_s} //= {}; # only if not defined..
      $flag_ph->{FlagDesc} = "[".$cfg_ph->{COMP_SH}."] $devchseq_s ".$desc_s;
      if ("AsyncModeEna" ne $name_s) { $flag_ph->{FlagType} = "flagbit"; } # this pin will be configured by DCDC
    }

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # S T A T E   S I G N A L   F O R   T H I S   B A N K
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    my $stateFlag_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Flag_KG}{"InjSStateBank".$bankNum_s} //= {}; # only if not defined..
    $stateFlag_ph->{FlagDesc} = 'used by '.$cfg_ph->{COMP_CC}.' for dataset selection, measurement, pull phase timing, .. depending on config';
    $stateFlag_ph->{FlagName} = $cfg_ph->{CFG_BANK}[$idxBank_s]{"STATE"};
    $stateFlag_ph->{FlagPolarity} = 'no'; # Flag signal is not inverted
    $stateFlag_ph->{FlagType} = 'input';  # Flag signal is normal function input

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # S T A R T   S I G N A L S
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{SmartStart} = 'enable';
    my $act_s = $cfg_ph->{LOC_PARA_IN}{ACT}{INTVAL};
    foreach my $i (0..($cfg_ph->{CFG_BANK}[$idxBank_s]{"NUMINJ"})-1)
    {
      # Start signal for InjS
      my $startFlag_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Flag_KG}{"Start".$cfg_ph->{COMP_SH}.$cfg_ph->{CFG_BANK}[$idxBank_s]{"SIGNAL_".$i}} //= {}; # only if not defined..
      $startFlag_ph->{FlagDesc} = 'used by '.$cfg_ph->{COMP_CC}.' for the external trigger signal of an injection';
      $startFlag_ph->{FlagName} = 'Start'.$cfg_ph->{CFG_BANK}[$idxBank_s]{"START_".$i};
      $startFlag_ph->{FlagPolarity} = 'inv';  # Start signal is inverted
      $startFlag_ph->{FlagType} = 'flagpin';  # Start signal is special function input

      # Start register bit init
      if ( (not defined $act_s) || ($act_s & (1 << $cfg_ph->{CFG_BANK}[$idxBank_s]{"SIGNAL_".$i})) )
      {
         # Only set start reg bit for this start signal, if configuration of ACT parameter allows this
         $startFlag_ph->{FlagState} = 'active'; # Start signal is active at init
      }
      else
      {
         $startFlag_ph->{FlagState} = 'inactive'; # Start signal is inactive at init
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

  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    my $dev_s           = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEV"};
    my $devch_s         = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCH"};
    my $devchseq_s      = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"};
    my $seq_s           = $cfg_ph->{CFG_BANK}[$idxBank_s]{"SEQ"};

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # D O   T H E   P R E D R I V E R S   A N D   H W   C O N F I G
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

    # Generate driver definitions for HS(=>HS), BS(=>HS or LS)
    # (LS for 3 cyl, 3 bank, 1 asic config)
    foreach my $type_s ("BS","HS")
    {
      my $drv_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Driver_KG}{$cfg_ph->{CFG_BANK}[$idxBank_s]{$type_s}} //= {}; # only if not defined..
      $drv_ph->{DriverSlewFalling}      = $cfg_ph->{LOC_PARA_IN}{"SLEWR".$type_s}{INTVAL}; # SLEWRHS or SLEWRBS
      $drv_ph->{DriverSlewRising}       = $cfg_ph->{LOC_PARA_IN}{"SLEWR".$type_s}{INTVAL}; # The same value for falling and rising
      $drv_ph->{DriverInvert}           = 'no';
      $drv_ph->{DriverDrvEnSensitivity} = 'yes';
      $drv_ph->{DriverRouting}          = 'sequencer';
      if ($cfg_ph->{CFG_BANK}[$idxBank_s]{$type_s."TYPE"} ne "LS" )
      {
        $drv_ph->{DriverGroundRef} //= []; # only if not defined..
        foreach my $i (0..($cfg_ph->{CFG_BANK}[$idxBank_s]{"NUMINJ"})-1)
        {
          push (@{$drv_ph->{DriverGroundRef}}, $cfg_ph->{CFG_BANK}[$idxBank_s]{"LS_".$i});
        }
      }
    }

    # Generate driver definitions for LS(=>LS) + signal list
    foreach my $i (0..($cfg_ph->{CFG_BANK}[$idxBank_s]{"NUMINJ"})-1)
    {
      my $lsDrv_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Driver_KG}{$cfg_ph->{CFG_BANK}[$idxBank_s]{"LS_".$i}} //= {}; # only if not defined..
      $lsDrv_ph->{DriverSlewFalling}      = $cfg_ph->{LOC_PARA_IN}{SLEWRLS}{INTVAL};
      $lsDrv_ph->{DriverSlewRising}       = $cfg_ph->{LOC_PARA_IN}{SLEWRLS}{INTVAL};
      $lsDrv_ph->{DriverInvert}           = 'no';
      $lsDrv_ph->{DriverDrvEnSensitivity} = 'yes';
      $lsDrv_ph->{DriverRouting}          = 'sequencer';

      my $signals_pa = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Signal} //= []; # only if not defined..
      push (@{$signals_pa}, "INJS".$cfg_ph->{CFG_BANK}[$idxBank_s]{"SIGNAL_".$i});
    }

    # Push my own DAC
    my $dac_s  = "Dac".$cfg_ph->{CFG_BANK}[$idxBank_s]{"DAC"}; # Dac1..Dac6
    my $dac_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{CurrComp_KG}{$dac_s} //= {}; # only if not defined..
    $dac_ph->{CurrCompFilterLen}=$cfg_ph->{LOC_PARA_IN}{"CurrCompFilterLen"}{SETVAL};   # use orig. conf value for pushing to Srv
    $dac_ph->{CurrCompFilterType}=$cfg_ph->{LOC_PARA_IN}{"CurrCompFilterType"}{SETVAL}; # use orig. conf value for pushing to Srv

    # Reset behaviour for status register and auto diag register
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{RegErrReset} = 'reset';      # required by microcode implementation
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{RegStatusReset} = 'reset';   # required by microcode implementation
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{RegControlSplit} = 'enable'; # required by c implementation
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{DacSettlingTime} = 2334;     # default 2334 ns (all comps use the same setting -> dac_settling_time)
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{DacOffCompPre} = 0x48;       # 0x48 * 24MHz = 3us offset comp clock (T_ck_ofscmp_per)
                                                                          # R-ID-G1-INJS-0102 time to wait after "stoc off" until LS on / set GAIN:
                                                                          # at least 2 * T_ck_ofscmp_per = 6 us -> prerun phase is 20 us -> OK

    # Push Conter 3 prescaler
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Cnt3Pre} = $cfg_ph->{LOC_PARA_IN}{"COUNTER3_PRESCALER"}{SETVAL}; # required by microcode implementation
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Cnt4Pre} = $cfg_ph->{LOC_PARA_IN}{"COUNTER4_PRESCALER"}{SETVAL}; # required by microcode implementation

    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    # D O   T H E   D E V I C E   D I A G   E N T R Y
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Diag} = [ "INJS_".$dev_s."_CERR" ]; # paramdef 0..* -> array!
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

  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    my $dev_s           = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEV"};
    my $devch_s         = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCH"};
    my $devchseq_s      = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"};
    my $numBank_s       = $cfg_ph->{CFG_BANK}[$idxBank_s]{"NUM"};
    my $refseq_s        = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"REFSEQ"};
    my $dramInstSize_s  = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_SIZE"};
    my $dramInstIdx_s   = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_IDX"};
    my $dramInstStart_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"DRAMINST_INITBUF_IDX"};
    my $devchrefseq_s   = $devch_s."SEQ".$refseq_s;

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

      # Generate the full id of this method including devchseq string and optional dram instance index
      $id_s = sprintf($id_s, $devchseq_s, $dramInstIdx_s);

      # Generate index and other stuff for different method types:
      if    ($type_s eq "m_type_seq")      { $buf_s = sprintf($buf_s,$numBank_s)     }
      elsif ($type_s eq "m_type_draminst") { $buf_s = sprintf($buf_s,$dramInstIdx_s) }
      elsif ($type_s eq "m_type_seq_diag")
      {
        # Find out group size of group SeqXDiag
        if (defined ($cfg_ph->{LOC_GRP_ORDER}{"Seq0Diag"}))
        {
          $count_s = @{$cfg_ph->{LOC_GRP_ORDER}{"Seq0Diag"}};
        }
        elsif (defined ($cfg_ph->{LOC_GRP_ORDER}{"Seq1Diag"}))
        {
          $count_s = @{$cfg_ph->{LOC_GRP_ORDER}{"Seq1Diag"}};
        }
        else
        {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GeneratePushData()\n".
                                         "# Size of group SeqXDiag is not known!\n", $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
      }
      elsif ($type_s eq "m_type_draminst_dset")
      {
        $buf_s = sprintf($buf_s,$dramInstIdx_s);

        # Find out group size of group DSetX
        $count_s = undef;
        foreach my $i (0..$cfg_ph->{MAX_DATASET}-1)
        {
          if (defined ($cfg_ph->{LOC_GRP_ORDER}{"DSet".$i}))
          {
            $count_s = @{$cfg_ph->{LOC_GRP_ORDER}{"DSet".$i}};
          }
        }
        if (not defined $count_s)
        {
          rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GeneratePushData()\n".
                                         "# Size of group DSetX is not known!\n", $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
      }
      elsif ($type_s eq "m_type_draminst_init")
      {
        # We only have one buffer to init all DRAM instances
        # but we push ( "start index" + size ) for each dram instance individually
        # We apply the index in the init buffer of this dram instance..
        $buf_s = sprintf($buf_s,$dramInstStart_s);

        # .. and the dram instance size.
        $count_s = $dramInstSize_s;
      }
      else
      {
        rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GeneratePushData()\n".
                           "# Type $type_s of method $key_s is unknown!\n", $cfg_ph->{AAA_CFGSET_SUFFIX});
      }

      # Push only dram instance specific method, when (now) we proceed the reference sequencer for this dram inst
      if (  not ($type_s =~ /m_type_draminst/)
             || ($type_s =~ /m_type_draminst/ && $devchrefseq_s eq $devchseq_s) )
      {
        my $method_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Method_KG}{$id_s} //= {}; # only if not defined..
        $method_ph->{MethodBufFile} = $header_s;
        $method_ph->{MethodBufName} = $buf_s;
        $method_ph->{MethodDir} = $dir_s;
        $method_ph->{MethodNbr} = $count_s;
      }
    }
  }
}

####################################################################################################
#
# GeneratePushDataCodeDefines
#
# This routine generates all required push data with destination FscSrv->CodeDefine
# -> $cfg_ph->{PUSH_SRV}
#
####################################################################################################
sub GeneratePushDataCodeDefines
{
  my $cfg_ph = $_[0];

  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    # Push volt level to Srv
    # Value: 0,100,200,300,400,500,1000,1500,2000,2500,3000,3500 [mV] depending on device type
    my $devchseq_s = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"};
    my $name_s = "VTHRS_FD2ENDVSRC";
    my $define_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{LEADIN}{CodeDefine_KG}{$name_s} //= {}; # only if not defined..
    $define_ph->{CodeDefineAction} = "threshold_v_gen";
    $define_ph->{CodeDefineValue} = $cfg_ph->{LOC_PARA_IN}{FD2ENDVSRC}{INTVAL};
  }
}

####################################################################################################
#
# GeneratePushDataDcdc
#
# This routine generates all required push data with destination dcdc
# -> $cfg_ph->{PUSH_DCDC}
#
####################################################################################################
sub GeneratePushDataDcdc
{
  my $cfg_ph = $_[0];

  ####################################################
  # Generate push content for each dcdc signal
  # - name of fault current feedback #define, e.g. <COMP_CC>_FAULTCURRENTFBK_DCDCx
  # - list of sequencers which use this DAC, so that dcdc can enable the dac settings for InjS through Srv
  # - SWITCHDELAY parameter for each dcdc signal

  # Collect data to have it organized per dcdc signal
  my %comReqName_h;
  my %comReqSeq_h;
  my %switchDelay_h;
  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    my $devch_s      = $cfg_ph->{CFG_BANK}[$idxBank_s]{DEVCH};
    my $devchseq_s   = $cfg_ph->{CFG_BANK}[$idxBank_s]{DEVCHSEQ};
    my $dcdcSig_s    = $cfg_ph->{CFG_BANK}[$idxBank_s]{DCDCSIG};
    my $maxDsblWin_s = $cfg_ph->{CFG_BANK}[$idxBank_s]{DSBLWINBS};
    my $comReqName_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{FAULTCURRFBK};

    ####################
    # Dcdc switch delay (generated from our max disable windows)
    # Build max value of all LS of this bank and the BS, as required by dcdc
    foreach my $idxInjector_s (0..($cfg_ph->{NUM_INJECTORS})-1)
    {
      if ( $idxBank_s == $cfg_ph->{CFG_INJECTOR}[$idxInjector_s]{"BANK"})
      {
        my $dsblWinLs_s = $cfg_ph->{CFG_INJECTOR}[$idxInjector_s]{DSBLWINLS};
        if ( defined $dsblWinLs_s && $dsblWinLs_s > $maxDsblWin_s )
        {
          $maxDsblWin_s = $dsblWinLs_s;
        }
      }
    }
    # Build max value over all banks for this DCDC signal
    $switchDelay_h{$dcdcSig_s} = $maxDsblWin_s if not defined $switchDelay_h{$dcdcSig_s};
    $switchDelay_h{$dcdcSig_s} = $maxDsblWin_s if $switchDelay_h{$dcdcSig_s} < $maxDsblWin_s;

    if ( not defined $maxDsblWin_s )
    {
        rba_IoExtFscInjS_EcucProc::Exit("# ERROR in GeneratePushDataDcdc()\n".
                                       "# Could not find LS or BS disable window for bank $idxBank_s!\n".
                                       "# rba_IoExtFscInjS_DiagSetAdFdbkDsblWin is mandatory!\n", $cfg_ph->{AAA_CFGSET_SUFFIX});
    }

    ####################
    # Dcdc faultcurrent feedback define
    # Store name of #define and list of sequencers locally for generating the push data
    $comReqName_h{$dcdcSig_s} = $comReqName_s;
    $comReqSeq_h{$dcdcSig_s} = [] if not defined $comReqSeq_h{$dcdcSig_s};
    push (@{$comReqSeq_h{$dcdcSig_s}}, $devchseq_s);
  }

  # Generate push data in internal format
  foreach my $dcdcSig_s (keys %comReqName_h)
  {
    my $comReq_ph = $cfg_ph->{PUSH_DCDC}{Signal_KG}{$dcdcSig_s}{SignalCommonName_KG}{$comReqName_h{$dcdcSig_s}} //= {}; # only if not defined..
    $comReq_ph->{SignalCommonNameDest} = $comReqSeq_h{$dcdcSig_s};
    $comReq_ph->{SignalCommonNameType} = "faultcurrent";

    my $para_ph = $cfg_ph->{PUSH_DCDC}{Signal_KG}{$dcdcSig_s}{SignalPara_KG}{"SWITCHDELAY"} //= {}; # only if not defined..
    $para_ph->{SignalParaCategory} = "constant";
    $para_ph->{SignalParaValue} = $switchDelay_h{$dcdcSig_s};
  }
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
#                                     'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                     'Module' => 'rba_IoExtFscInjS',
#                                     'content' => 'sequencer'
#                                   },
#                'DriverVdsRef' => [
#                                    #0
#                                    {
#                                      'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscInjS',
#                                      'content' => 'LS1'
#                                    },
#                                    #1
#                                    {
#                                      'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscInjS',
#                                      'content' => 'LS2'
#                                    },
#                                    #2
#                                    {
#                                      'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscInjS',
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
#                                       'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                       'Module' => 'rba_IoExtFscInjS',
#                                       'content' => 'parameter'
#                                     },
#             'DramBlockWordConv' => {
#                                      'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscInjS',
#                                      'content' => 'ns2tick'
#                                    },
#             'DramBlockWordDesc' => {
#                                      'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscInjS',
#                                      'content' => '[Calculated] EOC value for FD1ACTMEASDLY'
#                                    },
#             'DramBlockWordIntVal' => {
#                                        'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                        'Module' => 'rba_IoExtFscInjS',
#                                        'content' => 19
#                                      },
#             'DramBlockWordName' => {
#                                      'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                      'Module' => 'rba_IoExtFscInjS',
#                                      'content' => 'FD1ACTMEASDLY_EOC'
#                                    },
#             'DramBlockWordPhyUnit' => {
#                                         'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                         'Module' => 'rba_IoExtFscInjS',
#                                         'content' => 'ns'
#                                       },
#             'DramBlockWordPhyVal' => {
#                                        'FileRef' => 'rba_IoExtFscInjS_EcucProc.pm',
#                                        'Module' => 'rba_IoExtFscInjS',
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

  #-------------------------------------------------------------------------------------------
  my $cur_s = "\nCurrent acquisition:\n";
  $cur_s .= "    Shunt impedance   = ".$cfg_ph->{LOC_PARA_IN}{CurrCompResistance}{INTVAL} ." Ohm\n";
  $cur_s .= sprintf("    Gain during Boost = %2.2f \n", $cfg_ph->{LOC_PARA_IN}{GAINBOOST}{INTVAL} );
  $cur_s .= sprintf("    Gain during Pull  = %2.2f \n", $cfg_ph->{LOC_PARA_IN}{GAINPULL}{INTVAL} );
  $cur_s .= sprintf("    Gain during Hold  = %2.2f \n", $cfg_ph->{LOC_PARA_IN}{GAINHOLD}{INTVAL} );
  $cur_s .= sprintf("    Gain during Meas  = %2.2f \n", $cfg_ph->{LOC_PARA_IN}{GAINMEAS}{INTVAL} )
                                             if defined $cfg_ph->{LOC_PARA_IN}{GAINMEAS}{INTVAL};
  $cur_s .= sprintf("    Gain during Offset Compensation  = %2.2f \n", $cfg_ph->{LOC_PARA_IN}{GAINOFFCOMP}{INTVAL} );
  $cur_s .= sprintf("    filter type       = %s \n", $cfg_ph->{LOC_PARA_IN}{CurrCompFilterType}{INTVAL} );
  $cur_s .= sprintf("    filter length     = %s \n", $cfg_ph->{LOC_PARA_IN}{CurrCompFilterLen}{SETVAL} );
  $out_ph->{T_REPORT}{INJS_REPORT_CURRENT_MEAS} = $cur_s;

  #-------------------------------------------------------------------------------------------
  my $hw_s = "\nHardware config:\n";
  foreach my $idxBank_s (0..@{$cfg_ph->{CFG_BANK}}-1)
  {
    my $dev_s       = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEV"};
    my $ch_s        = $cfg_ph->{CFG_BANK}[$idxBank_s]{"CH"};
    my $seq_s       = $cfg_ph->{CFG_BANK}[$idxBank_s]{"SEQ"};
    my $devchseq_s  = $cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"};
    $hw_s .= "    Bank ".$idxBank_s." on Device ".$dev_s." Channel ".$ch_s." Sequencer ".$seq_s.":\n";
    $hw_s .= "      Battery ".$cfg_ph->{CFG_BANK}[$idxBank_s]{"HS"}."; Booster ".$cfg_ph->{CFG_BANK}[$idxBank_s]{"BS"}."; DAC";
    $hw_s .= $cfg_ph->{CFG_BANK}[$idxBank_s]{"DAC"}."; State ".$cfg_ph->{CFG_BANK}[$idxBank_s]{"STATE"}."\n";
    foreach my $i (0..($cfg_ph->{CFG_BANK}[$idxBank_s]{"NUMINJ"})-1)
    {
       $hw_s  .= "      Signal $i (INJS".$cfg_ph->{CFG_BANK}[$idxBank_s]{"SIGNAL_".$i}.") : Start".$cfg_ph->{CFG_BANK}[$idxBank_s]{"START_".$i}." => ".$cfg_ph->{CFG_BANK}[$idxBank_s]{"LS_".$i}."\n";
    }
  }
  $out_ph->{T_REPORT}{INJS_REPORT_HWCONFIG} = $hw_s;

  #-------------------------------------------------------------------------------------------
  my $dram_s = "Dram layout:\n";
  foreach my $devch_s (keys %{$cfg_ph->{CFG_USED_CHANNEL}})
  {
    $dram_s .= "    Layout for $devch_s:\n";
    $dram_s .= sprintf("      %-25s %-4s %-6s %-70s\n", "NAME", "OFFS", "VALUE", "COMMENT");
    foreach my $key_s
    ( sort { $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$a}{DRAMADDR} <=> $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$b}{DRAMADDR} }
      keys %{$cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}} )
    {
      # Get attributes for this paramater
      my $location_s   = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$key_s}{DRAMADDR};
      my $codeValue_s  = $cfg_ph->{LOC_PARA_OUT_DRAM}{$devch_s}{$key_s}{CODEVALUE};
      my $comment_s    = $cfg_ph->{LOC_PARA_IN}{$key_s}{COMMENT};
      my $history_s    = $cfg_ph->{LOC_PARA_IN}{$key_s}{HISTORY};
      my $unit_s       = $cfg_ph->{LOC_PARA_IN}{$key_s}{UNIT};
      $dram_s .= sprintf("      %-25s 0x%02x 0x%04x ", $key_s, $location_s, $codeValue_s );
      $dram_s .= sprintf("%-70s ", $comment_s ) if defined $comment_s;
      $dram_s .= sprintf("%-70s ", $history_s ) if defined $history_s;
      $dram_s .= "\n";
    }
  }
  $out_ph->{T_REPORT}{INJS_REPORT_DRAMLAYOUT} = $dram_s;

  #-------------------------------------------------------------------------------------------
  my $const_s = "Constants:\n";
  foreach my $devch_s (keys %{$cfg_ph->{CFG_USED_CHANNEL}})
  {
    $const_s .= "    Constants for $devch_s:\n";
    $const_s .= sprintf("      %-30s %-6s %-70s\n", "NAME", "VALUE", "COMMENT");
    foreach my $key_s ( sort keys %{$cfg_ph->{LOC_PARA_OUT_UCDEFINE}{$devch_s}} )
    {
      # Get attributes for this paramater
      my $codeValue_s  = $cfg_ph->{LOC_PARA_OUT_UCDEFINE}{$devch_s}{$key_s}{CODEVALUE};
      my $comment_s    = $cfg_ph->{LOC_PARA_IN}{$key_s}{COMMENT};
      my $history_s    = $cfg_ph->{LOC_PARA_IN}{$key_s}{HISTORY};
      my $unit_s       = $cfg_ph->{LOC_PARA_IN}{$key_s}{UNIT};
      $const_s .= sprintf("      %-30s 0x%04x ", $key_s, $codeValue_s );
      $const_s .= sprintf("%-70s ", $comment_s ) if defined $comment_s;
      $const_s .= sprintf("%-70s ", $history_s ) if defined $history_s;
      $const_s .= "\n";
    }
  }
  $out_ph->{T_REPORT}{INJS_REPORT_CONSTANTS} = $const_s;


  #-------------------------------------------------------------------------------------------
  my $meas_s = "Measurement function setup:\n";
  $meas_s .= "    General settings:\n";
  foreach my $name_s ('MEASMODE','DIFFAMPATT','HP1FREQ','HP1OFFS','HP1AMP','HP2FREQ','HP2OFFS','OA1SEL','OA2SEL','OAGAIN1','OAGAIN2')
  {
    if ( defined $cfg_ph->{LOC_PARA_IN}{$name_s} )
    {
      my $comment_s  = $cfg_ph->{LOC_PARA_IN}{$name_s}{COMMENT};
      my $history_s  = $cfg_ph->{LOC_PARA_IN}{$name_s}{HISTORY};
      # remove tags from history for cosmetics..
      $history_s =~ s/\[.+?\]// if defined $history_s;
      $meas_s .= sprintf("      %-70s %s\n", $name_s . " (" . $comment_s . ")", $history_s) if defined $history_s;
    }
  }
  $meas_s .= "\n";

  $out_ph->{T_REPORT}{INJS_REPORT_MEASUREMENT} = $meas_s;
}

####################################################################################################
#
# GenerateMicrocode
#
# This routine:
# - generates the microcode based on templates stored in the file system
# - stores the microcode as push data for FscSrv in $out_ph
#
####################################################################################################
sub GenerateMicrocode
{
  # Generate source code files by hand to avoid the DGSB to try to compile them for TriCore
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];
  my @bank_a = @{$cfg_ph->{CFG_BANK}};

  # Injection microcode is based on templates:
  # Main and ISR templates are adjusted to our needs with variant handling and constant defines.
  # Constant defines are done in the leadin. The leadin contains fix constant defines and
  # some </tags/> to be replaced by generated ucode (= constant defines)
  my $uCodeLeadIn_s   = conf_process::GetFileContent($cfg_ph->{COMP_CC},"$cfg_ph->{PATH_MYSELF}/$cfg_ph->{FN_TPL_UCODE_LEADIN}");
  my $uCodeMain_s     = conf_process::GetFileContent($cfg_ph->{COMP_CC},"$cfg_ph->{PATH_MYSELF}/$cfg_ph->{FN_TPL_UCODE_MAIN}");
  my $uCodeIsrADiag_s = conf_process::GetFileContent($cfg_ph->{COMP_CC},"$cfg_ph->{PATH_MYSELF}/$cfg_ph->{FN_TPL_UCODE_ISR_ADIAG}");
  my $uCodeIsrClock_s = conf_process::GetFileContent($cfg_ph->{COMP_CC},"$cfg_ph->{PATH_MYSELF}/$cfg_ph->{FN_TPL_UCODE_ISR_CLOCK}");
  my $uCodeIsrSoftW_s = conf_process::GetFileContent($cfg_ph->{COMP_CC},"$cfg_ph->{PATH_MYSELF}/$cfg_ph->{FN_TPL_UCODE_ISR_SOFTW}");

  #-------------------------------------------------------------------------------------------
  # Variant processing
  #
  # We have to separate two main chunks:
  # 1. Sequencers and signals within the same device and channel are varianted within one source file
  # 2. Different devices and channels are varianted by having separate source files
  #
  my $dev_s;
  my $ch_s;
  my $seq_s;

  # We have some data which is sorted by bank
  # For processing the variants, we require the data to be sorted by device+channel
  for ($dev_s = 0; $dev_s < $cfg_ph->{NUM_DEVS}; $dev_s++)
  {
    for ($ch_s = 1; $ch_s <= $cfg_ph->{MAX_CH_PER_DEV}; $ch_s++)
    {
      my @sequencersActive_a;

      # Now we are in same device and same channel => variant within one source file
      my $stDoInjsOnThisChannel_s = 0;
      my $devch_s = "DEV".$dev_s."CH".$ch_s;
      # --------------------------------------------------------------------------------
      # Build a set of variants for this channel. This set of variants includes all common
      # variants and some channel specific variants.
      # translate ABSVAR -> RELVAR:
      # The trick is that the channel specific ("absolute") variants have to be renamed to
      # channel-independend ("relative") variants because within one source code we
      # separate only sequencer and signal, whereas we do not care about the device and the channel.
      # FNCVAR are functional variants and equal in all channels!
      my %variantsForThisChannel_h;
      # copy common variants into channel specific variants
      foreach my $key_s (keys(%{$cfg_ph->{CFG_FNCVAR}}))
      {
        $variantsForThisChannel_h{$key_s} = $cfg_ph->{CFG_FNCVAR}{$key_s};
      }
      # Relative variants => this is what the source code understand

      # init all possible variants for this channel as disabled
      for (my $dev_s = 0; $dev_s < $cfg_ph->{NUM_DEVS}; $dev_s++)
      {
        for (my $ch_s = 1; $ch_s <= $cfg_ph->{MAX_CH_PER_DEV}; $ch_s++)
        {
          for (my $seq_s = 0; $seq_s <= 1; $seq_s++)
          {
            $variantsForThisChannel_h{"FSCINJS_ABSVAR_DEV".$dev_s."CH".$ch_s."SEQ".$seq_s} = "DISABLE";
            $variantsForThisChannel_h{"FSCINJS_RELVAR_SEQ".$seq_s} = "DISABLE";
            for (my $sig_s = 1; $sig_s < $cfg_ph->{MAX_SIG_PER_BANK}; $sig_s++)
            {
              $variantsForThisChannel_h{"FSCINJS_RELVAR_SEQ".$seq_s."SIG".$sig_s} = "DISABLE";
            }
          }
        }
      }

      # --------------------------------------------------------------------------------
      # Now check the sequencer specific variants and convert them to create "relative" variants
      for ($seq_s = 0; $seq_s <= 1; $seq_s++)
      {
        my $devchseq_s = "DEV".$dev_s."CH".$ch_s."SEQ".$seq_s;
        my $chseq_s    =              "CH".$ch_s."SEQ".$seq_s;
        # search the bank sorted data for this particular device+channel+sequencer:
        foreach my $idxBank_s (0..$#bank_a)
        {
          if ($cfg_ph->{CFG_BANK}[$idxBank_s]{"DEVCHSEQ"} eq $devchseq_s)
          {
            if ($cfg_ph->{CFG_ABSVAR}{"FSCINJS_ABSVAR_".$devchseq_s} eq "ENABLE")
            {
              push (@sequencersActive_a,$seq_s);
              $stDoInjsOnThisChannel_s = 1;
              $variantsForThisChannel_h{"FSCINJS_ABSVAR_".$devchseq_s}  = "ENABLE";
              $variantsForThisChannel_h{"FSCINJS_RELVAR_SEQ".$seq_s} = "ENABLE";
              # now search for signal based enables
              my @sigEnable_a  = sort(keys(%{$cfg_ph->{CFG_ABSVAR}}));
              foreach my $sigEnable_s (@sigEnable_a)
              {
                my $surfacepattern_s = "FSCINJS_ABSVAR_".$devchseq_s."SIG";
                if ($sigEnable_s =~ m/$surfacepattern_s(\d{1})/)
                {
                  # Trick 17:
                  # The FSCINJS_DEVxCHxSEQxSIGx is renamed to FSCINJS_SEQxSIGx
                  # => this is what the microcode needs to see
                  my $sigvar_s   = "FSCINJS_RELVAR_SEQ".$seq_s."SIG".$1;
                  $variantsForThisChannel_h{$sigvar_s} = $cfg_ph->{CFG_ABSVAR}{$sigEnable_s};
                }
              }
              if ($cfg_ph->{CFG_BANK}[$idxBank_s]{"BSTYPE"} eq "LS")
              {
                # 3 cylinder 3 bank 1 asic project: uses LS predriver to drive BS FET
                # The diodes between HS and BS are connected a different way
                # tell diagnose to work with HS instead of BS
                $variantsForThisChannel_h{"FSCINJS_FNCVAR_DIAG_HSBATT"} = "ENABLE";
              }
            }
          }
        }
      }
      if ( $stDoInjsOnThisChannel_s )
      {
        # Reload the template for generated microcode, since ucode can differ between different channels
        # $uCodeLeadIn_s contains tags to be replaced by the generated microcode
        $uCodeLeadIn_s = conf_process::GetFileContent($cfg_ph->{COMP_CC},"$cfg_ph->{PATH_MYSELF}/$cfg_ph->{FN_TPL_UCODE_LEADIN}");
        foreach my $name_s (keys %{$out_ph->{UCODE_GEN}})
        {
          if (ref $out_ph->{UCODE_GEN}{$name_s} eq 'HASH')
          {
            $uCodeLeadIn_s =~ s/<\/$name_s\/>/$out_ph->{UCODE_GEN}{$name_s}{$devch_s}/g;
          }
          else
          {
            $uCodeLeadIn_s =~ s/<\/$name_s\/>/$out_ph->{UCODE_GEN}{$name_s}/g;
          }
        }

        # copy common variants into channel specific variants
        my @keys_a  = sort(keys(%variantsForThisChannel_h));

        my @parameter_a =
        (
          {
            # no entry leadin
            CODE      => \$uCodeLeadIn_s,
            INT       => "LEADIN",
          },
          {
            ENTRY     => $cfg_ph->{CFG_UC_ENTRY_MAIN},
            CODE      => \$uCodeMain_s,
            INT       => "MAIN",
          },
          {
            ENTRY     => $cfg_ph->{CFG_UC_ENTRY_ISR_ADIAG},
            CODE      => \$uCodeIsrADiag_s,
            INT       => "DIAG",
          },
          {
            ENTRY     => $cfg_ph->{CFG_UC_ENTRY_ISR_CLOCK},
            CODE      => \$uCodeIsrClock_s,
            INT       => "ERROR",
          },
          {
            ENTRY     => $cfg_ph->{CFG_UC_ENTRY_ISR_SOFTW},
            CODE      => \$uCodeIsrSoftW_s,
            INT       => "SW",
            TRIGGER   => "falling",
          },
        );

        my $ucComplete_s;
        foreach my $par_ph (@parameter_a)
        {
          my $ucVariant_s;
          rba_IoExtFscSrv_Library::SelectVariant (
              $par_ph->{CODE},
              \$ucVariant_s,
              \%variantsForThisChannel_h,
              "# $cfg_ph->{COMP_CC} trying to process ".$par_ph->{INT}." chunk\n" );

          # do substitution for DCDC fault current feedback
          my $FAULTCURRFBK_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"FAULTCURRFBK"};
          $FAULTCURRFBK_s .= "_nHi";
          $ucVariant_s =~ s~</INJS_FAULTCURRFBK_HI/>~$FAULTCURRFBK_s~g;
          #
          # do substitution for state flag, which must have a unique name per device
          # to make the name unique, we insert the bank number for each sequencer
          my $BANKSEQ0_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"BANKSEQ0"};
          $ucVariant_s =~ s~</INJS_NUM_BANK_SEQ0/>~$BANKSEQ0_s~g;
          my $BANKSEQ1_s = $cfg_ph->{CFG_USED_CHANNEL}{$devch_s}{"BANKSEQ1"};
          $ucVariant_s =~ s~</INJS_NUM_BANK_SEQ1/>~$BANKSEQ1_s~g;

          foreach my $seq_s (@sequencersActive_a)
          {
            my $devchseq_s = "DEV".$dev_s."CH".$ch_s."SEQ".$seq_s;

            $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{$par_ph->{INT}}{CodeString}  = $ucVariant_s;

            if (defined $par_ph->{ENTRY})
            {
              $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{$par_ph->{INT}}{CodeEntry} = $par_ph->{ENTRY};
            }

            if (defined $par_ph->{TRIGGER})
            {
              $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{$par_ph->{INT}}{CodeTriggerEvent} = $par_ph->{TRIGGER};
            }
          }
        }
      }
    }
  }
}

####################################################################################################
#
# SubmoduleDiag
#
# This routine:
# - calls diagnosis submodule and merge output to rba_IoExtFscInjS config..
#
####################################################################################################
sub SubmoduleDiag
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];
  my $out_ph = $_[2];

  $cfg_ph->{PUSH_SRV}                          //= {}; # only if not defined..
  $cfg_ph->{CFG_FNCVAR}                        //= {}; # only if not defined..
  $out_ph->{C_DEFINES}{INJS_DIAG_CONF_DEFINES} //= {}; # only if not defined..
  $cfg_ph->{LOC_PARA_IN}{"PDPSTM"}             //= {}; # only if not defined..
  $out_ph->{UCODE_GEN}{INJS_UCODE_DIAG}        //= ""; # only if not defined..

  rba_IoExtFscInjS_Diag::GenerateDiagConf
  (
    $inp_ph,                                                    # IN  (ref)
    $cfg_ph->{CFG_BANK},                                        # IN  (ref)
    $cfg_ph->{CFG_INJECTOR},                                    # IN  (ref)
    $cfg_ph->{LOC_PARA_IN}{"CurrCompResistance"}{INTVAL},     # IN  (ref)
    $cfg_ph->{COMP_CC},                                         # IN  (ref)
    $cfg_ph->{PUSH_SRV},                                        # OUT (ref)
    $cfg_ph->{CFG_FNCVAR},                                      # OUT (ref)
    $out_ph->{C_DEFINES}{INJS_DIAG_CONF_DEFINES},               # OUT (ref)
    $cfg_ph->{LOC_PARA_IN}{"PDPSTM"},                           # OUT (ref)
    \$out_ph->{UCODE_GEN}{INJS_UCODE_DIAG},                     # OUT (ref)
  );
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
      rba_IoExtFscInjS_EcucProc::Exit("# Config error: no prefix given\n");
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
    rba_IoExtFscInjS_EcucProc::Exit("# Config error: $tagname_s does not like to be \"$hash_ph->{$tagname_s}{content}\"!\n".
                       "# It would rather be something like $expected_s!\n"
                      );
}

####################################################################################################
#
# IsNumeric
#
# This routine:
# - checks if the perl scalar is numeric (as good as possible..)
#
# \param   [0]  input scalar
#
# \return  numeric?
# \retval  1 => yes
# \retval  0 => no
#
####################################################################################################
sub IsNumeric
{
  my $v = $_[0];
  if ( $v =~ /^-?\d+\.?\d*$/ )
  {
    return 1;
  }
  return 0;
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

  ########################
  # For currents we have to get resistance and gain values
  # Since we converted resistance and gain values first, we can safely use their INTVAL's
  my $resistance_s = undef;
  my $gain_s = undef;
  if ($name_s =~ /DSet\d+_([PHB])CUR([LH])/)   #Pull Hold Boost / Low High
  {
    $resistance_s = $cfg_ph->{LOC_PARA_IN}{CurrCompResistance}{INTVAL};
    $gain_s = $cfg_ph->{LOC_PARA_IN}{GAINPULL}{INTVAL}  if $1 eq 'P';
    $gain_s = $cfg_ph->{LOC_PARA_IN}{GAINHOLD}{INTVAL}  if $1 eq 'H';
    $gain_s = $cfg_ph->{LOC_PARA_IN}{GAINBOOST}{INTVAL} if $1 eq 'B';
  }

  my $conversion_ph = $cfg_ph->{uc($conv_s)};
  my $physValue_s = undef;

  if (defined $conversion_ph)
  {
    my %reverseConv_h = reverse (%{$conversion_ph});
    $physValue_s = $reverseConv_h{$codeValue_s};
    if (!defined $physValue_s)
    {
      my $values_s = join ("; ",sort(keys(%reverseConv_h)));
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR invalid value $codeValue_s of $name_s!\n".
                         "# Possible values are: $values_s\n", $cfg_ph->{AAA_CFGSET_SUFFIX});
    }
  }
  elsif ( $conv_s eq 'conv_ns2ticks')
  {
    $physValue_s = sprintf ("%d", rba_IoExtFscSrv_Library::TicksPrescaler2ns( $codeValue_s, 1 ));
  }
  elsif ( $conv_s eq 'conv_mOhm2Ohm')
  {
    $physValue_s = $codeValue_s * 1000;
  }
  elsif ( $conv_s eq 'conv_mA2DAC')
  {
    $physValue_s = sprintf ("%.2f", rba_IoExtFscSrv_Library::Dac8Val2Ampere( $codeValue_s, $resistance_s, $gain_s) * 1000);
  }
  elsif ( $conv_s eq 'conv_mA2DAC/conv_mA2DAC' )
  {
    my $codeValueHex_s = sprintf ("0x%04x", $codeValue_s);
    if ( $codeValueHex_s =~ /^0x([a-f0-9]{2})([a-f0-9]{2})$/i )
    {
      $physValue_s = sprintf ("%.2f", rba_IoExtFscSrv_Library::Dac8Val2Ampere( hex($1), $resistance_s, $gain_s) * 1000);
      $physValue_s .= "/".sprintf ("%.2f", rba_IoExtFscSrv_Library::Dac8Val2Ampere( hex($2), $resistance_s, $gain_s) * 1000);
    }
    else
    {
      rba_IoExtFscInjS_EcucProc::Exit("# Conversion $conv_s of parameter $name_s: value $codeValueHex_s is not a valid 16 bit hex value! \n", $cfg_ph->{AAA_CFGSET_SUFFIX});
    }
  }
  elsif ( $conv_s eq 'conv_OneToOne' ||  $conv_s eq 'conv_gain' )
  {
    $physValue_s = $codeValue_s;
  }
  else
  {
    rba_IoExtFscInjS_EcucProc::Exit("# Conversion $conv_s of parameter $name_s not yet supported \n", $cfg_ph->{AAA_CFGSET_SUFFIX});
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

  ########################
  # For currents we have to get resistance and gain values
  # Since we converted resistance and gain values first, we can safely use their INTVAL's
  my $resistance_s = undef;
  my $gain_s = undef;
  if ($name_s =~ /DSet\d+_([PHB])CUR([LH])/)   #Pull Hold Boost / Low High
  {
    $resistance_s = $cfg_ph->{LOC_PARA_IN}{CurrCompResistance}{INTVAL};
    $gain_s = $cfg_ph->{LOC_PARA_IN}{GAINPULL}{INTVAL}  if $1 eq 'P';
    $gain_s = $cfg_ph->{LOC_PARA_IN}{GAINHOLD}{INTVAL}  if $1 eq 'H';
    $gain_s = $cfg_ph->{LOC_PARA_IN}{GAINBOOST}{INTVAL} if $1 eq 'B';
  }

  my $conversion_ph = $cfg_ph->{uc($conv_s)};
  my $codeValue_s = undef;

  if (defined $conversion_ph)
  {
    $codeValue_s = $conversion_ph->{$physValue_s};
    if (!defined $codeValue_s)
    {
      my $values_s = join ("; ",sort(keys(%{$conversion_ph})));
      rba_IoExtFscInjS_EcucProc::Exit("# ERROR invalid value $physValue_s of $name_s!\n".
                         "# Possible values are: $values_s\n", $cfg_ph->{AAA_CFGSET_SUFFIX});
    }
  }
  elsif ( $conv_s eq 'conv_ns2ticks')
  {
    $codeValue_s = rba_IoExtFscSrv_Library::ns2Ticks( $physValue_s );
  }
  elsif ( $conv_s eq 'conv_mOhm2Ohm')
  {
    $codeValue_s = $physValue_s / 1000;
  }
  elsif ( $conv_s eq 'conv_mA2DAC' )
  {
    $codeValue_s = rba_IoExtFscSrv_Library::Ampere2Dac8Val( $physValue_s / 1000, $resistance_s, $gain_s);
  }
  elsif ( $conv_s eq 'conv_mA2DAC/conv_mA2DAC' )
  {
    if ( $physValue_s =~ /(\d+)\/(\d+)/ )
    {
        $codeValue_s = rba_IoExtFscSrv_Library::Ampere2Dac8Val( $1 / 1000, $resistance_s, $gain_s);
        $codeValue_s .= "/".rba_IoExtFscSrv_Library::Ampere2Dac8Val( $2 / 1000, $resistance_s, $gain_s);
    }
    else
    {
      rba_IoExtFscInjS_EcucProc::Exit("# Conversion $conv_s of parameter $name_s: no slash / found! \n", $cfg_ph->{AAA_CFGSET_SUFFIX});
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
    rba_IoExtFscInjS_EcucProc::Exit("# Conversion $conv_s of parameter $name_s not yet supported \n", $cfg_ph->{AAA_CFGSET_SUFFIX});
  }

  return $codeValue_s;
}

####################################################################################################
# anonymous function
####################################################################################################
return 1;
