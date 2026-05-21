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

package rba_IoExtFscHlfBr_Forward;

use conf_process;
use strict;
use warnings;


sub ForwardDevInfo
{
  # Function parameters
  my %loDir_h;
  my $loEcuc_ph           = $_[0];
  $loDir_h{'scripts'}     = $_[1];
  my $loReport_ph         = $_[2];

  # Internal hash used to forward data conditionally
  my %loForwardDevs_h =
  (
    'rba_IoSigHlfBr'  => {'cfgSwitch' => undef},
    'rba_IoDiagHlfBr' => {'cfgSwitch' => 'DiagApi'}
  );

  # Require all used units to have access to their public functions
  require $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Library_ext.pm';

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Forward::ForwardDevInfo");

  my $loGeneral_ph = rba_IoExtFscHlfBr_Library::GetGeneralSettings($loEcuc_ph);

  # Forward device information to other components is done:
  # - if API is activated in configuration or
  # - if forwarding is unconditional (cfgSwitch = undef in above hash)
  foreach my $loDevice_s (keys %loForwardDevs_h)
  {
    if ( (not defined($loForwardDevs_h{$loDevice_s}{'cfgSwitch'})) ||
         ($loGeneral_ph->{$loForwardDevs_h{$loDevice_s}{'cfgSwitch'}} eq 'STD_ON')
       )
    {
      eval('ForwardDevInfo2'.$loDevice_s.'();');
    }
  }

  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Device information forwarded successfully");
}

sub ForwardDevInfo2rba_IoSigHlfBr
{
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Forward::ForwardDevInfo2rba_IoSigHlfBr");
  # Register device by push to rba_IoSigHlfBr. Structure of this device registration is described in interface
  # description of rba_IoSigHlfBr.
  conf_process::Push(
    'rba_IoExtFscHlfBr',
    ['rba_IoSigHlfBr'],
    {
      'rba_IoSigHlfBr__KEY'   => {'content' => 'rba_IoSigHlfBr'},
      'rba_IoSigHlfBr_Device' =>
        {
          'rba_IoSigHlfBr_Device__KEY'    => {'content' => 'FSCHLFBR'},
          'rba_IoSigHlfBr_DeviceCompName' => {'content' => 'rba_IoExtFscHlfBr'},
          'rba_IoSigHlfBr_DeviceDescName' => {'content' => 'rba_IoExtFscHlfBr_SigHlfBrInterface_cst'},
          'rba_IoSigHlfBr_DeviceHeader'   => {'content' => 'rba_IoExtFscHlfBr.h'},
        }
    },
    '/RB/RBA/rba_IoSigHlfBr/EcucModuleDefs'
  );
}

sub ForwardDevInfo2rba_IoDiagHlfBr
{
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Forward::ForwardDevInfo2rba_IoDiagHlfBr");
  # Register device by push to rba_IoDiagHlfBr. Structure of this device registration is described in interface
  # description of rba_IoDiagHlfBr.
  conf_process::Push(
    'rba_IoExtFscHlfBr',
    ['rba_IoDiagHlfBr'],
    {
      'rba_IoDiagHlfBr__KEY'   => {'content' => 'rba_IoDiagHlfBr'},
      'rba_IoDiagHlfBr_Device' =>
        {
          'rba_IoDiagHlfBr_Device__KEY'    => {'content' => 'FSCHLFBR'},
          'rba_IoDiagHlfBr_DeviceCompName' => {'content' => 'rba_IoExtFscHlfBr'},
          'rba_IoDiagHlfBr_DeviceDescName' => {'content' => 'rba_IoExtFscHlfBr_DiagHlfBrInterface_cst'},
          'rba_IoDiagHlfBr_DeviceHeader'   => {'content' => 'rba_IoExtFscHlfBr.h'},
        }
    },
    '/RB/RBA/rba_IoDiagHlfBr/EcucModuleDefs'
  );
}

sub Forward
{
  # Function parameters
  my %loDir_h;
  my $loEcuc_ph           = $_[0];
  $loDir_h{'scripts'}     = $_[1];
  my $loReport_ph         = $_[2];

  # Require all used units to have access to their public functions
  require $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Library_ext.pm';
  require $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Microcode_ext.pm';

  # Require all external components which provide library functions
  rba_IoExtFscHlfBr_Library::requireLibs();

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Forward::Forward");

  my $loDiag_ph = rba_IoExtFscHlfBr_Library::GetDiagSettings($loEcuc_ph, $loReport_ph);
  my $loTac_ph = rba_IoExtFscHlfBr_Library::GetTacSettings($loEcuc_ph, $loReport_ph);
  my $loCfg_ph = rba_IoExtFscHlfBr_Library::GetConfigSettings($loEcuc_ph, $loReport_ph);

  Forward2rba_IoExtLib($loCfg_ph, $loReport_ph);

  my $loResShared_ph = rba_IoExtFscHlfBr_Library::ValidateResourceShared($loCfg_ph);
  Forward2rba_IoMcuPwm($loCfg_ph, $loResShared_ph, $loReport_ph);

  my ($loUCode_ph, $loCounter_ph) = rba_IoExtFscHlfBr_Microcode::GetUCode($loDir_h{'scripts'}, $loCfg_ph,
                                                                          $loDiag_ph, $loTac_ph, $loResShared_ph, $loReport_ph);

  Forward2rba_IoExtFscSrv($loCfg_ph, $loDiag_ph, $loUCode_ph, $loResShared_ph, $loCounter_ph, $loReport_ph);
}

sub Forward2rba_IoExtLib
{
  # Function parameters
  my $loCfg_ph           = $_[0];
  my $loReport_ph        = $_[1];
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Forward::Forward2rba_IoExtLib");
  # Register device by push to rba_IoExtLib. Structure of this device registration is described in interface
  # description of rba_IoExtLib.
  foreach my $loCfgSet_s (sort keys %{$loCfg_ph})
  {
    my $loCfg_s = rba_IoExtFscHlfBr_Library::GetPbSuffix($loCfgSet_s);
    conf_process::Push(
      'rba_IoExtFscHlfBr',
      ['rba_IoExtLib'],
      {
        'rba_IoExtLib__KEY'   => {'content' => 'rba_IoExtLib'},
        'rba_IoExtLib_ConfigSet' =>
          {
            'rba_IoExtLib_ConfigSet__KEY'   => {'content'  => 'rba_IoExtLib_ConfigSet'.$loCfg_s},
            'rba_IoExtLib_Timer'            => [{'content' => 'FSCHLFBR'}]
          }
      },
      '/RB/RBA/rba_IoExtLib/EcucModuleDefs'
    );
  }
  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Test pulse timer request forwarded successfully to rba_IoExtLib");
}

sub Forward2rba_IoMcuPwm
{
  # Function parameters
  my $loCfg_ph           = $_[0];
  my $loResShared_ph     = $_[1];
  my $loReport_ph        = $_[2];
  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Forward::Forward2rba_IoMcuPwm");

  foreach my $loCfgSet_s (sort keys %{$loCfg_ph})
  {
    my @loPwm_a;
    my $loHlfBrIdx_s = 0;

    # Process all HlfBr signal bundles and extract McuPwm relevant information
    my $loHlfBrSignals_ph = $loCfg_ph->{$loCfgSet_s}{'SignalHlfBr'};

    foreach my $loHlfBrSignal_s (sort keys %{$loHlfBrSignals_ph})
    {
      # Hash to store forwarding information related to a half bridge bundle.
      # This will be used to check in shared pin usage that also the signal parameters are matching.
      my %loHlfBrSignalPwm_h;

      # Get reference to current HlfBr bundle signal
      my $loHlfBrSignal_ph = $loHlfBrSignals_ph->{$loHlfBrSignal_s};

      # For synchronous switching of pwm signal groups a master control pwm is necessary per group
      # Prepare master control pwm
      my $loMasterPwm_ph =
      {
        'FileRef'                       => 'rba_IoExtFscHlfBr_Forward_ext.pm',
        'Module'                        => 'rba_IoExtFscHlfBr',
        'rba_IoMcuPwm_SignalPwm__KEY'   => {'content' => 'rba_IoExtFscHlfBr_'.$loHlfBrSignal_s.'_Master'},
        'rba_IoMcuPwm_ChannelClass'     => {'content' => 'PWM_VARIABLE_PERIOD'},
        'rba_IoMcuPwm_Connector'        => {'content' => 'NO_PORT_PIN'},
        'rba_IoMcuPwm_IdleState'        => {'content' => 'PWM_LOW'},
        'rba_IoMcuPwm_Polarity'         => {'content' => 'PWM_HIGH'},
        'rba_IoMcuPwm_InitDutyCycle'    => {'content' => 16000},
        'rba_IoMcuPwm_InitPeriod'       => {'content' => $loHlfBrSignal_ph->{'InitPeriod'}},
        'rba_IoMcuPwm_MaxPeriod'        => {'content' => $loHlfBrSignal_ph->{'MaxPeriod'}},
        'rba_IoMcuPwm_MinPeriod'        => {'content' => $loHlfBrSignal_ph->{'MinPeriod'}},
        'rba_IoMcuPwm_MinPeriod'        => {'content' => $loHlfBrSignal_ph->{'MinPeriod'}},
      };
      # Add master control signal to pwm forward information
      push @loPwm_a, $loMasterPwm_ph;

      # Get pwm mode from configuration
      my $loHlfBrSignalAlign_s = "PWM_LEFT_ALIGNED";
      if ("Center" eq $loHlfBrSignal_ph->{'SynMode'})
      {
        $loHlfBrSignalAlign_s = "PWM_CENTER_ALIGNED";
      }

      # Go over the half-bridges related to this half bridge bundle
      foreach my $loHlfBr_ph (@{$loHlfBrSignal_ph->{'HalfBridge'}})
      {
        # Get name of current half bridge
        my $loHlfBr_s = $loHlfBr_ph->{'HlfBrName'};

        # Get DeviceChannelSequencer to which this half bridge is assigned
        my $loHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s};

        # Get reference to sequencer of current half bridge
        my $loHlfBrSeq_ph = $loCfg_ph->{$loCfgSet_s}{'HwConf'}{$loHlfBrDevChSeq_s};

        # Get reference to hardware resource of current half bridge
        my $loHlfBrHw_ph = $loHlfBrSeq_ph->{$loHlfBr_s};

        # Loop over port related half bridge configuration
        foreach my $loPin_s ('DH', 'In')
        {
          # Table for mapping between configuration names
          my %loFunc2HwConf_h =
          (
            'DH'   => 'HwConfSignalEnable',
            'In'   => 'HwConfSignalStart'
          );

          # Get configuration values which depend on pin type
          my $loInitDutyCycle_s;
          my $loDutyIn_s;
          if ($loPin_s eq 'DH')
          {
            $loDutyIn_s = $loHlfBr_ph->{'InitDHDutyCycle'};
          }
          elsif ($loPin_s eq 'In')
          {
            $loDutyIn_s = $loHlfBr_ph->{'InitDutyCycle'};
          }

          my $loPeriodInit_s = $loHlfBrSignal_ph->{'InitPeriod'};

          # For normal input duty cycle we need a correction due to driver dead time to get correct duty
          my $loDeadTim_s = $loHlfBr_ph->{'HalfBridgeDrvDeadTim'};
          # Calculate half bridge specific correction factor for pwm duty cycle due to driver dead time
          # ((DeadTim [ns] * 0x8000 [100%]) / 1000 )
          my $loPwmDutyCorr_s = int((($loDeadTim_s * 0x8000) / 1000));

          # Correction of initial duty cycle
          my $loInitDutyInCorFac_s = int($loPwmDutyCorr_s / $loPeriodInit_s);
          $loInitDutyCycle_s = $loDutyIn_s + $loInitDutyInCorFac_s;
          if ($loInitDutyCycle_s > 0x8000)
          {
            $loInitDutyCycle_s = 0x8000;
          }
          elsif ($loDutyIn_s < $loInitDutyInCorFac_s)
          {
            $loInitDutyCycle_s = 0;
          }

          # Check if optional parameter is configured
          if ((exists $loHlfBr_ph->{'Port'.$loPin_s}) &&
              (defined $loHlfBr_ph->{'Port'.$loPin_s}))
          {
            # Rename connected to information for forwarding
            my $loConnector_s = $loHlfBr_ph->{'Port'.$loPin_s};
            $loConnector_s =~ s/PORT/PWM/;

            # Prepare name of pwm signal:
            # - dedicated pin: HlfBrBundleName_HlfBrName
            # - shared pin: HlfBrBundleName
            my $loPwmName_s = 'rba_IoExtFscHlfBr_'.$loHlfBrSignal_s;

            if ($loResShared_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{$loFunc2HwConf_h{$loPin_s}} != 1)
            {
              $loPwmName_s .= '_'.$loHlfBr_s;
            }

            # Check if shared pin is already configured
            if (exists $loHlfBrSignalPwm_h{$loPwmName_s.'_'.$loPin_s})
            {
              # Check connector
              if ($loHlfBrSignalPwm_h{$loPwmName_s.'_'.$loPin_s}{'rba_IoMcuPwm_Connector'}{'content'} ne $loConnector_s)
              {
                rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                                  $loHlfBrSignal_s,
                                                  'Shared pin usage active but "'.$loPin_s.'" connector information of "'.$loHlfBr_s.'"',
                                                  'is not identical to the rest of the bundle.');
              }
              # Check duty cycle
              if ($loHlfBrSignalPwm_h{$loPwmName_s.'_'.$loPin_s}{'rba_IoMcuPwm_InitDutyCycle'}{'content'} ne $loInitDutyCycle_s)
              {
                rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                                  $loHlfBrSignal_s,
                                                  'Shared pin usage active but "'.$loPin_s.'" init duty cycle information of "'.$loHlfBr_s.'"',
                                                  'is not identical to the rest of the bundle.');
              }
            }
            else
            {
              # Prepare pwm information to be pushed
              $loHlfBrSignalPwm_h{$loPwmName_s.'_'.$loPin_s} =
              {
                'FileRef'                       => 'rba_IoExtFscHlfBr_Forward_ext.pm',
                'Module'                        => 'rba_IoExtFscHlfBr',
                'rba_IoMcuPwm_SignalPwm__KEY'   => {'content' => $loPwmName_s.'_'.$loPin_s},
                'rba_IoMcuPwm_ChannelClass'     => {'content' => 'PWM_FIXED_PERIOD_SHIFTED'},
                'rba_IoMcuPwm_Connector'        => {'content' => $loConnector_s},
                'rba_IoMcuPwm_IdleState'        => {'content' => 'PWM_LOW'},
                'rba_IoMcuPwm_Polarity'         => {'content' => 'PWM_HIGH'},
                'rba_IoMcuPwm_InitDutyCycle'    => {'content' => $loInitDutyCycle_s},
                'rba_IoMcuPwm_InitPeriod'       => {'content' => $loHlfBrSignal_ph->{'InitPeriod'}},
                'rba_IoMcuPwm_MaxPeriod'        => {'content' => $loHlfBrSignal_ph->{'MaxPeriod'}},
                'rba_IoMcuPwm_MinPeriod'        => {'content' => $loHlfBrSignal_ph->{'MinPeriod'}},
                'rba_IoMcuPwm_ShiftContainer'   => 
                {
                  'FileRef'                              => 'rba_IoExtFscHlfBr_Forward_ext.pm',
                  'Module'                               => 'rba_IoExtFscHlfBr',
                  'rba_IoMcuPwm_ShiftContainer__KEY'     => {'content' => 'rba_IoMcuPwm_ShiftContainer'},
                  'rba_IoMcuPwm_ShiftSigGroupAlignment'  => {'content' => $loHlfBrSignalAlign_s},
                  'rba_IoMcuPwm_ShiftMasterChannel'      => {'content' => 'rba_IoExtFscHlfBr_'.$loHlfBrSignal_s.'_Master'},
                  'rba_IoMcuPwm_ShiftOffset'             => {'content' => 0},
                }
              };
            }
          }
          else
          {
            if ($loPin_s eq 'DH')
            {
              my $loPwmName_s = 'rba_IoExtFscHlfBr_'.$loHlfBrSignal_s.'_'.$loHlfBr_s;

              # Prepare pwm information to be pushed
              $loHlfBrSignalPwm_h{$loPwmName_s.'_'.$loPin_s} =
              {
                'FileRef'                       => 'rba_IoExtFscHlfBr_Forward_ext.pm',
                'Module'                        => 'rba_IoExtFscHlfBr',
                'rba_IoMcuPwm_SignalPwm__KEY'   => {'content' => $loPwmName_s.'_'.$loPin_s},
                'rba_IoMcuPwm_ChannelClass'     => {'content' => 'PWM_FIXED_PERIOD_SHIFTED'},
                'rba_IoMcuPwm_Connector'        => {'content' => 'NO_PORT_PIN'},
                'rba_IoMcuPwm_IdleState'        => {'content' => 'PWM_LOW'},
                'rba_IoMcuPwm_Polarity'         => {'content' => 'PWM_HIGH'},
                'rba_IoMcuPwm_InitDutyCycle'    => {'content' => $loInitDutyCycle_s},
                'rba_IoMcuPwm_InitPeriod'       => {'content' => $loHlfBrSignal_ph->{'InitPeriod'}},
                'rba_IoMcuPwm_MaxPeriod'        => {'content' => $loHlfBrSignal_ph->{'MaxPeriod'}},
                'rba_IoMcuPwm_MinPeriod'        => {'content' => $loHlfBrSignal_ph->{'MinPeriod'}},
                'rba_IoMcuPwm_MinPeriod'        => {'content' => $loHlfBrSignal_ph->{'MinPeriod'}},
                'rba_IoMcuPwm_Notification'     => {'content' => 'rba_IoExtFscHlfBr_Pwm_CallbackWrapper_'.$loHlfBrIdx_s},
                'rba_IoMcuPwm_ShiftContainer'   => 
                {
                  'FileRef'                              => 'rba_IoExtFscHlfBr_Forward_ext.pm',
                  'Module'                               => 'rba_IoExtFscHlfBr',
                  'rba_IoMcuPwm_ShiftContainer__KEY'     => {'content' => 'rba_IoMcuPwm_ShiftContainer'},
                  'rba_IoMcuPwm_ShiftSigGroupAlignment'  => {'content' => $loHlfBrSignalAlign_s},
                  'rba_IoMcuPwm_ShiftMasterChannel'      => {'content' => 'rba_IoExtFscHlfBr_'.$loHlfBrSignal_s.'_Master'},
                  'rba_IoMcuPwm_ShiftOffset'             => {'content' => 0},
                }
              };
            }
          }
        }

        # Increment HlfBr index
        $loHlfBrIdx_s++;
      }
      # rba_IoMcuPwm does expect a array - convertion of hash to array has to be done
      foreach my $loPwm_s (keys %loHlfBrSignalPwm_h)
      {
        # Add half bridge control signal to pwm forward information
        push @loPwm_a, $loHlfBrSignalPwm_h{$loPwm_s};
      }
    }

    my $loCfg_s = rba_IoExtFscHlfBr_Library::GetPbSuffix($loCfgSet_s);
    conf_process::Push(
    'rba_IoExtFscHlfBr',
    ['rba_IoMcuPwm'],
    {
      'rba_IoMcuPwm__KEY'      => {'content' => 'rba_IoMcuPwm'},
      'rba_IoMcuPwm_ConfigSet' =>
        {
          'rba_IoMcuPwm_ConfigSet__KEY'   => {'content' => 'rba_IoMcuPwm_ConfigSet'.$loCfg_s},
          'rba_IoMcuPwm_SignalPwm'        => \@loPwm_a,
        }
    },
    '/RB/RBA/rba_IoMcuPwm/EcucModuleDefs'
    );
  }
  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Pwm signal information forwarded successfully to rba_IoMcuPwm");
}

sub Forward2rba_IoExtFscSrv
{
  # Function parameters
  my $loCfg_ph         = $_[0];
  my $loDiag_ph        = $_[1];
  my $loUCode_ph       = $_[2];
  my $loResShared_ph   = $_[3];
  my $loCounter_ph     = $_[4];
  my $loReport_ph      = $_[5];

  rba_IoExtFscHlfBr_Library::DebugMsg("rba_IoExtFscHlfBr_Forward::Forward2rba_IoExtFscSrv");

  foreach my $loCfgSet_s (sort keys %{$loCfg_ph})
  {
    # Initialize variables
    my @loSequencer_a;
    my $loHlfBrIdx_s = 0;

    # Initialize signal index counter for current config set
    my $loHlfBrSignalPbIdx_s = 0;

    # Process all HlfBr signal bundles and extract FscSrv relevant information
    my $loHlfBrSignals_ph = $loCfg_ph->{$loCfgSet_s}{'SignalHlfBr'};
    foreach my $loHlfBrSignal_s (sort keys %{$loHlfBrSignals_ph})
    {
      # Get reference to current HlfBr bundle signal
      my $loHlfBrSignal_ph = $loHlfBrSignals_ph->{$loHlfBrSignal_s};

      # Go over the half-bridges related to this half bridge bundle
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
        # Get reference to diagnosis data set used by this half bridge
        my $loDiagSet_ph = $loDiag_ph->{$loDiagSet_s};

        # Get DeviceChannelSequencer to which this half bridge is assigned
        my $loHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loHlfBr_s};

        # Extract device information from HwConf and connected to signature and compare it with connected to information
        $loHlfBrDevChSeq_s =~ m/^DEV(\d+)CH\d+SEQ\d+$/;
        my $loHlfBrDevHwConf_s = $1;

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

        # Check if sequencer resource is already used by another half bridge bundle
        if ((exists $loHlfBrSeq_ph->{'used'}) &&
            (defined $loHlfBrSeq_ph->{'used'}) &&
            $loHlfBrSeq_ph->{'used'} ne $loHlfBrSignal_s)
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Sequencer "'.$loHlfBrDevChSeq_s.'" already used by signal "'.
                                            $loHlfBrSeq_ph->{'used'}.'".');
        }
        # Mark sequencer as used
        $loHlfBrSeq_ph->{'used'} = $loHlfBrSignal_s;

        # Get reference to hardware resource of current half bridge
        my $loHlfBrHw_ph = $loHlfBrSeq_ph->{$loHlfBr_s};

        # Check if hardware resource is already used by another half bridge
        if ((exists $loHlfBrHw_ph->{'used'}) &&
            (defined $loHlfBrHw_ph->{'used'}))
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Hardware resource "'.$loHlfBr_s.'" already used by signal "'.
                                            $loHlfBrHw_ph->{'used'}.'".');
        }
        # Mark hardware resource as used
        $loHlfBrHw_ph->{'used'} = $loHlfBrSignal_s;

        # Setup base forward information for this sequencer
        my $loFwdSequencer_ph =
        {
          'FileRef'                           => 'rba_IoExtFscHlfBr_Forward_ext.pm',
          'Module'                            => 'rba_IoExtFscHlfBr',
          'rba_IoExtFscSrv_Seq__KEY'          => {'content' => $loHlfBrDevChSeq_s },
          'rba_IoExtFscSrv_RegControlSplit'   => {'content' => 'enable'},
          'rba_IoExtFscSrv_SmartStart'        => {'content' => 'disable'},
          'rba_IoExtFscSrv_DacOffCompPre'     => {'content' => 72},   # ticks
          'rba_IoExtFscSrv_DacSettlingTime'   => {'content' => 2334}, # ns
          'rba_IoExtFscSrv_RegStatusReset'    => {'content' => 'reset'},
        };

        foreach my $loCounter_s (3, 4)
        {
          if (defined $loCounter_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{$loHlfBr_s}{$loCounter_s})
          {
            $loFwdSequencer_ph->{'rba_IoExtFscSrv_Cnt'.$loCounter_s.'Pre'}{'content'} =
              $loCounter_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{$loHlfBr_s}{$loCounter_s};
          }
        }

        # Add associated half bridge names to sequencer
        push @{$loFwdSequencer_ph->{'rba_IoExtFscSrv_Signal'}}, {'content' => $loHlfBr_s};

        # If interrupt handlers are configured they are implemented by rba_IoExtFscSrv
        foreach my $loInterrupt_s (sort keys %{$loCfg_ph->{$loCfgSet_s}{'Interrupt'}})
        {
          # Get reference to current interrupt
          my $loInterrupt_ph = $loCfg_ph->{$loCfgSet_s}{'Interrupt'}{$loInterrupt_s};

          # Setup forward information for this interrupt
          my $loFwdInterrupt_ph =
          {
            'FileRef'                    => 'rba_IoExtFscHlfBr_Forward_ext.pm',
            'Module'                     => 'rba_IoExtFscHlfBr',
            'rba_IoExtFscSrv_Int__KEY'   => {'content' => $loInterrupt_s},
            'rba_IoExtFscSrv_IntFunc'    => {'content' => $loInterrupt_ph->{'InterruptCallbackFunction'}},
            'rba_IoExtFscSrv_IntFile'    => {'content' => $loInterrupt_ph->{'InterruptCallbackHeaderfile'}}
          };

          # Add interrupts information to to sequencer of current half bridge
          push @{$loFwdSequencer_ph->{'rba_IoExtFscSrv_Int'}}, $loFwdInterrupt_ph;
        }
        # Interrupt handler section end

        # Forward sensitivity information to all FETs of the other sequencers to which this signal has be sensitive to
        # Go over the half-bridges related to this half bridge bundle
        foreach my $loFbkSensHlfBr_ph (@{$loHlfBrSignal_ph->{'HalfBridge'}})
        {
          # Get name of current half bridge
          my $loFbkSensHlfBr_s = $loFbkSensHlfBr_ph->{'HlfBrName'};
          # Get DeviceChannelSequencer to which this half bridge is assigned
          my $loFbkSensHlfBrDevChSeq_s = $loCfg_ph->{$loCfgSet_s}{'HwConfSig2Seq'}{$loFbkSensHlfBr_s};
          # Get reference to sequencer of current half bridge
          my $loFbkSensHlfBrHw_ph = $loCfg_ph->{$loCfgSet_s}{'HwConf'}{$loFbkSensHlfBrDevChSeq_s}{$loFbkSensHlfBr_s};

          if ($loFbkSensHlfBr_s ne $loHlfBr_s)
          {
            foreach my $loDriverType_s ('HS', 'LS')
            {
              my $loFbkSensDriver_s = $loFbkSensHlfBrHw_ph->{'HwConfSignal'.$loDriverType_s.'Fet'};
              # Setup base forward information for current driver
              my $loFwdFbkSensDriver_ph =
              {
                'FileRef'                                    => 'rba_IoExtFscHlfBr_Forward_ext.pm',
                'Module'                                     => 'rba_IoExtFscHlfBr',
                'rba_IoExtFscSrv_Driver__KEY'                => {'content' => $loFbkSensDriver_s},
                'rba_IoExtFscSrv_DriverDesc'                 => {'content' => 'Driver feedback used by half bridge "'.$loHlfBr_s.
                                                                 '" of HlfBr signal "'.$loHlfBrSignal_s.'"'},
                'rba_IoExtFscSrv_DriverFeedbackSensitivity'  => {'content' => 'vds'},
              };
              # Add current driver information to sequencer of current half bridge
              push @{$loFwdSequencer_ph->{'rba_IoExtFscSrv_Driver'}}, $loFwdFbkSensDriver_ph;
            }
          }
        }

        # Forward driver information used by current half bridge
        foreach my $loDriverType_s ('HS', 'LS')
        {
          # Get used driver hardware resource
          my $loDriver_s = $loHlfBrHw_ph->{'HwConfSignal'.$loDriverType_s.'Fet'};

          # Setup base forward information for current driver
          my $loFwdDriver_ph =
          {
            'FileRef'                                  => 'rba_IoExtFscHlfBr_Forward_ext.pm',
            'Module'                                   => 'rba_IoExtFscHlfBr',
            'rba_IoExtFscSrv_Driver__KEY'              => {'content' => $loDriver_s},
            'rba_IoExtFscSrv_DriverDesc'               => {'content' => 'Driver used by half bridge "'.$loHlfBr_s.
                                                           '" of HlfBr signal "'.$loHlfBrSignal_s.'"'},
            'rba_IoExtFscSrv_DriverRouting'            => {'content' => 'sequencer'},
            'rba_IoExtFscSrv_DriverInvert'             => {'content' => 'no'},
            'rba_IoExtFscSrv_DriverDrvEnSensitivity'   => {'content' => 'yes'},
            'rba_IoExtFscSrv_DriverSlewFalling'        => {'content' =>
                                                           $loHlfBr_ph->{'HalfBridgeSlewRate'.$loDriverType_s}},
            'rba_IoExtFscSrv_DriverSlewRising'         => {'content' =>
                                                           $loHlfBr_ph->{'HalfBridgeSlewRate'.$loDriverType_s}},
            'rba_IoExtFscSrv_DriverDiagFilterLength'   => {'content' => $loDiagSet_ph->{$loDriverType_s}{'DiagSetAdFdbkFilterLen'}},
            'rba_IoExtFscSrv_DriverDiagFilterType'     => {'content' => $loDiagSet_ph->{$loDriverType_s}{'DiagSetAdFdbkFilterTyp'}},
            'rba_IoExtFscSrv_DriverDiagDsblWin'        => {'content' => $loDiagSet_ph->{$loDriverType_s}{'DiagSetAdFdbkDsblWin'}},
            'rba_IoExtFscSrv_DriverThresholdVds'       => {'content' => 'e_'.$loDiagSet_ph->{$loDriverType_s}{'DiagSetBdFdbkThresVds'}},
            'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOffAT' => {'content' => 'false'},
            'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOffBT' => {'content' => 'false'},
            'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOnAT'  => {'content' => 'true'},
            'rba_IoExtFscSrv_DriverDiagSetAdFdbkVdsErrtabOnBT'  => {'content' => 'false'},
          };

          # High side specific options
          if ($loDriverType_s eq 'HS')
          {
            # Mapping information for conversion of configured value to FscSrv value. Values for microcode are different
            # therefore local instead of global mapping table used.
            my %loVdsRef2FscSrvMap_h =
            (
              'VBatt'    => 'VBatt',
              'VBoost'   => 'VBatt',
              'Drain_HS' => 'HS'
            );

            $loFwdDriver_ph->{'rba_IoExtFscSrv_DriverFwDeadTime'}                   = {'content' => $loHlfBr_ph->{'HalfBridgeDrvDeadTim'}};
            $loFwdDriver_ph->{'rba_IoExtFscSrv_DriverFw'}                           = {'content' => $loHlfBrHw_ph->{'HwConfSignalLSFet'}};
            $loFwdDriver_ph->{'rba_IoExtFscSrv_DriverFwMode'}                       = {'content' => 'manual'};
            $loFwdDriver_ph->{'rba_IoExtFscSrv_DriverVdsRef'}                       = {'content' =>
                                                                                       $loVdsRef2FscSrvMap_h{$loDiagSet_ph->{'DiagSetRefVolt'}}};
            $loFwdDriver_ph->{'rba_IoExtFscSrv_DriverThresholdVsrc'}                = {'content' => 'e_'.$loDiagSet_ph->{$loDriverType_s}{'DiagSetBdFdbkThresVsrc'}};
            $loFwdDriver_ph->{'rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOffAT'} = {'content' => 'false'};
            $loFwdDriver_ph->{'rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOffBT'} = {'content' => 'false'};
            $loFwdDriver_ph->{'rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOnAT'}  = {'content' => 'false'};
            $loFwdDriver_ph->{'rba_IoExtFscSrv_DriverDiagSetAdFdbkVsrcErrtabOnBT'}  = {'content' => 'false'};
          }
          # Low side specific options

          # Add current driver information to sequencer of current half bridge
          push @{$loFwdSequencer_ph->{'rba_IoExtFscSrv_Driver'}}, $loFwdDriver_ph;
        }
        # Driver section end

        # If current limitation is configured a current comparator is needed
        # Check if current comparator settings are available AND hardware resource is configured
        if (((exists $loHlfBrSignal_ph->{'CurrLimit'}) && (defined $loHlfBrSignal_ph->{'CurrLimit'})) &&
            ((exists $loHlfBrHw_ph->{'HwConfSignalSense'}) && (defined $loHlfBrHw_ph->{'HwConfSignalSense'})))
        {
          # Get reference to current limitation object
          my $loCurrLimit_ph = $loHlfBrSignal_ph->{'CurrLimit'};

          # Get current measurement filter time
          my $loCurFilterTim_s = $loCurrLimit_ph->{'SignalHlfBrCurrLimitCurrCompFilterLen'};

          foreach my $loDriverType_s ('HS', 'LS')
          {
            # Get diagnosis timings
            my $loDisWinTim_s = $loDiagSet_ph->{$loDriverType_s}{'DiagSetAdFdbkDsblWin'};
            my $loAdFilterTim_s = $loDiagSet_ph->{$loDriverType_s}{'DiagSetAdFdbkFilterLen'};
            
            # Check timing condition for current limitation vs auto diagnosis in SCB case
            if ($loCurFilterTim_s < $loAdFilterTim_s + $loDisWinTim_s)
            {
              rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                                $loHlfBrSignal_s,
                                                'Current measurement filter time to small (shorter than disable window)');
            }
          }

          # Setup forward information for the current comparator
          my $loFwdCurrComp_ph =
          {
            'FileRef'                            => 'rba_IoExtFscHlfBr_Forward_ext.pm',
            'Module'                             => 'rba_IoExtFscHlfBr',
            'rba_IoExtFscSrv_CurrComp__KEY'      => {'content' =>
                                                      $loHlfBrHw_ph->{'HwConfSignalSense'}},
            'rba_IoExtFscSrv_CurrCompDesc'       => {'content' =>
                                                      'Current comparator for current limitation of HlfBr signal "'.
                                                      $loHlfBrSignal_s.'"'},
            'rba_IoExtFscSrv_CurrCompFilterLen'  => {'content' =>
                                                      $loCurrLimit_ph->{'SignalHlfBrCurrLimitCurrCompFilterLen'}},
            'rba_IoExtFscSrv_CurrCompFilterType' => {'content' =>
                                                      $loCurrLimit_ph->{'SignalHlfBrCurrLimitCurrCompFilterType'}},
            'rba_IoExtFscSrv_CurrCompGain'       => {'content' =>
                                                      $loCurrLimit_ph->{'SignalHlfBrCurrLimitCurrCompGain'}},
            'rba_IoExtFscSrv_CurrCompResistance' => {'content' =>
                                                      $loCurrLimit_ph->{'SignalHlfBrCurrLimitCurrCompResistance'}},
            'rba_IoExtFscSrv_CurrCompValue'      => {'content' =>
                                                      $loCurrLimit_ph->{'SignalHlfBrCurrLimitThres'}}
          };

          # Add current comparator information to sequencer of current half bridge
          push @{$loFwdSequencer_ph->{'rba_IoExtFscSrv_CurrComp'}}, $loFwdCurrComp_ph;
        }
        # If only hw resources or only current limitation settings are configured we threat this as misconfiguration
        elsif (((!exists $loHlfBrHw_ph->{'HwConfSignalSense'}) || (!defined $loHlfBrHw_ph->{'HwConfSignalSense'})) &&
               ((exists $loHlfBrSignal_ph->{'CurrLimit'}) && (defined $loHlfBrSignal_ph->{'CurrLimit'})))
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Hardware resources settings missing.');
        }
        elsif (((!exists $loHlfBrSignal_ph->{'CurrLimit'}) || (!defined $loHlfBrSignal_ph->{'CurrLimit'})) &&
               ((exists $loHlfBrHw_ph->{'HwConfSignalSense'}) && (defined $loHlfBrHw_ph->{'HwConfSignalSense'})))
        {
          rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                            $loHlfBrSignal_s,
                                            'Current limitation settings missing.');
        }
        # Current limitation section end

        # Forward communication information used by current half bridge
        # Pin to flag mapping table
        my %loComMap_h =
        (
          'InternalIdle'         => {'flag' => 'Idle', 'flagtype' => 'flagbit'},
          'InternalFw'           => {'flag' => 'Fw',   'flagtype' => 'flagbit'},
          'InternalSync'         => {'flag' => 'Sync', 'flagtype' => 'flagbit'},
          'HwConfSignalEnable'   => {'flag' => 'DH',   'flagtype' => 'input',   'spi' => 'CTRLREG'},
          'HwConfSignalStart'    => {'flag' => 'In',   'flagtype' => 'flagpin', 'spi' => 'DRAM'}
        );

        # Check all communication signals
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
              # Setup access method forward information
              my $loFwdMethod_ph =
              {
                'FileRef'                         => 'rba_IoExtFscHlfBr_Forward_ext.pm',
                'Module'                          => 'rba_IoExtFscHlfBr',
                'rba_IoExtFscSrv_Method__KEY'     => {'content' => 'FSCHLFBR_'.$loHlfBrDevChSeq_s.'_SETCTRLREG'},
                'rba_IoExtFscSrv_MethodBufFile'   => {'content' => 'rba_IoExtFscHlfBr.h'},
                'rba_IoExtFscSrv_MethodBufName'   => {'content' => 'rba_IoExtFscHlfBr_xHlfBrInfo_ast['.$loHlfBrIdx_s.'].xCtrlReg_u16'},
                'rba_IoExtFscSrv_MethodDir'       => {'content' => 'write'},
                'rba_IoExtFscSrv_MethodNbr'       => {'content' => '1'}
              };

              # Add method information to sequencer of current half bridge
              push @{$loFwdSequencer_ph->{'rba_IoExtFscSrv_Method'}}, $loFwdMethod_ph;
            }
            # Communication via dram over spi
            elsif ($loComMap_h{$loPin_s}{'spi'} eq 'DRAM')
            {
              # Currently not supported - therefore error message is thrown
              rba_IoExtFscHlfBr_Library::ErrMsg($loCfgSet_s,
                                                $loHlfBrSignal_s,
                                                'Communication mechanism used for '.$loPin_s.' not yet supported.');
            }
          }
          # Communication is done using flags
          else
          {
            # Setup flag name depending on whether pin is shared or not
            my $loFlagBase_s = 'HLFBR_'.$loHlfBrSignal_s;
            if (($loComMap_h{$loPin_s}{'flagtype'} ne 'flagbit') &&
                ($loResShared_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{$loPin_s} != 1))
            {
              $loFlagBase_s .= '_'.$loHlfBr_s;
            }

            # Setup base forward information for flag
            my $loFwdFlag_ph =
            {
              'FileRef'                        => 'rba_IoExtFscHlfBr_Forward_ext.pm',
              'Module'                         => 'rba_IoExtFscHlfBr',
              'rba_IoExtFscSrv_Flag__KEY'      => {'content' => $loFlagBase_s.'_'.$loComMap_h{$loPin_s}{'flag'}},
              'rba_IoExtFscSrv_FlagPolarity'   => {'content' => 'no'},
              'rba_IoExtFscSrv_FlagType'       => {'content' => $loComMap_h{$loPin_s}{'flagtype'}}
            };

            if ($loComMap_h{$loPin_s}{'flagtype'} ne 'flagbit')
            {
              $loFwdFlag_ph->{'rba_IoExtFscSrv_FlagName'} = {'content' => $loHlfBrHw_ph->{$loPin_s}};
            }
            if ($loComMap_h{$loPin_s}{'flagtype'} eq 'flagpin')
            {
              $loFwdFlag_ph->{'rba_IoExtFscSrv_FlagState'} = {'content' => 'active'};
            }

            # Add flag information to sequencer of current half bridge
            push @{$loFwdSequencer_ph->{'rba_IoExtFscSrv_Flag'}}, $loFwdFlag_ph;
          }
        }
        # Communication section end

        # Diagnosis communication section
        # Request methods to periodically get the diagnosis information
        # Setup access method forward information
        my $loFwdMethod_ph =
        {
          'FileRef'                         => 'rba_IoExtFscHlfBr_Forward_ext.pm',
          'Module'                          => 'rba_IoExtFscHlfBr',
          'rba_IoExtFscSrv_Method__KEY'     => {'content' => 'FSCHLFBR_'.$loHlfBrDevChSeq_s.'_DIAG'},
          'rba_IoExtFscSrv_MethodBufFile'   => {'content' => 'rba_IoExtFscHlfBr.h'},
          'rba_IoExtFscSrv_MethodBufName'   => {'content' => 'rba_IoExtFscHlfBr_xHlfBrInfo_ast['.$loHlfBrIdx_s.'].xStatusReg_u16'},
          'rba_IoExtFscSrv_MethodDir'       => {'content' => 'read'},
          'rba_IoExtFscSrv_MethodNbr'       => {'content' => '1'}
        };

        # Add method information to sequencer of current half bridge
        push @{$loFwdSequencer_ph->{'rba_IoExtFscSrv_Method'}}, $loFwdMethod_ph;
        # Diagnosis communication section end

        # Get reference to microcode of current sequencer
        my $loSeqUCode_ph = $loUCode_ph->{$loCfgSet_s}{$loHlfBrSignal_s}{$loHlfBr_s};

        # Forward microcode including meta information
        foreach my $loUCodeSection_s (sort keys %{$loSeqUCode_ph})
        {
          if ($loSeqUCode_ph->{$loUCodeSection_s}{'forward'} eq 'yes')
          {
            # Setup base forward information for code
            my $loFwdCodeSection_ph =
            {
              'FileRef'                      => 'rba_IoExtFscHlfBr_Forward_ext.pm',
              'Module'                       => 'rba_IoExtFscHlfBr',
              'rba_IoExtFscSrv_Code__KEY'    => {'content' => $loUCodeSection_s},
              'rba_IoExtFscSrv_CodeDesc'     => {'content' => '['.$loHlfBr_s.'] '.$loUCodeSection_s.' section'},
              'rba_IoExtFscSrv_CodeString'   => {'content' => $loSeqUCode_ph->{$loUCodeSection_s}{'content'}},
            };

            # If section has specified an entry label, pass it to rba_IoExtFscSrv
            if ((exists $loSeqUCode_ph->{$loUCodeSection_s}{'entryLabel'}) &&
                (defined $loSeqUCode_ph->{$loUCodeSection_s}{'entryLabel'}))
            {
              $loFwdCodeSection_ph->{'rba_IoExtFscSrv_CodeEntry'}  = {'content' =>
                                                                      $loSeqUCode_ph->{$loUCodeSection_s}{'entryLabel'}};
            }

            # If section has specified any define requests, pass it to rba_IoExtFscSrv
            if ((exists $loSeqUCode_ph->{$loUCodeSection_s}{'defineRequest'}) &&
                (defined $loSeqUCode_ph->{$loUCodeSection_s}{'defineRequest'}))
            {
              $loFwdCodeSection_ph->{'rba_IoExtFscSrv_CodeDefine'}  = $loSeqUCode_ph->{$loUCodeSection_s}{'defineRequest'};
            }

            # Add code section to sequencer of current half bridge
            push @{$loFwdSequencer_ph->{'rba_IoExtFscSrv_Code'}}, $loFwdCodeSection_ph;
          }
        }
        # Microcode section end

        # Add sequencer
        push @loSequencer_a, $loFwdSequencer_ph;

        # Increment HlfBr index
        $loHlfBrIdx_s++;
      }
      # Increment signal index for current config set
      $loHlfBrSignalPbIdx_s++;
    }

    my $loCfg_s = rba_IoExtFscHlfBr_Library::GetPbSuffix($loCfgSet_s);
     conf_process::Push(
    'rba_IoExtFscHlfBr',
    ['rba_IoExtFscSrv'],
    {
      'rba_IoExtFscSrv__KEY'   => {'content' => 'rba_IoExtFscSrv'},
      'rba_IoExtFscSrv_ConfigSet' =>
        {
          'rba_IoExtFscSrv_ConfigSet__KEY'    => {'content' => 'rba_IoExtFscSrv_ConfigSet'.$loCfg_s},
          'rba_IoExtFscSrv_Seq'               => \@loSequencer_a,
        }
    },
    '/RB/RBA/rba_IoExtFscSrv/EcucModuleDefs'
    );
  }

  rba_IoExtFscHlfBr_Library::Report($loReport_ph, "LOG", "Signal information forwarded successfully to rba_IoExtFscSrv");
}

#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
  return(1);
}

