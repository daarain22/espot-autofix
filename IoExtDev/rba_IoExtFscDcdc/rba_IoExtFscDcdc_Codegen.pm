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

package rba_IoExtFscDcdc_Codegen;

use conf_process;
use strict;
use warnings;
use Data::Dumper;


########################################################################################################################
#
# CodegenGeneral
#
# This routine generates the general code which is not unit, post build variant or parameter dependent
#
# \param   [0]  Pointer to database
#
########################################################################################################################
sub CodegenGeneral
{
  my $loDb_ph  = $_[0];

  # Codegeneration is only done if at lease one unit exists
  if ($loDb_ph->{maxAllUnit} != -1)
  {
    $loDb_ph->{cCode}{DIV_NUM_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_NUM_PB", $loDb_ph->{nbrConfigSets}.'u');
    $loDb_ph->{cCode}{DIV_NUM_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_ALL_NUM_UNIT", eval($loDb_ph->{maxAllUnit} + 1));

    $loDb_ph->{cCode}{GENERAL_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_ACTIVE", "");

    # development error detection defines
    if ($loDb_ph->{CfgSetIndep}{devErrorDetect} eq "true")
    {
      $loDb_ph->{cCode}{GENERAL_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT", "STD_ON");
    }
    else
    {
      $loDb_ph->{cCode}{GENERAL_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT", "STD_OFF");
    }

    # version info api defines
    if ($loDb_ph->{CfgSetIndep}{versionInfoApi} eq "true")
    {
      $loDb_ph->{cCode}{GENERAL_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_CFG_VERSION_INFO_API", "STD_ON");
    }
    else
    {
      $loDb_ph->{cCode}{GENERAL_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_CFG_VERSION_INFO_API", "STD_OFF");
    }

    # Includes for callback functions
    $loDb_ph->{cCode}{CBKINCLUDES_C} = "";
    foreach my $cbkInclude_s (sort keys %{$loDb_ph->{CfgSetIndep}{callbackIncludes}})
    {
      $loDb_ph->{cCode}{CBKINCLUDES_C} = "#include \"$cbkInclude_s\"";
    }

    # Print the minimized method offsets
    foreach my $DramOff_s (sort keys %{$loDb_ph->{AdrOffs}})
    {
      $loDb_ph->{cCode}{METHOD_H} .= CodegenDefines($DramOff_s, $loDb_ph->{AdrOffs}{$DramOff_s}{Addr});
    }
  }
}

########################################################################################################################
#
# CodegenUnitMethods
#
# This routine generates the general code which is not unit, post build variant or parameter dependent
#
# \param   [0]  Pointer to database
#          [1]  Pointer global parameters
#
########################################################################################################################
sub CodegenUnitMethods
{
  my $loDb_ph  = $_[0];

  foreach my $loUnitIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSetIndep}{basicMastUnits}})
  {
    # Generate for each unit a structure containing the method names of the rba_IoExtFscSrv methods and the callback functions for get, set and diagnosis
    $loDb_ph->{cCode}{UNIT_METHOD_H} .=
      "extern CONST(rba_IoExtFscDcdc_UnitMethod_tst, RBA_IOEXTFSCDCDC_CONST) ".
      "rba_IoExtFscDcdc_D".$loUnitIdx_s."_UnitMethod_cst;\n";
    $loDb_ph->{cCode}{UNIT_METHOD_C} .=
      "CONST(rba_IoExtFscDcdc_UnitMethod_tst, RBA_IOEXTFSCDCDC_CONST) ".
      "rba_IoExtFscDcdc_D".$loUnitIdx_s."_UnitMethod_cst=\n".
      "{ /* UNIT DCDC".$loUnitIdx_s." */\n".
      rba_IoExtFscDcdc_Library::AlignText(70, "    &rba_IoExtFscDcdc_D".$loUnitIdx_s."_GetVarFunc_CallbackWrapper,", "/* xCallbackWrapperGet_pfct */\n").
      rba_IoExtFscDcdc_Library::AlignText(70, "    &rba_IoExtFscDcdc_D".$loUnitIdx_s."_GetVarFuncAll_CallbackWrapper,", "/* xCallbackWrapperGetAll_pfct */\n").
      rba_IoExtFscDcdc_Library::AlignText(70, "    &rba_IoExtFscDcdc_D".$loUnitIdx_s."_SetVarFunc_CallbackWrapper,", "/* xCallbackWrapperSet_pfct */\n").
      rba_IoExtFscDcdc_Library::AlignText(70, "    &rba_IoExtFscDcdc_D".$loUnitIdx_s."_DiagProc_CallbackWrapper,", "/* xCallbackWrapperDiag_pfct */\n").
      rba_IoExtFscDcdc_Library::AlignText(70, "    RBA_IOEXTFSCSRV_METHODID_DCDC_D".$loUnitIdx_s."_READ_GET,", "/* xMethodIdGet_en */\n").
      rba_IoExtFscDcdc_Library::AlignText(70, "    RBA_IOEXTFSCSRV_METHODID_DCDC_D".$loUnitIdx_s."_WRITE_SET,", "/* xMethodIdSet_en */\n").
      rba_IoExtFscDcdc_Library::AlignText(70, "    RBA_IOEXTFSCSRV_METHODID_DCDC_D".$loUnitIdx_s."_READ_DIAG,", "/* xDiagMethodId_en */\n").
      rba_IoExtFscDcdc_Library::AlignText(70, "    RBA_IOEXTFSCSRV_DIAGID_DCDC".$loUnitIdx_s."_CERR,", "/* xDiagId_en */\n").
      "};\n\n";

    # Generate for each unit an array containing the method name and callback of the rba_IoExtFscSrv methods for initialization of parameters
    $loDb_ph->{cCode}{UNIT_METHODINIT_H} .=
      "extern CONST(rba_IoExtFscDcdc_InitMethod_tst, RBA_IOEXTFSCDCDC_CONST) ".
      "rba_IoExtFscDcdc_D".$loUnitIdx_s."_MethodIdInit_ca[RBA_IOEXTFSCDCDC_NUM_PARAMETER_INIT_MAX];\n";
    $loDb_ph->{cCode}{UNIT_METHODINIT_C} .=
      "CONST(rba_IoExtFscDcdc_InitMethod_tst, RBA_IOEXTFSCDCDC_CONST) ".
      "rba_IoExtFscDcdc_D".$loUnitIdx_s."_MethodIdInit_ca[RBA_IOEXTFSCDCDC_NUM_PARAMETER_INIT_MAX]=\n".
      "{\n";
    foreach my $parameter_s ( sort { $loDb_ph->{PARAM}{$b}{InitBuf} cmp $loDb_ph->{PARAM}{$a}{InitBuf} } keys %{$loDb_ph->{PARAM}})
    {
        if ($loDb_ph->{PARAM}{$parameter_s}{InitBuf}  eq "true")
        {
          $loDb_ph->{cCode}{UNIT_METHODINIT_C} .=
            "    { /* UNIT DCDC".$loUnitIdx_s." Init ".uc($parameter_s)." */\n".
            "        &rba_IoExtFscDcdc_D".$loUnitIdx_s."_".uc($parameter_s)."_IniProc_CallbackWrapper,\n".
            "        RBA_IOEXTFSCSRV_METHODID_DCDC_D".$loUnitIdx_s."_WRITE_INIT_".uc($parameter_s)."\n".
            "    },\n";

            # Generate callback wrapper functions
            $loDb_ph->{cCode}{CALLBACK_H} .=
            "/* Callback wrapper (".$parameter_s.") for device ".$loUnitIdx_s." */\n".
            "extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D".$loUnitIdx_s."_".$parameter_s."_IniProc_CallbackWrapper(\n    void\n);\n\n";
            $loDb_ph->{cCode}{CALLBACK_C} .=
            "/* Callback wrapper (".$parameter_s.") for device ".$loUnitIdx_s." */\n".
            "FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D".$loUnitIdx_s."_".$parameter_s."_IniProc_CallbackWrapper(\n    void\n)\n".
            "{\n".
            "    rba_IoExtFscDcdc_IniProc_Callback(".$loUnitIdx_s.", RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX);\n".
            "}\n\n";
        }
    }
    $loDb_ph->{cCode}{UNIT_METHODINIT_C} =~ s/,\n$/\n};\n\n/;
  }
}

########################################################################################################################
#
# CodegenConfigSet
#
# This routine generates the general code which is not unit, post build variant or parameter dependent
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#
########################################################################################################################
sub CodegenConfigSet
{
  my $loDb_ph  = $_[0];
  my $loCfgIdx_s     = $_[1];

  #-------------------------------------------------------------------------------------------------------------------
  # setup rba_IoExtFscDcdc_Pb_cast[]
  #   typedef struct
  #   {
  #       const rba_IoExtFscDcdc_UnitC_tst           * xUnit_pcst;     /* ptr to array of Unit data */
  #       const rba_IoExtFscDcdc_xFctPtrTblCfg_tcpca * xPtrTable_cpcap /* ptr to function ptr table */
  #       uint16_least                                 nrUnits_qu16    /* number of Units           */
  #   } rba_IoExtFscDcdc_Pb_tst;
  #-------------------------------------------------------------------------------------------------------------------
  my $locUnitPtr_s = "NULL_PTR";
  if ($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit}  != -1)
  {
    $locUnitPtr_s = "&rba_IoExtFscDcdc_C".$loCfgIdx_s."_Unit_capst[0]";
  }
  $loDb_ph->{cCode}{PBDATA_C}   .=
    "    { /* [".$loCfgIdx_s."] ".$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name}." */\n".
    rba_IoExtFscDcdc_Library::AlignText(70, "        ".$locUnitPtr_s.",", "/* ptr to unit data */\n").
    rba_IoExtFscDcdc_Library::AlignText(70, "        &rba_IoExtFscDcdc_LC".$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{backRefCfgSetItfFct}."_xFctPtrTblCfg_cacpa[0],", "/* ptr to function pointer table */\n").
    rba_IoExtFscDcdc_Library::AlignText(70, "        RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_NUM_UNIT", "/* number of units */\n").
    "    },\n";

  #-------------------------------------------------------------------------------------------------------------------
  # setup rba_IoExtFscDcdc_Pb
  #-------------------------------------------------------------------------------------------------------------------
  $loDb_ph->{cCode}{PBIDX_C}    .=
    "CONST(rba_IoExtFscDcdc_ConfigType, RBA_IOEXTFSCDCDC_CONST) ".
    $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name}." = ".$loCfgIdx_s.";\n";
  $loDb_ph->{cCode}{CFG_SETS_H} .=
    "extern CONST(rba_IoExtFscDcdc_ConfigType, RBA_IOEXTFSCDCDC_CONST) ".
    $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name}.";\n";

  $loDb_ph->{cCode}{DIV_NUM_H}  .=
    CodegenDefines("RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_NUM_UNIT", eval($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit} + 1));

  # Provide redefine for post build mechanism based on PostBuildVariationCriterion
  $loDb_ph->{cCode}{CFG_SETS_DEF_H} .= CodegenDefines('rba_IoExtFscDcdc_Config'.$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{extension},
                                                      $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name});
  # If only one post build set / predefined variant is available the extension shall be omitted.
  if ($loDb_ph->{nbrConfigSets} == 1)
  {
    $loDb_ph->{cCode}{CFG_SETS_DEF_H} = CodegenDefines('rba_IoExtFscDcdc_Config', $loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{name});
  }

  if ($loCfgIdx_s == $loDb_ph->{nbrConfigSets} - 1)
  {
    $loDb_ph->{cCode}{PBDATA_C} =~ s/,\n$//;
  }
}

########################################################################################################################
#
# CodegenSignal
#
# This routine generates the general code which is not unit, post build variant or parameter dependent
#
# \param   [0]  Pointer to database
#          [1]  Pointer to global parameter
#
########################################################################################################################
sub CodegenSignal
{
  my $loDb_ph  = $_[0];

  my $signal_init_cnt_s = 0;
  my $signal_variable_cnt_s = 0;
  my $signal_cnt = 0;
  my $signal_min_max_s = undef;

  # Generate the enum containing all available parameters, this enum is used as index for access to arrays and 
  # to distinguish the treatment of different parameters
  foreach my $Parameter_s (sort { $loDb_ph->{PARAM}{$b}{InitBuf} cmp $loDb_ph->{PARAM}{$a}{InitBuf} ||
                                  $loDb_ph->{PARAM}{$b}{Category} cmp $loDb_ph->{PARAM}{$a}{Category}} keys %{$loDb_ph->{PARAM}})
  {
    $loDb_ph->{cCode}{ITF_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_PARAMETER_".$Parameter_s."_IDX", $signal_cnt."u");
    # Count number of parameters which need a initialization buffer
    if($loDb_ph->{PARAM}{$Parameter_s}{InitBuf} eq "true")
    {
      $signal_init_cnt_s++;
    }
    # Count number of parameters which are variable
    if($loDb_ph->{PARAM}{$Parameter_s}{Category} eq "variable")
    {
      $signal_variable_cnt_s++;
    }
    # Overall parameter count; used for definition of array sizes
    $signal_cnt++;
  }

  $signal_cnt++;

  # Generate defines for number of initialization, variable and all parameters
  $loDb_ph->{cCode}{PARA_NUM_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_NUM_PARAMETER_INIT_MAX", $signal_init_cnt_s);
  $loDb_ph->{cCode}{PARA_NUM_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_NUM_PARAMETER_VAR_MAX", $signal_variable_cnt_s);
  $loDb_ph->{cCode}{PARA_NUM_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_NUM_PARAMETER_ALL_MAX", eval(scalar keys %{$loDb_ph->{PARAM}}));

  $loDb_ph->{cCode}{SIGNAL_VAR_C}   .=
    "/* "."-" x 114 ." */\n".
    rba_IoExtFscDcdc_Library::AlignText(117, "/* Signals", " */\n").
    "/* "."-" x 114 ." */\n";

  my $loSignalIdx_s = 0;
  # Generate for each logical device (all real devices which have the same parameter values, callbacks etc. are mapped to the same
  # logical device) an array containing paramter (initialization) values and the callback functions provided by the used.
  foreach my $loParam_ph (@{$loDb_ph->{Parameter}})
  {
      my $signal_var_cnt = 0;
      $signal_cnt = 0;

      my $loComment_s = $loParam_ph->{Comment};
      $loComment_s =~ s/\, $//;
      # Array prototype
      $loDb_ph->{cCode}{SIGNAL_VAR_H}   .=
        "/* Logical unit ".$loSignalIdx_s." used for ".$loComment_s." */\n".
        "extern CONST(rba_IoExtFscDcdc_Signal_tst, RBA_IOEXTFSCDCDC_CONST)  ".
        "rba_IoExtFscDcdc_LD".$loSignalIdx_s."_Signal_cast[RBA_IOEXTFSCDCDC_LD".$loSignalIdx_s."_NUM_SIGNAL];\n";

      $loDb_ph->{cCode}{SIGNAL_VAR_C}   .=
        "/* Logical unit ".$loSignalIdx_s." used for ".$loComment_s." */\n".
        "CONST(rba_IoExtFscDcdc_Signal_tst, RBA_IOEXTFSCDCDC_CONST)  ".
        "rba_IoExtFscDcdc_LD".$loSignalIdx_s."_Signal_cast[RBA_IOEXTFSCDCDC_LD".$loSignalIdx_s."_NUM_SIGNAL]=\n".
        "{\n";

      # Add value and callback function of each parameter to the array
      foreach my $Parameter_s (sort { $loDb_ph->{PARAM}{$b}{InitBuf} cmp $loDb_ph->{PARAM}{$a}{InitBuf} ||
                                      $loDb_ph->{PARAM}{$b}{Category} cmp $loDb_ph->{PARAM}{$a}{Category}} keys %{$loDb_ph->{PARAM}})
      {
        my %loSignalVar_h;
        $signal_cnt++;
        if (exists $loParam_ph->{Signals}->{$Parameter_s} and defined $loParam_ph->{Signals}->{$Parameter_s} and
            defined $loParam_ph->{Signals}->{$Parameter_s}{RegVal})
        {
          $loSignalVar_h{DESCRIPTION} = $Parameter_s." - ".$loParam_ph->{Signals}->{$Parameter_s}{Category};
          if ($loParam_ph->{Signals}->{$Parameter_s}{Callback} eq "NULL_PTR")
          {
            # No callback configured -> NULL_PTR
            $loSignalVar_h{CALLBACK} = $loParam_ph->{Signals}->{$Parameter_s}{Callback};
          }
          else
          {
            # Callback configured -> add function pointer to user callback function
            $loSignalVar_h{CALLBACK} = "&".$loParam_ph->{Signals}->{$Parameter_s}{Callback};
          }

          $loSignalVar_h{REGVAL} = $loParam_ph->{Signals}->{$Parameter_s}{RegVal};
          $loSignalVar_h{PHYVAL} = $loParam_ph->{Signals}->{$Parameter_s}{PhyVal};

          if ($loParam_ph->{Signals}->{$Parameter_s}{Category} eq "variable")
          {
            if ($loDb_ph->{PARAM}{$Parameter_s}{InitBuf} eq "true")
            {
              $signal_var_cnt++;
            }
          }
        }
        # Internal and not used parameters are filled with empty values
        else
        {
          $loSignalVar_h{DESCRIPTION} = $Parameter_s." - Not used in this unit";
          $loSignalVar_h{CALLBACK} = "NULL_PTR";
          $loSignalVar_h{REGVAL} = "0";
          $loSignalVar_h{PHYVAL} = "0";
        }

        # Generate formated array element
        $loDb_ph->{cCode}{SIGNAL_VAR_C} .=
          "    { /* ".$loSignalVar_h{DESCRIPTION}." */\n".
          rba_IoExtFscDcdc_Library::AlignText(70, "        ".$loSignalVar_h{CALLBACK}.",", "/* UserCallback_pfct */\n").
          rba_IoExtFscDcdc_Library::AlignText(70, "        ".$loSignalVar_h{REGVAL}, "/* (".$loSignalVar_h{PHYVAL}.") regVal_u16 */\n").
          "    },\n";
      }
      $loDb_ph->{cCode}{SIGNAL_VAR_C}   =~ s/,\n$/\n};\n\n/;

      # Generate defines for each logical unit (used for array sizes)
      $loDb_ph->{cCode}{PARA_NUM_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_LD".$loSignalIdx_s."_NUM_METHOD_INIT", $signal_var_cnt);
      $loDb_ph->{cCode}{PARA_NUM_H} .= CodegenDefines("RBA_IOEXTFSCDCDC_LD".$loSignalIdx_s."_NUM_SIGNAL", $signal_cnt);

    $loSignalIdx_s++;

  }
}


########################################################################################################################
#
# CodegenUnits
#
# This routine generates the unit dependent code
#
# \param   [0]  Pointer to database
#          [1]  Index of current configuration set
#
########################################################################################################################
sub CodegenUnits
{
  my $loDb_ph      = $_[0];
  my $loCfgIdx_s   = $_[1];

  # Generate for each config set which has at least one dcdc an array containing properties which are linked to each device
  if ($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{maxUnit}  != -1)
  {
    # Generate prototype
    $loDb_ph->{cCode}{UNIT_H} .=
      "extern CONSTP2CONST(rba_IoExtFscDcdc_UnitC_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) ".
      "rba_IoExtFscDcdc_C".$loCfgIdx_s."_Unit_capst[RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_NUM_UNIT];\n";
    $loDb_ph->{cCode}{UNIT_C} .=
      "CONSTP2CONST(rba_IoExtFscDcdc_UnitC_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) ".
      "rba_IoExtFscDcdc_C".$loCfgIdx_s."_Unit_capst[RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_NUM_UNIT]=\n".
      "{\n";

    # Generate defines and array elemnts for each device
    foreach my $loUnitIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}})
    {
      # Generate for each unit the currcomp defines
      if (exists $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp})
      {
        $loDb_ph->{cCode}{CFG_VAL_H} .=
          CodegenDefines("RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_GAIN",
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{GAIN}{RegVal});
        $loDb_ph->{cCode}{CFG_VAL_H} .=
          CodegenDefines("RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_SHUNT",
            $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{CurrComp}{SHUNT}{RegVal});
      }
      
      # Generate for each unit count defines based on microcode length
      foreach my $sectionCount_s (sort keys %{$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Count}})
      {
        my $countVal_s = $loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Count}{$sectionCount_s};
        $sectionCount_s =~ s/DCDC_COUNT_(.*)/$1/;

        $loDb_ph->{cCode}{CFG_VAL_H} .=
          CodegenDefines("RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_".$sectionCount_s, $countVal_s);
      }

      # Only basic or master units can be accessed, therefore methods, units etc. are only needed for this
      if (($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "BASIC") ||
          ($loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode} eq "MASTER")
         )
      {
        $loDb_ph->{cCode}{UNIT_ST_H} .=
          "extern CONST(rba_IoExtFscDcdc_UnitC_tst, RBA_IOEXTFSCDCDC_CONST) ".
          "rba_IoExtFscDcdc_C".$loCfgIdx_s."_D".$loUnitIdx_s."_Unit_cst;\n";
        $loDb_ph->{cCode}{UNIT_ST_C} .=
          "CONST(rba_IoExtFscDcdc_UnitC_tst, RBA_IOEXTFSCDCDC_CONST) ".
          "rba_IoExtFscDcdc_C".$loCfgIdx_s."_D".$loUnitIdx_s."_Unit_cst=\n".
          "{ /* UNIT DCDC".$loUnitIdx_s." - ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode}." */\n".
          rba_IoExtFscDcdc_Library::AlignText(70, "    &rba_IoExtFscDcdc_LD".$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{backRefSignalSet}."_Signal_cast[0],", "/* xSignal_pca */\n").
          rba_IoExtFscDcdc_Library::AlignText(70, "    &rba_IoExtFscDcdc_D".$loUnitIdx_s."_MethodIdInit_ca[0],", "/* xMethodIdInit_pca */\n").
          rba_IoExtFscDcdc_Library::AlignText(70, "    &rba_IoExtFscDcdc_D".$loUnitIdx_s."_UnitMethod_cst,", "/* xUnitMethod_pcst */\n").
          rba_IoExtFscDcdc_Library::AlignText(70, "    &rba_IoExtFscDcdc_C".$loCfgIdx_s."_D".$loUnitIdx_s."_UnitAdrOffs_ca[0],", "/* xAdrOffs_pca */\n").
          rba_IoExtFscDcdc_Library::AlignText(70, "    RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_GAIN,", "/* Gain */\n").
          rba_IoExtFscDcdc_Library::AlignText(70, "    RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_SHUNT,", "/* Shunt */\n").
          rba_IoExtFscDcdc_Library::AlignText(70, "    RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_PWMCHRGTMACT,", "/* PWMCHRGTMACT correction value */\n").
          rba_IoExtFscDcdc_Library::AlignText(70, "    RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_PWMCHRGTMDEACT,", "/* PWMCHRGTMDEACT correction value */\n").
          rba_IoExtFscDcdc_Library::AlignText(70, "    RBA_IOEXTFSCDCDC_LD".$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{backRefSignalSet}."_NUM_METHOD_INIT,", "/* Number of init Methods */\n").
          "};\n\n";

        $loDb_ph->{cCode}{UNIT_C} .= rba_IoExtFscDcdc_Library::AlignText(70, "    &rba_IoExtFscDcdc_C".$loCfgIdx_s."_D".$loUnitIdx_s."_Unit_cst,",
          "/* UNIT DCDC".$loUnitIdx_s." - ".$loDb_ph->{CfgSets}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{Mode}." */\n");

        # Generate array containing the adress offsets for each unit
        $loDb_ph->{cCode}{UNIT_ADR_H} .=
          "extern CONST(uint16, RBA_IOEXTFSCDCDC_CONST) ".
          "rba_IoExtFscDcdc_C".$loCfgIdx_s."_D".$loUnitIdx_s."_UnitAdrOffs_ca[RBA_IOEXTFSCDCDC_NUM_PARAMETER_VAR_MAX];\n";
        $loDb_ph->{cCode}{UNIT_ADR_C} .=
          "CONST(uint16, RBA_IOEXTFSCDCDC_CONST) ".
          "rba_IoExtFscDcdc_C".$loCfgIdx_s."_D".$loUnitIdx_s."_UnitAdrOffs_ca[RBA_IOEXTFSCDCDC_NUM_PARAMETER_VAR_MAX]=\n".
          "{ /* UNIT DCDC".$loUnitIdx_s." */\n";
        my $loParam_ph = $loDb_ph->{Parameter}[$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{backRefSignalSet}];

        # Generate array entry for each parameter which can be accessed by a method
        foreach my $Parameter_s (sort { $loDb_ph->{PARAM}{$b}{InitBuf} cmp $loDb_ph->{PARAM}{$a}{InitBuf} ||
                                      $loDb_ph->{PARAM}{$b}{Category} cmp $loDb_ph->{PARAM}{$a}{Category}} keys %{$loDb_ph->{PARAM}})
        {
          if (exists $loParam_ph->{Signals}->{$Parameter_s})
          {
            if (defined $loParam_ph->{Signals}->{$Parameter_s}{Category} and $loParam_ph->{Signals}->{$Parameter_s}{Category} eq "variable")
            {
              # Special handling for CHRGCURRMIN and CHRGCURRMAX as they are mapped into one dram variable which is access by the CHRGCURR offset
              if (($Parameter_s eq "CHRGCURRMIN") || ($Parameter_s eq "CHRGCURRMAX"))
              {
                $loDb_ph->{cCode}{UNIT_ADR_C} .= "    RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_CHRGCURR_ADR_OFFS,\n";
              }
              # All other parameters
              else
              {
                $loDb_ph->{cCode}{UNIT_ADR_C} .= "    RBA_IOEXTFSCDCDC_C".$loCfgIdx_s."_D".$loUnitIdx_s."_".$Parameter_s."_ADR_OFFS,\n";
              }
            }
          }
          else
          {
            if (defined $loParam_ph->{Signals}->{$Parameter_s}{Category} and $loParam_ph->{Signals}->{$Parameter_s}{Category} eq "variable")
            {
              $loDb_ph->{cCode}{UNIT_ADR_C} .= "    0,\n";
            }
          }
        }
        $loDb_ph->{cCode}{UNIT_ADR_C} .= "};\n\n";
      }
      # Slave is identified by a NULL_PTR in the unit array
      else
      {
        $loDb_ph->{cCode}{UNIT_C} .= rba_IoExtFscDcdc_Library::AlignText(70, "    NULL_PTR,", "/* UNIT DCDC".$loUnitIdx_s." - SLAVE */\n");
      }
    }
    $loDb_ph->{cCode}{UNIT_C} =~ s/\n$/\n};\n\n/;
  }
}


########################################################################################################################
#
# CodegenFctPtrFct
#
# This routine generates the function pointer table and the functions to access all devices using a function for each
# logical config set
#
# \param   [0]  Pointer to database
#
########################################################################################################################
sub CodegenFctPtrFct
{
  my $loDb_ph  = $_[0];
  my %loFunctions_h = (
                          GetVarVal =>  {
                                          type => 'CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA)',
                                          name => 'xDest_cps32'
                                        },
                          IniVarVal =>  {
                                          type => 'sint32',
                                          name => 'xValue_s32'
                                        },
                          GetVarFunc => {
                                          type => 'CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA)',
                                          name => 'xDest_cps32'
                                        },
                          SetVarFunc => {
                                          type => 'sint32',
                                          name => 'xValue_s32'
                                        },
                          GetDiagCerr => {
                                          type => 'CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA)',
                                          name => 'xDiagInfo_cpu32'
                                         },
                        );

  my $loCfgSetItfFctIdx_s = 0;
  # Generate functions and function pointer for each logical configset
  foreach my $loCfgSetItfFct_ph (@{$loDb_ph->{FctPtrTbl}{CfgSetItfFct}})
  {
    my $loComment_s = $loCfgSetItfFct_ph->{Comment};
    $loComment_s =~ s/\, $//;

    # Generate for each type (set, get, etc.) a function which is used to access all devices
    foreach my $loFctName_s (sort keys %loFunctions_h)
    {
      $loDb_ph->{cCode}{INT_FCT_H} .= "/* Simultaneous access function for ".$loFctName_s." used for LC".$loCfgSetItfFctIdx_s." / ".$loComment_s." */\n".
                                            "extern FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_".$loFctName_s."(\n".
                                            "    uint16 idxDcdc_u16,\n".
                                            "    uint16 signal_u16,\n".
                                            "    ".$loFunctions_h{$loFctName_s}{type}." ".$loFunctions_h{$loFctName_s}{name}.",\n".
                                            "    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en\n".
                                            ");\n\n";

      $loDb_ph->{cCode}{INT_FCT_C} .= "/* Simultaneous access function for ".$loFctName_s." used for LC".$loCfgSetItfFctIdx_s." / ".$loComment_s." */\n".
                                            "FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_".$loFctName_s."(\n".
                                            "    uint16 idxDcdc_u16,\n".
                                            "    uint16 signal_u16,\n".
                                            "    ".$loFunctions_h{$loFctName_s}{type}." ".$loFunctions_h{$loFctName_s}{name}.",\n".
                                            "    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en\n".
                                            ")\n".
                                            "{\n";

      # Fill the function with the logic for this logical configset
      if (scalar @{$loCfgSetItfFct_ph->{ItfFct}{BasicMasterUnits}} == 0)
      {
        # No dcdc configured in this config set function returns E_NOT_OK
        $loDb_ph->{cCode}{INT_FCT_C} .= "    (void) idxDcdc_u16;\n".
                                        "    (void) signal_u16;\n".
                                        "    (void) ".$loFunctions_h{$loFctName_s}{name}.";\n".
                                        "    (void) xGetMode_en;\n".
                                        "    return E_NOT_OK;\n";
      }
      else
      {
        # We have at least one dcdc
        if ((($loFctName_s ne "GetVarVal") and ($loFctName_s ne "GetDiagCerr")) or (scalar @{$loCfgSetItfFct_ph->{ItfFct}{BasicMasterUnits}} == 1))
        {
          $loDb_ph->{cCode}{INT_FCT_C} .= "    (void) idxDcdc_u16;\n".
                                          "    return (";
        }
        elsif ($loFctName_s eq "GetVarVal")
        {
          $loDb_ph->{cCode}{INT_FCT_C} .= "    Std_ReturnType xExec_b  = E_OK;\n".
                                          "    (void) idxDcdc_u16;\n".
                                          "    if (";
          my $loUnitCnt_s = 0;
          # Compare all devices to the first one
          foreach my $loUnitIdx_s (@{$loCfgSetItfFct_ph->{ItfFct}{BasicMasterUnits}})
          {
            if ($loUnitCnt_s != 0)
            {
              $loDb_ph->{cCode}{INT_FCT_C} .= " ||\n".
                                                    "        (rba_IoExtFscDcdc_Pb_pcst->xUnit_cpcap[".$loUnitIdx_s."]->xSignal_pca[signal_u16].regVal_u16 !=\n".
                                                    "         rba_IoExtFscDcdc_Pb_pcst->xUnit_cpcap[0]->xSignal_pca[signal_u16].regVal_u16)";
            }
        
            $loUnitCnt_s++;
          }
        
          $loDb_ph->{cCode}{INT_FCT_C} .= "\n       )\n".
                                                "    {\n".
                                                "        xExec_b = E_NOT_OK;\n";
          # If the compare operation is false we return E_NOT_OK and set the error bit for each unit
          foreach my $loUnitIdx_s (@{$loCfgSetItfFct_ph->{ItfFct}{BasicMasterUnits}})
          {
            $loDb_ph->{cCode}{INT_FCT_C} .= "        rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[".$loUnitIdx_s."].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_VALDIFF_MSK);\n";
          }
          $loDb_ph->{cCode}{INT_FCT_C} .= "    }\n".
                                                "    return (xExec_b ||\n";
        }
        elsif ($loFctName_s eq "GetDiagCerr")
        {
          $loDb_ph->{cCode}{INT_FCT_C} .= "    Std_ReturnType xExec_b  = E_OK;\n".
                                          "    uint32 tmpDiag_u32 = 0;\n".
                                          "    (void) idxDcdc_u16;\n";
          my $loUnitCnt_s = 0;
        
          # In case of diagnosis function we or the diagnosis information
          foreach my $loUnitIdx_s (@{$loCfgSetItfFct_ph->{ItfFct}{BasicMasterUnits}})
          {
            $loDb_ph->{cCode}{INT_FCT_C} .= "    xExec_b = xExec_b || rba_IoExtFscDcdc_".$loFctName_s."(".$loUnitIdx_s.", signal_u16, &tmpDiag_u32, xGetMode_en);\n".
                                                  "    *".$loFunctions_h{$loFctName_s}{name}." |= tmpDiag_u32; \n";
          }
          $loDb_ph->{cCode}{INT_FCT_C} .= "    return xExec_b; \n";
        }
        
        # All other function just concatinate the calls to the functions for each unit
        if ($loFctName_s ne "GetDiagCerr" or (scalar @{$loCfgSetItfFct_ph->{ItfFct}{BasicMasterUnits}} == 1))
        {
          foreach my $loUnitIdx_s (@{$loCfgSetItfFct_ph->{ItfFct}{BasicMasterUnits}})
          {
            $loDb_ph->{cCode}{INT_FCT_C} .= "            rba_IoExtFscDcdc_".$loFctName_s."(".$loUnitIdx_s.", signal_u16, ".$loFunctions_h{$loFctName_s}{name}.", xGetMode_en) ||\n";
          }
        }
      }

      # Remove syntactical elements to have valid c code
      $loDb_ph->{cCode}{INT_FCT_C}  =~ s/return \(\s+/return \(/g;
      $loDb_ph->{cCode}{INT_FCT_C}  =~ s/if \(\s+\|\|\n/if \(/g;
      $loDb_ph->{cCode}{INT_FCT_C}  =~ s/if \(\s+/if \(/g;
      $loDb_ph->{cCode}{INT_FCT_C}  =~ s/ \|\|\n$/\);\n/;
      $loDb_ph->{cCode}{INT_FCT_C} .= "}\n\n";
    }

    # Generate for each logical config set the function pointer table for const, var and diagnosis
    $loDb_ph->{cCode}{FCT_PTR_TYPES_H} .= "/* Function pointer table for logical configuration ".$loCfgSetItfFctIdx_s." and variable signal                                             */\n".
                                                "extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_xFctPtrTblVar_st;\n";
    $loDb_ph->{cCode}{FCT_PTR_TYPES_C} .= "/* Function pointer table for logical configuration ".$loCfgSetItfFctIdx_s." and variable signal                                             */\n".
                                                "CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_xFctPtrTblVar_st =\n".
                                                rba_IoExtFscDcdc_Library::AlignText(117, "{ /* Function pointer table for variable parameters (used for ".$loComment_s.")", " */\n").
                                                "    &rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_IniVarVal,\n".
                                                "    &rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_GetVarFunc,\n".
                                                "    &rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_SetVarFunc,\n".
                                                "    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */\n".
                                                "    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */\n".
                                                "    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK\n".
                                                "};\n\n";

    $loDb_ph->{cCode}{FCT_PTR_TYPES_H} .= "/* Function pointer table for logical configuration ".$loCfgSetItfFctIdx_s." and constant signal                                             */\n".
                                                "extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_xFctPtrTblConst_st;\n";
    $loDb_ph->{cCode}{FCT_PTR_TYPES_C} .= "/* Function pointer table for logical configuration ".$loCfgSetItfFctIdx_s." and constant signal                                             */\n".
                                                "CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_xFctPtrTblConst_st =\n".
                                                rba_IoExtFscDcdc_Library::AlignText(117, "{ /* Function pointer table for constant parameters (used for ".$loComment_s.")", " */\n").
                                                "    &rba_IoExtFscDcdc_VarNOK,\n".
                                                "    &rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_GetVarVal,\n".
                                                "    &rba_IoExtFscDcdc_VarNOK,\n".
                                                "    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */\n".
                                                "    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */\n".
                                                "    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK\n".
                                                "};\n\n";

    $loDb_ph->{cCode}{FCT_PTR_TYPES_H} .= "/* Function pointer table for logical configuration ".$loCfgSetItfFctIdx_s." and diagnosis signal                                            */\n".
                                                "extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_xFctPtrTblDiag_st;\n";
    $loDb_ph->{cCode}{FCT_PTR_TYPES_C} .= "/* Function pointer table for logical configuration ".$loCfgSetItfFctIdx_s." and diagnosis signal                                            */\n".
                                                "CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_xFctPtrTblDiag_st =\n".
                                                rba_IoExtFscDcdc_Library::AlignText(117, "{ /* Function pointer table for constant parameters (used for ".$loComment_s.")", " */\n").
                                                "    &rba_IoExtFscDcdc_VarNOK,\n".
                                                "    /* MISRA RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */\n".
                                                "    /* MR12 RULE 11.1 VIOLATION: cast to universal E_NOT_OK function which doesnt use the parameters */\n".
                                                "    (Std_ReturnType (*)(uint16 idxDcdc_u16, uint16 signal_u16, CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32, rba_IoExtFscDcdc_xGetMode_ten xGetMode_en)) &rba_IoExtFscDcdc_VarNOK,\n".
                                                "    &rba_IoExtFscDcdc_VarNOK,\n".
                                                "    &rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_GetDiagCerr\n".
                                                "};\n\n";
    $loCfgSetItfFctIdx_s++;
  }
}


########################################################################################################################
#
# CodegenFctPtrParTable
#
# This routine generates the table with references to the function pointer table for each logical device
#
# \param   [0]  Pointer to database
#
########################################################################################################################
sub CodegenFctPtrParTable
{
  my $loDb_ph  = $_[0];

  my $loParTableIdx_s = 0;
  # We generate a function pointer table for each logical device
  foreach my $loParTable_ph (@{$loDb_ph->{FctPtrTbl}{ParameterItf}})
  {
    my $loComment_s = $loParTable_ph->{Comment};
    $loComment_s =~ s/\, $//;
    $loDb_ph->{cCode}{FCT_PAR_PTR_TABLE_H} .= "/* Logical parameter pointer table ".$loParTableIdx_s." used for ".$loComment_s." */\n".
                                                "extern CONSTP2CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LD".$loParTableIdx_s."_xParaFctPtrTbl_cacpst[RBA_IOEXTFSCDCDC_NUM_PARAMETER_ALL_MAX];\n";
    $loDb_ph->{cCode}{FCT_PAR_PTR_TABLE_C} .= "/* Logical parameter pointer table ".$loParTableIdx_s." used for ".$loComment_s." */\n".
                                                "CONSTP2CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LD".$loParTableIdx_s."_xParaFctPtrTbl_cacpst[RBA_IOEXTFSCDCDC_NUM_PARAMETER_ALL_MAX] =\n{\n";

    # Add reference to function pointer table for each parameter
    foreach my $loParameter_s (sort { $loDb_ph->{PARAM}{$b}{InitBuf} cmp $loDb_ph->{PARAM}{$a}{InitBuf} ||
                                      $loDb_ph->{PARAM}{$b}{Category} cmp $loDb_ph->{PARAM}{$a}{Category}} keys %{$loDb_ph->{PARAM}})
    {
      $loDb_ph->{cCode}{FCT_PAR_PTR_TABLE_C} .= "    &rba_IoExtFscDcdc_".$loParTable_ph->{Parameter}{$loParameter_s}."_st, /* $loParameter_s */\n";
    }

    $loDb_ph->{cCode}{FCT_PAR_PTR_TABLE_C} .= "};\n\n";
    $loParTableIdx_s++;
  }
}

########################################################################################################################
#
# CodegenFctPtrItfTable
#
# This routine generates the table for mapping the logical devices to logical config sets (references to function
# pointer tables
#
# \param   [0]  Pointer to database
#
########################################################################################################################
sub CodegenFctPtrItfTable
{
  my $loDb_ph  = $_[0];

  my $loCfgSetItfFctIdx_s = 0;
  # Genaret mapping table for each logical config set
  foreach my $loCfgSetItfFct_ph (@{$loDb_ph->{FctPtrTbl}{CfgSetItfFct}})
  {
    my $loComment_s = $loCfgSetItfFct_ph->{Comment};
    $loComment_s =~ s/\, $//;
    # Prototype
    $loDb_ph->{cCode}{FCT_DEV_PTR_TABLE_H} .= "/* Logical device pointer table ".$loCfgSetItfFctIdx_s." used for ".$loComment_s." */\n".
                                                    "extern CONSTP2VAR(rba_IoExtFscDcdc_xParaFctPtrTbl_tcpcst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_xFctPtrTblCfg_cacpa[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT + 1];\n";
    $loDb_ph->{cCode}{FCT_DEV_PTR_TABLE_C} .= "/* Logical device pointer table ".$loCfgSetItfFctIdx_s." used for ".$loComment_s." */\n".
                                                    "CONSTP2VAR(rba_IoExtFscDcdc_xParaFctPtrTbl_tcpcst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC".$loCfgSetItfFctIdx_s."_xFctPtrTblCfg_cacpa[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT + 1] =\n{\n";

    # Loop over all config sets to get mapping information
    foreach my $loCfgIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSetsMeta}})
    {
      if ($loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{backRefCfgSetItfFct} == $loCfgSetItfFctIdx_s)
      {
        # Add reference to logical device function pointer mapping table
        foreach my $loUnitIdx_s (sort {$a <=> $b} keys %{$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{Units}})
        {
          $loDb_ph->{cCode}{FCT_DEV_PTR_TABLE_C} .= "    &rba_IoExtFscDcdc_LD".$loDb_ph->{CfgSetsMeta}{$loCfgIdx_s}{Units}{$loUnitIdx_s}{backRefParamSet}.
                                                          "_xParaFctPtrTbl_cacpst[0],\n";
        }
        # Additional element is added for reference to the mapping table which acceses all devices in a logical configuration
        $loDb_ph->{cCode}{FCT_DEV_PTR_TABLE_C} .= "    &rba_IoExtFscDcdc_LD".$loDb_ph->{FctPtrTbl}{CfgSetItfFct}[$loCfgSetItfFctIdx_s]{backRefParamSet}.
                                                        "_xParaFctPtrTbl_cacpst[0],\n";
        last;
      }
    }
    $loDb_ph->{cCode}{FCT_DEV_PTR_TABLE_C} .= "};\n\n";
    $loCfgSetItfFctIdx_s++;
  }
}

########################################################################################################################
#
# CodegenInterface
#
# This routine generates the general code which is not unit, post build variant or parameter dependent
#
# \param   [0]  Pointer to database
#
########################################################################################################################
sub CodegenInterface
{
  my $loDb_ph  = $_[0];

  if ($loDb_ph->{maxAllUnit} != -1)
  {
    foreach my $loUnitIdx_s (0..$loDb_ph->{maxAllUnit})
    {
      # callback for parameter/diagnosis
      my %loFctNames_h = ("GetVarFunc" => "RBA_IOEXTFSCDCDC_MODE_SINGLE",
                          "GetVarFuncAll" => "RBA_IOEXTFSCDCDC_MODE_MULTI",
                          "SetVarFunc" => undef,
                          "DiagProc" => undef);

      foreach my $cbkFct_s (sort keys %loFctNames_h)
      {
        $loDb_ph->{cCode}{CALLBACK_H} .=
          "/* Callback wrapper (".$cbkFct_s.") for device ".$loUnitIdx_s." */\n".
          "extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D".$loUnitIdx_s."_".$cbkFct_s."_CallbackWrapper(\n    void\n);\n\n";
        $loDb_ph->{cCode}{CALLBACK_C} .=
          "/* Callback wrapper (".$cbkFct_s.") for device ".$loUnitIdx_s." */\n".
          "FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D".$loUnitIdx_s."_".$cbkFct_s."_CallbackWrapper(\n    void\n)\n".
          "{\n";
        if (defined $loFctNames_h{$cbkFct_s})
        {
          $loDb_ph->{cCode}{CALLBACK_C} .= "    rba_IoExtFscDcdc_GetVarFunc_Callback(".$loUnitIdx_s.", ".$loFctNames_h{$cbkFct_s}.");\n";
        }
        else
        {
          $loDb_ph->{cCode}{CALLBACK_C} .= "    rba_IoExtFscDcdc_".$cbkFct_s."_Callback(".$loUnitIdx_s.");\n";
        }
        $loDb_ph->{cCode}{CALLBACK_C} .= "}\n\n";
      }

      # DIAG
      $loDb_ph->{cCode}{UNIT_AST_C} .=
        "    { /* Unit".$loUnitIdx_s." */\n".
        "        RBA_IOEXTFSCDCDC_UNIT_NULL,\n".
        "    },\n";

      #-----------------------------------------------------------------------------------------------------------------
      # create NEW style redefines with device number added in parameter name
      $loDb_ph->{cCode}{ITF_NEW_H}   .=
        "/* "."-" x 114 . " */\n".
        rba_IoExtFscDcdc_Library::AlignText(117, "/* NEW style redefines for unit ".$loUnitIdx_s, " */\n");
      foreach my $parameter_s (sort { $loDb_ph->{PARAM}{$b}{InitBuf} cmp $loDb_ph->{PARAM}{$a}{InitBuf} ||
                                      $loDb_ph->{PARAM}{$b}{Category} cmp $loDb_ph->{PARAM}{$a}{Category}} keys %{$loDb_ph->{PARAM}})
      {
        # Variable and constant
        if (!(exists $loDb_ph->{PARAM}{$parameter_s}{Internal}) ||
              (exists $loDb_ph->{PARAM}{$parameter_s}{Internal} && $loDb_ph->{PARAM}{$parameter_s}{Internal} ne "true")
             )
        {
          $loDb_ph->{cCode}{ITF_NEW_H} .=
            "/* "."-" x 114 . " */\n".
            "/* ".$loDb_ph->{PARAM}{$parameter_s}{Category}.": ".$parameter_s."_".$loUnitIdx_s." - ".$loDb_ph->{PARAM}{$parameter_s}{Desc}." */\n".
            "#define RBA_IOEXTFSCDCDC_INIVAR_".$parameter_s."_".$loUnitIdx_s."(xValue_s32) \\\n".
            "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loUnitIdx_s."][RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX]->xInit_pfct \\\n".
            "    ( ".$loUnitIdx_s.", RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )\n".
            "#define RBA_IOEXTFSCDCDC_SETVAR_".$parameter_s."_".$loUnitIdx_s."(xValue_s32) \\\n".
            "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loUnitIdx_s."][RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX]->xSet_pfct \\\n".
            "    ( ".$loUnitIdx_s.", RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )\n".
            "#define RBA_IOEXTFSCDCDC_GETVAR_".$parameter_s."_".$loUnitIdx_s."(dest_ps32) \\\n".
            "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loUnitIdx_s."][RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX]->xGet_pfct \\\n".
            "    ( ".$loUnitIdx_s.", RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )\n".
            "\n";
        }
        # GetConfig
        elsif ((exists $loDb_ph->{PARAM}{$parameter_s}{Internal} && $loDb_ph->{PARAM}{$parameter_s}{Internal} eq "true") &&
               (exists $loDb_ph->{PARAM}{$parameter_s}{Category} && $loDb_ph->{PARAM}{$parameter_s}{Category} eq "config")
             )
        {
          $loDb_ph->{cCode}{ITF_NEW_H} .=
            "/* "."-" x 114 . " */\n".
            "/* ".$loDb_ph->{PARAM}{$parameter_s}{Category}.": ".$parameter_s."_".$loUnitIdx_s." - ".$loDb_ph->{PARAM}{$parameter_s}{Desc}." */\n".
            "#define RBA_IOEXTFSCDCDC_GETCONFIG_".$parameter_s."_".$loUnitIdx_s."(dest_ps32) \\\n".
            "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loUnitIdx_s."][RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX]->xGet_pfct \\\n".
            "    ( ".$loUnitIdx_s.", RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )\n".
            "\n";
        }
      }

      # Diagnosis
      $loDb_ph->{cCode}{ITF_NEW_H} .=
        "/* "."-" x 114 . " */\n".
        "/* DIAG */".
        "#define RBA_IOEXTFSCDCDC_GETDIAG_DIAG_".$loUnitIdx_s."(dest_pu32) \\\n".
        "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loUnitIdx_s."][RBA_IOEXTFSCDCDC_PARAMETER_DIAG_IDX]->xDiag_pfct \\\n".
        "    ( ".$loUnitIdx_s.", RBA_IOEXTFSCDCDC_DIAG, (dest_pu32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )\n".
        "#define RBA_IOEXTFSCDCDC_GETDIAG_CERR_".$loUnitIdx_s."(dest_pu32) \\\n".
        "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loUnitIdx_s."][RBA_IOEXTFSCDCDC_PARAMETER_DIAG_IDX]->xDiag_pfct \\\n".
        "    ( ".$loUnitIdx_s.", RBA_IOEXTFSCDCDC_CERR, (dest_pu32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )\n".
        "\n";
    }
    $loDb_ph->{cCode}{UNIT_AST_C} =~ s/,\n$//;
  }
  my $parameter_idx_s = 0;
  foreach my $parameter_s (sort { $loDb_ph->{PARAM}{$b}{InitBuf} cmp $loDb_ph->{PARAM}{$a}{InitBuf} ||
                                  $loDb_ph->{PARAM}{$b}{Category} cmp $loDb_ph->{PARAM}{$a}{Category}} keys %{$loDb_ph->{PARAM}})
  {
    $parameter_idx_s++;

    #-------------------------------------------------------------------------------------------------------------------
    # create OLD style interface
    
    # Variable and constant
    if (!(exists $loDb_ph->{PARAM}{$parameter_s}{Internal}) ||
        (exists $loDb_ph->{PARAM}{$parameter_s}{Internal} && $loDb_ph->{PARAM}{$parameter_s}{Internal} ne "true")
       )
    {
      my $loMaxUnit_s = $loDb_ph->{maxAllUnit} + 1;
      $loDb_ph->{cCode}{ITF_OLD_H} .=
        "/* "."-" x 114 . " */\n".
        "/* ".$loDb_ph->{PARAM}{$parameter_s}{Category}.": ".$parameter_s." - ".$loDb_ph->{PARAM}{$parameter_s}{Desc}." */\n".
        "#define RBA_IOEXTFSCDCDC_INIVAR_".$parameter_s."(xValue_s32) \\\n".
        "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loMaxUnit_s."][RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX]->xInit_pfct \\\n".
        "    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )\n".
        "#define RBA_IOEXTFSCDCDC_SETVAR_".$parameter_s."(xValue_s32) \\\n".
        "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loMaxUnit_s."][RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX]->xSet_pfct \\\n".
        "    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )\n".
        "#define RBA_IOEXTFSCDCDC_GETVAR_".$parameter_s."(dest_ps32) \\\n".
        "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loMaxUnit_s."][RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX]->xGet_pfct \\\n".
        "    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )\n".
        "\n";
    }
    
    # GetConfig
    elsif ((exists $loDb_ph->{PARAM}{$parameter_s}{Internal} && $loDb_ph->{PARAM}{$parameter_s}{Internal} eq "true") &&
               (exists $loDb_ph->{PARAM}{$parameter_s}{Category} && $loDb_ph->{PARAM}{$parameter_s}{Category} eq "config")
             )
    {
      my $loMaxUnit_s = $loDb_ph->{maxAllUnit} + 1;
      $loDb_ph->{cCode}{ITF_OLD_H} .=
        "/* "."-" x 114 . " */\n".
        "/* ".$loDb_ph->{PARAM}{$parameter_s}{Category}.": ".$parameter_s." - ".$loDb_ph->{PARAM}{$parameter_s}{Desc}." */\n".
        "#define RBA_IOEXTFSCDCDC_GETCONFIG_".$parameter_s."(dest_ps32) \\\n".
        "    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[".$loMaxUnit_s."][RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX]->xGet_pfct \\\n".
        "    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_".$parameter_s."_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )\n".
        "\n";
        }
  }
}

########################################################################################################################
#
# CodegenDefines
#
# Helper function for generation of aligned defines
#
# \param   [0]  Pointer to database
#
########################################################################################################################
sub CodegenDefines
{
  my $loDefine_s  = $_[0];
  my $loContent_s = $_[1];
  return sprintf ("#define %-60s %s\n",$loDefine_s, $loContent_s);
}


#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
  return(1);
}

