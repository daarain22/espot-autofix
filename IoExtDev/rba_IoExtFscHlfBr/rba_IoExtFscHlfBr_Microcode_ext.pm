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

package rba_IoExtFscHlfBr_Microcode;

use strict;
use warnings;

sub GetUCode
{
  # Function parameters
  my %loDir_h;
  $loDir_h{'scripts'}     = $_[0];
  my $loCfg_ph            = $_[1];
  my $loDiag_ph           = $_[2];
  my $loTac_ph            = $_[3];
  my $loResShared_ph      = $_[4];
  my $loReport_ph         = $_[5];

  my $loUCode_ph;
  my $loCounter_ph;

  foreach my $loCfgSet_s (sort keys %{$loCfg_ph})
  {
    # Process all HlfBr signal bundles and extract Ucode relevant information
    my $loHlfBrSignals_ph = $loCfg_ph->{$loCfgSet_s}{'SignalHlfBr'};

    rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", sprintf("=" x 108));
    rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Configuration set: ".$loCfgSet_s);
    rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Number of signals: ".(scalar keys %{$loHlfBrSignals_ph}));

    foreach my $loHlfBrSignal_s (sort keys %{$loHlfBrSignals_ph})
    {
      rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", sprintf("=" x 108));
      # Get reference to current HlfBr bundle signal
      my $loHlfBrSignal_ph = $loHlfBrSignals_ph->{$loHlfBrSignal_s};

      # Get mode and number of half bridges allocated to this signal
      my $loHlfBrMode_s = $loHlfBrSignal_ph->{'Mode'};
      my $loHlfBrCnt_s = scalar @{$loHlfBrSignal_ph->{'HalfBridge'}};

      rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Signal name: ".$loHlfBrSignal_s);
      rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Mode: ".$loHlfBrMode_s);
      rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Number of half bridges: ".$loHlfBrCnt_s);

      # Go over the half-bridges related to this half bridge bundle
      my $loHlfBrIdxInSignal_s = 0;
      foreach my $loHlfBr_ph (@{$loHlfBrSignal_ph->{'HalfBridge'}})
      {
        # Get name of current half bridge
        my $loHlfBr_s = $loHlfBr_ph->{'HlfBrName'};
        my %loUCodeVariants_h;
        my %loUCodeCount_h;

        # Central storage for template tag replacement of this sub signal
        my %loTmpTagReplace_h;

        # Mapping information for conversion of configured value to microcode value.
        my %loComMap_h =
        (
          'InternalIdle'         => {'flag' => 'Idle', 'flagtype' => 'flagbit'},
          'InternalFw'           => {'flag' => 'Fw',   'flagtype' => 'flagbit'},
          'InternalSync'         => {'flag' => 'Sync', 'flagtype' => 'flagbit'},
          'HwConfSignalEnable'   => {'flag' => 'DH',   'flagtype' => 'input',   'spi' => 'CTRLREG'},
          'HwConfSignalStart'    => {'flag' => 'In',   'flagtype' => 'flagpin', 'spi' => 'DRAM'}
        );

        rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", sprintf("-" x 108));

        # Extract index information
        my $loHlfBrIdx_s = $1 if ($loHlfBr_s =~ m~^HLFBR(\d+)$~);

        # Check if hardware resource configuration for this signal is available
        if (!((exists $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s}) ||
              (defined $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s})))
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'No hardware resource "'.$loHlfBr_s.'" found.',
                                            'Hardware resources and half bridges shall have the same name HLFBRx.');
        }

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
        if ((!((exists $loHlfBr_ph->{'HalfBridgeSelTac'}) && (defined $loHlfBr_ph->{'HalfBridgeSelTac'}))) &&
            ((exists $loHlfBrSignal_ph->{'SignalHlfBrSelTac'}) && (defined $loHlfBrSignal_ph->{'SignalHlfBrSelTac'})))
        {
          $loTacSet_s = $loHlfBrSignal_ph->{'SignalHlfBrSelTac'};
        }
        # Test actuation data set selected on half bridge level
        elsif (((exists $loHlfBr_ph->{'HalfBridgeSelTac'}) && (defined $loHlfBr_ph->{'HalfBridgeSelTac'})) &&
            (!((exists $loHlfBrSignal_ph->{'SignalHlfBrSelTac'}) && (defined $loHlfBrSignal_ph->{'SignalHlfBrSelTac'}))))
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

        # Get DeviceChannelSequencer to which this half bridge is assigned
        my $loHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s};

        # Extract device information from HwConf and connected to signature and compare it with connected to information
        $loHlfBrDevChSeq_s =~ m/^DEV(\d+)CH(\d+)SEQ(\d+)$/;
        my $loHlfBrDevHwConf_s = $1;

        my $loHlfBrSeqCh_s = 'SEQ'.$3.'CH'.$2;

        $loHlfBr_ph->{'Connector'} =~ m/^FSCHLFBR_(\d{2})_\d{2}$/;
        my $loHlfBrDevSignal_s = $1;

        # Check for matching devices
        if ($loHlfBrDevSignal_s != $loHlfBrDevHwConf_s)
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Device information in HwConf section and signal section of "'.
                                            $loHlfBr_s.'" do not match.');
        }

        # Get reference to sequencer of current half bridge
        my $loHlfBrSeq_ph = $loCfg_ph->{$loCfgSet_s}{'HwConf'}{$loHlfBrDevChSeq_s};

        # Get reference to hardware resource of current half bridge
        my $loHlfBrHw_ph = $loHlfBrSeq_ph->{$loHlfBr_s};

        # Determine microcode variants
        # HS current source state
        if ($loHlfBrIdxInSignal_s == 0)
        {
          $loUCodeVariants_h{'HLFBR_HSON'} = 'ENABLE';
        }
        else
        {
          $loUCodeVariants_h{'HLFBR_HSON'} = 'DISABLE';
        }

        # LS current source state (free wheeling)
        if ($loHlfBrSignal_ph->{'SignalHlfBrFreewheeling'} eq 'LS')
        {
          $loUCodeVariants_h{'HLFBR_FWLS'} = 'ENABLE';
        }
        else
        {
          $loUCodeVariants_h{'HLFBR_FWLS'} = 'DISABLE';
          # Currently not supported - therefore error message is thrown
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Free-wheeling on '.$loHlfBrSignal_ph->{'SignalHlfBrFreewheeling'}.' not yet supported.');
        }

        # Resume condition after error (diagnosis done)
        if ('errorinfo' eq $loDiagSet_ph->{'DiagSetResCond'})
        {
          $loUCodeVariants_h{'HLFBR_RESUME_ERRORINFO'} = 'ENABLE';
          $loUCodeVariants_h{'HLFBR_RESUME_STATE'} = 'DISABLE';
        }
        elsif ('state' eq $loDiagSet_ph->{'DiagSetResCond'})
        {
          $loUCodeVariants_h{'HLFBR_RESUME_ERRORINFO'} = 'DISABLE';
          $loUCodeVariants_h{'HLFBR_RESUME_STATE'} = 'ENABLE';
        }

        # Enable current limitation if configured
        if (((exists $loHlfBrSignal_ph->{'CurrLimit'}) && (defined $loHlfBrSignal_ph->{'CurrLimit'})) &&
            ((exists $loHlfBrHw_ph->{'HwConfSignalSense'}) && (defined $loHlfBrHw_ph->{'HwConfSignalSense'})))
        {
          $loUCodeVariants_h{'HLFBR_CURRLIMIT'} = 'ENABLE';
          if ('fast_decay' eq $loHlfBrSignal_ph->{'CurrLimit'}{'SignalHlfBrCurrLimitMode'})
          {
            $loUCodeVariants_h{'HLFBR_CURRLIMIT_DIS'} = 'ENABLE';
          }
          else
          {
            $loUCodeVariants_h{'HLFBR_CURRLIMIT_DIS'} = 'DISABLE';
          }
        }
        else
        {
          $loUCodeVariants_h{'HLFBR_CURRLIMIT'} = 'DISABLE';
        }

        # Replace communication related template tags
        foreach my $loPin_s (keys %loComMap_h)
        {
          # Check if communication is done using spi or dedicated pin
          # Communication is done using spi
          if (($loComMap_h{$loPin_s}{'flagtype'} ne 'flagbit') &&
              (!exists($loHlfBrHw_ph->{$loPin_s})))
          {
            # Check which communication channel shall be used
            # Communication via control register over spi
            if ($loComMap_h{$loPin_s}{'spi'} eq 'CTRLREG')
            {
              $loUCodeVariants_h{'HLFBR_PINCTRL_'.uc($loComMap_h{$loPin_s}{'flag'})} = 'DISABLE';
            }
            # Communication via dram over spi
            elsif ($loComMap_h{$loPin_s}{'spi'} eq 'DRAM')
            {
              $loUCodeVariants_h{'HLFBR_PINCTRL_'.uc($loComMap_h{$loPin_s}{'flag'})} = 'DISABLE';
              # Currently not supported - therefore error message is thrown
              rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                                $loHlfBrSignal_s,
                                                'Communication mechanism used for '.$loPin_s.' not yet supported.');
            }
          }
          # Communication is done using flags
          else
          {
            $loUCodeVariants_h{'HLFBR_PINCTRL_'.uc($loComMap_h{$loPin_s}{'flag'})} = 'ENABLE';
            # Setup flag name depending on whether pin is shared or not
            my $loFlagBase_s = $loHlfBrSignal_s;
            if (($loComMap_h{$loPin_s}{'flagtype'} ne 'flagbit') &&
                ($loResShared_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{$loPin_s} != 1))
            {
              $loFlagBase_s .= '_'.$loHlfBr_s;
            }
            $loTmpTagReplace_h{'MAIN'}{'HLFBR_'.$loComMap_h{$loPin_s}{'flag'}} = 'HLFBR_'.$loFlagBase_s.'_'.$loComMap_h{$loPin_s}{'flag'};
            $loTmpTagReplace_h{'DIAG'}{'HLFBR_'.$loComMap_h{$loPin_s}{'flag'}} = 'HLFBR_'.$loFlagBase_s.'_'.$loComMap_h{$loPin_s}{'flag'};
          }
        }

        # Get number of half bridges for this signal to select diagnosis code
        my $loNumHlfBr_s = scalar @{$loHlfBrSignal_ph->{'HalfBridge'}};
        # According to number of half bridges, enable or disable the according variants
        # Note: Upper limit of loop is related to currently supported variants / number of HlfBr per signal
        foreach my $loTmpHlfBrCnt_s (1..3)
        {
          # Determine microcode variant
          if ($loTmpHlfBrCnt_s == $loNumHlfBr_s)
          {
            $loUCodeVariants_h{'HLFBR_BIASDIAG'.$loTmpHlfBrCnt_s} = 'ENABLE';
          }
          else
          {
            $loUCodeVariants_h{'HLFBR_BIASDIAG'.$loTmpHlfBrCnt_s} = 'DISABLE';
          }
        }

        $loUCode_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{$loHlfBr_s} = GetTemplates($loDir_h{'scripts'});
        my $loSeqUCode_ph = $loUCode_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{$loHlfBr_s};

        # Evaluate variants
        rba_IoExtFscSrv_Library::SelectVariant(\$loSeqUCode_ph->{'MAIN'}{'content'},
                                               \$loSeqUCode_ph->{'MAIN'}{'content'},
                                               \%loUCodeVariants_h,
                                               "# HLFBR".$loHlfBrIdx_s." select variant inside the main code part \n"
                                              );
        # Count length of microcode sections#
        rba_IoExtFscSrv_Library::CountCodeLines(\$loSeqUCode_ph->{'MAIN'}{'content'},
                                                \$loSeqUCode_ph->{'MAIN'}{'content'},
                                                \%loUCodeCount_h,
                                                "# HLFBR".$loHlfBrIdx_s." counting code size inside the main code part \n");
        rba_IoExtFscSrv_Library::CountCodeLines(\$loSeqUCode_ph->{'DIAG'}{'content'},
                                                \$loSeqUCode_ph->{'DIAG'}{'content'},
                                                \%loUCodeCount_h,
                                                "# HLFBR".$loHlfBrIdx_s." counting code size inside the main code part \n");

        # For bias diagnosis we need access to feedbacks of all half bridges
        # Get reference to HW conf of all associated half bridges of the signal bundle
        my @loHlfBrHwRefs_a;
        # For communication link we need internal signal index mapping
        my @loHlfBrIdxMap_a;
        foreach my $loHlfBr_ph (@{$loHlfBrSignal_ph->{'HalfBridge'}})
        {
          # Get name of current half bridge
          my $loHlfBrName_s = $loHlfBr_ph->{'HlfBrName'};
          # Get DeviceChannelSequencer to which this half bridge is assigned
          my $loTmpHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBrName_s};
          # Get reference to sequencer of current half bridge
          my $loTmpHlfBrSeq_ph = $loCfg_ph->{$loCfgSet_s}{'HwConf'}{$loTmpHlfBrDevChSeq_s};
          # Get reference to hardware resource of current half bridge
          my $loTmpHlfBrHw_ph = $loTmpHlfBrSeq_ph->{$loHlfBrName_s};

          # Add reference to array
          push @loHlfBrHwRefs_a, $loTmpHlfBrHw_ph;

          # Add name to array
          push @loHlfBrIdxMap_a, $loHlfBrName_s;
        }

        # Replace entry label and index related labels
        $loSeqUCode_ph->{'MAIN'}{'entryLabel'} =~ s~</HLFBR_IDX/>~$loHlfBrIdx_s~g;
        $loSeqUCode_ph->{'DIAG'}{'entryLabel'} =~ s~</HLFBR_IDX/>~$loHlfBrIdx_s~g;
        $loSeqUCode_ph->{'MAIN'}{'content'} =~ s~</HLFBR_IDX/>~$loHlfBrIdx_s~g;
        $loSeqUCode_ph->{'LEADIN'}{'content'} =~ s~</HLFBR_IDX/>~$loHlfBrIdx_s~g;
        $loSeqUCode_ph->{'DIAG'}{'content'} =~ s~</HLFBR_IDX/>~$loHlfBrIdx_s~g;

        # Mapping information for conversion of configured value to microcode value.
        my %loVdsRef2UCodeMap_h =
        (
          'VBatt'    => 'bat',
          'VBoost'   => 'boost',
          'Drain_HS' => 'bat'
        );

        # Replace driver related template tags
        foreach my $loDriverType_s ('HS', 'LS')
        {
          
          # Get used driver hardware resource
          my $loDriver_s = $loHlfBrHw_ph->{'HwConfSignal'.$loDriverType_s.'Fet'};

          # Set driver information used for output shortcuts
          $loTmpTagReplace_h{'LEADIN'}{'HLFBR_CONST_'.$loDriverType_s} = lc($loDriver_s);

          # Set information for feedback thresholds
          $loTmpTagReplace_h{'LEADIN'}{'HLFBR_CONST_THVDS_'.$loDriverType_s} = lc($loDriver_s).'v';

          # Replace template tags in error register defines
          $loTmpTagReplace_h{'MAIN'}{'HLFBR_SEQCH'.uc($loDriverType_s)} = $loHlfBrSeqCh_s.'_'.uc($loDriver_s);

          # Replace diagnosis related template tags
          if ($loDriverType_s eq 'HS')
          {
            my $loHsFbk_s = $loVdsRef2UCodeMap_h{$loDiagSet_ph->{'DiagSetRefVolt'}};
            $loTmpTagReplace_h{'LEADIN'}{'HLFBR_CONST_FBK_HS'} = $loHsFbk_s;
          }
        }

        # Current limitation related defines - optional
        # If current limit is hit, stage will enter free-wheeling or fast decay depending on configuration
        # If current limitation is configured a current comparator is needed
        # Check if current comparator settings are available AND hardware resource is configured
        if (((exists $loHlfBrSignal_ph->{'CurrLimit'}) && (defined $loHlfBrSignal_ph->{'CurrLimit'})) &&
            ((exists $loHlfBrHw_ph->{'HwConfSignalSense'}) && (defined $loHlfBrHw_ph->{'HwConfSignalSense'})))
        {
          my $loCurrFbkDac_s = $loHlfBrHw_ph->{'HwConfSignalSense'};
          $loCurrFbkDac_s =~ s~Dac(\d+)~i$1FbkLo~g;
          my $loDacNumber_s = $1;
          $loTmpTagReplace_h{'MAIN'}{'HLFBR_CURRFBK'} = $loCurrFbkDac_s;

          my $loCurrDacGain_s = $loHlfBrSignal_ph->{'CurrLimit'}{'SignalHlfBrCurrLimitCurrCompGain'};
          $loCurrDacGain_s =~ s~a_(\d+)_(\d+)~gain$1.$2~g;
          $loTmpTagReplace_h{'MAIN'}{'HLFBR_DACGAIN'} = $loCurrDacGain_s;

          $loHlfBrDevChSeq_s =~ m~DEV\d+CH(\d+)SEQ(\d+)~;
          my $loCh_s = $1;
          my $loSeq_s = $2;

          push @{$loSeqUCode_ph->{'MAIN'}{'defineRequest'}},
          {
            'FileRef'                            => 'rba_IoExtFscHlfBr_Microcode_ext.pm',
            'Module'                             => 'rba_IoExtFscHlfBr',
            'rba_IoExtFscSrv_CodeDefine__KEY'    => {'content' => $loHlfBr_s.'_DAC'},
            'rba_IoExtFscSrv_CodeDefineAction'   => {'content' => 'dactarget'},
            'rba_IoExtFscSrv_CodeDefineValue'    => {'content' => 'ch'.$loCh_s.'seq'.$loSeq_s.'_vsense'.$loDacNumber_s}
          };
        }
        # Current limitation end

        # Generate diagnosis related defines
        # Get diagnosis wait times and convert them to timer values use these values to generate microcode defines
        my %loDiagTacDefs_h =
        (
          'AD_DIAG_SETTLE'               => {'parameter' => 'DiagSetAdDiagSettle',    'convert' => 'ns2Ticks', 'timer' => '4', 'baseset' => $loDiagSet_ph},
          # BD_DIAG_SETTLE is not part of maximum search, it has a special role and needs an additional counter value. Currently timer handling by rba_IoExtFscSrv
          # is not abstract enough to handle this. Therefore prescaler of 16 is hard used (resolution requirement of parameter is 10ms).
          'BD_DIAG_SETTLE'               => {'parameter' => 'DiagSetBdDiagSettle',    'convert' => 'ns2TicksAndCnt', 'timer' => '3', 'baseset' => $loDiagSet_ph, 'prescaler' => 16},
          'DISBL_WIN_HS'                 => {'parameter' => 'DiagSetAdFdbkDsblWin',   'convert' => 'ns2Ticks',       'timer' => '2', 'baseset' => $loDiagSet_ph->{'HS'}},
          'DISBL_WIN_LS'                 => {'parameter' => 'DiagSetAdFdbkDsblWin',   'convert' => 'ns2Ticks',       'timer' => '2', 'baseset' => $loDiagSet_ph->{'LS'}},
          'DISBL_WINSCL_HS'              => {'parameter' => 'intSclDsblWin',          'convert' => 'ns2Ticks',       'timer' => '2', 'baseset' => $loDiagSet_ph->{'HS'}, 'baseparameter' => 'DiagSetAdFdbkDsblWin'},
          'DISBL_WINSCL_LS'              => {'parameter' => 'intSclDsblWin',          'convert' => 'ns2Ticks',       'timer' => '2', 'baseset' => $loDiagSet_ph->{'LS'}, 'baseparameter' => 'DiagSetAdFdbkDsblWin'},
          'SCB_TST_TIME'                 => {'parameter' => 'TacSetSCBatRiseTimMin',  'convert' => 'ns2Ticks',       'timer' => '1', 'baseset' => $loTacSet_ph},
          'SCG_TST_TIME'                 => {'parameter' => 'TacSetSCGndRiseTimMin',  'convert' => 'ns2Ticks',       'timer' => '1', 'baseset' => $loTacSet_ph},
          'SCL_TST_TIME'                 => {'parameter' => 'TacSetSCLoadRiseTimMin', 'convert' => 'ns2Ticks',       'timer' => '1', 'baseset' => $loTacSet_ph},
        );

        if ((exists $loHlfBrSignal_ph->{'CurrLimit'}) && (defined $loHlfBrSignal_ph->{'CurrLimit'}))
        {
          $loDiagTacDefs_h{'CURRLIMIT_RELAX'} = {'parameter' => 'SignalHlfBrCurrLimitRelaxTim', 'convert' => 'ns2Ticks', 'timer' => '4', 'baseset' => $loHlfBrSignal_ph->{'CurrLimit'}};
        }

        # Calculate count sums
        foreach my $loUCodeCntKey_s (keys %loUCodeCount_h)
        {
          if ($loUCodeCntKey_s =~ m~(HLFBR_CNT_\w+)_\d+~)
          {
            if (exists $loUCodeCount_h{$1})
            {
              $loUCodeCount_h{$1} += $loUCodeCount_h{$loUCodeCntKey_s};
            }
            else
            {
              $loUCodeCount_h{$1} = $loUCodeCount_h{$loUCodeCntKey_s};
            }
          }
        }

        # Calculate maximum time of HS and LS on times
        if ($loUCodeCount_h{'HLFBR_CNT_HSON'} > $loUCodeCount_h{'HLFBR_CNT_LSON'})
        {
          $loDiagTacDefs_h{'DISBL_WINSCL_HS'}{'offset'} = $loUCodeCount_h{'HLFBR_CNT_HSON'};
          $loDiagTacDefs_h{'DISBL_WINSCL_LS'}{'offset'} = $loUCodeCount_h{'HLFBR_CNT_HSON'};
        }
        else
        {
          $loDiagTacDefs_h{'DISBL_WINSCL_HS'}{'offset'} = $loUCodeCount_h{'HLFBR_CNT_LSON'};
          $loDiagTacDefs_h{'DISBL_WINSCL_LS'}{'offset'} = $loUCodeCount_h{'HLFBR_CNT_LSON'};
        }

        # Maximum search of prescaler for each shared timer
        my %timPrescaler_h;
        foreach my $loDefName_s (sort keys %loDiagTacDefs_h)
        {
          my $loCfgVal_s;
          # Get time value from configuration

          if ((exists $loDiagTacDefs_h{$loDefName_s}{'prescaler'}) && (defined $loDiagTacDefs_h{$loDefName_s}{'prescaler'}))
          {
            $timPrescaler_h{$loDiagTacDefs_h{$loDefName_s}{'timer'}} = $loDiagTacDefs_h{$loDefName_s}{'prescaler'};
          }
          else
          {
            if ((exists $loDiagTacDefs_h{$loDefName_s}{'baseparameter'}) && (defined $loDiagTacDefs_h{$loDefName_s}{'baseparameter'}))
            {
              if ((exists $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'baseparameter'}}) && 
                  (defined $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'baseparameter'}}))
              {
                $loCfgVal_s = rba_IoExtFscSrv_Library::TicksPrescaler2ns($loDiagTacDefs_h{$loDefName_s}{'offset'}, 1) + 
                                $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'baseparameter'}};
              }
            }
            else
            {
              if ((exists $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'parameter'}}) &&
                  (defined $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'parameter'}}))
              {
                $loCfgVal_s = $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'parameter'}};
              }
            }

            if (defined $loCfgVal_s)
            {
              # Convert time value from ns to ticks - add one to have every time a value in the prescaler range and avoid
              # division by zero
              my $loCfgTicks_s = rba_IoExtFscSrv_Library::ns2Ticks($loCfgVal_s) + 1;
              # Calculate exact 'prescaler' in float representation
              my $loTmpPrescaler_s = $loCfgTicks_s / 65535;
              # Round prescaler to the next integer value
              $loTmpPrescaler_s = int($loTmpPrescaler_s + 1) if ($loTmpPrescaler_s != int($loTmpPrescaler_s));
              # Prescalers are not linear - values above ten should only use prescaler of base 2
              if ($loTmpPrescaler_s > 10)
              {
                # Calculate the next possible prescaler which is a power of 2
                my $loExponent_s = log($loTmpPrescaler_s) / log(2);
                $loExponent_s = int($loExponent_s + 1) if ($loExponent_s != int($loExponent_s));
                $loTmpPrescaler_s = 2 ** $loExponent_s;
              }

              # Check if calculated prescaler is larger than already used on for this timer and update the prescaler if necessary
              if (exists $timPrescaler_h{$loDiagTacDefs_h{$loDefName_s}{'timer'}} &&
                  defined $timPrescaler_h{$loDiagTacDefs_h{$loDefName_s}{'timer'}})
              {
                if ($timPrescaler_h{$loDiagTacDefs_h{$loDefName_s}{'timer'}} < $loTmpPrescaler_s)
                {
                  $timPrescaler_h{$loDiagTacDefs_h{$loDefName_s}{'timer'}} = $loTmpPrescaler_s;
                }
              }
              else
              {
                $timPrescaler_h{$loDiagTacDefs_h{$loDefName_s}{'timer'}} = $loTmpPrescaler_s;
              }
            }
          }
        }

        $loCounter_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{$loHlfBr_s} = \%timPrescaler_h;

        foreach my $loDefName_s (sort keys %loDiagTacDefs_h)
        {
          my $loDefVal_s;
          my $loCfgVal_s;
          if ((exists $loDiagTacDefs_h{$loDefName_s}{'baseparameter'}) && (defined $loDiagTacDefs_h{$loDefName_s}{'baseparameter'}))
          {
            if ((exists $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'baseparameter'}}) && 
                (defined $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'baseparameter'}}))
            {
              $loCfgVal_s = rba_IoExtFscSrv_Library::TicksPrescaler2ns($loDiagTacDefs_h{$loDefName_s}{'offset'}, 1) + 
                              $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'baseparameter'}};
            }
          }
          else
          {
            if ((exists $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'parameter'}}) &&
                (defined $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'parameter'}}))
            {
              $loCfgVal_s = $loDiagTacDefs_h{$loDefName_s}{'baseset'}->{$loDiagTacDefs_h{$loDefName_s}{'parameter'}};
            }
          }

          if (defined $loCfgVal_s)
          {
            my $loConvert_s = $loDiagTacDefs_h{$loDefName_s}{'convert'};

            if ($loConvert_s eq 'ns2Ticks')
            {
              $loDefVal_s = rba_IoExtFscSrv_Library::ns2TicksPreScaler($loCfgVal_s,
                                                                       $timPrescaler_h{$loDiagTacDefs_h{$loDefName_s}{'timer'}});
            }
            elsif ($loConvert_s eq 'ns2TicksAndCnt')
            {
              my $loTickVal_s = rba_IoExtFscSrv_Library::ns2TicksPreScaler($loCfgVal_s,
                                                                           $timPrescaler_h{$loDiagTacDefs_h{$loDefName_s}{'timer'}});
              my $loCntVal_s = $loTickVal_s / 65535;
              # Round counter to the next integer value
              $loCntVal_s = int($loCntVal_s + 1) if ($loCntVal_s != int($loCntVal_s));
              $loDefVal_s = int($loTickVal_s / $loCntVal_s);

              # Add define for register based counter
              $loTmpTagReplace_h{'LEADIN'}{'HLFBR_GENERATED_DEFINES'} .= GenerateDefine('HLFBR'.$loHlfBrIdx_s.'_CONST_'.$loDefName_s.'_CNT', $loCntVal_s);
            }

            if ((exists $loUCodeCount_h{'HLFBR_CNT_'.$loDefName_s}) &&
                (defined $loUCodeCount_h{'HLFBR_CNT_'.$loDefName_s}) &&
                ($loDefVal_s < $loUCodeCount_h{'HLFBR_CNT_'.$loDefName_s}))
            {
              # Configured time too small
              rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                                $loHlfBrSignal_s,
                                                'The time configured for parameter '.$loDiagTacDefs_h{$loDefName_s}{'parameter'}.'is too small.');
            }

            $loTmpTagReplace_h{'LEADIN'}{'HLFBR_GENERATED_DEFINES'} .= GenerateDefine('HLFBR'.$loHlfBrIdx_s.'_CONST_'.$loDefName_s, $loDefVal_s);
          }
        }

        # Generate shortcut defines for bias diagnosis
        my $loHlfBrCnt_s = 0;
        foreach my $loHlfBrHwRef_ph (@loHlfBrHwRefs_a)
        {
          $loTmpTagReplace_h{'LEADIN'}{'HLFBR_GENERATED_DEFINES'} .=
            GenerateDefine('HLFBR'.$loHlfBrIdx_s.'_CONST_BDIAG_SC'.$loHlfBrCnt_s, lc($loHlfBrHwRef_ph->{'HwConfSignalHSFet'}));
          $loHlfBrCnt_s++;
        }

        # Generate define requests for configured diagnosis thresholds
        my %loDiagTh_h;
        foreach my $loDriverType_s ('HS', 'LS')
        {
          $loDiagTh_h{'ADTHVDS_'.$loDriverType_s}  = $loDiagSet_ph->{$loDriverType_s}{'DiagSetAdFdbkThresVds'};
          $loDiagTh_h{'BDTHVDS_'.$loDriverType_s}  = $loDiagSet_ph->{$loDriverType_s}{'DiagSetBdFdbkThresVds'};
          $loDiagTh_h{'BDTHVSRC_'.$loDriverType_s} = $loDiagSet_ph->{$loDriverType_s}{'DiagSetBdFdbkThresVsrc'};
          $loDiagTh_h{'SCBTHVDS_'.$loDriverType_s} = $loTacSet_ph->{'TacSetSCBatThresVds'.$loDriverType_s};
          $loDiagTh_h{'SCGTHVDS_'.$loDriverType_s} = $loTacSet_ph->{'TacSetSCGndThresVds'.$loDriverType_s};

          if ((exists $loTacSet_ph->{'TacSetSCLoadThresVdsHS'}) &&
              (defined $loTacSet_ph->{'TacSetSCLoadThresVdsHS'}))
          {
            $loDiagTh_h{'SCLTHVDS_'.$loDriverType_s} = $loTacSet_ph->{'TacSetSCLoadThresVds'.$loDriverType_s};
          }
        }

        # Generate communication link for SCL tested flag mechanism
        my $loOwnHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s};
        $loOwnHlfBrDevChSeq_s =~ s~^DEV\d+CH(\d+)SEQ(\d+)$~ch$1seq$2~;

        # Calculate linked index and get linked name
        my $loLnkHlfBrIdxInSignal_s = $loHlfBrIdxInSignal_s + 1;
        if ($loLnkHlfBrIdxInSignal_s >= $loHlfBrCnt_s)
        {
          $loLnkHlfBrIdxInSignal_s = 0;
        }
        my $loLnkHlfBrName_s = $loHlfBrIdxMap_a[$loLnkHlfBrIdxInSignal_s];

        my $loLnkHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loLnkHlfBrName_s};
        $loLnkHlfBrDevChSeq_s =~ s~^DEV\d+CH(\d+)SEQ(\d+)$~ch$1seq$2~;
        push @{$loSeqUCode_ph->{'MAIN'}{'defineRequest'}},
        {
          'FileRef'                            => 'rba_IoExtFscHlfBr_Microcode_ext.pm',
          'Module'                             => 'rba_IoExtFscHlfBr',
          'rba_IoExtFscSrv_CodeDefine__KEY'    => {'content' => $loHlfBr_s.'_COMLINK'},
          'rba_IoExtFscSrv_CodeDefineAction'   => {'content' => 'communication'},
          'rba_IoExtFscSrv_CodeDefineValue'    => {'content' => $loOwnHlfBrDevChSeq_s.'_'.$loLnkHlfBrDevChSeq_s}
        };

        # Request defines for vds thresholds
        foreach my $loDiagTh_s (keys %loDiagTh_h)
        {
          push @{$loSeqUCode_ph->{'MAIN'}{'defineRequest'}},
          {
            'FileRef'                            => 'rba_IoExtFscHlfBr_Microcode_ext.pm',
            'Module'                             => 'rba_IoExtFscHlfBr',
            'rba_IoExtFscSrv_CodeDefine__KEY'    => {'content' => $loHlfBr_s.'_'.$loDiagTh_s},
            'rba_IoExtFscSrv_CodeDefineAction'   => {'content' => 'threshold_v_gen'},
            'rba_IoExtFscSrv_CodeDefineValue'    => {'content' => $loDiagTh_h{$loDiagTh_s}}
          };
        }

        # Central replacement of template tags
        foreach my $loSection_s (sort keys %loTmpTagReplace_h)
        {
          foreach my $loTmpTag_s (sort keys %{$loTmpTagReplace_h{$loSection_s}})
          {
            $loSeqUCode_ph->{$loSection_s}{'content'} =~ s~</$loTmpTag_s/>~$loTmpTagReplace_h{$loSection_s}{$loTmpTag_s}~g;
          }
        }

        rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Half bridge name: ".$loHlfBr_s);
        rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Index in signal: ".$loHlfBrIdxInSignal_s);
        rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Sequencer allocation: ".$loHlfBrDevChSeq_s);
        rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "HS FET: ".$loHlfBrHw_ph->{'HwConfSignalHSFet'});
        rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "LS FET: ".$loHlfBrHw_ph->{'HwConfSignalLSFet'});
        if ((exists $loHlfBrHw_ph->{'HwConfSignalSense'}) && (defined $loHlfBrHw_ph->{'HwConfSignalSense'}))
        {
          rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "VSENSE: ".$loHlfBrHw_ph->{'HwConfSignalSense'});
        }
        if ((exists $loHlfBr_ph->{'PortDH'}) && (defined $loHlfBr_ph->{'PortDH'}))
        {
          rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Disable Pin : ".$loHlfBr_ph->{'PortDH'}." <-> ".$loHlfBrHw_ph->{'HwConfSignalEnable'});
        }
        else
        {
          rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "Disable Pin : SPI");
        }
        if ((exists $loHlfBr_ph->{'PortIn'}) && (defined $loHlfBr_ph->{'PortIn'}))
        {
          rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "PWM Pin : ".$loHlfBr_ph->{'PortIn'}." <-> ".$loHlfBrHw_ph->{'HwConfSignalStart'});
        }
        else
        {
          rba_IoExtFscHlfBr_Library::Report($loReport_ph, "CFG", "PWM Pin : SPI");
        }

        $loHlfBrIdxInSignal_s++;
      }
    }
  }

  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Microcode generated successfully");

  return ($loUCode_ph, $loCounter_ph);
}

sub GetTemplates
{
  # Function parameters
  my %loDir_h;
  $loDir_h{'scripts'}     = $_[0];

  # Microcode files
  my $loUCode_ph = {};
  $loUCode_ph->{'LEADIN'} = {'forward' => 'yes', 'template' => 'rba_IoExtFscHlfBr_UcLeadin.ct'};
  $loUCode_ph->{'MAIN'}   = {'forward' => 'yes', 'template' => 'rba_IoExtFscHlfBr_UcMain.ct', 'entryLabel' => 'HlfBr</HLFBR_IDX/>_Init'};
  $loUCode_ph->{'DIAG'}   = {'forward' => 'yes', 'template' => 'rba_IoExtFscHlfBr_UcDiag.ct', 'entryLabel' => 'HlfBr</HLFBR_IDX/>_ISR_ADiag'};
  $loUCode_ph->{'SW'}     = {'forward' => 'yes', 'template' => 'rba_IoExtFscHlfBr_UcSw.ct', 'entryLabel' => 'HlfBr__ISR_SW'};
  $loUCode_ph->{'ERROR'}  = {'forward' => 'yes', 'template' => 'rba_IoExtFscHlfBr_UcError.ct', 'entryLabel' => 'HlfBr__ISR_Error'};
  $loUCode_ph->{'WAIT'}   = {'forward' => 'no', 'template' => 'rba_IoExtFscHlfBr_UcWait.ct'};

  # Load content of template files
  foreach my $loType_s (sort keys %{$loUCode_ph})
  {
    $loUCode_ph->{$loType_s}{'content'} = conf_process::GetFileContent('rba_IoExtFscHlfBr', $loDir_h{'scripts'}."/".$loUCode_ph->{$loType_s}{template});
  }

  return $loUCode_ph;
}

sub GenerateDefine
{
  my $loDefineName_s  = $_[0];
  my $loContent_s = $_[1];

  my $loDefine_s;
  if ($loContent_s =~ m/^[0-9]+$/)
  {
    $loDefine_s = sprintf ("#define     %-26s %s;\n",$loDefineName_s.'_HI', $loContent_s >> 8);
    $loDefine_s .= sprintf ("#define     %-26s %s;\n",$loDefineName_s.'_LO', $loContent_s & 0xFF);
  }
  else
  {
    $loDefine_s = sprintf ("#define     %-26s %s;\n",$loDefineName_s, $loContent_s);
  }

  return $loDefine_s;
}

#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
  return(1);
}

