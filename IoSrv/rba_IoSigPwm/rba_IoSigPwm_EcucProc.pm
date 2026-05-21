#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2015. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:$
# $Namespace_:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
#**********************************************************************************************************************
#</BASDKey>

package rba_IoSigPwm_EcucProc;
use strict;
use warnings;
use conf_process;

#**********************************************************************************************************************
# Constants  (Software versions)
#**********************************************************************************************************************
use constant RBA_IOSIGPWM_SW_MAJOR_VERSION => 6;
use constant RBA_IOSIGPWM_SW_MINOR_VERSION => 18;
use constant RBA_IOSIGPWM_SW_PATCH_VERSION => 0;

#**********************************************************************************************************************
# Actions
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Forward: Forwards configuration data to device drivers
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------

sub Forward
{
  # Store supplied information
  my $dirSources_s = $_[1][0];
  my $dirHeaders_s = $_[1][1];
  my $dirScripts_s = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoSigPwm_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigPwm');

  # Check if configuration is available
  if(defined $ecuc_ph)
  {
    my %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);
    my %ecucDevices_h = GetDevices($nameAction_s, $ecuc_ph);
    my %ecucSignals_h = GetSignals($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h);

    # Push data
    ForwardToDevices($nameAction_s, \%ecucDevices_h, \%ecucSignals_h);

    # Push data to Diag
    ForwardToDiag($nameAction_s, \%ecucDevices_h, \%ecucSignals_h);

    # Push data to IoSigPwm
    ForwardToIoSigPwm($nameAction_s, \%ecucSignals_h);

    conf_process::Log("Forwarding data finished.");
  }
  else
  {
      conf_process::Log("Found empty module configuration -> suppressing forwarding");
  }
  # Create final log entry
  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# Generate: Generates all output files of this module
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------

sub Generate
{
  # Store supplied information
  my $dirSources_s   = $_[1][0];
  my $dirHeaders_s   = $_[1][1];
  my $dirArxmlDesc_s = $_[1][16];
  my $dirScripts_s   = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoSigPwm_Generator';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigPwm');

  # Check if there are configuration values available
  if (defined($ecuc_ph) )
  {
    # Post build dataset reduction
    my $ecucUniqueList_ph = conf_process::GetPbDataSetUniqueList($ecuc_ph->{rba_IoSigPwm_ConfigSet});
    my %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);
    my %ecucDevices_h = GetDevices($nameAction_s, $ecuc_ph);
    my %ecucSignals_h = GetSignals($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h);

    my %calibrationData_h = GetCalibrationInfo($nameAction_s, \%ecucSignals_h);

    # Include ARXML helper routines for this action
    require($dirScripts_s . 'rba_IoSigPwm_Arxml_Ext.pm');

    # Invoke the actual generator methods

    GenerateCfgH($nameAction_s,  $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucDevices_h,
                 \%ecucSignals_h, \%calibrationData_h);
    GenerateCfgC($nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevices_h);
    GeneratePBcfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucSignals_h);
    GeneratePBcfgC($nameAction_s, $dirScripts_s, $dirSources_s, \%ecucSignals_h, \%ecucDevices_h, $ecucUniqueList_ph);
    GenerateCfgCalC( $nameAction_s, $dirScripts_s, $dirSources_s, \%calibrationData_h );
    GenerateARXML( $nameAction_s, $dirScripts_s, $dirArxmlDesc_s, \%ecucGeneral_h, \%ecucSignals_h,
                   \%calibrationData_h );
  }
else
  {
      # No EcucValues present for this module -> deactivate module
      conf_process::Log("Found empty module configuration -> deactivating module");

      GenerateEmptyFiles( $nameAction_s, $dirHeaders_s, $dirSources_s, $dirArxmlDesc_s, $dirScripts_s );
  }

  # Create final log entry
  conf_process::Log("");

}

#**********************************************************************************************************************
# Generator methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GenerateARXML: In this method one or more BSWMD ARXML files and a SWCD ARXML file will be generated
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) General configuration [IN]
# $_[4]: Reference to (already prepared) Signals information [IN]
# $_[5]: Reference to (already prepared) calibration support information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateARXML
{

 # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $ecucSignals_ph   = $_[4];
  my $calibInfo_ph     = $_[5];

  my $nameComponent_s    = 'rba_IoSigPwm';
  my $componentLongName_s = 'Pulse Width Modulation signal interface';
  my $moduleId_s         = 254;

  # Extract the configured ARXML version
  my $ecucVersion_s = $ecucGeneral_ph->{ $nameComponent_s . '_GenArxmlVersion' };
  $ecucVersion_s =~ m/GEN_ARXML_VERSION_([0-9]+)/;
  my $arxmlVersion_s = $1;

  ##########################################################################################################
  #                                           BSWMD files
  ##########################################################################################################
  # Following information is needed in BSWMD files:
  # if calibration variables are requested:
  # - ApplicationDataTypes for the Calibration variables
  # - CompuMethods for the ApplicationDataTypes
  # - BswImplementation
  # - BswInternalBehavior with Calibration Variables
  # - DataTypeMapping of the ApplicationDataTypes to ImplementationDataTypes
  # In addition a BSWMD file for a BSW module with RTE interfaces contains the following:
  # - BswInternalBehavior with BswCalledEntitys
  # - SwcBswMappings
  # - BswImplementation
  # - ProvidedEntrysRefs
  # - BswModuleDependencys
  # - BswModuleEntrys
  # - CompuMethods for service function parameters
  # - ApplicationDataTypes for Service function parameters
  #
  # Unfortunately it's at the moment not possible to generate all the needed elements with the help of
  # rba_ArxmlGen, so some parts have to be provided in a static file.
  # Therefore will the following code be structured in a way that it can be in future changed to use
  # rba_ArxmlGen exclusively for ARXML file generation.
  #
  # rba_ArxmlGen is used here as a tool, so it's not intended to shift the forwarding of EcucValues to
  # rba_ArxmlGen in the "Forward" action of this Perl module.

  # Variables used to be filled with data for rba_ArxmlGen
  my @ApplDatatypes_a = ();
  my @ImplDatatypes_a = ();
  my @CompuMethods_a = ();
  my @Calibrations_a = ();
  my $displayFormat_s = "%9.0f";

  # If calibration variables are requested, the variables will be filled with the needed data
  my $calSupport_s= keys(%{$calibInfo_ph});
  if( $calSupport_s > 0 )
  {
    foreach my $nameDataSet_s (sort(keys( %{$calibInfo_ph}) ) )
    {
      # create a CompuMethod and a data type for each post build config set
      my $compuMethodName_s = $nameComponent_s . "_HWSigPathCompuMethod" . GetPostBuildVariantName($nameAction_s,
      $nameDataSet_s);
      my $dataTypeName_s = $nameComponent_s . "_HWSigPathType" . GetPostBuildVariantName($nameAction_s, $nameDataSet_s);
      my $calibVarPrefix_s = $nameComponent_s;
      my $calibVarSuffix_s = '_C';

      my @TextTableElements_a = ();
      foreach my $nameSignal_s (sort(keys ( %{$calibInfo_ph->{$nameDataSet_s}}) ) )
      {
          # create the text string for HW signal routing visible in A2L-File, which must be valid C Identifier.
          my $calibVarConnector_s = "HWSigPath_" . $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Connector'};
          my $textentryKey_s;

          # create alternate text string for HW signal routing visible in A2L-File, which need not valid C Identifier.
          if (exists($calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Text'}))
          {
              $textentryKey_s = $calibInfo_ph->
                                         {$nameDataSet_s}{$nameSignal_s}{'Text'} . " (" . $calibVarConnector_s . ")";
          }
          else
          {
              $textentryKey_s = $calibVarConnector_s;
          }

          push @TextTableElements_a,
          {
              'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $calibVarConnector_s} ,
              'rba_ArxmlGen_CompuMethodTEIntVal'       =>
                {'content' => $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Value'} },
              'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
              'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $textentryKey_s},
              'rba_ArxmlGen_CompuMethodTESymbol'       => {'content' => $calibVarConnector_s}
          };
      }

      push @CompuMethods_a,
      {
        'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => $compuMethodName_s},
        'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
        'rba_ArxmlGen_CompuMethodLongName'  =>
          {'content' => "CompuMethod used for calibration "
           . "parameters for signals in the post build data set " . $nameDataSet_s},
        'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElements_a
      };

      push @ApplDatatypes_a,
      {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => $dataTypeName_s},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Application data type used for calibration parameters for "
          . "signals in the post build data set " . $nameDataSet_s},
        'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . $compuMethodName_s},
        'rba_ArxmlGen_ApplDataTypeImplRef'           =>
          {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
      };

      foreach my $nameSignal_s (sort(keys( %{$calibInfo_ph->{$nameDataSet_s}} ) ) )
      {
        push @Calibrations_a,
        {
          'rba_ArxmlGen_CalParam__KEY'              =>
            {'content' => $calibVarPrefix_s
            .GetPostBuildVariantName($nameAction_s, $nameDataSet_s) . "_" . $nameSignal_s  . $calibVarSuffix_s},
          'rba_ArxmlGen_CalParamCategory'           => {'content' => 'Simple'},
          'rba_ArxmlGen_CalParamDispFormat'         => {'content' => $displayFormat_s},
          'rba_ArxmlGen_CalParamInitValue'          =>
            {'content' => $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Value'} },
          'rba_ArxmlGen_CalParamLongName'           =>
            {'content' => "HW signal path for signal $nameSignal_s in the post build config set $nameDataSet_s"},
          'rba_ArxmlGen_CalParamAddrMethodRef'      =>
            {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
          'rba_ArxmlGen_CalParamApplDataTypeOwnRef' =>
            {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
            . $dataTypeName_s}
        };
      }
    }
  }

  # specify ApplicationDataTypes for RTE interface functions for forwarding to rba_ArxmlGen
   my @TextTableElementsStSig_a =();
   push @TextTableElementsStSig_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'rba_IoSigPwm_stSignal_tu8' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 0 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'SignalStatus' }
  };

   push @CompuMethods_a,
  {
    'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => 'rba_IoSigPwm_stSignal_tu8_CompuMethod'},
    'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
    'rba_ArxmlGen_CompuMethodLongName'  => {'content' => "CompuMethod for the signal status"},
    'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElementsStSig_a
  };
   push @CompuMethods_a,
  {
    'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => 'rba_IoSigPwm_tiPeriod_tu32_CompuMethod'},
    'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'Linear'},
    'rba_ArxmlGen_CompuMethodLongName'  => {'content' => "CompuMethod for the signal Period"},
    'rba_ArxmlGen_CompuMethodUnitRef'   => {'content' => '/RB/RBA/rba_IoSigPwm/Units/MicroSeconds'},
    'rba_ArxmlGen_CompuMethodFactor'    => {'content' => 1 },
  };

   push @ApplDatatypes_a,
    # Collect called entities
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigPwm_stSignal_appl_tu8'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the state of a Pulse Width Modulation signal."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigPwm_stSignal_tu8_CompuMethod"},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
        {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigPwm_stSignal_tu8"},
    };
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigPwm_idSignal_appl_tu16'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Pwm signal identifier used for rba_IoSigPwm services."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigPwm_idSignal_tu16"},
    };
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigPwm_tiPeriod_appl_tu32'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the Period of a Pulse Width Modulation signal."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigPwm_tiPeriod_tu32_CompuMethod"},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigPwm_tiPeriod_tu32"},
    };
     push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigPwm_ratDuty_appl_tu16'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the Period of a Pulse Width Modulation signal."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigPwm_ratDuty_tu16"},
    };

    # As we want some typedefs generated by the RTE generator, we have to map our ApplicationDataTypes
    # to own ImplementationDataTypes
       push @ImplDatatypes_a,
       {
           'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigPwm_stSignal_tu8'},
           'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
           'rba_ArxmlGen_ImplDataTypeLongName'          =>
             {'content' => "Represents the state of a Pulse Width Modulation signal."},
           'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
             {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
       };
       push @ImplDatatypes_a,
       {
           'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigPwm_idSignal_tu16'},
           'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
           'rba_ArxmlGen_ImplDataTypeLongName'          =>
             {'content' => "PWM signal identifier used for rba_IoSigPwm services."},
           'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
             {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigPwm_tiPeriod_tu32'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
            {'content' => "Represents the Period of a PWM signal."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
            {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigPwm_ratDuty_tu16'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
          {'content' => "Represents the DutyCycle of a PWM signal."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
          {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
      };
 # specify BswCalledEntity elements for rba_ArxmlGen

  my @dataCalledEntities_a      = ();
  my @dataBackgroundEvents_a    = ();
  my @dataTimingEvents_a        = ();
  my $dataOperations_pa = GetRteOperationsLookup();

  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {

    # Collect called entities
    if ( $dataOperation_ph->{'EntityType'} eq 'Called' )
    {
      push @dataCalledEntities_a,
        {
        'rba_ArxmlGen_ExecEntity__KEY'        => {'content' => $dataOperation_ph->{'EntityName'}},
        'rba_ArxmlGen_ExecEntityCategory'     => {'content' => 'Called'},
        'rba_ArxmlGen_ExecEntityImplEntryRef' => {'content' => "/RB/RBA/rba_IoSigPwm/BswModuleEntrys/" . $dataOperation_ph->{'EntryName'}}
        };
    }
  }

  # Push to ArxmlGen to generate a BSWMD file named <moduleName>_Cfg_BSWMD.arxml
  # This will also create a BswImplementation element and DataTypeMappingSets in the file
  my $arxmlGenFileVersion_s = "";
  if($arxmlVersion_s eq "402")
  {
    $arxmlGenFileVersion_s = "4.0.2";
  }
  conf_process::Push
  (
    $nameComponent_s,
    ['rba_ArxmlGen'],
    {
      'rba_ArxmlGen__KEY'  => {'content' => 'rba_ArxmlGen'},
      'rba_ArxmlGen_Comp' =>
      {
        'rba_ArxmlGen_Comp__KEY'          => {'content' => $nameComponent_s},
        'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompId'             => {'content' => $moduleId_s},
        'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'true'},
        'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandalone'   => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'       => {'content' => $componentLongName_s},
        'rba_ArxmlGen_CompVersionAr'      => {'content' => $arxmlGenFileVersion_s},
        'rba_ArxmlGen_CompVersionSw'      =>
          {'content' => RBA_IOSIGPWM_SW_MAJOR_VERSION . "." . RBA_IOSIGPWM_SW_MINOR_VERSION
          . "." . RBA_IOSIGPWM_SW_PATCH_VERSION},
        'rba_ArxmlGen_CompSwcBswMappingRef' =>  {'content' => '/RB/RBA/rba_IoSigPwm/SwcBswMappings/rba_IoSigPwm'},
        'rba_ArxmlGen_ApplDataType'       => \@ApplDatatypes_a,
        'rba_ArxmlGen_ImplDataType'         => \@ImplDatatypes_a,
        'rba_ArxmlGen_CalParam'           => \@Calibrations_a,
        'rba_ArxmlGen_CompuMethod'        => \@CompuMethods_a,
        'rba_ArxmlGen_ExecEntity'           => \@dataCalledEntities_a
      },
    },
    '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
  );

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigPwm_Static_BSWMD.xt';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwm', $dirSource_s . $nameTemplateFile_s);
  # No change of the contents of the xt file is intended here.
  # Write the contents of the template to the output file
  my $nameGenFile_s = 'rba_IoSigPwm_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);


  # Summary of the contents of the BSWMD files
  # - rba_IoSigPwm_Cfg_BSWMD.arxml (generated by rba_ArxmlGen)
  #    - ApplicationDataTypes for the Calibration variables
  #    - BswImplementation including SwcBswMappingReference
  #    - BswInternalBehavior with Calibration Variables
  #    - DataTypeMapping of the ApplicationDataTypes to ImplementationDataTypes
  #    - ApplicationDataTypes for the RTE interface functions
  #    - CompuMethods for the ApplicationDataTypes
  #    - SwcBswMapping
  #    - BswCalledEntitys
  # - rba_IoSigPwm_Static_BSWMD.arxml (static content based on our template file)
  #    - ProvidedEntrysRefs
  #    - BswModuleDependencys
  #    - BswModuleEntrys

  ##########################################################################################################
  #                                             SWCD file
  ##########################################################################################################
  # Following information is needed in the SWCD file:
  # - ClientServerInterfaces with description of operations and errors
  # - SwcImplementation
  # - Ports
  # - Events
  # - PortApiOptions with PortDefinedArgumentValues
  #   - RunnableEntitys
  # Unfortunately it's at the moment not possible to generate the needed elements with the help of
  # rba_ArxmlGen, so the SWCD file has to be generated with own Perl library functions.

  my $nameInterface_s        = $nameComponent_s . '_Service';

  # Generate the header of the file
  my %arxmlContextSwcd_h;
  rba_IoSigPwm_Arxml_Ext::ArxmlFileBegin( \%arxmlContextSwcd_h, $nameAction_s, $arxmlVersion_s );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'RB' );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'RBA' );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, $nameComponent_s );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );

  # Generate the client/server interfaces
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'PortInterfaces' );
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'ELEMENTS' );

  rba_IoSigPwm_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );
  rba_IoSigPwm_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', $nameInterface_s );
  rba_IoSigPwm_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'IS-SERVICE', 'true' );
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'OPERATIONS' );
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'Service' )
    {
      rba_IoSigPwm_Arxml_Ext::ArxmlClientServerOperation( \%arxmlContextSwcd_h, $nameInterface_s, $dataOperation_ph );
    }
  }
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'OPERATIONS' );
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigPwm_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', 'E_NOT_OK' );
  rba_IoSigPwm_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'ERROR-CODE', '1' );
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );

  rba_IoSigPwm_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'PortInterfaces' );

  # Generate the service component type (including internal behavior)
  my @dataRunnables_a = ();
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'Service' )
    {
      push @dataRunnables_a,
      {
        'ShortName'   => $dataOperation_ph->{'ShortName'},
        'Symbol'      => $dataOperation_ph->{'Symbol'},
        'IsReentrant' => 'true'
      };
    }
  }
  my @dataPPorts_a                      = ();
  my @dataRPorts_a                      = ();
  my @dataOperationInvokedEvents_a      = ();
  my @dataPortApiOptions_a              = ();
  my @dataSynchronousServerCallPoints_a = ();

  # create module specific ports
  foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'SignalId'} } ) ) )
  {
    my $idSignal_s = $ecucSignals_ph->{'SignalId'}->{$nameSignal_s};
    push @dataPPorts_a,
    {
      'ShortName' => $nameSignal_s,
      'Interface' => $nameInterface_s
    };

    foreach my $dataOperation_ph ( @{$dataOperations_pa} )
    {
      my $isOperationEnabled_s = 0;
      if ( $dataOperation_ph->{'Interface'} eq 'Service' )
      {
        $isOperationEnabled_s = 1;
      }
      if ($isOperationEnabled_s)
      {
        my $nameOperationInvokedEvent_s = "OIE_" . $dataOperation_ph->{'EventPrefix'} . '_' . $nameSignal_s;
        push @dataOperationInvokedEvents_a,
        {
          'ShortName'          => $nameOperationInvokedEvent_s,
          'OperationInterface' => $nameInterface_s,
          'OperationName'      => $dataOperation_ph->{'ShortName'},
          'InvokedOnPPort'     => $nameSignal_s,
          'StartRunnable'      => $dataOperation_ph->{'ShortName'}
        };
      }
    }
    push @dataPortApiOptions_a,
    {
      'ShortName' => 'PDA_' . $nameSignal_s,
      'PPort'     => $nameSignal_s,
      'Type'      => 'rba_IoSigPwm_idSignal_tu16',
      'Value'     => $idSignal_s
    };
  }
  rba_IoSigPwm_Arxml_Ext::ArxmlServiceComponentType(
    \%arxmlContextSwcd_h,
    {
      'ShortName'        => $nameComponent_s,
      'PPorts'           => \@dataPPorts_a,
      'RPorts'           => \@dataRPorts_a,
      'InternalBehavior' => {
        'ShortName'      => 'SwcInternalBehavior',
        'DataTypeMappingSetRef' => '/RB/RBA/rba_IoSigPwm/DataTypeMappingSets/DataTypeMappingSet',
        'Events'         => { 'OperationInvoked' => \@dataOperationInvokedEvents_a },
        'PortApiOptions' => \@dataPortApiOptions_a,
        'Runnables'      => \@dataRunnables_a
      }
    }
  );

  # Generate the component implementation section
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'SwcImplementations' );
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigPwm_Arxml_Ext::ArxmlSwcImplementation(
    \%arxmlContextSwcd_h,
    {
      'ShortName'        => $nameComponent_s,
      'Component'        => $nameComponent_s,
      'InternalBehavior' => 'SwcInternalBehavior',
      'SwcBswMappingRef' => '/RB/RBA/' . $nameComponent_s . '/SwcBswMappings/' . $nameComponent_s
    }
  );
  rba_IoSigPwm_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'SwcImplementations' );


  # Generate the footer of the file and write the file contents to the output file
  rba_IoSigPwm_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, $nameComponent_s );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'RBA' );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'RB' );
  rba_IoSigPwm_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigPwm_Arxml_Ext::ArxmlFileEnd( \%arxmlContextSwcd_h, $nameComponent_s . '_Cfg_SWCD.arxml', $dirDestination_s );
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
# $_[4]: Reference to (already prepared) device information [IN]
# $_[5]: Reference to (already prepared) signal information [IN]
# $_[6]: Reference to (already prepared) calibration support information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgH
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $ecucDevices_ph   = $_[4];
  my $ecucSignals_ph   = $_[5];
  my $calibInfo_ph     = $_[6];
  my $nameTemplateFile_s = 'rba_IoSigPwm_Cfg.ht';
  my $nameGenFile_s      = 'rba_IoSigPwm_Cfg.h';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwm', $dirSource_s.$nameTemplateFile_s);

  # Fill out the RBA_IOSIGPWM_SW_VERSIONS section
  my $swVersions_s = CreateDefine('RBA_IOSIGPWM_SW_MAJOR_VERSION', RBA_IOSIGPWM_SW_MAJOR_VERSION);
  $swVersions_s .= CreateDefine('RBA_IOSIGPWM_SW_MINOR_VERSION', RBA_IOSIGPWM_SW_MINOR_VERSION);
  $swVersions_s .= CreateDefine('RBA_IOSIGPWM_SW_PATCH_VERSION', RBA_IOSIGPWM_SW_PATCH_VERSION);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_SW_VERSIONS\/>\n/$swVersions_s/;

  # Fill In the RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT setting
  my $ecucDevErrorDetect_s = ($ecucGeneral_ph->{'rba_IoSigPwm_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF';
  my $contentsTempFile_s = CreateDefine('RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT',$ecucDevErrorDetect_s);
  $contentsTempFile_s =~ s/\n$//; # Delete extra new line
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT\/>/$contentsTempFile_s/;

  # Fill In the RBA_IOSIGPWM_CFG_VERSION_INFO_API setting
  my $ecucVersionInfoApi_s = ($ecucGeneral_ph->{'rba_IoSigPwm_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF';
  my $contentsTempGenFile_s = CreateDefine('RBA_IOSIGPWM_CFG_VERSION_INFO_API',$ecucVersionInfoApi_s);
  $contentsTempGenFile_s =~ s/\n$//; # Delete extra new line
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_VERSION_INFO_API\/>/$contentsTempGenFile_s/;

  # Fill out the RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT setting
  my $ecucCalibrationSupport_s = "STD_OFF";
  my $calSupport_s= keys(%{$calibInfo_ph});
  if( $calSupport_s > 0 )
  {
      $ecucCalibrationSupport_s = "STD_ON";
  }
  $ecucCalibrationSupport_s = CreateDefine('RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT', $ecucCalibrationSupport_s);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT\/>\n/$ecucCalibrationSupport_s/;

  # Fill In the RBA_IOSIGPWM_CFG_NUM_DEVICE_TYPES setting
  my $numDevices_s = keys(%{$ecucDevices_ph});
  my $contentsNumDevFile_s .= CreateDefine('RBA_IOSIGPWM_CFG_NUM_DEVICES',$numDevices_s);
  $contentsNumDevFile_s =~ s/\n$//; # Delete extra new line
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_NUM_DEVICE_TYPES\/>/$contentsNumDevFile_s/;

  # Fill out the RBA_IOSIGPWM_CFG_DEVICE_TYPES section
  my $codeDeviceTypeDefines_s = '';
  my $numDeviceTypeDefines_s  = 0;
  foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
  {
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigPwm_DeviceCompName'};
    $codeDeviceTypeDefines_s .= CreateDefine('RBA_IOSIGPWM_CFG_DEVICE_TYPE_'. uc($nameDevice_s),
                                $numDeviceTypeDefines_s);
    $codeDeviceTypeDefines_s  =~ s/\n$//; # Delete extra new line
    $codeDeviceTypeDefines_s .= " // Device driver name: $ecucDeviceCompName_s\n";
    $numDeviceTypeDefines_s += 1;
  }
  $codeDeviceTypeDefines_s =~ s/\n$//; # Delete extra new line
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_DEVICE_TYPES\/>/$codeDeviceTypeDefines_s/;

  # Fill out the RBA_IOSIGPWM_CFG_NUM_SIGNALS setting
  my $numSignals_s = keys(%{$ecucSignals_ph->{'SignalNames'}});
  $numSignals_s = CreateDefine('RBA_IOSIGPWM_CFG_NUM_SIGNALS',$numSignals_s);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_NUM_SIGNALS\/>\n/$numSignals_s/;

  # Fill out the RBA_IOSIGPWM_CFG_SIGNAL_NAMES section
  my $codeSignalNameDefines_s = '';

  foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'SignalNames'}})))
  {
    my $nameSignalCustSpec_s = $ecucSignals_ph->{'SignalNames'}->{$nameSignal_s};
    my $numSignalNameDefines_s = $ecucSignals_ph->{'SignalId'}->{$nameSignal_s};
    $codeSignalNameDefines_s .= CreateDefine('rba_IoSigPwmConf_rba_IoSigPwm_Signal_'. $nameSignal_s,$numSignalNameDefines_s);
    $codeSignalNameDefines_s  =~ s/\n$//; # Delete extra new line
    $codeSignalNameDefines_s .= ($nameSignalCustSpec_s eq $nameSignal_s) ?
                                "\n" : " // Customer-specific name: $nameSignalCustSpec_s\n";
  }
  $codeSignalNameDefines_s =~ s/\n$//; # Delete extra new line
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_SIGNAL_NAMES\/>/$codeSignalNameDefines_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToDevices: Pushes configuration data to the registered device modules
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToDevices
{
   my $nameAction_s   = $_[0];
   my $ecucDevices_ph = $_[1];
   my $ecucSignals_ph = $_[2];

   # Check if configuration is available
  if(defined $ecucDevices_ph && defined $ecucSignals_ph)
  {
    # Loop over all registered devices
    foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
    {
      # Loop over all post-build data sets
      foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
      {
          # Extract the variant name from the data set name
          my $nameVariant_s = GetPostBuildVariantName($nameAction_s,$nameDataSet_s);
          my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigPwm_DeviceCompName'};
          my @ecucDeviceSignals_a  = ();
          # Loop over all signals in the current post-build data set
          foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}})))
          {
            my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
            my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigPwm_ConnectedTo'};
            # Note: It is pre-checked already that all ConnectedTo settings of a signal point to the same device type,
            #       so taking the device type from the first ConnectedTo instance is sufficient for the decision below
            my $ecucSignalDeviceType_s = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_pa->[0]);
            if ($ecucSignalDeviceType_s eq $nameDevice_s)
            {
              my @ecucSignalConnectors_a;
              for (my $idxConnector_s = 0; $idxConnector_s < @{$ecucSignalConnectedTo_pa}; $idxConnector_s++)
              {
                my %ecucSignalConnector_h = ( 'content' => $ecucSignalConnectedTo_pa->[$idxConnector_s]);
                push(@ecucSignalConnectors_a, \%ecucSignalConnector_h);
              }
              my %ecucSignalPushData_h = (
              $ecucDeviceCompName_s . '_SignalPwm__KEY'      => { 'content' => $nameSignal_s },
              $ecucDeviceCompName_s . '_Connector'           => \@ecucSignalConnectors_a,
              );

              # Clock Base (optional parameter)
              if (exists ($ecucSignal_ph->{'rba_IoSigPwm_ClockBase'}))
              {
                $ecucSignalPushData_h{$ecucDeviceCompName_s.'_ClockBase'} = {'content' => $ecucSignal_ph
                                                                                       ->{'rba_IoSigPwm_ClockBase'}};
              }

              # Channel Class
              $ecucSignalPushData_h{$ecucDeviceCompName_s.'_ChannelClass'} = {'content' => $ecucSignal_ph
                                                                                       ->{'rba_IoSigPwm_ChannelClass'}};

              # Max Period (optional parameter)
              if (exists ($ecucSignal_ph->{'rba_IoSigPwm_MaxPeriod'}))
              {
                $ecucSignalPushData_h{$ecucDeviceCompName_s.'_MaxPeriod'} = {'content' => $ecucSignal_ph
                                                                                       ->{'rba_IoSigPwm_MaxPeriod'}};
              }

              # CustSpec Name (optional parameter)
              if (exists($ecucSignal_ph->{'rba_IoSigPwm_0CustSpecName'}))
              {
                $ecucSignalPushData_h{$ecucDeviceCompName_s . '_CustSpecName'} = { 'content' => $ecucSignal_ph
                                                                                     ->{'rba_IoSigPwm_0CustSpecName'} };
              }

              # Min Period (optional parameter)
              if (exists ($ecucSignal_ph->{'rba_IoSigPwm_MinPeriod'}))
              {
                $ecucSignalPushData_h{$ecucDeviceCompName_s.'_MinPeriod'} = {'content' => $ecucSignal_ph
                                                                                       ->{'rba_IoSigPwm_MinPeriod'}};
              }

              # InitStrategy (optional parameter)
              if (exists ($ecucSignal_ph->{'rba_IoSigPwm_InitStrategy'}))
              {
                $ecucSignalPushData_h{$ecucDeviceCompName_s.'_InitStrategy'} = {'content' => $ecucSignal_ph
                                                                                       ->{'rba_IoSigPwm_InitStrategy'}};
              }

              # Polarity
              $ecucSignalPushData_h{$ecucDeviceCompName_s.'_Polarity'} = {'content' => $ecucSignal_ph
                                                                                    ->{'rba_IoSigPwm_Polarity'}};

              # Duty cycle
              $ecucSignalPushData_h{$ecucDeviceCompName_s.'_InitDutyCycle'} = {'content' => $ecucSignal_ph
                                                                                      ->{'rba_IoSigPwm_InitDutyCycle'}};

              # Period
              $ecucSignalPushData_h{$ecucDeviceCompName_s.'_InitPeriod'} = {'content' => $ecucSignal_ph
                                                                                     ->{'rba_IoSigPwm_InitPeriod'}};

              # OutDiagCurrent (optional parameter)
              if (defined ($ecucSignal_ph->{'rba_IoSigPwm_OutDiagCurrent'}))
              {
                  $ecucSignalPushData_h{$ecucDeviceCompName_s.'_OutDiagCurrent'} = {'content' => $ecucSignal_ph
                                                                                   ->{'rba_IoSigPwm_OutDiagCurrent'}};
              }

              # OutProtectStrategy (optional parameter)
              if (exists ($ecucSignal_ph->{'rba_IoSigPwm_OutProtectStrategy'}))
              {
                $ecucSignalPushData_h{$ecucDeviceCompName_s.'_OutProtectStrategy'} = {'content' => $ecucSignal_ph
                                                                                 ->{'rba_IoSigPwm_OutProtectStrategy'}};
              }

              # Notification (optional parameter)
              if (exists ($ecucSignal_ph->{'rba_IoSigPwm_Notification'}))
              {
                $ecucSignalPushData_h{$ecucDeviceCompName_s.'_Notification'} = {'content' => $ecucSignal_ph
                                                                                       ->{'rba_IoSigPwm_Notification'}};
              }

              # Test Pulse time parameters (optional)
              if( $ecucSignal_ph->{'rba_IoSigPwm_Diagnosis'} )
              {
                 if (exists($ecucSignal_ph->{'rba_IoSigPwm_DiagTestPulseDurActive'}))
                 {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_DiagTestPulseDurActive'} =
                       { 'content' => $ecucSignal_ph->{'rba_IoSigPwm_DiagTestPulseDurActive'}->{'content'} };
                 }
                 if (exists($ecucSignal_ph->{'rba_IoSigPwm_DiagTestPulseDurIdle'}))
                 {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_DiagTestPulseDurIdle'} =
                       { 'content' => $ecucSignal_ph->{'rba_IoSigPwm_DiagTestPulseDurIdle'}->{'content'} };
                 }
               }

              push(@ecucDeviceSignals_a, \%ecucSignalPushData_h);
            }
          }
          # Push all signal info collected in the current post-build data set to the current device
          # (even if no signals are there for this device; this makes sure that all addressed devices
          # get the same collection of data sets as the IoSigIf origin)
          my %ecucDevicePushData_h = (
              $ecucDeviceCompName_s . '__KEY'      => { 'content' => $ecucDeviceCompName_s },
              $ecucDeviceCompName_s . '_ConfigSet' =>
              {
                  $ecucDeviceCompName_s . '_ConfigSet__KEY' => { 'content' =>  $ecucDeviceCompName_s . '_ConfigSet'
                                                                  . $nameVariant_s },
                  $ecucDeviceCompName_s . '_SignalPwm'      => \@ecucDeviceSignals_a
              }
          );
          conf_process::Push('rba_IoSigPwm', [$ecucDeviceCompName_s], [\%ecucDevicePushData_h],
                             "/RB/RBA/$ecucDeviceCompName_s/EcucModuleDefs");
      }
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToDiag: Pushes configuration data to the registered Diag modules
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToDiag
{
  my $nameAction_s   = $_[0];
  my $ecucDevices_ph = $_[1];
  my $ecucSignals_ph = $_[2];
  my $ecucDeviceCompName_s='rba_IoDiagPs';
  my $signalsWithDiagnosis_s = 0;

  # Check if configuration is available
  if(defined $ecucDevices_ph && defined $ecucSignals_ph)
  {
    # Extract the hash containing the postbuild datasets
    my $dataSets_ph = $ecucSignals_ph->{'DataSetsSignals'};
    #Loop over all postbuild datasets
    foreach my $postBuildCfg_s (sort(keys(%{$dataSets_ph})))
    {
      # Get the post build dataset's ID
      my $nameVariant_s = GetPostBuildVariantName($nameAction_s,$postBuildCfg_s);
      # Extract the hash containing the signals for this postbuild dataset
      my $signals_ph = $dataSets_ph->{$postBuildCfg_s};
      my @ecucDeviceSignals_a;
      # Loop over all signals
      foreach my $signalName_s (sort(keys(%{$signals_ph})))
      {
        # Extract the hash containing one signal
        my $signal_h = $signals_ph->{$signalName_s};
        my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$postBuildCfg_s}->{$signalName_s};
        # Loop over all connectors for this signal and create array of connectors
        my $ecucSignalConnectedTo_pa = $signal_h->{'rba_IoSigPwm_ConnectedTo'};
        my @ecucSignalConnectors_a;
        for (my $idxConnector_s = 0; $idxConnector_s < @{$ecucSignalConnectedTo_pa}; $idxConnector_s++)
        {
            my %ecucSignalConnector_h = ( 'content' => $ecucSignalConnectedTo_pa->[$idxConnector_s]);
            push(@ecucSignalConnectors_a, \%ecucSignalConnector_h);
        }
        # Create hash for mandatory elements of the configuration data
        my %pushData_h = (
        $ecucDeviceCompName_s.'_SignalPwm__KEY' => {'content' => $signalName_s},
        $ecucDeviceCompName_s.'_Calibratable'   => { 'content' => $ecucSignals_ph->{'DataSetsSignals'}->{$postBuildCfg_s}->{$signalName_s}->{'rba_IoSigPwm_Calibratable'} },
        $ecucDeviceCompName_s.'_ConnectedTo'   => \@ecucSignalConnectors_a,
        $ecucDeviceCompName_s.'_SignalIdentifier'   => {'content' =>$ecucSignals_ph->{'SignalId'}->{$signalName_s}}
        );

        if ($signal_h->{'rba_IoSigPwm_Diagnosis'})
        {
          $signalsWithDiagnosis_s++;

          my %ecucSignalDiagData_h;
          $ecucSignalDiagData_h{'rba_IoDiagPs_Diag__KEY'} = 'rba_IoDiagPs_Diag';

          # Dynamically create Dem event for OL error (optional parameter)
          $ecucSignalDiagData_h{$ecucDeviceCompName_s.'_DynCreate_RBA_IODIAGPS_OL'} =
                                           {'content' => $ecucSignal_ph->{'rba_IoSigPwm_DynCreate_RBA_IODIAGPS_OL'}};

          # Dynamically create Dem event for OT error (optional parameter)
          $ecucSignalDiagData_h{$ecucDeviceCompName_s.'_DynCreate_RBA_IODIAGPS_OT'} =
                                           {'content' => $ecucSignal_ph->{'rba_IoSigPwm_DynCreate_RBA_IODIAGPS_OT'}};

          # Dynamically create Dem event for SCB error (optional parameter)
          $ecucSignalDiagData_h{$ecucDeviceCompName_s.'_DynCreate_RBA_IODIAGPS_SCB'} =
                                           {'content' => $ecucSignal_ph->{'rba_IoSigPwm_DynCreate_RBA_IODIAGPS_SCB'}};

          # Dynamically create Dem event for SCG error (optional parameter)
          $ecucSignalDiagData_h{$ecucDeviceCompName_s.'_DynCreate_RBA_IODIAGPS_SCG'} =
                                           {'content' => $ecucSignal_ph->{'rba_IoSigPwm_DynCreate_RBA_IODIAGPS_SCG'}};

          # Monitored component (optional parameter)
          if (exists ($ecucSignal_ph->{'rba_IoSigPwm_DiagMonitoredComp'}))
          {
          $ecucSignalDiagData_h{$ecucDeviceCompName_s.'_DiagMonitoredComp'} =
                                           {'content' => $ecucSignal_ph->{'rba_IoSigPwm_DiagMonitoredComp'}};
          }

          # Other monitored component (optional parameter)
          if (exists ($ecucSignal_ph->{'rba_IoSigPwm_DiagMonitoredCompOther'}))
          {
          $ecucSignalDiagData_h{$ecucDeviceCompName_s.'_DiagMonitoredCompOther'} =
                                           {'content' => $ecucSignal_ph->{'rba_IoSigPwm_DiagMonitoredCompOther'}};
          }

          if( $signal_h->{'rba_IoSigPwm_DiagTestPulse'} eq '0' )
          {
            $ecucSignalDiagData_h{'rba_IoDiagPs_DiagTestPulse'} = 'false';
          }
          else
          {
            $ecucSignalDiagData_h{'rba_IoDiagPs_DiagTestPulse'} = 'true';
          }
          my @diagFaultDemEventParameters_a = (
          '_DiagDemEventSCB',
          '_DiagDemEventSCG',
          '_DiagDemEventOL',
          '_DiagDemEventOT'
          );

          foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
          {
            my $diagFaultDemEvent_s;
            $diagFaultDemEvent_s = $signal_h->{'rba_IoSigPwm_DiagnosisDemEvents'}
                                            ->{'rba_IoSigPwm' . $diagFaultDemEventParameter_s}->{'content'};
            if ( defined($diagFaultDemEvent_s) )
            {
              $ecucSignalDiagData_h{'rba_IoDiagPs' . $diagFaultDemEventParameter_s} = $diagFaultDemEvent_s;
            }
          }
          $pushData_h{'rba_IoDiagPs_Diag'} = \%ecucSignalDiagData_h;
        }
        push (@ecucDeviceSignals_a, \%pushData_h);
      }
      # Push all signal info collected in the current post-build data set to the Diag Module
      # get the same collection of data sets as the IoSigIf origin)
      my %pushDataPwm_h = (
      $ecucDeviceCompName_s.'__KEY'      => {'content' => $ecucDeviceCompName_s},
      $ecucDeviceCompName_s.'_ConfigSet' => {
        $ecucDeviceCompName_s.'_ConfigSet__KEY' => {'content' => $ecucDeviceCompName_s.'_ConfigSet'.$nameVariant_s},
        $ecucDeviceCompName_s.'_SignalPwm'         => [@ecucDeviceSignals_a],
      }
      );

      # Push only, if diagnosis is requested for at least one signal
      if( $signalsWithDiagnosis_s > 0 )
      {
        conf_process::Push('rba_IoSigPwm', [$ecucDeviceCompName_s], \%pushDataPwm_h,
                           "/RB/RBA/$ecucDeviceCompName_s/EcucModuleDefs");
      }
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToIoSigPwm: Pushes configuration data to the IoSigPwm modules
#
# In previous version of rba_IoSigIfAdapt_PwmOut the signal name and appar structure for PWM signal is used as string,
# (Which means the during function call the signal from function call will be replaced with generated Signal ID)
# But during DELib function call the Signal information is Passed as Pointer reference so the replacement doesn't takes
# place For Example In the Delib there is a call in delib_elecactr.c:
# Pwm_Out(sig_O_P_PWMOut, *msg->rHWE, &PWM_Local);
# sig_O_P_PWMOut is not defined
# So during compilation due to miss-match in data structure of DELib function call compiler error was created, so to
# avoid this error in rba_IoSigIfAdapt_PwmOut layer the signal names of PwmOut signals are defined as numerical
# (SignalId) and for mapping Pwmout_appar_t is created with name as PwmSignal_SignalId_cal.
# ID's for PWM signals are created in IoSigPwm Layer ,Appar structures are created in rba_IoSigIfAdapt_PwmOut so to
# have same ID's in both the layers rba_IoSigPwm_SignalId tag is introduced in IoSigPwm Layer. This
# rba_IoSigPwm_SignalId will be Forward to IoSigPwm Layer by itself ,in rba_IoSigIfAdapt_PwmOut layer Signal ID's are
# read from the tag and depends On signal request in adapter layer signal definition and appar structure will be
# created in rba_IoSigIfAdapt_PwmOut layer.
#
# Known Issue:
# With this approach there could be a problem for the components which expects Appar structure with pwm_Signalname_call
# because as of now in DGSB no function call is reported as problem, the problem will be responded in
# such a process updates.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToIoSigPwm
{
  my $nameAction_s   = $_[0];
  my $ecucSignals_ph = $_[1];

  # Check if configuration is available
  if(defined $ecucSignals_ph)
  {
    # Loop over all post-build data sets
    foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
    {
      # Extract the variant name from the data set name
      my $nameVariant_s = GetPostBuildVariantName($nameAction_s,$nameDataSet_s);
      my @ecucDeviceSignals_a  = ();
      # Loop over all signals in the current post-build data set
      foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}})))
      {
        my %ecucSignalPushData_h = (
        'rba_IoSigPwm_Signal__KEY'      => { 'content' => $nameSignal_s },
        'rba_IoSigPwm_SignalId'           => {'content' => $ecucSignals_ph->{'SignalId'}{$nameSignal_s}},
        );
        push(@ecucDeviceSignals_a, \%ecucSignalPushData_h);
      }
      # Push all signal info collected in the current post-build data set to the current device
      # (even if no signals are there for this device; this makes sure that all addressed devices
      # get the same collection of data sets as the IoSigIf origin)
      my %ecucDevicePushData_h = (
          'rba_IoSigPwm__KEY'      => { 'content' => 'rba_IoSigPwm'},
          'rba_IoSigPwm_ConfigSet' =>
          {
              'rba_IoSigPwm_ConfigSet__KEY' => { 'content' =>  'rba_IoSigPwm_ConfigSet' . $nameVariant_s },
              'rba_IoSigPwm_Signal'         => \@ecucDeviceSignals_a
          }
      );
      conf_process::Push('rba_IoSigPwm', ['rba_IoSigPwm'], [\%ecucDevicePushData_h],
                         "/RB/RBA/rba_IoSigPwm/EcucModuleDefs");
    }
  }
}

#---------------------------------------------------------------------------------------------------
#
# GenerateEmptyFiles
#
# Generates empty template files
#
# parameters:
# $_[0]: Name of the invoking action
# $_[1]: Destination directory for generated header files
# $_[2]: Destination directory for generated source files
# $_[3]: Destination directory for generated arxml files
# $_[4]: Source directory of template files [IN]
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GenerateEmptyFiles
{
  # Store supplied information
  my $nameAction_s            = $_[0];
  my $dirDestinationHeader_s  = $_[1];
  my $dirDestinationSources_s = $_[2];
  my $dirDestinationArxml_s   = $_[3];
  my $dirSource_s             = $_[4];

  # Create empty file rba_IoSigPwm_PBcfg.c
  my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  my $nameGenFile_s = 'rba_IoSigPwm_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigPwm_PBcfg.h
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s = 'rba_IoSigPwm_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationHeader_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigPwm_Cfg.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s = 'rba_IoSigPwm_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoSigPwm_Cfg.h
  $contentsGenFile_s ="/* IoSigPwm Component is Deactivated*/\n"
  . "\n#ifndef RBA_IOSIGPWM_CFG_H"
  . "\n#define RBA_IOSIGPWM_CFG_H\n\n";
  $contentsGenFile_s .= CreateDefine( 'RBA_IOSIGPWM_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "\n#endif";
  $nameGenFile_s = 'rba_IoSigPwm_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationHeader_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoSigPwm_Cfg_Cal.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoSigPwm_Cfg_Cal.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

  # Minimum content for empty SWCD or BSWMD arxml files
  # This content is needed as minimum to prevent errors with the RTE generator
  my $arxmlMinContent_s = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
  . "<AUTOSAR xmlns='http://autosar.org/schema/r4.0' "
  . "xmlns:xsi='http://www.w3.org/2001/XMLSchema-instance' "
  . "xsi:schemaLocation='http://autosar.org/schema/r4.0 autosar_4-0-2.xsd'>\n"
  . "</AUTOSAR>\n";

  # Create file rba_IoSigPwm_Static_BSWMD.arxml
  $contentsGenFile_s = $arxmlMinContent_s;
  $nameGenFile_s     = 'rba_IoSigPwm_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationArxml_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoSigPwm_Cfg_SWCD.arxml
  $contentsGenFile_s = $arxmlMinContent_s;
  $nameGenFile_s     = 'rba_IoSigPwm_Cfg_SWCD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationArxml_s . $nameGenFile_s, $contentsGenFile_s );

} ## end sub GenerateEmptyFiles

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) device information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgC
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucDevices_ph   = $_[3];
  my $nameTemplateFile_s = 'rba_IoSigPwm_Cfg.ct';
  my $nameGenFile_s      = 'rba_IoSigPwm_Cfg.c';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwm', $dirSource_s.$nameTemplateFile_s);

  # Fill out the RBA_IOSIGPWM_CFG_DEVICE_INCLUDES section
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
  {
    my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigPwm_DeviceHeader'};
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigPwm_DeviceCompName'};
    $codeDeviceIncludes_s .= "#include \"$ecucDeviceHeader_s\"\n";
    $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                             "_AR_RELEASE_MAJOR_VERSION) || (" . uc($ecucDeviceCompName_s) .
                             "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))\n";
    $codeDeviceIncludes_s .= "#error \"AUTOSAR major version undefined or mismatched\"\n";
    $codeDeviceIncludes_s .= "#endif\n";
    $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                             "_AR_RELEASE_MINOR_VERSION) || (" . uc($ecucDeviceCompName_s) .
                             "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))\n";
    $codeDeviceIncludes_s .= "#error \"AUTOSAR minor version undefined or mismatched\"\n";
    $codeDeviceIncludes_s .= "#endif\n";
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill out the RBA_IOSIGPWM_CFG_DEVICE_LIST section
  my $codeDeviceList_s = '';
  my $numDevices_s = keys(%{$ecucDevices_ph});
  $codeDeviceList_s .= "const rba_IoSigPwm_DeviceInterface_tst * const rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast";
  $codeDeviceList_s .= "[RBA_IOSIGPWM_CFG_NUM_DEVICES] =\n";
  $codeDeviceList_s .= "{\n";
  foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
  {
    my $ecucDeviceDescName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigPwm_DeviceDescName'};
    $codeDeviceList_s .= "    &$ecucDeviceDescName_s,\n";
  }
  $codeDeviceList_s =~ s/,$//; # Delete last comma
  $codeDeviceList_s .= "};";

  # Insert generated declarations into template
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_DEVICE_LIST\/>/$codeDeviceList_s/;
  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgC: Generates the post-build time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal information [IN]
# $_[4]: Reference to (already prepared) device information [IN]
# $_[5]: Reference to unique dataset information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePBcfgC
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucSignals_ph   = $_[3];
  my $ecucDevices_ph   = $_[4];
  my $uniqueList_ph    = $_[5];
  my $nameTemplateFile_s = 'rba_IoSigPwm_PBcfg.ct';
  my $nameGenFile_s      = 'rba_IoSigPwm_PBcfg.c';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwm', $dirSource_s.$nameTemplateFile_s);

  # Convert PB data set unique list into PB data assignment list
  my $assignmentsubList_ph = ();

  # loop over the PB data set unique list
  foreach my $currDataSetName_s (sort keys %{$uniqueList_ph})
  {
      # copy data set name to the assignment list
      $assignmentsubList_ph->{$currDataSetName_s} = $currDataSetName_s;

      foreach my $currSubSetName_s (@{$uniqueList_ph->{$currDataSetName_s}})
      {
          # copy data set name to the assignment list
          $assignmentsubList_ph->{$currSubSetName_s} = $currDataSetName_s;
      }
  }

   # Fill out the RBA_IOSIGPWM_ID_PBCFG_DATASETS section
   my $datasetId_s = '';
   my $datasetIdValue_s = 0;
   foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
   {
       $datasetId_s .= "// Index of data set \"$nameDataSet_s\"\n";
       $datasetId_s .= "const rba_IoSigPwm_ConfigType ".$nameDataSet_s." = ".$datasetIdValue_s.";\n";
       $datasetIdValue_s = $datasetIdValue_s + 1;
   }
   $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the RBA_IOSIGPWM_CFG_SIGNAL_LISTS section
  my $numSignals_s = keys(%{$ecucSignals_ph->{'SignalNames'}});
  my $codeSignalLists_s = '';
  # Check for existence of signal configuration
  if ( $numSignals_s > 0)
  {
      foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
      {
          if ( $nameDataSet_s eq $assignmentsubList_ph->{$nameDataSet_s} )
          {
              $codeSignalLists_s .= "\n";
              $codeSignalLists_s .= "// Array of descriptors of all signals used in data set \"$nameDataSet_s\"\n";
              $codeSignalLists_s .= "static const rba_IoSigPwm_SignalConfig_tst " . $nameDataSet_s .
                                "SignalDescs_acst[RBA_IOSIGPWM_CFG_NUM_SIGNALS] =\n";
              $codeSignalLists_s .= "{\n";
              foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}})))
              {
                  my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
                  my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigPwm_ConnectedTo'};
                  # Only first connection is relevant (parallel connections are handled on lower layers)
                  my $ecucSignalDeviceType_s     = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_pa->[0]);
                  my $ecucDeviceCompName_s       =  $ecucDevices_ph->{$ecucSignalDeviceType_s}
                                                                   ->{'rba_IoSigPwm_DeviceCompName'};
                  my $ecuSignalId_s              = $ecucDeviceCompName_s ."Conf_".$ecucDeviceCompName_s .
                                                   "_SignalPwm_" .$nameSignal_s;
                  $codeSignalLists_s .= "    {\n";
                  $codeSignalLists_s .= "        // Signal \"$nameSignal_s\"\n";
                  $codeSignalLists_s .= "        RBA_IOSIGPWM_CFG_DEVICE_TYPE_" . uc($ecucSignalDeviceType_s) . ",\n";
                  $codeSignalLists_s .= "        $ecuSignalId_s\n";
                  $codeSignalLists_s .= "    },\n";
              }
              $codeSignalLists_s =~ s/,$//; # Delete last comma
              $codeSignalLists_s .= "};\n";
          }
      }
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_SIGNAL_LISTS\/>/$codeSignalLists_s/;

  # Fill out the RBA_IOSIGPWM_PBCFG_DEVICE_INCLUDES section
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
  {
    my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigPwm_DeviceHeader'};
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigPwm_DeviceCompName'};
    $codeDeviceIncludes_s   .= GenerateInclude($ecucDeviceHeader_s, $ecucDeviceCompName_s);
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_PBCFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill out the RBA_IOSIGPWM_PBCFG_DATA_SETS section
  my $codeDataSets_s = '';
  $codeDataSets_s .= "// Array with all configured post build data sets\n";
  $codeDataSets_s .= "const rba_IoSigPwm_PbConfig_tst rba_IoSigPwm_PbConfigTable_ast[RBA_IOSIGPWM_NUM_CONFIGSETS] =\n";
  $codeDataSets_s .= "{\n";
  foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
  {
       $codeDataSets_s .= "    {\n";
       # Check for existence of signal configuration
       if ( $numSignals_s > 0)
       {
           # Add unique PB data sets to the array, only
           $codeDataSets_s .= "        ".$assignmentsubList_ph->{$nameDataSet_s}."SignalDescs_acst\n";
       }
       else
       {
           # Create Nullpointer to avoid declaration of array with size zero
           $codeDataSets_s .= "        NULL_PTR\n";
       }
       $codeDataSets_s .= "    },\n";
  }
  $codeDataSets_s =~ s/,$//; # Delete last comma
  $codeDataSets_s .= "};\n";
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_PBCFG_DATA_SETS\/>/$codeDataSets_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgH: Generates the post-build time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePBcfgH
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucSignals_ph   = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigPwm_PBcfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwm', $dirSource_s . $nameTemplateFile_s);

  # Fill out the RBA_IOSIGPWM_NUM_PBCFG_DATASETS section
  my $numDataSets_s = keys(%{$ecucSignals_ph->{'DataSetsSignals'}});
  my $numDataSetsDefine_s = CreateDefine('RBA_IOSIGPWM_NUM_CONFIGSETS',$numDataSets_s);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_NUM_PBCFG_DATASETS\/>\n/$numDataSetsDefine_s/;

  # Fill out the RBA_IOSIGPWM_NEWID_PBCFG_DATASETS and RBA_IOSIGPWM_ID_PBCFG_DATASETS section
  my $datasetId_s = '';
  my $datasetNewId_s = '';
  my $nameVariant_s;
  foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
  {
    $datasetId_s .= "extern const rba_IoSigPwm_ConfigType " . $nameDataSet_s . ";\n";

	if ($numDataSets_s > 1)
	{
	     $nameVariant_s = GetPostBuildVariantName($nameAction_s, $nameDataSet_s);
    }
    else
    {
         $nameVariant_s = '';
    }
    $datasetNewId_s .= CreateDefine('rba_IoSigPwm_Config'.$nameVariant_s, $nameDataSet_s);
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_NEWID_PBCFG_DATASETS\/>\n/$datasetNewId_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the RBA_IOSIGPWM_PBCFG_DATASETS section
  my $datasetTable_s = '';
  $datasetTable_s = "extern const rba_IoSigPwm_PbConfig_tst rba_IoSigPwm_PbConfigTable_ast[RBA_IOSIGPWM_NUM_CONFIGSETS];\n";
  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_PBCFG_DATASETS\/>\n/$datasetTable_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigPwm_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgCalibC: Generates code for evaluation of calibration variables
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) calibration information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgCalC
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $calInfo_ph       = $_[3];

my $compName_s = "rba_IoSigPwm";
  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigPwm_Cfg_Cal.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwm', $dirSource_s . $nameTemplateFile_s);

  my $code_s = "";
  my $calSupport_s = keys(%{$calInfo_ph});
  if( $calSupport_s > 0)
  {
    my $loopCntr_s = 0;
    foreach my $nameDataSet_s (sort(keys( %{$calInfo_ph}) ) )
    {
      if( $loopCntr_s == 0 )
      {
          $code_s .= "        if( rba_IoSigPwm_Prv_idxPbConfig_u8 == " . $nameDataSet_s . " )\n";
      }
      else
      {
          $code_s .= "        else if( rba_IoSigPwm_Prv_idxPbConfig_u8 == " . $nameDataSet_s . " )\n";
      }

      $code_s .= "        {\n";
      $code_s .= "            switch( idAswSignal_u16 )\n";
      $code_s .= "            {\n";

      foreach my $nameSignal_s (sort(keys( %{$calInfo_ph->{$nameDataSet_s}} ) ) )
      {
        $code_s .= "                case( " . $calInfo_ph->{$nameDataSet_s}->{$nameSignal_s}->{'Value'} . "U ): // "
          . "function is called for signal " . $nameSignal_s . "\n";
        $code_s .= "                    idCalSignal_u16 = SchM_CData_" . $compName_s . "_" . $compName_s;
        $code_s .= GetPostBuildVariantName($nameAction_s, $nameDataSet_s) . "_" . $nameSignal_s;
        $code_s .= "_C();\n";
        $code_s .= "                    break;\n";
      }

      $code_s .= "                default:\n";
      $code_s .= "                    // invalid signal id or no calibration variable configured for this signal id,\n";
      $code_s .= "                    // so return the signal id 1:1 to the service function\n";
      $code_s .= "                    break;\n";

      $code_s .= "            }\n";
      $code_s .= "        }\n";

      $loopCntr_s++;
    }
    $code_s .= "        else\n";
    $code_s .= "        {\n";
    $code_s .= "            // no post build initialisation performed up to now, return the signal id 1:1\n";
    $code_s .= "            // and let the service function handle this\n";
    $code_s .= "        }\n";
  }
  else
  {
    # No change of content of template file, calibration support is disabled
  }

  $contentsGenFile_s =~ s/<\/RBA_IOSIGPWM_CFG_CALVAR_EVAL\/>\n/$code_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigPwm_Cfg_Cal.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetGeneral
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h;
  my $ReturnError_s = '';

  # Get the ECUC values
  if (!defined($ecuc_ph))
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No ECU configuration values found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigPwm_General'};
  if (!defined($ecucGeneral_ph))
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No general section found in ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoSigPwm_DevErrorDetect'};
  if (!defined($ecucDevErrorDetect_ph))
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No development error detection setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  $result_h{'rba_IoSigPwm_DevErrorDetect'} =
  conf_process::GetBoolean($ecucDevErrorDetect_ph->{'content'},
  "ERROR ($nameAction_s): Invalid setting of the development error detection parameter!");

  # Validate and store the signal request handling switch
  my $ecucRequestHandling_ph = $ecucGeneral_ph->{'rba_IoSigPwm_RequestHandling'};
  if (!defined($ecucRequestHandling_ph))
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No signal request handling setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  my $ecucRequestHandling_s = $ecucRequestHandling_ph->{'content'};
  if (($ecucRequestHandling_s ne 'Ignore') && ($ecucRequestHandling_s ne 'Strict'))
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Invalid setting of the signal request handling parameter!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  $result_h{'rba_IoSigPwm_RequestHandling'} = $ecucRequestHandling_s;

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoSigPwm_VersionInfoApi'};
  if (!defined($ecucVersionInfoApi_ph))
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No version info API setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  $result_h{'rba_IoSigPwm_VersionInfoApi'} =
  conf_process::GetBoolean($ecucVersionInfoApi_ph->{'content'},
  "ERROR ($nameAction_s): Invalid setting of the version info API parameter!");

  # Validate and store the arxml version selection
  my $ecucArxmlVersion_ph = $ecucGeneral_ph->{'rba_IoSigPwm_GenArxmlVersion'};
  my $ecucArxmlVersion_s  = $ecucArxmlVersion_ph->{'content'};
  if ( !defined($ecucArxmlVersion_s) )
  {
    $ecucArxmlVersion_s = 'GEN_ARXML_VERSION_402';
  }
  if ( $ecucArxmlVersion_s ne 'GEN_ARXML_VERSION_402' )
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Invalid setting of the arxml version parameter!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  $result_h{'rba_IoSigPwm_GenArxmlVersion'} = $ecucArxmlVersion_s;

  if ($ReturnError_s)
  {
    conf_process::Exit("$ReturnError_s");
  }
  else
  {
    # Return result
    return %result_h;
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetDevices: Checks the validity of the device list and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetDevices
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h;
  my $ReturnError_s = '';

  # Get the ECUC values
  if (!defined($ecuc_ph))
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No ECU configuration values found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }

  # Get device information from ECUC values and store them in normalized form
  my $ecucDevice_pa = $ecuc_ph->{'rba_IoSigPwm_Device'};
  if (!defined($ecucDevice_pa))
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No device information found in ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  %result_h = GetHashFromKeyedArray($nameAction_s, $ecucDevice_pa, 'rba_IoSigPwm_Device', 'rba_IoSigPwm_Device__KEY');
  my $numDevices_s = keys(%result_h);
  if ($numDevices_s < 1)
  {
    $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   At least one device must be defined in the ECU configuration parameterss!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  foreach my $nameDevice_s (sort(keys(%result_h)))
  {
    my $ecucDevice_ph = $result_h{$nameDevice_s};
    my %resultDevice_h;

    # Validate device short name
    if ((length($nameDevice_s) == 0) || ($nameDevice_s =~ /[^A-Za-z0-9_]/))
    {
      $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The device name \"$nameDevice_s\" contains invalid characters or is empty!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }

    # Validate and store device driver's component name
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoSigPwm_DeviceCompName'};
    if (!defined($ecucDeviceCompName_ph))
    {
      $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No driver component name found for device \"$nameDevice_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
    if ((length($ecucDeviceCompName_s) == 0) || ($ecucDeviceCompName_s =~ /[^A-Za-z0-9_]/))
    {
      $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The drive component name for device \"$nameDevice_s\" contains invalid characters or is empty!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    $resultDevice_h{'rba_IoSigPwm_DeviceCompName'} = $ecucDeviceCompName_s;

    # Validate and store device descriptor name
    my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoSigPwm_DeviceDescName'};
    if (!defined($ecucDeviceDescName_ph))
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No descriptor name found for device \"$nameDevice_s\"!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    my $ecucDeviceDescName_s = $ecucDeviceDescName_ph->{'content'};
    if ((length($ecucDeviceDescName_s) == 0) || ($ecucDeviceDescName_s =~ /[^A-Za-z0-9_]/))
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   The descriptor name for device \"$nameDevice_s\" contains invalid characters or is empty!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    $resultDevice_h{'rba_IoSigPwm_DeviceDescName'} = $ecucDeviceDescName_s;

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoSigPwm_DeviceHeader'};
    if (!defined($ecucDeviceHeader_ph))
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No header file name found for device \"$nameDevice_s\"!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
    if ((length($ecucDeviceHeader_s) == 0) || ($ecucDeviceHeader_s =~ /[^A-Za-z0-9_.]/))
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   The header file name for device \"$nameDevice_s\" contains invalid characters or is empty!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    $resultDevice_h{'rba_IoSigPwm_DeviceHeader'} = $ecucDeviceHeader_s;

    # Validation of this device is finished
    # -> replace the original device data structure with the simplified structure prepared above
    $result_h{$nameDevice_s} = \%resultDevice_h;
  }

  if ($ReturnError_s)
  {
      conf_process::Exit("$ReturnError_s");
  }
  else
  {
      # Return result
      return %result_h;
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetRteOperationsLookup: Returns a list of rba_IoSigPwm operations and their properties (as a reference to an array)
#                      (this list is independent from the chosen ARXML version and is required in several
#                      sections of the ARXML output)
#  Function parameters, which are realised as port defined argument values are not listed here.
#
# Parameters:
# -
#----------------------------------------------------------------------------------------------------------------------

sub GetRteOperationsLookup
{
  my @dataOperations_a = (
    {
      'ShortName' => 'GetOutPutState',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stSignal_pu8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigPwm_stSignal_appl_tu8',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETOUTPUTSTATE',
      'EntryName'   => 'rba_IoSigPwm_GetOutPutState',
      'EntityName'  => 'GetOutPutState',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigPwm_GetOutPutState'
    },
    {
      'ShortName' => 'SetPeriodAndDuty',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'tiPeriod_u32',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigPwm_tiPeriod_appl_tu32',
          'Direction' => 'IN'
        },
        {
          'ShortName' => 'ratDuty_u16',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigPwm_ratDuty_appl_tu16',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SETPERIODANDDUTY',
      'EntryName'   => 'rba_IoSigPwm_SetPeriodAndDuty',
      'EntityName'  => 'SetPeriodAndDuty',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigPwm_SetPeriodAndDuty'
    },
    {
      'ShortName' => 'SetPeriodAndDutyImmediate',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'tiPeriod_u32',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigPwm_tiPeriod_appl_tu32',
          'Direction' => 'IN'
        },
        {
          'ShortName' => 'ratDuty_u16',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigPwm_ratDuty_appl_tu16',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SETPERIODANDDUTYIMMEDIATE',
      'EntryName'   => 'rba_IoSigPwm_SetPeriodAndDutyImmediate',
      'EntityName'  => 'SetPeriodAndDutyImmediate',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigPwm_SetPeriodAndDutyImmediate'
    },
    {
      'ShortName'   => 'SwitchOff',
      'Interface'   => 'Service',
      'Arguments'   => [],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SWITCHOFF',
      'EntryName'   => 'rba_IoSigPwm_SwitchOff',
      'EntityName'  => 'SwitchOff',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigPwm_SwitchOff'
    },
    {
      'ShortName' => 'SetDutyCycle',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'ratDuty_u16',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigPwm_ratDuty_appl_tu16',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SETDUTYCYCLE',
      'EntryName'   => 'rba_IoSigPwm_SetDutyCycle',
      'EntityName'  => 'SetDutyCycle',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigPwm_SetDutyCycle'
    },
    {
      'ShortName' => 'SetDutyCycleImmediate',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'ratDuty_u16',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigPwm_ratDuty_appl_tu16',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SETDUTYCYCLEIMMEDIATE',
      'EntryName'   => 'rba_IoSigPwm_SetDutyCycleImmediate',
      'EntityName'  => 'SetDutyCycleImmediate',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigPwm_SetDutyCycleImmediate'
    }
  );
  return \@dataOperations_a;
}

#----------------------------------------------------------------------------------------------------------------------
# GetCalibrationInfo: Parses the validated hashes for calibration information and stores it
# in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetCalibrationInfo
{
  my $nameAction_s   = $_[0];
  my $ecucSignals_ph = $_[1];

  # generate hash to store calibration info
  my %calibInfo_h = ();
  foreach my $nameDataSet_s (sort(keys( %{$ecucSignals_ph->{'DataSetsSignals'} }) ) )
  {
    foreach my $signalName_s (sort(keys (%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} })))
    {
      if( $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$signalName_s}->{'rba_IoSigPwm_Calibratable'} == 1 )
      {
        # the routing for this signal shall be calibratable, so we evaluate the connector string
        my @connectors_a =
          @{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$signalName_s}->{'rba_IoSigPwm_ConnectedTo'}};
        my $connectorList_s = '';
        foreach my $connector_s (@connectors_a)
        {
            $connectorList_s = $connectorList_s . $connector_s . "_";
        }
        $connectorList_s =~ s/_$//;

        $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Connector'} = $connectorList_s;
        # store the signal id in the hash, it will be used as initial value for the calibration variable
        $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Value'} = $ecucSignals_ph->{'SignalId'}->{$signalName_s};

        # store the Calibration Alter text in the hash, it will be used as compumethod for the calibration variable
        if ( defined ( $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}
                                                           ->{$signalName_s}->{'rba_IoSigPwm_CalibAlterText'}))
        {
            my $calibAlterText_s = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}
                                                  ->{$signalName_s}->{'rba_IoSigPwm_CalibAlterText'};
            $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Text'} = $calibAlterText_s;
        }
      }
    }
  }
  return %calibInfo_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetSignals: Checks the validity of the configured signals and stores them in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: Reference to (already prepared) device information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetSignals
{
  # Store supplied information
  my $nameAction_s   = $_[0];
  my $ecuc_ph        = $_[1];
  my $ecucGeneral_ph = $_[2];
  my $ecucDevices_ph = $_[3];
  my $ecucSignalId_s = 0;
  my $ReturnError_s = '';

  # Get the ECUC values
    if (!defined($ecuc_ph))
    {
       $ReturnError_s .=
       "#\n" .
       "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
       "#\n" .
       "#   No ECU configuration values found!\n" .
       "#\n" .
       "#   configuration file: FileRef\n" .
       "#   module description: Module\n" .
       "#\n";
    }

  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoSigPwm_ConfigSet'};
  if (!defined($ecucDataSets_pa))
  {
     $ReturnError_s .=
     "#\n" .
     "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
     "#\n" .
     "#   No configuration data set section found in ECU configuration parameters!\n" .
     "#\n" .
     "#   configuration file: FileRef\n" .
     "#   module description: Module\n" .
     "#\n";
  }
  my %ecucDataSetsSignals_h;
  %ecucDataSetsSignals_h = GetHashFromKeyedArray($nameAction_s, $ecucDataSets_pa, 'rba_IoSigPwm_ConfigSet',
                                                 'rba_IoSigPwm_ConfigSet__KEY');
  my $numDataSets_s = keys(%ecucDataSetsSignals_h);
  if ($numDataSets_s < 1)
  {
     $ReturnError_s .=
     "#\n" .
     "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
     "#\n" .
     "#   At least one configuration data set must be defined in the ECU configuration parameters!\n" .
     "#\n" .
     "#   configuration file: FileRef\n" .
     "#   module description: Module\n" .
     "#\n";
  }
  foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
  {
    # Validate data set short name
    if ((length($nameDataSet_s) == 0) || ($nameDataSet_s =~ /[^A-Za-z0-9_]/))
    {
       $ReturnError_s .=
       "#\n" .
       "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
       "#\n" .
       "#   The data set name \"$nameDataSet_s\" contains invalid characters or is empty!\n" .
       "#\n" .
       "#   configuration file: FileRef\n" .
       "#   module description: Module\n" .
       "#\n";
    }

    # Get the signals of this data set from ECUC values and store them in normalized form
    my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoSigPwm_Signal'};
    my %ecucSignals_h = GetHashFromKeyedArray($nameAction_s, $ecucSignals_pa, 'rba_IoSigPwm_Signal',
                                              'rba_IoSigPwm_Signal__KEY');
    $ecucDataSetsSignals_h{$nameDataSet_s} = \%ecucSignals_h;
  }

  # Verify that all configuration data sets contain exactly the same set of valid signal names
  my %dataSetsPerSignal_h;
  foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
  {
    foreach my $nameSignal_s (sort(keys(%{$ecucDataSetsSignals_h{$nameDataSet_s}})))
    {
      # Validate signal short name
      if ((length($nameSignal_s) == 0) || ($nameSignal_s =~ /[^A-Za-z0-9_]/))
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "# The signal name \"$nameSignal_s\" in data set \"$nameDataSet_s\" contains invalid characters or is empty!\n".
        "#\n" .
        "# configuration file: FileRef\n" .
        "# module description: Module\n" .
        "#\n";
      }

      # Store the data set name which contains this signal
      $dataSetsPerSignal_h{$nameSignal_s} = () unless (defined($dataSetsPerSignal_h{$nameSignal_s}));
      push (@{$dataSetsPerSignal_h{$nameSignal_s}}, $nameDataSet_s);
    }
  }
  foreach my $nameSignal_s (sort(keys(%dataSetsPerSignal_h)))
  {
    if (@{$dataSetsPerSignal_h{$nameSignal_s}} != $numDataSets_s)
    {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "# Signal \"$nameSignal_s\" is not defined in all data sets!\n" .
        "#\n" .
        "# configuration file: FileRef\n" .
        "# module description: Module\n" .
        "#\n";
    }
  }

  # Store the signal names in the corresponding global hash
  my %nameSignals_h;
  foreach my $nameSignal_s (sort(keys(%dataSetsPerSignal_h)))
  {
    # The value of the hash element will be filled below with the effective signal name
    # (which is potentially customer-specific)
    $nameSignals_h{$nameSignal_s} = undef;
  }

  # Validate signal requests (moved into own method to keep this method readable)
  ValidateSignalRequests($nameAction_s, $ecucGeneral_ph->{'rba_IoSigPwm_RequestHandling'},
                     $ecuc_ph->{'rba_IoSigPwm_SignalRequest'}, \%ecucDataSetsSignals_h, \%nameSignals_h);

  # Validate signal-specific settings (also across data sets where necessary)
  my $isFirstDataSet_s = 1;
  foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
  {
    foreach my $nameSignal_s (sort(keys(%{$ecucDataSetsSignals_h{$nameDataSet_s}})))
    {
      my $ecucSignal_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
      my %ecucSignal_h;

      # Validate and store customer-specific name
      my $ecucSignalCustSpecName_ph = $ecucSignal_ph->{'rba_IoSigPwm_0CustSpecName'};
      if (!defined($ecucSignalCustSpecName_ph))
      {
        # No customer-specific name defined in this data set
        # -> verify that no other data set defined a customer specific name for this signal
        if (defined($nameSignals_h{$nameSignal_s}))
        {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The customer-specific name of signal \"$nameSignal_s\" is missing in data set".
            "# \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
        }
      }
      else
      {
        # The current signal has a customer-specific name defined
        # -> verify that this name is equally defined in all data sets
        my $nameSignalCustSpec_s = $ecucSignalCustSpecName_ph->{'content'};
        if ((length($nameSignalCustSpec_s) == 0) || ($nameSignalCustSpec_s =~ /[^A-Za-z0-9_]/))
        {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The customer-specific name of signal \"$nameSignal_s\" defined in data set".
            "#\"$nameDataSet_s\" contains invalid characters or is empty!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
        }
        if (defined($nameSignals_h{$nameSignal_s}))
        {
          # Also defined in the already seen data sets
          # -> verify that it is identical
          if ($nameSignals_h{$nameSignal_s} cmp $nameSignalCustSpec_s)
          {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "# The customer-specific name of signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" ".
              "# is different from the customer-specific name in other data sets!\n" .
              "#\n" .
              "#   configuration file: FileRef\n" .
              "#   module description: Module\n" .
              "#\n";
          }
        }
        else
        {
          # Not defined in the already seen data sets
          # -> this may only happen in the first data set
          if (!$isFirstDataSet_s)
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The customer-specific name of signal \"$nameSignal_s\" defined in data set".
            "#\"$nameDataSet_s\" is not present in every other data set!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          $nameSignals_h{$nameSignal_s} = $nameSignalCustSpec_s;
        }
         $ecucSignal_h{'rba_IoSigPwm_0CustSpecName'} = $nameSignalCustSpec_s;
      }

      # Validate and store Channel Class setting
      if (defined($ecucSignal_ph->{'rba_IoSigPwm_ChannelClass'}))
      {
        $ecucSignal_h{'rba_IoSigPwm_ChannelClass'} = $ecucSignal_ph
                                                     ->{'rba_IoSigPwm_ChannelClass'}{'content'};
      }
      else
      {
         $ReturnError_s .=
         "#\n" .
         "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
         "#\n" .
         "# The Channel Class of signal \"$nameSignal_s\" is missing in data set".
         "#\"$nameDataSet_s\"!\n" .
         "#\n" .
         "#   configuration file: FileRef\n" .
         "#   module description: Module\n" .
         "#\n";
      }

      # Validate and store Clock Base setting
      if((defined($ecucSignal_ph->{'rba_IoSigPwm_ClockBase'})) &&
      (($ecucSignal_ph->{'rba_IoSigPwm_ClockBase'}{'content'} eq 'PWM_TIME') ||
      ($ecucSignal_ph->{'rba_IoSigPwm_ClockBase'}{'content'} eq'PWM_ANGLE')))
      {
        $ecucSignal_h{'rba_IoSigPwm_ClockBase'} = $ecucSignal_ph->{'rba_IoSigPwm_ClockBase'}{'content'};
      }
      else
      {
        $ecucSignal_h{'rba_IoSigPwm_ClockBase'} = "PWM_TIME";# default value from EcucParamDef
      }

      # Validate and store connectors
      my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigPwm_ConnectedTo'};
      if (!defined($ecucSignalConnectedTo_pa) || (@{$ecucSignalConnectedTo_pa} == 0))
      {
         $ReturnError_s .=
         "#\n" .
         "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
         "#\n" .
         "#   No connection information found for signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!\n" .
         "#\n" .
         "#   configuration file: FileRef\n" .
         "#   module description: Module\n" .
         "#\n";
      }
      else
      {
        my @signalConnectors_a;
        # Copy each connection to internal hash
        foreach my $ecucSignalConnectedTo_ph (@{$ecucSignalConnectedTo_pa})
        {
          my $ecucSignalConnectedTo_s = $ecucSignalConnectedTo_ph->{'content'};

          # Check whether each connection matches the connection pattern
          my $ecucSignalDeviceType_s    = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_s);

          # Check whether a device exists for each device type
          if (!exists($ecucDevices_ph->{$ecucSignalDeviceType_s}))
          {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "# The device type \"$ecucSignalDeviceType_s\" configured for signal \"$nameSignal_s\"".
              "# in data set \"$nameDataSet_s\" does not exist in this project!\n" .
              "#\n" .
              "#   configuration file: FileRef\n" .
              "#   module description: Module\n" .
              "#\n";
          }

          push(@signalConnectors_a, $ecucSignalConnectedTo_s);

          # Check whether all connections for a signal specify the same device
          if ($ecucSignalDeviceType_s ne GetDeviceType($nameAction_s, $signalConnectors_a[0]))
          {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   Not all connections configured for signal \"$nameSignal_s\" in data set".
              "# \"$nameDataSet_s\" specify the same device!\n" .
              "#\n" .
              "#   configuration file: FileRef\n" .
              "#   module description: Module\n" .
              "#\n";
          }
        }
        $ecucSignal_h{'rba_IoSigPwm_ConnectedTo'} = \@signalConnectors_a;
      }

      # Validate and store polarity setting
      if (defined($ecucSignal_ph->{'rba_IoSigPwm_Polarity'}))
      {
        my $ecucSignalPolarity_s = $ecucSignal_ph->{'rba_IoSigPwm_Polarity'}{'content'};
        $ecucSignal_h{'rba_IoSigPwm_Polarity'} = $ecucSignalPolarity_s;
      }
      else
      {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "# The Polarity of signal \"$nameSignal_s\" is missing in data set \"$nameDataSet_s\"!\n" .
          "#\n" .
          "# configuration file: FileRef\n" .
          "# module description: Module\n" .
          "#\n";
      }

      # Validate and store Init duty cycle setting
      if (defined($ecucSignal_ph->{'rba_IoSigPwm_InitDutyCycle'}))
      {
          my $ecucInitDutyCycle_s = $ecucSignal_ph->{'rba_IoSigPwm_InitDutyCycle'}->{'content'};
          if ( ($ecucInitDutyCycle_s < 0) || ($ecucInitDutyCycle_s > 100) )
          {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "# The Initial Duty Cycle of signal \"$nameSignal_s\"".
              "# is outside of the permitted range (0..100 percent)!\n" .
              "#\n" .
              "# configuration file: FileRef\n" .
              "# module description: Module\n" .
              "#\n";
          }
          else
          {
              # Store the PWMOUTDUTY parameter (optional parameter)
              $ecucInitDutyCycle_s=( ( 32768 * $ecucInitDutyCycle_s ) / 100 );
              $ecucInitDutyCycle_s = sprintf("%d",$ecucInitDutyCycle_s);
              $ecucSignal_h{'rba_IoSigPwm_InitDutyCycle'} = $ecucInitDutyCycle_s;
          }
      }
      else
      {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "# The Initial Duty Cycle of signal \"$nameSignal_s\" is missing in data set".
          "# \"$nameDataSet_s\"!\n" .
          "#\n" .
          "# configuration file: FileRef\n" .
          "# module description: Module\n" .
          "#\n";
      }

      # Validate and store Init Period setting
      if (defined($ecucSignal_ph->{'rba_IoSigPwm_InitPeriod'}))
      {
        $ecucSignal_h{'rba_IoSigPwm_InitPeriod'} = $ecucSignal_ph->{'rba_IoSigPwm_InitPeriod'}
                                                                 ->{'content'};
      }
      else
      {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "# The Initila Period of signal \"$nameSignal_s\" is missing in data set \"$nameDataSet_s\"!".
          "#\n" .
          "#\n" .
          "# configuration file: FileRef\n" .
          "# module description: Module\n" .
          "#\n";
      }

      # Validate and store init strategy setting (optional parameter!)
      if ((defined($ecucSignal_ph->{'rba_IoSigPwm_InitStrategy'})) &&
      (($ecucSignal_ph->{'rba_IoSigPwm_InitStrategy'}->{'content'} eq 'AnyReset') ||
      ($ecucSignal_ph->{'rba_IoSigPwm_InitStrategy'}->{'content'} eq'PwrOnReset')))
      {
        $ecucSignal_h{'rba_IoSigPwm_InitStrategy'} = $ecucSignal_ph->{'rba_IoSigPwm_InitStrategy'}
                                                                     ->{'content'};
      }
      else
      {
          $ecucSignal_h{'rba_IoSigPwm_InitStrategy'} = "AnyReset";
      }

      # Validate and store Calibration Alter Text setting
      my $ecucSignalCalibTextAlter_ph = $ecucSignal_ph->{'rba_IoSigPwm_CalibAlterText'};
      if (defined($ecucSignalCalibTextAlter_ph))
      {
          $ecucSignal_h{'rba_IoSigPwm_CalibAlterText'} =  $ecucSignal_ph->{'rba_IoSigPwm_CalibAlterText'}->{'content'};
      }

      # Validate and store calibration support setting
      my $ecucSignalCalibSupport_ph = $ecucSignal_ph->{'rba_IoSigPwm_Calibratable'};
      my $ecucSignalCalibSupport_s = 0; # default value from EcucParamDef
      if (defined($ecucSignalCalibSupport_ph))
      {
          $ecucSignalCalibSupport_s = conf_process::GetBoolean($ecucSignalCalibSupport_ph->{'content'});
      }
      $ecucSignal_h{'rba_IoSigPwm_Calibratable'} = $ecucSignalCalibSupport_s;

      # Validate and store Max Period setting (optional parameter!)
      if (defined($ecucSignal_ph->{'rba_IoSigPwm_MaxPeriod'}))
      {
        $ecucSignal_h{'rba_IoSigPwm_MaxPeriod'} = $ecucSignal_ph->{'rba_IoSigPwm_MaxPeriod'}{'content'};
      }

      # Validate and store Min Period setting (optional parameter!)
      if (defined($ecucSignal_ph->{'rba_IoSigPwm_MinPeriod'}))
      {
        $ecucSignal_h{'rba_IoSigPwm_MinPeriod'} = $ecucSignal_ph->{'rba_IoSigPwm_MinPeriod'}{'content'};
      }

      # Validate and store Notification (optional parameter!)
      if (defined($ecucSignal_ph->{'rba_IoSigPwm_Notification'}))
      {
          $ecucSignal_h{'rba_IoSigPwm_Notification'} = $ecucSignal_ph->{'rba_IoSigPwm_Notification'}
                                                                     ->{'content'};
      }

      # Validate and store Output diagnostic current (optional parameter without default value)
      my $ecucSignalOutDiagCurrent_ph = $ecucSignal_ph->{'rba_IoSigPwm_OutDiagCurrent'};
      my $ecucSignalOutDiagCurrent_s;
      if (defined($ecucSignalOutDiagCurrent_ph))
      {
          $ecucSignalOutDiagCurrent_s = conf_process::GetBoolean($ecucSignalOutDiagCurrent_ph->{'content'});
          $ecucSignal_h{'rba_IoSigPwm_OutDiagCurrent'} = $ecucSignalOutDiagCurrent_s;
      }

      # Validate and store output protection strategy setting (optional parameter!)
      my $ModuleName_s = "rba_IoSigPwm";
      if (defined($ecucSignal_ph->{$ModuleName_s . '_OutProtectStrategy'}))
      {
        $ecucSignal_h{'rba_IoSigPwm_OutProtectStrategy'} = $ecucSignal_ph
                                                          ->{'rba_IoSigPwm_OutProtectStrategy'}
                                                          ->{'content'};
      }
      else
      {
        $ecucSignal_h{'rba_IoSigPwm_OutProtectStrategy'} = "SwitchOff";
      }

      # Get and validate diagnosis container
      if ( defined($ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}))
      {
        $ecucSignal_h{$ModuleName_s . '_Diagnosis'} = "1";

        # Validate and store Dynamically create Dem event for OL (optional parameter with default)
        my $ecucSignalDiagDynCreate_OL_s =
             $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                           ->{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_OL'}->{'content'};
        if( defined($ecucSignalDiagDynCreate_OL_s) )
        {
            if ($ecucSignalDiagDynCreate_OL_s eq 'Standard')
            {
                $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_OL'} = 'Standard';
            }
            if ($ecucSignalDiagDynCreate_OL_s eq 'Disabled')
            {
                $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_OL'} = 'Disabled';
            }
        }
        else
        {
            $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_OL'} = 'Disabled';
        }

        # Validate and store Dynamically create Dem event for OT (optional parameter with default)
        my $ecucSignalDiagDynCreate_OT_s =
             $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                           ->{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_OT'}->{'content'};
        if( defined($ecucSignalDiagDynCreate_OT_s) )
        {
            if ($ecucSignalDiagDynCreate_OT_s eq 'Standard')
            {
                $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_OT'} = 'Standard';
            }
            if ($ecucSignalDiagDynCreate_OT_s eq 'Disabled')
            {
                $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_OT'} = 'Disabled';
            }
        }
        else
        {
            $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_OT'} = 'Disabled';
        }

        # Validate and store Dynamically create Dem event for SCB (optional parameter with default)
        my $ecucSignalDiagDynCreate_SCB_s =
             $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                           ->{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_SCB'}->{'content'};
        if( defined($ecucSignalDiagDynCreate_SCB_s) )
        {
            if ($ecucSignalDiagDynCreate_SCB_s eq 'Standard')
            {
                $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_SCB'} = 'Standard';
            }
            if ($ecucSignalDiagDynCreate_SCB_s eq 'Disabled')
            {
                $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_SCB'} = 'Disabled';
            }
        }
        else
        {
            $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_SCB'} = 'Disabled';
        }

        # Validate and store Dynamically create Dem event for SCG (optional parameter with default)
        my $ecucSignalDiagDynCreate_SCG_s =
             $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                           ->{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_SCG'}->{'content'};
        if( defined($ecucSignalDiagDynCreate_SCG_s) )
        {
            if ($ecucSignalDiagDynCreate_SCG_s eq 'Standard')
            {
                $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_SCG'} = 'Standard';
            }
            if ($ecucSignalDiagDynCreate_SCG_s eq 'Disabled')
            {
                $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_SCG'} = 'Disabled';
            }
        }
        else
        {
            $ecucSignal_h{$ModuleName_s . '_DynCreate_RBA_IODIAGPS_SCG'} = 'Disabled';
        }

        # Validate and store Monitored component (optional parameter!)
        my $diagMonitoredSystem_s;
        $diagMonitoredSystem_s = $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                               ->{$ModuleName_s . '_DiagMonitoredComp'}->{'content'};
        if ( defined($diagMonitoredSystem_s) )
        {
            $ecucSignal_h{$ModuleName_s . '_DiagMonitoredComp'} = $diagMonitoredSystem_s;
        }

        # Validate and store Other monitored component (optional parameter!)
        my $diagOtherMonitoredComp_s;
        $diagOtherMonitoredComp_s = $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                                  ->{$ModuleName_s . '_DiagMonitoredCompOther'}->{'content'};
         if ( defined($diagOtherMonitoredComp_s) )
         {
             $ecucSignal_h{$ModuleName_s . '_DiagMonitoredCompOther'} = $diagOtherMonitoredComp_s;
         }

        # Validate and store diagnostic test pulse support (optional parameter without default)
        my $ecucSignalDiagTestPulseSupport_s =
             $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                           ->{$ModuleName_s . '_DiagTestPulse'}->{'content'};
        if (defined($ecucSignalDiagTestPulseSupport_s))
        {
            $ecucSignalDiagTestPulseSupport_s =
            conf_process::GetBoolean($ecucSignalDiagTestPulseSupport_s,
            "ERROR ($nameAction_s): Invalid setting of the test pulse support switch of signal
            \"$nameSignal_s\" in data set \"$nameDataSet_s\"!");
        }
        else
        {
          $ecucSignalDiagTestPulseSupport_s = "1"; # default value: test pulses active
          }
        $ecucSignal_h{$ModuleName_s . '_DiagTestPulse'} = $ecucSignalDiagTestPulseSupport_s;

        # Validate and store electric fault assignments
        my @diagFaultDemEventParameters_a = (
            $ModuleName_s . '_DiagDemEventSCB',
            $ModuleName_s . '_DiagDemEventSCG',
            $ModuleName_s . '_DiagDemEventOL',
            $ModuleName_s . '_DiagDemEventOT'
        );

        foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
        {
          my $diagFaultDemEvent_s;
          $diagFaultDemEvent_s = $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                               ->{$diagFaultDemEventParameter_s};
          if ( defined($diagFaultDemEvent_s) )
          {
            $ecucSignal_h{$ModuleName_s . '_DiagnosisDemEvents'}{$diagFaultDemEventParameter_s}
                                                                                  = $diagFaultDemEvent_s;
          }
        }

        # Validate Test Pulse time parameters
        my $TstPlsTimeActiveConfigured_s = 0;
        my $TstPlsTimeIdleConfigured_s = 0;

        if (exists($ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                 ->{$ModuleName_s . '_DiagTestPulseDurActive'}))
        {
             $ecucSignal_h{$ModuleName_s . '_DiagTestPulseDurActive'} =
                  $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                ->{$ModuleName_s . '_DiagTestPulseDurActive'};
             $TstPlsTimeActiveConfigured_s = 1;
        }
        if (exists($ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                 ->{$ModuleName_s . '_DiagTestPulseDurIdle'}))
        {
             $ecucSignal_h{$ModuleName_s . '_DiagTestPulseDurIdle'} =
                  $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                ->{$ModuleName_s . '_DiagTestPulseDurIdle'};
             $TstPlsTimeIdleConfigured_s = 1;
        }


        if( $TstPlsTimeActiveConfigured_s eq 0 && $TstPlsTimeIdleConfigured_s eq 0 )
        {
           conf_process::Exit("ERROR ($nameAction_s): ".
                 "Test Pulse active time of signal \"$nameSignal_s\" ".
                 "in data set \"$nameDataSet_s\" is configured, but not the Test Pulse idle time!");
        }

        if( $TstPlsTimeActiveConfigured_s eq 1 && $TstPlsTimeIdleConfigured_s eq 0 )
        {
           conf_process::Exit("ERROR ($nameAction_s): ".
                 "Test Pulse active time of signal \"$nameSignal_s\" ".
                 "in data set \"$nameDataSet_s\" is configured, but not the Test Pulse idle time!");
        }
        if( $TstPlsTimeActiveConfigured_s eq 0 && $TstPlsTimeIdleConfigured_s eq 1 )
        {
           conf_process::Exit("ERROR ($nameAction_s): ".
                  "Test Pulse idle time of signal \"$nameSignal_s\" ".
                  "in data set \"$nameDataSet_s\" is configured, but not the Test Pulse active time!");
        }
      }
      else
      {
        $ecucSignal_h{$ModuleName_s . '_Diagnosis'} = "0";
        $ecucSignal_h{$ModuleName_s . '_DiagTestPulse'} = "0";
      }

      # Validation of this signal is finished
      # -> replace the original signal data structure with the simplified structure prepared above
      $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s} = \%ecucSignal_h;
    }
    $isFirstDataSet_s = 0;
  }

  # Set the effective name of each signal which does not have a customer-specific name
  # to the signal (short) name for easier handling
  my %nameSignalsId_h;
  my $nameSignalsId_s=0;
  foreach my $nameSignal_s (sort(keys(%nameSignals_h)))
  {
    $nameSignalsId_h{$nameSignal_s} = $nameSignalsId_s++;
    if (!defined($nameSignals_h{$nameSignal_s}))
    {
      $nameSignals_h{$nameSignal_s} = $nameSignal_s;
    }
  }

  # Create and return result hash
  my %result_h = (
    'DataSetsSignals' => \%ecucDataSetsSignals_h,
    'SignalNames' => \%nameSignals_h,
    'SignalId' => \%nameSignalsId_h
  );
  if ($ReturnError_s)
  {
    conf_process::Exit("$ReturnError_s");
  }
  else
  {
    # Return result
    return %result_h;
  }
}

#--------------------------------------------------------------------------------------------------------
# ValidateSignalRequests: Validates signal requests against signal configurations
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Validation mode [IN]
# $_[2]: Reference to an array of signal requests (in the format delivered by conf_process::Pop) [IN]
# $_[3]: Reference to a hash of data sets containing hashes of signals (but everything below
#        is expected to be in the format delivered by conf_process::Pop) [IN]
# $_[4]: Reference to a hash where the keys are the names of all configured signals [IN]
#--------------------------------------------------------------------------------------------------------s

sub ValidateSignalRequests
{
  # Store supplied information
  my $nameAction_s           = $_[0];
  my $ecucValidationMode_s   = $_[1];
  my $ecucSignalRequests_pa  = $_[2];
  my $ecucDataSetsSignals_ph = $_[3];
  my $nameSignals_ph         = $_[4];
  my $ReturnError_s = '';

  # Do the validation based on the configured validation mode
  if ($ecucValidationMode_s eq 'Ignore')
  {
    # Signal requests shall be ignored completely
    # -> do nothing
  }
  elsif ($ecucValidationMode_s eq 'Strict')
  {
    # Strict signal request handling enabled, this means:
    # - each requested signal must be configured in the data sets
    # - each signal configured in the data sets must be requested
    # - all signal properties specified in the request must be configured
    #   identically to this specification in all data sets
    my $numSignals_s = keys(%{$nameSignals_ph});
    if (!defined($ecucSignalRequests_pa) && ($numSignals_s > 0 ))
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No signal requests found in ECU configuration parameters!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    my %ecucSignalRequests_h = GetHashFromKeyedArray($nameAction_s, $ecucSignalRequests_pa,
                                        'rba_IoSigPwm_SignalRequest', 'rba_IoSigPwm_SignalRequest__KEY');
    foreach my $nameSignal_s (sort(keys(%ecucSignalRequests_h)))
    {
      # Verify that each requested signal is configured in the data sets
      if (!exists($nameSignals_ph->{$nameSignal_s}))
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   Signal \"$nameSignal_s\" has been requested but is not configured in the data sets!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }
    }
    foreach my $nameSignal_s (sort(keys(%{$nameSignals_ph})))
    {
      # Verify that each configured signal is also requested
      if (!exists($ecucSignalRequests_h{$nameSignal_s}))
      {
        conf_process::Log("INFO ($nameAction_s): Signal \"$nameSignal_s\"
                          is configured in the data sets but there is no corresponding signal request!");
      }
    }
    foreach my $nameSignal_s (sort(keys(%ecucSignalRequests_h)))
    {
      # Verify that all requested signal properties are identically configured in all data sets
      my $ecucSignalReq_ph = $ecucSignalRequests_h{$nameSignal_s};

      # Validate Channel Class
      my $ecucChannelClassReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_ChannelClass'};
      if (defined($ecucChannelClassReq_ph))
      {
        my $ecucSignalChannelClassReq_s = $ecucChannelClassReq_ph->{'content'};
        if (($ecucSignalChannelClassReq_s ne 'PWM_VARIABLE_PERIOD') &&
            ($ecucSignalChannelClassReq_s ne 'PWM_FIXED_PERIOD')&&
            ($ecucSignalChannelClassReq_s ne 'PWM_FIXED_PERIOD_SHIFTED'))
        {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Invalid setting of the Channel Class of signal request \"$nameSignal_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
        }
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
            my $ecucSignalChannelClass_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                  ->{$nameSignal_s}
                                                                  ->{'rba_IoSigPwm_ChannelClass'};
            if (!defined($ecucSignalChannelClass_ph))
            {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   An Channel Class for signal \"$nameSignal_s\" has been requested".
              "# but is not configured in data set \"$nameDataSet_s\"!\n" .
              "#\n" .
              "#   configuration file: FileRef\n" .
              "#   module description: Module\n" .
              "#\n";
            }
            my $ecucSignalChannelClass_s = $ecucSignalChannelClass_ph->{'content'};
            if ($ecucSignalChannelClass_s ne $ecucSignalChannelClassReq_s)
            {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "# The Channel Class of signal \"$nameSignal_s\" has been configured as \"$ecucSignalChannelClass_s\"".
              "# in data set \"$nameDataSet_s\" but has been requested to be \"$ecucSignalChannelClassReq_s\"!\n" .
              "#\n" .
              "# configuration file: FileRef\n" .
              "# module description: Module\n" .
              "#\n";
            }
        }
      }

      # Validate Clock Base
      my $ecucClockBaseReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_ClockBase'};
      if (defined($ecucClockBaseReq_ph))
      {
        my $ecucSignalClockBaseReq_s = $ecucClockBaseReq_ph->{'content'};
        if (($ecucSignalClockBaseReq_s ne 'PWM_TIME') && ($ecucSignalClockBaseReq_s ne 'PWM_ANGLE'))
        {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Invalid setting of the Clock Base of signal request \"$nameSignal_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
        }
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
            my $ecucSignalClockBase_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                ->{$nameSignal_s}
                                                                ->{'rba_IoSigPwm_ClockBase'};
            if (!defined($ecucSignalClockBase_ph))
            {
                $ReturnError_s .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "# An Clock Base for signal \"$nameSignal_s\" has been requested but is not configured in data set".
                "# \"$nameDataSet_s\"!\n" .
                "#\n" .
                "# configuration file: FileRef\n" .
                "# module description: Module\n" .
                "#\n";
            }
            my $ecucSignalClockBase_s = $ecucSignalClockBase_ph->{'content'};
            if ($ecucSignalClockBase_s ne $ecucSignalClockBaseReq_s)
            {
                $ReturnError_s .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "# The Clock Base of signal \"$nameSignal_s\" has been configured as \"$ecucSignalClockBase_s\"".
                "# in data set \"$nameDataSet_s\" but has been requested to be \"$ecucSignalClockBaseReq_s\"!\n" .
                "#\n" .
                "# configuration file: FileRef\n" .
                "# module description: Module\n" .
                "#\n";
            }
        }
      }

      # Validate diagnostic support
      my $ecucSignalDiagReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_Diag'};
      my $ecucSignalDiagReq_s = undef;
      if (defined($ecucSignalDiagReq_ph))
      {
        $ecucSignalDiagReq_s = conf_process::GetBoolean($ecucSignalDiagReq_ph->{'content'});
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalDiag_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                         ->{$nameSignal_s}->{'rba_IoSigPwm_Diagnosis'};
          my $ecucSignalDiag_s = $ecucSignalDiag_ph->{'rba_IoSigPwm_Diagnosis__KEY'};
          if (defined($ecucSignalDiag_s))
          {
            $ecucSignalDiag_s = '1';
          }
          else
          {
            $ecucSignalDiag_s = '0';
          }
          if ($ecucSignalDiag_s != $ecucSignalDiagReq_s)
          {
            if($ecucSignalDiag_s eq '1')
            {
                $ReturnError_s .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "# The diagnostic support container of signal \"$nameSignal_s\" in data set\n".
                "# \"$nameDataSet_s\" is present in the configuration but has not been requested!\n" .
                "#\n" .
                "# configuration file: FileRef\n" .
                "# module description: Module\n" .
                "#\n";
            }
            else
            {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "# The diagnostic support container of signal \"$nameSignal_s\" in data set\n".
              "# \"$nameDataSet_s\" is not present in the configuration but has been requested!\n" .
              "#\n" .
              "# configuration file: FileRef\n" .
              "# module description: Module\n" .
              "#\n";
            }
          }
        }
      }

      # Validate Init Duty Cycle
      my $ecucDutyCycleReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_InitDutyCycle'};
      if (defined($ecucDutyCycleReq_ph))
      {
        my $ecucSignalDutyCycleReq_s = $ecucDutyCycleReq_ph->{'content'};
        if ($ecucSignalDutyCycleReq_s > 100 )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "# Invalid setting of the Duty Cycle of signal request \"$nameSignal_s\"!\n" .
          "#\n" .
          "# configuration file: FileRef\n" .
          "# module description: Module\n" .
          "#\n";
        }
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalDutyCycle_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                              ->{$nameSignal_s}->{'rba_IoSigPwm_InitDutyCycle'};
          if (!defined($ecucSignalDutyCycle_ph))
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# An Duty Cycle for signal \"$nameSignal_s\" has been requested".
            "# but is not configured in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
          my $ecucSignalDutyCycle_s = $ecucSignalDutyCycle_ph->{'content'};
          if ($ecucSignalDutyCycle_s ne $ecucSignalDutyCycleReq_s)
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The Duty Cycle of signal \"$nameSignal_s\" has been configured as".
            "# \"$ecucSignalDutyCycle_s\" in data set \"$nameDataSet_s\" ".
            "# but has been requested to be \"$ecucSignalDutyCycleReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate Init Period
      my $ecucInitPeriodReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_InitPeriod'};
      if (defined($ecucInitPeriodReq_ph))
      {
        my $ecucSignalInitPeriodReq_s = $ecucInitPeriodReq_ph->{'content'};
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalInitPeriod_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                               ->{$nameSignal_s}
                                                               ->{'rba_IoSigPwm_InitPeriod'};
          if (!defined($ecucSignalInitPeriod_ph))
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# An Init Period for signal \"$nameSignal_s\" has been requested but is not configured in data set".
            "# \"$nameDataSet_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
          my $ecucSignalInitPeriod_s = $ecucSignalInitPeriod_ph->{'content'};
          if ($ecucSignalInitPeriod_s ne $ecucSignalInitPeriodReq_s)
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The Init Period of signal \"$nameSignal_s\" has been configured as".
            "# \"$ecucSignalInitPeriod_s\" in data set \"$nameDataSet_s\"".
            "# but has been requested to be \"$ecucSignalInitPeriodReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate init strategy
      my $ecucSignalInitStrategyReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_InitStrategy'};
      if (defined($ecucSignalInitStrategyReq_ph))
      {
        my $ecucSignalInitStrategyReq_s = $ecucSignalInitStrategyReq_ph->{'content'};
        if (($ecucSignalInitStrategyReq_s ne 'AnyReset') && ($ecucSignalInitStrategyReq_s ne 'PwrOnReset'))
        {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# Invalid setting of the initialization strategy of signal request \"$nameSignal_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
        }
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalInitStrategy_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                 ->{$nameSignal_s}
                                                                 ->{'rba_IoSigPwm_InitStrategy'};
          if (!defined($ecucSignalInitStrategy_ph))
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# An initialization strategy for signal \"$nameSignal_s\" has been requested".
            "# but is not configured in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
          my $ecucSignalInitStrategy_s = $ecucSignalInitStrategy_ph->{'content'};
          if ($ecucSignalInitStrategy_s ne $ecucSignalInitStrategyReq_s)
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The initialization strategy of signal \"$nameSignal_s\" has been configured as".
            "# \"$ecucSignalInitStrategy_s\" in data set \"$nameDataSet_s\"".
            "# but has been requested to be \"$ecucSignalInitStrategyReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate Max Period
      my $ecucMaxPeriodReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_MaxPeriod'};
      if (defined($ecucMaxPeriodReq_ph))
      {
        my $ecucSignalMaxPeriodReq_s = $ecucMaxPeriodReq_ph->{'content'};
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalMaxPeriod_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                              ->{$nameSignal_s}
                                                              ->{'rba_IoSigPwm_MaxPeriod'};
          if (!defined($ecucSignalMaxPeriod_ph))
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# An Max Period for signal \"$nameSignal_s\" has been requested but is not configured in".
            "# data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
          my $ecucSignalMaxPeriod_s = $ecucSignalMaxPeriod_ph->{'content'};
          if ($ecucSignalMaxPeriod_s ne $ecucSignalMaxPeriodReq_s)
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The Max Period of signal \"$nameSignal_s\" has been configured as \"$ecucSignalMaxPeriod_s\" in".
            "# data set \"$nameDataSet_s\" but has been requested to be \"$ecucSignalMaxPeriodReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate Min Period
      my $ecucMinPeriodReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_MinPeriod'};
      if (defined($ecucMinPeriodReq_ph))
      {
        my $ecucSignalMinPeriodReq_s = $ecucMinPeriodReq_ph->{'content'};
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalMinPeriod_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                              ->{$nameSignal_s}
                                                              ->{'rba_IoSigPwm_MinPeriod'};
          if (!defined($ecucSignalMinPeriod_ph))
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# An Min Period for signal \"$nameSignal_s\" has been requested but is not configured in data set".
            "# \"$nameDataSet_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
          my $ecucSignalMinPeriod_s = $ecucSignalMinPeriod_ph->{'content'};
          if ($ecucSignalMinPeriod_s ne $ecucSignalMinPeriodReq_s)
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The Min Period of signal \"$nameSignal_s\" has been configured as \"$ecucSignalMinPeriod_s\" in".
            "# data set \"$nameDataSet_s\" but has been requested to be \"$ecucSignalMinPeriodReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate Notification
      my $ecucNotificationReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_Notification'};
      if (defined($ecucNotificationReq_ph))
      {
        my $ecucSignalNotificationReq_s = $ecucNotificationReq_ph->{'content'};
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalNotification_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                ->{$nameSignal_s}
                                                                ->{'rba_IoSigPwm_Notification'};
          if (!defined($ecucSignalNotification_ph))
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# An Notification for signal \"$nameSignal_s\" has been requested but is not configured".
            "# in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
          my $ecucSignalNotification_s = $ecucSignalNotification_ph->{'content'};
          if ($ecucSignalNotification_s ne $ecucSignalNotificationReq_s)
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The Notification of signal \"$nameSignal_s\" has been configured as \"$ecucSignalNotification_s\"".
            "# in data set \"$nameDataSet_s\" but has been requested to be \"$ecucSignalNotificationReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate output protection strategy
      my $ecucSignalOutProtectStrategyReq_ph = $ecucSignalReq_ph->{'rba_IoSigPwm_OutProtectStrategy'};
      if (defined($ecucSignalOutProtectStrategyReq_ph))
      {
        my $ecucSignalOutProtectStrategyReq_s = $ecucSignalOutProtectStrategyReq_ph->{'content'};
        if (($ecucSignalOutProtectStrategyReq_s ne 'SwitchOff') &&
             ($ecucSignalOutProtectStrategyReq_s ne 'CurrentLimit') &&
             ($ecucSignalOutProtectStrategyReq_s ne 'NoProtect'))
        {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# Invalid setting of the output protection strategy of signal request \"$nameSignal_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
        }
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
            my $ecucSignalOutProtectStrategy_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                         ->{$nameSignal_s}
                                                                         ->{'rba_IoSigPwm_OutProtectStrategy'};
            if (!defined($ecucSignalOutProtectStrategy_ph))
            {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "# An output protection strategy for signal \"$nameSignal_s\" has been requested but is not configured".
              "# in data set \"$nameDataSet_s\"!\n" .
              "#\n" .
              "# configuration file: FileRef\n" .
              "# module description: Module\n" .
              "#\n";
            }
            my $ecucSignalOutProtectStrategy_s = $ecucSignalOutProtectStrategy_ph->{'content'};
            if ($ecucSignalOutProtectStrategy_s ne $ecucSignalOutProtectStrategyReq_s)
            {
                $ReturnError_s .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "# The output protection strategy of signal \"$nameSignal_s\" has been configured as".
                "# \"$ecucSignalOutProtectStrategy_s\" in data set \"$nameDataSet_s\" but has been requested to be".
                "# \"$ecucSignalOutProtectStrategyReq_s\"!\n" .
                "#\n" .
                "# configuration file: FileRef\n" .
                "# module description: Module\n" .
                "#\n";
            }
        }
      }
    }
    if ($ReturnError_s)
    {
        conf_process::Exit("$ReturnError_s");
    }
  }
  else
  {
    # Unexpected request validation mode
    conf_process::Exit("ERROR ($nameAction_s):
                        The signal request validation mode \"$ecucValidationMode_s\" is not supported!");
  }
}

#----------------------------------------------------------------------------------------------------------------------

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildVariantName: Extracts the variant name from the name of a postbuild data set.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Complete name of a post build data set [IN]
#
# Example:
# $_[1]:   "rba_IoSigPwm_ConfigSet_4Cyl"
# Returns: "_4Cyl"
#----------------------------------------------------------------------------------------------------------------------

sub GetPostBuildVariantName
{
    # Store supplied information
    my $nameAction_s             = $_[0];
    my $namePostBuildDataSet_s   = $_[1];

    my $nameVariant_s;

    if ($namePostBuildDataSet_s =~ /^rba_IoSigPwm_ConfigSet$/)
    {
        $nameVariant_s = "";
    }
    elsif ($namePostBuildDataSet_s =~ /^rba_IoSigPwm_ConfigSet(_.+)$/)
    {
        $nameVariant_s = $1;
    }
    else
    {
        conf_process::Exit("ERROR ($nameAction_s): \"$namePostBuildDataSet_s\" ".
                           "is not a valid post-build configuration name!\n".
                           "Valid names are: rba_IoSigPwm_ConfigSet or rba_IoSigPwm_ConfigSet_<PostbuildName>.");
    }
    # Return the result
    return $nameVariant_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetHashFromKeyedArray: Takes an array as supplied by the configuration framework where the corresponding
#                        configuration data is a keyed group with an upper muliplicity greater than one.
#                        From this array, a hash is generated and returned with the keys of this hash being
#                        the contents of the key item.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to an array of keyed group instances [IN]
# $_[2]: Name of the configuration container represented by this array [IN]
# $_[3]: Name of the key item in this array [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetHashFromKeyedArray
{
  # Store supplied information and declare result hash
  my $nameAction_s  = $_[0];
  my $ecucArray_pa  = $_[1];
  my $nameArray_s   = $_[2];
  my $nameKeyItem_s = $_[3];
  my %result_h;
  my $ReturnError_s = '';

  # Create a hash from the input array
  foreach my $ecucArrayInstance_ph (@{$ecucArray_pa})
  {
    if (!exists($ecucArrayInstance_ph->{$nameKeyItem_s}))
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not exist!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    my $ecucKeyItem_ph = $ecucArrayInstance_ph->{$nameKeyItem_s};
    if (!exists($ecucKeyItem_ph->{'content'}))
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not have content data!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    my $ecucKey_s = $ecucKeyItem_ph->{'content'};
    if (exists($result_h{$ecucKey_s}))
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   The item \"$ecucKey_s\" is contained more than once inside \"$nameArray_s\"!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    $result_h{$ecucKey_s} = $ecucArrayInstance_ph;
  }
  if ($ReturnError_s)
  {
    conf_process::Exit("$ReturnError_s");
  }
  else
  {
    # Return result
    return %result_h;
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateInclude: Returns a string for header inclusion.
#
# Parameters:
# $_[0]: Name of the header [IN]
# $_[1]: Name of the component [IN]
#
# Returns: Include string
#----------------------------------------------------------------------------------------------------------------------
sub GenerateInclude
{
  my $Header_s   = $_[0];
  my $CompName_s = $_[1];
  my $Include_s  = '';
  $Include_s .= "#include \"$Header_s\"\n";
  $Include_s .= "#if (!defined(" . uc($CompName_s) .
                "_AR_RELEASE_MAJOR_VERSION) || (" . uc($CompName_s) .
                "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))\n";
  $Include_s .= "#error \"AUTOSAR major version undefined or mismatched\"\n";
  $Include_s .= "#endif\n";
  $Include_s .= "#if (!defined(" . uc($CompName_s) .
                "_AR_RELEASE_MINOR_VERSION) || (" . uc($CompName_s) .
                "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))\n";
  $Include_s .= "#error \"AUTOSAR minor version undefined or mismatched\"\n";
  $Include_s .= "#endif\n";

  return $Include_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceType: Extracts the device type from a given ConnectedTo string.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: ConnectedTo string [IN]
#
# Example:
# Input:   "CJ950_01_00"
# Returns: "CJ950"
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceType
{
  my $nameAction_s   = $_[0];
  my $connectedTo_s  = $_[1];

  $connectedTo_s =~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/;

  if(!defined $1)
  {
    conf_process::Exit("ERROR ($nameAction_s): $connectedTo_s is not a valid device type string!");
  }

  return $1;
}

#######################################################################################################################
##################################################  Helper methods ####################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    #available here use File::Basename;
    # return name of component file
    #return basename(__FILE__)
    return __FILE__;
}

#---------------------------------------------------------------------------------------------------
#
# CreateDefine
#
# Subroutine to generate a #define
#
# parameters:
# 0: Name of the define to be generated
# 1: Value which should be assigned to the define
#
# return value:
# 0: #define text as a scalar
#
#---------------------------------------------------------------------------------------------------
sub CreateDefine
{
  my $name_s  = $_[0];
  my $value_s = $_[1];

  return sprintf("#define %-55s %s\n",$name_s,$value_s);
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
