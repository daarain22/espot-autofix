#! /usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtFscHlfBr_Generate;

use conf_process;
use strict;
use warnings;

# Internal hash used for generation of files
my %rba_IoExtFscHlfBr_Files_h =
(
  'CFGC'    => {'filename' => 'rba_IoExtFscHlfBr_Cfg', 'tplExt' => 'ct', 'outExt' => 'c', 'genFct' => \&GenerateCfgC},
  'CFGH'    => {'filename' => 'rba_IoExtFscHlfBr_Cfg', 'tplExt' => 'ht', 'outExt' => 'h', 'genFct' => \&GenerateCfgH},
  'PBCFGC'  => {'filename' => 'rba_IoExtFscHlfBr_PBcfg', 'tplExt' => 'ct', 'outExt' => 'c', 'genFct' => \&GeneratePbCfgC},
  'PBCFGH'  => {'filename' => 'rba_IoExtFscHlfBr_PBcfg', 'tplExt' => 'ht', 'outExt' => 'h', 'genFct' => \&GeneratePbCfgH}
);

sub Generate
{
  # Function parameters
  my %loDir_h;
  my $loEcuc_ph           = $_[0];
  $loDir_h{'scripts'}     = $_[1];
  $loDir_h{'c'}           = $_[2][0];
  $loDir_h{'h'}           = $_[2][1];
  my $loReport_ph         = $_[3];

  # Require all used units to have access to their public functions
  require $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Library_ext.pm';

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::Generate");

  # Require all external components which provide library functions
  rba_IoExtFscHlfBr_Library::requireLibs();

  # Generate general configuration defines
  my $loGeneral_ph = rba_IoExtFscHlfBr_Library::GetGeneralSettings($loEcuc_ph, $loReport_ph);
  my $loCfg_ph = rba_IoExtFscHlfBr_Library::GetConfigSettings($loEcuc_ph, $loReport_ph);
  my $loDiag_ph = rba_IoExtFscHlfBr_Library::GetDiagSettings($loEcuc_ph, $loReport_ph);
  my $loTac_ph = rba_IoExtFscHlfBr_Library::GetTacSettings($loEcuc_ph, $loReport_ph);

  foreach my $loFile_s (sort keys %rba_IoExtFscHlfBr_Files_h)
  {
    my $loTplFile_s = $loDir_h{'scripts'}.$rba_IoExtFscHlfBr_Files_h{$loFile_s}{'filename'}.'.'.
                      $rba_IoExtFscHlfBr_Files_h{$loFile_s}{'tplExt'};
    my $loOutFile_s = $loDir_h{$rba_IoExtFscHlfBr_Files_h{$loFile_s}{'outExt'}}.
                      $rba_IoExtFscHlfBr_Files_h{$loFile_s}{'filename'}.'.'.
                      $rba_IoExtFscHlfBr_Files_h{$loFile_s}{'outExt'};
    my $loTemplate_s = conf_process::GetFileContent('rba_IoExtFscHlfBr', $loTplFile_s);
    my $loCfgContent_ph = $rba_IoExtFscHlfBr_Files_h{$loFile_s}{'genFct'}->($loGeneral_ph, $loCfg_ph, $loDiag_ph, $loTac_ph, $loReport_ph);
    if (defined $loCfgContent_ph)
    {
      foreach my $loTplTag_s (sort keys %{$loCfgContent_ph})
      {
        $loTemplate_s =~ s~</$loTplTag_s/>~$loCfgContent_ph->{$loTplTag_s}~g;
      }
    }
    conf_process::GenerateFile($loOutFile_s, $loTemplate_s);
  }
  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Configuration files generated successfully");

  # Write report
  my $loTemplate_s = conf_process::GetFileContent('rba_IoExtFscHlfBr', $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Report.rt');
  foreach my $loTplTag_s (sort keys %{$loReport_ph})
  {
    $loTemplate_s =~ s~</$loTplTag_s/>~$loReport_ph->{$loTplTag_s}~g;
  }
  conf_process::GenerateFile($loDir_h{'c'}.'rba_IoExtFscHlfBr_Report.txt', $loTemplate_s);
}

sub GenerateEmpty
{
  # Function parameters
  my %loDir_h;
  my $loEcuc_ph           = $_[0];
  $loDir_h{'scripts'}     = $_[1];
  $loDir_h{'c'}           = $_[2][0];
  $loDir_h{'h'}           = $_[2][1];
  my $loReport_ph         = $_[3];

  # Require all used units to have access to their public functions
  require $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Library_ext.pm';

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GenerateEmpty");

  foreach my $loFile_s (sort keys %rba_IoExtFscHlfBr_Files_h)
  {
    my $loOutFile_s = $loDir_h{$rba_IoExtFscHlfBr_Files_h{$loFile_s}{'outExt'}}.
                      $rba_IoExtFscHlfBr_Files_h{$loFile_s}{'filename'}.'.'.
                      $rba_IoExtFscHlfBr_Files_h{$loFile_s}{'outExt'};
    my $loContent_s = << "EOF";
/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/

/* rba_IoExtFscHlfBr not used                                                                                       */

EOF
    conf_process::GenerateFile($loOutFile_s, $loContent_s);
  }
  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "No configuration, empty configuration files written.");
  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "No configuration.");

  # Write report
  my $loTemplate_s = conf_process::GetFileContent('rba_IoExtFscHlfBr', $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Report.rt');
  foreach my $loTplTag_s (sort keys %{$loReport_ph})
  {
    $loTemplate_s =~ s~</$loTplTag_s/>~$loReport_ph->{$loTplTag_s}~g;
  }
  conf_process::GenerateFile($loDir_h{'c'}.'rba_IoExtFscHlfBr_Report.txt', $loTemplate_s);
}

sub GenerateCfgC
{
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GenerateCfgC");

  return undef;
}

sub GenerateCfgH
{
  my %loCfgSections_h;
  # Function parameters
  my $loGeneral_ph           = $_[0];
  my $loCfg_ph               = $_[1];
  my $loDiag_ph              = $_[2];
  my $loTac_ph               = $_[3];
  my $loReport_ph            = $_[4];
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GenerateCfgH");

  my %loGeneralDefines_h = ('_type' => 'Define');
  # Reformatting of general configuration section into define format
  foreach my $loGeneralItem_s (sort keys %{$loGeneral_ph})
  {
    # Specification of prefix
    my $loDefineName_s = 'RBA_IOEXTFSCHLFBR_CFG_';
    # Defines are in upper case - add underscores for better readability in case
    # of camel case e.g: DevErrorDetect --> DEV_ERROR_DETECT
    while ($loGeneralItem_s =~ m/([A-Z][a-z]+)/g)
    {
      $loDefineName_s .= uc($1).'_';
    }
    # Remove trailing underscore and store value as well as name to define hash
    $loDefineName_s =~ s/_$//;
    $loGeneralDefines_h{$loDefineName_s} = $loGeneral_ph->{$loGeneralItem_s};
  }

  # Print all defines to specified configuration section
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_GENERAL'} = GenerateElement(\%loGeneralDefines_h);

  my %loCfgSet2SignalMap_h = rba_IoExtFscHlfBr_Library::GetCfgSet2SignalMap($loCfg_ph);

  my %loSigIdxDefines_h = ('_type' => 'Define');
  # Signal names must be unique over, generate unique ids
  my $loHlfBrSignalIdx_s = 0;
  foreach my $loUniqueHlfBrSignal_s (sort keys %loCfgSet2SignalMap_h)
  {
    # Specification of prefix
    my $loHlfBrSignaIdentifier_s = 'rba_IoExtFscHlfBrConf_rba_IoExtFscHlfBr_SignalHlfBr_'.$loUniqueHlfBrSignal_s;
    # Store pre-formatted define and value
    $loSigIdxDefines_h{$loHlfBrSignaIdentifier_s} = $loHlfBrSignalIdx_s++;
  }

  # Print all defines to specified configuration section
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_SIGNALS'} = GenerateElement(\%loSigIdxDefines_h);
  # Generate define for number of signals over all post build configuration sets
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_NUMSIGNALS'} = GenerateElement({'_type' => 'Define',
                                                                      'RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR' => $loHlfBrSignalIdx_s});

  return \%loCfgSections_h;
}

sub GeneratePbCfgC
{
  my %loCfgSections_h;
  # Function parameters
  my $loGeneral_ph           = $_[0];
  my $loCfg_ph               = $_[1];
  my $loDiag_ph              = $_[2];
  my $loTac_ph               = $_[3];
  my $loReport_ph            = $_[4];
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GeneratePbCfgC");

  # Initialize variables
  my @loPbConfig_a;
  my %loPwmCbks_h;
  my %loDiagCbks_h;

  my %loCfgSet2SignalMap_h = rba_IoExtFscHlfBr_Library::GetCfgSet2SignalMap($loCfg_ph);

  my $loResShared_ph = rba_IoExtFscHlfBr_Library::ValidateResourceShared($loCfg_ph);

  # Check each post build config set
  foreach my $loCfgSet_s (sort keys %{$loCfg_ph})
  {
    # Initialize variables
    my @loPbSigMap_a;
    my @loPbSigInfo_a;
    my @loHalfBridge_a;
    my $loHlfBrIdx_s = 0;

    # Get post build suffix of current configuration set
    my $loCfg_s = rba_IoExtFscHlfBr_Library::GetPbSuffix($loCfgSet_s);

    #my $loSignalNum_s = scalar keys %{$loCfg_ph->{$loCfgSet_s}{'SignalHlfBr'}};
    push @loPbConfig_a, {'_type'   => 'Struct',
                         '_values' => ['&rba_IoExtFscHlfBr_PbSigInfo'.$loCfg_s.'_cast[0]',
                                       '&rba_IoExtFscHlfBr_HalfBridges'.$loCfg_s.'_cast[0]',
                                       '&rba_IoExtFscHlfBr_PbSigMap'.$loCfg_s.'_cau16[0]',
                                       'RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR'.uc($loCfg_s)]};

    # Generation of post build specific mapping tables
    my $loHlfBrSignals_ph = $loCfg_ph->{$loCfgSet_s}{'SignalHlfBr'};
    foreach my $loHlfBrSignal_s (sort keys %loCfgSet2SignalMap_h)
    {
      # Check if signal is used in current configuration set
      if ((exists $loHlfBrSignals_ph->{$loHlfBrSignal_s}) && (defined $loHlfBrSignals_ph->{$loHlfBrSignal_s}))
      {
        push @loPbSigMap_a, 'rba_IoExtFscHlfBr_SignalHlfBr_'.$loHlfBrSignal_s.$loCfg_s;
      }
      else
      {
        push @loPbSigMap_a, 'rba_IoExtFscHlfBr_SignalHlfBrInvalid';
      }
    }

    # Generate post build signal mapping tables
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PBSIGNALMAP'} .= "static const uint16 rba_IoExtFscHlfBr_PbSigMap".$loCfg_s."_cau16[RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR] =\n".
                                                         "{\n";
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PBSIGNALMAP'} .= GenerateElement(\@loPbSigMap_a);
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PBSIGNALMAP'} .= "\n};\n\n";


    # Extract signal information for each half bridge signal
    foreach my $loHlfBrSignal_s (sort keys %{$loHlfBrSignals_ph})
    {
      # Get reference to current HlfBr bundle signal
      my $loHlfBrSignal_ph = $loHlfBrSignals_ph->{$loHlfBrSignal_s};

      # Get mode and number of half bridges allocated to this signal
      my $loHlfBrMode_s = $loHlfBrSignal_ph->{'Mode'};
      my $loHlfBrCnt_s = scalar @{$loHlfBrSignal_ph->{'HalfBridge'}};

      # Check if configured mode is supported by microcode and set mode dependent attributes
      my %loHlfBrMode_h =
      (
        #'HlfBr'   => {'numHlfBr' => 1},
        'HBr'     => {'numHlfBr' => 2},
        'BLDC'    => {'numHlfBr' => 3}
      );
      if (!(exists $loHlfBrMode_h{$loHlfBrMode_s}) ||
          (exists $loHlfBrMode_h{$loHlfBrMode_s} && ($loHlfBrCnt_s != $loHlfBrMode_h{$loHlfBrMode_s}{'numHlfBr'})))
      {
        rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                          $loHlfBrSignal_s,
                                          'HlfBr mode not supported or number of half bridges not correct for this mode.');
      }

      # Get values from configuration
      my $loPeriodInit_s = $loHlfBrSignal_ph->{'InitPeriod'};

      my $loTestPulseActive_s = $loHlfBrSignal_ph->{'DiagTestPulseDurActive'};
      my $loTestPulseIdle_s = $loHlfBrSignal_ph->{'DiagTestPulseDurIdle'};

      my $loNumHlfBr_s = scalar @{$loHlfBrSignal_ph->{'HalfBridge'}};

      foreach my $loHlfBr_ph (@{$loHlfBrSignal_ph->{'HalfBridge'}})
      {
        # Get name of current half bridge
        my $loHlfBr_s = $loHlfBr_ph->{'HlfBrName'};

        # Get diagnosis information to verify test pulse length
        # Get name of selected diagnosis data set
        my $loDiagSet_s;
        # Diagnosis data set shall be selected either on HlfBr signal bundle level or on half bridge level (XOR)
        # Diagnosis data set selected on HlfBr signal bundle level
        if ((!((exists $loHlfBr_ph->{'HalfBridgeSelDiag'}) && (defined $loHlfBr_ph->{'HalfBridgeSelDiag'}))) &&
            ((exists $loHlfBrSignal_ph->{'SignalHlfBrSelDiag'}) && (defined $loHlfBrSignal_ph->{'SignalHlfBrSelDiag'})))
        {
          $loDiagSet_s = $loHlfBrSignal_ph->{'SignalHlfBrSelDiag'};
        }
        # Diagnosis data set selected on half bridge level
        elsif (((exists $loHlfBr_ph->{'HalfBridgeSelDiag'}) && (defined $loHlfBr_ph->{'HalfBridgeSelDiag'})) &&
            (!((exists $loHlfBrSignal_ph->{'SignalHlfBrSelDiag'}) && (defined $loHlfBrSignal_ph->{'SignalHlfBrSelDiag'}))))
        {
          $loDiagSet_s = $loHlfBr_ph->{'HalfBridgeSelDiag'};
        }
        # Diagnosis data selection missing or diagnosis data selection available on more than one level
        else
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Selection of diagnosis data set missing OR',
                                            'diagnosis data set selected on HlfBr signal AND half bridge level');
        }

        # Check if diagnosis data set is available
        if ((!(exists $loDiag_ph->{$loDiagSet_s})) || (!(defined $loDiag_ph->{$loDiagSet_s})))
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Selected diagnosis data set "'.$loDiagSet_s.'" used by ',
                                            'half bridge "'.$loHlfBr_s.'" does not exist');
        }

        # Get reference to diagnosis and test actuation data set used by this half bridge
        my $loDiagSet_ph = $loDiag_ph->{$loDiagSet_s};

        # Get name of selected test actuation data set
        my $loTacSet_s;
        # Test actuation data set shall be selected either on HlfBr signal bundle level or on half bridge level (XOR)
        # Test actuation data set selected on HlfBr signal bundle level
        if (!((exists $loHlfBr_ph->{'HalfBridgeSelTac'}) && (defined $loHlfBr_ph->{'HalfBridgeSelTac'})) &&
            (exists $loHlfBrSignal_ph->{'SignalHlfBrSelTac'}) && (defined $loHlfBrSignal_ph->{'SignalHlfBrSelTac'}))
        {
          $loTacSet_s = $loHlfBrSignal_ph->{'SignalHlfBrSelTac'};
        }
        # Test actuation data set selected on half bridge level
        elsif (((exists $loHlfBr_ph->{'HalfBridgeSelTac'}) && (defined $loHlfBr_ph->{'HalfBridgeSelTac'})) &&
            !(exists $loHlfBrSignal_ph->{'SignalHlfBrSelTac'}) && (defined $loHlfBrSignal_ph->{'SignalHlfBrSelTac'}))
        {
          $loTacSet_s = $loHlfBr_ph->{'HalfBridgeSelTac'};
        }
        # Test actuation data selection missing or Test actuation data selection available on more than one level
        else
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Selection of Test actuation data set missing OR',
                                            'Test actuation data set selected on HlfBr signal AND half bridge level');
        }

        # Check if Test actuation data set is available
        if ((!(exists $loTac_ph->{$loTacSet_s})) || (!(defined $loTac_ph->{$loTacSet_s})))
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Selected Test actuation data set "'.$loTacSet_s.'" used by ',
                                            'half bridge "'.$loHlfBr_s.'" does not exist');
        }

        # Get reference to Test actuation and test actuation data set used by this half bridge
        my $loTacSet_ph = $loTac_ph->{$loTacSet_s};

        # Determine maximum test actuation time
        my $loMaxTacTim_s = 0;
        foreach my $loTacPara_s ('TacSetSCBatRiseTimMin', 'TacSetSCGndRiseTimMin')
        {
          if ($loMaxTacTim_s < $loTacSet_ph->{$loTacPara_s})
          {
            $loMaxTacTim_s = $loTacSet_ph->{$loTacPara_s};
          }
        }

        # Get duration of failure detection sequence (configurable parts) uCode runtime is no problem compared to spi
        my $loFailureDetectDur_s = $loDiagSet_ph->{'DiagSetAdDiagSettle'} +
                                   $loDiagSet_ph->{'HS'}{'DiagSetAdFdbkDsblWin'} +
                                   $loTacSet_ph->{'TacSetSCLoadRiseTimMin'} +
                                   $loMaxTacTim_s;

        # Convert testpulse idle time from us to ns for compare
        if ((1000 * $loTestPulseIdle_s) < $loFailureDetectDur_s)
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Test pulse duration(s) to short compared to diagnosis time.',
                                            'Verifiy "TestPulseDurActive", "TestPulseDurIdle", "DiagSetAdDiagSettle",',
                                            '"DiagSetAdFdbkDsblWin", "TacSetSCGndRiseTimMin",',
                                            '"TacSetSCBatRiseTimMin", "TacSetSCLoadRiseTimMin"');
        }
      }

      push @loPbSigInfo_a, {'_type'   => 'Struct',
                            '_values' => [$loPeriodInit_s,
                                          $loTestPulseActive_s,
                                          $loTestPulseIdle_s,
                                          $loHlfBrIdx_s,
                                          $loNumHlfBr_s]};

      # Go over the half-bridges related to this half bridge bundle
      foreach my $loHlfBr_ph (@{$loHlfBrSignal_ph->{'HalfBridge'}})
      {
        # Get name of current half bridge
        my $loHlfBr_s = $loHlfBr_ph->{'HlfBrName'};

        # Get DeviceChannelSequencer to which this half bridge is assigned
        my $loHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s};

        # Extract channel information
        my $loHlfBrCh_s = $1 if ($loHlfBrDevChSeq_s =~ m/^DEV\d+(CH\d+)SEQ\d+/);
        # Extract sequencer information
        my $loHlfBrSeq_s = $1 if ($loHlfBrDevChSeq_s =~ m/^DEV\d+CH\d+(SEQ\d+)/);

        # Get values from configuration
        my $loDutyIn_s = $loHlfBr_ph->{'InitDutyCycle'};
        my $loDutyDH_s = $loHlfBr_ph->{'InitDHDutyCycle'};
        my $loDeadTim_s = $loHlfBr_ph->{'HalfBridgeDrvDeadTim'};
        my $loMcuPwmPrefix_s = 'rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_rba_IoExtFscHlfBr_'.$loHlfBrSignal_s;

        # Generate rba_IoMcuPwm names with respecting shared pin usage
        my $loMcuPwmIn_s = '_In';
        if ($loResShared_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{'HwConfSignalStart'} != 1)
        {
          $loMcuPwmIn_s = '_'.$loHlfBr_s.$loMcuPwmIn_s;
        }

        my $loMcuPwmDH_s = '_DH';
        my $loMethodIdDH_s = '';
        my $loActuationCbkDH_s = '';
        # Check if pin or spi is used
        if ((exists $loHlfBr_ph->{'PortDH'}) &&
            (defined $loHlfBr_ph->{'PortDH'}))
        {
          # Pin
          # Generate rba_IoMcuPwm names with respecting shared pin usage
          if ($loResShared_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{'HwConfSignalEnable'} != 1)
          {
            $loMcuPwmDH_s = '_'.$loHlfBr_s.$loMcuPwmDH_s;
          }
          $loMethodIdDH_s = 'RBA_IOEXTFSCSRV_METHODID_INVALID';
          $loActuationCbkDH_s = 'NULL_PTR';
        }
        else
        {
          # SPI
          $loMcuPwmDH_s = '_'.$loHlfBr_s.$loMcuPwmDH_s;
          $loPwmCbks_h{$loHlfBrIdx_s} = $loHlfBrIdx_s;
          $loMethodIdDH_s = 'RBA_IOEXTFSCSRV_METHODID_FSCHLFBR_'.$loHlfBrDevChSeq_s.'_SETCTRLREG';
          $loActuationCbkDH_s = '&rba_IoExtFscHlfBr_Actuation_CallbackWrapper_'.$loHlfBrIdx_s;
        }

        # Calculate half bridge specific correction factor for pwm duty cycle due to driver dead time
        # ((DeadTim [ns] * 0x8000 [100%]) / 1000 )
        my $loPwmDutyCorr_s = int((($loDeadTim_s * 0x8000) / 1000));

        # Correction of initial duty cycle
        my $loInitDutyInCorFac_s = int($loPwmDutyCorr_s / $loPeriodInit_s);
        my $loInitDutyInCorPwm_s = $loDutyIn_s + $loInitDutyInCorFac_s;

        if ($loInitDutyInCorPwm_s > 0x8000)
        {
          $loInitDutyInCorPwm_s = 0x8000;
        }
        elsif ($loDutyIn_s < $loInitDutyInCorFac_s)
        {
          $loInitDutyInCorPwm_s = 0;
        }

        my $loInitDutyDHCorPwm_s = $loDutyDH_s + $loInitDutyInCorFac_s;
        if ($loInitDutyDHCorPwm_s > 0x8000)
        {
          $loInitDutyDHCorPwm_s = 0x8000;
        }
        elsif ($loDutyDH_s < $loInitDutyInCorFac_s)
        {
          $loInitDutyDHCorPwm_s = 0;
        }

        # Add information to array which will be used for code generation
        push @loHalfBridge_a, {'_type'   => 'Struct',
                               '_values' => ['&rba_IoExtFscHlfBr_Proc_CallbackWrapper_'.$loHlfBrIdx_s,
                                             $loActuationCbkDH_s,
                                             $loPwmDutyCorr_s,
                                             'RBA_IOEXTFSCSRV_METHODID_FSCHLFBR_'.$loHlfBrDevChSeq_s.'_DIAG',
                                             $loMethodIdDH_s,
                                             $loMcuPwmPrefix_s.$loMcuPwmIn_s,
                                             $loMcuPwmPrefix_s.$loMcuPwmDH_s,
                                             $loInitDutyInCorPwm_s,
                                             $loInitDutyDHCorPwm_s,
                                             'RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_'.$loHlfBrSeq_s.'_'.$loHlfBrCh_s,
                                             'RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_'.$loHlfBrSeq_s.'_'.$loHlfBrCh_s]};

        # Add idx to diagnosis callback hash
        $loDiagCbks_h{$loHlfBrIdx_s} = $loHlfBrIdx_s;
        # Increment HlfBr index
        $loHlfBrIdx_s++;
      }
    }

    # Generate half bridge information of current cfg set
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_HLFBRSIGNAL'} .= "static const rba_IoExtFscHlfBr_xHalfBridge_tst rba_IoExtFscHlfBr_HalfBridges".
                                                          $loCfg_s."_cast[RBA_IOEXTFSCHLFBR_NUM_HLFBR".uc($loCfg_s)."] =\n".
                                                          "{\n";
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_HLFBRSIGNAL'} .= GenerateElement(\@loHalfBridge_a);
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_HLFBRSIGNAL'} .= "\n};\n\n";

    # Generate post build signal information tables
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PBSIGNALINFO'} .= "static const rba_IoExtFscHlfBr_xHlfBrSignal_tst rba_IoExtFscHlfBr_PbSigInfo".
                                                          $loCfg_s."_cast[RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR".uc($loCfg_s)."] =\n".
                                                         "{\n";
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PBSIGNALINFO'} .= GenerateElement(\@loPbSigInfo_a);
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PBSIGNALINFO'} .= "\n};\n\n";

    # Generate prototype for configuration set identifiers
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_IDX_PBCFG'} .= 'const rba_IoExtFscHlfBr_ConfigType rba_IoExtFscHlfBr_ConfigSet'.
                                                       $loCfg_s.' = '.((scalar @loPbConfig_a) - 1).";\n";
  }

  # Generate post build configuration structure
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PBDATA'} = GenerateElement(\@loPbConfig_a);

  # Generate callback routines for each half bridge
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_DIAG_CBK'} = '';
  foreach my $loHlfBrCbk_s (sort keys %loDiagCbks_h)
  {
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_DIAG_CBK'} .= "void rba_IoExtFscHlfBr_Proc_CallbackWrapper_".$loHlfBrCbk_s."(void)\n".
                                                      "{\n".
                                                      "    rba_IoExtFscHlfBr_ProcCbk(".$loHlfBrCbk_s.");\n".
                                                      "}\n\n";
  }


  # Generate callback routines for Pwm and actuation if necessary
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PWM_CBK'} = '';
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_ACTUATION_CBK'} = '';
  foreach my $loHlfBrPwmCbk_s (sort keys %loPwmCbks_h)
  {
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PWM_CBK'} .= "void rba_IoExtFscHlfBr_Pwm_CallbackWrapper_".$loHlfBrPwmCbk_s."(void)\n".
                                                     "{\n".
                                                     "    rba_IoExtFscHlfBr_PwmCbk(".$loHlfBrPwmCbk_s.");\n".
                                                     "}\n\n";

    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_ACTUATION_CBK'} .= "void rba_IoExtFscHlfBr_Actuation_CallbackWrapper_".$loHlfBrPwmCbk_s."(void)\n".
                                                           "{\n".
                                                           "    rba_IoExtFscHlfBr_ActuationCbk(".$loHlfBrPwmCbk_s.");\n".
                                                           "}\n\n";
  }

  return \%loCfgSections_h;
}

sub GeneratePbCfgH
{
  my %loCfgSections_h;
  # Function parameters
  my $loGeneral_ph           = $_[0];
  my $loCfg_ph               = $_[1];
  my $loDiag_ph              = $_[2];
  my $loTac_ph               = $_[3];
  my $loReport_ph            = $_[4];
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GeneratePbCfgH");

  my %loDefines_h = ('_type' => 'Define');
  # Define prefix for defines which specify the number of a configuration item
  my $loDefinePrefix_s = 'RBA_IOEXTFSCHLFBR_CFG_NUM_';

  # Get and store number of configuration sets
  $loDefines_h{$loDefinePrefix_s.'PBCFG'} = (scalar keys %{$loCfg_ph}) . 'u';

  # Generate well formatted c code
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_NUM_MISC'} = GenerateElement(\%loDefines_h);

  my %loSignalPbDefines_h = ('_type' => 'Define');
  my %loSignalHlfBrNumDefines_h = ('_type' => 'Define');
  my %loHlfBrNumDefines_h = ('_type' => 'Define');

  # Max number of signals and half bridges
  my $loSigHlfBrMax_s = 0;
  my $loHlfBrMaxPerSig_s = 0;
  my $loHlfBrMax_s = 0;

  my $loExtLibTimeout_s = 0;

  # Init variable for Pwm callbacks
  my %loPwmCbks_h;
  # Init variable for diag callbacks
  my %loDiagCbks_h;

  # Check each post build config set
  foreach my $loCfgSet_s (sort keys %{$loCfg_ph})
  {
    # Initialize variables
    my $loHlfBrIdx_s = 0;

    # Get post build suffix of current configuration set
    my $loCfg_s = rba_IoExtFscHlfBr_Library::GetPbSuffix($loCfgSet_s);

    # Process all HlfBr signal bundles and extract signals
    my $loHlfBrSignals_ph = $loCfg_ph->{$loCfgSet_s}{'SignalHlfBr'};

    # Provide define for number of signals per configuration set
    my $loSigHlfBrNum_s = scalar keys %{$loHlfBrSignals_ph};
    $loSignalHlfBrNumDefines_h{'RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR'.uc($loCfg_s)} = $loSigHlfBrNum_s;

    # Check if number of signals in current config set is greater than actual max
    if ($loSigHlfBrNum_s > $loSigHlfBrMax_s)
    {
      $loSigHlfBrMax_s = $loSigHlfBrNum_s;
    }

    # Initialize signal index counter for current config set
    my $loHlfBrSignalPbIdx_s = 0;
    foreach my $loHlfBrSignal_s (sort keys %{$loHlfBrSignals_ph})
    {
      # Get reference to current HlfBr bundle signal
      my $loHlfBrSignal_ph = $loHlfBrSignals_ph->{$loHlfBrSignal_s};

      my $loHlfBrNum_s = scalar @{$loHlfBrSignals_ph->{$loHlfBrSignal_s}{'HalfBridge'}};

      # Go over the half-bridges related to this half bridge bundle
      foreach my $loHlfBr_ph (@{$loHlfBrSignal_ph->{'HalfBridge'}})
      {
        # Get name of current half bridge
        my $loHlfBr_s = $loHlfBr_ph->{'HlfBrName'};

        # Check if pin or spi is used
        if ((!exists $loHlfBr_ph->{'PortDH'}) ||
            (!defined $loHlfBr_ph->{'PortDH'}))
        {
          $loPwmCbks_h{$loHlfBrIdx_s} = $loHlfBrIdx_s;
        }

        # Add idx to diagnosis callback hash
        $loDiagCbks_h{$loHlfBrIdx_s} = $loHlfBrIdx_s;

        $loHlfBrIdx_s++;
      }

      my $loTestPulseActive_s = $loHlfBrSignal_ph->{'DiagTestPulseDurActive'};
      my $loTestPulseIdle_s = $loHlfBrSignal_ph->{'DiagTestPulseDurIdle'};

      my $loTpSum_s = $loTestPulseActive_s + $loTestPulseIdle_s;
      if ((2 * $loTpSum_s * $loHlfBrNum_s) > $loExtLibTimeout_s)
      {
        $loExtLibTimeout_s = 2 * $loTpSum_s * $loHlfBrNum_s;
      }

      # Check if number of half bridges in current config set / signal is greater than actual max
      if ($loHlfBrNum_s > $loHlfBrMaxPerSig_s)
      {
        $loHlfBrMaxPerSig_s = $loHlfBrNum_s;
      }

      # Generate post build local signal index
      $loSignalPbDefines_h{'rba_IoExtFscHlfBr_SignalHlfBr_'.$loHlfBrSignal_s.$loCfg_s} = $loHlfBrSignalPbIdx_s;
      $loHlfBrSignalPbIdx_s++;
    }
    # Provide define for number of half bridges per configuration set
    $loHlfBrNumDefines_h{'RBA_IOEXTFSCHLFBR_NUM_HLFBR'.uc($loCfg_s)} = $loHlfBrIdx_s;

    if ($loHlfBrMax_s < $loHlfBrIdx_s)
    {
      $loHlfBrMax_s = $loHlfBrIdx_s;
    }

    # Generate prototype for configuration set identifiers
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_IDX_PBCFG'} .= 'extern const rba_IoExtFscHlfBr_ConfigType rba_IoExtFscHlfBr_ConfigSet'.$loCfg_s.";\n";
  }

  my $loPwmIdInitDefine_s = '{0, 0'.', 0'x(($loHlfBrMaxPerSig_s - 1) * 2).'}';

  # Generate well formatted c code
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_IDX_PBSIGNAL'} = GenerateElement(\%loSignalPbDefines_h);
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR'} = GenerateElement(\%loSignalHlfBrNumDefines_h);
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_NUM_HLFBR'} = GenerateElement(\%loHlfBrNumDefines_h);
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_MAX_MISC'} = GenerateElement({'_type' => 'Define',
                                                                    'RBA_IOEXTFSCHLFBR_MAX_SIGHLFBR' => $loSigHlfBrMax_s,
                                                                    'RBA_IOEXTFSCHLFBR_MAX_HLFBR' => $loHlfBrMax_s,
                                                                    'RBA_IOEXTFSCHLFBR_MAX_HLFBRPERSIG' => $loHlfBrMaxPerSig_s,
                                                                    'RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG' => ($loHlfBrMaxPerSig_s * 2),
                                                                    'RBA_IOEXTFSCHLFBR_PWMARRAY_INIT' => $loPwmIdInitDefine_s,
                                                                    'RBA_IOEXTFSCHLFBR_EXTLIB_TIMEOUT' => $loExtLibTimeout_s});

  # Generate callback routines for each half bridge
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_DIAG_CBK'} = '';
  foreach my $loHlfBrCbk_s (keys %loDiagCbks_h)
  {
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_DIAG_CBK'} .= "void rba_IoExtFscHlfBr_Proc_CallbackWrapper_".$loHlfBrCbk_s."(void);\n\n";
  }

  # Generate callback routines for Pwm if necessary
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PWM_CBK'} = '';
  $loCfgSections_h{'RBA_IOEXTFSCHLFBR_ACTUATION_CBK'} = '';
  foreach my $loHlfBrPwmCbk_s (keys %loPwmCbks_h)
  {
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_PWM_CBK'} .= "void rba_IoExtFscHlfBr_Pwm_CallbackWrapper_".$loHlfBrPwmCbk_s."(void);\n\n";
    $loCfgSections_h{'RBA_IOEXTFSCHLFBR_ACTUATION_CBK'} .= "void rba_IoExtFscHlfBr_Actuation_CallbackWrapper_".$loHlfBrPwmCbk_s."(void);\n\n";
  }

  return \%loCfgSections_h;
}

sub GenerateElement
{
  # Function parameters
  my $loElement_p   = $_[0];
  my $loIndentLevel_s    = $_[1];

  # Initialize return string
  my $loGenElement_s = '';

  # Check if indent parameter is available, otherwise set to start value
  $loIndentLevel_s = 0 if (!(defined $loIndentLevel_s));

  if (ref $loElement_p eq 'HASH')
  {
    if ($loElement_p->{'_type'} eq 'Define')
    {
      delete $loElement_p->{'_type'};
      $loGenElement_s .= GenerateDefines($loElement_p, $loIndentLevel_s);
    }
    elsif (($loElement_p->{'_type'} eq 'Struct'))
    {
      delete $loElement_p->{'_type'};
      $loGenElement_s .= '    'x($loIndentLevel_s)."{\n" if ($loIndentLevel_s != 0);
      foreach my $loSubElement_p (@{$loElement_p->{'_values'}})
      {
        $loGenElement_s .= GenerateElement($loSubElement_p, $loIndentLevel_s + 1);
        if (ref $loSubElement_p eq 'ARRAY' || ref $loSubElement_p eq 'HASH')
        {
          $loGenElement_s .= ",\n";
        }
        else
        {
          $loGenElement_s =~ s/\n$/,\n/;
        }
      }
      $loGenElement_s =~ s/,\n$/\n/;
      $loGenElement_s .= '    'x($loIndentLevel_s)."}\n" if ($loIndentLevel_s != 0);
    }
  }
  elsif (ref $loElement_p eq 'ARRAY')
  {
    $loGenElement_s .= '    'x($loIndentLevel_s)."{\n" if ($loIndentLevel_s != 0);
    foreach my $loSubElement_p (@{$loElement_p})
    {
      $loGenElement_s .= GenerateElement($loSubElement_p, $loIndentLevel_s + 1);
      $loGenElement_s =~ s/\n$/,\n/;
    }
    $loGenElement_s =~ s/,\n$//;
    $loGenElement_s .= '    'x($loIndentLevel_s)."}\n" if ($loIndentLevel_s != 0);
  }
  else
  {
    $loGenElement_s .= '    'x($loIndentLevel_s).$loElement_p."\n";
  }
  return $loGenElement_s;
}

sub GenerateStruct
{
  # Function parameters
  my $loDefineName_s      = $_[0];
  my $loDefineValue_s     = $_[1];
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GenerateStruct");
}

sub GenerateArray
{
  # Function parameters
  my $loDefineName_s      = $_[0];
  my $loDefineValue_s     = $_[1];
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GenerateArray");
}

sub GenerateEnum
{
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GenerateEnum");
}

sub GenerateDefine
{
  # Function parameters
  my $loDefineName_s      = $_[0];
  my $loDefineValue_s     = $_[1];
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GenerateDefine");

  my $loDefine_s = '#define '.$loDefineName_s;
  $loDefine_s .= ' '.$loDefineValue_s if (defined $loDefineValue_s);
  $loDefine_s .= "\n";

  return $loDefine_s;
}

sub GenerateDefines
{
  # Function parameters
  my $loDefines_ph      = $_[0];
  my $loMaxDefineLen_s  = 0;

  my $loDefines_s = '';

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Generate::GenerateDefines");

  foreach my $loDefineName_s (sort keys %{$loDefines_ph})
  {
    if ($loMaxDefineLen_s < length('#define '.$loDefineName_s))
    {
      $loMaxDefineLen_s = length('#define '.$loDefineName_s);
    }
  }

  foreach my $loDefineName_s (sort keys %{$loDefines_ph})
  {
    if (defined $loDefines_ph->{$loDefineName_s})
    {
      $loDefines_s .= rba_IoExtFscHlfBr_Library::AlignText('#define '.$loDefineName_s,
                                                           $loDefines_ph->{$loDefineName_s}."\n",
                                                           $loMaxDefineLen_s + 3)
    }
    else
    {
      $loDefines_s .= '#define '.$loDefineName_s."\n";
    }
  }

  return $loDefines_s;
}


#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
  return(1);
}

