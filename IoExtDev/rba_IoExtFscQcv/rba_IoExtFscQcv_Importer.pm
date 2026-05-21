package rba_IoExtFscQcv_Importer;

use conf_process;
use strict;
use warnings;
use Data::Dumper;


####################################################################################################
#
# ConvertConfigToLocalHash
#
# This routine convertes the configuration into a standardized format and
# stores it in the local hash
#
# \param   [0]  pointer to original configuration
#          [1]  pointer to local configuration
#
####################################################################################################
sub ConvertConfigToLocalHash
{
    my $para_orgConfig_ph   = $_[0];
    my $para_locConfig_ph   = $_[1];
    my $para_report_ph      = $_[2];

    my %temp_h;

    conf_process::Log("Starting rba_IoExtFscQcv_Importer");

    $$para_locConfig_ph{NAME} = $$para_orgConfig_ph{rba_IoExtFscQcv__KEY}{content};

    # import general data
    ###########################################################################
    {
        my $locConfig_general_ph = $$para_locConfig_ph{GENERAL} = {};

        $$locConfig_general_ph{NAME}   = $$para_orgConfig_ph{rba_IoExtFscQcv_General}{rba_IoExtFscQcv_General__KEY}{content};
        $$locConfig_general_ph{ERRDET} = 'STD_OFF';
        $$locConfig_general_ph{ERRDET} = 'STD_ON' 
            if (($$para_orgConfig_ph{rba_IoExtFscQcv_General}{rba_IoExtFscQcv_DevErrorDetect}{content} eq 'true') ||
                ($$para_orgConfig_ph{rba_IoExtFscQcv_General}{rba_IoExtFscQcv_DevErrorDetect}{content} eq '1'));
        $$locConfig_general_ph{VERAPI} = 'STD_OFF';
        $$locConfig_general_ph{VERAPI} = 'STD_ON' 
            if (($$para_orgConfig_ph{rba_IoExtFscQcv_General}{rba_IoExtFscQcv_VersionInfoApi}{content} eq 'true') ||
                ($$para_orgConfig_ph{rba_IoExtFscQcv_General}{rba_IoExtFscQcv_VersionInfoApi}{content} eq '1'));
    }

    # import all config sets
    ###########################################################################
    # loop over all config data sets, sorted for their keys to get same order even though bct is 
    # providing data in different order...
    my $loc_configSetIdx_s = 0;
    foreach my $orgConfig_configSet_ph (sort {$a->{rba_IoExtFscQcv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscQcv_ConfigSet__KEY}{content}} @{$$para_orgConfig_ph{rba_IoExtFscQcv_ConfigSet}})
    {
        # add pointer to new hash to array and get adress
        my $locConfig_configSet_ph = $$para_locConfig_ph{CONFIGSET}[$loc_configSetIdx_s] = {};

        # run the name check
        rba_IoExtFscQcv_Library::ExtractPostBuildSuffix($$orgConfig_configSet_ph{rba_IoExtFscQcv_ConfigSet__KEY}{content});

        # store configSetName
        $$locConfig_configSet_ph{NAME} = $$orgConfig_configSet_ph{rba_IoExtFscQcv_ConfigSet__KEY}{content};

        # loop over all HW config
        if (exists $$orgConfig_configSet_ph{rba_IoExtFscQcv_HwConf})
        {
            my @orgConfig_configSetHwConf_a = @{$$orgConfig_configSet_ph{rba_IoExtFscQcv_HwConf}};
            my $loc_configSetHwConfIdx_s = 0;
            foreach my $orgConfig_configSetHwConf_ph (@orgConfig_configSetHwConf_a)
            {
                my $locConfig_configSetHwConf_ph = $$locConfig_configSet_ph{HWCONF}[$loc_configSetHwConfIdx_s] = {};

                $$locConfig_configSetHwConf_ph{NAME}    = $$orgConfig_configSetHwConf_ph{rba_IoExtFscQcv_HwConf__KEY}{content};

                # loop over all signals
                my @orgConfig_configSetHwConfSig_a = @{$$orgConfig_configSetHwConf_ph{rba_IoExtFscQcv_HwConfSignal}};
                my $loc_configSetHwConfSigIdx_s = 0;
                foreach my $orgConfig_configSetHwConfSig_ph (@orgConfig_configSetHwConfSig_a)
                {
                    my $locConfig_configSetHwConfSig_ph = $$locConfig_configSetHwConf_ph{SIGNAL}[$loc_configSetHwConfSigIdx_s] = {};

                    $$locConfig_configSetHwConfSig_ph{HSFET} = $$orgConfig_configSetHwConfSig_ph{rba_IoExtFscQcv_HwConfSignalHSFet}{content};
                    $$locConfig_configSetHwConfSig_ph{LSFET} = $$orgConfig_configSetHwConfSig_ph{rba_IoExtFscQcv_HwConfSignalLSFet}{content};
                    $$locConfig_configSetHwConfSig_ph{SENSE} = $$orgConfig_configSetHwConfSig_ph{rba_IoExtFscQcv_HwConfSignalSense}{content};
                    $$locConfig_configSetHwConfSig_ph{START} = $$orgConfig_configSetHwConfSig_ph{rba_IoExtFscQcv_HwConfSignalStart}{content};
                    $$locConfig_configSetHwConfSig_ph{STATE} = $$orgConfig_configSetHwConfSig_ph{rba_IoExtFscQcv_HwConfSignalState}{content};
                    $$locConfig_configSetHwConfSig_ph{NAME}  = $$orgConfig_configSetHwConfSig_ph{rba_IoExtFscQcv_HwConfSignal__KEY}{content};

                    $loc_configSetHwConfSigIdx_s++;
                }

                $loc_configSetHwConfIdx_s++;
            }
        }
        else
        {
            # store that this config set has no QCV and leave copy routine
            $$locConfig_configSet_ph{HWCONF}[0]{NAME} = 'noQCV';
            $loc_configSetIdx_s++;
            next;
        }

        # loop over all datasets
        my @orgConfig_configSetDSet_a = @{$$orgConfig_configSet_ph{rba_IoExtFscQcv_DSet}};
        my $loc_configSetDSetIdx_s = 0;
        foreach my $orgConfig_configSetDSet_ph (@orgConfig_configSetDSet_a)
        {
            my $locConfig_configSetDSet_ph = $$locConfig_configSet_ph{DSET}[$loc_configSetDSetIdx_s] = {};

            # store name, callback, header and category
            $$locConfig_configSetDSet_ph{NAME}  = $$orgConfig_configSetDSet_ph{rba_IoExtFscQcv_DSet__KEY}{content};
            $$locConfig_configSetDSet_ph{CAT}   = $$orgConfig_configSetDSet_ph{rba_IoExtFscQcv_DSetCategory}{content};
            $$locConfig_configSetDSet_ph{CB}    = $$orgConfig_configSetDSet_ph{rba_IoExtFscQcv_DSetCallbackFunction}{content}
                if (exists $$orgConfig_configSetDSet_ph{rba_IoExtFscQcv_DSetCallbackFunction});
            $$locConfig_configSetDSet_ph{CBH}   = $$orgConfig_configSetDSet_ph{rba_IoExtFscQcv_DSetCallbackHeaderfile}{content}
                if (exists $$orgConfig_configSetDSet_ph{rba_IoExtFscQcv_DSetCallbackHeaderfile});

            # loop over all para in dataset
            my @orgConfig_configSetDSetPara_a = @{$$orgConfig_configSetDSet_ph{rba_IoExtFscQcv_DSetPara}};
            my $loc_configSetDSetParaIdx_s = 0;
            foreach my $orgConfig_configSetDSetPara_ph (@orgConfig_configSetDSetPara_a)
            {
                my $locConfig_configSetDSetPara_ph = $$locConfig_configSetDSet_ph{PARA}[$loc_configSetDSetParaIdx_s] = {};

                # process para in dataset
                $$locConfig_configSetDSetPara_ph{NAME}     = $$orgConfig_configSetDSetPara_ph{rba_IoExtFscQcv_DSetPara__KEY}{content};
                $$locConfig_configSetDSetPara_ph{VALUEP}   = int($$orgConfig_configSetDSetPara_ph{rba_IoExtFscQcv_DSetParaValue}{content});

                $loc_configSetDSetParaIdx_s++;
            }

            $loc_configSetDSetIdx_s++;
        }

        # process all parameters
        my @orgConfig_configSetPara_a = @{$$orgConfig_configSet_ph{rba_IoExtFscQcv_Para}};
        my $loc_configSetParaIdx_s = 0;
        foreach my $orgConfig_configSetPara_ph (@orgConfig_configSetPara_a)
        {
            my $locConfig_configSetPara_ph = $$locConfig_configSet_ph{PARA}[$loc_configSetParaIdx_s] = {};

            $$locConfig_configSetPara_ph{NAME}    = $$orgConfig_configSetPara_ph{rba_IoExtFscQcv_Para__KEY}{content};
            $$locConfig_configSetPara_ph{VALUEP}  = int($$orgConfig_configSetPara_ph{rba_IoExtFscQcv_ParaValue}{content});
            $$locConfig_configSetPara_ph{CAT}     = $$orgConfig_configSetPara_ph{rba_IoExtFscQcv_ParaCategory}{content};
            $$locConfig_configSetPara_ph{CB}      = $$orgConfig_configSetPara_ph{rba_IoExtFscQcv_ParaCallbackFunction}{content}
                if (exists $$orgConfig_configSetPara_ph{rba_IoExtFscQcv_ParaCallbackFunction});
            $$locConfig_configSetPara_ph{CBH}     = $$orgConfig_configSetPara_ph{rba_IoExtFscQcv_ParaCallbackHeaderfile}{content}
                if (exists $$orgConfig_configSetPara_ph{rba_IoExtFscQcv_ParaCallbackHeaderfile});

            $loc_configSetParaIdx_s++;
        }

        # process current comparator
        {
            my $locConfig_configSetCurrComp_ph = $$locConfig_configSet_ph{CURRCOMP} = {};

            $$orgConfig_configSet_ph{rba_IoExtFscQcv_CurrComp}{rba_IoExtFscQcv_CurrCompGain}{content} =~ s/a_//;  # remove the "a_" from MDG1 specific configuration
            $$orgConfig_configSet_ph{rba_IoExtFscQcv_CurrComp}{rba_IoExtFscQcv_CurrCompGain}{content} =~ s/_/./;  # replace "_" by "."

            $$locConfig_configSetCurrComp_ph{FILTERLEN}     = int($$orgConfig_configSet_ph{rba_IoExtFscQcv_CurrComp}{rba_IoExtFscQcv_CurrCompFilterLen}{content});
            $$locConfig_configSetCurrComp_ph{FILTERTYPE}    = $$orgConfig_configSet_ph{rba_IoExtFscQcv_CurrComp}{rba_IoExtFscQcv_CurrCompFilterType}{content};
            $$locConfig_configSetCurrComp_ph{GAIN}          = $$orgConfig_configSet_ph{rba_IoExtFscQcv_CurrComp}{rba_IoExtFscQcv_CurrCompGain}{content};
            $$locConfig_configSetCurrComp_ph{RES}           = int($$orgConfig_configSet_ph{rba_IoExtFscQcv_CurrComp}{rba_IoExtFscQcv_CurrCompResistance}{content});
            $$locConfig_configSetCurrComp_ph{NAME}          = $$orgConfig_configSet_ph{rba_IoExtFscQcv_CurrComp}{rba_IoExtFscQcv_CurrComp__KEY}{content};
        }

        # loop over all interrupt config
        if (exists $$orgConfig_configSet_ph{rba_IoExtFscQcv_Interrupt})
        {
            my @orgConfig_configSetIsr_a = @{$$orgConfig_configSet_ph{rba_IoExtFscQcv_Interrupt}};
            my $loc_configSetIsrIdx_s = 0;
            foreach my $orgConfig_configSetIsr_ph (@orgConfig_configSetIsr_a)
            {
                my $locConfig_configSetIsr_ph = $$locConfig_configSet_ph{ISR}[$loc_configSetIsrIdx_s] = {};

                $$locConfig_configSetIsr_ph{CB}    = $$orgConfig_configSetIsr_ph{rba_IoExtFscQcv_InterruptCallbackFunction}{content}
                    if (exists $$orgConfig_configSetIsr_ph{rba_IoExtFscQcv_InterruptCallbackFunction});
                $$locConfig_configSetIsr_ph{CBH}   = $$orgConfig_configSetIsr_ph{rba_IoExtFscQcv_InterruptCallbackHeaderfile}{content}
                    if (exists $$orgConfig_configSetIsr_ph{rba_IoExtFscQcv_InterruptCallbackHeaderfile});
                $$locConfig_configSetIsr_ph{NAME}  = $$orgConfig_configSetIsr_ph{rba_IoExtFscQcv_Interrupt__KEY}{content};

                $loc_configSetIsrIdx_s++;
            }
        }

        # process diagnosis selection
        {
            my $locConfig_configSetSel_ph = $$locConfig_configSet_ph{SEL} = {};

            $$locConfig_configSetSel_ph{NAME}       = $$orgConfig_configSet_ph{rba_IoExtFscQcv_Sel}{rba_IoExtFscQcv_Sel__KEY}{content};
            $$locConfig_configSetSel_ph{SELDIAG}    = $$orgConfig_configSet_ph{rba_IoExtFscQcv_Sel}{rba_IoExtFscQcv_SelDiag}{content};
            $$locConfig_configSetSel_ph{SELTAC}     = $$orgConfig_configSet_ph{rba_IoExtFscQcv_Sel}{rba_IoExtFscQcv_SelTac}{content};
        }

        # process acoustics mode
        {
            $$locConfig_configSet_ph{ACMODE}        = uc($$orgConfig_configSet_ph{rba_IoExtFscQcv_AcMode}{content});
        }

        $loc_configSetIdx_s++;
    }

    # import used diagnosis data
    ###########################################################################
    # get the used diag data sets
    foreach my $orgConfig_configSet_ph (sort {$a->{rba_IoExtFscQcv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscQcv_ConfigSet__KEY}{content}} @{$$para_orgConfig_ph{rba_IoExtFscQcv_ConfigSet}})
    {
        next if (not exists $$orgConfig_configSet_ph{rba_IoExtFscQcv_Sel});

        # generate key for the existing selection over all configset
        $temp_h{SELDIAG}{$$orgConfig_configSet_ph{rba_IoExtFscQcv_Sel}{rba_IoExtFscQcv_SelDiag}{content}} = '';
        $temp_h{SELTAC}{$$orgConfig_configSet_ph{rba_IoExtFscQcv_Sel}{rba_IoExtFscQcv_SelTac}{content}} = '';
    }

    # now loop over all diagsets
    my @orgConfig_diagSet_a = @{$$para_orgConfig_ph{rba_IoExtFscQcv_Diag}{rba_IoExtFscQcv_DiagSet}};
    my $loc_diagSetIdx_s = 0;
    foreach my $orgConfig_diagSet_ph (@orgConfig_diagSet_a)
    {
        my $locConfig_diagSet_ph = $$para_locConfig_ph{DIASET}[$loc_diagSetIdx_s] = {};

        # copy only the ones which are actually used
        next if (not exists $temp_h{SELDIAG}{$$orgConfig_diagSet_ph{rba_IoExtFscQcv_DiagSet__KEY}{content}});

        # mark the SELDIAG as found
        $temp_h{SELDIAG}{$$orgConfig_diagSet_ph{rba_IoExtFscQcv_DiagSet__KEY}{content}} = 'true';

        $$locConfig_diagSet_ph{NAME}        = $$orgConfig_diagSet_ph{rba_IoExtFscQcv_DiagSet__KEY}{content};
        $$locConfig_diagSet_ph{PD_ENABLE}   = $$orgConfig_diagSet_ph{rba_IoExtFscQcv_DiagSetPd}{rba_IoExtFscQcv_DiagSetPdEnable}{content};
        $$locConfig_diagSet_ph{PD_MINTIM}   = $$orgConfig_diagSet_ph{rba_IoExtFscQcv_DiagSetPd}{rba_IoExtFscQcv_DiagSetPdFdbkMinTimAct}{content};

        $$locConfig_diagSet_ph{UPDPEROK}    = $$para_orgConfig_ph{rba_IoExtFscQcv_Diag}{rba_IoExtFscQcv_DiagUpdPerOk}{content};
        $$locConfig_diagSet_ph{UPDPERFLT}   = $$para_orgConfig_ph{rba_IoExtFscQcv_Diag}{rba_IoExtFscQcv_DiagUpdPerFlt}{content};

        # loop over all DiagSetAdFdbk
        my @orgConfig_diagSetAdFdbk_a = @{$$orgConfig_diagSet_ph{rba_IoExtFscQcv_DiagSetAd}{rba_IoExtFscQcv_DiagSetAdFdbk}};
        my $loc_diagSetAdFdbkIdx_s = 0;
        foreach my $orgConfig_diagSetAdFdbk_ph (@orgConfig_diagSetAdFdbk_a)
        {
            my $locConfig_configSetAdFdbk_ph = $$locConfig_diagSet_ph{AD_FDBK}[$loc_diagSetAdFdbkIdx_s] = {};

            $$locConfig_configSetAdFdbk_ph{NAME}                = $$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbk__KEY}{content};
            $$locConfig_configSetAdFdbk_ph{DSBLWIN}             = int($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkDsblWin}{content});
            $$locConfig_configSetAdFdbk_ph{FILTERLEN}           = int($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkFilterLen}{content});
            $$locConfig_configSetAdFdbk_ph{FILTERTYPE}          = $$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkFilterType}{content};
            $$locConfig_configSetAdFdbk_ph{THRESVDS}            = int($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkThresVds}{content});
            $$locConfig_configSetAdFdbk_ph{THRESVSRC}           = int($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkThresVsrc}{content})
                if (exists $$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkThresVsrc});
            $$locConfig_configSetAdFdbk_ph{VDSERRTAB_OFFAT}     = 0;
            $$locConfig_configSetAdFdbk_ph{VDSERRTAB_OFFAT}     = 1
                if (($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVdsErrTabOffAT}{content} eq 'true') ||
                    ($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVdsErrTabOffAT}{content} eq '1'));
            $$locConfig_configSetAdFdbk_ph{VDSERRTAB_OFFBT}     = 0;
            $$locConfig_configSetAdFdbk_ph{VDSERRTAB_OFFBT}     = 1
                if (($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVdsErrTabOffBT}{content} eq 'true') ||
                    ($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVdsErrTabOffBT}{content} eq '1'));
            $$locConfig_configSetAdFdbk_ph{VDSERRTAB_ONAT}      = 0;
            $$locConfig_configSetAdFdbk_ph{VDSERRTAB_ONAT}      = 1
                if (($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVdsErrTabOnAT}{content} eq 'true') ||
                    ($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVdsErrTabOnAT}{content} eq '1'));
            $$locConfig_configSetAdFdbk_ph{VDSERRTAB_ONBT}      = 0;
            $$locConfig_configSetAdFdbk_ph{VDSERRTAB_ONBT}      = 1
                if (($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVdsErrTabOnBT}{content} eq 'true') ||
                    ($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVdsErrTabOnBT}{content} eq '1'));
            $$locConfig_configSetAdFdbk_ph{VSRCERRTAB_OFFAT}    = 0;
            $$locConfig_configSetAdFdbk_ph{VSRCERRTAB_OFFAT}    = 1
                if ((exists $$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOffAT})    &&
                    (($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOffAT}{content} eq 'true') ||
                     ($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOffAT}{content} eq '1')));
            $$locConfig_configSetAdFdbk_ph{VSRCERRTAB_OFFBT}    = 0;
            $$locConfig_configSetAdFdbk_ph{VSRCERRTAB_OFFBT}    = 1
                if ((exists $$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOffBT})    &&
                    (($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOffBT}{content} eq 'true') ||
                     ($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOffBT}{content} eq '1')));
            $$locConfig_configSetAdFdbk_ph{VSRCERRTAB_ONAT}     = 0;
            $$locConfig_configSetAdFdbk_ph{VSRCERRTAB_ONAT}     = 1
                if ((exists $$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOnAT}) &&
                    (($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOnAT}{content} eq 'true') ||
                     ($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOnAT}{content} eq '1')));
            $$locConfig_configSetAdFdbk_ph{VSRCERRTAB_ONBT}     = 0;
            $$locConfig_configSetAdFdbk_ph{VSRCERRTAB_ONBT}     = 1
                if ((exists $$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOnBT}) &&
                    (($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOnBT}{content} eq 'true') ||
                     ($$orgConfig_diagSetAdFdbk_ph{rba_IoExtFscQcv_DiagSetAdFdbkVsrcErrTabOnBT}{content} eq '1')));

            $loc_diagSetAdFdbkIdx_s++;
        }

        # loop over all DiagSetPdFdbk
        my @orgConfig_diagSetPdFdbk_a = @{$$orgConfig_diagSet_ph{rba_IoExtFscQcv_DiagSetPd}{rba_IoExtFscQcv_DiagSetPdFdbk}};
        my $loc_diagSetPdFdbkIdx_s = 0;
        foreach my $orgConfig_diagSetPdFdbk_ph (@orgConfig_diagSetPdFdbk_a)
        {
            my $locConfig_configSetPdFdbk_ph = $$locConfig_diagSet_ph{PD_FDBK}[$loc_diagSetPdFdbkIdx_s] = {};

            $$locConfig_configSetPdFdbk_ph{NAME}        = $$orgConfig_diagSetPdFdbk_ph{rba_IoExtFscQcv_DiagSetPdFdbk__KEY}{content};
            $$locConfig_configSetPdFdbk_ph{THRESVDS}    = int($$orgConfig_diagSetPdFdbk_ph{rba_IoExtFscQcv_DiagSetPdFdbkThresVds}{content});
            $$locConfig_configSetPdFdbk_ph{THRESVSRC}   = int($$orgConfig_diagSetPdFdbk_ph{rba_IoExtFscQcv_DiagSetPdFdbkThresVsrc}{content})
                if (exists $$orgConfig_diagSetPdFdbk_ph{rba_IoExtFscQcv_DiagSetPdFdbkThresVsrc});

            $loc_diagSetPdFdbkIdx_s++;
        }

        $loc_diagSetIdx_s++;
    }

    # check that the selected diagSets are found and copied
    foreach my $loc_SelDiag_s (sort(keys(%{$temp_h{SELDIAG}})))
    {
        conf_process::Exit("ERROR: The diagnostic dataset $loc_SelDiag_s is selected, but there is no preset.")
            if ($temp_h{SELDIAG}{$loc_SelDiag_s} ne 'true');
    }

    # now loop over the used tacsets
    my @orgConfig_tacSet_a = @{$$para_orgConfig_ph{rba_IoExtFscQcv_Diag}{rba_IoExtFscQcv_TacSet}};
    my $loc_tacSetIdx_s = 0;
    foreach my $orgConfig_tacSet_ph (@orgConfig_tacSet_a)
    {
        my $locConfig_tacSet_ph = $$para_locConfig_ph{TACSET}[$loc_tacSetIdx_s] = {};

        # copy only the ones which are actually used
        next if (not exists $temp_h{SELTAC}{$$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSet__KEY}{content}});

        # mark the SELTAC as found
        $temp_h{SELTAC}{$$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSet__KEY}{content}} = 'true';

        $$locConfig_tacSet_ph{NAME} = $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSet__KEY}{content};

        # loop over all TacSetFdbk
        my @orgConfig_tacSetFdbk_a = @{$$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetFdbk}};
        my $tacSetFdbkFetIdx_s = 0;
        foreach my $orgConfig_tacSetFdbk_ph (@orgConfig_tacSetFdbk_a)
        {
            my $locConfig_tacSetFdbkFet_ph = $$locConfig_tacSet_ph{FDBK}[$tacSetFdbkFetIdx_s] = {};

            $$locConfig_tacSetFdbkFet_ph{NAME}      = $$orgConfig_tacSetFdbk_ph{rba_IoExtFscQcv_TacSetFdbk__KEY}{content};
            $$locConfig_tacSetFdbkFet_ph{THRESVDS}  = int($$orgConfig_tacSetFdbk_ph{rba_IoExtFscQcv_TacSetFdbkThresVds}{content});
            $$locConfig_tacSetFdbkFet_ph{THRESVSRC} = int($$orgConfig_tacSetFdbk_ph{rba_IoExtFscQcv_TacSetFdbkThresVsrc}{content})
                if (exists $$orgConfig_tacSetFdbk_ph{rba_IoExtFscQcv_TacSetFdbkThresVsrc});

            $tacSetFdbkFetIdx_s++;
        }

        # copy rba_IoExtFscQcv_TacSetSCBat1
        {
            my $locConfig_tacSetSCBat1_ph = $$locConfig_tacSet_ph{SCBAT1} = {};

            $$locConfig_tacSetSCBat1_ph{NAME}               = $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCBat1}{rba_IoExtFscQcv_TacSetSCBat1__KEY}{content};
            $$locConfig_tacSetSCBat1_ph{ACTTIMMAX}          = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCBat1}{rba_IoExtFscQcv_TacSetSCBat1ActTimMax}{content});
            $$locConfig_tacSetSCBat1_ph{CURRISETIMMAXHS}    = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCBat1}{rba_IoExtFscQcv_TacSetSCBat1CurRiseTimMaxHS}{content})
                if (exists $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCBat1}{rba_IoExtFscQcv_TacSetSCBat1CurRiseTimMaxHS});
            $$locConfig_tacSetSCBat1_ph{CURRISETIMMAXLS}    = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCBat1}{rba_IoExtFscQcv_TacSetSCBat1CurRiseTimMaxLS}{content});
            $$locConfig_tacSetSCBat1_ph{CURRISETIMMINHS}    = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCBat1}{rba_IoExtFscQcv_TacSetSCBat1CurRiseTimMinHS}{content})
                if (exists $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCBat1}{rba_IoExtFscQcv_TacSetSCBat1CurRiseTimMinHS});
            $$locConfig_tacSetSCBat1_ph{THRESCURR}          = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCBat1}{rba_IoExtFscQcv_TacSetSCBat1ThresCurr}{content});
        }

        # copy rba_IoExtFscQcv_TacSetSCGnd1
        {
            my $locConfig_tacSetSCGnd1_ph = $$locConfig_tacSet_ph{SCGND1} = {};

            $$locConfig_tacSetSCGnd1_ph{NAME}               = $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd1}{rba_IoExtFscQcv_TacSetSCGnd1__KEY}{content};
            $$locConfig_tacSetSCGnd1_ph{ACTTIMMAX}          = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd1}{rba_IoExtFscQcv_TacSetSCGnd1ActTimMax}{content});
            $$locConfig_tacSetSCGnd1_ph{ACTTIMMIN}          = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd1}{rba_IoExtFscQcv_TacSetSCGnd1ActTimMin}{content});
            $$locConfig_tacSetSCGnd1_ph{VOLTRISTIM}         = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd1}{rba_IoExtFscQcv_TacSetSCGnd1RiseTimMinLS}{content});
            $$locConfig_tacSetSCGnd1_ph{THRESVDSHS}         = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd1}{rba_IoExtFscQcv_TacSetSCGnd1ThresVdsHS}{content})
                if (exists $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd1}{rba_IoExtFscQcv_TacSetSCGnd1ThresVdsHS});
            $$locConfig_tacSetSCGnd1_ph{THRESVDSLS}         = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd1}{rba_IoExtFscQcv_TacSetSCGnd1ThresVdsLS}{content})
                if (exists $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd1}{rba_IoExtFscQcv_TacSetSCGnd1ThresVdsLS});
        }

        # copy rba_IoExtFscQcv_TacSetSCGnd2
        if (exists$$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd2})
        {
            my $locConfig_tacSetSCGnd2_ph = $$locConfig_tacSet_ph{SCGND2} = {};

            $$locConfig_tacSetSCGnd2_ph{NAME}           = $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd2}{rba_IoExtFscQcv_TacSetSCGnd2__KEY}{content};
            $$locConfig_tacSetSCGnd2_ph{DECAYTIMMAXHS}  = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd2}{rba_IoExtFscQcv_TacSetSCGnd2DecayTimMaxHS}{content})
                if (exists $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd2}{rba_IoExtFscQcv_TacSetSCGnd2DecayTimMaxHS});
            $$locConfig_tacSetSCGnd2_ph{MEASTIMMAX}     = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd2}{rba_IoExtFscQcv_TacSetSCGnd2MeasTimMax}{content});
            $$locConfig_tacSetSCGnd2_ph{THRESVSRCHS}    = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd2}{rba_IoExtFscQcv_TacSetSCGnd2ThresVsrcHS}{content})
                if (exists $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCGnd2}{rba_IoExtFscQcv_TacSetSCGnd2ThresVsrcHS});
        }

        # copy rba_IoExtFscQcv_TacSetSCHSLS
        {
            my $locConfig_tacSetSCHSLS_ph = $$locConfig_tacSet_ph{SCHSLS} = {};

            $$locConfig_tacSetSCHSLS_ph{NAME}           = $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCHSLS}{rba_IoExtFscQcv_TacSetSCHSLS__KEY}{content};
            $$locConfig_tacSetSCHSLS_ph{ACTTIMMIN}      = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCHSLS}{rba_IoExtFscQcv_TacSetSCHSLSActTimMin}{content});
            $$locConfig_tacSetSCHSLS_ph{CURRISETIMMAX}  = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCHSLS}{rba_IoExtFscQcv_TacSetSCHSLSCurRiseTimMax}{content});
            $$locConfig_tacSetSCHSLS_ph{THRESCURR}      = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCHSLS}{rba_IoExtFscQcv_TacSetSCHSLSThresCurr}{content});
            $$locConfig_tacSetSCHSLS_ph{THRESVDSHS}     = int($$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCHSLS}{rba_IoExtFscQcv_TacSetSCHSLSThresVdsHS}{content})
                if (exists $$orgConfig_tacSet_ph{rba_IoExtFscQcv_TacSetSCHSLS}{rba_IoExtFscQcv_TacSetSCHSLSThresVdsHS});
        }

        $loc_tacSetIdx_s++;
    }

    # check that the selected tacSets are found and copied
    foreach my $loc_SelTac_s (sort(keys(%{$temp_h{SELTAC}})))
    {
        conf_process::Exit("ERROR: The testactuation dataset $loc_SelTac_s is selected, but there is no preset.")
            if ($temp_h{SELTAC}{$loc_SelTac_s} ne 'true');
    }

}

####################################################################################################
#
# GetMaxNumOfQcv
#
# This function determines the maximal number of QCV per postbuild set.
#
# \param   [0]  pointer to original configuration
#
# \return  maximum number of qcv over all datasets
#
####################################################################################################
sub GetMaxNumOfQcv
{
    my $para_orgConfig_ph   = $_[0];
    my $loc_maxNumSig_s     = 0;

    my @orgConfig_configSet_a = ();
    @orgConfig_configSet_a = @{$$para_orgConfig_ph{rba_IoExtFscQcv_ConfigSet}}
        if (exists $$para_orgConfig_ph{rba_IoExtFscQcv_ConfigSet});
    foreach my $orgConfig_configSet_ph (@orgConfig_configSet_a)
    {
        my $loc_numSig_s = 0;

        # loop over all HW config
        if (exists $$orgConfig_configSet_ph{rba_IoExtFscQcv_HwConf})
        {
            my @orgConfig_configSetHwConf_a = @{$$orgConfig_configSet_ph{rba_IoExtFscQcv_HwConf}};
            foreach my $orgConfig_configSetHwConf_ph (@orgConfig_configSetHwConf_a)
            {
                $loc_numSig_s++ if (exists $$orgConfig_configSetHwConf_ph{rba_IoExtFscQcv_HwConf__KEY});
            }
        }

        $loc_maxNumSig_s = $loc_numSig_s if ($loc_maxNumSig_s < $loc_numSig_s);
    }
    return $loc_maxNumSig_s;
}


#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
    return(1);
}
