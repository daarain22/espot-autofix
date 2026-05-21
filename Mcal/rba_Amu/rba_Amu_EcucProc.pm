#<RBHead>
#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************
#
#***********************************************************************************************************************
#* Administrative information (automatically filled in by eASEE)
#***********************************************************************************************************************
#*
#* $Filename__:$
#*
#* $Author____:$
#*
#* $Function__:$
#*
#***********************************************************************************************************************
#* $Domain____:$
#* $User______:$
#* $Date______:$
#* $Class_____:$
#* $Name______:$
#* $Variant___:$
#* $Revision__:$
#* $Type______:$
#* $State_____:$
#* $Generated_:$
#***********************************************************************************************************************
#*
#* $UniqueName:$
#* $Component_:$
#*
#***********************************************************************************************************************
#</RBHead>

package rba_Amu_EcucProc;
use strict;
use warnings;
use File::Basename;
use conf_process;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate {
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_Reports_s  = $_[1][5];
  my $path_scripts_s  = $_[2];

  # Get current function name
  my $nameAction_s = (caller(0))[3];

  conf_process::Log("Start " . WhoAmI() . " script");

   # Get the ECUC values for this module
   my $ecuc_ph = conf_process::Pop("rba_Amu");

    conf_process::GenerateFile($path_Reports_s."rba_Amu_MainHash.txt",
                            Data::Dumper->Dump([$ecuc_ph], [qw($ecuc_ph)]) );


  # Debug output of rba_Amu HASH
  #print Dumper( \$ecuc_ph );
  #print Dumper( \$path_scripts_s );

  # Check if there is rba_Amu configuration available
  if(defined $ecuc_ph)
  {
    # get machine type name
    my $MachineType_s = GetMachineType();

    # get pointer to machine data
    my $MachineData_ph = GetMachineData($MachineType_s,$path_scripts_s);

    # Get the ECUC values for this module
    my %ecucGeneral_h = GetGeneral($ecuc_ph,$MachineData_ph);
    my %ecucConfig_h  = GetConfig($ecuc_ph,$MachineData_ph);
    my %ecucModelData_h = CreateModelDataInfo(\%ecucConfig_h);

    my %Amu_PostBuildCfg_h      = GenerateConfigData(\%ecucConfig_h, \%ecucGeneral_h);
    my $Amu_ModelList_s         = GenerateModelList(\%ecucConfig_h);
    my $Amu_IncludeList_s       = GenerateIncludeList(\%ecucModelData_h);
    my $Amu_ModelRefList_s      = GenerateModelReferenceList(\%ecucConfig_h, $path_csources_s, $path_scripts_s);

    # add rba_Amu_Config_tst constants
    (my $Amu_ConfigTypeDeclaration_s,
     my $Amu_ConfigTypeDefinition_s) = GenerateAmuConfigType(\%ecucConfig_h);

    # Invoke the actual generator methods
    GenerateCfgH($path_scripts_s, $path_headers_s, \%ecucGeneral_h, \%ecucConfig_h, \%ecucModelData_h,
           $MachineData_ph, $Amu_ModelList_s, $Amu_ConfigTypeDeclaration_s);
    GenerateCfgC($path_scripts_s, $path_csources_s,
           $Amu_ConfigTypeDefinition_s, \%Amu_PostBuildCfg_h, $Amu_IncludeList_s,
           $Amu_ModelRefList_s);


      my $dataPrvHt_s   = conf_process::GetFileContent("rba_Amu", $path_scripts_s."rba_Amu_Cfg_Prv.ht");
       conf_process::GenerateFile($path_csources_s."rba_Amu_Cfg_Prv.h", $dataPrvHt_s);
#    my $CollectDumpData_s = "%ecucGeneral_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucGeneral_h);
#    $CollectDumpData_s .= "\%ecucModelData_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucModelData_h);
#    $CollectDumpData_s .= "\necucConfig_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucConfig_h);
#    conf_process::GenerateFile("$path_Reports_s/rba_Amu_Dump.txt", $CollectDumpData_s);

    conf_process::Log("File generation finished.");
  }
  else
  {
    conf_process::Log("No rba_Amu configuration present.");

    my $dataPrvHt_s   = conf_process::GetFileContent("rba_Amu", $path_scripts_s."rba_Amu_Cfg_Prv.ht");
    conf_process::GenerateFile($path_csources_s."rba_Amu_Cfg_Prv.h", $dataPrvHt_s);

    # Create empty source and header files
    GenerateCfgH($path_scripts_s, $path_headers_s, undef, undef, undef, undef, '', '');
    GenerateCfgC($path_scripts_s, $path_csources_s, '', undef, '', '');
  }
}


#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to check configuration
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
  my $strPathCSources_s = $_[1][0];
  my $strPathCHeaders_s = $_[1][1];
  my $path_Reports_s  = $_[1][6];
  my $path_scripts_s  = $_[2];



  # Get current function name
  my $nameAction_s = (caller(0))[3];

  conf_process::Log("Start " . WhoAmI() . " script");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop("rba_Amu");

  # Debug output of Amu HASH
  #print Dumper( \$ecuc_ph );

  # Check if there is Amu configuration available
  if(defined $ecuc_ph)
  {
    # get machine type name
    my $MachineType_s = GetMachineType();

    # get pointer to machine data
    my $MachineData_ph = GetMachineData($MachineType_s,$path_scripts_s);

    #print "Machine data with Subtype Info:\n";
    #print Dumper( \$MachineData_ph );

    # Get the ECUC values for this module
    my %ecucGeneral_h = GetGeneral($ecuc_ph);
    my %ecucConfig_h  = GetConfig($ecuc_ph,$MachineData_ph);

    CheckConfigData(\%ecucConfig_h,\%ecucGeneral_h);

#    my $CollectDumpData_s = "%ecucGeneral_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucGeneral_h);
#    $CollectDumpData_s .= "\necucFilter_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucFilter_h);
#    $CollectDumpData_s .= "\necucBuffer_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucBuffer_h);
#    $CollectDumpData_s .= "\necucConfig_h:\n";
#    $CollectDumpData_s .= Dumper(\%ecucConfig_h);
#    conf_process::GenerateFile("$path_Reports_s/rba_Amu_Dump.txt", $CollectDumpData_s);
  }
  else
  {
    conf_process::Log("No rba_Amu configuration present.");
  }
}

#######################################################################################################################
##################################################  Generate methods ##################################################
#######################################################################################################################
sub GenerateConfigData
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucGeneral_ph                  = $_[1];
  my $MachineData_ph                  = $_[2];
  my %Amu_PostBuildCfg_h;
  my $FormatText='%-8s';

  # loop over all postbuild variants
  foreach my $PbVar (@{GetPbCfgNames($ecucConfig_ph)})
  {
    # reset counter
    my $NumModelsUsed=0;

    # loop over all Models
    foreach my $Amu_ModelNumber_s (sort(keys(%{$ecucConfig_ph->{'ModelByNumber'}})))
    {
      #check if this Model is available in this PbVar
      if (exists $ecucConfig_ph->{'ModelByNumber'}{$Amu_ModelNumber_s}{$PbVar})
      {
        #increment counter
        $NumModelsUsed++;
      }
    }

    #store max number for future use
    $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'ModelsUsed'} = $NumModelsUsed;

  }

  return (%Amu_PostBuildCfg_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateAmuConfigType: Creates a string with the Amu_ConfigType constants
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Reference to (already prepared) general data [IN]
# $_[2]: Active post build variant [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateAmuConfigType
{
  my $ecucConfig_ph = $_[0];

  my @GetCDefineData_a = ();

  # get all postbuild variant names
  # -> the returned list of postbuild variant names is already sorted
  my @PbVarNames_a = @{GetPbCfgNames($ecucConfig_ph)};

  # set start text
  my $Amu_ConfigTypeDeclaration_s
    = "/*!\n"
    . " ***************************************************************************************************\n"
    . " \\brief Definitions of rba_Amu_ConfigType for each post build variant\n"
    . " ***************************************************************************************************\n"
    . " */\n\n";

  # create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
  if (scalar(@PbVarNames_a) > 1)
  {
    foreach my $PbVarName_s (@PbVarNames_a)
    {
      push(@GetCDefineData_a, ["rba_Amu_Config" . ExtractPostBuildSuffix($PbVarName_s), $PbVarName_s]);
    }
  }
  else
  {
    # special treatment in case only one PB variant is present
    push(@GetCDefineData_a, ["rba_Amu_Config", $PbVarNames_a[0]]);
  }

  $Amu_ConfigTypeDeclaration_s .= conf_process::GetCDefine("Redefinition macros required for PostBuildSelectable"
                                                           . " configuration approach according to AR4.2.1",
                                                           ["key", "val"],
                                                           \@GetCDefineData_a);

  # add MemMap start section
  $Amu_ConfigTypeDeclaration_s .= "#define RBA_AMU_START_SEC_CONST_UNSPECIFIED\n"
                                . "#include \"rba_Amu_MemMap.h\"\n";

  my $Amu_ConfigTypeDefinition_s
    = "/****************************************************************************************************\n"
    . " Definitions of rba_Amu_ConfigType for each post build variant\n"
    . "****************************************************************************************************/\n";

  $Amu_ConfigTypeDefinition_s .= "#define RBA_AMU_START_SEC_CONST_UNSPECIFIED\n"
                               . "#include \"rba_Amu_MemMap.h\"\n\n";

  # loop over all postbuild variants
  foreach my $PbVar (@PbVarNames_a)
  {
    # get number of HwUnits in this post build variant
    my $NumHwUnit_s = $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwUnitsUsed'};

    # create Name for constant
    my $AmuConfTypeName_s = "$PbVar";

    # add start line
    $Amu_ConfigTypeDefinition_s .= "const rba_Amu_ConfigType " . "$AmuConfTypeName_s" . " =\n\{\n";

    # add number of Models
    $Amu_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'ModelsUsed'},", "number of used models" , "");

    # add model ref tables
    $Amu_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'ModelRefTableName'},", "model data ref table" , "");

    # add end line
    $Amu_ConfigTypeDefinition_s .= "\};\n\n";

    # create declaration string
    $Amu_ConfigTypeDeclaration_s .= "extern const rba_Amu_ConfigType " . "$AmuConfTypeName_s".";\n";
  }

  $Amu_ConfigTypeDeclaration_s .= "#define RBA_AMU_STOP_SEC_CONST_UNSPECIFIED\n"
                                . "#include \"rba_Amu_MemMap.h\"\n";

  $Amu_ConfigTypeDefinition_s .= "#define RBA_AMU_STOP_SEC_CONST_UNSPECIFIED\n"
                               . "#include \"rba_Amu_MemMap.h\"\n";

  return ($Amu_ConfigTypeDeclaration_s, $Amu_ConfigTypeDefinition_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateModelReferenceList: Create hash with model index
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateModelReferenceList
{
  my $ecucConfig_ph                  = $_[0];
  my $Amu_ModelRefTable_s            = '';
  my $Amu_ModelCalculationRefTable_s = '';
  my $Amu_ModelCalculationBuffers_s;
  my $path_csources_s                = $_[1];
  my $path_scripts_s                 = $_[2];
  my @Amu_ModelsInRaster_a;
  my $nameAction_s                     = (caller(1))[3] . "->" . (caller(0))[3];

## $Amu_ModelRefTable_s .= "#define RBA_AMU_START_SEC_CONST_UNSPECIFIED\n"
##                        . "#include \"rba_Amu_MemMap.h\"\n\n";


  $Amu_ModelCalculationBuffers_s .= "#define RBA_AMU_START_SEC_VAR_INIT_32\n"
                        . "#include \"rba_Amu_MemMap.h\"\n\n";


  $Amu_ModelCalculationBuffers_s .= "\/* MR12 RULE 1.3, 5.2 VIOLATION:
   According to compiler team all our compilers distinguish at least 256 characters. *\/\n";

  # set start string
  $Amu_ModelRefTable_s .= "// Resolve the model data from the name offset.\n";

    $Amu_ModelCalculationRefTable_s .= sprintf ("const rba_Amu_Cfg_ModelCalcRef_tst" ." rba_Amu_ModelCalcIndex_acst"."[RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER] = \n");
    $Amu_ModelCalculationRefTable_s .= "{\n";

  # loop over all postbuild variants
  foreach my $PbVar (@{GetPbCfgNames($ecucConfig_ph)})
  {
      #create and store name
      my $Amu_ModelRefTableName_s = "rba_Amu_ModelIndex_$PbVar" . "_acst";
      $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'ModelRefTableName'} = $Amu_ModelRefTableName_s;

      $Amu_ModelRefTable_s .= "static const rba_Amu_Cfg_ModelRef_tst $Amu_ModelRefTableName_s" . "[RBA_AMU_CFG_LAST_MODEL_NUMBER] =\n";
      $Amu_ModelRefTable_s .= "{\n";

      #loop over all models
      foreach my $Amu_Model_s (sort(keys(%{$ecucConfig_ph->{'Models'}})))
      {
          if (exists  $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar})
          {


              my $AmuModelDataName_s     = $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelDataName'};
              my $AmuModelDataInRam      = $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelAmuRam'};
              my $AmuModelCalcSpeed_s    = $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelCalculationSpeed'};
              my $AmuModelDataLength_s   = $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelDataLength'};
              my $AmuInstance_s          = $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuInstance'};
              my $AmuGradientsAvailable_s = $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuGradientsAvailable'};
              my $AmuGradientsAvailableBin_s =   sprintf '%b', $AmuGradientsAvailable_s;
              my $AmuModelPriority_s   = "0";

              @Amu_ModelsInRaster_a = @{$ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelsInRasters'}};
              my $Amu_ModelsInRaster_a = @Amu_ModelsInRaster_a;

              my $AmuModelTimeout_s    = $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelTimeout'};

              if (defined $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelPriority'})
              {
                  $AmuModelPriority_s = $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelPriority'};
              }

              $Amu_ModelRefTable_s .= sprintf"    { /* %s */\n%65s, %s\n%63su ,%s\n%63su, %s\n%63su, %s \n%65s, %s\n%65s, %s\n%65s, %s\n%65s, %s\n    },\n",
              $Amu_Model_s,
              '(const void*)&'.$AmuModelDataName_s,
              "/*ModelDataName*/",
              $AmuModelDataLength_s,
              "/*ModelDataLength*/",
              $AmuModelTimeout_s,
              "/*ModelTimeout*/ ",
              $AmuModelPriority_s,
              "/*ModelPriority*/",
              $AmuInstance_s,
              "/*AmuChannel*/",
              $AmuModelCalcSpeed_s,
              "/*ModelCalcSpeed*/",
              uc($AmuModelDataInRam),
              "/*AmuModelDataInRam*/",
              $Amu_ModelsInRaster_a,
              "/*Calculations*/";



              while (my ($index, $CalculationID_s) = each(@Amu_ModelsInRaster_a))
              {

                     my $RasterName_s =         $CalculationID_s->{'rba_Amu_ModelInRasterIdentifier'}{'content'};
                     my $ModelPriority =        $CalculationID_s->{'rba_AmuModelPriority'}{'content'};
                     my $ModelInputVectors_s =  $CalculationID_s->{'rba_Amu_ModelInoutVectorsMax'}{'content'};
                     my $ModelGradients_s =     $CalculationID_s->{'rba_AmuModelGradientsToCalc'}{'content'};
                     my $GradientRequestBin_s =   sprintf '%b', $ModelGradients_s;
                     #                   0                            11 ok
                    my $cond1 = ($ModelGradients_s == 0) && ($AmuGradientsAvailable_s > 0);
					 #                   1                            0  nok
                    my $cond2 = ($ModelGradients_s > 0) && ($AmuGradientsAvailable_s == 0);
					 #                   111                          1  ok
        			 #                   111                       1000  nok
                    my $cond3 = (($AmuGradientsAvailable_s & $ModelGradients_s) == 0);
                    my $error;

					if( $cond1 > 0)
					{
					    printf "**********1";
					   $error = 0;
					}
					elsif ( $cond2 > 0)
					{
					    printf "**********2";
					   $error = 1;
					}
					elsif( $cond3 == 0)
					{
					   $error = 0;
					}
					elsif ( ($AmuGradientsAvailable_s == 0) && ($ModelGradients_s == 0) )
					{
					 $error = 0;
					}
					else
					{
					     $error = 1;
					}
                    if( $error )
                    {       my $lineXX = sprintf "   %-12s %-20s %32s", $cond1, $cond2, $cond3;
                            my $line1 = sprintf "   %-12s %-20s %32s", "Model:", $AmuModelDataName_s, $AmuGradientsAvailableBin_s;
                            my $line2 = sprintf "   %-12s %-20s %32s", "Raster:", $RasterName_s, $GradientRequestBin_s;
                             conf_process::Exit(
                                      "#\n" .
                                      "#$lineXX ERROR in configur  $cond1 $cond2 $cond3 ation script of " . WhoAmI() . " ($nameAction_s):\n" .
                                     "#\n" .
                                      "#   Gradient(s) can not be calculated, Gradient Data missing in Model!!\n" .
                                     "#\n" .
                                      "#$line1\n" .
                                      "#$line2\n" .
                                      "#   PB-Var: $PbVar\n" .
                                      "#\n");

                    }

                    my $counterBits=0;
                    my $counterBitsTmp=$ModelGradients_s;
                    do {
                       $counterBits++ if $counterBitsTmp & 1;
                       $counterBitsTmp >>= 1;
                    } while ($counterBitsTmp > 0);


                     my $ResultBuffer_s = "rba_Amu_Cfg_" . $PbVar . "_" . $AmuModelDataName_s . "_" . $RasterName_s ."_ResBuf_af32";
                     my $StateBuffer_s  = "rba_Amu_Cfg_" . $PbVar . "_" . $AmuModelDataName_s . "_" . $RasterName_s ."_StBuf_au32";
                     my $ResultBufferElements_s =  $ModelInputVectors_s * ( $counterBits + 1 );
                     my $StateBufferElements_s =  $ModelInputVectors_s + $counterBits;


                     $Amu_ModelCalculationBuffers_s .= "static float32 " . $ResultBuffer_s."[".$ResultBufferElements_s."];\n";
                     $Amu_ModelCalculationBuffers_s .= "static uint32  " . $StateBuffer_s."[".$StateBufferElements_s."];\n";

                     $Amu_ModelCalculationRefTable_s .= sprintf"    { /* %s */\n%77su, %s\n%77su, %s\n%77su, %s\n%80s, %s\n%80s, %s\n    },\n",
                     $RasterName_s,
                     $ModelGradients_s,
                     "/*Calculation Gradients*/",
                     $ModelPriority,
                     "/*CalcPriority*/",
                     $ModelInputVectors_s,
                     "/*InputVectors*/",
                     $ResultBuffer_s,
                     "/*ResultBuffer*/",
                     $StateBuffer_s,
                     "/*StateBuffer*/";
              }




          }
          else
          {
              #index not used in this postbuild variant
              $Amu_ModelRefTable_s .= sprintf"    { /* $Amu_Model_s */\n%65s,/*ModelDataName*/\n%65s,/*ModelDataLength*/\n%65s,/*ModelTimeout*/\n%65s,/*ModelTimeout*/ \n%65s,/*AmuChannel*/\n%65s,/*ModelCalcSpeed*/\n%65s,/*AmuModelDataInRam*/\n    },\n",
              '(const void*)NULL_PTR',' 0u', ' 0u','0u','RBA_AMU_HW_UNIT0',"RBA_AMU_CALCSPEED_FULL_E", 'FALSE';
          }
      }
      #add end string

      $Amu_ModelRefTable_s .= "};\n\n";


  }

  $Amu_ModelCalculationRefTable_s .= "};\n\n";

  #add end string
  $Amu_ModelCalculationBuffers_s .= "\n";

  $Amu_ModelCalculationBuffers_s .= "#define RBA_AMU_STOP_SEC_VAR_INIT_32\n"
                        . "#include \"rba_Amu_MemMap.h\"\n\n";

 $Amu_ModelCalculationBuffers_s .= "#define RBA_AMU_START_SEC_CONST_UNSPECIFIED\n"
                        . "#include \"rba_Amu_MemMap.h\"\n\n";

  $Amu_ModelRefTable_s .= "#define RBA_AMU_STOP_SEC_CONST_UNSPECIFIED\n"
                        . "#include \"rba_Amu_MemMap.h\"";

  return ($Amu_ModelCalculationBuffers_s . "\n\n" . $Amu_ModelCalculationRefTable_s . $Amu_ModelRefTable_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateModelList: Create hash with Model number and Model name
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateModelList
{
  my $ecucConfig_ph                   = $_[0];
  my $Amu_ModelList_s                 = '';
  my $Amu_Callculation_s                 = '';

  # set start string
  $Amu_ModelList_s = '// The enumerated name list of all models.'. "\n";
  $Amu_ModelList_s .= "\/* MR12 RULE 1.3, 5.2 VIOLATION:
   According to compiler team all our compilers distinguish at least 256 characters. *\/\n";
  $Amu_ModelList_s .= 'typedef enum'. "\n";
  $Amu_ModelList_s .= '{'. "\n";

  #loop over all units
  foreach my $Amu_Model_s (sort(keys(%{$ecucConfig_ph->{'Models'}})))
  {
    $Amu_ModelList_s .= "    $Amu_Model_s"."_e".",\n";
  }
  $Amu_ModelList_s .= '    RBA_AMU_CFG_LAST_MODEL_NUMBER,'. "\n";
  $Amu_ModelList_s .= '    RBA_AMU_INVALID_MODEL'. "\n";

  $Amu_ModelList_s .= '} rba_Amu_Cfg_ModelNumber_ten;'. "\n\n\n";

  $Amu_Callculation_s = '// The enumerated name list of all model calculations.'. "\n";
  $Amu_Callculation_s .= "\/* MR12 RULE 1.3, 5.2 VIOLATION:
   According to compiler team all our compilers distinguish at least 256 characters. *\/\n";
  $Amu_Callculation_s .= 'typedef enum'. "\n";
  $Amu_Callculation_s .= '{'. "\n";

  foreach my $PbVar (@{GetPbCfgNames($ecucConfig_ph)})
  {
     foreach my $Amu_Model_s (sort(keys(%{$ecucConfig_ph->{'Models'}})))
      {
            if (exists  $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar})
            {


                my @Amu_ModelsInRaster_a = @{$ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelsInRasters'}};
                while (my ($index, $CalculationID_s) = each(@Amu_ModelsInRaster_a))
                {
                         my $ModelInRasters_s =     $CalculationID_s->{'rba_Amu_ModelInRasterIdentifier'}{'content'};
                         my $AmuModelDataName_s   = $ecucConfig_ph->{'Models'}{$Amu_Model_s}{$PbVar}{'rba_AmuModelDataName'};
                         $Amu_Callculation_s .= "    rba_Amu_Cfg_" . $PbVar . "_" . $AmuModelDataName_s . "_" . $ModelInRasters_s ."_e".",\n";
                }




            }
      }
  }
  $Amu_Callculation_s .= '    RBA_AMU_CFG_LAST_MODEL_CALCULATION_NUMBER,'. "\n";
  $Amu_Callculation_s .= '    RBA_AMU_INVALID_MODEL_CALCULATION'. "\n";
  $Amu_Callculation_s .= '} rba_Amu_Cfg_ModelCalcNumber_ten;'. "\n\n";
  return ($Amu_Callculation_s.$Amu_ModelList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateIncludeList: Create string with all necessary header includes for the result buffers
#
# Parameters:
# $_[0]: Reference to (already prepared) buffer data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateIncludeList
{
  my $ecucModelData_ph                   = $_[0];

  # set start string
  my $Amu_IncludeList_s = "/* includes for amu data headers */\n";

  #loop over all units
  foreach my $Amu_HeaderName_s (sort(keys(%{$ecucModelData_ph->{'HeaderNames'}})))
  {
    #only create include if dummy memory is not used
    if ($Amu_HeaderName_s ne "DummyDataCreatedByRbaAmu_DoNotUse")
    {
        $Amu_IncludeList_s .= '#include "' . $Amu_HeaderName_s . '"' . "\n";
    }
  }

  return ($Amu_IncludeList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# CreateModelDataInfo: Create model data information
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CreateModelDataInfo
{
  my $ecucConfig_ph                    = $_[0];
  my $nameAction_s                     = (caller(1))[3] . "->" . (caller(0))[3];
  my %AmuModelData_h;

  # loop over all postbuild variants
  foreach my $PbVar (@{GetPbCfgNames($ecucConfig_ph)})
  {
    my $rba_AmuSumBuffer_s = 0;

    # loop over all Models
    foreach my $Amu_ModelName_s (sort(keys(%{$ecucConfig_ph->{'Models'}})))
    {
        #check if this Model is available in this PbVar
        if (exists $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar})
        {
            #get info of model data
            my $Amu_ModelDataName_s    =  $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar}{'rba_AmuModelDataName'};
            my $Amu_ModelDataHeader_s  =  $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar}{'rba_AmuModelDataHeaderName'};
            my $Amu_ModelDataInRam_s   =  $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar}{'rba_AmuModelAmuRam'};
            my $Amu_ModelCalcSpeed_s   =  $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar}{'rba_AmuModelCalculationSpeed'};
            my $Amu_ModelDataLength_s  =  $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar}{'rba_AmuModelDataLength'};
            my $Amu_Instance_s         =  $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar}{'rba_AmuInstance'};
            my $Amu_ModelTimeout_s     =  $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar}{'rba_AmuModelTimeout'};
            my $Amu_ModelPriority_s    =  $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar}{'rba_AmuModelPriority'};
            my $Amu_GradientsAvailable =  $ecucConfig_ph->{'Models'}{$Amu_ModelName_s}{$PbVar}{'rba_AmuGradientsAvailable'};

           # check provided ModelTimeout configuration
            if (!defined $Amu_ModelTimeout_s)
            {
                conf_process::Exit(
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   Model Timeout configuration missing!!\n" .
                  "#\n" .
                  "#   Model name: $Amu_ModelName_s\n" .
                  "#   PB-Var: $PbVar\n" .
                  "#\n");
            }

            # check provided model data
            if (!defined $Amu_ModelDataName_s)
            {
                conf_process::Exit(
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   Model data name is missing!!\n" .
                  "#\n" .
                  "#   Model name: $Amu_ModelName_s\n" .
                  "#   PB-Var: $PbVar\n" .
                  "#\n");
            }

           # check header information
            if (!defined $Amu_ModelDataHeader_s)
            {
                conf_process::Exit(
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   Model data header is missing!!\n" .
                  "#\n" .
                  "#   Model name: $Amu_ModelName_s\n" .
                  "#   PB-Var: $PbVar\n" .
                  "#\n");
            }

            #check length information
            if (!defined $Amu_ModelDataLength_s)
            {
                conf_process::Exit(
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   Model data lenghth is missing!!\n" .
                  "#\n" .
                  "#   Model name: $Amu_ModelName_s\n" .
                  "#   PB-Var: $PbVar\n" .
                  "#\n");
            }
            #check Amu Instance information
            if (!defined $Amu_Instance_s)
            {
                conf_process::Exit(
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   AMU Instance information is missing!!\n" .
                  "#\n" .
                  "#   Model name: $Amu_ModelName_s\n" .
                  "#   PB-Var: $PbVar\n" .
                  "#\n");
            }
            #check Ram if used
            if (!defined $Amu_ModelDataInRam_s)
            {
                conf_process::Exit(
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   Model data Ram usage information (true/false) is missing !!\n" .
                  "#\n" .
                  "#   Model name: $Amu_ModelName_s\n" .
                  "#   PB-Var: $PbVar\n" .
                  "#\n");
            }
          #check calculation speed information
            if (!defined $Amu_ModelCalcSpeed_s)
            {
                conf_process::Exit(
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   Model calculation speed information missing !!\n" .
                  "#\n" .
                  "#   Model name: $Amu_ModelName_s\n" .
                  "#   PB-Var: $PbVar\n" .
                  "#\n");
            }

            # sum up memory requested for Amu model data if configered for RAM

            if ( $Amu_ModelDataInRam_s eq "true" )
            {
                $rba_AmuSumBuffer_s += $Amu_ModelDataLength_s;
            }
            else
            {   # Amu Ram is needed for Parameter for ges. Modellkette, worst case D10 => 144bytes
                $rba_AmuSumBuffer_s += 40;
            }
            if( $rba_AmuSumBuffer_s > 8000 )
            {
                $rba_AmuSumBuffer_s = 7500;
            }

            #store info
            $AmuModelData_h{'Models'}{$Amu_ModelName_s}{$PbVar}{'ModelData'} = $Amu_ModelDataName_s;
            $AmuModelData_h{'Models'}{$Amu_ModelName_s}{$PbVar}{'ModelDataHeader'} = $Amu_ModelDataHeader_s;
            $AmuModelData_h{'Models'}{$Amu_ModelName_s}{$PbVar}{'ModelDataLenghth'} = $Amu_ModelDataLength_s;
            $AmuModelData_h{'ModelDataNames'}{$Amu_ModelDataName_s}{$PbVar} = $Amu_ModelName_s;
            $AmuModelData_h{'HeaderNames'}{$Amu_ModelDataHeader_s}{$Amu_ModelDataName_s}{$PbVar} = $Amu_ModelDataLength_s;
            $AmuModelData_h{'DataLength'}{'Models'}{$Amu_ModelName_s}{$PbVar} = $Amu_ModelDataLength_s;
            $AmuModelData_h{'RamUsage'}{'Models'}{$Amu_ModelName_s}{$PbVar} = $Amu_ModelDataLength_s;
            $AmuModelData_h{'SizeRequest'}{$Amu_ModelDataName_s}{$PbVar} = $Amu_ModelDataLength_s;
        }
    }
    #store memory requested for all memory data in this post build variant
    $AmuModelData_h{'SizeRequest'}{$PbVar} = $rba_AmuSumBuffer_s;

    #get maximum requested memory over all pb variants
    if (  (defined $AmuModelData_h{'SizeRequest'}{'MAX'})
       && ($AmuModelData_h{'SizeRequest'}{'MAX'} > $rba_AmuSumBuffer_s) )
    {
        # do nothing, old value is larger
    }
    else
    {
        #store new value
        $AmuModelData_h{'SizeRequest'}{'MAX'} = $rba_AmuSumBuffer_s;
    }
  }
  return %AmuModelData_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated c-file [IN]
# $_[2]: Destination directory for the generated h-file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgC
{
  my $dirSource_s                       = $_[0];
  my $dirCFiles_s                       = $_[1];
  my $Amu_ConfigTypeDefinition_s        = $_[2];
  my $Amu_PostBuildCfg_ph               = $_[3];
  my $Amu_IncludeList_s                 = $_[4];
  my $Amu_ModelRefList_s                = $_[5];
  my $nameTemplateFile_s                = 'rba_Amu_PBCfg.ct';
  my $nameGenFile_s                     = 'rba_Amu_PBCfg.c';
  my $contentsGenFile_s                 = '';
  my $nameAction_s                      = (caller(1))[3] . "->" . (caller(0))[3];

  #create single string out of different post build variants
  my $Amu_PostBuildCfg_s = "";

  if (defined $Amu_PostBuildCfg_ph)
  {
    foreach my $Amu_PostBuildVar_s (sort(keys(%{$Amu_PostBuildCfg_ph})))
    {
      $Amu_PostBuildCfg_s .= $Amu_PostBuildCfg_ph->{$Amu_PostBuildVar_s};
    }
  }

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
    # Read entire file at once
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  # Insert includes into template
  $contentsGenFile_s =~ s/<\/RBA_AMU_INCLUDE\/>/$Amu_IncludeList_s/;

  # Insert the global configuration into template
  $contentsGenFile_s =~ s/<\/RBA_AMU_GLOBALS\/>//;

  # Insert the reference table
  $contentsGenFile_s =~ s/<\/RBA_AMU_REF_TABLE\/>/$Amu_ModelRefList_s/;

  # Insert the generated configuration into template
  $contentsGenFile_s =~ s/<\/RBA_AMU_POSTBUILD_ARRAYS\/>/$Amu_PostBuildCfg_s/;
  $contentsGenFile_s =~ s/<\/RBA_AMU_PBCONFIG_CONTAINER\/>/$Amu_ConfigTypeDefinition_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirCFiles_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
  # Store supplied information
  my $dirSource_s                   = $_[0];
  my $dirDestination_s              = $_[1];
  my $ecucGeneral_ph                = $_[2];
  my $ecucConfig_ph                 = $_[3];
  my $ecucModelData_ph              = $_[4];
  my $MachineData_ph                = $_[5];
  my $Amu_ModelList_s               = $_[6];
  my $Amu_ConfigTypeDeclaration_s   = $_[7];
  my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];
  my $nameTemplateFile_s             = 'rba_Amu_Cfg.ht';
  my $nameGenFile_s                  = 'rba_Amu_Cfg.h';
  my $contentsGenFile_s              = '';
  my $Amu_GeneralDefines_s           = '';
  my @header = ("key", "val");            # Header names defining columns of define table
  my @data;                               # Array buffer containing data for defines

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
  # Read entire file at once
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  # create file content if a configuration is present
  if(defined $ecucGeneral_ph)
  {
    # add Header
    $Amu_GeneralDefines_s .= "/*-------------------------\nrba_AmuGeneral\n-------------------------*/\n";

    #print Dumper(\$ecucGeneral_ph);
    # Fill out the rba_Amu_General setting


    # Build strings containing AUTOSAR API settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_CHECK_AUTOSAR_VERSION
    @data = (["RBA_AMU_CFG_CHECK_AUTOSAR_VERSION", ('STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_CHECK_AUTOSAR_VERSION",
                                                      \@header,
                                                      \@data);

    # Build strings containing settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT
    @data = (["RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT",
             (($ecucGeneral_ph->{'rba_AmuCalculationTimeMeasurement'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_DEV_CALC_TIME_MEASUREMENT",
                                                      \@header,
                                                      \@data);

    # Build strings containing settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_DEV_ERROR_DETECT
    @data = (["RBA_AMU_CFG_DEV_ERROR_DETECT",
             (($ecucGeneral_ph->{'rba_AmuDevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_DEV_ERROR_DETECT",
                                                      \@header,
                                                      \@data);

    # Build strings containing settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_VERSION_INFO_API
    @data = (["RBA_AMU_CFG_VERSION_INFO_API",
             (($ecucGeneral_ph->{'rba_AmuVersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_VERSION_INFO_API",
                                                      \@header,
                                                      \@data);

    $Amu_GeneralDefines_s .= "\n";


   # Build strings containing settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_DMA_RUNTIME
    @data = (["RBA_AMU_CFG_DMA_RUNTIME",
             (($ecucGeneral_ph->{'rba_AmuDMARuntime'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_DMA_RUNTIME",
                                                      \@header,
                                                      \@data);

    $Amu_GeneralDefines_s .= "\n";


  # Build strings containing settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_INTERRUPT_MODE
    @data = (["RBA_AMU_CFG_INTERRUPT_MODE",
             (($ecucGeneral_ph->{'rba_AmuInterruptMode'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_INTERRUPT_MODE",
                                                      \@header,
                                                      \@data);

    $Amu_GeneralDefines_s .= "\n";


    # Build strings containing AUTOSAR API settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_USED
    @data = (["RBA_AMU_CFG_USED", ('STD_ON')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_USED",
                                                      \@header,
                                                      \@data);


    $Amu_GeneralDefines_s .= "\n";


   # Build strings containing settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_PARALLEL_MODE
    @data = (["RBA_AMU_PARALLEL_MODE",
             (($ecucGeneral_ph->{'rba_AmuModelParallelUse'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_PARALLEL_MODE",
                                                      \@header,
                                                      \@data);

    $Amu_GeneralDefines_s .= "\n";


   # Build strings containing settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_AUTOMATIC_ASSIGNMENT_MODE
    @data = (["RBA_AMU_AUTOMATIC_ASSIGNMENT_MODE",
             (($ecucGeneral_ph->{'rba_AmuAutomaticAssignment'} != 0) ? 'STD_ON' : 'STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_AUTOMATIC_ASSIGNMENT_MODE",
                                                      \@header,
                                                      \@data);

    $Amu_GeneralDefines_s .= "\n";

    # Build strings containing RBA_AMU_CFG_MEMORY_REQUEST setting for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_MEMORY_REQUEST
    my $SizeRequest_s = $ecucModelData_ph->{'SizeRequest'}{'MAX'};
    @data = (["RBA_AMU_CFG_MEMORY_REQUEST", $SizeRequest_s]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("max used memory",
                                                      \@header,
                                                      \@data);
  }
  else
  {
    # Amu functionality shall not be present if not needed

    # Build strings containing AUTOSAR API settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_USED
    @data = (["RBA_AMU_CFG_USED", ('STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_USED",
                                                      \@header,
                                                      \@data);


    # Build strings containing settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_DEV_ERROR_DETECT
    @data = (["RBA_AMU_CFG_DEV_ERROR_DETECT", ('STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_DEV_ERROR_DETECT",
                                                      \@header,
                                                      \@data);

    # Build strings containing settings for 'rba_Amu_Cfg.h'
    # Define for RBA_AMU_CFG_INTERRUPT_MODE
    @data = (["RBA_AMU_CFG_INTERRUPT_MODE", ('STD_OFF')]);
    $Amu_GeneralDefines_s .= conf_process::GetCDefine("Define for RBA_AMU_CFG_INTERRUPT_MODE",
                                                      \@header,
                                                      \@data);

  }

  # Insert the generated configuration into template
  $contentsGenFile_s =~ s/<\/RBA_AMU_GENERAL_CONFIG\/>/$Amu_GeneralDefines_s/;
  $contentsGenFile_s =~ s/<\/RBA_AMU_MODEL_DEFINES\/>/$Amu_ModelList_s/;
  $contentsGenFile_s =~ s/<\/RBA_AMU_CONFIG_DEFINES\/>//;

  $contentsGenFile_s =~ s/<\/RBA_AMU_PBCONFIG_CONTAINER\/>/$Amu_ConfigTypeDeclaration_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GetNumOfPbCfg: Returns the number of all configured PostBuild datasets
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetNumOfPbCfg
{
  my $ecucConfig_ph = $_[0];
  my $FoundPbCfg = $ecucConfig_ph->{'PostBuildNum'};

  return $FoundPbCfg;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPbCfgNames: Returns a sorted array of all known PostBuild names
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetPbCfgNames
{
  my $ecucConfig_ph = $_[0];

  return [sort(keys(%{$ecucConfig_ph->{'PostBuildNames'}}))];
}

#----------------------------------------------------------------------------------------------------------------------
# ExtractPostBuildSuffix: Extracts the individual suffix from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: post build dataset name [IN]
#
# Example:
# Input:   rba_AmuConfigSet_4Cyl returns _4Cyl
#          rba_AmuConfigSet      returns "" () empty string
#----------------------------------------------------------------------------------------------------------------------
sub ExtractPostBuildSuffix
{
    my $DataSetName_s = shift;
    my $PBVar_s;

    if($DataSetName_s =~ /^rba_AmuConfigSet$/)
    {
        $PBVar_s = "";
    }
    elsif($DataSetName_s =~ /^rba_AmuConfigSet(_.+)$/)
    {
        $PBVar_s = $1;
    }
    else
    {
        conf_process::Exit( "ERROR: $DataSetName_s is not a valid PostBuild configuration name!\n".
                            "Valid names are: rba_AmuConfigSet or rba_AmuConfigSet_<PostbuildName>");
    }

    return $PBVar_s;
}

#######################################################################################################################
##################################################  Validate methods ##################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the AmuConfigSet configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
  # Store supplied information and declare result hash
  my $ecuc_ph        = $_[0];
  my $MachineData_ph = $_[1];
  my %result_h;
  my $ecucPbCfg_Num_s       = 0;
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  # Get config set information from ECUC values
  my $ecucConfigSet_ph = $ecuc_ph->{'rba_AmuConfigSet'};

  # Counter for logical number of model shortnames within all PbVar
  my $Amu_ModelNumber_global = 0;
  my $Amu_ModelNumber;

  # Loop over all available PostBuild configurations
  foreach my $ecucPostBuildConfig_ph (@{$ecucConfigSet_ph})
  {
    # extract post build name
    my $ecucPbCfg_ShortName_s = "rba_AmuConfigSet".ExtractPostBuildSuffix($ecucPostBuildConfig_ph->{'rba_AmuConfigSet__KEY'}{'content'});

    my $ecucPbCfg_FileRef_s   = $ecucPostBuildConfig_ph->{'FileRef'};

    # Loop over all available Model configurations
    foreach my $ecucAmuModel_ph (@{$ecucPostBuildConfig_ph->{'rba_AmuModel'}})
    {
      my $ecucAmuModel_ShortName_s                          = $ecucAmuModel_ph->{'rba_AmuModel__KEY'}{'content'};
      my $ecucAmuModel_Module_s                             = $ecucAmuModel_ph->{'Module'};
      my $ecucAmuModel_FileRef_s                            = $ecucAmuModel_ph->{'FileRef'};
      my $ecucAmuModel_AmuModelDataHeaderName_s             = $ecucAmuModel_ph->{'rba_AmuModelDataHeaderName'}{'content'};
      my $ecucAmuModel_AmuModelDataLength_s                 = $ecucAmuModel_ph->{'rba_AmuModelDataLength'}{'content'};
      my $ecucAmuModel_AmuInstance_s                        = $ecucAmuModel_ph->{'rba_AmuInstance'}{'content'};
      my $ecucAmuModel_AmuModelPriority_s                   = $ecucAmuModel_ph->{'rba_AmuModelPriority'}{'content'};
	  my $ecucAmuModel_AmuModelTimeout_s                    = $ecucAmuModel_ph->{'rba_AmuModelTimeout'}{'content'};
      my $ecucAmuModel_AmuModelDataName_s                   = $ecucAmuModel_ph->{'rba_AmuModelDataName'}{'content'};
      my $ecucAmuModel_AmuModelDataInRam_s                  = $ecucAmuModel_ph->{'rba_AmuModelAmuRam'}{'content'};
      my $ecucAmuModel_AmuModelCalcSpeed_s                  = $ecucAmuModel_ph->{'rba_AmuModelCalculationSpeed'}{'content'};
      my $ecucAmuModel_AmuModelGradientsAvailable_s         = $ecucAmuModel_ph->{'rba_AmuModelGradientsMax'}{'content'};

      #check if Model has already a number assigned
      if (exists $result_h{'Models'}{$ecucAmuModel_ShortName_s})
      {
        #get existing number
        $Amu_ModelNumber = $result_h{'Models'}{$ecucAmuModel_ShortName_s}{'rba_AmuModel_ModelNumber'};
      }
      else
      {
        #new HwUnit
        $Amu_ModelNumber = $Amu_ModelNumber_global;
        $Amu_ModelNumber_global++;

        #store number (post build independent)
        $result_h{'Models'}{$ecucAmuModel_ShortName_s}{'rba_AmuModel_ModelNumber'} = $Amu_ModelNumber;
      }


      # Add AmuModel ShortNames to result hash
      %{$result_h{'Models'}{$ecucAmuModel_ShortName_s}{$ecucPbCfg_ShortName_s}}=
      (
        'rba_AmuModelNumber'                    => $Amu_ModelNumber,
        'rba_AmuModelDataHeaderName'            => $ecucAmuModel_AmuModelDataHeaderName_s,
        'rba_AmuModelDataLength'                => $ecucAmuModel_AmuModelDataLength_s,
        'rba_AmuInstance'                       => $ecucAmuModel_AmuInstance_s,
        'rba_AmuModelPriority'                  => $ecucAmuModel_AmuModelPriority_s,
        'rba_AmuModelTimeout'                   => $ecucAmuModel_AmuModelTimeout_s,
        'rba_AmuModelDataName'                  => $ecucAmuModel_AmuModelDataName_s,
        'rba_AmuModelAmuRam'                    => $ecucAmuModel_AmuModelDataInRam_s,
        'rba_AmuModelCalculationSpeed'          => $ecucAmuModel_AmuModelCalcSpeed_s,
        'PostBuildCfg'                          => $ecucPbCfg_ShortName_s,
        'PbCfg_FileRef'                         => $ecucPbCfg_FileRef_s,
        'rba_AmuModel_FileRef'                  => $ecucAmuModel_FileRef_s,
        'rba_AmuModel_Module'                   => $ecucAmuModel_Module_s,
        'rba_AmuModelsInRasters'                => $ecucAmuModel_ph->{'rba_AmuModelInRasters'},
        'rba_AmuGradientsAvailable'             => $ecucAmuModel_AmuModelGradientsAvailable_s
      );


      # Store hash based on model number
      $result_h{'ModelByNumber'}{$Amu_ModelNumber}{'rba_AmuShortName'} = $ecucAmuModel_ShortName_s;
      %{$result_h{'ModelByNumber'}{$Amu_ModelNumber}{$ecucPbCfg_ShortName_s}}=
      (
        'rba_AmuShortName'                      => $ecucAmuModel_ShortName_s,
        'rba_AmuModelNumber'                    => $Amu_ModelNumber,
        'rba_AmuModelDataHeaderName'            => $ecucAmuModel_AmuModelDataHeaderName_s,
        'rba_AmuModelDataLength'                => $ecucAmuModel_AmuModelDataLength_s,
        'rba_AmuInstance'                       => $ecucAmuModel_AmuInstance_s,
        'rba_AmuModelPriority'                  => $ecucAmuModel_AmuModelPriority_s,
        'rba_AmuModelTimeout'                   => $ecucAmuModel_AmuModelTimeout_s,
        'rba_AmuModelDataName'                  => $ecucAmuModel_AmuModelDataName_s,
        'rba_AmuModelAmuRam'                    => $ecucAmuModel_AmuModelDataInRam_s,
        'rba_AmuModelCalculationSpeed'          => $ecucAmuModel_AmuModelCalcSpeed_s,
        'PostBuildCfg'                          => $ecucPbCfg_ShortName_s,
        'PbCfg_FileRef'                         => $ecucPbCfg_FileRef_s,
        'rba_AmuModel_FileRef'                  => $ecucAmuModel_FileRef_s,
        'rba_AmuModel_Module'                   => $ecucAmuModel_Module_s,
        'rba_AmuGradientsAvailable'             => $ecucAmuModel_AmuModelGradientsAvailable_s
      );
    }

    # store names of post build variants
    $result_h{'PostBuildNames'}{$ecucPbCfg_ShortName_s}{'used'} = 1;

    # increase counter for post build variants
    $ecucPbCfg_Num_s++;
  }

  # store number of post build variants
  $result_h{'PostBuildNum'} = $ecucPbCfg_Num_s;

#    print"------- result_h -------\n";
#    print Dumper(\%result_h);

  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
  # Store supplied information and declare result hash
  my $ecuc_ph        = $_[0];
  my $MachineData_ph = $_[1];
  my %result_h;
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_AmuGeneral'};
  if (!defined($ecucGeneral_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AmuGeneral section found in ECU configuration parameters!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }

  # Validate and store the AmuDevErrorDetect switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_AmuDevErrorDetect'};
  if (!defined($ecucDevErrorDetect_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AmuGeneral->AmuDevErrorDetect setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'rba_AmuDevErrorDetect'} = GetBoolean($ecucDevErrorDetect_ph->{'content'}, 'rba_AmuDevErrorDetect', 'rba_AmuGeneral');

  # Validate and store the AmuVersionInfoApi switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_AmuVersionInfoApi'};
  if (!defined($ecucVersionInfoApi_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AmuGeneral->AmuVersionInfoApi setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'rba_AmuVersionInfoApi'} = GetBoolean($ecucVersionInfoApi_ph->{'content'}, 'rba_AmuVersionInfoApi', 'rba_AmuGeneral');



  # Validate and store the rba_AmuDMARuntime switch
  my $ecucrba_AmuDMARuntime_ph = $ecucGeneral_ph->{'rba_AmuDMARuntime'};
  if (!defined($ecucrba_AmuDMARuntime_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AmuGeneral->AmuDMARuntime setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'rba_AmuDMARuntime'} = GetBoolean($ecucrba_AmuDMARuntime_ph->{'content'}, 'rba_AmuDMARuntime', 'rba_AmuGeneral');


  # Validate and store the rba_AmuInterruptMode switch
  my $ecucrba_AmuInterruptMode_ph = $ecucGeneral_ph->{'rba_AmuInterruptMode'};
  if (!defined($ecucrba_AmuInterruptMode_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AmuGeneral->AmuInterruptMode setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'rba_AmuInterruptMode'} = GetBoolean($ecucrba_AmuInterruptMode_ph->{'content'}, 'rba_AmuInterruptMode', 'rba_AmuGeneral');



 # Validate and store the AmuCalculationTimeMeasurement switch
  my $ecucAmuCalculationTimeMeasurement_ph = $ecucGeneral_ph->{'rba_AmuCalculationTimeMeasurement'};
  if (!defined($ecucAmuCalculationTimeMeasurement_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AmuGeneral->CalculationTimeMeasurement setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'rba_AmuCalculationTimeMeasurement'} = GetBoolean($ecucAmuCalculationTimeMeasurement_ph->{'content'}, 'rba_AmuCalculationTimeMeasurement', 'rba_AmuGeneral');


 # Validate and store the AMU Parallel Mode switch
  my $ecucAmuParallelMode_ph = $ecucGeneral_ph->{'rba_AmuModelParallelUse'};
  $result_h{'rba_AmuModelParallelUse'} = GetBoolean($ecucAmuParallelMode_ph->{'content'}, 'rba_AmuModelParallelUse', 'rba_AmuGeneral');

 # Validate and store the AMU channel assignment switch
  my $ecucAmuAutoAssignmentMode_ph = $ecucGeneral_ph->{'rba_AmuAutomaticAssignment'};
  $result_h{'rba_AmuAutomaticAssignment'} = GetBoolean($ecucAmuAutoAssignmentMode_ph->{'content'}, 'rba_AmuAutomaticAssignment', 'rba_AmuGeneral');


#  print Dumper( \%result_h  );

  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetMachineType: Subroutine to read the machine type from the MCU
#
#----------------------------------------------------------------------------------------------------------------------
sub GetMachineType
{
  my $MachineType_ph;

  my $MachineType_s;

  my $ecucMcu_ph = conf_process::Pop("Mcu");

  if (   (exists($ecucMcu_ph->{McuRbCpuInformation}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content}))
      && (defined($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content})))
  {
    $MachineType_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of rba_Amu: CPU info (machine type) not found.");
  }

  return ($MachineType_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GetMachineData: Subroutine to get the hash with the machine specific data
#
#----------------------------------------------------------------------------------------------------------------------
sub GetMachineData
{
  my $MachineType_s   = $_[0];
  my $path_scripts_s     = $_[1];

  $MachineType_s =~ /^MCU_RB\_([A-Za-z0-9]+_UC1)([A-Za-z0-9_]+)$/;

  if( (!defined $1) && (!defined $2) )
  {
   conf_process::Exit("ERROR - Variant can not be extracted from MCU information! ($MachineType_s)");
  }

  my $MachineInfoFile_s = "rba_Amu_" . $1 . ".pm";
  my $MachineTypeInfoFile_s = "rba_Amu_" . $1 . $2 . ".pm";
#add check if according perl scipts are available

  if (  (-e "$path_scripts_s/$MachineInfoFile_s")
     && (-e "$path_scripts_s/$MachineTypeInfoFile_s") )
  {
       require "$path_scripts_s/$MachineInfoFile_s";
       require "$path_scripts_s/$MachineTypeInfoFile_s";
  }
  else
  {
    conf_process::Exit("ERROR - Your Controller type is not supported by rba_Amu! ($MachineType_s)");
  }

  #Get machine data
  my $MachineData_ph = rba_Amu_UcMachineInfo::rba_Amu_Get_uCInfo();

  #add sub type data
  rba_Amu_UcMachineTypeInfo::rba_Amu_AddUcTypeInfo($MachineData_ph);

  #print Dumper( \$MachineData_ph );
  return $MachineData_ph;
}

#######################################################################################################################
##################################################  Helper methods ####################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # Return only script name to have no full path in reports -> for easy report file diff
    return basename(__FILE__);

    # Could be changed to
    #my $path_s = __FILE__;
    #conf_process::MakePathRelative($path_s);
    #return $path_s;

    # but up to now MakePathRelative ist not 100% safe to work under all conditions
}


#----------------------------------------------------------------------------------------------------------------------
# Subroutine to create a line with an aligned comment at the end
#
# Parameters:
# $_[0]: Number of indentation (4 Spaces per indentation)
# $_[1]: String to be added
# $_[2]: Comment at the end
# $_[3]: End String (e.g. line extender)
#----------------------------------------------------------------------------------------------------------------------
sub CreateLine {
  my $indent  = shift();
  my $string_s = shift();
  my $comment_s = shift();
  my $EndString_s = shift();

  my $entry_s = "";
  for (my$cnt=0; $cnt<$indent; $cnt++)
  {
    $entry_s .= "    ";
  }

  return sprintf( "%-50s/* %s */%s\n", $entry_s.$string_s, $comment_s, $EndString_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GetBoolean: Converts a boolean parameter value (as stored in the arxml file) into the corresponding numeric value
#
# Parameters:
# $_[0]: Boolean parameter value as stored in arxml file [IN]
# $_[1]: Variable name [IN]
# $_[2]: Variable group [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetBoolean
{
  # Store supplied information
  my $ecucBooleanValue_s    = $_[0];
  my $ecucBooleanVarName_s  = $_[1];
  my $ecucBooleanVarGroup_s = $_[2];

  my $caller_s             = (caller(1))[3];
  my $caller_filename_s    = (caller(1))[1];

  # Validate supplied parameter value and convert into numeric value
  my $result_s = 0;
  if (($ecucBooleanValue_s eq 'true') || ($ecucBooleanValue_s eq '1'))
  {
    $result_s = 1;
  }
  elsif (($ecucBooleanValue_s eq 'false') || ($ecucBooleanValue_s eq '0'))
  {
    $result_s = 0;
  }
  else
  {
    $result_s = 0;
  }

  return $result_s;
}

#----------------------------------------------------------------------------------------------------------------------
# CheckEnumerator: Checks a given value to match a value of a given list
#
# Parameters:
# $_[0]: parameter value as stored in arxml file [IN]
# $_[1]: Variable name [IN]
# $_[2]: Variable group [IN]
# $_[3]: Array of valid values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CheckEnumerator
{
  # Store supplied information
  my $ecucEnumValue_s    = $_[0];
  my $ecucEnumVarName_s  = $_[1];
  my $ecucEnumVarGroup_s = $_[2];
  my @ecucListOfValidData_a = @{$_[3]};

  my $caller_s             = (caller(1))[3];
  my $caller_filename_s    = (caller(1))[1];

  # Validate supplied parameter value
  my $result_s = "";

  # loop over complete list
  for (@ecucListOfValidData_a)
  {
    if ($ecucEnumValue_s eq $_)
    {
      $result_s = $ecucEnumValue_s;
    }
  }

  #no valid entry fould
  if ($result_s eq '')
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of $caller_filename_s:\n" .
      "#\n" .
      "#   $caller_s: Invalid enumerator value in\n" .
      "#   configuration of $ecucEnumVarGroup_s->$ecucEnumVarName_s!\n" .
      "#\n" .
      "#   Configured value: $ecucEnumValue_s\n" .
      "#\n");
  }
  return $result_s;
}


#######################################################################################################################
####################################################### evaluation ####################################################
#######################################################################################################################
#----------------------------------------------------------------------------------------------------------------------
# CheckConfigData: Check the data in the Configuration
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
# $_[1]: Reference to (already prepared) filter data [IN]
# $_[2]: Reference to (already prepared) general data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CheckConfigData
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucGeneral_ph                  = $_[1];
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  #check referenced filter and signal names
}


#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}

#<RBHead>
#***********************************************************************************************************************
#* List of changes
#*
#* $History$
#*
#***********************************************************************************************************************
#</RBHead>

