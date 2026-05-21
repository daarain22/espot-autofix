#! /usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtFscDcdc_Forward;

use conf_process;
use strict;
use warnings;
use Data::Dumper;


my %rba_IoExtFscDcdc_FwdMap =
  (
    rba_IoExtFscSrv =>
      {
         MethodNbr                          => 'rba_IoExtFscSrv_MethodNbr',
         MethodBufName                      => 'rba_IoExtFscSrv_MethodBufName',
         MethodBufFile                      => 'rba_IoExtFscSrv_MethodBufFile',
         MethodDesc                         => 'rba_IoExtFscSrv_MethodDesc',
         BlockSize                          => 'rba_IoExtFscSrv_BlockSize',
         BlockInst                          => 'rba_IoExtFscSrv_BlockInst',
         BlockDesc                          => 'rba_IoExtFscSrv_BlockDesc',
         CodeDesc                           => 'rba_IoExtFscSrv_CodeDesc',
         CodeEntry                          => 'rba_IoExtFscSrv_CodeEntry',
         CodeString                         => 'rba_IoExtFscSrv_CodeString',
         CodeDefine                         => 'rba_IoExtFscSrv_CodeDefine',
         CodeDefineAction                   => 'rba_IoExtFscSrv_CodeDefineAction',
         CodeDefineValue                    => 'rba_IoExtFscSrv_CodeDefineValue',
         DramClass                          => 'rba_IoExtFscSrv_DramClass',
         DramDesc                           => 'rba_IoExtFscSrv_DramDesc',
         DramPhyVal                         => 'rba_IoExtFscSrv_DramPhyVal',
         DramRegVal                         => 'rba_IoExtFscSrv_DramRegVal',
         FlagDesc                           => 'rba_IoExtFscSrv_FlagDesc',
         FlagDir                            => 'rba_IoExtFscSrv_FlagDir',
         FlagNum                            => 'rba_IoExtFscSrv_FlagNum',
         FlagSrc                            => 'rba_IoExtFscSrv_FlagSrc',
         FlagType                           => 'rba_IoExtFscSrv_FlagType',
         FlagPolarity                       => 'rba_IoExtFscSrv_FlagPolarity',
         FlagName                           => 'rba_IoExtFscSrv_FlagName',
         IntFile                            => 'rba_IoExtFscSrv_IntFile',
         IntFunc                            => 'rba_IoExtFscSrv_IntFunc',
         DriverDisDrvEn                     => 'rba_IoExtFscSrv_DriverDrvEnSensitivity',
         DriverSlewRising                   => 'rba_IoExtFscSrv_DriverSlewRising',
         DriverSlewFalling                  => 'rba_IoExtFscSrv_DriverSlewFalling',
         DriverRouting                      => 'rba_IoExtFscSrv_DriverRouting',
         DriverInvert                       => 'rba_IoExtFscSrv_DriverInvert',
         DriverComparatorVds                => 'rba_IoExtFscSrv_DriverComparatorVds',
         DriverDcdcFdbk                     => 'rba_IoExtFscSrv_DriverDcdcFdbk',
         DriverTimeoutVds                   => 'rba_IoExtFscSrv_DriverTimeoutVds',
         DriverThresholdVds                 => 'rba_IoExtFscSrv_DriverThresholdVds',
         DriverRoutingAlternative           => 'rba_IoExtFscSrv_DriverRoutingAlternative',
         DriverRoutingAlternativeVal        => 'rba_IoExtFscSrv_DriverRoutingAlternativeVal',
         DriverSlewrateAlternative          => 'rba_IoExtFscSrv_DriverSlewrateAlternative',
         DriverSlewFallingAlternativeVal    => 'rba_IoExtFscSrv_DriverSlewFallingAlternativeVal',
         DriverSlewRisingAlternativeVal     => 'rba_IoExtFscSrv_DriverSlewRisingAlternativeVal',
         BoostCompFilterLen                 => 'rba_IoExtFscSrv_BoostCompFilterLen',
         BoostCompFilterType                => 'rba_IoExtFscSrv_BoostCompFilterType',
         CurrCompValue                      => 'rba_IoExtFscSrv_CurrCompValue',
         CurrCompFilterLen                  => 'rba_IoExtFscSrv_CurrCompFilterLen',
         CurrCompFilterType                 => 'rba_IoExtFscSrv_CurrCompFilterType',
         CurrCompFilterGain                 => 'rba_IoExtFscSrv_CurrCompGain',
         CurrCompFilterResistance           => 'rba_IoExtFscSrv_CurrCompResistance',
         Seq                                => 'rba_IoExtFscSrv_Seq',
         Dev                                => 'rba_IoExtFscSrv_Dev',
         CommonLeadin                       => 'rba_IoExtFscSrv_CommonLeadin',
         Signal                             => 'rba_IoExtFscSrv_Signal',
         DramBlockWordConvMethod            => 'rba_IoExtFscSrv_DramBlockWordConvMethod',
         DramBlockWordConvParameter         => 'rba_IoExtFscSrv_DramBlockWordConvParameter',
         DramBlockWordConvParameterValue    => 'rba_IoExtFscSrv_DramBlockWordConvParameterValue',
      },
    rba_IoSigFsc =>
      {
         Subcmp                        => 'rba_IoSigFsc_Subcmp',
         Define                        => 'rba_IoSigFsc_Define',
         DefineAlias                   => 'rba_IoSigFsc_DefineAlias',
         Signal                        => 'rba_IoSigFsc_Signal',
         SignalAlias                   => 'rba_IoSigFsc_SignalAlias',
         SignalType                    => 'rba_IoSigFsc_SignalType',
      },
  );


########################################################################################################################
#
# FwdDiag
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdDiag
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  my $devchseq_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{DevChSeq};
  $devchseq_s =~ m/DEV(\d+)/;
  my $dev_s   =  $1;

  push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s]{rba_IoExtFscSrv_Diag}}, {(
                       FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                       Module  => $loDb_ph->{COMP_CC},
                       content => $loDb_ph->{COMP_USHO}.$dev_s."_CERR",
                      )};
}

########################################################################################################################
#
# FwdMethod
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#          [3]  Current Method
#
########################################################################################################################
sub FwdMethod
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];
  my $loMethod_s     = $_[3];

  foreach my $Dir_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$loMethod_s}{Dir}} )
  {
    push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s]{rba_IoExtFscSrv_Method}} , {(
                            FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                            Module  => $loDb_ph->{COMP_CC},
                            rba_IoExtFscSrv_Method__KEY   => {content => uc($loDb_ph->{COMP_USHO}.'_D'.$loUnitIdx_s."_".$Dir_s."_".$loMethod_s)},
                            rba_IoExtFscSrv_MethodDir     => {content => $Dir_s},
                            rba_IoExtFscSrv_MethodNbr     => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$loMethod_s}{Dir}{$Dir_s}{Nbr}},
                            rba_IoExtFscSrv_MethodBufName => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$loMethod_s}{Dir}{$Dir_s}{BufName}},
                            rba_IoExtFscSrv_MethodBufFile => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$loMethod_s}{Dir}{$Dir_s}{BufFile}},
                            rba_IoExtFscSrv_MethodDesc    => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Method}{$loMethod_s}{Dir}{$Dir_s}{Desc}},
                         )};
  }
}

########################################################################################################################
#
# FwdCode
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdCode
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  foreach my $code_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}})
  {
    my $tmp_ph = {(
                     FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                     Module  => $loDb_ph->{COMP_CC},
                     rba_IoExtFscSrv_Code__KEY => {content => $code_s }
                 )};

    foreach my $loFwdKey_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{$code_s}})
    {
      $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{$loFwdKey_s}} = {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Code}{$code_s}{$loFwdKey_s}};
    }

    foreach my $codeDefine_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CodeDefine}})
    {
      my $tmpDefine_ph = {(
                 FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                 Module  => $loDb_ph->{COMP_CC},
                 rba_IoExtFscSrv_CodeDefine__KEY => {content => $codeDefine_s }
             )};
      foreach my $loFwdKey_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CodeDefine}{$codeDefine_s}})
      {
        $tmpDefine_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{$loFwdKey_s}} = {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CodeDefine}{$codeDefine_s}{$loFwdKey_s}};
      }

      push @{$tmp_ph->{rba_IoExtFscSrv_CodeDefine}} , $tmpDefine_ph;
    }

    push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s]{rba_IoExtFscSrv_Code}} , $tmp_ph;
  }
}

########################################################################################################################
#
# FwdDramBlock
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdDramBlock
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  my $loDramBlock_ph = {
                        rba_IoExtFscSrv_DramBlock__KEY => { content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Block}{Name} },
                        rba_IoExtFscSrv_DramBlockDesc  => { content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Block}{Desc} },
                        rba_IoExtFscSrv_DramBlockWord => [],
                       };

  my $idx_s = 0;
  foreach my $name_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}})
  {
    my $tmp_ph = {(
                         FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                         Module  => $loDb_ph->{COMP_CC},
                         rba_IoExtFscSrv_DramBlockWord__KEY      => {content => 'o_'.$idx_s },  #key = dram-offset
                         rba_IoExtFscSrv_DramBlockWordClass      => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$name_s}{Class}},
                         rba_IoExtFscSrv_DramBlockWordConvMethod => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$name_s}{Conv}},
                         rba_IoExtFscSrv_DramBlockWordDesc       => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$name_s}{Desc}},
                         rba_IoExtFscSrv_DramBlockWordName       => {content => $name_s},
                         rba_IoExtFscSrv_DramBlockWordPhyVal     => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$name_s}{PhyVal}},
                         rba_IoExtFscSrv_DramBlockWordIntVal     => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$name_s}{RegVal}},
                  )};
    
    foreach my $para_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$name_s}{Para}})
    {
      my $tmpPara_ph = {(
                         rba_IoExtFscSrv_DramBlockWordConvParameter__KEY      => {content => $para_s },
                         rba_IoExtFscSrv_DramBlockWordConvParameterValue      => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Dram}{$name_s}{Para}{$para_s}},
                        )};
      push @{$tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{DramBlockWordConvParameter}}}, $tmpPara_ph;
    }

    push @{$loDramBlock_ph->{rba_IoExtFscSrv_DramBlockWord}} , $tmp_ph;
    $idx_s++;
  }

  push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s]{rba_IoExtFscSrv_DramBlock}}, $loDramBlock_ph;
}

########################################################################################################################
#
# FwdFlag
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdFlag
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  foreach my $flag_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}})
  {
    my $tmp_ph = {(
                    FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                    Module  => $loDb_ph->{COMP_CC},
                    rba_IoExtFscSrv_Flag__KEY => {content => $flag_s }
                 )};

    foreach my $loFwdKey_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}})
    {
      $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{$loFwdKey_s}} = {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Flag}{$flag_s}{$loFwdKey_s}};
    }

    push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s]{rba_IoExtFscSrv_Flag}} , $tmp_ph;
  }
}

########################################################################################################################
#
# FwdInt
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdInt
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  foreach my $int_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}})
  {
    my $tmp_ph = {(
                     FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                     Module  => $loDb_ph->{COMP_CC},
                     rba_IoExtFscSrv_Int__KEY => {content => $int_s },
                 )};

    foreach my $loFwdKey_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$int_s}})
    {
      $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{$loFwdKey_s}} = {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Interrupt}{$int_s}{$loFwdKey_s}};
    }

    push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s]{Interrupt}} , $tmp_ph;
  }
}

########################################################################################################################
#
# FwdDriver
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdDriver
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  foreach my $loDriver_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}})
  {
    my $tmp_ph = {(
                    FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                    Module  => $loDb_ph->{COMP_CC},
                    rba_IoExtFscSrv_Driver__KEY => {content => $loDriver_s },
                    rba_IoExtFscSrv_DriverRouting  => {content => $loDb_ph->{CONST}{DriverRouting}},
                    rba_IoExtFscSrv_DriverInvert   => {content => $loDb_ph->{CONST}{DriverInvert}}
                 )};

    foreach my $loFwdKey_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{$loDriver_s}})
    {
      $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{$loFwdKey_s}} = {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Driver}{$loDriver_s}{$loFwdKey_s}};
    }
    
    foreach my $loAltDrv_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltDriver}{$loDriver_s}})
    {
      my $tmpAltDrv_ph = {(
                           rba_IoExtFscSrv_DriverRoutingAlternative__KEY      => {content => $loAltDrv_s },
                           rba_IoExtFscSrv_DriverRoutingAlternativeVal        => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltDriver}{$loDriver_s}{$loAltDrv_s}},
                         )};
      push @{$tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{DriverRoutingAlternative}}}, $tmpAltDrv_ph;
    }

    foreach my $loAltSlew_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltSlewrate}{$loDriver_s}})
    {
      my $tmpAltSlew_ph = {(
                           rba_IoExtFscSrv_DriverSlewrateAlternative__KEY      => {content => $loAltSlew_s },
                           rba_IoExtFscSrv_DriverSlewRisingAlternativeVal      => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltSlewrate}{$loDriver_s}{$loAltSlew_s}{Rising}},
                           rba_IoExtFscSrv_DriverSlewFallingAlternativeVal     => {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{AltSlewrate}{$loDriver_s}{$loAltSlew_s}{Falling}},
                         )};
      push @{$tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{DriverSlewrateAlternative}}}, $tmpAltSlew_ph;
    }

    push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s]{rba_IoExtFscSrv_Driver}} , $tmp_ph;
  }
}

########################################################################################################################
#
# FwdBoostComp
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdBoostComp
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  foreach my $loBoostComp_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{BoostComp}})
  {
    my $tmp_ph = {(
                    FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                    Module  => $loDb_ph->{COMP_CC},
                    rba_IoExtFscSrv_BoostComp__KEY => {content => $loBoostComp_s }
                 )};

    foreach my $loFwdKey_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{BoostComp}{$loBoostComp_s}})
    {
      $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{$loFwdKey_s}} = {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{BoostComp}{$loBoostComp_s}{$loFwdKey_s}};
    }

    push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s]{rba_IoExtFscSrv_BoostComp}} , $tmp_ph;
  }
}

########################################################################################################################
#
# FwdCurrComp
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdCurrComp
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  foreach my $loCurrComp_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}})
  {
    my $tmp_ph = {(
                    FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                    Module  => $loDb_ph->{COMP_CC},
                    rba_IoExtFscSrv_CurrComp__KEY => {content => $loCurrComp_s }
                 )};

    foreach my $loFwdKey_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loCurrComp_s}})
    {
      $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{$loFwdKey_s}} = {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loCurrComp_s}{$loFwdKey_s}};
    }

    push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s]{rba_IoExtFscSrv_CurrComp}} , $tmp_ph;
  }
}


########################################################################################################################
#
# FwdCurrCompInjS
#
# This routine prepares data to be pushed to rba_IoExtFscSrv for rba_IoExtFscInjs to avoid bidirectional pushes between
# rba_IoExtFscDcdc and rba_IoExtFscInjS
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#          [3]  Injection sequencer
#
########################################################################################################################
sub FwdCurrCompInjs
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];
  my $loInjSeq_s     = $_[3];

  # Add sequencer information for rba_IoExtFscInjs forwarding
  # Note: Index format is different to normal dcdc unit indexing so information is added to
  #       its own element and later on appended to the overall forwarding information to avoid
  #       overwritten elements.
  push (@{$loDb_ph->{Fwd4Injs}[$loCfgIdx_s]{Seq}},
  {
    FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
    Module  => $loDb_ph->{COMP_CC},
    rba_IoExtFscSrv_Seq__KEY        => {content => $loInjSeq_s },
  });

  my $loSeqId_s = (scalar @{$loDb_ph->{Fwd4Injs}[$loCfgIdx_s]{Seq}}) - 1;

  foreach my $loCurrComp_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}})
  {
    my $tmp_ph = {(
                    FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                    Module  => $loDb_ph->{COMP_CC},
                    rba_IoExtFscSrv_CurrComp__KEY => {content => $loCurrComp_s }
                 )};

    foreach my $loFwdKey_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loCurrComp_s}})
    {
      $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{$loFwdKey_s}} = {content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrentComp}{$loCurrComp_s}{$loFwdKey_s}};
    }

    push @{$loDb_ph->{Fwd4Injs}[$loCfgIdx_s]{Seq}[$loSeqId_s]{rba_IoExtFscSrv_CurrComp}} , $tmp_ph;
  }
}

########################################################################################################################
#
# FwdInterface
#
# This routine prepares the interface data to be pushed to rba_IoSigFsc
#
# \param   [0]  Pointer to database
#
########################################################################################################################
sub FwdInterface
{
  my $loDb_ph  = $_[0];

  foreach my $loSignal_s (sort keys %{$loDb_ph->{Interfaces}})
  {
    my $tmp_ph = {(
                    FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                    Module  => $loDb_ph->{COMP_CC},
                    $rba_IoExtFscDcdc_FwdMap{rba_IoSigFsc}{Signal}.'__KEY'        => {content => $loSignal_s },
                 )};
    foreach my $loItfFct_s (sort keys %{$loDb_ph->{Interfaces}{$loSignal_s}{SignalType}})
    {
      push @{$tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoSigFsc}{SignalType}}} , {content => $loItfFct_s};
    }
    
    $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoSigFsc}{SignalAlias}} = {content => $loDb_ph->{Interfaces}{$loSignal_s}{SignalAlias}};
    
    push @{$loDb_ph->{Fwd2IoSigFsc}{Signal}} , $tmp_ph;
  }
}

########################################################################################################################
#
# FwdCommonLeadin
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdCommonLeadin
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  foreach my $loDefine_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CommonLeadin}})
  {
    push @{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{CommonLeadin}}, {(content => $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CommonLeadin}{$loDefine_s})};
  }
}

########################################################################################################################
#
# FwdDevSeq
#
# This routine prepares data to be pushed to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#          [2]  Index of current unit
#
########################################################################################################################
sub FwdDevSeq
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];
  my $loUnitIdx_s    = $_[2];

  my $devchseq_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{DevChSeq};
  $devchseq_s =~ m/DEV(\d+)/;
  my $dev_s   =  $1;

  $loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Dev}[$loUnitIdx_s] =
    {
      FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
      Module                     => $loDb_ph->{COMP_CC},
      rba_IoExtFscSrv_Dev__KEY   => {content => "DEV".$dev_s}
    };

  if ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "SLAVE")
  {
    $loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s] =
    {
      FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
      Module  => $loDb_ph->{COMP_CC},
      rba_IoExtFscSrv_Seq__KEY        => {content => $devchseq_s },
      rba_IoExtFscSrv_DacOffCompPre   => {content => $loDb_ph->{CONST}{DacOffCompPre}},
      rba_IoExtFscSrv_DacSettlingTime => {content => $loDb_ph->{CONST}{DacSettlingTime}},
      rba_IoExtFscSrv_Signal          => {content => $loDb_ph->{COMP_USHO}.$loUnitIdx_s},
    };
  }
  else
  {
    $loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{Seq}[$loUnitIdx_s] =
    {
      FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
      Module  => $loDb_ph->{COMP_CC},
      rba_IoExtFscSrv_Seq__KEY        => {content => $devchseq_s },
      rba_IoExtFscSrv_RegControlSplit => {content => $loDb_ph->{CONST}{RegControlSplit}},
      rba_IoExtFscSrv_SmartStart      => {content => $loDb_ph->{CONST}{SmartStart}},
      rba_IoExtFscSrv_DacOffCompPre   => {content => $loDb_ph->{CONST}{DacOffCompPre}},
      rba_IoExtFscSrv_DacSettlingTime => {content => $loDb_ph->{CONST}{DacSettlingTime}},
      rba_IoExtFscSrv_Cnt3Pre         => {content => $loDb_ph->{CONST}{Cnt3Pre}},
      rba_IoExtFscSrv_Cnt4Pre         => {content => $loDb_ph->{CONST}{Cnt4Pre}},
      rba_IoExtFscSrv_RegStatusReset  => {content => $loDb_ph->{CONST}{RegStatusReset}},
      rba_IoExtFscSrv_Signal          => {content => $loDb_ph->{COMP_USHO}.$loUnitIdx_s},
    };
  }
}

########################################################################################################################
#
# PushToSrv
#
# This routine forwards data to the FscSrv
#
# \param   [0]  Pointer to database
#          [1]  Pointer to global report hash
#          [2]  Index of current configuration set
#
########################################################################################################################
sub PushToSrv
{
  my $loDb_ph  = $_[0];
  my $loReport_ph    = $_[1];
  my $loCfgIdx_s     = $_[2];

  #---------------------------------------------------------------------------------------------------------------------
  # Push all data of the config set to the FscSrv module
  #---------------------------------------------------------------------------------------------------------------------

  my $tmp_ph = {(
                   FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                   Module  => $loDb_ph->{COMP_CC},
                   rba_IoExtFscSrv_ConfigSet__KEY => {content => "rba_IoExtFscSrv_ConfigSet".
                     $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{extension}}
                )};

  foreach my $loFwdKey_s (sort keys %{$loDb_ph->{Fwd2Srv}[$loCfgIdx_s]})
  {
    $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoExtFscSrv}{$loFwdKey_s}} = $loDb_ph->{Fwd2Srv}[$loCfgIdx_s]{$loFwdKey_s};
  }

  conf_process::Push( "rba_IoExtFscSrv",
                     ["rba_IoExtFscSrv"],
                     {( rba_IoExtFscSrv__KEY       => {content => "rba_IoExtFscSrv"},
                        rba_IoExtFscSrv_ConfigSet  => $tmp_ph,
                     )},
                     "/RB/RBA/rba_IoExtFscSrv/EcucModuleDefs"
                    );
  rba_IoExtFscDcdc_Library::ReportPushInfo($loDb_ph, $loReport_ph, $loCfgIdx_s);
}

########################################################################################################################
#
# PushToIoSigFsc
#
# This routine forwards data to the IoSigFsc
#
# \param   [0]  Pointer to database
#          [1]  Pointer to global report hash
#
########################################################################################################################
sub PushToIoSigFsc
{
  my $loDb_ph  = $_[0];
  my $loReport_ph    = $_[1];

  #---------------------------------------------------------------------------------------------------------------------
  # Push all data of the config set to the IoSigFsc module
  #---------------------------------------------------------------------------------------------------------------------

  my $tmp_ph = {(
                   FileRef => $loDb_ph->{COMP_CC}.'_Forward.pm',
                   Module  => $loDb_ph->{COMP_CC},
                   $rba_IoExtFscDcdc_FwdMap{rba_IoSigFsc}{Subcmp}.'__KEY' => {content => "rba_IoExtFscDcdc"}
                )};

  foreach my $loFwdKey_s (sort keys %{$loDb_ph->{Fwd2IoSigFsc}})
  {
    $tmp_ph->{$rba_IoExtFscDcdc_FwdMap{rba_IoSigFsc}{$loFwdKey_s}} = $loDb_ph->{Fwd2IoSigFsc}{$loFwdKey_s};
  }

  conf_process::Push( "rba_IoSigFsc",
                     ["rba_IoSigFsc"],
                     {( rba_IoSigFsc__KEY                                => {content => "rba_IoSigFsc"},
                        $rba_IoExtFscDcdc_FwdMap{rba_IoSigFsc}{Subcmp}   => $tmp_ph,
                     )},
                     "/RB/RBA/rba_IoSigFsc/EcucModuleDefs"
                    );
}

#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
  return(1);
}

