package rba_IoExtFscQcv_EcucProc;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use Storable;

####################################################################################################
sub Generate
{
    # storing Path information
    my %para_paths_h =
    (
        'csources'         => $_[1][0],
        'ucode'            => $_[1][0],
        'headers'          => $_[1][1],
        'reports'          => $_[1][6],
        'dumps'            => $_[1][7],
        'scripts'          => $_[2],
    );

    # further parameters
    my $para_flistGenWanted_s    = $_[3];
    my $para_flistGenCSources_pa = $_[4][0];
    my $para_flistGenHeaders_pa  = $_[4][1];

    ################################################################################################
    #                                       P R E P A R E
    #
    #               Checks the configuration data and puts it to an internal structure
    ################################################################################################
    conf_process::Log("Starting rba_IoExtFscQcv_Generate");

    # create working hash
    my %loc_fscqcv_h = ();
    $loc_fscqcv_h{DEFINITION} =
    {
        'DEBUG'             =>  0,    # 0-off, 1-multiple dump files, 2-all
        'CONF_CONTENT'      =>  {   'NORMAL'    =>  {   'PCURH'         =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'current',
                                                                                'SHARE'      => 'PCURL',        # this SHARE tag is only working for NORMAL
                                                                                'SHARE_POS'  => 'high',         # this SHARE_POS tag is only working for NORMAL
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'PCURL'         =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'current',
                                                                                'SHARE'      => 'PCURH',
                                                                                'SHARE_POS'  => 'low',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'HCURH'         =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'current',
                                                                                'SHARE'      => 'HCURL',
                                                                                'SHARE_POS'  => 'high',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'HCURL'         =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'current',
                                                                                'SHARE'      => 'HCURH',
                                                                                'SHARE_POS'  => 'low',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'UPDATE'        => 'variable',
                                                        'METHODE'       => 'locate',
                                                    },
                                    'RECAP'     =>  {   'PWM1HT'        =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'VALUEH_MAX' => ['PARA','PWM1PER'],
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'PWM2HT'        =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'VALUEH_MAX' => ['PARA','PWM2PER'],
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'PWM3HT'        =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'VALUEH_MAX' => ['PARA','PWM3PER'],
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'PSLNGTH'       =>  {   'IMPORTANCE' => 'optional',
                                                                                'UNIT'       => 'time',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'BIMP',
                                                                            },
                                                        'UPDATE'        => 'variable',
                                                        'METHODE'       => 'locate',
                                                    },
                                    'PARA'      =>  {   'PRLNGTH'       =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                #'UPDATE'     => 'any',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'PRSMPL1'       =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                #'UPDATE'     => 'any',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'CURRISEMIN'    =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                #'UPDATE'     => 'any',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'PWM1PER'       =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                #'UPDATE'     => 'any',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'PWM2PER'       =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                #'UPDATE'     => 'any',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'PWM3PER'       =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                #'UPDATE'     => 'any',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'SDLNGTH'       =>  {   'IMPORTANCE' => 'optional',
                                                                                'UNIT'       => 'time',
                                                                                'UPDATE'     => 'variable',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'BIMP',
                                                                            },
                                                        'FWLNGTH'       =>  {   'IMPORTANCE' => 'optional',
                                                                                'UNIT'       => 'time',
                                                                                'UPDATE'     => 'variable',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'BIMP',
                                                                            },
                                                        'ACTDLYLSHS'    =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                #'UPDATE'     => 'any',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'PLNGTH'        =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                #'UPDATE'     => 'any',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'CURRISEMAX'    =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'time',
                                                                                #'UPDATE'     => 'any',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'locate',
                                                                                'TYPEH'      => 'uint16',
                                                                                'TYPEP'      => 'sint32',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'ACT'            => {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'none',
                                                                                'UPDATE'     => 'any',
                                                                                'METHODE'    => 'StartReg',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'SLEWRLS'       =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'translate',
                                                                                'TRANSLATE'  => {   (   300000 =>  0,
                                                                                                        50000  =>  1,
                                                                                                        25000  =>  2,
                                                                                                        12500  =>  3,
                                                                                                    )
                                                                                                },
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'register',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'SLEWRHS'       =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'translate',
                                                                                'TRANSLATE'  => {   (   300000 =>  0,
                                                                                                        50000  =>  1,
                                                                                                        25000  =>  2,
                                                                                                        12500  =>  3,
                                                                                                    )
                                                                                                },
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'register',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                        'DRVENCNTRL'    =>  {   'IMPORTANCE' => 'mandatory',
                                                                                'UNIT'       => 'none',
                                                                                'UPDATE'     => 'constant',
                                                                                'METHODE'    => 'register',
                                                                                'ACMODE'     => 'any',
                                                                            },
                                                    },
                                    },
        'ADDVAR'            =>  {   'CTINTSEQ'      =>  {   'VALUEH'        =>  0,
                                                            'TYPEH'         =>  'uint16',
                                                            'LENGTH'        =>  1,
                                                            'CLASS'         =>  'ADDVAR',
                                                        },
                                    'CTACT'         =>  {   'VALUEH'        =>  0,
                                                            'TYPEH'         =>  'uint16',
                                                            'LENGTH'        =>  1,
                                                            'CLASS'         =>  'ADDVAR',
                                                        },
                                    'CTTST'         =>  {   'VALUEH'        =>  0,
                                                            'TYPEH'         =>  'uint16',
                                                            'LENGTH'        =>  1,
                                                            'CLASS'         =>  'ADDVAR',
                                                        },
                                    'DIAG_STATUS'    => {   'VALUEH'        =>  0,
                                                            'TYPEH'         =>  'uint16',
                                                            'LENGTH'        =>  1,
                                                            'CLASS'         =>  'DIAG',
                                                        },
                                    'DIAG_RESULT1'   => {   'VALUEH'        =>  0,
                                                            'TYPEH'         =>  'uint16',
                                                            'LENGTH'        =>  1,
                                                            'CLASS'         =>  'DIAG',
                                                        },
                                    'DIAG_RESULT2'   => {   'VALUEH'        =>  0,
                                                            'TYPEH'         =>  'uint16',
                                                            'LENGTH'        =>  1,
                                                            'CLASS'         =>  'DIAG',
                                                        },
                                    'DIAG_RESULT3'   => {   'VALUEH'        =>  0,
                                                            'TYPEH'         =>  'uint16',
                                                            'LENGTH'        =>  1,
                                                            'CLASS'         =>  'DIAG',
                                                        },
                            },
        'UC_VARIANTS'       =>  {   'FSCQCV_VARIANT_PREDIAG'        =>  'ENABLE',
                                    'FSCQCV_VARIANT_DEBUG'          =>  'ENABLE',
                                    'FSCQCV_VARIANT_ACTDLYLSHS'     =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_NORMAL'         =>  'ENABLE',
                                    'FSCQCV_VARIANT_RECAP_BIMP'     =>  'ENABLE',
                                    'FSCQCV_VARIANT_RECAP_CSS'      =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_PRLNGTH'      =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_PRSMPL1'      =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_CURRISEMIN'   =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_PWM1PER'      =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_PWM2PER'      =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_PWM3PER'      =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_SDLNGTH'      =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_FWLNGTH'      =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_ACTDLYLSHS'   =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_PLNGTH'       =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_V_CURRISEMAX'   =>  'DISABLE',      # will be altered later
                                    'FSCQCV_VARIANT_SCGND2'         =>  'DISABLE',
                                    'FSCQCV_VARIANT_QCV0'           =>  'DISABLE',
                                    'FSCQCV_VARIANT_QCV1'           =>  'DISABLE',
                                },
    };

    # require all the modules
    RequireAllModules(\%para_paths_h);

    # get the config set and init hash
    $loc_fscqcv_h{CONFDATAORG}    = conf_process::Pop("rba_IoExtFscQcv");
    $loc_fscqcv_h{CONFDATALOCAL}  = {};
    $loc_fscqcv_h{REPORT}         = {};
    $loc_fscqcv_h{TEMP}           = [{}];
    $loc_fscqcv_h{WORK}           = [{}];

    # store the hash content to disk
    StoreHash( $para_paths_h{dumps}."rba_IoExtFscQcv_Dump_Config.pm", \%loc_fscqcv_h )
        if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

    # check if there is a QCV configuration, if not abort
    if (rba_IoExtFscQcv_Importer::GetMaxNumOfQcv($loc_fscqcv_h{CONFDATAORG}) == 0)
    {
        conf_process::Log("Ending rba_IoExtFscQcv_Prepare - nothing to do")
            if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);
    }
    else
    {
        # Transfer the configuration data into the local hash
        ###########################################################################
        rba_IoExtFscQcv_Importer::ConvertConfigToLocalHash( $loc_fscqcv_h{CONFDATAORG},
                                                            $loc_fscqcv_h{CONFDATALOCAL},
                                                            $loc_fscqcv_h{REPORT});
        conf_process::Log("rba_IoExtFscQcv_Prepare step 1") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

        # process the HW configuration to get a hash with
        # [configSet]{device}{channel{sequencer}}{signal}{}
        ###########################################################################
        rba_IoExtFscQcv_Library::CheckConfigHw (    $loc_fscqcv_h{CONFDATALOCAL},
                                                    $loc_fscqcv_h{WORK},
                                                    $loc_fscqcv_h{TEMP},
                                                    $loc_fscqcv_h{REPORT});
        conf_process::Log("rba_IoExtFscQcv_Prepare step 2") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

        # now the actual processing of the QCV in loops of
        # configSet, device, channel, siquencer, signal
        ###########################################################################
        # loop over all configsets
        my @loc_hwConfConfigSet_a = @{$loc_fscqcv_h{TEMP}};
        my $loc_configSetIdx_s = 0;
        foreach my $loc_hwConfConfigSet_ph (@loc_hwConfConfigSet_a)
        {
            # loop over all devices in this configset
            my @loc_hwConfConfigSetDev_a = sort(keys(%{$$loc_hwConfConfigSet_ph{ProcessHwConfig}}));
            my $loc_configSetDevIdx_s = 0;
            foreach my $loc_numDev_s (@loc_hwConfConfigSetDev_a)
            {
                my $loc_hwConfConfigSetDev_ph = $$loc_hwConfConfigSet_ph{ProcessHwConfig}{$loc_numDev_s};

                # loop over all channels on this device
                my @loc_hwConfConfigSetCh_a = sort(keys(%{$loc_hwConfConfigSetDev_ph}));
                my $loc_configSetChIdx_s = 0;
                foreach my $loc_numCh_s (@loc_hwConfConfigSetCh_a)
                {
                    my $loc_hwConfConfigSetDevCh_ph = $$loc_hwConfConfigSetDev_ph{$loc_numCh_s};

                    # loop over all sequencers on this channel
                    my @loc_hwConfConfigSetSeq_a = sort(keys(%{$loc_hwConfConfigSetDevCh_ph}));
                    my $loc_configSetSeqIdx_s = 0;
                    foreach my $loc_numSeq_s (@loc_hwConfConfigSetSeq_a)
                    {
                        my $loc_hwConfConfigSetSeq_ph = $$loc_hwConfConfigSetDevCh_ph{$loc_numSeq_s};
                        my $loc_devChSeq_s = 'DEV'.$loc_numDev_s.'CH'.$loc_numCh_s.'SEQ'.$loc_numSeq_s;

                        # loop over all signals on this sequencer
                        my @loc_hwConfConfigSetSig_a = sort(keys(%{$loc_hwConfConfigSetSeq_ph}));
                        my $loc_configSetSigIdx_s = 0;
                        foreach my $loc_numSig_s (@loc_hwConfConfigSetSig_a)
                        {
                            # there is only one signal allowed per sequencer
                            if ($loc_configSetSigIdx_s > 1)
                            {
                                conf_process::Exit("ERROR: only one signal per channel allowed. " .
                                                   "In configset $loc_configSetIdx_s on the $loc_devChSeq_s has more.");
                            }

                            # init the hash
                            $loc_fscqcv_h{WORK}[$loc_configSetIdx_s]{'QCV'.$loc_numSig_s} = {}
                                if (not exists $loc_fscqcv_h{WORK}[$loc_configSetIdx_s]{'QCV'.$loc_numSig_s});

                            # copy the UC_VARIANTS to signal hash
                            my @loc_ucVariants_a = sort(keys(%{$loc_fscqcv_h{DEFINITION}{UC_VARIANTS}}));
                            foreach my $loc_ucVariants_s (@loc_ucVariants_a)
                            {
                                $loc_fscqcv_h{WORK}[$loc_configSetIdx_s]{'QCV'.$loc_numSig_s}{UC_VARIANTS}{$loc_ucVariants_s} =
                                    $loc_fscqcv_h{DEFINITION}{UC_VARIANTS}{$loc_ucVariants_s};
                            }

                            # check the configuration data
                            #########################################################################
                            # process paramters - same for all QCVs in the same configset
                            rba_IoExtFscQcv_Library::CheckConfigPara (  $loc_fscqcv_h{CONFDATALOCAL},
                                                                        $loc_fscqcv_h{WORK}[$loc_configSetIdx_s],
                                                                        $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CheckConfigPara} = {},
                                                                        $loc_fscqcv_h{REPORT},
                                                                        $loc_configSetIdx_s,
                                                                        $loc_numSig_s,
                                                                        $loc_fscqcv_h{DEFINITION}{CONF_CONTENT});
                            conf_process::Log("rba_IoExtFscQcv_Prepare step 3") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);
                            rba_IoExtFscQcv_Library::CheckConfigDset (  $loc_fscqcv_h{CONFDATALOCAL},
                                                                        $loc_fscqcv_h{WORK}[$loc_configSetIdx_s],
                                                                        $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CheckConfigDset} = {},
                                                                        $loc_fscqcv_h{REPORT},
                                                                        $loc_configSetIdx_s,
                                                                        $loc_devChSeq_s,
                                                                        $loc_numSig_s,
                                                                        $loc_fscqcv_h{DEFINITION}{CONF_CONTENT});
                            conf_process::Log("rba_IoExtFscQcv_Prepare step 4") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                            # create diagnostic information
                            #########################################################################
                            rba_IoExtFscQcv_Library::CheckConfigDiag (  $loc_fscqcv_h{CONFDATALOCAL},
                                                                        $loc_fscqcv_h{WORK}[$loc_configSetIdx_s],
                                                                        $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CheckConfigDiag} = {},
                                                                        $loc_fscqcv_h{REPORT},
                                                                        $loc_configSetIdx_s,
                                                                        $loc_numSig_s);
                            conf_process::Log("rba_IoExtFscQcv_Prepare step 5") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                            # create test actuation information
                            #########################################################################
                            rba_IoExtFscQcv_Library::CheckConfigTac (   $loc_fscqcv_h{CONFDATALOCAL},
                                                                        $loc_fscqcv_h{WORK}[$loc_configSetIdx_s],
                                                                        $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CheckConfigTac} = {},
                                                                        $loc_fscqcv_h{REPORT},
                                                                        $loc_configSetIdx_s,
                                                                        $loc_numSig_s);
                            conf_process::Log("rba_IoExtFscQcv_Prepare step 6") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                            # create RAM and ROM data
                            #########################################################################
                            rba_IoExtFscQcv_Library::UpdVarCalcPrerun ( $loc_fscqcv_h{CONFDATALOCAL},
                                                                        $loc_fscqcv_h{WORK}[$loc_configSetIdx_s],
                                                                        $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{UpdVarCalcPrerun} = {},
                                                                        $loc_fscqcv_h{REPORT},
                                                                        $loc_configSetIdx_s,
                                                                        $loc_numSig_s,
                                                                        $loc_fscqcv_h{DEFINITION}{CONF_CONTENT},
                                                                        $loc_fscqcv_h{DEFINITION}{DAC_ASSIGN},
                                                                        \%para_paths_h);
                            conf_process::Log("rba_IoExtFscQcv_Prepare step 7") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                            # add misc information to the hash
                            #########################################################################
                            rba_IoExtFscQcv_Library::AddMiscInfo      ( $loc_fscqcv_h{CONFDATALOCAL},
                                                                        $loc_fscqcv_h{WORK}[$loc_configSetIdx_s],
                                                                        $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{AddMiscInfo} = {},
                                                                        $loc_fscqcv_h{REPORT},
                                                                        $loc_configSetIdx_s,
                                                                        $loc_numSig_s,
                                                                        $loc_fscqcv_h{DEFINITION}{CONF_CONTENT},
                                                                        $loc_fscqcv_h{DEFINITION}{DAC_ASSIGN},
                                                                        \%para_paths_h);
                            conf_process::Log("rba_IoExtFscQcv_Prepare step 8") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);


                            $loc_configSetSigIdx_s++;
                        }

                        $loc_configSetSeqIdx_s++;
                    }

                    $loc_configSetChIdx_s++;
                }

                $loc_configSetDevIdx_s++;
            }
            $loc_configSetIdx_s++;
        }
    }

    # store the hash content to disk
    StoreHash( $para_paths_h{dumps}."rba_IoExtFscQcv_Dump_Prepare.pm", \%loc_fscqcv_h )
        if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);


    ################################################################################################
    #                                       F O R W A R D
    #
    #                    Generate the µCode and forward information to FscSrv
    ################################################################################################
    conf_process::Log("Starting rba_IoExtFscQcv_Forward") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

    # check if there is a QCV configuration, if not abort
    if (rba_IoExtFscQcv_Importer::GetMaxNumOfQcv($loc_fscqcv_h{CONFDATAORG}) == 0)
    {
        conf_process::Log("Ending rba_IoExtFscQcv_Forward - nothing to do")
            if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);
    }
    else
    {
        # prepare the forward hash to be pushed to rba_IoExtFscSrv_ConfigSet
        $loc_fscqcv_h{FWD} = {};

        #########################################################################
        # PROCESSING THE WORK HASH
        #########################################################################
        # loop over all original configsets
        #########################################################################
        my @loc_configSet_a = @{$loc_fscqcv_h{WORK}};
        my $loc_configSetIdx_s = 0;
        foreach my $loc_workConfigSet_ph (@loc_configSet_a)
        {
            # init the srv forward hash, even though there is no signal
            my $loc_fwd2Srv_ph = rba_IoExtFscQcv_Forward::InitFwd2Srv ( $loc_workConfigSet_ph,
                                                                        $loc_fscqcv_h{FWD},
                                                                        $loc_configSetIdx_s,
                                                                        $loc_fscqcv_h{CONFDATALOCAL}{CONFIGSET}[$loc_configSetIdx_s]);
            conf_process::Log("rba_IoExtFscQcv_Forward step 1") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

            # next one if this config set does not contain a QCV
            if (exists $$loc_workConfigSet_ph{noQCV})
            {
                $loc_configSetIdx_s++;
                next;
            }

            # loop over all signals in this original configset
            #####################################################################
            my @loc_configSetSig_a = sort(keys(%{$loc_workConfigSet_ph}));
            foreach my $loc_configSetSig_s (@loc_configSetSig_a)
            {
                my $loc_configSetSig_ph = $$loc_workConfigSet_ph{$loc_configSetSig_s};
                # PBNAME is not an actual signal, but must be on this layer,
                # because it is valid for multiple signals
                next if ($loc_configSetSig_s =~ /^PBNAME/);

                my $loc_numSig_s = $loc_configSetSig_s;
                   $loc_numSig_s =~ s/QCV//;
                my $loc_devChSeq_s = uc($$loc_configSetSig_ph{HWCONF}{DEVCHSEQ});

                # create and fill sequencer array to forward to srv
                #########################################################################
                # create memory layout
                rba_IoExtFscQcv_MicroCode::CreateMemlay (   $loc_workConfigSet_ph,
                                                            $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CreateMemlay} = {},
                                                            $loc_fscqcv_h{REPORT},
                                                            $loc_configSetIdx_s,
                                                            $loc_devChSeq_s,
                                                            $loc_numSig_s,
                                                            $loc_fscqcv_h{DEFINITION}{ADDVAR},
                                                            $loc_fscqcv_h{DEFINITION}{CONF_CONTENT});
                conf_process::Log("rba_IoExtFscQcv_Forward step 2") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create a new array elements an add the __KEY
                my $loc_configSetSeq_ph =
                rba_IoExtFscQcv_Forward::InitFwdSeq2Srv       ( $loc_workConfigSet_ph,
                                                                $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{InitFwdSeq2Srv} = {},
                                                                $loc_fscqcv_h{REPORT},
                                                                $loc_fwd2Srv_ph,
                                                                $loc_devChSeq_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 3") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create the µCode leadin
                rba_IoExtFscQcv_MicroCode::GenerateLeadin     ( $loc_workConfigSet_ph,
                                                                $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{GenerateLeadin} = {},
                                                                $loc_fscqcv_h{REPORT},
                                                                $loc_configSetSeq_ph,
                                                                \%para_paths_h,
                                                                $loc_configSetIdx_s,
                                                                $loc_devChSeq_s,
                                                                $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 4") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create the µCode main
                rba_IoExtFscQcv_MicroCode::GenerateMain       ( $loc_workConfigSet_ph,
                                                                $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{GenerateMain} = {},
                                                                $loc_fscqcv_h{REPORT},
                                                                $loc_configSetSeq_ph,
                                                                \%para_paths_h,
                                                                $loc_configSetIdx_s,
                                                                $loc_devChSeq_s,
                                                                $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 5") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create the µCode diagnosis interrupt
                rba_IoExtFscQcv_MicroCode::GenerateDiag       ( $loc_workConfigSet_ph,
                                                                $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{GenerateDiag} = {},
                                                                $loc_fscqcv_h{REPORT},
                                                                $loc_configSetSeq_ph,
                                                                \%para_paths_h,
                                                                $loc_configSetIdx_s,
                                                                $loc_devChSeq_s,
                                                                $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 6") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create the µCode software interrupt
                rba_IoExtFscQcv_MicroCode::GenerateSW         ( $loc_workConfigSet_ph,
                                                                $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{GenerateSW} = {},
                                                                $loc_fscqcv_h{REPORT},
                                                                $loc_configSetSeq_ph,
                                                                \%para_paths_h,
                                                                $loc_configSetIdx_s,
                                                                $loc_devChSeq_s,
                                                                $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 7") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create the µCode error interrupt
                rba_IoExtFscQcv_MicroCode::GenerateError      ( $loc_workConfigSet_ph,
                                                                $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{GenerateError} = {},
                                                                $loc_fscqcv_h{REPORT},
                                                                $loc_configSetSeq_ph,
                                                                \%para_paths_h,
                                                                $loc_configSetIdx_s,
                                                                $loc_devChSeq_s,
                                                                $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 8") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create dataset and SPI buffer typedefs
                #####################################################################
                rba_IoExtFscQcv_CCode::CreateTypedef    (   $loc_workConfigSet_ph,
                                                            $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CreateTypedefOpt} = {},
                                                            $loc_fscqcv_h{REPORT},
                                                            $loc_fscqcv_h{DEFINITION}{CONF_CONTENT},
                                                            $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 9") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create RAM variables
                rba_IoExtFscQcv_CCode::CreateVar         (  $loc_workConfigSet_ph,
                                                            $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CreateVar} = {},
                                                            $loc_fscqcv_h{REPORT},
                                                            $loc_fscqcv_h{DEFINITION}{CONF_CONTENT},
                                                            $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 10") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create the detailed DRAM information
                rba_IoExtFscQcv_Forward::FwdSeq2Srv     (   $loc_workConfigSet_ph,
                                                            $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{FwdSeq2Srv} = {},
                                                            $loc_fscqcv_h{REPORT},
                                                            $loc_configSetSeq_ph,
                                                            $loc_devChSeq_s,
                                                            $loc_numSig_s,
                                                            $loc_fscqcv_h{CONFDATALOCAL}{CONFIGSET}[$loc_configSetIdx_s]);
                conf_process::Log("rba_IoExtFscQcv_Forward step 11") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

            }

            $loc_configSetIdx_s++;
        }

        # optimize the work hash
        # this function finds equal configurations and clubbs them together in a s.c. optimized hash,
        # it adds links which actual hash is represented by which optimized hash and vice versa
        rba_IoExtFscQcv_Library::OptimizeHash ( $loc_fscqcv_h{WORK},
                                                $loc_fscqcv_h{WORK_OPT} = []);
        conf_process::Log("rba_IoExtFscQcv_Forward step 12") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);


        #########################################################################
        # again loop over all original configsets for
        # information that can not be optimized
        #########################################################################
        # my @loc_configSet_a = @{$loc_fscqcv_h{WORK}};
        @loc_configSet_a = @{$loc_fscqcv_h{WORK}};
        # my $loc_configSetIdx_s = 0;
        $loc_configSetIdx_s = 0;
        foreach my $loc_workConfigSet_ph (@loc_configSet_a)
        {
            # next one if this config set does not contain a QCV
            if (exists $$loc_workConfigSet_ph{noQCV})
            {
                $loc_configSetIdx_s++;
                next;
            }

            # loop over all signals in this configset
            my @loc_configSetSig_a = sort(keys(%{$loc_workConfigSet_ph}));
            foreach my $loc_configSetSig_s (@loc_configSetSig_a)
            {
                # PBNAME is not an actual signal, but must be on this layer,
                # because it is valid for multiple signals
                next if ($loc_configSetSig_s =~ /^PBNAME/);

                my $loc_numSig_s = $loc_configSetSig_s;
                $loc_numSig_s =~ s/QCV//;

                # create foreign variables, that can not be optimized
                rba_IoExtFscQcv_CCode::CreateVarPost (  $loc_workConfigSet_ph,
                                                        $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CreateVarPost} = {},
                                                        $loc_fscqcv_h{REPORT},
                                                        $loc_fscqcv_h{DEFINITION}{CONF_CONTENT},
                                                        $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 13") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);
            }
            $loc_configSetIdx_s++;
        }

        # compare and merge the work hash => signal hash
        # the merge hash merges the signal orientated data of the work hash to a hash that is valid for
        # all the signals of a postbuild set
        rba_IoExtFscQcv_Library::MergeWork_Signal ( $loc_fscqcv_h{WORK},
                                                    $loc_fscqcv_h{WORK_MERGE} = [],);
        conf_process::Log("rba_IoExtFscQcv_Forward step 14") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

        #########################################################################
        # PROCESSING THE WORK_OPT HASH
        #########################################################################
        # loop over all optimized configsets
        #########################################################################
        my @loc_workOpt_a = @{$loc_fscqcv_h{WORK_OPT}};
        # my $loc_configSetIdx_s = 0;
        $loc_configSetIdx_s = 0;
        foreach my $loc_workOpt_ph (@loc_workOpt_a)
        {
            # next one if this config set does not contain a QCV
            if (exists $$loc_workOpt_ph{noQCV})
            {
                $loc_configSetIdx_s++;
                next;
            }

            # loop over all signals in this optimized configset
            #####################################################################
            my @loc_workOptSig_a = sort(keys(%{$loc_workOpt_ph}));
            foreach my $loc_workOptSig_s (@loc_workOptSig_a)
            {
                # PBNAME is not an actual signal, but must be on this layer,
                # because it is valid for multiple signals
                next if ($loc_workOptSig_s =~ /^PBNAME/);

                my $loc_numSig_s = $loc_workOptSig_s;
                $loc_numSig_s =~ s/QCV//;

                # create lcs dependent variables
                #################################################################
                rba_IoExtFscQcv_CCode::CreateVarOpt       ( $loc_workOpt_ph,
                                                            $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CreateIntFuncOpt} = {},
                                                            $loc_fscqcv_h{REPORT},
                                                            $loc_fscqcv_h{DEFINITION}{CONF_CONTENT},
                                                            $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 15") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

                # create interface function table and functions
                #################################################################
                rba_IoExtFscQcv_CCode::CreateIntFuncOpt   ( $loc_workOpt_ph,
                                                            $loc_fscqcv_h{TEMP}[$loc_configSetIdx_s]{CreateIntFuncOpt} = {},
                                                            $loc_fscqcv_h{REPORT},
                                                            $loc_fscqcv_h{DEFINITION}{CONF_CONTENT},
                                                            $loc_numSig_s);
                conf_process::Log("rba_IoExtFscQcv_Forward step 16") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);
            }

            $loc_configSetIdx_s++;
        }

        # compare and merge the work hash => signal hash
        rba_IoExtFscQcv_Library::MergeWork_Signal ( $loc_fscqcv_h{WORK},
                                                    $loc_fscqcv_h{WORK_MERGE} = [],);
        conf_process::Log("rba_IoExtFscQcv_Forward step 17") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

        # compare and merge the optimized work hash => signal hash
        # this merges the opt merge hash (where all the optimized signals of a pbset are merged) to
        # an overall optimized merged hash (over all pbsets)
        rba_IoExtFscQcv_Library::MergeWork_Signal ( $loc_fscqcv_h{WORK_OPT},
                                                    $loc_fscqcv_h{WORK_OPT_MERGE} = [],);
        conf_process::Log("rba_IoExtFscQcv_Forward step 18") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

        #########################################################################
        # PROCESSING THE WORK_OPT_MERGE HASH
        #########################################################################
        # compare and merge the signal hash => all hash
        rba_IoExtFscQcv_Library::MergeSignal_All  ( $loc_fscqcv_h{WORK_OPT_MERGE},
                                                    $loc_fscqcv_h{WORK_OPT_MERGE_ALL} = {},);
        conf_process::Log("rba_IoExtFscQcv_Forward step 19") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

        #########################################################################
        # PROCESSING THE WORK_OPT_MERGE_ALL HASH
        #########################################################################
        # Forward the signal info to SigFsc
        #########################################################################
        rba_IoExtFscQcv_Forward::FwdSignals2SigFsc( $loc_fscqcv_h{WORK_OPT_MERGE_ALL},
                                                    $loc_fscqcv_h{TEMP}[0]{FwdSignals2SigFsc} = {},
                                                    $loc_fscqcv_h{REPORT},
                                                    $loc_fscqcv_h{FWD});
        conf_process::Log("rba_IoExtFscQcv_Forward step 20") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

        # actually push the information
        my @loc_fwd_a = sort(keys(%{$loc_fscqcv_h{FWD}}));
        foreach my $loc_fwd_s (@loc_fwd_a)
        {
            # check if there is a *__KEY
            if (exists $loc_fscqcv_h{FWD}{$loc_fwd_s}{$loc_fwd_s . '__KEY'})
            {
                # do the push to the component top level
                conf_process::Push ( "rba_IoExtFscQcv",
                                     [$loc_fwd_s],
                                     $loc_fscqcv_h{FWD}{$loc_fwd_s},
                                     "/RB/RBA/$loc_fwd_s/EcucModuleDefs" );
            }
            # there is no key thus it is intended to push the subelement(s)
            else
            {
                # go one level down
                my @loc_fwdSub_a = sort(keys(%{$loc_fscqcv_h{FWD}{$loc_fwd_s}}));
                foreach my $loc_fwdSub_s (@loc_fwdSub_a)
                {
                    # abort if __KEY is not present
                    conf_process::Exit("ERROR: The forward to another component is only supported to be done ".
                                       "to the top layer or one layer below. $loc_fwd_s->$loc_fwdSub_s does not have *__KEY " .
                                       "and is thus supposed to have sub-elements to be pushed which is not supported.")
                        if (not exists $loc_fscqcv_h{FWD}{$loc_fwd_s}{$loc_fwdSub_s}{$loc_fwdSub_s . '__KEY'});

                    # do the actual push
                    conf_process::Push ( "rba_IoExtFscQcv",
                                        [$loc_fwd_s, $loc_fwdSub_s],
                                        $loc_fscqcv_h{FWD}{$loc_fwd_s}{$loc_fwdSub_s},
                                        "/RB/RBA/$loc_fwd_s/EcucModuleDefs" );

                }
            }
        }
    }

    # store the hash content to disk
    StoreHash( $para_paths_h{dumps}."rba_IoExtFscQcv_Dump_Forward.pm", \%loc_fscqcv_h )
        if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);


    ################################################################################################
    #                                      G E N E R A T E
    #
    #                         Generate the normal C-code and header files
    ################################################################################################
    conf_process::Log("Starting rba_IoExtFscQcv_Generate") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

    # check if there is a QCV configuration, if not abort
    if (rba_IoExtFscQcv_Importer::GetMaxNumOfQcv($loc_fscqcv_h{CONFDATAORG}) == 0)
    {
        rba_IoExtFscQcv_CCode::GenerateHEmpty(\%para_paths_h, $loc_fscqcv_h{TEMP}[0]{GenerateH} = {},);
        rba_IoExtFscQcv_CCode::GenerateCEmpty(\%para_paths_h, $loc_fscqcv_h{TEMP}[0]{GenerateC} = {},);
        rba_IoExtFscQcv_CCode::GenerateGetDSetEmpty(\%para_paths_h, $loc_fscqcv_h{TEMP}[0]{GenerateGetDSet} = {},);
        rba_IoExtFscQcv_CCode::GenerateSetDSetEmpty(\%para_paths_h, $loc_fscqcv_h{TEMP}[0]{GenerateSetDSet} = {},);
        conf_process::Log("Ending rba_IoExtFscQcv_Generate - nothing to do") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);
    }
    else
    {
        rba_IoExtFscQcv_CCode::GenerateH  ( $loc_fscqcv_h{WORK},
                                            $loc_fscqcv_h{WORK_MERGE},
                                            $loc_fscqcv_h{WORK_OPT},
                                            $loc_fscqcv_h{WORK_OPT_MERGE},
                                            $loc_fscqcv_h{WORK_OPT_MERGE_ALL},
                                            $loc_fscqcv_h{TEMP}[0]{GenerateH} = {},
                                            $loc_fscqcv_h{REPORT},
                                            $loc_fscqcv_h{CONFDATALOCAL},
                                            \%para_paths_h,
                                            $para_flistGenHeaders_pa );
        conf_process::Log("rba_IoExtFscQcv_Generate step 1") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);

        rba_IoExtFscQcv_CCode::GenerateC  ( $loc_fscqcv_h{WORK},
                                            $loc_fscqcv_h{WORK_MERGE},
                                            $loc_fscqcv_h{WORK_OPT},
                                            $loc_fscqcv_h{WORK_OPT_MERGE},
                                            $loc_fscqcv_h{WORK_OPT_MERGE_ALL},
                                            $loc_fscqcv_h{TEMP}[0]{GenerateC} = {},
                                            $loc_fscqcv_h{REPORT},
                                            $loc_fscqcv_h{CONFDATALOCAL},
                                            \%para_paths_h,
                                            $para_flistGenCSources_pa );
        conf_process::Log("rba_IoExtFscQcv_Generate step 2") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);
        rba_IoExtFscQcv_CCode::GenerateGetDSet( $loc_fscqcv_h{WORK},
                                                $loc_fscqcv_h{WORK_OPT},
                                                $loc_fscqcv_h{WORK_OPT_MERGE},
                                                $loc_fscqcv_h{WORK_OPT_MERGE_ALL},
                                                $loc_fscqcv_h{TEMP}[0]{GenerateGetDSet} = {},
                                                $loc_fscqcv_h{REPORT},
                                                $loc_fscqcv_h{CONFDATALOCAL},
                                                \%para_paths_h,
                                                $para_flistGenCSources_pa );
        conf_process::Log("rba_IoExtFscQcv_Generate step 3") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);
        rba_IoExtFscQcv_CCode::GenerateSetDSet( $loc_fscqcv_h{WORK},
                                                $loc_fscqcv_h{WORK_OPT},
                                                $loc_fscqcv_h{WORK_OPT_MERGE},
                                                $loc_fscqcv_h{WORK_OPT_MERGE_ALL},
                                                $loc_fscqcv_h{TEMP}[0]{GenerateSetDSet} = {},
                                                $loc_fscqcv_h{REPORT},
                                                $loc_fscqcv_h{CONFDATALOCAL},
                                                \%para_paths_h,
                                                $para_flistGenCSources_pa );
        conf_process::Log("rba_IoExtFscQcv_Generate step 4") if ($loc_fscqcv_h{DEFINITION}{DEBUG} == 2);
    }

    # store the hash content to disk
    StoreHash( $para_paths_h{dumps}."rba_IoExtFscQcv_Dump_Generate.pm", \%loc_fscqcv_h )
        if ($loc_fscqcv_h{DEFINITION}{DEBUG} >= 1);

    # Dump the report file
    DumpReport( $para_paths_h{dumps}."rba_IoExtFscQcv_Report.txt", $loc_fscqcv_h{REPORT} );

    # End forward function
    conf_process::Log("End rba_IoExtFscQcv_Generate");
}


####################################################################################################
#
# RequireAllModules
#
# This routine requires all the necessary Srv and Qcv files.
#
# \param   [0]  path
#
####################################################################################################s
sub RequireAllModules
{
    # formal parameters
    my $para_paths_ph   = $_[0];          # file to generate

    # get artefacts as defined in BAMF
    my @loc_GetArtefacts_a = conf_process::GetArtefacts();
    # search for perl libraries in list of artefacts
    foreach my $loc_artefact_s (@loc_GetArtefacts_a)
    {
        if (($loc_artefact_s =~ m/rba_IoExtFscSrv_Library\.pm/)     ||
            ($loc_artefact_s =~ m/rba_IoExtFscSrv_Registers\.pm/)   )
        {
            # -> multiple requires are not a problem if the require is done with the exact same path
            #    (else a redeclaration warning comes up, this may be caused by exchanging a "\" by "/" in the path)
            # -> multiple requires happen if all build actions with this require command are executed on the same
            #    Perl server, this is the typical szenario for a BCT build
            # -> using the same path is ensured as the require *.pm is always done with the path provided
            #    by conf_process::GetArtefacts()
            require($loc_artefact_s);
        }
    }

    # require local files
    require $$para_paths_ph{scripts} . "rba_IoExtFscQcv_Forward.pm";
    require $$para_paths_ph{scripts} . "rba_IoExtFscQcv_Library.pm";
    require $$para_paths_ph{scripts} . "rba_IoExtFscQcv_Importer.pm";
    require $$para_paths_ph{scripts} . "rba_IoExtFscQcv_MicroCode.pm";
    require $$para_paths_ph{scripts} . "rba_IoExtFscQcv_CCode.pm";
}


####################################################################################################
#
# StoreHash
#
# This routine creates a dump of any hash (referenced by pointer $hashToDump_ph)
# and writes it to the file with name $para_file_s.
#
# \param   [0]  dump-file
#          [1]  hash to dump
#
####################################################################################################
sub StoreHash
{
    # formal parameters
    my $para_file_s          = $_[0];        # file to generate
    my $para_hashToDump_ph   = $_[1];

    # local parameters
    my $loc_content_s;
    my $loc_dump;
    my $loc_openMode_s = ">"; #write to an empty file

    # configuration variables
    local $Data::Dumper::Purity = 1;    # Controls the degree to which the output can be evaled to
                                        # recreate the supplied reference structures. Setting it to
                                        # 1 will output additional perl statements that will correctly
                                        # recreate nested references. The default is 0.
    local $Data::Dumper::Deepcopy = 1;  # Can be set to a boolean value to enable deep copies of structures.
                                        # Cross-referencing will then only be done when absolutely essential
                                        # (i.e., to break reference cycles). Default is 0.

    open (FILE, $loc_openMode_s . $para_file_s) or conf_process::Exit("Can´t create dump file $para_file_s");
    $loc_dump = Data::Dumper->new([\%{$para_hashToDump_ph}]);
    $loc_dump->Sortkeys(1);
    $loc_dump->Indent(3);
    $loc_content_s = $loc_dump->Dump;
    print FILE $loc_content_s;
    close FILE;
}


####################################################################################################
#
#  Generates report file
#
#  $_[0]: pointer to the output string
#  $_[1]: pointer to the report hash
#
####################################################################################################
sub DumpReport
{
    # parameters
    my $para_dumpFile   = $_[0];
    my $para_report_ph   = $_[1];

    # local variables
    my $loc_outputText_s = "";
    my @loc_tab_a = (0, 30, 60, 100);


    # headline
    $loc_outputText_s .= " F S C Q C V   R E P O R T   F I L E \n";
    $loc_outputText_s .= "=====================================\n\n";

    # loop over all ADCs
    my @level0_a    = sort(keys(%{$para_report_ph}));
    foreach my $loc_level0_s (@level0_a)
    {
        # loop level 1
        my @loc_level1_a    = sort(keys(%{$$para_report_ph{$loc_level0_s}}));
        foreach my $loc_level1_s (@loc_level1_a)
        {
            #output headline
            $loc_outputText_s .= " " . $loc_level1_s . " FOR " . $loc_level0_s . "\n";
            $loc_outputText_s .= "+" . "-" x($loc_tab_a[1] - 2);
            $loc_outputText_s .= "+" . "-" x($loc_tab_a[2] - $loc_tab_a[1] - 1);
            $loc_outputText_s .= "+" . "-" x($loc_tab_a[3] - $loc_tab_a[2] - 1) . "+\n";

            # loop over all triggers
            my @loc_level2_a = sort(keys(%{$$para_report_ph{$loc_level0_s}{$loc_level1_s}}));
            foreach my $loc_level2_s (@loc_level2_a)
            {
                $loc_outputText_s .= "|" . $loc_level2_s;
                my $loc_offset_s = length($loc_level2_s);

                #loop over all data
                my @loc_level3_a = sort(keys(%{$$para_report_ph{$loc_level0_s}{$loc_level1_s}{$loc_level2_s}}));
                foreach my $loc_level3_s (@loc_level3_a)
                {
                    $loc_outputText_s .= "|" if ($loc_offset_s == 0);
                    $loc_outputText_s .= " " x ($loc_tab_a[1] - $loc_offset_s - 2);
                    $loc_outputText_s .= "|" . $loc_level3_s;
                    $loc_outputText_s .= " " x ($loc_tab_a[2] - $loc_tab_a[1] - length($loc_level3_s) - 1);
                    $loc_outputText_s .= "|" . $$para_report_ph{$loc_level0_s}{$loc_level1_s}{$loc_level2_s}{$loc_level3_s};
                    $loc_outputText_s .= " " x($loc_tab_a[3] - $loc_tab_a[2] - length($$para_report_ph{$loc_level0_s}{$loc_level1_s}{$loc_level2_s}{$loc_level3_s}) - 1);
                    $loc_outputText_s .= "|\n";
                    $loc_offset_s = 0;
                }
                $loc_outputText_s .= "+" . "-" x($loc_tab_a[1] - 2);
                $loc_outputText_s .= "+" . "-" x($loc_tab_a[2] - $loc_tab_a[1] - 1);
                $loc_outputText_s .= "+" . "-" x($loc_tab_a[3] - $loc_tab_a[2] - 1) . "+\n";
            }
            $loc_outputText_s .= "\n";
        }
        $loc_outputText_s .= "=" x($loc_tab_a[3]) . "\n";
        $loc_outputText_s .= "=" x($loc_tab_a[3]) . "\n";
        $loc_outputText_s .= "=" x($loc_tab_a[3]) . "\n\n";
    }

    # write back the content of the report file
    conf_process::GenerateFile ($para_dumpFile, $loc_outputText_s);
}


#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
    return(1);
}

