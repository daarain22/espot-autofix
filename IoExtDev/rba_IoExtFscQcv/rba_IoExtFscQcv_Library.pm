package rba_IoExtFscQcv_Library;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
#use Data::Compare;


####################################################################################################
#
# ProcessHwConfig
#
# This routine demultiplexes the DEVxCHySEQz term to a array to loop over later.
# This is config set specific!!! It handles the signals internally...
#
# \param    [0] local configuration
#           [1] working hash
#           [2] temp hash
#           [3] report hash
#
####################################################################################################
sub CheckConfigHw
{
    my $para_locConfig_ph = $_[0];
    my $para_work_ph      = $_[1];
    my $para_temp_ph      = $_[2];
    my $para_report_ph    = $_[3];

    # loop over all config data sets
    my @locConfig_configSet_a = @{$$para_locConfig_ph{CONFIGSET}};
    my $loc_configSetIdx_s = 0;
    foreach my $locConfig_configSet_ph (@locConfig_configSet_a)
    {
        # loop over all DEVCHSEQ
        my @locConfig_configSetHwConf_a = @{$$locConfig_configSet_ph{HWCONF}};
        foreach my $locConfig_configSetHwConf_ph (@locConfig_configSetHwConf_a)
        {
            my $loc_devchseq_name_s = $$locConfig_configSetHwConf_ph{NAME};

            # check if there is a QCV in this configset
            if ($loc_devchseq_name_s =~ /DEV([\d]+)CH([\d]+)SEQ([\d]+)/)
            {
                # first determine device, channel and sequencer
                #$loc_devchseq_name_s =~ /DEV([\d]+)CH([\d]+)SEQ([\d]+)/;
                my $loc_device_s    = $1;
                my $loc_channel_s   = $2;
                my $loc_sequencer_s = $3;

                # loop over all signals
                my @loc_configSetHwConfSig_a = @{$$locConfig_configSetHwConf_ph{SIGNAL}};
                foreach my $loc_configSetHwConfSig_ph (@loc_configSetHwConfSig_a)
                {
                    # now copy the name
                    my $loc_signal_s = $$loc_configSetHwConfSig_ph{NAME};
                    $loc_signal_s =~ s/QCV//;   # get the actual signal number

                    # write Dev/Cha/Seq hash
                    $$para_temp_ph[$loc_configSetIdx_s]{ProcessHwConfig}{$loc_device_s}{$loc_channel_s}{$loc_sequencer_s}{$loc_signal_s} = {};

                    # check state signal
                    conf_process::Exit("ERROR: For a state signal only start and flag pins are supported. ".
                                       "The State signal for $$loc_configSetHwConfSig_ph{NAME} is $$loc_configSetHwConfSig_ph{STATE}.")
                        if ((not (lc($$loc_configSetHwConfSig_ph{STATE}) =~ /^start(\d)/)) &&
                            (not (lc($$loc_configSetHwConfSig_ph{STATE}) =~ /^flag(\d)/)));

                    # now copy all info to work folder
                    $$para_work_ph[$loc_configSetIdx_s]{'QCV'.$loc_signal_s}{HWCONF} =
                                                    {   'DEVCHSEQ'  => lc ($loc_devchseq_name_s),
                                                        'HSFET'     => lc ($$loc_configSetHwConfSig_ph{HSFET}),
                                                        'HSFETN'    => (lc ($$loc_configSetHwConfSig_ph{HSFET}) =~ /^hs(\d)/)[0],
                                                        'LSFET'     => lc ($$loc_configSetHwConfSig_ph{LSFET}),
                                                        'LSFETN'    => (lc ($$loc_configSetHwConfSig_ph{LSFET}) =~ /^ls(\d)/)[0],
                                                        'SENSE'     => lc ($$loc_configSetHwConfSig_ph{SENSE}),
                                                        'SENSEN'    => (lc ($$loc_configSetHwConfSig_ph{SENSE}) =~ /^vsense(\d)/)[0],
                                                        'START'     => lc ($$loc_configSetHwConfSig_ph{START}),
                                                        'STARTN'    => (lc ($$loc_configSetHwConfSig_ph{START}) =~ /^start(\d)/)[0],
                                                        'STATE'     => lc ($$loc_configSetHwConfSig_ph{STATE}),
                                                        'STATEN'    => (lc ($$loc_configSetHwConfSig_ph{STATE}) =~ /^[a-z]+(\d)/)[0],
                                                    };
                    # report generation for HW-config
                    #########################################################################
                    $$para_report_ph{'ConfigSet'.$loc_configSetIdx_s.'_QCV'.$loc_signal_s}{'1. CONFIGURATION'}{' Group'}{' Name'} = ' Value';
                    $$para_report_ph{'ConfigSet'.$loc_configSetIdx_s.'_QCV'.$loc_signal_s}{'1. CONFIGURATION'}{HW_SIGNALS}{HSFET} = $$loc_configSetHwConfSig_ph{HSFET};
                    $$para_report_ph{'ConfigSet'.$loc_configSetIdx_s.'_QCV'.$loc_signal_s}{'1. CONFIGURATION'}{HW_SIGNALS}{LSFET} = $$loc_configSetHwConfSig_ph{LSFET};
                    $$para_report_ph{'ConfigSet'.$loc_configSetIdx_s.'_QCV'.$loc_signal_s}{'1. CONFIGURATION'}{HW_SIGNALS}{SENSE} = $$loc_configSetHwConfSig_ph{SENSE};
                    $$para_report_ph{'ConfigSet'.$loc_configSetIdx_s.'_QCV'.$loc_signal_s}{'1. CONFIGURATION'}{HW_SIGNALS}{START} = $$loc_configSetHwConfSig_ph{START};
                    $$para_report_ph{'ConfigSet'.$loc_configSetIdx_s.'_QCV'.$loc_signal_s}{'1. CONFIGURATION'}{HW_SIGNALS}{STATE} = $$loc_configSetHwConfSig_ph{STATE};
                    $$para_report_ph{'ConfigSet'.$loc_configSetIdx_s.'_QCV'.$loc_signal_s}{'1. CONFIGURATION'}{HW_SIGNALS}{SEQUENCER} = $loc_devchseq_name_s;
					
					# add the vsense definition to make the SRV generate the FSCQCV_CONST_DEFINE_DAC
					$$para_work_ph[$loc_configSetIdx_s]{'QCV'.$loc_signal_s}{CODEDEFINE}{FSCQCV_DAC} = 
					{   'ACTION'    => 'dactarget',
						'VALUE'     => 'ch' . $loc_channel_s . 'seq' . $loc_sequencer_s . '_' . lc ($$loc_configSetHwConfSig_ph{SENSE}),
					};
					$$para_work_ph[$loc_configSetIdx_s]{'QCV'.$loc_signal_s}{CODEDEFINE}{FSCQCV_DACREG} = 
					{   'ACTION'    => 'dacregsrc',
						'VALUE'     => 'ch' . $loc_channel_s . 'seq' . $loc_sequencer_s . '_' . lc ($$loc_configSetHwConfSig_ph{SENSE}),
					};
					$$para_work_ph[$loc_configSetIdx_s]{'QCV'.$loc_signal_s}{CODEDEFINE}{FSCQCV_DACCONDH} = 
					{   'ACTION'    => 'jumpcond',
						'VALUE'     => 'dac' . (lc ($$loc_configSetHwConfSig_ph{SENSE}) =~ /^vsense(\d)/)[0] . '_high',
					};
					$$para_work_ph[$loc_configSetIdx_s]{'QCV'.$loc_signal_s}{CODEDEFINE}{FSCQCV_DACCONDL} = 
					{   'ACTION'    => 'jumpcond',
						'VALUE'     => 'dac' . (lc ($$loc_configSetHwConfSig_ph{SENSE}) =~ /^vsense(\d)/)[0] . '_low',
					};
                }
            }
            else
            {
                $$para_work_ph[$loc_configSetIdx_s]{'noQCV'} = {};
            }

            # get the postbuild extension
            $$para_work_ph[$loc_configSetIdx_s]{PBNAME} = rba_IoExtFscQcv_Library::ExtractPostBuildSuffix($$locConfig_configSet_ph{NAME});
        }

        $loc_configSetIdx_s++;
    }
}

####################################################################################################
#
# CheckConfigDset
#
# This routine checks the parameter configuration.
# This is config set specific!!!
#
# \param    [0] local configuration
#           [1] working hash
#           [2] temp hash
#           [3] report hash
#           [4] config set index
#           [5] signal number
#           [6] configuration reference
#
####################################################################################################
sub CheckConfigPara
{
    my $para_locConfig_ph   = $_[0];
    my $para_work_ph        = $_[1];
    my $para_temp_ph        = $_[2];
    my $para_report_ph      = $_[3];
    my $para_configSetIdx_s = $_[4];
    my $para_numSig_s       = $_[5];
    my $para_confContent_ph = $_[6];

    my $locConfig_configSet_ph  = $$para_locConfig_ph{CONFIGSET}[$para_configSetIdx_s];
    my $temp_configSetPara_ph   = $$para_temp_ph{PARA} = {};
    my $work_configSetPara_ph   = $$para_work_ph{'QCV'.$para_numSig_s}{PARA} = {};

    # Add Acoustics Mode Information
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'. $para_numSig_s}{'1. CONFIGURATION'}{MISC}{ACMODE} = $$locConfig_configSet_ph{ACMODE};
    $$para_work_ph{'QCV'.$para_numSig_s}{ACMODE} = $$locConfig_configSet_ph{ACMODE};
    # check if ACMODE has been configured
    if (($$locConfig_configSet_ph{ACMODE} ne 'BIMP') &&
        ($$locConfig_configSet_ph{ACMODE} ne 'CSS'))
    {
        conf_process::Exit("ERROR: The parameter ACMODE in configSet $$locConfig_configSet_ph{NAME} is nessecary " .
                           "but not configured or contains the wrong value!");
    }

    # loop over all para in config
    my @locConfig_configSetPara_a = @{$$locConfig_configSet_ph{PARA}};
    foreach my $locConfig_configSetPara_ph (@locConfig_configSetPara_a)
    {
        my $loc_paraName_s  = $$locConfig_configSetPara_ph{NAME};
        my $loc_paraValue_s = $$locConfig_configSetPara_ph{VALUEP};
        my $loc_paraCat_s   = $$locConfig_configSetPara_ph{CAT};
        my $loc_paraCB_s    = $$locConfig_configSetPara_ph{CB};
        my $loc_paraCBH_s   = $$locConfig_configSetPara_ph{CBH};

        # find the current  para in the list of legal parameters
        if (!exists $$para_confContent_ph{PARA}{$loc_paraName_s})
        {
            my @loc_allowedPara_a = sort(keys(%{$$para_confContent_ph{PARA}}));
            conf_process::Exit("ERROR: The parameter $loc_paraName_s in configSet $$locConfig_configSet_ph{NAME} is not allowed as parameter. " .
                                "Allowed names are @loc_allowedPara_a.");
        }
        else
        {
            # set the var to found
            $$temp_configSetPara_ph{$loc_paraName_s}{IMPORTANCE}    = 'found';

            # store the parameter details key-ed by parameter name
            $$work_configSetPara_ph{$loc_paraName_s}{VALUEP}        = $loc_paraValue_s;
            $$work_configSetPara_ph{$loc_paraName_s}{CAT}           = $loc_paraCat_s;
            $$work_configSetPara_ph{$loc_paraName_s}{CB}            = $loc_paraCB_s;
            $$work_configSetPara_ph{$loc_paraName_s}{CBH}           = $loc_paraCBH_s;
            
            # collect callback headers globally
            if (defined $loc_paraCB_s)
            {
                $$para_work_ph{'QCV'.$para_numSig_s}{CALLBACK}{$loc_paraCBH_s} = undef;
            }

            # convert DRVENCNTRL and ACT into srv format
            if ($loc_paraName_s eq 'DRVENCNTRL')
            {
                $$work_configSetPara_ph{$loc_paraName_s}{VALUE} = 'no';
                $$work_configSetPara_ph{$loc_paraName_s}{VALUE} = 'yes' if ($loc_paraValue_s == 0);
                # seems a little odd, but is right, the definition of QCV-DRVENCNTRL is defined like in the 
                # eMGS manual: "Hs5 ls36 ovr: if set to ‘1’, the highside 5 and lowside 3 and 6 output driver
                # is not influenced by the drv_en." but the Srv has defined its tag "rba_IoExtFscSrv_DriverDrvEnSensitivity"
                # the other way around:
                # yes:driver_is_sensitive_to_DrvEn_signal:RB:5.0.0:2014-11-28 
                # no:driver_NOT_sensitive to DrvEn_signal:RB:5.0.0:2014-11-28"
            }
            if ($loc_paraName_s eq 'ACT')
            {
                $$work_configSetPara_ph{$loc_paraName_s}{VALUE} = 'inactive';
                $$work_configSetPara_ph{$loc_paraName_s}{VALUE} = 'active' if ($loc_paraValue_s & (1 << $para_numSig_s));
            }
            
            # add type for variables
            if ($$para_confContent_ph{PARA}{$loc_paraName_s}{METHODE} eq 'locate')
            {
                $$work_configSetPara_ph{$loc_paraName_s}{TYPEH} = $$para_confContent_ph{PARA}{$loc_paraName_s}{TYPEH};
                $$work_configSetPara_ph{$loc_paraName_s}{TYPEP} = $$para_confContent_ph{PARA}{$loc_paraName_s}{TYPEP};
            }
        }

        # check that the update category is right
        if (($$para_confContent_ph{PARA}{$loc_paraName_s}{UPDATE} ne 'any') &&
            ($$para_confContent_ph{PARA}{$loc_paraName_s}{UPDATE} ne lc ($loc_paraCat_s)))
        {
            conf_process::Exit("ERROR: The update class of parameter $loc_paraName_s in configSet $$locConfig_configSet_ph{NAME} has the value " . lc ($loc_paraCat_s) .
                               ', but only ' . $$para_confContent_ph{PARA}{$loc_paraName_s}{UPDATE} . " is supported.");
        }

        # special check for the manual translation
        if (($$para_confContent_ph{PARA}{$loc_paraName_s}{UNIT} eq 'TRANSLATE') &&
            (!exists $$para_confContent_ph{PARA}{$loc_paraName_s}{TRANSLATE}{$loc_paraValue_s}))
        {
            conf_process::Exit("ERROR: The value $loc_paraValue_s of the paramter $loc_paraName_s is not allowed.");
        }

        # check that the parameter is needed
        if (($$para_confContent_ph{PARA}{$loc_paraName_s}{ACMODE} ne 'any') &&
            ($$para_confContent_ph{PARA}{$loc_paraName_s}{ACMODE} ne $$locConfig_configSet_ph{ACMODE}))
        {
            conf_process::Exit("ERROR: The parameter $loc_paraName_s in configSet $$locConfig_configSet_ph{NAME} is not needed for the mode $$locConfig_configSet_ph{ACMODE}. Please remove it...");
        }

        # fill report hash with parameters,
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'. $para_numSig_s}{'1. CONFIGURATION'}{PARAMETER}{$loc_paraName_s} = $loc_paraValue_s;
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'. $para_numSig_s}{'1. CONFIGURATION'}{PARAMETER}{$loc_paraName_s} .= 'ns'
            if ($$para_confContent_ph{PARA}{$loc_paraName_s}{UNIT} eq 'time');
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'. $para_numSig_s}{'1. CONFIGURATION'}{PARAMETER}{$loc_paraName_s} .= 'mA'
            if ($$para_confContent_ph{PARA}{$loc_paraName_s}{UNIT} eq 'current');
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'. $para_numSig_s}{'1. CONFIGURATION'}{PARAMETER}{$loc_paraName_s} = '(ignored in ' . $$locConfig_configSet_ph{ACMODE} . '-mode)'
            if (($$para_confContent_ph{PARA}{$loc_paraName_s}{ACMODE} ne 'any') &&
                ($$para_confContent_ph{PARA}{$loc_paraName_s}{ACMODE} ne $$locConfig_configSet_ph{ACMODE}));
    }

    # loop over all elements to check existance of all parameters
    my @loc_confContPara_a = sort(keys(%{$$para_confContent_ph{PARA}}));
    foreach my $loc_confContPara_s (@loc_confContPara_a)
    {
        my $loc_confContPara_ph = $$para_confContent_ph{PARA}{$loc_confContPara_s};

        # check if all required paramters are existing
        if (($$loc_confContPara_ph{IMPORTANCE} eq 'mandatory') &&
            (not exists $$temp_configSetPara_ph{$loc_confContPara_s}))
        {
            conf_process::Exit("ERROR: The parameter $loc_confContPara_s in configSet $$locConfig_configSet_ph{NAME} is mandatory " .
                               "but not configured.");
        }
        # check that the paramter needed for current ACMODE is there
        if (($$loc_confContPara_ph{IMPORTANCE} eq 'optional') &&
            (($$para_confContent_ph{PARA}{$loc_confContPara_s}{ACMODE} eq 'any') ||
             ($$para_confContent_ph{PARA}{$loc_confContPara_s}{ACMODE} eq $$locConfig_configSet_ph{ACMODE}))  &&
            (not exists $$temp_configSetPara_ph{$loc_confContPara_s}))
        {
            conf_process::Exit("ERROR: The parameter $loc_confContPara_s in configSet $$locConfig_configSet_ph{NAME} is needed for the mode $$locConfig_configSet_ph{ACMODE}.");
        }
    }

    # process CURRCOMP parameters
    $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{DAC}{VALUEP} = 'Dac' . $$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{SENSEN};
    $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{FILTERLEN}{VALUEP} = $$locConfig_configSet_ph{CURRCOMP}{FILTERLEN};
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'. $para_numSig_s}{'1. CONFIGURATION'}{CURRCOMP}{FILTERLEN} =
        $$locConfig_configSet_ph{CURRCOMP}{FILTERLEN} . 'ns';
    $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{FILTERTYPE}{VALUEP} = $$locConfig_configSet_ph{CURRCOMP}{FILTERTYPE};
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'. $para_numSig_s}{'1. CONFIGURATION'}{CURRCOMP}{FILTERTYPE} =
        $$locConfig_configSet_ph{CURRCOMP}{FILTERTYPE};
    $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{GAIN}{VALUEP} = $$locConfig_configSet_ph{CURRCOMP}{GAIN};
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'. $para_numSig_s}{'1. CONFIGURATION'}{CURRCOMP}{GAIN} = $$locConfig_configSet_ph{CURRCOMP}{GAIN};
    $$para_work_ph{'QCV'.$para_numSig_s}{CURRCOMP}{RESISTOR}{VALUEP} = $$locConfig_configSet_ph{CURRCOMP}{RES};
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'. $para_numSig_s}{'1. CONFIGURATION'}{CURRCOMP}{RESISTOR} = $$locConfig_configSet_ph{CURRCOMP}{RES} . 'mOhm';
}

####################################################################################################
#
# CheckConfigDset
#
# This routine checks the dataset configuration.
# It is signal specific (since the dataset is signal specific).
#
# \param    [0] local configuration
#           [1] working hash
#           [2] temp hash
#           [3] report hash
#           [4] config set index
#           [5] device/channel/sequence
#           [6] signal number
#           [7] configuration reference
#
####################################################################################################
sub CheckConfigDset
{
    my $para_locConfig_ph   = $_[0];
    my $para_work_ph        = $_[1];
    my $para_temp_ph        = $_[2];
    my $para_report_ph      = $_[3];
    my $para_configSetIdx_s = $_[4];
    my $para_devChSeq_s     = $_[5];
    my $para_numSig_s       = $_[6];
    my $para_confContent_ph = $_[7];

    my $locConfig_configSet_ph      = $$para_locConfig_ph{CONFIGSET}[$para_configSetIdx_s];

    # check the dataset existance and structure
    ###############################################################
    # check the existance of the NORMAL and RECAP DSET
    my $loc_dsetNormalFound_s   = 0;
    my $loc_dsetRecapFound_s    = 0;

    # loop over all dset in config
    my @locConfig_configSetDset_a        = @{$$locConfig_configSet_ph{DSET}};
    my $loc_dsetIdx_s = 0;
    foreach my $locConfig_configSetDset_ph (@locConfig_configSetDset_a)
    {
        my $loc_nameDsetType_s;

        # find the right dset NORMALx and RECAPx for this QCV
        # means: NORMAL0 and RECAP0 for QCV0
        if ($$locConfig_configSetDset_ph{NAME} eq ('NORMAL' . $para_numSig_s))
        {
            $loc_dsetNormalFound_s = 1;
            $loc_nameDsetType_s = 'NORMAL';
        }
        elsif ($$locConfig_configSetDset_ph{NAME} eq ('RECAP' . $para_numSig_s))
        {
           $loc_dsetRecapFound_s = 1;
           $loc_nameDsetType_s = 'RECAP';
        }
        else
        {
            # not the right one, means for multiple QCv the one of the other QCV(s)
            next;
        }

        # check that the datasets of the same type
        # (NORMAL or RECAP) have the same and the right parameters
        ###############################################################
        # check if this data has already been found
        if (!exists $$para_temp_ph{$loc_nameDsetType_s})
        {
            my $work_dset_ph = $$para_work_ph{'QCV'.$para_numSig_s}{$loc_nameDsetType_s} = {};

            # fill work hash
            $$work_dset_ph{CAT}  = $$locConfig_configSetDset_ph{CAT};
            $$work_dset_ph{CB}   = $$locConfig_configSetDset_ph{CB};
            $$work_dset_ph{CBH}  = $$locConfig_configSetDset_ph{CBH};
            
            # collect callback headers globally
            if (defined $$locConfig_configSetDset_ph{CB})
            {
                $$para_work_ph{'QCV'.$para_numSig_s}{CALLBACK}{$$locConfig_configSetDset_ph{CBH}} = undef;
            }

            # write hash element
            $$para_temp_ph{$loc_nameDsetType_s}{UPDATE} = $$locConfig_configSetDset_ph{CAT};

            # loop over all parameters in dset
            my @loc_configSetDsetPara_a = @{$$locConfig_configSetDset_ph{PARA}};
            foreach my $locConfig_configSetDsetPara_ph (@loc_configSetDsetPara_a)
            {
                # get the current name and value
                my $loc_nameDsetPara_s = $$locConfig_configSetDsetPara_ph{NAME};

                # skip if this paramter is not needed for the current ACMODE
                next if (($$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{ACMODE} ne 'any') &&
                         ($$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{ACMODE} ne $$locConfig_configSet_ph{ACMODE}));

                # find the current dset para in the list of legal parameters
                if (!exists $$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s})
                {
                    my @loc_allowedPara_a = sort(keys(%{$$para_confContent_ph{$loc_nameDsetType_s}}));
                    conf_process::Exit("ERROR: The parameter $loc_nameDsetPara_s in configSet $$locConfig_configSet_ph{NAME} " .
                                       "is not allowed in $loc_nameDsetType_s dataset. Allowed paramters are @loc_allowedPara_a.");
                }
                else
                {
                    # set the var to found
                    $$para_temp_ph{$loc_nameDsetType_s}{PARA}{$loc_nameDsetPara_s}{IMPORTANCE} = 'found';
                    # fill work hash
                    $$work_dset_ph{PARA}{$loc_nameDsetPara_s}{VALUEP} = $$locConfig_configSetDsetPara_ph{VALUEP};
                    $$work_dset_ph{PARA}{$loc_nameDsetPara_s}{TYPEH} = $$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{TYPEH};
                    $$work_dset_ph{PARA}{$loc_nameDsetPara_s}{TYPEP} = $$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{TYPEP};
                    $$work_dset_ph{PARA}{$loc_nameDsetPara_s}{SHARE} = $$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{SHARE}
                        if (exists $$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{SHARE});
                    $$work_dset_ph{PARA}{$loc_nameDsetPara_s}{SHARE_POS} = $$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{SHARE_POS}
                        if (exists $$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{SHARE_POS});

                    # write hash element
                    $$para_temp_ph{$loc_nameDsetType_s}{TYPEDEF}{$loc_nameDsetPara_s} = 'empty';

                    # fill report hash with DSET parameters
                    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'1. CONFIGURATION'}{$loc_nameDsetType_s}{$loc_nameDsetPara_s} = $$locConfig_configSetDsetPara_ph{VALUEP};
                    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'1. CONFIGURATION'}{$loc_nameDsetType_s}{$loc_nameDsetPara_s} .= 'ns'
                        if ($$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{UNIT} eq 'time');
                    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'1. CONFIGURATION'}{$loc_nameDsetType_s}{$loc_nameDsetPara_s} .= 'mA'
                        if ($$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{UNIT} eq 'current');
                    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'1. CONFIGURATION'}{$loc_nameDsetType_s}{$loc_nameDsetPara_s} = '(ignored in ' . $$locConfig_configSet_ph{ACMODE} . '-mode)'
                        if (($$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{ACMODE} ne 'any') &&
                            ($$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s}{ACMODE} ne $$locConfig_configSet_ph{ACMODE}));
                }
            }
        }
        else
        {
            # loop over all parameters in dset
            my @loc_configSetDsetPara_a = @{$$locConfig_configSetDset_ph{PARA}};
            foreach my $locConfig_configSetDsetPara_ph (@loc_configSetDsetPara_a)
            {
                # get the current name and value
                my $loc_nameDsetPara_s = $$locConfig_configSetDsetPara_ph{NAME};

                # check if parameter exists
                if (!exists $$para_temp_ph{$loc_nameDsetType_s}{TYPEDEF}{$loc_nameDsetPara_s})
                {
                    conf_process::Exit("ERROR: The dataset $$locConfig_configSetDset_ph{NAME} in configSet $$locConfig_configSet_ph{NAME} " .
                                       "has a different structure than the other dataset(s).");
                }
            }

            # check that datasets have the same size
            if (scalar(@loc_configSetDsetPara_a) != scalar(keys(%{$$para_temp_ph{$loc_nameDsetType_s}{TYPEDEF}})))
            {
                conf_process::Exit("ERROR: The dataset $$locConfig_configSetDset_ph{NAME} in configSet $$locConfig_configSet_ph{NAME} " .
                                   "has a different size than the other dataset(s).");
            }

            # check if the update class is the same
            if ($$para_temp_ph{$loc_nameDsetType_s}{UPDATE} ne $$locConfig_configSetDset_ph{CAT})
            {
                conf_process::Exit("ERROR: The update class of dataset $$locConfig_configSetDset_ph{NAME} has a different value " .
                                   "then the one of the other dataset(s).");
            }

            # check that the update category is right
            if (($$para_temp_ph{$loc_nameDsetType_s}{UPDATE} ne 'any') &&
                ($$para_temp_ph{$loc_nameDsetType_s}{UPDATE} ne lc ($$locConfig_configSetDset_ph{CAT})))
            {
                conf_process::Exit("ERROR: The update class of dataset $$locConfig_configSetDset_ph{NAME} in configSet $$locConfig_configSet_ph{NAME} " .
                                   "has the value " . lc ($$locConfig_configSetDset_ph{CAT}) .
                                   ", but only $$para_temp_ph{$loc_nameDsetType_s}{UPDATE} is supported.");
            }
        }

        # loop over all elements to check existance of all parameters
        my @loc_nameDsetPara_a = sort(keys(%{$$para_confContent_ph{$loc_nameDsetType_s}}));
        foreach my $loc_nameDsetPara_s (@loc_nameDsetPara_a)
        {
            my $loc_confContDsetPara_ph = $$para_confContent_ph{$loc_nameDsetType_s}{$loc_nameDsetPara_s};

            next if (($loc_nameDsetPara_s eq 'METHODE') ||
                     ($loc_nameDsetPara_s eq 'UPDATE') );

            # skip if this paramter is not needed for the current ACMODE
            next if (($$loc_confContDsetPara_ph{ACMODE} ne 'any') &&
                     ($$loc_confContDsetPara_ph{ACMODE} ne $$locConfig_configSet_ph{ACMODE}));

            # check if all required paramters are existing
            if (($$loc_confContDsetPara_ph{IMPORTANCE} eq 'mandatory') &&
                (not exists $$para_temp_ph{$loc_nameDsetType_s}{PARA}{$loc_nameDsetPara_s}{IMPORTANCE}))
            {
                conf_process::Exit("ERROR: The parameter $loc_nameDsetPara_s in configSet $$locConfig_configSet_ph{NAME} is mandatory " .
                                   "but not configured.");
            }
        }

        $loc_dsetIdx_s++;
    }

    # check that NORMAL and RECAP dataset are present
    if (($loc_dsetNormalFound_s == 0) || ($loc_dsetRecapFound_s == 0))
    {
        conf_process::Exit("ERROR: There are not all datasets configured for $$locConfig_configSet_ph{NAME}.");
    }
}
####################################################################################################
#
# CheckConfigDiag
#
# This routine creates the diagnosis specific information.
# It is general !!!
#
# \param    [0] local configuration
#           [1] working hash
#           [2] temp hash
#           [3] report hash
#           [4] config set index
#           [5] signal number
#
####################################################################################################s
sub CheckConfigDiag
{
    my $para_locConfig_ph   = $_[0];
    my $para_work_ph        = $_[1];
    # my $para_temp_ph        = $_[2];
    my $para_report_ph      = $_[3];
    my $para_configSetIdx_s = $_[4];
    my $para_numSig_s       = $_[5];

    my $work_diag_ph = $$para_work_ph{'QCV'.$para_numSig_s}{DIAG} = {};
    my $locConfig_configSet_ph  = $$para_locConfig_ph{CONFIGSET}[$para_configSetIdx_s];
    my $loc_tick2us1000_s = rba_IoExtFscSrv_Library::TimerTicks2usPreScaler(1,1) * 1000;

    # find the current diag set
    my $loc_SelDiagName_s = $$locConfig_configSet_ph{SEL}{SELDIAG};
    my @loc_diaSet_a = @{$$para_locConfig_ph{DIASET}};
    my $loc_diaSetIdx_s = 0;
    foreach my $loc_diaSet_ph (@loc_diaSet_a)
    {
        last if ($$loc_diaSet_ph{NAME} eq $loc_SelDiagName_s);
        $loc_diaSetIdx_s++;
    }

    # prepare report header and dump selected DiagSet
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{' Group'}{' Name'} = ' Value';
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'COMMON'}{'SELDIAG'} =
        $$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{NAME};
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'UPDATE'}{'UPDPERFLT'} =
        $$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{UPDPERFLT};
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'UPDATE'}{'UPDPEROK'} =
        $$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{UPDPEROK};

    # transfer and calculate diag infos for auto diagnosis
    ###########################################################################
    my @loc_fetConfigAd_a = @{$$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{AD_FDBK}};
    foreach my $loc_fetConfigAd_ph (@loc_fetConfigAd_a)
    {
        my $loc_fetName_s = $$loc_fetConfigAd_ph{NAME};

        # store all paramters in working folder
        ###########################################################
        # DSBLWIN
        $$work_diag_ph{PARA_AD}{$loc_fetName_s}{DSBLWIN}{VALUEP} = $$loc_fetConfigAd_ph{DSBLWIN};
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'AUTODIAG_' . $loc_fetName_s}{'DSBLWIN'} =
            $$loc_fetConfigAd_ph{DSBLWIN};
        # FILTERLEN
        $$work_diag_ph{PARA_AD}{$loc_fetName_s}{FILTERLEN}{VALUEP} = $$loc_fetConfigAd_ph{FILTERLEN};
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'AUTODIAG_' . $loc_fetName_s}{'FILTERLEN'} =
            $$loc_fetConfigAd_ph{FILTERLEN};
        # FILTERTYPE : 0 – reset, 1 – decrease
        $$work_diag_ph{PARA_AD}{$loc_fetName_s}{FILTERTYPE}{VALUEP} = $$loc_fetConfigAd_ph{FILTERTYPE};
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'AUTODIAG_' . $loc_fetName_s}{'FILTERTYPE'} =
            $$loc_fetConfigAd_ph{FILTERTYPE};

        # THRESVDS
        $$work_diag_ph{PARA_AD}{$loc_fetName_s}{THRESVDS}{VALUEP} = $$loc_fetConfigAd_ph{THRESVDS};
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'AUTODIAG_' . $loc_fetName_s}{'THRESVDS'} =
            $$loc_fetConfigAd_ph{THRESVDS};

        # store the diag values for leadin
        $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{('FSCQCV_VTHRS_AUTO_'.$loc_fetName_s.'_VDS')} =  {   'ACTION'    => 'threshold_v_gen',
                                                                                        'VALUE'     => $$loc_fetConfigAd_ph{THRESVDS},
                                                                                    };

        # THRESVSRC
        if (exists $$loc_fetConfigAd_ph{THRESVSRC})
        {
            $$work_diag_ph{PARA_AD}{$loc_fetName_s}{THRESVSRC}{VALUEP} = $$loc_fetConfigAd_ph{THRESVSRC};
            conf_process::Exit("ERROR: THRESVSRC not possible for $loc_fetName_s in diaset $$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{NAME}, " .
                               "this is only availabe for HighSide FETs.")
                if not ($loc_fetName_s =~ /HS/);

            # store the diag values for leadin
            $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{('FSCQCV_VTHRS_AUTO_'.$loc_fetName_s.'_VSRC')} = {   'ACTION'    => 'threshold_v_gen',
                                                                                            'VALUE'     => $$loc_fetConfigAd_ph{THRESVSRC},
                                                                                        };

            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'AUTODIAG_' . $loc_fetName_s}{'THRESVSRC'} =
                $$loc_fetConfigAd_ph{THRESVSRC};
        }

        # VDSERRTAB
        my @loc_fetConfigAd_a = sort(keys(%{$loc_fetConfigAd_ph}));
        foreach my $loc_fetConfigAd_s (@loc_fetConfigAd_a)
        {
            next if not($loc_fetConfigAd_s =~/VDSERRTAB_/);

            my $loc_fetConfigAdSrv_s = $loc_fetConfigAd_s;
            $loc_fetConfigAdSrv_s =~ s/VDSERRTAB_//;
            $loc_fetConfigAdSrv_s =~ s/N/n/;
            $loc_fetConfigAdSrv_s =~ s/FF/ff/;

            $$work_diag_ph{PARA_AD}{$loc_fetName_s}{VDSERRTAB}{$loc_fetConfigAdSrv_s} = 1;
            $$work_diag_ph{PARA_AD}{$loc_fetName_s}{VDSERRTAB}{$loc_fetConfigAdSrv_s} = 0
                if ($$loc_fetConfigAd_ph{$loc_fetConfigAd_s} == 0)
        }
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'AUTODIAG_' . $loc_fetName_s}{'VDSERRTAB'} =
            '[ONAT,ONBT,OFFAT,OFFBT] -> ' . sprintf("0x%02X", $$loc_fetConfigAd_ph{VDSERRTAB_OFFBT} |
                                                             ($$loc_fetConfigAd_ph{VDSERRTAB_OFFAT} << 1) |
                                                             ($$loc_fetConfigAd_ph{VDSERRTAB_ONBT}  << 2) |
                                                             ($$loc_fetConfigAd_ph{VDSERRTAB_ONAT}  << 3));


        # VSRCERRTAB
        if ($loc_fetName_s eq 'HS')
        {
            my @loc_fetConfigAd_a = sort(keys(%{$loc_fetConfigAd_ph}));
            foreach my $loc_fetConfigAd_s (@loc_fetConfigAd_a)
            {
                next if not($loc_fetConfigAd_s =~/VSRCERRTAB_/);

                my $loc_fetConfigAdSrv_s = $loc_fetConfigAd_s;
                $loc_fetConfigAdSrv_s =~ s/VSRCERRTAB_//;
                $loc_fetConfigAdSrv_s =~ s/N/n/;
                $loc_fetConfigAdSrv_s =~ s/FF/ff/;

                $$work_diag_ph{PARA_AD}{$loc_fetName_s}{VSRCERRTAB}{$loc_fetConfigAdSrv_s} = 1;
                $$work_diag_ph{PARA_AD}{$loc_fetName_s}{VSRCERRTAB}{$loc_fetConfigAdSrv_s} = 0
                    if ($$loc_fetConfigAd_ph{$loc_fetConfigAd_s} == 0);
            }
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'AUTODIAG_' . $loc_fetName_s}{'VSRCERRTAB'} =
                '[ONAT,ONBT,OFFAT,OFFBT] -> ' . sprintf("0x%02X", $$loc_fetConfigAd_ph{VSRCERRTAB_OFFBT}       |
                                                                 ($$loc_fetConfigAd_ph{VSRCERRTAB_OFFAT} << 1) |
                                                                 ($$loc_fetConfigAd_ph{VSRCERRTAB_ONBT}  << 2) |
                                                                 ($$loc_fetConfigAd_ph{VSRCERRTAB_ONAT}  << 3));
        }
    }

    # transfer and calculate diag infos for Prediagnosis
    ###########################################################################
    my @loc_fetConfigPd_a = @{$$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{PD_FDBK}};
    foreach my $loc_fetConfigPd_ph (@loc_fetConfigPd_a)
    {
        my $loc_fetName_s = $$loc_fetConfigPd_ph{NAME};

        # THRESVDS
        $$work_diag_ph{PARA_PD}{$loc_fetName_s}{THRESVDS}{VALUEP} = $$loc_fetConfigPd_ph{THRESVDS};
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'PREDIAG_' . $loc_fetName_s}{'THRESVDS'} =
            $$loc_fetConfigPd_ph{THRESVDS};

        # store the diag values for leadin
        $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{('FSCQCV_VTHRS_PRED_'.$loc_fetName_s.'_VDS')} =  {   'ACTION'    => 'threshold_v_gen',
                                                                                        'VALUE'     => $$loc_fetConfigPd_ph{THRESVDS},
                                                                                    };

        # THRESVSRC
        if (exists $$loc_fetConfigPd_ph{THRESVSRC})
        {
            $$work_diag_ph{PARA_PD}{$loc_fetName_s}{THRESVSRC}{VALUEP} = $$loc_fetConfigPd_ph{THRESVSRC};
            conf_process::Exit("ERROR: THRESVSRC not possible for $loc_fetName_s in diaset $$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{NAME}, " .
                               "this is only availabe for HighSide FETs.")
                if not ($loc_fetName_s =~ /HS/);
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'PREDIAG_' . $loc_fetName_s}{'THRESVSRC'} =
                $$loc_fetConfigPd_ph{THRESVSRC};

            # store the diag values for leadin
            $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{('FSCQCV_VTHRS_PRED_'.$loc_fetName_s.'_VSRC')} = {   'ACTION'    => 'threshold_v_gen',
                                                                                            'VALUE'     => $$loc_fetConfigPd_ph{THRESVSRC},
                                                                                        };
        }
    }

    # MINTIM
    ###########################################################################
    $$para_work_ph{'QCV'.$para_numSig_s}{GENLEADIN}{DIAG}{PDPSTIM} = $$work_diag_ph{PARA_PD}{MINTIM} = 
        ($$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{PD_MINTIM} / $loc_tick2us1000_s);
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'COMMON'}{'PD_ENABLE'} =
        $$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{PD_ENABLE};
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'COMMON'}{'PD_MINTIM'} =
        $$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{PD_MINTIM};
        
    # UPDPERFLT & UPDPEROK
    ###########################################################################
    $$work_diag_ph{UPDPERFLT} = 
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'UPDATE'}{'UPDPERFLT'} =
        $$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{UPDPERFLT};
    $$work_diag_ph{UPDPEROK} =
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'UPDATE'}{'UPDPEROK'} =
        $$para_locConfig_ph{DIASET}[$loc_diaSetIdx_s]{UPDPEROK};
}

####################################################################################################
#
# CheckConfigTac
#
# This routine creates the test actuation specific information.
# It is general !!!
#
# \param    [0] local configuration
#           [1] working hash
#           [2] temp hash
#           [3] report hash
#           [4] config set index
#           [5] signal number
#
####################################################################################################s
sub CheckConfigTac
{
    my $para_locConfig_ph   = $_[0];
    my $para_work_ph        = $_[1];
    # my $para_temp_ph        = $_[2];
    my $para_report_ph      = $_[3];
    my $para_configSetIdx_s = $_[4];
    my $para_numSig_s       = $_[5];

    # my $work_tac_ph = $$para_work_ph{'QCV'.$para_numSig_s}{TAC} = {};
    my $work_genTac_ph = $$para_work_ph{'QCV'.$para_numSig_s}{GENLEADIN}{TAC} = {};
    my $locConfig_configSet_ph  = $$para_locConfig_ph{CONFIGSET}[$para_configSetIdx_s];
    my $loc_tick2us1000_s = rba_IoExtFscSrv_Library::TimerTicks2usPreScaler(1,1) * 1000;

    my $loc_gainScBat_s = 19.25;
    $$para_work_ph{'QCV'.$para_numSig_s}{GENLEADIN}{DIAG}{GAINSCBAT}  = 'gain' . $loc_gainScBat_s;
    my $loc_gainHsLs_s  = 19.25;
    $$para_work_ph{'QCV'.$para_numSig_s}{GENLEADIN}{DIAG}{GAINHSLS}   = 'gain' . $loc_gainHsLs_s;

    # find the current Tac set
    my $loc_SelTacName_s = $$locConfig_configSet_ph{SEL}{SELTAC};
    my @loc_tacSet_a = @{$$para_locConfig_ph{TACSET}};
    my $loc_tacSetIdx_s = 0;
    foreach my $loc_tacSet_ph (@loc_tacSet_a)
    {
        last if ($$loc_tacSet_ph{NAME} eq $loc_SelTacName_s);
        $loc_tacSetIdx_s++;
    }

    # prepare report header and dump selected DiagSet
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'COMMON'}{'SELTAC'} =
        $$para_locConfig_ph{TACSET}[$loc_tacSetIdx_s]{NAME};

    # loop over fets
    my $loc_tacSet_ph = $$para_locConfig_ph{TACSET}[$loc_tacSetIdx_s];
    my @loc_fetConfig_a = @{$$para_locConfig_ph{TACSET}[$loc_tacSetIdx_s]{FDBK}};
    foreach my $loc_fetConfig_ph (@loc_fetConfig_a)
    {
        my $loc_fetName_s = $$loc_fetConfig_ph{NAME};

        # check is performed by FscSrv
        # write report file
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT_' . $loc_fetName_s}{'THRESVDS'} =
            $$loc_fetConfig_ph{THRESVDS};

        # store the tac values for leadin
        $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{('FSCQCV_VTHRS_TAC_'.$loc_fetName_s.'_VDS')} =   {   'ACTION'    => 'threshold_v_gen',
                                                                                        'VALUE'     => $$loc_fetConfig_ph{THRESVDS}
                                                                                    };
        # check Vsrc if existing
        if (exists $$loc_fetConfig_ph{THRESVSRC})
        {
            conf_process::Exit("ERROR: THRESVSRC not possible for $loc_fetName_s in diaset $$para_locConfig_ph{TACSET}[$loc_tacSetIdx_s]{NAME}, " .
                               "this is only availabe for HighSide FETs.")
                if not ($loc_fetName_s =~ /HS/);
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT_' . $loc_fetName_s}{'THRESVSRC'} =
                $$loc_fetConfig_ph{THRESVSRC};

            # store the tac values for leadin
            $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{('FSCQCV_VTHRS_TAC_'.$loc_fetName_s.'_VSRC')} =  {   'ACTION'    => 'threshold_v_gen',
                                                                                            'VALUE'     => $$loc_fetConfig_ph{THRESVSRC}
                                                                                        };
        }
    }

    # process SCBat1
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCBAT1_ACTTIMMAX'} =
    $$work_genTac_ph{SCBAT1_ACTTIMMAX} =        $$loc_tacSet_ph{SCBAT1}{ACTTIMMAX} / $loc_tick2us1000_s;
                                                # runtime correction is done in function AddMiscInfo, because count values are not yet available
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCBAT1_CURRISETIMMAXHS'} =
    $$para_work_ph{'QCV'.$para_numSig_s}{TAC}{GENH}{SCBAT1_CURRISETIMMAXHS} =
    $$work_genTac_ph{SCBAT1_CURRISETIMMAXHS} =  $$loc_tacSet_ph{SCBAT1}{ACTTIMMAX} / $loc_tick2us1000_s;
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCBAT1_CURRISETIMMAXHS'} =
    $$para_work_ph{'QCV'.$para_numSig_s}{TAC}{GENH}{SCBAT1_CURRISETIMMAXHS} =
    $$work_genTac_ph{SCBAT1_CURRISETIMMAXHS} =  $$loc_tacSet_ph{SCBAT1}{CURRISETIMMAXHS} / $loc_tick2us1000_s
                                                if (exists $$loc_tacSet_ph{SCBAT1}{CURRISETIMMAXHS});
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCBAT1_CURRISETIMMAXLS'} =
    $$para_work_ph{'QCV'.$para_numSig_s}{TAC}{GENH}{SCBAT1_CURRISETIMMAXLS} =
    $$work_genTac_ph{SCBAT1_CURRISETIMMAXLS} =  $$loc_tacSet_ph{SCBAT1}{CURRISETIMMAXLS} / $loc_tick2us1000_s;
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCBAT1_CURRISETIMMINHS'} =
    $$para_work_ph{'QCV'.$para_numSig_s}{TAC}{GENH}{SCBAT1_CURRISETIMMINHS} =
    $$work_genTac_ph{SCBAT1_CURRISETIMMINHS} =  $$loc_tacSet_ph{SCBAT1}{CURRISETIMMAXLS} / $loc_tick2us1000_s;
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCBAT1_CURRISETIMMINHS'} =
    $$para_work_ph{'QCV'.$para_numSig_s}{TAC}{GENH}{SCBAT1_CURRISETIMMINHS} =
    $$work_genTac_ph{SCBAT1_CURRISETIMMINHS} =  $$loc_tacSet_ph{SCBAT1}{CURRISETIMMINHS} / $loc_tick2us1000_s
                                                if (exists $$loc_tacSet_ph{SCBAT1}{CURRISETIMMINHS});
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCBAT1_DAC'} =
    $$work_genTac_ph{SCBAT1_DAC}             =  rba_IoExtFscSrv_Library::Ampere2Dac8Val(
                                                ($$loc_tacSet_ph{SCBAT1}{THRESCURR} / 1000),
                                                ($$para_locConfig_ph{CONFIGSET}[$para_configSetIdx_s]{CURRCOMP}{RES} / 1000),
                                                 $loc_gainScBat_s);

    # process SCGnd1
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCGND1_ACTTIMMAX'} =
    $$work_genTac_ph{SCGND1_ACTTIMMAX}       = $$loc_tacSet_ph{SCGND1}{ACTTIMMAX} / $loc_tick2us1000_s;
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCGND1_ACTTIMMIN'} =
    $$work_genTac_ph{SCGND1_ACTTIMMIN}       = $$loc_tacSet_ph{SCGND1}{ACTTIMMIN} / $loc_tick2us1000_s;
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCGND1_VOLTRISTIM'} =
    $$para_work_ph{'QCV'.$para_numSig_s}{TAC}{GENH}{SCGND1_VOLTRISTIM} =
    $$work_genTac_ph{SCGND1_VOLTRISTIM}      = $$loc_tacSet_ph{SCGND1}{VOLTRISTIM} / $loc_tick2us1000_s;
    if (exists $$loc_tacSet_ph{SCGND1}{THRESVDSHS})
    {
        $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{FSCQCV_VTHRS_TAC_SCGND1_HS_VDS} =    {   'ACTION'    => 'threshold_v_gen',
                                                                            'VALUE'     => $$loc_tacSet_ph{SCGND1}{THRESVDSHS}
                                                                        } ;
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCGND1_VTHRS_HS_VDS'} =
            $$loc_tacSet_ph{SCGND1}{THRESVDSHS};
    }
    if (exists $$loc_tacSet_ph{SCGND1}{THRESVDSLS})
    {
        $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{FSCQCV_VTHRS_TAC_SCGND1_LS_VDS} =    {   'ACTION'    => 'threshold_v_gen',
                                                                            'VALUE'     => $$loc_tacSet_ph{SCGND1}{THRESVDSLS}
                                                                        };                                                          
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCGND1_VTHRS_LS_VDS'} =
            $$loc_tacSet_ph{SCGND1}{THRESVDSLS};
    }

    # process SCGnd2 - opt
    if (exists $$loc_tacSet_ph{SCGND2})
    {
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCGND2_MEASTIMMAX'} =
        $$work_genTac_ph{SCGND2_MEASTIMMAX}      = $$loc_tacSet_ph{SCGND2}{MEASTIMMAX} / $loc_tick2us1000_s;
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCGND2_VOLTFALLTIM'} =
        $$para_work_ph{'QCV'.$para_numSig_s}{TAC}{GENH}{SCGND2_VOLTFALLTIM} =
        $$work_genTac_ph{SCGND2_VOLTFALLTIM}   = $$loc_tacSet_ph{SCGND2}{MEASTIMMAX} / $loc_tick2us1000_s;
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCGND2_VOLTFALLTIM'} =
        $$para_work_ph{'QCV'.$para_numSig_s}{TAC}{GENH}{SCGND2_VOLTFALLTIM} =
        $$work_genTac_ph{SCGND2_VOLTFALLTIM}   = $$loc_tacSet_ph{SCGND2}{DECAYTIMMAXHS} / $loc_tick2us1000_s
                                                   if (exists $$loc_tacSet_ph{SCGND2}{DECAYTIMMAXHS});
        if (exists $$loc_tacSet_ph{SCGND2}{THRESVSRCHS})
        {
            $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{FSCQCV_VTHRS_TAC_SCGND2_HS_VSRC} =
                {   'ACTION'    => 'threshold_v_gen',
                    'VALUE'     => $$loc_tacSet_ph{SCGND2}{THRESVSRCHS}
                } ;
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCGND2_VTHRS_HS_VSRC'} =
                $$loc_tacSet_ph{SCGND2}{THRESVSRCHS};
        }
                                                                            
    }

    # process SCHSLS
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCHSLS_ACTTIMMIN'} =
    $$work_genTac_ph{SCHSLS_ACTTIMMIN}       = $$loc_tacSet_ph{SCHSLS}{ACTTIMMIN} / $loc_tick2us1000_s;
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCHSLS_CURRISETIMMAX'} =
    $$work_genTac_ph{SCHSLS_CURRISETIMMAX}   = $$loc_tacSet_ph{SCHSLS}{CURRISETIMMAX} / $loc_tick2us1000_s;
    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCHSLS_DAC'} =
    $$work_genTac_ph{SCHSLS_DAC}             = rba_IoExtFscSrv_Library::Ampere2Dac8Val(
                                               ($$loc_tacSet_ph{SCHSLS}{THRESCURR} / 1000),
                                               ($$para_locConfig_ph{CONFIGSET}[$para_configSetIdx_s]{CURRCOMP}{RES} / 1000),
                                                $loc_gainHsLs_s);
    if (exists $$loc_tacSet_ph{SCHSLS}{THRESVDSHS})
    {
        $$para_work_ph{'QCV'.$para_numSig_s}{CODEDEFINE}{FSCQCV_VTHRS_TAC_SCHSLS_HS_VDS} = {  'ACTION'    => 'threshold_v_gen',
                                                                        'VALUE'     => $$loc_tacSet_ph{SCHSLS}{THRESVDSHS}
                                                                     };
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{'SCHSLS_VTHRS_HS_VDS'} =
            $$loc_tacSet_ph{SCHSLS}{THRESVDSHS};
    }
}

####################################################################################################
#
# UpdVarCalcPrerun
#
# This routine calculates the prerun time.
# It is config Set specific.
#
# \param    [0] local configuration
#           [1] working hash
#           [2] temp hash
#           [3] report hash
#           [4] config set index
#           [5] signal number
#           [6] configuration reference
#           [7] dac assignment list
#           [8] micro code variants
#           [9] path for file generation
#
####################################################################################################
sub UpdVarCalcPrerun
{
    my $para_locConfig_ph   = $_[0];
    my $para_work_ph        = $_[1];
    my $para_temp_ph        = $_[2];
    my $para_report_ph      = $_[3];
    my $para_configSetIdx_s = $_[4];
    my $para_numSig_s       = $_[5];
    my $para_confContent_ph = $_[6];
    my $para_dacAssign_ph   = $_[7];
    my $para_paths_ph       = $_[8];
    
    my $loc_ucVariants_ph       = $$para_work_ph{'QCV'.$para_numSig_s}{UC_VARIANTS};
    my $locConfig_configSet_ph  = $$para_locConfig_ph{CONFIGSET}[$para_configSetIdx_s];
    my $temp_checkPrerun_ph     = $$para_temp_ph{PRERUN} = {};

    # loop over all parameter to alter the parameter variants
    ###############################################################
    my @locConfig_configSetPara_a = @{$$locConfig_configSet_ph{PARA}};
    foreach my $locConfig_configSetPara_ph (@locConfig_configSetPara_a)
    {
        my $loc_paraName_s  = $$locConfig_configSetPara_ph{NAME};
        my $loc_paraValue_s = $$locConfig_configSetPara_ph{VALUEP};
        my $loc_paraCat_s   = $$locConfig_configSetPara_ph{CAT};

        # alter the variable-variant for each parameter
        $$loc_ucVariants_ph{'FSCQCV_VARIANT_V_' . $loc_paraName_s} = 'ENABLE'
            if ($loc_paraCat_s eq 'variable');

        # alter the HSLSDLY-variant
        $$loc_ucVariants_ph{FSCQCV_VARIANT_ACTDLYLSHS} = 'ENABLE'
            if (($loc_paraName_s eq 'ACTDLYLSHS') &&
                ($loc_paraValue_s > 0));
    }

    # check config for SCGND2 and set variant
    if (exists $$para_locConfig_ph{TACSET}[0]{SCGND2})
    {
        $$loc_ucVariants_ph{FSCQCV_VARIANT_SCGND2} = 'ENABLE';
    }

    # check config for PD_ENABLE and set variant
    if ($$para_locConfig_ph{DIASET}[0]{PD_ENABLE} ne 'true')
    {
        $$loc_ucVariants_ph{FSCQCV_VARIANT_PREDIAG} = 'DISABLE';
    }

    # do a pre-variant-select and count the commands
    ###############################################################
    {
        # Load the template file into the 'contents' member
        my $loc_string_main_s;
        open(TEMPLATE, '<' . $$para_paths_ph{scripts} . 'rba_IoExtFscQcv_uc_main.ct')
            or conf_process::Exit("ERROR: Unable to load \"" . $$para_paths_ph{scripts} . 'fscqcv_uc_main.ct' . "\"!");
        {
            local $/;
            $loc_string_main_s = <TEMPLATE>;
        }
        close(TEMPLATE);

        # call the variant handler (even though there are no variants)
        $$para_work_ph{'QCV'.$para_numSig_s}{COUNT} = {} if (not exists $$para_work_ph{'QCV'.$para_numSig_s}{COUNT});
        my $temp_countSig_ph = $$para_work_ph{'QCV'.$para_numSig_s}{COUNT};
        rba_IoExtFscSrv_Library::SelectVariant(\$loc_string_main_s, \$loc_string_main_s, \%{$loc_ucVariants_ph},
                                      "# FscQcv processing Main\n" );
        rba_IoExtFscSrv_Library::CountCodeLines(\$loc_string_main_s, \$loc_string_main_s, \%{$temp_countSig_ph},
                                      "# FscQcv counting Main\n");

        # check if there was already a counting result
        if (exists $$para_work_ph{'QCV'.$para_numSig_s}{COUNT})
        {
            # check that the values are the same (keys are same due to same µC template anyway)
            my @loc_tempCountSig_a = sort(keys(%{$temp_countSig_ph}));
            foreach my $loc_tempCountSig_s (@loc_tempCountSig_a)
            {
                if ($$temp_countSig_ph{$loc_tempCountSig_s} != $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{$loc_tempCountSig_s})
                {
                    conf_process::Exit("ERROR: The microcode (actually the prerun time) for multiple QCV must have the same variants. " .
                                       "This is not the case for Configset $$locConfig_configSet_ph{NAME}.");
                }
            }
        }
        else
        {
            # not existing yet - copy elements
            my @loc_tempCountSig_a = sort(keys(%{$temp_countSig_ph}));
            foreach my $loc_tempCountSig_s (@loc_tempCountSig_a)
            {
                $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{$loc_tempCountSig_s} = $$temp_countSig_ph{$loc_tempCountSig_s};
            }
        }
    }

    # recalculate the prerun length, it should be multiple of 2µs
    ###############################################################
    {
        # get the PRLNGTH value and the LS-HS Delay
        $$temp_checkPrerun_ph{CONF_PRLNGTH}   = $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{PRLNGTH}{VALUEP};
        $$temp_checkPrerun_ph{CONF_ACTDLYLSHS} = $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{ACTDLYLSHS}{VALUEP};

        # get the sum PRLNGTH compensation value and add ACTDLYLSHS
        $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH} = $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH1};
        $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH} += $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH2} if (exists $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH2});
        $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH} += $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH3} if (exists $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH3});
        $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH} += $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH4};
        $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH} += rba_IoExtFscSrv_Library::us2TimerTicksPreScaler(($$temp_checkPrerun_ph{CONF_ACTDLYLSHS}/ 1000), 1);
        
        $$temp_checkPrerun_ph{RUNTIME_TICKS} = $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{FSCQCV_COUNT_PRLNGTH};
        
        # first get the necessary runtime in ns
        $$temp_checkPrerun_ph{RUNTIME_TIME}  = rba_IoExtFscSrv_Library::TimerTicks2usPreScaler($$temp_checkPrerun_ph{RUNTIME_TICKS}, 1) * 1000;
        $$temp_checkPrerun_ph{TIME} = $$temp_checkPrerun_ph{RUNTIME_TIME};

        # second check if the configured one is higher, if yes: take this
        if ($$temp_checkPrerun_ph{TIME} < $$temp_checkPrerun_ph{CONF_PRLNGTH})
        {
            $$temp_checkPrerun_ph{TIME}  = $$temp_checkPrerun_ph{CONF_PRLNGTH};
        }
        $$temp_checkPrerun_ph{TICKS} = rba_IoExtFscSrv_Library::us2TimerTicksPreScaler(($$temp_checkPrerun_ph{TIME} / 1000), 1);

        # increment the current one to be multiple of 2000ns
        while (($$temp_checkPrerun_ph{TIME} % 2000) > 0)
        {
            $$temp_checkPrerun_ph{TICKS}++;
            $$temp_checkPrerun_ph{TIME} = rba_IoExtFscSrv_Library::TimerTicks2usPreScaler($$temp_checkPrerun_ph{TICKS}, 1) * 1000;

            # abort if there is no match 255 count
            # !!! the microcode does only care for the low byte!!!
            if ($$temp_checkPrerun_ph{TICKS} > 255)
            {
                conf_process::Exit("ERROR: It was not possible to find a prerunlength dividable by 2us and
                                    smaller than 255 counts for Configset $$locConfig_configSet_ph{NAME}. Please check the PRLNGTH config.");
            }
        }

        # write the now changed PRLNGTH 
        $$para_work_ph{'QCV'.$para_numSig_s}{PARA}{PRLNGTH}{VALUEP} = $$temp_checkPrerun_ph{TIME};
      
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'1. CONFIGURATION'}{PARAMETER}{PRLNGTH} .= " => $$temp_checkPrerun_ph{TIME} ns";
    }
}


####################################################################################################
#
# AddMiscInfo
#
# This add several signal specific information to the hash.
# It is config Set specific.
#
# \param    [0] local configuration
#           [1] working hash
#           [2] temp hash
#           [3] report hash
#           [4] config set index
#           [5] signal number
#           [6] configuration reference
#           [7] dac assignment list
#           [8] micro code variants
#           [9] path for file generation
#
####################################################################################################
sub AddMiscInfo
{
    my $para_locConfig_ph   = $_[0];
    my $para_work_ph        = $_[1];
    # my $para_temp_ph        = $_[2];
    my $para_report_ph      = $_[3];
    my $para_configSetIdx_s = $_[4];
    my $para_numSig_s       = $_[5];
    my $para_confContent_ph = $_[6];
    my $para_dacAssign_ph   = $_[7];
    my $para_paths_ph       = $_[8];

    my $locConfig_configSet_ph  = $$para_locConfig_ph{CONFIGSET}[$para_configSetIdx_s];
    my $loc_ucVariants_ph       = $$para_work_ph{'QCV'.$para_numSig_s}{UC_VARIANTS};

    # update the signal specific variant information
    ###############################################################
    # set the variant switches for QCV0 or QCV1
    if ($para_numSig_s == 0)
    {
        $$loc_ucVariants_ph{FSCQCV_VARIANT_QCV0} = 'ENABLE';
        $$loc_ucVariants_ph{FSCQCV_VARIANT_QCV1} = 'DISABLE';
    }
    elsif ($para_numSig_s == 1)
    {
        $$loc_ucVariants_ph{FSCQCV_VARIANT_QCV0} = 'DISABLE';
        $$loc_ucVariants_ph{FSCQCV_VARIANT_QCV1} = 'ENABLE';
    }
    else
    {
        conf_process::Exit("ERROR: Only 2 QCV supported. ");
    }

    # check BIMP or CSS mode
    if ($$para_work_ph{'QCV'.$para_numSig_s}{ACMODE} eq 'BIMP')
    {
        $$loc_ucVariants_ph{FSCQCV_VARIANT_RECAP_CSS}   = 'DISABLE';
        $$loc_ucVariants_ph{FSCQCV_VARIANT_RECAP_BIMP}  = 'ENABLE';
    }
    else
    {
        $$loc_ucVariants_ph{FSCQCV_VARIANT_RECAP_CSS}   = 'ENABLE';
        $$loc_ucVariants_ph{FSCQCV_VARIANT_RECAP_BIMP}  = 'DISABLE';
    }    
    
    # correct the paramters by runtime effects
    ###############################################################
    # loop over all parameters
    my @loc_work_a = sort(keys(%{$$para_work_ph{'QCV'.$para_numSig_s}}));
    foreach my $loc_work_s (@loc_work_a)
    {
        my $loc_workPara_ph;
        my $confCont_para_ph;

        if ($loc_work_s =~ m/NORMAL/)
        {
            $loc_workPara_ph = $$para_work_ph{'QCV'.$para_numSig_s}{NORMAL}{PARA};
            $confCont_para_ph = $$para_confContent_ph{NORMAL};
        }
        elsif ($loc_work_s =~ m/RECAP/)
        {
            $loc_workPara_ph = $$para_work_ph{'QCV'.$para_numSig_s}{RECAP}{PARA};
            $confCont_para_ph = $$para_confContent_ph{RECAP};
        }
        elsif ($loc_work_s =~ m/PARA/)
        {
            $loc_workPara_ph = $$para_work_ph{'QCV'.$para_numSig_s}{PARA};
            $confCont_para_ph = $$para_confContent_ph{PARA};
        }
        else
        {
            next;
        }

        # get the correction value
        my @loc_workPara_a = sort(keys(%{$loc_workPara_ph}));
        foreach my $loc_workPara_s (@loc_workPara_a)
        {
            my $loc_paraCorrVal_s = 0;
            $loc_paraCorrVal_s = $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{'FSCQCV_COUNT_' . uc $loc_workPara_s}
                if (exists $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{'FSCQCV_COUNT_' . uc $loc_workPara_s});
            $$loc_workPara_ph{$loc_workPara_s}{CORRECTION} = $loc_paraCorrVal_s;

            # convert to hex units
            if ($$confCont_para_ph{$loc_workPara_s}{UNIT} eq 'time')
            {
                # convert time to timer ticks
                $$loc_workPara_ph{$loc_workPara_s}{VALUEH} =
                    rba_IoExtFscSrv_Library::us2TimerTicks($$loc_workPara_ph{$loc_workPara_s}{VALUEP} / 1000)
                                                            - $loc_paraCorrVal_s;
                $$loc_workPara_ph{$loc_workPara_s}{VALUEH} = 0 if ($$loc_workPara_ph{$loc_workPara_s}{VALUEH} < 0);
            }
            elsif ($$confCont_para_ph{$loc_workPara_s}{UNIT} eq 'current')
            {
                # convert current to DAC values
                $$loc_workPara_ph{$loc_workPara_s}{VALUEH} =
                    rba_IoExtFscSrv_Library::Ampere2Dac8Val(($$loc_workPara_ph{$loc_workPara_s}{VALUEP} / 1000),
                                                            ($$locConfig_configSet_ph{CURRCOMP}{RES} / 1000),
                                                            $$locConfig_configSet_ph{CURRCOMP}{GAIN})
                                                            - $loc_paraCorrVal_s;
                $$loc_workPara_ph{$loc_workPara_s}{VALUEH} = 0 if ($$loc_workPara_ph{$loc_workPara_s}{VALUEH} < 0);
            }
            else
            {
                # nothing to do, only time and current processed at the moment
            }

            # add the limitation for PWMxHT
            if (exists $$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX})
            {
                my $loc_limitingPara_s;

                # this is an array of hash names, can be of a length of either 2 or 3
                # length of 2 is for dependecies to paramter, e.g. {PARA}{PWM1PER}
                # length of 3 is for dependecies to dataset elements, e.g. {RECAP}{PARA}{PWM1HT}
                if (scalar(@{$$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX}}) == 2)
                {
                    $$loc_workPara_ph{$loc_workPara_s}{VALUEH_MAX} = $$para_work_ph{'QCV'.$para_numSig_s}{$$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX}[0]}{$$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX}[1]}{VALUEH};
                    $loc_limitingPara_s = $$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX}[1];
                }
                elsif (scalar(@{$$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX}}) == 3)
                {
                    $$loc_workPara_ph{$loc_workPara_s}{VALUEH_MAX} = $$para_work_ph{'QCV'.$para_numSig_s}{$$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX}[0]}{$$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX}[1]}{$$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX}[2]}{VALUEH};
                    $loc_limitingPara_s = $$confCont_para_ph{$loc_workPara_s}{VALUEH_MAX}[2];
                }
                else
                {
                    conf_process::Exit("ERROR: The definition of VALUEH_MAX in element $loc_workPara_s is not valid. This is an internal error, please contact the component owner.");
                }

                # now check that the limitation is met for the init values
                if ($$loc_workPara_ph{$loc_workPara_s}{VALUEH} > $$loc_workPara_ph{$loc_workPara_s}{VALUEH_MAX})
                {
                    conf_process::Exit("ERROR: The configured value for $loc_workPara_s is higher than the $loc_limitingPara_s in ConfigSet $para_configSetIdx_s. ");
                }
            }
        }
    }

    # correct the TAC timings by runtime effects
    ###############################################################
    my $work_genTac_ph = $$para_work_ph{'QCV'.$para_numSig_s}{GENLEADIN}{TAC};

    my @loc_genTac_a = sort(keys(%{$work_genTac_ph}));
    foreach my $loc_genTacElem_s (@loc_genTac_a)
    {
        # skip the ones there is no correction value and correct the others
        next if (not exists $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{('FSCQCV_COUNT_' . $loc_genTacElem_s)});
        $$work_genTac_ph{$loc_genTacElem_s} -= $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{('FSCQCV_COUNT_' . $loc_genTacElem_s)};
        # add the compensation info to the report file
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'3. DIAGNOSIS'}{'TESTACT'}{$loc_genTacElem_s} .=
            ' - ' . $$para_work_ph{'QCV'.$para_numSig_s}{COUNT}{('FSCQCV_COUNT_' . $loc_genTacElem_s)} . ' = ' . $$work_genTac_ph{$loc_genTacElem_s};
    }

    # add some defines for leadin
    ###############################################################
    my $loc_stateFlagNum_s = $$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{STATEN};
    $loc_stateFlagNum_s += 2 if ($$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{STATE} =~ /start/);

    $$para_work_ph{'QCV'.$para_numSig_s}{GENLEADIN}{DEFINE} = 
    {   'GAIN'         => 'gain' . $$locConfig_configSet_ph{CURRCOMP}{GAIN},
        'HS'           => $$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{HSFET},
        'SELFBK_HS_S'  => $$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{HSFET} . 's',
        'SELFBK_HS_V'  => $$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{HSFET} . 'v',
        'LS'           => $$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{LSFET},
        'SELFBK_LS_V'  => $$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{LSFET} . 'v',
        'START'        => $$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{START},
        'STATE_H'      => 'f' . $loc_stateFlagNum_s,
        'STATE_L'      => '_f' . $loc_stateFlagNum_s,
    };
        
    $$para_work_ph{'QCV'.$para_numSig_s}{GENLEADIN}{DEFINE}{DACCONDH} .= 'l' if ($$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{SENSEN} == 4);
    $$para_work_ph{'QCV'.$para_numSig_s}{GENLEADIN}{DEFINE}{DACCONDL} .= 'l' if ($$para_work_ph{'QCV'.$para_numSig_s}{HWCONF}{SENSEN} == 4);
}


####################################################################################################
# the following merging of the hashes will be used
#     +--------------------+                                                 
#     | WORK               |                                                 
#     | + PBSET 1          |  (merge the PBSETs into)
#     |   + SIGNAL 1       |  (one LCS, that are same) +--------------------+
#     |   + SIGNAL 2       |                           | WORK_OPT           |
#     | + PBSET 2          |------------\\             | + LCSET 1          |
#     |   + SIGNAL 1       |             \\------------|   + SIGNAL 1       |
#     |   + SIGNAL 2       |                           |   + SIGNAL 2       |
#     | + PBSET 3          |                           | + LCSET 2          |
#     |   + SIGNAL 1       |                           |   + SIGNAL 1       |
#     +--------------------+                           +--------------------+
#                | (merge the signals)                           | (merge the signals) 
#                | (inside a PBSET)                              | (inside a PBSET)               
#     +--------------------+                           +--------------------+
#     | WORK_MERGE         |                           | WORK_OPT_MERGE     |
#     | + PBSET 1          |                           | + LCSET 1          |
#     | + PBSET 2          |                           | + LCSET 2          |
#     | + PBSET 3          |                           +--------------------+
#     +--------------------+                                     |           
#                | (merge the PBSETs)                            | (merge the PBSETs)          
#                |                                               |           
#     +--------------------+                           +--------------------+
#     | WORK_MERGE         |                           | WORK_OPT_MERGE_ALL |
#     +--------------------+                           +--------------------+
#                              
####################################################################################################
####################################################################################################
#
# OptimizeHash
#
# This routine optimizes the WORK hash to reduce equal config sets
#
# \param    [0] working hash
# \param    [1] pointer to destination hash
# \param    [2] pointer to temp hash
#
####################################################################################################
sub OptimizeHash
{
    my $para_src_pa     = $_[0];
    my $para_dest_pa    = $_[1];

    my $loc_configSetDestIdx_s = 0;
    
    # loop over all source configsets
    my @loc_configSetSrc_a = @{$para_src_pa};
    foreach my $loc_configSetSrc_ph (@loc_configSetSrc_a)
    {
        # loop over the existing dest array to try
        # to find a matching one, first time this loop will be skipped
        my $loc_lcsMatch_s = 0;
        my $loc_configSetDestTempIdx_s = 0;
        my @loc_configSetDest_a = @{$para_dest_pa};
        foreach my $loc_configSetDest_ph (@loc_configSetDest_a)
        {
            my $loc_sigMatch_s = 1;
            
            # check if the number of elements are different - the go next
            # "-1" because below PBNAME_ALL is added
            if (scalar(keys(%{$loc_configSetSrc_ph})) != (scalar(keys(%{$loc_configSetDest_ph})) - 1))
            {
                $loc_sigMatch_s = 0;
                next;
            };
            
            # go into each source signal
            my @loc_configSetSrcSig_a = sort(keys(%{$loc_configSetSrc_ph}));
            foreach my $loc_configSetSrcSig_s (@loc_configSetSrcSig_a)
            {
                # ignore the PBNAME
                next if ($loc_configSetSrcSig_s =~ /^PBNAME/);

                # check if the signal is there in the Dest buffer and
                # that the content matches, else goto next buffer
                if ((not exists $$loc_configSetDest_ph{$loc_configSetSrcSig_s}) ||
                    ((Compare ($$loc_configSetSrc_ph{$loc_configSetSrcSig_s}, 
                               $$loc_configSetDest_ph{$loc_configSetSrcSig_s}))[0] == 0)) 
                {
                    $loc_sigMatch_s = 0;
                    last ;
                }
            }
            
            # all signals are same, store the index
            if ($loc_sigMatch_s == 1)
            {
                $loc_lcsMatch_s = 1;

                # copy the PBNAME
                push (@{$$loc_configSetDest_ph{PBNAME_ALL}}, $$loc_configSetSrc_ph{PBNAME});
                # store OPT at the src
                $$loc_configSetSrc_ph{PBNAME_OPT} = $$loc_configSetDest_ph{PBNAME};
                
                # end searching
                last;
            }
        }
        
        # check if a new one has to be created
        if ($loc_lcsMatch_s == 0)
        {
            # create hash to be filled and pushed
            my %loc_tempDest_h;

            # go into each source signal
            my @loc_configSetSrcSig_a = sort(keys(%{$loc_configSetSrc_ph}));
            foreach my $loc_configSetSrcSig_s (@loc_configSetSrcSig_a)
            {
                # ignore the PBNAME
                next if ($loc_configSetSrcSig_s =~ /^PBNAME/);
                
                # copy the signal hash - or actually the pointer
                $loc_tempDest_h{$loc_configSetSrcSig_s} = $$loc_configSetSrc_ph{$loc_configSetSrcSig_s};
            }
            # create PBNAME
            $loc_tempDest_h{PBNAME} = '_Lcs' . $loc_configSetDestIdx_s;

            # copy PBNAME_ALL
            $loc_tempDest_h{PBNAME_ALL} = [] if (not exists $loc_tempDest_h{PBNAME_ALL});
            push (@{$loc_tempDest_h{PBNAME_ALL}}, $$loc_configSetSrc_ph{PBNAME});

            # store OPT at the src
            $$loc_configSetSrc_ph{PBNAME_OPT} = $loc_tempDest_h{PBNAME};
            
            # push the full 
            push (@{$para_dest_pa}, \%loc_tempDest_h);
            
            # new dest created, increment cIdx
            $loc_configSetDestIdx_s++;
        }
    }
}

####################################################################################################
#
# MergeWork_Signal
#
# This routine merges the signals in the configset array of the WORK array to
# the configset specific WORK_MERGE_SIG array.
#
# \param    [0] working hash
# \param    [1] pointer to destination hash
#
####################################################################################################
sub MergeWork_Signal
{
    my $para_src_pa     = $_[0];
    my $para_dest_pa    = $_[1];

    # merge the hashes
    #########################################################################
    # loop over all configsets
    my @loc_configSetSrc_a = @{$para_src_pa};
    my $loc_configSetSrcIdx_s = 0;
    foreach my $loc_configSetSrc_ph (@loc_configSetSrc_a)
    {
        # loop over all signals in this configset
        my @loc_configSetSig_a = sort(keys(%{$loc_configSetSrc_ph}));
        foreach my $loc_configSetSig_s (@loc_configSetSig_a)
        {
            my $loc_configSetSig_ph = $$loc_configSetSrc_ph{$loc_configSetSig_s};

            # skip the meta information
            next if ($loc_configSetSig_s =~ /^PBNAME/);
            
            # loop over all elements in this configset
            my @loc_configSetSigElem_a = sort(keys(%{$loc_configSetSig_ph}));
            foreach my $loc_configSetSigElem_s (@loc_configSetSigElem_a)
            {
                my $loc_configSetSigElem_ph = $$loc_configSetSig_ph{$loc_configSetSigElem_s};

                my @loc_return_a = Merge($loc_configSetSigElem_ph,
                                         $$para_dest_pa[$loc_configSetSrcIdx_s]{$loc_configSetSigElem_s});

                if ($loc_return_a[0])
                {
                    # merge was fine
                    $$para_dest_pa[$loc_configSetSrcIdx_s]{$loc_configSetSigElem_s} = $loc_return_a[2];
                }
                else
                {
                    conf_process::Exit("ERROR: The merge work hash was not possible, $loc_return_a[1]");
                }
            }
        }
        # add the number of signals merged to destination
        if (not exists $$loc_configSetSrc_ph{noQCV})
        {
            $$para_dest_pa[$loc_configSetSrcIdx_s]{NOFSIG} = scalar (@loc_configSetSig_a);
            $$para_dest_pa[$loc_configSetSrcIdx_s]{NOFSIG}-- if (exists $$loc_configSetSrc_ph{PBNAME});
            $$para_dest_pa[$loc_configSetSrcIdx_s]{NOFSIG}-- if (exists $$loc_configSetSrc_ph{PBNAME_ALL});
            $$para_dest_pa[$loc_configSetSrcIdx_s]{NOFSIG}-- if (exists $$loc_configSetSrc_ph{PBNAME_OPT});
        }
        else
        {
            $$para_dest_pa[$loc_configSetSrcIdx_s]{NOFSIG} = 0;
        }
            
        # add the PBNAME and PBNAME_ALL
        $$para_dest_pa[$loc_configSetSrcIdx_s]{PBNAME} = $$loc_configSetSrc_ph{PBNAME};
        $$para_dest_pa[$loc_configSetSrcIdx_s]{PBNAME_ALL} = $$loc_configSetSrc_ph{PBNAME_ALL}
            if (defined $$loc_configSetSrc_ph{PBNAME_ALL});
        $$para_dest_pa[$loc_configSetSrcIdx_s]{PBNAME_OPT} = $$loc_configSetSrc_ph{PBNAME_OPT}
            if (defined $$loc_configSetSrc_ph{PBNAME_OPT});
        
        $loc_configSetSrcIdx_s++;
    }
}

####################################################################################################
#
# CompareMergeSigHash
#
# This routine merges the signals in the configset array of the WORK_MERGE_SIG array to
# the WORK_OPT_MERGE_ALL hash.
#
# \param    [0] working hash
# \param    [1] pointer to destination hash
# \param    [2] hash tag include
#
####################################################################################################
sub MergeSignal_All
{
    my $para_src_pa     = $_[0];
    my $para_dest_ph    = $_[1];

    # merge the hashes
    #########################################################################
    # loop over all configsets
    my @loc_configSetSrc_a = @{$para_src_pa};
    foreach my $loc_configSetSrc_ph (@loc_configSetSrc_a)
    {
        # loop over all elements in this configset
        my @loc_configSetElem_a = sort(keys(%{$loc_configSetSrc_ph}));
        foreach my $loc_configSetElem_s (@loc_configSetElem_a)
        {
            my $loc_configSetElem_ph = $$loc_configSetSrc_ph{$loc_configSetElem_s};

            my @loc_return_a = Merge($loc_configSetElem_ph,
                                     $$para_dest_ph{$loc_configSetElem_s});

            if ($loc_return_a[0])
            {
                # merge was fine
                $$para_dest_ph{$loc_configSetElem_s} = $loc_return_a[2];
            }
            else
            {
                conf_process::Exit("ERROR: The merge signal hash was not possible, $loc_return_a[1]");
            }
        }
    }
    # add the number of config sets to the destination
    $$para_dest_ph{NOFCONFIGSETS} = scalar (@loc_configSetSrc_a);
}

####################################################################################################
#
# Merge
#
# Merges two given hashes or arrays. Merge follows references which must be of the same type
# (hash or array referernce). Two references are considered as equal if the contents of the referred
# objects are the same.
# Merge of hashes: Keys which appear in both hashes must have the same hash value or the same type
#                  of reference (array or hash reference). In case of a reference Merge merges
#                  the referred objects recursively.
#                  Keys which are unique to one of the hashes are just copied to the merged hash.
# Merge of arrays: The merged array contains the elements of both arrays. Elements of the second
#                  array which already exist in the first array (i.e. same, recursively checked
#                  content) are ignored.
#
# \param   $_[0] Reference to first object (hash or array)
# \param   $_[1] Reference to second object (hash or array)
#
# \return  List (bool, string, reference to hash or array)
# \retval  [0] Result of merge (0: failure / 1: success)
#          [1] Error text in case of failed merge
#          [2] Reference to merged object (hash or array)
#
####################################################################################################
sub Merge
{
    my $obj1 = $_[0];       # Reference to first hash or array
    my $obj2 = $_[1];       # Reference to second hash or array

    my $ref1 = ref($obj1);  # Type of first reference
    my $result = 1;         # Result of merge
    my $errorText = "";     # Error text
    my $mergeOut;           # Reference to merged object

    # check if this is a scalar
    if ((defined $obj1) && ($ref1 eq ''))
    {
        # this is not a ref but a scalar
        if ((defined $obj2) && ($obj2 ne $obj1))
        {
            # scalars not equal
            $errorText = 'different';
            $mergeOut = undef;
        }
        else
        {
            $mergeOut = $obj1;
        }
    }
    elsif ((defined $obj1) && ($ref1 eq 'HASH'))
    {
        # Merge the two hashes
        my %mergedHash;     # Merged hash

        # Reference to merged object
        $mergeOut = \%mergedHash;

        # First generate a merged hash with all keys of both input hashes
        # The hash value is a reference to an array which contains the hash values of both intput hashes
        # In case of a unique key the array will only consist of one element
        foreach my $key (keys(%{$obj1}))
        {
            push(@{$mergedHash{$key}}, $obj1->{$key});
        }
        foreach my $key (keys(%{$obj2}))
        {
            push(@{$mergedHash{$key}}, $obj2->{$key});
        }

        # Loop through all keys of the merged hash
        foreach my $key (keys(%mergedHash))
        {
            # same keys have to be checke too, because the depth must be correctly used.
            # The same keys exists in both hashes
            my $val1 = $mergedHash{$key}->[0];  # Hash value of the first hash
            my $val2 = $mergedHash{$key}->[0];  # Hash value of the first hash again
            $val2 = $mergedHash{$key}->[1] if (exists $mergedHash{$key}->[1]);  # Hash value of the second hash

            if(defined($val1) && defined($val2))
            {
                # If both values are defined => Compare their content
                if (($val1 eq $val2) ||
                    (ref($val1) && (ref($val1) eq  ref($val2))))
                {
                    # Same content => copy the value directly into the hash value
                    # $mergedHash{$key} = $val1;
                    # or
                    # Value is a reference and the reference is of the same type
                    # => Merge the referred objects recursively
                    ($result, $errorText, $mergedHash{$key}) = Merge($val1, $val2);
                }
                elsif ($val1 ne $val2)
                {
                    # values different, end merge here
                    $mergeOut = undef;
                    $errorText = 'different';
                }
                else
                {
                    # ERROR: Different values or different reference types
                    $errorText = " :\nCannot merge '$val1' and '$val2'!";
                    $result = 0;
                }
            }
            elsif (!defined($val1) && !defined($val2))
            {
                # If both values are undefined => set the hash value to undef as well
                $mergedHash{$key} = undef;
            }
            else
            {
                # ERROR: One value is defined, whereas the other isn't
                if(!defined($val1))
                {
                    $errorText = " :\nCannot merge 'UNDEF' and '$val2'!";
                }
                else
                {
                    $errorText = " :\nCannot merge '$val1' and 'UNDEF'!";
                }
            }

            if ($result == 0)
            {
                # Merge failed => prepend name of current hash key to error message '->{x}
                $errorText = '->{"'.$key.'"}'.$errorText;
                $mergeOut = undef;
                # Break off loop
                last;
            }
        }
    }
    elsif ((defined $obj1) && ($ref1 eq 'ARRAY'))
    {
        my $ctLastMatch_s = scalar(@{$obj1});   # stores the array index in the merged buffer the match was found
        my @mergedArray = @{$obj1};             # Copy all elements of the first array to the merged array

        # Loop through all elements of the second array
        foreach my $elem2 (@{$obj2})
        {
            my $ctElem1 = 0;    # Counter for elements of the first array

            # Compare current element from second array with each elements in first array
            # Break off loop if there is an identical element in the first array
            while ($ctElem1 < @{$obj1})
            {
                if ((Compare($elem2, $obj1->[$ctElem1]))[0])
                {
                    # remember the last match
                    $ctLastMatch_s = $ctElem1;
                    last ;
                }
                $ctElem1++;
            }

            # check if the last Elem1 was checked (and no match was found)
            # Only push the current element to the merged array, if it is not already present in
            # the first array (i.e. the loop has not been broken off)
            if ($ctElem1 >= @{$obj1})
            {
                if (($ctLastMatch_s + 1) >= scalar(@mergedArray))
                {
                    # put it to the end via push(), because splice generates a warning used with an index outside
                    # but does the right putting this to the end
                    push (@mergedArray, $elem2);
                }
                else
                {
                    # put it to the next position, if it is somewhere in the middle
                    splice (@mergedArray, ($ctLastMatch_s + 1), 0, $elem2);
                }
            }
            else
            {
                # do nothing, continue searching
            }
        }

        # Reference to merged object:
        # Refer to first array if no new elements have been added from the second array
        # Else refer to the merged array
        if (scalar(@mergedArray) == scalar(@{$obj1}))
        {
            $mergeOut = $obj1;
        }
        else
        {
            $mergeOut = \@mergedArray;
        }
    }
    elsif ((defined $obj1) && ($ref1 eq 'SCALAR'))
    {
        my $scalar_s;
        # merge the scalars
        ($result, $errorText, $scalar_s) = Merge($$obj1, $$obj2);
        $mergeOut = \$scalar_s;
    }
    elsif (not defined $obj1)
    {
        $errorText = "obj1 undef";
        $mergeOut = undef;
    }
    else
    {
        # Only references to hashes or array are supported
        $errorText = " :\nReference to '$ref1' not supported ($obj1, $obj2)!";
        $result = 0;
    }

    # Return result of merge, error text and reference to merged object
    return ($result, $errorText, $mergeOut);
}


####################################################################################################
#
# Compare
#
# Compares two given objects. It follows references which must be of the same type. Two references
# are considered as equal if the contents of the referred objects are the same.
# Supported references types are HASH, ARRAY, SCALAR and REF
#
# \param   $_[0] Reference to first object
# \param   $_[1] Reference to second object
#
# \return  List (bool, string)
# \retval  [0] Result of comparision (0: different content / 1: same content)
#          [1] Error text in case of different content
#
####################################################################################################
sub Compare
{
    my $obj1 = $_[0];       # Reference to first object
    my $obj2 = $_[1];       # Reference to second object
    my $result = 1;         # Result of merge
    my $ref1 = ref $obj1;   # Type of first reference
    my $ref2 = ref $obj2;   # Type of second reference
    my $errorText = "";     # Error text

    if(!$ref1 && !$ref2)
    {
        # Both are scalars
        if(defined($obj1) && (defined $obj2))
        {
            # Both are defined
            if($obj1 ne $obj2)
            {
                # ERROR: Different content
                $errorText = " :\nUnequal values '$obj1' and '$obj2'!";
                $result = 0;
            }
        }
        elsif(defined($obj1) || defined($obj2))
        {
            # ERROR: One value is defined, whereas the other isn't
            if(!defined($obj1))
            {
                $errorText = " :\nUnequal values 'UNDEF' and '$obj2'!";
            }
            else
            {
                $errorText = " :\nUnequal values '$obj1' and 'UNDEF'!";
            }
            $result = 0;
        }
        # Else: Both are undefined => OK
    }
    elsif($ref1 ne $ref2)
    {
        # Not the same reference type
        if(!defined($obj1))
        {
            $obj1 = 'UNDEF';
        }
        elsif(!defined($obj2))
        {
            $obj2 = 'UNDEF';
        }
        $errorText = " :\nUnequal references '$obj1' and '$obj2'!";
        $result = 0;
    }
    # Both are references of same type
    elsif($obj1 == $obj2)
    {
        # Exactly the same reference
    }
    elsif($ref1 eq 'SCALAR' || $ref1 eq 'REF')
    {
        # Reference to scalar or to another reference => recursively compare the referred objects
        ($result, $errorText) = Compare(${$obj1}, ${$obj2});
        if(!$result)
        {
            # ERROR: Referred objects are different => prepend referencing arrow '->' to error text
            $errorText = '->'.$errorText;
        }
    }
    elsif($ref1 eq 'ARRAY')
    {
        # Compare arrays
        if($#{$obj1} == $#{$obj2})
        {
            # Arrays have the same number of elements

            # Loop through all elements of the arrays
            my $i = 0;
            foreach my $elem1 (@{$obj1})
            {
                # Recursively compare the elements with the same index
                ($result, $errorText) = Compare($elem1, $obj2->[$i]);
                if(!$result)
                {
                    # ERROR: Array elements are different => prepend index of failing element '->[x]'
                    $errorText = '->['.$i.']'.$errorText;
                    last;
                }
                $i++;
            }
        }
        else
        {
            # ERROR: Different number of elements
            $errorText = "->[] :\nUnequal number of elements in $obj1 and $obj2: ".
                scalar(@{$obj1})." / ".scalar(@{$obj2})."!";
            $result = 0;
        }
    }
    elsif($ref1 eq 'HASH')
    {
        # Compare hashes

        my @keys1 = keys(%{$obj1});     # List of all keys of first hash
        my @keys2 = keys(%{$obj2});     # List of all keys of second hash

        if(scalar(@keys1) == scalar(@keys2))
        {
            # Same number of keys

            # Loop through all keys of first hash
            foreach my $key (@keys1)
            {
                if(!exists($obj2->{$key}))
                {
                    $errorText = "->{$key} :\nKey does not exist in both hashes!";
                    $result = 0;
                    last;
                }
                # Recursively compare the values with the same key
                ($result, $errorText) = Compare($obj1->{$key}, $obj2->{$key});
                if(!$result)
                {
                    # ERROR: Hash values are different => prepend name of failing key '->{x}'
                    $errorText = '->{"'.$key.'"}'.$errorText;
                    last;
                }
            }
        }
        else
        {
            # ERROR: Different number of keys
            $errorText = "->{} :\nUnequal number of keys in $obj1 and $obj2: ".
                scalar(@keys1)." / ".scalar(@keys2)."!";
            $result = 0;
        }
    }
    else
    {
        # ERROR: Only references types HASH, ARRAY, SCALAR and REF are supported
        $errorText = " :\nReference to '$ref1' not supported!";
    }

    # Return result of comparison and error text
    return ($result, $errorText);
}

####################################################################################################
#
# ExtractPostBuildSuffix
#
# checks and extracts the post build extension, returns "" if no extension
#
# \param   $_[0] name of the postbuld data set
#
# \return  string for the post build extension including the leading "_", "" if none
#
####################################################################################################
sub ExtractPostBuildSuffix
{
    my $DataSetName_s = shift;
    my $PBVar_s;

    if($DataSetName_s =~ /^rba_IoExtFscQcv_ConfigSet$/)
    {
        $PBVar_s = "";
    }
    elsif($DataSetName_s =~ /^rba_IoExtFscQcv_ConfigSet(_.+)$/)
    {
        $PBVar_s = $1;
    }
    else
    {
        conf_process::Exit( "ERROR: $DataSetName_s is not a valid PostBuild configuration name!\n".
                            "Valid names are: rba_IoExtFscQcv_ConfigSet or rba_IoExtFscQcv_ConfigSet_<PostbuildName>");
    }

    return $PBVar_s;
}


#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
    return(1);
}
