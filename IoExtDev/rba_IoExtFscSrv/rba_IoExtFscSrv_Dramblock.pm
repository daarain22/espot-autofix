#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################

#
####################################################################################################
#
#   sub eval_Dramblock - main entry called by rba_IoExtFscSrv_EcucProc.pm
#
#
####################################################################################################
package rba_IoExtFscSrv_Dramblock;
require Exporter;

use strict;

#---------------------------------------------------------------------------------------------------
#
# eval_Dramblock - Collect the dramblock parts over all code container
#
#            rba_IoExtFscSrv_DramBlock
#            rba_IoExtFscSrv_DramBlockDesc
#            rba_IoExtFscSrv_DramBlockInst
#            rba_IoExtFscSrv_DramBlockWord
#                rba_IoExtFscSrv_DramBlockWordClass
#                rba_IoExtFscSrv_DramBlockWordConv
#                rba_IoExtFscSrv_DramBlockWordConvMethod
#                rba_IoExtFscSrv_DramBlockWordConvParameter
#                    rba_IoExtFscSrv_DramBlockWordConvParameterValue
#                rba_IoExtFscSrv_DramBlockWordDesc
#                rba_IoExtFscSrv_DramBlockWordIntVal
#                rba_IoExtFscSrv_DramBlockWordName
#                rba_IoExtFscSrv_DramBlockWordNameAlias
#                rba_IoExtFscSrv_DramBlockWordPhyVal
#
#           first collect all the config data over all sequencer
#           second check and generate out of the internal DB
#
# \param   [0] [in]     $ECUC_ph     - address of config hash
#          [1] [in/out] $DB_ph       - address of internal database
#
#---------------------------------------------------------------------------------------------------
sub eval_Dramblock
{
    my ($ECUC_ph, $DB_ph) = @_;
    my $fileH_s  = "";
    my $fileC_s  = "";
    my $fileR_s  = "eval_Dramblock\n";
    my $danger_s = "";
    # - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    my %Func_h =
    (
        # -----------------------------------------------------------------------------------------------------------------------------
        # Device eMGS625
        #
        #  device hold 2 channels each with 2 sequencer
        #
        T0 =>
        {
            dramsizeperchannel => 0x40,
        },
        # -------------------------------------------------------------------------------------------------------------------------------
        # Device eMGS3325
        #
        #  device hold 3 channels each with 2 sequencer
        #
        T1 =>
        {
            dramsizeperchannel => 0x40,
        }
    );

    # ------------------------------------------------------------------------------------------
    # rba_IoExtFscSrv_DramBlock : loop over all config sets and sequencer
    # ------------------------------------------------------------------------------------------
    my $CfgIdx_s = 0;
    foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})
    {
        if ( exists($currentCfg_ph->{rba_IoExtFscSrv_Seq}) )
        {
            foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
            {
                if ( exists $currentSeq_ph->{rba_IoExtFscSrv_DramBlock} )
                {
                    #---------------------------------------------------------------------------------------
                    #  get name of configuration source
                    #---------------------------------------------------------------------------------------
                    my $seq_module_s = "no_info";
                    if ( exists $currentSeq_ph->{Module} )
                    {
                        $seq_module_s = $currentSeq_ph->{Module};
                    }
                    my  $seq_fileref_s = "no_info";
                    if ( exists $currentSeq_ph->{FileRef} )
                    {
                         $seq_fileref_s = $currentSeq_ph->{FileRef};
                    }

                    #---------------------------------------------------------------------------------------
                    #  get the sequencer name
                    #---------------------------------------------------------------------------------------
                    my $DevChSeq_s = uc $currentSeq_ph->{rba_IoExtFscSrv_Seq__KEY}{content};

                    my $type_s;
                    my $dev_s;

                    if ($DevChSeq_s =~ m/DEV(\d)/)
                    {
                        $dev_s  = $1;
                        $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};
                    }
                    else
                    {
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                           "#                                                          \n". ### error
                                           "# Problem   : XML-Tag rba_IoExtFscSrv_Seq__KEY             \n". ### error
                                           "#             hold wrong content                           \n". ### error
                                           "# -------------------------------------------------------- \n". ### error
                                           "# DevChSeq  : ".$DevChSeq_s." <-- error, use DEVxCHySEQz   \n". ### error
                                           "# -------------------------------------------------------- \n". ### error
                                           "# Hint      : please configure a valid sequencer name      \n". ### error
                                           "# -------------------------------------------------------- \n". ### error
                                           "# Module    : ".$seq_module_s."                            \n". ### error
                                           "# File      : ".$seq_fileref_s."                           \n". ### error
                                           "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                           "#                                                          \n"  ### error
                                          )  ;                                                              ### error
                    }

                    #---------------------------------------------------------------------------------------
                    #  loop over all Dramblocks container of this sequencer
                    #---------------------------------------------------------------------------------------
                    foreach my $currentDramBlock_ph (sort { $a->{rba_IoExtFscSrv_DramBlock__KEY}{content} cmp $b->{rba_IoExtFscSrv_DramBlock__KEY}{content} } @{$currentSeq_ph->{rba_IoExtFscSrv_DramBlock}})
                    {
                        #---------------------------------------------------------------------------------------
                        #  get name of configuration source
                        #---------------------------------------------------------------------------------------
                        my $block_module_s = $seq_module_s;                    # default taken from higher level
                        if (exists $currentDramBlock_ph->{Module})
                        {
                            $block_module_s = $currentDramBlock_ph->{Module};
                        }
                        my  $block_fileref_s  = $seq_fileref_s;                # default taken from higher level
                        if (exists $currentDramBlock_ph->{FileRef})
                        {
                             $block_fileref_s = $currentDramBlock_ph->{FileRef};
                        }

                        #---------------------------------------------------------------------------------------
                        #  get the sequencer name
                        #---------------------------------------------------------------------------------------
                        my $type_s = "";
                        my $dev_s  = 0;
                        my $ch_s   = 0;
                        my $seq_s  = 0;

                        if ($DevChSeq_s =~ m/DEV(\d+)CH(\d)SEQ(\d)/)
                        {
                            $dev_s  = $1;
                            $ch_s   = $2;
                            $seq_s  = $3;
                            $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};
                        }
                        else
                        {
                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                               "#                                                          \n". ### error
                                               "# Problem  : XML-Tag rba_IoExtFscSrv_Seq__KEY              \n". ### error
                                               "#            tag hold wrong content please configure       \n". ### error
                                               "#            them in channel-sequencer context             \n". ### error
                                               "#                                                          \n". ### error
                                               "#            expect DevChSeq : DEVxCHxSEQx                 \n". ### error
                                               "#            wrong  DevChSeq :".$DevChSeq_s."              \n". ### error
                                               "#                                                          \n". ### error
                                               "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                               "# Module    :".$block_module_s."                           \n". ### error
                                               "# File      :".$block_fileref_s."                          \n". ### error
                                               "#                                                          \n"  ### error
                                              )  ;                                                              ### error
                        }
                        my $DramBlockAlias_s = $currentDramBlock_ph->{rba_IoExtFscSrv_DramBlock__KEY}{content};

                        # ------------------------------------------------------------------------------------------
                        # rba_IoExtFscSrv_DramBlockDesc - optional
                        # ------------------------------------------------------------------------------------------
                        my $desc_s = "no_info";
                        if ( exists $currentDramBlock_ph->{rba_IoExtFscSrv_DramBlockDesc})
                        {
                            $desc_s = $currentDramBlock_ph->{rba_IoExtFscSrv_DramBlockDesc}{content};
                        }

                        # ------------------------------------------------------------------------------------------
                        # add dramblock data to internal database
                        # ------------------------------------------------------------------------------------------
                        if ( ! ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s} ) )
                        {
                            # initialise maxoffset for the new block (must be done because probably no content configured later on)
                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{maxoffset} = 0;
                        }
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{module}     .= $block_module_s;
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{file}       .= $block_fileref_s;
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{desc}       .= $desc_s;
                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{seq}{$seq_s} = $desc_s;

                        # ------------------------------------------------------------------------------------------
                        # rba_IoExtFscSrv_DramBlockWord  - subcontainer
                        # ------------------------------------------------------------------------------------------
                        if ( exists $currentDramBlock_ph->{rba_IoExtFscSrv_DramBlockWord} )
                        {
                            foreach my $currentDramBlockWord_ph (sort { $a->{rba_IoExtFscSrv_DramBlockWord__KEY}{content} cmp $b->{rba_IoExtFscSrv_DramBlockWord__KEY}{content} } @{$currentDramBlock_ph->{rba_IoExtFscSrv_DramBlockWord}})
                            {
                                #---------------------------------------------------------------------------------------
                                #  get name of configuration source
                                #---------------------------------------------------------------------------------------
                                my $word_module_s = $block_module_s;                       # default taken from higher level
                                if (exists $currentDramBlock_ph->{Module})
                                {
                                    $word_module_s = $currentDramBlock_ph->{Module};
                                }
                                my  $word_fileref_s  = $block_fileref_s;                   # default taken from higher level
                                if (exists $currentDramBlock_ph->{FileRef})
                                {
                                     $word_fileref_s = $currentDramBlock_ph->{FileRef};
                                }

                                my $DramBlockWordOffsetString_s = $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWord__KEY}{content};
                                my $DramBlockWordOffset_s = 0; #

                                if ( $DramBlockWordOffsetString_s =~ m/(\d+)/ )
                                {
                                    $DramBlockWordOffset_s = $1;
                                }
                                else
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# syntax    : XML-Tag rba_IoExtFscSrv_DramBlockWordName    \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# DevChSeq  :".$DevChSeq_s."                               \n". ### error
                                                       "# Block     :".$DramBlockAlias_s."                         \n". ### error
                                                       "# Offset    :".$DramBlockWordOffsetString_s."              \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# Offset    : e.g.  o_00, o_1, ....                        \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                                       "# Module    :".$word_module_s."                            \n". ### error
                                                       "# File      :".$word_fileref_s."                           \n". ### error
                                                       "#                                                          \n"  ### error
                                                      )  ;                                                              ### error
                                }

                                # ------------------------------------------------------------------------------------------
                                # rba_IoExtFscSrv_DramBlockWordName - mandatory
                                # ------------------------------------------------------------------------------------------
                                if ( ! ( exists $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordName} ) )
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# missing  : XML-Tag rba_IoExtFscSrv_DramBlockWordName     \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# DevChSeq  :".$DevChSeq_s."                               \n". ### error
                                                       "# Block     :".$DramBlockAlias_s."                         \n". ### error
                                                       "# Offset    :".$DramBlockWordOffset_s."                    \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                                       "# Module    :".$word_module_s."                            \n". ### error
                                                       "# File      :".$word_fileref_s."                           \n". ### error
                                                       "#                                                          \n"  ### error
                                                      )  ;                                                              ### error
                                }
                                my $DramBlockWordName_s = $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordName}{content};

                                # ------------------------------------------------------------------------------------------
                                # rba_IoExtFscSrv_DramBlockWordNameAlias - optional
                                # ------------------------------------------------------------------------------------------
                                my $DramBlockWordNameAlias_s = "no_info";
                                if ( exists $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordNameAlias} )
                                {
                                    $DramBlockWordNameAlias_s = $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordNameAlias}{content};
                                }



                                # ------------------------------------------------------------------------------------------
                                # check offset against double usage - must be hold the same name
                                if (   ( exists                  $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s} )
                                    && ( $DramBlockWordName_s ne $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{name} )
                                   )
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# conflict  : XML-Tag rba_IoExtFscSrv_DramBlockWord__KEY   \n". ### error
                                                       "#             offset already in use by other dramblockword \n". ### error
                                                       "#                                                          \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# DevChSeq  :".$DevChSeq_s."                               \n". ### error
                                                       "# Block     :".$DramBlockAlias_s."                         \n". ### error
                                                       "# Offset    :".$DramBlockWordOffset_s."                    \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# NEW                                                      \n". ### error
                                                       "# new  Name :".$DramBlockWordName_s."                      \n". ### error
                                                       "# Module    :".$word_module_s."                            \n". ### error
                                                       "# File      :".$word_fileref_s."                           \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# PREVIOUS                                                 \n". ### error
                                                       "# used name :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{name}."\n".
                                                       "# Module    :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{module}."\n".
                                                       "# File      :".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{file}."\n".
                                                       "#                                                          \n"  ### error
                                                      )  ;                                                              ### error
                                }

                                # ------------------------------------------------------------------------------------------
                                # rba_IoExtFscSrv_DramBlockWordDesc - optional
                                # ------------------------------------------------------------------------------------------
                                my $DramBlockWordDesc_s = "no_info";
                                if ( exists $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordDesc})
                                {
                                    $DramBlockWordDesc_s = $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordDesc}{content};
                                }

                                # ------------------------------------------------------------------------------------------
                                # rba_IoExtFscSrv_DramBlockWordIntVal - mandatory
                                # ------------------------------------------------------------------------------------------
                                if ( ! ( exists $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordIntVal} ) )
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# missing  : XML-Tag rba_IoExtFscSrv_DramBlockWordIntVal   \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# DevChSeq  :".$DevChSeq_s."                               \n". ### error
                                                       "# Block     :".$DramBlockAlias_s."                         \n". ### error
                                                       "# Offset    :".$DramBlockWordOffset_s."                    \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                                       "# Module    :".$word_module_s."                            \n". ### error
                                                       "# File      :".$word_fileref_s."                           \n". ### error
                                                       "#                                                          \n"  ### error
                                                      )  ;                                                              ### error
                                }
                                my $DramBlockWordIntval_s = $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordIntVal}{content};

                                # ------------------------------------------------------------------------------------------
                                # rba_IoExtFscSrv_DramBlockWordPhyVal - mandatory
                                # ------------------------------------------------------------------------------------------
                                if ( ! ( exists $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordPhyVal} ) )
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# missing  : XML-Tag rba_IoExtFscSrv_DramBlockWordPhyVal   \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# DevChSeq  :".$DevChSeq_s."                               \n". ### error
                                                       "# Block     :".$DramBlockAlias_s."                         \n". ### error
                                                       "# Offset    :".$DramBlockWordOffset_s."                    \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                                       "# Module    :".$word_module_s."                            \n". ### error
                                                       "# File      :".$word_fileref_s."                           \n". ### error
                                                       "#                                                          \n"  ### error
                                                      )  ;                                                              ### error
                                }
                                my $DramBlockWordPhyval_s = $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordPhyVal}{content};

                                # ------------------------------------------------------------------------------------------
                                # rba_IoExtFscSrv_DramBlockWordClass - mandatory
                                # ------------------------------------------------------------------------------------------
                                if ( ! ( exists $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordClass} ) )
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# missing  : XML-Tag rba_IoExtFscSrv_DramBlockWordClass    \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# DevChSeq  :".$DevChSeq_s."                               \n". ### error
                                                       "# Block     :".$DramBlockAlias_s."                         \n". ### error
                                                       "# Offset    :".$DramBlockWordOffset_s."                    \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."     \n". ### error
                                                       "# Module    :".$word_module_s."                            \n". ### error
                                                       "# File      :".$word_fileref_s."                           \n". ### error
                                                       "#                                                          \n"  ### error
                                                      )  ;                                                              ### error
                                }
                                my $DramBlockWordClass_s = $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordClass}{content};

                                # ------------------------------------------------------------------------------------------
                                # rba_IoExtFscSrv_DramBlockWordAccess - currently optional ( later mandatory )
                                # ------------------------------------------------------------------------------------------
                                my $DramBlockWordAccess_s = "r";       #default is read access
                                if ( exists $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordAccess} )
                                {
                                    $DramBlockWordAccess_s = $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordAccess}{content};
                                }
                                else
                                {
                                    # --------------------------------------------------------------------------------------
                                    # derive access out of class  read or read/write ( no write only possibly )
                                    if (   ( $DramBlockWordClass_s eq "configured" )
                                        || ( $DramBlockWordClass_s eq "parameter"  )
                                       )
                                    {
                                        $DramBlockWordAccess_s .= ",w"     # add write access
                                    }
                                }

                                # ------------------------------------------------------------------------------------------
                                # rba_IoExtFscSrv_DramBlockWordConvMethod - mandatory
                                # ------------------------------------------------------------------------------------------
                                my $DramBlockWordConv_s;
                                if ( exists $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordConvMethod} )
                                {
                                    my %ConversionParameter_h =
                                    (
                                        one2one           => {},
                                        nS2Ticks          => { sequencerclock => 6 },
                                        nS2TicksPrescaler => { sequencerclock => 6 , prescaler => "mandatory" },
                                        TicksPrescaler2nS => { sequencerclock => 6 , prescaler => "mandatory" },
                                        #----------------------------------------------------------------------------------------------
                                        #            mVBoost
                                        # DAC_Val = ------------
                                        #            312.5 V
                                        #----------------------------------------------------------------------------------------------
                                        mVBoost2Dac8Val => {},
                                        #----------------------------------------------------------------------------------------------
                                        #                I * 2 * Shunt + 250mV
                                        # DAC4_Value =  -------------------------
                                        #                      156,25mv
                                        #----------------------------------------------------------------------------------------------
                                        mABoost2Dac4Val  => { gain => "mandatory" },
                                        # ----------------------------------------------------------------------------------------------
                                        #                I * Gain * Shunt + 250mV
                                        # DAC8_Value =  -------------------------
                                        #                       9.766mV
                                        # ----------------------------------------------------------------------------------------------
                                        mA2Dac8Val  => { gain => "mandatory" , shunt => "mandatory" },
                                    );

                                    $DramBlockWordConv_s = $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordConvMethod}{content};

                                    # ------------------------------------------------------------------------------------------
                                    # check if conversion method is known
                                    # ------------------------------------------------------------------------------------------
                                    if ( ! ( exists $ConversionParameter_h{$DramBlockWordConv_s} ) )
                                    {
                                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                                           "#                                                          \n". ### error
                                                           "# unknown conversion method for a dram variable            \n". ### error
                                                           "#                                                          \n". ### error
                                                           "# DevChSeq  :".$DevChSeq_s."                               \n". ### error
                                                           "# Block     :".$DramBlockAlias_s."                         \n". ### error
                                                           "# Offset    :".$DramBlockWordOffset_s."                    \n". ### error
                                                           "# Varname   :".$DramBlockWordName_s."                      \n". ### error
                                                           "#                                                          \n". ### error
                                                           "# wrong     :".$DramBlockWordConv_s."                      \n". ### error
                                                           "# allowed   :".join (" , ",sort keys %ConversionParameter_h)."\n". ### error
                                                           "#                                                          \n". ### error
                                                           "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                                           "# Module    :".$word_module_s."                            \n". ### error
                                                           "# File      :".$word_fileref_s."                           \n". ### error
                                                           "#                                                          \n"  ### error
                                                          )  ;                                                              ### error
                                    }

                                    # ------------------------------------------------------------------------------------------
                                    # collect conversion parameter which are given by configuration
                                    # ------------------------------------------------------------------------------------------
                                    my %ConfiguredParameter_h = ();

                                    if ( exists $currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordConvParameter} )
                                    {
                                        foreach my $currentDramBlockWordConvParameter_ph ( @{$currentDramBlockWord_ph->{rba_IoExtFscSrv_DramBlockWordConvParameter}})
                                        {
                                            my $ParameterName_s  = $currentDramBlockWordConvParameter_ph->{rba_IoExtFscSrv_DramBlockWordConvParameter__KEY}{content};

                                            if ( ! ( exists $currentDramBlockWordConvParameter_ph->{rba_IoExtFscSrv_DramBlockWordConvParameter__KEY} ) )
                                            {
                                                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()            \n". ### error
                                                                   "#                                                                    \n". ### error
                                                                   "# missing  : XML-Tag rba_IoExtFscSrv_DramBlockWordConvParameter__KEY \n". ### error
                                                                   "#                                                                    \n". ### error
                                                                   "# DevChSeq  :".$DevChSeq_s."                                         \n". ### error
                                                                   "# Block     :".$DramBlockAlias_s."                                   \n". ### error
                                                                   "# Offset    :".$DramBlockWordOffset_s."                              \n". ### error
                                                                   "# Varname   :".$DramBlockWordName_s."                                \n". ### error
                                                                   "#                                                                    \n". ### error
                                                                   "# CfgSet    : ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."               \n". ### error
                                                                   "# Module    :".$word_module_s."                                      \n". ### error
                                                                   "# File      :".$word_fileref_s."                                     \n". ### error
                                                                   "#                                                                    \n"  ### error
                                                                  )  ;                                                                        ### error
                                            }

                                            my $ParameterValue_s = $currentDramBlockWordConvParameter_ph->{rba_IoExtFscSrv_DramBlockWordConvParameterValue}{content};

                                            # store the configured parameter
                                            $ConfiguredParameter_h{$ParameterName_s} = $ParameterValue_s;
                                        }
                                    }

                                    # ------------------------------------------------------------------------------------------
                                    # check if all mandatory parameter are configured ( probably configured other parameter are ignored
                                    # ------------------------------------------------------------------------------------------
                                    foreach my $mandatory_param_s ( keys %{$ConversionParameter_h{$DramBlockWordConv_s}} )
                                    {
                                        # check if parameter is given by user
                                        if ( exists $ConfiguredParameter_h{$mandatory_param_s})
                                        {
                                            # copy checked parameter to internal data base
                                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{convpara}{$mandatory_param_s} = $ConfiguredParameter_h{$mandatory_param_s};
                                        }
                                        # check if parameter is provided by FscSrv
                                        elsif ( $ConversionParameter_h{$DramBlockWordConv_s}{$mandatory_param_s} ne "mandatory" )
                                        {
                                            # copy parameter from internal data
                                            $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{convpara}{$mandatory_param_s} = $ConversionParameter_h{$DramBlockWordConv_s}{$mandatory_param_s};
                                        }
                                        else
                                        {
                                            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                                               "#                                                          \n". ### error
                                                               "# missing parameter for convertion method :".$DramBlockWordConv_s."\n". ### error
                                                               "#                                                          \n". ### error
                                                               "# required   parameter : ".join(" , ", keys %{$ConversionParameter_h{$DramBlockWordConv_s}})."\n". ### error
                                                               "# configured parameter : ".join(" , ", keys %ConfiguredParameter_h)."  \n". ### error
                                                               "#                                                          \n". ### error
                                                               "# DevChSeq  :".$DevChSeq_s."                               \n". ### error
                                                               "# Block     :".$DramBlockAlias_s."                         \n". ### error
                                                               "# Offset    :".$DramBlockWordOffset_s."                    \n". ### error
                                                               "# Varname   :".$DramBlockWordName_s."                      \n". ### error
                                                               "#                                                          \n". ### error
                                                               "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                                               "# Module    :".$word_module_s."                            \n". ### error
                                                               "# File      :".$word_fileref_s."                           \n". ### error
                                                               "#                                                          \n"  ### error
                                                              )  ;                                                              ### error
                                        }

                                    }

                                }
                                else
                                {
                                    conf_process::Exit("# ERROR (rba_IoExtFscSrv_Dramblock.pm) - eval_Dramblock()  \n". ### error
                                                       "#                                                          \n". ### error
                                                       "#    missing information about the conversion from         \n". ### error
                                                       "#    physical value to internal dram value.                \n". ### error
                                                       "#                                                          \n". ### error
                                                       "#    Please configure                                      \n". ### error
                                                       "#        rba_IoExtFscSrv_DramBlockWordConvMethod           \n". ### error
                                                       "#        rba_IoExtFscSrv_DramBlockWordConvParameter        \n". ### error
                                                       "#        rba_IoExtFscSrv_DramBlockWordConvParameterValue   \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# DevChSeq  :".$DevChSeq_s."                               \n". ### error
                                                       "# Block     :".$DramBlockAlias_s."                         \n". ### error
                                                       "# Offset    :".$DramBlockWordOffset_s."                    \n". ### error
                                                       "#                                                          \n". ### error
                                                       "# CfgSet    :".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."      \n". ### error
                                                       "# Module    :".$word_module_s."                            \n". ### error
                                                       "# File      :".$word_fileref_s."                           \n". ### error
                                                       "#                                                          \n"  ### error
                                                      )  ;                                                              ### error
                                }

                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{name}        = $DramBlockWordName_s;
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{desc}       .= $DramBlockWordDesc_s;
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{inval}       = $DramBlockWordIntval_s;
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{phval}       = $DramBlockWordPhyval_s;
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{class}       = $DramBlockWordClass_s;
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{access}      = $DramBlockWordAccess_s;
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{conv}        = $DramBlockWordConv_s;
                                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{seq}{$seq_s} = $DramBlockWordDesc_s;

                                # add alias name for the dramword if configured
                                if ( "no_info" ne $DramBlockWordNameAlias_s )
                                {
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias} = $DramBlockWordNameAlias_s;
                                }

                                # update maximum word offset in the block
                                if ( $DramBlockWordOffset_s > $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{maxoffset} )
                                {
                                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{maxoffset} = $DramBlockWordOffset_s;
                                }

                            } # foreach my $currentDramBlockWord_ph (sort { $a->{rba_IoExtFscSrv_DramBlockWord__KEY}{content} cmp $b->{rba_IoExtFscSrv_DramBlockWord__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_DramBlockWord}})
                        } # if ( exists $currentDramBlock_ph->{rba_IoExtFscSrv_DramBlockWord} )

                    } # foreach my $currentDramBlock_ph (sort { $a->{rba_IoExtFscSrv_DramBlock__KEY}{content} cmp $b->{rba_IoExtFscSrv_DramBlock__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_DramBlock}})
                } # if ( exists $currentSeq_ph->{rba_IoExtFscSrv_DramBlock} )

            } # foreach my $currentSeq_ph (sort { $a->{rba_IoExtFscSrv_Seq__KEY}{content} cmp $b->{rba_IoExtFscSrv_Seq__KEY}{content} } @{$currentCfg_ph->{rba_IoExtFscSrv_Seq}})
        } # if ( exists($currentCfg_ph->{rba_IoExtFscSrv_Seq}) )

        #-------------------------------------------------------------------------------------------
        # increment the nbr of the configuration set
        #-------------------------------------------------------------------------------------------
        $CfgIdx_s++;
    } # foreach my $currentCfg_ph (sort { $a->{rba_IoExtFscSrv_ConfigSet__KEY}{content} cmp $b->{rba_IoExtFscSrv_ConfigSet__KEY}{content} } @{$ECUC_ph->{rba_IoExtFscSrv_ConfigSet}})

    # ------------------------------------------------------------------------------------------
    # locate the blocks in dram (per channel)
    # ------------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            my $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};

            foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}} )
            {
                my $absAddr = $Func_h{$type_s}{dramsizeperchannel} * ($ch_s-1); # start with the absolute start address of the channel dram
                my $relAddr = 0;                # start always with 0 inside the channel dram

                # loop sorted by max offset starting with smallest block
                foreach my $DramBlockAlias_s ( sort {    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$a}{maxoffset}
                                                     <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$b}{maxoffset}
                                                    }
                                               keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}}
                                             )
                {
                    # store the base addr of the block
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{absaddr} = $absAddr;
                    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{reladdr} = $relAddr;

                    # calculate start address for next block in dataram of the channel
                    $absAddr += $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{maxoffset} + 1 ;
                    $relAddr += $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{maxoffset} + 1 ;
                }
            }
        }
    }

    # ------------------------------------------------------------------------------------------
    # create define for m-code
    # ------------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}} )
            {
                my $ucode_s = "";

                foreach my $DramBlockAlias_s ( sort {    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$a}{absaddr}
                                                     <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$a}{absaddr}
                                                    }
                                               keys    %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}} )
                {
                    $ucode_s .= "***************************************************************************************************\n";
                    $ucode_s .= "*  DramBlock: ".$DramBlockAlias_s."                                                                \n";
                    $ucode_s .= "***************************************************************************************************\n";
                    $ucode_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMBASE_%-50s     %02Xh; \n",
                                        $DramBlockAlias_s,
                                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{reladdr}
                                       );
                    $ucode_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMSIZE_%-50s     %02Xh; \n",
                                        $DramBlockAlias_s,
                                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{maxoffset} + 1
                                       );
                    $ucode_s .= "\n* relative defines \n";
                    foreach my $DramBlockWordOffset_s ( sort { $a <=> $b } keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord} } )
                    {
                        if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias} )
                        {
                        $ucode_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_%-45s     %02Xh; \n",
                                            $DramBlockAlias_s."_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias},
                                            $DramBlockWordOffset_s
                                           );
                        }
                        $ucode_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_%-45s     %02Xh; \n",
                                            $DramBlockAlias_s."_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{name},
                                            $DramBlockWordOffset_s
                                           );
                    }
                    $ucode_s .= "\n* absolute defines \n";
                    foreach my $DramBlockWordOffset_s ( sort { $a <=> $b } keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord} } )
                    {
                        if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias} )
                        {
                        $ucode_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_%-45s     %02Xh; \n",
                                            $DramBlockAlias_s."_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias},
                                            $DramBlockWordOffset_s + $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{reladdr}
                                           );
                        }
                        $ucode_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_%-45s     %02Xh; \n",
                                            $DramBlockAlias_s."_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{name},
                                            $DramBlockWordOffset_s + $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{reladdr}
                                           );
                    }
                    $ucode_s .= "\n";
                }

                # add block defines to microcode leadin of the channel
                $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{microcode} .= $ucode_s;

            }
        }
    }

    # ------------------------------------------------------------------------------------------
    # create define for c-code
    # ------------------------------------------------------------------------------------------
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}} )
            {
                foreach my $DramBlockAlias_s ( sort {    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$a}{absaddr}
                                                     <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$a}{absaddr}
                                                    }
                                               keys    %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}} )
                {
                    $fileH_s .= "/**************************************************************************************************\n";
                    $fileH_s .= " *  DramBlock: [".$CfgIdx_s.$dev_s.$ch_s."][".$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt}."] ".$DramBlockAlias_s."\n";
                    $fileH_s .= " **************************************************************************************************\n";
                    $fileH_s .= " */\n";

                    $fileH_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMBASE_%-55s     0x%02X \n",
                                        $DramBlockAlias_s."_DEV".$dev_s."CH".$ch_s.$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt},
                                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{absaddr}
                                       );
                    $fileH_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMSIZE_%-55s     0x%02X \n",
                                        $DramBlockAlias_s."_DEV".$dev_s."CH".$ch_s.$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt},
                                        $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{maxoffset} + 1
                                       );

                    # ------------------------------------------------------------------------------------------
                    $fileH_s .= "\n/* relative defines */\n";
                    foreach my $DramBlockWordOffset_s ( sort { $a <=> $b } keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord} } )
                    {
                        if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias} )
                        {
                            # #define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_<block>_<word>_DEVxCHy_<config-extension> 0xff
                            $fileH_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_%-50s     0x%02X \n",
                                                $DramBlockAlias_s."_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias}.
                                                    "_DEV".$dev_s."CH".$ch_s.$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt},
                                                $DramBlockWordOffset_s
                                               );
                        }
                        # #define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_<block>_<word>_DEVxCHy_<config-extension> 0xff
                        $fileH_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMWORD_OFFS_%-50s     0x%02X \n",
                                            $DramBlockAlias_s."_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{name}.
                                                "_DEV".$dev_s."CH".$ch_s.$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt},
                                            $DramBlockWordOffset_s
                                           );
                    }
                    # ------------------------------------------------------------------------------------------
                    $fileH_s .= "\n/* absolute defines */\n";
                    foreach my $DramBlockWordOffset_s ( sort { $a <=> $b } keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord} } )
                    {
                        if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias} )
                        {
                            # #define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_<block>_<word>_DEVxCHy_<config-extension> 0xff
                            $fileH_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_%-50s     0x%02X \n",
                                                $DramBlockAlias_s."_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias}.
                                                    "_DEV".$dev_s."CH".$ch_s.$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt},
                                                $DramBlockWordOffset_s + $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{absaddr}
                                               );
                        }
                        # #define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_<block>_<word>_DEVxCHy_<config-extension> 0xff
                        $fileH_s .= sprintf("#define RBA_IOEXTFSCSRV_DRAMWORD_ADDR_%-50s     0x%02X \n",
                                            $DramBlockAlias_s."_".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{name}.
                                                "_DEV".$dev_s."CH".$ch_s.$DB_ph->{datCfg}{$CfgIdx_s}{CfgNameExt},
                                            $DramBlockWordOffset_s + $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{absaddr}
                                           );
                    }
                    $fileH_s .= "\n";
                }
            }
        }
    }

    #--------------------------------------------------------------------------------------------------#
    #                                                                                                  #
    #     RRRR  EEEEE PPPP   OOO  RRRR  TTTTT                                                          #
    #     R   R E     P   P O   O R   R   T                                                            #
    #     R   R E     P   P O   O R   R   T                                                            #
    #     RRRR  EEEE  PPPP  O   O RRRR    T                                                            #
    #     R R   E     P     O   O R R     T                                                            #
    #     R  R  E     P     O   O R  R    T                                                            #
    #     R   R EEEEE P      OOO  R   R   T                                                            #
    #                                                                                                  #
    #--------------------------------------------------------------------------------------------------#
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        $fileR_s             .= "+---------------------------------------------------------------------------------------------------------------------------------------\n".
                                "| DRAM Configuration                                                                                                                    \n".
                                "+---------------------------------------------------------------------------------------------------------------------------------------\n".
                                "| ConfigSet   : [".$CfgIdx_s."] ".$DB_ph->{datCfg}{$CfgIdx_s}{CfgName}."                                                                \n";

        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            my $type_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType};

            $fileR_s         .= "| +-------------------------------------------------------------------------------------------------------------------------------------\n".
                                "| | Device    : [".$dev_s."] Fsc_".$dev_s."                                                                                             \n".
                                "| | Devicetype: [".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devType}."] ".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{devName}."     \n";

            foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}} )
            {
                $fileR_s     .= "| | +-----------------------------------------------------------------------------------------------------------------------------------\n".
                                "| | | Channel : [".$ch_s."]                                                                                                             \n".
                                "| | | DRAMsize: [".($Func_h{$type_s}{dramsizeperchannel})."]                                                                            \n".
                                "| | | DRAMused: [tbd]                                                                                                                   \n";

                foreach my $DramBlockAlias_s ( sort {    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$a}{absaddr}
                                                     <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$b}{absaddr}
                                                    }
                                               keys    %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}} )
                {
                    my $blkBaseAddr    = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{reladdr};
                    my $blkabsBaseAddr = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{absaddr};

                    $fileR_s .= "| | | +--------------------------------------------------------------------------------------------------------------------------------------\n".
                                "| | | | Block : [".$DramBlockAlias_s."]                                                                                                      \n".
                                "| | | | base  : [".$blkBaseAddr."] - relative to the dram of the channel                                                                     \n".
                                "| | | | base  : [".$blkabsBaseAddr."] - absolute to the chip dram start                                                                      \n".
                                "| | | | size  : [".($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{maxoffset}+1)."] %".(($Func_h{$type_s}{dramsizeperchannel})*($DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{maxoffset}+1)/100)."\n".
                                "| | | | desc  : ".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{desc}."                         \n".
                                "| | | +----+----+----------+------+------+------------------------+------+----------------+----------------+---------------------------------\n".
                                "| | | |  Addr   | class    |r-cmd |w-cmd | Variablename           |value | phy val        | conversion     | description                     \n".
                                "| | | |abs |rel |          |      |      |                        |      |                |                |                                 \n".
                                "| | | +----+----+----------+------+------+------------------------+------+----------------+----------------+---------------------------------\n";

                    foreach my $DramBlockWordOffset_s ( sort { $a <=> $b } keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord} } )
                    {
                        if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s} )
                        {
                            my $absaddr = $DramBlockWordOffset_s + $blkabsBaseAddr;
                            if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias} )
                            {
                                $fileR_s .= "| | | ";
                                $fileR_s .= sprintf("|0x%02X", $absaddr);
                                $fileR_s .= sprintf("|0x%02X", $DramBlockWordOffset_s);
                                $fileR_s .= "|          ";
                                $fileR_s .= sprintf("|0x%04X", ($absaddr<<5)+0x8001);
                                $fileR_s .= sprintf("|0x%04X", ($absaddr<<5)+1);
                                $fileR_s .= sprintf("|%-24s"   , $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{namealias});
                                $fileR_s .= "\n";
                            }
                            $fileR_s .= "| | | ";
                            $fileR_s .= sprintf("|0x%02X"  , $absaddr);
                            $fileR_s .= sprintf("|0x%02X"  , $DramBlockWordOffset_s);
                            $fileR_s .= sprintf("|%10s"    , $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{class});
                            $fileR_s .= sprintf("|0x%04X"  , ($absaddr<<5)+0x8001);
                            $fileR_s .= sprintf("|0x%04X"  , ($absaddr<<5)+1);
                            $fileR_s .= sprintf("|%-24s"   , $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{name});
                            $fileR_s .= sprintf("|0x%04X"  , $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{inval});
                            $fileR_s .= sprintf("|%16s"    , $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{phval});
                            $fileR_s .= sprintf("|%16s"    , $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{conv});
                            $fileR_s .= sprintf("|%20s"    , $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{desc});
                            $fileR_s .= "\n";
                        }
                        else
                        {
                            my $absaddr = $DramBlockWordOffset_s + $blkabsBaseAddr;
                            $fileR_s .= "| | | |".sprintf("0x%02X", $absaddr)."|          |".sprintf("0x%04X", ($absaddr<<5)+0x8001)."|".sprintf("0x%04X", ($absaddr<<5)+1);
                            $fileR_s .= "| no info \n";
                       }
                    }
                    $fileR_s .= "| | | +----+----+----------+------+------+------------------------+------+----------------+----------------+---------------------------------\n";
                }
                $fileR_s     .= "| | +-----------------------------------------------------------------------------------------------------------------------------------\n";
            }
            $fileR_s         .= "| +-------------------------------------------------------------------------------------------------------------------------------------\n";
        }
        $fileR_s             .= "+---------------------------------------------------------------------------------------------------------------------------------------\n\n";
    }

    #-----------------------------------------------------------------------------------------------------------------#
    #                                                                                                                 #
    #     X   X M   M L            FFFFF  III L     EEEEE                                                             #
    #     X   X MM MM L            F       I  L     E                                                                 #
    #      X X  M M M L            F       I  L     E                                                                 #
    #       X   M   M L      ===   FFFF    I  L     EEEE                                                              #
    #      X X  M   M L            F       I  L     E                                                                 #
    #     X   X M   M L            F       I  L     E                                                                 #
    #     X   X M   M LLLLL        F      III LLLLL EEEEE                                                             #
    #                                                                                                                 #
    #-----------------------------------------------------------------------------------------------------------------#
    foreach my $CfgIdx_s ( sort keys %{$DB_ph->{datCfg}} )
    {
        my $fileX_s  = "        <DRAM-VALUES>\n";

        foreach my $dev_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}} )
        {
            foreach my $ch_s ( sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}} )
            {
                foreach my $DramBlockAlias_s ( sort {    $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$a}{reladdr}
                                                     <=> $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$b}{reladdr}
                                                    } keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}} )
                {
                    my $blkBaseAddr    = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{reladdr};
                    my $blkabsBaseAddr = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{absaddr};

                    foreach my $DramBlockWordOffset_s ( sort { $a <=> $b } keys %{ $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord} } )
                    {
                        my $absaddr = $DramBlockWordOffset_s + $blkabsBaseAddr;
                        $fileX_s .= "            <DRAM name=\"DRAM_dev".$dev_s."_".sprintf("0x%02X",$absaddr)."\">\n";
                        $fileX_s .= "                <NAME>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{name}."</NAME>\n";
                        $fileX_s .= "                <DEVICE>".$dev_s."</DEVICE>\n";
                        $fileX_s .= "                <CHANNEL>".$ch_s."</CHANNEL>\n";

                        my $seqlist_s .= join("," , sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{seq}} );
                        $fileX_s .= "                <SEQUENCER>".$seqlist_s."</SEQUENCER>\n";

                        my $assosignallist_s = "";
                        foreach my $seq_s (sort keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{seq}})
                        {
                            my $currentassosignal_s = $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{assosignal};
                            if ($assosignallist_s !~ m/$currentassosignal_s/)
                            {
                                $assosignallist_s .= ",".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datSeq}{$seq_s}{assosignal};
                            }
                        }
                        # remove leading comma because of the elegancy
                        $assosignallist_s =~ s/^,//s;
                        $fileX_s .= "                <OWNER>".$assosignallist_s."</OWNER>\n";

                        $fileX_s .= "                <ADDRESS>".sprintf("0x%04X",$absaddr)."</ADDRESS>\n";
                        $fileX_s .= "                <ACCESS>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{access}."</ACCESS>\n";
                        $fileX_s .= "                <CLASSIFICATION>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{class}."</CLASSIFICATION>\n";
                        $fileX_s .= "                <DESCRIPTION>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{desc}."</DESCRIPTION>\n";
                        $fileX_s .= "                <INIT_VALUE>".sprintf("0x%04X",$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{inval})."</INIT_VALUE>\n";
                        $fileX_s .= "                <PHY_VALUE>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{phval}."</PHY_VALUE>\n";
                        $fileX_s .= "                <CONVERSION>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{conv}."</CONVERSION>\n";

                        if ( exists $DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{convpara} )
                        {
                            foreach my $conversrion_parameter_s ( keys %{$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{convpara}} )
                            {
                                $fileX_s .= "                <CONVERSION_PARAM name=\"".$conversrion_parameter_s."\">\n";
                                $fileX_s .= "                    <PHY_VALUE>".$DB_ph->{datCfg}{$CfgIdx_s}{datDev}{$dev_s}{datCh}{$ch_s}{datDramblock}{$DramBlockAlias_s}{datDramblockWord}{$DramBlockWordOffset_s}{convpara}{$conversrion_parameter_s}."</PHY_VALUE>\n";
                                $fileX_s .= "                </CONVERSION_PARAM>\n";
                            }
                        }

                        $fileX_s .= "            </DRAM>\n";
                    }
                }
            }
        }
        # close xml block
        $fileX_s .= "        </DRAM-VALUES>  \n";

        # store the xml part per configset - file will be generated later on in rba_IoExtFscSrv_EcucProc.pm
        $DB_ph->{datCfg}{$CfgIdx_s}{xmldram} = $fileX_s;

    }

    return($fileC_s."\n", $fileH_s."\n", $danger_s.$fileR_s);
}
#---------------------------------------------------------------------------------------------------
# END eval_Dramblock
#---------------------------------------------------------------------------------------------------

