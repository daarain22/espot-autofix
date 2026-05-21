#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################

package rba_IoExtFscProVlv_Library;
use constant CPT => 'rba_IoExtFscProVlv';

use conf_process;
use strict;
use warnings;

########################################################################################################################
#
# GetDefaultConfig
#
# This routine initializes the given hash reference $cfg_ph with all settings required by a config set.
#
########################################################################################################################
sub GetDefaultConfig
{
  my $cfg_ph = $_[0];

  # Global limits of the component
  $cfg_ph->{MAX_CFG_SET}  = 255;  # C-code uses uint8 as index
  $cfg_ph->{MAX_SIGNALS}  = 4;    # See C-function GetCErr

  # General values which are the same for all Fsc components
  $cfg_ph->{DAC_SETTLING} = 2334; # Default 2334 ns (all Fsc components use the same DAC_settling_time)
  $cfg_ph->{OC_PERIOD}    = 3000; # Default 3us offset compensation period (T_ck_ofscmp_per) 72 * 24MHz = 3us

  # Naming of components
  $cfg_ph->{CPT}        = CPT;                      # CamelCase
  $cfg_ph->{CPT_UC}     = uc(CPT);                  # UPPERCASE
  $cfg_ph->{CPT_LC}     = lc(CPT);                  # lowercase
  $cfg_ph->{CPT_SH}     = 'FscProVlv';              # ShortName
  $cfg_ph->{SIGNAL_PFX} = 'PROVLV';                 # Prefix for signals
  $cfg_ph->{SRV_CC}     = 'rba_IoExtFscSrv';        # Service library CamelCase
  $cfg_ph->{IOSIG_CC}   = 'rba_IoSigFsc';           # Signal interface CamelCase
  $cfg_ph->{IOSIG_UC}   = uc($cfg_ph->{IOSIG_CC});  # Signal interface UPPERCASE

  # Filenames
  $cfg_ph->{FN_MYSELF}      = CPT.'_Process.pm';
  $cfg_ph->{FN_SPIMETHOD_H} = CPT.'.h';
  $cfg_ph->{FN_HASH_INPUT}  = CPT.'_Input.txt';
  $cfg_ph->{FN_HASH_CONFIG} = CPT.'_Config.txt';
  $cfg_ph->{FN_HASH_OUTPUT} = CPT.'_Output.txt';
  $cfg_ph->{FN_REPORT}      = CPT.'_Report.txt';
  $cfg_ph->{FN_CFG_C}       = CPT.'_Cfg.c';
  $cfg_ph->{FN_CFG_H}       = CPT.'_Cfg.h';
  $cfg_ph->{FN_PBCFG_C}     = CPT.'_PBcfg.c';
  $cfg_ph->{FN_PBCFG_H}     = CPT.'_PBcfg.h';

  # Microcode parts
  $cfg_ph->{UCODE_PARTS} =
  {
    LEADIN => {FILE => CPT.'_UcLeadIn.ct', ENTRY => undef                         },
    MAIN   => {FILE => CPT.'_UcMain.ct',   ENTRY => $cfg_ph->{CPT_SH}.'_Main'     },
    DIAG   => {FILE => CPT.'_UcDiag.ct',   ENTRY => $cfg_ph->{CPT_SH}.'_ISR_ADiag'},
    ERROR  => {FILE => CPT.'_UcError.ct',  ENTRY => $cfg_ph->{CPT_SH}.'_ISR_Error'},
    SW     => {FILE => CPT.'_UcSw.ct',     ENTRY => $cfg_ph->{CPT_SH}.'_ISR_SW'   }
  };

  # SPI methods
  $cfg_ph->{SPI_METHODS} =
  {
    # SPI methods - pushed per signal:
    M_GETSTATUSREG => { M_BUFFER => CPT.'_xComBufGetStatusReg_au16[%d]',
                        M_CBK    => CPT.'_GetStatusRegCbk',
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}.'%d_GETSTATUSREG',
                        M_LENGTH => 1,
                        M_DIR    => 'read',
                        M_TYPE   => 'm_type_sig' },
    M_SETSIGNALPARA =>{ M_BUFFER => CPT.'_xComBufSetPara_au16[%d]',
                        M_CBK    => CPT.'_SetParaCbk',
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}.'%d_SETSIGNALPARA',
                        M_LENGTH => 1,
                        M_DIR    => 'write',
                        M_TYPE   => 'm_type_sig' },
    M_GETSIGNALPARA =>{ M_BUFFER => CPT.'_xComBufGetPara_au16[%d]',
                        M_CBK    => CPT.'_GetParaCbk',
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}.'%d_GETSIGNALPARA',
                        M_LENGTH => 1,
                        M_DIR    => 'read',
                        M_TYPE   => 'm_type_sig' },
    M_SETSIGNALDSET =>{ M_BUFFER => CPT.'_ComBufSetDSet_ast[%d]',
                        M_CBK    => CPT.'_SetDSetCbk',
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}.'%d_SETDSET',
                        M_LENGTH => undef,
                        M_DIR    => 'write',
                        M_TYPE   => 'm_type_sig_dset' },
    M_GETSIGNALDSET =>{ M_BUFFER => CPT.'_ComBufGetDSet_ast[%d]',
                        M_CBK    => CPT.'_GetDSetCbk',
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}.'%d_GETDSET',
                        M_LENGTH => undef,
                        M_DIR    => 'read',
                        M_TYPE   => 'm_type_sig_dset' },
    M_GETSIGNALMEASMT =>{ M_BUFFER => CPT.'_ComBufGetMeasmtInt_ast[%d]',
                        M_CBK    => CPT.'_GetMeasmtCbk',
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}.'%d_GETMEASMT',
                        M_LENGTH => undef,
                        M_DIR    => 'read',
                        M_TYPE   => 'm_type_sig_measmt' },
    M_DRAMINIT =>     { M_BUFFER => CPT.'_xComBufDRamInit_au16[%d]',
                        M_HEADER => $cfg_ph->{FN_SPIMETHOD_H},
                        M_ID     => $cfg_ph->{SIGNAL_PFX}.'%d_INITDRAM',
                        M_LENGTH => undef,
                        M_DIR    => 'write',
                        M_TYPE   => 'm_type_dram_init' },
  };

  # Prefix used by FscSrv for SPI methods and register macros
  $cfg_ph->{CFG_SRV_PFX}          = uc($cfg_ph->{SRV_CC}).'_';
  $cfg_ph->{CFG_SRV_SPIMETH_PFX}  = $cfg_ph->{CFG_SRV_PFX}.'METHODID_';
  $cfg_ph->{CFG_SRV_REGISTER_PFX} = $cfg_ph->{CFG_SRV_PFX}.'REGADDR_';
  # DRAM base for Signal, DEVxCHy, PB-variant
  $cfg_ph->{CFG_SRV_DRAMBASE_FRM} = $cfg_ph->{CFG_SRV_PFX}.'DRAMBASE_%s_%s%s';

  # NULL-pointer
  $cfg_ph->{CFG_NULL_PTR} = 'NULL_PTR';

  # Generated arrays
  $cfg_ph->{ARYDEF} =
  {
    PBS_MAIN          =>        'const '.CPT.'_ConfigAry_tst ' .CPT.'_ConfigAry_cast',
    SIGNAL_INFO       => 'static const '.CPT.'_SignalInfo_tst '.CPT.'_SignalInfo%s_cast',
    DRAM_INIT_CONTENT => 'static const uint16 '                .CPT.'_xInitDRamSig%d%s_cau16',
    PARA_INFO         =>        'const '.CPT.'_ParaInfo_tst '  .CPT.'_ParaInfo_cast',
    CNVN_RULE         =>        'const '.CPT.'_CnvnRule_tst '  .CPT.'_CnvnRule_cast',
    PARA_CONST        =>        'const uint16 '                .CPT.'_xParaConst_cau16',
    PARA_CVAR         =>              'uint16 '                .CPT.'_xParaVar_au16',
    PARA_CBK          =>        'const '.CPT.'_ParaCbk_tpfct ' .CPT.'_ParaCbk_capfct',
    IDX_INDIR         => 'static const uint8 '                 .CPT.'_idxParaIndir%d%s_cau8',
    SIGNAL_ALIAS      => 'static const uint8 '                 .CPT.'_idxSigAlias%s_cau8'
  };

  ######################################################################################################################
  # Converter rules for push data
  $cfg_ph->{PUSH_DATA_CNVN} =
  {
    DriverSlewFalling   => 'number_to_enum_literal',
    DriverSlewRising    => 'number_to_enum_literal',
    DriverThresholdVsrc => 'number_to_enum_literal',
    DriverThresholdVds  => 'number_to_enum_literal',
    OaGain              => 'number_to_enum_literal'
  };

  # Conversion Autosar <-> boolean
  $cfg_ph->{CNVN_RULES}{CNVN_ARBOOL} =
  {
    PHYS2INT => { 1     => 'STD_ON',
                  true  => 'STD_ON',
                  True  => 'STD_ON',
                  TRUE  => 'STD_ON',
                  0     => 'STD_OFF',
                  false => 'STD_OFF',
                  False => 'STD_OFF',
                  FALSE => 'STD_OFF'
                },
    INT2PHYS => { STD_ON  => 1,
                  STD_OFF => 0
                }
  };

  ######################################################################################################################
  # DRAM layout (order of data sets and DRAM parameters)
  $cfg_ph->{DEF_DRAM_LAYOUT} =
  [ 'DSet0',
    'DSet1',
    'MEASMT',
    'STACTIVE',
    'CYCLSOFF'
  ];

  ######################################################################################################################
  # Definition of DRAM structures
  #
  # Columns:
  # DRAMNAME => name of the DRAM cell (used for generation of microcode macro for accessing the cell)
  #             name of BCT parameter unless DRAM cell is split into PARAHI and PARALO
  # CINT     => name of the C-struct element in SPI buffer for DRAM access
  # PARAHI   => name of BCT parameter in high-byte of the DRAM cell (if cell is split)
  # PARALO   => name of BCT parameter in low-byte of the DRAM cell (if cell is split)
  ######################################################################################################################

  my %groupsDef_h =
  ( DSet => [
      ['DRAMNAME'          ,'CINT'              ,'PARAHI'   ,'PARALO'   ],
      ['CURH'              ,'dataCurHi'                                 ],
      ['FWLNGTH_EOC_CURL'  ,'dataTiFwCurLo'     ,'FWLNGTH'  ,'CURL'     ],
      ['LHOFF'             ,'dataLhOff'                                 ],
      ['LHON'              ,'dataLhOn'                                  ]
    ],
    Measmt => [
      ['DRAMNAME'          ,'CINT'               ,'PARAHI'   ,'PARALO'  ],
      ['CNT'               ,'dataCyc'                                   ],
      ['IMAXFALL_IMAXRISE' ,'dataCurMaxFallRise' ,'IMAXFALL' ,'IMAXRISE'],
      ['TIFW_EOC_IMIN'     ,'dataTiFwEocCurMin'  ,'TIFW'     ,'IMIN',   ],
      ['TIFALL'            ,'dataTiFall'                                ],
      ['TIRISE'            ,'dataTiRise'                                ]
    ]
  );

  ######################################################################################################################
  # Target of all following arrays is $cfg_ph->{DEF_ALL}
  ######################################################################################################################

  ######################################################################################################################
  # Array 1
  # Parameters from EcuCValues / ConfHash / BCT (= Bosch Configuration Framework)
  # Configuration data received by push-data from BCT / Autosar Workbench
  #
  # Columns:
  # NAME       => Name of parameter in configuration
  #
  # IMPORTANCE => Configuration via BCT mandatory or optional
  #
  # CONFTYPE   => Supported configuration types (SignalParaCategory, SignalDSetCategory):
  #               ct_var      => VARIABLE
  #               ct_const    => CONST
  #               ct_varconst => VARIABLE and CONST
  #               ct_none     => configuration type not supported (parameter not configured in SignalDSet or SignalPara)
  #
  # TARGET     => Location of parameter:
  #               ta_dram    => DRAM
  #               ta_cmacro  => C macro
  #               ta_ucmacro => microcode macro
  #               ta_macro   => C macro and microcode macro
  #               ta_none    => Perl internal value or register value
  #               ta_cvar    => C-variable
  #               undef      => will be mapped by allocator depending on configured CATEGORY
  #
  # INTERFACE  => if_var (C-interfaces GetVar/SetVar/InitVar for variable parameters and GetVar for constant parameters)
  #               if_dset (C-interfaces GetDset/SetDset/InitDset for data sets)
  #               if_config (C-interface GetVar for non-BCT-parameters)
  #               if_none (there is no c-interface)
  #
  # UNIT       => Physical unit for report and description of DRAM content
  #
  # CNVN       => Method for converting SETVAL (physical value from BCT) into INTVAL (= converted internal value)
  #
  # COMMENT    => Comment (don't use '|' in comments for parameters in split DRAM calls)
  ######################################################################################################################
  my @paraBCT_a = (
  ['NAME'                      ,'IMPORTANCE','CONFTYPE' ,'TARGET'     ,'INTERFACE' ,'UNIT' ,'CNVN'          ,'COMMENT'],
  # General
  ['DevErrorDetect'            ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,undef  ,'cnvn_arbool'   ,'Enables/disables the detection and notification of development errors'],
  ['VersionInfoApi'            ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,undef  ,'cnvn_arbool'   ,'Enables/disables the GetVersionInfo() API'],
  # Diagnostic parameters (DiagSet)
  ['DiagSetAdFdbkFilterLen_HS' ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'ns'   ,'cnvn_Phys2Reg' ,'Filtering time for debouncing of feedback signal HS'],
  ['DiagSetAdFdbkFilterLen_LS' ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'ns'   ,'cnvn_Phys2Reg' ,'Filtering time for debouncing of feedback signal LS'],
  ['DiagSetAdFdbkFilterTyp_HS' ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,undef  ,'cnvn_Phys2Reg' ,'Filter type for debouncing of feedback signal HS'],
  ['DiagSetAdFdbkFilterTyp_LS' ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,undef  ,'cnvn_Phys2Reg' ,'Filter type for debouncing of feedback signal LS'],
  ['DiagSetAdFdbkDsblWin_HS'   ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'ns'   ,'cnvn_Phys2Reg' ,'Disable window for the check of the auto-diagnosis feedback signals HS'],
  ['DiagSetAdFdbkDsblWin_LS'   ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'ns'   ,'cnvn_Phys2Reg' ,'Disable window for the check of the auto-diagnosis feedback signals LS'],
  ['DiagSetAdFdbkThresVds_HS'  ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'mV'   ,'cnvn_mV2Lvl'   ,'Vds threshold for auto diagnosis HS'],
  ['DiagSetAdFdbkThresVsrc_HS' ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'mV'   ,'cnvn_mV2Lvl'   ,'Vsrc threshold for auto diagnosis HS'],
  ['DiagSetAdFdbkThresVds_LS'  ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'mV'   ,'cnvn_mV2Lvl'   ,'Vds threshold for auto diagnosis LS'],
  ['DiagSetBdFdbkThresVds_HS'  ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'mV'   ,'cnvn_mV2Lvl'   ,'Vds threshold for bias diagnosis HS'],
  ['DiagSetBdFdbkThresVsrc_HS' ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'mV'   ,'cnvn_mV2Lvl'   ,'Vsrc threshold for bias diagnosis HS'],
  ['DiagSetBdFdbkThresVds_LS'  ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'mV'   ,'cnvn_mV2Lvl'   ,'Vds threshold for bias diagnosis LS'],
  ['DiagSetLsOffThresVds_LS'   ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'mV'   ,'cnvn_mV2Lvl'   ,'Vds threshold for LS-off diagnosis'],
  # Parameter for selection of diagnostic data set (SignalSelDiag)
  ['SignalSelDiag'             ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,undef  ,'cnvn_OneToOne' ,'Signal specific selection of diagnostic data set'],
  # Parameters for current comparator (SignalCurrComp)
  ['SignalCurrCompGain'        ,'mandatory' ,'ct_none'  ,'ta_ucmacro' ,'if_none'   ,undef  ,'cnvn_gain'     ,'Gain for current signal'],
  ['SignalCurrCompResistance'  ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'mOhm' ,'cnvn_mOhm2Ohm' ,'Resistance of shunt resistor (not used in microcode)'],
  ['SignalCurrCompFilterLen'   ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,'ns'   ,'cnvn_Phys2Reg' ,'Filtering time for the current feedback signal - 167ns'],
  ['SignalCurrCompFilterType'  ,'mandatory' ,'ct_none'  ,'ta_none'    ,'if_none'   ,undef  ,'cnvn_Phys2Reg' ,'Filter type for the current feedback signal'],
  # Configurable parameters (SignalPara)
  ['ACTDLYLSHS'                ,'mandatory' ,'ct_const' ,'ta_ucmacro' ,'if_none'   ,'ns'   ,'cnvn_ns2Eoc'   ,'Delay between switching on lowside and battery highside'],
  ['CYCLSOFF'                  ,'mandatory' ,'ct_var'   ,'ta_dram'    ,'if_var'    ,undef  ,'cnvn_OneToOne' ,'HS OFF cycles until LS is also switched off'],
  ['DACTDLYHSLS'               ,'mandatory' ,'ct_const' ,'ta_ucmacro' ,'if_none'   ,'ns'   ,'cnvn_ns2Eoc'   ,'Delay between switching off battery highside and lowside'],
  ['FDLNGTH'                   ,'mandatory' ,'ct_const' ,'ta_ucmacro' ,'if_none'   ,'ns'   ,'cnvn_ns2Eoc'   ,'Fast decay length at end of actuation'],
  ['MAXHSOFFTIM'               ,'mandatory' ,'ct_const' ,'ta_ucmacro' ,'if_none'   ,'ns'   ,'cnvn_ns2Eoc'   ,'Maximum off time for 2 point governor'],
  ['MAXHSONTIM'                ,'mandatory' ,'ct_const' ,'ta_ucmacro' ,'if_none'   ,'ns'   ,'cnvn_ns2Eoc'   ,'Maximum on time for 2 point governor'],
  ['OAGAIN'                    ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none'   ,undef  ,'cnvn_Phys2Reg' ,'Analog output gain'],
  ['PRSCLR'                    ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none'   ,undef  ,'cnvn_Phys2Reg' ,'Prescaler for all timing variables'],
  ['SLEWRHS'                   ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none'   ,'mv/us','cnvn_Phys2Reg' ,'Driver slew rate HS battery FET'],
  ['SLEWRLS'                   ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none'   ,'mv/us','cnvn_Phys2Reg' ,'Driver slew rate LS FET'],
  ['STACTIVE'                  ,'mandatory' ,'ct_var'   ,'ta_dram'    ,'if_var'    ,undef  ,'cnvn_OneToOne' ,'Initial value of active flag'],
  ['VDSREFHS'                  ,'mandatory' ,'ct_const' ,'ta_none'    ,'if_none'   ,undef  ,'cnvn_Phys2Reg' ,'Vds reference voltage for HS'],
  # Parameters of DRAM group 'Dset' (SignalDSetPara)
  ['CURH'                      ,'mandatory' ,'ct_var'   ,'ta_dram'    ,undef       ,'mA'   ,'cnvn_mA2DAC'   ,'Upper current limit for 2 point governor'],
  ['CURL'                      ,'mandatory' ,'ct_var'   ,'ta_dram'    ,undef       ,'mA'   ,'cnvn_mA2DAC'   ,'Lower current limit for 2 point governor'],
  ['FWLNGTH'                   ,'mandatory' ,'ct_var'   ,'ta_dram'    ,undef       ,'ns'   ,'cnvn_ns2Eoc'   ,'Additional freewheeling time afzer reaching lower current level'],
  ['LHOFF'                     ,'mandatory' ,'ct_var'   ,'ta_dram'    ,undef       ,'ns'   ,'cnvn_ns2Eoc'   ,'HS-off period in limp home mode'],
  ['LHON'                      ,'mandatory' ,'ct_var'   ,'ta_dram'    ,undef       ,'ns'   ,'cnvn_ns2Eoc'   ,'HS-on period in limp home mode'],
  );


  ######################################################################################################################
  # Array 2
  # Parameters which can't be configured by BCT
  #
  # Additional columns:
  # SETVAL => Physical set value of parameter
  ######################################################################################################################
  my @paraNoConf_a = (
  ['NAME'          ,'SETVAL' ,'TARGET'     ,'INTERFACE' ,'UNIT' ,'CNVN'          ,'COMMENT'],
  # Measurement parameters (DRAM group 'Measmt')
  ['CNT'           ,0        ,'ta_dram'    ,undef       ,undef  ,'cnvn_OneToOne' ,'ID of current regulation cycle'],
  ['IMAXFALL'      ,0        ,'ta_dram'    ,undef       ,'mA'   ,'cnvn_mA2DAC'   ,'Maximum current of falling edge'],
  ['IMAXRISE'      ,0        ,'ta_dram'    ,undef       ,'mA'   ,'cnvn_mA2DAC'   ,'Maximum current of rising edge'],
  ['IMIN'          ,0        ,'ta_dram'    ,undef       ,'mA'   ,'cnvn_mA2DAC'   ,'Minimum current of falling and rising edge'],
  ['TIFW'          ,0        ,'ta_dram'    ,undef       ,'ns'   ,'cnvn_ns2Eoc'   ,'Additional frewheeling time in this cycle'],
  ['TIFALL'        ,0        ,'ta_dram'    ,undef       ,'ns'   ,'cnvn_ns2Eoc'   ,'Duration of falling edge'],
  ['TIRISE'        ,0        ,'ta_dram'    ,undef       ,'ns'   ,'cnvn_ns2Eoc'   ,'Duration of rising edge'],

  # Not configurable parameters
  ['CURTEST'       ,0        ,'ta_cvar',   ,'if_var'    ,'mA'   ,'cnvn_mA2DAC'   ,'Parameter for getting current levels of DAC'],
  ['OFFSCOMP_EOC'  ,undef    ,'ta_ucmacro' ,undef       ,'ns'   ,'cnvn_ns2Eoc'   ,'Delay of pre-run due to offset compensation'],
  ['DSBLWINLS'     ,undef    ,'ta_ucmacro' ,undef       ,'ns'   ,'cnvn_ns2Eoc'   ,'Disable window for LS (microcode)'],

  # Tolerance parameters
  ['CURH_TOLR'     ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2mA'  ,'Tolerance of data set member CURH'],
  ['CURL_TOLR'     ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2mA'  ,'Tolerance of data set member CURL'],
  ['FWLNGTH_TOLR'  ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2ns'  ,'Tolerance of data set member FWLNGTH'],
  ['LHOFF_TOLR'    ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2ns'  ,'Tolerance of data set member LHOFF'],
  ['LHON_TOLR'     ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2ns'  ,'Tolerance of data set member LHON'],

  ['IMAXFALL_TOLR' ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2mA'  ,'Tolerance of data set member IMAXFALL'],
  ['IMAXRISE_TOLR' ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2mA'  ,'Tolerance of data set member IMAXRISE'],
  ['IMIN_TOLR'     ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2mA'  ,'Tolerance of data set member IMIN'],
  ['TIFW_TOLR'     ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2ns'  ,'Tolerance of data set member TIFW'],
  ['TIFALL_TOLR'   ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2ns'  ,'Tolerance of data set member TIFALL'],
  ['TIRISE_TOLR'   ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2ns'  ,'Tolerance of data set member TIRISE'],

  ['CURTEST_TOLR'  ,1        ,'ta_cmacro'  ,'if_config' ,'x'    ,'cnvn_tolr2mA'  ,'Tolerance of CURTEST'],
  );

  ######################################################################################################################
  # Array 3
  # Parameters used in microcode
  #
  # Additional columns:
  # UCNAME => Deviating name of parameter in microcode. Also used for end-of-count values (*_EOC).
  #
  # UCTYPE => Type of microcode constant
  #           uc_gain  => argument of stgn command
  #           uc_8bit  => 8-bit microcode value
  #           uc_16bit => 16-bit microcode value split in *_HI and *_LO values (8 bit each)
  #
  # PRSCLR => Prescaler for counter values
  #           Number  => time value (number of ticks) is divided by the given number
  #           ps_cnt3 => timing parameter uses counter3
  #           ps_cnt4 => timing parameter uses counter4
  #           The prescaler of counter 3 and 4 is configured by the parameter PRSCLR
  #
  # EOCOFS => Offset value for calculation of end-of-count value of timing parameter (in ticks)
  ######################################################################################################################
  my @paraUcode_a = (
  ['NAME'                      ,'UCNAME'          ,'UCTYPE'   ,'PRSCLR'  ,'EOCOFS'],
  ['ACTDLYLSHS'                ,'ACTDLYLSHS_EOC'  ,'uc_8bit'  ,1         ,undef   ],
  ['DACTDLYHSLS'               ,'DACTDLYHSLS_EOC' ,'uc_8bit'  ,1         ,2       ],
  ['FWLNGTH'                   ,undef             ,undef      ,'ps_cnt4' ,2       ],
  ['LHOFF'                     ,'LHOFF_EOC'       ,undef      ,'ps_cnt3' ,2       ],
  ['LHON'                      ,'LHON_EOC'        ,undef      ,'ps_cnt3' ,2       ],
  ['FDLNGTH'                   ,'FDLNGTH_EOC'     ,'uc_16bit' ,'ps_cnt3' ,undef   ],
  ['MAXHSOFFTIM'               ,'MAXHSOFFTIM_EOC' ,'uc_16bit' ,'ps_cnt4' ,1       ],
  ['MAXHSONTIM'                ,'MAXHSONTIM_EOC'  ,'uc_16bit' ,'ps_cnt4' ,1       ],
  ['OFFSCOMP_EOC'              ,undef             ,'uc_16bit' ,'ps_cnt3' ,undef   ],
  ['TIFALL'                    ,undef             ,undef      ,'ps_cnt3' ,0       ],
  ['TIRISE'                    ,undef             ,undef      ,'ps_cnt3' ,0       ],
  ['TIFW'                      ,undef             ,undef      ,'ps_cnt4' ,2       ],
  ['DSBLWINLS'                 ,'DSBLWINLS_EOC'   ,'uc_8bit'  ,1         ,2       ],
  ['SignalCurrCompGain'        ,'CURRCOMPGAIN'    ,'uc_gain'],
  # Voltage thresholds for chth command
  ['DiagSetAdFdbkThresVds_HS'  ,'ADTHRESVDS_HS'],
  ['DiagSetAdFdbkThresVsrc_HS' ,'ADTHRESVSRC_HS'],
  ['DiagSetAdFdbkThresVds_LS'  ,'ADTHRESVDS_LS'],
  ['DiagSetBdFdbkThresVds_HS'  ,'BDTHRESVDS_HS'],
  ['DiagSetBdFdbkThresVsrc_HS' ,'BDTHRESVSRC_HS'],
  ['DiagSetBdFdbkThresVds_LS'  ,'BDTHRESVDS_LS'],
  ['DiagSetLsOffThresVds_LS'   ,'LSOFFTHRESVDS_LS'],
  );

  ######################################################################################################################
  # Array 4
  # Definition of data sets in DRAM
  #
  # TARGET must be ta_dram
  # INTERFACE must be if_dset
  #
  # Additional column:
  # GRP => Group the data set is belonging to. The structure of the group is defined in %groupsDef_h.
  ######################################################################################################################
  my @dsetDram_a = (
  ['NAME'    ,'TARGET'  ,'GRP',   ,'INTERFACE' ,'COMMENT'],
  ['DSet0'   ,'ta_dram' ,'DSet'   ,'if_dset'   ,'DRAM group for data set 0 (normal operation)' ],
  ['DSet1'   ,'ta_dram' ,'DSet'   ,'if_dset'   ,'DRAM group for data set 1 (deflation request)'],
  ['MEASMT'  ,'ta_dram' ,'Measmt' ,'if_dset'   ,'DRAM group for measurement parameters'],
  );

  ######################################################################################################################
  ######################################################################################################################
  ######################################################################################################################

  ###########################################################
  # Create $cfg_ph->{DEF_ALL} hash from the definition arrays
  ###########################################################

  # Loop through all parameter and data set definition arrays
  foreach my $defArray_pa (\@paraBCT_a, \@paraNoConf_a, \@paraUcode_a, \@dsetDram_a)
  {
    # Get headline (column names)
    my $colNames_pa = $defArray_pa->[0];

    # Loop through all parameter and data set definitions
    foreach my $idxRow_s (1..@{$defArray_pa}-1)
    {
      # Pointer to definition of parameter or data set
      my $definition_pa = $defArray_pa->[$idxRow_s];

      # Get BCT-name of parameter or data set (column 0)
      my $name_s = $definition_pa->[0];

      # Process properties of parameter or data set (column 1..n)
      foreach my $idxCol_s (1..@{$colNames_pa}-1)
      {
        # Get meaning of column (property) and defined value (content)
        my $property_s = $colNames_pa->[$idxCol_s];
        my $content_s = $definition_pa->[$idxCol_s];

        # Only process defined properties
        if (defined $content_s)
        {
          # Check if this property of the parameter or data set has already been defined
          if (defined $cfg_ph->{DEF_ALL}{$name_s}{$property_s})
          {
            # Throw an error if there are conflicting definitions for the same property
            conf_process::Exit("# ERROR in GetDefaultConfig()\n".
              "# Parameter $name_s:\n".
              "# Conflicting definitions of property $property_s\n".
              "# Defined as \"$cfg_ph->{DEF_ALL}{$name_s}{$property_s}\"\n".
              "# and as \"$content_s\"\n" )
              if ($cfg_ph->{DEF_ALL}{$name_s}{$property_s} ne $content_s);
          }
          else
          {
            # Store the definition in the DEF_ALL hash
            $cfg_ph->{DEF_ALL}{$name_s}{$property_s} = $content_s;
          }
        }
      } # Next column
    } # Next row
  } # Next array

  ####################################################
  # Create $cfg_ph->{DEF_GROUP} hash from %groupsDef_h
  ####################################################

  # Loop through all groups (DRAM structures)
  foreach my $groupName_s (keys %groupsDef_h)
  {
    # Pointer to group definition
    my $groupDef_pa = $groupsDef_h{$groupName_s};

    # Get headline (column names)
    my $columnNames_pa = $groupDef_pa->[0];

    # Loop through all elements (DRAM cells) of the group
    foreach my $idxRow_s (1..@{$groupDef_pa}-1)
    {
      # Pointer to the definition of the group element in the destination hash
      my $groupElm_ph = $cfg_ph->{DEF_GROUP}{$groupName_s}[$idxRow_s-1] = {};

      # Process properties of group element (column 0..n)
      foreach my $idxCol_s (0..@{$columnNames_pa}-1)
      {
        # Get meaning of column (property) and defined value (content)
        my $property_s = $columnNames_pa->[$idxCol_s];
        my $content_s = $groupDef_pa->[$idxRow_s][$idxCol_s];

        # Store the definition in the DEF_GROUP hash
        $groupElm_ph->{$property_s} = $content_s if (defined $content_s);

      } # Next column
    } # Next row
  } # Next group

  ##########################################################################
  # Process DEF_ALL hash
  # - Generate DEF_PARA hash for all parameter definitions
  # - Generate DEF_DSET hash for all data set definitions
  # - Reuse PRSCLR definition of a parameter for the related tolerance value
  ##########################################################################

  my %paras_h;          # All parameter definitions in DEF_ALL
  my %dataSets_h;       # All data set definitions in DEF_ALL

  $cfg_ph->{DEF_PARA} = \%paras_h;
  $cfg_ph->{DEF_DSET} = \%dataSets_h;

  # Loop through all defined parameters and data sets
  foreach my $defName_s (keys %{$cfg_ph->{DEF_ALL}})
  {
    # The property GRP identifies a data set
    if (defined $cfg_ph->{DEF_ALL}{$defName_s}{GRP})
    {
      $dataSets_h{$defName_s} = $cfg_ph->{DEF_ALL}{$defName_s};
    }
    else
    {
      $paras_h{$defName_s} = $cfg_ph->{DEF_ALL}{$defName_s};

      # Check if this is a tolerance value for a timing parameter
      if ($cfg_ph->{DEF_ALL}{$defName_s}{CNVN} eq 'cnvn_tolr2ns')
      {
        # Get name of the related timing parameter
        if ($defName_s =~ /^(.+)_TOLR$/)
        {
          # Use prescaler value of the related parameter
          if ((exists $cfg_ph->{DEF_ALL}{$1}) && (defined $cfg_ph->{DEF_ALL}{$1}{PRSCLR}))
          {
            $cfg_ph->{DEF_ALL}{$defName_s}{PRSCLR} //= $cfg_ph->{DEF_ALL}{$1}{PRSCLR};
          }
        }
      }
    }
  } # Next definition

  ##############################################################################
  # Process data set parameters in DEF_PARA
  # - Generate a new parameter name in DEF_PARA with the data set name as prefix
  # - Link the new parameter name to the parameter definition in DEF_ALL
  # - Remove the parameter name without prefix from DEF_PARA
  ##############################################################################

  # Loop through all data sets
  foreach my $dataSet_s (sort keys %dataSets_h)
  {
    # Get group related to the data set
    my $refGroup_s = $dataSets_h{$dataSet_s}{GRP};

    # Check if group definition exists
    conf_process::Exit("# ERROR in GetDefaultConfig()\n".
      "# \"$refGroup_s\" is not a DRAM group (referenced by data set \"$dataSet_s\")!\n")
      if (!exists $cfg_ph->{DEF_GROUP}{$refGroup_s});

    # Loop through all elements (DRAM cells) of the group
    foreach my $grpElm_ph (@{$cfg_ph->{DEF_GROUP}{$refGroup_s}})
    {
      # Collect the parameter names of the group element
      # (one element can contain two different parameters in high-byte and low-byte)
      my @paras_a = ();
      push @paras_a, $grpElm_ph->{PARALO} if (exists $grpElm_ph->{PARALO});
      push @paras_a, $grpElm_ph->{PARAHI} if (exists $grpElm_ph->{PARAHI});
      push @paras_a, $grpElm_ph->{DRAMNAME} if (@paras_a == 0);

      foreach my $paraName_s (@paras_a)
      {
        # Use data set name as prefix
        my $dsetParaName_s = $dataSet_s.'_'.$paraName_s;

        # Prevent that the generated name overwrites an existing name
        conf_process::Exit("# ERROR in GetDefaultConfig()\n".
          "# Name conflict: Generated parameter name \"$dsetParaName_s\" already exists in parameter definition\n")
          if (defined $paras_h{dsetParaName_s});

        # Link new name to definition in DEF_ALL and delete old name
        $paras_h{$dsetParaName_s} = $cfg_ph->{DEF_ALL}{$paraName_s};
        delete $paras_h{$paraName_s};
      }
    } # Next element
  } # Next data set

  # Generate sorted lists of parameters and data sets
  $cfg_ph->{LIST_PARA} = [sort keys %{$cfg_ph->{DEF_PARA}}];
  $cfg_ph->{LIST_DSET} = [sort keys %{$cfg_ph->{DEF_DSET}}];
}

########################################################################################################################
#
# ProcessConfigSet
#
# This routine is called once per config set and does all the component specific processing including the generation of
# C-code, microcode and push data, which will be stored in $out_ph.
#
# In this and each sub function:
# $inp_ph is the input => conf hash by EcucValues files and push data by other modules
# $cfg_ph is the database with all configuration data, it includes signal specific information
# $out_ph holds all generated data => code and push data
#
# Data flow: $inp_ph -> $cfg_ph -> $out_ph
#
########################################################################################################################
sub ProcessConfigSet
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];
  my $out_ph = $_[2];

  #-------------------------------------------------------------------------------------------
  # Decode the config
  #-------------------------------------------------------------------------------------------
  DecodeHWConfig             ($inp_ph, $cfg_ph); # Generate number of signals, etc., must be first!
  DecodeParameters           ($inp_ph, $cfg_ph); # Decode all parameters from config and check if values are valid
  DecodeInterrupts           ($inp_ph, $cfg_ph); # Decode interrupt settings from config

  #-------------------------------------------------------------------------------------------
  # Process parameters
  #-------------------------------------------------------------------------------------------
  ConvertParameters          ($cfg_ph); # Convert physical configuration values into internal values
  AllocateParameters         ($cfg_ph); # Allocate parameters to targets (DRAM, C-var, C-macro, uCode-macro)
  PlaceDramParameters        ($cfg_ph); # Place DRAM parameters according to DRAM layout
  AssignInterfaces           ($cfg_ph); # Determines the interfaces of the parameters

  #-------------------------------------------------------------------------------------------
  # Generate code
  #-------------------------------------------------------------------------------------------
  GenerateUCodeMacros        ($cfg_ph, $out_ph); # Generate microcode leadin general macros
  GenerateUCodeHWConfig      ($cfg_ph, $out_ph); # Generate microcode leadin with power stage definition
  GenerateUCodeParameters    ($cfg_ph, $out_ph); # Generate microcode leadin with constants
  GenerateCSignalArray       ($cfg_ph, $out_ph); # Generate C-code with signal information
  GenerateCInterfaces        ($cfg_ph, $out_ph); # Generate C-code for IoSigFsc interfaces
  GenerateCParameterInfo     ($cfg_ph, $out_ph); # Generate C-code for parameter structure (used by interfaces)
  GenerateCDRamStructs       ($cfg_ph, $out_ph); # Generate C-code structs for using DRAM groups (used by interfaces)
  GenerateCDRamInitArrays    ($cfg_ph, $out_ph); # Generate C-code to init DRAM at start-up via SPI
  GenerateCCommonMacros      ($cfg_ph, $out_ph); # Generate C-code macros, e.g. NUM_SIGNALS

  #-------------------------------------------------------------------------------------------
  # Generate report
  #-------------------------------------------------------------------------------------------
  GenerateReport             ($cfg_ph, $out_ph);

  #-------------------------------------------------------------------------------------------
  # Prepare the microcode which will be pushed to FscSrv
  #-------------------------------------------------------------------------------------------
  GenerateMicrocode          ($cfg_ph, $out_ph);

  #-------------------------------------------------------------------------------------------
  # Generate the remaining push data and convert all data into Autosar format
  #-------------------------------------------------------------------------------------------
  GeneratePushDataInterfaces ($cfg_ph);
  GeneratePushDataDramBlock  ($cfg_ph);
  GeneratePushDataHWConfig   ($cfg_ph);
  GeneratePushDataMethods    ($cfg_ph);
  GeneratePushDataOAOut      ($cfg_ph);
}

########################################################################################################################
#
# DecodeHWConfig
#
# This routine processes the hardware configuration of all signals from the input hash $inp_ph and generates the signal
# array $cfg_ph->{CFG_SIGNAL}[$idxSig_s].
#
########################################################################################################################
sub DecodeHWConfig
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];

  # Initialize the output values
  $cfg_ph->{NUM_SIGNALS} = 0;
  $cfg_ph->{CFG_SIGNAL}  = [];

  #################################################
  # Reorganize HwConf for access with signal number
  #################################################
  my %hwconf_h;
  my $cfgTag_s = CPT.'_HwConfSignal';

  # Loop over configured sequencers
  foreach my $seq_ph (@{$inp_ph->{CurConfigSet}{CPT.'_HwConf'}})
  {
    my $signals_pa = $seq_ph->{$cfgTag_s};

    # We need a 1..n relation for seq -> signal to have short-names for signals
    # but we need to check for 1..1 relation
    $cfg_ph->{EXIT}("# ERROR in DecodeHWConfig()\n".
      "# Tag ".$cfgTag_s.":\n".
      "# Please configure one signal per sequencer!\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (@{$signals_pa} != 1);

    # Pointer to hardware configuration of signal
    my $signal_ph = $signals_pa->[0];
    # Short-name of signal
    my $sigName_s = $signal_ph->{$cfgTag_s.'__KEY'}{content};
    # Related sequencer
    my $seq_s = $seq_ph->{CPT.'_HwConf__KEY'}{content};

    # Get signal number
    if ($sigName_s =~ /^$cfg_ph->{SIGNAL_PFX}(\d+)$/)
    {
      # Store signal configuration and sequencer
      $hwconf_h{$1}{SIGNAL} = $signal_ph;
      $hwconf_h{$1}{DEVCHSEQ} = $seq_s;
      # Count number of signals
      $cfg_ph->{NUM_SIGNALS}++;
    }
    else
    {
      # Invalid signal name
      $cfg_ph->{EXIT}("# ERROR in DecodeHWConfig()\n".
        "# Tag ".$cfgTag_s.": ".$sigName_s."\n".
        "# Please configure signals with prefix ".$cfg_ph->{SIGNAL_PFX}."\n".
        "# e.g. ".$cfg_ph->{SIGNAL_PFX}."0\n",
        $cfg_ph->{AAA_CFGSET_SUFFIX});
    }
  } # Next sequencer

  ########################################
  # Check if signal numbers are continuous
  ########################################
  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    $cfg_ph->{EXIT}("# ERROR in DecodeHWConfig()\n".
      "# Tag ".$cfgTag_s.":\n".
      "# Signal ".$cfg_ph->{SIGNAL_PFX}.$idxSig_s." not defined\n".
      "# Signal numbers have to be continuous!\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $hwconf_h{$idxSig_s});
  }

  ####################
  # Filling CFG_SIGNAL
  ####################
  foreach my $idxSig_s (sort keys %hwconf_h)
  {
    # Pointer to input information
    my $signal_ph  = $hwconf_h{$idxSig_s}{SIGNAL};
    # Pointer to signal specific values in configuration database
    my $cfgSig_ph = $cfg_ph->{CFG_SIGNAL}[$idxSig_s] = {};

    # Build separate dev ch seq strings
    my $devchseq_s = $hwconf_h{$idxSig_s}{DEVCHSEQ};
    $devchseq_s =~ m/DEV(\d+)CH(\d+)SEQ(\d+)/;
    my $dev_s   =  $1;
    my $ch_s    =  $2;
    my $seq_s   =  $3;
    my $devch_s =  'DEV'.$dev_s.'CH'.$ch_s;
    my $chseq_s =  'CH'.$ch_s.'SEQ'.$seq_s;

    # Store information in signal array
    $cfgSig_ph->{SIGNAME}  = $cfg_ph->{SIGNAL_PFX}.$idxSig_s;
    $cfgSig_ph->{ALIAS}    = $cfgSig_ph->{SIGNAME};
    $cfgSig_ph->{SIGIDX}   = $idxSig_s;
    $cfgSig_ph->{DEV}      = $dev_s;
    $cfgSig_ph->{CH}       = $ch_s;
    $cfgSig_ph->{SEQ}      = $seq_s;
    $cfgSig_ph->{DEVCH}    = $devch_s;
    $cfgSig_ph->{DEVCHSEQ} = $devchseq_s;
    $cfgSig_ph->{STATE}    = $signal_ph->{$cfgTag_s.'State'}{content};
    $cfgSig_ph->{LS}       = GetNumFromConfTerm ($cfg_ph, $signal_ph, $cfgTag_s.'LSFet','LS');
    $cfgSig_ph->{HS}       = GetNumFromConfTerm ($cfg_ph, $signal_ph, $cfgTag_s.'HSFet','HS');
    $cfgSig_ph->{DAC}      = GetNumFromConfTerm ($cfg_ph, $signal_ph, $cfgTag_s.'Sense','VSENSE');
    $cfgSig_ph->{AOUT}     = GetNumFromConfTerm ($cfg_ph, $signal_ph, $cfgTag_s.'AOut', 'OA');

    # Get expected DAC (microcode uses sssc for access to DAC)
    my $exptDac_s = { CH1SEQ0 => 1,
                      CH1SEQ1 => 2,
                      CH2SEQ0 => 3,
                      CH2SEQ1 => 4,
                      CH3SEQ0 => 5,
                      CH3SEQ1 => 6
                    }->{$chseq_s};

    # Check if correct DAC is configured
    $cfg_ph->{EXIT}("# ERROR in DecodeHWConfig()\n".
      "# In tag ".$cfgTag_s."Sense for $devchseq_s:\n".
      "# $cfg_ph->{CPT} does not support free assignment of the VSENSE input!\n".
      "# The number of the VSENSE is hard-assigned to the channel/sequencer!\n".
      "# For sequencer ".$seq_s." of channel ".$ch_s." the VSENSE must be $exptDac_s".
      ", but you configured ".$cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DAC}."!\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if ($cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DAC} != $exptDac_s);

  } # Next signal

  # Check constraint by C-function GetCErr
  $cfg_ph->{EXIT}("# ERROR in DecodeHWConfig()\n".
    "# Number of configured signals for component $cfg_ph->{CPT} ($cfg_ph->{NUM_SIGNALS}\n".
    "# exceeds the number of supported signals ($cfg_ph->{MAX_SIGNALS})!\n",
    $cfg_ph->{AAA_CFGSET_SUFFIX})
    if ($cfg_ph->{NUM_SIGNALS} > $cfg_ph->{MAX_SIGNALS});
}

########################################################################################################################
#
# DecodeParameters
#
# This routine processes all parameters from the input hash $inp_ph and evaluates them against the parameter definition
# $cfg_ph->{DEF_ALL}. The configuration values are provided in the signal specific configuration hashes
# $cfg_ph->{CFG_DSET}[$idxSig_s] and $cfg_ph->{CFG_PARA}[$idxSig_s].
#
########################################################################################################################
sub DecodeParameters
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    my $sigName_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{SIGNAME};

    ######################################
    # Search signal specific configuration
    ######################################

    # Pointer to signal configuration
    my $signal_ph;
    my $cfgTag_s = CPT.'_Signal';

    # Check if there is a signal configuration
    $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
      "# Tag $cfgTag_s is missing!\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!exists $inp_ph->{CurConfigSet}{$cfgTag_s});

    # Search signal name in signal configuration
    foreach my $sigConf_ph (@{$inp_ph->{CurConfigSet}{$cfgTag_s}})
    {
      if ($sigConf_ph->{$cfgTag_s.'__KEY'}{content} eq $sigName_s)
      {
        $signal_ph = $sigConf_ph;
      }
    }

    # Check if signal name has been found
    $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
      "# In $cfg_ph->{IOSIG_CC} config, there is a signal $sigName_s,\n".
      "# but in $cfgTag_s config, the signal is missing! Please add $sigName_s!\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $signal_ph);


    # Get signal alias
    $cfgTag_s = CPT.'_SignalCustSpecName';
    my $sigAlias_s = $signal_ph->{$cfgTag_s}{content};

    if (defined $sigAlias_s)
    {
      if ($sigAlias_s =~ /^$cfg_ph->{SIGNAL_PFX}_[A-Z0-9]+$/)
      {
        $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{ALIAS} = $sigAlias_s;
      }
      else
      {
        # Invalid signal alias
        $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
          "# Tag ".$cfgTag_s.":\n".
          "# Invalid signal alias '$sigAlias_s'!\n".
          "# Please configure signal alias with prefix ".$cfg_ph->{SIGNAL_PFX}."_\n".
          "# The suffix is only allowed to contain digits and upper case letters!\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX});
      }
    }



    #############################################################################
    # Collect configuration data from different locations and handle them at once
    #############################################################################

    my %confParaInput_h;
    my %confDSetInput_h;

    ####################
    # Group 'SignalPara'
    ####################
    $cfgTag_s = CPT.'_SignalPara';
    if (exists $signal_ph->{$cfgTag_s})
    {
      # Loop through all configured single parameters
      foreach my $singlePara_ph (@{$signal_ph->{$cfgTag_s}})
      {
        my $paraName_s = $singlePara_ph->{$cfgTag_s.'__KEY'}{content};
        my $value_s    = $singlePara_ph->{$cfgTag_s.'Value'}{content};

        # Exit if value is missing
        $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
          "# Tag ".$cfgTag_s."Value is missing for parameter $paraName_s\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX})
          if (!defined $value_s);

        # Exit if parameter is configured more than once
        $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
          "# Parameter $paraName_s is configured more than once!\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX})
          if (exists $confParaInput_h{$paraName_s});

        # Store configuration data
        $confParaInput_h{$paraName_s} =
          { SETVAL   => $value_s,
            CBFUNC   => $singlePara_ph->{$cfgTag_s.'CallbackFunction'}{content},
            CBHEADER => $singlePara_ph->{$cfgTag_s.'CallbackHeaderfile'}{content},
            CATEGORY => $singlePara_ph->{$cfgTag_s.'Category'}{content}
          };
      }
    }

    ####################
    # Group 'SignalDSet'
    ####################
    $cfgTag_s = CPT.'_SignalDSet';
    if (exists($signal_ph->{$cfgTag_s}))
    {
      # Loop through all configured data sets
      foreach my $dSet_ph (@{$signal_ph->{$cfgTag_s}})
      {
        my $dsetName_s = $dSet_ph->{$cfgTag_s.'__KEY'}{content};
        $confDSetInput_h{$dsetName_s} =
        { CBFUNC   => $dSet_ph->{$cfgTag_s.'CallbackFunction'}{content},
          CBHEADER => $dSet_ph->{$cfgTag_s.'CallbackHeaderfile'}{content},
          CATEGORY => $dSet_ph->{$cfgTag_s.'Category'}{content}
        };
        # Loop through all configured parameters of data set
        foreach my $dSetPara_ph (@{$dSet_ph->{$cfgTag_s.'Para'}})
        {
          # Use data set name as prefix for the data set specific parameter
          my $paraName_s = $dsetName_s.'_'.$dSetPara_ph->{$cfgTag_s.'Para__KEY'}{content};
          my $value_s    = $dSetPara_ph->{$cfgTag_s.'ParaValue'}{content};

          # Exit if value is missing
          $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
            "# Tag ".$cfgTag_s."ParaValue is missing for parameter $paraName_s\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX})
            if (!defined $value_s);

          # Exit if parameter is configured more than once
          $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
            "# Parameter $paraName_s is configured more than once!\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX})
            if (exists $confParaInput_h{$paraName_s});

        # Store configuration data
          $confParaInput_h{$paraName_s} =
            { SETVAL   => $value_s,
              CATEGORY => $confDSetInput_h{$dsetName_s}{CATEGORY},
              DSET     => $dsetName_s
            };
        }
      }
    }

    ########################
    # Group 'SignalCurrComp'
    ########################
    $cfgTag_s = CPT.'_SignalCurrComp';
    if (exists $signal_ph->{$cfgTag_s})
    {
      # Store configuration data
      my $currComp_ph = $signal_ph->{$cfgTag_s};
      $confParaInput_h{SignalCurrCompResistance} = {SETVAL => $currComp_ph->{$cfgTag_s.'Resistance'}{content}};
      $confParaInput_h{SignalCurrCompFilterLen}  = {SETVAL => $currComp_ph->{$cfgTag_s.'FilterLen'}{content}};
      $confParaInput_h{SignalCurrCompFilterType} = {SETVAL => $currComp_ph->{$cfgTag_s.'FilterType'}{content}};
      $confParaInput_h{SignalCurrCompGain}       = {SETVAL => $currComp_ph->{$cfgTag_s.'Gain'}{content}};
    }

    #####################
    # Diagnostic data set
    #####################

    # Diagnostic data set selection
    $confParaInput_h{SignalSelDiag} = {SETVAL => $signal_ph->{CPT.'_SignalSelDiag'}{content}};

    # Pointer to diagnostic data set
    my $diagSet_ph;
    $cfgTag_s = CPT.'_DiagSet';
    if (defined $confParaInput_h{SignalSelDiag})
    {
      # Search desired diagnostic data set in configuration
      foreach my $diagConf_ph (@{$inp_ph->{$cfgTag_s }})
      {
        if ($confParaInput_h{SignalSelDiag}{SETVAL} eq $diagConf_ph->{$cfgTag_s .'__KEY'}{content})
        {
          $diagSet_ph = $diagConf_ph;
        }
      }
    }

    # Check if diagnostic data set has been found
    $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
      "# Tag $cfg_ph->{CPT}_SignalSelDiag\n".
      "# does not point to a valid diagnostic data set for the signal $sigName_s !\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $diagSet_ph);

    ############################################
    # Extract feedbacks from diagnostic data set
    ############################################

    # Auto-diagnosis
    $cfgTag_s = CPT.'_DiagSetAdFdbk';
    # Loop through all configured pre-drivers
    foreach my $driver_ph (@{$diagSet_ph->{CPT.'_DiagSetAd'}{$cfgTag_s}})
    {
      # Get name of pre-driver (HS, LS)
      my $driver_s = $driver_ph->{$cfgTag_s.'__KEY'}{content};

      # Loop through the feedback parameters
      foreach my $fbkPara_s ('DsblWin', 'FilterLen', 'FilterTyp', 'ThresVds', 'ThresVsrc')
      {
        if (exists $driver_ph->{$cfgTag_s.$fbkPara_s})
        {
          # Append pre-driver name to parameter name and store the configuration value
          $confParaInput_h{'DiagSetAdFdbk'.$fbkPara_s.'_'.$driver_s} =
            {SETVAL => $driver_ph->{$cfgTag_s.$fbkPara_s}{content}};
        }
      }
    }

    # Bias-diagnosis
    $cfgTag_s = CPT.'_DiagSetBdFdbk';
    # Loop through all configured pre-drivers
    foreach my $driver_ph (@{$diagSet_ph->{CPT.'_DiagSetBd'}{$cfgTag_s}})
    {
      # Get name of pre-driver (HS, LS)
      my $driver_s = $driver_ph->{$cfgTag_s.'__KEY'}{content};

      # Loop through the feedback parameters
      foreach my $fbkPara_s ('ThresVds', 'ThresVsrc')
      {
        if (exists $driver_ph->{$cfgTag_s.$fbkPara_s})
        {
          # Append pre-driver name to parameter name and store the configuration value
          $confParaInput_h{'DiagSetBdFdbk'.$fbkPara_s.'_'.$driver_s} =
            {SETVAL => $driver_ph->{$cfgTag_s.$fbkPara_s}{content}};
        }
      }
    }

    # LS-off diagnosis
    $cfgTag_s = CPT.'_DiagSetLsOff';
    if (exists ($diagSet_ph->{$cfgTag_s}))
    {
      $confParaInput_h{DiagSetLsOffThresVds_LS} =
        {SETVAL => $diagSet_ph->{$cfgTag_s}{$cfgTag_s.'ThresVds'}{content}};
    }

    ####################
    # Autosar parameters
    ####################
    $confParaInput_h{DevErrorDetect} =
      {SETVAL => $inp_ph->{CPT.'_General'}{CPT.'_DevErrorDetect'}{content}};

    $confParaInput_h{VersionInfoApi} =
      {SETVAL => $inp_ph->{CPT.'_General'}{ CPT.'_VersionInfoApi'}{content}};

    ####################################################################################################################
    # Process configured data sets
    ####################################################################################################################

    # Loop through all configured data sets
    foreach my $confDSetInputName_s (sort keys %confDSetInput_h)
    {
      my $dsetInput_ph  = $confDSetInput_h{$confDSetInputName_s};                     # Actual configuration
      my $dsetDef_ph    = $cfg_ph->{DEF_DSET}{$confDSetInputName_s};                  # Definition
      my $dsetConf_ph   = $cfg_ph->{CFG_DSET}{$confDSetInputName_s}[$idxSig_s] = {};  # Output

      # Check if data set is supported
      $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
        "# Configuration of data set $confDSetInputName_s is not possible, data set is unknown!\n",
        $cfg_ph->{AAA_CFGSET_SUFFIX})
        if (!defined $dsetDef_ph);

      # Get category of data set (must be VARIABLE)
      my $category_s = $dsetInput_ph->{CATEGORY};

      # Check configured category
      if (!defined $category_s)
      {
        # Category is not configured
        $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
          "# Data set $confDSetInputName_s has no category, please set category to VARIABLE!\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX});
      }
      elsif ($category_s eq 'VARIABLE')
      {
        # OK
      }
      else
      {
        # Invalid category
        $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
          "# Category of data set $confDSetInputName_s must be VARIABLE!\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX});
      }

      # Check configured callback information
      if ((defined $dsetInput_ph->{CBFUNC}) && (defined $dsetInput_ph->{CBHEADER}))
      {
        # Make sure that there is no empty string!
        if (($dsetInput_ph->{CBFUNC} ne '') && ($dsetInput_ph->{CBHEADER} ne ''))
        {
          $dsetConf_ph->{CBFUNC}   = $dsetInput_ph->{CBFUNC};
          $dsetConf_ph->{CBHEADER} = $dsetInput_ph->{CBHEADER};
        }
        else
        {
          $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
            "# In configuration of data set $confDSetInputName_s:\n".
            "# CallbackFunction tag and CallbackHeaderfile tag must not be empty!\n".
            "# Please remove configuration of theses tags if not needed!\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
      }
    } # Next data set

    ####################################################################################################################
    # Process configured parameters
    ####################################################################################################################

    # Loop through all configured parameters
    foreach my $confParaInputName_s (sort keys %confParaInput_h)
    {
      my $paraInput_ph  = $confParaInput_h{$confParaInputName_s};                     # Actual configuration
      my $paraDef_ph    = $cfg_ph->{DEF_PARA}{$confParaInputName_s};                  # Definition
      my $paraConf_ph   = $cfg_ph->{CFG_PARA}{$confParaInputName_s}[$idxSig_s] = {};  # Output

      # Check if parameter name is known
      $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
        "# Unknown parameter '$confParaInputName_s'!\n",
        $cfg_ph->{AAA_CFGSET_SUFFIX})
        if (!defined $paraDef_ph);

      # A parameter which is a member of a data set won't appear in DEF_ALL as the whole
      # parameter name with the data set name as prefix is only generated in DEF_PARA.
      # => If a parameter is not listed in DEF_ALL it must be part of a data set!
      $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
        "# Parameter $confParaInputName_s must be configured within a data set!\n",
        $cfg_ph->{AAA_CFGSET_SUFFIX})
        if ((!defined $cfg_ph->{DEF_ALL}{$confParaInputName_s}) && (!defined $paraInput_ph->{DSET}));

      # A parameter without CONFTYPE is not configurable
      my $confType_s = $paraDef_ph->{CONFTYPE};
      $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
        "# It is not possible to configure the parameter $confParaInputName_s!\n",
        $cfg_ph->{AAA_CFGSET_SUFFIX})
        if (!defined $confType_s);

      # Check configured category
      my $category_s = $paraInput_ph->{CATEGORY};

      ### Check case CONSTANT ###
      if ($confType_s eq 'ct_const')
      {
        if (!defined $category_s)
        {
          $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
            "# Parameter $confParaInputName_s has no category, please set category to CONSTANT!\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
        elsif ($category_s eq 'CONSTANT')
        {
          # OK
        }
        else
        {
          $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
            "# Category of parameter $confParaInputName_s must be CONSTANT!\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
      }
      ### Check case VARIABLE ###
      elsif ($confType_s eq 'ct_var')
      {
        if (!defined $category_s)
        {
          $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
            "# Parameter $confParaInputName_s has no category, please set category to VARIABLE!\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
        elsif ($category_s eq 'VARIABLE')
        {
          # OK
        }
        else
        {
          $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
            "# Category of parameter $confParaInputName_s must be VARIABLE!\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
      }
      ### Check case VARIABLE or CONSTANT ###
      elsif ($confType_s eq 'ct_varconst')
      {
        if (!defined $category_s)
        {
          $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
            "# Parameter $confParaInputName_s has no category, please set category to VARIABLE or CONSTANT!\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX});
        }
        elsif ($category_s eq 'VARIABLE')
        {
          # Use ta_dram to allocate parameter to DRAM
          $paraConf_ph->{TARGET} = 'ta_dram' if (!defined $paraDef_ph->{TARGET});
        }
        else
        {
          # Use ta_macro to have ta_ucmacro + ta_cmacro for getvar interface
          $paraConf_ph->{TARGET} = 'ta_macro' if (!defined $paraDef_ph->{TARGET});
        }
      }
      ### Parameter will not be allocated ###
      elsif ($confType_s eq 'ct_none')
      {
        # Nothing to do
      }
      else
      {
        $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
          "# Invalid configuration type in parameter definition of parameter $confParaInputName_s!\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX});
      }

      # Copy the configured values to conf hash
      $paraConf_ph->{CATEGORY} = $category_s;
      $paraConf_ph->{SETVAL} = $paraInput_ph->{SETVAL};
      $paraConf_ph->{DSET} = $paraInput_ph->{DSET} if(defined $paraInput_ph->{DSET});

      # Check configured callback information
      if ((defined $paraInput_ph->{CBFUNC}) && (defined $paraInput_ph->{CBHEADER}))
      {
        # Make sure that there is no empty string
          $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
            "# In configuration of parameter $confParaInputName_s:\n".
            "# CallbackFunction tag and CallbackHeaderfile tag must not be empty!\n".
            "# Please remove configuration of theses tags if not needed!\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX})
            if (($paraInput_ph->{CBFUNC} eq '') || ($paraInput_ph->{CBHEADER} eq ''));

        # Copy the configured values to conf hash
        $paraConf_ph->{CBFUNC}   = $paraInput_ph->{CBFUNC};
        $paraConf_ph->{CBHEADER} = $paraInput_ph->{CBHEADER};
      }
    } # Next parameter

    ####################################################
    # Check if there are not configured mandatory values
    ####################################################
    my @confDataMissing_a;
    foreach my $paraName_s (@{$cfg_ph->{LIST_PARA}})
    {
      my $importance_s = $cfg_ph->{DEF_PARA}{$paraName_s}{IMPORTANCE};

      # All mandatory parameters should now have a value
      if ((defined $importance_s) && ($importance_s eq 'mandatory') &&
          (!defined $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{SETVAL}))
      {
        push @confDataMissing_a, $paraName_s.' -> '.$cfg_ph->{DEF_PARA}{$paraName_s}{COMMENT};
      }
    }

    $cfg_ph->{EXIT}("# ERROR in DecodeParameters()\n".
      "# The following parameters are mandatory, but missing for signal $idxSig_s:\n".
      "# ".join ("\n# ", @confDataMissing_a)."\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (@confDataMissing_a);

    ###########################################
    # Set values of not configurable parameters
    ###########################################

    # Reuse configuration value of disable window of LS for microcode
    $cfg_ph->{CFG_PARA}{DSBLWINLS}[$idxSig_s]{SETVAL} = $cfg_ph->{CFG_PARA}{DiagSetAdFdbkDsblWin_LS}[$idxSig_s]{SETVAL};

    # Set minimum waiting time after stopping offset compensation
    $cfg_ph->{CFG_PARA}{OFFSCOMP_EOC}[$idxSig_s]{SETVAL} = $cfg_ph->{OC_PERIOD} * 2;

  } # Next signal
}

########################################################################################################################
#
# DecodeInterrupts
#
# This routine just copies the interrupt configuration data to FscSrv configuration data.
#
########################################################################################################################
sub DecodeInterrupts
{
  my $inp_ph = $_[0];
  my $cfg_ph = $_[1];

  #########################################################
  # Interrupt configuration: copy directly to SRV push data
  #########################################################
  my $cfgTag_s = CPT.'_Interrupt';
  my $interrupt_pa = $inp_ph->{$cfgTag_s};

  if (defined $interrupt_pa)
  {
    foreach my $interrupt_ph (@{$interrupt_pa})
    {
      # Get configuration values
      my $name_s     = $interrupt_ph->{$cfgTag_s.'__KEY'}{content};
      my $header_s   = $interrupt_ph->{$cfgTag_s.'CallbackHeaderfile'}{content};
      my $callback_s = $interrupt_ph->{$cfgTag_s.'CallbackFunction'}{content};

      # Check if header file and callback function are named
      if ( (!defined $header_s)   || ($header_s   eq '') ||
           (!defined $callback_s) || ($callback_s eq ''))
      {
        $cfg_ph->{EXIT}("# ERROR in DecodeConfigInterrupts()\n".
          "# In configuration of parameter $name_s:\n".
          "# Either CALLBACK_FUNCTION tag or CALLBACK_HEADERFILE tag is empty!",
          $cfg_ph->{AAA_CFGSET_SUFFIX});
      }

      foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
      {
        # Same config for all sequencers
        my $devchseq_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DEVCHSEQ};
        $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Int_KG}{$name_s}{IntFile} = $header_s;
        $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Int_KG}{$name_s}{IntFunc} = $callback_s;
      }
    } # Next interrupt configuration
  }
}

########################################################################################################################
#
# ConvertParameters
#
# This routine converts the configuration values of the parameters according the conversion rules into internal values,
# stores the result in INTVAL and reports the action in the conversion info string CNVNINFO.
#
########################################################################################################################
sub ConvertParameters
{
  my $cfg_ph = $_[0];

  # Convert all parameter values into internal representation

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # We need to convert these parameters first since they are necessary
    # for the conversion of current values with unit [mA].
    my @paraPrio = ('SignalCurrCompResistance', 'SignalCurrCompGain');

    # Loop over all parameters, parameters in @paraPrio are converted first
    foreach my $paraName_s (@paraPrio, @{$cfg_ph->{LIST_PARA}})
    {
      # Get reference to parameter definition hash and parameter configuration hash
      my $paraDef_ph = $cfg_ph->{DEF_PARA}{$paraName_s};
      my $paraConf_ph = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s] //= {};

      # Don't convert priority parameters twice
      next if (defined $paraConf_ph->{INTVAL});

      # If there is a globally defined value, but no signal specific configuration value,
      # reuse global value for signal
      if ((defined $paraDef_ph->{SETVAL}) && (!defined $paraConf_ph->{SETVAL}))
      {
        $paraConf_ph->{SETVAL} = $paraDef_ph->{SETVAL};
      }

      # If no conversion is given, we use 'cnvn_OneToOne'
      $paraDef_ph->{CNVN} = 'cnvn_OneToOne' if (!defined $paraDef_ph->{CNVN});
      my $cnvn_s = $paraDef_ph->{CNVN};

      # Get conversion parameters
      my $cnvnPara1_s;
      my $cnvnPara2_s;
      if (($cnvn_s eq 'cnvn_mA2DAC') || ($cnvn_s eq 'cnvn_tolr2mA'))
      {
        # Get conversion parameters for current values with unit [mA]
        # Shunt resistance
        $cnvnPara1_s = $cfg_ph->{CFG_PARA}{SignalCurrCompResistance}[$idxSig_s]{INTVAL};
        # Gain of amplifier
        $cnvnPara2_s = $cfg_ph->{CFG_PARA}{SignalCurrCompGain}[$idxSig_s]{INTVAL};
      }
      elsif (($cnvn_s eq 'cnvn_ns2Eoc') || ($cnvn_s eq 'cnvn_tolr2ns'))
      {
        # Get conversion parameters for timer values (= end of count values) with unit [ns]

        # EOC offset value considers runtime of microcode
        $cnvnPara1_s = $paraDef_ph->{EOCOFS};

        # Get counter prescaler
        $cnvnPara2_s = $paraDef_ph->{PRSCLR};

        # Default for EOC offset value is 0
        $cnvnPara1_s //= 0;
        # Default for timer prescaler is 1
        $cnvnPara2_s //= 1;

        # Parameter PRSCLR is used for prescalers of counter3 and counter4
        $cnvnPara2_s = $cfg_ph->{CFG_PARA}{PRSCLR}[$idxSig_s]{SETVAL}
          if ($cnvnPara2_s =~ /^ps_cnt[34]$/);

        # Store signal specific prescaler
        $paraConf_ph->{PRSCLR} = $cnvnPara2_s;
      }

      # Get configured value (or defined value if not configured)
      my $setValue_s = $paraConf_ph->{SETVAL};

      # Don't process parameters which have neither a configured nor a pre-defined value
      next if (!defined $setValue_s);

      # Convert physical value into internal value
      my $intValue_s = CnvPhysToIntValue ($cfg_ph, $paraName_s, $setValue_s, $cnvn_s, $cnvnPara1_s, $cnvnPara2_s);

      # Convert internal value back into physical value to see the effects of conversion
      my $actPhyVal_s = CnvIntToPhysValue ($cfg_ph, $paraName_s, $intValue_s, $cnvn_s, $cnvnPara1_s, $cnvnPara2_s);

      # Get the unit of the parameter
      my $unit_s = $paraDef_ph->{UNIT};

      ##########################
      # Generate conversion info
      ##########################

      # Distinguish between configuration value (BCT parameter) and given value
      my $source_s = (defined $paraDef_ph->{IMPORTANCE}) ? 'Config value' : 'Given value';

      # Write initial value
      $paraConf_ph->{CNVNINFO} = "$source_s $setValue_s";
      # Add unit
      $paraConf_ph->{CNVNINFO} .= ' '.$unit_s if (defined $unit_s);

      # Check conversion type
      if ($cnvn_s eq 'cnvn_ns2ticks')
      {
        # Display number of ticks in dec and hex
        $paraConf_ph->{CNVNINFO} .= sprintf(" => %d = 0x%04x ticks", $intValue_s, $intValue_s);
      }
      elsif ($cnvn_s eq 'cnvn_ns2Eoc')
      {
        # Convert physical value into system ticks
        my $ticks_s = CnvPhysToIntValue ($cfg_ph, $paraName_s, $setValue_s, 'cnvn_ns2ticks');

        # Add number of system ticks, conversion parameters and final timer ticks in dec and hex
        $paraConf_ph->{CNVNINFO} .= sprintf(
          " => %d ticks; offset = %d ticks, prescaler = %d => %d timer ticks = 0x%x",
          $ticks_s, $cnvnPara1_s, $cnvnPara2_s, $intValue_s, $intValue_s);
      }
      elsif ($cnvn_s eq 'cnvn_tolr2ns')
      {
        # Add conversion parameter and tolerance in [ns]
        $paraConf_ph->{CNVNINFO} .= sprintf("; prescaler = %d => %d ns", $cnvnPara2_s, $intValue_s);
      }
      elsif ($cnvn_s eq 'cnvn_mA2DAC')
      {
        # Add conversion parameters and DAC value in dec and hex
        $paraConf_ph->{CNVNINFO} .= sprintf("; shunt = %d mOhm, gain = %.2f => DAC = %d = 0x%02x",
          $cnvnPara1_s * 1000, $cnvnPara2_s, $intValue_s, $intValue_s);
      }
      elsif ($cnvn_s eq 'cnvn_tolr2mA')
      {
        # Add conversion parameters and tolerance in [mA]
        $paraConf_ph->{CNVNINFO} .= sprintf("; shunt = %d mOhm, gain = %.2f => %d mA",
          $cnvnPara1_s * 1000, $cnvnPara2_s, $intValue_s);
      }
      else
      {
        # Add internal value
        $paraConf_ph->{CNVNINFO} .= ' => '.$intValue_s;
      }

      # Give information about possible rounding problems
      if ((defined $unit_s) && ($setValue_s != $actPhyVal_s))
      {
        $paraConf_ph->{CNVNINFO} .= ' (= '.$actPhyVal_s.' '.$unit_s.')';
      }

      # Mention conversion method
      $paraConf_ph->{CNVNINFO} .= ' ('.$cnvn_s.')';

      # Add unit to physical value
      $actPhyVal_s .= $unit_s if (defined $unit_s);

      # Save results
      $paraConf_ph->{PHYSVAL} = $actPhyVal_s;
      $paraConf_ph->{INTVAL} = $intValue_s;
    }
  } # Next signal
}

########################################################################################################################
#
# AllocateParameters
#
# This routine allocates the parameters to the targets (DRAM, C-variables, C-macros and microcode macros) and generates
# functional variants for parameters with configurable target (CATEGORY).
# The result is stored in $cfg_ph->{PARA_OUT_*} and $cfg_ph->{CFG_FNCVRNT}.
#
########################################################################################################################
sub AllocateParameters
{
  my $cfg_ph = $_[0];

  # Allocator output
  $cfg_ph->{PARA_OUT_DRAM}    = [];  # DRAM
  $cfg_ph->{PARA_OUT_CMACRO}  = [];  # C-macros
  $cfg_ph->{PARA_OUT_CVAR}    = [];  # C-variables
  $cfg_ph->{PARA_OUT_UCMACRO} = [];  # Microcode macros

  ###################################################################################
  # Allocator:
  # - Copy the converted value and the microcode name to a new hash PARA_OUT_X.
  # - Check the value against the range of the target.
  # - Set functional variants to select whether CONST or VAR is used for a parameter.
  ###################################################################################

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Loop over all parameters
    foreach my $paraName_s (@{$cfg_ph->{LIST_PARA}})
    {
      ##########################
      # Get parameter properties
      ##########################

      # Get reference to parameter definition hash and parameter configuration hash
      my $paraDef_ph = $cfg_ph->{DEF_PARA}{$paraName_s};
      my $paraConf_ph = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s];

      # We only allocate parameters with a value
      my $intValue_s = $paraConf_ph->{INTVAL};
      next if (!defined $intValue_s);

      # Get configured target
      my $target_s = $paraConf_ph->{TARGET};
      # Get defined target if not configured
      $target_s = $paraDef_ph->{TARGET} if (!defined $target_s);

      # At this point all targets should be defined!
      $cfg_ph->{EXIT}("# ERROR in AllocateParameters()\n".
        "# Target is missing for parameter $paraName_s.\n",
        $cfg_ph->{AAA_CFGSET_SUFFIX})
        if (not defined $target_s);

      # Get name of parameter in microcode
      my $ucName_s = $paraDef_ph->{UCNAME};
      if (defined $ucName_s)
      {
        # Prepend data set name if parameter is member of a data set
        $ucName_s = $paraConf_ph->{DSET}.'_'.$ucName_s if (defined $paraConf_ph->{DSET});
      }
      else
      {
        # Use configuration name if UCNAME is not defined
        $ucName_s = $paraName_s;
      }

      ##########
      # Allocate
      ##########

      # DRAM
      if ($target_s eq 'ta_dram')
      {
        # Check 16-bit range
        $cfg_ph->{EXIT}("# ERROR in AllocateParameters()\n".
          "# The internal representation of DRAM parameter $paraName_s ($intValue_s) exceeds 16 bit range\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX})
          if (($intValue_s < 0) || ($intValue_s > 0xFFFF));

        # Store microcode name
        $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{UCNAME} = $ucName_s;
      }
      # C-variable
      if ($target_s eq 'ta_cvar')
      {
        # Check sint32 range
        $cfg_ph->{EXIT}("# ERROR in AllocateParameters()\n".
          "# The internal representation of parameter $paraName_s ($intValue_s) exceeds sint32 range\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX})
          if (($intValue_s < -(0x8000_0000)) || ($intValue_s > 0x7FFF_FFFF));

        # Store parameter name
        $cfg_ph->{PARA_OUT_CVAR}[$idxSig_s]{$paraName_s} = $paraName_s;
      }
      # Microcode macro
      if (($target_s eq 'ta_macro') || ($target_s eq 'ta_ucmacro'))
      {
        if (defined ($paraDef_ph->{UCTYPE}))
        {
          # Check 8-bit range if type is uc_8bit
          $cfg_ph->{EXIT}("# ERROR in AllocateParameters()\n".
            "# The internal representation of parameter $paraName_s ($intValue_s) exceeds 8 bit range\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX})
            if (($paraDef_ph->{UCTYPE} eq 'uc_8bit') && (($intValue_s < 0) || ($intValue_s > 0xFF)));

          # Check 16-bit range if type is uc_16bit
          $cfg_ph->{EXIT}("# ERROR in AllocateParameters()\n".
            "# The internal representation of parameter $paraName_s ($intValue_s) exceeds 16 bit range\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX})
            if (($paraDef_ph->{UCTYPE} eq 'uc_16bit') && (($intValue_s < 0) || ($intValue_s > 0xFFFF)));
        }

        # Store microcode name
        $cfg_ph->{PARA_OUT_UCMACRO}[$idxSig_s]{$paraName_s} = $ucName_s;
      }
      # C-macro
      if (($target_s eq 'ta_macro') || ($target_s eq 'ta_cmacro'))
      {
        # Check sint32 range
        $cfg_ph->{EXIT}("# ERROR in AllocateParameters()\n".
          "# The internal representation of parameter $paraName_s ($intValue_s) exceeds sint32 range\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX})
          if (($intValue_s < -(0x8000_0000)) || ($intValue_s > 0x7FFF_FFFF));

        # Store parameter name
        $cfg_ph->{PARA_OUT_CMACRO}[$idxSig_s]{$paraName_s} = $paraName_s;
      }

      ##############################
      # Generate functional variants
      ##############################

      # Functional variants are needed for parameters which can be CONSTANT or VARIABLE (ct_varconst)
      my $confType_s = $cfg_ph->{DEF_PARA}{$paraName_s}{CONFTYPE};
      if ((defined $confType_s) && ($confType_s eq 'ct_varconst'))
      {
        # Check configured target
        if ($target_s eq 'ta_dram')
        {
          # Disable variant for constant parameter
          $cfg_ph->{CFG_FNCVRNT}[$idxSig_s]{uc($cfg_ph->{CPT_SH}).'_FNCVAR_'.uc($paraName_s).'_CONST'} = 'DISABLE';
        }
        elsif (($target_s eq 'ta_ucmacro') || ($target_s eq 'ta_macro'))
        {
          # Enable variant for constant parameter
          $cfg_ph->{CFG_FNCVRNT}[$idxSig_s]{uc($cfg_ph->{CPT_SH}).'_FNCVAR_'.uc($paraName_s).'_CONST'} = 'ENABLE';
        }
      }
    } # Next parameter
  } # Next signal
}

########################################################################################################################
#
# PlaceDramParameters
#
# This routine places the DRAM parameters according the DRAM layout. It
# - generates the relative DRAM addresses for all DRAM parameters
# - merges the properties of split DRAM cells
# - generates the DRAM layout array $cfg_ph->{CFG_DRAM_LAYOUT}.
#
########################################################################################################################
sub PlaceDramParameters
{
  my $cfg_ph = $_[0];

  # Index of signal in DRAM initialization buffer (offset relative to DRAM address of component)
  my $idxSigDram_s = 0;

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # DRAM index of parameter (offset relative to DRAM address of signal)
    my $idxParaDram_s = 0;

    # Store the start address of signal in DRAM init buffer
    $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DRAMBUFIDX} = $idxSigDram_s;

    # Generate DRAM layout array
    $cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s] = [];

     # First allocate objects defined in DEF_DRAM_LAYOUT
    foreach my $dramElm_s (@{$cfg_ph->{DEF_DRAM_LAYOUT}})
    {
      my $grpName_s    = undef; # Name of DRAM group
      my $dramGrp_pa   = undef; # Definition of DRAM group
      my $idxParaGrp_s = 0;     # Index of parameter within DRAM group
      my $dsetPrefix_s = '';    # Prefix for variables in a data set

      # Check if DRAM element is a data set
      if (defined $cfg_ph->{DEF_DSET}{$dramElm_s})
      {
        # This is a data set => Get name and definition of related DRAM group
        $grpName_s = $cfg_ph->{DEF_DSET}{$dramElm_s}{GRP};
        $dramGrp_pa = $cfg_ph->{DEF_GROUP}{$grpName_s};

        # Store DRAM address of data set
        $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$dramElm_s}{DRAMIDX} = $idxParaDram_s;

        # Generate prefix for data set parameters
        $dsetPrefix_s = $dramElm_s.'_';
      }
      else
      {
        # Single parameter => Create a DRAM group with one element
        $dramGrp_pa = [{DRAMNAME => $dramElm_s}];
      }

      # Loop through all elements of the DRAM group
      foreach my $grpElm_ph (@{$dramGrp_pa})
      {
        # Collect the parameter names of the group element
        # (one element can contain two different parameters in high-byte and low-byte)
        my @paras_a = ();
        push @paras_a, $grpElm_ph->{PARAHI} if (exists $grpElm_ph->{PARAHI});
        push @paras_a, $grpElm_ph->{PARALO} if (exists $grpElm_ph->{PARALO});
        push @paras_a, $grpElm_ph->{DRAMNAME} if (@paras_a == 0);

        # Reference to hash containing properties of split DRAM cells
        my $dramSplit_ph;

        # Loop through the parameters of the DRAM cell
        foreach my $paraName_s (@paras_a)
        {
          # Prepend data set name
          my $dsetParaName_s = $dsetPrefix_s.$paraName_s;
          # Get destination of allocator output
          my $dramOut_ph = $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$dsetParaName_s};

          # Check if parameter was allocated to DRAM
          $cfg_ph->{EXIT}("# ERROR in PlaceDramParameters()\n".
            "# DRAM parameter $dsetParaName_s is not allocated to DRAM\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX})
            if (!defined $dramOut_ph);

          # Check if this is a split DRAM cell
          if ((defined $grpElm_ph->{PARAHI}) || (defined $grpElm_ph->{PARALO}))
          {
            ########################
            # Handle split DRAM cell
            ########################

            # Get properties to be copied into the split DRAM hash
            my $intValue_s = $cfg_ph->{CFG_PARA}{$dsetParaName_s}[$idxSig_s]{INTVAL};
            my $cnvnInfo_s = $cfg_ph->{CFG_PARA}{$dsetParaName_s}[$idxSig_s]{CNVNINFO};
            my $physVal_s  = $cfg_ph->{CFG_PARA}{$dsetParaName_s}[$idxSig_s]{PHYSVAL};
            my $cnvn_s     = $cfg_ph->{DEF_PARA}{$dsetParaName_s}{CNVN};
            my $comment_s  = $cfg_ph->{DEF_PARA}{$dsetParaName_s}{COMMENT};
            my $delimiter_s = ' | ';

            # Check the range of a split DRAM cell (8-bit)
            $cfg_ph->{EXIT}("# ERROR in PlaceDramParameters()\n".
              "# The internal representation of DRAM parameter $dsetParaName_s ($intValue_s) exceeds 8 bit range\n",
              $cfg_ph->{AAA_CFGSET_SUFFIX})
              if (($intValue_s < 0) || ($intValue_s > 0xFF));

            # Check if the comment contains the delimiter '|'
            $cfg_ph->{EXIT}("# ERROR in PlaceDramParameters()\n".
              "# DRAM parameter $dsetParaName_s:\n".
              "# The comment of a parameter in a split DRAM cell must not contain the delimiter '|'\n",
              $cfg_ph->{AAA_CFGSET_SUFFIX})
              if ($comment_s =~ /\|/);

            # Handle high- and low byte of DRAM cell
            if ($paraName_s eq $grpElm_ph->{PARAHI})
            {
              $comment_s = 'High byte: '.$comment_s;
              $dramOut_ph->{BYTE} = 'high';
              # Shift value to high byte
              $intValue_s <<= 8;
            }
            else
            {
              $comment_s = 'Low byte: '.$comment_s;
              $dramOut_ph->{BYTE} = 'low';
            }

            # Check if this is the first parameter in the split DRAM cell
            if (!defined $dramSplit_ph)
            {
              # Initialize split DRAM hash
              $dramSplit_ph = {};

              # No delimiter for first parameter
              $delimiter_s = '';

              # Use name of first parameter in DRAM layout array (used for referencing properties of DRAM cell)
              $cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s][$idxParaDram_s] = $dsetParaName_s;
            }

            # Merge properties in split DRAM hash
            $dramSplit_ph->{INTVAL}   |= $intValue_s;
            $dramSplit_ph->{CNVN}     .= $delimiter_s.$cnvn_s;
            $dramSplit_ph->{COMMENT}  .= $delimiter_s.$comment_s;
            $dramSplit_ph->{CNVNINFO} .= $delimiter_s.$cnvnInfo_s;
            $dramSplit_ph->{PHYSVAL}  .= $delimiter_s.$physVal_s;
            # Avoid white spaces in conversion method
            $dramSplit_ph->{CNVN} =~ s/ //g;

            # Store reference to properties of split DRAM cell
            $cfg_ph->{DRAM_SPLIT}[$idxSig_s]{$dsetParaName_s} = $dramSplit_ph;

            # Take microcode name of DRAM cell from group definition and prepend data set name
            $dramOut_ph->{UCNAME} = $dsetPrefix_s.$grpElm_ph->{DRAMNAME};
          }
          else
          {
            # Store parameter name in DRAM layout array
            $cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s][$idxParaDram_s] = $dsetParaName_s;
          }

          # Store DRAM index of parameter
          $dramOut_ph->{DRAMIDX} = $idxParaDram_s;

          # Store properties of data set if we allocate within a DRAM group
          if (defined $grpName_s)
          {
            $dramOut_ph->{GRPIDX}   = $idxParaGrp_s;
            $dramOut_ph->{GRPNAME}  = $grpName_s;
            $dramOut_ph->{DSETNAME} = $dramElm_s;
          }
        } # Next parameter of the split DRAM cell

        # Increase indices
        $idxParaDram_s++;
        $idxParaGrp_s++;

      } # Next element of the group
    } # Next DRAM element in DEF_DRAM_LAYOUT

    ###########################################################
    # Process DRAM parameters not considered in DEF_DRAM_LAYOUT
    ###########################################################
    foreach my $dramParaName_s (sort keys %{$cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]})
    {
      # If this parameter does not have an index already -> assign index
      if (!defined $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$dramParaName_s}{DRAMIDX})
      {
        # Store parameter name in DRAM layout array
        $cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s][$idxParaDram_s] = $dramParaName_s;
          # Store DRAM index of parameter
        $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$dramParaName_s}{DRAMIDX} = $idxParaDram_s++;
      }
    }

    # Store DRAM size for this signal
    $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DRAMSIZE} = $idxParaDram_s;

    # Increment index of start address of signal DRAM in DRAM init buffer by DRAMSIZE
    $idxSigDram_s += $idxParaDram_s;

  } # Next signal
}

########################################################################################################################
#
# AssignInterfaces
# This routine determines the interfaces of the parameters according to their location and interface definition and puts
# the result into $cfg_ph->{PARA_OUT_INTF}.
#
########################################################################################################################
sub AssignInterfaces
{
  my $cfg_ph = $_[0];

  # Generate hash for parameter interface generation
  my $paraOutIntf_ph = $cfg_ph->{PARA_OUT_INTF} = {};

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Loop over all parameters and data sets
    foreach my $name_s (@{$cfg_ph->{LIST_PARA}}, @{$cfg_ph->{LIST_DSET}})
    {
      # Get reference to definition hash
      my $def_ph = $cfg_ph->{DEF_PARA}{$name_s};
      $def_ph //= $cfg_ph->{DEF_DSET}{$name_s};

      # Get definition of interface
      my $interface_s = $def_ph->{INTERFACE};

      # Only assign an interface if needed
      if ((defined $interface_s) && ($interface_s ne 'if_none'))
      {
        # Check if defined interface is supported
        $cfg_ph->{EXIT}("# ERROR in AssignInterfaces()\n".
          "# Interface type \"$interface_s\" is not supported\n",
          $cfg_ph->{AAA_CFGSET_SUFFIX})
          if (($interface_s ne 'if_var') && ($interface_s ne 'if_config') &&  ($interface_s ne 'if_dset'));

        # Default: No interface
        $paraOutIntf_ph->{$name_s}[$idxSig_s] = 'NO_INTF';
      }
    }

    ############################################################
    # Generate parameter lists and association to parameter type
    ############################################################

    # DRAM parameters
    foreach my $name_s (sort keys %{$cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]})
    {
      if (defined($cfg_ph->{DEF_PARA}{$name_s}))
      {
        # DRAM parameter, VAR interface
        my $interface_s = $cfg_ph->{DEF_PARA}{$name_s}{INTERFACE};
        if ((defined $interface_s) && ($interface_s eq 'if_var'))
        {
          $paraOutIntf_ph->{$name_s}[$idxSig_s] = 'DRAM_INTF_VAR';
        }

        # DRAM parameter in DSET, DSET interface
        my $dsetName_s = $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$name_s}{DSETNAME};
        if ((defined $dsetName_s) && ($cfg_ph->{DEF_DSET}{$dsetName_s}{INTERFACE} eq 'if_dset'))
        {
          $name_s =~ /($dsetName_s)_(.*)/;
          $paraOutIntf_ph->{$2}[$idxSig_s] = 'OTHER';
        }
      }
      # Data set, DSET interface
      if (defined($cfg_ph->{DEF_DSET}{$name_s}))
      {
        if ($cfg_ph->{DEF_DSET}{$name_s}{INTERFACE} eq 'if_dset')
        {
          # DRAM data set, DSET interface
          $paraOutIntf_ph->{$name_s}[$idxSig_s] = 'DRAMGRP_INTF_DSET';
        }
      }
    }

    # C-variables
    foreach my $paraName_s (sort keys %{$cfg_ph->{PARA_OUT_CVAR}[$idxSig_s]})
    {
      # CVAR parameter, VAR interface
      my $interface_s = $cfg_ph->{DEF_PARA}{$paraName_s}{INTERFACE};
      if ( defined $interface_s && $interface_s eq 'if_var' )
      {
        $paraOutIntf_ph->{$paraName_s}[$idxSig_s] = 'CVAR_INTF_VAR';
      }
    }

    # C-macros
    foreach my $paraName_s (sort keys %{$cfg_ph->{PARA_OUT_CMACRO}[$idxSig_s]})
    {
      # CONST parameter, CONFIG interface
      my $interface_s = $cfg_ph->{DEF_PARA}{$paraName_s}{INTERFACE};
      if ((defined $interface_s) && ($interface_s eq 'if_config'))
      {
        $paraOutIntf_ph->{$paraName_s}[$idxSig_s] = 'CONST_INTF_CONFIG';
      }
      # CONST parameter, VAR interface
      if ((defined $interface_s) && ($interface_s eq 'if_var'))
      {
        $paraOutIntf_ph->{$paraName_s}[$idxSig_s] = 'CONST_INTF_VAR';
      }
    }
  } # Next signal
}


########################################################################################################################
#
# GenerateUCodeMacros
#
# This routine generates microcode macros, which are the same for all signals, and puts them into $out_ph->{UCODE_GEN}.
#
########################################################################################################################
sub GenerateUCodeMacros
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  my %usedChannels_h;

  # Short name of component in upper case
  my $cptUc_s = uc($cfg_ph->{CPT_SH});

  # Prefix for macro definition
  my $prfx_s = '#define '.$cfg_ph->{CPT_SH}.'_';

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Check if macros have already been generated for this channel
    if (!defined $usedChannels_h{$cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DEVCH}})
    {
      $usedChannels_h{$cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DEVCH}} = $idxSig_s;

      # Macros for accessing DAC / VSENSE
      $out_ph->{UCODE_GEN}{$cptUc_s.'_UCODE_DAC'}[$idxSig_s] =
        "* Only accsess to own DAC / VSENSE block supported\n".
        $prfx_s."DAC                  sssc;\n".
        $prfx_s."DACReg               dac_sssc;\n".
        $prfx_s."CurFbkHi             ocur;\n".
        $prfx_s."CurFbkLo             _ocur;\n";

      # Macros for accessing status register bits
      $out_ph->{UCODE_GEN}{$cptUc_s.'_UCODE_SRB'}[$idxSig_s] =
        $prfx_s."srb_HsOn_OK          b0;\n".
        $prfx_s."srb_HsOff_OK         b1;\n".
        $prfx_s."srb_LsOff_OK         b2;\n".
        $prfx_s."srb_IdleDiag_OK      b3;\n".
        "\n".
        $prfx_s."srb_IdleDiag_SCG     b4;\n".
        $prfx_s."srb_IdleDiag_SCB     b5;\n".
        $prfx_s."srb_IdleDiag_OL      b6;\n".
        $prfx_s."srb_LsOffDiag_SCGLS  b7;\n".
        "\n".
        $prfx_s."srb_AutoDiag_SCGHS   b8;\n".
        $prfx_s."srb_AutoDiag_SCBLS   b9;\n".
        $prfx_s."srb_AutoDiag_SCBHS   b10;\n".
        $prfx_s."srb_AutoDiag_OL      b11;\n".
        $prfx_s."srb_AutoDiag_SCHSLS  b12;\n".
        "\n".
        $prfx_s."srb_HsOnTo           b13;\n".
        $prfx_s."srb_HsOffTo          b14;\n".
        "\n".
        $prfx_s."srb_MeasmtDone       b15;\n";

      # Macros for accessing control register bits
      $out_ph->{UCODE_GEN}{$cptUc_s.'_UCODE_CRB'}[$idxSig_s] =
        $prfx_s."crb_HsOn             b8;\n".
        $prfx_s."crb_LimpHome         b9;\n".
        $prfx_s."crb_MeasmtInvld      b10;\n".
        $prfx_s."crb_PlpFastDecay     b11;\n";
    }
    else
    {
      my $comment_s = "* Defined by the other signal on the same channel!\n";
      $out_ph->{UCODE_GEN}{$cptUc_s.'_UCODE_DAC'}[$idxSig_s] = $comment_s;
      $out_ph->{UCODE_GEN}{$cptUc_s.'_UCODE_SRB'}[$idxSig_s] = $comment_s;
      $out_ph->{UCODE_GEN}{$cptUc_s.'_UCODE_CRB'}[$idxSig_s] = $comment_s;
    }
  } # Next signal
}

########################################################################################################################
#
# GenerateUCodeHWConfig
#
# This routine generates microcode macros, which are based on the hardware configuration, and puts them into
# $out_ph->{UCODE_GEN}.
#
########################################################################################################################
sub GenerateUCodeHWConfig
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Prefix for macro definition
    my $prfx_s = '#define '.uc($cfg_ph->{CPT_SH}).'_CONST_'.$idxSig_s.'_';

    # Get properties from HW configuration
    my $sig_ph    = $cfg_ph->{CFG_SIGNAL}[$idxSig_s];
    my $sigName_s = $sig_ph->{SIGNAME};
    my $hs_s      = $sig_ph->{HS};
    my $ls_s      = $sig_ph->{LS};

    # VBatt / VBoost selection via microcode command selfbk
    my $vdsRefHsOut_s =
    {
      VBoost   => 'boost',
      VBatt    => 'bat',
      Drain_HS => 'bat'
    }->{$cfg_ph->{CFG_PARA}{VDSREFHS}[$idxSig_s]{SETVAL}};

    my $ucode_s = "\n";
    $ucode_s .= "* I/O output config for signal $sigName_s\n";
    $ucode_s .= "* Predrivers\n";
    $ucode_s .= $prfx_s.'OUT_HS     hs'.$hs_s.";\n";
    $ucode_s .= $prfx_s.'OUT_LS     ls'.$ls_s.";\n";
    $ucode_s .= "* Bias current sources\n";
    $ucode_s .= $prfx_s.'BIAS_HS    hs'.$hs_s.";\n";
    $ucode_s .= $prfx_s.'BIAS_LS    ls'.$ls_s.";\n";
    $ucode_s .= "* Vds and Vsrc feedbacks of high side and low side\n";
    $ucode_s .= $prfx_s.'THVDS_HS   hs'.$hs_s."v;\n";
    $ucode_s .= $prfx_s.'THVSRC_HS  hs'.$hs_s."s;\n";
    $ucode_s .= $prfx_s.'THVDS_LS   ls'.$ls_s."v;\n";
    $ucode_s .= "* Vds high side reference voltage input\n";
    $ucode_s .= $prfx_s.'REFVDS_HS  '.$vdsRefHsOut_s.";\n";
    $ucode_s .= "\n";
    $out_ph->{UCODE_GEN}{uc($cfg_ph->{CPT_SH}).'_UCODE_HWCFG'}[$idxSig_s] = $ucode_s;

  } # Next signal
}

########################################################################################################################
#
# GenerateUCodeParameters
#
# This routine generates microcode macros for constant parameter values and puts them into $out_ph->{UCODE_GEN}.
#
########################################################################################################################
sub GenerateUCodeParameters
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Prefix for macro definition
    my $prfx_s = '#define '.uc($cfg_ph->{CPT_SH}).'_CONST_'.$idxSig_s.'_';

    # Get properties from HW configuration
    my $sig_ph     = $cfg_ph->{CFG_SIGNAL}[$idxSig_s];
    my $devchseq_s = $sig_ph->{DEVCHSEQ};
    my $sigName_s  = $sig_ph->{SIGNAME};

    my $config_s .= "\n* Generated Constants for $sigName_s on $devchseq_s\n";

    # Loop through all constant parameters for microcode
    foreach my $para_s (sort keys %{$cfg_ph->{PARA_OUT_UCMACRO}[$idxSig_s]})
    {
        # Get properties of microcode parameter
        my $ucName_s   = $cfg_ph->{PARA_OUT_UCMACRO}[$idxSig_s]{$para_s};
        my $type_s     = $cfg_ph->{DEF_PARA}{$para_s}{UCTYPE};
        my $desc_s     = $cfg_ph->{DEF_PARA}{$para_s}{COMMENT};
        my $intValue_s = $cfg_ph->{CFG_PARA}{$para_s}[$idxSig_s]{INTVAL};
        my $cnvnInfo_s = $cfg_ph->{CFG_PARA}{$para_s}[$idxSig_s]{CNVNINFO};
        my $macroValue_s;

        # Set default values for type and description if not defined
        $type_s //= 'undefined';
        $desc_s //= '';

        # Generate value of macro dependent on its type
        if ($type_s eq 'uc_8bit')
        {
          $macroValue_s = sprintf("%02xh", $intValue_s);
        }
        elsif ($type_s eq 'uc_16bit')
        {
          $macroValue_s = sprintf("%04xh", $intValue_s);
        }
        elsif ($type_s eq 'uc_gain')
        {
          $macroValue_s = sprintf("gain%s", $intValue_s);
        }
        else
        {
          $macroValue_s = $intValue_s;
        }

        # Generate macro
        $config_s .= sprintf("%s%-30s %10s; * %s\n",
          $prfx_s, uc($ucName_s), $macroValue_s, $desc_s.' [Conversion] '.$cnvnInfo_s);

        # Generate *_HI and *_LO macros for 16-bit values
        if ($type_s eq 'uc_16bit')
        {
          my $codestringHi_s = sprintf("%02xh", $intValue_s >> 8);
          my $codestringLo_s = sprintf("%02xh", $intValue_s & 0xFF);
          $config_s .= sprintf("%s%-30s %10s;\n", $prfx_s, uc($ucName_s).'_HI', $codestringHi_s);
          $config_s .= sprintf("%s%-30s %10s;\n", $prfx_s, uc($ucName_s).'_LO', $codestringLo_s);
        }
    }
    $config_s .= "\n";
    $out_ph->{UCODE_GEN}{uc($cfg_ph->{CPT_SH}).'_UCODE_CONSTANTS'}[$idxSig_s] = $config_s;

  } # Next signal
}


########################################################################################################################
#
# GenerateCSignalArray
#
# This routine generates C-code for the main signal information array and puts it
# into $out_ph->{C_ARRAYS}{SIGNAL_INFO_ARY}.
#
########################################################################################################################
sub GenerateCSignalArray
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  # Config set suffix used by FscSrv
  my $srvSuffix_s = $cfg_ph->{AAA_CFGSET_SUFFIX};
  $srvSuffix_s    =~ s/_ConfigSet//i;

  # Prefix for SPI methods
  my $spiPrfx_s = $cfg_ph->{CFG_SRV_SPIMETH_PFX};
  # SPI methods' definition
  my $spiMeth_ph = $cfg_ph->{SPI_METHODS};

  # Output hash for signal info array
  my $sigInfoArray_ph = $out_ph->{C_ARRAYS}{SIGNAL_INFO_ARY} = {};
  # Array declaration and macro for number of elements
  $sigInfoArray_ph->{DECLAR} = sprintf($cfg_ph->{ARYDEF}{SIGNAL_INFO}, $cfg_ph->{AAA_CFGSET_SUFFIX});
  $sigInfoArray_ph->{SIZEMACRO} = $cfg_ph->{CPT_UC}.'_NUM_SIGNALS'.uc($cfg_ph->{AAA_CFGSET_SUFFIX});

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Get information stored in signal info array

    # HW configuration and properties
    my $sig_ph        = $cfg_ph->{CFG_SIGNAL}[$idxSig_s];
    my $sigName_s     = $sig_ph->{SIGNAME};
    my $devch_s       = $sig_ph->{DEVCH};
    my $ch_s          = $sig_ph->{CH};
    my $seq_s         = $sig_ph->{SEQ};
    my $xDramSize_s   = $sig_ph->{DRAMSIZE};
    my $xDramBufIdx_s = $sig_ph->{DRAMBUFIDX};

    # Indices of SPI methods
    my $idxSpiMethSetPara_s  = sprintf($spiPrfx_s.$spiMeth_ph->{M_SETSIGNALPARA}{M_ID}, $idxSig_s);
    my $idxSpiMethGetPara_s  = sprintf($spiPrfx_s.$spiMeth_ph->{M_GETSIGNALPARA}{M_ID}, $idxSig_s);
    my $idxSpiMethGetStReg_s = sprintf($spiPrfx_s.$spiMeth_ph->{M_GETSTATUSREG} {M_ID}, $idxSig_s);
    my $idxSpiMethSetDSet_s  = sprintf($spiPrfx_s.$spiMeth_ph->{M_SETSIGNALDSET}{M_ID}, $idxSig_s);
    my $idxSpiMethGetDSet_s  = sprintf($spiPrfx_s.$spiMeth_ph->{M_GETSIGNALDSET}{M_ID}, $idxSig_s);
    my $idxSpiMethInit_s     = sprintf($spiPrfx_s.$spiMeth_ph->{M_DRAMINIT}     {M_ID}, $idxSig_s);
    my $idxSpiMethGetMeasmt_s = sprintf($spiPrfx_s.$spiMeth_ph->{M_GETSIGNALMEASMT}{M_ID}, $idxSig_s);

    # SPI callback functions
    my $adrCbkSpiMethSetPara_s  = sprintf("&%sSig%d", $spiMeth_ph->{M_SETSIGNALPARA}{M_CBK}, $idxSig_s);
    my $adrCbkSpiMethGetPara_s  = sprintf("&%sSig%d", $spiMeth_ph->{M_GETSIGNALPARA}{M_CBK}, $idxSig_s);
    my $adrCbkSpiMethGetStReg_s = sprintf("&%sSig%d", $spiMeth_ph->{M_GETSTATUSREG} {M_CBK}, $idxSig_s);
    my $adrCbkSpiMethSetDSet_s  = sprintf("&%sSig%d", $spiMeth_ph->{M_SETSIGNALDSET}{M_CBK}, $idxSig_s);
    my $adrCbkSpiMethGetDSet_s  = sprintf("&%sSig%d", $spiMeth_ph->{M_GETSIGNALDSET}{M_CBK}, $idxSig_s);
    my $adrCbkSpiMethGetMeasmt_s = sprintf("&%sSig%d", $spiMeth_ph->{M_GETSIGNALMEASMT}{M_CBK}, $idxSig_s);

    # SPI addresses
    my $xAdrStatusReg_s = sprintf($cfg_ph->{CFG_SRV_REGISTER_PFX}."STATUS_REG_SEQ%d_CH%d", $seq_s, $ch_s);
    my $xAddrDramBase_s = sprintf($cfg_ph->{CFG_SRV_DRAMBASE_FRM}, $sigName_s, $devch_s, $srvSuffix_s);
    my $xAdrMeasmt_s = sprintf($cfg_ph->{CFG_SRV_PFX}."DRAMWORD_ADDR_%s_MEASMT_%s%s", $sigName_s, $devch_s, $srvSuffix_s);

    # Pointer to DRAM-init-array
    $cfg_ph->{ARYDEF}{DRAM_INIT_CONTENT} =~ /.* (.*)/;
    my $xDramInitAry_s = sprintf($1, $idxSig_s, $cfg_ph->{AAA_CFGSET_SUFFIX});

    # The array of indirect indices is referenced via macro
    # (with that two signals can use the same array later, if their arrays have the same content)
    # Generate macro name with suffix for signal index and config set
    my $xIdxIndirAry_s = $cfg_ph->{CPT_UC}.'_IDX_INDIR_ARY'.$idxSig_s.uc($cfg_ph->{AAA_CFGSET_SUFFIX});
    # Pointer to indirect-indices-array via macro
    $cfg_ph->{ARYDEF}{IDX_INDIR} =~ /.* (.*)/;
    $out_ph->{C_MACROS}{CFGSET_MACROS}{$xIdxIndirAry_s} = sprintf($1, $idxSig_s, $cfg_ph->{AAA_CFGSET_SUFFIX});

    # Generate assignment string
    my $fmt_s = "        %-60s // %s\n";
    push @{$sigInfoArray_ph->{ASGN}},
      "    {\n".
      sprintf($fmt_s, $adrCbkSpiMethSetDSet_s  .',', 'adrCbkSpiMethSetDSet_pfct').
      sprintf($fmt_s, $adrCbkSpiMethGetDSet_s  .',', 'adrCbkSpiMethGetDSet_pfct').
      sprintf($fmt_s, $adrCbkSpiMethSetPara_s  .',', 'adrCbkSpiMethSetPara_pfct').
      sprintf($fmt_s, $adrCbkSpiMethGetPara_s  .',', 'adrCbkSpiMethGetPara_pfct').
      sprintf($fmt_s, $adrCbkSpiMethGetMeasmt_s.',', 'adrCbkSpiMethGetMeasmt_pfct').
      sprintf($fmt_s, $adrCbkSpiMethGetStReg_s .',', 'adrCbkSpiMethGetStReg_pfct').
      sprintf($fmt_s, $idxSpiMethSetDSet_s     .',', 'idxSpiMethSetDSet_en').
      sprintf($fmt_s, $idxSpiMethGetDSet_s     .',', 'idxSpiMethGetDSet_en').
      sprintf($fmt_s, $idxSpiMethSetPara_s     .',', 'idxSpiMethSetPara_en').
      sprintf($fmt_s, $idxSpiMethGetPara_s     .',', 'idxSpiMethGetPara_en').
      sprintf($fmt_s, $idxSpiMethGetMeasmt_s   .',', 'idxSpiMethGetMeasmt_en').
      sprintf($fmt_s, $idxSpiMethGetStReg_s    .',', 'idxSpiMethGetStReg_en').
      sprintf($fmt_s, $idxSpiMethInit_s        .',', 'idxSpiMethInit_en').
      sprintf($fmt_s, $xDramInitAry_s          .',', 'xDramInitContent_pcau16').
      sprintf($fmt_s, $xIdxIndirAry_s          .',', 'xIdxIndir_pcau8').
      sprintf($fmt_s, $xAddrDramBase_s         .',', 'xDRamBaseAddr_u16').
      sprintf($fmt_s, $xDramSize_s             .',', 'xDramSize_u16').
      sprintf($fmt_s, $xAdrMeasmt_s            .',', 'xAdrMeasmt_u16').
      sprintf($fmt_s, $xAdrStatusReg_s         .',', 'xAdrStatusReg_u16').
      sprintf($fmt_s, $xDramBufIdx_s               , 'idxDRamInitBufStart_u16').
      '    },';

    # Mention signal alias in comment for array element
    push @{$sigInfoArray_ph->{COMMENT}}, "    // ".$cfg_ph->{CFG_SIGNAL}[$idxSig_s]{ALIAS};
  } # Next signal

  # Output hash for main PBS array
  my $pbsMainArray_ph = $cfg_ph->{GLOBAL}{PBS_MAIN_ARY} //= {};

  # Get name of signal info array and signal alias index array
  $sigInfoArray_ph->{DECLAR} =~ /^\s*(static)?\s*(.+?)\s+(\S+)\s*$/;
  my $nameSigInfoArray_s = $3;

  sprintf($cfg_ph->{ARYDEF}{SIGNAL_ALIAS}, $cfg_ph->{AAA_CFGSET_SUFFIX}) =~ /^\s*(static)?\s*(.+?)\s+(\S+)\s*$/;
  my $nameSigAliasArray_s = $3;

  push @{$pbsMainArray_ph->{COMMENT}}, '    /* '.$cfg_ph->{AAA_CFGSET_SUFFIX}.' */';

  push @{$pbsMainArray_ph->{ASGN}},
    "    {\n".
    "        $nameSigInfoArray_s,\n".
    "        $nameSigAliasArray_s,\n".
    "        $cfg_ph->{NUM_SIGNALS}\n".
    "    },";

  # Array declaration and macro for number of elements
  $pbsMainArray_ph->{DECLAR} = $cfg_ph->{ARYDEF}{PBS_MAIN};
  $pbsMainArray_ph->{SIZEMACRO} = $cfg_ph->{CPT_UC}.'_NUM_CONFIGSET';
  # Output
  $out_ph->{C_ARRAYS}{PBS_MAIN_ARY} = $pbsMainArray_ph;
}

########################################################################################################################
#
# GenerateCInterfaces
#
# This routine generates C-macros, which implement the external C-interfaces, and puts then into
# $out_ph->{C_MACROS}{PARA_INTERFACE_MACROS} and $out_ph->{C_MACROS}{SIGNAL_INTERFACE_MACROS}.
#
########################################################################################################################
sub GenerateCInterfaces
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  # Get references to output hash for parameter- and signal-interface macros
  my $outPara_ph = $out_ph->{C_MACROS}{PARA_INTERFACE_MACROS} //= {};
  my $outSig_ph =  $out_ph->{C_MACROS}{SIGNAL_INTERFACE_MACROS} //= {};

  # Get component names
  my $compCc_s = CPT;
  my $compUc_s = $cfg_ph->{CPT_UC};

  # Build first macro interface level
  $outPara_ph->{$compCc_s.'_SetVar(signal_e, XVALUE_S32)'}    = $compUc_s.'_SETVAR_##signal_e(XVALUE_S32)';
  $outPara_ph->{$compCc_s.'_GetVar(signal_e, XDEST_PS32)'}    = $compUc_s.'_GETVAR_##signal_e(XDEST_PS32)';
  $outPara_ph->{$compCc_s.'_InitVar(signal_e, XVALUE_S32)'}   = $compUc_s.'_INITVAR_##signal_e(XVALUE_S32)';
  $outPara_ph->{$compCc_s.'_GetConfig(signal_e, XDEST_PS32)'} = $compUc_s.'_GETCONFIG_##signal_e(XDEST_PS32)';
  $outPara_ph->{$compCc_s.'_SetDSet(signal_e, XVALUE_S32)'}   = $compUc_s.'_SETDSET_##signal_e(XVALUE_S32)';
  $outPara_ph->{$compCc_s.'_GetDSet(signal_e, XDEST_PS32)'}   = $compUc_s.'_GETDSET_##signal_e(XDEST_PS32)';
  $outPara_ph->{$compCc_s.'_InitDSet(signal_e, XVALUE_S32)'}  = $compUc_s.'_INITDSET_##signal_e(XVALUE_S32)';
  $outSig_ph ->{$compCc_s.'_GetDiag(signal_e, XDEST_PU32)'}   = $compUc_s.'_GETDIAG_##signal_e(XDEST_PU32)';

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Signal alias
    my $sigAlias_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{ALIAS};
    my $sigAliasMacro_s = $compUc_s.'_'.$sigAlias_s;
    $out_ph->{C_MACROS}{SIGALIAS_MACROS}{$sigAliasMacro_s} = $idxSig_s;

    # Build parameter callback includes
    my $includes_ph = $out_ph->{C_INCLUDES}{INCLUDES} //= {};

    # Loop over all parameters and data sets
    foreach my $name_s (@{$cfg_ph->{LIST_PARA}}, @{$cfg_ph->{LIST_DSET}})
    {
      # Get reference to configuration hash
      my $confElm_pa = $cfg_ph->{CFG_PARA}{$name_s};
      $confElm_pa //= $cfg_ph->{CFG_DSET}{$name_s};

      # Get callback header file
      my $cbHeader_s = $confElm_pa->[$idxSig_s]{CBHEADER};

      # Add header file to the include hash if defined ($name_s is only needed for debugging)
      push @{$includes_ph->{$cbHeader_s}}, $name_s if (defined $cbHeader_s);
    }

    # Build parameter and data set function calls
    foreach my $fType_s ('Set','Get','Init')
    {
      # Loop over all parameters and data sets
      foreach my $name_s (@{$cfg_ph->{LIST_PARA}}, @{$cfg_ph->{LIST_DSET}})
      {
        # Get reference to definition hash
        my $def_ph = $cfg_ph->{DEF_PARA}{$name_s};
        $def_ph //= $cfg_ph->{DEF_DSET}{$name_s};

        # Get interface definition
        my $interface_s = $def_ph->{INTERFACE};

        # Only generate an interface if requested
        next if ((!defined $interface_s) || ($interface_s eq 'if_none'));

        # Exclude SetConfig and InitConfig
        next if (($interface_s eq 'if_config') && ($fType_s ne 'Get'));

        my $ifParaName_s = uc($name_s);                         # Name of parameter in interface
        my $paraIdx_s    = $compUc_s.'_PARA_IDX_'.uc($name_s);  # Parameter index (macro name)
        my $funcType_s   = uc ($interface_s);                   # VAR, DSET, CONFIG
        my $funcName_s;                                         # Name of C-function to be called
        my $argType_s;                                          # Type of argument of C-function (ST, S32)

        # Remove prefix from interface definition
        $funcType_s =~ s/^IF_//;

        # Get function name and macro suffix (argument type)
        if ($interface_s eq 'if_dset')
        {
          # Data set
          $funcName_s = 'Dataset';
          $argType_s = 'ST';
        }
        elsif (($interface_s eq 'if_config') || ($interface_s eq 'if_var'))
        {
          # Parameter
          $funcName_s = 'Parameter';
          $argType_s = 'S32';
        }
        else
        {
          $cfg_ph->{EXIT}("# ERROR in GenerateCInterfaces()\n".
            "# Interface type: $interface_s not supported\n",
            $cfg_ph->{AAA_CFGSET_SUFFIX});
        }

        # Generate name of macro
        my $macroName = $compUc_s.'_'.uc($fType_s).$funcType_s.'_'.$sigAlias_s.'_'.$ifParaName_s;

        # Generate macro name of argument dependent on the function type
        my $argName_s = 'XVALUE_'.$argType_s;
        $argName_s = 'XDEST_P'.$argType_s if ($fType_s eq 'Get');

        # Build second macro interface level
        $outPara_ph->{$macroName."($argName_s)"} =
            $compCc_s.'_'.$fType_s.$funcName_s."($sigAliasMacro_s, $paraIdx_s, $argName_s)";
      }
    }

    # Build signal specific GetDiag macros
    $outSig_ph->{$compUc_s.'_GETDIAG_'.$sigAlias_s.'_DIAG(XDEST_PU32)'} =
      $compCc_s."_GetDiagFlags($sigAliasMacro_s, XDEST_PU32)";

    $outSig_ph->{$compUc_s.'_GETDIAG_'.$sigAlias_s.'_CERR(XDEST_PU32)'} =
      $compCc_s."_GetCErr($sigAliasMacro_s, XDEST_PU32)";
  } # Next signal

  # Generate signal specific callback wrapper for SPI methods (for internal use in interface functions)
  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    my $declarations_s; # Declarations for header file
    my $definitions_s;  # Definitions for C-file

    # Loop through all defined SPI methods
    foreach my $spiMethod_s (sort keys %{$cfg_ph->{SPI_METHODS}})
    {
      my $cbkFunc_s = $cfg_ph->{SPI_METHODS}{$spiMethod_s}{M_CBK};
      if (defined $cbkFunc_s)
      {
        $declarations_s .= 'extern void '.$cbkFunc_s.'Sig'.$idxSig_s." (void);\n";
        $definitions_s  .=        'void '.$cbkFunc_s.'Sig'.$idxSig_s.' (void) {'.$cbkFunc_s.'('.$idxSig_s.");}\n";
      }
    }

    # For C_DEFINITIONS, the PBS merger takes the superset, if KEY and VALUE is equal
    # Use this feature to build a superset of signal callbacks over all PBS config sets
    $out_ph->{C_DECLARATIONS}{'SIGNAL_CALLBACK_DECLARATIONS'.'__'.$idxSig_s} = $declarations_s;
    $out_ph->{C_DEFINITIONS}{'SIGNAL_CALLBACK_DEFINITIONS'.'__'.$idxSig_s} = $definitions_s;

  } # Next signal
}

########################################################################################################################
#
# GenerateCParameterInfo
#
# This routine generates the parameter indices ($out_ph->{PARA_IDX}) and the C-code for the main parameter info array
# $out_ph->{C_ARRAYS}{PARA_INFO_ARY}.
# The C-code for the subordinate parameter information arrays
# - array of callback functions
# - array of C-variables
# - array of constant values
# - array of conversion rules
# is generated as well and stored in $out_ph->{C_ARRAYS}{*}.
#
########################################################################################################################
sub GenerateCParameterInfo
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  # Count all signals in DRAM
  my $dramAllSig_s = 0;

  # Initialize hashes for global arrays
  my $cbkAry_ph   = $cfg_ph->{GLOBAL}{PARA_ARY}{CBK}   //= {};
  my $cvarAry_ph  = $cfg_ph->{GLOBAL}{PARA_ARY}{CVAR}  //= {};
  my $constAry_ph = $cfg_ph->{GLOBAL}{PARA_ARY}{CONST} //= {};
  my $cnvnAry_ph  = $cfg_ph->{GLOBAL}{PARA_ARY}{CNVN}  //= {};
  my $infoAry_ph  = $cfg_ph->{GLOBAL}{PARA_ARY}{INFO}  //= {};

  # Config set suffix used by FscSrv
  my $srvSuffix_s = $cfg_ph->{AAA_CFGSET_SUFFIX};
  $srvSuffix_s    =~ s/_ConfigSet//i;

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Process arrays with parameter information

    # Loop over all parameters with an interface
    foreach my $name_s (sort keys %{$cfg_ph->{PARA_OUT_INTF}})
    {
      # Use DEF_ALL hash due to names of data set elements
      my $paraDef_ph = $cfg_ph->{DEF_ALL}{$name_s};

      my $paraType_s = $cfg_ph->{PARA_OUT_INTF}{$name_s}[$idxSig_s];
      my $idxValueAry_s;    # Index of parameter in array of constant values / C-variables
      my $idxCbkAry_s;      # Index of parameter in callback array

      # Comment: parameter name with signal index and config set suffix
      my $comment_s = $name_s.'('.$idxSig_s.$srvSuffix_s.')';

      #############################
      # Array of callback functions
      #############################

      # Use NULL_PTR as default function pointer
      my $cbFunc_s = $cfg_ph->{CFG_NULL_PTR};

      # Get callback function of the parameter or data set
      $cbFunc_s = '&'.$cfg_ph->{CFG_PARA}{$name_s}[$idxSig_s]{CBFUNC}
        if ((defined $cfg_ph->{CFG_PARA}{$name_s}) &&
            (defined $cfg_ph->{CFG_PARA}{$name_s}[$idxSig_s]{CBFUNC}));

      $cbFunc_s = '&'.$cfg_ph->{CFG_DSET}{$name_s}[$idxSig_s]{CBFUNC}
        if ((defined $cfg_ph->{CFG_DSET}{$name_s}) &&
            (defined $cfg_ph->{CFG_DSET}{$name_s}[$idxSig_s]{CBFUNC}));

      # Get the array index of the callback function (if already present)
      $idxCbkAry_s = $cbkAry_ph->{INDEX}{$cbFunc_s};

      # Check if the array already contains the callback function
      if (defined $idxCbkAry_s)
      {
        # Just add the comment to the already existing array element
        $cbkAry_ph->{COMMENT}[$idxCbkAry_s] .= ', '.$comment_s;
      }
      else
      {
        # Generate a new array element containing the name of the callback function and its comment
        push @{$cbkAry_ph->{ASGN}},    '    '.$cbFunc_s.',';
        push @{$cbkAry_ph->{COMMENT}}, '    // '.$comment_s;

        # Get the array index and store it in the index hash
        $idxCbkAry_s = $#{$cbkAry_ph->{ASGN}};
        $cbkAry_ph->{INDEX}{$cbFunc_s} = $idxCbkAry_s;
      }

      # Get interface type
      my $ifType_s = '';
      $ifType_s = $1 if ($paraType_s =~ /(.+?_INTF)_/);

      # Check interface type
      if ($ifType_s eq 'CVAR_INTF')
      {
        ######################
        # Array of C-variables
        ######################

        # Each parameter with CVAR-interface needs its own index to store its value in the CVAR-array

        # Generate new array element containing the initialization value of the parameter and its comment
        push @{$cvarAry_ph->{ASGN}},    '    '.$cfg_ph->{CFG_PARA}{$name_s}[$idxSig_s]{INTVAL}.',';
        push @{$cvarAry_ph->{COMMENT}}, '    // '.$comment_s;

        # Get the array index
        $idxValueAry_s = $#{$cvarAry_ph->{ASGN}};
      }
      else
      {
        ##########################
        # Array of constant values
        ##########################

        # The constant values in the array might be
        # - a constant parameter value
        # - the DRAM index of a parameter
        # - the DRAM index of a data set
        my $constVal_s;

        # Check interface type
        if ($ifType_s eq 'CONST_INTF')
        {
          # Constant parameter interface => store internal value of parameter
          $constVal_s = $cfg_ph->{CFG_PARA}{$name_s}[$idxSig_s]{INTVAL};
        }
        elsif ($ifType_s eq 'DRAM_INTF')
        {
          # DRAM interface for single parameters => store DRAM index of parameter
          $constVal_s = $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$name_s}{DRAMIDX};
          # Count number of parameters in DRAM
          $dramAllSig_s++;
        }
        elsif ($ifType_s eq 'DRAMGRP_INTF')
        {
          # DRAM interface for DRAM groups => store DRAM index of data set
          $constVal_s = $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$name_s}{DRAMIDX};
        }
        else
        {
          # Default value is 0 if the interface doesn't need a constant value
          $constVal_s = 0;
        }

        # Get the array index of the constant value (if already present)
        $idxValueAry_s = $constAry_ph->{INDEX}{$constVal_s};

        # Check if the array already contains the value
        if (defined $idxValueAry_s)
        {
          # Just add the comment to the already existing array element
          $constAry_ph->{COMMENT}[$idxValueAry_s] .= ', '.$comment_s;
        }
        else
        {
          # Generate a new array element containing the constant value and its comment
          push @{$constAry_ph->{ASGN}}, '    '.$constVal_s.',';
          push @{$constAry_ph->{COMMENT}}, '    // '.$comment_s;

          # Get the array index and store it in the index hash
          $idxValueAry_s = $#{$constAry_ph->{ASGN}};
          $constAry_ph->{INDEX}{$constVal_s} = $idxValueAry_s;
        }
      }

      ###########################
      # Array of conversion rules
      ###########################

      # A conversion rule consists of the conversion type and two conversion parameters
      my $cnvnType_s;       # Conversion type (enumerator element in C-code)
      my $cnvnPara1_s = 0;  # First conversion parameter
      my $cnvnPara2_s = 0;  # Second conversion parameter

      # Get conversion defined for parameter
      my $cnvn_s = $paraDef_ph->{CNVN};
      $cnvn_s //= '';

      # Determine conversion type and conversion parameters
      if ($ifType_s eq 'DRAMGRP_INTF')
      {
        # Use name of data set group for conversion method of data sets
        $cnvnType_s = $cfg_ph->{CPT_UC}.'_CNVN_'.uc($cfg_ph->{DEF_DSET}{$name_s}{GRP});
      }
      elsif ($cnvn_s eq 'cnvn_ns2Eoc')
      {
        $cnvnType_s = $cfg_ph->{CPT_UC}.'_CNVN_NS2EOC';

        # Conversion parameters: runtime offset and prescaler
        $cnvnPara1_s = $paraDef_ph->{EOCOFS} if (defined $paraDef_ph->{EOCOFS});
        $cnvnPara2_s = $paraDef_ph->{PRSCLR} if (defined $paraDef_ph->{PRSCLR});
        $cnvnPara2_s = $cfg_ph->{CFG_PARA}{PRSCLR}[$idxSig_s]{SETVAL} if ($cnvnPara2_s =~ /^ps_cnt[34]$/);
      }
      elsif ($cnvn_s eq 'cnvn_ns2Ticks')
      {
        $cnvnType_s = $cfg_ph->{CPT_UC}.'_CNVN_NS2EOC';

        # Use default values for conversion parameters: runtime offset = 0 and prescaler = 1
        $cnvnPara1_s = 0;
        $cnvnPara2_s = 1;
      }
      elsif ($cnvn_s eq 'cnvn_mA2DAC')
      {
        # Conversion parameters: gain and shunt resistance
        $cnvnPara1_s = $cfg_ph->{CFG_PARA}{SignalCurrCompGain}[$idxSig_s]->{INTVAL} * 1000;
        $cnvnPara2_s = $cfg_ph->{CFG_PARA}{SignalCurrCompResistance}[$idxSig_s]->{INTVAL} * 1000;

        $cnvnType_s = $cfg_ph->{CPT_UC}.'_CNVN_MA2DAC';
      }
      else
      {
        # Default: no conversion
        $cnvnType_s = $cfg_ph->{CPT_UC}.'_CNVN_NONE';
      }

      # Assemble key value to identify the entry in the array of conversion rules
      my $cnvnKey_s = $cnvnPara1_s.'|'.$cnvnPara2_s.'|'.$cnvnType_s;
      # Get the array index of the conversion rule (if already present)
      my $idxCnvnAry_s = $cnvnAry_ph->{INDEX}{$cnvnKey_s};
      # Check if the array already contains the conversion rule
      if (defined $idxCnvnAry_s)
      {
        # Just add the comment to the already existing array element
        $cnvnAry_ph->{COMMENT}[$idxCnvnAry_s] .= ', '.$comment_s;
      }
      else
      {
        # Build conversion rule from conversion type and conversion parameters
        my $fmt_s = "        %-55s /* %s */\n";
        my $cnvnRule_s =
          "    {\n".
          sprintf ($fmt_s, $cnvnPara1_s.',', 'xCnvnPara1_s16').
          sprintf ($fmt_s, $cnvnPara2_s.',', 'xCnvnPara2_s16').
          sprintf ($fmt_s, $cnvnType_s,      'xCnvn_en').
          '    },';

        # Generate a new array element containing the conversion rule and its comment
        push @{$cnvnAry_ph->{ASGN}}, $cnvnRule_s;
        push @{$cnvnAry_ph->{COMMENT}}, '    // '.$comment_s;

        # Get the array index and store it in the index hash
        $idxCnvnAry_s = $#{$cnvnAry_ph->{ASGN}};
        $cnvnAry_ph->{INDEX}{$cnvnKey_s} = $idxCnvnAry_s;
      }

      ##################################
      # Main parameter information array
      ##################################

      # An entry in the parameter information array consists of
      # - parameter type
      # - array index for the conversion rule
      # - array index for getting the parameter value
      #   - directly from the array of constant values (interface type CONST_INTF)
      #   - via the DRAM address in the array of constant values (interface type DRAM_INTF and DRAMGRP_INTF)
      #   - from the array of C-variables (interface type CVAR_INTF)
      # - the callback function (array index)

      # Assemble key value to identify the entry in the array of parameter info
      my $infoKey_s = $paraType_s.'|'.$idxValueAry_s.'|'.'|'.$idxCnvnAry_s.$idxCbkAry_s;
      # Get the array index of the parameter info  (if already present)
      my $idxInfoAry_s = $infoAry_ph->{INDEX}{$infoKey_s};
      # Check if the array already contains the parameter info
      if (defined $idxInfoAry_s)
      {
        # Just add the comment to the already existing array element
        $infoAry_ph->{COMMENT}[$idxInfoAry_s] .= ', '.$comment_s;
      }
      else
      {
        # Build parameter info from the parameter type and the array indices
        $paraType_s = $cfg_ph->{CPT_UC}.'_PARA_TYPE_'.uc($paraType_s);
        my $fmt_s = "        %-47s /* %-15s */\n";
        my $paraInfo_s =
          "    {\n".
          sprintf ($fmt_s, $paraType_s   .',', 'xParaType_en').
          sprintf ($fmt_s, $idxValueAry_s.',', 'idxValue_u8').
          sprintf ($fmt_s, $idxCnvnAry_s .',', 'xCnvnIdx_u8').
          sprintf ($fmt_s, $idxCbkAry_s,       'xCallbackIdx_u8').
          '    },';

        # Generate a new array element containing the parameter info and its comment
        push @{$infoAry_ph->{COMMENT}}, '    // '.$comment_s;
        push @{$infoAry_ph->{ASGN}},    $paraInfo_s;

        # Get the array index and store it in the index hash
        $idxInfoAry_s = $#{$infoAry_ph->{ASGN}};
        $infoAry_ph->{INDEX}{$infoKey_s} = $idxInfoAry_s;
      }

      # Store the signal-and config-set-specific parameter index
      $out_ph->{PARA_IDX}[$idxSig_s]{$name_s} = $idxInfoAry_s;

    } # Next parameter with an interface
  } # Next signal

  # Output declaration and name of size macro for the C-arrays
  $cbkAry_ph->{DECLAR}    = $cfg_ph->{ARYDEF}{PARA_CBK};
  $cbkAry_ph->{SIZEMACRO} = $cfg_ph->{CPT_UC}.'_NUM_PARA_CBK';
  $out_ph->{C_ARRAYS}{PARA_CBK_ARY} = $cbkAry_ph;

  $cvarAry_ph->{DECLAR}    = $cfg_ph->{ARYDEF}{PARA_CVAR};
  $cvarAry_ph->{SIZEMACRO} = $cfg_ph->{CPT_UC}.'_NUM_PARA_CVAR';
  $out_ph->{C_ARRAYS}{PARA_CVAR_ARY} = $cvarAry_ph;

  $constAry_ph->{DECLAR}    = $cfg_ph->{ARYDEF}{PARA_CONST};
  $constAry_ph->{SIZEMACRO} = $cfg_ph->{CPT_UC}.'_NUM_PARA_CONST';
  $out_ph->{C_ARRAYS}{PARA_CONST_ARY} = $constAry_ph;

  $cnvnAry_ph->{DECLAR}    = $cfg_ph->{ARYDEF}{CNVN_RULE};
  $cnvnAry_ph->{SIZEMACRO} = $cfg_ph->{CPT_UC}.'_NUM_CNVN_RULE';
  $out_ph->{C_ARRAYS}{CNVN_RULE_ARY} = $cnvnAry_ph;

  $infoAry_ph->{DECLAR}    = $cfg_ph->{ARYDEF}{PARA_INFO};
  $infoAry_ph->{SIZEMACRO} = $cfg_ph->{CPT_UC}.'_NUM_PARA_INFO';
  $out_ph->{C_ARRAYS}{PARA_INFO_ARY} = $infoAry_ph;

  # This macro switches off the variable parameter code if there are no DRAM parameters
  $out_ph->{C_MACROS}{NUM_MAX_MACROS}{$cfg_ph->{CPT_UC}.'_NUM_PARA_DRAM_ALLSIG'} = $dramAllSig_s;
}

########################################################################################################################
#
# GenerateCDRamStructs
#
# This routine generates C-struct-types in $out_ph->{C_DEFINITIONS}{DRAM_STRUCTS_DEFINITION} for accessing DRAM
# parameters in data sets.
#
########################################################################################################################
sub GenerateCDRamStructs
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  # Format string for sprintf
  my $fmt_s = "    %-30s // %s\n";

  # Loop over all defined DRAM groups
  foreach my $groupName_s (sort keys %{$cfg_ph->{DEF_GROUP}})
  {
    my $struct_s = "typedef struct\n{\n";

    # Loop over all group elements
    foreach my $groupElm_ph (@{$cfg_ph->{DEF_GROUP}{$groupName_s}})
    {
      # Get parameter in high- and low-byte (if there are any)
      my $paraHi_s = $groupElm_ph->{PARAHI};
      my $paraLo_s = $groupElm_ph->{PARALO};

      my $comment_s;

      # Get comment for struct element
      $comment_s   = $cfg_ph->{DEF_ALL}{$paraHi_s}{COMMENT} if (defined $paraHi_s);
      $comment_s //= $cfg_ph->{DEF_ALL}{$paraLo_s}{COMMENT} if (defined $paraLo_s);
      $comment_s //= $cfg_ph->{DEF_ALL}{$groupElm_ph->{DRAMNAME}}{COMMENT};
      $comment_s //= '';

      # If the DRAM cell consists of two parameters, append comment of parameter in low byte
      if ((defined $paraLo_s) && (defined $paraLo_s))
      {
        $comment_s .= ' | '.$cfg_ph->{DEF_ALL}{$paraLo_s}{COMMENT};
      }

      # Generate definition in internal C-struct for this group element
      $struct_s .= sprintf ($fmt_s, 'uint16 '.$groupElm_ph->{CINT}.'_u16;', $comment_s);

    } # Next group element

    # Terminate the C-struct and add the name of the type
    $struct_s  .= '} '.CPT.'_'.$groupName_s."Int_tst;\n\n";

    # Put the generated string into the output hash
    $out_ph->{C_DEFINITIONS}{DRAM_STRUCTS_DEFINITION} .= $struct_s;

  } # Next DRAM group

  chop($out_ph->{C_DEFINITIONS}{DRAM_STRUCTS_DEFINITION});
}

########################################################################################################################
#
# GenerateCDRamInitArrays
#
# This routine generates C-arrays in $out_ph->{C_ARRAYS}{DRAM_INIT_CONTENT_ARY_*} containing initialization values for
# each signal DRAM.
#
########################################################################################################################
sub GenerateCDRamInitArrays
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  my $totalSize_s = 0;

  # Generate FLASH content for DRAM initialization per signal
  # (will be copied to RAM buffer and can modified before ProcIniEnd)
  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    my $dramSize_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DRAMSIZE};
    my $content_s = '';

    # Array declaration and macro for number of elements
    my $dramInitArray_ph;
    $dramInitArray_ph->{DECLAR} =
      sprintf ($cfg_ph->{ARYDEF}{DRAM_INIT_CONTENT}, $idxSig_s, $cfg_ph->{AAA_CFGSET_SUFFIX});
    $dramInitArray_ph->{SIZEMACRO} =
      $cfg_ph->{CPT_UC}.'_NUM_DRAM_INIT_CONTENT_'.$idxSig_s.uc($cfg_ph->{AAA_CFGSET_SUFFIX});

    # Loop through the relative DRAM addresses
    foreach my $dramAddr_s (0..@{$cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s]}-1)
    {
      # Get name of parameter in DRAM cell
      my $paraName_s = $cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s][$dramAddr_s];
      my $intValue_s;

      # Get initialization value (= configured value in internal representation)
      # Check if this is a split DRAM cell
      if (defined $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{BYTE})
      {
        # Split DRAM cell => get value from DRAM_SPLIT hash
        $intValue_s = $cfg_ph->{DRAM_SPLIT}[$idxSig_s]{$paraName_s}{INTVAL};
      }
      else
      {
        # Single parameter => get value from CFG_PARA hash
        $intValue_s = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{INTVAL};
      }

      # Generate array value + comment
      push @{$dramInitArray_ph->{ASGN}}, sprintf("    0x%04x,    // 0x%02x: %s",
        $intValue_s, $dramAddr_s, $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{UCNAME});

    } # Next DRAM address

    # Store DRAM init array in the output hash
    $out_ph->{C_ARRAYS}{'DRAM_INIT_CONTENT_ARY'.'__'.$idxSig_s} = $dramInitArray_ph;

    # Generate maximum buffer size for RAM buffer over all signals
    $totalSize_s += $dramSize_s;
  } # Next signal

  # Generate maximum buffer size define for DRAM init RAM buffer
  $out_ph->{C_MACROS}{NUM_MAX_MACROS}{$cfg_ph->{CPT_UC}.'_NUM_DRAMINITWORDS'} = $totalSize_s;
}


########################################################################################################################
#
# GenerateCCommonMacros
#
# This routine generates common macros for C-code in $out_ph->{C_MACROS}{COMMON_MACROS} (Autosar- and NUM-macros).
#
########################################################################################################################
sub GenerateCCommonMacros
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  # As all signals have the same INTVAL for DevErrorDetect and VersionInfoApi get value from signal 0
  my $det_s = $cfg_ph->{CFG_PARA}{DevErrorDetect}[0]{INTVAL};
  my $vin_s = $cfg_ph->{CFG_PARA}{VersionInfoApi}[0]{INTVAL};

  # Common macros required by Autosar
  $out_ph->{C_MACROS}{COMMON_MACROS}{$cfg_ph->{CPT_UC}.'_CFG_MODULE_ACTIVE'} = 'STD_ON';
  $out_ph->{C_MACROS}{COMMON_MACROS}{$cfg_ph->{CPT_UC}.'_CFG_DEV_ERROR_DETECT'} = $det_s;
  $out_ph->{C_MACROS}{COMMON_MACROS}{$cfg_ph->{CPT_UC}.'_CFG_VERSION_INFO_API'} = $vin_s;

  # Number of signals
  $out_ph->{C_MACROS}{NUM_MAX_MACROS}{$cfg_ph->{CPT_UC}.'_NUM_SIGNALS'} = $cfg_ph->{NUM_SIGNALS};
}

########################################################################################################################
#
# GeneratePushDataInterfaces
#
# This routine generates push data for the IoSigFsc interface.
#
########################################################################################################################
sub GeneratePushDataInterfaces
{
  my $cfg_ph = $_[0];

  # Hash for push data of signals
  my $signals_ph = $cfg_ph->{PUSH_IOSIG}{Subcmp_KG}{$cfg_ph->{CPT}}{Signal_KG} //= {};

  # Mapping of internal representation to IoSigFsc representation of interface
  my %cnvnIfType_h =
  (
    Get_if_config => 'GetConfig',
    Get_if_dset   => 'GetDSet',
    Get_if_var    => 'GetVar',
    Set_if_dset   => 'SetDSet',
    Set_if_var    => 'SetVar',
    Init_if_dset  => 'InitDSet',
    Init_if_var   => 'InitVar'
  );

  # Memorize already pushed signal aliases
  $cfg_ph->{GLOBAL}{SIGALIASES} //= {};

  # Build signal specific push data for IoSigFsc
  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Signal alias
    my $sigAlias_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{ALIAS};

    # Avoid multiple pushes of the same interface for different config sets
    next if (defined $cfg_ph->{GLOBAL}{SIGALIASES}{$sigAlias_s});
    $cfg_ph->{GLOBAL}{SIGALIASES}{$sigAlias_s} = 1;

    # Name of interface parameter
    my $ifName_s;

    # Loop through interface functions
    foreach my $fType_s ('Set','Get','Init')
    {
      # Loop through parameter and data set names
      foreach my $name_s (@{$cfg_ph->{LIST_PARA}}, @{$cfg_ph->{LIST_DSET}})
      {
        # Get reference to parameter or data set definition hash
        my $def_ph = $cfg_ph->{DEF_PARA}{$name_s};
        $def_ph //= $cfg_ph->{DEF_DSET}{$name_s};

        # Get interface
        my $interface_s = $def_ph->{INTERFACE};

        # Use name in upper case letters for interface
        my $ifName_s = uc($name_s);

        # Only use parameters which have an interface to generate interface push data
        if (defined $interface_s)
        {
          # Get interface type in IoSigFsc representation
          my $ifType_s = $cnvnIfType_h{$fType_s.'_'.$interface_s};

          # Skip not supported interfaces (*_if_none, Set_if_config, ...)
          if (defined $ifType_s)
          {
            # Build name of complete interface with signal alias and parameter name
            $ifName_s = $sigAlias_s.'_'.$ifName_s;
            # Store push data for IoSigFsc interface
            $signals_ph->{$ifName_s}{SignalType} //= [];
            push @{$signals_ph->{$ifName_s}{SignalType}}, $ifType_s;
          }
        }
      } # Next parameter / data set
    } # Next interface function type

    # Store push data for diagnostic interface
    $ifName_s = $sigAlias_s.'_DIAG';
    $signals_ph->{$ifName_s}{SignalType} //= [];
    push @{$signals_ph->{$ifName_s}{SignalType}}, 'GetDiag';

    # Store push data for common errors
    $ifName_s = $sigAlias_s.'_CERR';
    $signals_ph->{$ifName_s}{SignalType} //= []; # only if not defined..
    push @{$signals_ph->{$ifName_s}{SignalType}}, 'GetDiag';
  } # Next signal
}

########################################################################################################################
#
# GeneratePushDataDramBlock
#
# This routine generates all required push data for defining the DRAM block in FscSrv.
#
########################################################################################################################
sub GeneratePushDataDramBlock
{
  my $cfg_ph = $_[0];

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    my $devchseq_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DEVCHSEQ};
    my $sigName_s  = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{SIGNAME};

    # Hash for push data of the signal's DRAM block
    my $dramBlock_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{DramBlock_KG}{$sigName_s} //= {};

    # Loop through the relative DRAM addresses
    foreach my $dramAddr_s (0..@{$cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s]}-1)
    {
      # Get name of parameter in DRAM cell
      my $paraName_s = $cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s][$dramAddr_s];

      # Get microcode name of parameter
      my $ucName_s = $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{UCNAME};

      # Get properties of DRAM cell
      my $intValue_s;   # Internal value
      my $cnvnInfo_s;   # Conversion info
      my $cnvn_s;       # Conversion method
      my $physValue_s;  # Physical value
      my $comment_s;    # Comment

      # Check if this is a split DRAM cell
      if (defined $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{BYTE})
      {
        # Split DRAM cell => get properties from DRAM_SPLIT hash
        my $dramSplit_ph = $cfg_ph->{DRAM_SPLIT}[$idxSig_s]{$paraName_s};
        $intValue_s  = $dramSplit_ph->{INTVAL};
        $physValue_s = $dramSplit_ph->{PHYSVAL};
        $cnvnInfo_s  = $dramSplit_ph->{CNVNINFO};
        $cnvn_s      = $dramSplit_ph->{CNVN};
        $comment_s   = $dramSplit_ph->{COMMENT};
      }
      else
      {
        # Single parameter => get properties from CFG_PARA and DEF_PARA hash
        $intValue_s  = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{INTVAL};
        $physValue_s = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{PHYSVAL};
        $cnvnInfo_s  = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{CNVNINFO};
        $cnvn_s      = $cfg_ph->{DEF_PARA}{$paraName_s}{CNVN};
        $comment_s   = $cfg_ph->{DEF_PARA}{$paraName_s}{COMMENT};
      }

      # Build description from comment and conversion info
      my $desc_s = '-';
      $desc_s = $comment_s if (defined $comment_s);
      $desc_s .= ' [Conversion] '.$cnvnInfo_s if (defined $cnvnInfo_s);

      # Check if internal value is defined
      $cfg_ph->{EXIT}("# ERROR in GeneratePushDataDramBlock()\n".
        "# GeneratePushData: for $paraName_s:\n".
        "# INTVAL is missing, but must be pushed as rba_IoExtFscSrv_DramRegVal!\n",
        $cfg_ph->{AAA_CFGSET_SUFFIX})
        if (!defined $intValue_s);

      # Conversion from internal to FscSrv notation of conversion methods
      my %srvCnvn_h = (
        'cnvn_OneToOne'           => 'one2one',
        'cnvn_mA2DAC|cnvn_mA2DAC' => 'mA2Dac8Val',
        'cnvn_mA2DAC'             => 'mA2Dac8Val',
        'cnvn_ns2Eoc'             => 'nS2TicksPrescaler',
        'cnvn_ns2ticks'           => 'nS2Ticks'
      );
      my $srvCnvn_s = $srvCnvn_h{$cnvn_s};
      $srvCnvn_s = 'one2one' if (!defined $srvCnvn_s);

      # BCT problem fixed: literal can not start with number
      my $offset_s  = 'o_'.$dramAddr_s;

      # Store properties of DRAM cell in push data for DRAM-Block
      my $dramOffset_ph = $dramBlock_ph->{DramBlockWord_KG}{$offset_s} = {};
      $dramOffset_ph->{DramBlockWordClass}      = 'parameter';
      $dramOffset_ph->{DramBlockWordConvMethod} = $srvCnvn_s;
      $dramOffset_ph->{DramBlockWordDesc}       = $desc_s;
      $dramOffset_ph->{DramBlockWordIntVal}     = $intValue_s;
      $dramOffset_ph->{DramBlockWordPhyVal}     = $physValue_s;
      $dramOffset_ph->{DramBlockWordName}       = uc($ucName_s);

      # Check if the DRAM cell contains the first parameter of a data set
      my $idxParaGrp_s = $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{GRPIDX};
      if ((defined $idxParaGrp_s) && ($idxParaGrp_s == 0))
      {
        # Mark the beginning of the data set
        $dramOffset_ph->{DramBlockWordNameAlias} = uc($cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{DSETNAME});
      }

      # Store conversion parameters for timing and current parameters (for FscSrv xml output file)
      my $cnvnPara_ph = $dramOffset_ph->{DramBlockWordConvParameter_KG} //= {};

      if ($srvCnvn_s eq 'mA2Dac8Val')
      {
        # Push shunt resistance (mOhm) and gain for mA2Dac8Val parameters
        $cnvnPara_ph->{shunt} =
        {
          DramBlockWordConvParameterValue => $cfg_ph->{CFG_PARA}{SignalCurrCompResistance}[$idxSig_s]{INTVAL} * 1000
        };
        $cnvnPara_ph->{gain} =
        {
          DramBlockWordConvParameterValue => $cfg_ph->{CFG_PARA}{SignalCurrCompGain}[$idxSig_s]{INTVAL} * 1000
        };
      }
      elsif ($srvCnvn_s eq 'nS2TicksPrescaler')
      {
        # Push prescaler for nS2TicksPrescaler parameters
        $cnvnPara_ph->{prescaler} =
        {
          DramBlockWordConvParameterValue => $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{PRSCLR}
        };
      }
    } # Next DRAM address
  } # Next signal
}


########################################################################################################################
#
# GeneratePushDataHWConfig
#
# This routine generates all required push data for defining the hardware config in FscSrv.
#
########################################################################################################################
sub GeneratePushDataHWConfig
{
  my $cfg_ph = $_[0];

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    my $devchseq_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DEVCHSEQ};
    my $sigName_s  = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{SIGNAME};

    # Push predriver config for HS and LS
    foreach my $type_s ('HS', 'LS')
    {
      # Push general driver definitions
      my $drv_ph =
        $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Driver_KG}{$type_s.$cfg_ph->{CFG_SIGNAL}[$idxSig_s]{$type_s}} //= {};

      $drv_ph->{DriverSlewFalling}      = $cfg_ph->{CFG_PARA}{'SLEWR'.$type_s}[$idxSig_s]{SETVAL};
      $drv_ph->{DriverSlewRising}       = $cfg_ph->{CFG_PARA}{'SLEWR'.$type_s}[$idxSig_s]{SETVAL};
      $drv_ph->{DriverInvert}           = 'no';
      $drv_ph->{DriverDrvEnSensitivity} = 'yes';
      $drv_ph->{DriverBias}             = 'weak';
      $drv_ph->{DriverDesc}             = "$sigName_s PreDriver for $type_s";
      $drv_ph->{DriverRouting}          = 'sequencer';

      # Push HS-specific driver data
      if ($type_s eq 'HS')
      {
        # Push ground reference of HS (= connected LS)
        $drv_ph->{DriverGroundRef} //= [];
        push (@{$drv_ph->{DriverGroundRef}}, 'LS'.$cfg_ph->{CFG_SIGNAL}[$idxSig_s]{LS});

        # Vds reference pin for HS
        $drv_ph->{DriverVdsRef} =
        {
          VBoost   => 'VBatt',
          VBatt    => 'VBatt',
          Drain_HS => 'HS'
        }->{$cfg_ph->{CFG_PARA}{VDSREFHS}[$idxSig_s]{SETVAL}};
      }

      # Push diagnosis values for HS and LS

      # Error table: AD-interrupt when FET is on and Vds is above threshold
      $drv_ph->{DriverDiagSetAdFdbkVdsErrtabOnAT}  = 1;
      $drv_ph->{DriverDiagSetAdFdbkVdsErrtabOnBT}  = 0;
      $drv_ph->{DriverDiagSetAdFdbkVdsErrtabOffAT} = 0;
      $drv_ph->{DriverDiagSetAdFdbkVdsErrtabOffBT} = 0;

      # Parameters for feedback signal
      $drv_ph->{DriverDiagDsblWin}      = $cfg_ph->{CFG_PARA}{'DiagSetAdFdbkDsblWin_'  .$type_s}[$idxSig_s]{SETVAL};
      $drv_ph->{DriverDiagFilterLength} = $cfg_ph->{CFG_PARA}{'DiagSetAdFdbkFilterLen_'.$type_s}[$idxSig_s]{SETVAL};
      $drv_ph->{DriverDiagFilterType}   = $cfg_ph->{CFG_PARA}{'DiagSetAdFdbkFilterTyp_'.$type_s}[$idxSig_s]{SETVAL};

      # Vds threshold for bias diagnosis
      $drv_ph->{DriverThresholdVds}     = $cfg_ph->{CFG_PARA}{'DiagSetBdFdbkThresVds_' .$type_s}[$idxSig_s]{SETVAL};

      # Vsrc is only supported for HS
      if ($type_s eq 'HS')
      {
        # Error table: AD-interrupt when FET is off and Vsrc is above threshold
        $drv_ph->{DriverDiagSetAdFdbkVsrcErrtabOnAT}   = 0;
        $drv_ph->{DriverDiagSetAdFdbkVsrcErrtabOnBT}   = 0;
        $drv_ph->{DriverDiagSetAdFdbkVsrcErrtabOffAT}  = 1;
        $drv_ph->{DriverDiagSetAdFdbkVsrcErrtabOffBT}  = 0;

        # Vsrc threshold for bias diagnosis
        $drv_ph->{DriverThresholdVsrc} = $cfg_ph->{CFG_PARA}{'DiagSetBdFdbkThresVsrc_'.$type_s}[$idxSig_s]{SETVAL};
      }

      # Push voltage levels for diagnosis thresholds to FscSrv to create microcode macros. We can't do this ourselves
      # as the conversion to levels depend on the device (625/3325).
      # Loop through all voltage threshold parameters
      foreach my $paraName_s (sort keys %{$cfg_ph->{DEF_PARA}})
      {
        if ($cfg_ph->{DEF_PARA}{$paraName_s}{CNVN} eq 'cnvn_mV2Lvl')
        {
          # Build signal specific microcode name
          my $ucName_s = $cfg_ph->{DEF_PARA}{$paraName_s}->{UCNAME};
          $ucName_s = $paraName_s if (!defined $ucName_s);
          $ucName_s = $sigName_s.'_'.$ucName_s;

          # Push macro for voltage threshold
          my $ucMacro_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{LEADIN}{CodeDefine_KG}{$ucName_s} //= {};
          $ucMacro_ph->{CodeDefineAction} = 'threshold_v_gen';
          $ucMacro_ph->{CodeDefineValue} = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{SETVAL};
        }
      }
    } # Next type of predriver

    # Push values for own DAC (Dac1..Dac6)
    my $dac_s  = 'Dac'.$cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DAC};
    my $dac_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{CurrComp_KG}{$dac_s} //= {};
    # FscSrv expects
    $dac_ph->{CurrCompFilterLen}  = $cfg_ph->{CFG_PARA}{SignalCurrCompFilterLen} [$idxSig_s]{SETVAL};
    $dac_ph->{CurrCompFilterType} = $cfg_ph->{CFG_PARA}{SignalCurrCompFilterType}[$idxSig_s]{SETVAL};
    $dac_ph->{CurrCompDesc}       = $sigName_s.' CurrComp configuration';

    # Reset behavior for status register and error register (reset at SPI read access)
    my $prsclr_s = $cfg_ph->{CFG_PARA}{PRSCLR}[$idxSig_s]{SETVAL};
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{RegErrReset}    = 'reset';
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{RegStatusReset} = 'reset';

    # Use upper 8 bits of control register as status bits in microcode
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{RegControlSplit} = 'enable';

    # Use configured value for prescaler of counter 3 and 4
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Cnt3Pre} = $prsclr_s;
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Cnt4Pre} = $prsclr_s;

    # DAC settling time and offset compensation period
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{DacSettlingTime} = $cfg_ph->{DAC_SETTLING};
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{DacOffCompPre} = $cfg_ph->{OC_PERIOD} * 24 / 1000;

    # Push entry for common errors
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Diag} = [$cfg_ph->{SIGNAL_PFX}.'_'.$idxSig_s.'_CERR'];

    # Push signal description (used for FscSrv xml output file)
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Signal} = $sigName_s;

    # Start signal functionality is not used
    $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{SmartStart} = 'disable';

    # Push PLP request input flag
    my $startFlag_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Flag_KG}{$sigName_s.'_PlpRequest'} //= {};
    $startFlag_ph->{FlagDesc} = $sigName_s.' Trigger signal for switching between normal and PLP data set';
    $startFlag_ph->{FlagName} = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{STATE};
    # Not inverted
    $startFlag_ph->{FlagPolarity} = 'no';
    # Input flag
    $startFlag_ph->{FlagType} = 'input';
    # Don't use flag as start signal
    $startFlag_ph->{FlagState} = 'inactive';
  } # Next signal
}

########################################################################################################################
#
# GeneratePushDataMethods
#
# This routine generates all required push data for defining SPI methods in FscSrv.
#
########################################################################################################################
sub GeneratePushDataMethods
{
  my $cfg_ph = $_[0];

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    my $devchseq_s   = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DEVCHSEQ};
    my $dramSize_s   = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DRAMSIZE};
    my $drambufIdx_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DRAMBUFIDX};

    # Loop through all defined SPI methods
    foreach my $spiMethod_s (sort keys %{$cfg_ph->{SPI_METHODS}})
    {
      # Get properties of SPI method
      my $spiMethod_ph = $cfg_ph->{SPI_METHODS}{$spiMethod_s};
      my $id_s     = $spiMethod_ph->{M_ID};
      my $buf_s    = $spiMethod_ph->{M_BUFFER};
      my $dir_s    = $spiMethod_ph->{M_DIR};
      my $type_s   = $spiMethod_ph->{M_TYPE};
      my $header_s = $spiMethod_ph->{M_HEADER};
      my $length_s = $spiMethod_ph->{M_LENGTH};

      # Include signal index into method ID
      $id_s = sprintf($id_s, $idxSig_s);

      # Generate buffer name and length of method dependent on the type of SPI method
      if ($type_s =~ /^m_type_sig/)
      {
        # SPI method needed for each signal => include signal index into buffer name
        $buf_s = sprintf($buf_s, $idxSig_s);

        if ($type_s eq 'm_type_sig_dset')
        {
          # Get length of SPI method from size of DSet-group
          $length_s = @{$cfg_ph->{DEF_GROUP}{DSet}};
        }
        if ($type_s eq 'm_type_sig_measmt')
        {
          # Get length of SPI method from size of Measmt-group
          $length_s = @{$cfg_ph->{DEF_GROUP}{Measmt}};
        }
      }

      if ($type_s eq 'm_type_dram_init')
      {
        # For the DRAM initialization method we use the index of the first word in the initialization buffer
        $buf_s = sprintf($buf_s, $drambufIdx_s);
        # Get length of SPI method from the DRAM size of the signal
        $length_s = $dramSize_s;
      }

      # Push SPI methods to FscSrv
      my $method_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Method_KG}{$id_s} //= {};
      $method_ph->{MethodBufFile} = $header_s;
      $method_ph->{MethodBufName} = $buf_s;
      $method_ph->{MethodDir} = $dir_s;
      $method_ph->{MethodNbr} = $length_s;

    } # Next SPI method
  } # Next signal
}

########################################################################################################################
#
# GeneratePushDataOAOut
#
# This routine generates all required push data for defining the OA out settings in  FscSrv.
#
########################################################################################################################
sub GeneratePushDataOAOut
{
  my $cfg_ph = $_[0];

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    my $devchseq_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DEVCHSEQ};
    my $aOut_s     = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{AOUT};
    my $dac_s      = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DAC};
    my $sigName_s  = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{SIGNAME};

    # Push properties of analogue output
    my $oa_ph = $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Oa_KG}{'OA'.$aOut_s} //= {};
    $oa_ph->{OaGain}   = $cfg_ph->{CFG_PARA}{OAGAIN}[$idxSig_s]{SETVAL};
    $oa_ph->{OaSource} = 'OA_Cur'.$dac_s;
    $oa_ph->{OaDesc}   = "$sigName_s current output";
  }
}

########################################################################################################################
#
# ConvPDRecursive
#
# This routine converts a given hash from internal push data into Autosar push data.
#
# Internal format of push data has some advantages against external format:
# - Each function can merge data directly without parsing arrays and search for maximum index or for same short-names
# - Keyed groups marked with suffix "_KG"
# - Data define takes less code and is better readable
# - FileRef and Module redundant data are not stored in the internal format
#
# Parameters:
# - Configuration hash
# - Name of target component of push data
# - Internal data (input)
# - Name of element (needed for conversion into Autosar notation)
# - Pointer to Autosar data (output)
#
########################################################################################################################
sub CnvPDRecursive
{
  my $cfg_ph    = $_[0];
  my $comp_s    = $_[1];
  my $inData_s  = $_[2];
  my $name_s    = $_[3];
  my $outData_p = $_[4];

  # Handle hash, a hash can hold multiple keys, each with:
  # a.) Container / keyed group with key-postfix "_KG" (Autosar: multiplicity n..*)
  # b.) Array (of hash, discrete values, keyed groups..)
  # c.) Subhash without key-postfix "_KG" (Autosar: multiplicity 0..1)
  # d.) Discrete value
  if (ref($inData_s) eq 'HASH')
  {
    foreach my $key_s (sort keys %{$inData_s})
    {
      if ($key_s =~ /(.+)_KG$/)
      {
        # a.) Keyed group
        # Get name of keyed group (without _KG)
        my $kgName_s = $1;
        # Generate an array for members of keyed group
        my $container_pa = $outData_p->{$comp_s.'_'.$kgName_s} = [];

        # Loop through members of keyed-group
        foreach my $shortName_s (sort keys %{$inData_s->{$key_s}})
        {
          # Create anonymous hash reference at end of array for receiving properties of keyed group
          push (@{$container_pa}, {});
          # Get reference to the newly created anonymous hash
          my $container_ph = @{$container_pa}[-1];

          # Fill in short name of keyed group, file reference and module name
          $container_ph->{$comp_s.'_'.$kgName_s.'__KEY'} = { 'content' => $shortName_s };
          $container_ph->{FileRef} = $cfg_ph->{FN_MYSELF};
          $container_ph->{Module}  = CPT;
          # Hashref can itself hold a hashref, array or discrete value => recursive call
          CnvPDRecursive ($cfg_ph, $comp_s, $inData_s->{$key_s}{$shortName_s}, undef, $container_ph);
        }
      }
      else
      {
        # Pointer to next output data
        my $outDataSub_p;
        if (ref $inData_s->{$key_s} eq 'ARRAY')
        {
          # b.) Array
          # => Generate pointer to anonymous array
          $outDataSub_p = $outData_p->{$comp_s.'_'.$key_s} = [];
        }
        else
        {
          # c.) Subhash or
          # d.) Discrete value
          # => Generate pointer to anonymous hash
          $outDataSub_p = $outData_p->{$comp_s.'_'.$key_s} = {};
        }
        # Recursive call
        CnvPDRecursive($cfg_ph, $comp_s, $inData_s->{$key_s}, $key_s, $outDataSub_p);

        # Cosmetics: remove microcode from config.txt, it is enough to have it in output.txt
        if ($key_s eq 'CodeString')
        {
          $inData_s->{$key_s} = 'REMOVED to decrease report file size';
        }
      }
    } # Next key
  }
  elsif (ref($inData_s) eq 'ARRAY')
  {
    # Handle array
    foreach my $entry_s (@{$inData_s})
    {
      # Create anonymous hash reference at end of array for receiving properties of array element
      push (@{$outData_p}, {});
      # Get reference to the newly created anonymous hash
      my $container_ph = @{$outData_p}[-1];

      # Fill in content of array element (converted into Autosar format), file reference and module name
      $container_ph->{content} = CnvPDContent($cfg_ph, $name_s, $entry_s);
      $container_ph->{FileRef} = $cfg_ph->{FN_MYSELF};
      $container_ph->{Module}  = CPT;
    }
  }
  elsif (ref($inData_s) eq '')
  {
    # Handle discrete value
    # Fill in discrete value (converted into Autosar format), file reference and module name
    $outData_p->{content} = CnvPDContent($cfg_ph, $name_s, $inData_s);
    $outData_p->{FileRef} = $cfg_ph->{FN_MYSELF};
    $outData_p->{Module}  = CPT;
  }
}

########################################################################################################################
#
# CnvPDContent
#
# Helper subfunction for CnvPDRecursive to convert the content of push data according Autosar.
#
# \param   [0] Configuration hash
#          [1] Name of element
#          [2] Content of element
#
# \return  Content converted into Autosar format
#
########################################################################################################################
sub CnvPDContent
{
  my $cfg_ph    = $_[0];
  my $name_s    = $_[1];
  my $content_s = $_[2];

  # Check if a conversion is defined for the element
  if (defined $cfg_ph->{PUSH_DATA_CNVN}{$name_s})
  {
    if ($cfg_ph->{PUSH_DATA_CNVN}{$name_s} eq 'number_to_enum_literal')
    {
      # Since Autosar does not allow numbers and decimal points in enum literals,
      # apply rule: 2.3 => e_2_3 1250 => e_1250.
      # To have a unified format we omit more than one zero after decimal point
      # e.g. 1.200000 => e_1_20 1.0000000000 => e_1_0
      if ($content_s =~ /\./)
      {
        $content_s =~ s/\./_/;
        $content_s =~ s/0+$/0/;
      }
      $content_s = 'e_'.$content_s;
    }

    if ($cfg_ph->{PUSH_DATA_CNVN}{$name_s} eq 'volt_to_enum_literal')
    {
      # Apply rule: 250mV => e_250 1.25V => e_1250
      $content_s =~ s/mV//;
      if ($content_s =~ /(\d+\.\d+)V/)
      {
        $content_s = int($1 * 1000 + 0.5);
      }
      $content_s = 'e_'.$content_s;
    }
  }

  return $content_s;
}

########################################################################################################################
#
# GenerateReport
#
# This routine generates the module report in $out_ph->{T_REPORT}{REPORT}.
#
########################################################################################################################
sub GenerateReport
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  # Output string
  my $report_s;
  # Format string for sprintf
  my $fmt_s = "      %-26s %-12s %-13s %-70s %s\n";

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Configuration for each signal
    my $sigName_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{SIGNAME};
    $report_s .= "  Report for Signal $sigName_s\n";

    ########################
    # Hardware configuration
    ########################

    # Write headlines
    $report_s .= "    Hardware configuration\n";
    $report_s .= sprintf($fmt_s, 'NAME', 'VALUE', '', '', '');

    # Loop through the HW configuration
    foreach my $hwCfg_s (sort keys %{$cfg_ph->{CFG_SIGNAL}[$idxSig_s]})
    {
      # Hide redundant info
      if (($hwCfg_s ne 'SIGNAME') && ($hwCfg_s ne 'DEVCH') && ($hwCfg_s ne 'DEVCHSEQ'))
      {
        # Report HW configuration parameter
        $report_s .= sprintf($fmt_s, $hwCfg_s, $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{$hwCfg_s}, '', '', '');
      }
    }
    $report_s .= "\n";

    #########################
    # Parameter configuration
    #########################

    # Write headlines
    $report_s .= "    Parameter configuration\n";
    $report_s .= sprintf($fmt_s, 'NAME', 'VALUE', 'INTERNAL', 'COMMENT', 'CONVERSION');

    # Loop through all parameters
    foreach my $paraName_s (@{$cfg_ph->{LIST_PARA}})
    {
      # Get pointers to parameter definition and configuration
      my $paraDef_ph  = $cfg_ph->{DEF_PARA}{$paraName_s};
      my $paraConf_ph = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s];

      # Exclude global parameters
      if (($paraName_s ne 'VersionInfoApi') && ($paraName_s ne 'DevErrorDetect'))
      {
        # Get properties of parameter
        my $setVal_s   = $paraConf_ph->{SETVAL};    # Configured value
        my $intValue_s = $paraConf_ph->{INTVAL};    # Internal value
        my $cnvnInfo_s = $paraConf_ph->{CNVNINFO};  # Conversion info
        my $unit_s     = $paraDef_ph->{UNIT};       # Physical unit
        my $comment_s  = $paraDef_ph->{COMMENT};    # Comment

        # Use default value if property is not defined
        $setVal_s //= '-';
        $cnvnInfo_s //= '';

        # Add unit if defined
        $setVal_s .= ' '.$unit_s if (defined $unit_s);

        # Report properties of parameter
        $report_s .= sprintf($fmt_s, $paraName_s, $setVal_s, $intValue_s, $comment_s, $cnvnInfo_s);
      }
    } # Next parameter name
    $report_s .= "\n";

    #############
    # DRAM layout
    #############

    # Write headlines
    $report_s .= "    DRAM Layout\n";
    $report_s .= sprintf($fmt_s, 'NAME', 'VALUE', 'OFFSET', 'COMMENT', 'CONVERSION');

    # Name of current data set
    my $curDset_s = '';

    # Loop through relative DRAM addresses
    foreach my $dramAddr_s (0..@{$cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s]}-1)
    {
      # Get name and microcode of parameter in this DRAM cell
      my $paraName_s = $cfg_ph->{CFG_DRAM_LAYOUT}[$idxSig_s][$dramAddr_s];
      my $ucName_s = $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{UCNAME};

      # Properties of parameter
      my $intValue_s;   # Internal value
      my $comment_s;    # Comment
      my $cnvnInfo_s;   # Conversion info
      my $dsetName_s;   # Data set name

      # Additional info about 2nd parameter in a split DRAM cell
      my $comment2_s;   # Comment of 2nd parameter
      my $cnvnInfo2_s;  # Conversion info of 2nd parameter

      # Check if this is a split DRAM cell
      if (defined $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{BYTE})
      {
        # Split DRAM cell => get properties from DRAM_SPLIT hash
        my $dramSplit_ph = $cfg_ph->{DRAM_SPLIT}[$idxSig_s]{$paraName_s};
        $intValue_s = $dramSplit_ph->{INTVAL};
        $comment_s  = $dramSplit_ph->{COMMENT};
        $cnvnInfo_s = $dramSplit_ph->{CNVNINFO};
        $dsetName_s = $dramSplit_ph->{DSETNAME};

        # Separate comments and conversion info of the two parameters
        if ($cnvnInfo_s =~ /(.*) \| (.*)/)
        {
          $cnvnInfo_s  = $1;
          $cnvnInfo2_s = $2;

          $comment_s =~ /(.*) \| (.*)/;
          $comment_s  = $1;
          $comment2_s = $2;
        }
      }
      else
      {
        # Single parameter => get the parameter properties directly
        $intValue_s = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{INTVAL};
        $comment_s  = $cfg_ph->{DEF_PARA}{$paraName_s}{COMMENT};
        $cnvnInfo_s = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{CNVNINFO};
        $dsetName_s = $cfg_ph->{PARA_OUT_DRAM}[$idxSig_s]{$paraName_s}{DSETNAME};
      }

      # Display internal value and DRAM address in hex
      $intValue_s = sprintf("0x%04x", $intValue_s);
      $dramAddr_s = sprintf("0x%02x", $dramAddr_s);

      # Report start of a data set in a separate line (without internal value and conversion)
      if ((defined $dsetName_s) && ($curDset_s ne $dsetName_s))
      {
        $report_s .= sprintf($fmt_s, $dsetName_s, '', $dramAddr_s, $cfg_ph->{DEF_DSET}{$dsetName_s}{COMMENT}, '');
        # Memorize that the start of this data set has been processed
        $curDset_s = $dsetName_s;
      }

      # Report properties of DRAM parameter
      $report_s .= sprintf($fmt_s, $ucName_s, $intValue_s, $dramAddr_s, $comment_s, $cnvnInfo_s);

      # Report comment and conversion info of the 2nd parameter of a split DRAM cell in a separate line
      if (defined $cnvnInfo2_s)
      {
        $report_s .= sprintf($fmt_s, '', '', $dramAddr_s, $comment2_s, $cnvnInfo2_s);
      }
    } # Next DRAM address
    $report_s .= "\n";

    ###########
    # Constants
    ###########

    # Write headlines
    $report_s .= "    Microcode constants\n";
    $report_s .= sprintf($fmt_s, 'NAME', 'VALUE', '', 'COMMENT', 'CONVERSION');

    # Loop through parameters which are used for microcode macros
    foreach my $paraName_s (sort keys %{$cfg_ph->{PARA_OUT_UCMACRO}[$idxSig_s]})
    {
      # Get properties of parameter
      my $intValue_s = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{INTVAL};
      my $comment_s  = $cfg_ph->{DEF_PARA}{$paraName_s}{COMMENT};
      my $cnvn_s     = $cfg_ph->{DEF_PARA}{$paraName_s}{CNVN};
      my $cnvnInfo_s = $cfg_ph->{CFG_PARA}{$paraName_s}[$idxSig_s]{CNVNINFO};

      # Use default value if property is not defined
      $cnvnInfo_s //= '';


      # Display internal value in hex, except for gain value which is string
      if (!((defined $cnvn_s) && ($cnvn_s eq 'cnvn_gain')))
      {
        $intValue_s = sprintf("0x%04x", $intValue_s);
      }

      # Report properties of constant parameter
      $report_s .= sprintf($fmt_s, $paraName_s, $intValue_s, '', $comment_s, $cnvnInfo_s);
    } # Next parameter name
    $report_s .= "\n";
  } # Next signal

  # Remove trailing white spaces
  $report_s =~ s/ +$//gm;

  # Store report string
  $out_ph->{T_REPORT}{REPORT} = $report_s;
}

########################################################################################################################
#
# GenerateMicrocode
#
# This routine generates the push data for the microcode, based on templates stored in the file system. It
# - selects microcode variants
# - replaces all </tags/> with generated microcode or HW configuration
# - makes all jump targets unique across the channel
# - stores the microcode as push data for FscSrv.
#
########################################################################################################################
sub GenerateMicrocode
{
  my $cfg_ph = $_[0];
  my $out_ph = $_[1];

  my %ucode_h;              # Microcode templates (source code from file system)
  my $jumpLabels_pa = [];   # List of jump labels in microcode

  # Loop through all microcode parts
  foreach my $part_s (sort keys %{$cfg_ph->{UCODE_PARTS}})
  {
    # Read in source code
    $ucode_h{$part_s} =
      conf_process::GetFileContent(CPT,
                                   $cfg_ph->{PATH_MYSELF}.'/'.$cfg_ph->{UCODE_PARTS}{$part_s}{FILE});

    # Collect all jump labels
    GetJumpLables($ucode_h{$part_s}, $jumpLabels_pa);
  }

  foreach my $idxSig_s (0..$cfg_ph->{NUM_SIGNALS}-1)
  {
    # Get needed information from HS configuration of this signal
    my $devchseq_s = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{DEVCHSEQ};
    my $seqCh_s    = 'SEQ'.$cfg_ph->{CFG_SIGNAL}[$idxSig_s]{SEQ}.'CH'.$cfg_ph->{CFG_SIGNAL}[$idxSig_s]{CH};
    my $sigName_s  = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{SIGNAME};
    my $lsIdx_s    = $cfg_ph->{CFG_SIGNAL}[$idxSig_s]{LS};
    my %ucodeOut_h;

    # Build the set of variants for this signal
    my $signalVariants_ph = {};
    if (defined $cfg_ph->{CFG_FNCVRNT})
    {
      foreach my $fncVrnt_s (keys %{$cfg_ph->{CFG_FNCVRNT}[$idxSig_s]})
      {
        $signalVariants_ph->{$sigName_s.'_'.$fncVrnt_s} = $cfg_ph->{CFG_FNCVRNT}[$idxSig_s]{$fncVrnt_s};
      }
    }

    # Process all microcode templates
    foreach my $part_s (sort keys %ucode_h)
    {
      # Copy template into string
      my $ucode_s = $ucode_h{$part_s};

      # Replace all </tags/> with generated uCode
      foreach my $name_s (keys %{$out_ph->{UCODE_GEN}})
      {
        $ucode_s =~ s/<\/$name_s\/>/$out_ph->{UCODE_GEN}{$name_s}[$idxSig_s]/g;
      }

      # Select microcode variants
      rba_IoExtFscSrv_Library::SelectVariant (
          \$ucode_s,
          \$ucode_s,
          $signalVariants_ph,
          "# $cfg_ph->{CPT} trying to process ".$part_s." chunk\n");

      # Rename labels
      RenameJumpLabels(\$ucode_s, $jumpLabels_pa, '_'.$idxSig_s);

      # Now do remaining substitutions
      $ucode_s =~ s/\<\/SIGNAME\/\>/$sigName_s/g;
      $ucode_s =~ s/\<\/SIGIDX\/\>/$idxSig_s/g;
      $ucode_s =~ s/\<\/SEQCH\/\>/$seqCh_s/g;
      $ucode_s =~ s/\<\/LSIDX\/\>/$lsIdx_s/g;

      # Push microcode
      $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{$part_s}{CodeString} = $ucode_s;

      if (defined $cfg_ph->{UCODE_PARTS}{$part_s}{ENTRY})
      {
        # Append signal number to entry label and push it
        $cfg_ph->{PUSH_SRV}{Seq_KG}{$devchseq_s}{Code_KG}{$part_s}{CodeEntry} =
          $cfg_ph->{UCODE_PARTS}{$part_s}{ENTRY}.'_'.$idxSig_s;
      }
    } # Next part of microcode
  } # Next signal
}

########################################################################################################################
#
# GetNumFromConfTerm
#
# This routine:
# - checks if the term contains the given prefix and a number and returns the number
# - gives error message if it does not
#
# \param   [0] Configuration hash
#          [1] Input hash
#          [2] Name of the tag in the hash which contains the configuration value
#          [3..n] Valid prefix(es) for the term
#
# \return  Number in conf term without prefix
#
########################################################################################################################
sub GetNumFromConfTerm
{
    # SplitConfTerm will exit, if no valid prefix can be found
    my ($prefix_s, $number_s) = SplitConfTerm(@_);
    return $number_s;
}

########################################################################################################################
#
# SplitConfTerm
#
# This routine
# - splits term in prefix and number e.g. "HS2" in something like "HS" and "2"
# - exits when prefix is not found
#
# \param   [0] Configuration hash
#          [1] Input hash
#          [2] Name of the tag in the hash which contains the configuration value
#          [3..n] Valid prefix(es) for the term
#
# \return  Prefix and number
#
########################################################################################################################
sub SplitConfTerm
{
    my $cfg_ph    = shift;
    my $hash_ph   = shift;
    my $tagname_s = shift;

    # Expected prefixes (for error message)
    my $expected_s = '';

    # Check remaining array entries = prefixes
    $cfg_ph->{EXIT}("# ERROR in SplitConfTerm()\n".
      "# Config error: no prefix given\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (@_ == 0);

    # Loop through valid prefixes (3rd .. n-th parameter)
    foreach my $prefix_s (@_)
    {
      # Return prefix and number if the term contains the prefix
      if ($hash_ph->{$tagname_s}{content} =~ m/^($prefix_s)(\d+)/)
      {
        return($1, $2);
      }

      # Collect expected prefixes for error message
      $expected_s .= ' or ' if ($expected_s ne '');
      $expected_s .= '"'.$prefix_s.'.."';
    }

    # Nothing found -> exit
    $cfg_ph->{EXIT}("# ERROR in SplitConfTerm()\n".
      "# Config error: $tagname_s does not like to be \"$hash_ph->{$tagname_s}{content}\"!\n".
      "# It would rather be something like $expected_s!\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX});
}

########################################################################################################################
#
# GetJumpLables
#
# Extract all jump labels from the given microcode and return them in the given array.
#
# \param   [0] Microcode string
#          [1] Pointer to array of jump labels
#
# \return  -
#
########################################################################################################################
sub GetJumpLables
{
    my $code_s    = $_[0];  # Microcode string
    my $labels_pa = $_[1];  # Pointer to array of jump labels

    # Loop through all lines of microcode
    foreach my $line_s (split(/\n/, $code_s))
    {
        # Add \n (needed for the following regular expression)
        $line_s .= "\n";

        # Remove comments:
        # \*    -> Comment starts with '*'
        # [^*]* -> Comment continues with any character except from '*'
        # [*\n] -> Comment ends with '*' or \n
        $line_s =~ s/\*[^*]*[*\n]//g;

        # Extract jump label
        # ^\s*      -> There might be white spaces in front of the jump label
        # [^\s*:]+  -> White space, '*' and ':' must not occur in the label name
        # :         -> Jump label is terminated by ':'
        if($line_s =~ /^\s*([^\s*:]+):/)
        {
            # Push label name to given array
            push @{$labels_pa}, $1;
        }
    }
}

########################################################################################################################
#
# RenameJumpLabels
#
# Add the given extension to all jump labels in microcode.
#
# \param   [0] Pointer to microcode string
#          [1] Pointer to array of jump labels
#          [2] Extension to be added to the jump labels
#
# \return  -
#
########################################################################################################################
sub RenameJumpLabels
{
    my $code_ps    = $_[0];  # Pointer to microcode string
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

########################################################################################################################
#
# CnvPhysToIntValue
#
# This routine converts the physical value of a parameter into the internal value.
#
# \param   [0]  Configuration hash
#          [1]  Name of the parameter
#          [2]  Physical value
#          [3]  Conversion rule string
#          [4]  1st conversion parameter
#          [5]  2nd conversion parameter
#
# \return  Internal value
#
########################################################################################################################
sub CnvPhysToIntValue
{
  my $cfg_ph       = $_[0];
  my $name_s       = $_[1];
  my $physValue_s  = $_[2];
  my $cnvn_s       = $_[3];
  my $cnvnPara1_s  = $_[4];
  my $cnvnPara2_s  = $_[5];

  # Internal value (= return value)
  my $intValue_s;

  # Use the conversion hash if there is one for the given conversion method
  my $conversion_ph = $cfg_ph->{CNVN_RULES}{uc($cnvn_s)};
  if (defined $conversion_ph)
  {
    # Get internal value from conversion hash
    $intValue_s = $conversion_ph->{PHYS2INT}{$physValue_s};

    # Exit if conversion couldn't provide an internal value
    if (!defined $intValue_s)
    {
      # Generate list of possible physical values
      my $values_s = join ('; ', sort keys %{$conversion_ph->{PHYS2INT}});
      $cfg_ph->{EXIT}("# ERROR in CnvPhysToIntValue()\n".
        "# Invalid value $physValue_s of $name_s!\n".
        "# Possible values are: $values_s\n",
        $cfg_ph->{AAA_CFGSET_SUFFIX});
    }
  }
  elsif ($cnvn_s eq 'cnvn_ns2ticks')
  {
    # Convert ns into system ticks
    $intValue_s = rba_IoExtFscSrv_Library::us2TimerTicks($physValue_s / 1000);
  }
  elsif ($cnvn_s eq 'cnvn_ns2Eoc')
  {
    # Convert ns into timer ticks

    # We need 2 parameters for conversion: EOC-offset and prescaler
    my $eocOfs_s = $cnvnPara1_s;
    my $prsclr_s = $cnvnPara2_s;
    $cfg_ph->{EXIT}("# ERROR in CnvPhysToIntValue()\n".
      "# For cnvn_ns2Eoc conversion the prescaler and the EOC-offset must be defined\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $eocOfs_s || !defined $prsclr_s);

    # First get number of system ticks
    $intValue_s = rba_IoExtFscSrv_Library::us2TimerTicks($physValue_s / 1000);
    # Subtract EOC-offset (runtime correction) and limit the result to 0
    $intValue_s -= $eocOfs_s;
    $intValue_s = 0 if ($intValue_s < 0);
    # Divide by prescaler and round up to next integer value
    $intValue_s = int(($intValue_s + $prsclr_s - 1) / $prsclr_s);
  }
  elsif ($cnvn_s eq 'cnvn_tolr2ns')
  {
    # Convert tolerance into ns

    # We need the prescaler for conversion
    my $prsclr_s = $cnvnPara2_s;
    $cfg_ph->{EXIT}("# ERROR in CnvPhysToIntValue()\n".
      "# For cnvn_tolr2ns conversion the prescaler must be defined\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $prsclr_s);

    # Get the tolerance of 1 timer tick from FscSrv, multiply it by the given tolerance and round the result
    $intValue_s = int(rba_IoExtFscSrv_Library::TicksTolr_ns($prsclr_s) * $physValue_s + 0.5);
  }
  elsif ($cnvn_s eq 'cnvn_mA2DAC' )
  {
    # Convert mA into a DAC value

    # We need 2 parameters for conversion: shunt resistance and amplifier gain
    my $rshunt = $cnvnPara1_s;
    my $gain   = $cnvnPara2_s;
    $cfg_ph->{EXIT}("# ERROR in CnvPhysToIntValue()\n".
      "# For cnvn_mA2DAC conversion the shunt resistance and the ampifier gain must be defined\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $rshunt || !defined $gain);

    # Get the DAC value from FscSrv
    $intValue_s = rba_IoExtFscSrv_Library::Ampere2Dac8Val($physValue_s / 1000, $rshunt, $gain);
  }
  elsif ($cnvn_s eq 'cnvn_tolr2mA')
  {
    # Convert tolerance into mA

    # We need the shunt resistance and the amplifier gain for conversion
    my $rshunt = $cnvnPara1_s;
    my $gain   = $cnvnPara2_s;
    $cfg_ph->{EXIT}("# ERROR in CnvPhysToIntValue()\n".
      "# For cnvn_tolr2mA conversion the shunt resistance and the ampifier gain must be defined\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $rshunt || !defined $gain);

    # Get the tolerance of 1 DAC step from FscSrv, multiply it by the given tolerance and round the result
    $intValue_s = int(rba_IoExtFscSrv_Library::DacTolr_mA($rshunt, $gain) * $physValue_s + 0.5);
  }
  elsif ($cnvn_s eq 'cnvn_mOhm2Ohm')
  {
    # Convert mOhm into Ohm
    $intValue_s = $physValue_s / 1000;
  }
  elsif ($cnvn_s eq 'cnvn_OneToOne')
  {
    # 1:1 conversion
    $intValue_s = $physValue_s;
  }
  elsif ($cnvn_s eq 'cnvn_gain')
  {
    # Convert gain value from Autosar representation into microcode string (e.g. a_5_79 => 5.79)
    $intValue_s = $physValue_s;
    $intValue_s =~ s/a_//;
    $intValue_s =~ s/_/./;
  }
  elsif ($cnvn_s eq 'cnvn_Phys2Reg')
  {
    # As conversion into register values is done within FscSrv, we can't provide a register value here
    $intValue_s = "REG($physValue_s)";
  }
  elsif ($cnvn_s eq 'cnvn_mV2Lvl')
  {
    # As conversion from mV into threshold levels is done within FscSrv, we can't provide an internal value here
    $intValue_s = "LVL($physValue_s)";
  }
  else
  {
    # Unknown conversion method
    $cfg_ph->{EXIT}("# ERROR in CnvPhysToIntValue()\n".
      "# Conversion $cnvn_s of parameter $name_s not yet supported \n",
      $cfg_ph->{AAA_CFGSET_SUFFIX});
  }

  return $intValue_s;
}

########################################################################################################################
#
# CnvIntToPhysValue
#
# This routine converts the internal value of a parameter into the physical value.
#
# \param   [0]  Configuration hash
#          [1]  Name of the parameter
#          [2]  Internal value
#          [3]  Conversion rule string
#          [4]  1st conversion parameter
#          [5]  2nd conversion parameter
#
# \return  Physical value
#
########################################################################################################################
sub CnvIntToPhysValue
{
  my $cfg_ph      = $_[0];
  my $name_s      = $_[1];
  my $intValue_s  = $_[2];
  my $cnvn_s      = $_[3];
  my $cnvnPara1_s = $_[4];
  my $cnvnPara2_s = $_[5];

  # Physical value (= return value)
  my $physValue_s;

  # Use the conversion hash if there is one for the given conversion method
  my $conversion_ph = $cfg_ph->{CNVN_RULES}{uc($cnvn_s)};

  if (defined $conversion_ph)
  {
    # Get physical value from conversion hash
    $physValue_s = $conversion_ph->{INT2PHYS}{$intValue_s};

    # Exit if conversion couldn't provide a physical value
    if (!defined $physValue_s)
    {
      # Generate list of possible internal values
      my $values_s = join ('; ', sort keys %{$conversion_ph->{INT2PHYS}});
      $cfg_ph->{EXIT}("# ERROR in CnvIntToPhysValue()\n".
        "# Invalid value $intValue_s of $name_s!\n".
        "# Possible values are: $values_s\n",
        $cfg_ph->{AAA_CFGSET_SUFFIX});
    }
  }
  elsif ($cnvn_s eq 'cnvn_ns2ticks')
  {
    # Convert system ticks into ns (2 decimal places)
    $physValue_s = sprintf ("%.2f", rba_IoExtFscSrv_Library::TimerTicks2usPreScaler($intValue_s, 1) * 1000);
  }
  elsif ($cnvn_s eq 'cnvn_ns2Eoc')
  {
    # Convert timer ticks into ns

    # We need 2 parameters for conversion: EOC-offset and prescaler
    my $eocOfs_s = $cnvnPara1_s;
    my $prsclr_s = $cnvnPara2_s;
    $cfg_ph->{EXIT}("# ERROR in CnvIntToPhysValue()\n".
      "# For cnvn_ns2Eoc conversion the prescaler and the EOC-offset must be defined\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $cnvnPara1_s || !defined $cnvnPara2_s);

    # First multiply by the prescaler to get system ticks
    $intValue_s *= $prsclr_s;
    # Add the EOC-offset (runtime correction)
    $intValue_s += $eocOfs_s;
    # Convert the system ticks into ns (2 decimal places)
    $physValue_s = sprintf ("%.2f", rba_IoExtFscSrv_Library::TimerTicks2usPreScaler($intValue_s, 1) * 1000);
  }
  elsif ($cnvn_s eq 'cnvn_tolr2ns')
  {
    # Convert tolerance into ns

    # We need the prescaler for conversion
    my $prsclr_s = $cnvnPara2_s;
    $cfg_ph->{EXIT}("# ERROR in CnvIntToPhysValue()\n".
      "# For cnvn_tolr2ns conversion the prescaler must be defined\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $prsclr_s);

    # Divide the given value by the tolerance of 1 timer tick (from FscSrv) and round it to 3 decimal places
    $physValue_s = sprintf("%.3f", $intValue_s / rba_IoExtFscSrv_Library::TicksTolr_ns($prsclr_s));
  }
  elsif ( $cnvn_s eq 'cnvn_mA2DAC')
  {
    # Convert DAC value into mA

    # We need 2 parameters for conversion: shunt resistance and amplifier gain
    my $rshunt = $cnvnPara1_s;
    my $gain   = $cnvnPara2_s;
    $cfg_ph->{EXIT}("# ERROR in CnvIntToPhysValue()\n".
      "# For cnvn_mA2DAC conversion the shunt resistance and the ampifier gain must be defined\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $rshunt || !defined $gain);

    # Get the physical value from FscSrv and display return it in mA with 1 decimal place
    $physValue_s = sprintf ("%.1f", rba_IoExtFscSrv_Library::Dac8Val2Ampere($intValue_s, $rshunt, $gain) * 1000);
  }
  elsif ( $cnvn_s eq 'cnvn_tolr2mA')
  {
    # Convert mA into tolerance

    # We need the shunt resistance and the amplifier gain for conversion
    my $rshunt = $cnvnPara1_s;
    my $gain   = $cnvnPara2_s;
    $cfg_ph->{EXIT}("# ERROR in CnvIntToPhysValue()\n".
      "# For cnvn_tolr2mA conversion the shunt resistance and the ampifier gain must be defined\n",
      $cfg_ph->{AAA_CFGSET_SUFFIX})
      if (!defined $rshunt || !defined $gain);

    # Divide the given value by the tolerance of 1 DAC step (from FscSrv) and round it to 3 decimal places
    $physValue_s = sprintf("%.3f", $intValue_s / rba_IoExtFscSrv_Library::DacTolr_mA($rshunt, $gain));
  }
  elsif ( $cnvn_s eq 'cnvn_mOhm2Ohm')
  {
    # Convert Ohm into mOhm
    $physValue_s = $intValue_s * 1000;
  }
  elsif (($cnvn_s eq 'cnvn_OneToOne') || ($cnvn_s eq 'cnvn_gain'))
  {
    # 1:1 and gain values don't need a conversion
    $physValue_s = $intValue_s;
  }
  elsif (($cnvn_s eq 'cnvn_Phys2Reg') || ($cnvn_s eq 'cnvn_mV2Lvl'))
  {
    # Extract the physical value from the REG() and LVL() string
    $intValue_s =~ /\((.*)\)/;
    $physValue_s = $1;
  }
  else
  {
    # Unknown conversion method
    $cfg_ph->{EXIT}("# ERROR in CnvIntToPhysValue()\n".
      "# Conversion $cnvn_s of parameter $name_s not yet supported \n",
      $cfg_ph->{AAA_CFGSET_SUFFIX});
  }

  return $physValue_s;
}

####################################################################################################
# anonymous function
####################################################################################################
return 1;
