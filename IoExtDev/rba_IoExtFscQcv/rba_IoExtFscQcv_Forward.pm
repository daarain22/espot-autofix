package rba_IoExtFscQcv_Forward;

use conf_process;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
#
# InitFwd2Srv
#
# This routine initializes the forward for rba_IoExtFscSrv
#
# \param    [0] pointer to working hash
# \param    [1] pointer to forward hash
# \param    [2] config set index
# \param    [3] pointer to local config
#
####################################################################################################
sub InitFwd2Srv
{
    # my $para_work_ph        = $_[0];
    my $para_fwd_ph         = $_[1];
    # my $para_configSetIdx_s = $_[2];
    my $para_locConfig_ph   = $_[3];

    # get the PBNAME of the first signal
    my $loc_configSetName_s = $$para_locConfig_ph{NAME};
    $loc_configSetName_s =~ s/FscQcv/FscSrv/;

    # prepare the forward hash to be pushed to rba_IoExtFscSrv_ConfigSet
    $$para_fwd_ph{rba_IoExtFscSrv}{rba_IoExtFscSrv__KEY} = { content => 'rba_IoExtFscSrv'};
    my $loc_arrayLength_s = push (@{$$para_fwd_ph{rba_IoExtFscSrv}{rba_IoExtFscSrv_ConfigSet}}, {},);
    my $loc_fwdSrv_ph = $$para_fwd_ph{rba_IoExtFscSrv}{rba_IoExtFscSrv_ConfigSet}[($loc_arrayLength_s - 1)] =
        {
            'rba_IoExtFscSrv_ConfigSet__KEY'    => { content => $loc_configSetName_s },
            'FileRef'                           => 'rba_IoExtFscQcv_Forward.pm',
            'Module'                            => 'rba_IoExtFscQcv'
        };

    return $loc_fwdSrv_ph;
}
####################################################################################################
#
# InitFwd2Sig
#
# This routine initializes the hash to be pushed to SigFsc
#
# \param    [0] pointer to forward hash
#
####################################################################################################
sub InitFwd2Sig
{
    my $para_fwd_ph         = $_[0];

    # setup the forward struct for SigFsc
    $$para_fwd_ph{rba_IoSigFsc} =
    {(  'rba_IoSigFsc_Subcmp'       =>
        {
            'rba_IoSigFsc_Subcmp__KEY'  => {content => 'rba_IoExtFscQcv'},
            # 'rba_IoSigFsc_Define'       => [],
            'rba_IoSigFsc_Signal'       => [],
            'FileRef'                   => 'rba_IoExtFscQcv_Forward.pm',
            'Module'                    => 'rba_IoExtFscQcv',
        }
    )};
}

####################################################################################################
####################################################################################################
#
# InitFwdSeq2Srv
#
# This routine initializes the forward hash to the Srv for rba_IoExtFscSrv_Seq
#
# \param    [0] pointer to working hash
# \param    [1] pointer to temp hash
# \param    [2] pointer to report hash
# \param    [3] pointer to forward hash
# \param    [4] deviceChannelSequencer
#
####################################################################################################
sub InitFwdSeq2Srv
{
    # my $para_work_ph        = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwd_ph         = $_[3];
    my $para_devChSeq_s     = $_[4];

    $$para_fwd_ph{rba_IoExtFscSrv_Seq} = [] if (not exists $$para_fwd_ph{rba_IoExtFscSrv_Seq});
    my $loc_arrayLength_s = push (@{$$para_fwd_ph{rba_IoExtFscSrv_Seq}}, {},);
    my $loc_fwdSeq_ph = $$para_fwd_ph{rba_IoExtFscSrv_Seq}[($loc_arrayLength_s - 1)] =
        {   'rba_IoExtFscSrv_Seq__KEY'  => { content => $para_devChSeq_s },
            'FileRef'                   => 'rba_IoExtFscQcv_Forward.pm',
            'Module'                    => 'rba_IoExtFscQcv'
        };

    return $loc_fwdSeq_ph;
}

####################################################################################################
#
# FwdSeqMisc2Srv
#
# This routine creates and forward the Misc information to the FscSrv
#
# \param    [0] pointer to working hash
# \param    [1] pointer to temp hash
# \param    [2] pointer to report hash
# \param    [3] pointer to forward hash
# \param    [4] DEVxCHySEQz
# \param    [5] signal index
# \param    [6] pointer to local config
#
####################################################################################################s
sub FwdSeq2Srv
{
    my $para_work_ph        = $_[0];
    my $para_temp_ph        = $_[1];
    my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_devChSeq_s     = $_[4];
    my $para_numSig_s       = $_[5];
    my $para_locConfig_ph   = $_[6];

    FwdSeqMisc2Srv($para_work_ph, $para_temp_ph, $para_report_ph, $para_fwdSeq_ph, $para_devChSeq_s, $para_numSig_s);
    FwdSeqCurrComp2Srv($para_work_ph, $para_temp_ph, $para_report_ph, $para_fwdSeq_ph, $para_devChSeq_s, $para_numSig_s);
    FwdSeqDramBlock2Srv($para_work_ph, $para_temp_ph, $para_report_ph, $para_fwdSeq_ph, $para_devChSeq_s, $para_numSig_s);
    FwdSeqPreDriver2Srv($para_work_ph, $para_temp_ph, $para_report_ph, $para_fwdSeq_ph, $para_devChSeq_s, $para_numSig_s);
    FwdSeqInt2Srv($para_work_ph, $para_temp_ph, $para_report_ph, $para_fwdSeq_ph, $para_devChSeq_s, $para_numSig_s, $para_locConfig_ph);
    FwdSeqFlag2Srv($para_work_ph, $para_temp_ph, $para_report_ph, $para_fwdSeq_ph, $para_devChSeq_s, $para_numSig_s);
    FwdSeqMethod2Srv($para_work_ph, $para_temp_ph, $para_report_ph, $para_fwdSeq_ph, $para_devChSeq_s, $para_numSig_s);
}

####################################################################################################
#
# FwdSeqMisc2Srv
#
# This routine creates and forward the Misc information to the FscSrv
#
# \param    [0] pointer to working hash
# \param    [1] pointer to temp hash
# \param    [2] pointer to report hash
# \param    [3] pointer to forward hash
# \param    [4] DEVxCHySEQz
# \param    [5] signal index
#
####################################################################################################s
sub FwdSeqMisc2Srv
{
    # my $para_work_ph        = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    # my $para_devChSeq_s     = $_[4];
    my $para_numSig_s       = $_[5];

    $$para_fwdSeq_ph{rba_IoExtFscSrv_Cnt3Pre}           = {content => 1};
    $$para_fwdSeq_ph{rba_IoExtFscSrv_Cnt4Pre}           = {content => 1};
    $$para_fwdSeq_ph{rba_IoExtFscSrv_DacOffCompPre}     = {content => 72};
    $$para_fwdSeq_ph{rba_IoExtFscSrv_DacSettlingTime}   = {content => 2334};
    $$para_fwdSeq_ph{rba_IoExtFscSrv_Diag}              = {content => 'QCV' . $para_numSig_s . '_DIAG'};
    $$para_fwdSeq_ph{rba_IoExtFscSrv_RegControlSplit}   = {content => 'enable'};
    $$para_fwdSeq_ph{rba_IoExtFscSrv_RegErrReset}       = {content => 'reset'};
    $$para_fwdSeq_ph{rba_IoExtFscSrv_RegStatusReset}    = {content => 'reset'};
    $$para_fwdSeq_ph{rba_IoExtFscSrv_RegControlSplit}   = {content => 'enable'};
    $$para_fwdSeq_ph{rba_IoExtFscSrv_Signal}            = [{content => 'QCV' . $para_numSig_s}];
    $$para_fwdSeq_ph{rba_IoExtFscSrv_SmartStart}        = {content => 'enable'};
    # $$para_fwdSeq_ph{Module}                            = 'rba_IoExtFscQcv';
}

####################################################################################################
#
# FwdSeqCurrComp2Srv
#
# This routine creates and forward the current comparator information to the FscSrv
#
# \param    [0] pointer to working hash
# \param    [1] pointer to temp hash
# \param    [2] pointer to report hash
# \param    [3] pointer to forward hash
# \param    [4] DEVxCHySEQz
# \param    [5] signal index
#
####################################################################################################s
sub FwdSeqCurrComp2Srv
{
    my $para_work_ph        = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_devChSeq_s     = $_[4];
    my $para_numSig_s       = $_[5];

    my $loc_CurrCompGain_s = $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{GAIN}{VALUEP};
    $loc_CurrCompGain_s =~ s/\./_/;
    $loc_CurrCompGain_s = 'a_' . $loc_CurrCompGain_s;

    my %loc_fwdSeqCurrComp_h =
    (
        'rba_IoExtFscSrv_CurrComp__KEY'         => {content => $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{DAC}{VALUEP}},
        'rba_IoExtFscSrv_CurrCompFilterLen'     => {content => $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{FILTERLEN}{VALUEP}},
        'rba_IoExtFscSrv_CurrCompFilterType'    => {content => $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{FILTERTYPE}{VALUEP}},
        'rba_IoExtFscSrv_CurrCompGain'          => {content => $loc_CurrCompGain_s},
        'rba_IoExtFscSrv_CurrCompResistance'    => {content => $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{RESISTOR}{VALUEP}},
        # 'rba_IoExtFscSrv_CurrCompValue'         => {content => },
        'Module'                                => 'rba_IoExtFscQcv',
    );
    push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_CurrComp}}, \%loc_fwdSeqCurrComp_h);

}

####################################################################################################
#
# FwdSeqDramBlock2Srv
#
# This routine creates and forward the DRAM information to the FscSrv
#
# \param    [0] pointer to working hash
# \param    [1] pointer to temp hash
# \param    [2] pointer to report hash
# \param    [3] pointer to forward hash
# \param    [4] DEVxCHySEQz
# \param    [5] signal index
#
####################################################################################################s
sub FwdSeqDramBlock2Srv
{
    my $para_work_ph        = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_devChSeq_s     = $_[4];
    my $para_numSig_s       = $_[5];

    my @loc_fwdSeqDramBlockWord_a;
    my @loc_workMemlay_a = @{$$para_work_ph{'QCV'.$para_numSig_s}{MEMLAY}};
    my $loc_workMemlayIdx_s = 0;
    foreach my $loc_workMemlay_ph (@loc_workMemlay_a)
    {
        my ($loc_dramName_s, $loc_dramDesc_s, $loc_dramIntVal_s, $loc_dramPhysVal_s,
            $loc_dramConvMethod_s, $loc_dramClass_s);
        my %loc_convParameter_h;

        # process depending on type of data
        if ($$loc_workMemlay_ph{TYPE} eq 'NORMAL')
        {
            # extract the names
            $$loc_workMemlay_ph{NAME} =~ /([a-zA-Z]+)_([a-zA-Z]+)/;
            my $loc_nameH_s = $1;
            my $loc_nameL_s = $2;

            $loc_dramClass_s            = 'parameter';
            $loc_dramConvMethod_s       = 'mA2Dac8Val';
            $loc_dramDesc_s             = 'dataset: current level for NORMAL mode';
            $loc_dramIntVal_s           = ($$para_work_ph{'QCV'.$para_numSig_s}{NORMAL}{PARA}{$loc_nameH_s}{VALUEH} << 8) +
                                          $$para_work_ph{'QCV'.$para_numSig_s}{NORMAL}{PARA}{$loc_nameL_s}{VALUEH};
            $loc_dramName_s             = uc ($loc_nameH_s) . '_' . uc ($loc_nameL_s);
            # $loc_dramNameAlias_s        = uc ($loc_nameH_s) . '_' . uc ($loc_nameL_s);
            $loc_dramPhysVal_s          = $$para_work_ph{'QCV'.$para_numSig_s}{NORMAL}{PARA}{$loc_nameH_s}{VALUEP}.'/'.
                                          $$para_work_ph{'QCV'.$para_numSig_s}{NORMAL}{PARA}{$loc_nameL_s}{VALUEP};
            $loc_convParameter_h{shunt} = $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{RESISTOR}{VALUEP};
            $loc_convParameter_h{gain}  = $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{GAIN}{VALUEP} * 1000;
        }
        elsif ($$loc_workMemlay_ph{TYPE} eq 'RECAP')
        {
            $loc_dramClass_s            = 'parameter';
            $loc_dramConvMethod_s       = 'nS2Ticks';
            $loc_dramDesc_s             = 'dataset: timings for RECAP mode';
            $loc_dramIntVal_s           = $$para_work_ph{'QCV'.$para_numSig_s}{RECAP}{PARA}{$$loc_workMemlay_ph{NAME}}{VALUEH};
            $loc_dramName_s             = uc ($$loc_workMemlay_ph{NAME});
            # $loc_dramNameAlias_s        = uc ($$loc_workMemlay_ph{NAME});
            $loc_dramPhysVal_s          = $$para_work_ph{'QCV'.$para_numSig_s}{RECAP}{PARA}{$$loc_workMemlay_ph{NAME}}{VALUEP};
        }
        elsif ($$loc_workMemlay_ph{TYPE} eq 'PARA')
        {
            $loc_dramClass_s            = 'parameter';
            $loc_dramConvMethod_s       = 'nS2Ticks';
            $loc_dramDesc_s             = 'parameters';
            $loc_dramIntVal_s           = $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{$$loc_workMemlay_ph{NAME}}{VALUEH};
            $loc_dramName_s             = uc ($$loc_workMemlay_ph{NAME});
            # $loc_dramNameAlias_s        = uc ($$loc_workMemlay_ph{NAME});
            $loc_dramPhysVal_s          = $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{$$loc_workMemlay_ph{NAME}}{VALUEP};
        }
        elsif ($$loc_workMemlay_ph{TYPE} eq 'ADDVAR')
        {
            $loc_dramClass_s            = 'protected';
            $loc_dramConvMethod_s       = 'one2one';
            $loc_dramDesc_s             = 'additional variables';
            $loc_dramIntVal_s           = '0';
            $loc_dramName_s             = uc ($$loc_workMemlay_ph{NAME});
            # $loc_dramNameAlias_s        = uc ($$loc_workMemlay_ph{NAME});
            $loc_dramPhysVal_s          = '0';
        }
        elsif ($$loc_workMemlay_ph{TYPE} eq 'DIAG')
        {
            $loc_dramClass_s            = 'protected';
            $loc_dramConvMethod_s       = 'one2one';
            $loc_dramDesc_s             = 'diagnosis raw data';
            $loc_dramIntVal_s           = '0';
            $loc_dramName_s             = uc ($$loc_workMemlay_ph{NAME});
            # $loc_dramNameAlias_s        = uc ($$loc_workMemlay_ph{NAME});
            $loc_dramPhysVal_s          = '0';

        }

        # build the dramblock hash
        my %loc_fwdSeqDramBlockWord_a_h =
        (
            'rba_IoExtFscSrv_DramBlockWord__KEY'            => {content => 'o_' . $loc_workMemlayIdx_s},
            'rba_IoExtFscSrv_DramBlockWordClass'            => {content => $loc_dramClass_s},
            'rba_IoExtFscSrv_DramBlockWordDesc'             => {content => $loc_dramDesc_s},
            'rba_IoExtFscSrv_DramBlockWordIntVal'           => {content => $loc_dramIntVal_s},
            'rba_IoExtFscSrv_DramBlockWordName'             => {content => $loc_dramName_s},
            'rba_IoExtFscSrv_DramBlockWordPhyVal'           => {content => $loc_dramPhysVal_s},
            'rba_IoExtFscSrv_DramBlockWordConvMethod'       => {content => $loc_dramConvMethod_s},
        );

        # build the array of ConvParameter
        if (scalar(keys(%loc_convParameter_h)))
        {
            my @loc_convParameter_a;
            foreach my $loc_convParameter_s(sort(keys(%loc_convParameter_h)))
            {
                my $loc_convParameterValue_s = $loc_convParameter_h{$loc_convParameter_s};

                push(@loc_convParameter_a, {'rba_IoExtFscSrv_DramBlockWordConvParameter__KEY' => {content => $loc_convParameter_s},
                                            'rba_IoExtFscSrv_DramBlockWordConvParameterValue' => {content => $loc_convParameterValue_s}}
                    );
            }

            # add the ConvParamter element if existing
            $loc_fwdSeqDramBlockWord_a_h{rba_IoExtFscSrv_DramBlockWordConvParameter} = \@loc_convParameter_a;
        }

        # finally push it to the DramBlockWord array
        push(@loc_fwdSeqDramBlockWord_a, \%loc_fwdSeqDramBlockWord_a_h);

        $loc_workMemlayIdx_s++;
    }

    my %loc_fwdSeqDramBlock_h =
    (
        'rba_IoExtFscSrv_DramBlock__KEY'    => {content => 'QCV'},
        'rba_IoExtFscSrv_DramBlockDesc'     => {content => 'QCV'.$para_numSig_s . ' on ' . $para_devChSeq_s},
        'rba_IoExtFscSrv_DramBlockWord'     => \@loc_fwdSeqDramBlockWord_a,
        'Module'                            => 'rba_IoExtFscQcv',
    );
    push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_DramBlock}}, \%loc_fwdSeqDramBlock_h);
}

####################################################################################################
#
# FwdSeqPreDriver2Srv
#
# This routine creates and forward the predriver information to the FscSrv
#
# \param    [0] pointer to working hash
# \param    [1] pointer to temp hash
# \param    [2] pointer to report hash
# \param    [3] pointer to forward hash
# \param    [4] DEVxCHySEQz
# \param    [5] signal index
#
####################################################################################################s
sub FwdSeqPreDriver2Srv
{
    my $para_work_ph        = $_[0];
    my $para_temp_ph        = $_[1];
    my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_devChSeq_s     = $_[4];
    my $para_numSig_s       = $_[5];

    # process QCV HS driver
    my %loc_fwdSeqDriverHS_h =
    (
        'rba_IoExtFscSrv_Driver__KEY'                       => {content => uc($$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{HSFET})},
        'rba_IoExtFscSrv_DriverBias'                        => {content => 'weak'},
        'rba_IoExtFscSrv_DriverDesc'                        => {content => "autodiag config for Qcv$para_numSig_s"},
        'rba_IoExtFscSrv_DriverDiagDsblWin'                 => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{DSBLWIN}{VALUEP}},
        'rba_IoExtFscSrv_DriverDiagFilterLength'            => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{FILTERLEN}{VALUEP}},
        'rba_IoExtFscSrv_DriverDiagFilterType'              => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{FILTERTYPE}{VALUEP}},
        'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOffAT' => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{VDSERRTAB}{OffAT}},
        'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOffBT' => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{VDSERRTAB}{OffBT}},
        'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOnAT'  => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{VDSERRTAB}{OnAT}},
        'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOnBT'  => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{VDSERRTAB}{OnBT}},
        'rba_IoExtFscSrv_DriverDrvEnSensitivity'            => {content => $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{DRVENCNTRL}{VALUE}},
        # 'rba_IoExtFscSrv_DriverFw'                          => {content => },
        # 'rba_IoExtFscSrv_DriverFwDeadTime'                  => {content => },
        'rba_IoExtFscSrv_DriverGroundRef'                   => {content => uc($$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{LSFET})},
        'rba_IoExtFscSrv_DriverInvert'                      => {content => 'no'},
        'rba_IoExtFscSrv_DriverRouting'                     => {content => 'sequencer'},
        'rba_IoExtFscSrv_DriverSlewFalling'                 => {content => 'e_' . $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{SLEWRHS}{VALUEP}},
        'rba_IoExtFscSrv_DriverSlewRising'                  => {content => 'e_' . $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{SLEWRHS}{VALUEP}},
        'rba_IoExtFscSrv_DriverThresholdVds'                => {content => 'e_' . $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_PD}{HS}{THRESVDS}{VALUEP}},
        # 'rba_IoExtFscSrv_DriverThresholdVsrc'               => {content => 'e_' . $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_PD}{HS}{THRESVSRC}{VALUEP}},
        # 'rba_IoExtFscSrv_DriverVdsRef'                      => {content => },
        'Module'                                            => 'rba_IoExtFscQcv',
    );

    # add optional HS Vsrc data
    $loc_fwdSeqDriverHS_h{rba_IoExtFscSrv_DriverThresholdVsrc} = {content => 'e_' . $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_PD}{HS}{THRESVSRC}{VALUEP}}
        if (exists $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_PD}{HS}{THRESVSRC}{VALUEP});
    if (exists $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{VSRCERRTAB})
    {
        $loc_fwdSeqDriverHS_h{rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOffAT}{content} = $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{VSRCERRTAB}{OffAT};
        $loc_fwdSeqDriverHS_h{rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOffBT}{content} = $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{VSRCERRTAB}{OffBT};
        $loc_fwdSeqDriverHS_h{rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOnAT}{content}  = $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{VSRCERRTAB}{OnAT};
        $loc_fwdSeqDriverHS_h{rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOnBT}{content}  = $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{HS}{VSRCERRTAB}{OnBT};
    }

    push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_Driver}}, \%loc_fwdSeqDriverHS_h);

    # process QCV LS driver
    my %loc_fwdSeqDriverLS_h =
    (
        'rba_IoExtFscSrv_Driver__KEY'                       => {content => uc($$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{LSFET})},
        'rba_IoExtFscSrv_DriverBias'                        => {content => 'weak'},
        'rba_IoExtFscSrv_DriverDesc'                        => {content => "autodiag config for Qcv$para_numSig_s"},
        'rba_IoExtFscSrv_DriverDiagDsblWin'                 => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{LS}{DSBLWIN}{VALUEP}},
        'rba_IoExtFscSrv_DriverDiagFilterLength'            => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{LS}{FILTERLEN}{VALUEP}},
        'rba_IoExtFscSrv_DriverDiagFilterType'              => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{LS}{FILTERTYPE}{VALUEP}},
        'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOffAT' => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{LS}{VDSERRTAB}{OffAT}},
        'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOffBT' => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{LS}{VDSERRTAB}{OffBT}},
        'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOnAT'  => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{LS}{VDSERRTAB}{OnAT}},
        'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOnBT'  => {content => $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{LS}{VDSERRTAB}{OnBT}},
        'rba_IoExtFscSrv_DriverDrvEnSensitivity'            => {content => $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{DRVENCNTRL}{VALUE}},
        # 'rba_IoExtFscSrv_DriverFw'                          => {content => },
        # 'rba_IoExtFscSrv_DriverFwDeadTime'                  => {content => },
        # 'rba_IoExtFscSrv_DriverGroundRef'                   => {content => },
        'rba_IoExtFscSrv_DriverInvert'                      => {content => 'no'},
        'rba_IoExtFscSrv_DriverRouting'                     => {content => 'sequencer'},
        'rba_IoExtFscSrv_DriverSlewFalling'                 => {content => 'e_' . $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{SLEWRLS}{VALUEP}},
        'rba_IoExtFscSrv_DriverSlewRising'                  => {content => 'e_' . $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{SLEWRLS}{VALUEP}},
        'rba_IoExtFscSrv_DriverThresholdVds'                => {content => 'e_' . $$para_work_ph{'QCV'.$para_numSig_s}{DIAG}{PARA_AD}{LS}{THRESVDS}{VALUEP}},
        # 'rba_IoExtFscSrv_DriverThresholdVsrc'               => {content => },
        # 'rba_IoExtFscSrv_DriverVdsRef'                      => {content => },
        'Module'                                            => 'rba_IoExtFscQcv',
    );
    push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_Driver}}, \%loc_fwdSeqDriverLS_h);
}

####################################################################################################
#
# FwdSeqInt2Srv
#
# This routine creates and forward the interrupt information to the FscSrv
#
# \param    [0] pointer to local conf hash
# \param    [1] pointer to working hash
# \param    [2] pointer to temp hash
# \param    [3] pointer to report hash
# \param    [4] pointer to forward hash
# \param    [5] device name
# \param    [6] signal number
#
####################################################################################################s
sub FwdSeqInt2Srv
{
    # my $para_work_ph        = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    # my $para_devChSeq_s     = $_[4];
    # my $para_numSig_s       = $_[5];
    my $para_locConfig_ph   = $_[6];

    # loop over the defined interrupts
    if (exists $$para_locConfig_ph{ISR})
    {
        my @loc_isr_a = @{$$para_locConfig_ph{ISR}};
        foreach my $loc_isr_ph (@loc_isr_a)
        {
            my %loc_fwdInt_h =
            (
                'rba_IoExtFscSrv_Int__KEY'    => {content => $$loc_isr_ph{NAME}},
                'rba_IoExtFscSrv_IntFile'     => {content => $$loc_isr_ph{CBH}},
                'rba_IoExtFscSrv_IntFunc'     => {content => $$loc_isr_ph{CB}},
                'Module'                      => 'rba_IoExtFscQcv',
            );
            push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_Int}}, \%loc_fwdInt_h);
        }
    }
}

####################################################################################################
#
# FwdSeqFlag2Srv
#
# This routine creates and forward the flag information to the FscSrv
#
# \param    [0] pointer to working hash
# \param    [1] pointer to temp hash
# \param    [2] pointer to report hash
# \param    [3] pointer to forward hash
# \param    [4] device channel sequencer name
# \param    [5] signal number
#
####################################################################################################s
sub FwdSeqFlag2Srv
{
    my $para_work_ph        = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_devChSeq_s     = $_[4];
    my $para_numSig_s       = $_[5];

    # process QCV Start signal
    my %loc_fwdSeqFlagStart_h =
    (
        'rba_IoExtFscSrv_Flag__KEY'     => {content => 'QCV' . $para_numSig_s . '_START'},
        'rba_IoExtFscSrv_FlagDesc'      => {content => 'QCV' . $para_numSig_s . ' start signal for ' . $para_devChSeq_s},
        'rba_IoExtFscSrv_FlagName'      => {content => ucfirst($$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{START})},
        # 'rba_IoExtFscSrv_FlagNum'       => {content => },
        'rba_IoExtFscSrv_FlagPolarity'  => {content => 'inv'},
        'rba_IoExtFscSrv_FlagState'     => {content => $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{ACT}{VALUE}},
        'rba_IoExtFscSrv_FlagType'      => {content => 'flagpin'},
        'Module'                        => 'rba_IoExtFscQcv',
    );
    push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_Flag}}, \%loc_fwdSeqFlagStart_h);

    # process QCV State signal
    my %loc_fwdSeqFlagState_h =
    (
        'rba_IoExtFscSrv_Flag__KEY'     => {content => 'QCV' . $para_numSig_s . '_STATE'},
        'rba_IoExtFscSrv_FlagDesc'      => {content => 'QCV' . $para_numSig_s . ' state signal for ' . $para_devChSeq_s},
        'rba_IoExtFscSrv_FlagName'      => {content => ucfirst($$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{STATE})},
        # 'rba_IoExtFscSrv_FlagNum'       => {content => },
        'rba_IoExtFscSrv_FlagPolarity'  => {content => 'no'},
        # 'rba_IoExtFscSrv_FlagState'     => {content => },
        'rba_IoExtFscSrv_FlagType'      => {content => 'input'},
        'Module'                        => 'rba_IoExtFscQcv',
    );
    push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_Flag}}, \%loc_fwdSeqFlagState_h);
}

####################################################################################################
#
# FwdSeqMethod2Srv
#
# This routine creates and forward the predriver information to the FscSrv
#
# \param    [0] pointer to working hash
# \param    [1] pointer to temp hash
# \param    [2] pointer to report hash
# \param    [3] pointer to forward hash
# \param    [4] DEVxCHySEQz
# \param    [5] signal index
#
####################################################################################################s
sub FwdSeqMethod2Srv
{
    my $para_work_ph        = $_[0];
    my $para_temp_ph        = $_[1];
    my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_devChSeq_s     = $_[4];
    my $para_numSig_s       = $_[5];

    # create the forward information for spi methods
    #######################################################################
    # loop over all variables in hash
    my @loc_workVar_a = sort(keys(%{$$para_work_ph{'QCV'.$para_numSig_s}{VAR}}));
    foreach my $loc_workVar_s (@loc_workVar_a)
    {
        my $loc_workVar_ph         = $$para_work_ph{'QCV'.$para_numSig_s}{VAR}{$loc_workVar_s};
        my $loc_workTypedef_ph     = $$para_work_ph{'QCV'.$para_numSig_s}{TYPEDEF}{$$loc_workVar_ph{TYPEDEF}};

        # only the spi buffers shall be transmitted to FscSrv
        next if ($loc_workVar_s !~ /^Spi/);

        # find the direction
        my $loc_direction_s = 'write';
        $loc_direction_s = 'read' if ($loc_workVar_s =~ m/SpiRd/);

        # get the number of elements
        my $loc_Nbr_s;
        $loc_Nbr_s = scalar (keys (%{$$loc_workTypedef_ph{STRUCT}})) if (exists $$loc_workTypedef_ph{STRUCT});
        if (exists $$loc_workTypedef_ph{UNION})
        {
            my @loc_workVarUnion_a = sort(keys(%{$$loc_workTypedef_ph{UNION}}));
            conf_process::Exit("ERROR: The union $loc_workVar_s has more than one member on work level.")
                if (scalar (@loc_workVarUnion_a) != 1);
            foreach my $loc_workVarUnion_s (@loc_workVarUnion_a)
            {
                $loc_Nbr_s = scalar (keys (%{$$loc_workTypedef_ph{UNION}{$loc_workVarUnion_s}}));
            }
        }

        my %loc_fwdSpiMethod_h =
        (
            'rba_IoExtFscSrv_Method__KEY'       => {content => 'QCV' . $para_numSig_s . '_' . uc $loc_workVar_s},
            'rba_IoExtFscSrv_MethodNbr'         => {content => $loc_Nbr_s},
            'rba_IoExtFscSrv_MethodDir'         => {content => $loc_direction_s},
            'rba_IoExtFscSrv_MethodBufFile'     => {content => 'rba_IoExtFscQcv.h'},
            'rba_IoExtFscSrv_MethodBufName'     => {content => 'rba_IoExtFscQcv_' . $loc_workVar_s . '_' . $$loc_workVar_ph{POSTFIX} . '[' . $para_numSig_s . ']'},
        );
        push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_Method}}, \%loc_fwdSpiMethod_h);

        # create a read method for dbuggig purpose
        if ($loc_workVar_s =~ /^SpiInit/)
        {
            my %loc_fwdSeqSpiMethod_h =
            (
                'rba_IoExtFscSrv_Method__KEY'       => {content => 'QCV' . $para_numSig_s . '_SPIRDRAM'},
                'rba_IoExtFscSrv_MethodNbr'         => {content => $loc_Nbr_s },
                'rba_IoExtFscSrv_MethodDir'         => {content => 'read'},
                'rba_IoExtFscSrv_MethodBufFile'     => {content => 'rba_IoExtFscQcv.h'},
                'rba_IoExtFscSrv_MethodBufName'     => {content => 'rba_IoExtFscQcv_' . $loc_workVar_s . '_' . $$loc_workVar_ph{POSTFIX} . '[' . $para_numSig_s . ']'},
                'Module'                            => 'rba_IoExtFscQcv',
            );
            push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_Method}}, \%loc_fwdSeqSpiMethod_h);
        }
    }
}

####################################################################################################
#
# FwdSignals2SigFsc
#
# This routine creates and forwards signals to rba_IoSigFsc
#
# \param    [0] pointer to working hash
# \param    [1] pointer to temp hash
# \param    [2] pointer to report hash
# \param    [3] pointer to forward hash
#
####################################################################################################s
sub FwdSignals2SigFsc
{
    my $para_mergedAll_ph   = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwd_ph         = $_[3];

    # setup the forward struct for SigFsc
    InitFwd2Sig($para_fwd_ph);
    my @loc_fwdSubcmpSignal_a;
    $$para_fwd_ph{rba_IoSigFsc}{rba_IoSigFsc_Subcmp}{rba_IoSigFsc_Signal} = \@loc_fwdSubcmpSignal_a;

    # collect the signals and its interface functions
    # loop over all signals
    my @loc_gentintFunc_a = sort(keys(%{$$para_mergedAll_ph{GENINT}{MACRO}}));
    foreach my $loc_gentintFunc_s (@loc_gentintFunc_a)
    {
        my $loc_gentintFunc_ph = $$para_mergedAll_ph{GENINT}{MACRO}{$loc_gentintFunc_s};

        # generate the IoSig name
        my $loc_gentintFuncIoSig_s = $loc_gentintFunc_s;
        if ($loc_gentintFunc_s =~ /([A-Z_]+)_(\d)$/)
        {
            # move the number to the front
            $loc_gentintFuncIoSig_s = $2 . '_' . $1;
        }

        my @loc_signalType_a;
        my %loc_signal_h =
        (
            'rba_IoSigFsc_Signal__KEY'  => {content => 'RBA_IOEXTFSCQCV_' . uc ($loc_gentintFunc_s)},
            'rba_IoSigFsc_SignalAlias'  => {content => 'RBA_IOSIGFSC_QCV_' . uc ($loc_gentintFuncIoSig_s)},
            'rba_IoSigFsc_SignalType'   => \@loc_signalType_a,
            'FileRef'                   => 'rba_IoExtFscQcv_Forward.pm',
            'Module'                    => 'rba_IoExtFscQcv',
        );

        # loop over all interface functions
        my @loc_gentintFuncSig_a = sort(keys(%{$loc_gentintFunc_ph}));
        foreach my $loc_gentintFuncSig_s (@loc_gentintFuncSig_a)
        {
            my $loc_signalType_s = $loc_gentintFuncSig_s;

            # replace capital names by CaMeLcAsE
            $loc_signalType_s =~ s/INITVAR/InitVar/;
            $loc_signalType_s =~ s/SETVAR/SetVar/;
            $loc_signalType_s =~ s/GETVAR/GetVar/;
            $loc_signalType_s =~ s/INITDSET/InitDSet/;
            $loc_signalType_s =~ s/SETDSET/SetDSet/;
            $loc_signalType_s =~ s/GETDSET/GetDSet/;
            $loc_signalType_s =~ s/GETDIAG/GetDiag/;
            $loc_signalType_s =~ s/GETCONFIG/GetConfig/;

            push (@loc_signalType_a, {content => $loc_signalType_s});
        }

        push (@loc_fwdSubcmpSignal_a, \%loc_signal_h);
    }
}

####################################################################################################
####################################################################################################
#
# CreateCodeHashSrv
#
# This routine creates the SRV specific code hash
#
# \param    [0] pointer to local forward hash
# \param    [1] code name
# \param    [2] code string
# \param    [3] code prio
# \param    [4] code entry
# \param    [5] code description
# \param    [6] code define
#
####################################################################################################
sub CreateCodeHashSrv
{
    my $para_fwdSeq_ph      = $_[0];
    my $para_codeName_s     = $_[1];
    my $para_codeString_s   = $_[2];
    # my $para_codePrio_s     = $_[3];
    my $para_codeEntry_s    = $_[4];
    my $para_codeDesc_s     = $_[5];
    my $para_codeDefine_ph  = $_[6];

    if ($para_codeString_s ne '')
    {
        my %loc_code_h =
        (
            'rba_IoExtFscSrv_Code__KEY'     => { content => $para_codeName_s },
            'rba_IoExtFscSrv_CodeDesc'      => { content => $para_codeDesc_s },
            'rba_IoExtFscSrv_CodeEntry'     => { content => $para_codeEntry_s },
            # 'rba_IoExtFscSrv_CodePrio'      => { content => $para_codePrio_s },
            'rba_IoExtFscSrv_CodeString'    => { content => $para_codeString_s }
        );

        if (defined $para_codeDefine_ph)
        {
            my @loc_codeDefine_a;

            foreach my $loc_codeDefine_s (sort(keys(%{$para_codeDefine_ph})))
            {
                my $loc_codeDefine_ph = $$para_codeDefine_ph{$loc_codeDefine_s};

                # convert local syntax to IoSrv syntax
                push (@loc_codeDefine_a,
                    {   'rba_IoExtFscSrv_CodeDefine__KEY'   => { content => $loc_codeDefine_s },
                        'rba_IoExtFscSrv_CodeDefineAction'  => { content => $$loc_codeDefine_ph{ACTION} },
                        'rba_IoExtFscSrv_CodeDefineValue'   => { content => $$loc_codeDefine_ph{VALUE} }
                    });
            }

            # store the array address in hash
            $loc_code_h{rba_IoExtFscSrv_CodeDefine} = \@loc_codeDefine_a;
        }

        # the variant with string is selected
        push(@{$$para_fwdSeq_ph{rba_IoExtFscSrv_Code}}, \%loc_code_h);
    }
    else
    {
        conf_process::Exit("ERROR: Use string for code forward to SRV.");
    }
}

#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
    return(1);
}
