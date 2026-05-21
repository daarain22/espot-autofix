package rba_IoExtFscQcv_CCode;

use conf_process;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
#
# CreateVar
#
# This routine creates the variables incl. their init values.
# The prefix "Spi" in the VAR name is used to decide, if this has to be used for
# method forwarding to the FscSrv.
#
# \param    [0] working hash
#           [1] temp hash
#           [2] report hash
#           [3] configuration reference
#             [4] signal index
#
####################################################################################################s
sub CreateVar
{
    my $para_work_ph        = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_confContent_ph = $_[3];
    my $para_numSig_s       = $_[4];
    my $loc_workSig_ph        = $$para_work_ph{'QCV'.$para_numSig_s};
    
    $$loc_workSig_ph{VAR}{SpiInitHex} =
    {   'POSTFIX'   => 'aun',
        'TYPEDEF'   => 'SpiInitHex',
        'DESC'      => 'SPI initialisation buffer for DGDI-S data RAM, LCS-reused and indexed signal specificly',
        'ASIZE'     => 'MAXNOFSIG',
    };
    $$loc_workSig_ph{VAR}{InitSpiBufHex} =
    {   'POSTFIX'   => 'caun',
        'TYPEDEF'   => 'InitSpiBuf',
        'DESC'      => 'Const SPI initialisation buffer data, indexed by LCS number',
        'ASIZE'     => 'LCS',
        'PREFIX'    => 'const',
    };

    # locate normal dataset first
    ###############################################################
    if ($$loc_workSig_ph{NORMAL}{CAT} eq 'variable')
    {
        my @loc_concatVal_a;
        # create SPI buffer with init values

        my $work_dset_ph = $$loc_workSig_ph{NORMAL};
        my @loc_dsetPara_a = sort(keys(%{$$work_dset_ph{PARA}}));
        foreach my $loc_dsetPara_s (@loc_dsetPara_a)
        {
            my $loc_dsetPara_ph = $$work_dset_ph{PARA}{$loc_dsetPara_s};
            
            # check special handling for bytes sharing a word
            if (exists $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE})
            {
                # the low byte will be handled along with the high byte
                next if ($$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE_POS} eq 'low');

                my $loc_postfix_s = $$loc_dsetPara_ph{TYPEH};
                $loc_postfix_s =~ s/int//;

                # special handling for byte elements
                my $loc_dsetParaHexElemName_s = lc ($loc_dsetPara_s . '_' . $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE});
                $$loc_workSig_ph{VAR}{InitSpiBufHex}{UNION}{lc($$loc_workSig_ph{ACMODE})}{$loc_dsetParaHexElemName_s}{VALUE} = ($$loc_dsetPara_ph{VALUEH} << 8) | $$work_dset_ph{PARA}{$$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE}}{VALUEH};
            }
            else
            {
                # get the value for init struct
                my $loc_postfix_s = $$loc_dsetPara_ph{TYPEH};
                $loc_postfix_s =~ s/int//;

                # special handling for byte elements
                my $loc_dsetParaHexElemName_s = lc ($loc_dsetPara_s . '_' . $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE});
                $$loc_workSig_ph{VAR}{InitSpiBufHex}{UNION}{lc($$loc_workSig_ph{ACMODE})}{$loc_dsetParaHexElemName_s}{VALUE} = $$loc_dsetPara_ph{VALUEH};
            }
        }
        

        # create SPI buffer for cyclic communication
        $$loc_workSig_ph{VAR}{SpiRdDSetN} =
        {   'POSTFIX'   => 'ast',
            'TYPEDEF'   => 'DSetNormalHex',
            'DESC'      => 'SPI buffer for reading the Normal DataSet, LCS-reused and indexed signal specificly',
            'ASIZE'     => 'MAXNOFSIG',
        };

        $$loc_workSig_ph{VAR}{SpiWrDSetN} = 
        {   'POSTFIX'   => 'ast',
            'TYPEDEF'   => 'DSetNormalHex',
            'DESC'      => 'SPI buffer for writing the Normal DataSet, LCS-reused and indexed signal specificly',
            'ASIZE'     => 'MAXNOFSIG',
        };
    }

    # locate recap dataset first
    ###############################################################
    if ($$loc_workSig_ph{RECAP}{CAT} eq 'variable')
    {
        my @loc_concatVal_a;

        my $work_dset_ph = $$loc_workSig_ph{RECAP};
        my @loc_dsetPara_a = sort(keys(%{$$work_dset_ph{PARA}}));
        foreach my $loc_dsetPara_s (@loc_dsetPara_a)
        {
            my $loc_dsetPara_ph = $$work_dset_ph{PARA}{$loc_dsetPara_s};
            
            # get the value for init struct
            my $loc_postfix_s = $$loc_dsetPara_ph{TYPEH};
            $loc_postfix_s =~ s/int//;

            # special handling for byte elements
            $$loc_workSig_ph{VAR}{InitSpiBufHex}{UNION}{lc($$loc_workSig_ph{ACMODE})}{lc($loc_dsetPara_s)}{VALUE}    = $$loc_dsetPara_ph{VALUEH};
        }

        # create SPI buffer for cyclic communication
        $$loc_workSig_ph{VAR}{SpiRdDSetR} =
        {   'POSTFIX'    => 'aun',
            'TYPEDEF'   => 'DSetRecapHex',
            'DESC'      => 'SPI buffer for reading the Recap Hex DataSet, LCS-reused and indexed signal specificly',
            'ASIZE'     => 'MAXNOFSIG',
        };
        $$loc_workSig_ph{VAR}{SpiWrDSetR} = 
        {   'POSTFIX'   => 'aun',
            'TYPEDEF'   => 'DSetRecapHex',
            'DESC'      => 'SPI buffer for writing the Recap Hex DataSet, LCS-reused and indexed signal specificly',
            'ASIZE'     => 'MAXNOFSIG',
        };
    }

    # add parameters
    ###############################################################
    my @loc_para_a = sort(keys(%{$$loc_workSig_ph{PARA}}));
    foreach my $loc_paraName_s (@loc_para_a)
    {
        if (($$loc_workSig_ph{PARA}{$loc_paraName_s}{CAT} eq 'variable') &&
            ($$para_confContent_ph{PARA}{$loc_paraName_s}{METHODE} eq 'locate'))
        {
            my $loc_typePostFix_s = $$loc_workSig_ph{PARA}{$loc_paraName_s}{TYPEH};
            $loc_typePostFix_s =~ s/int//;

            # create SPI buffer with init values
            $$loc_workSig_ph{VAR}{InitSpiBufHex}{UNION}{lc($$loc_workSig_ph{ACMODE})}{lc ($loc_paraName_s)}{VALUE} =
                $$loc_workSig_ph{PARA}{$loc_paraName_s}{VALUEH};
        }
    }
    
    # add additional parameters
    ###############################################################
    my @loc_addVar_a = sort(keys(%{$$loc_workSig_ph{ADDVAR}}));
    foreach my $loc_addVar_s (@loc_addVar_a)
    {
        my $loc_addVar_ph = $$loc_workSig_ph{ADDVAR}{$loc_addVar_s};
        my $loc_typePostFix_s = $$loc_addVar_ph{TYPEH};
        $loc_typePostFix_s =~ s/int//;

        # create SPI buffer with init values
        # dynamic data dont need to be initialized with 0 from flash, will be 0 from RAM initialization
        # $$loc_workSig_ph{VAR}{InitSpiBufHex}{UNION}{lc($$loc_workSig_ph{ACMODE})}{lc ($loc_addVar_s)}{VALUE} = 
            # $$loc_addVar_ph{VALUEH};
    }
    
    # create SPI buffer for cyclic communication
    $$loc_workSig_ph{VAR}{SpiRdPara} =
    {   'POSTFIX'   =>  'ast',
        'TYPEDEF'   =>  'RdWrPara',
        'DESC'      =>  'SPI buffer for reading a parameter, LCS-reused and indexed signal specificly',
        'ASIZE'     =>  'MAXNOFSIG',
    };
    $$loc_workSig_ph{VAR}{SpiWrPara} = 
    {   'POSTFIX'   =>  'ast',
        'TYPEDEF'   =>  'RdWrPara',
        'DESC'      =>  'SPI buffer for writing a parameter, LCS-reused and indexed signal specificly',
        'ASIZE'     =>  'MAXNOFSIG',
    };

    # add buffer for diag reading and writing
    ###############################################################
    $$loc_workSig_ph{VAR}{SpiRdStatusReg} = 
    {   'POSTFIX'   =>  'ast',
        'TYPEDEF'   =>  'RdStatusReg',
        'DESC'      =>  'SPI buffer for reading the DGDI-S status register, LCS-reused and indexed signal specificly',
        'ASIZE'     =>  'MAXNOFSIG',
    };
 
    $$loc_workSig_ph{VAR}{SpiRdDiag} = 
    {   'POSTFIX'   =>  'ast',
        'TYPEDEF'   =>  'RdWrDiag',
        'DESC'      =>  'SPI buffer for reading the diagnosis data, LCS-reused and indexed signal specificly',
        'ASIZE'     =>  'MAXNOFSIG',
    };
    $$loc_workSig_ph{VAR}{SpiWrDiag} = 
    {   'POSTFIX'   =>  'ast',
        'TYPEDEF'   =>  'RdWrDiag',
        'DESC'      =>  'SPI buffer for writing the diagnosis data, LCS-reused and indexed signal specificly',
        'ASIZE'     =>  'MAXNOFSIG',
    };
}

####################################################################################################
#
# CreateVarPost
#
# This routine creates the SPI buffers for initial transmission (incl. theit init values)
# and the ones for cyclic communication. It is signal specific.
#
# \param    [0] working hash
#           [1] temp hash
#           [2] report hash
#           [3] configuration reference
#           [4] number of current signal
#
####################################################################################################s
sub CreateVarPost
{
    my $para_work_ph        = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    # my $para_confContent_ph = $_[3];
    my $para_numSig_s       = $_[4];
    my $loc_workSig_ph        = $$para_work_ph{'QCV'.$para_numSig_s};

    # first determine device, channel and sequencer
    $$loc_workSig_ph{HWCONF}{DEVCHSEQ} =~ /dev([\d]+)ch([\d]+)seq([\d]+)/;
    my $loc_numDev_s    = $1;
    my $loc_numCh_s     = $2;
    my $loc_numSeq_s    = $3;
    
    # create init values for const foreign data
    ###############################################################
    $$loc_workSig_ph{VAR}{'ForeignData' . $$para_work_ph{PBNAME}} =  
        {   'STRUCT' => {   'adrStatusReg'      => { 'VALUE' => 'RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ' . $loc_numSeq_s . '_CH' . $loc_numCh_s, },
                            # 'adrCntrlReg'       => { 'VALUE' => 'RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ' . $loc_numSeq_s . '_CH' . $loc_numCh_s, },
                            'adrBase'           => { 'VALUE' => 'RBA_IOEXTFSCSRV_DRAMBASE_QCV_DEV' . $loc_numDev_s . 'CH' . $loc_numCh_s . $$para_work_ph{PBNAME}, },
                            'methodIdRdStatus'  => { 'VALUE' => 'RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIRDSTATUSREG' , },
                            'methodIdRdDiag'    => { 'VALUE' => 'RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIRDDIAG', },
                            'methodIdWrDiag'    => { 'VALUE' => 'RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIWRDIAG',},
                        },
            'POSTFIX'   =>  'cast',
            'PREFIX'    =>  'const',
            'TYPEDEF'   =>  'ForeignData',
            'DESC'      =>  'variable for constant data from FscSrv, CS specific and indexed by signal',
            'ASIZE'     =>  'SIGNAL',
            'PBNAME'    =>  $$para_work_ph{PBNAME},
        };    
}

####################################################################################################
#
# CreateVarOpt
#
# This routine defines the optimized postbuild specific varaibles
#
# \param    [0] optimized working hash
#           [1] temp hash
#           [2] report hash
#           [3] configuration reference
#           [4] number of current signal
#
####################################################################################################s
sub CreateVarOpt
{
    my $para_workOpt_ph     = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_confContent_ph = $_[3];
    my $para_numSig_s       = $_[4];
    my $loc_workOptSig_ph     = $$para_workOpt_ph{'QCV'.$para_numSig_s};

    # create init values for const data
    ###############################################################
    # find the lowest adress
    my $loc_addVarMin_s     = 255;
    my $loc_diagVarMin_s    = 255;
    my @loc_addvar_a = sort(keys(%{$$loc_workOptSig_ph{ADDVAR}}));
    foreach my $loc_addvar_s (@loc_addvar_a)
    {
        $loc_addVarMin_s = $$loc_workOptSig_ph{ADDVAR}{$loc_addvar_s}{ADRESS}
            if ($loc_addVarMin_s > $$loc_workOptSig_ph{ADDVAR}{$loc_addvar_s}{ADRESS});
        $loc_diagVarMin_s = $$loc_workOptSig_ph{ADDVAR}{$loc_addvar_s}{ADRESS}
            if (($loc_diagVarMin_s > $$loc_workOptSig_ph{ADDVAR}{$loc_addvar_s}{ADRESS}) &&
                ($loc_addvar_s =~ /DIAG/));
    }
    # prepare the optional voltFallTime
    my $tacScGnd2_voltFallTim_s = 0;
    $tacScGnd2_voltFallTim_s = $$loc_workOptSig_ph{TAC}{GENH}{SCGND2_VOLTFALLTIM}
        if (exists $$loc_workOptSig_ph{TAC}{GENH}{SCGND2_VOLTFALLTIM});
    
    # put the stuff to the hash
    $$loc_workOptSig_ph{VAR}{ConstData} = 
        {  'STRUCT' =>  {   
                            # 'gain'                      => { 'VALUE' => $$loc_workOptSig_ph{CURRCOMP}{GAIN}{VALUEP} * 1000, },
                            # 'res'                       => { 'VALUE' => $$loc_workOptSig_ph{CURRCOMP}{RESISTOR}{VALUEP}, },
                            # 'adrVarBegin'               => { 'VALUE' => $loc_addVarMin_s, },
                            'adrDiagBegin'              => { 'VALUE' => $loc_diagVarMin_s, },
                            # 'adrVarLength'              => { 'VALUE' => scalar(@loc_addvar_a), },
                            'tprescl'                   => { 'VALUE' => '1', },
                            'tacScBat1_curRiseTimMaxHS' => { 'VALUE' => $$loc_workOptSig_ph{TAC}{GENH}{SCBAT1_CURRISETIMMAXHS}, },
                            'tacScBat1_curRiseTimMaxLS' => { 'VALUE' => $$loc_workOptSig_ph{TAC}{GENH}{SCBAT1_CURRISETIMMAXLS}, },
                            'tacScBat1_curRiseTimMinHS' => { 'VALUE' => $$loc_workOptSig_ph{TAC}{GENH}{SCBAT1_CURRISETIMMINHS}, },
                            'tacScGnd1_voltRisTim'      => { 'VALUE' => $$loc_workOptSig_ph{TAC}{GENH}{SCGND1_VOLTRISTIM}, },
                            'tacScGnd2_voltFallTim'     => { 'VALUE' => $tacScGnd2_voltFallTim_s, },
                            'acMode'                    => { 'VALUE' => 'RBA_IOEXTFSCQCV_ACMODE_' . uc($$loc_workOptSig_ph{ACMODE}), }, # needed for testcd only
                        },
                        'POSTFIX'   => 'cast',
                        'PREFIX'    => 'const',
                        'TYPEDEF'   => 'ConstData',
                        'DESC'      => 'signal specific const variable for constant data, indexed by LCS number',
                        'ASIZE'     => 'LCS',
                        'PBNAME'    => $$para_workOpt_ph{PBNAME_OPT},
        };
}


####################################################################################################
#
# CreateIntFuncOpt
#
# This routine prepares the interface function snippets for the optimized postbuild sets
#
# \param    [0] optimized working hash
#           [1] temp hash
#           [2] report hash
#           [3] configuration reference
#           [4] number of current signal
#
####################################################################################################s
sub CreateIntFuncOpt
{
    my $para_workOpt_ph     = $_[0];
    # my $para_temp_ph        = $_[1];
    # my $para_report_ph      = $_[2];
    my $para_confContent_ph = $_[3];
    my $para_numSig_s       = $_[4];
    my $loc_workOptSig_ph     = $$para_workOpt_ph{'QCV'.$para_numSig_s};
    
    # first determine device, channel and sequencer
    $$loc_workOptSig_ph{HWCONF}{DEVCHSEQ} =~ /dev([\d]+)ch([\d]+)seq([\d]+)/;
    my $loc_numDev_s    = $1;
    my $loc_numCh_s     = $2;
    my $loc_numSeq_s    = $3;
    
    # first the NORMAL dataset
    ###############################################################
    if ($$loc_workOptSig_ph{NORMAL}{CAT} eq 'variable')
    {
        my $work_dset_ph = $$loc_workOptSig_ph{NORMAL};

        my $loc_introInitVar_s = '';
        my $loc_introSetVar_s = '';
        my $loc_introGetVar_s = '';

        my $loc_codeInitVar_s = '';
        my $loc_codeSetVar_s = '';
        my $loc_codeGetVar_s = '';

        my $loc_returnInitVar_s = '';
        my $loc_returnSetVar_s = '';
        my $loc_returnGetVar_s = '';

        # InitVar intro
        $loc_introInitVar_s = "Std_ReturnType returnVal_u8 = E_OK;";
        # InitVar code
        $loc_codeInitVar_s .= "if (((rba_IoExtFscQcv_status_ast[$para_numSig_s].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) > 0uL) &&\n";
        $loc_codeInitVar_s .= "    ((rba_IoExtFscQcv_status_ast[$para_numSig_s].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) == 0uL))\n";
        $loc_codeInitVar_s .= "{\n";
        $loc_codeInitVar_s .= "    /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */\n";
        $loc_codeInitVar_s .= '    returnVal_u8 = rba_IoExtFscQcv_ConvertCopy' . $$para_workOpt_ph{PBNAME}
                           . '(RBA_IOEXTFSCQCV_CONVMODE_DSETNORMALPHYS_DSETNORMALHEX, (const rba_IoExtFscQcv_DSetNormalPhys_tst *) source_pst, &rba_IoExtFscQcv_SpiInitHex'
                           . '_' . $$loc_workOptSig_ph{VAR}{SpiInitHex}{POSTFIX} . '[' . $para_numSig_s  . '].' . (keys(%{$$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}}))[0] . '.';
        # find the first element of NORMAL
        my $loc_firstNormalVar_s;
        foreach my $loc_memlay_ph (@{$$loc_workOptSig_ph{MEMLAY}})
        {
            $loc_firstNormalVar_s = $$loc_memlay_ph{VAR};
            last if ($$loc_memlay_ph{TYPE} eq 'NORMAL');
        }
        $loc_codeInitVar_s .= $loc_firstNormalVar_s . '_' . $$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}{(keys(%{$$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}}))[0]}{$loc_firstNormalVar_s}{POSTFIX} . ");\n";
        $loc_codeInitVar_s .= "}\n";
        $loc_codeInitVar_s .= "else\n";
        $loc_codeInitVar_s .= "{\n";
        $loc_codeInitVar_s .= "    returnVal_u8 = E_NOT_OK;\n";
        $loc_codeInitVar_s .= "}";
        # InitVar return
        $loc_returnInitVar_s = "returnVal_u8";

        # SetVar return
        $loc_codeSetVar_s   .= "/* MR12 RULE 11.5 VIOLATION: the something to void cast is necessary */";
        $loc_returnSetVar_s .= 'rba_IoExtFscQcv_SetDSetNFunc(' . $para_numSig_s . ', RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIWRDSETN, ';
        $loc_returnSetVar_s .= '(rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[' . $para_numSig_s . '].adrBase_u16 + ' . $$work_dset_ph{ADRESS_BEGIN} . '), (const rba_IoExtFscQcv_DSetNormalPhys_tst *) source_pst';

        # GetVar return
        $loc_codeGetVar_s   .= "/* MR12 RULE 11.5 VIOLATION: the something to void cast is necessary */";
        $loc_returnGetVar_s .= 'rba_IoExtFscQcv_GetDSetNFunc(' . $para_numSig_s . ', RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIRDDSETN, ';
        $loc_returnGetVar_s .= '(rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[' . $para_numSig_s . '].adrBase_u16 + ' . $$work_dset_ph{ADRESS_BEGIN} . '), (rba_IoExtFscQcv_DSetNormalPhys_tst *) dest_pst';

        if (defined $$work_dset_ph{CB})
        {
            $loc_returnSetVar_s .= ', &' . $$work_dset_ph{CB};
            $loc_returnGetVar_s .= ', &' . $$work_dset_ph{CB};
        }
        else
        {
            $loc_returnSetVar_s .= ', NULL_PTR';
            $loc_returnGetVar_s .= ', NULL_PTR';
        }
        $loc_returnSetVar_s .= ')';
        $loc_returnGetVar_s .= ')';

        $$loc_workOptSig_ph{GENINT}{FUNC}{'DSET_NORM_' . $para_numSig_s} =
            { 'INITDSET'  => {  'FUNCNAME'  => 'rba_IoExtFscQcv_InitDSet_Normal' . $para_numSig_s . $$para_workOpt_ph{PBNAME},
                                'INTRO'     => $loc_introInitVar_s,
                                'CODE'      => $loc_codeInitVar_s,
                                'RETURN'    => $loc_returnInitVar_s,
                                'PARA'      => 'const void * source_pst', },
              'GETDSET'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_GetDSet_Normal' . $para_numSig_s . $$para_workOpt_ph{PBNAME},
                                'INTRO'     => $loc_introGetVar_s,
                                'CODE'      => $loc_codeGetVar_s,
                                'RETURN'    => $loc_returnGetVar_s,
                                'PARA'      => 'void * dest_pst', },
              'SETDSET'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_SetDSet_Normal' . $para_numSig_s . $$para_workOpt_ph{PBNAME},
                                'INTRO'     => $loc_introSetVar_s,
                                'CODE'      => $loc_codeSetVar_s,
                                'RETURN'    => $loc_returnSetVar_s,
                                'PARA'      => 'const void * source_pst', }, };
        $$loc_workOptSig_ph{GENINT}{SIGNAL}{'INITDSET'} = 'const void * source_pst';
        $$loc_workOptSig_ph{GENINT}{SIGNAL}{'GETDSET'} = 'void * dest_pst';
        $$loc_workOptSig_ph{GENINT}{SIGNAL}{'SETDSET'} = 'const void * source_pst';

        $$loc_workOptSig_ph{GENINT}{MACRO}{'DSET_NORM_' . $para_numSig_s} =
            { 'INITDSET'  => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'DSET_NORM_' . $para_numSig_s . '].initdset_pfct(source_pst)',},
              'GETDSET'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'DSET_NORM_' . $para_numSig_s . '].getdset_pfct(dest_pst)',},
              'SETDSET'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'DSET_NORM_' . $para_numSig_s . '].setdset_pfct(source_pst)',}, };
    }

    # second the RECAP dataset
    ###############################################################
    if ($$loc_workOptSig_ph{RECAP}{CAT} eq 'variable')
    {
        my $work_dset_ph = $$loc_workOptSig_ph{RECAP};

        my $loc_introInitVar_s = '';
        my $loc_introSetVar_s = '';
        my $loc_introGetVar_s = '';

        my $loc_codeInitVar_s = '';
        my $loc_codeSetVar_s = '';
        my $loc_codeGetVar_s = '';

        my $loc_returnInitVar_s = '';
        my $loc_returnSetVar_s = '';
        my $loc_returnGetVar_s = '';

        # InitVar intro
        $loc_introInitVar_s = "Std_ReturnType returnVal_u8 = E_OK;";
        # InitVar code
        $loc_codeInitVar_s .= "if (((rba_IoExtFscQcv_status_ast[$para_numSig_s].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) > 0uL) &&\n";
        $loc_codeInitVar_s .= "    ((rba_IoExtFscQcv_status_ast[$para_numSig_s].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) == 0uL))\n";
        $loc_codeInitVar_s .= "{\n";
        $loc_codeInitVar_s .= "    /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */\n";
        $loc_codeInitVar_s .= '    returnVal_u8 = rba_IoExtFscQcv_ConvertCopy' . $$para_workOpt_ph{PBNAME} . '(RBA_IOEXTFSCQCV_CONVMODE_DSETRECAP' . uc($$loc_workOptSig_ph{ACMODE}) . 'PHYS_DSETRECAPHEX, (const rba_IoExtFscQcv_DSetRecap'
                           . ucfirst(lc($$loc_workOptSig_ph{ACMODE})) . 'Phys_tst *) source_pst, &rba_IoExtFscQcv_SpiInitHex' . '_' . $$loc_workOptSig_ph{VAR}{SpiInitHex}{POSTFIX} . '[' . $para_numSig_s  . '].'
                           . (keys(%{$$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}}))[0] . '.';
        # find the first element of RECAP
        my $loc_firstNormalVar_s;
        foreach my $loc_memlay_ph (@{$$loc_workOptSig_ph{MEMLAY}})
        {
            $loc_firstNormalVar_s = $$loc_memlay_ph{VAR};
            last if ($$loc_memlay_ph{TYPE} eq 'RECAP');
        }
        $loc_codeInitVar_s .= $loc_firstNormalVar_s . '_' . $$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}{(keys(%{$$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}}))[0]}{$loc_firstNormalVar_s}{POSTFIX} . ");\n";
        $loc_codeInitVar_s .= "}\n";
        $loc_codeInitVar_s .= "else\n";
        $loc_codeInitVar_s .= "{\n";
        $loc_codeInitVar_s .= "    returnVal_u8 = E_NOT_OK;\n";
        $loc_codeInitVar_s .= "}";
        # InitVar return
        $loc_returnInitVar_s = "returnVal_u8";

        # SetVar return
        $loc_codeSetVar_s   .= "/* MR12 RULE 11.5 VIOLATION: the something to void cast is necessary */";
        $loc_returnSetVar_s .= 'rba_IoExtFscQcv_SetDSetRBFunc(' . $para_numSig_s . ', RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIWRDSETR, ' if ($$loc_workOptSig_ph{ACMODE} eq 'BIMP');
        $loc_returnSetVar_s .= 'rba_IoExtFscQcv_SetDSetRCFunc(' . $para_numSig_s . ', RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIWRDSETR, ' if ($$loc_workOptSig_ph{ACMODE} eq 'CSS');
        $loc_returnSetVar_s .= '(rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[' . $para_numSig_s . '].adrBase_u16 + ' . $$work_dset_ph{ADRESS_BEGIN} . '), ';
        $loc_returnSetVar_s .= '(const rba_IoExtFscQcv_DSetRecapBimpPhys_tst *) source_pst' if ($$loc_workOptSig_ph{ACMODE} eq 'BIMP');
        $loc_returnSetVar_s .= '(const rba_IoExtFscQcv_DSetRecapCssPhys_tst *) source_pst' if ($$loc_workOptSig_ph{ACMODE} eq 'CSS');

        # GetVar return
        $loc_codeGetVar_s   .= "/* MR12 RULE 11.5 VIOLATION: the something to void cast is necessary */";
        $loc_returnGetVar_s .= 'rba_IoExtFscQcv_GetDSetRBFunc(' . $para_numSig_s . ', RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIRDDSETR, ' if ($$loc_workOptSig_ph{ACMODE} eq 'BIMP');
        $loc_returnGetVar_s .= 'rba_IoExtFscQcv_GetDSetRCFunc(' . $para_numSig_s . ', RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIRDDSETR, ' if ($$loc_workOptSig_ph{ACMODE} eq 'CSS');
        $loc_returnGetVar_s .= '(rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[' . $para_numSig_s . '].adrBase_u16 + ' . $$work_dset_ph{ADRESS_BEGIN} . '), ';
        $loc_returnGetVar_s .= '(rba_IoExtFscQcv_DSetRecapBimpPhys_tst *) dest_pst' if ($$loc_workOptSig_ph{ACMODE} eq 'BIMP');
        $loc_returnGetVar_s .= '(rba_IoExtFscQcv_DSetRecapCssPhys_tst *) dest_pst' if ($$loc_workOptSig_ph{ACMODE} eq 'CSS');

        if (defined $$work_dset_ph{CB})
        {
            $loc_returnSetVar_s .= ', &' . $$work_dset_ph{CB};
            $loc_returnGetVar_s .= ', &' . $$work_dset_ph{CB};
        }
        else
        {
            $loc_returnSetVar_s .= ', NULL_PTR';
            $loc_returnGetVar_s .= ', NULL_PTR';
        }
        $loc_returnSetVar_s .= ')';
        $loc_returnGetVar_s .= ')';

        $$loc_workOptSig_ph{GENINT}{FUNC}{'DSET_RECAP_' . $para_numSig_s} =
            { 'INITDSET'  => {  'FUNCNAME'  => 'rba_IoExtFscQcv_InitDSet_Recap' . $para_numSig_s . $$para_workOpt_ph{PBNAME},
                                'INTRO'     => $loc_introInitVar_s,
                                'CODE'      => $loc_codeInitVar_s,
                                'RETURN'    => $loc_returnInitVar_s,
                                'PARA'      => 'const void * source_pst', },
              'GETDSET'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_GetDSet_Recap' . $para_numSig_s . $$para_workOpt_ph{PBNAME},
                                'INTRO'     => $loc_introGetVar_s,
                                'CODE'      => $loc_codeGetVar_s,
                                'RETURN'    => $loc_returnGetVar_s,
                                'PARA'      => 'void * dest_pst', },
              'SETDSET'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_SetDSet_Recap' . $para_numSig_s . $$para_workOpt_ph{PBNAME},
                                'INTRO'     => $loc_introSetVar_s,
                                'CODE'      => $loc_codeSetVar_s,
                                'RETURN'    => $loc_returnSetVar_s,
                                'PARA'      => 'const void * source_pst', }, };
        # $$loc_workOptSig_ph{GENINT}{SIGNAL}{'INITDSET'} = 'const void * source_pst';
        # $$loc_workOptSig_ph{GENINT}{SIGNAL}{'GETDSET'} = 'void * dest_pst';
        # $$loc_workOptSig_ph{GENINT}{SIGNAL}{'SETDSET'} = 'const void * source_pst';

        $$loc_workOptSig_ph{GENINT}{MACRO}{'DSET_RECAP_' . $para_numSig_s} =
            { 'INITDSET'  => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'DSET_RECAP_' . $para_numSig_s . '].initdset_pfct(source_pst)',},
              'GETDSET'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'DSET_RECAP_' . $para_numSig_s . '].getdset_pfct(dest_pst)',},
              'SETDSET'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'DSET_RECAP_' . $para_numSig_s . '].setdset_pfct(source_pst)',}, };
    }

    # locate parameters
    ###############################################################
    my @loc_para_a = sort(keys(%{$$loc_workOptSig_ph{PARA}}));
    foreach my $loc_paraName_s (@loc_para_a)
    {
        my $loc_para_ph = $$loc_workOptSig_ph{PARA}{$loc_paraName_s};

        # skip if this paramter is not needed for the current ACMODE
        next if (($$para_confContent_ph{PARA}{$loc_paraName_s}{ACMODE} ne 'any') &&
                 ($$para_confContent_ph{PARA}{$loc_paraName_s}{ACMODE} ne $$loc_workOptSig_ph{ACMODE}));

        if ($$loc_para_ph{CAT} eq 'variable')
        {
            my $loc_introInitVar_s  = '';
            my $loc_introSetVar_s   = '';
            my $loc_introGetVar_s   = '';

            my $loc_codeInitVar_s   = '';
            my $loc_codeSetVar_s    = '';
            my $loc_codeGetVar_s    = '';

            my $loc_returnInitVar_s = '';
            my $loc_returnSetVar_s  = '';
            my $loc_returnGetVar_s  = '';

            # differ the methodes
            if ($$para_confContent_ph{PARA}{$loc_paraName_s}{METHODE} eq 'locate')
            {
                # InitVar intro
                $loc_introInitVar_s = "Std_ReturnType returnVal_u8 = E_OK;";
                # InitVar code
                $loc_codeInitVar_s .= "if (((rba_IoExtFscQcv_status_ast[$para_numSig_s].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) > 0uL) &&\n";
                $loc_codeInitVar_s .= "    ((rba_IoExtFscQcv_status_ast[$para_numSig_s].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) == 0uL))\n";
                $loc_codeInitVar_s .= "{\n";
                $loc_codeInitVar_s .= '    rba_IoExtFscQcv_SpiInitHex_' . $$loc_workOptSig_ph{VAR}{SpiInitHex}{POSTFIX} . "[$para_numSig_s].";
                $loc_codeInitVar_s .= (keys(%{$$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}}))[0] . '.' if (exists $$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION});
                $loc_codeInitVar_s .= lc ($loc_paraName_s) . '_u16 = ';
                $loc_codeInitVar_s .= 'rba_IoExtFscSrv_NanoSeconds2TimerVal(value_s32, 1)'
                    if ($$para_confContent_ph{PARA}{$loc_paraName_s}{UNIT} eq 'time');
                $loc_codeInitVar_s .= "(unit16)rba_IoExtFscSrv_MilliAmpere2Dac8Val(value_s32,
                    ($$loc_workOptSig_ph{CURRCOMP}{RESISTOR}{VALUEP}),
                    ($$loc_workOptSig_ph{CURRCOMP}{GAIN}{VALUEP} * 1000))"
                    if ($$para_confContent_ph{PARA}{$loc_paraName_s}{UNIT} eq 'current');
                $loc_codeInitVar_s .= ";\n";
                if ($$loc_para_ph{CORRECTION} > 0)
                {
                    # $loc_codeInitVar_s .= ' - ' . $$loc_para_ph{CORRECTION};
                    $loc_codeInitVar_s .= "    if (rba_IoExtFscQcv_SpiInitHex_" . $$loc_workOptSig_ph{VAR}{SpiInitHex}{POSTFIX} . "[$para_numSig_s].";
                    $loc_codeInitVar_s .= (keys(%{$$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}}))[0] . '.' if (exists $$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION});
                    $loc_codeInitVar_s .= lc ($loc_paraName_s) . '_u16 < ' . $$loc_para_ph{CORRECTION} . ")\n";
                    $loc_codeInitVar_s .= "    {\n";
                    $loc_codeInitVar_s .= "        rba_IoExtFscQcv_SpiInitHex_" . $$loc_workOptSig_ph{VAR}{SpiInitHex}{POSTFIX} . "[$para_numSig_s].";
                    $loc_codeInitVar_s .= (keys(%{$$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}}))[0] . '.' if (exists $$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION});
                    $loc_codeInitVar_s .= lc ($loc_paraName_s) . "_u16 = 0;\n";
                    $loc_codeInitVar_s .= "    }\n";
                    $loc_codeInitVar_s .= "    else\n";
                    $loc_codeInitVar_s .= "    {\n";
                    $loc_codeInitVar_s .= "        rba_IoExtFscQcv_SpiInitHex_" . $$loc_workOptSig_ph{VAR}{SpiInitHex}{POSTFIX} . "[$para_numSig_s].";
                    $loc_codeInitVar_s .= (keys(%{$$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION}}))[0] . '.' if (exists $$loc_workOptSig_ph{TYPEDEF}{SpiInitHex}{UNION});
                    $loc_codeInitVar_s .= lc ($loc_paraName_s) . "_u16 -= " . $$loc_para_ph{CORRECTION} . ";\n";
                    $loc_codeInitVar_s .= "    }\n";
                }
                $loc_codeInitVar_s .= "}\n" . "else\n" . "{\n";
                $loc_codeInitVar_s .= "    returnVal_u8 = E_NOT_OK;\n";
                $loc_codeInitVar_s .= "}";
                # InitVar return
                $loc_returnInitVar_s = "returnVal_u8";

                # SetVar return
                $loc_returnSetVar_s .= 'rba_IoExtFscQcv_SetVarFunc(' . $para_numSig_s . ', RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIWRPARA, ';
                $loc_returnSetVar_s .= 'RBA_IOEXTFSCQCV_CONVMODE_' . uc $$para_confContent_ph{PARA}{$loc_paraName_s}{UNIT};
                $loc_returnSetVar_s .= '_SUB' . $$loc_para_ph{CORRECTION} if ($$loc_para_ph{CORRECTION} > 0);
                $loc_returnSetVar_s .= ', (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[' . $para_numSig_s . '].adrBase_u16 + ' . $$loc_para_ph{ADRESS} . '), value_s32';

                # GetVar return
                $loc_returnGetVar_s .= 'rba_IoExtFscQcv_GetVarFunc(' . $para_numSig_s . ', RBA_IOEXTFSCSRV_METHODID_QCV' . $para_numSig_s . '_SPIRDPARA, ';
                $loc_returnGetVar_s .= 'RBA_IOEXTFSCQCV_CONVMODE_' . uc $$para_confContent_ph{PARA}{$loc_paraName_s}{UNIT};
                $loc_returnGetVar_s .= '_SUB' . $$loc_para_ph{CORRECTION} if ($$loc_para_ph{CORRECTION} > 0);
                $loc_returnGetVar_s .= ', (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[' . $para_numSig_s . '].adrBase_u16 + ' . $$loc_para_ph{ADRESS} . '), dest_ps32';

                if (defined $$loc_para_ph{CB})
                {
                    $loc_returnSetVar_s .= ', &' . $$loc_para_ph{CB};
                    $loc_returnGetVar_s .= ', &' . $$loc_para_ph{CB};
                }
                else
                {
                    $loc_returnSetVar_s .= ', NULL_PTR';
                    $loc_returnGetVar_s .= ', NULL_PTR';
                }
                $loc_returnSetVar_s .= ')';
                $loc_returnGetVar_s .= ')';
                
                # store the result
                $$loc_workOptSig_ph{GENINT}{FUNC}{uc $loc_paraName_s} =
                    { 'INITVAR'   => {  'FUNCNAME'                  => 'rba_IoExtFscQcv_InitVar_' . $loc_paraName_s . $$para_workOpt_ph{PBNAME},
                                        'INTRO'                     => $loc_introInitVar_s,
                                        'CODE' . $para_numSig_s     => $loc_codeInitVar_s,
                                        'RETURN'                    => $loc_returnInitVar_s,
                                        'PARA'                      => 'sint32 value_s32', },
                      'GETVAR'    => {  'FUNCNAME'                  => 'rba_IoExtFscQcv_GetVar_' . $loc_paraName_s . $$para_workOpt_ph{PBNAME},
                                        'INTRO'                     => $loc_introGetVar_s,
                                        'CODE' . $para_numSig_s     => $loc_codeGetVar_s,
                                        'RETURN' . $para_numSig_s   => $loc_returnGetVar_s,
                                        'PARA'                      => 'sint32 * dest_ps32', },
                      'SETVAR'    => {  'FUNCNAME'                  => 'rba_IoExtFscQcv_SetVar_' . $loc_paraName_s . $$para_workOpt_ph{PBNAME},
                                        'INTRO'                     => $loc_introSetVar_s,
                                        'CODE'                      => $loc_codeSetVar_s,
                                        'RETURN' . $para_numSig_s   => $loc_returnSetVar_s,
                                        'PARA'                      => 'sint32 value_s32', }, 
                    };
                                        
                $$loc_workOptSig_ph{GENINT}{SIGNAL}{'INITVAR'} = 'sint32 value_s32';
                $$loc_workOptSig_ph{GENINT}{SIGNAL}{'GETVAR'} = 'sint32 * dest_ps32';
                $$loc_workOptSig_ph{GENINT}{SIGNAL}{'SETVAR'} = 'sint32 value_s32';

                $$loc_workOptSig_ph{GENINT}{MACRO}{uc $loc_paraName_s} =
                    { 'INITVAR'  => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . uc ($loc_paraName_s) . '].initvar_pfct(value_s32)',},
                      'GETVAR'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . uc ($loc_paraName_s) . '].getvar_pfct(dest_ps32)',},
                      'SETVAR'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . uc ($loc_paraName_s) . '].setvar_pfct(value_s32)',}, };
            }
            elsif ($$para_confContent_ph{PARA}{$loc_paraName_s}{METHODE} eq 'StartReg')
            {
                # the value and mask will be set for the current start signal
                # and automatically ored with an existing one
                my $loc_start_num_s = $$loc_workOptSig_ph{HWCONF}{START};
                   $loc_start_num_s =~ s/start//i;

                # the QCV does not fully support the 2-signals-on-same-channel
                # configuration, all the labels and macros would have to be
                # independently handled
                if (exists $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s})
                {
                    conf_process::Exit("ERROR: Two QCV on the same channel are not supported yet. " .
                                       "The QCV" . $para_numSig_s . " is the second one on device $loc_numDev_s channel $loc_numCh_s.");
                }

                # init the STARTREG and VALUE
                $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{STARTREG_MASK_0} = 0 if (!exists $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{STARTREG_MASK_0});
                $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{STARTREG_MASK_1} = 0 if (!exists $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{STARTREG_MASK_1});
                $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{VALUE_MASK_0} = 0 if (!exists $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{VALUE_MASK_0});
                $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{VALUE_MASK_1} = 0 if (!exists $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{VALUE_MASK_1});

                # store mask and value1 and value2 in the hash
                # $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{INDEX} = $para_numSig_s;
                $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{'STARTREG_MASK_' . $loc_numSeq_s} =
                    (1 << ((8 * $loc_numSeq_s) + ($loc_start_num_s - 1)));
                $$loc_workOptSig_ph{STARTREG}{DEVCH}{$loc_numDev_s}{$loc_numCh_s}{'VALUE_MASK_' . $loc_numSeq_s} |= (1 << $para_numSig_s);

                # abort for the second signal of a postbuild set, because this is handled in the generated
                # c-function rba_IoExtFscQcv_SetStartRegFunc_x + callback and
                # thus compared to the other Set/GetVars this must be called once only
                next if($para_numSig_s > 0);

                # this might be optimized directly calling the finction without help-function
                $loc_codeInitVar_s   = '(void) value_s32;'; # to avoid the warning
                $loc_returnInitVar_s = '(E_NOT_OK)';
                $loc_returnSetVar_s  = '(rba_IoExtFscQcv_SetStartRegFunc' . $$para_workOpt_ph{PBNAME} . '(value_s32))';
                $loc_returnGetVar_s  = '(rba_IoExtFscQcv_GetStartRegFunc' . $$para_workOpt_ph{PBNAME} . '(dest_ps32))';

                # store the result
                $$loc_workOptSig_ph{GENINT}{FUNC}{uc $loc_paraName_s} =
                    { 'GETVAR'    => {  'FUNCNAME'                  => 'rba_IoExtFscQcv_GetVar_' . $loc_paraName_s . $$para_workOpt_ph{PBNAME},
                                        'INTRO'                     => $loc_introGetVar_s,
                                        'CODE' . $para_numSig_s     => $loc_codeGetVar_s,
                                        'RETURN' . $para_numSig_s   => $loc_returnGetVar_s,
                                        'PARA'                      => 'sint32 * dest_ps32', },
                      'SETVAR'    => {  'FUNCNAME'                  => 'rba_IoExtFscQcv_SetVar_' . $loc_paraName_s . $$para_workOpt_ph{PBNAME},
                                        'INTRO'                     => $loc_introSetVar_s,
                                        'CODE'                      => $loc_codeSetVar_s,
                                        'RETURN' . $para_numSig_s   => $loc_returnSetVar_s,
                                        'PARA'                      => 'sint32 value_s32', }, 
                    };

                $$loc_workOptSig_ph{GENINT}{SIGNAL}{'INITVAR'} = 'sint32 value_s32';
                $$loc_workOptSig_ph{GENINT}{SIGNAL}{'GETVAR'} = 'sint32 * dest_ps32';
                $$loc_workOptSig_ph{GENINT}{SIGNAL}{'SETVAR'} = 'sint32 value_s32';

                $$loc_workOptSig_ph{GENINT}{MACRO}{uc $loc_paraName_s} =
                    { 'INITVAR'  => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . uc ($loc_paraName_s) . '].initvar_pfct(value_s32)',},
                      'GETVAR'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . uc ($loc_paraName_s) . '].getvar_pfct(dest_ps32)',},
                      'SETVAR'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . uc ($loc_paraName_s) . '].setvar_pfct(value_s32)',}, };
            }
        }
    }

    # loop over all elements to add not configured parameter to return E_NOT_OK
    my @loc_confContPara_a = sort(keys(%{$$para_confContent_ph{PARA}}));
    foreach my $loc_confContPara_s (@loc_confContPara_a)
    {
        my $loc_confContPara_ph = $$para_confContent_ph{PARA}{$loc_confContPara_s};

        # skip the ones that must be constant
        next if ($$loc_confContPara_ph{UPDATE} eq 'constant');

        if (not exists $$loc_workOptSig_ph{GENINT}{FUNC}{$loc_confContPara_s})
        {
            # add an empty entry for this variable to return E_NOT_OK
            $$loc_workOptSig_ph{GENINT}{FUNC}{$loc_confContPara_s} = {};
            $$loc_workOptSig_ph{GENINT}{MACRO}{$loc_confContPara_s} =
                { 'INITVAR'  => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . $loc_confContPara_s . '].initvar_pfct(value_s32)',},
                  'GETVAR'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . $loc_confContPara_s . '].getvar_pfct(dest_ps32)',},
                  'SETVAR'   => {  'FUNCNAME'  => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . $loc_confContPara_s . '].setvar_pfct(value_s32)',}, };
        }
    }

    # special functions
    ###############################################################
    # CERR_x
    $$loc_workOptSig_ph{GENINT}{FUNC}{'CERR_' . $para_numSig_s} =
        { 'GETDIAG'     => { 'FUNCNAME'     => 'rba_IoExtFscQcv_GetDiag_CERR' . $para_numSig_s . $$para_workOpt_ph{PBNAME},
                             'RETURN'       => 'rba_IoExtFscQcv_GetCErrFunc(' . $para_numSig_s . ', dest_pu32)',
                             'PARA'         => 'uint32 * dest_pu32', },};
    $$loc_workOptSig_ph{GENINT}{MACRO}{'CERR_' . $para_numSig_s} =
        { 'GETDIAG'     => { 'FUNCNAME'     => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'CERR_' . $para_numSig_s . '].getdiag_pfct(dest_pu32)',},};
    # DIAG_x
    $$loc_workOptSig_ph{GENINT}{FUNC}{'DIAG_' . $para_numSig_s} =
        { 'GETDIAG'     => { 'FUNCNAME'     => 'rba_IoExtFscQcv_GetDiag_DIAG' . $para_numSig_s . $$para_workOpt_ph{PBNAME},
                             'RETURN'       => 'rba_IoExtFscQcv_GetDiagFunc(' . $para_numSig_s . ', dest_pu32)',
                             'PARA'         => 'uint32 * dest_pu32', },};
    $$loc_workOptSig_ph{GENINT}{MACRO}{'DIAG_' . $para_numSig_s} =
        { 'GETDIAG'     => { 'FUNCNAME'     => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'DIAG_' . $para_numSig_s . '].getdiag_pfct(dest_pu32)',},};
    $$loc_workOptSig_ph{GENINT}{SIGNAL}{'GETDIAG'} = 'uint32 * dest_pu32';
    # PRETIM
    $$loc_workOptSig_ph{GENINT}{FUNC}{PRETIM} =
        { 'GETCONFIG' =>  {  'FUNCNAME'     => 'rba_IoExtFscQcv_GetConfig_PRETIM' . $$para_workOpt_ph{PBNAME},
                             'CODE'         => '* dest_ps32 = ' . $$loc_workOptSig_ph{PARA}{PRLNGTH}{VALUEP} / 1000 . ';',
                             'RETURN'       => 'E_OK',
                             'PARA'         => 'sint32 * dest_ps32', },};
    $$loc_workOptSig_ph{GENINT}{MACRO}{PRETIM} =
        { 'GETCONFIG' =>  {  'FUNCNAME'     => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'PRETIM' . '].getconfig_pfct(dest_ps32)',},};
    # TIME_TOLR
    $$loc_workOptSig_ph{GENINT}{FUNC}{TIME_TOLR} =
        { 'GETCONFIG' =>  {  'FUNCNAME'     => 'rba_IoExtFscQcv_GetConfig_TIME_TOLR' . $$para_workOpt_ph{PBNAME},
                             'CODE'         => '* dest_ps32 = ' . int(rba_IoExtFscSrv_Library::TicksTolr_ns(1)). ';',
                             'RETURN'       => 'E_OK',
                             'PARA'         => 'sint32 * dest_ps32', },};
    $$loc_workOptSig_ph{GENINT}{MACRO}{TIME_TOLR} =
        { 'GETCONFIG' =>  {  'FUNCNAME'     => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'TIME_TOLR' . '].getconfig_pfct(dest_ps32)',},};
    # CURR_TOLR
    $$loc_workOptSig_ph{GENINT}{FUNC}{CURR_TOLR} =
        { 'GETCONFIG' =>  {  'FUNCNAME'     => 'rba_IoExtFscQcv_GetConfig_CURR_TOLR' . $$para_workOpt_ph{PBNAME},
                             'CODE'         => '* dest_ps32 = ' . int(rba_IoExtFscSrv_Library::DacTolr_mA(
                                                  ($$loc_workOptSig_ph{CURRCOMP}{RESISTOR}{VALUEP} / 1000),
                                                  ($$loc_workOptSig_ph{CURRCOMP}{GAIN}{VALUEP}))) . ';',
                             'RETURN'       => 'E_OK',
                             'PARA'         => 'sint32 * dest_ps32', },};
    $$loc_workOptSig_ph{GENINT}{MACRO}{CURR_TOLR} =
        { 'GETCONFIG' =>  {  'FUNCNAME'     => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_' . 'CURR_TOLR' . '].getconfig_pfct(dest_ps32)',},};
    $$loc_workOptSig_ph{GENINT}{SIGNAL}{'GETCONFIG'} = 'sint32 * dest_ps32';

    # add the additional macros for the TOLR interface
    my @loc_datasetPara_a = ('NORMAL', 'RECAP', 'PARA');
    foreach my $loc_datasetPara_s (@loc_datasetPara_a)
    {
        # run a loop over all paramters and dataset elements
        my @loc_mergedXPara_a = sort(keys(%{$$para_confContent_ph{$loc_datasetPara_s}}));
        foreach my $loc_mergedXPara_s (@loc_mergedXPara_a)
        {
            my $loc_mergedXPara_ph = $$para_confContent_ph{$loc_datasetPara_s}{$loc_mergedXPara_s};

            next if (($loc_mergedXPara_s eq 'METHODE') ||
                     ($loc_mergedXPara_s eq 'UPDATE') );

            if ($$loc_mergedXPara_ph{UNIT} eq 'current')
            {
                $$loc_workOptSig_ph{GENINT}{MACRO}{$loc_mergedXPara_s . '_TOLR'} =
                { 'GETCONFIG' =>  {  'FUNCNAME'     => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_CURR_TOLR].getconfig_pfct(dest_ps32)',},}
            }
            elsif ($$loc_mergedXPara_ph{UNIT} eq 'time')
            {
                $$loc_workOptSig_ph{GENINT}{MACRO}{$loc_mergedXPara_s . '_TOLR'} =
                { 'GETCONFIG' =>  {  'FUNCNAME'     => 'rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)',},}
            }
        }
    }
}

####################################################################################################
#
# CreateTypedef
#
# This routine creates the type definitions for the physical and the the hex values.
# It ist signal specific.
#
# \param    [0] working hash
#           [1] temp hash
#           [2] report hash
#           [3] configuration reference
#           [4] signal number
#
####################################################################################################
sub CreateTypedef
{
    my $para_work_ph            = $_[0];
    my $para_temp_ph            = $_[1];
    # my $para_report_ph            = $_[2];
    my $para_confContent_ph     = $_[3];
    my $para_numSig_s           = $_[4];
    my $loc_workSig_ph            = $$para_work_ph{'QCV'.$para_numSig_s};

    
    # create init typedef for normal dataset
    ###############################################################
    {
        my $work_dset_ph = $$loc_workSig_ph{NORMAL}
            if (exists $$loc_workSig_ph{NORMAL});
        
        # set the postfixes for data sets
        $$loc_workSig_ph{TYPEDEF}{DSetNormalPhys}{POSTFIX}      = 'tst';
        $$loc_workSig_ph{TYPEDEF}{DSetNormalPhys}{DESC}         = 'typedef for physical representation of the Normal dataset';
        $$loc_workSig_ph{TYPEDEF}{DSetNormalPhys}{CONVERT}[0]   = 'DSetNormalHex';
        $$loc_workSig_ph{TYPEDEF}{DSetNormalHex}{POSTFIX}       = 'tst';
        $$loc_workSig_ph{TYPEDEF}{DSetNormalHex}{DESC}          = 'typedef for DGDI-S representation of the Normal dataset';
        $$loc_workSig_ph{TYPEDEF}{DSetNormalHex}{CONVERT}[0]    = 'DSetNormalPhys';
        
        # loop over all parameters in dataset
        my @loc_dsetPara_a = sort(keys(%{$$work_dset_ph{PARA}}));
        foreach my $loc_dsetPara_s (@loc_dsetPara_a)
        {
            # create the postfix for PHYS
            my $loc_postfix_s = $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{TYPEP};
            $loc_postfix_s =~ s/int//;  # remove the int from _uint8 to get _u8

            # create typedef phys element
            $$loc_workSig_ph{TYPEDEF}{DSetNormalPhys}{STRUCT}{lc ($loc_dsetPara_s)} =
            {   'TAG'           => $loc_dsetPara_s,
                'POSTFIX'       => lc ($loc_postfix_s),
                'TYPE'          => $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{TYPEP},
            };

            # create the postfix for HEX
            $loc_postfix_s = $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{TYPEH};
            $loc_postfix_s =~ s/int//;  # remove the int from _uint8 to get _u8
            
            if (exists $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE})
            {
                # the low byte will be handled along with the high byte
                if ($$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE_POS} eq 'low')
                {
                    next ;
                }

                # enhance typedef phys element of the xxxh_xxxl element only
                $$loc_workSig_ph{TYPEDEF}{DSetNormalPhys}{STRUCT}{lc ($loc_dsetPara_s)}{CONVERT} =
                    [lc ($loc_dsetPara_s . '_' . $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE})];
                $$loc_workSig_ph{TYPEDEF}{DSetNormalPhys}{STRUCT}{lc ($loc_dsetPara_s)}{METHOD} =
                    '(uint16)rba_IoExtFscSrv_MilliAmpere2Dac8Val';
                $$loc_workSig_ph{TYPEDEF}{DSetNormalPhys}{STRUCT}{lc ($loc_dsetPara_s)}{METHODPARA} =
                    ['VAR', $$loc_workSig_ph{CURRCOMP}{RESISTOR}{VALUEP}, $$loc_workSig_ph{CURRCOMP}{GAIN}{VALUEP} * 1000];
                $$loc_workSig_ph{TYPEDEF}{DSetNormalPhys}{STRUCT}{lc ($loc_dsetPara_s)}{CORRECTION} = 
                    $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{CORRECTION}
                    if (exists $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{CORRECTION});
                $$loc_workSig_ph{TYPEDEF}{DSetNormalPhys}{STRUCT}{lc ($loc_dsetPara_s)}{VALUEH_MAX} = 
                    $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{VALUEH_MAX}
                    if (exists $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{VALUEH_MAX});
                
                # special handling for byte elements
                my $loc_dsetParaHexElemName_s = lc ($loc_dsetPara_s . '_' . $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE});
                $$para_temp_ph{NormalHex}{STRUCT}{$loc_dsetParaHexElemName_s} =
                {   'TYPE'          => $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{TYPEH},
                    'POSTFIX'       =>  lc ($loc_postfix_s),
                    'TAG'           => $loc_dsetPara_s . '_' . $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE},
                    'CONVERT'       => [lc($loc_dsetPara_s), lc($$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{SHARE})],
                    'METHOD'        => 'rba_IoExtFscSrv_Dac8Val2MilliAmpere',
                    'METHODPARA'    => ['VAR', $$loc_workSig_ph{CURRCOMP}{RESISTOR}{VALUEP}, $$loc_workSig_ph{CURRCOMP}{GAIN}{VALUEP} * 1000],
                };
                $$para_temp_ph{NormalHex}{STRUCT}{$loc_dsetParaHexElemName_s}{CORRECTION} = 
                    $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{CORRECTION}
                    if (exists $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{CORRECTION});
                $$para_temp_ph{NormalHex}{STRUCT}{$loc_dsetParaHexElemName_s}{VALUEH_MAX} = 
                    $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{VALUEH_MAX}
                    if (exists $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{VALUEH_MAX});
            }
            else
            {
                # create typedef hex element
                $$para_temp_ph{NormalHex}{STRUCT}{lc ($loc_dsetPara_s)} =
                {   'TAG'           => $loc_dsetPara_s,
                    'POSTFIX'       => lc ($loc_postfix_s),
                    'TYPE'          => $$para_confContent_ph{NORMAL}{$loc_dsetPara_s}{TYPEH},
                    'CONVERT'       => [lc($loc_dsetPara_s)],
                    'METHOD'        => 'rba_IoExtFscSrv_Dac8Val2MilliAmpere',
                    'METHODPARA'    => ['VAR', $$loc_workSig_ph{CURRCOMP}{RESISTOR}{VALUEP}, $$loc_workSig_ph{CURRCOMP}{GAIN}{VALUEP} * 1000],
                };
                $$para_temp_ph{NormalHex}{STRUCT}{lc ($loc_dsetPara_s)}{CORRECTION} = 
                    $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{CORRECTION}
                    if (exists $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{CORRECTION});
                $$para_temp_ph{NormalHex}{STRUCT}{lc ($loc_dsetPara_s)}{VALUEH_MAX} = 
                    $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{VALUEH_MAX}
                    if (exists $$loc_workSig_ph{NORMAL}{PARA}{$loc_dsetPara_s}{VALUEH_MAX});
            }
        }
        $$loc_workSig_ph{TYPEDEF}{DSetNormalHex}{STRUCT} = $$para_temp_ph{NormalHex}{STRUCT};
    }

    # create typedef for recap dataset
    ###############################################################
    {
        my $work_dset_ph = $$loc_workSig_ph{RECAP}
            if (exists $$loc_workSig_ph{RECAP});
        my $loc_concatValRecap = '';

        # create typedef names
        my $loc_typedefRecapHex_s   = 'DSetRecapHex';
        my $loc_typedefRecapPhys_s  = 'DSetRecap' . ucfirst(lc($$loc_workSig_ph{ACMODE})) . 'Phys';
        $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapHex_s}{POSTFIX}      = 'tun';
        $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapHex_s}{DESC}         = 'typedef for DGDI-S representation of the Recap dataset';
        $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapHex_s}{CONVERT}[0]   = $loc_typedefRecapPhys_s;
        $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapPhys_s}{POSTFIX}     = 'tst';
        $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapPhys_s}{DESC}        = 'typedef for physical representation of the Recap dataset';
        $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapPhys_s}{CONVERT}[0]  = $loc_typedefRecapHex_s;

        # loop over all parameters in dataset
        my @loc_dsetPara_a = sort(keys(%{$$work_dset_ph{PARA}}));
        foreach my $loc_dsetPara_s (@loc_dsetPara_a)
        {
            # create the postfix for HEX
            my $loc_postfix_s = $$para_confContent_ph{RECAP}{$loc_dsetPara_s}{TYPEH};
            $loc_postfix_s =~ s/int//;  # remove the int from _uint8 to get _u8

            # create typedef hex element
            $$para_temp_ph{RecapHex}{UNION}{lc ($loc_dsetPara_s)} =
            {   'TAG'           => $loc_dsetPara_s,
                'POSTFIX'       => lc ($loc_postfix_s),
                'TYPE'          => $$para_confContent_ph{RECAP}{$loc_dsetPara_s}{TYPEH},
                'CONVERT'       => [lc($loc_dsetPara_s)],
                'METHOD'        => 'rba_IoExtFscSrv_TimerVal2NanoSeconds',
                'METHODPARA'    => ['VAR', 1],
            };
            $$para_temp_ph{RecapHex}{UNION}{lc ($loc_dsetPara_s)}{CORRECTION} = 
                $$loc_workSig_ph{RECAP}{PARA}{$loc_dsetPara_s}{CORRECTION}
                if (exists $$loc_workSig_ph{RECAP}{PARA}{$loc_dsetPara_s}{CORRECTION});
            $$para_temp_ph{RecapHex}{UNION}{lc ($loc_dsetPara_s)}{VALUEH_MAX} = 
                $$loc_workSig_ph{RECAP}{PARA}{$loc_dsetPara_s}{VALUEH_MAX}
                if (exists $$loc_workSig_ph{RECAP}{PARA}{$loc_dsetPara_s}{VALUEH_MAX});


            # create the postfix for HEX
            $loc_postfix_s = $$para_confContent_ph{RECAP}{$loc_dsetPara_s}{TYPEP};
            $loc_postfix_s =~ s/int//;  # remove the int from _uint8 to get _u8

            # create typedef phys element
            $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapPhys_s}{STRUCT}{lc ($loc_dsetPara_s)} =
            {   'TAG'           => $loc_dsetPara_s,
                'POSTFIX'       => lc ($loc_postfix_s),
                'TYPE'          => $$para_confContent_ph{RECAP}{$loc_dsetPara_s}{TYPEP},
                'CONVERT'       => [lc($loc_dsetPara_s)],
                'METHOD'        => 'rba_IoExtFscSrv_NanoSeconds2TimerVal',
                'METHODPARA'    => ['VAR', 1],
            };
            $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapPhys_s}{STRUCT}{lc ($loc_dsetPara_s)}{CORRECTION} = 
                $$loc_workSig_ph{RECAP}{PARA}{$loc_dsetPara_s}{CORRECTION}
                if (exists $$loc_workSig_ph{RECAP}{PARA}{$loc_dsetPara_s}{CORRECTION});
            $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapPhys_s}{STRUCT}{lc ($loc_dsetPara_s)}{VALUEH_MAX} = 
                $$loc_workSig_ph{RECAP}{PARA}{$loc_dsetPara_s}{VALUEH_MAX}
                if (exists $$loc_workSig_ph{RECAP}{PARA}{$loc_dsetPara_s}{VALUEH_MAX});

        }
        $$loc_workSig_ph{TYPEDEF}{$loc_typedefRecapHex_s}{UNION}{lc ($$loc_workSig_ph{ACMODE})} = 
            $$para_temp_ph{RecapHex}{UNION};
    }

    # create typedef for SpiInit - Union in RAM
    # create typedef for SpiInitBimp/Css - struct in Flash, 
    #    because unions can not be initialized
    ###############################################################
    {
        $$loc_workSig_ph{TYPEDEF}{SpiInitHex} =  
            {   'POSTFIX'   =>  'tun',
                'DESC'      =>  'typedef for RAM initialization via Spi',
            };
        $$loc_workSig_ph{TYPEDEF}{InitSpiBuf} =  
            {   'POSTFIX'   =>  'tun',
                'DESC'      =>  'typedef for Flash initialization via Spi',
                'CONVERT'   =>  ['SpiInitHex'],
                'METHOD'    =>  '',
            };
            
        # add all normal parameters
        my @loc_para_a = sort(keys(%{$$para_temp_ph{NormalHex}{STRUCT}}));
        foreach my $loc_paraName_s (@loc_para_a)
        {
            my $loc_paraName_ph = $$para_temp_ph{NormalHex}{STRUCT}{$loc_paraName_s};
            
            $$loc_workSig_ph{TYPEDEF}{SpiInitHex}{UNION}{lc ($$loc_workSig_ph{ACMODE})}{$loc_paraName_s} =
            $$loc_workSig_ph{TYPEDEF}{InitSpiBuf}{UNION}{lc($$loc_workSig_ph{ACMODE})}{$loc_paraName_s} =
                {   'TYPE'      => $$loc_paraName_ph{TYPE},
                    'POSTFIX'   => $$loc_paraName_ph{POSTFIX},
                    'CONVERT'   => [lc($loc_paraName_s)],
                    'METHOD'    => '',
                };
        }
        # add all recap parameters
        # my @loc_para_a = sort(keys(%{$$para_temp_ph{RecapHex}{UNION}}));
        @loc_para_a = sort(keys(%{$$para_temp_ph{RecapHex}{UNION}}));
        foreach my $loc_paraName_s (@loc_para_a)
        {
            my $loc_paraName_ph = $$para_temp_ph{RecapHex}{UNION}{$loc_paraName_s};

            $$loc_workSig_ph{TYPEDEF}{SpiInitHex}{UNION}{lc ($$loc_workSig_ph{ACMODE})}{$loc_paraName_s} =
            $$loc_workSig_ph{TYPEDEF}{InitSpiBuf}{UNION}{lc($$loc_workSig_ph{ACMODE})}{$loc_paraName_s} =
                {   'TYPE'      => $$loc_paraName_ph{TYPE},
                    'POSTFIX'   => $$loc_paraName_ph{POSTFIX},
                    'CONVERT'   => [lc($loc_paraName_s)],
                    'METHOD'    => '',
                };
        }
        
        # add all parameters
        # my @loc_para_a = sort(keys(%{$$loc_workSig_ph{PARA}}));
        @loc_para_a = sort(keys(%{$$loc_workSig_ph{PARA}}));
        foreach my $loc_paraName_s (@loc_para_a)
        {
            if (($$loc_workSig_ph{PARA}{$loc_paraName_s}{CAT} eq 'variable') &&
                ($$para_confContent_ph{PARA}{$loc_paraName_s}{METHODE} eq 'locate'))
            {
                my $loc_postfix_s = $$loc_workSig_ph{PARA}{$loc_paraName_s}{TYPEH};
                $loc_postfix_s =~ s/int//;

                # create SPI buffer with init values
                $$loc_workSig_ph{TYPEDEF}{SpiInitHex}{UNION}{lc ($$loc_workSig_ph{ACMODE})}{lc ($loc_paraName_s)} =
                $$loc_workSig_ph{TYPEDEF}{InitSpiBuf}{UNION}{lc($$loc_workSig_ph{ACMODE})}{lc ($loc_paraName_s)} =
                {   'TYPE'      => $$loc_workSig_ph{PARA}{$loc_paraName_s}{TYPEH},
                    'POSTFIX'   => $loc_postfix_s,
                    'CONVERT'   => [lc($loc_paraName_s)],
                    'METHOD'    =>  '',
                };
            }
        }
        
        # add additional variables
        my @loc_addVar_a = sort(keys(%{$$loc_workSig_ph{ADDVAR}}));
        foreach my $loc_addVar_s (@loc_addVar_a)
        {
            my $loc_addVar_ph = $$loc_workSig_ph{ADDVAR}{$loc_addVar_s};
            my $loc_postfix_s = $$loc_addVar_ph{TYPEH};
            $loc_postfix_s =~ s/int//;

            # create SPI buffer with init values
            # dynamic data dont need to be initialized with 0 from flash, will be 0 from RAM initialization
            $$loc_workSig_ph{TYPEDEF}{SpiInitHex}{UNION}{lc ($$loc_workSig_ph{ACMODE})}{lc ($loc_addVar_s)} =
            # $$loc_workSig_ph{TYPEDEF}{InitSpiBuf}{UNION}{lc($$loc_workSig_ph{ACMODE})}{lc ($loc_addVar_s)} =
            {   'TYPE'      => $$loc_addVar_ph{TYPEH},
                'POSTFIX'   => $loc_postfix_s,
                'CONVERT'   => [lc($loc_addVar_s)],
                'METHOD'    =>  '',
            };
        }
    }

    # create typedef para read/write and diag read/write
    ###############################################################
    {
        $$loc_workSig_ph{TYPEDEF}{RdWrPara} =   {   'STRUCT'    =>  {   'data'      => { 'TYPE'     => 'uint16', 
                                                                                         'POSTFIX'  => 'u16'},
                                                                    },
                                                    'POSTFIX'   =>  'tst',
                                                    'DESC'      =>  'typedef for SPI buffer to read/write parameter',
                                                };
        $$loc_workSig_ph{TYPEDEF}{RdStatusReg} =  { 'STRUCT'    =>  {   'data'      => { 'TYPE'     => 'uint16', 
                                                                                         'POSTFIX'  => 'u16'},
                                                                    },
                                                    'POSTFIX'   =>  'tst',
                                                    'DESC'      =>  'typedef for SPI buffer to read/write status register',
                                                  };
        
        my @loc_addVar_a = sort(keys(%{$$loc_workSig_ph{ADDVAR}}));
        foreach my $loc_addVar_s (@loc_addVar_a)
        {
            my $loc_addVar_ph = $$loc_workSig_ph{ADDVAR}{$loc_addVar_s};

            next if ($loc_addVar_s !~ /^DIAG/);

            my $loc_typePostFix_s = $$loc_addVar_ph{TYPEH};
            $loc_typePostFix_s =~ s/int//;

            $$para_temp_ph{RdWrDiag}{STRUCT}{lc ($loc_addVar_s)} =
                {   'TYPE'      => $$loc_addVar_ph{TYPEH},
                    'POSTFIX'      => $loc_typePostFix_s,
                };
        }

        $$loc_workSig_ph{TYPEDEF}{RdWrDiag} =   {   'STRUCT'    =>  $$para_temp_ph{RdWrDiag}{STRUCT},
                                                    'POSTFIX'   =>  'tst',
                                                    'DESC'      =>  'typedef for SPI buffer to read/write diagnosis values',
                                                };
    }

    # create typedef for ForeignData and ConstData
    ###############################################################
    {
        $$loc_workSig_ph{TYPEDEF}{ForeignData} =  { 'STRUCT' => {   'adrStatusReg'      => { 'TYPE'     => 'uint16', 
                                                                                             'POSTFIX'  => 'u16'},
                                                                    # 'adrCntrlReg'       => { 'TYPE'     => 'uint16', 
                                                                                             # 'POSTFIX'  => 'u16'},
                                                                    'adrBase'           => { 'TYPE'     => 'uint16', 
                                                                                             'POSTFIX'  => 'u16'},
                                                                    'methodIdRdStatus'  => { 'TYPE'     => 'rba_IoExtFscSrv_MethodId_ten', 
                                                                                             'POSTFIX'  => 'en'},
                                                                    'methodIdRdDiag'    => { 'TYPE'     => 'rba_IoExtFscSrv_MethodId_ten', 
                                                                                             'POSTFIX'  => 'en'},
                                                                    'methodIdWrDiag'    => { 'TYPE'     => 'rba_IoExtFscSrv_MethodId_ten', 
                                                                                             'POSTFIX'  => 'en'},
                                                                },
                                                    'POSTFIX'   =>  'tst',
                                                    'DESC'      =>  'typedef for constant data from FscSrv',
                                                };
        $$loc_workSig_ph{TYPEDEF}{ConstData} =  {   'STRUCT' => {   
                                                                    # 'gain'                      => { 'TYPE'     => 'uint16', 
                                                                                                     # 'POSTFIX'  => 'u16', }, 
                                                                    # 'res'                       => { 'TYPE'     => 'uint16', 
                                                                                                     # 'POSTFIX'  => 'u16', },
                                                                    # 'adrVarBegin'               => { 'TYPE'     => 'uint16', 
                                                                                                     # 'POSTFIX'  => 'u16', },
                                                                    'adrDiagBegin'              => { 'TYPE'     => 'uint16', 
                                                                                                     'POSTFIX'  => 'u16', },
                                                                    # 'adrVarLength'              => { 'TYPE'     => 'uint16', 
                                                                                                     # 'POSTFIX'  => 'u16', },
                                                                    'tprescl'                   => { 'TYPE'     => 'uint16', 
                                                                                                     'POSTFIX'  => 'u16', },
                                                                    'tacScBat1_curRiseTimMaxHS' => { 'TYPE'     => 'uint16', 
                                                                                                     'POSTFIX'  => 'u16', },
                                                                    'tacScBat1_curRiseTimMaxLS' => { 'TYPE'     => 'uint16', 
                                                                                                     'POSTFIX'  => 'u16', },
                                                                    'tacScBat1_curRiseTimMinHS' => { 'TYPE'     => 'uint16', 
                                                                                                     'POSTFIX'  => 'u16', },
                                                                    'tacScGnd1_voltRisTim'      => { 'TYPE'     => 'uint16', 
                                                                                                     'POSTFIX'  => 'u16', },
                                                                    'tacScGnd2_voltFallTim'     => { 'TYPE'     => 'uint16', 
                                                                                                     'POSTFIX'  => 'u16', },
                                                                    'acMode'                    => { 'TYPE'     => 'rba_IoExtFscQcv_AcousticsMode_ten', 
                                                                                                     'POSTFIX'  => 'en', },
                                                                },
                                                    'POSTFIX'   => 'tst',
                                                    'DESC'      => 'typedef for signal specific constant data',
                                                };
     }

    # add ORDER to all typedefs
    ###############################################################
    foreach my $loc_workTypedef_s (keys(%{$$loc_workSig_ph{TYPEDEF}}))
    {
        my $loc_workTypedef_ph = $$loc_workSig_ph{TYPEDEF}{$loc_workTypedef_s};

        # loop over all memlay to assign variables
        my $loc_memlayIdx_s = 0;
        my @loc_memlay_a = @{$$loc_workSig_ph{MEMLAY}};
        foreach my $loc_memlay_ph (@loc_memlay_a)
        {
            if (exists $$loc_memlay_ph{VAR})
            {
                my $loc_memlayVar_s = $$loc_memlay_ph{VAR};

                # the normal dataset is named e.g. hcurh_hcurl, 
                # thus when checking this the name has to be separated
                if ($loc_memlayVar_s =~ /([a-zA-Z]+)_([a-zA-Z]+)/)
                {
                    # add the position of the first var
                    if (((exists $$loc_workTypedef_ph{STRUCT}) &&
                         (exists $$loc_workTypedef_ph{STRUCT}{$1})) ||
                        ((exists $$loc_workTypedef_ph{UNION}) &&
                         (exists $$loc_workTypedef_ph{UNION}{lc ($$loc_workSig_ph{ACMODE})}{$1})))
                    {
                        push (@{$$loc_workTypedef_ph{ORDER}}, $1);

                        # take the names of the second var
                        $loc_memlayVar_s = $2;
                    }
                }

                # add the position of the first var
                if (((exists $$loc_workTypedef_ph{STRUCT}) &&
                     (exists $$loc_workTypedef_ph{STRUCT}{$loc_memlayVar_s})) ||
                    ((exists $$loc_workTypedef_ph{UNION}) &&
                     (exists $$loc_workTypedef_ph{UNION}{lc ($$loc_workSig_ph{ACMODE})}{$loc_memlayVar_s})))
                {
                    push (@{$$loc_workTypedef_ph{ORDER}}, $loc_memlayVar_s);
                }
            }
        }

        # second run to assign others alphabetically
        my @loc_workTypedefElem_a;
        @loc_workTypedefElem_a = sort(keys(%{$$loc_workTypedef_ph{UNION}{lc ($$loc_workSig_ph{ACMODE})}})) 
            if (exists $$loc_workTypedef_ph{UNION});
        @loc_workTypedefElem_a = sort(keys(%{$$loc_workTypedef_ph{STRUCT}})) 
            if (exists $$loc_workTypedef_ph{STRUCT});
            
        # loop over the elements
        foreach my $loc_workTypedefElem_s (@loc_workTypedefElem_a)
        {
            # check if the elem is alreday in the list
            # by turning it into a hash and ask for exists
            my %loc_typedefOrder_h = map { $_ => 1 } @{$$loc_workTypedef_ph{ORDER}};
            next if (exists $loc_typedefOrder_h{$loc_workTypedefElem_s});
            
            push (@{$$loc_workTypedef_ph{ORDER}}, $loc_workTypedefElem_s);
        }
    }
}

####################################################################################################
#
# GenerateH
#
# This routine creates PBCfg header file
#
####################################################################################################
sub GenerateH
{
    my $para_work_pa            = $_[0];
    my $para_workMerge_pa       = $_[1];
    my $para_workOpt_pa         = $_[2];
    my $para_workOptMerged_pa   = $_[3];
    my $para_workMergedAll_ph   = $_[4];
    my $para_temp_ph            = $_[5];
    my $para_report_ph          = $_[6];
    my $para_locConfig_ph       = $_[7];
    my $para_path_ph            = $_[8];
    my $para_flist_pa           = $_[9];

    my $loc_outputText_s         = '';
    my $loc_configSetIdx_s;

    # find out how many QCV there are in the different config sets
    my $loc_maxNumSig_s         = 0;
    my $loc_maxNumSigNormal_s   = 0;
    my $loc_maxNumSigBimp_s     = 0;
    my $loc_maxNumSigCss_s      = 0;
    my $loc_maxNumSigRecap_s    = 0;
    my $loc_numLcs_s            = 0;
    # my $loc_numLcs_s              = scalar (@{$para_workOpt_pa});
    my $loc_numCs_s             = 0;
    
    foreach my $para_workOpt_ph (@{$para_workOpt_pa})
    {
        next if (exists $$para_workOpt_ph{noQCV});

        # get the maximum number of signals 
        $loc_maxNumSig_s = (scalar(keys(%{$para_workOpt_ph})) - 2)
            if ((scalar(keys(%{$para_workOpt_ph})) - 2) > $loc_maxNumSig_s);

        # get the number of signals per type
        my $loc_maxNumSigTempNormal_s   = 0;
        my $loc_maxNumSigTempBimp_s     = 0;
        my $loc_maxNumSigTempCss_s      = 0;
        my $loc_maxNumSigTempRecap_s      = 0;
        my @loc_workOptSignal_a = sort(keys(%{$para_workOpt_ph}));
        foreach my $loc_workOptSignal_s (@loc_workOptSignal_a)
        {
            my $loc_workSignal_ph = $$para_workOpt_ph{$loc_workOptSignal_s};
            
            next if ($loc_workOptSignal_s =~ /^PBNAME/);

            # count the different signals
            $loc_maxNumSigTempNormal_s++;
            $loc_maxNumSigTempBimp_s++ if ($$loc_workSignal_ph{ACMODE} eq 'BIMP');
            $loc_maxNumSigTempCss_s++ if ($$loc_workSignal_ph{ACMODE} eq 'CSS');
            $loc_maxNumSigTempRecap_s++ if (($$loc_workSignal_ph{ACMODE} eq 'BIMP') || ($$loc_workSignal_ph{ACMODE} eq 'CSS'));
        }
        # store maximum
        $loc_maxNumSigNormal_s = $loc_maxNumSigTempNormal_s if ($loc_maxNumSigNormal_s < $loc_maxNumSigTempNormal_s);
        $loc_maxNumSigBimp_s   = $loc_maxNumSigTempBimp_s if ($loc_maxNumSigBimp_s < $loc_maxNumSigTempBimp_s);
        $loc_maxNumSigCss_s    = $loc_maxNumSigTempCss_s if ($loc_maxNumSigCss_s < $loc_maxNumSigTempCss_s);
        $loc_maxNumSigRecap_s  = $loc_maxNumSigTempRecap_s if ($loc_maxNumSigRecap_s < $loc_maxNumSigTempRecap_s);
        
        # get the mumber of optimized config sets
        $loc_numLcs_s++;
    }
    
    foreach my $loc_work_ph (@{$para_work_pa})
    {
        next if (exists $$loc_work_ph{noQCV});
        $loc_numCs_s++;
    }

    # Load the template file into the 'contents' member
    ###################################################
    {
        my $loc_template_s        = 'rba_IoExtFscQcv_PBcfg.ht';
        my $loc_templatePath_s    = $$para_path_ph{scripts} . $loc_template_s;

        open(TEMPLATE, '<' . $loc_templatePath_s)
            or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
        {
            local $/;
            $$para_temp_ph{FILECONT} = <TEMPLATE>;
        }
        close(TEMPLATE);
    }

    #########################################################################
    #
    # write the typedefinition for the signal enum
    #
    #########################################################################
    $loc_outputText_s   = '';

    # generate rba_IoExtFscQcv_ConvMode_ten typedef
    ###################################################
    # entry code
    $loc_outputText_s .= "typedef enum\n";
    $loc_outputText_s .= "{\n";
    
    # static definitions
    # attention: The *TIME, *TIME_SUB1, *TIME_SUB2 etc. must be in series
    $loc_outputText_s .= "    RBA_IOEXTFSCQCV_CONVMODE_TIME,\n";
    $loc_outputText_s .= "    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB1,\n";
    $loc_outputText_s .= "    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB2,\n";
    $loc_outputText_s .= "    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB3,\n";
    $loc_outputText_s .= "    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB4,\n";
    $loc_outputText_s .= "    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB5,\n";
    $loc_outputText_s .= "    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB6,\n";
    $loc_outputText_s .= "    RBA_IOEXTFSCQCV_CONVMODE_VOLTAGE,\n";
    $loc_outputText_s .= "    RBA_IOEXTFSCQCV_CONVMODE_CURRENT,\n";

    # dynamic definitions 
    my @loc_typedefSrc_a = sort(keys(%{$$para_workMergedAll_ph{TYPEDEF}}));
    foreach my $loc_typeDefSrcName_s (@loc_typedefSrc_a)
    {
        my $loc_typedefSrc_ph = $$para_workMergedAll_ph{TYPEDEF}{$loc_typeDefSrcName_s};
        
        # only generate conversion function for marked elements
        next if (not exists $$loc_typedefSrc_ph{CONVERT});
        
        # loop over the array elements in CONVERT
        my @loc_typedefDest_a = @{$$loc_typedefSrc_ph{CONVERT}};
        foreach my $loc_typeDefDestName_s (@loc_typedefDest_a)
        {
            # print switch case
            $loc_outputText_s .= '    RBA_IOEXTFSCQCV_CONVMODE_' . uc($loc_typeDefSrcName_s) . '_' . uc($loc_typeDefDestName_s) . ",\n";
        }
    }

    $loc_outputText_s =~ s/,\n$/\n/; # remove the last ,
    $loc_outputText_s .= "} rba_IoExtFscQcv_ConvMode_ten;\n\n";

    
    # generate rba_IoExtFscQcv_Signals_ten typedef
    ###################################################
    # entry code
    $loc_outputText_s .= "typedef enum\n";
    $loc_outputText_s .= "{\n";

    # print the signals
    my @loc_signalEnum_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{FUNC}}));
    foreach my $loc_signalEnum_s (@loc_signalEnum_a)
    {
        $loc_outputText_s .= '    RBA_IOEXTFSCQCV_' . $loc_signalEnum_s . ",\n";
    }

    $loc_outputText_s =~ s/,\n$/\n/; # remove the last ,
    $loc_outputText_s .= "} rba_IoExtFscQcv_Signals_ten;\n\n";
    $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_NOF_SIG ' . scalar(keys(%{$$para_workMergedAll_ph{GENINT}{FUNC}})) . "\n";;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_TYPEDEF_SIGNALENUM\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # write the typedefinition for all
    #
    #########################################################################
    $loc_outputText_s = '';
    #  loop over all typedefs for the device in hash
    my @loc_typedef_a = sort(keys(%{$$para_workMergedAll_ph{TYPEDEF}}));
    foreach my $loc_typedef_s (@loc_typedef_a)
    {
        my $loc_typedef_ph = $$para_workMergedAll_ph{TYPEDEF}{$loc_typedef_s};
        $loc_outputText_s .= '/* ' . $$loc_typedef_ph{DESC} . " */\n";
        
        # different handing for UNION and STRUCT
        if ((exists $$loc_typedef_ph{UNION}) &&
            (exists $$loc_typedef_ph{STRUCT}) )
        {
            conf_process::Exit("ERROR: Internal Error, UNION and STRUCT in $loc_typedef_s existing.");
        }        
        elsif (exists $$loc_typedef_ph{UNION})
        {
            $loc_outputText_s .= "typedef union\n";
            $loc_outputText_s .= "{\n";
            
            # loop over all elements in the union
            my @loc_typedefUnion_a = sort(keys(%{$$loc_typedef_ph{UNION}}));
            foreach my $loc_typedefUnion_s (@loc_typedefUnion_a)
            {
                my $loc_typedefUnion_ph = $$loc_typedef_ph{UNION}{$loc_typedefUnion_s};

                $loc_outputText_s .= "    struct\n";
                $loc_outputText_s .= "    {\n";

                # there is a particular order of elements inside the eMGS ram 
                # that must be maintained for the hex typedefs and can be used for the 
                # phys typedefs, thus we go though the memlay to get the order
                my @loc_typdefOrder_a = @{$$loc_typedef_ph{ORDER}};
                foreach my $loc_typdefOrder_s (@loc_typdefOrder_a)
                {
                    if (exists $$loc_typedefUnion_ph{$loc_typdefOrder_s})
                    {
                        # for the generation take the actual name $$loc_memlay_ph{VAR}
                        my $loc_typedefElem_ph = $$loc_typedefUnion_ph{$loc_typdefOrder_s};
                        $loc_outputText_s .= "        " . $$loc_typedefElem_ph{TYPE} . " ";
                        $loc_outputText_s .= $loc_typdefOrder_s . '_' . $$loc_typedefElem_ph{POSTFIX} . ";\n";
                    }
                }
                $loc_outputText_s .= '    } ' . $loc_typedefUnion_s . ";\n";
            }
        }
        elsif (exists $$loc_typedef_ph{STRUCT})
        {
            my $loc_typedefStruct_ph = $$loc_typedef_ph{STRUCT};

            $loc_outputText_s .= "typedef struct\n";
            $loc_outputText_s .= "{\n";

            # there is a particular order of elements inside the eMGS ram 
            # that must be maintained for the hex typedefs and can be used for the 
            # phys typedefs, thus we go though the memlay to get the order
            my @loc_typdefOrder_a = @{$$loc_typedef_ph{ORDER}};
            foreach my $loc_typdefOrder_s (@loc_typdefOrder_a)
            {
                if (exists $$loc_typedefStruct_ph{$loc_typdefOrder_s})
                {
                    # for the generation take the actual name $$loc_memlay_ph{VAR}
                    my $loc_typedefElem_ph = $$loc_typedefStruct_ph{$loc_typdefOrder_s};
                    $loc_outputText_s .= "    " . $$loc_typedefElem_ph{TYPE} . " ";
                    $loc_outputText_s .= $loc_typdefOrder_s . '_' . $$loc_typedefElem_ph{POSTFIX} . ";\n";
                }
            }
        }
        # print closing information for typedef
        $loc_outputText_s .= '} rba_IoExtFscQcv_' . $loc_typedef_s . '_' . $$loc_typedef_ph{POSTFIX} . ";\n\n";
    }
        
    # generate a compatibility define for typedef
    if (($loc_maxNumSigBimp_s > 0) ||
        ($loc_maxNumSigCss_s > 0))
    {
        my $loc_typedefRecapPhysComp_s = 'rba_IoExtFscQcv_DSetRecapBimpPhys_tst';
        $loc_typedefRecapPhysComp_s = 'rba_IoExtFscQcv_DSetRecapCssPhys_tst' if ($loc_maxNumSigBimp_s == 0);

        $loc_outputText_s .= '#define rba_IoExtFscQcv_DSetRecapPhys_tst ' . $loc_typedefRecapPhysComp_s;
    }

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_TYPEDEF_DSET\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # write the postbuild typedefinition
    #
    #########################################################################
    $loc_outputText_s  = '';
    # typedef for function pointer table
    $loc_outputText_s .= "typedef struct\n";
    $loc_outputText_s .= "{\n";

    my @loc_tempSigFunc_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{SIGNAL}}));
    foreach my $loc_tempSigFunc_s (@loc_tempSigFunc_a)
    {
        my $loc_tempSigFuncVal_s = $$para_workMergedAll_ph{GENINT}{SIGNAL}{$loc_tempSigFunc_s};

        # print the function names
        $loc_outputText_s .= '    Std_ReturnType (* ' . lc ($loc_tempSigFunc_s) . '_pfct)(' . $loc_tempSigFuncVal_s . ");\n";
    }
    $loc_outputText_s .= "} rba_IoExtFscQcv_IntFuncPtr_tst;\n\n\n";

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_TYPEDEF_FUNCPTR\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # create typedef for Postbuild
    #
    #########################################################################
    $loc_outputText_s  = "typedef struct\n";
    $loc_outputText_s .= "{\n";
    $loc_outputText_s .= "    const uint16 nofSignals_cu16;\n";
    $loc_outputText_s .= "    const rba_IoExtFscQcv_IntFuncPtr_tst * const intFuncPtr_cpcast;\n";
    $loc_outputText_s .= "    const rba_IoExtFscQcv_ConstData_tst * const constData_cpcast;\n";
    $loc_outputText_s .= "    const rba_IoExtFscQcv_ForeignData_tst * const foreignData_cpcast;\n";
    $loc_outputText_s .= "    Std_ReturnType (* convertCopy_pfct)(rba_IoExtFscQcv_ConvMode_ten mode_en, const void * const source_pv, void * const dest_pv);\n";
    $loc_outputText_s .= "} rba_IoExtFscQcv_Pb_tst;\n\n";

    $loc_outputText_s .= "typedef enum\n";
    $loc_outputText_s .= "{\n";
    
    # loop over all signals
    foreach my $loc_mergedOpt_ph (@{$para_workOptMerged_pa})
    {
        # there shall not be a 
        # next if ($$loc_mergedOpt_ph{NOFSIG} == 0);

        foreach my $loc_mergedOptPbNameAll_s (@{$$loc_mergedOpt_ph{PBNAME_ALL}})
        {
            $loc_outputText_s .= '    rba_IoExtFscQcv_ConfigSet' . $loc_mergedOptPbNameAll_s . '_en,';
            $loc_outputText_s .= ' ' x (10 - length ($loc_mergedOptPbNameAll_s)) . '/* ' . $$loc_mergedOpt_ph{PBNAME} . " */\n";
        }
    }
    $loc_outputText_s .= "    rba_IoExtFscQcv_ConfigSet_nrPbCfg_en\n";
    $loc_outputText_s .= "} rba_IoExtFscQcv_ConfigType;\n";

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_TYPEDEF_PB\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate defines for non-PB issues
    #
    #########################################################################
    $loc_outputText_s = '';

    $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_CFG_DEV_ERROR_DETECT     ' . $$para_locConfig_ph{GENERAL}{ERRDET} . "\n";
    $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_CFG_DEV_VERSION_API      ' . $$para_locConfig_ph{GENERAL}{VERAPI} . "\n";
    $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_DEF_MAXNOFSIG            ' . $loc_maxNumSig_s . "\n";
    $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_DEF_MAXNOFSIG_NORMAL     ' . $loc_maxNumSigNormal_s . "\n";
    $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_DEF_MAXNOFSIG_BIMP       ' . $loc_maxNumSigBimp_s . "\n";
    $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_DEF_MAXNOFSIG_CSS        ' . $loc_maxNumSigCss_s . "\n";
    # $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_DEF_NOFPB                ' . scalar(@{$para_workOptMerged_pa}) . "\n";
    $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_DIAG_UPDPEROK            ' . $$para_workMergedAll_ph{DIAG}{UPDPEROK}. "\n";
    $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_DIAG_UPDPERFLT           ' . $$para_workMergedAll_ph{DIAG}{UPDPERFLT}. "\n";

    # generate the initial value of the getvar method,
    # this is depending on the number of chips, thus variable
    if ($loc_maxNumSig_s > 0)
    {
        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_INIT_GETVARMETHOD        {';
        for (my $loc_seq_s = 1; $loc_seq_s <= $loc_maxNumSig_s; $loc_seq_s++)
        {
            $loc_outputText_s .= '{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV' . ($loc_seq_s - 1) . '_SPIRDPARA, RBA_IOEXTFSCQCV_CONVMODE_TIME, NULL_PTR, NULL_PTR, 0}, ';
        }
        $loc_outputText_s =~ s/, $//;
        $loc_outputText_s .= "}\n";
    }

    # generate the initial value of the getDSet method,
    # this is depending on the number of chips, thus variable
    if ($loc_maxNumSigNormal_s > 0)
    {
        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_INIT_GETDSETNMETHOD      {';
        for (my $loc_seq_s = 1; $loc_seq_s <= $loc_maxNumSigNormal_s; $loc_seq_s++)
        {
            $loc_outputText_s .= '{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV' . ($loc_seq_s - 1) . '_SPIRDDSETN, NULL_PTR, NULL_PTR }, ';
        }
        $loc_outputText_s =~ s/, $//;
        $loc_outputText_s .= "}\n";
    }

    # generate the initial value of the getDSet Recap method,
    # this is depending on the number of chips, thus variable
    if ($loc_maxNumSigRecap_s > 0)
    {
        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_INIT_GETDSETRMETHOD      {';
        for (my $loc_seq_s = 1; $loc_seq_s <= $loc_maxNumSigRecap_s; $loc_seq_s++)
        {
            $loc_outputText_s .= '{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV' . ($loc_seq_s - 1) . '_SPIRDDSETR, NULL_PTR, NULL_PTR }, ';
        }
        $loc_outputText_s =~ s/, $//;
        $loc_outputText_s .= "}\n";
    }

    # generate the initial value of the setvar method,
    # this is depending on the number of chips, thus variable
    if ($loc_maxNumSig_s > 0)
    {
        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_INIT_SETVARMETHOD        {';
        for (my $loc_seq_s = 1; $loc_seq_s <= $loc_maxNumSig_s; $loc_seq_s++)
        {
            $loc_outputText_s .= '{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV' . ($loc_seq_s - 1) . '_SPIWRPARA, NULL_PTR }, ';
        }
        $loc_outputText_s =~ s/, $//;
        $loc_outputText_s .= "}\n";
    }

    # generate the initial value of the setdset method,
    # this is depending on the number of chips, thus variable
    if ($loc_maxNumSigNormal_s > 0)
    {
        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_INIT_SETDSETNMETHOD      {';
        for (my $loc_seq_s = 1; $loc_seq_s <= $loc_maxNumSigNormal_s; $loc_seq_s++)
        {
            $loc_outputText_s .= '{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV' . ($loc_seq_s - 1) . '_SPIWRDSETN, NULL_PTR }, ';
        }
        $loc_outputText_s =~ s/, $//;
        $loc_outputText_s .= "}\n";
    }

    # generate the initial value of the setdset recap method,
    # this is depending on the number of chips, thus variable
    if ($loc_maxNumSigRecap_s > 0)
    {
        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_INIT_SETDSETRMETHOD      {';
        for (my $loc_seq_s = 1; $loc_seq_s <= $loc_maxNumSigRecap_s; $loc_seq_s++)
        {
            $loc_outputText_s .= '{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV' . ($loc_seq_s - 1) . '_SPIWRDSETR, NULL_PTR }, ';
        }
        $loc_outputText_s =~ s/, $//;
        $loc_outputText_s .= "}\n";
    }
    
    # generate defines for changed postbuild naming
    $loc_outputText_s .= "\n/* generate defines for changed postbuild dataset names */\n";
    # loop over all work_merge
    my @loc_workMerge_a = @{$para_workMerge_pa};
    foreach my $loc_workMerge_ph (@loc_workMerge_a)
    {
        # generate a *_Config if there is only one PbSet, even though this has an extension
        my $loc_pbNameEcuM_s = $$loc_workMerge_ph{PBNAME};
        $loc_pbNameEcuM_s = '' if (scalar (@loc_workMerge_a) == 1);
        
        $loc_outputText_s .= '#define rba_IoExtFscQcv_Config' . $loc_pbNameEcuM_s;
        $loc_outputText_s .= ' ' x (18 - length ($loc_pbNameEcuM_s));
        $loc_outputText_s .= ' rba_IoExtFscQcv_ConfigSet' . $$loc_workMerge_ph{PBNAME} . "\n";
    }

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_DEFINES\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate extern declaration for all
    #
    #########################################################################
    my $loc_outputTextRam_s = '';
    my $loc_outputTextCode_s = '';
    my $loc_outputTextConst_s = '';
    my $loc_outputTextConstPb_s = '';
    
    my @loc_workVar_a = sort(keys(%{$$para_workMergedAll_ph{VAR}}));
    foreach my $loc_workVar_s (@loc_workVar_a)
    {
        my $loc_workVar_ph         = $$para_workMergedAll_ph{VAR}{$loc_workVar_s};
        
        my $loc_outputText_ps = \$loc_outputTextRam_s;
        $loc_outputText_ps = \$loc_outputTextConst_s if ((exists $$loc_workVar_ph{PREFIX}) && 
                                                         ($$loc_workVar_ph{PREFIX} eq 'const'));
                                                         
        # the var of type signal are not merged, must be handled sepatatelly
        next if ($$loc_workVar_ph{ASIZE} eq 'SIGNAL');
        
        # generate the actual code
        my $loc_spaces_s = 24 - length ($$loc_workVar_ph{TYPEDEF}) - length ($$para_workMergedAll_ph{TYPEDEF}{$$loc_workVar_ph{TYPEDEF}}{POSTFIX});
        $loc_spaces_s -= (length ($$loc_workVar_ph{PREFIX}) + 1) if (exists $$loc_workVar_ph{PREFIX});
        
        $$loc_outputText_ps .= 'extern ';
        $$loc_outputText_ps .= $$loc_workVar_ph{PREFIX} . ' ' if (exists $$loc_workVar_ph{PREFIX});
        $$loc_outputText_ps .= 'rba_IoExtFscQcv_' . $$loc_workVar_ph{TYPEDEF} . '_' . $$para_workMergedAll_ph{TYPEDEF}{$$loc_workVar_ph{TYPEDEF}}{POSTFIX};
        $$loc_outputText_ps .= " " x $loc_spaces_s;
        # $$loc_outputText_ps .= " ";
        $$loc_outputText_ps .= ' rba_IoExtFscQcv_' . $loc_workVar_s . '_' . $$loc_workVar_ph{POSTFIX};
        
        $$loc_outputText_ps .= '[' . $loc_maxNumSig_s . "];\n" if ($$loc_workVar_ph{ASIZE} eq 'MAXNOFSIG');
        $$loc_outputText_ps .= '[' . $loc_numLcs_s . "];\n" if ($$loc_workVar_ph{ASIZE} eq 'LCS');
        $$loc_outputText_ps .= '[' . $loc_numCs_s . "];\n" if ($$loc_workVar_ph{ASIZE} eq 'CS');
    }
    
    # loop over all work_merge
    # my @loc_workMerge_a = @{$para_workMerge_pa};
    foreach my $loc_workMerge_ph (@loc_workMerge_a)
    {
        # loop over foreign data
        my @loc_workVar_a = sort(keys(%{$$loc_workMerge_ph{VAR}}));
        foreach my $loc_workVar_s (@loc_workVar_a)
        {
            my $loc_workVar_ph         = $$loc_workMerge_ph{VAR}{$loc_workVar_s};
            my $loc_workTypedef_ph     = $$loc_workMerge_ph{TYPEDEF}{$$loc_workVar_ph{TYPEDEF}};

            # the var of type signal are handled sepatatelly
            next if ($$loc_workVar_ph{ASIZE} ne 'SIGNAL');

            my $loc_outputText_ps = \$loc_outputTextRam_s;
            $loc_outputText_ps = \$loc_outputTextConst_s if ((exists $$loc_workVar_ph{PREFIX}) && 
                                                             ($$loc_workVar_ph{PREFIX} eq 'const'));

            # output the Variable definition
            my $loc_spaces_s = 24 - length ($$loc_workVar_ph{TYPEDEF}) - length ($$para_workMergedAll_ph{TYPEDEF}{$$loc_workVar_ph{TYPEDEF}}{POSTFIX});
            $loc_spaces_s -= (length ($$loc_workVar_ph{PREFIX}) + 1) if (exists $$loc_workVar_ph{PREFIX});
            
            $$loc_outputText_ps .= 'extern ';
            $$loc_outputText_ps .= $$loc_workVar_ph{PREFIX} . ' ' if (exists $$loc_workVar_ph{PREFIX});
            $$loc_outputText_ps .= 'rba_IoExtFscQcv_' . $$loc_workVar_ph{TYPEDEF} . '_' . $$loc_workTypedef_ph{POSTFIX};
            $$loc_outputText_ps .= " " x $loc_spaces_s;
            $$loc_outputText_ps .= ' rba_IoExtFscQcv_' . $loc_workVar_s . '_' . $$loc_workVar_ph{POSTFIX};
            $$loc_outputText_ps .= '[' . $$loc_workMerge_ph{NOFSIG} . "];\n";
        }
        
        # postbuild datasets
        $loc_outputTextConst_s .= 'extern const rba_IoExtFscQcv_ConfigType          rba_IoExtFscQcv_ConfigSet' . $$loc_workMerge_ph{PBNAME} . ";\n";
    }

    # loop over all config sets
    $loc_configSetIdx_s = 0;
    foreach my $loc_mergedOpt_ph (@{$para_workOptMerged_pa})
    {
        # interface function pointer table
        $loc_outputTextConst_s .= 'extern const rba_IoExtFscQcv_IntFuncPtr_tst      rba_IoExtFscQcv_IntFuncPtr';
        $loc_outputTextConst_s .= $$loc_mergedOpt_ph{PBNAME} . '_cast';
        $loc_outputTextConst_s .= '[' . scalar(keys(%{$$para_workMergedAll_ph{GENINT}{FUNC}})) . "];\n";

        # skip if this confset does not contain a QCV
        if ((not exists $$loc_mergedOpt_ph{NOFSIG}) ||
            ($$loc_mergedOpt_ph{NOFSIG} == 0))
        {
            $loc_outputTextCode_s .= '/* no sub-prototypes for config set ' . $$loc_mergedOpt_ph{PBNAME} . ". */\n\n";
        }
        else
        {
            # print the SPIBUF dependent elements
            $loc_outputTextCode_s .= 'extern Std_ReturnType rba_IoExtFscQcv_ConvertCopy' . $$loc_mergedOpt_ph{PBNAME};
            $loc_outputTextCode_s .= "(rba_IoExtFscQcv_ConvMode_ten mode_en, const void * const source_pv, void * const dest_pv);\n";
            $loc_outputTextCode_s .= 'extern Std_ReturnType rba_IoExtFscQcv_InitBuffer' . $$loc_mergedOpt_ph{PBNAME} . "(void);\n";
        }
        $loc_configSetIdx_s++;
    }
    
    $loc_outputTextConst_s .= 'extern const rba_IoExtFscQcv_Pb_tst              rba_IoExtFscQcv_Pb_cast[' . scalar(@{$para_workMerge_pa}) . "];\n";
    $loc_outputTextConstPb_s .= "extern const rba_IoExtFscQcv_Pb_tst *            rba_IoExtFscQcv_Pb_pcst;";
    $loc_outputTextCode_s =~ s/\\n$//;

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_EXTERN_RAM\/>/$loc_outputTextRam_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_EXTERN_CODE\/>/$loc_outputTextCode_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_EXTERN_CONST\/>/$loc_outputTextConst_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_EXTERN_CONSTPB\/>/$loc_outputTextConstPb_s/g;

    #########################################################################
    #
    # include configured header files
    #
    #########################################################################
    $loc_outputText_s = '';
    foreach my $para_workOpt_ph (@{$para_workOpt_pa})
    {
        my @loc_workOptSignal_a = sort(keys(%{$para_workOpt_ph}));
        foreach my $loc_workOptSignal_s (@loc_workOptSignal_a)
        {
            my $loc_workSignal_ph = $$para_workOpt_ph{$loc_workOptSignal_s};

            # skip the meta information
            next if ($loc_workOptSignal_s =~ /^PBNAME/);

            # process the NORMAL callbacks
            if (defined $$loc_workSignal_ph{NORMAL}{CBH})
            {
                $$para_temp_ph{CALLBACK}{$$loc_workSignal_ph{NORMAL}{CBH}} = $$loc_workSignal_ph{NORMAL}{CB};
            }
            # process the RECAP callbacks
            if (defined $$loc_workSignal_ph{RECAP}{CBH})
            {
                $$para_temp_ph{CALLBACK}{$$loc_workSignal_ph{RECAP}{CBH}} = $$loc_workSignal_ph{RECAP}{CB};
            }

            # loop over all paramters
            my @para_workSignalPara_a = sort(keys(%{$$loc_workSignal_ph{PARA}}));
            foreach my $para_workSignalPara_s (@para_workSignalPara_a)
            {
                my $para_workSignalPara_ph = $$loc_workSignal_ph{PARA}{$para_workSignalPara_s};

                if (defined $$para_workSignalPara_ph{CBH})
                {
                    $$para_temp_ph{CALLBACK}{$$para_workSignalPara_ph{CBH}} = $$para_workSignalPara_ph{CB};
                }
            }
        }
    }

    # loop over all header files
    foreach my $loc_callback_s (sort(keys(%{$$para_temp_ph{CALLBACK}})))
    {
        # print the header files to be included...
        $loc_outputText_s .= '#include "' . $loc_callback_s . '"' . "\n";
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_IMPORT_HEADER\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate INITVAR interface
    #
    #########################################################################
    $loc_outputText_s = "#define rba_IoExtFscQcv_InitVar(signal_en, value_s32)      RBA_IOEXTFSCQCV_INITVAR_##signal_en(value_s32)\n\n";

    my @loc_tempSigEnum_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{MACRO}}));
    foreach my $loc_tempSigEnum_s (@loc_tempSigEnum_a)
    {
        next if (not exists $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{INITVAR});

        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_INITVAR_RBA_IOEXTFSCQCV_' . $loc_tempSigEnum_s . '(value_s32) ';
        $loc_outputText_s .= $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{INITVAR}{FUNCNAME} . "\n";
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_INITVAR\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate SETVAR interface
    #
    #########################################################################
    $loc_outputText_s = "#define rba_IoExtFscQcv_SetVar(signal_en, value_s32)      RBA_IOEXTFSCQCV_SETVAR_##signal_en(value_s32)\n\n";

    # my @loc_tempSigEnum_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{MACRO}}));
    foreach my $loc_tempSigEnum_s (@loc_tempSigEnum_a)
    {
        next if (not exists $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{SETVAR});

        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_SETVAR_RBA_IOEXTFSCQCV_' . $loc_tempSigEnum_s . '(value_s32) ';
        $loc_outputText_s .= $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{SETVAR}{FUNCNAME} . "\n";
    }

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_SETVAR\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate GETVAR interface
    #
    #########################################################################
    $loc_outputText_s = "#define rba_IoExtFscQcv_GetVar(signal_en, dest_ps32)      RBA_IOEXTFSCQCV_GETVAR_##signal_en(dest_ps32)\n\n";

    # my @loc_tempSigEnum_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{MACRO}}));
    foreach my $loc_tempSigEnum_s (@loc_tempSigEnum_a)
    {
        next if (not exists $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{GETVAR});

        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_GETVAR_RBA_IOEXTFSCQCV_' . $loc_tempSigEnum_s . '(dest_ps32) ';
        $loc_outputText_s .= $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{GETVAR}{FUNCNAME} . "\n";
    }

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_GETVAR\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate INITDSET interface
    #
    #########################################################################
    $loc_outputText_s = "#define rba_IoExtFscQcv_InitDSet(signal_en, source_pst)      RBA_IOEXTFSCQCV_INITDSET_##signal_en(source_pst)\n\n";

    # my @loc_tempSigEnum_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{MACRO}}));
    foreach my $loc_tempSigEnum_s (@loc_tempSigEnum_a)
    {
        next if (not exists $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{INITDSET});

        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_INITDSET_RBA_IOEXTFSCQCV_' . $loc_tempSigEnum_s . '(source_pst) ';
        $loc_outputText_s .= $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{INITDSET}{FUNCNAME} . "\n";
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_INITDSET\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate SETDSET interface
    #
    #########################################################################
    $loc_outputText_s = "#define rba_IoExtFscQcv_SetDSet(signal_en, source_pst)      RBA_IOEXTFSCQCV_SETDSET_##signal_en(source_pst)\n\n";

    # my @loc_tempSigEnum_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{MACRO}}));
    foreach my $loc_tempSigEnum_s (@loc_tempSigEnum_a)
    {
        next if (not exists $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{SETDSET});

        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_SETDSET_RBA_IOEXTFSCQCV_' . $loc_tempSigEnum_s . '(source_pst) ';
        $loc_outputText_s .= $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{SETDSET}{FUNCNAME} . "\n";
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_SETDSET\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate GETDESET interface
    #
    #########################################################################
    $loc_outputText_s = "#define rba_IoExtFscQcv_GetDSet(signal_en, dest_pst)      RBA_IOEXTFSCQCV_GETDSET_##signal_en(dest_pst)\n\n";

    # my @loc_tempSigEnum_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{MACRO}}));
    foreach my $loc_tempSigEnum_s (@loc_tempSigEnum_a)
    {
        next if (not exists $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{GETDSET});

        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_GETDSET_RBA_IOEXTFSCQCV_' . $loc_tempSigEnum_s . '(dest_pst) ';
        $loc_outputText_s .= $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{GETDSET}{FUNCNAME} . "\n";
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_GETDSET\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate GETDIAG interface
    #
    #########################################################################
    $loc_outputText_s = "#define rba_IoExtFscQcv_GetDiag(signal_en, dest_pu32)    RBA_IOEXTFSCQCV_GETDIAG_##signal_en(dest_pu32)\n\n";

    # my @loc_tempSigEnum_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{MACRO}}));
    foreach my $loc_tempSigEnum_s (@loc_tempSigEnum_a)
    {
        next if (not exists $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{GETDIAG});

        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_GETDIAG_RBA_IOEXTFSCQCV_' . $loc_tempSigEnum_s . '(dest_pu32) ';
        $loc_outputText_s .= $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{GETDIAG}{FUNCNAME} . "\n";
    }

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_GETDIAG\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate GETCONFIG interface
    #
    #########################################################################
    $loc_outputText_s = "#define rba_IoExtFscQcv_GetConfig(signal_en, dest_ps32)  RBA_IOEXTFSCQCV_GETCONFIG_##signal_en(dest_ps32)\n\n";

    # my @loc_tempSigEnum_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{MACRO}}));
    foreach my $loc_tempSigEnum_s (@loc_tempSigEnum_a)
    {
        next if (not exists $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{GETCONFIG});

        $loc_outputText_s .= '#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_' . $loc_tempSigEnum_s . '(dest_ps32) ';
        $loc_outputText_s .= $$para_workMergedAll_ph{GENINT}{MACRO}{$loc_tempSigEnum_s}{GETCONFIG}{FUNCNAME} . "\n";
    }

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_GETCONFIG\/>/$loc_outputText_s/g;

    # create the file and register it
    conf_process::GenerateFile ($$para_path_ph{dumps}. 'rba_IoExtFscQcv_PBcfg.h', $$para_temp_ph{FILECONT});
    push (@{$$para_flist_pa}, $$para_path_ph{dumps}. 'rba_IoExtFscQcv_PBcfg.h');
}

sub GenerateHEmpty
{
    my $para_path_ph            = $_[0];
    my $para_temp_ph            = $_[1];

    # Load the template file into the 'contents' member
    ###################################################
    my $loc_template_s        = 'rba_IoExtFscQcv_PBcfg.ht';
    my $loc_templatePath_s    = $$para_path_ph{scripts} . $loc_template_s;

    open(TEMPLATE, '<' . $loc_templatePath_s)
        or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
    {
        local $/;
        $$para_temp_ph{FILECONT} = <TEMPLATE>;
    }
    close(TEMPLATE);

    # empty all generation tags in header file
    my $loc_outputText_s = '';
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_TYPEDEF_SIGNALENUM\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_TYPEDEF_DSET\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_TYPEDEF_FUNCPTR\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_TYPEDEF_PB\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_DEFINES\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_EXTERN_RAM\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_EXTERN_CODE\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_EXTERN_CONST\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_EXTERN_CONSTPB\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_IMPORT_HEADER\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_INITVAR\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_SETVAR\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_GETVAR\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_INITDSET\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_SETDSET\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_GETDSET\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_GETDIAG\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_MACRO_GETCONFIG\/>/$loc_outputText_s/g;

    conf_process::GenerateFile ($$para_path_ph{dumps}. 'rba_IoExtFscQcv_PBcfg.h', $$para_temp_ph{FILECONT});
    return;
}

####################################################################################################
#
# GenerateC
#
# This routine creates the PbCfg c-file
#
####################################################################################################
sub GenerateC
{
    my $para_work_pa            = $_[0];
    my $para_workMerge_pa       = $_[1];
    my $para_workOpt_pa         = $_[2];
    my $para_workOptMerged_pa   = $_[3];
    my $para_workMergedAll_ph   = $_[4];
    my $para_temp_ph            = $_[5];
    # my $para_report_ph          = $_[6];
    my $para_locConfig_ph       = $_[7];
    my $para_path_ph            = $_[8];
    my $para_flist_pa           = $_[9];

    my $loc_outputText_s = '';
    my $loc_configSetIdx_s = 0;

    # find out how many QCV there are in the different config sets
    my $loc_maxNumSig_s         = 0;
    my $loc_maxNumSigNormal_s   = 0;
    my $loc_maxNumSigBimp_s     = 0;
    my $loc_maxNumSigCss_s      = 0;
    my $loc_maxNumSigRecap_s    = 0;
    my $loc_numLcs_s            = 0;
    # my $loc_numLcs_s              = scalar (@{$para_workOpt_pa});
    my $loc_numCs_s             = 0;
    
    foreach my $para_workOpt_ph (@{$para_workOpt_pa})
    {
        next if (exists $$para_workOpt_ph{noQCV});

        # get the maximum number of signals 
        $loc_maxNumSig_s = (scalar(keys(%{$para_workOpt_ph})) - 2)
            if ((scalar(keys(%{$para_workOpt_ph})) - 2) > $loc_maxNumSig_s);

        # get the number of signals per type
        my $loc_maxNumSigTempNormal_s   = 0;
        my $loc_maxNumSigTempBimp_s     = 0;
        my $loc_maxNumSigTempCss_s      = 0;
        my $loc_maxNumSigTempRecap_s      = 0;
        my @loc_workOptSignal_a = sort(keys(%{$para_workOpt_ph}));
        foreach my $loc_workOptSignal_s (@loc_workOptSignal_a)
        {
            my $loc_workSignal_ph = $$para_workOpt_ph{$loc_workOptSignal_s};
            
            next if ($loc_workOptSignal_s =~ /^PBNAME/);

            # count the different signals
            $loc_maxNumSigTempNormal_s++;
            $loc_maxNumSigTempBimp_s++ if ($$loc_workSignal_ph{ACMODE} eq 'BIMP');
            $loc_maxNumSigTempCss_s++ if ($$loc_workSignal_ph{ACMODE} eq 'CSS');
            $loc_maxNumSigTempRecap_s++ if (($$loc_workSignal_ph{ACMODE} eq 'BIMP') || ($$loc_workSignal_ph{ACMODE} eq 'CSS'));
        }
        # store maximum
        $loc_maxNumSigNormal_s = $loc_maxNumSigTempNormal_s if ($loc_maxNumSigNormal_s < $loc_maxNumSigTempNormal_s);
        $loc_maxNumSigBimp_s   = $loc_maxNumSigTempBimp_s if ($loc_maxNumSigBimp_s < $loc_maxNumSigTempBimp_s);
        $loc_maxNumSigCss_s    = $loc_maxNumSigTempCss_s if ($loc_maxNumSigCss_s < $loc_maxNumSigTempCss_s);
        $loc_maxNumSigRecap_s  = $loc_maxNumSigTempRecap_s if ($loc_maxNumSigRecap_s < $loc_maxNumSigTempRecap_s);
        
        # get the mumber of optimized config sets
        $loc_numLcs_s++;
    }
    
    foreach my $loc_work_ph (@{$para_work_pa})
    {
        next if (exists $$loc_work_ph{noQCV});
        $loc_numCs_s++;
    }

    # Load the template file into the 'contents' member
    ###################################################
    {
        my $loc_template_s        = 'rba_IoExtFscQcv_PBcfg.ct';
        my $loc_templatePath_s    = $$para_path_ph{scripts} . $loc_template_s;

        open(TEMPLATE, '<' . $loc_templatePath_s)
            or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
        {
            local $/;
            $$para_temp_ph{FILECONT} = <TEMPLATE>;
        }
        close(TEMPLATE);
    }

    #########################################################################
    #
    # write the definition for merged variables
    #
    #########################################################################
    my $loc_outputTextRam_s     = '';
    my $loc_outputTextConst_s   = '';
    
    # loop over all spi buffers in hash
    my @loc_workVar_a = sort(keys(%{$$para_workMergedAll_ph{VAR}}));
    foreach my $loc_workVar_s (@loc_workVar_a)
    {
        my $loc_workVar_ph         = $$para_workMergedAll_ph{VAR}{$loc_workVar_s};
        my $loc_workTypedef_ph     = $$para_workMergedAll_ph{TYPEDEF}{$$loc_workVar_ph{TYPEDEF}};

        # the var of type signal are not merged, must be handled sepatatelly
        next if ($$loc_workVar_ph{ASIZE} eq 'SIGNAL');

        my $loc_outputText_ps = \$loc_outputTextRam_s;
        $loc_outputText_ps = \$loc_outputTextConst_s if ((exists $$loc_workVar_ph{PREFIX}) && 
                                                         ($$loc_workVar_ph{PREFIX} eq 'const'));

        # output the Variable definition
        my $loc_spaces_s = 24 - length ($$loc_workVar_ph{TYPEDEF}) - length ($$para_workMergedAll_ph{TYPEDEF}{$$loc_workVar_ph{TYPEDEF}}{POSTFIX});
        $loc_spaces_s -= (length ($$loc_workVar_ph{PREFIX}) + 1) if (exists $$loc_workVar_ph{PREFIX});
        
        $$loc_outputText_ps .= '/* ' . $$loc_workVar_ph{DESC} . " */\n";
        $$loc_outputText_ps .= $$loc_workVar_ph{PREFIX} . ' ' if (exists $$loc_workVar_ph{PREFIX});
        $$loc_outputText_ps .= 'rba_IoExtFscQcv_' . $$loc_workVar_ph{TYPEDEF} . '_' . $$loc_workTypedef_ph{POSTFIX};
        $$loc_outputText_ps .= " " x $loc_spaces_s;
        $$loc_outputText_ps .= ' rba_IoExtFscQcv_' . $loc_workVar_s . '_' . $$loc_workVar_ph{POSTFIX};
        $$loc_outputText_ps .= '[' . $loc_maxNumSig_s . "]" if ($$loc_workVar_ph{ASIZE} eq 'MAXNOFSIG');
        $$loc_outputText_ps .= '[' . $loc_numLcs_s . "]" if ($$loc_workVar_ph{ASIZE} eq 'LCS');
        $$loc_outputText_ps .= '[' . $loc_numCs_s . "]" if ($$loc_workVar_ph{ASIZE} eq 'CS');
        
        # check if this has to be initialized
        if ((exists $$loc_workVar_ph{STRUCT}) ||
            (exists $$loc_workVar_ph{UNION}) )
        {
            # output all RAM variables with init 
            $$loc_outputText_ps .= " = \n{\n";

            # select the right array
            if (($$loc_workVar_ph{ASIZE} eq 'LCS') ||
                ($$loc_workVar_ph{ASIZE} eq 'CS') )
            {
                # loop over the VAR in the optimized CS
                my $loc_workArray_pa = $para_workOptMerged_pa;
                # loop over the VAR in the original CS
                $loc_workArray_pa = $para_workMerge_pa if ($$loc_workVar_ph{ASIZE} eq 'CS');
                
                # now loop over the CS or LCS
                foreach my $loc_workArray_ph (@{$loc_workArray_pa})
                {
                    # skip noQcv
                    next if ($$loc_workArray_ph{NOFSIG} == 0);
                    
                    my $loc_localWorkVar_ph         = $$loc_workArray_ph{VAR}{$loc_workVar_s};
                    my $loc_localWorkTypedef_ph     = $$loc_workArray_ph{TYPEDEF}{$$loc_localWorkVar_ph{TYPEDEF}};
                    
                    # now actually print the init values
                    $$loc_outputText_ps .= "    {\n";

                    if (exists $$loc_workVar_ph{STRUCT})
                    {
                        # loop over single elements in their correct order
                        foreach my $loc_workArrayTypedefOrder_s (@{$$loc_localWorkTypedef_ph{ORDER}})
                        {
                            $$loc_outputText_ps .= ' ' x 8 . $$loc_localWorkVar_ph{STRUCT}{$loc_workArrayTypedefOrder_s}{VALUE} . ', ';
                            $$loc_outputText_ps .= ' ' x (50 - length($$loc_localWorkVar_ph{STRUCT}{$loc_workArrayTypedefOrder_s}{VALUE}));
                            $$loc_outputText_ps .= '// ' . $loc_workArrayTypedefOrder_s . "\n";
                        }
                        $$loc_outputText_ps =~ s/,(\s+\/\/ \w+)\n$/ $1\n/; # remove last , keeping the // comment
                        $$loc_outputText_ps .= "    },\n";
                    }
                    elsif (exists $$loc_workVar_ph{UNION})
                    {
                        # check that there is only one union member
                        conf_process::Exit("ERROR: Internal: A union must only have one member on this level, $loc_workVar_s has " . scalar(keys(%{$$loc_workVar_ph{UNION}})) . ".")
                            if (scalar(keys(%{$$loc_localWorkVar_ph{UNION}})) > 1);

                        my @loc_unionMemberName_a = keys(%{$$loc_localWorkVar_ph{UNION}});
                        $$loc_outputText_ps .= '        .' . $loc_unionMemberName_a[0] . " = {\n";

                        # loop over single elements in their correct order
                        foreach my $loc_workArrayTypedefOrder_s (@{$$loc_localWorkTypedef_ph{ORDER}})
                        {
                            $$loc_outputText_ps .= ' ' x (20);
                            $$loc_outputText_ps .= $$loc_localWorkVar_ph{UNION}{$loc_unionMemberName_a[0]}{$loc_workArrayTypedefOrder_s}{VALUE} . ', ';
                            $$loc_outputText_ps .= ' ' x (38 - length($$loc_localWorkVar_ph{UNION}{$loc_unionMemberName_a[0]}{$loc_workArrayTypedefOrder_s}{VALUE}));
                            $$loc_outputText_ps .= '// ' . $loc_workArrayTypedefOrder_s . "\n";
                        }
                        $$loc_outputText_ps =~ s/,(\s+\/\/ \w+)\n$/ $1\n/; # remove last , keeping the // comment
                        $$loc_outputText_ps .= ' ' x (12 + length ($loc_unionMemberName_a[0])) . "}, \n";
                        $$loc_outputText_ps .= "    },\n";
                    }
                }
                $$loc_outputText_ps =~ s/,\n$/\n/; # remove last ,
                $$loc_outputText_ps .= "};\n";
            }
            else
            {
                # error - not used for initialized values
                conf_process::Exit("ERROR: Internal: The wrong ASIZE value used or signal specific variables initialized for $loc_workVar_s.");
            }
        }
        else
        {
            $$loc_outputText_ps .= ";\n";
        }
    }
    
    # loop over all work_merge
    my @loc_workMerge_a = @{$para_workMerge_pa};
    foreach my $loc_workMerge_ph (@loc_workMerge_a)
    {
        # loop over foreign data
        my @loc_workVar_a = sort(keys(%{$$loc_workMerge_ph{VAR}}));
        foreach my $loc_workVar_s (@loc_workVar_a)
        {
            my $loc_workVar_ph         = $$loc_workMerge_ph{VAR}{$loc_workVar_s};
            my $loc_workTypedef_ph     = $$loc_workMerge_ph{TYPEDEF}{$$loc_workVar_ph{TYPEDEF}};

            # the var of type signal are handled sepatatelly
            next if ($$loc_workVar_ph{ASIZE} ne 'SIGNAL');

            my $loc_outputText_ps = \$loc_outputTextRam_s;
            $loc_outputText_ps = \$loc_outputTextConst_s if ((exists $$loc_workVar_ph{PREFIX}) && 
                                                             ($$loc_workVar_ph{PREFIX} eq 'const'));

            # output the Variable definition
            my $loc_spaces_s = 24 - length ($$loc_workVar_ph{TYPEDEF}) - length ($$para_workMergedAll_ph{TYPEDEF}{$$loc_workVar_ph{TYPEDEF}}{POSTFIX});
            $loc_spaces_s -= (length ($$loc_workVar_ph{PREFIX}) + 1) if (exists $$loc_workVar_ph{PREFIX});
            
            $$loc_outputText_ps .= '/* ' . $$loc_workVar_ph{DESC} . " */\n";
            $$loc_outputText_ps .= $$loc_workVar_ph{PREFIX} . ' ' if (exists $$loc_workVar_ph{PREFIX});
            $$loc_outputText_ps .= 'rba_IoExtFscQcv_' . $$loc_workVar_ph{TYPEDEF} . '_' . $$loc_workTypedef_ph{POSTFIX};
            $$loc_outputText_ps .= " " x $loc_spaces_s;
            $$loc_outputText_ps .= ' rba_IoExtFscQcv_' . $loc_workVar_s . '_' . $$loc_workVar_ph{POSTFIX};
            $$loc_outputText_ps .= '[' . $$loc_workMerge_ph{NOFSIG} . "]";

            # now loop over work hash
            foreach my $loc_workArray_ph (@{$para_work_pa})
            {
                my $loc_codeLevel = 0;
                
                # loop all signals in the work hash
                foreach my $loc_workArraySig_s (sort(keys(%{$loc_workArray_ph})))
                {
                    # find the right CS, else goto next work array element
                    last if (($$loc_workArray_ph{PBNAME} ne $$loc_workVar_ph{PBNAME}) &&
                             ($$loc_workArray_ph{PBNAME_OPT} ne $$loc_workVar_ph{PBNAME})) ;
                    
                    # skip the PBNAME
                    next if ($loc_workArraySig_s =~ /^PBNAME/);

                    my $loc_localWorkVar_ph         = $$loc_workArray_ph{$loc_workArraySig_s}{VAR}{$loc_workVar_s};
                    my $loc_localWorkTypedef_ph     = $$loc_workArray_ph{$loc_workArraySig_s}{TYPEDEF}{$$loc_localWorkVar_ph{TYPEDEF}};
                                    
                    # now actually print the init values
                    $$loc_outputText_ps .= " = \n{\n" if ($loc_codeLevel == 0);
                    $loc_codeLevel++;
                    $$loc_outputText_ps .= "    {\n";

                    if (exists $$loc_workVar_ph{STRUCT})
                    {
                        # loop over single elements in their correct order
                        foreach my $loc_workArrayTypedefOrder_s (@{$$loc_localWorkTypedef_ph{ORDER}})
                        {
                            $$loc_outputText_ps .= ' ' x 8 . $$loc_localWorkVar_ph{STRUCT}{$loc_workArrayTypedefOrder_s}{VALUE} . ', ';
                            $$loc_outputText_ps .= ' ' x (50 - length($$loc_localWorkVar_ph{STRUCT}{$loc_workArrayTypedefOrder_s}{VALUE}));
                            $$loc_outputText_ps .= '// ' . $loc_workArrayTypedefOrder_s . "\n";
                        }
                        $$loc_outputText_ps =~ s/,(\s+\/\/ \w+)\n$/ $1\n/; # remove last , keeping the // comment
                    }
                    elsif (exists $$loc_workVar_ph{UNION})
                    {
                        # error - if a union is supposed to be initialized
                        conf_process::Exit("ERROR: Internal: A UNION can not be initialized for ASIZE = SIGNAL.");
                    }
                    else
                    {
                        $$loc_outputText_ps .= ";\n";
                        last;
                    }

                    $$loc_outputText_ps .= "    },\n";
                }
            }
            $$loc_outputText_ps =~ s/,$//;
            $$loc_outputText_ps .= "};\n\n" ;
        }
    }
    
    # write the postbuild typedefinition
    #########################################################################
    # variable name and type
    $loc_outputTextConst_s .= "/* root for postbuild dataset */\n";
    $loc_outputTextConst_s .= 'const rba_IoExtFscQcv_Pb_tst rba_IoExtFscQcv_Pb_cast';
    $loc_outputTextConst_s .= '[' . scalar(@loc_workMerge_a) . "] = \n{\n";

    # loop over all config sets
    $loc_configSetIdx_s = 0;
    foreach my $loc_workMerge_ph (@loc_workMerge_a)
    {
        # get the index of the postbuild data set
        my $loc_localConfigSetIdx_s = 0;
        foreach my $para_workOpt_ph (@{$para_workOpt_pa})
        {
            last if ($$para_workOpt_ph{PBNAME} eq $$loc_workMerge_ph{PBNAME_OPT});
            $loc_localConfigSetIdx_s++;
        }
        
        my $loc_nofDevices_s = 0;
        $loc_nofDevices_s = scalar(keys(%{$$loc_workMerge_ph{STARTREG}{DEVCH}}))
            if (exists $$loc_workMerge_ph{STARTREG});

        $loc_outputTextConst_s .= "    /* PBSet $$loc_workMerge_ph{PBNAME} optimized into $$loc_workMerge_ph{PBNAME_OPT} */\n";
        $loc_outputTextConst_s .= "    {\n";
        $loc_outputTextConst_s .= '        ' . $$loc_workMerge_ph{NOFSIG} . ",\n"; # signals

        # create actula links only if signal is present
        if ($$loc_workMerge_ph{NOFSIG} > 0)
        {
            $loc_outputTextConst_s .= '        rba_IoExtFscQcv_IntFuncPtr' . $$loc_workMerge_ph{PBNAME_OPT} . "_cast,\n";
            $loc_outputTextConst_s .= '        &rba_IoExtFscQcv_ConstData_cast[' . $loc_localConfigSetIdx_s . "],\n";
            $loc_outputTextConst_s .= '        rba_IoExtFscQcv_ForeignData' . $$loc_workMerge_ph{PBNAME} . "_cast,\n";
            $loc_outputTextConst_s .= '        &rba_IoExtFscQcv_ConvertCopy' . $$loc_workMerge_ph{PBNAME_OPT} . ",\n";
        }
        else
        {
            $loc_outputTextConst_s .= '        rba_IoExtFscQcv_IntFuncPtr' . $$loc_workMerge_ph{PBNAME_OPT} . "_cast,\n";
            $loc_outputTextConst_s .= "        NULL_PTR,\n";
            $loc_outputTextConst_s .= "        NULL_PTR,\n";
            $loc_outputTextConst_s .= "        NULL_PTR,\n";
        }
        $loc_outputTextConst_s =~ s/,\n$/\n/; # remove last ,
        $loc_outputTextConst_s .= "    },\n";
        $loc_configSetIdx_s++;
    }
    $loc_outputTextConst_s =~ s/,\n$/\n/; # remove last ,
    $loc_outputTextConst_s .= "};\n";

    # loop over all config sets
    foreach my $loc_workMerge_ph (@loc_workMerge_a)
    {
        $loc_outputTextConst_s .= 'const rba_IoExtFscQcv_ConfigType rba_IoExtFscQcv_ConfigSet' . $$loc_workMerge_ph{PBNAME} . ' = ';
        $loc_outputTextConst_s .= 'rba_IoExtFscQcv_ConfigSet' . $$loc_workMerge_ph{PBNAME} . "_en;\n";
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_VAR_CLEARED\/>/$loc_outputTextRam_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_CONST\/>/$loc_outputTextConst_s/g;
    
    #########################################################################
    #
    # generate the functions FSCQCV_SET_STARTREG
    # generate the functions FSCQCV_SET_STARTREG_CB
    #
    #########################################################################
    #########################################################################
    # 0ne QCV:
    # - simply call the srv method and the end the private callback is called
    #   to evaluate the errors and call a callback
    # two QCV on same channel
    # - modify the register access mask for both
    # - determine the register value für both
    # - call the srv method with private callback for error detection
    # two qcv on different channels (incl. different devices)
    # - both methods can be called parallely or serially
    # - parallel: both have the private callback which is calling the user
    #   callback after error eval and when the last transmission is over,
    #   would mean to store the state
    # - serial: the transmission for the qcv0 ist started with private
    #   callback, in cb the next one is started, and the next and..., at
    #   the end the callback is called
    # - serial version is taken
    #########################################################################
    my $loc_outputTextFunc_s    = '';
    my $loc_outputTextCb_s      = '';

    my $loc_mergedSignalsIdx_ph = 0;
    foreach my $loc_mergedOpt_ph (@{$para_workOptMerged_pa})
    {
        # skip if this confset does not contain a QCV
        if (not exists $$loc_mergedOpt_ph{STARTREG})
        {
            $loc_outputTextFunc_s .= '/* no startreg function for config set ' . $$loc_mergedOpt_ph{PBNAME} . ". */\n\n";
            $loc_outputTextCb_s   .= '/* no startreg callback for config set ' . $$loc_mergedOpt_ph{PBNAME} . ". */\n\n";
            $loc_mergedSignalsIdx_ph++;
            next;
        }

        # initial code for function
        $loc_outputTextFunc_s .= 'static Std_ReturnType rba_IoExtFscQcv_SetStartRegFunc' . $$loc_mergedOpt_ph{PBNAME} . "(sint32 value_s32);\n";
        $loc_outputTextFunc_s .= 'static Std_ReturnType rba_IoExtFscQcv_SetStartRegFunc' . $$loc_mergedOpt_ph{PBNAME} . "(sint32 value_s32)\n";
        $loc_outputTextFunc_s .= "{\n";

        # initial code for the callback function
        $loc_outputTextCb_s .= 'static void rba_IoExtFscQcv_SetStartRegCallBack' . $$loc_mergedOpt_ph{PBNAME} . "(void);\n";
        $loc_outputTextCb_s .= 'static void rba_IoExtFscQcv_SetStartRegCallBack' . $$loc_mergedOpt_ph{PBNAME} . "(void)\n";
        $loc_outputTextCb_s .= "{\n";
        $loc_outputTextCb_s .= "    uint32 xError_u32;\n";
        $loc_outputTextCb_s .= "    uint16 xValue_u16 = 0;\n\n" if (scalar(keys(%{$$para_work_pa[$loc_mergedSignalsIdx_ph]})) > 3); # there is PBNAME and PBNAME_OPT that shall not be counted
        $loc_outputTextCb_s .= "    switch (rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16)\n";
        $loc_outputTextCb_s .= "    {\n";

        my $loc_startregIdx_s = 0;
        # now go through the hash
        foreach my $loc_startregDev_s (sort(keys(%{$$loc_mergedOpt_ph{STARTREG}{DEVCH}})))
        {
            # this is the device level
            foreach my $loc_startregDevCh_s (sort(keys(%{$$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}})))
            {
                # check if the function code is already generated
                if (!$loc_startregIdx_s)
                {
                    # generate the function for the first one
                    # first get the register value and mask
                    $loc_outputTextFunc_s .= "    uint16 xValue_u16 = 0;\n";
                    $loc_outputTextFunc_s .= "    Std_ReturnType returnVal_u8 = E_NOT_OK;\n\n";

                    $loc_outputTextFunc_s .= "    if (((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) > 0uL) &&\n";
                    $loc_outputTextFunc_s .= "        (rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16 == 0))\n";
                    $loc_outputTextFunc_s .= "    {\n";
                    $loc_outputTextFunc_s .= "        /* determine the register value */\n";

                    # store the value_s32
                    $loc_outputTextFunc_s .= "        /* store the value_s32 */\n";
                    $loc_outputTextFunc_s .= "        rba_IoExtFscQcv_SetStartMethodStatus_st.value_s32 = value_s32;\n\n";

                    if ((exists $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0}) &&
                        ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0} > 0)    )
                    {
                        # generate the code for sequencer0
                        $loc_outputTextFunc_s .= "        if (((uint32) value_s32 & ";
                        $loc_outputTextFunc_s .= sprintf("0x%08X", ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{VALUE_MASK_0})) ."u) != 0u)\n";
                        $loc_outputTextFunc_s .= "        {\n";
                        $loc_outputTextFunc_s .= "            xValue_u16 |= " . sprintf("0x%04X", $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0}) . "u;\n";
                        $loc_outputTextFunc_s .= "        }\n\n";
                    }
                    if ((exists $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1}) &&
                        ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1} > 0)    )
                    {
                        # generate the code for sequencer1
                        $loc_outputTextFunc_s .= "        if (((uint32) value_s32 & ";
                        $loc_outputTextFunc_s .= sprintf("0x%08X", ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{VALUE_MASK_1})) ."u) != 0u)\n";
                        $loc_outputTextFunc_s .= "        {\n";
                        $loc_outputTextFunc_s .= "            xValue_u16 |= " . sprintf("0x%04X", $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1}) . "u;\n";
                        $loc_outputTextFunc_s .= "        }\n\n";
                    }

                    # generate the srv function call
                    $loc_outputTextFunc_s .= "        /* return the result of the SRV service */\n";
                    $loc_outputTextFunc_s .= "        returnVal_u8 = rba_IoExtFscSrv_WRStartReg($loc_startregDev_s, $loc_startregDevCh_s, xValue_u16, ";
                    $loc_outputTextFunc_s .= sprintf("0x%04X", ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0} |
                                                            $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1})) .
                                                            "u, &rba_IoExtFscQcv_SetStartRegCallBack"  . $$loc_mergedOpt_ph{PBNAME} . ");\n";
                    $loc_outputTextFunc_s .= "    }\n\n";

                    $loc_outputTextFunc_s .= "    if (returnVal_u8 == E_NOT_OK)\n";
                    $loc_outputTextFunc_s .= "    {\n";
                    $loc_outputTextFunc_s .= "        rba_IoExtFscQcv_SetCommonError($loc_startregDev_s, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);\n";
                    $loc_outputTextFunc_s .= "    }\n\n";

                    $loc_outputTextFunc_s .= "    return returnVal_u8;\n";
                    $loc_outputTextFunc_s .= "}\n\n";

                    # generate the callback check code for QCV0
                    $loc_outputTextCb_s .= '        case ' . $loc_startregIdx_s . "u:\n";
                    $loc_outputTextCb_s .= "            /* check errors of previous communication */\n";
                    $loc_outputTextCb_s .= "            if ((rba_IoExtFscSrv_WRStartRegError($loc_startregDev_s, $loc_startregDevCh_s, &xError_u32) != E_OK) || \n";
                    $loc_outputTextCb_s .= "                (xError_u32 != 0u))\n";
                    $loc_outputTextCb_s .= "            {\n";
                    $loc_outputTextCb_s .= "                rba_IoExtFscQcv_SetCommonError($loc_startregDev_s, RBA_IOEXTFSCQCV_POS_CE_SPITX);\n";
                    $loc_outputTextCb_s .= "            }\n";
                }
                else
                {

                    $loc_outputTextCb_s .= "            else\n";
                    $loc_outputTextCb_s .= "            {\n";
                    $loc_outputTextCb_s .= "                rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16++;\n";
                    $loc_outputTextCb_s .= "            }\n";
                    
                    $loc_outputTextCb_s .= "\n            /* place next order */\n";
                    if ((exists $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0}) &&
                        ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0} > 0)    )
                    {
                        # generate the code for sequencer0
                        $loc_outputTextCb_s .= "            if (((uint32) rba_IoExtFscQcv_SetStartMethodStatus_st.value_s32 & ";
                        $loc_outputTextCb_s .= sprintf("0x%08X", ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{VALUE_MASK_0})) ."u) != 0u)\n";
                        $loc_outputTextCb_s .= "            {\n";
                        $loc_outputTextCb_s .= "                xValue_u16 |= " . sprintf("0x%04X", $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0}) . "u;\n";
                        $loc_outputTextCb_s .= "            }\n\n";
                    }
                    if ((exists $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1}) &&
                        ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1} > 0)    )
                    {
                        # generate the code for sequencer1
                        $loc_outputTextCb_s .= "            if (((uint32) rba_IoExtFscQcv_SetStartMethodStatus_st.value_s32 & ";
                        $loc_outputTextCb_s .= sprintf("0x%08X", ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{VALUE_MASK_1})) ."u) != 0u)\n";
                        $loc_outputTextCb_s .= "            {\n";
                        $loc_outputTextCb_s .= "                xValue_u16 |= " . sprintf("0x%04X", $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1}) . "u;\n";
                        $loc_outputTextCb_s .= "            }\n\n";
                    }
                    # generate the srv function call
                    $loc_outputTextCb_s .= "            /* return the result of the SRV service */\n";
                    $loc_outputTextCb_s .= "            if (rba_IoExtFscSrv_WRStartReg($loc_startregDev_s, $loc_startregDevCh_s, xValue_u16, ";
                    $loc_outputTextCb_s .= sprintf("0x%04X", ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0} |
                                                          $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1})) .
                                                          "u, &rba_IoExtFscQcv_SetStartRegCallBack"  . $$loc_mergedOpt_ph{PBNAME} . ") != E_OK)\n";

                    # prepare the entry for the next one
                    $loc_outputTextCb_s .= "            {\n";
                    $loc_outputTextCb_s .= "                /* store the error and reset the state machine */\n";
                    $loc_outputTextCb_s .= "                rba_IoExtFscQcv_SetCommonError($loc_startregDev_s, RBA_IOEXTFSCQCV_POS_CE_STARTREG);\n";
                    
                    # even in error case - call the callback
                    if (defined $$loc_mergedOpt_ph{PARA}{ACT}{CALLBACK})
                    {
                        $loc_outputTextCb_s .= '                ' . $$loc_mergedOpt_ph{PARA}{ACT}{CALLBACK} . "();\n";
                    }
                    $loc_outputTextCb_s .= "                rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16 = 0;\n";
                    $loc_outputTextCb_s .= "            }\n";
                    $loc_outputTextCb_s .= "            break;\n";

                    # generate the callback check code for QCV0
                    $loc_outputTextCb_s .= '        case ' . $loc_startregIdx_s . "u:\n";
                    $loc_outputTextCb_s .= "            /* check errors of previous communication */\n";
                    $loc_outputTextCb_s .= "            if ((rba_IoExtFscSrv_WRStartRegError($loc_startregDev_s, $loc_startregDevCh_s, &xError_u32) != E_OK) || \n";
                    $loc_outputTextCb_s .= "                (xError_u32 != 0u))\n";
                    $loc_outputTextCb_s .= "            {\n";
                    $loc_outputTextCb_s .= "                rba_IoExtFscQcv_SetCommonError($loc_startregDev_s, RBA_IOEXTFSCQCV_POS_CE_SPITX);\n";
                    $loc_outputTextCb_s .= "            }\n";
                }
                
                # set flag that function code is generated
                $loc_startregIdx_s++;
            }
        }

        # this is the last one, thus call the callback
        if (exists $$loc_mergedOpt_ph{PARA}{ACT}{CALLBACK})
        {
            $loc_outputTextCb_s .= '            ' . $$loc_mergedOpt_ph{PARA}{ACT}{CALLBACK} . "();\n";
        }
        $loc_outputTextCb_s .= "            rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16 = 0;\n";
        $loc_outputTextCb_s .= "            break;\n";

        # exit code for the callback function
        $loc_outputTextCb_s .= "        default:\n";
        $loc_outputTextCb_s .= "            /* store the error and reset the state machine */\n";
        $loc_outputTextCb_s .= "            rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_STARTREG);\n";

        # even in error case - call the callback
        if (exists $$loc_mergedOpt_ph{PARA}{ACT}{CALLBACK})
        {
            $loc_outputTextCb_s .= '            ' . $$loc_mergedOpt_ph{PARA}{ACT}{CALLBACK} . "();\n";
        }
        $loc_outputTextCb_s .= "            rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16 = 0;\n";
        $loc_outputTextCb_s .= "            break;\n";
        $loc_outputTextCb_s .= "    }\n";
        $loc_outputTextCb_s .= "}\n\n";

        $loc_mergedSignalsIdx_ph++;
    }

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SET_STARTREG\/>/$loc_outputTextFunc_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SET_STARTREG_CB\/>/$loc_outputTextCb_s/g;

    #########################################################################
    #
    # generate the functions FSCQCV_GET_STARTREG
    #
    #########################################################################
    $loc_outputText_s = '';
    $loc_mergedSignalsIdx_ph = 0;
    foreach my $loc_mergedOpt_ph (@{$para_workOptMerged_pa})
    {
        # skip if this confset does not contain a QCV
        if (not exists $$loc_mergedOpt_ph{STARTREG})
        {
            $loc_outputText_s .= '/* no startreg function for config set ' . $$loc_mergedOpt_ph{PBNAME} . ". */\n\n";
            $loc_mergedSignalsIdx_ph++;
            next;
        }

        $loc_outputText_s .= 'static Std_ReturnType rba_IoExtFscQcv_GetStartRegFunc' . $$loc_mergedOpt_ph{PBNAME} . "(sint32 * dest_ps32);\n";
        $loc_outputText_s .= 'static Std_ReturnType rba_IoExtFscQcv_GetStartRegFunc' . $$loc_mergedOpt_ph{PBNAME} . "(sint32 * dest_ps32)\n";
        $loc_outputText_s .= "{\n";
        $loc_outputText_s .= "    /* create local variable */\n";
        $loc_outputText_s .= "    uint32 destMask_u32 = 0;\n";
        $loc_outputText_s .= "    uint16 startReg_u16;\n\n";

        foreach my $loc_startregDev_s (sort(keys(%{$$loc_mergedOpt_ph{STARTREG}{DEVCH}})))
        {
            # this is the device level
            foreach my $loc_startregDevCh_s (sort(keys(%{$$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}})))
            {
                # this is the channel level
                if ((exists $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0}) &&
                    ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0} > 0)    )
                {
                    # generate the code for sequencer0
                    $loc_outputText_s .= "    /* check sequencer 0 of DEV" . $loc_startregDev_s . "CH" . $loc_startregDevCh_s . "*/\n";
                    $loc_outputText_s .= "    if ((rba_IoExtFscSrv_RDStartReg($loc_startregDev_s, $loc_startregDevCh_s, &startReg_u16) == E_OK) && \n";
                    $loc_outputText_s .= "        ((startReg_u16 & " . sprintf("0x%04X", $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_0}) . "u) > 0u))\n";
                    $loc_outputText_s .= "    {\n";
                    $loc_outputText_s .= "        destMask_u32 |= " . sprintf("0x%08X", $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{VALUE_MASK_0}) . "uL;\n";
                    $loc_outputText_s .= "    }\n\n";
                }
                if ((exists $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1}) &&
                    ($$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1} > 0)    )
                {
                    # generate the code for sequencer1
                    $loc_outputText_s .= "    /* check sequencer 1 of DEV" . $loc_startregDev_s . "CH" . $loc_startregDevCh_s . "*/\n";
                    $loc_outputText_s .= "    if ((rba_IoExtFscSrv_RDStartReg($loc_startregDev_s, $loc_startregDevCh_s, &startReg_u16) == E_OK) && \n";
                    $loc_outputText_s .= "        ((startReg_u16 & " . sprintf("0x%04X", $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{STARTREG_MASK_1}) . "u) > 0))\n";
                    $loc_outputText_s .= "    {\n";
                    $loc_outputText_s .= "        destMask_u32 |= " . sprintf("0x%08X", $$loc_mergedOpt_ph{STARTREG}{DEVCH}{$loc_startregDev_s}{$loc_startregDevCh_s}{VALUE_MASK_1}) . "uL;\n";
                    $loc_outputText_s .= "    }\n\n";
                }
            }
        }

        $loc_outputText_s .= "    *dest_ps32 = (sint32) destMask_u32;\n";
        # this is the last one, thus call the callback
        if (exists $$loc_mergedOpt_ph{PARA}{ACT}{CALLBACK})
        {
            $loc_outputText_s .= '    ' . $$loc_mergedOpt_ph{PARA}{ACT}{CALLBACK} . "();\n";
        }

        $loc_outputText_s .= "    return E_OK;\n";
        $loc_outputText_s .= "}\n\n";
        $loc_mergedSignalsIdx_ph++;
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GET_STARTREG\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate convertCopy function
    #
    #########################################################################
    $loc_configSetIdx_s = 0;
    $loc_outputText_s   = '';
    foreach my $loc_mergedOpt_ph (@{$para_workOptMerged_pa})
    {
        if ($$loc_mergedOpt_ph{NOFSIG} == 0)
        {
            $loc_configSetIdx_s++;
            $loc_outputText_s .= "\n/* rba_IoExtFscQcv_ConvertCopy" . $$loc_mergedOpt_ph{PBNAME} . " function not needed */\n\n";
            next;
        }
        
        # now generate the actual function rba_IoExtFscQcv_ConvertCopy
        $loc_outputText_s .= 'Std_ReturnType rba_IoExtFscQcv_ConvertCopy' . $$loc_mergedOpt_ph{PBNAME};
        $loc_outputText_s .= "(rba_IoExtFscQcv_ConvMode_ten mode_en, const void * const source_pv, void * const dest_pv)\n";
        $loc_outputText_s .= "{\n";
        $loc_outputText_s .= "    switch (mode_en)\n";
        $loc_outputText_s .= "    {\n";

        # loop over all typedefs
        ###################################################
        my $loc_typedef_idx_s = 0;
        my @loc_typedefSrc_a = sort(keys(%{$$loc_mergedOpt_ph{TYPEDEF}}));
        foreach my $loc_typeDefSrcName_s (@loc_typedefSrc_a)
        {
            my $loc_typedefSrc_ph = $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefSrcName_s};
            
            # only generate conversion function for marked elements
            next if (not exists $$loc_typedefSrc_ph{CONVERT});
            
            # loop over the array elements in CONVERT
            my @loc_typedefDest_a = @{$$loc_typedefSrc_ph{CONVERT}};
            foreach my $loc_typeDefDestName_s (@loc_typedefDest_a)
            {
                # print switch case
                $loc_outputText_s .= '        case RBA_IOEXTFSCQCV_CONVMODE_' . uc($loc_typeDefSrcName_s) . '_' . uc($loc_typeDefDestName_s) . ":\n";
 
                # distinguish between struct an union and 
                # ...get the source pointer
                my $loc_typedefSrcStructUnion_ph;
                $loc_typedefSrcStructUnion_ph = $$loc_typedefSrc_ph{STRUCT} if (exists $$loc_typedefSrc_ph{STRUCT});
                if (exists $$loc_typedefSrc_ph{UNION})
                {
                    # check that there is only one union member
                    conf_process::Exit("ERROR: Internal: A union must only have one member on this level, $loc_typeDefSrcName_s has " . scalar(keys(%{$$loc_typedefSrc_ph{UNION}})) . ".")
                        if (scalar(keys(%{$$loc_typedefSrc_ph{UNION}})) > 1);

                    my @loc_unionMemberName_a = keys(%{$$loc_typedefSrc_ph{UNION}});
                    $loc_typedefSrcStructUnion_ph = $$loc_typedefSrc_ph{UNION}{$loc_unionMemberName_a[0]};
                }

                # ... get the destination pointer
                my $loc_typedefDestStructUnion_ph;
                $loc_typedefDestStructUnion_ph = $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{STRUCT} 
                    if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{STRUCT});
                if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION})
                {
                    # check that there is only one union member
                    conf_process::Exit("ERROR: Internal: A union must only have one member on this level, $loc_typeDefSrcName_s has " . scalar(keys(%{$$loc_typedefSrc_ph{UNION}})) . ".")
                        if (scalar(keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}})) > 1);

                    my @loc_unionMemberName_a = keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}});
                    $loc_typedefDestStructUnion_ph = $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}{$loc_unionMemberName_a[0]};
                }
 
                # define code casts for src and dest
                my $loc_codeDestCast_s  = '(rba_IoExtFscQcv_' . $loc_typeDefDestName_s;
                $loc_codeDestCast_s    .= '_' .  $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{POSTFIX} . ' * const)';
                my $loc_codeSrvCast_s   = '(const rba_IoExtFscQcv_' . $loc_typeDefSrcName_s . '_' . $$loc_typedefSrc_ph{POSTFIX} . ' * const)';;

                
                # loop over single source members
                foreach my $loc_typedefSrcStructUnionElem_s (sort(keys(%{$loc_typedefSrcStructUnion_ph})))
                {
                    my $loc_typedefSrcStructUnionElem_ph    = $$loc_typedefSrcStructUnion_ph{$loc_typedefSrcStructUnionElem_s};

                    # skip the low byte ones that do not have a convert
                    next if (not exists $$loc_typedefSrcStructUnionElem_ph{CONVERT});

                    my $loc_typedefDestStructUnionElem_s        = $$loc_typedefSrcStructUnionElem_ph{CONVERT}[0];
                    my $loc_typedefDestStructUnionElem_ph       = $$loc_typedefDestStructUnion_ph{$loc_typedefDestStructUnionElem_s};
                    my $loc_typedefDestStructUnionElemPostfix_s = $$loc_typedefDestStructUnionElem_ph{POSTFIX};
                    
                    # generate the first part of the copy command
                    $loc_outputText_s .= '            /* convert element ' . $loc_typedefDestStructUnionElem_s . " */\n";
                    $loc_outputText_s .= "            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */\n";
                    $loc_outputText_s .= ' ' x 12 . '(' . $loc_codeDestCast_s . ' dest_pv) -> ';
                    
                    # handle the situation, that both are xx_xx or both are not
                    if (($loc_typedefDestStructUnionElem_s =~ /([a-zA-Z]+)_([a-zA-Z]+)/) &&
                        ($loc_typedefSrcStructUnionElem_s !~ /([a-zA-Z]+)_([a-zA-Z]+)/) )
                    {
                        my $loc_typedefSrcStructUnionElemH_s = $1;
                        my $loc_typedefSrcStructUnionElemL_s = $2;
                        
                        # generate the first part of the copy command 
                        $loc_outputText_s .= (keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}}))[0] . '.' if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION});
                        $loc_outputText_s .= $loc_typedefDestStructUnionElem_s . '_' . $loc_typedefDestStructUnionElemPostfix_s . " = \n                ";
                        $loc_outputText_s .= '/* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary, the shifting is fine unit16 = ((uint8 << 8) | uint8) */' . "\n";
              
                        # generate the high part
                        $loc_outputText_s .= '                ((uint16)(' . $$loc_typedefSrcStructUnionElem_ph{METHOD} . '((' . $loc_codeSrvCast_s . ' source_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_typedefSrc_ph{UNION}}))[0] . '.' if (exists $$loc_typedefSrc_ph{UNION});
                        $loc_outputText_s .= $loc_typedefSrcStructUnionElemH_s . '_' . $$loc_typedefSrcStructUnionElem_ph{POSTFIX};
                        $loc_outputText_s .= ' + ' . $$loc_typedefDestStructUnionElem_ph{CORRECTION}
                            if ((exists $$loc_typedefDestStructUnionElem_ph{CORRECTION}) && ($loc_typeDefSrcName_s =~ /Hex$/));
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1]);
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2]);
                        $loc_outputText_s .= ") << 8u) |\n";
                        
                        # generate the low part
                        $loc_typedefDestStructUnionElem_s = $$loc_typedefSrcStructUnionElem_ph{CONVERT}[1];
                        $loc_outputText_s .= "                /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */\n";
                        $loc_outputText_s .= '                (' . $$loc_typedefSrcStructUnionElem_ph{METHOD} . '((' . $loc_codeSrvCast_s . ' source_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_typedefSrc_ph{UNION}}))[0] . '.' if (exists $$loc_typedefSrc_ph{UNION});
                        $loc_outputText_s .= $loc_typedefSrcStructUnionElemL_s . '_' . $$loc_typedefSrcStructUnionElem_ph{POSTFIX};
                        $loc_outputText_s .= ' + ' . $$loc_typedefDestStructUnionElem_ph{CORRECTION}
                            if ((exists $$loc_typedefDestStructUnionElem_ph{CORRECTION}) && ($loc_typeDefSrcName_s =~ /Hex$/));
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1]);
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2]);
                        $loc_outputText_s .= ")));\n";
                    }
                    # handle the xxx_xxx format in source
                    # the one source value containing high and low byte has to be spread over two destionation variables
                    elsif (($loc_typedefDestStructUnionElem_s !~ /([a-zA-Z]+)_([a-zA-Z]+)/) &&
                           ($loc_typedefSrcStructUnionElem_s =~ /([a-zA-Z]+)_([a-zA-Z]+)/)  )
                    {
                        # generate the first copy command 
                        $loc_outputText_s .= (keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}}))[0] . '.' if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION});
                        $loc_outputText_s .= $loc_typedefDestStructUnionElem_s . '_' . $loc_typedefDestStructUnionElemPostfix_s . " = \n               (";
                        $loc_outputText_s .= $$loc_typedefSrcStructUnionElem_ph{METHOD} . '((uint8)((' . $loc_codeSrvCast_s . ' source_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_typedefSrc_ph{UNION}}))[0] . '.' if (exists $$loc_typedefSrc_ph{UNION});
                        $loc_outputText_s .= $loc_typedefSrcStructUnionElem_s . '_' . $$loc_typedefSrcStructUnionElem_ph{POSTFIX} . ' >> 8u)';
                        $loc_outputText_s .= ' + ' . $$loc_typedefDestStructUnionElem_ph{CORRECTION}
                            if ((exists $$loc_typedefDestStructUnionElem_ph{CORRECTION}) && ($loc_typeDefSrcName_s =~ /Hex$/));
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1]);
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2]);
                        $loc_outputText_s .= "));\n";
                        
                        # generate the second copy command 
                        $loc_typedefDestStructUnionElem_s = $$loc_typedefSrcStructUnionElem_ph{CONVERT}[1];
                        $loc_outputText_s .= '            /* convert to element ' . $loc_typedefDestStructUnionElem_s . " */\n";
                        $loc_outputText_s .= "            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */\n";
                        $loc_outputText_s .= ' ' x 12 . '(' . $loc_codeDestCast_s . ' dest_pv) -> ';
                        $loc_outputText_s .= $loc_typedefDestStructUnionElem_s . '_' . $loc_typedefDestStructUnionElemPostfix_s . " = \n               (";
                        $loc_outputText_s .= $$loc_typedefSrcStructUnionElem_ph{METHOD} . '((uint8)((' . $loc_codeSrvCast_s . ' source_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_typedefSrc_ph{UNION}}))[0] . '.' if (exists $$loc_typedefSrc_ph{UNION});
                        $loc_outputText_s .= $loc_typedefSrcStructUnionElem_s . '_' . $$loc_typedefSrcStructUnionElem_ph{POSTFIX} . ' & 0x00FFu)';
                        $loc_outputText_s .= ' + ' . $$loc_typedefDestStructUnionElem_ph{CORRECTION}
                            if ((exists $$loc_typedefDestStructUnionElem_ph{CORRECTION}) && ($loc_typeDefSrcName_s =~ /Hex$/));
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1]);
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2]);
                        $loc_outputText_s .= "));\n";
                     }
                    # simple one to one copy
                    # for the case that both are xxx_xxx or both are not...
                    else
                    {
                        # generate the copy command 
                        $loc_outputText_s .= (keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}}))[0] . '.' if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION});
                        $loc_outputText_s .= $loc_typedefDestStructUnionElem_s . '_' . $loc_typedefDestStructUnionElemPostfix_s . " = \n               (";
                        $loc_outputText_s .= $$loc_typedefSrcStructUnionElem_ph{METHOD} . '((' . $loc_codeSrvCast_s . ' source_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_typedefSrc_ph{UNION}}))[0] . '.' if (exists $$loc_typedefSrc_ph{UNION});
                        $loc_outputText_s .= $loc_typedefSrcStructUnionElem_s . '_' . $$loc_typedefSrcStructUnionElem_ph{POSTFIX};
                        $loc_outputText_s .= ' + ' . $$loc_typedefDestStructUnionElem_ph{CORRECTION}
                            if ((exists $$loc_typedefDestStructUnionElem_ph{CORRECTION}) && ($loc_typeDefSrcName_s =~ /Hex$/));
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[1]);
                        $loc_outputText_s .= ', ' . $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2] if (defined $$loc_typedefSrcStructUnionElem_ph{METHODPARA}[2]);
                        $loc_outputText_s .= "));\n";
                    }
                    
                    # over flow check
                    if ((exists $$loc_typedefDestStructUnionElem_ph{VALUEH_MAX}) &&
                        ($loc_typeDefSrcName_s =~ /Phys$/))
                    {
                        $loc_outputText_s .= ' ' x 12 . '/* prevent parameter overflow */' . "\n";
                        $loc_outputText_s .= ' ' x 12 . 'if ((' . $loc_codeDestCast_s . ' dest_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}}))[0] . '.' if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION});
                        $loc_outputText_s .= $loc_typedefDestStructUnionElem_s . '_' . $loc_typedefDestStructUnionElemPostfix_s . ' > ' . $$loc_typedefDestStructUnionElem_ph{VALUEH_MAX} . ")\n";
                        $loc_outputText_s .= ' ' x 12 . "{\n";
                        $loc_outputText_s .= ' ' x 16 . '(' . $loc_codeDestCast_s . ' dest_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}}))[0] . '.' if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION});
                        $loc_outputText_s .= $loc_typedefDestStructUnionElem_s . '_' . $loc_typedefDestStructUnionElemPostfix_s . ' = ' . $$loc_typedefDestStructUnionElem_ph{VALUEH_MAX} . ";\n";
                        $loc_outputText_s .= ' ' x 12 . "}\n";
                    }
                    
                    # under flow check
                    if ((exists $$loc_typedefDestStructUnionElem_ph{CORRECTION})    &&
                        ($$loc_typedefDestStructUnionElem_ph{CORRECTION} > 0)       &&
                        ($loc_typeDefSrcName_s =~ /Phys$/))
                    {
                        $loc_outputText_s .= ' ' x 12 . '/* prevent parameter from undergoing runtime correction*/' . "\n";
                        $loc_outputText_s .= ' ' x 12 . 'if ((' . $loc_codeDestCast_s . ' dest_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}}))[0] . '.' if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION});
                        $loc_outputText_s .= $loc_typedefDestStructUnionElem_s . '_' . $loc_typedefDestStructUnionElemPostfix_s . ' < ' . $$loc_typedefDestStructUnionElem_ph{CORRECTION} . ")\n";
                        $loc_outputText_s .= ' ' x 12 . "{\n";
                        $loc_outputText_s .= ' ' x 16 . '(' . $loc_codeDestCast_s . ' dest_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}}))[0] . '.' if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION});
                        $loc_outputText_s .= $loc_typedefDestStructUnionElem_s . '_' . $loc_typedefDestStructUnionElemPostfix_s . " = 0;\n";
                        $loc_outputText_s .= ' ' x 12 . "}\n";
                        $loc_outputText_s .= ' ' x 12 . "else\n";
                        $loc_outputText_s .= ' ' x 12 . "{\n";
                        $loc_outputText_s .= ' ' x 16 . '(' . $loc_codeDestCast_s . ' dest_pv) -> ';
                        $loc_outputText_s .= (keys(%{$$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION}}))[0] . '.' if (exists $$loc_mergedOpt_ph{TYPEDEF}{$loc_typeDefDestName_s}{UNION});
                        $loc_outputText_s .= $loc_typedefDestStructUnionElem_s . '_' . $loc_typedefDestStructUnionElemPostfix_s . ' -= ' . $$loc_typedefDestStructUnionElem_ph{CORRECTION} . ";\n";
                        $loc_outputText_s .= ' ' x 12 . "}\n";
                    }
                }
                # end the case with a break
                $loc_outputText_s .= "            break;\n";
            }
            $loc_typedef_idx_s++;
        }

        $loc_outputText_s .= "        default:\n";
        $loc_outputText_s .= "            return E_NOT_OK;\n";
        $loc_outputText_s .= "            break;\n";

        $loc_outputText_s .= "    }\n";
        $loc_outputText_s .= "    return E_OK;\n";
        $loc_outputText_s .= "}\n";

        $loc_configSetIdx_s++;
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_CONVERTCOPY\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # generate the functions linked in the pb struct
    #
    #########################################################################
    $loc_configSetIdx_s = 0;
    $loc_outputText_s   = '';
    foreach my $loc_mergedOpt_ph (@{$para_workOptMerged_pa})
    {
        if ($$loc_mergedOpt_ph{NOFSIG} == 0)
        {
            $loc_configSetIdx_s++;
            next;
        }

        #  loop over all genfunc for the hash
        my @loc_genfuncSig_a = sort(keys(%{$$loc_mergedOpt_ph{GENINT}{FUNC}}));
        foreach my $loc_genfuncSig_s (@loc_genfuncSig_a)
        {
            my $loc_genfuncSig_ph = $$loc_mergedOpt_ph{GENINT}{FUNC}{$loc_genfuncSig_s};

            $loc_outputText_s .= "/* interface functions for signal $loc_genfuncSig_s */\n";

            #  loop over all functions for the signal
            my @loc_genfuncSigFunc_a = sort(keys(%{$loc_genfuncSig_ph}));
            foreach my $loc_genfuncSigFunc_s (@loc_genfuncSigFunc_a)
            {
                my $loc_genfuncSigFunc_ph = $$loc_genfuncSig_ph{$loc_genfuncSigFunc_s};

                $loc_outputText_s .= 'static Std_ReturnType ' . $$loc_genfuncSigFunc_ph{FUNCNAME} . ' (' . $$loc_genfuncSigFunc_ph{PARA} . ");\n";
                $loc_outputText_s .= 'static Std_ReturnType ' . $$loc_genfuncSigFunc_ph{FUNCNAME} . ' (' . $$loc_genfuncSigFunc_ph{PARA} . ")\n";
                $loc_outputText_s .= "{\n";
                if ((exists $$loc_genfuncSigFunc_ph{INTRO}) && ($$loc_genfuncSigFunc_ph{INTRO} ne ''))
                {
                    $$loc_genfuncSigFunc_ph{INTRO} =~ s/\n/\n    /mg;
                    $loc_outputText_s .= '    ' . $$loc_genfuncSigFunc_ph{INTRO} . "\n";
                }
                # loop over all code elements from multiple signals
                my @loc_genfuncSigFuncElem_a = sort(keys(%{$loc_genfuncSigFunc_ph}));
                foreach my $loc_genfuncSigFuncElem_s (@loc_genfuncSigFuncElem_a)
                {
                    my $loc_genfuncSigFuncElemVal_s = $$loc_genfuncSigFunc_ph{$loc_genfuncSigFuncElem_s};

                    next if not ($loc_genfuncSigFuncElem_s =~ /CODE/);

                    $loc_genfuncSigFuncElemVal_s =~ s/\n/\n    /mg;
                    $loc_outputText_s .= '    ' . $loc_genfuncSigFuncElemVal_s . "\n" if ($loc_genfuncSigFuncElemVal_s ne '');
                }
                # loop over all return elements from multiple signals
                $loc_outputText_s .= "    /* IGNORE RULE 0401: Callback function pointer not modified */\n" 
                    if ((exists $$loc_genfuncSigFunc_ph{RETURN0}) && (exists $$loc_genfuncSigFunc_ph{RETURN1}));
                $loc_outputText_s .= "    return (";
                foreach my $loc_genfuncSigFuncElem_s (@loc_genfuncSigFuncElem_a)
                {
                    my $loc_genfuncSigFuncElemVal_s = $$loc_genfuncSigFunc_ph{$loc_genfuncSigFuncElem_s};

                    next if not ($loc_genfuncSigFuncElem_s =~ /RETURN/);

                    $loc_outputText_s .= $loc_genfuncSigFuncElemVal_s if ($loc_genfuncSigFuncElemVal_s ne '');
                    $loc_outputText_s .= " | \n            ";
                }
                $loc_outputText_s =~ s/ \| \n            $//m;
                $loc_outputText_s .= ");\n}\n";
            }
            $loc_outputText_s .= "\n";
        }

        $loc_configSetIdx_s++;
    }

    # generate the E_NOT_OK function
    $loc_outputText_s .= "/* default function to return E_NOT_OK */\n";
    $loc_outputText_s .= 'static Std_ReturnType rba_IoExtFscQcv_ENotOk (void);' . "\n";
    $loc_outputText_s .= 'static Std_ReturnType rba_IoExtFscQcv_ENotOk (void)' . "\n";
    $loc_outputText_s .= "{\n    return (E_NOT_OK);\n}\n";

    # generate one function
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_INT_FUNC\/>/$loc_outputText_s/g;

    #########################################################################
    #
    # write postbuild struct
    #
    #########################################################################
    $loc_outputText_s       = '';

    # first the intFuncPtr_ps block
    $loc_configSetIdx_s = 0;
    foreach my $loc_mergedOpt_ph (@{$para_workOptMerged_pa})
    {
        $loc_outputText_s .= 'const rba_IoExtFscQcv_IntFuncPtr_tst rba_IoExtFscQcv_IntFuncPtr' . $$para_workOptMerged_pa[$loc_configSetIdx_s]{PBNAME} . '_cast[';
        $loc_outputText_s .= scalar(keys(%{$$para_workMergedAll_ph{GENINT}{FUNC}})) . "] =\n";
        $loc_outputText_s .= "{\n";

        #  loop over all genfunc for the hash
        my @loc_genfunc_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{FUNC}}));
        foreach my $loc_genfunc_s (@loc_genfunc_a)
        {
            # entry for function pointers
            $loc_outputText_s .= "    /* signal $loc_genfunc_s */\n";
            $loc_outputText_s .= "    {\n";

            # loop over the interface functions
            my @loc_signalFunc_a = sort(keys(%{$$para_workMergedAll_ph{GENINT}{SIGNAL}}));
            foreach my $loc_signalFunc_s (@loc_signalFunc_a)
            {
                if ((exists $$loc_mergedOpt_ph{GENINT}{FUNC}{$loc_genfunc_s}) &&
                    (exists $$loc_mergedOpt_ph{GENINT}{FUNC}{$loc_genfunc_s}{$loc_signalFunc_s}))
                {
                    # this interface is availabe for this interface
                    $loc_outputText_s .= '        &' . $$loc_mergedOpt_ph{GENINT}{FUNC}{$loc_genfunc_s}{$loc_signalFunc_s}{FUNCNAME} . ",\n";
                }
                else
                {
                    # not available - use E_NOT_OK function with the correct cast
                    $loc_outputText_s .= '        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */' . "\n";
                    $loc_outputText_s .= '        (Std_ReturnType (*)(' . $$para_workMergedAll_ph{GENINT}{SIGNAL}{$loc_signalFunc_s} . ")) &rba_IoExtFscQcv_ENotOk,\n";
                }
            }
            $loc_outputText_s .= "    },\n";
        }
        $loc_outputText_s .= "};\n";
        $loc_configSetIdx_s++;
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_CONST_PB\/>/$loc_outputText_s/g;

    # create the file and register it
    conf_process::GenerateFile ($$para_path_ph{dumps}. 'rba_IoExtFscQcv_PBcfg.c', $$para_temp_ph{FILECONT});
    push (@{$$para_flist_pa}, $$para_path_ph{dumps}. 'rba_IoExtFscQcv_PBcfg.c');
}

sub GenerateCEmpty
{
    my $para_path_ph            = $_[0];
    my $para_temp_ph            = $_[1];

    # Load the template file into the 'contents' member
    ###################################################
    my $loc_template_s        = 'rba_IoExtFscQcv_PBcfg.ct';
    my $loc_templatePath_s    = $$para_path_ph{scripts} . $loc_template_s;

    open(TEMPLATE, '<' . $loc_templatePath_s)
        or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
    {
        local $/;
        $$para_temp_ph{FILECONT} = <TEMPLATE>;
    }
    close(TEMPLATE);

    # empty all generation tags in header file
    my $loc_outputText_s = '';
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_VAR_CLEARED\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_CONST\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_CONSTPB\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SET_STARTREG\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SET_STARTREG_CB\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GET_STARTREG\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_CONVERTCOPY\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_INT_FUNC\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_CONST_PB\/>/$loc_outputText_s/g;

    conf_process::GenerateFile ($$para_path_ph{dumps}. 'rba_IoExtFscQcv_PBcfg.c', $$para_temp_ph{FILECONT});
    return;
}

####################################################################################################
#
# GenerateGetDSetFunc
#
# This routine creates the GetDSetFunc_PbCfg c-file
#
####################################################################################################
sub GenerateGetDSet
{
    my $para_work_pa            = $_[0];
    my $para_workOpt_pa         = $_[1];
    my $para_workOptMerged_pa   = $_[2];
    my $para_workMergedAll_ph   = $_[3];
    my $para_temp_ph            = $_[4];
    my $para_report_ph          = $_[5];
    my $para_locConfig_ph       = $_[6];
    my $para_path_ph            = $_[7];
    my $para_flist_pa           = $_[8];

    my $loc_outputText_s = '';

    # find out how many QCV there are in the different config sets
    my $loc_maxNumSig_s         = 0;
    my $loc_maxNumSigNormal_s   = 0;
    my $loc_maxNumSigBimp_s     = 0;
    my $loc_maxNumSigCss_s      = 0;
    my $loc_maxNumSigRecap_s    = 0;
    my $loc_numLcs_s            = 0;
    # my $loc_numLcs_s              = scalar (@{$para_workOpt_pa});
    my $loc_numCs_s             = 0;
    
    foreach my $para_workOpt_ph (@{$para_workOpt_pa})
    {
        next if (exists $$para_workOpt_ph{noQCV});

        # get the maximum number of signals 
        $loc_maxNumSig_s = (scalar(keys(%{$para_workOpt_ph})) - 2)
            if ((scalar(keys(%{$para_workOpt_ph})) - 2) > $loc_maxNumSig_s);

        # get the number of signals per type
        my $loc_maxNumSigTempNormal_s   = 0;
        my $loc_maxNumSigTempBimp_s     = 0;
        my $loc_maxNumSigTempCss_s      = 0;
        my $loc_maxNumSigTempRecap_s      = 0;
        my @loc_workOptSignal_a = sort(keys(%{$para_workOpt_ph}));
        foreach my $loc_workOptSignal_s (@loc_workOptSignal_a)
        {
            my $loc_workSignal_ph = $$para_workOpt_ph{$loc_workOptSignal_s};
            
            next if ($loc_workOptSignal_s =~ /^PBNAME/);

            # count the different signals
            $loc_maxNumSigTempNormal_s++;
            $loc_maxNumSigTempBimp_s++ if ($$loc_workSignal_ph{ACMODE} eq 'BIMP');
            $loc_maxNumSigTempCss_s++ if ($$loc_workSignal_ph{ACMODE} eq 'CSS');
            $loc_maxNumSigTempRecap_s++ if (($$loc_workSignal_ph{ACMODE} eq 'BIMP') || ($$loc_workSignal_ph{ACMODE} eq 'CSS'));
        }
        # store maximum
        $loc_maxNumSigNormal_s = $loc_maxNumSigTempNormal_s if ($loc_maxNumSigNormal_s < $loc_maxNumSigTempNormal_s);
        $loc_maxNumSigBimp_s   = $loc_maxNumSigTempBimp_s if ($loc_maxNumSigBimp_s < $loc_maxNumSigTempBimp_s);
        $loc_maxNumSigCss_s    = $loc_maxNumSigTempCss_s if ($loc_maxNumSigCss_s < $loc_maxNumSigTempCss_s);
        $loc_maxNumSigRecap_s  = $loc_maxNumSigTempRecap_s if ($loc_maxNumSigRecap_s < $loc_maxNumSigTempRecap_s);
        
        # get the mumber of optimized config sets
        $loc_numLcs_s++;
    }
    
    foreach my $loc_work_ph (@{$para_work_pa})
    {
        next if (exists $$loc_work_ph{noQCV});
        $loc_numCs_s++;
    }

    # Load the template file into the 'contents' member
    {
        my $loc_template_s        = 'rba_IoExtFscQcv_GetDSetFunc_PBcfg.ct';
        my $loc_templatePath_s    = $$para_path_ph{scripts} . $loc_template_s;

        open(TEMPLATE, '<' . $loc_templatePath_s)
            or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
        {
            local $/;
            $$para_temp_ph{FILECONT} = <TEMPLATE>;
        }
        close(TEMPLATE);
    }

    ###################################################
    # static variables
    ###################################################
    $loc_outputText_s = '';
    $loc_outputText_s .= "static rba_IoExtFscQcv_GetDSetMethodStatus_tst  rba_IoExtFscQcv_GetDSetNMethodStatus_ast[$loc_maxNumSigNormal_s] = RBA_IOEXTFSCQCV_INIT_GETDSETNMETHOD;\n"
        if ($loc_maxNumSigNormal_s != 0);
    $loc_outputText_s .= "static rba_IoExtFscQcv_GetDSetMethodStatus_tst rba_IoExtFscQcv_GetDSetRMethodStatus_ast[$loc_maxNumSigRecap_s] = RBA_IOEXTFSCQCV_INIT_GETDSETRMETHOD;\n"
        if (($loc_maxNumSigCss_s != 0) || ($loc_maxNumSigBimp_s != 0));

    $loc_outputText_s =~ s/\n$//;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_SVAR\/>/$loc_outputText_s/g;

    ###################################################
    # local prototypes
    ###################################################
    $loc_outputText_s = '';
    for (my $i = 0; $i < $loc_maxNumSigNormal_s; $i++)
    {
        $loc_outputText_s .= "static void rba_IoExtFscQcv_GetDSetNCallback_$i (void);\n";
    }
    for (my $i = 0; $i < $loc_maxNumSigBimp_s; $i++)
    {
        $loc_outputText_s .= "static void rba_IoExtFscQcv_GetDSetRBCallback_$i (void);\n";
    }
    for (my $i = 0; $i < $loc_maxNumSigCss_s; $i++)
    {
        $loc_outputText_s .= "static void rba_IoExtFscQcv_GetDSetRCCallback_$i (void);\n";
    }
    $loc_outputText_s =~ s/\n$//;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_PROTO\/>/$loc_outputText_s/g;

    ###################################################
    # init code
    ###################################################
    $loc_outputText_s = "Std_ReturnType rba_IoExtFscQcv_GetDSetFuncInit(void)\n{\n";
    $loc_outputText_s .= "    /* release the blocked methods */\n";
    for (my $i = 0; $i < $loc_maxNumSigNormal_s; $i++)
    {
        $loc_outputText_s .= "    rba_IoExtFscQcv_GetDSetNMethodStatus_ast[$i].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;\n";
    }
    for (my $i = 0; $i < $loc_maxNumSigRecap_s; $i++)
    {
        $loc_outputText_s .= "    rba_IoExtFscQcv_GetDSetRMethodStatus_ast[$i].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;\n";
    }
    $loc_outputText_s .= "\n    return E_OK;\n}";
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_CODE_INIT\/>/$loc_outputText_s/g;

    ###################################################
    # function code
    ###################################################
    $loc_outputText_s = '';
    # first part of the function - static code
    my $loc_getdsetCodeFunc1_s =<<FSCQCV_GETDSET_CODE_FUNC1;
Std_ReturnType rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_FUNC_MODE>Func (   uint16                              sigIdx_u16,
                                                rba_IoExtFscSrv_MethodId_ten        spiMethod_en,
                                                uint16                              adress_u16,
                                                rba_IoExtFscQcv_DSet<REPLACE_GETDSET_CODE_FUNC_NAMECC>Phys_tst  * dest_pst,
                                                void                                (* userCallback_pfct)(void)
                                            )
{
    boolean spiMethodfree_b     = FALSE;
    Std_ReturnType returnVal_u8 = E_NOT_OK;

    /* check if the method is free and block it, must be under interrupt suspension */
    SchM_Enter_rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_FUNC_MODE>Func();
    if (rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].status_en == RBA_IOEXTFSCQCV_SPIMETHOD_FREE)
    {
        /* it is free, thus block it and locally store that this instance is allowed
        *  to use the method */
        rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_USED;
        spiMethodfree_b = TRUE;
    }
    SchM_Exit_rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_FUNC_MODE>Func();

    /* now the method is reserved for this instance, processing can start */
    if (spiMethodfree_b == TRUE)
    {
        /* store the method parameters */
        rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].spiMethod_en      = spiMethod_en;
        rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].dest_pst          = (void *)dest_pst;
        rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].userCallback_pfct = userCallback_pfct;

        /* clear the SPI buffer */
FSCQCV_GETDSET_CODE_FUNC1

    # second part of static code
    my $loc_getdsetCodeFunc2_s .=<<FSCQCV_GETDSET_CODE_FUNC2;
        if (returnVal_u8 == E_NOT_OK)
        {
            /* store error and release method */
            rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
            rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
        }
    }
    return returnVal_u8;
}

/* ********************************************************************************************** */

FSCQCV_GETDSET_CODE_FUNC2

    # function normal code
    ###################################################
    if ($loc_maxNumSigNormal_s > 0)
    {
        # static code 1
        $loc_outputText_s .= $loc_getdsetCodeFunc1_s;

        # dynamic code
        # loop over the array elements in typedef hash
        my @loc_typedefHexElem_a = sort(keys(%{$$para_workMergedAll_ph{TYPEDEF}{DSetNormalHex}{STRUCT}}));
        foreach my $loc_typedefHexElem_s (@loc_typedefHexElem_a)
        {
            my $loc_typedefHexElemPostfix_s = $$para_workMergedAll_ph{TYPEDEF}{DSetNormalHex}{STRUCT}{$loc_typedefHexElem_s}{POSTFIX};
            
            # generate code to clear the elements
            $loc_outputText_s .= "        rba_IoExtFscQcv_SpiRdDSetN_ast[sigIdx_u16]." . $loc_typedefHexElem_s;
            $loc_outputText_s .= '_' . $loc_typedefHexElemPostfix_s . " = 0;\n";
        }
        $loc_outputText_s .= "\n        /* call the SRV function */\n";

        if ($loc_maxNumSigNormal_s > 1)
        {
            $loc_outputText_s .= "        if (sigIdx_u16 == 0)\n        {\n    ";
        }
        $loc_outputText_s .= "        returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetDSetNCallback_0);\n";
        if ($loc_maxNumSigNormal_s > 1)
        {
            $loc_outputText_s .= "        }\n        else\n        {\n";
            $loc_outputText_s .= "            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetDSetNCallback_1);\n        }\n";
        }
        $loc_outputText_s .= "\n";

        # static code 2
        $loc_outputText_s .= $loc_getdsetCodeFunc2_s;

        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_FUNC_CAT>/N/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_FUNC_MODE>/N/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_FUNC_NAMECC>/Normal/gi;
    }

    # function BIMP code
    ###################################################
    if ($loc_maxNumSigBimp_s > 0)
    {
        # static code 1
        $loc_outputText_s .= $loc_getdsetCodeFunc1_s;

        # dynamic code
        # loop over the array elements in typedef hash
        my @loc_typedefHexElem_a = sort(keys(%{$$para_workMergedAll_ph{TYPEDEF}{DSetRecapHex}{UNION}{bimp}}));
        foreach my $loc_typedefHexElem_s (@loc_typedefHexElem_a)
        {
            my $loc_typedefHexElemPostfix_s = $$para_workMergedAll_ph{TYPEDEF}{DSetRecapHex}{UNION}{bimp}{$loc_typedefHexElem_s}{POSTFIX};

            # generate code to clear the elements
            $loc_outputText_s .= "        rba_IoExtFscQcv_SpiRdDSetR_aun[sigIdx_u16].bimp." . $loc_typedefHexElem_s;
            $loc_outputText_s .= '_' . $loc_typedefHexElemPostfix_s . " = 0;\n";
        }
        $loc_outputText_s .= "\n        /* call the SRV function */\n";

        if ($loc_maxNumSigBimp_s > 1)
        {
            $loc_outputText_s .= "        if (sigIdx_u16 == 0)\n        {\n    ";
        }
        $loc_outputText_s .= "        returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetDSetRBCallback_0);\n";
        if ($loc_maxNumSigBimp_s > 1)
        {
            $loc_outputText_s .= "        }\n        else\n        {\n";
            $loc_outputText_s .= "            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetDSetRBCallback_1);\n        }\n";
        }
        $loc_outputText_s .= "\n";

        # static code 2
        $loc_outputText_s .= $loc_getdsetCodeFunc2_s;

        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_FUNC_CAT>/R/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_FUNC_MODE>/RB/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_FUNC_NAMECC>/RecapBimp/gi;
    }

    # function CSS code
    ###################################################
    if ($loc_maxNumSigCss_s > 0)
    {
        # static code 1
        $loc_outputText_s .= $loc_getdsetCodeFunc1_s;

        # dynamic code
        # loop over the array elements in typedef hash
        my @loc_typedefHexElem_a = sort(keys(%{$$para_workMergedAll_ph{TYPEDEF}{DSetRecapHex}{UNION}{css}}));
        foreach my $loc_typedefHexElem_s (@loc_typedefHexElem_a)
        {
            my $loc_typedefHexElemPostfix_s = $$para_workMergedAll_ph{TYPEDEF}{DSetRecapHex}{UNION}{css}{$loc_typedefHexElem_s}{POSTFIX};

            # generate code to clear the elements
            $loc_outputText_s .= "        rba_IoExtFscQcv_SpiRdDSetR_aun[sigIdx_u16].css." . $loc_typedefHexElem_s;
            $loc_outputText_s .= '_' . $loc_typedefHexElemPostfix_s . " = 0;\n";
        }
        $loc_outputText_s .= "\n        /* call the SRV function */\n";

        if ($loc_maxNumSigCss_s > 1)
        {
            $loc_outputText_s .= "        if (sigIdx_u16 == 0)\n        {\n    ";
        }
        $loc_outputText_s .= "        returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetDSetRCCallback_0);\n";
        if ($loc_maxNumSigCss_s > 1)
        {
            $loc_outputText_s .= "        }\n        else\n        {\n";
            $loc_outputText_s .= "            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetDSetRCCallback_1);\n        }\n";
        }
        $loc_outputText_s .= "\n";

        # static code 2
        $loc_outputText_s .= $loc_getdsetCodeFunc2_s;

        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_FUNC_CAT>/R/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_FUNC_MODE>/RC/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_FUNC_NAMECC>/RecapCss/gi;
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_CODE_FUNC\/>/$loc_outputText_s/g;

    ###################################################
    # Callback functions
    ###################################################
    # first part of the function - static code for normal, bimp and css
    $loc_outputText_s = '';
    my $loc_getdsetCodeCb_s =<<FSCQCV_GETDSET_CODE_CB;
static void rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_CB_MODE>Callback_<REPLACE_GETDSET_CODE_CB_IDX> (void)
{
    uint32 xError_u32;

    /* check the communication errors and store the error in global status */
    if ((E_OK == rba_IoExtFscSrv_GetMethodError(rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_CB_CAT>MethodStatus_ast[<REPLACE_GETDSET_CODE_CB_IDX>].spiMethod_en, &xError_u32)) &&
        (xError_u32 == 0uL))
    {
        /* convert the values and write back to user */
        if (E_OK != rba_IoExtFscQcv_Pb_pcst->convertCopy_pfct (RBA_IOEXTFSCQCV_CONVMODE_<REPLACE_GETDSET_CODE_CB_SRC>_<REPLACE_GETDSET_CODE_CB_DEST>,
                                                               &rba_IoExtFscQcv_SpiRdDSet<REPLACE_GETDSET_CODE_CB_CAT>_<REPLACE_GETDSET_CODE_CB_POSTFIX>[<REPLACE_GETDSET_CODE_CB_IDX>],
                                                               rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_CB_CAT>MethodStatus_ast[<REPLACE_GETDSET_CODE_CB_IDX>].dest_pst))
        {
            rba_IoExtFscQcv_SetCommonError(<REPLACE_GETDSET_CODE_CB_IDX>, RBA_IOEXTFSCQCV_POS_CE_CONVERSION);
        }
    }
    else
    {
        /* store the error in global status */
        rba_IoExtFscQcv_SetCommonError(<REPLACE_GETDSET_CODE_CB_IDX>, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }

    /* finally release the method */
    rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_CB_CAT>MethodStatus_ast[<REPLACE_GETDSET_CODE_CB_IDX>].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

    /* if existing call the user callback */
    if (rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_CB_CAT>MethodStatus_ast[<REPLACE_GETDSET_CODE_CB_IDX>].userCallback_pfct != NULL_PTR)
    {
        rba_IoExtFscQcv_GetDSet<REPLACE_GETDSET_CODE_CB_CAT>MethodStatus_ast[<REPLACE_GETDSET_CODE_CB_IDX>].userCallback_pfct();
    }
}

/* ********************************************************************************************** */

FSCQCV_GETDSET_CODE_CB

    # callback NORMAL code
    ###################################################
    for (my $i = 0; $i < $loc_maxNumSigNormal_s; $i++)
    {
        $loc_outputText_s .= $loc_getdsetCodeCb_s;

        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_IDX>/$i/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_CAT>/N/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_MODE>/N/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_SRC>/DSETNORMALHEX/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_DEST>/DSETNORMALPHYS/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_NAME>/normal/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_POSTFIX>/ast/gi;
    }

    # callback Bimp code
    ###################################################
    for (my $i = 0; $i < $loc_maxNumSigBimp_s; $i++)
    {
        $loc_outputText_s .= $loc_getdsetCodeCb_s;

        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_IDX>/$i/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_CAT>/R/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_MODE>/RB/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_SRC>/DSETRECAPHEX/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_DEST>/DSETRECAPBIMPPHYS/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_NAME>/recap/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_POSTFIX>/aun/gi;
    }

    # callback Css code
    ###################################################
    for (my $i = 0; $i < $loc_maxNumSigCss_s; $i++)
    {
        $loc_outputText_s .= $loc_getdsetCodeCb_s;

        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_IDX>/$i/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_CAT>/R/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_MODE>/RC/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_SRC>/DSETRECAPHEX/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_DEST>/DSETRECAPCSSPHYS/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_NAME>/recap/gi;
        $loc_outputText_s =~ s/<REPLACE_GETDSET_CODE_CB_POSTFIX>/aun/gi;
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_CODE_CB\/>/$loc_outputText_s/g;

    conf_process::GenerateFile ($$para_path_ph{dumps}. 'rba_IoExtFscQcv_GetDSetFunc_PBcfg.c', $$para_temp_ph{FILECONT});
    return;
}

sub GenerateGetDSetEmpty
{
    my $para_path_ph            = $_[0];
    my $para_temp_ph            = $_[1];

    # Load the template file into the 'contents' member
    ###################################################
    my $loc_template_s        = 'rba_IoExtFscQcv_GetDSetFunc_PBcfg.ct';
    my $loc_templatePath_s    = $$para_path_ph{scripts} . $loc_template_s;

    open(TEMPLATE, '<' . $loc_templatePath_s)
        or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
    {
        local $/;
        $$para_temp_ph{FILECONT} = <TEMPLATE>;
    }
    close(TEMPLATE);

    # empty all generation tags in header file
    my $loc_outputText_s = '';
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_SVAR\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_PROTO\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_CODE_INIT\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_CODE_FUNC\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_GETDSET_CODE_CB\/>/$loc_outputText_s/g;

    conf_process::GenerateFile ($$para_path_ph{dumps}. 'rba_IoExtFscQcv_GetDSetFunc_PBcfg.c', $$para_temp_ph{FILECONT});
    return;
}

####################################################################################################
#
# GenerateSetDSetFunc
#
# This routine creates the SetDSetFunc_PbCfg c-file
#
####################################################################################################
sub GenerateSetDSet
{
    my $para_work_pa            = $_[0];
    my $para_workOpt_pa         = $_[1];
    my $para_workOptMerged_pa   = $_[2];
    my $para_workMergedAll_ph   = $_[3];
    my $para_temp_ph            = $_[4];
    my $para_report_ph          = $_[5];
    my $para_locConfig_ph       = $_[6];
    my $para_path_ph            = $_[7];
    my $para_flist_pa           = $_[8];

    my $loc_outputText_s = '';

    # find out how many QCV there are in the different config sets
    my $loc_maxNumSig_s         = 0;
    my $loc_maxNumSigNormal_s   = 0;
    my $loc_maxNumSigBimp_s     = 0;
    my $loc_maxNumSigCss_s      = 0;
    my $loc_maxNumSigRecap_s    = 0;
    my $loc_numLcs_s            = 0;
    # my $loc_numLcs_s              = scalar (@{$para_workOpt_pa});
    my $loc_numCs_s             = 0;
    
    foreach my $para_workOpt_ph (@{$para_workOpt_pa})
    {
        next if (exists $$para_workOpt_ph{noQCV});

        # get the maximum number of signals 
        $loc_maxNumSig_s = (scalar(keys(%{$para_workOpt_ph})) - 2)
            if ((scalar(keys(%{$para_workOpt_ph})) - 2) > $loc_maxNumSig_s);

        # get the number of signals per type
        my $loc_maxNumSigTempNormal_s   = 0;
        my $loc_maxNumSigTempBimp_s     = 0;
        my $loc_maxNumSigTempCss_s      = 0;
        my $loc_maxNumSigTempRecap_s      = 0;
        my @loc_workOptSignal_a = sort(keys(%{$para_workOpt_ph}));
        foreach my $loc_workOptSignal_s (@loc_workOptSignal_a)
        {
            my $loc_workSignal_ph = $$para_workOpt_ph{$loc_workOptSignal_s};
            
            next if ($loc_workOptSignal_s =~ /^PBNAME/);

            # count the different signals
            $loc_maxNumSigTempNormal_s++;
            $loc_maxNumSigTempBimp_s++ if ($$loc_workSignal_ph{ACMODE} eq 'BIMP');
            $loc_maxNumSigTempCss_s++ if ($$loc_workSignal_ph{ACMODE} eq 'CSS');
            $loc_maxNumSigTempRecap_s++ if (($$loc_workSignal_ph{ACMODE} eq 'BIMP') || ($$loc_workSignal_ph{ACMODE} eq 'CSS'));
        }
        # store maximum
        $loc_maxNumSigNormal_s = $loc_maxNumSigTempNormal_s if ($loc_maxNumSigNormal_s < $loc_maxNumSigTempNormal_s);
        $loc_maxNumSigBimp_s   = $loc_maxNumSigTempBimp_s if ($loc_maxNumSigBimp_s < $loc_maxNumSigTempBimp_s);
        $loc_maxNumSigCss_s    = $loc_maxNumSigTempCss_s if ($loc_maxNumSigCss_s < $loc_maxNumSigTempCss_s);
        $loc_maxNumSigRecap_s  = $loc_maxNumSigTempRecap_s if ($loc_maxNumSigRecap_s < $loc_maxNumSigTempRecap_s);
        
        # get the mumber of optimized config sets
        $loc_numLcs_s++;
    }
    
    foreach my $loc_work_ph (@{$para_work_pa})
    {
        next if (exists $$loc_work_ph{noQCV});
        $loc_numCs_s++;
    }

    # Load the template file into the 'contents' member
    {
        my $loc_template_s        = 'rba_IoExtFscQcv_SetDSetFunc_PBcfg.ct';
        my $loc_templatePath_s    = $$para_path_ph{scripts} . $loc_template_s;

        open(TEMPLATE, '<' . $loc_templatePath_s)
            or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
        {
            local $/;
            $$para_temp_ph{FILECONT} = <TEMPLATE>;
        }
        close(TEMPLATE);
    }

    ###################################################
    # static variables
    ###################################################
    $loc_outputText_s = '';
    $loc_outputText_s .= "static rba_IoExtFscQcv_SetDSetMethodStatus_tst rba_IoExtFscQcv_SetDSetNMethodStatus_ast[$loc_maxNumSigNormal_s] = RBA_IOEXTFSCQCV_INIT_SETDSETNMETHOD;\n"
        if ($loc_maxNumSigNormal_s != 0);
    $loc_outputText_s .= "static rba_IoExtFscQcv_SetDSetMethodStatus_tst rba_IoExtFscQcv_SetDSetRMethodStatus_ast[$loc_maxNumSigRecap_s] = RBA_IOEXTFSCQCV_INIT_SETDSETRMETHOD;\n"
        if ($loc_maxNumSigRecap_s != 0);
    $loc_outputText_s =~ s/\n$//;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_SVAR\/>/$loc_outputText_s/g;

    ###################################################
    # local prototypes
    ###################################################
    $loc_outputText_s = '';
    for (my $i = 0; $i < $loc_maxNumSigNormal_s; $i++)
    {
        $loc_outputText_s .= "static void rba_IoExtFscQcv_SetDSetNCallback_$i (void);\n";
    }
    for (my $i = 0; $i < $loc_maxNumSigBimp_s; $i++)
    {
        $loc_outputText_s .= "static void rba_IoExtFscQcv_SetDSetRBCallback_$i (void);\n";
    }
    for (my $i = 0; $i < $loc_maxNumSigCss_s; $i++)
    {
        $loc_outputText_s .= "static void rba_IoExtFscQcv_SetDSetRCCallback_$i (void);\n";
    }
    $loc_outputText_s =~ s/\n$//;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_PROTO\/>/$loc_outputText_s/g;

    ###################################################
    # init code
    ###################################################
    $loc_outputText_s = "Std_ReturnType rba_IoExtFscQcv_SetDSetFuncInit(void)\n{\n";
    $loc_outputText_s .= "    /* release the blocked methods */\n";
    for (my $i = 0; $i < $loc_maxNumSigNormal_s; $i++)
    {
        $loc_outputText_s .= "    rba_IoExtFscQcv_SetDSetNMethodStatus_ast[$i].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;\n";
    }
    for (my $i = 0; $i < $loc_maxNumSigRecap_s; $i++)
    {
        $loc_outputText_s .= "    rba_IoExtFscQcv_SetDSetRMethodStatus_ast[$i].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;\n";
    }
    $loc_outputText_s .= "\n    return E_OK;\n}";
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_CODE_INIT\/>/$loc_outputText_s/g;

    ###################################################
    # function code
    ###################################################
    $loc_outputText_s = '';
    # first part of the function - static code
    my $loc_setdsetCodeFunc1_s =<<FSCQCV_SETDSET_CODE_FUNC1;
Std_ReturnType rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_FUNC_MODE>Func (   uint16                                      sigIdx_u16,
                                                rba_IoExtFscSrv_MethodId_ten                spiMethod_en,
                                                uint16                                      adress_u16,
                                                const rba_IoExtFscQcv_DSet<REPLACE_SETDSET_CODE_FUNC_NAMECC>Phys_tst *  source_pst,
                                                void                                        (* userCallback_pfct)(void)
                                            )
{
    boolean spiMethodfree_b     = FALSE;
    Std_ReturnType returnVal_u8 = E_NOT_OK;

    /* check if the method is free and block it, must be under interrupt suspension */
    SchM_Enter_rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_FUNC_MODE>Func();
    if (rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].status_en == RBA_IOEXTFSCQCV_SPIMETHOD_FREE)
    {
        /* it is free, thus block it and locally store that this instance is allowed
        *  to use the method */
        rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_USED;
        spiMethodfree_b = TRUE;
    }
    SchM_Exit_rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_FUNC_MODE>Func();

    /* now the method is reserved for this instance, processing can start */
    if (spiMethodfree_b == TRUE)
    {
        /* store the method parameters */
        rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].spiMethod_en     = spiMethod_en;
        rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].userCallback_pfct = userCallback_pfct;

        /* conversion and initiation of the SPI buffer */
        if (E_OK == rba_IoExtFscQcv_Pb_pcst->convertCopy_pfct (RBA_IOEXTFSCQCV_CONVMODE_<REPLACE_SETDSET_CODE_FUNC_SRC>_<REPLACE_SETDSET_CODE_FUNC_DEST>,
                                                               source_pst,
                                                               &rba_IoExtFscQcv_SpiWrDSet<REPLACE_SETDSET_CODE_FUNC_CAT>_<REPLACE_SETDSET_CODE_FUNC_POSTFIX>[sigIdx_u16]))
        {
            /* call the SRV function */
FSCQCV_SETDSET_CODE_FUNC1

    # second part of static code
    my $loc_setdsetCodeFunc2_s .=<<FSCQCV_SETDSET_CODE_FUNC2;
        }
        else
        {
            /* store the error in global status */
            rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_CONVERSION);
        }
    }

    if (returnVal_u8 == E_NOT_OK)
    {
        /* store error and release method */
        rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
        rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_FUNC_CAT>MethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
    }

    return returnVal_u8;
}

/* ********************************************************************************************** */

FSCQCV_SETDSET_CODE_FUNC2

    # function normal code
    ###################################################
    if ($loc_maxNumSigNormal_s > 0)
    {
        # static code 1
        $loc_outputText_s .= $loc_setdsetCodeFunc1_s;

        # dynamic code
        if ($loc_maxNumSigNormal_s > 1)
        {
            $loc_outputText_s .= "            if (sigIdx_u16 == 0)\n            {\n    ";
        }
        $loc_outputText_s .= "            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_SetDSetNCallback_0);\n";
        if ($loc_maxNumSigNormal_s > 1)
        {
            $loc_outputText_s .= "            }\n            else\n            {\n";
            $loc_outputText_s .= "                returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_SetDSetNCallback_1);\n        }\n";
        }

        # static code 2
        $loc_outputText_s .= $loc_setdsetCodeFunc2_s;

        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_MODE>/N/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_CAT>/N/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_SRC>/DSETNORMALPHYS/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_DEST>/DSETNORMALHEX/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_NAME>/normal/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_NAMECC>/Normal/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_POSTFIX>/ast/gi;
    }

    # function BIMP code
    ###################################################
    if ($loc_maxNumSigBimp_s > 0)
    {
        # static code 1
        $loc_outputText_s .= $loc_setdsetCodeFunc1_s;

        # dynamic code
        if ($loc_maxNumSigBimp_s > 1)
        {
            $loc_outputText_s .= "            if (sigIdx_u16 == 0)\n            {\n    ";
        }
        $loc_outputText_s .= "            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_SetDSetRBCallback_0);\n";
        if ($loc_maxNumSigBimp_s > 1)
        {
            $loc_outputText_s .= "            }\n            else\n            {\n";
            $loc_outputText_s .= "                returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_SetDSetRBCallback_1);\n            }\n";
        }

        # static code 2
        $loc_outputText_s .= $loc_setdsetCodeFunc2_s;

        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_MODE>/RB/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_CAT>/R/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_SRC>/DSETRECAPBIMPPHYS/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_DEST>/DSETRECAPHEX/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_NAME>/recap/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_NAMECC>/RecapBimp/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_POSTFIX>/aun/gi;
    }

    # function CSS code
    ###################################################
    if ($loc_maxNumSigCss_s > 0)
    {
        # static code 1
        $loc_outputText_s .= $loc_setdsetCodeFunc1_s;

        # dynamic code
        if ($loc_maxNumSigCss_s > 1)
        {
            $loc_outputText_s .= "            if (sigIdx_u16 == 0)\n            {\n    ";
        }
        $loc_outputText_s .= "            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_SetDSetRCCallback_0);\n";
        if ($loc_maxNumSigCss_s > 1)
        {
            $loc_outputText_s .= "            }\n            else\n            {\n";
            $loc_outputText_s .= "                returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_SetDSetRCCallback_1);\n        }\n";
        }

        # static code 2
        $loc_outputText_s .= $loc_setdsetCodeFunc2_s;

        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_MODE>/RC/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_CAT>/R/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_SRC>/DSETRECAPCSSPHYS/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_DEST>/DSETRECAPHEX/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_NAME>/recap/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_NAMECC>/RecapCss/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_FUNC_POSTFIX>/aun/gi;
    }
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_CODE_FUNC\/>/$loc_outputText_s/g;

    ###################################################
    # Callback functions
    ###################################################
    # first part of the function - static code for normal, bimp and css
    $loc_outputText_s = '';
    my $loc_setdsetCodeCb_s =<<FSCQCV_SETDSET_CODE_CB;
static void rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_CB_MODE>Callback_<REPLACE_SETDSET_CODE_CB_IDX> (void)
{
    uint32 xError_u32;

    /* check the communication errors and store the error in global status */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError(rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_CB_CAT>MethodStatus_ast[<REPLACE_SETDSET_CODE_CB_IDX>].spiMethod_en, &xError_u32)) ||
        (xError_u32 != 0uL))
    {
        /* store the error in global status */
        rba_IoExtFscQcv_SetCommonError(<REPLACE_SETDSET_CODE_CB_IDX>, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }

    /* finally release the method */
    rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_CB_CAT>MethodStatus_ast[<REPLACE_SETDSET_CODE_CB_IDX>].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

    /* if existing call the user callback */
    if (rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_CB_CAT>MethodStatus_ast[<REPLACE_SETDSET_CODE_CB_IDX>].userCallback_pfct != NULL_PTR)
    {
        rba_IoExtFscQcv_SetDSet<REPLACE_SETDSET_CODE_CB_CAT>MethodStatus_ast[<REPLACE_SETDSET_CODE_CB_IDX>].userCallback_pfct();
    }
}

/* ********************************************************************************************** */

FSCQCV_SETDSET_CODE_CB

    # callback NORMAL code
    ###################################################
    for (my $i = 0; $i < $loc_maxNumSigNormal_s; $i++)
    {
        $loc_outputText_s .= $loc_setdsetCodeCb_s;

        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_CB_IDX>/$i/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_CB_MODE>/N/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_CB_CAT>/N/gi;
    }

    # callback Bimp code
    ###################################################
    for (my $i = 0; $i < $loc_maxNumSigBimp_s; $i++)
    {
        $loc_outputText_s .= $loc_setdsetCodeCb_s;

        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_CB_IDX>/$i/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_CB_MODE>/RB/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_CB_CAT>/R/gi;
    }

    # callback NORMAL code
    ###################################################
    for (my $i = 0; $i < $loc_maxNumSigCss_s; $i++)
    {
        $loc_outputText_s .= $loc_setdsetCodeCb_s;

        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_CB_IDX>/$i/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_CB_MODE>/RC/gi;
        $loc_outputText_s =~ s/<REPLACE_SETDSET_CODE_CB_CAT>/R/gi;
    }

    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_CODE_CB\/>/$loc_outputText_s/g;

    conf_process::GenerateFile ($$para_path_ph{dumps}. 'rba_IoExtFscQcv_SetDSetFunc_PBcfg.c', $$para_temp_ph{FILECONT});
    return;
}

sub GenerateSetDSetEmpty
{
    my $para_path_ph            = $_[0];
    my $para_temp_ph            = $_[1];

    # Load the template file into the 'contents' member
    ###################################################
    my $loc_template_s        = 'rba_IoExtFscQcv_SetDSetFunc_PBcfg.ct';
    my $loc_templatePath_s    = $$para_path_ph{scripts} . $loc_template_s;

    open(TEMPLATE, '<' . $loc_templatePath_s)
        or conf_process::Exit("ERROR: Unable to load \"" . $loc_templatePath_s . "\"!");
    {
        local $/;
        $$para_temp_ph{FILECONT} = <TEMPLATE>;
    }
    close(TEMPLATE);

    # empty all generation tags in header file
    my $loc_outputText_s = '';
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_SVAR\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_PROTO\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_CODE_INIT\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_CODE_FUNC\/>/$loc_outputText_s/g;
    $$para_temp_ph{FILECONT} =~ s/<\/FSCQCV_SETDSET_CODE_CB\/>/$loc_outputText_s/g;

    conf_process::GenerateFile ($$para_path_ph{dumps}. 'rba_IoExtFscQcv_SetDSetFunc_PBcfg.c', $$para_temp_ph{FILECONT});
    return;
}


#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
    return(1);
}
