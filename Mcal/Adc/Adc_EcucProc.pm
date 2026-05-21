#<RBHead>
#************************************************************************
#                                                                       *
#                      ROBERT BOSCH GMBH                                *
#                          STUTTGART                                    *
#                                                                       *
#          Alle Rechte vorbehalten - All rights reserved                *
#                                                                       *
#************************************************************************
#
#************************************************************************
#    Administrative Information (automatically filled in by eASEE)      *
#************************************************************************
#
# $Filename__:$
#
# $Author____:$
#
# $Function__:$
#
#************************************************************************
# $Domain____:$
# $User______:$
# $Date______:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
# $Type______:$
# $State_____:$
# $Generated_:$
#************************************************************************
#
# $UniqueName:$
# $Component_:$
#
#
#************************************************************************
#</RBHead>

package Adc_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;
use POSIX qw(ceil);
use POSIX qw(floor);

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_Reports_s  = $_[1][6];
  my $path_Logs_s     = $_[1][5];
  my $path_scripts_s  = $_[2];

  # Get current function name
  my $nameAction_s = (caller(0))[3];

  conf_process::Log("Start " . WhoAmI() . " script");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop("Adc");

  # For test purposes write the generated hash as text to a file
  conf_process::GenerateFile("$path_Logs_s/Adc_Dump.txt", Dumper( $ecuc_ph ));

  # Check if there is Adc configuration available
  if(defined $ecuc_ph)
  {
    # get machine type name
    my $MachineSubType_s = GetMachineSubType();

    # get pointer to machine data
    my $MachineData_ph = GetMachineData($MachineSubType_s,$path_scripts_s);

    # read input clock and caluclate possible devider settings
    my $FrqIn_s = GetClockFrequency($MachineData_ph);
    my $ClockSetting_ph = CalcClockSetting($MachineData_ph,$FrqIn_s);

    # Get the ECUC values for this module
    my %ecucGeneral_h = GetGeneral($ecuc_ph,$MachineData_ph);
    my %ecucConfig_h  = GetConfig($ecuc_ph,$MachineData_ph,$ClockSetting_ph);
    my %ecucPublished_h = GetPublishedInfo($ecuc_ph);
    CheckMuxData(\%ecucConfig_h,\%ecucGeneral_h,$MachineData_ph);

    GenerateHwUnitList(\%ecucConfig_h, $MachineData_ph);
    my $Adc_GlobalConfig_s = GenerateGlobalConfig(\%ecucConfig_h);
    my $Adc_GroupList_s = GenerateGroupList(\%ecucConfig_h);
    my $Adc_SignalList_s = GenerateSignalList(\%ecucConfig_h);
    my $Adc_SignalRefTable_s = GenerateSignalReferenceList(\%ecucConfig_h,$MachineData_ph);
    my $Adc_ConfigList_s = GenerateConfigList(\%ecucConfig_h, \%ecucGeneral_h, $MachineData_ph);

    my $Adc_MuxConfig_s = GenerateAMuxConfig(\%ecucConfig_h, \%ecucGeneral_h, $MachineData_ph);
    my %Adc_PostBuildCfg_h = GenerateConfigData(\%ecucConfig_h, \%ecucGeneral_h, $MachineData_ph);
    my $Adc_NotificationList_s  = GenerateCallbackList(\%ecucConfig_h);

    # add Adc_ConfigType constants
    (my $Adc_ConfigTypeDeclaration_s,
     my $Adc_ConfigTypeDefinition_s) = GenerateAdcConfigType(\%ecucConfig_h);

    # Invoke the actual generator methods
    GenerateCfgH($path_scripts_s, $path_headers_s, \%ecucGeneral_h, \%ecucConfig_h, \%ecucPublished_h,
           $MachineData_ph,$Adc_GroupList_s, $Adc_SignalList_s, $Adc_ConfigList_s,
           $Adc_ConfigTypeDeclaration_s);
    GenerateCfgC($path_scripts_s, $path_csources_s,
           $Adc_ConfigTypeDefinition_s, $Adc_GlobalConfig_s, $Adc_MuxConfig_s, $Adc_SignalRefTable_s,
           $Adc_NotificationList_s,\%Adc_PostBuildCfg_h);

    # generate special report file containing the main hash
    conf_process::GenerateFile("$path_Logs_s/Adc_Config.txt",
                             "%ecucGeneral_h:\n" . Dumper( \%ecucGeneral_h ) . "\n" .
                             "%ecucConfig_h:\n" . Dumper( \%ecucConfig_h ) . "\n" .
                             "%ecucPublished_h:\n" . Dumper( \%ecucPublished_h ));

    GenerateReport($path_Reports_s, \%ecucGeneral_h, \%ecucConfig_h, $MachineData_ph);

    conf_process::Log("File generation finished.");
  }
  else
  {
    conf_process::Log("No Adc configuration present.");

    # Create empty source and header files
    GenerateCfgH($path_scripts_s, $path_headers_s, undef, undef, undef, undef, '', '', '', '', '');
    GenerateCfgC($path_scripts_s, $path_csources_s, '', '', '', '', '', undef);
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
  my $path_Reports_s    = $_[1][6];
  my $path_Logs_s       = $_[1][5];
  my $path_scripts_s    = $_[2];

  my $strErrorLog_s = "";

  # Get current function name
  my $nameAction_s = (caller(0))[3];

  conf_process::Log("Start " . WhoAmI() . " script");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop("Adc");

  # For test purposes write the generated hash as text to a file
  #conf_process::GenerateFile("$path_Logs_s/Adc_Dump_Forward.txt", Dumper( $ecuc_ph ));

  # Check if there is Adc configuration available
  if(defined $ecuc_ph)
  {
    # get machine type name
    my $MachineSubType_s = GetMachineSubType();

    # get pointer to machine data
    my $MachineData_ph = GetMachineData($MachineSubType_s,$path_scripts_s);

    #print "Machine data with Subtype Info:\n";
    #print Dumper( \$MachineData_ph );

    # read input clock and caluclate possible devider settings
    my $FrqIn_s = GetClockFrequency($MachineData_ph);
    my $ClockSetting_ph = CalcClockSetting($MachineData_ph,$FrqIn_s);

    # Get the ECUC values for this module
    my %ecucGeneral_h = GetGeneral($ecuc_ph,$MachineData_ph);
    my %ecucConfig_h  = GetConfig($ecuc_ph,$MachineData_ph,$ClockSetting_ph);
    my %ecucPublished_h = CreatePublishedInfo($ecuc_ph);

    CheckConfigData(\%ecucConfig_h,\%ecucGeneral_h);

    # generate special report file containing the main hash
    #conf_process::GenerateFile("$path_Logs_s/Adc_Config_Forward.txt",
    #                         "%ecucGeneral_h:\n" . Dumper( \%ecucGeneral_h ) . "\n" .
    #                         "%ecucConfig_h:\n" . Dumper( \%ecucConfig_h ) . "\n" .
    #                         "%ecucPublished_h:\n" . Dumper( \%ecucPublished_h ));

    CheckMuxData(\%ecucConfig_h,\%ecucGeneral_h,$MachineData_ph);

    # Push missing published info to ConfProcess
    if (scalar(keys(%ecucPublished_h)) > 0)
    {
      PushPublishedInfo(\%ecucPublished_h);
    }

    #push information to port module
    Push2Port(\%ecucConfig_h, \%ecucGeneral_h, $MachineData_ph);
  }
  else
  {
    conf_process::Log("No Adc configuration present.");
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
  my %Adc_PostBuildCfg_h;

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
    # reset counter
    my $NumHwUnitUsed=0;

    # create parameters for HW Unit
    my $Adc_HwUnit_s = "";

    # extract suffix from post build version for name build in configuration
    my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

    # loop over all HwUnits
    foreach my $Adc_HwUnitName_s (sort(keys(%{$ecucConfig_ph->{'HwUnits'}})))
    {
      #check if this HwUnit is available in this PbVar
      if (exists $ecucConfig_ph->{'HwUnits'}{$Adc_HwUnitName_s}{$PbVar})
      {
        #increment counter
        $NumHwUnitUsed++;
      }
    }

    #store max number for future use
    $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwUnitsUsed'} = $NumHwUnitUsed;

    # add channel list
    if ($MachineData_ph->{'Machine_Name'} eq 'ST')
    {
      $Adc_PostBuildCfg_h{$PbVar} .= GenerateChannelList_ST($ecucConfig_ph, $PbVar, $MachineData_ph, $PbVarSuffix_s);
    }
    else
    {
      $Adc_PostBuildCfg_h{$PbVar} .= GenerateChannelList($ecucConfig_ph, $PbVar, $MachineData_ph, $PbVarSuffix_s);
    }

    # No HwConfig constants used, do only a check.
    GenerateLogicalUnitIds($ecucConfig_ph, $PbVar, $MachineData_ph, $PbVarSuffix_s);

    # add groupdef constants
    $Adc_PostBuildCfg_h{$PbVar} .= GenerateGroupDefType($ecucConfig_ph, $ecucGeneral_ph, $PbVar, $MachineData_ph, $PbVarSuffix_s);

  }

  return (%Adc_PostBuildCfg_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateGroupDefType: Creates a string with the Adc_Cfg_GroupConfigType constants
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Reference to (already prepared) general data [IN]
# $_[2]: Active post build variant [IN]
# $_[3]: Reference to the machine dependent hash [IN]
# $_[4]: the suffix belonging to post build variant
#----------------------------------------------------------------------------------------------------------------------
sub GenerateGroupDefType
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucGeneral_ph                  = $_[1];
  my $PbVar                           = $_[2];
  my $MachineData_ph                  = $_[3];
  my $PbVarSuffix                     = $_[4];

  my $GroupDefTypeName_s;
  my $Adc_Cfg_GroupConfigType_s                = '';
  my $Adc_Cfg_GroupConfigTypeSum_s             = '';
  my $Adc_Cfg_GroupConfigFound_s               = 0;

  #for debugging purpose only:
  #conf_process::GenerateFile("c:/tmp/Adc_Dumper.txt", Dumper(\$ecucConfig_ph));
  #conf_process::GenerateFile("c:/tmp/Adc_Machine_Dumper.txt", Dumper(\$MachineData_ph));

  #get number of used groups
  my $HwUnitNum_s = $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwUnitsUsed'};

  #create Name for constant
  my $GroupDefTypeSumName_s = "Adc_Rb_GroupConfig" . "$PbVarSuffix" . "_ast";

  #create counter to store number of configured groups
  my $GroupDefTypeNum = 0;

  $Adc_Cfg_GroupConfigTypeSum_s .= '#define RBA_ADC_START_SECTION_CONST_32' . "\n";
  $Adc_Cfg_GroupConfigTypeSum_s .= '#include "Adc_MemMap.h"' . "\n";

  #add header line
  $Adc_Cfg_GroupConfigTypeSum_s .= "static const Adc_Cfg_GroupConfigType " . "$GroupDefTypeSumName_s" . "[] =\n\{\n";

  # loop over all groups
  foreach my $Adc_GroupName_s (sort(keys(%{$ecucConfig_ph->{'Groups'}})))
  {
    if (exists ($ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}))
    {
      $Adc_Cfg_GroupConfigFound_s = 1;

      #create Name for constant
      $GroupDefTypeName_s = "Adc_Rb_GroupConfig_" . "$Adc_GroupName_s" . "$PbVarSuffix" . "_st";

      #store name for future use
      $ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'GroupDefTypeName'} = $GroupDefTypeName_s;

      #add header line
      $Adc_Cfg_GroupConfigType_s .= "#define " . "$GroupDefTypeName_s" . " \\\n\{ \\\n";

      #add number of used ports
      my $Adc_PortCnt_s = scalar(@{$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcChannels'}});
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, $Adc_PortCnt_s . ",","number of used ports" , " \\");

      # add channel list
      if ($MachineData_ph->{'Machine_Name'} ne 'ST')
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, '{' . "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'ChannelBitCodedList'}" . '}' . ", ", "channel list" , " \\");
      }
      else
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, '{' . "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'ChannelList'}" . '}' . ", ", "channel list" , " \\");
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, '{' . "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'ChannelInfoList'}" . '}' . ", ", "channel info" , " \\");
      }

      # add resolution
      # standard is 12-Bit, other values has to be defined in machine data
      my $resolution_s = 12;
      if (exists $MachineData_ph->{'UnitNameTranslation'})
      {
        my $unitId_s = $ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcHwUnitId'};
        if (exists $MachineData_ph->{'UnitNameTranslation'}{$unitId_s})
        {
          # Extract resolution from unit name to prevent redundant information hash.
          $MachineData_ph->{'UnitNameTranslation'}{$unitId_s} =~ /(ADC_RB_)([\d]+)B_.+/;
          $resolution_s = $2;
        }
      }
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "ADC_PRV_RESOLUTION_".$resolution_s."BIT" . ",", "resolution" , " \\");


      # add trigger source
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcGroupTriggSrc'}" . ",", "trigger source" , " \\");

      # add trigger type
      if ($ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcHwTrigSignal'} =~ /ADC_HW_TRIG/)
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcHwTrigSignal'}" . ",", "trigger type" , " \\");
      }
      else
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, 'ADC_HW_TRIG_RISING_EDGE' . ",", "trigger type" , " \\");
      }

      # logical HW Id
      my $HwUnitName_s = $ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcHwUnitShortName'};
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'HwUnits'}{$HwUnitName_s}{$PbVar}{'AdcHwUnitLogicalNum'}" . ",", "logical HW Id" , " \\");

      # physical HW Id
      my $HwNumPhys_s = GetHwUnitId($ecucConfig_ph, $HwUnitName_s, $PbVar, $MachineData_ph);
      if (defined $MachineData_ph->{'UnitIndex'}{$HwNumPhys_s})
      {
          if ($HwNumPhys_s eq 'B')
          {
            $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "ADC_RB_HW_UNIT_BKG,", "physical HW Id (HW unit number)" , " \\");
          }
          else
          {
            $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "ADC_RB_HW_UNIT" . "$MachineData_ph->{'UnitIndex'}{$HwNumPhys_s}" . ",", "physical HW Id (HW unit number)" , " \\");
          }
      }

      # add group priority
      if ($HwNumPhys_s eq 'B')
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "ADC_PRV_PRIORITY_BKG" . ",", "group priority" , " \\");
      }
      else
      {
        if ($ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcGroupPriority'} eq "0")
        {
          $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "ADC_PRV_PRIORITY_LOW" . ",", "group priority" , " \\");
        }
        else
        {
          $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "ADC_PRV_PRIORITY_HIGH" . ",", "group priority" , " \\");
        }
      }

      # add priority implementation
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucGeneral_ph->{'AdcPriorityImplementation'}" . ",", "priority implementation" , " \\");

      # add replacement mode
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcGroupReplacement'}" . ",", "replacement mode" , " \\");

      # add access mode
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcGroupAccessMode'}" . ",", "access mode" , " \\");

      # add conversion mode
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcGroupConversionMode'}" . ",", "conversion mode" , " \\");

      # add buffer mode
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcStreamingBufferMode'}" . ",", "buffer mode" , " \\");

      # add number of conversions dependent on mode
      if ($ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcGroupAccessMode'} eq 'ADC_ACCESS_MODE_STREAMING')
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcStreamingNumSamples'}" . ",", "number of conversions" , " \\");
      }
      else #single mode
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "1" . ",", "number of conversions" , " \\");
      }

      # add gate signal
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, 'ADC_PRV_GROUP_GATE_EMPTY' . ",", "gate signal" , " \\");

      # HW-Trigger -> use trigger line 0 normally
      if($ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcGroupTriggSrc'} eq 'ADC_TRIGG_SRC_HW')
      {
        # Exception: workaround for IFX device 4 where HW-unit 8 and background shares the same trigger lines in step A.
        # Use for all other steps, too, for compatibility purpose.
        if (($MachineData_ph->{'MachineSubType'} =~ /^MCU_RB_IFX_UC1_DEV4/)
            && (exists $ecucConfig_ph->{'BackgroundGroup'}{$PbVar})
            && ($Adc_GroupName_s eq $ecucConfig_ph->{'BackgroundGroup'}{$PbVar}))
        {
          # must use different trigger line 1 due to workaround for step A
          $Adc_Cfg_GroupConfigType_s .= CreateLine(1, 'ADC_PRV_GROUP_TRIG1' . ",", "trigger line" , " \\");
        }
        else
        {
          $Adc_Cfg_GroupConfigType_s .= CreateLine(1, 'ADC_PRV_GROUP_TRIG0' . ",", "trigger line" , " \\");
        }
      }
      else
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, 'ADC_PRV_GROUP_TRIG_EMPTY' . ",", "trigger line" , " \\");
      }

      #add multiplexer configuration
      if (exists $ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AMUX_use'})
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'AMUX'}{'MuxDefTypeSumName'}{$PbVar}" . ",", "multiplexer configuration" , " \\");
      }
      else
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "NULL_PTR" . ",", "multiplexer configuration" , " \\");
      }

      #add Callback pointer depending if notification is activated
      if ($ecucGeneral_ph->{'AdcGrpNotifCapability'} != 0)
      {
        if ( (!defined $ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcNotification'}) ||
             ($ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcNotification'} eq 'NULL_PTR') ||
             ($ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcNotification'} eq '') )
        {
          $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "NULL_PTR" . ",", "Callback" , " \\");
        }
        else
        {
          my $Adc_Callback_s = $ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcNotification'};
          $Adc_Cfg_GroupConfigType_s .= CreateLine(1, '&' . "$Adc_Callback_s" . ",", "Callback" , " \\");

          # store callback name for further use (extern declaration)
          $ecucConfig_ph->{'Callbacks'}{$Adc_Callback_s}{$PbVar} = $Adc_GroupName_s;
        }
      }
      else
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "NULL_PTR" . ",", "Callback" , " \\");
      }

      if ($MachineData_ph->{'Machine_Name'} ne 'ST')
      {
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'DirectResAccessBitCoded'}" . ",", "Bitmask for direct accessed channels" , " \\");
        $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'DmaUsageBitCoded'}" . ",", "Bitmask for DMA handled channels" , " \\");
      }
      $Adc_Cfg_GroupConfigType_s .= CreateLine(1, "$ecucConfig_ph->{'Groups'}{$Adc_GroupName_s}{$PbVar}{'AdcRbChannelResDmaName_s'}" . ",", "Shortname of DMA" , " \\");

      #add end line
      $Adc_Cfg_GroupConfigType_s .= "\}\n\n";

      # add name to sum string
      $Adc_Cfg_GroupConfigTypeSum_s .= "    $GroupDefTypeName_s" . ",\n";

      #increment counter
      $GroupDefTypeNum++;
    }
  }

  #store name for future use
  $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'GroupDefTypeSumName'} = $GroupDefTypeSumName_s;

  #store number of configured groups for future use
  $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'GroupDefTypeNum'} = $GroupDefTypeNum;

  #add end line
  $Adc_Cfg_GroupConfigTypeSum_s .= "\};\n";
  $Adc_Cfg_GroupConfigTypeSum_s .= '#define RBA_ADC_STOP_SECTION_CONST_32' . "\n";
  $Adc_Cfg_GroupConfigTypeSum_s .= '#include "Adc_MemMap.h"' . "\n\n";

  if ($Adc_Cfg_GroupConfigFound_s == 1)
  {
    $Adc_Cfg_GroupConfigType_s .= "$Adc_Cfg_GroupConfigTypeSum_s";
  }
  else
  {
    $Adc_Cfg_GroupConfigType_s = '';
  }

  return ($Adc_Cfg_GroupConfigType_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateLogicalUnitIds: Put consecutive logical Id's to all configured HW units.
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Active post build variant [IN]
# $_[3]: Reference to the machine dependent hash [IN]
# $_[3]: the suffix belonging to post build variant [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateLogicalUnitIds
{
  my $ecucConfig_ph                   = $_[0];
  my $PbVar                           = $_[1];
  my $MachineData_ph                  = $_[2];
  my $PbVarSuffix                     = $_[3];
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  # create counter to store number of configured HW Units
  my $HwNumLogical_s = 0;

  # loop over all HwUnits
  foreach my $Adc_HwUnitName_s (sort(keys(%{$ecucConfig_ph->{'HwUnits'}})))
  {
    if (exists ($ecucConfig_ph->{'HwUnits'}{$Adc_HwUnitName_s}{$PbVar}))
    {
      my $HwNumPhys_s = GetHwUnitId($ecucConfig_ph, $Adc_HwUnitName_s, $PbVar, $MachineData_ph);
      unless (defined $MachineData_ph->{'UnitIndex'}{$HwNumPhys_s})
      {
          conf_process::Exit
          (
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Configured HW unit $HwNumPhys_s is not available for this device!\n" .
            "#\n" .
            "#   Pb-Var: $PbVar\n" .
            "#   Hw-Unit: $Adc_HwUnitName_s\n" .
            "#\n"
          );
      }

      # store logical Id according to physical Id to reference later
      $ecucConfig_ph->{'HwConf'}{$HwNumPhys_s} = $HwNumLogical_s;

      #increment Id counter
      $HwNumLogical_s++;
    }
  }

  # store number of configured HW units for future use
  $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwConfTypeNum'} = $HwNumLogical_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateAdcConfigType: Creates a string with the Adc_ConfigType constants
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateAdcConfigType
{
  my $ecucConfig_ph = $_[0];

  # get all postbuild configuration names
  # -> the returned list of postbuild configuration names is already sorted
  my @PbCfgNames_a = @{GetPbCfgNames($ecucConfig_ph)};

  # set start text
  my $Adc_ConfigTypeDeclaration_s
    = "/*!\n"
    . " ***************************************************************************************************\n"
    . " \\brief Declarations of Adc_ConfigType for each post build variant\n"
    . " ***************************************************************************************************\n"
    . " */\n\n";

  # create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
  if (scalar(@PbCfgNames_a) > 1)
  {
    $Adc_ConfigTypeDeclaration_s .= join("", map(CreateDefine("Adc_Config" . ExtractPostBuildName($_), $_),
                                                              @PbCfgNames_a)) . "\n";
  }
  else
  {
    # special treatment in case only one PB variant is present
    $Adc_ConfigTypeDeclaration_s .= CreateDefine("Adc_Config", $PbCfgNames_a[0]) . "\n";
  }

  my $Adc_ConfigTypeDefinition_s
    = "/****************************************************************************************************\n"
    . " Definitions of Adc_ConfigType for each post build variant\n"
    . "****************************************************************************************************/\n";

  $Adc_ConfigTypeDeclaration_s .= '#define RBA_ADC_START_SECTION_CONST_32' . "\n";
  $Adc_ConfigTypeDeclaration_s .= '#include "Adc_MemMap.h"' . "\n";

  $Adc_ConfigTypeDefinition_s .= '#define RBA_ADC_START_SECTION_CONST_32' . "\n";
  $Adc_ConfigTypeDefinition_s .= '#include "Adc_MemMap.h"' . "\n";

  # loop over all postbuild variants
  foreach my $PbVar (@PbCfgNames_a)
  {
    # get number of HwUnits in this post build variant
    my $NumHwUnit_s = $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwUnitsUsed'};

    # add start line
    $Adc_ConfigTypeDefinition_s .= "const Adc_ConfigType " . "$PbVar" . " =\n\{\n";

    # add global config pointer
    $Adc_ConfigTypeDefinition_s .= CreateLine(1, "&Adc_Cfg_GlobalConfig_st" . ",", "global config ptr", "");

    # add pointer to signal reference table
    if (exists $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'SignalRefTableName'})
    {
        # add pointer to group list
        $Adc_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'GroupDefTypeSumName'}" . "," , "group list ptr" , "");
    }
    else
    {
        # no configuration available
        $Adc_ConfigTypeDefinition_s .= CreateLine(1, "NULL_PTR," , "group list ptr" , "");
    }

    # add number of Hw configs
    $Adc_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'HwConfTypeNum'}" . "," , "number of HW configs/unit entries" , "");

    # add max number of groups
    $Adc_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'GroupDefTypeNum'}" . "," , "number of group entries" , "");

    # add index of background group
    if (exists $ecucConfig_ph->{'BackgroundGroup'}{$PbVar})
    {
        my $Adc_ConfigBkgGroup_s = $ecucConfig_ph->{'BackgroundGroup'}{$PbVar};
        $Adc_ConfigTypeDefinition_s .= CreateLine(1, int($ecucConfig_ph->{'Groups'}{$Adc_ConfigBkgGroup_s}{'AdcGroupId'}) . "," , "index of background group" , "");
    }
    else
    {
        $Adc_ConfigTypeDefinition_s .= CreateLine(1, "0xFF" . "," , "background group does not exist" , "");
    }

    # add pointer to signal reference table
    if (exists $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'SignalRefTableName'})
    {
      $Adc_ConfigTypeDefinition_s .= CreateLine(1, "$ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'SignalRefTableName'}" . "," , "pointer to signal reference table" , "");
    }
    else
    {
      $Adc_ConfigTypeDefinition_s .= CreateLine(1, "NULL_PTR," , "pointer to signal reference table" , "");
    }

    # add end line
    $Adc_ConfigTypeDefinition_s .= "\};\n\n";

    # create declaration string
    $Adc_ConfigTypeDeclaration_s .= "extern const Adc_ConfigType " . "$PbVar".";\n";
  }

  $Adc_ConfigTypeDefinition_s .= '#define RBA_ADC_STOP_SECTION_CONST_32' . "\n";
  $Adc_ConfigTypeDefinition_s .= '#include "Adc_MemMap.h"' . "\n";

  $Adc_ConfigTypeDeclaration_s .= '#define RBA_ADC_STOP_SECTION_CONST_32' . "\n";
  $Adc_ConfigTypeDeclaration_s .= '#include "Adc_MemMap.h"' . "\n";
  return ($Adc_ConfigTypeDeclaration_s, $Adc_ConfigTypeDefinition_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCallbackList: Creates a string with the necessary extern declaration for the callback functions
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCallbackList
{
  my $ecucConfig_ph                   = $_[0];
  my $Adc_NotificationList_s = '';

  #set start text
  if (exists $ecucConfig_ph->{'Callbacks'})
  {
      $Adc_NotificationList_s = '/* declaration of callback functions */' . "\n";
      $Adc_NotificationList_s .= '#define ADC_START_SECTION_CODE_FAST' . "\n";
      $Adc_NotificationList_s .= '#include "Adc_MemMap.h"' . "\n";
      $Adc_NotificationList_s .= '/* MISRA RULE 8.8 VIOLATION: Callback functions declared for exclusive use inside this file. */' . "\n";

      # loop over all callback functions
      foreach my $CallbackName_s (sort(keys %{$ecucConfig_ph->{'Callbacks'}}))
      {
        $Adc_NotificationList_s .= 'extern void ' . "$CallbackName_s" . '(void);' . "\n";
      }

      $Adc_NotificationList_s .= '#define ADC_STOP_SECTION_CODE_FAST' . "\n";
      $Adc_NotificationList_s .= '#include "Adc_MemMap.h"' . "\n";
  }


  return ($Adc_NotificationList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateSignalList: Create defines for signal names
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateSignalList
{
  my $ecucConfig_ph                   = $_[0];

  my $Adc_SignalList_s                = '';

  # set start string
  $Adc_SignalList_s = '// The enumerated name list of all signals.'. "\n";
  $Adc_SignalList_s .= 'typedef enum'. "\n";
  $Adc_SignalList_s .= '{'. "\n";

  #loop over all channels
  foreach my $Adc_Channel_s (sort(keys(%{$ecucConfig_ph->{'Channels'}})))
  {
    $Adc_SignalList_s .= "    Adc_$Adc_Channel_s,\n";
  }
  $Adc_SignalList_s .= '    ADC_CFG_LAST_SIGNAL_NUMBER'. "\n";
  $Adc_SignalList_s .= '} Adc_Cfg_SignalNumber_ten;'. "\n";

  return ($Adc_SignalList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateSignalReferenceList: Create hash with signal index to physical HwUnit and channel number
#Note: Channel number is only provided if no multiplexer and not on background
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateSignalReferenceList
{
  my $ecucConfig_ph                   = $_[0];
  my $MachineData_ph                  = $_[1];
  my $nameAction_s                    = (caller(1))[3] . "->" . (caller(0))[3];
  my $Adc_SignalRefTable_s            = '';

  my $machineSubType_s = GetMachineSubType();

  # set start string
  $Adc_SignalRefTable_s = '// Resolve the unit index from the name offset.' . "\n";
  $Adc_SignalRefTable_s .= '#define RBA_ADC_START_SECTION_CONST_32' . "\n";
  $Adc_SignalRefTable_s .= '#include "Adc_MemMap.h"' . "\n";
  $Adc_SignalRefTable_s .= '/* MISRA RULE 11.3 VIOLATION: Pointer assignment to a register requires cast. */' . "\n";

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
      if (   (!exists $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'used'})
          || ($ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'used'} == 0))
      {
          # Nothing to do.
          next;
      }

      # extract suffix from post build version for name build in configuration
      my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

      #create and store name
      my $Adc_SignalRefTableName_s = "Adc_SignalIndex$PbVarSuffix_s" . "_pcst";
      $ecucConfig_ph->{'PostBuildNames'}{$PbVar}{'SignalRefTableName'} = $Adc_SignalRefTableName_s;

      $Adc_SignalRefTable_s .= "static const Adc_Cfg_SignalEntry_tst $Adc_SignalRefTableName_s" . "[ADC_CFG_LAST_SIGNAL_NUMBER] =\n";
      $Adc_SignalRefTable_s .= "{\n";

      #loop over all channels
      foreach my $Adc_Channel_s (sort(keys(%{$ecucConfig_ph->{'Channels'}})))
      {
          my $AdcHwBaseUnit_s = 0xFF;
          my $AdcChannelId_s = '0xFF';
          my $AdcGroupId_s = '0xFF';

          if (exists  $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar})
          {
              my $AdcHwUnitName_s = $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcHwUnitId'};
              my $AdcHwUnitNum_s = $AdcHwUnitName_s;
              my $AdcChannelNum_s = $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcChannelId'};

              # Special handling for DEVxPLUS
              if ($MachineData_ph->{'Machine_Name'} eq 'ST')
              {
                $AdcHwBaseUnit_s = $MachineData_ph->{'UnitIndex'}{$AdcHwUnitNum_s};
                $AdcHwUnitName_s = $MachineData_ph->{'UnitNameTranslation'}{$AdcHwUnitNum_s};
                $AdcHwUnitNum_s = $MachineData_ph->{'UnitHwTranslation'}{$AdcHwUnitNum_s};
                $AdcChannelId_s = $AdcChannelNum_s;
              }
              else
              {
                $AdcHwUnitNum_s =~ s/ADC_([\d]+)/$1/;
                $AdcHwUnitName_s =~ s/ADC_([\d]+)/ADC_RB_HW_UNIT$1/;
                $AdcHwBaseUnit_s = $1;
                $AdcChannelId_s = 'ADC_CH' . $AdcChannelNum_s;
              }

              #loop over all groups
              foreach my $Adc_Group_s (sort(keys(%{$ecucConfig_ph->{'Groups'}})))
              {
                  #check if the selected post build variant is part of the current group
                  if (exists  $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar})
                  {
                      #now loop over all channels
                      foreach my $Adc_ChannelName_s (sort(@{$ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcChannels'}}))
                      {
                          #if current channel name is found in current group: write group ID into channel list
                          if ($Adc_ChannelName_s eq $Adc_Channel_s)
                          {
                              $AdcGroupId_s = int($ecucConfig_ph->{'Groups'}{$Adc_Group_s}{'AdcGroupId'});
                              last;
                          }
                      }

                      #leave foreach if channel name has been found
                      unless ($AdcGroupId_s eq '0xFF') { last; }
                  }
              }

              my $AdcResAddr_s;
              if ($MachineData_ph->{Machine_Name} eq 'IFX')
              {
                  $AdcResAddr_s = "(Adc_ValueGroupType*)((uint32)(&VADC.UNIT[$AdcHwUnitName_s].GxRES[$AdcChannelNum_s]))";
              }

              elsif ($MachineData_ph->{Machine_Name} eq 'JDP')
              {
                  my $Adc_NumChannelsPerUnit = $MachineData_ph->{'NumChannelsPerUnit'};
                  if ($MachineData_ph->{MachineSubType} =~ /^MCU_RB_JDP_UC1_DEV2/)
                  {
                      # Note that JDP dev.2 has equal unit numbers only, therefore multiplier must be 8.
                      $Adc_NumChannelsPerUnit = 8;
                  }
                  $AdcResAddr_s = "(Adc_ValueGroupType*)((uint32)(&SARADC_$AdcHwUnitNum_s.ICDR[($Adc_NumChannelsPerUnit*$AdcHwUnitNum_s)+$AdcChannelNum_s])+2u)";
              }

              # Do not give channel number for ADC_B - direct access to result buffer does not make sense
              elsif ($MachineData_ph->{Machine_Name} eq 'ST')
              {
                  $AdcResAddr_s = "(Adc_ValueGroupType*)((uint32)(&$AdcHwUnitNum_s.ICDR[$AdcChannelNum_s])+2u)";
              }

              else
              {
                conf_process::Exit
                (
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   The machine name $MachineData_ph->{Machine_Name} is not yet supported!\n" .
                  "#\n"
                );
              }


              if (   (($MachineData_ph->{Machine_Name} eq 'IFX') || ($MachineData_ph->{Machine_Name} eq 'JDP'))
                  && ($AdcHwUnitName_s eq 'ADC_B'))
              {
                  $AdcHwBaseUnit_s = int($AdcChannelNum_s / 16);
                  $AdcChannelId_s = int($AdcChannelNum_s % 16);
              }

              # Do not enable register access for background conversion (reason: IFX with MUX uses DMA)
              if ($AdcHwUnitName_s eq 'ADC_B')
              {
                  $AdcHwUnitName_s = 'ADC_RB_HW_UNIT_BKG';
                  $AdcResAddr_s = 'NULL_PTR';
              }

              # Unknown channel for MUX (reason: IFX with MUX uses DMA)
              if (exists $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcMuxName'})
              {
                  $AdcChannelId_s = '0xFF';
                  $AdcResAddr_s = 'NULL_PTR';
              }

              # Create table entry for signal access.
              $Adc_SignalRefTable_s .= sprintf"  {%25s,%6s,%10s,%75s,%6s,}, /* $Adc_Channel_s */\n",$AdcHwUnitName_s,$AdcHwBaseUnit_s,$AdcChannelId_s,$AdcResAddr_s,$AdcGroupId_s;
          }
          else
          {
              #index not used in this postbuild variant
              $Adc_SignalRefTable_s .= sprintf"  {%25s,%6s,%10s,%75s,%6s,}, /* unused - $Adc_Channel_s */\n",'ADC_RB_HW_INVALID_UNIT',$AdcHwBaseUnit_s,$AdcChannelId_s,"NULL_PTR",$AdcGroupId_s;
          }
      }
      #add end string
      $Adc_SignalRefTable_s .= "};\n";

  }
  $Adc_SignalRefTable_s .= '#define RBA_ADC_STOP_SECTION_CONST_32' . "\n";
  $Adc_SignalRefTable_s .= '#include "Adc_MemMap.h"' . "\n";

  return ($Adc_SignalRefTable_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateConfigList: Create defines for list to declare enums
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
# $_[2]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateConfigList
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucGeneral_ph                  = $_[1];
  my $MachineData_ph                  = $_[2];

  my $Adc_ConfigList_s                = '';

  $Adc_ConfigList_s .= CreateDefine( "ADC_PRV_MAX_UNIT_ENTRIES", scalar(keys(%{$ecucConfig_ph->{'HwUnits'}}))."u");
  $Adc_ConfigList_s .= CreateDefine( "ADC_PRV_MAX_GROUP_ENTRIES", scalar(keys(%{$ecucConfig_ph->{'Groups'}}))."u");
  $Adc_ConfigList_s .= "// The maximum number of used internal MUX control units.\n";
  $Adc_ConfigList_s .= CreateDefine( "ADC_PRV_MAX_EMUX_ENTRIES", scalar(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}}))."u");

  # generate macros for Mux Control Units
  if (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'})
  {
      $Adc_ConfigList_s .= "\n";
      $Adc_ConfigList_s .= '//! \brief The names of the configured MUX.' . "\n";
  }
  if (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'0'})
  {
      $Adc_ConfigList_s .= CreateDefine( "ADC_PRV_EMUX0", '0u');
  }
  if (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'1'})
  {
      $Adc_ConfigList_s .= CreateDefine( "ADC_PRV_EMUX1", '1u');
  }

  if (($MachineData_ph->{'Machine_Name'} ne 'IFX') && ($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} == 1))
  {
    # For JDP/ST: If EMUX DMA workaround is active there must be configured a list of MSCR offsets for Port access.
    $Adc_ConfigList_s .= "\n// The enumerated MSCR offset for EMUX control ports.\n";
    $Adc_ConfigList_s .= "#define ADC_CFG_EMUXPORT_PC_3       35uL            // PC[3]\n";
    $Adc_ConfigList_s .= "#define ADC_CFG_EMUXPORT_PC_4       36uL            // PC[4]\n";
    $Adc_ConfigList_s .= "#define ADC_CFG_EMUXPORT_PC_5       37uL            // PC[5]\n";
    $Adc_ConfigList_s .= "#define ADC_CFG_EMUXPORT_PD_12      60uL            // PD[12]\n";
    $Adc_ConfigList_s .= "#define ADC_CFG_EMUXPORT_PD_13      61uL            // PD[13]\n";
    $Adc_ConfigList_s .= "#define ADC_CFG_EMUXPORT_PE_3       67uL            // PE[3]\n";
    $Adc_ConfigList_s .= "#define ADC_CFG_EMUXPORT_PI_10      138uL           // PI[10]\n";
    $Adc_ConfigList_s .= "#define ADC_CFG_EMUXPORT_PI_11      139uL           // PI[11]\n";
    $Adc_ConfigList_s .= "#define ADC_CFG_EMUXPORT_PI_12      140uL           // PI[12]\n";
  }

  return ($Adc_ConfigList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateGlobalConfig: Create the global config type
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateGlobalConfig
{
  my $ecucConfig_ph                   = $_[0];

  my $Adc_GlobalConfig_s                = '';

  # set start string
  $Adc_GlobalConfig_s = join("\n",
              '/* Global Config */',
              '#define RBA_ADC_START_SECTION_CONST_32',
              '#include "Adc_MemMap.h"',
              'static const Adc_Cfg_GlobalConfigType Adc_Cfg_GlobalConfig_st =',
              '{',
              '    (ADC_CFG_PRESCALER - 1u)',
              '};',
              '#define RBA_ADC_STOP_SECTION_CONST_32',
              '#include "Adc_MemMap.h"',
              '' # to get the last line feed
             );

  return ($Adc_GlobalConfig_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateAMuxConfig: Create the multiplexer configuration
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
# $_[2]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateAMuxConfig
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucGeneral_ph                  = $_[1];
  my $MachineData_ph                  = $_[2];
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  my $Adc_MuxConfig_s = "";

  # Do not create EMUX stuff if no EMUX is configured
  if ((exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'})  && (scalar(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}})) > 0))
  {
    $Adc_MuxConfig_s .= '#define RBA_ADC_START_SECTION_CONST_32' . "\n";
    $Adc_MuxConfig_s .= '#include "Adc_MemMap.h"';

    #add multiplexer configuration
    # loop over all postbuild variants
    foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
    {
      # extract suffix from post build version for name build in configuration
      my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

      $Adc_MuxConfig_s .= "\n";

      my $AdcNumMuxUsed_s = scalar(keys(%{$ecucConfig_ph->{'AMUX'}{'AMUX_Names'}}));
      my $AdcNumMuxMax = $MachineData_ph->{MuxUsedMax};

      if ($AdcNumMuxUsed_s > $AdcNumMuxMax)
      {
        conf_process::Exit
        (
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   $AdcNumMuxUsed_s Multiplexers configured!\n" .
          "#   Maximum $AdcNumMuxMax allowed!\n" .
          "#\n"
        );
      }

      # loop over all EMUX-Units
      foreach my $Adc_EMuxName_s (sort(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}})))
      {
        my $Adc_Cfg_ExtMuxDmaTypeName_s = 'Adc_Cfg_ExtMux' . "$Adc_EMuxName_s" . "$PbVarSuffix_s" . '_Dma_ast';
        $Adc_MuxConfig_s .= join("\n",
                  'static const Adc_Cfg_ExtMuxDmaType ' . "$Adc_Cfg_ExtMuxDmaTypeName_s" . '[] =',
                  '{',
                  '' # to get the last line feed
                 );

        #store name
        $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar}{'Adc_Cfg_ExtMuxDmaTypeName'} = $Adc_Cfg_ExtMuxDmaTypeName_s;

        my $AdcCntMux_s = 0;
        # loop over all multiplexers of this EMUX-Units
        foreach my $Adc_MuxName_s (sort(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar}{'AdcMuxNames'}})))
        {
          $Adc_MuxConfig_s .= '    {' . "\n";
          $Adc_MuxConfig_s .= '        ' . "$ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'AdcChannel'}" . ",\n";
          if (    (($MachineData_ph->{'Machine_Name'} eq 'IFX') || ($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} == 1))
               && (defined $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxNameDMA'}))
          {
            # add prefix rba_Dma_ which is needed due to AUTOSAR conform naming in DMA list
            $Adc_MuxConfig_s .= '        ' . "rba_Dma_".$ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxNameDMA'} . ",\n";
          }
          else
          {
            # may be that DMA is not used for JDP
            $Adc_MuxConfig_s .= '        ' . "RBA_DMA_NUM_IDS_E" . ",\n";
          }
          if (($MachineData_ph->{'Machine_Name'} eq 'IFX') || ($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} == 0))
          {
            $Adc_MuxConfig_s .= '        ' . "{ 0, 0, 0, },\n";
          }
          else
          {
            $Adc_MuxConfig_s .= '        ' . "{ $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxPort0'}, ";
            $Adc_MuxConfig_s .= "$ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxPort1'}, ";
            $Adc_MuxConfig_s .= "$ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxPort2'}, },\n";
          }
          $Adc_MuxConfig_s .= '    },' . "\n";
          $AdcCntMux_s++;
        }

        $Adc_MuxConfig_s .= "};\n";

      }
    }
    $Adc_MuxConfig_s .= '#define RBA_ADC_STOP_SECTION_CONST_32' . "\n";
    $Adc_MuxConfig_s .= '#include "Adc_MemMap.h"' . "\n";
    $Adc_MuxConfig_s .= "\n";


    my $Adc_ExtMuxConfigType_s;
    my $Adc_Cfg_ExtMuxConfigType_s                = '';
    my $Adc_Cfg_ExtMuxConfigTypeSum_s             = '';

    # loop over all postbuild variants
    foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
    {
      # extract suffix from post build version for name build in configuration
      my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

      # reset counter
      my $Adc_Emux_Cnt_s = 0;

      #create Name for constant
      my $MuxDefTypeSumName_s = "Adc_Cfg_ExtMuxConfig" . "$PbVarSuffix_s" . "_ast";

      $Adc_Cfg_ExtMuxConfigTypeSum_s .= '#define RBA_ADC_START_SECTION_CONST_32' . "\n";
      $Adc_Cfg_ExtMuxConfigTypeSum_s .= '#include "Adc_MemMap.h"' . "\n";

      #add header line
      $Adc_Cfg_ExtMuxConfigTypeSum_s .= "static const Adc_Cfg_ExtMuxConfigType " . "$MuxDefTypeSumName_s" . "[] =\n\{\n";

      # create list of input channels in ascending order
      my @inputChannels_a;
      foreach my $Adc_InputName_s (sort(keys(%{$ecucConfig_ph->{'AMUX'}{'AMUX_Inputs'}})))
      {
        my $channelNumber_s = $Adc_InputName_s;
        $channelNumber_s =~ s/ADC_([\d]+|B)_([\d]+)/$2/;
        push(@inputChannels_a, $channelNumber_s);
      }

      # loop over all EMUX-Units (not multiplexers)
      foreach my $Adc_EMuxName_s (sort(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}})))
      {
          if ( (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar})
             &&($ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar}{'AdcMuxName'}))
          {
            #count number of EMUX controller in PB var
            $Adc_Emux_Cnt_s++;

            #create Name for constant
            $Adc_ExtMuxConfigType_s = "Adc_Cfg_ExtMuxConfig_" . "$Adc_EMuxName_s" . "$PbVarSuffix_s" . "_st";

            #store name for future use
            $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar}{'MuxDefTypeName'} = $Adc_ExtMuxConfigType_s;

            #add header line
            $Adc_Cfg_ExtMuxConfigType_s .= "#define " . "$Adc_ExtMuxConfigType_s" . " \\\n\{ \\\n";

            # get the according MUX name
            my $Adc_MuxName_s = $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar}{'AdcMuxName'};

            # add multiplexer name
            $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "ADC_PRV_EMUX" . "$Adc_EMuxName_s" . ', /* Mux Controller */' . " \\\n";

            # add coding
            $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "ADC_PRV_EMUX_" . "$ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'AdcMuxCoding'}" . ', /* coding type */' . " \\\n";

            # add delay (currently not used)
            $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "0" . ', /* Delay of MUX signals */' . " \\\n";

            # add HW unit
            my $HwUnitName_s = $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar}{'AdcHwUnitShortName'};
            $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "$ecucConfig_ph->{'HwUnits'}{$HwUnitName_s}{$PbVar}{'AdcHwUnitLogicalNum'}" . ', /* unit which controls MUX */' . " \\\n";

            # /access index - add physical Hw ID
            my $Adc_HwNum_s = $ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'AdcHWUnit'};
            if ($MachineData_ph->{Machine_Name} eq 'ST')
            {
              $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "$MachineData_ph->{UnitNameTranslation}{$Adc_HwNum_s}" . ', /* physical HW ID of unit that uses MUX */' . " \\\n";
            }
            else
            {
              $Adc_Cfg_ExtMuxConfigType_s .= '    ' . 'ADC_RB_HW_UNIT' . "$MachineData_ph->{'UnitIndex'}{$Adc_HwNum_s}" . ', /* physical HW ID of unit that uses MUX */' . " \\\n";
            }

            # Bitfield for all channels connected to the external MUX.
            my $Adc_MuxChannels_hex = sprintf ("0x%x",$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar}{'Adc_Mux_Channels'});
            $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "$Adc_MuxChannels_hex" . ', /* Bitfield of channels connected to MUX */' . " \\\n";

            # Must create an ascending list of channels. Independend of MUX connections the order in rba_IoMcuAdc_rambuffer
            # is always following the channel order.
            $Adc_Cfg_ExtMuxConfigType_s .= '    {';
            for (my $cnt = 0; $cnt < 8; $cnt++)
            {
              if (@inputChannels_a <= $cnt)
              {
                $Adc_Cfg_ExtMuxConfigType_s .= '0xFF,';
              }
              else
              {
                $Adc_Cfg_ExtMuxConfigType_s .= $inputChannels_a[$cnt].',';
              }
            }
            $Adc_Cfg_ExtMuxConfigType_s .= '}, /* Ascending list of channels connected to MUX */' . " \\\n";

            # The number of unit channels which have external MUX.
            my $Adc_ExtMuxCnt_s = scalar(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar}{'AdcMuxNames'}}));
            $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "$Adc_ExtMuxCnt_s" . ', /* number of unit channels which have MUX */' . " \\\n";

            # The number of channels connected to the external MUX.
            $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "8" . ', /* number of channels connected to MUX */' . " \\\n";

            # add output lines of the external MUX.
            my $AdcMuxGrp_s = $ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'AdcMuxPortGroup'};
            if ($AdcMuxGrp_s =~ /^MUX/)
            {
                #no port group defined
                $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "ADC_PRV_EMUX_NO_PORT" . ', /* output lines for MUX */' . " \\\n";
            }
            else
            {
                # extract number
                $AdcMuxGrp_s =~s /PORT_GRP\_([0-9]+)/$1/;
                #get device specific port
                $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "@{$MachineData_ph->{'MuxControlPortGroups'}}[$AdcMuxGrp_s]" . ', /* output lines for MUX */' . " \\\n";
            }

            # add pointer to DMA configuration
            $Adc_Cfg_ExtMuxConfigType_s .= '    ' . "$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxName_s}{$PbVar}{'Adc_Cfg_ExtMuxDmaTypeName'}" . ', /* Pointer to DMA configuration */' . " \\\n";

            #add end line
            $Adc_Cfg_ExtMuxConfigType_s .= "\}\n\n";

            # add name to sum string
            $Adc_Cfg_ExtMuxConfigTypeSum_s .= "    $Adc_ExtMuxConfigType_s" . ",\n";
          }
      }

      #store name for future use
      $ecucConfig_ph->{'AMUX'}{'MuxDefTypeSumName'}{$PbVar} = $MuxDefTypeSumName_s;

      #add end line
      $Adc_Cfg_ExtMuxConfigTypeSum_s .= "\};\n";
      $Adc_Cfg_ExtMuxConfigTypeSum_s .= '#define RBA_ADC_STOP_SECTION_CONST_32' . "\n";
      $Adc_Cfg_ExtMuxConfigTypeSum_s .= '#include "Adc_MemMap.h"' . "\n";

      #add macro with number of EMUX entries
      my $Adc_Cfg_ExtMuxConfigNumName_s = "Adc_Cfg_ExtMuxConfigNum" . "$PbVarSuffix_s";
      $Adc_Cfg_ExtMuxConfigTypeSum_s .=  CreateDefine("$Adc_Cfg_ExtMuxConfigNumName_s", "$Adc_Emux_Cnt_s");
      $Adc_Cfg_ExtMuxConfigTypeSum_s .= "\n";
    }

    $Adc_Cfg_ExtMuxConfigType_s .= "$Adc_Cfg_ExtMuxConfigTypeSum_s";
    $Adc_MuxConfig_s .= $Adc_Cfg_ExtMuxConfigType_s;
  }
  else
  {
    foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
    {
        # extract suffix from post build version for name build in configuration
        my $PbVarSuffix_s = ExtractPostBuildName($PbVar);

        $Adc_MuxConfig_s .= CreateDefine("Adc_Cfg_ExtMuxConfigNum" . "$PbVarSuffix_s", "0");
    }
  }
  return ($Adc_MuxConfig_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateGroupList: Create defines for group names
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateGroupList
{
  my $ecucConfig_ph                   = $_[0];

#generate Id, using the already given once
  my $Adc_GrpCnt = 0;
  #loop over all groups
  foreach my $Adc_Group_s (sort(keys(%{$ecucConfig_ph->{'Groups'}})))
  {
    # does group have no Id yet?
    if($ecucConfig_ph->{'Groups'}{$Adc_Group_s}{'AdcGroupId'} eq "undef")
    {
      #find next unused Id
      while(defined $ecucConfig_ph->{'GroupIds'}{$Adc_GrpCnt})
      {
        $Adc_GrpCnt++;
      }

      # Add AdcGroup ShortNames and Id to result hash
      $ecucConfig_ph->{'GroupIds'}{$Adc_GrpCnt} = "$Adc_Group_s";
      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{'AdcGroupId'} = "$Adc_GrpCnt";

    }
  }

#generate defines
  my $Adc_GroupList_s                = '';

  # set start string
  $Adc_GroupList_s = join("\n",
              '/*!',
              ' ***************************************************************************************************',
              ' \brief Definitions for group identifiers.',
              ' ***************************************************************************************************',
              ' */',
              '' # to get the last line feed
             );

  #loop over all groupIds
  my $Adc_GroupIdLast_s = 0;
  foreach my$Adc_GroupId_s (sort({$a <=> $b} keys(%{$ecucConfig_ph->{'GroupIds'}})))
  {
    # Output list
    $Adc_GroupList_s .= CreateDefine( "Adc_$ecucConfig_ph->{'GroupIds'}{$Adc_GroupId_s}", "(uint16)".int($Adc_GroupId_s));

    #store last value
    $Adc_GroupIdLast_s = $Adc_GroupId_s;
  }
  $Adc_GroupList_s .= "\n";
  $Adc_GroupList_s .= CreateDefine( "ADC_MAX_GROUPS", "(uint16)".int($Adc_GroupIdLast_s));

  return ($Adc_GroupList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateChannelList: Create channels lists for given post build variant
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: requested post build variant
# $_[2]: Reference to the machine dependent hash [IN]
# $_[3]: the suffix belonging to post build variant
#----------------------------------------------------------------------------------------------------------------------
sub GenerateChannelList
{
  my $ecucConfig_ph                   = $_[0];
  my $PbVar                           = $_[1];
  my $MachineData_ph                  = $_[2];
  my $PbVarSuffix                     = $_[3];

  my $Adc_ChannelList_s = "";

  #loop over all groups
  foreach my $Adc_Group_s (sort(keys(%{$ecucConfig_ph->{'Groups'}})))
  {
    # DMA name for every group must be set to default value.
    my $AdcRbChannelResDmaName_s = "RBA_DMA_NUM_IDS_E";

    #group available in this post build variant
    if (exists ($ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}))
    {
      #create output name
      my $Adc_ChannelNumName_s = "Adc_Cfg_$Adc_Group_s" . "_ChnNum" . "$PbVarSuffix";
      #store number of channel name for future use
      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'ChannelNumName'} = "$Adc_ChannelNumName_s";

      # create define for number of channels in this group
      my $NumChannels_s=@{$ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcChannels'}};
      $Adc_ChannelList_s .= CreateDefine("$Adc_ChannelNumName_s","$NumChannels_s");

      my $Adc_ResultRegUse_s = '0';
      my $Adc_ResultDmaUse_s = '0';

      # init array with 0
      my @Adc_BitCodedChannel_a;
      for (my $cnt = 0; $cnt < $MachineData_ph->{'NumHwUnits'}; $cnt++)
      {
          $Adc_BitCodedChannel_a[$cnt] = '0';
      }
      my $UnitIdx_s = 0;

      #loop over all channels
      foreach my $Adc_ChannelName_s (sort(@{$ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcChannels'}}))
      {
        #get channel Id
        my $Adc_ChannelId_s = $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcChannelId'};

        #get result access mode
        my $Adc_ResultAccessMode_s = $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcRbChannelResAccess_s'};

        #check if background unit
        my $Adc_HwUnitName_s = $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcHwUnitShortName'};
        if (GetHwUnitId($ecucConfig_ph,$Adc_HwUnitName_s,$PbVar,$MachineData_ph) eq 'B')
        {
          ($UnitIdx_s, $Adc_ChannelId_s) = GetBackgroundChannelId($Adc_ChannelId_s);

          #check for background group
          if ( (exists $ecucConfig_ph->{'BackgroundGroup'}{$PbVar})
             &&($ecucConfig_ph->{'BackgroundGroup'}{$PbVar} ne $Adc_Group_s) )
          {
            conf_process::Exit
            (
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . ":\n" .
              "# Only one group allowed for background!\n" .
              "#    First use: $ecucConfig_ph->{'BackgroundGroup'}\n" .
              "#    Second use: $Adc_Group_s\n" .
              "#\n"
            );
          }

          #only normal result access allowed for background
          unless ($Adc_ResultAccessMode_s eq 'ADC_RB_ACCESS_MODE_NORMAL')
          {
            conf_process::Exit
            (
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . ":\n" .
              "# Wrong access mode specified!\n" .
              "# Only normal mode for background allowed.\n" .
              "#    Postbuild variant: $PbVar\n" .
              "#    HW-Unit: $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcHwUnitShortName'}\n" .
              "#    Channel: $Adc_ChannelName_s\n" .
              "#    Result mode: $Adc_ResultAccessMode_s\n" .
              "#\n"
            );
          }

          #store background group for further usage
          $ecucConfig_ph->{'BackgroundGroup'}{$PbVar} = $Adc_Group_s;
        }

        $Adc_BitCodedChannel_a[$UnitIdx_s] |= 2 ** $Adc_ChannelId_s;

        # set mask for direct register access
        if ($Adc_ResultAccessMode_s eq 'ADC_RB_ACCESS_MODE_REGISTER')
        {
          $Adc_ResultRegUse_s |= 2 ** $Adc_ChannelId_s;
        }

        # set mask for DMA usage
        if ($Adc_ResultAccessMode_s eq 'ADC_RB_ACCESS_MODE_DMA')
        {
          my $Adc_ResultDmaUse_FirstChn_s;
          if ($Adc_ResultDmaUse_s eq '0')
          {
            $Adc_ResultDmaUse_s |= 2 ** $Adc_ChannelId_s;

            #store name for failure message
            $Adc_ResultDmaUse_FirstChn_s = $Adc_ChannelName_s;

            #store DMA name to store in group context
            $AdcRbChannelResDmaName_s = $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcRbChannelResDmaName_s'};
          }
          else
          {
            conf_process::Exit
            (
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . ":\n" .
              "# DMA configuration invalid!\n" .
              "# Only one DMA per group allowed.\n" .
              "#    Postbuild variant: $PbVar\n" .
              "#    HW-Unit: $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcHwUnitShortName'}\n" .
              "#    1st use: $Adc_ResultDmaUse_FirstChn_s\n" .
              "#    2nd use: $Adc_ChannelName_s\n" .
              "#\n"
            );
          }
        }

      }

      #convert sum to hex
      my $Adc_BitCodedChannel_s;
      for ($UnitIdx_s = 0; $UnitIdx_s < $MachineData_ph->{'NumHwUnits'}; $UnitIdx_s++)
      {
        $Adc_BitCodedChannel_a[$UnitIdx_s] = sprintf ("0x%04x",$Adc_BitCodedChannel_a[$UnitIdx_s]);
        $Adc_BitCodedChannel_s .= $Adc_BitCodedChannel_a[$UnitIdx_s] . ',';
      }
      $Adc_ResultRegUse_s = sprintf ("0x%04x",$Adc_ResultRegUse_s);
      $Adc_ResultDmaUse_s = sprintf ("0x%04x",$Adc_ResultDmaUse_s);

      # store bit coded value for future use
      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'ChannelBitCodedList'} = $Adc_BitCodedChannel_s;
      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'DirectResAccessBitCoded'} = $Adc_ResultRegUse_s;
      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'DmaUsageBitCoded'} = $Adc_ResultDmaUse_s;

      # store DMA name for future use
      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcRbChannelResDmaName_s'} = $AdcRbChannelResDmaName_s;
    }
  }
  $Adc_ChannelList_s .= "\n";

  return ($Adc_ChannelList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateChannelList_ST: Create channels lists for given post build variant for ST devices
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: requested post build variant
# $_[2]: Reference to the machine dependent hash [IN]
# $_[3]: the suffix belonging to post build variant
#----------------------------------------------------------------------------------------------------------------------
sub GenerateChannelList_ST
{
  my $ecucConfig_ph                   = $_[0];
  my $PbVar                           = $_[1];
  my $MachineData_ph                  = $_[2];
  my $PbVarSuffix                     = $_[3];

  my $Adc_ChannelList_s = "";

  #loop over all groups
  foreach my $Adc_Group_s (sort(keys(%{$ecucConfig_ph->{'Groups'}})))
  {
    # DMA name for every group must be set to default value.
    my $AdcRbChannelResDmaName_s = "RBA_DMA_NUM_IDS_E";

    #group available in this post build variant
    if (exists ($ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}))
    {
      # write result to hash first to get sorted order in configuration
      my %ChannelHash;

      #create output name
      my $Adc_ChannelNumName_s = "Adc_Cfg_$Adc_Group_s" . "_ChnNum" . "$PbVarSuffix";
      #store number of channel name for future use
      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'ChannelNumName'} = "$Adc_ChannelNumName_s";

      # create define for number of channels in this group
      my $NumChannels_s=@{$ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcChannels'}};
      $Adc_ChannelList_s .= CreateDefine("$Adc_ChannelNumName_s","$NumChannels_s");

      # Check that only one DMA is used.
      my $Adc_ResultDmaUse_s = 0;

      # init arrays with 0
      my @Adc_Channel_a;
      my @Adc_ChannelInfo_a;
      my $indexCnt_s;

      for ($indexCnt_s = 0; $indexCnt_s < $MachineData_ph->{'NumChannels'}; $indexCnt_s++)
      {
          $Adc_Channel_a[$indexCnt_s] = 0;
          $Adc_ChannelInfo_a[$indexCnt_s] = 0;
      }
      $indexCnt_s = 0;

      #loop over all channels
      foreach my $Adc_ChannelName_s (sort(@{$ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcChannels'}}))
      {
        #get channel Id
        $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcChannelId'} =~ /^([\d]+)/;
        my $Adc_ChannelId_s = int($1);

        #get result access mode
        my $Adc_ResultAccessMode_s = $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcRbChannelResAccess_s'};

        #check if background unit
        my $Adc_HwUnitName_s = $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcHwUnitShortName'};
        if (GetHwUnitId($ecucConfig_ph,$Adc_HwUnitName_s,$PbVar,$MachineData_ph) eq 'B')
        {
          #check for background group
          if ( (exists $ecucConfig_ph->{'BackgroundGroup'}{$PbVar})
             &&($ecucConfig_ph->{'BackgroundGroup'}{$PbVar} ne $Adc_Group_s) )
          {
            conf_process::Exit
            (
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . ":\n" .
              "# Only one group allowed for background!\n" .
              "#    First use: $ecucConfig_ph->{'BackgroundGroup'}\n" .
              "#    Second use: $Adc_Group_s\n" .
              "#\n"
            );
          }

          #only normal result access allowed for background
          unless ($Adc_ResultAccessMode_s eq 'ADC_RB_ACCESS_MODE_NORMAL')
          {
            conf_process::Exit
            (
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . ":\n" .
              "# Wrong access mode specified (only normal mode for background allowed).\n" .
              "#    Postbuild variant: $PbVar\n" .
              "#    HW-Unit: $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcHwUnitShortName'}\n" .
              "#    Channel: $Adc_ChannelName_s\n" .
              "#    Result mode: $Adc_ResultAccessMode_s\n" .
              "#\n"
            );
          }

          #store background group for further usage
          $ecucConfig_ph->{'BackgroundGroup'}{$PbVar} = $Adc_Group_s;
        }

        # Fill channels from top
        $ChannelHash{$PbVar}{$Adc_Group_s}{$Adc_ChannelId_s} = 0;

        # set mask for direct register access
        if ($Adc_ResultAccessMode_s eq 'ADC_RB_ACCESS_MODE_REGISTER')
        {
          $ChannelHash{$PbVar}{$Adc_Group_s}{$Adc_ChannelId_s} = 4;
        }

        # set mask for DMA usage
        if ($Adc_ResultAccessMode_s eq 'ADC_RB_ACCESS_MODE_DMA')
        {
          my $Adc_ResultDmaUse_FirstChn_s;
          if ($Adc_ResultDmaUse_s eq 0)
          {
            $Adc_ResultDmaUse_s = 1;
            $ChannelHash{$PbVar}{$Adc_Group_s}{$Adc_ChannelId_s} = 2;

            #store name for failure message
            $Adc_ResultDmaUse_FirstChn_s = $Adc_ChannelName_s;

            #store DMA name to store in group context
            $AdcRbChannelResDmaName_s = $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcRbChannelResDmaName_s'};
          }
          else
          {
            conf_process::Exit
            (
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . ":\n" .
              "# DMA configuration invalid!\n" .
              "# Only one DMA per group allowed.\n" .
              "#    Postbuild variant: $PbVar\n" .
              "#    HW-Unit: $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcHwUnitShortName'}\n" .
              "#    1st use: $Adc_ResultDmaUse_FirstChn_s\n" .
              "#    2nd use: $Adc_ChannelName_s\n" .
              "#\n"
            );
          }
        }

        # mark channel for MUX use
        if (defined $ecucConfig_ph->{'Channels'}{$Adc_ChannelName_s}{$PbVar}{'AdcMuxName'})
        {
          $ChannelHash{$PbVar}{$Adc_Group_s}{$Adc_ChannelId_s} = 1;
        }

      }

      # put all channels in ascending order to prefilled arrays
      $indexCnt_s = 0;
      foreach my $channel_s (sort({$a <=> $b} keys(%{$ChannelHash{$PbVar}{$Adc_Group_s}})))
      {
        $Adc_Channel_a[$indexCnt_s] = $channel_s;
        $Adc_ChannelInfo_a[$channel_s] = $ChannelHash{$PbVar}{$Adc_Group_s}{$channel_s};
        $indexCnt_s++;
      }
      # ST device does not support complete channel set of AN, therefore there is an remainder of
      # channel buffer in all cases which is filled with terminator:
      $Adc_Channel_a[$indexCnt_s] = "0xFF";

      # build channel list from channel arrays
      my $Adc_Channel_s = '';
      my $Adc_ChannelInfo_s = '';
      for (my $cnt = 0; $cnt < $MachineData_ph->{'NumChannels'}; $cnt++)
      {
        $Adc_Channel_s .= $Adc_Channel_a[$cnt] . ',';
        $Adc_ChannelInfo_s .= $Adc_ChannelInfo_a[$cnt] . ',';
      }

      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'ChannelList'} = $Adc_Channel_s;
      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'ChannelInfoList'} = $Adc_ChannelInfo_s;

      # store DMA name for future use
      $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcRbChannelResDmaName_s'} = $AdcRbChannelResDmaName_s;
    }
  }
  $Adc_ChannelList_s .= "\n";

  return ($Adc_ChannelList_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateHwUnitList: Create hash with HwUnit number and HwUnit name
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHwUnitList
{
  my $ecucConfig_ph                   = $_[0];
  my $MachineData_ph                  = $_[1];

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
    my $Adc_HwUnitLogicalNum_s = 0;

    #loop over all HwUnits
    foreach my $Adc_HwUnit_s (sort(keys(%{$ecucConfig_ph->{'HwUnits'}})))
    {
      #check if this HwUnit is available in this PbVar
      if (exists $ecucConfig_ph->{'HwUnits'}{$Adc_HwUnit_s}{$PbVar})
      {
        # get HwUnit Id
        my $Adc_HwUnitNum_s = GetHwUnitId($ecucConfig_ph, $Adc_HwUnit_s, $PbVar, $MachineData_ph);

        # Add AdcGroup ShortNames and Id to result hash
        $ecucConfig_ph->{'HwUnitIds'}{$PbVar}{$Adc_HwUnitNum_s} = "$Adc_HwUnit_s";

        #store logical number
        $ecucConfig_ph->{'HwUnits'}{$Adc_HwUnit_s}{$PbVar}{'AdcHwUnitLogicalNum'} = $Adc_HwUnitLogicalNum_s;

        #increment counter for logical unit
        $Adc_HwUnitLogicalNum_s++;
      }
    }
  }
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
  my $dirSource_s                      = $_[0];
  my $dirCFiles_s                      = $_[1];
  my $Adc_ConfigTypeDefinition_s       = $_[2];
  my $Adc_GlobalConfig_s               = $_[3];
  my $Adc_MuxConfig_s                  = $_[4];
  my $Adc_SignalRefTable_s             = $_[5];
  my $Adc_NotificationList_s           = $_[6];
  my $Adc_PostBuildCfg_ph              = $_[7];
  my $nameTemplateFile_s               = 'Adc_PBCfg.ct';
  my $nameGenFile_s                    = 'Adc_PBCfg.c';
  my $contentsGenFile_s                = '';
  my $nameAction_s                     = (caller(1))[3] . "->" . (caller(0))[3];

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  #create single string out of different post build variants
  my $Adc_PostBuildCfg_s = "";

  if (defined $Adc_PostBuildCfg_ph)
  {
    foreach my $Adc_PostBuildVar_s (sort(keys(%{$Adc_PostBuildCfg_ph})))
    {
      $Adc_PostBuildCfg_s .= $Adc_PostBuildCfg_ph->{$Adc_PostBuildVar_s};
    }
  }

  open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
    # Read entire file at once
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);
  # Insert the constants into template
  $contentsGenFile_s =~ s/<\/ADC_NOTIFICATION\/>/$Adc_NotificationList_s/;

  # Insert the global configuration into template
  $contentsGenFile_s =~ s/<\/ADC_GLOBALS\/>/$Adc_GlobalConfig_s/;

  # Insert the signal reference table into template
  $contentsGenFile_s =~ s/<\/ADC_SIGNAL_REF\/>/$Adc_SignalRefTable_s/;

  # Insert the multiplexer configuration into template
  $contentsGenFile_s =~ s/<\/ADC_AMUX_CONF\/>/$Adc_MuxConfig_s/;

  # Insert the generated configuration into template
  $contentsGenFile_s =~ s/<\/ADC_POSTBUILD_ARRAYS\/>/$Adc_PostBuildCfg_s/;
  $contentsGenFile_s =~ s/<\/ADC_PBCONFIG_CONTAINER\/>/$Adc_ConfigTypeDefinition_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirCFiles_s . $nameGenFile_s, $contentsGenFile_s);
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
# ExtractPostBuildName: Extracts the individual name from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: post build dataset name [IN]
#
# Example:
# Input:   "AdcConfigSet_4cyl" or "AdcConfigSet"
# Returns: The name suffix or "" if name is correct, otherwise conf process exits.
#----------------------------------------------------------------------------------------------------------------------
sub ExtractPostBuildName
{
  my $DataSetName_s  = $_[0];
  my $PBName;

  if ($DataSetName_s =~ /^AdcConfigSet$/)
  {
      $PBName = "";
  }
  elsif ($DataSetName_s =~ /^AdcConfigSet(_.+)$/)
  {
      $PBName = $1;
  }
  else
  {
      conf_process::Exit( "ERROR: Config set name \"$DataSetName_s\" is not a valid PostBuild configuration name!\n".
                          "Valid names are: AdcConfigSet or AdcConfigSet_<PostbuildName>");
  }

  return $PBName;
}

#----------------------------------------------------------------------------------------------------------------------
# GetBackgroundChannelId: Returns the HwUnit and Channel Id of a given Background-Id
#
# Parameters:
# $_[0]: Mux channel Id
#----------------------------------------------------------------------------------------------------------------------
sub GetBackgroundChannelId
{
  my $Adc_MuxChannelId_s    = $_[0];
  my $Adc_MuxHwUnit_s;
  my $Adc_MuxHwChannel_s;

  $Adc_MuxHwChannel_s = $Adc_MuxChannelId_s % 16;
  $Adc_MuxHwUnit_s = ($Adc_MuxChannelId_s - $Adc_MuxHwChannel_s) / 16;

  return ($Adc_MuxHwUnit_s,$Adc_MuxHwChannel_s);
}
#----------------------------------------------------------------------------------------------------------------------
# GetHwUnitId: Returns the Id of a given HwUnit (B will be returned for ADC_B)
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
# $_[1]: HwUnit name
# $_[2]: active post build variant
# $_[3]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetHwUnitId
{
  my $ecucConfig_ph         = $_[0];
  my $Adc_HwUnitName_s      = $_[1];
  my $ecucPbCfg_ShortName_s = $_[2];
  my $MachineData_ph        = $_[3];

  # get HwUnit Id
  my $Adc_HwUnitNum_s = $ecucConfig_ph->{'HwUnits'}{$Adc_HwUnitName_s}{$ecucPbCfg_ShortName_s}{'AdcHwUnitId'};

  if ($MachineData_ph->{'Machine_Name'} eq 'ST')
  {
    if ($Adc_HwUnitNum_s =~ /^ADC_B$/)
    {
      # Special background unit ID for internal handling.
      $Adc_HwUnitNum_s = 'B';
    }
    elsif ($Adc_HwUnitNum_s !~ /^MUX_.*/)
    {
      $Adc_HwUnitNum_s = $MachineData_ph->{'UnitIndex'}{$Adc_HwUnitNum_s};
    }
    else
    {
      $Adc_HwUnitNum_s =~ s/^MUX_([\d]+).*$/$1/;              # extract MUX number
    }
  }
  else
  {
    $Adc_HwUnitNum_s =~ s/^(ADC|MUX|ADC10)_([\d]+|B).*$/$2/;  # extract number
  }

  return $Adc_HwUnitNum_s;
}

#----------------------------------------------------------------------------------------------------------------------
# EvalEMuxUnit: Detects depending on the pssed port group number the EMUX HW unit to be used.
#
# Parameters:
# $_[0]: port group number [IN]
# $_[1]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub EvalEMuxUnit
{
  my $AdcMuxPortGroup_s  = $_[0];
  my $MachineData_ph     = $_[1];

  if(!exists $MachineData_ph->{'PortGrp2MuxController'}{$AdcMuxPortGroup_s})
  {
    conf_process::Exit("ERROR: The port group \"$AdcMuxPortGroup_s\" is not a valid Multiplexer port control selection!");
  }

  #get machine depended value
  my $Adc_EMuxUnit_s = $MachineData_ph->{'PortGrp2MuxController'}{$AdcMuxPortGroup_s};

  return $Adc_EMuxUnit_s;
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
  my $dirSource_s                    = $_[0];
  my $dirDestination_s               = $_[1];
  my $ecucGeneral_ph                 = $_[2];
  my $ecucConfig_ph                  = $_[3];
  my $ecucPublished_ph               = $_[4];
  my $MachineData_ph                 = $_[5];
  my $Adc_GroupList_s                = $_[6];
  my $Adc_SignalList_s               = $_[7];
  my $Adc_ConfigList_s               = $_[8];
  my $Adc_ConfigTypeDeclaration_s    = $_[9];
  my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];
  my $nameTemplateFile_s             = 'Adc_Cfg.ht';
  my $nameGenFile_s                  = 'Adc_Cfg.h';
  my $contentsGenFile_s              = '';
  my $Adc_GeneralDefines_s           = '';
  my $Adc_RegisterValues_s           = '';
  my $Adc_FunctionList_s             = '';
  my $Adc_ConfigLegacy_s             = '';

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
  if(defined $ecucPublished_ph)
  {
    # add Header
    $Adc_GeneralDefines_s .= "/*-------------------------\nAdcPublishedInformation\n-------------------------*/\n";

    # Fill out the Adc_General setting
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_CHANNEL_VALUESIGNED", (($ecucPublished_ph->{'AdcChannelValueSigned'}{'content'} eq 'true') ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_GROUP_FIRST_CHANNEL_FIXED", (($ecucPublished_ph->{'AdcGroupFirstChannelFixed'}{'content'} eq 'true') ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_MAX_CHANNEL_RESOLUTION", 'ADC_PRV_RESOLUTION_'.($ecucPublished_ph->{'AdcMaxChannelResolution'}{'content'}).'BIT');
    $Adc_GeneralDefines_s .= "\n";
  }

  # create file content if a configuration is present
  if(defined $ecucGeneral_ph)
  {
    #--- prepare values ---
    my $Adc_Priority_mode_s = $ecucGeneral_ph->{'AdcPriorityImplementation'};
    # change to local macro to allow preprocessor usage
    $Adc_Priority_mode_s =~s /(ADC\_)(PRIORITY)/$1PRV_$2/;
    # get version check because used for several defines
    my $Adc_VersionCheck_s = (($ecucGeneral_ph->{'AdcEnableVersionCheck'} != 0) ? 'STD_ON' : 'STD_OFF');

    # add Header
    $Adc_GeneralDefines_s .= "/*-------------------------\nAdcGeneral\n-------------------------*/\n";

    # Fill out the Adc_General setting
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_DEINIT_API", (($ecucGeneral_ph->{'AdcDeInitApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_DEV_ERROR_DETECT", (($ecucGeneral_ph->{'AdcDevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_ENABLE_LIMIT_CHECK", (($ecucGeneral_ph->{'AdcEnableLimitCheck'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_ENABLE_QUEUING", (($ecucGeneral_ph->{'AdcEnableQueuing'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_ENABLE_START_STOP_GROUP_API", (($ecucGeneral_ph->{'AdcEnableStartStopGroupApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_GRP_NOTIF_CAPABILITY", (($ecucGeneral_ph->{'AdcGrpNotifCapability'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_HW_TRIGGER_API", (($ecucGeneral_ph->{'AdcHwTriggerApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_PRIORITY_IMPLEMENTATION", $Adc_Priority_mode_s);
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_READ_GROUP_API", (($ecucGeneral_ph->{'AdcReadGroupApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_RESULT_ALIGNMENT", ($ecucGeneral_ph->{'AdcResultAlignment'}));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_VERSION_INFO_API", (($ecucGeneral_ph->{'AdcVersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= "\n";
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_ENABLE_MEDC17_LEGACY", (($ecucGeneral_ph->{'AdcEnableMedc17Legacy'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_ENABLE_MUX_USE", (($ecucGeneral_ph->{'AdcEnableMuxUse'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_GETSTREAM_LASTPOINTER_API", (($ecucGeneral_ph->{'AdcGetStreamLastPointerApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_ENABLE_SAFETY_CHECK", (($ecucGeneral_ph->{'AdcEnableSafetyCheck'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_POSTBUILD_SUPPORT", 'STD_ON');
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_CHECK_SW_VERSION", $Adc_VersionCheck_s);
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_CHECK_AUTOSAR_VERSION", $Adc_VersionCheck_s);
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_CHECK_VENDOR_ID", $Adc_VersionCheck_s);
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_PRESCALER", $ecucConfig_ph->{'Prescaler'}."u");
    $Adc_GeneralDefines_s .= "\n";
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX_CONTROL_UNITS", scalar(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}}))."u");
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX0_CONTROL", (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'0'}) ? 'STD_ON' : 'STD_OFF');
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX1_CONTROL", (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'1'}) ? 'STD_ON' : 'STD_OFF');

    # write max number of mux lines connected to ADC in all PbVar
    my $AdcMaxMux0_s = 0;
    my $AdcMaxMux1_s = 0;
    if (    (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'0'})
         && (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'0'}{'AdcMaxMuxInputLines'}))
    {
        $AdcMaxMux0_s = $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'0'}{'AdcMaxMuxInputLines'};
    }
    if (    (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'1'})
         && (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'1'}{'AdcMaxMuxInputLines'}))
    {
        $AdcMaxMux1_s = $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'1'}{'AdcMaxMuxInputLines'};
    }
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX0_UNIT_CHANNELS", $AdcMaxMux0_s."u");
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX1_UNIT_CHANNELS", $AdcMaxMux1_s."u");

    # needs to be adapted in the future - currently always 8
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX0_EXT_CHANNELS", (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'0'}) ? '8u' : '0u');
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX1_EXT_CHANNELS", (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{'1'}) ? '8u' : '0u');
    $Adc_GeneralDefines_s .= "// The maximum number of channels per MUX unit.\n";
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX_MAX_CHANNELS", '8u');
    $Adc_GeneralDefines_s .= "// The maximum number of MUX units available in configuration.\n";
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX_MAX_UNITS", '8u');

    # Number of dma channels (relevant only for IFX)
    if (exists $MachineData_ph->{MuxChannels2DmaChannels})
    {
        $Adc_GeneralDefines_s .= "\n// The next 2expN size of the used DMA channel block.\n";
        $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX0_DMA_CHANNELS", $MachineData_ph->{MuxChannels2DmaChannels}{$AdcMaxMux0_s}."u");
        $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX1_DMA_CHANNELS", $MachineData_ph->{MuxChannels2DmaChannels}{$AdcMaxMux1_s}."u");
    }
    $Adc_GeneralDefines_s .= "\n";

    # General setting for external MUX control
    if (     ($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} != 0)
          && (($AdcMaxMux0_s > 1) || ($AdcMaxMux1_s > 1)))
    {
      $Adc_GeneralDefines_s .= "// Workaround for external MUX is active. DMA controlled selection lines are used for precise measurements.\n";
      $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX_WA_ACTIVE", 'STD_ON');
    }
    else
    {
      $Adc_GeneralDefines_s .= "// MUX selection is controlled from internal hardware.\n";
      $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_EMUX_WA_ACTIVE", 'STD_OFF');
    }
    $Adc_GeneralDefines_s .= "\n";

    # create macros for special result register access
    $Adc_GeneralDefines_s .= "// Special result access.\n";
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_RESULT_REGISTER_ACCESS", $ecucConfig_ph->{'Features'}{'DirectResultRegisterAccess'});
    $Adc_GeneralDefines_s .= CreateDefine( "ADC_CFG_RESULT_DMA_TRANSFER", $ecucConfig_ph->{'Features'}{'DMAResultTransfer'});
    $Adc_GeneralDefines_s .= "\n";

    $Adc_GeneralDefines_s .= join("\n",
                '/*!',
                ' ***************************************************************************************************',
                ' \brief Numeric IDs of ADC channels.',
                ' ***************************************************************************************************',
                ' */',
                '' # to get the last line feed
                );
    if ($MachineData_ph->{'Machine_Name'} ne 'ST')
    {
      my $Adc_ChannelNum = $MachineData_ph->{'NumChannelsPerUnit'};
      for (my$i = 0; $i < $Adc_ChannelNum; $i++)
      {
        $Adc_GeneralDefines_s .= CreateDefine( "ADC_CH$i","$i"."u");
      }
      $Adc_GeneralDefines_s .= CreateDefine( "ADC_CH_MAX", "$Adc_ChannelNum"."u");
    }
    else
    {
      $Adc_GeneralDefines_s .= CreateDefine( "ADC_CH_MAX", "$MachineData_ph->{'NumChannels'}"."u");
    }

    $Adc_GeneralDefines_s .= "\n";

    # list of functions
    #####???? to be done dependent on used controller later
    $Adc_FunctionList_s = join("\n",
                '/*!',
                ' ***************************************************************************************************',
                ' \brief Controller specific function mapping.',
                ' ***************************************************************************************************',
                ' */',
                '' # to get the last line feed
                );
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_InitImpl(ConfigPtr)', ($MachineData_ph->{Init}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_SetupResultBufferImpl(Group,DataBufferPtr)', ($MachineData_ph->{SetupResultBuffer}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_DeInitImpl()', ($MachineData_ph->{DeInit}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_StartGroupConversionImpl(Group)', ($MachineData_ph->{StartGroupConversion}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_StopGroupConversionImpl(Group)', ($MachineData_ph->{StopGroupConversion}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_ReadGroupImpl(Group,DataBufferPtr)', ($MachineData_ph->{ReadGroup}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_EnableHardwareTriggerImpl(Group)', ($MachineData_ph->{EnableHardwareTrigger}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_DisableHardwareTriggerImpl(Group)', ($MachineData_ph->{DisableHardwareTrigger}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_EnableGroupNotificationImpl(Group)', ($MachineData_ph->{EnableGroupNotification}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_DisableGroupNotificationImpl(Group)', ($MachineData_ph->{DisableGroupNotification}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_GetGroupStatusImpl(Group)', ($MachineData_ph->{GetGroupStatus}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_GetStreamLastPointerImpl(Group,PtrToSamplePtr)', ($MachineData_ph->{GetStreamLastPointer}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_SetChannelConversionImpl(SigRefPtr,Val)', ($MachineData_ph->{SetChannelConversion}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_SetupDmaChannelImpl(SigNum,Val)', ($MachineData_ph->{SetupDmaChannel}));
    $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_SetMuxBufferAddressesImpl(Group)', ($MachineData_ph->{SetMuxBufferAddresses}));

    #check if adpater is required
    if ($ecucGeneral_ph->{'AdcEnableSafetyCheck'} != 0)
    {
      $Adc_FunctionList_s .= "\n// Safety check interface\n";
      $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_GetSafetyCheckResultImpl()', ($MachineData_ph->{GetSafetyCheckResult}));
    }

    #check if adpater is required
    if ($ecucGeneral_ph->{'AdcEnableMedc17Legacy'} != 0)
    {
      $Adc_FunctionList_s .= "\n// Medc17 kegacy interface\n";
      $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_StartForceLowImpl(Signal)', ($MachineData_ph->{StartForceLow}));
      $Adc_FunctionList_s .= CreateDefine( 'Adc_Cfg_StopForceLowImpl()', ($MachineData_ph->{StopForceLow}));

      $Adc_ConfigLegacy_s = "\n// Include for Medc17 legacy interface\n";
      $Adc_ConfigLegacy_s .= '#include "rba_IoSigIfAdapt_Adc.h"';
      $Adc_ConfigLegacy_s .= "\n";
    }
  }

  # Insert the generated configuration into template
  $contentsGenFile_s =~ s/<\/ADC_GENERAL_CONFIG\/>/$Adc_GeneralDefines_s/;
  $contentsGenFile_s =~ s/<\/ADC_SIGNAL_DEFINES\/>/$Adc_SignalList_s/;
  $contentsGenFile_s =~ s/<\/ADC_CONFIG_DEFINES\/>/$Adc_ConfigList_s/;
  $contentsGenFile_s =~ s/<\/ADC_GROUP_DEFINES\/>/$Adc_GroupList_s/;
  $contentsGenFile_s =~ s/<\/ADC_FUNCTION_DEFINES\/>/$Adc_FunctionList_s/;
  $contentsGenFile_s =~ s/<\/ADC_PBCONFIG_CONTAINER\/>/$Adc_ConfigTypeDeclaration_s/;
  $contentsGenFile_s =~ s/<\/ADC_LEGACY_ADAPTER\/>/$Adc_ConfigLegacy_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#######################################################################################################################
##################################################  Validate methods ##################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the AdcConfigSet configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
# $_[1]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
  # Store supplied information and declare result hash
  my $ecuc_ph               = $_[0];
  my $MachineData_ph        = $_[1];
  my $ClockSetting_ph       = $_[2];
  my %result_h;
  my $ecucPbCfg_Num_s       = 0;
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];
  my $AdcPrescalerValue;

  # Set default for direct Register access to not used
  my $AdcResultAccess_UseRegisterAccess = 'STD_OFF';

  # Set default for DMA Result access to not used
  my $AdcResultAccess_UseDMAAccess = 'STD_OFF';

  # Get config set information from ECUC values
  my $ecucConfigSet_ph = $ecuc_ph->{'AdcConfigSet'};

  my %InputSortPb_h;
  # Loop over all available PostBuild configurations
  foreach my $ecucPostBuildConfig_ph (sort(@{$ecucConfigSet_ph}))
  {
    my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'AdcConfigSet__KEY'}{'content'};

    #create hash with name and hash reference to allow useful sort later
    $InputSortPb_h{$ecucPbCfg_ShortName_s} = $ecucPostBuildConfig_ph;
  }

  # Loop over all available PostBuild configurations
  foreach my $ecucPbCfg_ShortName_s (sort(keys(%InputSortPb_h)))
  {
    # get according hash reference
    my $ecucPostBuildConfig_ph = $InputSortPb_h{$ecucPbCfg_ShortName_s};

    # extract post build name
    my $ecucPbCfg_Suffix_s = ExtractPostBuildName($ecucPbCfg_ShortName_s);

    my $ecucPbCfg_Module_s    = $ecucPostBuildConfig_ph->{'Module'};
    my $ecucPbCfg_FileRef_s   = $ecucPostBuildConfig_ph->{'FileRef'};

    my %InputSortHwUnit_h;
    # Loop over all available AdcHwUnit configurations
    if (exists $ecucPostBuildConfig_ph->{'AdcHwUnit'})
    {
      foreach my $ecucAdcHwUnit_ph (sort(@{$ecucPostBuildConfig_ph->{'AdcHwUnit'}}))
      {
        my $ecucAdcHwUnit_ShortName_s   = $ecucAdcHwUnit_ph->{'AdcHwUnit__KEY'}{'content'};

        #create hash with name and hash reference to allow useful sort later
        $InputSortHwUnit_h{$ecucAdcHwUnit_ShortName_s} = $ecucAdcHwUnit_ph;
      }

      # Loop over all available AdcHwUnit configurations
      foreach my $ecucAdcHwUnit_ShortName_s (sort(keys(%InputSortHwUnit_h)))
      {
        # get according hash reference
        my $ecucAdcHwUnit_ph = $InputSortHwUnit_h{$ecucAdcHwUnit_ShortName_s};

        my $ecucAdcHwUnit_Module_s      = $ecucAdcHwUnit_ph->{'Module'};
        my $ecucAdcHwUnit_FileRef_s     = $ecucAdcHwUnit_ph->{'FileRef'};
        my $ecucAdcHwUnit_AdcHwUnitId_s = $ecucAdcHwUnit_ph->{'AdcHwUnitId'}{'content'};

        #optional values
        my $ecucAdcHwUnit_AdcClockSource_s = $ecucAdcHwUnit_ph->{'AdcClockSource'}{'content'};
        my $ecucAdcHwUnit_AdcPrescale_s = $ecucAdcHwUnit_ph->{'AdcPrescale'}{'content'};

        # check if physical units HW Id is correct
        if (exists $MachineData_ph->{'UnitIndex'})
        {
          my $HwNumPhys_s = $ecucAdcHwUnit_AdcHwUnitId_s;
          if ($MachineData_ph->{'Machine_Name'} ne 'ST')
          {
            $HwNumPhys_s =~ s/^(ADC|ADC10|MUX)_([0-9]+|B).*$/$2/;       # extract number
          }

          if (!defined $MachineData_ph->{'UnitIndex'}{$HwNumPhys_s})
          {
            conf_process::Exit
            (
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   Configured HW unit $HwNumPhys_s is not available for this device!\n" .
              "#\n" .
              "#   Pb-Var: $ecucPbCfg_ShortName_s\n" .
              "#   Hw-Unit: $ecucAdcHwUnit_AdcHwUnitId_s\n" .
              "#\n"
            );
          }
        }

        # Add AdcHwUnit ShortNames to result hash
        %{$result_h{'HwUnits'}{$ecucAdcHwUnit_ShortName_s}{$ecucPbCfg_ShortName_s}}=
        (
          'AdcClockSource'            => $ecucAdcHwUnit_AdcClockSource_s,
          'AdcHwUnitId'               => $ecucAdcHwUnit_AdcHwUnitId_s,
          'AdcPrescale'               => $ecucAdcHwUnit_AdcPrescale_s,
          'PostBuildCfg'              => $ecucPbCfg_ShortName_s,
          'PostBuildSuffix'           => $ecucPbCfg_Suffix_s,
          'PbCfg_Module'              => $ecucPbCfg_Module_s,
          'PbCfg_FileRef'             => $ecucPbCfg_FileRef_s,
          'AdcHwUnit_FileRef'         => $ecucAdcHwUnit_FileRef_s,
          'AdcHwUnit_Module'          => $ecucAdcHwUnit_Module_s
        );

        #check if prescaler value is given
        if (defined $ecucAdcHwUnit_AdcPrescale_s)
        {
          if (defined $AdcPrescalerValue)
          {
            unless ($AdcPrescalerValue eq $ecucAdcHwUnit_AdcPrescale_s)
            {
              conf_process::Exit
              (
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Differnet Prescaler values found!\n" .
                "#   In $ecucAdcHwUnit_ShortName_s value $ecucAdcHwUnit_AdcPrescale_s\n" .
                "#   Previous found value: $AdcPrescalerValue\n" .
                "#\n"
              );
            }
          }
          else
          {
            #check prescaler value
            if ( ($ClockSetting_ph->{Max} < $ecucAdcHwUnit_AdcPrescale_s) ||
                 ($ClockSetting_ph->{Min} > $ecucAdcHwUnit_AdcPrescale_s) )
            {
              conf_process::Exit
              (
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Given Prescaler values $ecucAdcHwUnit_AdcPrescale_s not valid!\n" .
                "#\n"
              );
            }

            #save prescaler value
            $AdcPrescalerValue = $ecucAdcHwUnit_AdcPrescale_s;
          }
        }

        my %InputSortChannel_h;
        # Loop over all available AdcChannel configurations
        foreach my $ecucAdcChannel_ph (sort(@{$ecucAdcHwUnit_ph->{'AdcChannel'}}))
        {
          my $ecucAdcChannel_ShortName_s = $ecucAdcChannel_ph->{'AdcChannel__KEY'}{'content'};

          #create hash with name and hash reference to allow useful sort later
          $InputSortChannel_h{$ecucAdcChannel_ShortName_s} = $ecucAdcChannel_ph;
        }
        # Loop over all available AdcChannel configurations
        foreach my $ecucAdcChannel_ShortName_s (sort(keys(%InputSortChannel_h)))
        {
          # get according hash reference
          my $ecucAdcChannel_ph = $InputSortChannel_h{$ecucAdcChannel_ShortName_s};

          my $ecucAdcChannel_Module_s                = $ecucAdcChannel_ph->{'Module'};
          my $ecucAdcChannel_FileRef_s               = $ecucAdcChannel_ph->{'FileRef'};
          my $ecucAdcChannel_AdcChannelId_s          = $ecucAdcChannel_ph->{'AdcChannelId'}{'content'};


        #optional values
          my $ecucAdcChannel_AdcChannelConvTime_s         = $ecucAdcChannel_ph->{'AdcChannelConvTime'}{'content'};
          my $ecucAdcChannel_AdcChannelHighLimit_s        = $ecucAdcChannel_ph->{'AdcChannelHighLimit'}{'content'};
          my $ecucAdcChannel_AdcChannelLimitCheck_s       = $ecucAdcChannel_ph->{'AdcChannelLimitCheck'}{'content'};
          my $ecucAdcChannel_AdcChannelLowLimit_s         = $ecucAdcChannel_ph->{'AdcChannelLowLimit'}{'content'};
          my $ecucAdcChannel_AdcChannelRangeSelect_s      = $ecucAdcChannel_ph->{'AdcChannelRangeSelect'}{'content'};
          my $ecucAdcChannel_AdcChannelRefVoltsrcHigh_s   = $ecucAdcChannel_ph->{'AdcChannelRefVoltsrcHigh'}{'content'};
          my $ecucAdcChannel_AdcChannelRefVoltsrcLow_s    = $ecucAdcChannel_ph->{'AdcChannelRefVoltsrcLow'}{'content'};
          my $ecucAdcChannel_AdcChannelResolution_s       = $ecucAdcChannel_ph->{'AdcChannelResolution'}{'content'};
          my $ecucAdcChannel_AdcChannelSampTime_s         = $ecucAdcChannel_ph->{'AdcChannelSampTime'}{'content'};
          my $ecucAdcChannel_AdcMuxChannel_s              = $ecucAdcChannel_ph->{'AdcMuxChannel'}{'content'};
          my $ecucAdcChannel_AdcRbChannelResAccess_s      = $ecucAdcChannel_ph->{'AdcRbChannelResAccess'}{'content'};
          my $ecucAdcChannel_AdcRbChannelResDmaName_s     = $ecucAdcChannel_ph->{'AdcRbChannelResDmaName'}{'content'};
          my $ecucAdcChannel_AdcRbCustSpecName_s          = $ecucAdcChannel_ph->{'AdcRbCustSpecName'}{'content'};

          # result mode  is optional to be backward compatibel
          unless (defined $ecucAdcChannel_AdcRbChannelResAccess_s)
          {
              $ecucAdcChannel_AdcRbChannelResAccess_s = "ADC_RB_ACCESS_MODE_NORMAL";
          }

          # customer specific name is optional
          unless (defined $ecucAdcChannel_AdcRbCustSpecName_s)
          {
              $ecucAdcChannel_AdcRbCustSpecName_s = "";
          }

          # check if DMA name is given if DMA mode is selected
          if ($ecucAdcChannel_AdcRbChannelResAccess_s eq "ADC_RB_ACCESS_MODE_DMA")
          {
              # mark DMA access to be used
              $AdcResultAccess_UseDMAAccess = 'STD_ON';

              unless (defined $ecucAdcChannel_AdcRbChannelResDmaName_s)
              {
                  conf_process::Exit
                  (
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   Result mode is DMA, but no DMA name given!\n" .
                    "#\n" .
                    "#   PbVar:\t\t$ecucPbCfg_ShortName_s\n" .
                    "#   HwUnit:\t\t$ecucAdcHwUnit_ShortName_s\n" .
                    "#   ChnId:\t\t$ecucAdcChannel_AdcChannelId_s\n" .
                    "#\n"
                  );
              }
          }

          # DMA name is optional
          unless (defined $ecucAdcChannel_AdcRbChannelResDmaName_s)
          {
              $ecucAdcChannel_AdcRbChannelResDmaName_s = "RBA_DMA_NUM_IDS_E";
          }

          if ($ecucAdcChannel_AdcRbChannelResAccess_s eq "ADC_RB_ACCESS_MODE_REGISTER")
          {
              # mark direct register access to be used
              $AdcResultAccess_UseRegisterAccess = 'STD_ON';
          }

          # Add AdcChannel ShortNames to result hash
          %{$result_h{'Channels'}{$ecucAdcChannel_ShortName_s}{$ecucPbCfg_ShortName_s}}=
          (
            'AdcHwUnitId'               => $ecucAdcHwUnit_AdcHwUnitId_s,
            'AdcHwUnitShortName'        => $ecucAdcHwUnit_ShortName_s,
            'PostBuildCfg'              => $ecucPbCfg_ShortName_s,
            'PostBuildSuffix'           => $ecucPbCfg_Suffix_s,
            'AdcChannelConvTime_s'      => $ecucAdcChannel_AdcChannelConvTime_s,
            'AdcChannelHighLimit_s'     => $ecucAdcChannel_AdcChannelHighLimit_s,
            'AdcChannelId'              => $ecucAdcChannel_AdcChannelId_s,
            'AdcChannelLimitCheck_s'    => $ecucAdcChannel_AdcChannelLimitCheck_s,
            'AdcChannelLowLimit_s'      => $ecucAdcChannel_AdcChannelLowLimit_s,
            'AdcChannelRangeSelect_s'   => $ecucAdcChannel_AdcChannelRangeSelect_s,
            'AdcChannelRefVoltsrcHigh_s'=> $ecucAdcChannel_AdcChannelRefVoltsrcHigh_s,
            'AdcChannelRefVoltsrcLow_s' => $ecucAdcChannel_AdcChannelRefVoltsrcLow_s,
            'AdcChannelResolution_s'    => $ecucAdcChannel_AdcChannelResolution_s,
            'AdcChannelSampTime_s'      => $ecucAdcChannel_AdcChannelSampTime_s,
            'AdcMuxChannel_s'           => $ecucAdcChannel_AdcMuxChannel_s,
            'AdcRbChannelResAccess_s'   => $ecucAdcChannel_AdcRbChannelResAccess_s,
            'AdcRbChannelResDmaName_s'  => $ecucAdcChannel_AdcRbChannelResDmaName_s,
            'AdcRbCustSpecName_s'       => $ecucAdcChannel_AdcRbCustSpecName_s,
            'PbCfg_Module'              => $ecucPbCfg_Module_s,
            'PbCfg_FileRef'             => $ecucPbCfg_FileRef_s,
            'AdcHwUnit_FileRef'         => $ecucAdcHwUnit_FileRef_s,
            'AdcHwUnit_Module'          => $ecucAdcHwUnit_Module_s,
            'AdcChannel_Module'         => $ecucAdcChannel_Module_s,
            'AdcChannel_FileRef'        => $ecucAdcChannel_FileRef_s,
          );

          #if not MUX
          unless (defined $ecucAdcChannel_AdcMuxChannel_s)
          {
            # check if channel Id is already used
            if (exists $result_h{'HwUnits'}{$ecucAdcHwUnit_ShortName_s}{$ecucPbCfg_ShortName_s}{'AdcChannels'}{$ecucAdcChannel_AdcChannelId_s})
            {
              conf_process::Exit
              (
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   ChannelId double defined:\n\tPbVar:\t\t$ecucPbCfg_ShortName_s!\n" .
                "#\n" .
                "#   HwUnit:\t\t$ecucAdcHwUnit_ShortName_s\n" .
                "#   ChnId:\t\t$ecucAdcChannel_AdcChannelId_s\n" .
                "#   1.ChnName:\t$result_h{'HwUnits'}{$ecucAdcHwUnit_ShortName_s}{$ecucPbCfg_ShortName_s}{'AdcChannels'}{$ecucAdcChannel_AdcChannelId_s}\n" .
                "#   2.ChnName:\t$ecucAdcChannel_ShortName_s\n" .
                "#\n"
              );
            }
          }
          else
          {
            # Add AdcChannel ShortNames to result hash
            %{$result_h{'AMUX'}{'AMUX_Channels'}{$ecucAdcChannel_ShortName_s}{$ecucPbCfg_ShortName_s}}=
            (
              'AdcHwUnitId'               => $ecucAdcHwUnit_AdcHwUnitId_s,
              'AdcHwUnitShortName'        => $ecucAdcHwUnit_ShortName_s,
              'AdcChannelId'              => $ecucAdcChannel_AdcChannelId_s,
              'AdcMuxChannel_s'           => $ecucAdcChannel_AdcMuxChannel_s,
            );
          }

          # Add AdcChannel ShortNames to result hash of HwUnit
          $result_h{'HwUnits'}{$ecucAdcHwUnit_ShortName_s}{$ecucPbCfg_ShortName_s}{'AdcChannels'}{$ecucAdcChannel_AdcChannelId_s} =
            "$ecucAdcChannel_ShortName_s";
        }

        my %InputSortGroup_h;
        # Loop over all available AdcGroup configurations
        foreach my $ecucAdcGroup_ph (sort(@{$ecucAdcHwUnit_ph->{'AdcGroup'}}))
        {
          my $ecucAdcGroup_ShortName_s = $ecucAdcGroup_ph->{'AdcGroup__KEY'}{'content'};

          #create hash with name and hash reference to allow useful sort later
          $InputSortGroup_h{$ecucAdcGroup_ShortName_s} = $ecucAdcGroup_ph;
        }

        # Loop over all available AdcGroup configurations
        foreach my $ecucAdcGroup_ShortName_s (sort(keys(%InputSortGroup_h)))
        {
          # get according hash reference
          my $ecucAdcGroup_ph = $InputSortGroup_h{$ecucAdcGroup_ShortName_s};

          my $ecucAdcGroup_AdcGroupId_s         = "undef";
          if (defined $ecucAdcGroup_ph->{'AdcGroupId'}{'content'}) {$ecucAdcGroup_AdcGroupId_s = $ecucAdcGroup_ph->{'AdcGroupId'}{'content'}};
          my $ecucAdcGroup_AccessMode_s         = $ecucAdcGroup_ph->{'AdcGroupAccessMode'}{'content'};
          my $ecucAdcGroup_ConversionMode_s     = $ecucAdcGroup_ph->{'AdcGroupConversionMode'}{'content'};
          my $ecucAdcGroup_Priority_s           = $ecucAdcGroup_ph->{'AdcGroupPriority'}{'content'};
          my $ecucAdcGroup_Replacement_s        = $ecucAdcGroup_ph->{'AdcGroupReplacement'}{'content'};
          my $ecucAdcGroup_TriggSrc_s           = $ecucAdcGroup_ph->{'AdcGroupTriggSrc'}{'content'};
          my $ecucAdcGroup_HwTrigSignal_s       = $ecucAdcGroup_ph->{'AdcHwTrigSignal'}{'content'};
          my $ecucAdcGroup_TrigTimer_s          = $ecucAdcGroup_ph->{'AdcHwTrigTimer'}{'content'};
          my $ecucAdcGroup_Notification_s       = $ecucAdcGroup_ph->{'AdcNotification'}{'content'};
          my $ecucAdcGroup_BufferMode_s         = $ecucAdcGroup_ph->{'AdcStreamingBufferMode'}{'content'};
          my $ecucAdcGroup_NumSamples_s         = $ecucAdcGroup_ph->{'AdcStreamingNumSamples'}{'content'};
          my $ecucAdcGroup_Module_s             = $ecucAdcGroup_ph->{'Module'};
          my $ecucAdcGroup_FileRef_s            = $ecucAdcGroup_ph->{'FileRef'};
          my $ecucAdcGroup_NumChannel_s         = @{$ecucAdcGroup_ph->{'AdcGroupDefinition'}};

          #temporary fix
          if ($ecucAdcGroup_ConversionMode_s eq 'ADC_CONV_MODE_CONTINUOUS')
          {
            conf_process::Exit
            (
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   Due to AMUX fix, continuous convertion currently not supported!\n" .
              "#\n" .
              "#      Used in\tGroup: $ecucAdcGroup_ShortName_s\n" .
              "#   \t\tPostBuild Variant: $ecucPbCfg_ShortName_s\n" .
              "#   \t\tHW-Unit: $ecucAdcHwUnit_ShortName_s\n" .
              "#\n"
            );
          }

          # Add AdcGroup ShortNames to result hash
          %{$result_h{'Groups'}{$ecucAdcGroup_ShortName_s}{$ecucPbCfg_ShortName_s}}=
          (
            'AdcHwUnitId'            => $ecucAdcHwUnit_AdcHwUnitId_s,
            'AdcHwUnitShortName'     => $ecucAdcHwUnit_ShortName_s,
            'AdcHwUnit_FileRef'      => $ecucAdcHwUnit_FileRef_s,
            'AdcHwUnit_Module'       => $ecucAdcHwUnit_Module_s,
            'AdcGroupAccessMode'     => $ecucAdcGroup_AccessMode_s,
            'AdcGroupConversionMode' => $ecucAdcGroup_ConversionMode_s,
            'AdcGroupPriority'       => $ecucAdcGroup_Priority_s,
            'AdcGroupReplacement'    => $ecucAdcGroup_Replacement_s,
            'AdcGroupTriggSrc'       => $ecucAdcGroup_TriggSrc_s,
            'AdcHwTrigSignal'        => $ecucAdcGroup_HwTrigSignal_s,
            'AdcHwTrigTimer'         => $ecucAdcGroup_TrigTimer_s,
            'AdcNotification'        => $ecucAdcGroup_Notification_s,
            'AdcStreamingBufferMode' => $ecucAdcGroup_BufferMode_s,
            'AdcStreamingNumSamples' => $ecucAdcGroup_NumSamples_s,
            'AdcGroup_Module'        => $ecucAdcGroup_Module_s,
            'AdcGroup_FileRef'       => $ecucAdcGroup_FileRef_s,
            'PostBuildCfg'           => $ecucPbCfg_ShortName_s,
            'PostBuildSuffix'        => $ecucPbCfg_Suffix_s,
            'PbCfg_Module'           => $ecucPbCfg_Module_s,
            'PbCfg_FileRef'          => $ecucPbCfg_FileRef_s,
          );

          # Loop over all available Channel references
          for (my $i = 0; $i < $ecucAdcGroup_NumChannel_s; $i++)
          {
            #split reference to seperate array entries
            my @ecucAdcGroup_AdcChannel_a = split /\//,${$ecucAdcGroup_ph->{'AdcGroupDefinition'}}[$i]{'content'};
            my $ecucAdcChannel_ShortName_s = $ecucAdcGroup_AdcChannel_a[$#ecucAdcGroup_AdcChannel_a];

            #check if reference is valid
            if (    (($ecucAdcGroup_AdcChannel_a[$#ecucAdcGroup_AdcChannel_a-1]) eq ($ecucAdcHwUnit_ShortName_s)) &&
                (($ecucAdcGroup_AdcChannel_a[$#ecucAdcGroup_AdcChannel_a-2]) eq ($ecucPbCfg_ShortName_s)) &&
                ($result_h{'Channels'}{$ecucAdcChannel_ShortName_s}{$ecucPbCfg_ShortName_s}{'AdcHwUnitShortName'} eq $ecucAdcHwUnit_ShortName_s)
               )
            {
              # add channel name to group hash
              ${$result_h{'Groups'}{$ecucAdcGroup_ShortName_s}{$ecucPbCfg_ShortName_s}{'AdcChannels'}}[$i] = $ecucAdcChannel_ShortName_s;

              # add group id to channel for backward reference
              if (defined $result_h{'Channels'}{$ecucAdcChannel_ShortName_s}{$ecucPbCfg_ShortName_s})
              {
                $result_h{'Channels'}{$ecucAdcChannel_ShortName_s}{$ecucPbCfg_ShortName_s}{'AdcGroup'} = $ecucAdcGroup_ShortName_s;
              }

              #check if multiplexer channel
              if (defined $result_h{'Channels'}{$ecucAdcChannel_ShortName_s}{$ecucPbCfg_ShortName_s}{'AdcMuxChannel_s'})
              {
                # add marker to group
                $result_h{'Groups'}{$ecucAdcGroup_ShortName_s}{$ecucPbCfg_ShortName_s}{'AMUX_use'} = 1;

                # add info to AMUX
                $result_h{'AMUX'}{'AMUX_Groups'}{$ecucAdcGroup_ShortName_s}{$ecucPbCfg_ShortName_s} = 1;
              }
            }
            else
            {
              conf_process::Exit
              (
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Invalid Reference:\n\tChannel Reference:\t\t$ecucAdcChannel_ShortName_s!\n" .
                "#\n" .
                "#   Complete Reference: ${$ecucAdcGroup_ph->{'AdcGroupDefinition'}}[$i]{'content'}\n" .
                "#      Used in\tGroup: $ecucAdcGroup_ShortName_s\n" .
                "#   \t\tPostBuild Variant: $ecucPbCfg_ShortName_s\n" .
                "#   \t\tHW-Unit: $ecucAdcHwUnit_ShortName_s\n" .
                "#\n"
              );
            }
          }

          #check Is 'status' to avoid overwrite with 'undef'
          if ($ecucAdcGroup_AdcGroupId_s eq "undef")
          {
            # check if Group Name already known
            unless(exists $result_h{'Groups'}{$ecucAdcGroup_ShortName_s}{'AdcGroupId'})
            {
              # Add AdcGroup ShortNames and Id to result hash
              $result_h{'Groups'}{$ecucAdcGroup_ShortName_s}{'AdcGroupId'} = "$ecucAdcGroup_AdcGroupId_s";
            }
          }
          else #group Id given
          {
            # group Id already used?
            if (exists $result_h{'GroupIds'}{$ecucAdcGroup_AdcGroupId_s})
            {
              # check if Id was used for different group
              unless ($result_h{'GroupIds'}{$ecucAdcGroup_AdcGroupId_s} eq $ecucAdcGroup_ShortName_s)
              {
                conf_process::Exit
                (
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   GroupId double defined: $ecucAdcGroup_AdcGroupId_s\n" .
                  "#\n" .
                  "#   PbVar:\t\t$ecucPbCfg_ShortName_s!\n" .
                  "#   HwUnit:\t\t$ecucAdcHwUnit_ShortName_s\n" .
                  "#   GrpName:\t\t$ecucAdcGroup_ShortName_s\n" .
                  "#   Other Group:\t$result_h{'GroupIds'}{$ecucAdcGroup_AdcGroupId_s}\n" .
                  "#\n"
                );
              }
            }
            # Short Name already used before?
            if (exists $result_h{'Groups'}{$ecucAdcGroup_ShortName_s}{'AdcGroupId'})
            {
              # check if group has already a different Id assigned
              unless ($result_h{'Groups'}{$ecucAdcGroup_ShortName_s}{'AdcGroupId'} eq $ecucAdcGroup_AdcGroupId_s)
              {
                conf_process::Exit
                (
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   Group defined with different Ids: $ecucAdcGroup_ShortName_s\n" .
                  "#\n" .
                  "#   PbVar:\t\t$ecucPbCfg_ShortName_s!\n" .
                  "#   HwUnit:\t\t$ecucAdcHwUnit_ShortName_s\n" .
                  "#   GrpId:\t\t$ecucAdcGroup_AdcGroupId_s\n" .
                  "#   Other Id:\t$result_h{'Groups'}{$ecucAdcGroup_ShortName_s}{'AdcGroupId'}\n" .
                  "#\n"
                );
              }
            }
            # Add AdcGroup ShortNames and Id to result hash
            $result_h{'GroupIds'}{$ecucAdcGroup_AdcGroupId_s} = "$ecucAdcGroup_ShortName_s";
            $result_h{'Groups'}{$ecucAdcGroup_ShortName_s}{'AdcGroupId'} = "$ecucAdcGroup_AdcGroupId_s";
          }

          # Add AdcGroup ShortNames to result hash of HwUnit
          $result_h{'HwUnits'}{$ecucAdcHwUnit_ShortName_s}{$ecucPbCfg_ShortName_s}{'AdcGroups'}{$ecucAdcGroup_ShortName_s} =
            "$ecucAdcGroup_AdcGroupId_s";
        }
      }
    }

    # Loop over all available Multiplexer input configurations.
    if(exists $ecucPostBuildConfig_ph->{'AdcMuxConfig'})
    {
      my %InputSortMux_h;
      # Loop over all available Multiplexer settings
      foreach my $ecucAdcMuxConfig_ph (sort(@{$ecucPostBuildConfig_ph->{'AdcMuxConfig'}}))
      {
        my $ecucAdcMuxConfig_ShortName_s       = $ecucAdcMuxConfig_ph->{'AdcMuxConfig__KEY'}{'content'};

        #create hash with name and hash reference to allow useful sort later
        $InputSortMux_h{$ecucAdcMuxConfig_ShortName_s} = $ecucAdcMuxConfig_ph;
      }

      foreach my $ecucAdcMuxConfig_ShortName_s (sort(keys(%InputSortMux_h)))
      {
        # get according hash reference
        my $ecucAdcMuxConfig_ph = $InputSortMux_h{$ecucAdcMuxConfig_ShortName_s};

        my $ecucAdcMuxConfig_Module_s          = $ecucAdcMuxConfig_ph->{'Module'};
        my $ecucAdcMuxConfig_FileRef_s         = $ecucAdcMuxConfig_ph->{'FileRef'};
        my $ecucAdcMuxConfig_AdcMuxCoding_s    = $ecucAdcMuxConfig_ph->{'AdcMuxCoding'}{'content'};
        my $ecucAdcMuxConfig_AdcMuxInput_s     = $ecucAdcMuxConfig_ph->{'AdcMuxInput'}{'content'};
        my $ecucAdcMuxConfig_AdcMuxPortGroup_s = $ecucAdcMuxConfig_ph->{'AdcMuxPortGroup'}{'content'};

        my $ecucAdcMuxConfig_AdcHWUnit_s;
        my $ecucAdcMuxConfig_AdcChannel_s;
        if (defined $ecucAdcMuxConfig_AdcMuxInput_s)
        {
          if ($ecucAdcMuxConfig_AdcMuxInput_s =~ /ADC\_([0-9]+|B)\_([0-9]+)/)
          {
            # extract HWuint
            $ecucAdcMuxConfig_AdcHWUnit_s = $1;
            # extract channel
            $ecucAdcMuxConfig_AdcChannel_s = $2;
          }
        }
        else
        {
          conf_process::Exit
          (
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No Input defined for $ecucAdcMuxConfig_ShortName_s\n" .
            "#\n"
          );
        }

        # Add Multiplexer ShortNames to result hash
        %{$result_h{'AMUX'}{'AMUX_Names'}{$ecucAdcMuxConfig_ShortName_s}{$ecucPbCfg_ShortName_s}}=
        (
          'AdcMuxCoding'              => $ecucAdcMuxConfig_AdcMuxCoding_s,
          'AdcMuxInput'               => $ecucAdcMuxConfig_AdcMuxInput_s,
          'AdcHWUnit'                 => $ecucAdcMuxConfig_AdcHWUnit_s,
          'AdcChannel'                => $ecucAdcMuxConfig_AdcChannel_s,
          'AdcMuxPortGroup'           => $ecucAdcMuxConfig_AdcMuxPortGroup_s,
          'PbCfg_Module'              => $ecucPbCfg_Module_s,
          'PbCfg_FileRef'             => $ecucPbCfg_FileRef_s,
          'AdcMuxConfig_FileRef'      => $ecucAdcMuxConfig_FileRef_s,
          'AdcMuxConfig_Module'       => $ecucAdcMuxConfig_Module_s
        );

        # Add Multiplexer Connections to result hash
        %{$result_h{'AMUX'}{'AMUX_Inputs'}{$ecucAdcMuxConfig_AdcMuxInput_s}{$ecucPbCfg_ShortName_s}}=
        (
          'AdcMuxCoding'              => $ecucAdcMuxConfig_AdcMuxCoding_s,
          'AdcMuxName'                => $ecucAdcMuxConfig_ShortName_s,
          'AdcHWUnit'                 => $ecucAdcMuxConfig_AdcHWUnit_s,
          'AdcChannel'                => $ecucAdcMuxConfig_AdcChannel_s,
          'AdcMuxPortGroup'           => $ecucAdcMuxConfig_AdcMuxPortGroup_s,
          'PbCfg_Module'              => $ecucPbCfg_Module_s,
          'PbCfg_FileRef'             => $ecucPbCfg_FileRef_s,
          'AdcMuxConfig_FileRef'      => $ecucAdcMuxConfig_FileRef_s,
          'AdcMuxConfig_Module'       => $ecucAdcMuxConfig_Module_s
        );

#        # Add Multiplexer PortGroup to result hash
#        %{$result_h{'AMUX'}{'AMUX_PortGroup'}{$ecucAdcMuxConfig_AdcMuxPortGroup_s}{$ecucPbCfg_ShortName_s}}=
#        (
#          'AdcMuxCoding'              => $ecucAdcMuxConfig_AdcMuxCoding_s,
#          'AdcMuxInput'               => $ecucAdcMuxConfig_AdcMuxInput_s,
#          'AdcMuxName'                => $ecucAdcMuxConfig_ShortName_s,
#          'AdcHWUnit'                 => $ecucAdcMuxConfig_AdcHWUnit_s,
#          'AdcChannel'                => $ecucAdcMuxConfig_AdcChannel_s,
#          'PbCfg_Module'              => $ecucPbCfg_Module_s,
#          'PbCfg_FileRef'             => $ecucPbCfg_FileRef_s,
#          'AdcMuxConfig_FileRef'      => $ecucAdcMuxConfig_FileRef_s,
#          'AdcMuxConfig_Module'       => $ecucAdcMuxConfig_Module_s
#        );
      }
    }

    # Loop over all available Multiplexer resources.
    if (exists $ecucPostBuildConfig_ph->{'AdcMuxResources'})
    {
      # There is only one setting per PB-Config, therefore no additional sorting must be done.
      %{$result_h{'AMUX'}{'AdcMuxResources'}{$ecucPbCfg_ShortName_s}} =
      (
        'AdcMuxNameDMA'     => $ecucPostBuildConfig_ph->{'AdcMuxResources'}{'AdcMuxNameDMA'}{'content'},
        'AdcMuxPort0'       => $ecucPostBuildConfig_ph->{'AdcMuxResources'}{'AdcMuxPort0'}{'content'},
        'AdcMuxPort1'       => $ecucPostBuildConfig_ph->{'AdcMuxResources'}{'AdcMuxPort1'}{'content'},
        'AdcMuxPort2'       => $ecucPostBuildConfig_ph->{'AdcMuxResources'}{'AdcMuxPort2'}{'content'},
      );
    }

    # store names of post build variants
    $result_h{'PostBuildNames'}{$ecucPbCfg_ShortName_s}{'used'} = 1;

    # increase counter for post build variants
    $ecucPbCfg_Num_s++;
  }

  # store number of post build variants
  $result_h{'PostBuildNum'} = $ecucPbCfg_Num_s;

  unless (defined $AdcPrescalerValue)
  {
    # set to maximum possible frequency
    $AdcPrescalerValue = $ClockSetting_ph->{Min};
  }

  # store prescaler value
  $result_h{'Prescaler'} = $AdcPrescalerValue;

  # store special value for ADC_B
  $result_h{'ADC_B_Value'} = $MachineData_ph->{UnitIndex}{B};

  # store if special features ar enabled
  $result_h{'Features'}{'DirectResultRegisterAccess'} = $AdcResultAccess_UseRegisterAccess;
  $result_h{'Features'}{'DMAResultTransfer'} = $AdcResultAccess_UseDMAAccess;

  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
# $_[1]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
  # Store supplied information and declare result hash
  my $ecuc_ph        = $_[0];
  my $MachineData_ph = $_[1];
  my %result_h;
  my $nameAction_s   = (caller(1))[3] . "->" . (caller(0))[3];

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'AdcGeneral'};
  if (!defined($ecucGeneral_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral section found in ECU configuration parameters!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }

  # Validate and store the AdcDeInitApi switch
  my $ecucDeInitApi_ph = $ecucGeneral_ph->{'AdcDeInitApi'};
  if (!defined($ecucDeInitApi_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcDeInitApi setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcDeInitApi'} = GetBoolean($ecucDeInitApi_ph->{'content'}, 'AdcDeInitApi', 'AdcGeneral');

  # Validate and store the AdcDevErrorDetect switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'AdcDevErrorDetect'};
  if (!defined($ecucDevErrorDetect_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcDevErrorDetect setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcDevErrorDetect'} = GetBoolean($ecucDevErrorDetect_ph->{'content'}, 'AdcDevErrorDetect', 'AdcGeneral');

  # Validate and store the AdcEnableLimitCheck switch
  my $ecucEnableLimitCheck_ph = $ecucGeneral_ph->{'AdcEnableLimitCheck'};
  if (!defined($ecucEnableLimitCheck_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcEnableLimitCheck setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcEnableLimitCheck'} = GetBoolean($ecucEnableLimitCheck_ph->{'content'}, 'AdcEnableLimitCheck', 'AdcGeneral');

  # Validate and store the AdcEnableMedc17Legacy switch
  my $ecucEnableMedc17Legacy_ph = $ecucGeneral_ph->{'AdcEnableMedc17Legacy'};
  if (!defined($ecucEnableMedc17Legacy_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcEnableMedc17Legacy setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcEnableMedc17Legacy'} = GetBoolean($ecucEnableMedc17Legacy_ph->{'content'}, 'AdcEnableMedc17Legacy', 'AdcGeneral');

  # Validate and store the AdcEnableMuxUse switch
  my $ecucEnableMuxUse_ph = $ecucGeneral_ph->{'AdcEnableMuxUse'};
  if (!defined($ecucEnableMuxUse_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcEnableMuxUse setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcEnableMuxUse'} = GetBoolean($ecucEnableMuxUse_ph->{'content'}, 'AdcEnableMuxUse', 'AdcGeneral');

  # Get and store the optional parameter AdcEnableMuxWorkaround switch
  my $ecucEnableMuxWorkaround_ph = $ecucGeneral_ph->{'AdcEnableMuxWorkaround'};
  if (!defined($ecucEnableMuxWorkaround_ph))
  {
    # Default setting: false
    $result_h{'AdcEnableMuxWorkaround'} = 0;
  }
  else
  {
    if ($MachineData_ph->{'MachineSubType'} =~ /JDP_UC1_DEV2_C2/)
    {
      conf_process::Exit(
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   The DMA workaround for external MUX is currently not available for JDP device 2!\n" .
        "#   Pending issues are addressed, clarification is ongoing!\n" .
        "#\n");
    }
    $result_h{'AdcEnableMuxWorkaround'} = GetBoolean($ecucEnableMuxWorkaround_ph->{'content'}, 'AdcEnableMuxWorkaround', 'AdcGeneral');
  }

  # Validate and store the AdcEnableQueuing switch
  my $ecucEnableQueuing_ph = $ecucGeneral_ph->{'AdcEnableQueuing'};
  if (!defined($ecucEnableQueuing_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcEnableQueuing setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcEnableQueuing'} = GetBoolean($ecucEnableQueuing_ph->{'content'}, 'AdcEnableQueuing', 'AdcGeneral');

  # Validate and store the AdcEnableSafetyCheck switch
  my $ecucEnableSafetyCheck_ph = $ecucGeneral_ph->{'AdcEnableSafetyCheck'};
  if (!defined($ecucEnableSafetyCheck_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcEnableSafetyCheck setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcEnableSafetyCheck'} = GetBoolean($ecucEnableSafetyCheck_ph->{'content'}, 'AdcEnableSafetyCheck', 'AdcGeneral');

  # Validate and store the AdcEnableStartStopGroupApi switch
  my $ecucEnableStartStopGroupApi_ph = $ecucGeneral_ph->{'AdcEnableStartStopGroupApi'};
  if (!defined($ecucEnableStartStopGroupApi_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcEnableStartStopGroupApi setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcEnableStartStopGroupApi'} = GetBoolean($ecucEnableStartStopGroupApi_ph->{'content'}, 'AdcEnableStartStopGroupApi', 'AdcGeneral');

  # Validate and store the AdcEnableVersionCheck switch
  my $ecucEnableVersionCheck_ph = $ecucGeneral_ph->{'AdcEnableVersionCheck'};
  if (!defined($ecucEnableVersionCheck_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcEnableVersionCheck setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcEnableVersionCheck'} = GetBoolean($ecucEnableVersionCheck_ph->{'content'}, 'AdcEnableVersionCheck', 'AdcGeneral');

  # Validate and store the AdcGetStreamLastPointerApi switch
  my $ecucGetStreamLastPointer_ph = $ecucGeneral_ph->{'AdcGetStreamLastPointerApi'};
  if (!defined($ecucGetStreamLastPointer_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcGetStreamLastPointerApi setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcGetStreamLastPointerApi'} = GetBoolean($ecucGetStreamLastPointer_ph->{'content'}, 'AdcGetStreamLastPointerApi', 'AdcGeneral');

  # Validate and store the AdcGrpNotifCapability switch
  my $ecucGrpNotifCapability_ph = $ecucGeneral_ph->{'AdcGrpNotifCapability'};
  if (!defined($ecucGrpNotifCapability_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcGrpNotifCapability setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcGrpNotifCapability'} = GetBoolean($ecucGrpNotifCapability_ph->{'content'}, 'AdcGrpNotifCapability', 'AdcGeneral');

  # Validate and store the AdcHwTriggerApi switch
  my $ecucHwTriggerApi_ph = $ecucGeneral_ph->{'AdcHwTriggerApi'};
  if (!defined($ecucHwTriggerApi_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcHwTriggerApi setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcHwTriggerApi'} = GetBoolean($ecucHwTriggerApi_ph->{'content'}, 'AdcHwTriggerApi', 'AdcGeneral');

  # Validate and store the AdcPriorityImplementation switch
  my $ecucPriorityImplementation_ph = $ecucGeneral_ph->{'AdcPriorityImplementation'};
  if (!defined($ecucPriorityImplementation_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcPriorityImplementation setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  my @PriorityValues_a = ('ADC_PRIORITY_HW','ADC_PRIORITY_HW_SW','ADC_PRIORITY_NONE');
  $result_h{'AdcPriorityImplementation'} = CheckEnumerator($ecucPriorityImplementation_ph->{'content'}, 'AdcPriorityImplementation', 'AdcGeneral',\@PriorityValues_a);

  # Validate and store the AdcReadGroupApi switch
  my $ecucReadGroupApi_ph = $ecucGeneral_ph->{'AdcReadGroupApi'};
  if (!defined($ecucReadGroupApi_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcReadGroupApi setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcReadGroupApi'} = GetBoolean($ecucReadGroupApi_ph->{'content'}, 'AdcReadGroupApi', 'AdcGeneral');

  # Validate and store the AdcResultAlignment switch
  my $ecucResultAlignment_ph = $ecucGeneral_ph->{'AdcResultAlignment'};
  if (!defined($ecucResultAlignment_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcResultAlignment setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  my @AlignmentValues_a = ('ADC_ALIGN_LEFT','ADC_ALIGN_RIGHT');
  $result_h{'AdcResultAlignment'} = CheckEnumerator($ecucResultAlignment_ph->{'content'}, 'AdcResultAlignment', 'AdcGeneral',\@AlignmentValues_a);

  # Validate and store the AdcVersionInfoApi switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'AdcVersionInfoApi'};
  if (!defined($ecucVersionInfoApi_ph))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No AdcGeneral->AdcVersionInfoApi setting found!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n");
  }
  $result_h{'AdcVersionInfoApi'} = GetBoolean($ecucVersionInfoApi_ph->{'content'}, 'AdcVersionInfoApi', 'AdcGeneral');

  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# CreatePublishedInfo: Checks if published information is already presnet (failure!)
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CreatePublishedInfo
{
  # Store supplied information and declare result hash
  my $ecuc_ph      = $_[0];
  my %result_h;
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  # Get general information from ECUC values
  my $ecucPublished_ph = $ecuc_ph->{'AdcPublishedInformation'};

  # Check AdcChannelValueSigned switch
  if (!exists $ecucPublished_ph->{'AdcChannelValueSigned'})
  {
    $result_h{'AdcChannelValueSigned'}{'content'} = 'false';
  }
  elsif ($ecucPublished_ph->{'AdcChannelValueSigned'}{'content'} eq 'true')
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   AdcPublishedInformation->AdcChannelValueSigned setting must be FALSE!\n" .
      "#\n");
  }
  else
  {
     $result_h{'AdcChannelValueSigned'} = $ecucPublished_ph->{'AdcChannelValueSigned'};
  }

  # Check AdcGroupFirstChannelFixed switch
  if (!exists $ecucPublished_ph->{'AdcGroupFirstChannelFixed'})
  {
    $result_h{'AdcGroupFirstChannelFixed'}{'content'} = 'false';
  }
  elsif  ($ecucPublished_ph->{'AdcGroupFirstChannelFixed'}{'content'} eq 'true')
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   AdcPublishedInformation->AdcGroupFirstChannelFixed setting must be FALSE!\n" .
      "#\n");
  }
  else
  {
     $result_h{'AdcGroupFirstChannelFixed'} = $ecucPublished_ph->{'AdcGroupFirstChannelFixed'};
  }

  # Check AdcMaxChannelResolution switch
  if (!exists $ecucPublished_ph->{'AdcMaxChannelResolution'})
  {
    $result_h{'AdcMaxChannelResolution'}{'content'} =  12;
  }
  elsif ($ecucPublished_ph->{'AdcMaxChannelResolution'}{'content'} != 12)
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   AdcPublishedInformation->AdcMaxChannelResolution setting must be 12!\n" .
      "#\n");
  }
  else
  {
    $result_h{'AdcMaxChannelResolution'} = $ecucPublished_ph->{'AdcMaxChannelResolution'};
  }

  # Result hash contains missing published information.
  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPublishedInfo: Reads published information out of the configuration data
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetPublishedInfo
{
  # Store supplied information and declare result hash
  my $ecuc_ph      = $_[0];
  my %result_h;
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  # Get general information from ECUC values
  my $ecucPublished_ph = $ecuc_ph->{'AdcPublishedInformation'};

  # Check AdcChannelValueSigned switch
  if (   (!exists $ecucPublished_ph->{'AdcChannelValueSigned'})
      || ($ecucPublished_ph->{'AdcChannelValueSigned'}{'content'} eq 'true'))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   AdcPublishedInformation->AdcChannelValueSigned setting must be FALSE!\n" .
      "#\n");
  }

  # Check AdcGroupFirstChannelFixed switch
  if (   (!exists $ecucPublished_ph->{'AdcGroupFirstChannelFixed'})
      || ($ecucPublished_ph->{'AdcGroupFirstChannelFixed'}{'content'} eq 'true'))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   AdcPublishedInformation->AdcGroupFirstChannelFixed setting must be FALSE!\n" .
      "#\n");
  }

  # Check AdcMaxChannelResolution switch
  if (   (!exists $ecucPublished_ph->{'AdcMaxChannelResolution'})
      || ($ecucPublished_ph->{'AdcMaxChannelResolution'}{'content'} != 12))
  {
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   AdcPublishedInformation->AdcMaxChannelResolution setting must be 12!\n" .
      "#\n");
  }

  #add published information to result hash
  $result_h{'AdcChannelValueSigned'} = $ecucPublished_ph->{'AdcChannelValueSigned'};
  $result_h{'AdcGroupFirstChannelFixed'} = $ecucPublished_ph->{'AdcGroupFirstChannelFixed'};
  $result_h{'AdcMaxChannelResolution'} = $ecucPublished_ph->{'AdcMaxChannelResolution'};

  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# PushPublishedInfo: Subroutine to push the published Information into the Adc hash
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PushPublishedInfo
{
  my $ecucPublished_ph                   = $_[0];

  # Create hash for mandatory parameters of this signal
  my %pushData_h =
  (
    'Adc__KEY'   => {'content' => 'Adc'},
    'AdcPublishedInformation' =>
    {
      'AdcPublishedInformation__KEY'   => {'content' => 'AdcPublishedInformation'},
    },
  );

  foreach my $Info_s (sort keys(%{$ecucPublished_ph}))
  {
    $pushData_h{'AdcPublishedInformation'}{$Info_s} = $ecucPublished_ph->{$Info_s};
  }

  #print "New push data:\n";
  #print Dumper(\%pushData_h)."\n";

  # Push the published information from IoMcuAdc to AUTOSAR MCAL ADC layer.
  conf_process::Push
  (
    "Adc",
    ["Adc"],
    [\%pushData_h],
    '/AUTOSAR_Adc/EcucModuleDefs'
  );
}

#----------------------------------------------------------------------------------------------------------------------
# Push2Port: Subroutine to generate push to Port module
#
# Parameters:
# $_[0]: Reference to (already prepared) configuration data [IN]
# $_[1]: requested post build variant
# $_[2]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Push2Port
{
  my $ecucConfig_ph    = $_[0];
  my $ecucGeneral_ph   = $_[1];
  my $MachineData_ph   = $_[2];
  my $MuxId_s          = '0';
  my @AdcMuxPortName_s;
  my $cntPb = 0;

  #check if external multiplexer is configured
  if (defined $ecucConfig_ph->{'AMUX'}{'AMUX_Names'})
  {
    # Create hash for mandatory parameters of this signal
    my %pushPortData_h =
    (
      'Port__KEY'     => {'content' => 'Port'},
    );

    # loop over all used postbuild variants
    foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
    {
      my $cntContainer = 0;
      my $cntPin = 0;
      my %AdcMuxSwitch_Processed_h;

      # extract post build name
      my $ecucPbCfg_Suffix_s = ExtractPostBuildName($PbVar);

      # loop over all configured multiplexers
      foreach my $Amux_s (sort(keys(%{$ecucConfig_ph->{'AMUX'}{'AMUX_Names'}})))
      {
        #check if Mux is configured in this post build variant
        if (exists $ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Amux_s}{$PbVar})
        {
          # get requested group
          my $AdcMuxGrp_s = $ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Amux_s}{$PbVar}{'AdcMuxPortGroup'};
          if ($AdcMuxGrp_s =~ /^PORT_GRP.*/)
          {
              # extract number
              $AdcMuxGrp_s =~s /PORT_GRP\_([0-9]+)/$1/;
              @AdcMuxPortName_s = @{$MachineData_ph->{MuxPortNames}[$AdcMuxGrp_s]};
          }

          # for DMA EMUX workaround the port group is obsolete
          if (($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} == 1) && ($MachineData_ph->{'Machine_Name'} ne 'IFX'))
          {
              @AdcMuxPortName_s = @{$ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'MuxPortNames'}};
          }

          # check if port push is requested, DMA workaround for JDP/ST requires ports!
          if (scalar(@AdcMuxPortName_s) > 0)
          {
              #check if pbvar already created
              unless (exists $AdcMuxSwitch_Processed_h{$PbVar})
              {
                #create hash with basic information
                %{$pushPortData_h{'PortConfigSet'}[$cntPb]} =
                (
                  'PortConfigSet__KEY' =>
                  {
                      'content' => 'PortConfigSet'.$ecucPbCfg_Suffix_s
                  },
                );
                $AdcMuxSwitch_Processed_h{$PbVar}{'Num'} = $cntPb;
                $cntPb++;
              }

              # loop over all Mux-Control pins
              # do not sort, take it in the order of the array!
              foreach my $AdcMuxPin_s (@AdcMuxPortName_s)
              {
                # extract used port and pin
                my $AdcMuxSwitchPort_s;
                my $AdcMuxSwitchPin_s;
                my $AdcMuxPinChanged_s = "ADC_EMUX_ADDR_";
                if ($MachineData_ph->{'Machine_Name'} eq 'IFX')
                {
                  $AdcMuxPin_s =~ /P(\d+)P(\d+)_(EMUX.*)/;
                  $AdcMuxSwitchPort_s = int $1;
                  $AdcMuxSwitchPin_s = int $2;
                  $AdcMuxPinChanged_s = "ADC_$3";
                  if ($AdcMuxSwitchPort_s < 10)
                  {
                    # use 2 digits for forwarding
                    $AdcMuxSwitchPort_s = "0".$AdcMuxSwitchPort_s;
                  }
                }
                else
                {
                  $AdcMuxPin_s =~ /ADC_CFG_EMUXPORT_P([A-Z]+)_(\d+)/;
                  $AdcMuxSwitchPort_s = $1;
                  $AdcMuxSwitchPin_s = int $2;
                }
                if ($AdcMuxSwitchPin_s < 10)
                {
                  # use 2 digits for forwarding
                  $AdcMuxSwitchPin_s = "0".$AdcMuxSwitchPin_s;
                }

                #check if port connection was already processed (new port container)
                unless (exists $AdcMuxSwitch_Processed_h{$PbVar}{'Port'}{$AdcMuxSwitchPort_s})
                {
                  $AdcMuxSwitch_Processed_h{$PbVar}{'Port'}{$AdcMuxSwitchPort_s} = $cntContainer;
                  $cntContainer++;
                  %{$pushPortData_h{'PortConfigSet'}[$AdcMuxSwitch_Processed_h{$PbVar}{'Num'}]{'PortContainer'}[$AdcMuxSwitch_Processed_h{$PbVar}{'Port'}{$AdcMuxSwitchPort_s}]} =
                  (
                    'PortContainer__KEY' =>
                    {
                      'content' => 'Port_'.$AdcMuxSwitchPort_s
                    }
                  );
                }

                #check if pin connection was already processed
                unless (exists $AdcMuxSwitch_Processed_h{$PbVar}{'Pin'}{$AdcMuxPin_s})
                {
                  $AdcMuxSwitch_Processed_h{$PbVar}{'Pin'}{$AdcMuxPin_s} = 'processed';

                  if ($MachineData_ph->{'Machine_Name'} ne 'IFX')
                  {
                    $AdcMuxPinChanged_s .= $cntPin;
                  }

                  # IFX: external MUX lines are controlled by internal MUX controller
                  my $OutMode = 'PORT_PIN_MODE_OUTPUT_ADC';
                  # JDP: special handling required for SIUL2
                  if (    ($MachineData_ph->{'Machine_Name'} eq 'ST')
                       || ($MachineData_ph->{'Machine_Name'} eq 'JDP'))
                  {
                    my $mscr_s;
                    if (    ($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} == 1)
                         && (exists $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'})
                         && (exists $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{"AdcMuxPort".$cntPin."_MSCR"}))
                    {
                      $mscr_s = $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{"AdcMuxPort".$cntPin."_MSCR"}
                    }
                    elsif (exists $MachineData_ph->{'MSCR'})
                    {
                      $mscr_s = $MachineData_ph->{'MSCR'}{$AdcMuxPin_s};
                    }

                    $OutMode = 'PORT_PIN_MODE_OUTPUT_ADC_MSCR'.$mscr_s;
                    if ($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} == 1)
                    {
                      # Must use normal output port for DMA workaround instead of ADC driven port.
                      $OutMode .= '_SSS0';
                    }
                    else
                    {
                      $OutMode .= '_SSS4';
                    }
                  }
                  $cntPin++;

                  # Create pin container for each Pin
                  push(@{$pushPortData_h{'PortConfigSet'}[$AdcMuxSwitch_Processed_h{$PbVar}{'Num'}]{'PortContainer'}[$AdcMuxSwitch_Processed_h{$PbVar}{'Port'}{$AdcMuxSwitchPort_s}]{'PortPin'}},
                  {
                    'PortPinDirection' =>
                    {
                            'content' => 'PORT_PIN_DIRECTION_OUT'
                    },
                    'PortPinDirectionChangeable' =>
                    {
                            'content' => 'false'
                    },
                    'PortPinInitialMode' =>
                    {
                            'content' => $OutMode
                    },
                    'PortPinLevelValue' =>
                    {
                            'content' => 'PORT_PIN_LEVEL_LOW'
                    },
                    'PortPinMode' =>
                    [
                      {
                        'content' => $OutMode
                      }
                    ],
                    'PortPinModeChangeable' =>
                    {
                            'content' => 'false'
                    },
                    'PortPinRbCharacteristicOutput' =>
                    {
                            'content' => 'PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL'
                    },
                    'PortPinRbHwConnector' =>
                    {
                            'content' => 'PORT_' . $AdcMuxSwitchPort_s . '_' . $AdcMuxSwitchPin_s
                    },
                    'PortPinStrength' =>
                    {
                            'content' => 'PORT_PIN_STRENGTH_MEDIUM'
                    },
                    'PortPin__KEY' =>
                    {
                            'content' => $AdcMuxPinChanged_s
                    }
                  });
                }
              }
          }
        }
      }
    }

    conf_process::Push("Adc",
                       ["Port"],
                       [\%pushPortData_h],
                       '/AUTOSAR_Port/EcucModuleDefs'
    );
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetMachineSubType: Subroutine to read the machine type from the MCU
#
#----------------------------------------------------------------------------------------------------------------------
sub GetMachineSubType
{
  my $MachineSubType_s;

  my $ecucMcu_ph = conf_process::Pop("Mcu");

  if (   (exists($ecucMcu_ph->{McuRbCpuInformation}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}))
      && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content}))
      && (defined($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content})))
  {
    $MachineSubType_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of Adc: CPU info (machine sub type) not found.");
  }

  return ($MachineSubType_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GetMachineData: Subroutine to get the hash with the machine specific data
#
#----------------------------------------------------------------------------------------------------------------------
sub GetMachineData
{
  my $MachineSubType_s   = $_[0];
  my $path_scripts_s     = $_[1];

  $MachineSubType_s =~ /^MCU_RB\_([A-Za-z0-9]+_UC1)([A-Za-z0-9_]+)$/;

  if( (!defined $1) && (!defined $2) )
  {
   conf_process::Exit("ERROR - Variant can not be extracted from MCU information! ($MachineSubType_s)");
  }

  my $MachineInfoFile_s = "Adc_" . $1 . ".pm";
  my $MachineSubTypeInfoFile_s = "Adc_" . $1 . $2 . ".pm";
#add check if according perl scipts are available

  require "$path_scripts_s/$MachineInfoFile_s";
  require "$path_scripts_s/$MachineSubTypeInfoFile_s";

  #Get machine data
  my $MachineData_ph = Adc_UcMachineInfo::Adc_Get_uCInfo();

  #add sub type data
  Adc_UcMachineSubTypeInfo::Adc_AddUcSubTypeInfo($MachineData_ph);

  #print Dumper( \$MachineData_ph );
  return $MachineData_ph;
}


#----------------------------------------------------------------------------------------------------------------------
# GetClockFrequency: Subroutine to read the clock setting
#
# Parameters:
# $_[0]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetClockFrequency
{
  my $MachineData_ph   = $_[0];

  my $ClockSearchString_s = $MachineData_ph->{'ClockShortName'};
  my $FrqIn_s;

  my $ecucMcu_ph = conf_process::Pop("Mcu");

  foreach my $ecucPbCfg_ph (sort(@{$ecucMcu_ph->{McuModuleConfiguration}}))
  {
    foreach my $ecucMcuClkCfg_ph (sort(@{$ecucPbCfg_ph->{McuClockSettingConfig}}))
    {
      foreach my $ecucMcuClkRefPnt_ph (sort(@{$ecucMcuClkCfg_ph->{McuClockReferencePoint}}))
      {
        if ($ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} eq $ClockSearchString_s)
        {
          if (defined($FrqIn_s)) #clock was found before, probably in different PbVar
          {
            if ($FrqIn_s != $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content})
            {
              conf_process::Exit("ERROR in configuration script of" . WhoAmI() . ":\n" .
                                 "\n" .
                                 "  Found differing configurations of $ClockSearchString_s in MCU clock settings configuration.\n" .
                                 "  ADC currently only supports one setting accross all PB variants.");
            }
          }
          else
          {
            $FrqIn_s = $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content};
          }
        }
      }
    }
  }

  if (!defined($FrqIn_s))
  {
    conf_process::Exit("ERROR in configuration script of" . WhoAmI() . ":\n" .
                       "\n" .
                       "  Could not find configuration of $ClockSearchString_s in MCU clock settings configuration.");
  }

  return ($FrqIn_s);
}


#----------------------------------------------------------------------------------------------------------------------
# CalcClockSetting: Subroutine to calculate possible values for the clock setting
#
#----------------------------------------------------------------------------------------------------------------------
sub CalcClockSetting
{
  my $MachineData_ph   = $_[0];
  my $FrqIn_s          = $_[1];

  my %ClockSetting_h;

  $ClockSetting_h{Max} = floor($FrqIn_s / $MachineData_ph->{FrequencyMin});
  $ClockSetting_h{Min} = ceil($FrqIn_s / $MachineData_ph->{FrequencyMax});

  if ($ClockSetting_h{Min} > $ClockSetting_h{Max})
  {
    conf_process::Exit("ERROR in configuration script of" . WhoAmI() . ":\n" .
                         "\n" .
                         "  No possible clock setting found:\n" .
                         "  \tPossible min value: $ClockSetting_h{Min}" .
                         "  \tPossible max value: $ClockSetting_h{Max}");
  }

  return (\%ClockSetting_h);
}


#######################################################################################################################
##################################################  Helper methods ####################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
#    return "Adc";
  return __FILE__;

}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#----------------------------------------------------------------------------------------------------------------------
sub CreateDefine {
  my $name_s  = shift();
  my $value_s = shift();

  return sprintf( "#define %-45s (%s)\n", $name_s, $value_s );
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
    conf_process::Exit(
      "#\n" .
      "# ERROR in configuration script of $caller_filename_s:\n" .
      "#\n" .
      "#   $caller_s: Invalid boolean value in\n" .
      "#   configuration of $ecucBooleanVarGroup_s->$ecucBooleanVarName_s!\n" .
      "#\n" .
      "#   Configured value: $ecucBooleanValue_s\n" .
      "#   Valid values    : 0, 1, true, false\n" .
      "#\n");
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

#----------------------------------------------------------------------------------------------------------------------
# validate 32 bit integer
#
# parameters: 0: raw interger (decimal or hex)
# return:     0: undef (if raw integer is invalid)
#                decimal value of given raw integer
#----------------------------------------------------------------------------------------------------------------------
sub Get32BitIntgr
{
  my $xRawIntgr_s = $_[0];
  my $xIntgr_s = undef;

  # remove internal whitespaces
  $xRawIntgr_s =~ s/\s+//g;

  # get possible hex value
  if ($xRawIntgr_s =~ m/^0x([0-9a-f]{1,8})$/i)
  {
  $xIntgr_s = hex($1);
  }
  # get decimal value
  elsif ($xRawIntgr_s =~ m/^(\d+)$/)
  {
  $xIntgr_s = $1;
  }

  # check if 32bit range is exceeded
  if (defined($xIntgr_s) && ($xIntgr_s > 0xFFFFFFFF))
  {
  $xIntgr_s = undef;
  }

  return($xIntgr_s);
}


#######################################################################################################################
####################################################### evaluation ####################################################
#######################################################################################################################
#----------------------------------------------------------------------------------------------------------------------
# CheckConfigData: Check the data in the Configuration
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
# $_[1]: Reference to (already prepared) general data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CheckConfigData
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucGeneral_ph                  = $_[1];
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  # Check Adc_General settings if compatible to current implementation
  if ($ecucGeneral_ph->{'AdcEnableLimitCheck'} != 0)
  {
    conf_process::Exit
    (
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   Value of AdcEnableLimitCheck currently not supported!\n" .
      "#\n"
    );
  }

  if ($ecucGeneral_ph->{'AdcEnableQueuing'} != 0)
  {
    conf_process::Exit
    (
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   Value of AdcEnableQueuing currently not supported!\n" .
      "#\n"
    );
  }

  unless ($ecucGeneral_ph->{'AdcPriorityImplementation'} eq 'ADC_PRIORITY_NONE')
  {
    conf_process::Exit
    (
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   Value of AdcPriorityImplementation currently not supported!\n" .
      "#\n"
    );
  }

  # Check: GroupId must not exceed the number of available groups (consecutive order required).
  my $numberOfGroups_s = scalar keys %{$ecucConfig_ph->{'GroupIds'}};
  foreach my $GroupId_s (sort(keys(%{$ecucConfig_ph->{'GroupIds'}})))
  {
    if ((scalar $GroupId_s) >= $numberOfGroups_s)
    {
      conf_process::Exit
      (
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   The ID of the group must be below the number of configured groups for all PB configurations!\n" .
        "#   GrpName:\t$ecucConfig_ph->{'GroupIds'}{$GroupId_s}\n" .
        "#   GrpId:\t\t".scalar $GroupId_s." (valid is 0...".($numberOfGroups_s - 1).")\n" .
        "#   Configured:\t".$numberOfGroups_s." groups\n" .
        "#\n"
      );
    }
  }

}
#----------------------------------------------------------------------------------------------------------------------
# CheckMuxData: Check the multiplexer data in the Configuration
#
# Parameters:
# $_[0]: Reference to (already prepared) condiguration data [IN]
# $_[1]: Reference to (already prepared) general data [IN]
# $_[2]: Reference to the machine dependent hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CheckMuxData
{
  my $ecucConfig_ph                   = $_[0];
  my $ecucGeneral_ph                  = $_[1];
  my $MachineData_ph                  = $_[2];
  my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

  # mark all PB variants with external MUX here
  my %CheckPBForDma_h;

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
    # First check required settings for DMA workaround.
    # check if multiplexer is requested but not generally enabled
    my $dmaName_s;
    my $port0_s;
    my $port1_s;
    my $port2_s;
    if (exists $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'})
    {
      $dmaName_s = $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxNameDMA'};
      $port0_s = $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxPort0'};
      $port1_s = $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxPort1'};
      $port2_s = $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxPort2'};
    }
    if ((!defined $dmaName_s) && ($MachineData_ph->{Machine_Name} eq 'IFX'))
    {
      # Ensure compatibility to old configuration.
      if (exists $MachineData_ph->{DmaChannelList})
      {
        $dmaName_s = @{$MachineData_ph->{DmaChannelList}}[0];
        # write to configuration for later build process
        $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxNameDMA'} = $dmaName_s;
      }
    }

    if (exists $MachineData_ph->{'MSCR'})
    {
      if (defined $port0_s) { $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxPort0_MSCR'} = $MachineData_ph->{'MSCR'}{$port0_s}; }
      if (defined $port1_s) { $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxPort1_MSCR'} = $MachineData_ph->{'MSCR'}{$port1_s}; }
      if (defined $port2_s) { $ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'AdcMuxPort2_MSCR'} = $MachineData_ph->{'MSCR'}{$port2_s}; }
    }

    if ($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} == 1)
    {
      if (!defined $dmaName_s)
      {
        conf_process::Exit
        (
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The DMA workaround for external MUX requires a DMA name in AdcMuxResources.\n" .
          "#   PbVar:\t$PbVar\n" .
          "#\n"
        );
      }
      if ($MachineData_ph->{Machine_Name} ne 'IFX')
      {
        if ((!defined $port0_s) || (!defined $port1_s) || (!defined $port2_s))
        {
          conf_process::Exit
          (
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Incomplete port definition for MUX control line output.\n" .
            "#   PbVar:\t$PbVar\n" .
            "#\n"
          );
        }
        if (($port0_s eq $port1_s) || ($port0_s eq $port2_s) || ($port1_s eq $port2_s))
        {
          conf_process::Exit
          (
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Double port definition for MUX control line output detected.\n" .
            "#   PbVar:\t$PbVar\n" .
            "#   Port0:\t$port0_s\n" .
            "#   Port1:\t$port1_s\n" .
            "#   Port2:\t$port2_s\n" .
            "#\n"
          );
        }

        # create array which is used for port forwarding
        my @MuxPortNames = ( $port0_s, $port1_s, $port2_s );
        @{$ecucConfig_ph->{'AMUX'}{'AdcMuxResources'}{$PbVar}{'MuxPortNames'}} = @MuxPortNames;

      }
      else
      {
        if ((defined $port0_s) || (defined $port1_s) || (defined $port2_s))
        {
          conf_process::Log
          (
            "#\n" .
            "# INFO for configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Port definitions for MUX control line output are not relevant for IFX and will not be used.\n" .
            "#   PbVar:\t$PbVar\n" .
            "#\n"
          );
        }
      }
    }

    # Mark found MUX for later evaluation.
    $CheckPBForDma_h{$PbVar} = $dmaName_s;

    # Second check is for all MUX channels.
    foreach my $Adc_MuxChannelName_s (sort(keys(%{$ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}})))
    {
      if (exists $ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}{$Adc_MuxChannelName_s}{$PbVar})
      {
        # load data found in channel configuration
        my $Adc_Mux_HwUnitName_s = $ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcHwUnitShortName'};
        # extract number
        my $Adc_Mux_HwUnit_s = GetHwUnitId($ecucConfig_ph, $Adc_Mux_HwUnitName_s, $PbVar, $MachineData_ph);
        my $Adc_Mux_Channel_s = $ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcChannelId'};
        my $AdcMuxPin_s = $ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcChannel'};

        # Build temporary name for access to helper configuration.
        my $TempName_s = 'ADC_';
        if ($MachineData_ph->{Machine_Name} ne 'ST')
        {
          if ($Adc_Mux_HwUnit_s eq 'B')
          {
            #convert channel ID to real values
            ($Adc_Mux_HwUnit_s, $Adc_Mux_Channel_s) = GetBackgroundChannelId($Adc_Mux_Channel_s);
          }
        }
        $TempName_s .= "$Adc_Mux_HwUnit_s" . '_' . "$Adc_Mux_Channel_s";

        # check if (optional) additional mutiplexer configuration is present for this channel
        if( (exists $ecucConfig_ph->{'AMUX'}{'AMUX_Inputs'}{$TempName_s}{$PbVar})
          && (defined $ecucConfig_ph->{'AMUX'}{'AMUX_Inputs'}{$TempName_s}{$PbVar}{'AdcMuxName'}) )
        {
          # get multiplexer name
          my $Adc_MuxName_s = $ecucConfig_ph->{'AMUX'}{'AMUX_Inputs'}{$TempName_s}{$PbVar}{'AdcMuxName'};

          # get used EMUX Unit
          my $Adc_MuxPortGroup_s = $ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'AdcMuxPortGroup'};
          my $Adc_EMuxUnit_s = EvalEMuxUnit($Adc_MuxPortGroup_s,$MachineData_ph);

          # store Multiplexer name in Channel configurations
          $ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcMuxName'} = $Adc_MuxName_s;
          $ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcEMuxUnit'} = $Adc_EMuxUnit_s;
          $ecucConfig_ph->{'Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcMuxName'} = $Adc_MuxName_s;
          $ecucConfig_ph->{'Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcEMuxunit'} = $Adc_EMuxUnit_s;

          #store used EMUX Unit
          $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxChannels'}{$Adc_MuxChannelName_s}{'used'} = 1;
          $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxName'} = $Adc_MuxName_s;
          $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxNames'}{$Adc_MuxName_s} = 1;

          # copy additional data to EMUX hash
          $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcHwUnitId'} = $ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcHwUnitId'};
          $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcHwUnitShortName'} = $ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcHwUnitShortName'};
          $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcChannelId'} = $ecucConfig_ph->{'AMUX'}{'AMUX_Channels'}{$Adc_MuxChannelName_s}{$PbVar}{'AdcChannelId'};
          $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcHWUnit'} = $ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'AdcHWUnit'};
          if ($MachineData_ph->{Machine_Name} ne 'ST')
          {
            my $MuxChannelBit_s = 2 ** $Adc_Mux_Channel_s;
            $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'Adc_Mux_Channels'} |= $MuxChannelBit_s;
          }
          else
          {
            $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'Adc_Mux_Channels'} = 0;
          }
          $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'Adc_Mux_HwUnit'} = $Adc_Mux_HwUnit_s;

          # Check for correct coding of all MUX inputs
          my $coding_s = $ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'AdcMuxCoding'};
          if (($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} == 1) && ($coding_s ne 'GRAY'))
          {
              conf_process::Exit
              (
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Use of DMA controlled external multiplexer requires GRAY line coding.\n" .
                "#   PbVar:\t$PbVar\n" .
                "#   Channel:\t$Adc_MuxName_s\n" .
                "#   Input port:\t$ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'AdcMuxInput'}\n" .
                "#   Coding:\t$coding_s\n" .
                "#\n"
              );
          }
          if (!exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxCoding'})
          {
            $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxCoding'} = $coding_s;
          }
          else
          {
            if ($coding_s ne $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxCoding'})
            {
              conf_process::Exit
              (
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   Different line coding (binary/gray) for multiplexers found: $coding_s\n" .
                "#   PbVar:\t$PbVar\n" .
                "#   Channel:\t$Adc_MuxName_s\n" .
                "#   Input port:\t$ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'AdcMuxInput'}\n" .
                "#   Hint:\tAll channels in PbVar must have equal line coding, either BINARY or GRAY.\n" .
                "#\n"
              );
            }
          }

          # add info to Multiplexers hash
          $ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'EMUX_Unit'} = $Adc_EMuxUnit_s;
          $ecucConfig_ph->{'AMUX'}{'AMUX_Names'}{$Adc_MuxName_s}{$PbVar}{'Mux_Channels'}{'$AdcMuxPin_s'} = $Adc_MuxChannelName_s;
        }
        else
        {
          conf_process::Exit
          (
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Multiplexer used for Channel: $Adc_MuxChannelName_s\n" .
            "#   HwUnit:$Adc_Mux_HwUnit_s ChannelId:$Adc_Mux_Channel_s PbVar:$PbVar\n" .
            "#   No according Multiplexer configured!\n" .
            "#\n"
          );
        }
      }
    }
  }

  # Finally add the number of found channels to result structure
  if (exists $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'})
  {
    foreach my $Adc_EMuxUnit_s (sort(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}})))
    {
      my $maxMuxLines_s = 0;
      foreach my $PbVar (sort(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}})))
      {
        # Add the number of port lines for this PB configuration.
        $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxInputLines'} = scalar(keys(%{$ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxNames'}}));

        if ($maxMuxLines_s < $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxInputLines'})
        {
          $maxMuxLines_s = $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{$PbVar}{'AdcMuxInputLines'};
        }
      }
      $ecucConfig_ph->{'AMUX'}{'EMUX_Unit'}{$Adc_EMuxUnit_s}{'AdcMaxMuxInputLines'} = $maxMuxLines_s;
    }
  }

  # check if there is a DMA for EMUX configured (size of hash > 0) if required
  if (    ($ecucGeneral_ph->{'AdcEnableMuxUse'} != 0)
       && (($ecucGeneral_ph->{'AdcEnableMuxWorkaround'} == 1) || ($MachineData_ph->{Machine_Name} eq 'IFX'))
       && ((scalar keys %CheckPBForDma_h) > 0))
  {
      # Note: It is sufficient to grant access to rba_Dma in Adc_Forward only (see Adc.bamf file)
      my $ecucDma_ph = conf_process::Pop("rba_Dma");
      my $tmpPbVar_s;
      my $dmaPbName_s;

      if (defined($ecucDma_ph->{'rba_Dma_Cfg'}))
      {
        foreach $tmpPbVar_s (sort(keys(%CheckPBForDma_h)))
        {
            my $foundEmuxDma_s = 0;
            $dmaPbName_s = "rba_Dma_Cfg".ExtractPostBuildName($tmpPbVar_s);

            # loop over post build configurations of DMA
            foreach my $DmaPbConf_ph (@{$ecucDma_ph->{'rba_Dma_Cfg'}})
            {
              if ($DmaPbConf_ph->{'rba_Dma_Cfg__KEY'}{'content'} eq $dmaPbName_s)
              {
                foreach my $DmaCh_ph (@{$DmaPbConf_ph->{'rba_Dma_Ch'}})
                {
                    my $chKey_s = $DmaCh_ph->{'rba_Dma_Ch__KEY'}{'content'};
                    if ($chKey_s eq $CheckPBForDma_h{$tmpPbVar_s})
                    {
                        $foundEmuxDma_s = 1;
                        last;
                    }
                }
                if ($foundEmuxDma_s == 1)
                {
                   last;
                }
              }
            }
            if ($foundEmuxDma_s == 0)
            {
              conf_process::Exit
              (
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   External multiplexer is used but there is no DMA with name \"$CheckPBForDma_h{$tmpPbVar_s}\" found in the configuration.\n" .
                "#   Adc PbVar: $tmpPbVar_s\n" .
                "#   rba_Dma PbVar: rba_Dma_Cfg".ExtractPostBuildName($tmpPbVar_s)."\n" .
                "#\n"
              );
            }
        }
      }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates a report file
#
# Parameters:
# $_[0]: Output path for report file [IN]
# $_[1]: General settings [IN]
# $_[2]: Configuration data [IN]
# $_[3]: Machine data [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateReport
{
  my $path_Reports_s                   = $_[0];
  my $ecucGeneral_ph                   = $_[1];
  my $ecucConfig_ph                    = $_[2];
  my $MachineData_ph                   = $_[3];
  my $nameGenFile_s                    = 'Adc_Report.txt';
  my $contentReportFile_s              = '';
  my $nameAction_s                     = (caller(1))[3] . "->" . (caller(0))[3];

  my $delimiter_s = "\n============================================================================================================================================================================\n";
  my $delimiter1_s = "----------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n";

  $contentReportFile_s .= $delimiter_s;

  # loop over all postbuild variants
  foreach my $PbVar (sort(@{GetPbCfgNames($ecucConfig_ph)}))
  {
    $contentReportFile_s .= "Data for post build variant $PbVar:\n";

    # add header
    $contentReportFile_s .= sprintf"%-25s %20s %15s %13s %13s %30s %15s %33s\n",'Name','Adc Input','Trigger','Multiplexer','Group','Callback','Logical Unit','Custom Specific Name';
    $contentReportFile_s .= $delimiter1_s;

    #loop over all channels
    foreach my $Adc_Channel_s (sort(keys(%{$ecucConfig_ph->{'Channels'}})))
    {
      if (exists $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar})
      {
          # collect several information
          my $AdcChannelId = $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcChannelId'};
          my $AdcHwUnitId = $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcHwUnitId'};
          my $AdcInput = $AdcHwUnitId."_".$AdcChannelId;
          my $AdcHwUnitShortName = $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcHwUnitShortName'};
          my $AdcTrigger = '';
          if ($AdcHwUnitId eq 'ADC_B')
          {
              $AdcTrigger = 'Background';
              if (($MachineData_ph->{Machine_Name} eq 'IFX') || ($MachineData_ph->{Machine_Name} eq 'JDP'))
              {
                $AdcHwUnitId = (int $AdcChannelId / 16);
                $AdcChannelId %= 16;
                $AdcInput = "ADC_B_" . (($AdcHwUnitId*8) + $AdcChannelId);
                $AdcInput .= " / " . "ADC_" . $AdcHwUnitId . "_" . $AdcChannelId;
              }
          }
          my $AdcRbCustSpecName_s = $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcRbCustSpecName_s'};

          # Try to get some more information about trigger.
          if (   ($AdcTrigger eq '')
              && (defined $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcGroup'}))
          {
            my $AdcGroup_s = $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcGroup'};
            if (   (defined($ecucConfig_ph->{'Groups'}{$AdcGroup_s}{$PbVar}{'AdcGroupTriggSrc'}))
                && (defined($ecucConfig_ph->{'Groups'}{$AdcGroup_s}{$PbVar}{'AdcHwTrigSignal'})))
            {
              my $adcTriggerSrc_s = $ecucConfig_ph->{'Groups'}{$AdcGroup_s}{$PbVar}{'AdcGroupTriggSrc'};
              my $adcTrigger_s = $ecucConfig_ph->{'Groups'}{$AdcGroup_s}{$PbVar}{'AdcHwTrigSignal'};
              if ($adcTriggerSrc_s =~ 'ADC_TRIGG_SRC_SW')
              {
                $AdcTrigger = 'Software';
              }
              else
              {
                $AdcTrigger = $adcTrigger_s;
                $AdcTrigger =~ s/^ADC_(HW_)TRIG_([A-Z]+)(_[A-Z]+)/$1$2$3/;
              }
            }
          }

          # check for multiplexer
          my $AdcMuxInput_s = '---';
          if (   (exists $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcMuxName'})
              && (exists $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcMuxChannel_s'}))
          {
              $AdcMuxInput_s =  $ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcMuxName'}."_"
                               .$ecucConfig_ph->{'Channels'}{$Adc_Channel_s}{$PbVar}{'AdcMuxChannel_s'};
          }

          #check for trigger group and callback
          my $AdcGroupName = '';
          my $AdcNotification = '';
          foreach my $Adc_Group_s (sort(keys(%{$ecucConfig_ph->{'Groups'}})))
          {
            if (exists $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar})
            {
              foreach my $Adc_Ch_s (sort(@{$ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcChannels'}}))
              {
                  if ($Adc_Ch_s eq $Adc_Channel_s)
                  {
                      $AdcGroupName = $Adc_Group_s;
                      if ( (!defined $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcNotification'}) ||
                           ($ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcNotification'} eq 'NULL_PTR') ||
                           ($ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcNotification'} eq '') )
                      {
                          $AdcNotification = '---';
                      }
                      else
                      {
                          $AdcNotification = $ecucConfig_ph->{'Groups'}{$Adc_Group_s}{$PbVar}{'AdcNotification'}
                      }
                  }
              }
            }
          }

          # Strings must fit to table, truncate from top if necessary.
          if (length($Adc_Channel_s) > 25) { $Adc_Channel_s = ".." . substr $Adc_Channel_s, -23; }
          if (length($AdcMuxInput_s) > 13) { $AdcMuxInput_s = ".." . substr $AdcMuxInput_s, -11; }
          if (length($AdcGroupName) > 13) { $AdcGroupName = ".." . substr $AdcGroupName, -11; }
          if (length($AdcNotification) > 30) { $AdcNotification = ".." . substr $AdcNotification, -28; }
          if (length($AdcHwUnitShortName) > 15) { $AdcHwUnitShortName = ".." . substr $AdcHwUnitShortName, -13; }
          if (length($AdcRbCustSpecName_s) > 33) { $AdcRbCustSpecName_s = ".." . substr $AdcRbCustSpecName_s, -31; }

          $contentReportFile_s .= sprintf "%-25s %20s %15s %13s %13s %30s %15s %33s\n",
                                          $Adc_Channel_s,$AdcInput,$AdcTrigger,$AdcMuxInput_s,
                                          $AdcGroupName,$AdcNotification,$AdcHwUnitShortName,$AdcRbCustSpecName_s;
      }
    }
    $contentReportFile_s .= $delimiter_s;
  }

  conf_process::GenerateFile("$path_Reports_s/Adc_Report.txt", $contentReportFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}

#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
