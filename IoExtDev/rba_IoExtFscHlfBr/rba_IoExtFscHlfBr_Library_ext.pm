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

package rba_IoExtFscHlfBr_Library;

use strict;
use warnings;

use constant DEBUG => 0;

sub GetGeneralSettings
{
  # Function parameters
  my $loEcuc_ph = $_[0];
  my $loReport_ph = $_[1];

  # Return value definition
  my %return_h;

  # Internal hash used for parameter check
  my %loParaCheck_h =
  (
    #                parameter name     default       true        false
    'boolean'  => {
                    'DevErrorDetect' => ['STD_ON',    'STD_ON',   'STD_OFF'],
                    'DiagApi'        => ['STD_ON',    'STD_ON',   'STD_OFF'],
                    'VersionInfoApi' => ['STD_ON',    'STD_ON',   'STD_OFF']
                  },
  );

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Library::GetGeneralSettings");

  # Check boolean parameters according to paramdef, set default value as s documented in paramdef
  foreach my $loPara_s (keys %{$loParaCheck_h{'boolean'}})
  {
    # Set default value
    $return_h{$loPara_s} = $loParaCheck_h{'boolean'}{$loPara_s}[0];

    if ($loEcuc_ph->{'rba_IoExtFscHlfBr_General'}{'rba_IoExtFscHlfBr_'.$loPara_s}{'content'} eq 'true' ||
        $loEcuc_ph->{'rba_IoExtFscHlfBr_General'}{'rba_IoExtFscHlfBr_'.$loPara_s}{'content'} eq '1'
       )
    {
      # Set true value
      $return_h{$loPara_s} = $loParaCheck_h{'boolean'}{$loPara_s}[1];
    }
    elsif ($loEcuc_ph->{'rba_IoExtFscHlfBr_General'}{'rba_IoExtFscHlfBr_'.$loPara_s}{'content'} eq 'false' ||
           $loEcuc_ph->{'rba_IoExtFscHlfBr_General'}{'rba_IoExtFscHlfBr_'.$loPara_s}{'content'} eq '0'
          )
    {
      # Set false value
      $return_h{$loPara_s} = $loParaCheck_h{'boolean'}{$loPara_s}[2];
    }
  }
  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Checked general section of configuration successfully");

  return \%return_h;
}

sub GetDiagSettings
{
  # Function parameters
  my $loEcuc_ph = $_[0];
  my $loReport_ph = $_[1];

  # Return value definition
  my %return_h;

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Library::GetDiagSettings");

  # Check and get values for all configured diagnosis data sets
  foreach my $loDiagSet_ph (@{$loEcuc_ph->{'rba_IoExtFscHlfBr_Diag'}{'rba_IoExtFscHlfBr_DiagSet'}})
  {
    # Get the name of the diagnosis data set - existence validation is done by BCT
    my $loDiagSetName_s = $loDiagSet_ph->{'rba_IoExtFscHlfBr_DiagSet__KEY'}{'content'};

    # Check and save all parameters (mandatory) for valid values
    my %loParaCheck_h =
    (
      # Enum values
      # parameter name                    enum values
      'DiagSetRefVolt' => {'type'      => 'enum',
                           'values'    => ['VBatt',    'VBoost',   'Drain_HS']},
      'DiagSetResCond' => {'type'      => 'enum',
                           'values'    => ['state',    'errorinfo']},
      # Containers
      # container name
      'DiagSetAd'      => {'type'     => 'container'},
      'DiagSetBd'      => {'type'     => 'container'}
    );
    # Call actual check function
    GetCfgContainer($loDiagSet_ph, 'DiagSet', \%loParaCheck_h, \%{$return_h{$loDiagSetName_s}});

    # Check sub containers
    # Auto diagnosis settings
    my $loAdDiagSet_ph = $loDiagSet_ph->{'rba_IoExtFscHlfBr_DiagSetAd'};

    my %loAdCheck_h =
    (
      # Integer values
      # parameter name                         min value    max value
      'DiagSetAdDiagSettle'     => {'type'     => 'integer',
                                    'values'   => [0,           700438080]},
      # Containers
      # container name
      'DiagSetAdFdbk'           => {'type'     => 'container'},
    );
    # Call actual check function
    GetCfgContainer($loAdDiagSet_ph, 'DiagSetAd', \%loAdCheck_h, \%{$return_h{$loDiagSetName_s}});

    # Auto diagnosis feedback settings
    my $loAdDiagFdbkSet_ph = $loAdDiagSet_ph->{'rba_IoExtFscHlfBr_DiagSetAdFdbk'};

    foreach my $loAdDiagSetFdbk_ph (@{$loAdDiagFdbkSet_ph})
    {
      my $loAdDiagSetFdbkName_s = $loAdDiagSetFdbk_ph->{'rba_IoExtFscHlfBr_DiagSetAdFdbk__KEY'}{'content'};
      my %loAdFdbkCheck_h =
      (
        # Enum values
        # parameter name                        enum values
        'DiagSetAdFdbkFilterTyp'  => {'type'     => 'enum',
                                      'values'   => ['reset',    'decrease']},
        # Integer values
        # parameter name                         min value    max value
        'DiagSetAdFdbkDsblWin'    => {'type'     => 'integer',
                                      'values'   => [667,         21833]},
        'DiagSetAdFdbkFilterLen'  => {'type'     => 'integer',
                                      'values'   => [167,         10667]},
        'DiagSetAdFdbkThresVds'   => {'type'     => 'integer',
                                      'values'   => [0,           3500]}
      );
      # Call actual check function
      GetCfgContainer($loAdDiagSetFdbk_ph, 'DiagSetAdFdbk', \%loAdFdbkCheck_h, \%{$return_h{$loDiagSetName_s}{$loAdDiagSetFdbkName_s}});
    }

    # Bias diagnosis settings
    my $loBdDiagSet_ph = $loDiagSet_ph->{'rba_IoExtFscHlfBr_DiagSetBd'};

    my %loBdCheck_h =
    (
      # Integer values
      # parameter name                         min value    max value
      'DiagSetBdDiagSettle'     => {'type'     => 'integer',
                                    'values'   => [0,           3000000000]},
      # Containers
      # container name
      'DiagSetBdFdbk'           => {'type'     => 'container'},
    );

    # Call actual check function
    GetCfgContainer($loBdDiagSet_ph, 'DiagSetBd', \%loBdCheck_h, \%{$return_h{$loDiagSetName_s}});

    # Bias diagnosis feedback settings
    my $loBdDiagFdbkSet_ph = $loBdDiagSet_ph->{'rba_IoExtFscHlfBr_DiagSetBdFdbk'};

    foreach my $loBdDiagSetFdbk_ph (@{$loBdDiagFdbkSet_ph})
    {
      my $loBdDiagSetFdbkName_s = $loBdDiagSetFdbk_ph->{'rba_IoExtFscHlfBr_DiagSetBdFdbk__KEY'}{'content'};
      my %loBdFdbkCheck_h =
      (
        # Integer values
        # parameter name                         min value    max value
        'DiagSetBdFdbkThresVds'   => {'type'     => 'integer',
                                      'values'   => [0,           3500]},
        'DiagSetBdFdbkThresVsrc'  => {'type'     => 'integer',
                                      'values'   => [0,           3500]}
      );
      # Call actual check function
      GetCfgContainer($loBdDiagSetFdbk_ph, 'DiagSetBdFdbk', \%loBdFdbkCheck_h, \%{$return_h{$loDiagSetName_s}{$loBdDiagSetFdbkName_s}});
    }
  }
  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Checked diagnosis settings section of configuration successfully");

  return \%return_h;
}

sub GetTacSettings
{
  # Function parameters
  my $loEcuc_ph = $_[0];
  my $loReport_ph = $_[1];

  # Return value definition
  my %return_h;

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Library::GetTacSettings");

  # Check and get values for all configured diagnosis data sets
  foreach my $loTacSet_ph (@{$loEcuc_ph->{'rba_IoExtFscHlfBr_Diag'}{'rba_IoExtFscHlfBr_TacSet'}})
  {
    # Get the name of the diagnosis data set - existence validation is done by BCT
    my $loTacSetName_s = $loTacSet_ph->{'rba_IoExtFscHlfBr_TacSet__KEY'}{'content'};

    # Check sub containers
    # Test actuation settings for SCBat
    my $loSCBatTacSet_ph = $loTacSet_ph->{'rba_IoExtFscHlfBr_TacSetSCBat'};
    my %loSCBatCheck_h =
    (
      # Integer values
      # parameter name                             min value    max value
      'TacSetSCBatRiseTimMin'   => {'type'     => 'integer',
                                    'values'   => [0,           10000000]},
      'TacSetSCBatThresVdsHS'   => {'type'     => 'integer',
                                    'values'   => [0,           3500]},
      'TacSetSCBatThresVdsLS'   => {'type'     => 'integer',
                                    'values'   => [0,           3500]}
    );
    # Call actual check function
    GetCfgContainer($loSCBatTacSet_ph, 'TacSetSCBat', \%loSCBatCheck_h, \%{$return_h{$loTacSetName_s}});

    # Test actuation settings for SCGnd
    my $loSCGndTacSet_ph = $loTacSet_ph->{'rba_IoExtFscHlfBr_TacSetSCGnd'};
    my %loSCGndCheck_h =
    (
      # Integer values
      # parameter name                             min value    max value
      'TacSetSCGndRiseTimMin'   => {'type'     => 'integer',
                                    'values'   => [0,           10000000]},
      'TacSetSCGndThresVdsHS'   => {'type'     => 'integer',
                                    'values'   => [0,           3500]},
      'TacSetSCGndThresVdsLS'   => {'type'     => 'integer',
                                    'values'   => [0,           3500]}
    );
    # Call actual check function
    GetCfgContainer($loSCGndTacSet_ph, 'TacSetSCGnd', \%loSCGndCheck_h, \%{$return_h{$loTacSetName_s}});

    # Test actuation settings for SCOL -- section is optional
    my $loSCLoadTacSet_ph = $loTacSet_ph->{'rba_IoExtFscHlfBr_TacSetSCLoad'};
    my %loSCLoadCheck_h =
    (
      # Integer values
      # parameter name                              min value    max value
      'TacSetSCLoadRiseTimMin'   => {'type'     => 'integer',
                                     'values'   => [0,           10000000]},
      'TacSetSCLoadThresVdsHS'   => {'type'     => 'integer',
                                     'values'   => [0,           3500]},
      'TacSetSCLoadThresVdsLS'   => {'type'     => 'integer',
                                     'values'   => [0,           3500]}
    );
    # Call actual check function
    GetCfgContainer($loSCLoadTacSet_ph, 'TacSetSCLoad', \%loSCLoadCheck_h, \%{$return_h{$loTacSetName_s}});
  }
  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Checked test actuation settings section of configuration successfully");

  return \%return_h;
}

sub GetConfigSettings
{
  # Function parameters
  my $loEcuc_ph = $_[0];
  my $loReport_ph = $_[1];

  # Return value definition
  my %return_h;

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Library::GetConfigSettings");

  # Check and get values for all configured post-build data sets
  foreach my $loCfgSet_ph (@{$loEcuc_ph->{'rba_IoExtFscHlfBr_ConfigSet'}})
  {
    # Get the name of the post-build data set - existence validation is done by BCT
    my $loCfgSetName_s = $loCfgSet_ph->{'rba_IoExtFscHlfBr_ConfigSet__KEY'}{'content'};

    # Check sub containers
    # Hardware configuration
    foreach my $loHwConf_ph (@{$loCfgSet_ph->{'rba_IoExtFscHlfBr_HwConf'}})
    {
      # Check if container name matches DEVxCHySEQz
      my $loHwConfName_s = $loHwConf_ph->{'rba_IoExtFscHlfBr_HwConf__KEY'}{'content'};
      if (!($loHwConfName_s =~ m/^DEV\d+CH\d+SEQ\d+$/))
      {
        ErrMsg($loCfgSetName_s,
          undef,
          'Name "'.$loHwConfName_s.'" of hardware configuration container does not match with',
          'the expected pattern "DEVxCHySEQz" (x,y,z have to be numeric)');
      }

      # Check the signals of this hardware configuration container
      foreach my $loHwSignal_ph (@{$loHwConf_ph->{'rba_IoExtFscHlfBr_HwConfSignal'}})
      {
        # Check if container name matches HLFBRx
        my $loHwSignalName_s = $loHwSignal_ph->{'rba_IoExtFscHlfBr_HwConfSignal__KEY'}{'content'};
        if (!($loHwSignalName_s =~ m/^HLFBR\d+$/))
        {
          ErrMsg($loCfgSetName_s,
            undef,
            'Name "'.$loHwSignalName_s.'" of hardware configuration signal does not match with',
            'the expected pattern "HLFBRx" (x has to be numeric)');
        }

        # For easier access a backwards trace between sequencer and signal of sequencer is established
        $return_h{$loCfgSetName_s}{'HwConfSig2Seq'}{$loHwSignalName_s} = $loHwConfName_s;

        my %loHwSignalCheck_h =
        (
          # Enum values
          # parameter name                         enum values
          'HwConfSignalEnable'  => {'type'     => 'enum',
                                    'values'   => ['Flag\d+', 'Start\d+', 'OA\d+', 'IRQ', 'DBG']},
          'HwConfSignalHSFet'   => {'type'     => 'enum',
                                    'values'   => ['HS\d+']},
          'HwConfSignalLSFet'   => {'type'     => 'enum',
                                    'values'   => ['LS\d+']},
          'HwConfSignalSense'   => {'type'     => 'enum',
                                    'values'   => ['VSENSE(\d+)'],
                                    'rename'   => ['Dac%d']},
          'HwConfSignalStart'   => {'type'     => 'enum',
                                    'values'   => ['Start\d+']}
        );

        # Call actual check function and store result to sub hash
        GetCfgContainer($loHwSignal_ph, 'HwConfSignal', \%loHwSignalCheck_h,
                        \%{$return_h{$loCfgSetName_s}{'HwConf'}{$loHwConfName_s}{$loHwSignalName_s}});
      }
    }
    rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Checked hwconf section of configuration successfully");

    # Interrupt configuration
    # Enum of supported interrupts
    my %loSupInt_h =
    (
      'CRC'     => undef,
      'SPI'     => undef,
      'DRVEN'   => undef
    );

    # Check all configured interrupts
    foreach my $loInt_ph (@{$loCfgSet_ph->{'rba_IoExtFscHlfBr_Interrupt'}})
    {
      # Get the name of the interrupt
      my $loIntName_s = $loInt_ph->{'rba_IoExtFscHlfBr_Interrupt__KEY'}{'content'};
      # Configured interrupt type must be supported
      if (!(exists $loSupInt_h{$loIntName_s}))
      {
        ErrMsg($loCfgSetName_s,
               undef,
               'Interrupt type "'.$loIntName_s.'" is not supported');
      }

      my %loIntCheck_h =
      (
        # String values
        # parameter name
        'InterruptCallbackFunction'     => {'type'     => 'string'},
        'InterruptCallbackHeaderfile'   => {'type'     => 'string'}
      );

      # Call actual check function and store result to sub hash
      GetCfgContainer($loInt_ph, 'Interrupt', \%loIntCheck_h,
                      \%{$return_h{$loCfgSetName_s}{'Interrupt'}{$loIntName_s}});
    }
    rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Checked interrupt section of configuration successfully");

    # Half bridge bundle configuration
    foreach my $loHlfBrSignal_ph (@{$loCfgSet_ph->{'rba_IoExtFscHlfBr_SignalHlfBr'}})
    {
      # Get the name of the half bridge bundle signal
      my $loHlfBrSignalName_s = $loHlfBrSignal_ph->{'rba_IoExtFscHlfBr_SignalHlfBr__KEY'}{'content'};

      # Check container values
      my %loHlfBrSignalCheck_h =
      (
        # Enum values
        # parameter name                               enum values
        'Mode'                      => {'type'     => 'enum',
                                        'values'   => ['HlfBr', 'HBr', 'BLDC']},
        'SignalHlfBrFreewheeling'   => {'type'     => 'enum',
                                        'values'   => ['HS', 'LS']},
        'SynMode'                   => {'type'     => 'enum',
                                        'values'   => ['Left', 'Center']},
        # Integer values
        # parameter name                               min value    max value
        'InitPeriod'                => {'type'     => 'integer',
                                        'values'   => [1,           4294967296]},
        'MaxPeriod'                 => {'type'     => 'integer',
                                        'values'   => [1,           4294967296]},
        'MinPeriod'                 => {'type'     => 'integer',
                                        'values'   => [1,           4294967296]},
        'DiagTestPulseDurActive'    => {'type'     => 'integer',
                                        'values'   => [1,           4294967296]},
        'DiagTestPulseDurIdle'      => {'type'     => 'integer',
                                        'values'   => [1,           4294967296]},
        # String values
        # parameter name
        'SignalHlfBrSelDiag'        => {'type'     => 'string'},
        'SignalHlfBrSelTac'         => {'type'     => 'string'},
        # Containers
        # container name
        'HalfBridge'                => {'type'     => 'container'},
        'SignalHlfBrCurrLimit'      => {'type'     => 'container'}
      );

      # Call actual check function and store result to sub hash
      GetCfgContainer($loHlfBrSignal_ph, 'SignalHlfBr', \%loHlfBrSignalCheck_h,
                      \%{$return_h{$loCfgSetName_s}{'SignalHlfBr'}{$loHlfBrSignalName_s}});

      # Half bridge configuration
      foreach my $loHlfBr_ph (rba_IoExtLib_Library_ext::SortArrayOfHashesByContentValue($loHlfBrSignal_ph->{'rba_IoExtFscHlfBr_HalfBridge'},
                              'rba_IoExtFscHlfBr_Connector'))
      {
        my %loHlfBrData_h;
        # Get the name of the half bridge
        $loHlfBrData_h{'HlfBrName'} = $loHlfBr_ph->{'rba_IoExtFscHlfBr_HalfBridge__KEY'}{'content'};

        # Check container values
        my %loHlfBrCheck_h =
        (
          # Enum values
          # parameter name                            enum values
          'HalfBridgeSlewRateHS'   => {'type'     => 'enum',
                                       'values'   => ['e_12500', 'e_25000', 'e_50000', 'e_300000']},
          'HalfBridgeSlewRateLS'   => {'type'     => 'enum',
                                       'values'   => ['e_12500', 'e_25000', 'e_50000', 'e_300000']},
          # Integer values
          # parameter name                            min value    max value
          'HalfBridgeDrvDeadTim'   => {'type'     => 'integer',
                                       'values'   => [0,           5344]},
          'InitDHDutyCycle'        => {'type'     => 'integer',
                                       'values'   => [0,           32768]},
          'InitDutyCycle'          => {'type'     => 'integer',
                                       'values'   => [0,           32768]},
          # String values
          # parameter name
          'Connector'              => {'type'     => 'string',
                                       'values'   => '^FSCHLFBR_\d{2}_\d{2}$'},
          'HalfBridgeSelDiag'      => {'type'     => 'string'},
          'HalfBridgeSelTac '      => {'type'     => 'string'},
          'PortDH'                 => {'type'     => 'string'},
          'PortIn'                 => {'type'     => 'string'}
        );

        # Call actual check function and store result to sub hash
        GetCfgContainer($loHlfBr_ph, 'HalfBridge', \%loHlfBrCheck_h,
                        \%loHlfBrData_h);
        push @{$return_h{$loCfgSetName_s}{'SignalHlfBr'}{$loHlfBrSignalName_s}
                        {'HalfBridge'}}, \%loHlfBrData_h;
      }

      # Current limitation configuration -- section is optional
      if ((exists $loHlfBrSignal_ph->{'rba_IoExtFscHlfBr_SignalHlfBrCurrLimit'}) &&
          (defined $loHlfBrSignal_ph->{'rba_IoExtFscHlfBr_SignalHlfBrCurrLimit'}))
      {
        my $loCurrLimit_ph = $loHlfBrSignal_ph->{'rba_IoExtFscHlfBr_SignalHlfBrCurrLimit'};

        # Check container values
        my %loCurrLimitCheck_h =
        (
          # Enum values
          # parameter name                                    enum values
          'SignalHlfBrCurrLimitMode'       => {'type'     => 'enum',
                                               'values'   => ['fast_decay', 'freewheeling']},
          # Integer values
          # parameter name                                    min value    max value
          'SignalHlfBrCurrLimitRelaxTim'   => {'type'     => 'integer',
                                               'values'   => [1,           700438080]},
          'SignalHlfBrCurrLimitThres'      => {'type'     => 'integer',
                                               'values'   => [1,           65535]},
          # Containers
          # container name
          'SignalHlfBrCurrLimitCurrComp'   => {'type'     => 'container'}
        );

        # Call actual check function and store result to sub hash
        GetCfgContainer($loCurrLimit_ph, 'SignalHlfBrCurrLimit', \%loCurrLimitCheck_h,
                        \%{$return_h{$loCfgSetName_s}{'SignalHlfBr'}{$loHlfBrSignalName_s}{'CurrLimit'}});

        # Get current comparator sub container
        my $loCurrComp_ph = $loCurrLimit_ph->{'rba_IoExtFscHlfBr_SignalHlfBrCurrLimitCurrComp'};

        # Check container values
        my %loCurrCompCheck_h =
        (
          # Enum values
          # parameter name                                              enum values
          'SignalHlfBrCurrLimitCurrCompFilterType'   => {'type'     => 'enum',
                                                         'values'   => ['reset', 'decrease']},
          'SignalHlfBrCurrLimitCurrCompGain'         => {'type'     => 'enum',
                                                         'values'   => ['a_5_79', 'a_8_68', 'a_12_53', 'a_19_25']},
          # Integer values
          # parameter name                                              min value    max value
          'SignalHlfBrCurrLimitCurrCompFilterLen'    => {'type'     => 'integer',
                                                         'values'   => [167,         5344]},
          'SignalHlfBrCurrLimitCurrCompResistance'   => {'type'     => 'integer',
                                                         'values'   => [1,           65535]}
        );

        # Call actual check function and store result to sub hash
        GetCfgContainer($loCurrComp_ph, 'SignalHlfBrCurrLimitCurrComp', \%loCurrCompCheck_h,
                        \%{$return_h{$loCfgSetName_s}{'SignalHlfBr'}{$loHlfBrSignalName_s}{'CurrLimit'}});
      }
    }
    rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Checked signal section of configuration successfully");
  }

  return \%return_h;
}

sub GetCfgContainer
{
  # Function parameters
  my $loEcucSub_ph = $_[0];
  my $loEcucName_s = $_[1];
  my $loContDef_ph = $_[2];
  my $loReturn_ph  = $_[3];

  my %loMetaKeys_h =
  (
    'FileRef'             => undef,
    'Module'              => undef,
    $loEcucName_s.'__KEY' => undef
  );

  foreach my $loCfgPara_s (keys %{$loEcucSub_ph})
  {
    # Strip component prefix as hashes contain only parameter name for better readability
    $loCfgPara_s =~ s/^rba_IoExtFscHlfBr_//;

    # Check if key is one of the keys generated by the configuration processing framework
    if (exists $loMetaKeys_h{$loCfgPara_s})
    {
      # Nothing to do
    }
    elsif (exists $loContDef_ph->{$loCfgPara_s})
    {
      if ($loContDef_ph->{$loCfgPara_s}{'type'} eq 'enum')
      {
        $loReturn_ph->{$loCfgPara_s} =
          GetCfgEnum($loEcucSub_ph, undef, $loContDef_ph->{$loCfgPara_s}, $loCfgPara_s);
      }
      elsif ($loContDef_ph->{$loCfgPara_s}{'type'} eq 'integer')
      {
        $loReturn_ph->{$loCfgPara_s} =
          GetCfgInteger($loEcucSub_ph, undef, $loContDef_ph->{$loCfgPara_s}, $loCfgPara_s);
      }
      elsif ($loContDef_ph->{$loCfgPara_s}{'type'} eq 'string')
      {
        $loReturn_ph->{$loCfgPara_s} =
          GetCfgString($loEcucSub_ph, undef, $loContDef_ph->{$loCfgPara_s}, $loCfgPara_s);
      }
    }
    else
    {
      ErrMsg(undef,
             undef,
             'Parameter "rba_IoExtFscHlfBr_'.$loCfgPara_s.'" not allowed in container "rba_IoExtFscHlfBr_'.
             $loEcucName_s.'"');
    }
  }
}

sub GetCfgEnum
{
  # Function parameters
  my $loCfgPath_ph      = $_[0];
  my $loCfgName_s       = $_[1];
  my $loEnumDef_ph      = $_[2];
  my $loParaName_s      = $_[3];

  # Return value definition
  my $return_s = undef;

  # Get configured value for current parameter
  my $loParaContent_s = $loCfgPath_ph->{'rba_IoExtFscHlfBr_'.$loParaName_s}{'content'};

  # Identifier of current enum array literal element to access the corresponding transformation rule if used
  my $loEnumCntr_s = 0;
  # Compare configured value against array of valid enum literals
  foreach my $loEnumLit_s (@{$loEnumDef_ph->{'values'}})
  {
    # Check if configured value matches current enum literal
    if ($loParaContent_s =~ m/^$loEnumLit_s$/)
    {
      # If a rename rule is provided a renaming is performed - otherwise the value is directly used
      if ((exists $loEnumDef_ph->{'rename'}) && (defined $loEnumDef_ph->{'rename'}))
      {
        # Rename configured value
        my $loRenameRule_s = $loEnumDef_ph->{'rename'}[$loEnumCntr_s];
        # Number of rename parameters currently limited to 5 - can be extended if necessary
        $return_s = sprintf($loRenameRule_s, $1, $2, $3, $4, $5);
      }
      else
      {
        # Configured value valid - store it directly to internal configuration hash
        $return_s =  $loParaContent_s;
      }

    }
    $loEnumCntr_s++;
  }

  # Configured value of current parameter not valid. Abort configuration processor and report error to user
  if (! (defined $return_s))
  {
    ErrMsg($loCfgName_s,
           undef,
           'Enum literal "'.$loParaContent_s.'" is not a valid for parameter "rba_IoExtFscHlfBr_'.$loParaName_s.'"');
  }

  return $return_s;
}

sub GetCfgInteger
{
  # Function parameters
  my $loCfgPath_ph      = $_[0];
  my $loCfgName_s       = $_[1];
  my $loIntegerDef_ph   = $_[2];
  my $loParaName_s      = $_[3];

  # Return value definition
  my $return_s = undef;

  # Get min and max range
  my $loMinValue_s      = $loIntegerDef_ph->{'values'}[0];
  my $loMaxValue_s      = $loIntegerDef_ph->{'values'}[1];

  # Get configured value for current parameter
  my $loParaContent_s = $loCfgPath_ph->{'rba_IoExtFscHlfBr_'.$loParaName_s}{'content'};

  # Check integer range
  if (($loParaContent_s =~ m/^(\d+)$/) && ($loMinValue_s <= $loParaContent_s) && ($loParaContent_s <= $loMaxValue_s))
  {
    # If a rename rule is provided a renaming is performed - otherwise the value is directly used
    if ((exists $loIntegerDef_ph->{'rename'}) && (defined $loIntegerDef_ph->{'rename'}))
    {
      # Rename configured value
      my $loRenameRule_s = $loIntegerDef_ph->{'rename'};
      # Number of rename parameters currently limited to 5 - can be extended if necessary
      $return_s = sprintf($loRenameRule_s, $1, $2, $3, $4, $5);
    }
    else
    {
      $return_s =  $loParaContent_s;
    }
  }
  else
  {
    ErrMsg($loCfgName_s,
       undef,
       'Integer value "'.$loParaContent_s.'" is not inside the valid value range',
       'of parameter "rba_IoExtFscHlfBr_'.$loParaName_s.'"');
  }

  return $return_s;
}

sub GetCfgString
{
  # Function parameters
  my $loCfgPath_ph      = $_[0];
  my $loCfgName_s       = $_[1];
  my $loStringDef_ph    = $_[2];
  my $loParaName_s      = $_[3];

  # Return value definition
  my $return_s = undef;

  my $loStringRegEx_s   = $loStringDef_ph->{'values'};

  # Get configured value for current parameter
  my $loParaContent_s = $loCfgPath_ph->{'rba_IoExtFscHlfBr_'.$loParaName_s}{'content'};

  # Evaluate format only if it is available in parameter definition
  if (defined $loStringRegEx_s)
  {
    # Check string format
    if ($loParaContent_s =~ m/$loStringRegEx_s/)
    {
      $return_s =  $loParaContent_s;
    }
    else
    {
      ErrMsg($loCfgName_s,
         undef,
         'String value "'.$loParaContent_s.'" does not match to the expected format',
         '"'.$loStringRegEx_s.'" of parameter "rba_IoExtFscHlfBr_'.$loParaName_s.'"');
    }
  }
  # If format shall not be evaluated string is directly returned
  else
  {
    $return_s =  $loParaContent_s;
  }

  return $return_s;
}

sub GetCfgBoolean
{
  # Function parameters
  my $loCfgPath_ph = $_[0];

  # Return value definition
  my $return_s = undef;

  # Check if config path is available and get it's value
  if ((defined $loCfgPath_ph) && (defined $loCfgPath_ph->{'content'}) && ($loCfgPath_ph->{'content'} ne ''))
  {
    $return_s = conf_process::GetBoolean($loCfgPath_ph->{'content'});
  }

  return $return_s;
}

sub ConvPercent2Duty
{
  # Function parameters
  my $loPercent_s = $_[0];

  return int(($loPercent_s * 32768) / 100);
}

sub GetPbSuffix
{
  # Function parameters
  my $loCfgName_s = $_[0];

  # Return value definition
  my $return_s = undef;

  # Post-build configuration name without suffix e.g. if only one config set is used
  if ($loCfgName_s =~ m/^rba_IoExtFscHlfBr_ConfigSet$/)
  {
    $return_s = '';
  }
  # Normal post-build configuration name e.g. rba_IoExtFscHlfBr_ConfigSet_4Cyl
  elsif ($loCfgName_s =~ m/^rba_IoExtFscHlfBr_ConfigSet(_.+)$/)
  {
    $return_s = $1;
  }
  else
  {
      ErrMsg($loCfgName_s,
             undef,
             'Not a valid PostBuild configuration name.');
  }

  return $return_s;
}

sub GetCfgSet2SignalMap
{
  # Function parameters
  my $loCfg_ph = $_[0];

  my %loCfgSet2SignalMap_h;
  # Check each post build config set
  foreach my $loCfgSet_s (sort keys %{$loCfg_ph})
  {
    # Process all HlfBr signal bundles and extract signals
    my $loHlfBrSignals_ph = $loCfg_ph->{$loCfgSet_s}{'SignalHlfBr'};
    foreach my $loHlfBrSignal_s (sort keys %{$loHlfBrSignals_ph})
    {
      push @{$loCfgSet2SignalMap_h{$loHlfBrSignal_s}}, $loCfgSet_s;
    }
  }
  return %loCfgSet2SignalMap_h;
}

sub ValidateResourceShared
{
  # Function parameters
  my $loCfg_ph = $_[0];

  # Hash to store resource mapping
  my %loResourceMap_h;
  # Returned hash which contains information for all resources for each signal weather they are shared or not
  my %loSignalResShared_h;

  # Validate resources before forwarding
  foreach my $loCfgSet_s (sort keys %{$loCfg_ph})
  {
    # Process all HlfBr signal bundles and validate resources
    my $loHlfBrSignals_ph = $loCfg_ph->{$loCfgSet_s}{'SignalHlfBr'};
    foreach my $loHlfBrSignal_s (sort keys %{$loHlfBrSignals_ph})
    {
      # All half bridges of a half bridge bundle must be located on the same device.
      # Store device information of first half bridge and compare others to it.
      my $loHlfBrSignalDev_s;

      # Get reference to current HlfBr bundle signal
      my $loHlfBrSignal_ph = $loHlfBrSignals_ph->{$loHlfBrSignal_s};

      foreach my $loHlfBr_ph (@{$loHlfBrSignal_ph->{'HalfBridge'}})
      {
        # Get name of current half bridge
        my $loHlfBr_s = $loHlfBr_ph->{'HlfBrName'};
        # Check if hardware resource configuration for this signal is available
        if (!((exists $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s}) ||
              (defined $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s})))
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'No hardware resource "'.$loHlfBr_s.'" found.',
                                            'Hardware resources and half bridges shall have the same name HLFBRx.');
        }

        # Get DeviceChannelSequencer to which this half bridge is assigned
        my $loHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s};
        # Extract device information
        my $loHlfBrDev_s = $1 if ($loHlfBrDevChSeq_s =~ m/^(DEV\d+)/);

        if ((defined $loHlfBrSignalDev_s) && ($loHlfBrSignalDev_s ne $loHlfBrDev_s))
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Not all half bridges are on the same device. First different half bridge: '.$loHlfBr_s.'.');
        }
        elsif (!(defined $loHlfBrSignalDev_s))
        {
          $loHlfBrSignalDev_s = $loHlfBrDev_s;
        }

        # Get reference to sequencer of current half bridge
        my $loHlfBrSeq_ph = $loCfg_ph->{$loCfgSet_s}{'HwConf'}{$loHlfBrDevChSeq_s};

        # Get reference to hardware resource of current half bridge
        my $loHlfBrHw_ph = $loHlfBrSeq_ph->{$loHlfBr_s};

        # Check high and low side which can't be shared
        foreach my $loResource_s ('HwConfSignalHSFet', 'HwConfSignalLSFet')
        {
          if (exists $loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}})
          {
            rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                              $loHlfBrSignal_s,
                                              'Hardware resource already in use:',
                                              $loHlfBrDevChSeq_s.' - '.$loHlfBrHw_ph->{$loResource_s});
          }
          else
          {
            $loSignalResShared_h{$loCfgSet_s}{$loHlfBrSignal_s}{$loResource_s} = 0;
          }
          $loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}} = $loHlfBr_s;
        }

        # Check resources which can be shared - these shall either be exclusive for a half bridge or
        # the same for all half bridges of a bundle.
        foreach my $loResource_s ('HwConfSignalEnable', 'HwConfSignalStart', 'HwConfSignalSense')
        {
          # Optional resources may not be available
          if ((exists $loHlfBrHw_ph->{$loResource_s}) && (defined $loHlfBrHw_ph->{$loResource_s}))
          {
            # Mark resource as used by current signal
            push @{$loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'SharedBy'}}, $loHlfBrSignal_s;
            if ((exists $loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'NumShared'}) &&
                (defined $loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'NumShared'}))
            {
              # Update number of shared users
              my $loShareCnt_s = scalar @{$loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'SharedBy'}};
              if ($loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'NumShared'} < $loShareCnt_s)
              {
                $loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'NumShared'} = $loShareCnt_s;
              }

              # Check that resource in shared usage is only used by one bundle
              foreach my $loUsedBy_s (@{$loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'SharedBy'}})
              {
                if ($loHlfBrSignal_s ne $loUsedBy_s)
                {
                  rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                                    $loHlfBrSignal_s,
                                                    'Hardware resource already in use by "'.$loUsedBy_s.'":',
                                                    $loHlfBrDevChSeq_s.' - '.$loHlfBrHw_ph->{$loResource_s});
                }
              }
            }
            else
            {
              $loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'NumShared'} = 1;
            }
          }
        }
      }
      foreach my $loHlfBr_ph (@{$loHlfBrSignal_ph->{'HalfBridge'}})
      {
        # Get name of current half bridge
        my $loHlfBr_s = $loHlfBr_ph->{'HlfBrName'};
        # Get DeviceChannelSequencer to which this half bridge is assigned
        my $loHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s};
        # Extract device information
        my $loHlfBrDev_s = $1 if ($loHlfBrDevChSeq_s =~ m/^(DEV\d+)/);

        # Get reference to sequencer of current half bridge
        my $loHlfBrSeq_ph = $loCfg_ph->{$loCfgSet_s}{'HwConf'}{$loHlfBrDevChSeq_s};

        # Get reference to hardware resource of current half bridge
        my $loHlfBrHw_ph = $loHlfBrSeq_ph->{$loHlfBr_s};

        foreach my $loResource_s ('HwConfSignalEnable', 'HwConfSignalStart', 'HwConfSignalSense')
        {
          # Optional resources may not be available
          if ((exists $loHlfBrHw_ph->{$loResource_s}) && (defined $loHlfBrHw_ph->{$loResource_s}))
          {
            if (($loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'NumShared'} != 1) &&
                ($loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'NumShared'} !=
                  (scalar @{$loHlfBrSignal_ph->{'HalfBridge'}})))
            {
              rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                                $loHlfBrSignal_s,
                                                'Not allowed shared pin usage "'.$loResource_s.'":',
                                                'Either all half bridges must use the same pin or their own one.');
            }
            elsif ($loResourceMap_h{$loCfgSet_s}{$loHlfBrDev_s}{$loHlfBrHw_ph->{$loResource_s}}{'NumShared'} == 1)
            {
              $loSignalResShared_h{$loCfgSet_s}{$loHlfBrSignal_s}{$loResource_s} = 0;
            }
            else
            {
              $loSignalResShared_h{$loCfgSet_s}{$loHlfBrSignal_s}{$loResource_s} = 1;
            }
          }
        }
      }
    }
  }
  return \%loSignalResShared_h;
}

sub requireLibs
{
  # get artefacts as defined in BAMF
  my @xGetArtefacts_a = conf_process::GetArtefacts();
  # search for perl libraries in list of artefacts
  foreach my $loArtefact_s (@xGetArtefacts_a)
  {
    if ( $loArtefact_s =~ m/rba_IoExtFscSrv_Library\.pm|rba_IoExtLib_Library_ext\.pm/ )
    {
      # -> multiple requires are not a problem if the require is done with the exact same path
      #    (else a redeclaration warning comes up, this may be caused by exchanging a "\" by "/" in the path)
      # -> multiple requires happen if all build actions with this require command are executed on the same
      #    Perl server, this is the typical scenario for a BCT build
      # -> using the same path is ensured as the require *.pm is always done with the path provided
      #    by conf_process::GetArtefacts()
      require($loArtefact_s);
    }
  }
}

sub ErrMsg
{
  # Function parameters
  my $loCfgIdx_s    = shift;
  my $loSignalIdx_s = shift;
  my @loErrMsg_a    = @_;

  # Header of error message
  my $loErrMsg_s = "# ERROR ##### rba_IoExtFscHlfBr #####\n".
                   "# \n";

  # Add meta information to error message
  # Configuration set identifier
  if (defined $loCfgIdx_s)
  {
    $loErrMsg_s .= "# Cfg/Diag/Tac-SetName: ".$loCfgIdx_s."\n".
                   "# \n";
  }

  # Signal identifier
  if (defined $loSignalIdx_s)
  {
    $loErrMsg_s .= "# SignalName: ".$loSignalIdx_s."\n".
                   "# \n";
  }

  # Add specific error message which is provided as array.
  # Generate a new line for each array element.
  foreach my $loErrMsgLine_s (@loErrMsg_a)
  {
    $loErrMsg_s .= "# ".$loErrMsgLine_s."\n";
  }

  # Abort configuration processor with error message
  conf_process::Exit($loErrMsg_s);
}

sub Report
{
  my $loReport_ph = $_[0];
  my $loSection_s = $_[1];
  my $loText_s    = $_[2];

  $loReport_ph->{$loSection_s} .= $loText_s."\n";
}

sub DebugMsg
{
  my $loMsg_s = shift;

  print ">>>>> ".$loMsg_s." <<<<<\n" if (DEBUG);
}

sub AlignText
{
  # Function parameters
  my $textBefore_s    = $_[0];
  my $textAfter_s     = $_[1];
  my $numIndentChar_s = $_[2];

  if (defined $numIndentChar_s)
  {
    if ($numIndentChar_s <= length($textBefore_s))
    {
      $numIndentChar_s = length($textBefore_s);
    }
  }
  else
  {
    $numIndentChar_s = length($textBefore_s);
  }

  return $textBefore_s . ' ' x ($numIndentChar_s - length($textBefore_s)).$textAfter_s;
}

#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
  return(1);
}

