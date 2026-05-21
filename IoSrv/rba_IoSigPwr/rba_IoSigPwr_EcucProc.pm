#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#

package rba_IoSigPwr_EcucProc;
use strict;
use warnings;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to forward configuration data
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
  # Create initial log entry
  my $nameAction_s = 'rba_IoSigPwr_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigPwr');

  my $config_ph;

  # Check if configuration is available
  if(defined $ecuc_ph)
  {
    $config_ph->{'General'}          = GetGeneral($nameAction_s, $ecuc_ph);
    $config_ph->{'PwrDevices'}       = GetPowerDevice($nameAction_s, $ecuc_ph);
    $config_ph->{'DeviceValidation'} = GetDeviceValidation($nameAction_s, $ecuc_ph,
                                                                          $config_ph->{'General'});
    $config_ph->{'PvmtDevices'}      = GetPvmtDevices($nameAction_s, $ecuc_ph,
                                                                     $config_ph->{'General'});
    $config_ph->{'PvmtMainSignal'}   = GetPvmtMainSignal($nameAction_s, $ecuc_ph,
                                                                        $config_ph->{'General'},
                                                                        $config_ph->{'PvmtDevices'});
    $config_ph->{'ConfigSet'}        = GetConfigSet($nameAction_s, $ecuc_ph,
                                                                   $config_ph->{'General'},
                                                                   $config_ph->{'PvmtDevices'},
                                                                   $config_ph->{'PvmtMainSignal'});
    # Forward data
    ForwardToDevices($nameAction_s, $config_ph->{'General'},
                                    $config_ph->{'ConfigSet'},
                                    $config_ph->{'PwrDevices'},
                                    $config_ph->{'PvmtDevices'},
                                    $config_ph->{'PvmtMainSignal'});

    conf_process::Log("Forwarding finished.");
  }
  else
  {
    conf_process::Log("Found empty module configuration -> suppressing forwarding");
  }

  # Create final log entry
  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToDevices: Pushes configuration data to the registered device modules
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the general configuration hash [IN]
# $_[2]: Reference to the configuration hash [IN]
# $_[3]: Reference to (already prepared) power supply device list [IN]
# $_[4]: Reference to (already prepared) PVMT device list [IN]
# $_[5]: Reference to (already prepared) main PVMT signal configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToDevices
{
  my $nameAction_s      = $_[0];
  my $general_ph        = $_[1];
  my $configSet_ph      = $_[2];
  my $pwrDevs_ph        = $_[3];
  my $pvmtDevs_ph       = $_[4];
  my $pvmtSignalMain_ph = $_[5];

  # Check if configuration is available
  if(defined $general_ph && defined $configSet_ph)
  {
    #-----------------------------------------------------------------------------------------------
    # Forward to IoExtDev Device - if Mrly is configured
    #-----------------------------------------------------------------------------------------------

    my $numSigIdMrlyTypeDefines_s     = 0;
    my $numSigIdVltSplyTypeDefines_s  = 0;
    my @signalIdMrlyNamestore_a       = '';
    my @signalIdVltSplyNamestore_a    = '';
    my %signalIdNoName_h;
    # Loop over all post-build configurations (in alphabetic order)
    foreach my $nameConfigSet_s ( sort ( keys( %{$configSet_ph} ) ) )
    {
      # Get the post-build dataset's ID
      my $postBuildCfgID_s = $configSet_ph->{$nameConfigSet_s}{'ConfName'};

      #-----------------------------------------------------------------------------------------------
      # Forward to EcuM - Always forward the wakeup events to EcuM.
      #-----------------------------------------------------------------------------------------------
      # Get the power device name in camelcase. There should only be one!
      my $devName_s;
      foreach my $pwrDevName_s ( sort ( keys( %{$pwrDevs_ph} ) ) )
      {
        $devName_s = $pwrDevName_s;
      }

      if (exists $pwrDevs_ph->{$devName_s}{'rba_IoSigPwr_WakEvents'})
      {
        my @ecucEcuMMain_a;

        # Extract the hash containing the PVMT signals
        my $wakeupEvents_pa = $pwrDevs_ph->{$devName_s}{'rba_IoSigPwr_WakEvents'};
        foreach my $wakEvent_s (@{$wakeupEvents_pa})
        {

            my @ecucEcuM_a;
            my %pushDataEcuM3_h =
            (
              "EcuMWakeupSource__KEY" =>   {'content' => 'RBAIOSIGPWR'.$wakEvent_s},
            );
            push( @ecucEcuM_a, \%pushDataEcuM3_h);

            my %pushDataEcuM2_h =
            (
              "EcuMCommonConfiguration__KEY"   =>  { 'content' => "EcuMCommonConfiguration"},
              "EcuMWakeupSource" =>   [@ecucEcuM_a],
            );
            push( @ecucEcuMMain_a, \%pushDataEcuM2_h);
        }
        conf_process::Push
        (
          'rba_IoSigPwr',
          ['EcuM'],
          {
            'EcuM__KEY' => {content => 'EcuM'},
            'EcuMConfiguration' =>
            {
              'EcuMConfiguration__KEY' => {content => "EcuMConfiguration".$postBuildCfgID_s},
              'EcuMCommonConfiguration' => [@ecucEcuMMain_a],
            },
          },
          '/AUTOSAR_EcuM/EcucModuleDefs'
        );
        conf_process::Log("Registered rba_IoSigPwr in EcuM.");
      }

      if (exists $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'})
      {
        # Setup the array that will take all the Main Relay signals found in the configuration
        my @ecucMrlySignals_a;
        my @ecucIoDiagMrly_a;

        # Get the power device name in camelcase. There should only be one!
        my $devName_s;
        foreach my $pwrDevName_s ( sort ( keys( %{$pwrDevs_ph} ) ) )
        {
          $devName_s = $pwrDevName_s;
        }
        $devName_s  =~ s/(\w+)/\u\L$1/g;

        # Loop over all Main Relay signals in the internal hash (in alphabetic order)
        foreach my $nameMrlySignal_s ( sort ( keys( %{$configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}} ) ) )
        {
          # Get a reference to the hash of this particular Main Relay signal in the internal hash
          my $mrlySignal_ph = $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s};

          if (grep {$_ eq $nameMrlySignal_s} @signalIdMrlyNamestore_a)
          {
            # do nothing to increment the signal identifier for IoDiagPwr.

            my %pushDataIoDiagMrlyIdNo_h =
            (
              "rba_IoDiagPwr_SignalMrly__KEY"   =>  { 'content' => $nameMrlySignal_s },
              "rba_IoDiagPwr_SignalIdentifier"  =>  { 'content' => $signalIdNoName_h{$nameMrlySignal_s} },
            );
            push( @ecucIoDiagMrly_a, \%pushDataIoDiagMrlyIdNo_h);
          }
          else
          {
            $signalIdNoName_h{$nameMrlySignal_s} = $numSigIdMrlyTypeDefines_s;
            # insert the signal name into the array.
            $signalIdMrlyNamestore_a[$numSigIdMrlyTypeDefines_s] = $nameMrlySignal_s;
            my %pushDataIoDiagMrlyIdNo_h =
            (
              "rba_IoDiagPwr_SignalMrly__KEY"  =>  { 'content' => $nameMrlySignal_s },
              "rba_IoDiagPwr_SignalIdentifier" =>  { 'content' => $signalIdNoName_h{$nameMrlySignal_s} },
            );
            push( @ecucIoDiagMrly_a, \%pushDataIoDiagMrlyIdNo_h);
            $numSigIdMrlyTypeDefines_s += 1;
          }

          my %pushData_h =
          (
            "rba_IoExt".$devName_s."_SignalMrly__KEY"  =>  { 'content' => $nameMrlySignal_s },
            "rba_IoExt".$devName_s."_ConnectedTo"      =>  { 'content' => $mrlySignal_ph->{'rba_IoSigPwr_ConnectedTo'} },
          );
          # Add the EcuC parameters for this PWM signal to the array of PWM signals
          push( @ecucMrlySignals_a, \%pushData_h );

          my %pushDataIoDiag_h =
          (
            "rba_IoDiagPwr_SignalMrly__KEY"   =>  { 'content' => $nameMrlySignal_s },
            "rba_IoDiagPwr_ConnectedTo"       =>  { 'content' => $mrlySignal_ph->{'rba_IoSigPwr_ConnectedTo'} },
            "rba_IoDiagPwr_RtePortGeneration" =>  { 'content' => $mrlySignal_ph->{'rba_IoSigPwr_RtePortGeneration'} },
          );
          push( @ecucIoDiagMrly_a, \%pushDataIoDiag_h);
          ######## rba_IoDiagPwr_DiagDemEventOL ########
          my %pushDataIoDiagOL_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DiagDemEventOL'})
          {
            %pushDataIoDiagOL_h =
            (
            "rba_IoDiagPwr_SignalMrly__KEY"   =>  { 'content' => $nameMrlySignal_s },
              "rba_IoDiagPwr_DiagDemEventOL"  =>  { 'content' => $mrlySignal_ph->{'rba_IoSigPwr_DiagDemEventOL'} },
            );
            push( @ecucIoDiagMrly_a, \%pushDataIoDiagOL_h);
          }
          ######## rba_IoDiagPwr_DiagDemEventSCB ########
          my %pushDataIoDiagSCB_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DiagDemEventSCB'})
          {
            %pushDataIoDiagSCB_h =
            (
            "rba_IoDiagPwr_SignalMrly__KEY"    =>  { 'content' => $nameMrlySignal_s },
              "rba_IoDiagPwr_DiagDemEventSCB"  =>  { 'content' => $mrlySignal_ph->{'rba_IoSigPwr_DiagDemEventSCB'} },
            );
            push( @ecucIoDiagMrly_a, \%pushDataIoDiagSCB_h);
          }
          ######## rba_IoDiagPwr_DiagDemEventSCG ########
          my %pushDataIoDiagSCG_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DiagDemEventSCG'})
          {
            %pushDataIoDiagSCG_h =
            (
            "rba_IoDiagPwr_SignalMrly__KEY"    =>  { 'content' => $nameMrlySignal_s },
              "rba_IoDiagPwr_DiagDemEventSCG"  =>  { 'content' => $mrlySignal_ph->{'rba_IoSigPwr_DiagDemEventSCG'} },
            );
            push( @ecucIoDiagMrly_a, \%pushDataIoDiagSCG_h);
          }
          ######## rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_MRLY_OL ########
          my %pushDataIoDiagOL_DynCreate_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_OL'})
          {
            if (($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_OL'} eq 'Standard')
              || ($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_OL'} eq 'Disabled'))
            {
              %pushDataIoDiagOL_DynCreate_h =
              (
                "rba_IoDiagPwr_SignalMrly__KEY"    =>  { 'content' => $nameMrlySignal_s },
                "rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_MRLY_OL"  =>  { 'content' => $mrlySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_OL'} },
              );
              push( @ecucIoDiagMrly_a, \%pushDataIoDiagOL_DynCreate_h);
            }
          }
          ######## rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCB ########
          my %pushDataIoDiagSCB_DynCreate_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCB'})
          {
            if (($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCB'} eq 'Standard')
              || ($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCB'} eq 'Disabled'))
            {
              %pushDataIoDiagSCB_DynCreate_h =
              (
                "rba_IoDiagPwr_SignalMrly__KEY"    =>  { 'content' => $nameMrlySignal_s },
                "rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCB"  =>  { 'content' => $mrlySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCB'} },
              );
              push( @ecucIoDiagMrly_a, \%pushDataIoDiagSCB_DynCreate_h);
            }
          }
          ######## rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCG ########
          my %pushDataIoDiagSCG_DynCreate_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCG'})
          {
            if (($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCG'} eq 'Standard')
                 || ($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCG'} eq 'Disabled'))
            {
              %pushDataIoDiagSCG_DynCreate_h =
              (
                "rba_IoDiagPwr_SignalMrly__KEY"    =>  { 'content' => $nameMrlySignal_s },
                "rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCG"  =>  { 'content' => $mrlySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCG'} },
              );
              push( @ecucIoDiagMrly_a, \%pushDataIoDiagSCG_DynCreate_h);
            }
          }
        }

        #-----------------------------------------------------------------------------------------------
        # Forward to IoExtDev API - if diagnosis API is active in Pwr.
        #-----------------------------------------------------------------------------------------------
        conf_process::Push(
          "rba_IoSigPwr",
          ["rba_IoExt".$devName_s.""],
          {
            "rba_IoExt".$devName_s."__KEY"      => {content => "rba_IoExt".$devName_s.""},
            "rba_IoExt".$devName_s."_ConfigSet" =>
            {
              "rba_IoExt".$devName_s."_ConfigSet__KEY" => {content => "rba_IoExt".$devName_s."_ConfigSet".$postBuildCfgID_s},
              "rba_IoExt".$devName_s."_SignalMrly"      => [@ecucMrlySignals_a],
            },
          },
          "/RB/RBA/rba_IoExt".$devName_s."/EcucModuleDefs"
        );

        # Check if diagnosis API has been enabled
        if ( $general_ph->{'rba_IoSigPwr_DiagApi'} == 1 )
        {
          #-----------------------------------------------------------------------------------------------
          # Forward to DiagPwr API - if diagnosis API is active in Pwr.
          #-----------------------------------------------------------------------------------------------
          conf_process::Push
          (
            'rba_IoSigPwr',
            ['rba_IoDiagPwr'],
            {
              'rba_IoDiagPwr__KEY'      => {content => 'rba_IoDiagPwr'},
              'rba_IoDiagPwr_ConfigSet' =>
              {
                'rba_IoDiagPwr_ConfigSet__KEY'  => {content => "rba_IoDiagPwr_ConfigSet".$postBuildCfgID_s},
                'rba_IoDiagPwr_SignalMrly'      => [@ecucIoDiagMrly_a],
              },
            },
            '/RB/RBA/rba_IoDiagPwr/EcucModuleDefs'
          );
          conf_process::Log("Registered rba_IoDiagPwr in rba_IoDiagPwr.");
        }
      }

      #-----------------------------------------------------------------------------------------------
      # Forward to IoExtDev Device - if VltSply is configured
      #-----------------------------------------------------------------------------------------------
      if (exists $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'})
      {
        # Setup the array that will take all the PWM signals found in the configuration
        my @ecucVltSplySignals_a;
        my @ecucIoDiagVltSply_a;

        # Get the power device name in camelcase. There should only be one!
        my $devName_s;
        foreach my $pwrDevName_s ( sort ( keys( %{$pwrDevs_ph} ) ) )
        {
          $devName_s = $pwrDevName_s;
        }
        $devName_s  =~ s/(\w+)/\u\L$1/g;

        # Loop over all Voltage Supply signals in the internal hash (in alphabetic order)
        foreach my $nameVltSplySignal_s ( sort ( keys( %{$configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}} ) ) )
        {
          # Get a reference to the hash of this particular Voltage Supply signal in the internal hash
          my $vltSplySignal_ph = $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s};

          if (grep {$_ eq $nameVltSplySignal_s} @signalIdVltSplyNamestore_a)
          {
            # do nothing.
            my %pushDataIoDiagVltSplyIdNo_h =
            (
              "rba_IoDiagPwr_SignalVltSply__KEY"  =>  { 'content' => $nameVltSplySignal_s },
              "rba_IoDiagPwr_SignalIdentifier"    =>  { 'content' => $signalIdNoName_h{$nameVltSplySignal_s} },
            );
            push( @ecucIoDiagVltSply_a, \%pushDataIoDiagVltSplyIdNo_h);
          }
          else
          {
            $signalIdNoName_h{$nameVltSplySignal_s} = $numSigIdVltSplyTypeDefines_s;
            # insert the header file into the array.
            $signalIdVltSplyNamestore_a[$numSigIdVltSplyTypeDefines_s] = $nameVltSplySignal_s;
            my %pushDataIoDiagVltSplyIdNo_h =
            (
              "rba_IoDiagPwr_SignalVltSply__KEY"  =>  { 'content' => $nameVltSplySignal_s },
              "rba_IoDiagPwr_SignalIdentifier"    =>  { 'content' => $signalIdNoName_h{$nameVltSplySignal_s} },
            );
            push( @ecucIoDiagVltSply_a, \%pushDataIoDiagVltSplyIdNo_h);
            $numSigIdVltSplyTypeDefines_s += 1;
          }

          my %pushData_h =
          (
            "rba_IoExt".$devName_s."_SignalVltSply__KEY"  =>  { 'content' => $nameVltSplySignal_s },
            "rba_IoExt".$devName_s."_ConnectedTo"         =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_ConnectedTo'} },
          );
          # Add the EcuC parameters for this Voltage Supply to the array of Voltage Supply signals
          push( @ecucVltSplySignals_a, \%pushData_h );

          my %pushDataIoDiag_h =
          (
            "rba_IoDiagPwr_SignalVltSply__KEY"  =>  { 'content' => $nameVltSplySignal_s },
            "rba_IoDiagPwr_ConnectedTo"         =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_ConnectedTo'} },
            "rba_IoDiagPwr_RtePortGeneration"   =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_RtePortGeneration'} },
          );
          push( @ecucIoDiagVltSply_a, \%pushDataIoDiag_h);
          ######## rba_IoDiagPwr_DiagDemEvenCollErr ########
          my %pushDataIoDiagCollErr_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DiagDemEventCollErr'})
          {
            %pushDataIoDiagCollErr_h =
            (
            "rba_IoDiagPwr_SignalVltSply__KEY"     =>  { 'content' => $nameVltSplySignal_s },
              "rba_IoDiagPwr_DiagDemEventCollErr"  =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventCollErr'} },
            );
            push( @ecucIoDiagVltSply_a, \%pushDataIoDiagCollErr_h);
          }
          ######## rba_IoDiagPwr_DiagDemEventOT ########
          my %pushDataIoDiagOT_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DiagDemEventOT'})
          {
            %pushDataIoDiagOT_h =
            (
            "rba_IoDiagPwr_SignalVltSply__KEY"   =>  { 'content' => $nameVltSplySignal_s },
              "rba_IoDiagPwr_DiagDemEventOT"     =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventOT'} },
            );
            push( @ecucIoDiagVltSply_a, \%pushDataIoDiagOT_h);
          }
          ######## rba_IoDiagPwr_DiagDemEventOV ########
          my %pushDataIoDiagOverVoltage_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DiagDemEventOV'})
          {
            %pushDataIoDiagOverVoltage_h =
            (
            "rba_IoDiagPwr_SignalVltSply__KEY"   =>  { 'content' => $nameVltSplySignal_s },
              "rba_IoDiagPwr_DiagDemEventOV"     =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventOV'} },
            );
            push( @ecucIoDiagVltSply_a, \%pushDataIoDiagOverVoltage_h);
          }
          ######## rba_IoDiagPwr_DiagDemEventUV ########
          my %pushDataIoDiagUnderVoltage_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DiagDemEventUV'})
          {
            %pushDataIoDiagUnderVoltage_h =
            (
            "rba_IoDiagPwr_SignalVltSply__KEY"   =>  { 'content' => $nameVltSplySignal_s },
              "rba_IoDiagPwr_DiagDemEventUV"     =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventUV'} },
            );
            push( @ecucIoDiagVltSply_a, \%pushDataIoDiagUnderVoltage_h);
          }
          ######## rba_IoDiagPwr_DiagDemEventSCG ########
          my %pushDataIoDiagSCG_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DiagDemEventSCG'})
          {
            %pushDataIoDiagSCG_h =
            (
            "rba_IoDiagPwr_SignalVltSply__KEY"   =>  { 'content' => $nameVltSplySignal_s },
              "rba_IoDiagPwr_DiagDemEventSCG"    =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventSCG'} },
            );
            push( @ecucIoDiagVltSply_a, \%pushDataIoDiagSCG_h);
          }
          ######## rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_CollErr ########
          my %pushDataIoDiagCollErr_DynCreate_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_CollErr'})
          {
            if (($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_CollErr'} eq 'Standard')
              || ($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_CollErr'} eq 'Disabled'))
            {
              %pushDataIoDiagCollErr_DynCreate_h =
              (
                "rba_IoDiagPwr_SignalVltSply__KEY"    =>  { 'content' => $nameVltSplySignal_s },
                "rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_CollErr"  =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_CollErr'} },
              );
              push( @ecucIoDiagVltSply_a, \%pushDataIoDiagCollErr_DynCreate_h);
            }
          }
          ######## rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OT ########
          my %pushDataIoDiagOT_DynCreate_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OT'})
          {
            if (($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OT'} eq 'Standard')
              || ($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OT'} eq 'Disabled'))
            {
              %pushDataIoDiagOT_DynCreate_h =
              (
                "rba_IoDiagPwr_SignalVltSply__KEY"    =>  { 'content' => $nameVltSplySignal_s },
                "rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OT"  =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OT'} },
              );
              push( @ecucIoDiagVltSply_a, \%pushDataIoDiagOT_DynCreate_h);
            }
          }
          ######## rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OV ########
          my %pushDataIoDiagOV_DynCreate_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OV'})
          {
            if (($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OV'} eq 'Standard')
              || ($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OV'} eq 'Disabled'))
            {
              %pushDataIoDiagOV_DynCreate_h =
              (
                "rba_IoDiagPwr_SignalVltSply__KEY"    =>  { 'content' => $nameVltSplySignal_s },
                "rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OV"  =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OV'} },
              );
              push( @ecucIoDiagVltSply_a, \%pushDataIoDiagOV_DynCreate_h);
            }
          }
          ######## rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_SCG ########
          my %pushDataIoDiagSCG_DynCreate_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_SCG'})
          {
            if (($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_SCG'} eq 'Standard')
              || ($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_SCG'} eq 'Disabled'))
            {
              %pushDataIoDiagSCG_DynCreate_h =
              (
                "rba_IoDiagPwr_SignalVltSply__KEY"    =>  { 'content' => $nameVltSplySignal_s },
                "rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_SCG"  =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_SCG'} },
              );
              push( @ecucIoDiagVltSply_a, \%pushDataIoDiagSCG_DynCreate_h);
            }
          }
          ######## rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_UV ########
          my %pushDataIoDiagUV_DynCreate_h;
          if (defined $configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_UV'})
          {
            if (($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_UV'} eq 'Standard')
              || ($configSet_ph->{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_UV'} eq 'Disabled'))
            {
              %pushDataIoDiagUV_DynCreate_h =
              (
                "rba_IoDiagPwr_SignalVltSply__KEY"    =>  { 'content' => $nameVltSplySignal_s },
                "rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_UV"  =>  { 'content' => $vltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_UV'} },
              );
              push( @ecucIoDiagVltSply_a, \%pushDataIoDiagUV_DynCreate_h);
            }
          }
        }

        #-----------------------------------------------------------------------------------------------
        # Forward to IoExtDev API - if diagnosis API is active in Pwr.
        #-----------------------------------------------------------------------------------------------
        conf_process::Push
        (
          "rba_IoSigPwr",
          ["rba_IoExt".$devName_s.""],
          {
            "rba_IoExt".$devName_s."__KEY"      => {content => "rba_IoExt".$devName_s.""},
            "rba_IoExt".$devName_s."_ConfigSet" =>
            {
              "rba_IoExt".$devName_s."_ConfigSet__KEY" => {content => "rba_IoExt".$devName_s."_ConfigSet".$postBuildCfgID_s},
              "rba_IoExt".$devName_s."_SignalVltSply"      => [@ecucVltSplySignals_a],
            },
          },
          "/RB/RBA/rba_IoExt".$devName_s."/EcucModuleDefs"
        );

        # check if the same name is used for sensor supplies and main relay signals. This is not allowed.
        foreach my $signalSensSply_s(@signalIdMrlyNamestore_a)
        {
          if (grep {$_ eq $signalSensSply_s} @signalIdVltSplyNamestore_a)
          {
            conf_process::Exit("ERROR ($nameAction_s): The signal name \"$signalSensSply_s\" is already being used by a main relay signal!");
          }
        }

        # Check if diagnosis API has been enabled
        if ( $general_ph->{'rba_IoSigPwr_DiagApi'} == 1 )
        {
          #-----------------------------------------------------------------------------------------------
          # Forward to DiagPwr API - if diagnosis API is active in Pwr.
          #-----------------------------------------------------------------------------------------------
          conf_process::Push
          (
            'rba_IoSigPwr',
            ['rba_IoDiagPwr'],
            {
              'rba_IoDiagPwr__KEY'      => {content => 'rba_IoDiagPwr'},
              'rba_IoDiagPwr_ConfigSet' =>
              {
                'rba_IoDiagPwr_ConfigSet__KEY'  => {content => "rba_IoDiagPwr_ConfigSet".$postBuildCfgID_s},
                'rba_IoDiagPwr_SignalVltSply'      => [@ecucIoDiagVltSply_a],
              },
            },
            '/RB/RBA/rba_IoDiagPwr/EcucModuleDefs'
          );
          conf_process::Log("Registered rba_IoDiagPwr in rba_IoDiagPwr.");
        }
      }
    }

    # Loop over all postbuild datasets
    foreach my $nameConfigSet_s (sort(keys(%{$configSet_ph})))
    {
      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                     $nameConfigSet_s);

      # Extract the hash containing the parameters of this post-build configuration
      my $configSet_ph = $configSet_ph->{$nameConfigSet_s};

      # Only evaluate PVMT settings when PVMT API is activated
      if ($general_ph->{'rba_IoSigPwr_PvmtApi'} == 1)
      {
        #-----------------------------------------------------------------------------------------------
        # Forward to IoExtDev API - if PVMT API is active in Pwr.
        #-----------------------------------------------------------------------------------------------
        my %signalsPvmtPerDevice_h;
        my $namePvmtDevice_s;
        my $namePvmtSignal_s;
        my $connector_s;

        # Loop over all registered PVMT devices
        foreach $namePvmtDevice_s (sort(keys(%{$pvmtDevs_ph})))
        {
          my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                    $pvmtDevs_ph,
                                                    $namePvmtDevice_s,
                                                    'rba_IoSigPwr_DeviceCompName');

          my $configSetKey_s = $deviceCompName_s.'_ConfigSet'.$postBuildCfgID_s;

          # Create a post build config set in every registered device.
          conf_process::Push(
              "rba_IoSigPwr",
              [$deviceCompName_s],
              {
                  $deviceCompName_s.'__KEY'  => {'content' => $deviceCompName_s},
                  $deviceCompName_s.'_ConfigSet'          => {
                      $deviceCompName_s.'_ConfigSet__KEY' => {'content' => $configSetKey_s},
                  },
              },
              "/RB/RBA/".$deviceCompName_s."/EcucModuleDefs"
          );
        }

        # Extract the hash containing the PVMT signals
        my $signalsPvmt_ph = $configSet_ph->{'rba_IoSigPwr_PvmtSignals'};

        # Loop over all PVMT signals in this post-build configuration
        foreach $namePvmtSignal_s (sort(keys(%{$signalsPvmt_ph})))
        {
          $connector_s = $signalsPvmt_ph->{$namePvmtSignal_s}->{'rba_IoSigPwr_ConnectedTo'};

          $namePvmtDevice_s = GetDeviceType($nameAction_s, $connector_s);

          # Add the main PVMT signal to the hash of PVMT signals per device
          $signalsPvmtPerDevice_h{$namePvmtDevice_s}{$namePvmtSignal_s} = {'Connector' => $connector_s};
        }

        # Now also handle the main PVMT signal
        my $namePvmtSignalMain_s = $pvmtSignalMain_ph->{'ShortName'};
        $connector_s             = $pvmtSignalMain_ph->{'rba_IoSigPwr_ConnectedTo'};
        $namePvmtDevice_s = GetDeviceType($nameAction_s, $connector_s);
        # Add the main PVMT signal to the hash of PVMT signals per device
        $signalsPvmtPerDevice_h{$namePvmtDevice_s}{$namePvmtSignalMain_s} = {'Connector' => $connector_s};

        # Loop over all PVMT devices
        foreach $namePvmtDevice_s (sort(keys(%signalsPvmtPerDevice_h)))
        {
          my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                    $pvmtDevs_ph,
                                                    $namePvmtDevice_s,
                                                    'rba_IoSigPwr_DeviceCompName');

          my @pvmtSignals_a = ();
          # Loop over all PVMT signals for this PVMT device
          foreach $namePvmtSignal_s (sort(keys(%{$signalsPvmtPerDevice_h{$namePvmtDevice_s}})))
          {
            $connector_s = $signalsPvmtPerDevice_h{$namePvmtDevice_s}{$namePvmtSignal_s}{'Connector'};

            push @pvmtSignals_a, {
                                  $deviceCompName_s.'_SignalPvmt__KEY' => {'content' => $namePvmtSignal_s},
                                  $deviceCompName_s.'_Connector'       => {'content' => $connector_s},
                                 };
          }

          # Create hash for the configuration data
          my %pushData_h = (
            $deviceCompName_s.'__KEY'      => {'content' => $deviceCompName_s},
            $deviceCompName_s.'_ConfigSet' => {
              $deviceCompName_s.'_ConfigSet__KEY' => {'content' => $deviceCompName_s.'_ConfigSet'.$postBuildCfgID_s},
              $deviceCompName_s.'_SignalPvmt'     => [@pvmtSignals_a],
            },
          );

          # Push the configuration data to the module of the registered device
          conf_process::Push("rba_IoSigPwr",
                             [$deviceCompName_s],
                             [\%pushData_h],
                             "/RB/RBA/".$deviceCompName_s."/EcucModuleDefs"
          );
        }
        conf_process::Log("Forwarded ".keys(%{$signalsPvmt_ph})." PVMT signal(s) in post-build dataset ".
                          "\"$nameConfigSet_s\" to the respective device drivers.");
      }
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{
  # Store supplied information
  my $dirSources_s = $_[1][0];
  my $dirHeaders_s = $_[1][1];
  my $dirScripts_s = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoSigPwr_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigPwr');

  my $config_ph;

  # Check if there are configuration values available
  if (defined $ecuc_ph)
  {
    # Get the ECUC values for this module
    $config_ph->{'General'}        = GetGeneral($nameAction_s, $ecuc_ph);
    $config_ph->{'PwrDevices'}     = GetPowerDevice($nameAction_s, $ecuc_ph);
    $config_ph->{'PvmtDevices'}    = GetPvmtDevices($nameAction_s, $ecuc_ph,
                                                                   $config_ph->{'General'});
    $config_ph->{'PvmtMainSignal'} = GetPvmtMainSignal($nameAction_s, $ecuc_ph,
                                                                      $config_ph->{'General'},
                                                                      $config_ph->{'PvmtDevices'});
    $config_ph->{'ConfigSet'}      = GetConfigSet($nameAction_s, $ecuc_ph,
                                                                 $config_ph->{'General'},
                                                                 $config_ph->{'PvmtDevices'},
                                                                 $config_ph->{'PvmtMainSignal'});
  }

  # Invoke the actual generator methods
  GenerateCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $config_ph);
  GenerateCfgHPrv($nameAction_s, $dirScripts_s, $dirHeaders_s, $config_ph);
  GenerateCfgC($nameAction_s, $dirScripts_s, $dirSources_s, $config_ph);
  GeneratePBcfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $config_ph);
  GeneratePBcfgC($nameAction_s, $dirScripts_s, $dirSources_s, $config_ph);

  conf_process::Log("File generation finished.");
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $nameTemplateFile_s = 'rba_IoSigPwr_Cfg.ht';
  my $nameGenFile_s      = 'rba_IoSigPwr_Cfg.h';
  my $contentsGenFile_s  = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwr', $dirSource_s . $nameTemplateFile_s);

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    $contentsGenFile_s  = '';
    $contentsGenFile_s .= "#ifndef RBA_IOSIGPWR_CFG_H\n";
    $contentsGenFile_s .= "#define RBA_IOSIGPWR_CFG_H\n\n";
    # Replace the content of the template with just one line for the switch to deactivate the module's code
    $contentsGenFile_s .= CreateDefine( "RBA_IOSIGPWR_CFG_MODULE_ACTIVE", 'STD_OFF' );
    $contentsGenFile_s .= "\n#endif\n";

  }
  else # There is configuration data
  {
    my $general_ph        = $config_ph->{'General'};
    my $pvmtDevs_ph       = $config_ph->{'PvmtDevices'};
    my $pwrDevs_ph        = $config_ph->{'PwrDevices'};

    # Fill out the RBA_IOSIGPWR_GENERAL_CONFIG setting
    my $generalDefines_s = '';
    my $wakeupEventDefines_s = '';

    $generalDefines_s .= "// Enables/disables the component.\n";
    $generalDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_MODULE_ACTIVE",
                                       'STD_ON' );

    $generalDefines_s .= "// Enables/disables the development error detection functionality.\n";
    $generalDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_DEV_ERROR_DETECT",
                                      (($general_ph->{'rba_IoSigPwr_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));

    $generalDefines_s .= "// Enables/disables the diagnosis for main relay and sensor supply.\n";
    $generalDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_DIAG_API",
                                      (($general_ph->{'rba_IoSigPwr_DiagApi'} != 0) ? 'STD_ON' : 'STD_OFF'));

    $generalDefines_s .= "// Enables/disables the PVMT interface.\n";
    $generalDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_PVMT_API",
                                      (($general_ph->{'rba_IoSigPwr_PvmtApi'} != 0) ? 'STD_ON' : 'STD_OFF'));

    $generalDefines_s .= "// Enables/disables the version info API.\n";
    $generalDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_VERSION_INFO_API",
                                      (($general_ph->{'rba_IoSigPwr_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));

    my $powerDefines_s        = '';
    my $powerFeatureSetFunc_s = '';
    my $powerFeatureGetFunc_s = '';

 #   printf(Dumper($config_ph));
 #   printf(Dumper($pwrDevs_ph));
    # Extract the name of the power device (there should be only one)
    foreach my $namePowerDevice_s (sort(keys(%{$pwrDevs_ph})))
    {
      # Get the name of the power device driver module
      my $deviceSensSply_s = GetDeviceParameter($nameAction_s,
                                                $pwrDevs_ph,
                                                $namePowerDevice_s,
                                                'rba_IoSigPwr_SensSplyControl');

      $generalDefines_s .= "// Defines for non configurable API's.\n";

      if ( $deviceSensSply_s eq 'true')
      {
        $generalDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_SENS_SPLY_API", 'STD_ON' );
      }
      else
      {
        $generalDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_SENS_SPLY_API", 'STD_OFF' );
      }

      if (exists $pwrDevs_ph->{$namePowerDevice_s}{'rba_IoSigPwr_WakEvents'})
      {
        $generalDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_API", 'STD_ON');

        my @ecucEcuMMain_a;
        # Extract the hash containing the PVMT signals
        my $wakeupEvents_pa = $pwrDevs_ph->{$namePowerDevice_s}{'rba_IoSigPwr_WakEvents'};
        my $wakCan = 0;
        my $wak1   = 0;
        my $wak2   = 0;
        my $wak3   = 0;
        my $wakStc = 0;

        foreach my $wakEvent_s (@{$wakeupEvents_pa})
        {
          if( ( $wakEvent_s eq 'WAKCAN' ) && ( $wakCan == 0 ) )
          {
              $wakCan = 1;
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_".uc($wakEvent_s), 'STD_ON');
          }
          if( ( $wakEvent_s eq 'WAK1' ) && ( $wak1 == 0 ) )
          {
              $wak1 = 1;
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_".uc($wakEvent_s), 'STD_ON');
          }
          if( ( $wakEvent_s eq 'WAK2' ) && ( $wak2 == 0 ) )
          {
              $wak2 = 1;
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_".uc($wakEvent_s), 'STD_ON');
          }
          if( ( $wakEvent_s eq 'WAK3' ) && ( $wak3 == 0 ) )
          {
              $wak3 = 1;
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_".uc($wakEvent_s), 'STD_ON');
          }
          if( ( $wakEvent_s eq 'WAKSTC' ) && ( $wakStc == 0 ) )
          {
              $wakStc = 1;
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_".uc($wakEvent_s), 'STD_ON');
          }
        }
          if( $wakCan == 0 )
          {
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAKCAN", 'STD_OFF');
          }
          if( $wak1 == 0 )
          {
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAK1", 'STD_OFF');
          }
          if( $wak2 == 0 )
          {
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAK2", 'STD_OFF');
          }
          if( $wak3 == 0 )
          {
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAK3", 'STD_OFF');
          }
          if( $wakStc == 0 )
          {
              $wakeupEventDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_EVENT_WAKSTC", 'STD_OFF');
          }
      }
      else
      {
          $generalDefines_s .= CreateDefine( "RBA_IOSIGPWR_CFG_WAKEUP_API", 'STD_OFF');
      }
      $generalDefines_s .= "\n";
    }
    # Fill out the RBA_IOSIGPWR_CFG_PVMT_DEVICE_TYPES section
    my $codeDeviceTypeDefines_s = '';

    # Only evaluate PVMT settings when PVMT API is activated
    if ($general_ph->{'rba_IoSigPwr_PvmtApi'} == 1)
    {
      $codeDeviceTypeDefines_s = "// PVMT device types\n";
      my $numDeviceTypeDefines_s  = 0;
      foreach my $namePvmtDevice_s (sort(keys(%{$pvmtDevs_ph})))
      {
        # Create the define that holds the device type number for this device
        $codeDeviceTypeDefines_s .= CreateDefine("RBA_IOSIGPWR_CFG_PVMT_DEVICE_TYPE_".uc($namePvmtDevice_s),
                                                 $numDeviceTypeDefines_s);
        $numDeviceTypeDefines_s += 1;
      }
    }

    # Extract the name of the power device (there should be only one)
    foreach my $namePowerDevice_s (sort(keys(%{$pwrDevs_ph})))
    {
      # Get the name of the power device driver module
      my $deviceSensSply_s = GetDeviceParameter($nameAction_s,
                                                $pwrDevs_ph,
                                                $namePowerDevice_s,
                                                'rba_IoSigPwr_SensSplyControl');
      # Get the name of the power device driver module
      my $deviceName_s = GetDeviceParameter($nameAction_s,
                                            $pwrDevs_ph,
                                            $namePowerDevice_s,
                                            'rba_IoSigPwr_DeviceCompName');

      # Now if this API needs to be supported, then we need to generate the function call for the device driver.
      if ( $deviceSensSply_s eq 'true')
      {
        # Only evaluate PVMT settings when PVMT API is activated

        $codeDeviceTypeDefines_s .= "// Sensor supply device types\n";
        my $numDeviceTypeDefines_s  = 0;
        foreach my $nameSensSplyDevice_s (sort(keys(%{$pwrDevs_ph})))
        {
            # Create the define that holds the device type number for this device
            $codeDeviceTypeDefines_s .= CreateDefine("RBA_IOSIGPWR_CFG_SENSSPLY_DEVICE_".uc($nameSensSplyDevice_s),
                                                     $numDeviceTypeDefines_s);
            $numDeviceTypeDefines_s += 1;
        }
        $codeDeviceTypeDefines_s .= "// Maximum number of sensor supply capable devices configured\n";
        $codeDeviceTypeDefines_s .= CreateDefine("RBA_IOSIGPWR_CFG_MAX_SENSSPLY_DEVICES",$numDeviceTypeDefines_s);
      }
    }

    my $numSigIdMrlyTypeDefines_s    = 0;
    my $numSigIdVltSplyTypeDefines_s = 0;
    my $numSensSplyConfigDefines_s   = 0;
    my @signalIdSigNamestore_a       = '';
    my %signalIdNoName_h;

    # Fill out the RBA_IOSIGPWR_CFG_SENSSPLY_TYPES section
    my $codeSensSplyTypeDefines_s = '';
    # Fill out the RBA_IOSIGPWR_CFG_MRLY_TYPES section
    my $codeMrlyTypeDefines_s = '';
    # Fill out the RBA_IOSIGPWR_CFG_SENSSPLY_CONF section
    my $codeSensSplyConfigDefines_s = '';

    $codeSensSplyTypeDefines_s .= "\n// Sensor supply define list.\n";
    $codeMrlyTypeDefines_s .= "\n// Main relay define list.\n";

    # Loop over all post-build configurations (in alphabetic order)
    foreach my $nameConfigSet_s ( sort ( keys( %{$config_ph->{'ConfigSet'}} ) ) )
    {
      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                     $nameConfigSet_s);

      if (exists $config_ph->{'ConfigSet'}{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'})
      {
        # Loop over all Main Relay signals in the internal hash (in alphabetic order)
        foreach my $nameMrlySignal_s ( sort ( keys( %{$config_ph->{'ConfigSet'}{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}} ) ) )
        {
          # Get a reference to the hash of this particular Main Relay signal in the internal hash
          my $mrlySignal_ph = $config_ph->{'ConfigSet'}{$nameConfigSet_s}{'rba_IoSigPwr_MrlySignals'}{$nameMrlySignal_s};

          if (grep {$_ eq $nameMrlySignal_s} @signalIdSigNamestore_a)
          {
            # do nothing.
          }
          else
          {
            # insert the signal ID into the array.
            push( @signalIdSigNamestore_a, $nameMrlySignal_s );
            # Create the define that holds the device type number for this device
            $codeMrlyTypeDefines_s .= CreateDefine("rba_IoSigPwrConf_rba_IoSigPwr_Signal_".($nameMrlySignal_s),
                                                     $numSigIdMrlyTypeDefines_s);
            $numSigIdMrlyTypeDefines_s += 1;
          }
        }
      }
      if (exists $config_ph->{'ConfigSet'}{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'})
      {
        $numSensSplyConfigDefines_s = 0;
        # Loop over all Voltage Supply signals in the internal hash (in alphabetic order)
        foreach my $nameVltSplySignal_s ( sort ( keys( %{$config_ph->{'ConfigSet'}{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}} ) ) )
        {
          # Get a reference to the hash of this particular Voltage Supply signal in the internal hash
          my $vltSplySignal_ph = $config_ph->{'ConfigSet'}{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}{$nameVltSplySignal_s};

          if (grep {$_ eq $nameVltSplySignal_s} @signalIdSigNamestore_a)
          {
            # do nothing.
            $numSensSplyConfigDefines_s +=1;
          }
          else
          {
            # insert the signal ID into the array.
            push( @signalIdSigNamestore_a, $nameVltSplySignal_s );
            $codeSensSplyTypeDefines_s .= CreateDefine("rba_IoSigPwrConf_rba_IoSigPwr_Signal_".($nameVltSplySignal_s),
                                                       $numSigIdVltSplyTypeDefines_s);
            $numSigIdVltSplyTypeDefines_s += 1;
            $numSensSplyConfigDefines_s +=1;
          }
        }
        $codeSensSplyConfigDefines_s .= CreateDefine("RBA_IOSIGPWR_NUM_VLTSPLY".uc($postBuildCfgID_s),$numSensSplyConfigDefines_s);
      }
    }
    $codeMrlyTypeDefines_s .= CreateDefine("RBA_IOSIGPWR_MAX_NUM_MRLY",
                                           $numSigIdMrlyTypeDefines_s);
    $codeSensSplyTypeDefines_s .= CreateDefine("RBA_IOSIGPWR_MAX_NUM_VLTSPLY",
                                               $numSigIdVltSplyTypeDefines_s);

    $codeSensSplyTypeDefines_s .= "// Number of sensor supplies for each configset.\n";
    $codeSensSplyTypeDefines_s .= $codeSensSplyConfigDefines_s;

    # Insert the general configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_GENERAL_CONFIG\/>\n/$generalDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_WAKEUP_CONFIG\/>\n/$wakeupEventDefines_s/;
    # Insert the generated defines into template
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_PVMT_DEVICE_TYPES\/>\n/$codeDeviceTypeDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_SENSSPLY_TYPES\/>\n/$codeSensSplyTypeDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_MRLY_TYPES\/>\n/$codeMrlyTypeDefines_s/;
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgHPrv: Generates the pre-compile private header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgHPrv
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $nameTemplateFile_s = 'rba_IoSigPwr_Cfg_Pwr.ht';
  my $nameGenFile_s      = 'rba_IoSigPwr_Cfg_Pwr.h';
  my $contentsGenFile_s  = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwr', $dirSource_s . $nameTemplateFile_s);

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    $contentsGenFile_s  = '';
    $contentsGenFile_s .= "// File is empty as there is no configuration.\n";
  }
  else # There is configuration data
  {
    my $general_ph        = $config_ph->{'General'};
    my $pvmtDevs_ph       = $config_ph->{'PvmtDevices'};
    my $pwrDevs_ph        = $config_ph->{'PwrDevices'};

    # Fill out the RBA_IOSIGPWR_NEEDED_INCLUDES and RBA_IOSIGPWR_CFG_PWR_SPLY section
    my $includes_s            = '';
    my $powerDefines_s        = '';
    my $powerFeatureSetFunc_s = '';
    my $powerFeatureGetFunc_s = '';
    # Extract the name of the power device (there should be only one)
    foreach my $namePowerDevice_s (sort(keys(%{$pwrDevs_ph})))
    {
      # Get the name of the power device driver module
      my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                $pwrDevs_ph,
                                                $namePowerDevice_s,
                                                'rba_IoSigPwr_DeviceCompName');

      # Get the name of the header file of the device driver module
      my $nameHeaderFile_s = GetDeviceParameter($nameAction_s,
                                                $pwrDevs_ph,
                                                $namePowerDevice_s,
                                                'rba_IoSigPwr_DeviceHeader');

      # Add include for the module header of this device driver module
      $includes_s .= CreateInclude($nameHeaderFile_s, $deviceCompName_s);

      # Extract the hash containing the parameters for this power device
      my $deviceParameters_h = $pwrDevs_ph->{$namePowerDevice_s};

      # Add a Get and a Set function for every device feature
      foreach my $pwrDevFeature_ph (sort(@{$deviceParameters_h->{'rba_IoSigPwr_Features'}}))
      {
          $powerFeatureGetFunc_s .= sprintf("#define rba_IoSigPwr_GetReg_%-23s %s_GetReg_%s\n",
                                            $pwrDevFeature_ph."(stp)",
                                            $deviceCompName_s,
                                            $pwrDevFeature_ph."(stp)");
          $powerFeatureSetFunc_s .= sprintf("#define rba_IoSigPwr_SetReg_%-23s %s_SetReg_%s\n",
                                            $pwrDevFeature_ph."(st)",
                                            $deviceCompName_s,
                                            $pwrDevFeature_ph."(st)");
      }

      # Add a Get function for every read only device feature
      foreach my $pwrDevFeature_ph (sort(@{$deviceParameters_h->{'rba_IoSigPwr_FeaturesReadOnly'}}))
      {
          $powerFeatureGetFunc_s .= sprintf("#define rba_IoSigPwr_GetReg_%-23s %s_GetReg_%-25s %s\n",
                                            $pwrDevFeature_ph."(stp)",
                                            $deviceCompName_s,
                                            $pwrDevFeature_ph."(stp)",
                                            "// Read only feature");
      }
    }
    $powerDefines_s .= "// Routing for rba_IoSigPwr_GetReg_SIGNAL(boolean *isActive_b)\n".
                       $powerFeatureGetFunc_s.
                       "\n".
                       "// Routing for rba_IoSigPwr_SetReg_SIGNAL(boolean isActive_b)\n".
                       $powerFeatureSetFunc_s.
                       "\n";

    # Insert the generated includes into template
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_NEEDED_INCLUDES\/>\n/$includes_s/;

    # Insert the generated defines into template
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_PWR_SPLY\/>\n/$powerDefines_s/;
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $nameTemplateFile_s = 'rba_IoSigPwr_Cfg.ct';
  my $nameGenFile_s      = 'rba_IoSigPwr_Cfg.c';
  my $contentsGenFile_s  = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwr', $dirSource_s . $nameTemplateFile_s);

  # Fill out the RBA_IOSIGPWR_CFG_PVMT_* setting
  my $includes_s = '';
  # Fill out the RBA_IOSIGPWR_CFG_PVMT_DEVICE_LIST
  my $codePvmtDeviceList_s     = '';
  # Fill out the RBA_IOSIGPWR_CFG_PVMT_FEATURES
  my $codePvmtAbeFeatureList_s = '';
  # Fill out the RBA_IOSIGPWR_CFG_PVMT_SUPPORT_FEATURES
  my $codeDevicePvmtSupportedFeatureList_s = '';
  # Fill out the RBA_IOSIGPWR_CFG_POWER_SUPPLY_DEVICE
  my $codePowerSupplyDevice_s = '';
  # Fill out the RBA_IOSIGPWR_CFG_SENSSPLY_SUPPORT_FEATURES
  my $codeSensSplyDevice_s = '';

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
      # Make sure the generated file is empty
      $contentsGenFile_s = "//Nothing generated as module is not configured.\n";
  }
  else # There is configuration data
  {
    my $general_ph        = $config_ph->{'General'};
    my $pvmtDevs_ph       = $config_ph->{'PvmtDevices'};
    my $pwrDevs_ph        = $config_ph->{'PwrDevices'};
    my $pvmtSignalMain_ph = $config_ph->{'PvmtMainSignal'};

    foreach my $namePvmtDevice_s (sort(keys(%{$pvmtDevs_ph})))
    {
      # Get the name of the power device driver module
      my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                $pvmtDevs_ph,
                                                $namePvmtDevice_s,
                                                'rba_IoSigPwr_DeviceCompName');

      # Get the name of the header file of the device driver module
      my $nameHeaderFile_s = GetDeviceParameter($nameAction_s,
                                                $pvmtDevs_ph,
                                                $namePvmtDevice_s,
                                                'rba_IoSigPwr_DeviceHeader');

      # Add include for the module header of this device driver module
      $includes_s .= CreateInclude($nameHeaderFile_s, $deviceCompName_s);
    }

    # Extract the name of the power device (there should be only one)
    foreach my $namePowerDevice_s (sort(keys(%{$pwrDevs_ph})))
    {
      # Create the pointer to the power supply device interface
      my $devicePwrDescriptor_s .= GetDeviceParameter($nameAction_s,
                                                      $pwrDevs_ph,
                                                      $namePowerDevice_s,
                                                      'rba_IoSigPwr_DeviceDescName');

      $codePowerSupplyDevice_s .= "// Pointer to power supply device interface\n".
                                  "const rba_IoSigPwr_PwrDeviceInterface_tst * ".
                                  "const rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst = &".$devicePwrDescriptor_s.";\n";
    }
    $codePowerSupplyDevice_s .= "\n";

    # Only evaluate PVMT settings when PVMT API is activated
    if ($general_ph->{'rba_IoSigPwr_PvmtApi'} == 1)
    {
      # Prepare the array of PVMT device interface pointers
      $codePvmtDeviceList_s .= "// Array of pointers to the PVMT device interfaces\n".
                               "const rba_IoSigPwr_PvmtInterface_tst * ".
                               "const rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[".keys(%{$pvmtDevs_ph})."] =\n".
                               "{\n";
      # Prepare the array of PVMT ABE impact feature list
      $codePvmtAbeFeatureList_s .= "// Array of support info for SetAbeImpact feature\n".
                                   "const boolean ".
                                   "rba_IoSigPwr_Cfg_Pvmt_SetAbeImpact_cab[".keys(%{$pvmtDevs_ph})."] =\n".
                                   "{\n";
      # Prepare the array of PVMT support feature list
      $codeDevicePvmtSupportedFeatureList_s .= "// Array of support info for DevicePvmtSupport feature\n".
                                               "const boolean ".
                                               "rba_IoSigPwr_Cfg_Pvmt_DevPvmtSupport_cab[".keys(%{$pvmtDevs_ph})."] =\n".
                                               "{\n";

      foreach my $namePvmtDevice_s (sort(keys(%{$pvmtDevs_ph})))
      {
        # Device descriptor name
        my $devicePvmtDescriptor_s = GetDeviceParameter($nameAction_s,
                                                        $pvmtDevs_ph,
                                                        $namePvmtDevice_s,
                                                        'rba_IoSigPwr_DeviceDescName');
        $codePvmtDeviceList_s .= "    &".$devicePvmtDescriptor_s.",\n";
        # Get ABE impact
        my $devicePvmtAbeImpact_s = GetDeviceParameter($nameAction_s,
                                                       $pvmtDevs_ph,
                                                       $namePvmtDevice_s,
                                                       'ecucDeviceAbeImpact');
        # Get the PVMT supported feature
        my $devicePvmtSupported_s = GetDeviceParameter($nameAction_s,
                                                       $pvmtDevs_ph,
                                                       $namePvmtDevice_s,
                                                       'ecucDevicePvmtSupported');

        $codePvmtAbeFeatureList_s .= "    ".uc($devicePvmtAbeImpact_s).",\n";

        $codeDevicePvmtSupportedFeatureList_s .= "    ".uc($devicePvmtSupported_s).",\n";
      }
      $codePvmtDeviceList_s =~ s/,$//; # Delete last comma
      $codePvmtDeviceList_s .= "};\n";

      $codePvmtAbeFeatureList_s =~ s/,$//; # Delete last comma
      $codePvmtAbeFeatureList_s .= "};\n";

      $codeDevicePvmtSupportedFeatureList_s =~ s/,$//; # Delete last comma
      $codeDevicePvmtSupportedFeatureList_s .= "};\n";
    }

    my $isBlankSensSply_s = 0;
    $codeSensSplyDevice_s .= "// Pointer to sensor supply device interface\n".
                             "const rba_IoSigPwr_SensSplyInterface_tst * ".
                             "const rba_IoSigPwr_Cfg_SensSplyInterfaces_acpcst[RBA_IOSIGPWR_CFG_MAX_SENSSPLY_DEVICES]".
                             " = \n{\n";
    # Extract the name of the power device (there should be only one)
    foreach my $namePowerDevice_s (sort(keys(%{$pwrDevs_ph})))
    {
      if( defined($pwrDevs_ph->{$namePowerDevice_s}{'rba_IoSigPwr_SensSplyDescName'}) )
      {
        # Create the pointer to the power supply device interface
        my $devicePwrDescriptor_s .= GetDeviceParameter($nameAction_s,
                                                        $pwrDevs_ph,
                                                        $namePowerDevice_s,
                                                        'rba_IoSigPwr_SensSplyDescName');

        $codeSensSplyDevice_s .= "    &".$devicePwrDescriptor_s.",\n";
      }
      else
      {
        $isBlankSensSply_s = 1;
      }
    }
    $codeSensSplyDevice_s =~ s/,$//;    # Delete last comma
    $codeSensSplyDevice_s .= "};\n";

    if ( $isBlankSensSply_s == 1 )
    {
      $codeSensSplyDevice_s = "";
    }

    # Insert the generated code into template
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_NEEDED_INCLUDES\/>\n/$includes_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_PVMT_DEVICE_LIST\/>\n/$codePvmtDeviceList_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_PVMT_FEATURES\/>\n/$codePvmtAbeFeatureList_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_PVMT_SUPPORT_FEATURES\/>\n/$codeDevicePvmtSupportedFeatureList_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_POWER_SUPPLY_DEVICE\/>\n/$codePowerSupplyDevice_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_SENSSPLY_SUPPORT_FEATURES\/>\n/$codeSensSplyDevice_s/;
  }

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
# $_[3]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgH
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $nameTemplateFile_s = 'rba_IoSigPwr_PBcfg.ht';
  my $nameGenFile_s      = 'rba_IoSigPwr_PBcfg.h';
  my $contentsGenFile_s  = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwr', $dirSource_s . $nameTemplateFile_s);

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
      # Make sure the generated file is empty
      $contentsGenFile_s = "//Nothing generated as module is not configured.\n";
  }
  else # There is configuration data
  {
    my $configSets_ph = $config_ph->{'ConfigSet'};

    # Fill out the RBA_IOSIGPWR_CFG_DATA_SETS section
    my $codeDataSets_s = '';
    my $codeRedefine_s = '';
    # Create the extern declarations for the different post-build datasets
    # Redefine for PostBuildVariationCriterion
    foreach my $nameConfigSet_s (sort(keys(%{$configSets_ph})))
    {
      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $nameConfigSet_s);
      $codeDataSets_s .= "extern const rba_IoSigPwr_ConfigType rba_IoSigPwr_ConfigSet".$postBuildCfgID_s.";\n";
      if (1 == keys( %{$configSets_ph}) )
      {
        # Only one DataSet exists
        $codeRedefine_s .= "#define rba_IoSigPwr_Config  rba_IoSigPwr_ConfigSet".$postBuildCfgID_s."\n";
      }
      else
      {
        # More than one DataSet exists
        $codeRedefine_s .= "#define rba_IoSigPwr_Config".$postBuildCfgID_s." rba_IoSigPwr_ConfigSet".$postBuildCfgID_s."\n";
      }
    }
    # Insert generated declarations into template
    $codeDataSets_s .= "\n". $codeRedefine_s;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_DATA_SETS\/>\n/$codeDataSets_s/;
  }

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
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgC
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $nameTemplateFile_s = 'rba_IoSigPwr_PBcfg.ct';
  my $nameGenFile_s      = 'rba_IoSigPwr_PBcfg.c';
  my $contentsGenFile_s  = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigPwr', $dirSource_s . $nameTemplateFile_s);

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
      # Make sure the generated file is empty
      $contentsGenFile_s = "//Nothing generated as module is not configured.\n";
  }
  else # There is configuration data
  {
    my $general_ph    = $config_ph->{'General'};
    my $configSets_ph = $config_ph->{'ConfigSet'};
    my $pwrDevs_ph    = $config_ph->{'PwrDevices'};
    my $pvmtDevs_ph   = $config_ph->{'PvmtDevices'};

    # Fill out the RBA_IOSIGPWR_NEEDED_INCLUDES section
    my $includes_s = '';
    foreach my $namePvmtDevice_s ( sort ( keys ( %{$pvmtDevs_ph} ) ) )
    {
      # Get the name of the power device driver module
      my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                $pvmtDevs_ph,
                                                $namePvmtDevice_s,
                                                'rba_IoSigPwr_DeviceCompName');

      # Get the name of the device driver module header
      my $nameHeaderFile_s = GetDeviceParameter($nameAction_s,
                                                $pvmtDevs_ph,
                                                $namePvmtDevice_s,
                                                'rba_IoSigPwr_DeviceHeader');

      # Add include for the module header of this device driver module
      $includes_s .= CreateInclude($nameHeaderFile_s, $deviceCompName_s);
    }

    # Insert the generated includes into template
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_NEEDED_INCLUDES\/>\n/$includes_s/;

    # Fill out the RBA_IOSIGPWR_CFG_PVMT section
    my $namePvmtSignalArray_s     = 'NULL_PTR';
    my $devicePvmtDescriptor_s    = 'NULL_PTR';
    my $deviceSensSplyArray_s     = 'NULL_PTR';
    my $codePvmt_s                = '';
    my $codePBcfg_s               = '';
    my $codePBcfgSensSply_s       = '';

    foreach my $nameConfigSet_s (sort(keys(%{$configSets_ph})))
    {
      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                     $nameConfigSet_s);

      # Extract the hash containing the parameters of this post-build configuration
      my $configSet_ph = $configSets_ph->{$nameConfigSet_s};

      my $numPvmtSignal_s    = 0;

      $codePBcfg_s .= "// Configuration for data set \"$nameConfigSet_s\"\n" .
                      "const rba_IoSigPwr_ConfigType rba_IoSigPwr_ConfigSet" . $postBuildCfgID_s." =\n".
                      "{\n";

      # Extract the name of the power device (there should be only one)
      foreach my $namePowerDevice_s (sort(keys(%{$pwrDevs_ph})))
      {
        # Get the name of the power device driver module
        my $deviceSensSply_s = GetDeviceParameter($nameAction_s,
                                                  $pwrDevs_ph,
                                                  $namePowerDevice_s,
                                                  'rba_IoSigPwr_SensSplyControl');
        # Get the name of the power device driver module
        my $deviceName_s = GetDeviceParameter($nameAction_s,
                                                  $pwrDevs_ph,
                                                  $namePowerDevice_s,
                                                  'rba_IoSigPwr_DeviceCompName');

        # Now if this API needs to be supported, then we need to generate the function call for the device driver.
        if ( $deviceSensSply_s eq 'true')
        {
          if (exists $config_ph->{'ConfigSet'}{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'})
          {
            # Number of sensor supply signals
            my $numSensSignals_s = "RBA_IOSIGPWR_NUM_VLTSPLY".uc($postBuildCfgID_s);
            $codePBcfgSensSply_s .= "// Configuration for data set \"$nameConfigSet_s\"\n" .
                                    "static const rba_IoSigPwr_SensSplySignalConfig_tst rba_IoSigPwr_ConfigSet".$postBuildCfgID_s."_SensSply_acst[" . $numSensSignals_s . "] =\n".
                                    "{\n";

            #Build the name of the sensor supply signal array
            $deviceSensSplyArray_s = "rba_IoSigPwr_ConfigSet".$postBuildCfgID_s."_SensSply_acst";
            # Loop over all Voltage Supply signals in the internal hash (in alphabetic order)
            foreach my $nameVltSplySignal_s ( sort ( keys( %{$config_ph->{'ConfigSet'}{$nameConfigSet_s}{'rba_IoSigPwr_VltSplySignals'}} ) ) )
            {
              $codePBcfgSensSply_s .= "    {\n";
              # Get a reference to the hash of this particular Voltage Supply signal in the internal hash
              $codePBcfgSensSply_s .= "        ".$deviceName_s."Conf_".$deviceName_s."_SignalVltSply_".$nameVltSplySignal_s.",\n";
              $codePBcfgSensSply_s .= "        RBA_IOSIGPWR_CFG_SENSSPLY_DEVICE_".uc($namePowerDevice_s)."\n";
              $codePBcfgSensSply_s .= "    },\n";
            }
            $codePBcfgSensSply_s =~ s/,$//;    # Delete last comma
            $codePBcfgSensSply_s .= "};\n";

            $codePBcfg_s .= "    " . $deviceSensSplyArray_s .",\n";
          }
        }
        else
        {
          $codePBcfg_s .= "    NULL_PTR,  // No SensSply interfaces\n";
        }
      }

      # Only evaluate PVMT settings when PVMT API is activated
      if ($general_ph->{'rba_IoSigPwr_PvmtApi'} == 1)
      {
        # Extract the hash containing the main PVMT signal
        my $pvmtSignalMain_ph = $config_ph->{'PvmtMainSignal'};

        # Extract the hash containing the PVMT signals in this post-build configuration
        my $signalsPvmt_ph = $configSet_ph->{'rba_IoSigPwr_PvmtSignals'};

        # Number of PVMT signals = number of PVMT signals in this post-build configuration + the main PVMT signal
        $numPvmtSignal_s = keys(%{$signalsPvmt_ph}) + 1;

        # Build the name of the PVMT signal array
        $namePvmtSignalArray_s = "rba_IoSigPwr_ConfigSet".$postBuildCfgID_s."_SignalDescsPvmt_acst";

        # Build the C code for the PVMT signal array
        $codePvmt_s .= "// Array of descriptors for all PVMT signals used in data set \"$nameConfigSet_s\"\n".
                       "static const rba_IoSigPwr_PvmtSignalConfig_tst " . $namePvmtSignalArray_s . "[" . $numPvmtSignal_s . "] =\n".
                       "{\n";

        # Put the main PVMT signal in the first element of the array
        my $namePvmtSignalMain_s = $pvmtSignalMain_ph->{'ShortName'};

        my $deviceType_s = GetDeviceType($nameAction_s, $pvmtSignalMain_ph->{'rba_IoSigPwr_ConnectedTo'});

        my $devicePvmtCompName_s = GetDeviceParameter($nameAction_s,
                                                      $pvmtDevs_ph,
                                                      $deviceType_s,
                                                      'rba_IoSigPwr_DeviceCompName');

        # Create the name of the define that provides the main PVMT signal's ID
        my $namePvmtSignalId = $devicePvmtCompName_s.'Conf_'.$devicePvmtCompName_s.'_SignalPvmt_'.$namePvmtSignalMain_s;

        $codePvmt_s .= "    {\n" .
                       "        // Signal " . $namePvmtSignalMain_s . " (main PVMT signal)\n" .
                       "        " . $namePvmtSignalId . ",\n".
                       "        RBA_IOSIGPWR_CFG_PVMT_DEVICE_TYPE_" . uc($deviceType_s) . ",\n".
                       "    },\n";

        # Loop over all PVMT signals in this post-build configuration
        foreach my $namePvmtSignal_s (sort(keys(%{$signalsPvmt_ph})))
        {
          $deviceType_s    = GetDeviceType($nameAction_s,
                                           $signalsPvmt_ph->{$namePvmtSignal_s}->{'rba_IoSigPwr_ConnectedTo'});

          $devicePvmtCompName_s = GetDeviceParameter($nameAction_s,
                                                     $pvmtDevs_ph,
                                                     $deviceType_s,
                                                     'rba_IoSigPwr_DeviceCompName');

          # Create the name of the define that provides this PVMT signal's ID
          $namePvmtSignalId = $devicePvmtCompName_s.'Conf_'.$devicePvmtCompName_s.'_SignalPvmt_'.$namePvmtSignal_s;

          $codePvmt_s .= "    {\n" .
                         "        // Signal " . $namePvmtSignal_s . "\n" .
                         "        " . $namePvmtSignalId . ",\n".
                         "        RBA_IOSIGPWR_CFG_PVMT_DEVICE_TYPE_" . uc($deviceType_s) . "\n".
                         "    },\n";
        }
        $codePvmt_s =~ s/,$//;    # Delete last comma
        $codePvmt_s .= "};\n".
                       "\n";
        $codePBcfg_s .= "    " . $namePvmtSignalArray_s .",\n".
                        "    " . $numPvmtSignal_s .",\n";
      }
      else
      {
        $codePBcfg_s .= "    NULL_PTR,  // No PVMT interface\n    0xFF       // No PVMT interface\n";
      }
      $codePBcfg_s =~ s/,$//;    # Delete last comma
      $codePBcfg_s .= "};\n\n";
    }

    # Insert the generated PVMT structures into template
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_PVMT\/>/$codePvmt_s/;

    # Insert the generated post-build structures into template
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_DATA_SETS\/>\n/$codePBcfg_s/;

    # Insert the generated post-build sensor supply API structures into template
    $contentsGenFile_s =~ s/<\/RBA_IOSIGPWR_CFG_SENS_SPLY\/>\n/$codePBcfgSensSply_s/;
  }
  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceValidation: Checks the validity of the voltage supply device configuration data and stores it in a more
#                      efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceValidation
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my $general_ph   = $_[2];
  my %result_h;

  if ( exists ( $ecuc_ph->{'rba_IoSigPwr_DeviceValidation'} ) )
  {
    # Get PVMT device information from ECUC values
    my $ecuDeviceValidation_pa = $ecuc_ph->{'rba_IoSigPwr_DeviceValidation'};

    # Add all devices to the result hash
    foreach my $ecucDevValid_ph (sort(@{$ecuDeviceValidation_pa}))
    {
      # Validate device short name
      my $ecucDeviceName_ph = $ecucDevValid_ph->{'rba_IoSigPwr_DeviceValidation__KEY'};
      if (!defined($ecucDeviceName_ph))
      {
        conf_process::Exit("ERROR ($nameAction_s): No short name found for the Device Validation!");
      }
      my $ecucDeviceName_s = $ecucDeviceName_ph->{'content'};
      if ((length($ecucDeviceName_s) == 0) || ($ecucDeviceName_s !~ /[A-Z0-9_]/))
      {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "The device name \"$ecucDeviceName_s\" contains invalid characters or is empty!");
      }

      # Validate and store device name
      my $ecucConfDevice_ph = $ecucDevValid_ph->{'rba_IoSigPwr_ConfiguredDevice'};
      if (!defined($ecucConfDevice_ph))
      {
        conf_process::Exit("ERROR ($nameAction_s): No descriptor name found for device \"$ecucDeviceName_s\"!");
      }
      my $ecucConfDevice_s = $ecucConfDevice_ph->{'content'};
      if (length($ecucConfDevice_s) == 0)
      {
        conf_process::Exit("ERROR ($nameAction_s): The descriptor name for device \"$ecucDeviceName_s\" is empty!");
      }
      $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_ConfiguredDevice'} = $ecucConfDevice_s;

      # Validate and store WAK pin number
      my $ecucWakConn_ph = $ecucDevValid_ph->{'rba_IoSigPwr_WakConnection'};
      if (!defined($ecucWakConn_ph))
      {
        conf_process::Exit("ERROR ($nameAction_s): No rba_IoSigPwr_WakConnection info found for device \"$ecucDeviceName_s\"!");
      }
      my $ecucWakConn_s = uc($ecucWakConn_ph->{'content'});
      my $ecucWakPin_s = 0;
      if ($ecucWakConn_s eq 'WAK1')
      {
        $ecucWakPin_s = 1;
      }
      elsif ($ecucWakConn_s eq 'WAK2')
      {
        $ecucWakPin_s = 2;
      }
      elsif ($ecucWakConn_s eq 'WAK3')
      {
        $ecucWakPin_s = 3;
      }
      else
      {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "rba_IoSigPwr_WakConnection for device \"$ecucDeviceName_s\" ".
                           "contains invalid characters or is empty!\n".
                           "Valid values: WAK1, WAK2 and WAK3");
      }
      $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_WakConnection'} = $ecucWakConn_s;
      if ( $ecucWakPin_s != 0 )
      {
        $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_WakPin'} = $ecucWakPin_s;
      }

      ########################## Now we do the check's ##########################
      # Validate device short name
      my $deviceName_s = $ecuc_ph->{'rba_IoSigPwr_DevicePwrSply'}{'rba_IoSigPwr_DeviceCompName'}{'content'};

      $deviceName_s =~ /rba_IoExt([A-Za-z0-9]+)/;
      if ( defined $1 )
      {
        $deviceName_s = uc($1);
      }

      if ( $ecucConfDevice_s ne $deviceName_s )
      {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "rba_IoSigPwr_ConfiguredDevice for device \"$ecucDeviceName_s\" ".
                           "is configured as $ecucConfDevice_s but the device registered in rba_IoSigPwr is $deviceName_s!\n");
      }

      if ( exists ( $ecuc_ph->{'rba_IoSigPwr_DevicePwrSply'}{'rba_IoSigPwr_NumWakPins'} ) )
      {
        my $numWakPins_s = $ecuc_ph->{'rba_IoSigPwr_DevicePwrSply'}{'rba_IoSigPwr_NumWakPins'}{'content'};

        if ( $ecucWakPin_s > $numWakPins_s )
        {
          conf_process::Exit("ERROR ($nameAction_s): ".
                             "rba_IoSigPwr_WakConnection for device \"$ecucDeviceName_s\" ".
                             "is configured on WAK Pin \"WAK$ecucWakPin_s\" which is not available!\n".
                             "Available WAK# connections are only until: WAK$numWakPins_s.\n".
                             "Note that the \"Voltage Regulator\" registered in rba_IoSigPwr is $deviceName_s!");
        }
      }
    }
  }
  return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it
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

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigPwr_General'};
  if (!defined($ecucGeneral_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoSigPwr_DevErrorDetect'};
  if (!defined($ecucDevErrorDetect_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
  }
  $result_h{'rba_IoSigPwr_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

  # Validate and store the main relay diagnosis switch
  my $ecucDiagApi_ph = $ecucGeneral_ph->{'rba_IoSigPwr_DiagApi'};
  if (!defined($ecucDiagApi_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No main relay diagnosis setting found!");
  }
  $result_h{'rba_IoSigPwr_DiagApi'} = conf_process::GetBoolean($ecucDiagApi_ph->{'content'});


  # Validate and store the PVMT API switch
  my $ecucPvmtApi_ph = $ecucGeneral_ph->{'rba_IoSigPwr_PvmtApi'};
  if (!defined($ecucPvmtApi_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No PVMT API setting found!");
  }
  $result_h{'rba_IoSigPwr_PvmtApi'} = conf_process::GetBoolean( $ecucPvmtApi_ph->{'content'} );

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoSigPwr_VersionInfoApi'};
  if (!defined($ecucVersionInfoApi_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
  }
  $result_h{'rba_IoSigPwr_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );

  return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfigSet: Checks the validity of the configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: Reference to (already prepared) PVMT device list [IN]
# $_[4]: Reference to (already prepared) main PVMT signal configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigSet
{
  # Store supplied information
  my $nameAction_s      = $_[0];
  my $ecuc_ph           = $_[1];
  my $general_ph        = $_[2];
  my $pvmtDevs_ph       = $_[3];
  my $pvmtSignalMain_ph = $_[4];
  my %result_h;

  # Get post-build datasets from ECUC values
  my $ecucConfigSet_pa = $ecuc_ph->{'rba_IoSigPwr_ConfigSet'};

  # Loop over all available PostBuild configurations
  foreach my $ecucPostBuildConfig_ph (sort{ $a->{'rba_IoSigPwr_ConfigSet__KEY'}{'content'}
                                            cmp
                                            $b->{'rba_IoSigPwr_ConfigSet__KEY'}{'content'}
                                          }(@{$ecucConfigSet_pa}))
  {
    my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_IoSigPwr_ConfigSet__KEY'}{'content'};

    #-------------------------------------------------------------------------------------------
    # get name of config set and extension (e.g rba_IoSigPwrConfigSet_4cyl and 4Cyl)
    #-------------------------------------------------------------------------------------------


    $result_h{$ecucPbCfg_ShortName_s}{'ConfName'} = GetPostBuildConfigSetID( $nameAction_s, $ecucPbCfg_ShortName_s );

    my %signalsPvmt_h;
    my %signalsMrly_h;
    my %signalsVltSply_h;

    # Check if this PostBuild configuration contains any Main relay signals
    if(defined($ecucPostBuildConfig_ph->{'rba_IoSigPwr_SignalMrly'}))
    {
      # Loop over all available PVMT signal configurations (in no particular order)
      my $ecucMrlySignal_ph = $ecucPostBuildConfig_ph->{'rba_IoSigPwr_SignalMrly'};

      # Extract the parameters from the signal configuration
      my $ecucSignalShortName_s   = $ecucMrlySignal_ph->{'rba_IoSigPwr_SignalMrly__KEY'}{'content'};
      my $ecucConnectedTo_s       = $ecucMrlySignal_ph->{'rba_IoSigPwr_ConnectedTo'}{'content'};

      if (!defined($ecucMrlySignal_ph->{'rba_IoSigPwr_RtePortGeneration'}))
      {
        conf_process::Exit("ERROR ($nameAction_s): No RtePortGeneration tag found!");
      }
      else
      {
        my $ecucRtePortGeneration_s = conf_process::GetBoolean($ecucMrlySignal_ph->{'rba_IoSigPwr_RtePortGeneration'}{'content'});
        $signalsMrly_h{$ecucSignalShortName_s}{'rba_IoSigPwr_RtePortGeneration'} = $ecucRtePortGeneration_s;
      }

      my $ecucDemOl_s             = defined $ecucMrlySignal_ph->{'rba_IoSigPwr_DiagDemEventOL'}{'content'}
                                    ? $ecucMrlySignal_ph->{'rba_IoSigPwr_DiagDemEventOL'}{'content'}
                                    : undef;
      my $ecucDemScb_s            = defined $ecucMrlySignal_ph->{'rba_IoSigPwr_DiagDemEventSCB'}{'content'}
                                    ? $ecucMrlySignal_ph->{'rba_IoSigPwr_DiagDemEventSCB'}{'content'}
                                    : undef;
      my $ecucDemScg_s            = defined $ecucMrlySignal_ph->{'rba_IoSigPwr_DiagDemEventSCG'}{'content'}
                                    ? $ecucMrlySignal_ph->{'rba_IoSigPwr_DiagDemEventSCG'}{'content'}
                                    : undef;
      my $ecucDemOl_DynCreate_s   = defined $ecucMrlySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_OL'}{'content'}
                                    ? $ecucMrlySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_OL'}{'content'}
                                    : undef;
      my $ecucDemScb_DynCreate_s  = defined $ecucMrlySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCB'}{'content'}
                                    ? $ecucMrlySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCB'}{'content'}
                                    : undef;
      my $ecucDemScg_DynCreate_s  = defined $ecucMrlySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCG'}{'content'}
                                    ? $ecucMrlySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCG'}{'content'}
                                    : undef;

      # Add parameters to the signal hash
      $signalsMrly_h{$ecucSignalShortName_s}{'rba_IoSigPwr_ConnectedTo'}            = $ecucConnectedTo_s;
      $signalsMrly_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DiagDemEventOL'}         = $ecucDemOl_s;
      $signalsMrly_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DiagDemEventSCB'}        = $ecucDemScb_s;
      $signalsMrly_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DiagDemEventSCG'}        = $ecucDemScg_s;
      $signalsMrly_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_OL'}  = $ecucDemOl_DynCreate_s;
      $signalsMrly_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCB'} = $ecucDemScb_DynCreate_s;
      $signalsMrly_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_MRLY_SCG'} = $ecucDemScg_DynCreate_s;

      $result_h{$ecucPbCfg_ShortName_s}{'rba_IoSigPwr_MrlySignals'}   = \%signalsMrly_h;
    }

    # Check if this PostBuild configuration contains any VltSply signals
    if(defined($ecucPostBuildConfig_ph->{'rba_IoSigPwr_SignalVltSply'}))
    {
      # Loop over all available Voltage Supply signal configurations
      foreach my $ecucVltSplySignal_ph (@{$ecucPostBuildConfig_ph->{'rba_IoSigPwr_SignalVltSply'}})
      {
        # Extract the parameters from the signal configuration
        my $ecucSignalShortName_s   = $ecucVltSplySignal_ph->{'rba_IoSigPwr_SignalVltSply__KEY'}{'content'};
        my $ecucConnectedTo_s       = $ecucVltSplySignal_ph->{'rba_IoSigPwr_ConnectedTo'}{'content'};

        if (!defined($ecucVltSplySignal_ph->{'rba_IoSigPwr_RtePortGeneration'}))
        {
          conf_process::Exit("ERROR ($nameAction_s): No RtePortGeneration tag found!");
        }
        else
        {
          my $ecucRtePortGeneration_s = conf_process::GetBoolean($ecucVltSplySignal_ph->{'rba_IoSigPwr_RtePortGeneration'}{'content'});
          $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_RtePortGeneration'} = $ecucRtePortGeneration_s;
        }

        my $ecucDemCollErr_s        = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventCollErr'}{'content'}
                                      ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventCollErr'}{'content'}
                                      : undef;
        my $ecucDemOt_s             = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventOT'}{'content'}
                                      ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventOT'}{'content'}
                                      : undef;
        my $ecucDemOV_s             = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventOV'}{'content'}
                                      ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventOV'}{'content'}
                                      : undef;
        my $ecucDemScg_s            = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventSCG'}{'content'}
                                      ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventSCG'}{'content'}
                                      : undef;
        my $ecucDemUV_s             = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventUV'}{'content'}
                                      ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DiagDemEventUV'}{'content'}
                                      : undef;
        my $ecucDemCollErr_DynCreate_s
            = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_CollErr'}{'content'}
              ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_CollErr'}{'content'}
              : undef;
        my $ecucDemOt_DynCreate_s
            = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OT'}{'content'}
              ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OT'}{'content'}
              : undef;
        my $ecucDemOV_DynCreate_s
            = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OV'}{'content'}
              ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OV'}{'content'}
              : undef;
        my $ecucDemScg_DynCreate_s
            = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_SCG'}{'content'}
              ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_SCG'}{'content'}
              : undef;
        my $ecucDemUV_DynCreate_s
            = defined $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_UV'}{'content'}
              ? $ecucVltSplySignal_ph->{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_UV'}{'content'}
              : undef;

        # Add parameters to the signal hash
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_ConnectedTo'}         = $ecucConnectedTo_s;
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DiagDemEventCollErr'} = $ecucDemCollErr_s;
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DiagDemEventOT'}      = $ecucDemOt_s;
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DiagDemEventOV'}      = $ecucDemOV_s;
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DiagDemEventSCG'}     = $ecucDemScg_s;
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DiagDemEventUV'}      = $ecucDemUV_s;

        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_CollErr'}
            = $ecucDemCollErr_DynCreate_s;
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OT'}
            = $ecucDemOt_DynCreate_s;
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_OV'}
            = $ecucDemOV_DynCreate_s;
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_SCG'}
            = $ecucDemScg_DynCreate_s;
        $signalsVltSply_h{$ecucSignalShortName_s}{'rba_IoSigPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_UV'}
            = $ecucDemUV_DynCreate_s;

        $result_h{$ecucPbCfg_ShortName_s}{'rba_IoSigPwr_VltSplySignals'}   = \%signalsVltSply_h;
      }
    }

    # Only evaluate PVMT settings when PVMT API is activated
    if ($general_ph->{'rba_IoSigPwr_PvmtApi'} == 1)
    {
      my %connectorsPvmt_h;

      # Get the name of the main PVMT signal
      my $namePvmtSignalMain_s = $pvmtSignalMain_ph->{'ShortName'};
      # Add the ConnectedTo string of the main PVMT signal as the first key of the hash of connectors
      $connectorsPvmt_h{$pvmtSignalMain_ph->{'rba_IoSigPwr_ConnectedTo'}} = $namePvmtSignalMain_s;

      # Check if this PostBuild configuration contains any PVMT signals
      if(defined($ecucPostBuildConfig_ph->{'rba_IoSigPwr_SignalPvmt'}))
      {
        # Loop over all available PVMT signal configurations (in no particular order)
        foreach my $ecucPvmtSignal_ph (@{$ecucPostBuildConfig_ph->{'rba_IoSigPwr_SignalPvmt'}})
        {
          # Extract the mandatory parameters from the signal configuration
          my $ecucSignalShortName_s = $ecucPvmtSignal_ph->{'rba_IoSigPwr_SignalPvmt__KEY'}{'content'};
          my $ecucConnectedTo_s     = $ecucPvmtSignal_ph->{'rba_IoSigPwr_ConnectedTo'}{'content'};

          # Check if the PVMT device in the ConnectedTo parameter is known
          my $namePvmtDevice = GetDeviceType($nameAction_s, $ecucConnectedTo_s);
          if (!exists($pvmtDevs_ph->{$namePvmtDevice}))
          {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The PVMT device \"$namePvmtDevice\" in the ConnectedTo parameter of ".
                               "the PVMT signal \"$ecucSignalShortName_s\" ".
                               "can not be found in the PVMT device list!");
          }

          # Validate that no other PVMT signal with the same ConnectedTo string exists
          if (exists($connectorsPvmt_h{$ecucConnectedTo_s}))
          {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The PVMT signals \"$ecucSignalShortName_s\" and ".
                               "\"$connectorsPvmt_h{$ecucConnectedTo_s}\" in Post-build dataset ".
                               "\"$ecucPbCfg_ShortName_s\" have the same ConnectedTo parameter ".
                               "\"$ecucConnectedTo_s\"!");
          }
          else
          {
            $connectorsPvmt_h{$ecucConnectedTo_s} = $ecucSignalShortName_s;
          }
          # Add parameters to the signal hash
          $signalsPvmt_h{$ecucSignalShortName_s} = {'rba_IoSigPwr_ConnectedTo' => $ecucConnectedTo_s};
        }
      }
      # Add PVMT signals to the result hash.
      $result_h{$ecucPbCfg_ShortName_s}{'rba_IoSigPwr_PvmtSignals'} = \%signalsPvmt_h;
    }
  }
  return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPowerDevice: Checks the validity of the power device configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetPowerDevice
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h;

  # Get power device information from ECUC values
  my $ecucPwrDev_ph = $ecuc_ph->{'rba_IoSigPwr_DevicePwrSply'};
  if (!defined($ecucPwrDev_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No power device section found in ECU configuration parameters!");
  }
  # Check if a short name was configured
  if (!defined($ecucPwrDev_ph->{'rba_IoSigPwr_DevicePwrSply__KEY'}))
  {
    conf_process::Exit("ERROR ($nameAction_s): No short name found for the power supply device!");
  }

  # Validate device name
  my $ecucDeviceName_ph = $ecucPwrDev_ph->{'rba_IoSigPwr_DeviceCompName'};
  if (!defined($ecucDeviceName_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No component name found for the power supply device!");
  }
  my $ecucDeviceName_s = $ecucDeviceName_ph->{'content'};
  $ecucDeviceName_s =~ /rba_IoExt([A-Za-z0-9]+)/;
  if ( defined $1 )
  {
    $ecucDeviceName_s = uc($1);
  }
  if ((length($ecucDeviceName_s) == 0) || ($ecucDeviceName_s !~ /[A-Za-z0-9_]/))
  {
    conf_process::Exit("ERROR ($nameAction_s): ".
                       "The device name \"$ecucDeviceName_s\" contains invalid characters or is empty!");
  }

  # Validate and store device driver's component name
  my $ecucDeviceCompName_ph = $ecucPwrDev_ph->{'rba_IoSigPwr_DeviceCompName'};
  if (!defined($ecucDeviceCompName_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No driver component name found for device \"$ecucDeviceName_s\"!");
  }
  my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
  if ((length($ecucDeviceCompName_s) == 0) || ($ecucDeviceCompName_s !~ /[A-Za-z][A-Za-z0-9_]*/))
  {
    conf_process::Exit("ERROR ($nameAction_s): ".
                       "The drive component name for device \"$ecucDeviceName_s\" ".
                       "contains invalid characters or is empty!");
  }
  $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_DeviceCompName'} = $ecucDeviceCompName_s;

  # Validate and store device descriptor name
  my $ecucDeviceDescName_ph = $ecucPwrDev_ph->{'rba_IoSigPwr_DeviceDescName'};
  if (!defined($ecucDeviceDescName_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No descriptor name found for device \"$ecucDeviceName_s\"!");
  }
  my $ecucDeviceDescName_s = $ecucDeviceDescName_ph->{'content'};
  if (length($ecucDeviceDescName_s) == 0)
  {
    conf_process::Exit("ERROR ($nameAction_s): The descriptor name for device \"$ecucDeviceName_s\" is empty!");
  }
  $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_DeviceDescName'} = $ecucDeviceDescName_s;

  # Validate and store device header file name
  my $ecucDeviceHeader_ph = $ecucPwrDev_ph->{'rba_IoSigPwr_DeviceHeader'};
  if (!defined($ecucDeviceHeader_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No header file name found for device \"$ecucDeviceName_s\"!");
  }
  my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
  if ((length($ecucDeviceHeader_s) == 0) || ($ecucDeviceHeader_s !~ /[A-Za-z][A-Za-z0-9_]*\.h/))
  {
    conf_process::Exit("ERROR ($nameAction_s): ".
                       "The header file name for device \"$ecucDeviceName_s\" ".
                       "contains invalid characters or is empty!");
  }
  $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_DeviceHeader'} = $ecucDeviceHeader_s;

  # Get the features of this power device from ECUC values and store them in normalized form
  my $ecucPwrDevFeatures_pa = $ecucPwrDev_ph->{'rba_IoSigPwr_Feature'};

  # Add the array of device feature parameters to the result hash
  foreach my $ecucPwrDevFeature_ph (sort ({$a->{'content'} cmp $b->{'content'}} @{$ecucPwrDevFeatures_pa}))
  {
    if (!exists($ecucPwrDevFeature_ph->{'content'}))
    {
      conf_process::Exit("ERROR ($nameAction_s): No value for rba_IoSigPwr_Feature found!");
    }
    my $ecucPwrDevFeature_s = $ecucPwrDevFeature_ph->{'content'};
    if ((length($ecucPwrDevFeature_s) == 0) || ($ecucPwrDevFeature_s !~ /[A-Za-z0-9_]/))
    {
      conf_process::Exit("ERROR ($nameAction_s): ".
                         "Found a rba_IoSigPwr_Feature containing invalid characters or being empty!");
    }
    push (@{$result_h{$ecucDeviceName_s}{'rba_IoSigPwr_Features'}}, $ecucPwrDevFeature_s);
  }

  # Get the read only features of this power device from ECUC values and store them in normalized form
  $ecucPwrDevFeatures_pa = $ecucPwrDev_ph->{'rba_IoSigPwr_FeatureReadOnly'};

  # Add the array of read only device feature parameters to the result hash
  foreach my $ecucPwrDevFeature_ph (sort ({$a->{'content'} cmp $b->{'content'}} @{$ecucPwrDevFeatures_pa}))
  {
    if (!exists($ecucPwrDevFeature_ph->{'content'}))
    {
      conf_process::Exit("ERROR ($nameAction_s): No value for rba_IoSigPwr_FeatureReadOnly found!");
    }
    my $ecucPwrDevFeature_s = $ecucPwrDevFeature_ph->{'content'};
    if ((length($ecucPwrDevFeature_s) == 0) || ($ecucPwrDevFeature_s !~ /[A-Za-z0-9_]/))
    {
      conf_process::Exit("ERROR ($nameAction_s): ".
                         "Found a rba_IoSigPwr_FeatureReadOnly containing invalid characters or being empty!");
    }
    push (@{$result_h{$ecucDeviceName_s}{'rba_IoSigPwr_FeaturesReadOnly'}}, $ecucPwrDevFeature_s);
  }

  # Validate and store device descriptor name
  if (!defined($ecucPwrDev_ph->{'rba_IoSigPwr_Rst5_Present'}))
  {
      conf_process::Exit("ERROR ($nameAction_s): No RST5 tag found for device \"$ecucDeviceName_s\"!");
  }
  else
  {
      my $ecucRst5_Present_s = conf_process::GetBoolean(lc($ecucPwrDev_ph->{'rba_IoSigPwr_Rst5_Present'}{'content'}));
      $ecucRst5_Present_s    = (($ecucRst5_Present_s != 0) ? 'true' : 'false');
      $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_Rst5_Present'} = $ecucRst5_Present_s;
  }

  # Validate and store the sensor supply off state
  if (!defined($ecucPwrDev_ph->{'rba_IoSigPwr_SensSplyControl'}))
  {
    #This is the default value: false.
    $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_SensSplyControl'} = 'false';
  }
  else
  {
    my $ecucSensSplyControl_s = conf_process::GetBoolean(lc($ecucPwrDev_ph->{'rba_IoSigPwr_Rst5_Present'}{'content'}));
    $ecucSensSplyControl_s    = (($ecucSensSplyControl_s != 0) ? 'true' : 'false');
    $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_SensSplyControl'} = $ecucSensSplyControl_s;
  }

  # Validate and store device descriptor name
  if (!defined($ecucPwrDev_ph->{'rba_IoSigPwr_SensSplyDescName'}))
  {
    if ( ($result_h{$ecucDeviceName_s}{'rba_IoSigPwr_SensSplyControl'} eq 'true') )
    {
      conf_process::Exit("ERROR ($nameAction_s): No value for rba_IoSigPwr_SensSplyDescName found, but SensSplyControl is true!");
    }
  }
  else
  {
    if (   (length($ecucPwrDev_ph->{'rba_IoSigPwr_SensSplyDescName'}{'content'}) == 0)
        && ($result_h{$ecucDeviceName_s}{'rba_IoSigPwr_SensSplyControl'} eq 'true'))
    {
      conf_process::Exit("ERROR ($nameAction_s): The rba_IoSigPwr_SensSplyDescName tag for device \"$ecucDeviceName_s\" is empty!");
    }
    else
    {
      $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_SensSplyDescName'} = $ecucPwrDev_ph->{'rba_IoSigPwr_SensSplyDescName'}{'content'};
    }
  }

  if( exists $ecucPwrDev_ph->{'rba_IoSigPwr_WakEvents'} )
  {
    # Get the supported wakeup events of this power device from ECUC values and store them in normalized form
    my $ecucPwrDevWakEvents_pa = $ecucPwrDev_ph->{'rba_IoSigPwr_WakEvents'};

    # Add the array of device feature parameters to the result hash
    foreach my $ecucPwrDevWakEvents_ph (sort ({$a->{'content'} cmp $b->{'content'}} @{$ecucPwrDevWakEvents_pa}))
    {
      if (!exists($ecucPwrDevWakEvents_ph->{'content'}))
      {
        # To be activated when all the other Stabi's have implemented this feature.
        # conf_process::Exit("ERROR ($nameAction_s): No value for rba_IoSigPwr_WakEvents found!");
      }
      my $ecucPwrDevWakeEvents_s = $ecucPwrDevWakEvents_ph->{'content'};
      if ((length($ecucPwrDevWakeEvents_s) == 0) || ($ecucPwrDevWakeEvents_s !~ /[A-Za-z0-9_]/))
      {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "Found a rba_IoSigPwr_WakEvents containing invalid characters or being empty!");
      }
      push (@{$result_h{$ecucDeviceName_s}{'rba_IoSigPwr_WakEvents'}}, $ecucPwrDevWakeEvents_s);
    }
  }
  return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPvmtDevices: Checks the validity of the PVMT device configuration data and stores it in a more
#                 efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetPvmtDevices
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my $general_ph   = $_[2];
  my %result_h;

  # Only evaluate the PVMT device section when PVMT API is activated
  if ($general_ph->{'rba_IoSigPwr_PvmtApi'} == 1)
  {
    # Get PVMT device information from ECUC values
    my $ecucPvmtDevices_pa = $ecuc_ph->{'rba_IoSigPwr_DevicePvmt'};

    if (!defined($ecucPvmtDevices_pa))
    {
      conf_process::Exit("ERROR ($nameAction_s): ".
                         "The PVMT API is enabled but the configuration contains no PVMT devices!");
    }

    # Add all devices to the result hash
    foreach my $ecucPvmtDev_ph (sort(@{$ecucPvmtDevices_pa}))
    {
      # Validate device short name
      my $ecucDeviceName_ph = $ecucPvmtDev_ph->{'rba_IoSigPwr_DevicePvmt__KEY'};
      if (!defined($ecucDeviceName_ph))
      {
        conf_process::Exit("ERROR ($nameAction_s): No short name found for the PVMT device!");
      }
      my $ecucDeviceName_s = $ecucDeviceName_ph->{'content'};
      if ((length($ecucDeviceName_s) == 0) || ($ecucDeviceName_s !~ /[A-Za-z0-9_]/))
      {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "The device name \"$ecucDeviceName_s\" contains invalid characters or is empty!");
      }

      # Validate and store device driver's component name
      my $ecucDeviceCompName_ph = $ecucPvmtDev_ph->{'rba_IoSigPwr_DeviceCompName'};
      if (!defined($ecucDeviceCompName_ph))
      {
        conf_process::Exit("ERROR ($nameAction_s): No driver component name found for device \"$ecucDeviceName_s\"!");
      }
      my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
      if ((length($ecucDeviceCompName_s) == 0) || ($ecucDeviceCompName_s !~ /[A-Za-z][A-Za-z0-9_]*/))
      {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "The drive component name for device \"$ecucDeviceName_s\" ".
                           "contains invalid characters or is empty!");
      }
      $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_DeviceCompName'} = $ecucDeviceCompName_s;

      # Validate and store device descriptor name
      my $ecucDeviceDescName_ph = $ecucPvmtDev_ph->{'rba_IoSigPwr_DeviceDescName'};
      if (!defined($ecucDeviceDescName_ph))
      {
        conf_process::Exit("ERROR ($nameAction_s): No descriptor name found for device \"$ecucDeviceName_s\"!");
      }
      my $ecucDeviceDescName_s = $ecucDeviceDescName_ph->{'content'};
      if (length($ecucDeviceDescName_s) == 0)
      {
        conf_process::Exit("ERROR ($nameAction_s): The descriptor name for device \"$ecucDeviceName_s\" is empty!");
      }
      $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_DeviceDescName'} = $ecucDeviceDescName_s;

      # Validate and store device header file name
      my $ecucDeviceHeader_ph = $ecucPvmtDev_ph->{'rba_IoSigPwr_DeviceHeader'};
      if (!defined($ecucDeviceHeader_ph))
      {
        conf_process::Exit("ERROR ($nameAction_s): No header file name found for device \"$ecucDeviceName_s\"!");
      }
      my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
      if ((length($ecucDeviceHeader_s) == 0) || ($ecucDeviceHeader_s !~ /[A-Za-z][A-Za-z0-9_]*\.h/))
      {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "The header file name for device \"$ecucDeviceName_s\" ".
                           "contains invalid characters or is empty!");
      }
      $result_h{$ecucDeviceName_s}{'rba_IoSigPwr_DeviceHeader'} = $ecucDeviceHeader_s;

      # Validate and store optional feature ABE impact
      if (!defined($ecucPvmtDev_ph->{'rba_IoSigPwr_DeviceAbeImpact'}))
      {
        conf_process::Exit("ERROR ($nameAction_s): No rba_IoSigPwr_DeviceAbeImpact info found for device \"$ecucDeviceName_s\"!");
      }
      else
      {
        my $ecucDeviceAbeImpact_s = conf_process::GetBoolean($ecucPvmtDev_ph->{'rba_IoSigPwr_DeviceAbeImpact'}{'content'});
        $ecucDeviceAbeImpact_s    = (($ecucDeviceAbeImpact_s != 0) ? 'true' : 'false');
        $result_h{$ecucDeviceName_s}{'ecucDeviceAbeImpact'} = $ecucDeviceAbeImpact_s;
      }

      # Validate and store optional feature PVMT supported features
      my $ecucDevicePvmtSupport_s = 0;
      if (!defined($ecucPvmtDev_ph->{'rba_IoSigPwr_DevicePvmtSupported'}))
      {
        # Remove this for next Release, as all should have implemented it by then.
        $ecucDevicePvmtSupport_s = 'true';
        $result_h{$ecucDeviceName_s}{'ecucDevicePvmtSupported'} = $ecucDevicePvmtSupport_s;
        # This will have to be used instead, when all modules support this.
        #conf_process::Exit("ERROR ($nameAction_s): No rba_IoSigPwr_DevicePvmtSupported info found for device \"$ecucDeviceName_s\"!");
      }
      else
      {
        $ecucDevicePvmtSupport_s = conf_process::GetBoolean($ecucPvmtDev_ph->{'rba_IoSigPwr_DevicePvmtSupported'}{'content'});
        $ecucDevicePvmtSupport_s    = (($ecucDevicePvmtSupport_s != 0) ? 'true' : 'false');
        $result_h{$ecucDeviceName_s}{'ecucDevicePvmtSupported'} = $ecucDevicePvmtSupport_s;
      }
    }
  }
  return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPvmtMainSignal: Checks the validity of the main PVMT signal and stores it in a internal hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: Reference to (already prepared) PVMT device list [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetPvmtMainSignal
{
  # Store supplied information
  my $nameAction_s   = $_[0];
  my $ecuc_ph        = $_[1];
  my $general_ph     = $_[2];
  my $pvmtDevs_ph    = $_[3];
  my %result_h;

  # Only evaluate the main PVMT signal when PVMT API is activated
  if ($general_ph->{'rba_IoSigPwr_PvmtApi'} == 1)
  {
    # Validate and store the name of the PVMT main signal
    if ( exists($ecuc_ph->{'rba_IoSigPwr_SignalPvmtMain'}) )
    {
      my $ecucPvmtSignalMain_ph = $ecuc_ph->{'rba_IoSigPwr_SignalPvmtMain'};

      # Extract the mandatory parameters of the main PVMT signal
      my $ecucSignalShortName_s = $ecucPvmtSignalMain_ph->{'rba_IoSigPwr_SignalPvmtMain__KEY'}{'content'};
      my $ecucConnectedTo_s = $ecucPvmtSignalMain_ph->{'rba_IoSigPwr_ConnectedTo'}{'content'};

      my $namePvmtDevice = GetDeviceType($nameAction_s, $ecucConnectedTo_s);

      # Check if the PVMT device in the ConnectedTo parameter is known
      if (!exists($pvmtDevs_ph->{$namePvmtDevice}))
      {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "The PVMT device \"$namePvmtDevice\" in the ConnectedTo parameter of ".
                           "the main PVMT signal \"$ecucSignalShortName_s\" ".
                           "can not be found in the PVMT device list!");
      }

      # Add the parameters of the main PVMT signal to the result hash.
      $result_h{'ShortName'}                = $ecucSignalShortName_s;
      $result_h{'rba_IoSigPwr_ConnectedTo'} = $ecucConnectedTo_s;
    }
    else
    {
      $general_ph->{'rba_IoSigPwr_PvmtApi'} = 0;
    }
  }
  return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceParameter: Takes the hash of registered devices and searches for the device with the
#                     given device type. Returns the requested parameter of that device.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: DeviceType string [IN]
# $_[3]: Parameter string [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceParameter
{
  my $nameAction_s = $_[0];
  my $devices_ph   = $_[1];
  my $deviceType_s = $_[2];
  my $nameParam_s  = $_[3];
  my $result_s     = '';

  # Find the registered device that is associated to the given device type.
  my $device_h = $devices_ph->{$deviceType_s};

  # Check if a registered device exists
  if (defined $device_h)
  {
    $result_s = $device_h->{$nameParam_s};
  }
  else
  {
    conf_process::Exit("ERROR ($nameAction_s): ".
                       "Device type \"$deviceType_s\" has no registered devices associated to it!");
  }
  return $result_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceType: Extracts the device type from a given ConnectedTo string.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: ConnectedTo string [IN]
#
# Example:
# Input:   "CJ950_1"
# Returns: "CJ950"
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceType
{
  my $nameAction_s   = $_[0];
  my $connectedTo_s  = $_[1];

  $connectedTo_s =~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/;

  if(!defined $1)
  {
    conf_process::Exit("ERROR ($nameAction_s): \"$connectedTo_s\" is not a valid device type string!");
  }

  return $1;
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#----------------------------------------------------------------------------------------------------------------------
sub CreateDefine
{
  my $name_s  = $_[0];
  my $value_s = $_[1];

  return sprintf( "#define %-70s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# CreateInclude: Returns a string for header inclusion with AR version check.
#
# Parameters:
# $_[0]: Name of the header [IN]
# $_[1]: Name of the foreign component [IN]
#
# Returns: Include string
#----------------------------------------------------------------------------------------------------------------------
sub CreateInclude
{
  my $nameHeaderFile_s = $_[0];
  my $nameComp_s       = $_[1];
  my $include_s        = '';

  $include_s .= "#include \"".$nameHeaderFile_s."\"\n".
                "#if (!defined(".uc($nameComp_s)."_AR_RELEASE_MAJOR_VERSION) || \\\n".
                "             (".uc($nameComp_s)."_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))\n".
                "# error \"AUTOSAR major version undefined or mismatched\"\n".
                "#endif\n".
                "#if (!defined(".uc($nameComp_s)."_AR_RELEASE_MINOR_VERSION) || \\\n".
                "             (".uc($nameComp_s)."_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))\n".
                "# error \"AUTOSAR minor version undefined or mismatched\"\n".
                "#endif\n".
                "\n";

  return $include_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the individual ID from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
#
# Example:
# Input:   "IoSigPwr_ConfigSet_4cyl"
# Returns: "_4cyl"
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
  my $nameAction_s    = $_[0];
  my $nameConfigSet_s = $_[1];

  my $nameConfigSetID_s = '';

  if ( $nameConfigSet_s =~ /^rba_IoSigPwr_ConfigSet$/ )
  {
    $nameConfigSetID_s = '';
  }
  elsif ( $nameConfigSet_s =~ /^rba_IoSigPwr_ConfigSet(_.+)$/ )
  {
    $nameConfigSetID_s = $1;
  }
  else
  {
    conf_process::Exit( "ERROR ($nameAction_s): \"$nameConfigSet_s\" is not a valid PostBuild configuration name!" .
                        "Valid names are: rba_IoSigPwr or rba_IoSigPwr_<PostbuildName>" );
  }

  return $nameConfigSetID_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}
