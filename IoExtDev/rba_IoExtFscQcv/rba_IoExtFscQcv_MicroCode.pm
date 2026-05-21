package rba_IoExtFscQcv_MicroCode;

use conf_process;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
#
# CreateMemlay
#
# This routine creates the memory layout on the chip.
# It is channel specific.
#
# \param    [0] working hash
#           [1] temp hash
#           [2] report hash
#           [3] config set index
#           [4] device/channel/sequence
#           [5] signal number
#           [6] additional variabel pointer
#           [7] configuration reference
#
####################################################################################################
sub CreateMemlay
{
    my $para_work_ph        = $_[0];
    my $para_temp_ph        = $_[1];
    my $para_report_ph      = $_[2];
    my $para_configSetIdx_s = $_[3];
    my $para_devChSeq_s     = $_[4];
    my $para_numSig_s       = $_[5];
    my $para_addVar_ph      = $_[6];
    my $para_confContent_ph = $_[7];
    my $loc_workSig_ph        = $$para_work_ph{'QCV'.$para_numSig_s};

    my $work_memlayDevCh_pa = $$loc_workSig_ph{MEMLAY} = [];
    
    # first determine device, channel and sequencer
    $para_devChSeq_s =~ /DEV([\d]+)CH([\d]+)SEQ([\d]+)/;
    my $loc_numDev_s    = $1;
    my $loc_numCh_s     = $2;
    my $loc_numSeq_s    = $3;

    # clear address counter when unused
    $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT} = 0
        if (not exists $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT});

    $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'2. DRAM_LAYOUT'}{' Group'}{' Name'} = ' Rel. Adress';

    # locate normal dataset first
    ###############################################################
    if ($$loc_workSig_ph{NORMAL}{CAT} eq 'variable')
    {
        my $loc_workDset_ph = $$loc_workSig_ph{NORMAL};

        # store begin adress
        $$loc_workDset_ph{ADRESS_BEGIN} = $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT};

        my @loc_dsetPara_a = sort(keys(%{$$loc_workDset_ph{PARA}}));
        foreach my $loc_dsetPara_s (@loc_dsetPara_a)
        {
            # store the address in the work folder
            $$loc_workDset_ph{PARA}{$loc_dsetPara_s}{ADRESS} = $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT};

            # add to report hash
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'2. DRAM_LAYOUT'}{DSET_NORMAL}{$loc_dsetPara_s} =
                sprintf("%02d", $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT});

            $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ELEM_CNT}++;

            # push only the high byte, shares the address with the low byte
            next if ($$loc_workDset_ph{PARA}{$loc_dsetPara_s}{SHARE_POS} eq 'low');
            
            my $loc_memlayName_s = $loc_dsetPara_s.'_'.$loc_dsetPara_s;
            $loc_memlayName_s =~ s/H$/L/;    # replace the last H by L
            push(@{$work_memlayDevCh_pa}, { 'NAME'      => $loc_memlayName_s,
                                            'TYPE'      => 'NORMAL',
                                            'VAR'       => lc($loc_memlayName_s),});

            $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT}++;
        }

        # store end adress
        $$loc_workDset_ph{ADRESS_END} = $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT};
    }
    else
    {
        conf_process::Exit("ERROR: The update class of dataset NORMAL".$para_numSig_s." has to be \"variable\".");
    }

    # locate recap dataset first
    ###############################################################
    if ($$loc_workSig_ph{RECAP}{CAT} eq 'variable')
    {
        my $loc_workDset_ph = $$loc_workSig_ph{RECAP};

        # store end adress
        $$loc_workDset_ph{ADRESS_BEGIN} = $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT};

        my @loc_dsetPara_a = sort(keys(%{$$loc_workDset_ph{PARA}}));
        foreach my $loc_dsetPara_s (@loc_dsetPara_a)
        {
            # store the address in the work folder
            $$loc_workDset_ph{PARA}{$loc_dsetPara_s}{ADRESS} = $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT};

            # add to report hash
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'2. DRAM_LAYOUT'}{DSET_RECAP}{$loc_dsetPara_s} =
                sprintf("%02d", $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT});

            # push adress
            push(@{$work_memlayDevCh_pa}, { 'NAME'      => $loc_dsetPara_s,
                                            'TYPE'      => 'RECAP',
                                            'VAR'       => lc($loc_dsetPara_s), });

            $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ELEM_CNT}++;
            $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT}++;
        }

        # store end adress
        $$loc_workDset_ph{ADRESS_END} = $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT};
    }
    else
    {
        conf_process::Exit("ERROR: The update class of dataset RECAP".$para_numSig_s."has to be \"variable\".");
    }

    # locate parameters
    ###############################################################
    my @loc_para_a = sort(keys(%{$$loc_workSig_ph{PARA}}));
    foreach my $loc_para_s (@loc_para_a)
    {
        my $loc_workPara_ph = $$loc_workSig_ph{PARA};
        
        if (($$loc_workPara_ph{$loc_para_s}{CAT} eq 'variable') &&
            ($$para_confContent_ph{PARA}{$loc_para_s}{METHODE} eq 'locate'))
        {
            # store the address in the work folder
            $$loc_workPara_ph{$loc_para_s}{ADRESS} = $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT};

            # add to report hash
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'2. DRAM_LAYOUT'}{PARAMETER}{$loc_para_s} =
                sprintf("%02d", $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT});

            # push adress
            push(@{$work_memlayDevCh_pa}, { 'NAME'  => $loc_para_s,
                                            'TYPE'  => 'PARA',
                                            'VAR'   =>  lc($loc_para_s), });

            $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT}++;
            $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ELEM_CNT}++;
        }
        elsif ($$para_confContent_ph{PARA}{$loc_para_s}{METHODE} eq 'locate')
        {
            # write the constant value in the hash for define generation
            $$loc_workSig_ph{GENLEADIN}{PARA}{$loc_para_s} = $$loc_workPara_ph{$loc_para_s}{VALUEH};

            # add to report hash
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'1. CONFIGURATION'}{CONSTANTS}{$loc_para_s} =
                $$loc_workPara_ph{$loc_para_s}{VALUEP};
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'1. CONFIGURATION'}{CONSTANTS}{$loc_para_s} .= 'ns'
                if ($$para_confContent_ph{PARA}{$loc_para_s}{UNIT} eq 'time');
            $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'1. CONFIGURATION'}{CONSTANTS}{$loc_para_s} .= 'mA'
                if ($$para_confContent_ph{PARA}{$loc_para_s}{UNIT} eq 'current');
        }
    }

    # locate additional variables
    ###############################################################
    $$loc_workSig_ph{ADDVAR} = {} if (not exists $$loc_workSig_ph{ADDVAR});
    my @loc_addVar_a = sort(keys(%{$para_addVar_ph}));
    foreach my $loc_addVar_s (@loc_addVar_a)
    {
        my $loc_workAdvar_ph = $$loc_workSig_ph{ADDVAR};

        # store the address in the work folder
        $$loc_workAdvar_ph{$loc_addVar_s}{ADRESS} = $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT};
        $$loc_workAdvar_ph{$loc_addVar_s}{VALUEH} = $$para_addVar_ph{$loc_addVar_s}{VALUEH};
        $$loc_workAdvar_ph{$loc_addVar_s}{TYPEH}  = $$para_addVar_ph{$loc_addVar_s}{TYPEH};

        # add to report hash
        $$para_report_ph{'ConfigSet'.$para_configSetIdx_s.'_QCV'.$para_numSig_s}{'2. DRAM_LAYOUT'}{PROTVAR}{$loc_addVar_s} =
            sprintf("%02d", $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT});

        # push adress
        push(@{$work_memlayDevCh_pa}, { 'NAME'  => $loc_addVar_s,
                                        'TYPE'  => $$para_addVar_ph{$loc_addVar_s}{CLASS},
                                        'VAR'    => lc($loc_addVar_s), });

        $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ADR_CNT}++;
        $$para_temp_ph{$loc_numDev_s}{$loc_numCh_s}{ELEM_CNT}++;
    }
}

####################################################################################################
#
# GenerateLeadin
#
# This routine creates the microcode leadin and forwards it to the SRV
#
# \param    [0] working hash
#           [1] temp hash
#           [2] report hash
#           [3] pointer to forward hash
#           [4] pointer to path hash
#           [5] config set index
#           [6] device/channel/sequence
#           [7] signal number
#
####################################################################################################
sub GenerateLeadin
{
    my $para_work_ph        = $_[0];
    my $para_temp_ph        = $_[1];
#    my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_pathScripts_ph = $_[4];
    my $para_configSetIdx_s = $_[5];
    # my $para_devChSeq_s     = $_[6];
    my $para_numSig_s       = $_[7];
    my $loc_workSig_ph        = $$para_work_ph{'QCV'.$para_numSig_s};

    # Load the template file into the 'contents' member
    ###################################################
    {
        my $loc_template_s        = 'rba_IoExtFscQcv_uc_leadin.ht';
        my $loc_templatePath_s    = $$para_pathScripts_ph{scripts} . $loc_template_s;

        open(TEMPLATE, '<' . $loc_templatePath_s)
            or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
        {
            local $/;
            $$para_temp_ph{FILECONT} = <TEMPLATE>;
        }
        close(TEMPLATE);
    }

    # generate the constant parameters
    ###################################################
    {
        my $outputText_s = '';
        my @loc_genLeadIn_a = sort(keys(%{$$loc_workSig_ph{GENLEADIN}}));
        foreach my $loc_genLeadIn_s (@loc_genLeadIn_a)
        {
            # ... for the constant PARAMETERS
            my @loc_genLeadInElem_a = sort(keys(%{$$loc_workSig_ph{GENLEADIN}{$loc_genLeadIn_s}}));
            foreach my $loc_genLeadInElem_s (@loc_genLeadInElem_a)
            {
                my $loc_genLeadInElemValue_s = $$loc_workSig_ph{GENLEADIN}{$loc_genLeadIn_s}{$loc_genLeadInElem_s};

                # create full define
                $outputText_s .= '#define FSCQCV_CONST_' . uc $loc_genLeadIn_s . '_' . uc $loc_genLeadInElem_s;
                $outputText_s .= ' ' . ' ' x (31 - length($loc_genLeadIn_s)- length($loc_genLeadInElem_s));
                $outputText_s .= $loc_genLeadInElemValue_s . ";\n";

                if ($loc_genLeadInElemValue_s !~ /\D/)
                {
                    # create high byte of the constant
                    $outputText_s .= '#define FSCQCV_CONST_' . uc $loc_genLeadIn_s . '_' . uc $loc_genLeadInElem_s . '_H';
                    $outputText_s .= ' ' . ' ' x (29 - length($loc_genLeadIn_s)- length($loc_genLeadInElem_s));
                    $outputText_s .= (($loc_genLeadInElemValue_s & 0xFF00) >> 8) . ";\n";

                    # create low byte of the constant
                    $outputText_s .= '#define FSCQCV_CONST_' . uc $loc_genLeadIn_s . '_' . uc $loc_genLeadInElem_s . '_L';
                    $outputText_s .= ' ' . ' ' x (29 - length($loc_genLeadIn_s)- length($loc_genLeadInElem_s));
                    $outputText_s .= ($loc_genLeadInElemValue_s & 0x00FF) . ";\n";
                }
            }
            $outputText_s .= "\n";
        }
        $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MC_CONST\/>/$outputText_s/g;
    }

    # call the variant handler (even though there are no variants)
    my $loc_string_s = $$para_temp_ph{FILECONT};
    rba_IoExtFscSrv_Library::SelectVariant(\$loc_string_s, \$loc_string_s, \%{$$para_work_ph{'QCV'.$para_numSig_s}{UC_VARIANTS}},
                                  "# FscQcv processing LeadIn\n" );
    $$para_temp_ph{FILECONT} = $loc_string_s;

    # forward the data to SRV
    rba_IoExtFscQcv_Forward::CreateCodeHashSrv (    $para_fwdSeq_ph, 
                                                    'LEADIN', 
                                                    $$para_temp_ph{FILECONT},
                                                    'LOW',
                                                    'FscQcv_LeadIn_' . $para_numSig_s,
                                                    'qcv leadin',
                                                    $$loc_workSig_ph{CODEDEFINE});
}

####################################################################################################
#
# GenerateMain
#
# This routine creates the microcode main and forwards it to the SRV
#
# \param    [0] working hash
#           [1] temp hash
#           [2] report hash
#           [3] pointer to forward hash
#           [4] pointer to path hash
#           [5] config set index
#           [6] device/channel/sequence
#           [7] signal number
#
####################################################################################################
sub GenerateMain
{
    my $para_work_ph        = $_[0];
    my $para_temp_ph        = $_[1];
#    my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_pathScripts_ph = $_[4];
    # my $para_configSetIdx_s = $_[5];
    # my $para_devChSeq_s     = $_[6];
    my $para_numSig_s       = $_[7];

    # Load the template file into the 'contents' member
    ###################################################
    {
        my $loc_template_s        = 'rba_IoExtFscQcv_uc_main.ct';
        my $loc_templatePath_s    = $$para_pathScripts_ph{scripts} . $loc_template_s;

        open(TEMPLATE, '<' . $loc_templatePath_s)
            or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
        {
            local $/;
            $$para_temp_ph{FILECONT} = <TEMPLATE>;
        }
        close(TEMPLATE);
    }

    # call the variant handler (even though there are no variants)
    my $temp_countSig_ph    = $$para_temp_ph{COUNT};
    my $loc_string_s        = $$para_temp_ph{FILECONT};
    rba_IoExtFscSrv_Library::SelectVariant(\$loc_string_s, \$loc_string_s, \%{$$para_work_ph{'QCV'.$para_numSig_s}{UC_VARIANTS}},
                                  "# FscQcv processing Main\n" );
    rba_IoExtFscSrv_Library::CountCodeLines(\$loc_string_s, \$loc_string_s, \%{$temp_countSig_ph},
                                  "# FscQcv counting Main\n");
    $$para_temp_ph{FILECONT} = $loc_string_s;

    # forward the data to SRV
    rba_IoExtFscQcv_Forward::CreateCodeHashSrv (    $para_fwdSeq_ph, 
                                                    'MAIN',
                                                    $$para_temp_ph{FILECONT}, 
                                                    'LOW',
                                                    'FscQcv_Main_' . $para_numSig_s,
                                                    'qcv main');
}


####################################################################################################
#
# GenerateDiag
#
# This routine creates the microcode diagnosis interrupt and forwards it to the SRV
#
# \param    [0] working hash
#           [1] temp hash
#           [2] report hash
#           [3] pointer to forward hash
#           [4] pointer to path hash
#           [5] config set index
#           [6] device/channel/sequence
#           [7] signal number
#
####################################################################################################
sub GenerateDiag
{
    my $para_work_ph        = $_[0];
    my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_pathScripts_ph = $_[4];
    # my $para_configSetIdx_s = $_[5];
    # my $para_devChSeq_s     = $_[6];
    my $para_numSig_s       = $_[7];

    # Load the template file into the 'contents' member
    ###################################################
    {
        my $loc_template_s        = 'rba_IoExtFscQcv_uc_diag.ct';
        my $loc_templatePath_s    = $$para_pathScripts_ph{scripts} . $loc_template_s;

        open(TEMPLATE, '<' . $loc_templatePath_s)
            or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
        {
            local $/;
            $$para_temp_ph{FILECONT} = <TEMPLATE>;
        }
        close(TEMPLATE);
    }

    # call the variant handler (even though there are no variants)
    my $temp_countSig_ph    = $$para_temp_ph{COUNT};
    my $loc_string_s        = $$para_temp_ph{FILECONT};
    rba_IoExtFscSrv_Library::SelectVariant(\$loc_string_s, \$loc_string_s, \%{$$para_work_ph{'QCV'.$para_numSig_s}{UC_VARIANTS}},
                                  "# FscQcv processing Diag\n" );
    rba_IoExtFscSrv_Library::CountCodeLines(\$loc_string_s, \$loc_string_s, \%{$temp_countSig_ph},
                                  "# FscQcv counting Diag\n");
    $$para_temp_ph{FILECONT} = $loc_string_s;

    # forward the data to SRV
    rba_IoExtFscQcv_Forward::CreateCodeHashSrv (    $para_fwdSeq_ph, 
                                                    'DIAG',
                                                    $$para_temp_ph{FILECONT}, 
                                                    'HIGH',
                                                    'FscQcv_ISR_Diag_' . $para_numSig_s,
                                                    'qcv diag');
}

####################################################################################################
#
# GenerateSW
#
# This routine creates the microcode software interrupt and forwards it to the SRV
#
# \param    [0] working hash
#           [1] temp hash
#           [2] report hash
#           [3] pointer to forward hash
#           [4] pointer to path hash
#           [5] config set index
#           [6] device/channel/sequence
#           [7] signal number
#
####################################################################################################
sub GenerateSW
{
    my $para_work_ph        = $_[0];
    my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_pathScripts_ph = $_[4];
    my $para_configSetIdx_s = $_[5];
    # my $para_devChSeq_s     = $_[6];
    my $para_numSig_s       = $_[7];

    # Load the template file into the 'contents' member
    ###################################################
    {
        my $loc_template_s        = 'rba_IoExtFscQcv_uc_sw.ct';
        my $loc_templatePath_s    = $$para_pathScripts_ph{scripts} . $loc_template_s;

        open(TEMPLATE, '<' . $loc_templatePath_s)
            or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
        {
            local $/;
            $$para_temp_ph{FILECONT} = <TEMPLATE>;
        }
        close(TEMPLATE);
    }

    # call the variant handler (even though there are no variants)
    my $temp_countSig_ph    = $$para_temp_ph{COUNT};
    my $loc_string_s        = $$para_temp_ph{FILECONT};
    rba_IoExtFscSrv_Library::SelectVariant(\$loc_string_s, \$loc_string_s, \%{$$para_work_ph{'QCV'.$para_numSig_s}{UC_VARIANTS}},
                                  "# FscQcv processing SW\n" );
    rba_IoExtFscSrv_Library::CountCodeLines(\$loc_string_s, \$loc_string_s, \%{$temp_countSig_ph},
                                  "# FscQcv counting SW\n");
    $$para_temp_ph{FILECONT} = $loc_string_s;

    # forward the data to SRV
    rba_IoExtFscQcv_Forward::CreateCodeHashSrv (    $para_fwdSeq_ph, 
                                                    'SW',
                                                    $$para_temp_ph{FILECONT}, 
                                                    'HIGH',
                                                    'FscQcv_ISR_Soft_' . $para_numSig_s,
                                                    'qcv software');
}

####################################################################################################
#
# GenerateError
#
# This routine creates the microcode error interrupt and forwards it to the SRV
#
# \param    [0] working hash
#           [1] temp hash
#           [2] report hash
#           [3] pointer to forward hash
#           [4] pointer to path hash
#           [5] config set index
#           [6] device/channel/sequence
#           [7] signal number
#
####################################################################################################
sub GenerateError
{
    my $para_work_ph        = $_[0];
    my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_fwdSeq_ph      = $_[3];
    my $para_pathScripts_ph = $_[4];
    # my $para_configSetIdx_s = $_[5];
    # my $para_devChSeq_s     = $_[6];
    my $para_numSig_s       = $_[7];

    # Load the template file into the 'contents' member
    ###################################################
    {
        my $loc_template_s        = 'rba_IoExtFscQcv_uc_error.ct';
        my $loc_templatePath_s    = $$para_pathScripts_ph{scripts} . $loc_template_s;

        open(TEMPLATE, '<' . $loc_templatePath_s)
            or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
        {
            local $/;
            $$para_temp_ph{FILECONT} = <TEMPLATE>;
        }
        close(TEMPLATE);
    }

    # call the variant handler (even though there are no variants)
    my $temp_countSig_ph    = $$para_temp_ph{COUNT};
    my $loc_string_s        = $$para_temp_ph{FILECONT};
    rba_IoExtFscSrv_Library::SelectVariant(\$loc_string_s, \$loc_string_s, \%{$$para_work_ph{'QCV'.$para_numSig_s}{UC_VARIANTS}},
                                  "# FscQcv processing error\n" );
    rba_IoExtFscSrv_Library::CountCodeLines(\$loc_string_s, \$loc_string_s, \%{$temp_countSig_ph},
                                  "# FscQcv counting error\n");
    $$para_temp_ph{FILECONT} = $loc_string_s;

    # forward the data to SRV
    rba_IoExtFscQcv_Forward::CreateCodeHashSrv (    $para_fwdSeq_ph, 
                                                    'ERROR', 
                                                    $$para_temp_ph{FILECONT}, 
                                                    'HIGH',
                                                    'FscQcv_ISR_Error_' . $para_numSig_s,
                                                    'qcv error');
}


#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
    return(1);
}
