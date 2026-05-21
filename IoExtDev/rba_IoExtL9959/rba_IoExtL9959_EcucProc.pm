#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#
package rba_IoExtL9959_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Called by the configuration framework to allow ECUC processors to forward configuration data
#
# Parameters:
#----------------------------------------------------------------------------------------------------------------------
sub ForwardDevInfo
{
  my %ecucGeneral_h;
  my %ecucDevices_h;

  # Create initial log entry
  my $nameAction_s = 'rba_IoExtL9959_ForwardDevInfo';
  conf_process::Log("Starting action \"$nameAction_s\".");
  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoExtL9959');
  # Check if configuration is available
  if ( defined $ecuc_ph )
  {

    # Get the ECUC values for this module
    %ecucGeneral_h = GetGeneral( $nameAction_s, $ecuc_ph );
    %ecucDevices_h = GetDevices( $nameAction_s, $ecuc_ph );

    my $numberOfDevices_s = keys( %{ $ecucDevices_h{'deviceIds_h'} } );
    if ( 0 < $numberOfDevices_s )
    {
      # forward to IoSigHbr
      conf_process::Push(
                          'rba_IoExtL9959',
                          ["rba_IoSigHbr"],
                          {
                            'rba_IoSigHbr__KEY'   => { 'content' => 'rba_IoSigHbr' },
                            'rba_IoSigHbr_Device' => {
                                        'rba_IoSigHbr_Device__KEY'    => { 'content' => 'L9959' },
                                        'rba_IoSigHbr_DeviceCompName' => { 'content' => 'rba_IoExtL9959' },
                                        'rba_IoSigHbr_DeviceDescName' =>
                                                          { 'content' => 'rba_IoExtL9959_HbrInterface_cst' },
                                        'rba_IoSigHbr_DeviceHeader'   => { 'content' => 'rba_IoExtL9959.h' },
                            },
                          },
                          '/RB/RBA/rba_IoSigHbr/EcucModuleDefs'
      );
      conf_process::Log("Register rba_IoExtL9959 as L9959 device in rba_IoSigHbr.");

      # Only forward device information if DIAG API is enabled
      if ( $ecucGeneral_h{'rba_IoExtL9959_DiagApi'} == 1 )
      {
        conf_process::Push(
                            'rba_IoExtL9959',
                            ["rba_IoDiagHbr"],
                            {
                              'rba_IoDiagHbr__KEY'   => { 'content' => 'rba_IoDiagHbr' },
                              'rba_IoDiagHbr_Device' => {
                                      'rba_IoDiagHbr_Device__KEY'    => { 'content' => 'L9959' },
                                      'rba_IoDiagHbr_DeviceCompName' => { 'content' => 'rba_IoExtL9959' },
                                      'rba_IoDiagHbr_DeviceDescName' =>
                                                        { 'content' => 'rba_IoExtL9959_DiagInterface_cst' },
                                      'rba_IoDiagHbr_DeviceHeader'   => { 'content' => 'rba_IoExtL9959.h' },
                              },
                            },
                            '/RB/RBA/rba_IoDiagHbr/EcucModuleDefs'
        );
        conf_process::Log("Registered rba_IoExtL9959 as Hbr device (L9959) in rba_IoDiagHbr.");
      }

      # Only forward device information if PVMT API is enabled
      if ( $ecucGeneral_h{'rba_IoExtL9959_PvmtApi'} == 1 )
      {
        conf_process::Push(
                            'rba_IoExtL9959',
                            ["rba_IoSigPwr"],
                            {
                              'rba_IoSigPwr__KEY'       => { 'content' => 'rba_IoSigPwr' },
                              'rba_IoSigPwr_DevicePvmt' => {
                                       'rba_IoSigPwr_DeviceAbeImpact' => { 'content' => 'false'},
                                       'rba_IoSigPwr_DevicePvmt__KEY' => { 'content' => 'L9959' },
                                       'rba_IoSigPwr_DeviceCompName'  => { 'content' => 'rba_IoExtL9959' },
                                       'rba_IoSigPwr_DeviceDescName'  =>
                                                         { 'content' => 'rba_IoExtL9959_PvmtInterface_cst' },
                                       'rba_IoSigPwr_DeviceHeader'    => { 'content' => 'rba_IoExtL9959.h' },
                                       'rba_IoSigPwr_DevicePvmtSupported' => { 'content' => 'true' },
                              },
                            },
                            '/RB/RBA/rba_IoSigPwr/EcucModuleDefs'
        );
        conf_process::Log("Registered rba_IoExtL9959 as PVMT device (L9959) in rba_IoSigPwr.");
      }

      # Loop over all post-build data sets
      foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_h{'DataSetsDevices'} } ) ) )
      {
        my @DeviceList_a;
        # Extract the variant name from the data set name
        my $nameVariant_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

        # Demanding of timer resources
        conf_process::Push(
                            'rba_IoExtL9959',
                            ["rba_IoExtLib"],
                            {
                              'rba_IoExtLib__KEY'      => { 'content' => 'rba_IoExtLib' },
                              'rba_IoExtLib_ConfigSet' => [
                                                            {
                                                              'rba_IoExtLib_ConfigSet__KEY' =>
                                                            { 'content' => 'rba_IoExtLib_ConfigSet' . $nameVariant_s },
                                                              'rba_IoExtLib_Timer' => [ { 'content' => 'L9959' } ]
                                                            }
                              ],
                            },
                            '/RB/RBA/rba_IoExtLib/EcucModuleDefs'
        );
        conf_process::Push(
                            'rba_IoExtL9959',
                            ["rba_IoExtLib"],
                            {
                              'rba_IoExtLib__KEY'      => { 'content' => 'rba_IoExtLib' },
                              'rba_IoExtLib_ConfigSet' => [
                                                            {
                                                              'rba_IoExtLib_ConfigSet__KEY' =>
                                                            { 'content' => 'rba_IoExtLib_ConfigSet' . $nameVariant_s },
                                                              'rba_IoExtLib_Timer' => [ { 'content' => 'L9959_OL' } ]
                                                            }
                              ],
                            },
                            '/RB/RBA/rba_IoExtLib/EcucModuleDefs'
        );

        # Push of keep alive info
        my $ecucDevices_ph = \%ecucDevices_h;
        my $DataSetDevices_ph = $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s};

        foreach my $nameDevice_s ( sort( keys( %{ $DataSetDevices_ph } ) ) )
        {
          my %DeviceHash_h;
          $DeviceHash_h{'content'} = "rba_IoExt".$nameDevice_s.$nameVariant_s;
          push(@DeviceList_a, \%DeviceHash_h);
        }

        conf_process::Push(
          'rba_IoExtL9959',
          ["rba_IoExtLib"],
          {
            'rba_IoExtLib__KEY'      => { 'content' => 'rba_IoExtLib' },
            'rba_IoExtLib_ConfigSet' =>
            [
              {
                'rba_IoExtLib_ConfigSet__KEY' => { 'content' => 'rba_IoExtLib_ConfigSet' . $nameVariant_s },
                'rba_IoExtLib_KeepAlive' =>
                [
                  { 'rba_IoExtLib_KeepAlive__KEY' => { 'content' => 'L9959'},
                    'rba_IoExtLib_IncludeHeader'  => { 'content' => 'rba_IoExtL9959.h'},
                    'rba_IoExtLib_DevNum'         => \@DeviceList_a, #Ida,Peter to be pushed
                    'rba_IoExtLib_DrvFunc'        => { 'content' => 'rba_IoExtL9959_KeepAliveError'},
                    'rba_IoExtLib_IniFunc'        => { 'content' => 'rba_IoExtL9959_KeepAliveErrorIni'}
                  }
                ]
              }
            ],
          },
          '/RB/RBA/rba_IoExtLib/EcucModuleDefs'
        );
      }
    }
    conf_process::Log("Push device info of rba_IoExtL9959 to rba_IoExtLib.");
  }
  # Create final log entry
  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardSigInfo: Called by the configuration framework to allow ECUC processors to forward configuration data
#
# Parameters:
#----------------------------------------------------------------------------------------------------------------------
sub ForwardSigInfo
{

  # Create initial log entry
  my $nameAction_s = 'rba_IoExtL9959_ForwardSigInfo';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoExtL9959');
  # Check if configuration is available
  if ( defined $ecuc_ph )
  {

    # Get the ECUC values for this module
    my $ecucSignals_ph = GetSignals( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h    = GetDevices( $nameAction_s, $ecuc_ph );

    my $numSignals_s = keys( %{ $ecucSignals_ph->{'SignalIds'} } );
    if ( 0 < $numSignals_s )
    {
      # Loop over all post-build data sets
      foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } ) ) )
      {
        # Extract the variant name from the data set name
        my $nameVariant_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

        # Loop over all signals in the current post-build data set

        my @ecucDioSignals_a        = ();
        my @ecucPwmSignals_a        = ();
        my @ecucSpiExternalDevice_a = ();
        my @ecucSpiSeqData_a        = ();
        my @ecucSpiJobData_a        = ();
        my @ecucSpiChaData_a        = ();

        foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
        {
          my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};

          # Prepare DIO and PWM Data pushes
          ( my $SignalDirData_ph, my $SignalDisData_ph, my $SignalPwmData_ph ) =
            PrepareDioPwmData( $ecucSignal_ph, $nameSignal_s, \%ecucDevices_h, $nameDataSet_s);

          push( @ecucDioSignals_a, $SignalDirData_ph );
          push( @ecucDioSignals_a, $SignalDisData_ph );
          push( @ecucPwmSignals_a, $SignalPwmData_ph );

          # Prepare Spi Data pushes
          my $nameDeviceSubst_s = $ecucSignal_ph->{'rba_IoExtL9959_Connector'};
          $nameDeviceSubst_s =~ s/^.*?_(.*)/L9959_$1/; #Subst DEV_ or DEVICE_ with L9959_

          ( my $ecucSpiExternalDevice_ph, my $SpiSeqData_pa, my $SpiJobData_pa, my $SpiChaData_pa ) =
            PrepareSpiData( $nameDeviceSubst_s, $nameVariant_s );

          # Collect Data for all post-build data sets
          push( @ecucSpiSeqData_a,        @{$SpiSeqData_pa} );
          push( @ecucSpiJobData_a,        @{$SpiJobData_pa} );
          push( @ecucSpiChaData_a,        @{$SpiChaData_pa} );
          push( @ecucSpiExternalDevice_a, $ecucSpiExternalDevice_ph )

        }    # End of loop over all signals in the current post-build data set
             #-------------------
             # Push to IoMcuDio
             #-------------------
        my %ecucDioPushData_h = (
                           'rba_IoMcuDio__KEY'      => { 'content' => "rba_IoMcuDio" },
                           'rba_IoMcuDio_ConfigSet' => {
                             'rba_IoMcuDio_ConfigSet__KEY' =>
                                                           { 'content' => 'rba_IoMcuDio_ConfigSet' . $nameVariant_s },
                             'rba_IoMcuDio_SignalDio' => \@ecucDioSignals_a
                           }
        );
        conf_process::Push( 'rba_IoExtL9959', ['rba_IoMcuDio'],
                            [ \%ecucDioPushData_h ],
                            "/RB/RBA/rba_IoMcuDio/EcucModuleDefs" );
        conf_process::Log("Push DIR and DIS info of rba_IoExtL9959 to rba_IoMcuDio.");

        #-------------------
        # Push to IoMcuPwm
        #-------------------
        my %ecucPwmPushData_h = (
                           'rba_IoMcuPwm__KEY'      => { 'content' => "rba_IoMcuPwm" },
                           'rba_IoMcuPwm_ConfigSet' => {
                             'rba_IoMcuPwm_ConfigSet__KEY' =>
                                                           { 'content' => 'rba_IoMcuPwm_ConfigSet' . $nameVariant_s },
                             'rba_IoMcuPwm_SignalPwm' => \@ecucPwmSignals_a
                           }
        );
        conf_process::Push( 'rba_IoExtL9959', ['rba_IoMcuPwm'],
                            [ \%ecucPwmPushData_h ],
                            "/RB/RBA/rba_IoMcuPwm/EcucModuleDefs" );
        conf_process::Log("Push Pwm info of rba_IoExtL9959 to rba_IoMcuPwm.");

        #---------------------------------------------------------------------------------------
        #  Push to SPI data
        #---------------------------------------------------------------------------------------
        my %ecucSpiPushData_h = (
                                  'Spi__KEY'  => { 'content' => 'Spi' },
                                  'SpiDriver' => {
                                                   'SpiDriver__KEY' => { 'content' => 'SpiDriver' . $nameVariant_s },
                                                   'SpiSequence'       => [@ecucSpiSeqData_a],
                                                   'SpiJob'            => [@ecucSpiJobData_a],
                                                   'SpiChannel'        => [@ecucSpiChaData_a],
                                                   'SpiExternalDevice' => [@ecucSpiExternalDevice_a],
                                  }
        );
        conf_process::Push( 'rba_IoExtL9959', ['Spi'], [ \%ecucSpiPushData_h ], '/AUTOSAR_Spi/EcucModuleDefs' );
        conf_process::Log("Push of SPI info for rba_IoExtL9959.");
      }    # end of Loop over all post-build data sets
    }
  }    # End of check if configuration is available
  # Create final log entry
  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToIoExtLibTestedFlags: Called by the configuration framework to forward configuration data for the
#
#
# Parameters:
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToIoExtLibTestedFlags
{
  # Create initial log entry
  my $nameAction_s = 'ForwardToIoExtLibTestedFlags';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoExtL9959');
  # Check if configuration is available
  if ( defined $ecuc_ph )
  {
    # Get the ECUC values for this module
    my $ecucSignals_ph   = GetSignals( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h    = GetDevices( $nameAction_s, $ecuc_ph );
    my $numDevices_s     = keys( %{ $ecucDevices_h{'deviceIds_h'} } );
    my $numSignals_s     = keys( %{ $ecucSignals_ph->{'SignalIds'} } );

    if( ( 0 < $numDevices_s ) && ( 0 < $numSignals_s ) )
    {
      # prepare pushing towards rba_IoExtLib
      my $dev_s               = 'L9959';
      my $compName_s          = 'rba_IoExtL9959';
      my $rbaDestModuleName_s = "rba_IoExtLib";
      my @tstdFlgs_a = ();

      # loop over all config-sets
      foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_h{'DataSetsDevices'} } ) ) )
      {
        my @tstdFlgsDev_a  = ();
        my @tstdFlgsDevices_a  = ();
        my $numDevice_s = 1;
        # loop over all devices
        foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_h{'DataSetsDevices'}->{$nameDataSet_s} } ) ) )
        {
          my @tstdFlgSignalConfigs_a = ();
          # loop over all signals (special case for L9959 --> only one signal per device)
          foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
          {
            my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
            if ( $ecucSignal_ph->{'rba_IoExtL9959_Connector'} eq $nameDevice_s )
            {
              # found signal, which belongs to config-set and device
              my %tstdFlgConfig_h = ();
              %tstdFlgConfig_h =
              (
                Module                                    => $compName_s,
                rba_IoExtLib_TstdFlgsSignal__KEY          => { content => $nameSignal_s },
                rba_IoExtLib_TstdFlgsSigType              => { content => "HBR" },
                rba_IoExtLib_TstdFlgsHbrBitsFwdActive     => { content => '22' }, # SCL+SCB2+SCG1
                rba_IoExtLib_TstdFlgsHbrBitsFwdIdle       => { content => '5' },  # SCB2+SCB1
                rba_IoExtLib_TstdFlgsHbrBitsRevActive     => { content => '25' }, # SCL+SCG2+SCB1
                rba_IoExtLib_TstdFlgsHbrBitsRevIdle       => { content => '5' },  # SCB2+SCB1
                rba_IoExtLib_TstdFlgsHbrDurMinFwdActive   => { content =>  '135' }, # Max value 135 [SCB,SCG,SCL]
                rba_IoExtLib_TstdFlgsHbrDurMinFwdIdle     => { content =>  '50' },  # Max value for 43 =approx. 50u
                rba_IoExtLib_TstdFlgsHbrDurMinRevActive   => { content =>  '135' }, # Max value 135 [SCB,SCG,SCL]
                rba_IoExtLib_TstdFlgsHbrDurMinRevIdle     => { content =>  '50' },  # Max value for 43 =approx. 50u
              );
              push( @tstdFlgSignalConfigs_a, \%tstdFlgConfig_h );
            }
          }# loop over all signals

          my %tstdFlgsDevices_h =
          (
            Module                         => $compName_s,
            rba_IoExtLib_TstdFlgsDev__KEY  => { content => "DEV_". sprintf '%02d', $numDevice_s },
            rba_IoExtLib_TstdFlgsSignal    => \@tstdFlgSignalConfigs_a,
          );
          push( @tstdFlgsDevices_a, \%tstdFlgsDevices_h );
          $numDevice_s++;
        }# loop over all devices

        my %tstdFlgsDev_h =
        (
          Module                           => $compName_s,
          rba_IoExtLib_TstdFlgs__KEY       => { content => $dev_s ."_TSTDFLGS" }, #Avoid BCT-Err "Non-unique short..."
          rba_IoExtLib_DeviceHeader        => { content => 'rba_IoExtL9959.h' },
          rba_IoExtLib_DeviceHbrIfDescName => { content => 'rba_IoExtL9959_HbrInterface_cst' },
          rba_IoExtLib_TstdFlgsDev       => \@tstdFlgsDevices_a,
        );
        push( @tstdFlgsDev_a, \%tstdFlgsDev_h );

        my $cfgSetNameDest_s = $nameDataSet_s;
        $cfgSetNameDest_s =~ s/$compName_s/$rbaDestModuleName_s/;
        my %cfgSet_h =
        (
          Module                          => $compName_s,
          rba_IoExtLib_ConfigSet__KEY     => {content => $cfgSetNameDest_s},
          rba_IoExtLib_TstdFlgs           => [ @tstdFlgsDev_a ],
        );
        push( @tstdFlgs_a, \%cfgSet_h );
      }# loop over all config-sets

      conf_process::Push
      (
          $rbaDestModuleName_s,
          [$rbaDestModuleName_s],
          {
            (
              rba_IoExtLib__KEY           => { content => $rbaDestModuleName_s },
              rba_IoExtLib_ConfigSet      => \@tstdFlgs_a,
            )
          },
          "/RB/RBA/$rbaDestModuleName_s/EcucModuleDefs"
      );
    }# if( ( 0 < $numDevices_s ) && ( 0 < $numSignals_s ) )
  }# if ( defined $ecuc_ph )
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
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_scripts_s  = $_[2];

  my $nameAction_s = 'rba_IoExtL9959_Generate';

  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoExtL9959');

  my $ecucUniqueList_ph = undef;
  my $ecucReduced_ph = undef;

  if ( defined $ecuc_ph)
  {
     #.................................................................................................................
     # get list with unique config-sets
     $ecucUniqueList_ph = conf_process::GetPbDataSetUniqueList( $ecuc_ph->{'rba_IoExtL9959_ConfigSet'} );
     $ecucReduced_ph    = ShrinkHash($ecuc_ph, "rba_IoExtL9959_ConfigSet", $ecucUniqueList_ph );
  }
  #....................................................................................................................
  # dump input hash and unique list of data config sets
  my $hashStr_s    = "# ". "-" x 100 ."\n" ;
  $hashStr_s      .= "\$configHash_h{\'" . 'rba_IoExtL9959' ."\'} =\n";
  my $dump_s      .= Dumper( $ecuc_ph );
  $dump_s          =~ s/\$VAR\d+.* =.* \{/{/;
  $dump_s          =~ s/[ ]*\}\;/\}\;/;
  $hashStr_s      .= $dump_s;
  $hashStr_s      .= "\n\n";

  my $uniqueList_s = "# ". "-" x 100 ."\n" ;
  $uniqueList_s   .= Dumper( $ecucUniqueList_ph );
  $uniqueList_s    =~ s/\$VAR\d+/\$ecucUniqueList_ph/;

  my $hashStrReduced_s    = "# ". "-" x 100 ."\n" ;
  $hashStrReduced_s      .= "\$reducedConfigHash_h{\'" . 'rba_IoExtL9959' ."\'} =\n";
  my $dumpReduced_s      .= Dumper( $ecucReduced_ph );
  $dumpReduced_s          =~ s/\$VAR\d+.* =.* \{/{/;
  $dumpReduced_s          =~ s/[ ]*\}\;/\}\;/;
  $hashStrReduced_s      .= $dumpReduced_s;
  $hashStrReduced_s      .= "\n\n";

  conf_process::GenerateFile( $path_csources_s."rba_IoExtL9959_InputHash.txt",
                              $hashStr_s.$uniqueList_s.$hashStrReduced_s );

  # Check if there are configuration values available
  if ( defined $ecuc_ph && defined $ecucReduced_ph)
  {
    my %ecucGeneral_h    = GetGeneral( $nameAction_s, $ecuc_ph );
    my $ecucSignals_ph   = GetSignals( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h    = GetDevices( $nameAction_s, $ecuc_ph );
    my %ecucPvmtConfig_h = GetPvmtConfig( $nameAction_s, $ecuc_ph, \%ecucDevices_h );

    #Post build data reduction
    my $ecucSignalsRed_ph= GetSignals( $nameAction_s, $ecucReduced_ph );
    my %ecucDevicesRed_h = GetDevices( $nameAction_s, $ecucReduced_ph );
    my %ecucPvmtConfigRed_h = GetPvmtConfig( $nameAction_s, $ecucReduced_ph, \%ecucDevices_h );

    my $numDevices_s = keys( %{ $ecucDevices_h{'deviceIds_h'} } );
    my $numSignals_s = keys( %{ $ecucSignals_ph->{'SignalIds'} } );

    if( ( 0 < $numDevices_s ) && ( 0 < $numSignals_s ) )
    {
      %ecucDevices_h = ConnectDevicesAndSignals( $nameAction_s, \%ecucDevices_h, $ecucSignals_ph );

      #Post build data reduction - connect devices and signals
      %ecucDevicesRed_h = ConnectDevicesAndSignals( $nameAction_s, \%ecucDevicesRed_h, $ecucSignalsRed_ph );

      # Invoke the actual generator methods
      GenerateCfgH( $nameAction_s,
                    $path_scripts_s,
                    $path_headers_s,
                    \%ecucGeneral_h,
                    \%ecucDevices_h,
                    \%ecucPvmtConfig_h,
                    $ecucSignals_ph );
      GenerateCfgC( $nameAction_s,
                    $path_scripts_s,
                    $path_csources_s,
                    $ecucSignals_ph,
                    \%ecucDevices_h );
      GeneratePBcfgPrvH( $nameAction_s,
                         $path_scripts_s,
                         $path_headers_s,
                         $ecucSignals_ph,
                         \%ecucPvmtConfig_h,
                         \%ecucDevices_h );
      GeneratePBcfgH( $nameAction_s,
                      $path_scripts_s,
                      $path_headers_s,
                      $ecucSignalsRed_ph,
                      \%ecucPvmtConfigRed_h,
                      \%ecucDevicesRed_h,
                       $ecucUniqueList_ph);
      GeneratePBcfgC( $nameAction_s,
                      $path_scripts_s,
                      $path_csources_s,
                      $ecucSignalsRed_ph,
                      \%ecucPvmtConfigRed_h,
                      \%ecucDevicesRed_h );
      GenerateReportFile( $nameAction_s,
                          $path_scripts_s,
                          $path_headers_s,
                          \%ecucGeneral_h,
                          \%ecucDevices_h,
                          \%ecucPvmtConfig_h,
                          $ecucSignals_ph
                          );
      conf_process::Log("File generation finished.");
    }
    else
    {
      # No Signals and no devices present for this module -> deactivate module
      conf_process::Log("No Signal nor no device found module configuration -> deactivating module");

      GenerateEmptyFiles( $nameAction_s, $path_headers_s, $path_csources_s );
    }
  }
  else
  {
    # No EcucValues present for this module -> deactivate module
    conf_process::Log("Found empty module configuration -> deactivating module");

    GenerateEmptyFiles( $nameAction_s, $path_headers_s, $path_csources_s );
  }
}
#----------------------------------------------------------------------------------------------------------------------
#
#  Function  ShrinkHash
#  This function Shrink a config hash.
#  The input parameter config hash is shrinked to necessary data sets only
#  Identical data sets are deleted and a list of data set names with same content is generated as return value
#
#  Function is a reuse without any modification from rba_IoExtCj135_Library.pm
#  (SHA1: 9da92db4546b7d4bea58190fc0f9b4c54fa9a642)
#
# Parameters:
# $_[0]: config hash reference (used as modified return value also)
# $_[1]: config set name
# $_[2]: unique Data set names List
#
# return value: shrinked config hash
#
#----------------------------------------------------------------------------------------------------------------------

sub ShrinkHash
{
  my $ecuc_s        = $_[0];  # config hash reference
  my $configSet_s   = $_[1];  # config set name
  my $uniqueList_s  = $_[2];  # sub set list
  my $retVal_s      = ();
  my $ecucMerged_s  = ();     # merged config hash (return value)

  # pre-fill hash with global values like the General-Section
  foreach my $currentConfigHash_s (keys %{$ecuc_s})
  {
    # check if current config hash key is a global key
    if($currentConfigHash_s ne $configSet_s)
    {
      if(ref $ecuc_s->{$currentConfigHash_s} eq 'HASH')
      {
        # add this global key to the merged hash copy
        $ecucMerged_s->{$currentConfigHash_s} = \%{$ecuc_s->{$currentConfigHash_s}};
      }
      else
      {
        # if ref is no HASH than it has to be an ARRAY
        # add this global key to the merged hash copy
        $ecucMerged_s->{$currentConfigHash_s} = \@{$ecuc_s->{$currentConfigHash_s}};
      }
    }
  }

  # loop over config set and copy the hash values based on merged data set naming list
  foreach my $currentConfigSet_s (@{$ecuc_s->{$configSet_s}})
  {
    # check if data set name is in merged list
    if(exists($uniqueList_s->{$currentConfigSet_s->{$configSet_s."__KEY"}{content}}))
    {
      # push data set to new Perl hash reference
      push(@{$ecucMerged_s->{$configSet_s}},$currentConfigSet_s);
    }
  }
  return $ecucMerged_s;
}
#----------------------------------------------------------------------------------------------------------------------
#
# GenerateEmptyFiles
#
# Generates empty template files
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
#
# return value:
# None
#
#----------------------------------------------------------------------------------------------------------------------
sub GenerateEmptyFiles
{
  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirHDestination_s = $_[1];
  my $dirCDestination_s = $_[2];

  my $nameGenFile_s;
  my $contentsGenFile_s;

  # Create file rba_IoExtL9959_Cfg.h
  $contentsGenFile_s  = "/* Almost empty file due to deactivated component */\n \n";
  $contentsGenFile_s .= "#ifndef RBA_IOEXTL9959_CFG_H \n";
  $contentsGenFile_s .= "#define RBA_IOEXTL9959_CFG_H \n \n";
  $contentsGenFile_s .= CreateDefine( 'RBA_IOEXTL9959_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "#endif";
  $nameGenFile_s = 'rba_IoExtL9959_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHDestination_s . $nameGenFile_s, $contentsGenFile_s );

  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  # Create empty file rba_IoExtL9959_Cfg.c
  $nameGenFile_s = 'rba_IoExtL9959_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirCDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoExtL9959_PBcfg.c
  $nameGenFile_s = 'rba_IoExtL9959_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirCDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoExtL9959_PBcfg.h
  $nameGenFile_s = 'rba_IoExtL9959_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoExtL9959_PBcfg_Prv.h
  $nameGenFile_s = 'rba_IoExtL9959_PBcfg_Prv.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoExtL9959_Report.txt
  $nameGenFile_s = 'rba_IoExtL9959_Report.txt';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHDestination_s . $nameGenFile_s, $contentsGenFile_s );

} ## end sub GenerateEmptyFiles

#----------------------------------------------------------------------------------------------------------------------
# GenerateReportFile: To generate the report file
#
# Parameters:
# $_[0]: Name of the calling action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
# $_[4]: Reference to (already prepared) device configuration [IN]
# $_[5]: Reference to (already prepared) PVMT signal data [IN]
# $_[6]: Reference to (already prepared) HBr signal configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReportFile
{
    # Store supplied information
    my $nameAction_s      = $_[0];
    my $dirSource_s       = $_[1];
    my $dirDestination_s  = $_[2];
    my $ecucGeneral_ph    = $_[3];
    my $ecucDevices_ph    = $_[4];
    my $ecucPvmtConfig_ph = $_[5];
    my $ecucHbrSignals_ph = $_[6];

    my $nameTemplateFile_s             = 'rba_IoExtL9959_report.rt';
    my $nameGenFile_s                  = 'rba_IoExtL9959_Report.txt';
    my $generalReport_s = '';
    my $contentsGenFile_s = '';
    my $deviceConfigReport_s = '';
    my $hbrSignalInfo_s = '';

    my $pvmtSignalInfo_s = '';
    my $devicePictReport_s = '';

    # Load the template file
    conf_process::Log( "Loading template file \"$nameTemplateFile_s\".");
    $contentsGenFile_s = conf_process::GetFileContent( $nameAction_s,$dirSource_s.$nameTemplateFile_s);

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoExtL9959');

    # Check if there are configuration values available
    if ( defined $ecuc_ph )
    {
        # General settings info section
        $generalReport_s = GenerateGenSettingsReport($ecucGeneral_ph);
        # Device specific picture section
        $devicePictReport_s = GenerateDevicePicturereport($ecucDevices_ph,$ecucHbrSignals_ph);
        # Device configuration section
        $deviceConfigReport_s = GenerateDeviceConfigurationReport($ecucDevices_ph);
        # Hbr signal configuration section
        $hbrSignalInfo_s = GenerateHBrSignalInfoReport($ecucDevices_ph,$ecucHbrSignals_ph);
        # PVMT signal configuration section
        $pvmtSignalInfo_s = GeneratePvmtSignalInfoReport($ecucDevices_ph,$ecucPvmtConfig_ph);

        $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_GENERAL_CFG\/>/$generalReport_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_DEVICE_PICTURE\/>/$devicePictReport_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_DEVICE_CFG\/>/$deviceConfigReport_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_HBRSIG_CFG\/>/$hbrSignalInfo_s/;
        $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_PVMTSIG_CFG\/>/$pvmtSignalInfo_s/;
    }
    else
    {
        $contentsGenFile_s = "rba_IoExtL9959 Module is deactivated in the project.\n";
    }
    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
} ## End of GenerateReportFile

#----------------------------------------------------------------------------------------------------------------------
# GenerateGenSettingsReport: Generate general settings configuration report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# Returns
# String - containing generalReport info
#----------------------------------------------------------------------------------------------------------------------
sub GenerateGenSettingsReport
{
    my $ecucGeneral_ph = $_[0];
    my $generalReport_s = '';
    my %generalInfo =
    (
        '0'        => 'Disabled',
        '1'        => 'Enabled',
    );
    $generalReport_s .= "General Settings Configuration:\n";
    $generalReport_s .= "    Device Error Detection (DET)-   ".
                                         $generalInfo{$ecucGeneral_ph->{'rba_IoExtL9959_DevErrorDetect'}}."\n";
    $generalReport_s .= "    Diagnosis API               -   ".
                                          $generalInfo{$ecucGeneral_ph->{'rba_IoExtL9959_DiagApi'}}."\n";
    $generalReport_s .= "    PVMT API                    -   ".
                                          $generalInfo{$ecucGeneral_ph->{'rba_IoExtL9959_PvmtApi'}}."\n";
    $generalReport_s .= "    Version Info API            -   ".
                                          $generalInfo{$ecucGeneral_ph->{'rba_IoExtL9959_VersionInfoApi'}}."\n";
    $generalReport_s .= "\n";

    return $generalReport_s;
} ## End of GenerateGenSettingsReport

#----------------------------------------------------------------------------------------------------------------------
# GenerateDevicePicturereport: To generate the device picture info report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# $_[1]: Reference to (already prepared) signal congfiguration [IN]
# Returns
# String - containing device information
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDevicePicturereport
{
    my $ecucDevices_ph = $_[0];
    my $ecucSignals_ph = $_[1];
    my $deviceConfigReport_s = '';

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoExtL9959');

    my $sigCnt_s=0;

    my $numSignals_s = keys( %{ $ecucSignals_ph->{'SignalIds'} } );

    if ( 0 < $numSignals_s )
    {
      # Loop over all post-build data sets
      foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } ) ) )
      {
        # Initialise signal counter to 1
        $sigCnt_s=1;

        $deviceConfigReport_s.= "Devices for ".$nameDataSet_s."  :\n";

        foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
        {
            $sigCnt_s=$sigCnt_s+1;

            my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};

            $deviceConfigReport_s.= GenerateDeviceInfoPicture($nameSignal_s,$ecucSignal_ph,$sigCnt_s);
            $deviceConfigReport_s.= "\n ";
        }
      }
    }
    return $deviceConfigReport_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateDeviceInfoPicture: To generate the device picture info report
#
# Parameters:
# $_[0]: Device short name [IN]
# $_[1]: Hbr signal name [IN]
# $_[2]: Signal counter for each data set [IN]
# Returns
# String - containing device information
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDeviceInfoPicture
{
      my $deviceShortName_s = $_[0];
      my $signal_ph = $_[1];
      my $cnt_s     = $_[2];
      my $pict_s =
           "                                                                                                  \n".
           "                                                                         </DEVICE/>               \n".
           "                                                          /------------------------------------+  \n";
      $pict_s.=
              "  Signal name: </SIG1/>                                  |                                    |  \n".
              "                            </NAM1/>      </INI1/> </TYP1/>  | IN                            Out1 |  \n".
              "                                          </INI3/>      |                                    |  \n".
              "                                                          |                                    |  \n".
              "                            </NAM2/>     </INI2/> </TYP2/>  | IN                            Out2 |  \n".
              "                            </NAM3/>               </TYP3/>  | IN                                 |  \n";
      $pict_s.="                                                          +------------------------------------+  \n".
           "                                                                                                      \n";
      my $typ1_s  = " " x 9;
      my $typ2_s  = " " x 9;
      my $typ3_s  = " " x 9;
      my $nam1_s  = " " x 34;
      my $nam2_s  = " " x 34;
      my $nam3_s  = " " x 34;
      my $ini1_s = " " x 13;
      my $ini2_s = " " x 7;
      my $ini3_s = " " x 13;
      my $sig1_s = " " x 9;
      my $stage_s = sprintf( "%02u",$cnt_s);

      $typ1_s= "PWM";
      $typ2_s= "DIR";
      $typ3_s= "DIS";

      # check if any signal is defined for this powerstage

      if (defined $signal_ph->{'rba_IoExtL9959_Connector'})
      {
          $sig1_s = $deviceShortName_s;

          $deviceShortName_s = sprintf("%-34s" ,$signal_ph->{'rba_IoExtL9959_Connector'});

          $ini1_s = sprintf("[0x%4X]",$signal_ph->{'rba_IoExtL9959_InitDutyCycle'} );
          $ini3_s = sprintf("[%6uus]"  ,$signal_ph->{'rba_IoExtL9959_InitPeriod'});
          $stage_s=sprintf("[%03u]",$signal_ph->{'rba_IoExtL9959_InitDutyCycle'} );
          $ini2_s = sprintf("[%-7s]",$signal_ph->{'rba_IoExtL9959_InitDirection'} );

          $nam1_s =$signal_ph->{'rba_IoExtL9959_PortPwm'};
          $nam2_s =$signal_ph->{'rba_IoExtL9959_PortDir'};
          $nam3_s =$signal_ph->{'rba_IoExtL9959_PortDis'};

          $pict_s =~ s/<\/TYP1\/>/$typ1_s/g;
          $pict_s =~ s/<\/TYP2\/>/$typ2_s/g;
          $pict_s =~ s/<\/TYP3\/>/$typ3_s/g;
          $pict_s =~ s/<\/NAM1\/>/$nam1_s/g;
          $pict_s =~ s/<\/NAM2\/>/$nam2_s/g;
          $pict_s =~ s/<\/NAM3\/>/$nam3_s/g;
          $pict_s =~ s/<\/INI1\/>/$ini1_s/g;
          $pict_s =~ s/<\/INI2\/>/$ini2_s/g;
          $pict_s =~ s/<\/INI3\/>/$ini3_s/g;
          $pict_s =~ s/<\/SIG1\/>/$sig1_s/g;
          $pict_s =~ s/<\/DEVICE\/>/$deviceShortName_s/g;
      } # If condition for device defined
  return $pict_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateDeviceConfigurationReport: To generate the report for device
#
# Parameters:
# $_[0]: Reference to (already prepared) device configuration [IN]
# Returns
# String - containing device configuration info
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDeviceConfigurationReport
{
    my $ecucDevices_ph = $_[0];
    my $deviceConfigReport_s = '';
    my $currLevel_s          = '';
    my $freewheeling_s       = '';
    my $olda_s               = '';
    my $idleState_s          = '';
    my $temp_s               = '';
    my $deviceName_s         = '';
    my $slewRate_s           = '';
    my $slewData_s           = '';

    foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
    {
        $deviceConfigReport_s .= "Device Configuration Info for ".$nameDataSet_s."  \n \n ";

        foreach my $nameDeviceSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s} } ) ) )
        {
            # Current level
            $temp_s=
            $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDeviceSet_s}->{'rba_IoExtL9959_CurrentLevel'};

            if ($temp_s eq "Imax5000")
            {
                $currLevel_s="5000mA";
            }
            if ($temp_s eq "Imax6600")
            {
                $currLevel_s="6600mA";
            }
            if ($temp_s eq "Imax8600")
            {
                $currLevel_s="8600mA";
            }

            # Free wheeling
            $freewheeling_s =
            $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDeviceSet_s}->{'rba_IoExtL9959_FreeWheeling'};

            # Open load in switch off or active mode
            $olda_s  =
            $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDeviceSet_s}->{'rba_IoExtL9959_OLMode'};

            $temp_s=
            $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDeviceSet_s}->{'rba_IoExtL9959_IdleState'};

            $slewRate_s=
            $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDeviceSet_s}->{'rba_IoExtL9959_SlewRate'};

            # Device initial state
            if ($temp_s eq "rba_IoSigDio_stActive_e")
            {
                $idleState_s= "IDLE";
            }
            if ($temp_s eq "rba_IoSigDio_stIdle_e")
            {
                $idleState_s= "ACTIVE";
            }

            if ($slewRate_s eq '0x59')
            {
                $slewData_s = 'Slow';
            }
            if ($slewRate_s eq '0x5D')
            {
                $slewData_s = 'Fast';
            }

            $deviceConfigReport_s .= "     Device name                : ".$nameDeviceSet_s."  \n ";
            $deviceConfigReport_s .= "     Current Level              : ".$currLevel_s."  \n ";
            $deviceConfigReport_s .= "     Free wheeling              : ".$freewheeling_s."  \n ";
            $deviceConfigReport_s .= "     Idle state                 : ".$idleState_s."  \n ";
            $deviceConfigReport_s .= "     Open load mode             : ".$olda_s."  \n ";
            $deviceConfigReport_s .= "     SlewRate                   : ".$slewData_s."  \n \n ";
        }
    }
    return $deviceConfigReport_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateHBrSignalInfoReport: To generate the dio signal info report
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
# $_[1]: Reference to (already prepared) Hbr signal configuration [IN]
# Returns
# String - containing dio signal information for the configuration sets
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHBrSignalInfoReport
{
    my $ecucDevices_ph = $_[0];
    my $ecucSignals_ph = $_[1];

    my $hbrSignalInfo_s = '';
    my $conn_s          = '';
    my $initDuty_s      = '';
    my $channelClass_s  = '';
    my $initDir_s       = '';
    my $initPeriod_s    = '';
    my $maxPeriod_s     = '';
    my $minPeriod_s     = '';
    my $portDir_s       = '';
    my $portDis_s       = '';
    my $portPwm_s       = '';
    my $switchOffDiag_s = '';
    my $hbrSignal_s     = '';

    # loop over all config-sets
    foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
    {
        $hbrSignalInfo_s .= "HBr signals in ".$nameDataSet_s ." \n \n ";
        # loop over all signals (special case for L9959 --> only one signal per device)
        foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
        {
          $hbrSignal_s=$nameSignal_s;
          $conn_s =
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_Connector'};
          $initDuty_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_InitDutyCycle'};
          $channelClass_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_ChannelClass'};
          $initDir_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_InitDirection'};
          $initPeriod_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_InitPeriod'};
          $maxPeriod_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_MaxPeriod'};
          $minPeriod_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_MinPeriod'};
          $portDir_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_PortDir'};
          $portDis_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_PortDis'};
          $portPwm_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_PortPwm'};
          $switchOffDiag_s=
          $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoExtL9959_SwitchOffDiagTime'};

            $hbrSignalInfo_s.="     Connected to device        : ".$conn_s. " \n ";
            $hbrSignalInfo_s.="     Channel class              : ".$channelClass_s. " \n ";
            $hbrSignalInfo_s.="     Direction                  : ".$initDir_s. " \n ";
            $hbrSignalInfo_s.="     Initial duty cycle         : ".$initDuty_s. " \n ";
            $hbrSignalInfo_s.="     Initial period             : ".$initPeriod_s. " \n ";
            $hbrSignalInfo_s.="     Maximum period             : ".$maxPeriod_s. " \n ";
            $hbrSignalInfo_s.="     Minimum period             : ".$minPeriod_s. " \n ";
            $hbrSignalInfo_s.="     Port Disable               : ".$portDis_s. " \n ";
            $hbrSignalInfo_s.="     Port Direction             : ".$portDir_s. " \n ";
            $hbrSignalInfo_s.="     Port PWM                   : ".$portPwm_s. " \n ";
            $hbrSignalInfo_s.="     Signal name                : ".$hbrSignal_s. " \n ";
            $hbrSignalInfo_s.="     Switch Off diagnosis time  : ".$switchOffDiag_s. " \n\n ";
        } # end of foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}})))
        $hbrSignalInfo_s .= "    \n ";
    } # end of foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
    return $hbrSignalInfo_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePvmtSignalInfoReport: To generate the Pvmt signal info report
#
# Parameters:
# $_[0]: Reference to (already prepared) device configuration [IN]
# $_[1]: Reference to (already prepared) PVMT configuration [IN]
# Returns
# String - containing Pvmt signal information for the configuration sets
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePvmtSignalInfoReport
{
    my $ecucDevices_ph = $_[0];
    my $ecucPvmtConfig_ph = $_[1];
    my $pvmtSignalInfo_s  = '';
    my $pvmtSignalConn_s  = '';

    foreach my $DataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
    {
        my %sortedSignalIds_h;
        $pvmtSignalInfo_s .= "PVMT signals in ".$DataSet_s ." \n \n ";

        # sort based on the SignalID values! Exchange keys with values
        foreach my $sortedPvmtSignal_s ( sort( keys( %{ $ecucPvmtConfig_ph->{'SignalIds'} } ) ) )
        {
            my $sortedKey_s = $ecucPvmtConfig_ph->{'SignalIds'}->{$sortedPvmtSignal_s};
            $sortedSignalIds_h{ $sortedKey_s } = $sortedPvmtSignal_s;
        }
        foreach my $sortedKey_s ( sort( keys( %sortedSignalIds_h ) ) )
        {
         my $PvmtSignal_s = $sortedSignalIds_h{$sortedKey_s};
         if ( defined( $ecucPvmtConfig_ph->{'DataSets'}->{$DataSet_s}->{'rba_IoExtL9959_PvmtSignals'}->{$PvmtSignal_s}))
         {
            $pvmtSignalConn_s=
            $ecucPvmtConfig_ph->{'DataSets'}->{$DataSet_s}->{'rba_IoExtL9959_PvmtSignals'}->
                                                                          {$PvmtSignal_s}->{'rba_IoExtL9959_Connector'};
         }
         if (length($pvmtSignalConn_s) == 0)
         {
            $pvmtSignalInfo_s.= $PvmtSignal_s." not connected \n\n";
         }
         else
         {
            $pvmtSignalInfo_s.= $PvmtSignal_s." connected to device  : ".$pvmtSignalConn_s."\n \n ";
         }
         $pvmtSignalConn_s='';
        }
    }
    return $pvmtSignalInfo_s;
}
#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the calling action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
# $_[4]: Reference to (already prepared) device configuration [IN]
# $_[5]: Reference to (already prepared) PVMT configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{

  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirSource_s       = $_[1];
  my $dirDestination_s  = $_[2];
  my $ecucGeneral_ph    = $_[3];
  my $ecucDevices_ph    = $_[4];
  my $ecucPvmtConfig_ph = $_[5];
  my $ecucHbrSignals_ph = $_[6];

  my $pvmtSignalIds_ph = $ecucPvmtConfig_ph->{'SignalIds'};

  my $generalDefines_s   = '';
  my $nameTemplateFile_s = 'rba_IoExtL9959_Cfg.ht';
  my $nameGenFile_s      = 'rba_IoExtL9959_Cfg.h';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtL9959', $dirSource_s . $nameTemplateFile_s );

  # Fill out the General setting
  $generalDefines_s .= CreateDefine(
                                     "RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT",
                                     (
                                       ( $ecucGeneral_ph->{'rba_IoExtL9959_DevErrorDetect'} != 0 )
                                       ? 'STD_ON'
                                       : 'STD_OFF'
                                     )
  );
  $generalDefines_s .= CreateDefine( "RBA_IOEXTL9959_CFG_DIAG_API",
                                     ( ( $ecucGeneral_ph->{'rba_IoExtL9959_DiagApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
  $generalDefines_s .= CreateDefine( "RBA_IOEXTL9959_CFG_PVMT_API",
                                     ( ( $ecucGeneral_ph->{'rba_IoExtL9959_PvmtApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
  $generalDefines_s .= CreateDefine(
                                     "RBA_IOEXTL9959_CFG_VERSION_INFO_API",
                                     (
                                       ( $ecucGeneral_ph->{'rba_IoExtL9959_VersionInfoApi'} != 0 )
                                       ? 'STD_ON'
                                       : 'STD_OFF'
                                     )
  );
  $generalDefines_s .= "\n";

  # Insert the generated configuration into template
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_GENERAL_CONFIG\/>\n/$generalDefines_s/;

  # Evaluate number of all configured devices
  my $maxNumberOfDevices_s = keys( %{ $ecucDevices_ph->{'deviceIds_h'} } );
  $maxNumberOfDevices_s = CreateDefine( "RBA_IOEXTL9959_MAX_DEVICES", $maxNumberOfDevices_s );

  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_MAX_NUMBER_DEVICES\/>\n/$maxNumberOfDevices_s\n/;

  my $pvmtDefines_s = '';

  # Check if PVMT signal IDs are available
  if ( defined $pvmtSignalIds_ph )
  {

    # Create signal IDs for PVMT signals
    $pvmtDefines_s .= "// PVMT signal IDs\n";

    # Loop over all PVMT signal IDs
    foreach
      my $namePvmtSignal_s ( sort { $pvmtSignalIds_ph->{$a} cmp $pvmtSignalIds_ph->{$b} } keys( %{$pvmtSignalIds_ph} ) )
    {

      # Create the define that represents the PVMT signal's ID
      $pvmtDefines_s .= sprintf( "#define %-70s 0x%02X\n",
                                 'rba_IoExtL9959Conf_rba_IoExtL9959_SignalPvmt_' . $namePvmtSignal_s,
                                 $pvmtSignalIds_ph->{$namePvmtSignal_s} );
    }
    $pvmtDefines_s .= "\n";
  }
  # Insert the generated PVMT defines into template
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_PVMT_CONFIG\/>\n/$pvmtDefines_s/;

  # Generate signal identifier
  my $signalIdHbrDefines_s .= "// Hbr signal IDs for post-build configuration\n";
  my $SignalIds_ph = $ecucHbrSignals_ph->{'SignalIds'};
  foreach my $nameHbrSignal_s ( sort( keys( %{$SignalIds_ph} ) ) )
  {

    # Extract the hash containing the parameters of this post-build configuration
    my $numHbrSignal_s = $SignalIds_ph->{$nameHbrSignal_s};
    my $idHbrSignal_s  = 'rba_IoExtL9959Conf_' . 'rba_IoExtL9959_SignalHbr_' . $nameHbrSignal_s;
    $signalIdHbrDefines_s .= sprintf( "#define %-80s 0x%02X\n", $idHbrSignal_s, $numHbrSignal_s );
  }
  $signalIdHbrDefines_s .= "\n";

  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_SIGNAL_CONFIG\/>\n/$signalIdHbrDefines_s/;

  # Generate device identifier
  my $deviceIdDefines_s = "//Device index of internal ram variables for post-build configuration\n";
  my $numDevice_s = 0;
  foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'deviceIds_h'} } ) ) )
  {
    $deviceIdDefines_s .= sprintf( "#define %-80s 0x%02X\n", "rba_IoExt" . $nameDevice_s, $numDevice_s );
    $numDevice_s++;
  }
  $deviceIdDefines_s .= "\n";

  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_DEVICE_ID\/>\n/$deviceIdDefines_s/;

  # Generate signal to device identifier
  my $sigToDevIdDefines_s = "// Jump table index Signal IDs\n";
  foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
  {
    my $nameVariant_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
    my $numDevice_s = 0;
    foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s} } ) ) )
    {
      $sigToDevIdDefines_s .=
        sprintf( "#define %-80s 0x%02X\n", "rba_IoExt" . $nameDevice_s . $nameVariant_s, $numDevice_s );
      $numDevice_s++;
    }
  }
  $sigToDevIdDefines_s .= sprintf( "#define %-80s 0x%02X\n", "rba_IoExtL9959_DummyDevice", 0xFF );
  $sigToDevIdDefines_s .= "\n";

  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_SIGNAL_TO_DEVICE_ID\/>\n/$sigToDevIdDefines_s/;

  # Generate SPI call back functions
  my $codeSpiCallBack_s = '/* Declare SPI call back functions */' . "\n";
  my $codeSpiBugCallBack_s = '';
  foreach my $nameDevice_s ( sort ( keys( %{ $ecucDevices_ph->{'deviceIds_h'} } ) ) )
  {
    my $deviceId_s = $ecucDevices_ph->{'deviceIds_h'}{$nameDevice_s};
    $codeSpiCallBack_s    .= "extern void rba_IoExt" . $nameDevice_s . '_ReadDia_Seq_SpiCallBack(void);' . "\n";
    $codeSpiBugCallBack_s .= "extern void rba_IoExt" . $nameDevice_s . '_MonWrStatconBug_Seq_SpiCallBack(void);' . "\n";
  }
  $codeSpiCallBack_s .= "\n".$codeSpiBugCallBack_s;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_SPI_CALLBACK\/>\n/$codeSpiCallBack_s\n/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time c-file
#
# Parameters:
# $_[0]: Name of the calling action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucSignals_ph   = $_[3];
  my $ecucDevices_ph   = $_[4];

  my $generalDefines_s   = '';
  my $nameTemplateFile_s = 'rba_IoExtL9959_Cfg.ct';
  my $nameGenFile_s      = 'rba_IoExtL9959_Cfg.c';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtL9959', $dirSource_s . $nameTemplateFile_s );

  # Generate device diagnosis structures
  my $codeVar_unspecified_s = "rba_IoExtL9959_PwmData_tst   rba_IoExtL9959_PwmData_ast[RBA_IOEXTL9959_MAX_DEVICES];\n";
  $codeVar_unspecified_s   .= "rba_IoExtL9959_Device_tst    rba_IoExtL9959_Device_ast[RBA_IOEXTL9959_MAX_DEVICES];\n";
  $codeVar_unspecified_s   .= "rba_IoExtL9959_Diag_tst      rba_IoExtL9959_Diag_ast[RBA_IOEXTL9959_MAX_DEVICES];\n";
  $codeVar_unspecified_s   .= "rba_IoExtL9959_DiagOL_tst    rba_IoExtL9959_DiagOL_ast[RBA_IOEXTL9959_MAX_DEVICES];\n";
  $codeVar_unspecified_s   .=
                             "rba_IoExtL9959_DiagAlive_tst rba_IoExtL9959_DiagAlive_ast[RBA_IOEXTL9959_MAX_DEVICES];\n";
  $codeVar_unspecified_s   .=
                             "rba_IoExtL9959_TestPulse_tst rba_IoExtL9959_TestPulse_ast[RBA_IOEXTL9959_MAX_DEVICES];\n";
  $codeVar_unspecified_s   .=
                             "rba_IoExtL9959_SpiMirror_tst rba_IoExtL9959_SpiMirror_ast[RBA_IOEXTL9959_MAX_DEVICES];\n";

  my $codeVar_8bit_s = "uint8 rba_IoExtL9959_idxTestPulsePrio[RBA_IOEXTL9959_MAXNUM_HBRSIGS];\n";
  $codeVar_8bit_s .= "uint8 rba_IoExtL9959_idxEndisrPrio[RBA_IOEXTL9959_MAXNUM_HBRSIGS];\n";
  $codeVar_8bit_s .= "uint8 rba_IoExtL9959_idxDevTestPulse_u8;\n";
  $codeVar_8bit_s .= "uint8 rba_IoExtL9959_idxDevOLSwOff_u8;\n";

  my $codeVar_boolean_s = "boolean rba_IoExtL9959_isTimerEngaged_b;\n";
  $codeVar_boolean_s   .= "boolean rba_IoExtL9959_isTimerEngaged_OL_b;\n";

  # Prepare spi call back functions
  my $codeSpiCallBack_s = '/* Spi call back function definitions for all devices */' . "\n";
  my $codeSpiBugCallBack_s = '';

  foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'deviceIds_h'} } ) ) )
  {

    # Generate spi call back functions
    $codeSpiCallBack_s .= "void rba_IoExt" . $nameDevice_s . '_ReadDia_Seq_SpiCallBack(void)' . "\n";
    $codeSpiCallBack_s .= "{\n";
    $codeSpiCallBack_s .= "    rba_IoExtL9959_ReadDia_SpiSeqCallBack(rba_IoExt" . $nameDevice_s . ");\n";
    $codeSpiCallBack_s .= "}\n";

    $codeSpiBugCallBack_s .= "void rba_IoExt" . $nameDevice_s . '_MonWrStatconBug_Seq_SpiCallBack(void)' . "\n";
    $codeSpiBugCallBack_s .= "{\n";
    $codeSpiBugCallBack_s .= "    rba_IoExtL9959_MonWrStatconBug_SpiSeqCallBack(rba_IoExt" . $nameDevice_s . ");\n";
    $codeSpiBugCallBack_s .= "}\n";
  }
  # concatenate spi
  $codeSpiCallBack_s .= "\n". $codeSpiBugCallBack_s;

  my $spiData_ph = GetSpiData();

  # Prepare spi structures
  my $codeSpiTxChannel_s    = "// Spi Tx channel buffer \n";
  my $codeSpiRxChannel_s    = "// Spi Rx channel buffer \n";
  my $codeSpiChannelLists_s = "// Array of spi channels used in all data set\n";
  my $codeSpiList_s         = "// List of spi channels \n";
  $codeSpiList_s .= "const rba_IoExtL9959_Spi_tst rba_IoExtL9959_Spi_pcst =\n";
  $codeSpiList_s .= "{\n";

  foreach my $nameSpiChannel_s ( sort( keys( %{$spiData_ph} ) ) )
  {    # Evaluate number of spi commands per channel
    my $numberLength_s = @{ $spiData_ph->{$nameSpiChannel_s}{'TxData'} };

    # Generate Tx channel buffer
    if ( $spiData_ph->{$nameSpiChannel_s}->{'TxLoc'} eq "ROM" )
    {

      # Generate Tx ROM buffer
      $codeSpiTxChannel_s .=
          "RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtL9959_d"
        . $nameSpiChannel_s
        . "Tx_acst[$numberLength_s]) = \n";
      $codeSpiTxChannel_s .= "{\n";
      foreach my $SpiTxCmd_s ( @{ $spiData_ph->{$nameSpiChannel_s}{'TxData'} } )
      {
        $codeSpiTxChannel_s .= "    " . sprintf( "0x%04X", $SpiTxCmd_s ) . ",\n";
      }
      $codeSpiTxChannel_s =~ s/,$//;    #Delete last commata
      $codeSpiTxChannel_s .= "};\n";
    }
    else
    {

      # Generate Tx RAM buffer
      foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'deviceIds_h'} } ) ) )
      {
        $codeSpiTxChannel_s .=
            "RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExt"
          . $nameDevice_s . "_d"
          . $nameSpiChannel_s
          . "Tx_ast[$numberLength_s]) = \n";
        $codeSpiTxChannel_s .= "{\n";
        foreach my $SpiTxCmd_s ( @{ $spiData_ph->{$nameSpiChannel_s}{'TxData'} } )
        {
          $codeSpiTxChannel_s .= "    " . sprintf( "0x%04X", $SpiTxCmd_s ) . ",\n";
        }
        $codeSpiTxChannel_s =~ s/,$//;    #Delete last commata
        $codeSpiTxChannel_s .= "};\n";
      }
    }

    # Generate Rx channel buffer
    foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'deviceIds_h'} } ) ) )
    {
      $codeSpiRxChannel_s .=
          "RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExt"
        . $nameDevice_s . "_d"
        . $nameSpiChannel_s
        . "Rx_ast[$numberLength_s]);\n";
    }

    # Generate Channel list
    if ( $spiData_ph->{$nameSpiChannel_s}->{'TxLoc'} eq "ROM" )
    {
      $codeSpiChannelLists_s .=
          "const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_"
        . $nameSpiChannel_s
        . "_pcst[RBA_IOEXTL9959_MAX_DEVICES] =\n";
    }
    else
    {
      $codeSpiChannelLists_s .=
          "const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_"
        . $nameSpiChannel_s
        . "_pcst[RBA_IOEXTL9959_MAX_DEVICES] =\n";
    }

    $codeSpiChannelLists_s .= "{\n";

    foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'deviceIds_h'} } ) ) )
    {
      $codeSpiChannelLists_s .= "    {// $nameSpiChannel_s for $nameDevice_s\n";
      $codeSpiChannelLists_s .= "        SpiConf_SpiChannel_" . $nameDevice_s . "_" . $nameSpiChannel_s. "_Ch" . ",\n";
      $codeSpiChannelLists_s .= "        SpiConf_SpiSequence_" . $nameDevice_s . "_" . $nameSpiChannel_s ."_Seq". ",\n";
      if ( $spiData_ph->{$nameSpiChannel_s}->{'TxLoc'} eq "ROM" )
      {
        $codeSpiChannelLists_s .= "       &rba_IoExtL9959_d" . $nameSpiChannel_s. "Tx_acst[0],\n";
      }
      else
      {
        $codeSpiChannelLists_s .= "       &rba_IoExt" . $nameDevice_s . "_d" . $nameSpiChannel_s . "Tx_ast[0],\n";
      }
      $codeSpiChannelLists_s .= "       &rba_IoExt" . $nameDevice_s . "_d" . $nameSpiChannel_s . "Rx_ast[0],\n";
      $codeSpiChannelLists_s .= "        $numberLength_s\n";
      $codeSpiChannelLists_s .= "    },\n";
    }

    # Finish spi channel array
    $codeSpiChannelLists_s =~ s/,$//;    #Delete last commata
    $codeSpiChannelLists_s .= "};\n";

    #Generate spi list
    $codeSpiList_s .= "        &rba_IoExtL9959_" . $nameSpiChannel_s . "_pcst[0],\n";
  }
  $codeSpiList_s =~ s/,$//;              #Delete last commata
  $codeSpiList_s .= "};\n";

  # Insert the generated configuration into template
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_VARIABLES_CLEARED_UNSPECIFIED\/>\n/$codeVar_unspecified_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_VARIABLES_CLEARED_8BIT\/>\n/$codeVar_8bit_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_VARIABLES_CLEARED_BOOLEAN\/>\n/$codeVar_boolean_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_CFG_SPI_TX_CHANNEL_BUFFER\/>/$codeSpiTxChannel_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_CFG_SPI_RX_CHANNEL_BUFFER\/>/$codeSpiRxChannel_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_CFG_SPI_CHANNEL_LISTS\/>/$codeSpiChannelLists_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_CFG_SPI_LIST\/>/$codeSpiList_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_SPI_CALLBACK\/>/$codeSpiCallBack_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}
#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgH: Generates the post-build time header file
#
# Parameters:
# $_[0]: Name of the calling action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal data [IN]
# $_[4]: Reference to (already prepared) pvmt signal data [IN]
# $_[5]: Reference to (already prepared) device configuration [IN]
# $_[6]: Reference to (already prepared) unique data set list [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgH
{

  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirSource_s       = $_[1];
  my $dirDestination_s  = $_[2];
  my $ecucSignals_ph    = $_[3];
  my $ecucPvmtConfig_ph = $_[4];
  my $ecucDevices_ph    = $_[5];
  my $uniqueList_ph     = $_[6];

  my $spiData_ph = GetSpiData();

  my $nameTemplateFile_s = 'rba_IoExtL9959_PBcfg.ht';
  my $nameGenFile_s      = 'rba_IoExtL9959_PBcfg.h';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtL9959', $dirSource_s . $nameTemplateFile_s );

  my $maxNumOfSignals_s    = keys( %{ $ecucSignals_ph->{'SignalIds'} } );
  my $maxNumberOfSignals_s = "// Definition of max number of HBR signals over all post-build data sets\n";
  $maxNumberOfSignals_s .= sprintf( "#define %-80s 0x%02X\n", "RBA_IOEXTL9959_MAXNUM_HBRSIGS", $maxNumOfSignals_s );

  my $maxNumOfPvmtSignals_s    = keys( %{ $ecucPvmtConfig_ph->{'SignalIds'} } );
  my $maxNumberOfPvmtSignals_s = "// Definition of max number of PVMT signals over all post-build data sets\n";
  $maxNumberOfPvmtSignals_s .=
    sprintf( "#define %-80s 0x%02X\n", "RBA_IOEXTL9959_MAXNUM_PVMTSIGS", $maxNumOfPvmtSignals_s );

  # Generate number of data sets definition
  my $numDataSets_s    = keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } );
  my $numberDataSets_s = "// Definition of number of post-build data sets\n";
  $numberDataSets_s .= sprintf( "#define %-80s 0x%02X\n", "RBA_IOEXTL9959_NUM_DATASETS", $numDataSets_s );
  $numberDataSets_s .= "\n";

  # Mapping of congig sets
  my $configSetIndexMapping_s  = '';
  my $checkConfigSet_s = 0;
  my $dataSetRedefine_s = "";

  my $countConfigSet_s = 0;
  my $dupConfigSet_s = 0;

  # Generate declarations
  my $dataSetDeclares_s = "// Declaration of pointer to index of post-build data sets\n";

  foreach my $nameDataSet_s ( sort( keys %{ $ecucSignals_ph->{'DataSetsSignals'} } ) )
  {
      $dataSetDeclares_s .= "extern const uint32 " . $nameDataSet_s . ";\n";
      my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $nameDataSet_s);
      $dataSetRedefine_s .= "#define rba_IoExtL9959_Config".$postBuildCfgID_s. " ". $nameDataSet_s ."\n";

      # count number of post build config sets
      $countConfigSet_s =$countConfigSet_s + 1;

      # create C-defines for duplicate config-sets for mapping
      if(exists $uniqueList_ph ->{$nameDataSet_s})
      {
        foreach my $currSubSet_s (@{$uniqueList_ph ->{$nameDataSet_s}})
        {
          $configSetIndexMapping_s .= CreateDefine( $currSubSet_s, $nameDataSet_s  );
          my $postBuildCfgIDUnique_s = GetPostBuildConfigSetID($nameAction_s, $currSubSet_s);
          $dataSetRedefine_s .= "#define rba_IoExtL9959_Config".$postBuildCfgIDUnique_s. " ". $nameDataSet_s ."\n";
          $checkConfigSet_s = 1;
          # count number of duplicate config sets
          $dupConfigSet_s = $dupConfigSet_s + 1;
        }
      }
  }
  # New post build criteria
  if( ($countConfigSet_s eq 1) && ($dupConfigSet_s eq 0))
  {
    foreach my $nameDataSet_s ( sort( keys %{ $ecucSignals_ph->{'DataSetsSignals'} } ) )
    {
      $dataSetDeclares_s = "// Declaration of pointer to index of post-build data sets\n";
      $dataSetRedefine_s = "";
      $dataSetDeclares_s .= "extern const uint32 " . $nameDataSet_s . ";\n";
      $dataSetRedefine_s .= "#define rba_IoExtL9959_Config " . $nameDataSet_s . "\n";
    }
  }

  if( $checkConfigSet_s == 0 )
  {
      $configSetIndexMapping_s  = "// --> no duplicate config-sets\n";
  }

  # Insert the generated defines into template
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_NUMBER_CONFIG_SETS\/>\n/$numberDataSets_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_MAX_NUMBER_SIGNALS\/>\n/$maxNumberOfSignals_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_MAX_NUMBER_PVMTSIGNALS\/>\n/$maxNumberOfPvmtSignals_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_CFG_INDEX_MAP_FOR_DUPLICATE_CFGS\/>\n/$configSetIndexMapping_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_CHANGED_POSTBUILD\/>\n/$dataSetRedefine_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_DECLARE_32BIT\/>\n/$dataSetDeclares_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgPrvH: Generates the post-build time header file
#
# Parameters:
# $_[0]: Name of the calling action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal data [IN]
# $_[4]: Reference to (already prepared) device configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgPrvH
{

  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirSource_s       = $_[1];
  my $dirDestination_s  = $_[2];
  my $ecucHbrSignals_ph = $_[3];
  my $ecucPvmtConfig_ph = $_[4];
  my $ecucDevices_ph    = $_[5];

  my $spiData_ph = GetSpiData();

  my $nameTemplateFile_s = 'rba_IoExtL9959_PBcfg_Prv.ht';
  my $nameGenFile_s      = 'rba_IoExtL9959_PBcfg_Prv.h';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtL9959', $dirSource_s . $nameTemplateFile_s );

  my $codeDeviceLists_s     = "";
  my $codeSpiTxChannel_s    = "";
  my $codeSpiRxChannel_s    = "";
  my $codeSpiChannelLists_s = "";

  foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
  {

    #Prepare device descriptor list
    my $DataSetNumberOfDevices_s = keys( %{ $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s} } );
    $codeDeviceLists_s .=
      "extern const rba_IoExtL9959_DeviceConfig_tst " . $nameDataSet_s . "_Devices_acst[$DataSetNumberOfDevices_s];\n";
  }
  foreach my $nameSpiChannel_s ( sort( keys( %{$spiData_ph} ) ) )
  {

    # Evaluate number of spi commands per channel
    my $numberLength_s = @{ $spiData_ph->{$nameSpiChannel_s}{'TxData'} };

    # Generate Tx channel buffer
    if ( $spiData_ph->{$nameSpiChannel_s}->{'TxLoc'} eq "ROM" )
    {

      # Generate Tx ROM buffer
      $codeSpiTxChannel_s .=
          "RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtL9959_d"
        . $nameSpiChannel_s
        . "Tx_acst[$numberLength_s]);\n";
    }
    else
    {

      # Generate Tx RAM buffer
      foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'deviceIds_h'} } ) ) )
      {
        $codeSpiTxChannel_s .=
            "RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExt"
          . $nameDevice_s . "_d"
          . $nameSpiChannel_s
          . "Tx_ast[$numberLength_s]);\n";
      }
    }

    # Generate Rx channel buffer
    foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'deviceIds_h'} } ) ) )
    {
      $codeSpiRxChannel_s .=
          "RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExt"
        . $nameDevice_s . "_d"
        . $nameSpiChannel_s
        . "Rx_ast[$numberLength_s]);\n";
    }

    # Generate Channel list
    if ( $spiData_ph->{$nameSpiChannel_s}->{'TxLoc'} eq "ROM" )
    {
      $codeSpiChannelLists_s .=
          "extern const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_"
        . $nameSpiChannel_s
        . "_pcst[RBA_IOEXTL9959_MAX_DEVICES];\n";
    }
    else
    {
      $codeSpiChannelLists_s .=
          "extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_"
        . $nameSpiChannel_s
        . "_pcst[RBA_IOEXTL9959_MAX_DEVICES];\n";
    }
  }

  # concatenate declare string
  my $ConfigDeclares_s  = $codeDeviceLists_s  . "\n";
  my $dataSetDeclares_s = $codeSpiTxChannel_s . "\n";
  $dataSetDeclares_s   .= $codeSpiRxChannel_s . "\n";

  # Insert the generated defines into template
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_DECLARE_CONFIG\/>\n/$ConfigDeclares_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_DECLARE\/>\n/$dataSetDeclares_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_DECLARE_SPI_CHANNLELIST\/>\n/$codeSpiChannelLists_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgC: Generates the post-build c-file
#
# Parameters:
# $_[0]: Name of the calling action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal data [IN]
# $_[4]: Reference to (already prepared) pvmt signal data [IN]
# $_[5]: Reference to (already prepared) device configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgC
{

  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirSource_s       = $_[1];
  my $dirDestination_s  = $_[2];
  my $ecucSignals_ph    = $_[3];
  my $ecucPvmtConfig_ph = $_[4];
  my $ecucDevices_ph    = $_[5];

  my $nameTemplateFile_s = 'rba_IoExtL9959_PBcfg.ct';
  my $nameGenFile_s      = 'rba_IoExtL9959_PBcfg.c';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtL9959', $dirSource_s . $nameTemplateFile_s );

  #Generate signal depending lists
  #prepare precompile table
  my $codePreCompileTable_s .=
    "// Transformation of precompile to post build idx\n";
  my $NumberOfDevices_s = keys( %{ $ecucDevices_ph->{'deviceIds_h'} } );

  foreach my $DataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
  {
    $codePreCompileTable_s .= "static const uint8 ".$DataSet_s."_PbIdxTable_acu8[".
                              $NumberOfDevices_s."] =\n";
    $codePreCompileTable_s .= "{\n";
    my $Variant_s = GetPostBuildConfigSetID( $nameAction_s, $DataSet_s );
    foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'deviceIds_h'} } ) ) )
    {
      $codePreCompileTable_s .= "    // $nameDevice_s\n";
      if( defined($ecucDevices_ph->{'DataSetsDevices'}{$DataSet_s}{$nameDevice_s} ) )
      {
        $codePreCompileTable_s .= "    rba_IoExt".$nameDevice_s . $Variant_s.",\n";
      }
      else
      {
        $codePreCompileTable_s .= "    rba_IoExtL9959_DummyDevice,\n";
      }
    }
    $codePreCompileTable_s =~ s/,$//;    #Delete last commata in precompile list
    $codePreCompileTable_s .= "};\n";
  }

  #prepare signal table
  my $codeSignalTable_s .=
    "// Transformation of Hbr signals to devices. This is possible because the L9959 has got a\n";
  $codeSignalTable_s .= "// 1:1 relation between signal and device.\n";

  my $maxNumberOfSignals_s = keys( %{ $ecucSignals_ph->{'SignalIds'} } );

  foreach my $DataSet_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } ) ) )
  {
    $codeSignalTable_s .= "static const uint8 " . $DataSet_s . "_SignalTable_acu8[$maxNumberOfSignals_s] =\n";
    $codeSignalTable_s .= "{\n";
    foreach my $Signal_s ( sort( keys( %{ $ecucSignals_ph->{'SignalIds'} } ) ) )
    {
      if ( defined( $ecucSignals_ph->{'DataSetsSignals'}->{$DataSet_s}->{$Signal_s} ) )
      {
        my $Variant_s = GetPostBuildConfigSetID( $nameAction_s, $DataSet_s );
        $codeSignalTable_s .= "    // $Signal_s\n";
        $codeSignalTable_s .=
            "    rba_IoExt"
          . $ecucSignals_ph->{'DataSetsSignals'}->{$DataSet_s}->{$Signal_s}->{'rba_IoExtL9959_Connector'}
          . "$Variant_s,\n";
      }
      else
      {
        $codeSignalTable_s .= "    // $Signal_s not connected\n";
        $codeSignalTable_s .= "    rba_IoExtL9959_DummyDevice,\n";
      }
    }

    # Finish list
    $codeSignalTable_s =~ s/,$//;    #Delete last commata in signal list
    $codeSignalTable_s .= "};\n";
  }

  #prepare PVMT signal table
  my $codePvmtSignalTable_s = "// Transformation of Pvmt signals to devices.\n";

  my $maxNumberOfPvmtSignals_s = keys( %{ $ecucPvmtConfig_ph->{'SignalIds'} } );
  if( 0 != $maxNumberOfPvmtSignals_s )
  {
    foreach my $DataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
    {
      $codePvmtSignalTable_s .=
                            "static const uint8 " . $DataSet_s . "_PvmtSignalTable_acu8[$maxNumberOfPvmtSignals_s] =\n";
      $codePvmtSignalTable_s .= "{\n";

      my %sortedSignalIds_h;
      # sort based on the SignalID values! Exchange keys with values
      foreach my $sortedPvmtSignal_s ( sort( keys( %{ $ecucPvmtConfig_ph->{'SignalIds'} } ) ) )
      {
        my $sortedKey_s = $ecucPvmtConfig_ph->{'SignalIds'}->{$sortedPvmtSignal_s};
        $sortedSignalIds_h{ $sortedKey_s } = $sortedPvmtSignal_s;
      }
      foreach my $sortedKey_s ( sort( keys( %sortedSignalIds_h ) ) )
      {
        my $PvmtSignal_s = $sortedSignalIds_h{$sortedKey_s};
        if ( defined( $ecucPvmtConfig_ph->{'DataSets'}->{$DataSet_s}->{'rba_IoExtL9959_PvmtSignals'}->{$PvmtSignal_s}))
        {
          my $Variant_s = GetPostBuildConfigSetID( $nameAction_s, $DataSet_s );
          $codePvmtSignalTable_s .= "    // $PvmtSignal_s\n";
          $codePvmtSignalTable_s .=
            "    rba_IoExt"
            . $ecucPvmtConfig_ph->{'DataSets'}->{$DataSet_s}->{'rba_IoExtL9959_PvmtSignals'}->{$PvmtSignal_s}
            ->{'rba_IoExtL9959_Connector'}
            . "$Variant_s,\n";
        }
        else
        {
          $codePvmtSignalTable_s .= "    // $PvmtSignal_s not connected\n";
          $codePvmtSignalTable_s .= "    rba_IoExtL9959_DummyDevice,\n";
        }
      }
      # Finish list
      $codePvmtSignalTable_s =~ s/,$//;    #Delete last commata in signal list
      $codePvmtSignalTable_s .= "};\n";
    }
  }
  else
  {
    foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
    {
      $codePvmtSignalTable_s .= "const uint8 " . $nameDataSet_s . "_PvmtSignalTable_acu8[1];\n";
    }
  }

  # Generate device depending lists
  my $codeDeviceLists_s = "";

  # Prepare Data set index list
  my $codeDataSets_s .=
    "const rba_IoExtL9959_PbConfig_tst rba_IoExtL9959_ConfigSets_acst[RBA_IOEXTL9959_NUM_DATASETS" . "] = \n" . "{\n";

  # Prepare post-build index
  my $numberIndexDataSet_s = 0;
  my $codeIndexDataSet_s   = "// Post-build data set index\n";

  foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
  {

    #Prepare device descriptor list
    my $maxNumberOfDevices_s = keys( %{ $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s} } );

    $codeDeviceLists_s .= "// Device array of all signals used in data set \"$nameDataSet_s\"\n";
    $codeDeviceLists_s .=
      "static const rba_IoExtL9959_DeviceConfig_tst " . $nameDataSet_s . "_Devices_acst[$maxNumberOfDevices_s] =\n";
    $codeDeviceLists_s .= "{\n";

    #Prepare signal descriptor list
    my $numberOfSignals_s = keys( %{ $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} } );

    my $numDevice_s = 0;
    foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s} } ) ) )
    {
      my $ecucDevice_ph = $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDevice_s};

      my $Sign_s = 1;
      if ( $ecucDevice_ph->{'rba_IoExtL9959_InitDirection'} eq 'Reverse' )
      {
        $Sign_s = -1;
      }
      # Device number
      $numDevice_s++;

      my $signedDutyCycle_s = $Sign_s * $ecucDevice_ph->{'rba_IoExtL9959_InitDutyCycle'};
      $signedDutyCycle_s = sprintf( '%d', $signedDutyCycle_s );

      my $nameSignal_s  = $ecucDevice_ph->{'rba_IoExtL9959_Signal'};
      my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
      my $PwmPort_s     = $ecucSignal_ph->{'rba_IoExtL9959_PortPwm'};

      # Generate signal id following the mcu nomeclation
      my $ecucSignal_McuDioDirPort_s = CreateMcuDioId( "DIR_" . $nameSignal_s );
      my $ecucSignal_McuDioDisPort_s = CreateMcuDioId( "DIS_" . $nameSignal_s );
      my $ecucSignal_McuPwmPort_s    = CreateMcuPwmId($nameSignal_s);
      my $ecucSignal_IoExtLibSigId_s = CreateIoExtLibSigId($nameSignal_s);
      my $ecucSignal_DevNumber       = CreateDevNumber($numDevice_s);

      # Generate device list
      $codeDeviceLists_s .= "    {\n";
      $codeDeviceLists_s .= "        // $nameDevice_s => Signal \"$nameSignal_s\"\n\n";
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n", $ecucDevice_ph->{'rba_IoExtL9959_InitPeriod'} . ",",
                                     "// Initial period" );
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n", $signedDutyCycle_s . ",", "// Initial duty cycle" );
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n",
                                     $ecucDevice_ph->{'rba_IoExtL9959_SwitchOffDiagTime'} . ",",
                                     "// Settling time e.g throttle closing" );
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n", $ecucSignal_McuDioDirPort_s . ",", "// DIR Signal" );
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n", $ecucSignal_McuDioDisPort_s . ",", "// DIS Signal" );
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n", $ecucSignal_McuPwmPort_s . "," , "// PWM Signal" );

      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n", $ecucSignal_IoExtLibSigId_s . "," ,
                                     "// rba_IoExtLib-Signal-ID new TestedFlags-Concept" );

      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n",
                                     $ecucDevice_ph->{'rba_IoExtL9959_IdleState'} . ",", "//DIS line state after ini" );
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n", $ecucSignal_DevNumber . ",", "//Device Number" );
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n", $ecucDevice_ph->{'rba_IoExtL9959_Config'}. ",",
                                     "// Device config data REG_CONFIG" );
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n",
                                     "rba_IoExt" . $ecucSignal_ph->{'rba_IoExtL9959_Connector'}. ",",
                                     "// Precompile device ID" );
      $codeDeviceLists_s .= sprintf( "        %-60s%50s\n", $ecucDevice_ph->{'rba_IoExtL9959_SlewRate'},
                                     "// Slew rate" );
      $codeDeviceLists_s .= "    },\n";
    }

    # Finish device list
    $codeDeviceLists_s =~ s/,$//;    #Delete last commata in signal list
    $codeDeviceLists_s .= "};\n";

    #Generate post-build structure of current data set

    $codeDataSets_s .= "    {\n";
    $codeDataSets_s .=
      sprintf( "        &%-50s%60s\n", $nameDataSet_s . '_Devices_acst[0],', '// Pointer to device array' );
    $codeDataSets_s .=
      sprintf( "        &%-50s%60s\n", $nameDataSet_s . '_PbIdxTable_acu8[0],', '// Post build idx table' );
    $codeDataSets_s .= sprintf( "        &%-50s%60s\n", $nameDataSet_s . '_SignalTable_acu8[0],', '// Signal table' );
    $codeDataSets_s .=
      sprintf( "        &%-50s%56s\n", $nameDataSet_s . '_PvmtSignalTable_acu8[0],', '// Pvmt signal table' );
    $codeDataSets_s .= sprintf( "        &%-50s%60s\n", 'rba_IoExtL9959_Spi_pcst,', '// SPI structure' );
    $codeDataSets_s .= sprintf( "         %-50s%60s\n", $maxNumberOfDevices_s,      '// Number of devices' );
    $codeDataSets_s .= "    },\n";

    # Generate index and pointer of current data set

    $codeIndexDataSet_s .= "const uint32 " . $nameDataSet_s . " = " . $numberIndexDataSet_s . ";\n";
    $numberIndexDataSet_s++;
  }    # end of data set loop

  # Finish Data set index list
  $codeDataSets_s =~ s/,$//;    #Delete last commata in signal list
  $codeDataSets_s .= "};";

  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_PRECMPTABLE\/>/$codePreCompileTable_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_SIGNALTABLE\/>/$codeSignalTable_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_PVMTSIGNALTABLE\/>/$codePvmtSignalTable_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_CFG_DEVICE_LISTS\/>/$codeDeviceLists_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_CFG_DATA_IDX\/>/$codeIndexDataSet_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOEXTL9959_CFG_DATA_SETS\/>/$codeDataSets_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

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

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoExtL9959_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoExtL9959_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
  }
  $result_h{'rba_IoExtL9959_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'},
                               "ERROR ($nameAction_s): Invalid setting of the development error detection parameter!" );

  # Validate and store the DIAG API switch
  my $ecucDiagApi_ph = $ecucGeneral_ph->{'rba_IoExtL9959_DiagApi'};
  if ( !defined($ecucDiagApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No DIAG API setting found!");
  }
  $result_h{'rba_IoExtL9959_DiagApi'} =
    conf_process::GetBoolean( $ecucDiagApi_ph->{'content'},
                                                  "ERROR ($nameAction_s): Invalid setting of the DIAG API parameter!" );

  # Validate and store the PVMT API switch
  my $ecucPvmtApi_ph = $ecucGeneral_ph->{'rba_IoExtL9959_PvmtApi'};
  if ( !defined($ecucPvmtApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No PVMT API setting found!");
  }
  $result_h{'rba_IoExtL9959_PvmtApi'} =
    conf_process::GetBoolean( $ecucPvmtApi_ph->{'content'},
                                                  "ERROR ($nameAction_s): Invalid setting of the PVMT API parameter!" );

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoExtL9959_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
  }
  $result_h{'rba_IoExtL9959_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'},
                                          "ERROR ($nameAction_s): Invalid setting of the version info API parameter!" );

  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPvmtConfig: Checks the validity of the configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetPvmtConfig
{

  # Store supplied information and declare result hash
  my $nameAction_s   = $_[0];
  my $ecuc_ph        = $_[1];
  my $ecucDevices_ph = $_[2];

  my %dataSets_h;
  my %pvmtSignalIds_h;
  my %result_h;

  # Get general information from ECUC values
  my $ecucConfig_ph = $ecuc_ph->{'rba_IoExtL9959_ConfigSet'};

  # Loop over all available PostBuild configurations
  foreach my $ecucPvmtConfig_ph ( sort( @{$ecucConfig_ph} ) )
  {
    my $DataSet_s = $ecucPvmtConfig_ph->{'rba_IoExtL9959_ConfigSet__KEY'}{'content'};

    my %pvmtSignals_h;

    if ( exists( $ecucPvmtConfig_ph->{'rba_IoExtL9959_SignalPvmt'} )
         && defined( $ecucPvmtConfig_ph->{'rba_IoExtL9959_SignalPvmt'} ) )
    {

      # Loop over all available PVMT signal configurations
      foreach my $ecucPvmtSignal_ph ( sort ( @{ $ecucPvmtConfig_ph->{'rba_IoExtL9959_SignalPvmt'} } ) )
      {

        # Extract the mandatory parameters from the signal configuration
        my $namePvmtSignal_s = $ecucPvmtSignal_ph->{'rba_IoExtL9959_SignalPvmt__KEY'}{'content'};
        my $nameConnector_s  = $ecucPvmtSignal_ph->{'rba_IoExtL9959_Connector'}{'content'};

        # Check whether the connector exists in the current DataSet
        if ( !defined( $ecucDevices_ph->{'DataSetsDevices'}->{$DataSet_s}->{$nameConnector_s} ) )
        {
          conf_process::Exit(   "ERROR ($nameAction_s): Device, the PVMT signal is connected to, does not exist!\n"
                              . " Data Set: $DataSet_s\n"
                              . " PVMT signal: $namePvmtSignal_s\n"
                              . " Device: $nameConnector_s\n" );
        }

        # Add mandatory parameters to the signal hash
        $pvmtSignals_h{$namePvmtSignal_s} = { 'rba_IoExtL9959_Connector' => $nameConnector_s, };
      }

      # Calculate the PVMT signal's ID
      foreach my $pvmtSignal_s ( sort( keys(%pvmtSignals_h) ) )
      {

        # Note: If a PVMT signal exists in multiple PostBuild configurations it shall always have the same signal ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if ( !exists( $pvmtSignalIds_h{$pvmtSignal_s} ) )
        {

          # Add the PVMT signal to the hash of PVMT signal IDs and assign the highest possible signal ID to it.
          $pvmtSignalIds_h{$pvmtSignal_s} = keys(%pvmtSignalIds_h);
        }
      }

      # Add all signals for this PostBuild configuration to the result hash.
      # Even empty PostBuild configuration must get an entry in the result hash!
      $dataSets_h{$DataSet_s}{'rba_IoExtL9959_PvmtSignals'} = \%pvmtSignals_h;
    }

    if ( 0 != keys(%pvmtSignalIds_h) )
    {    # Create the result hash

      %result_h = (
                    'DataSets'  => \%dataSets_h,
                    'SignalIds' => \%pvmtSignalIds_h
      );
    }
  }
  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetSignals: Checks the validity of the configured signals and stores them in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetSignals
{

  # Store supplied information
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];

  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoExtL9959_ConfigSet'};
  if ( !defined($ecucDataSets_pa) )
  {
    conf_process::Exit(
                     "ERROR ($nameAction_s): No configuration data set section found in ECU configuration parameters!");
  }

  # Extract signal data
  my %ecucDataSetsSignals_h;
  %ecucDataSetsSignals_h = GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoExtL9959_ConfigSet',
                                                  'rba_IoExtL9959_ConfigSet__KEY' );

  # Get number of data sets
  my $numDataSets_s = keys(%ecucDataSetsSignals_h);
  if ( $numDataSets_s < 1 )
  {
    conf_process::Exit(
       "ERROR ($nameAction_s): At least one configuration data set must be defined in the ECU configuration parameters!"
    );
  }

  # Loop over all data sets
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
  {

    # Validate data set short name
    if ( ( length($nameDataSet_s) == 0 ) || ( $nameDataSet_s =~ /[^A-Za-z0-9_]/ ) )
    {
      conf_process::Exit(
                "ERROR ($nameAction_s): The data set name \"$nameDataSet_s\" contains invalid characters or is empty!");
    }

    # Get the signals of this data set from ECUC values and store them in normalized form
    my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoExtL9959_SignalHbr'};
    my %ecucSignals_h  = GetHashFromKeyedArray( $nameAction_s, $ecucSignals_pa, 'rba_IoExtL9959_SignalHbr',
                                               'rba_IoExtL9959_SignalHbr__KEY' );
    $ecucDataSetsSignals_h{$nameDataSet_s} = \%ecucSignals_h;
  }

  my %dataSetsPerSignal_h;
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_h{$nameDataSet_s} } ) ) )
    {

      # Validate signal short name
      if ( ( length($nameSignal_s) == 0 ) || ( $nameSignal_s =~ /[^A-Za-z0-9_]/ ) )
      {
        conf_process::Exit(   "ERROR ($nameAction_s): The signal name \""
                            . $nameSignal_s
                            . "\" in data set \"$nameDataSet_s\" contains invalid characters or is empty!" );
      }

      # Store the data set name which contains this signal
      $dataSetsPerSignal_h{$nameSignal_s} = () unless ( defined( $dataSetsPerSignal_h{$nameSignal_s} ) );
      push( @{ $dataSetsPerSignal_h{$nameSignal_s} }, $nameDataSet_s );
    }
  }

  # Loop over all data sets now in normalized hash
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
  {

    # Loop over all signals
    foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_h{$nameDataSet_s} } ) ) )
    {
      my $ecucSignal_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};

      # Validate signal
      ValidateSignal( $nameAction_s, $ecucSignal_ph, $nameSignal_s, $nameDataSet_s );

      # Validation of this signal is finished now store them
      my %ecucSignal_h;

      $ecucSignal_h{'rba_IoExtL9959_Connector'} = $ecucSignal_ph->{'rba_IoExtL9959_Connector'}[0]->{'content'};

      # normalize Duty Cycle from 0..100% to 0..0x8000
      my $normDutyCycle_s = int( ( $ecucSignal_ph->{'rba_IoExtL9959_InitDutyCycle'}->{'content'} * 32767 ) / 100 );

      $ecucSignal_h{'rba_IoExtL9959_ChannelClass'}  = $ecucSignal_ph->{'rba_IoExtL9959_ChannelClass'}->{'content'};
      $ecucSignal_h{'rba_IoExtL9959_InitDirection'} = $ecucSignal_ph->{'rba_IoExtL9959_InitDirection'}->{'content'};
      $ecucSignal_h{'rba_IoExtL9959_InitDutyCycle'} = $normDutyCycle_s;
      $ecucSignal_h{'rba_IoExtL9959_InitPeriod'}    = $ecucSignal_ph->{'rba_IoExtL9959_InitPeriod'}->{'content'};
      $ecucSignal_h{'rba_IoExtL9959_MaxPeriod'}     = $ecucSignal_ph->{'rba_IoExtL9959_MaxPeriod'}->{'content'};
      $ecucSignal_h{'rba_IoExtL9959_MinPeriod'}     = $ecucSignal_ph->{'rba_IoExtL9959_MinPeriod'}->{'content'};
      $ecucSignal_h{'rba_IoExtL9959_PortDir'}       = $ecucSignal_ph->{'rba_IoExtL9959_PortDir'}->{'content'};
      $ecucSignal_h{'rba_IoExtL9959_PortDis'}       = $ecucSignal_ph->{'rba_IoExtL9959_PortDis'}->{'content'};
      $ecucSignal_h{'rba_IoExtL9959_PortPwm'}       = $ecucSignal_ph->{'rba_IoExtL9959_PortPwm'}->{'content'};
      $ecucSignal_h{'rba_IoExtL9959_SwitchOffDiagTime'} =
        int( ( $ecucSignal_ph->{'rba_IoExtL9959_SwitchOffDiagTime'}->{'content'} / 10 ) + 0.9 );

      # Handle optional tags
      if ( !defined $ecucSignal_ph->{'rba_IoExtL9959_ChannelClass'}->{content} )
      {
        $ecucSignal_h{'rba_IoExtL9959_ChannelClass'} = "PWM_VARIABLE_PERIOD";
      }

      if ( !defined $ecucSignal_ph->{'rba_IoExtL9959_SwitchOffDiagTime'}->{content} )
      {
        $ecucSignal_h{'rba_IoExtL9959_SwitchOffDiagTime'} = 23;
      }

      # -> replace the original signal data structure with the simplified structure prepared above
      $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s} = \%ecucSignal_h;
    }

  }

  # Generate the signal id
  my %nameSignals_h;
  foreach my $nameSignal_s ( sort( keys(%dataSetsPerSignal_h) ) )
  {
    if ( !defined( $nameSignals_h{$nameSignal_s} ) )
    {
      $nameSignals_h{$nameSignal_s} = keys(%nameSignals_h);
    }
  }

  # Create and return result hash
  my %result_h = (
                   'DataSetsSignals' => \%ecucDataSetsSignals_h,
                   'SignalIds'       => \%nameSignals_h,
  );
  return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# ValidateSignal: Validates signal content
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to an array of signal requests (in the format delivered by conf_process::Pop) [IN]
# $_[2]: Reference to a hash of data sets containing hashes of signals (but everything below
#        is expected to be in the format delivered by conf_process::Pop) [IN]
# $_[4]: Reference to a hash where the keys are the names of all configured signals [IN]
#----------------------------------------------------------------------------------------------------------------------

sub ValidateSignal
{

  # Store supplied information
  my $nameAction_s  = $_[0];
  my $ecucSignal_ph = $_[1];
  my $nameSignal_s  = $_[2];
  my $nameDataSet_s = $_[3];

  # Extract min max and init period values from signal
  my $ecucSignalInitDirection_s = $ecucSignal_ph->{'rba_IoExtL9959_InitDirection'}->{'content'};
  my $ecucSignalInitDutyCycle_s = $ecucSignal_ph->{'rba_IoExtL9959_InitDutyCycle'}->{'content'};
  my $ecucSignalInitPeriod_s    = $ecucSignal_ph->{'rba_IoExtL9959_InitPeriod'}->{'content'};
  my $ecucSignalMaxPeriod_s     = $ecucSignal_ph->{'rba_IoExtL9959_MaxPeriod'}->{'content'};
  my $ecucSignalMinPeriod_s     = $ecucSignal_ph->{'rba_IoExtL9959_MinPeriod'}->{'content'};

  # Extract port connections
  my $ecucSignalPortDir_s = $ecucSignal_ph->{'rba_IoExtL9959_PortDir'}->{'content'};
  my $ecucSignalPortDis_s = $ecucSignal_ph->{'rba_IoExtL9959_PortDis'}->{'content'};
  my $ecucSignalPortPwm_s = $ecucSignal_ph->{'rba_IoExtL9959_PortPwm'}->{'content'};

  # Extract device connection array
  if ( defined( $ecucSignal_ph->{'rba_IoExtL9959_Connector'} ) )
  {
    my @ecucSignalConnector_a      = @{ $ecucSignal_ph->{'rba_IoExtL9959_Connector'} };
    my $ecucSignalConnectsNumber_s = @ecucSignalConnector_a;
    if ( 1 < $ecucSignalConnectsNumber_s )
    {

      conf_process::Exit(   "ERROR ($nameAction_s): Invalid setting of rba_IoExtL9959_Connector!\n"
                          . "L9959 does not support parallel connected powerstages.\n"
                          . "Signal:   $nameSignal_s\"\n"
                          . "Data set: $nameDataSet_s\n" );
    }
    elsif ( 0 == $ecucSignalConnectsNumber_s )
    {
      conf_process::Exit(   "ERROR ($nameAction_s): rba_IoExtL9959_Connector empty!\n"
                          . "Signal:   $nameSignal_s\"\n"
                          . "Data set: $nameDataSet_s\n" );
    }
    elsif ( 1 == $ecucSignalConnectsNumber_s )
    {
      if ( $ecucSignal_ph->{'rba_IoExtL9959_Connector'}[0]->{'content'} !~ /^L9959_[0-9A-za-z_]*/ )
      {
        conf_process::Exit(   "ERROR ($nameAction_s): Invalid setting of the conector\n"
                            . "Allowed setting: L9959_[0-9A-za-z_]+ \n\n"
                            . "Signal:   $nameSignal_s\"\n"
                            . "Data set: $nameDataSet_s\n" );
      }
    }
  }
  else
  {
    conf_process::Exit(   "ERROR ($nameAction_s): rba_IoExtL9959_Connector not defined!\n"
                        . "Signal:   $nameSignal_s\"\n"
                        . "Data set: $nameDataSet_s\n" );
  }
  if ( ( $ecucSignalInitDirection_s ne 'Forward' ) && ( $ecucSignalInitDirection_s ne 'Reverse' ) )
  {
    conf_process::Exit(   "ERROR ($nameAction_s): Invalid setting of the direction of signal \""
                        . $nameSignal_s
                        . "\" in data set \"$nameDataSet_s\"! Valid values [Forward or Reverse]\n" );
  }
  if ( $ecucSignalInitDutyCycle_s !~ /^[0-9]+$/ )    # Symbol ^ means in this context at the begin of string
  {
    conf_process::Exit(
           "ERROR ($nameAction_s): Invalid setting (only digits allowed) of the initial duty cycle of signal request \""
             . $nameSignal_s
             . "\" in data set \"$nameDataSet_s\"!\n" );
  }
  if ( ( $ecucSignalInitDutyCycle_s < 0 ) || ( 100 < $ecucSignalInitDutyCycle_s ) )
  {
    conf_process::Exit( "ERROR ($nameAction_s): Invalid setting of the duty cycle of signal request \""
                 . $nameSignal_s
                 . "\" in data set \""
                 . $nameDataSet_s
                 . "\"! Valid values [0-100]\n Negative value not allowed anymore due to BCT integer restrictions.\n" );
  }
  if ( $ecucSignalInitPeriod_s !~ /^[0-9]+$/ )    # Symbol ^ means in this context at the begin of string
  {
    conf_process::Exit(
                       "ERROR ($nameAction_s): Invalid setting (only digits allowed) of the initial period of signal \""
                         . $nameSignal_s
                         . "\" in data set \"$nameDataSet_s\"!\n" );
  }
  if ( $ecucSignalMinPeriod_s !~ /^[0-9]+$/ )     # Symbol ^ means in this context at the begin of string
  {
    conf_process::Exit(
                       "ERROR ($nameAction_s): Invalid setting (only digits allowed) of the minimum period of signal \""
                         . $nameSignal_s
                         . "\" in data set \"$nameDataSet_s\"!\n" );
  }
  if ( $ecucSignalInitPeriod_s < $ecucSignalMinPeriod_s )
  {
    conf_process::Exit( "ERROR ($nameAction_s): Invalid setting of the period values of signal \""
        . $nameSignal_s
        . "\" in data set \""
        . $nameDataSet_s
        . "\"! The following is not correct (minimum = $ecucSignalMinPeriod_s) < (init = $ecucSignalInitPeriod_s))\n" );
  }
  if ( $ecucSignalMaxPeriod_s !~ /^[0-9]+$/ )    # Symbol ^ means in this context at the begin of string
  {
    conf_process::Exit(
                       "ERROR ($nameAction_s): Invalid setting (only digits allowed) of the maximum period of signal \""
                         . $nameSignal_s
                         . "\" in data set \"$nameDataSet_s\"!\n" );
  }
  if ( $ecucSignalMaxPeriod_s < $ecucSignalInitPeriod_s )
  {
    conf_process::Exit( "ERROR ($nameAction_s): Invalid setting of the period values of signal \""
        . $nameSignal_s
        . "\" in data set \""
        . $nameDataSet_s
        . "\"! The following is not correct (minimum = $ecucSignalMaxPeriod_s) < (init = $ecucSignalInitPeriod_s))\n" );
  }
  if ( $ecucSignalPortDir_s !~ /^PORT_.*/ )    # Symbol ^ means in this context at the begin of string
  {
    conf_process::Exit(   "ERROR ($nameAction_s): Invalid setting of the DIR port of the signal \""
                        . $nameSignal_s
                        . "\" in data set \"$nameDataSet_s\"!  \n Allowed setting: PORT_[0-9]+_[0-9]+\n" );
  }
  if ( $ecucSignalPortDis_s !~ /^PORT_.*/ )    # Symbol ^ means in this context at the begin of string
  {
    conf_process::Exit(   "ERROR ($nameAction_s): Invalid setting of the DIS port of the signal \""
                        . $nameSignal_s
                        . "\" in data set \"$nameDataSet_s\"!  \n Allowed setting: PORT_[0-9]+_[0-9]+\n" );
  }
  if ( $ecucSignalPortPwm_s !~ /^PORT_.*/ )    # Symbol ^ means in this context at the begin of string
  {
    conf_process::Exit(   "ERROR ($nameAction_s): Invalid setting of the PWM port of the signal \""
                        . $nameSignal_s
                        . "\" in data set \"$nameDataSet_s\"!  \n Allowed setting: PORT_[0-9]+_[0-9]+\n" );
  }

  # Optional tags
  my $ecucSignalChannelClass_s  = $ecucSignal_ph->{'rba_IoExtL9959_ChannelClass'}->{'content'};
  if (defined $ecucSignal_ph->{'rba_IoExtL9959_ChannelClass'}->{content} )
  {
    if ( ( $ecucSignalChannelClass_s ne 'PWM_VARIABLE_PERIOD' ) && ( $ecucSignalChannelClass_s ne 'PWM_FIXED_PERIOD' )
              && ($ecucSignalChannelClass_s ne 'PWM_FIXED_PERIOD_SHIFTED') )
    {
       conf_process::Exit(   "ERROR ($nameAction_s): Invalid setting of the Channel class \""
                        . $nameSignal_s
                        . "\" in data set \"$nameDataSet_s\"! Valid values [PWM_VARIABLE_PERIOD or
                        PWM_FIXED_PERIOD or PWM_FIXED_PERIOD_SHIFTED]\n" );
    }
  }
  my $ecucSignalSwitchOffDiagTime_s = $ecucSignal_ph->{'rba_IoExtL9959_SwitchOffDiagTime'}->{content};
  if ( defined $ecucSignal_ph->{'rba_IoExtL9959_SwitchOffDiagTime'}->{content} )
  {
    if ( $ecucSignalSwitchOffDiagTime_s !~ /^[0-9]*$/ )    # Symbol ^ means in this context at the begin of string
    {
      conf_process::Exit(
          "ERROR ($nameAction_s): Invalid setting (only digits allowed) of the \"SwitchOff\" diagnose time of signal \""
            . $nameSignal_s
            . "\" in data set \"$nameDataSet_s\"!\n" );
    }
    if ( ( $ecucSignalSwitchOffDiagTime_s < 230 ) || ( 655360 < $ecucSignalSwitchOffDiagTime_s ) )
    {
      conf_process::Exit( "ERROR ($nameAction_s): Invalid setting \"SwitchOff\" diagnose time of signal \""
      . $nameSignal_s
      . "\" in data set \"$nameDataSet_s\"! Following is not correct (230 < $ecucSignalSwitchOffDiagTime_s < 655360))\n"
      );
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetDevices: Checks the device configuration and returns the simplified hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the device configuration hash of a data set [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetDevices
{

  # Store supplied information
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my $nameDeviceSubst_s = "";
  my %ecucDataSetsDevicesSubst_h;
  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoExtL9959_ConfigSet'};
  if ( !defined($ecucDataSets_pa) )
  {
    conf_process::Exit(
                     "ERROR ($nameAction_s): No configuration data set section found in ECU configuration parameters!");
  }

  # Extract device data
  my %ecucDataSetsDevices_h;
  %ecucDataSetsDevices_h = GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoExtL9959_ConfigSet',
                                                  'rba_IoExtL9959_ConfigSet__KEY' );

  # Get number of data sets
  my $numDataSets_s = keys(%ecucDataSetsDevices_h);
  if ( $numDataSets_s < 1 )
  {
    conf_process::Exit(
       "ERROR ($nameAction_s): At least one configuration data set must be defined in the ECU configuration parameters!"
    );
  }

  # Loop over all data sets
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsDevices_h) ) )
  {

    # Validate data set short name
    if ( ( length($nameDataSet_s) == 0 ) || ( $nameDataSet_s =~ /[^A-Za-z0-9_]/ ) )
    {
      conf_process::Exit(
                "ERROR ($nameAction_s): The data set name \"$nameDataSet_s\" contains invalid characters or is empty!");
    }

    # Get the devices of this data set from ECUC values and store them in normalized form
    my $ecucDevices_pa = $ecucDataSetsDevices_h{$nameDataSet_s}->{'rba_IoExtL9959_Device'};
    my %ecucDevices_h =
      GetHashFromKeyedArray( $nameAction_s, $ecucDevices_pa, 'rba_IoExtL9959_Device', 'rba_IoExtL9959_Device__KEY' );
    $ecucDataSetsDevices_h{$nameDataSet_s} = \%ecucDevices_h;
  }

  my %deviceId_h;

  # Loop over all data sets now in normalized hash
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsDevices_h) ) )
  {

    # Loop over all devices
    foreach my $nameDevice_s ( sort( keys( %{ $ecucDataSetsDevices_h{$nameDataSet_s} } ) ) )
    {

      # Validate device name
      if (    ( length($nameDevice_s) == 0 )
           || (( $nameDevice_s !~ /^L9959_[0-9A-za-z_]*/ )     # Symbol ^ means in this context at the begin of string
           && ($nameDevice_s !~ /^(?:DEV(?:ICE)?)_([0-9]{2})$/ )))
      {
        conf_process::Exit( "ERROR ($nameAction_s): The device name \""
                        . $nameDevice_s
                        . "\" in data set \"$nameDataSet_s\" contains invalid characters or is empty!\n"
                        . "Valid values: L9959_[0-9A-za-z_]+ or DEV_dd or DEVICE_dd. d is a decimal number." );
      }
      $nameDeviceSubst_s = $nameDevice_s;

      if ( !defined $deviceId_h{$nameDeviceSubst_s} )
      {
        $deviceId_h{$nameDeviceSubst_s} = keys(%deviceId_h);
      }
      my $ecucDevice_ph  = $ecucDataSetsDevices_h{$nameDataSet_s}->{$nameDevice_s};
      my $deviceConfig_s = 0;

      # Prepare device config value
      # Validate open load mode for Bit0
      my $modeOLDA_s = $ecucDevice_ph->{'rba_IoExtL9959_OLMode'}->{'content'};
      if ( $modeOLDA_s eq "OLDA" )
      {                                                        # Set Bit0 of configuration
        conf_process::Exit(   "ERROR ($nameAction_s): The OLDA mode \"$\""
                            . " in data set \"$nameDataSet_s\" is not yet supported due to HW problems!\n" );

        # if OLDA will ever be released use next line instead of error exit
        # $deviceConfig_s += 1;
      }
      elsif ( $modeOLDA_s eq "SwitchOff" )
      {

        # Clear Bit0 do nothing
      }
      else
      {
        conf_process::Exit(   "ERROR ($nameAction_s): The OLDA mode \"$modeOLDA_s\""
                            . " in data set \"$nameDataSet_s\" contains invalid characters or is empty!\n"
                            . "Valid values: OLDA or SwitchOff" );
      }

      # Always disable RESET Bit1
      $deviceConfig_s += 2;

      # Validate current level for Bit2 and Bit3
      my $currentLevel_s = $ecucDevice_ph->{'rba_IoExtL9959_CurrentLevel'}->{'content'};
      $currentLevel_s =~ m/^Imax(\d+)$/;
      if ( $1 == 5000 )
      {    # Set Bit2 of configuration
        $deviceConfig_s += 4;
      }
      elsif ( $1 == 6600 )
      {    # Set Bit3 of configuration
        $deviceConfig_s += 8;
      }
      elsif ( $1 == 8600 )
      {    # Set Bit3 and Bit2 of configuration
        $deviceConfig_s += 12;
      }
      else
      {
        conf_process::Exit(   "ERROR ($nameAction_s): The current level \"$currentLevel_s\""
                            . " in data set \"$nameDataSet_s\" contains invalid characters or is empty!\n"
                            . "Valid values: Imax5000\n"
                            . "Valid values: Imax6600\n"
                            . "Valid values: Imax8600\n" );
      }

      # Always set Bit4
      $deviceConfig_s += 16;

      # Always set Bit5
      $deviceConfig_s += 32;

      # Always set MUX Bit6
      $deviceConfig_s += 64;

      # Validate free wheeling Bit7
      my $freeWheeling_s =
        conf_process::GetBoolean( $ecucDevice_ph->{'rba_IoExtL9959_FreeWheeling'}->{'content'}, $nameAction_s );
      if ( $freeWheeling_s == 1 )
      {    # Set Bit7 of configuration
        $deviceConfig_s += 128;
      }
      elsif ( $freeWheeling_s == 0 )
      {

        # Clear Bit7 do nothing
      }
      else
      {
        conf_process::Exit(   "ERROR ($nameAction_s): The free wheeling mode"
                            . " \"$ecucDevice_ph->{'rba_IoExtL9959_FreeWheeling'}->{'content'}\""
                            . " in data set \"$nameDataSet_s\" contains invalid characters or is empty!\n"
                            . "Valid values: true or false" );
      }

      # Convert decimal to hex
      $deviceConfig_s = sprintf( "0x%02X", $deviceConfig_s );

      # Validate Idle State
      my $idleState_s = uc( $ecucDevice_ph->{'rba_IoExtL9959_IdleState'}->{'content'} );
      if ( $idleState_s eq "IDLE" )
      {
        $idleState_s = "rba_IoSigDio_stActive_e";
      }
      elsif ( $idleState_s eq "ACTIVE" )
      {
        $idleState_s = "rba_IoSigDio_stIdle_e";
      }
      else
      {
        conf_process::Exit(   "ERROR ($nameAction_s): The idle state \"$idleState_s\""
                            . " in data set \"$nameDataSet_s\" contains invalid characters or is empty!\n"
                            . "Valid values: Idle or Active" );
      }

      my $slewRate_s = '';
      my $slewData_s = 0;

      # Validate Slew rate setting
      if ( defined $ecucDevice_ph->{'rba_IoExtL9959_SlewRate'}->{content} )
      {
         $slewRate_s = $ecucDevice_ph->{'rba_IoExtL9959_SlewRate'}->{'content'};

          if ( $slewRate_s eq "Slow" )
          {
              # Slow slew rate
              $slewData_s += 89; # 0x59
          }
          elsif ( $slewRate_s eq "Fast" )
          {
              # Fast slew rate
              $slewData_s += 93; # 0x5D
          }
      }
      else
      {
          # If tag not defined then assign default value of slow slew rate
          $slewData_s += 89; # 0x59
      }
      $slewRate_s = sprintf( "0x%02X", $slewData_s );

      # Validation finished with config generation simplify data sets of devices
      my %ecucDevice_h;
      $ecucDevice_h{'rba_IoExtL9959_Config'}       = $deviceConfig_s;
      $ecucDevice_h{'rba_IoExtL9959_CurrentLevel'} = $ecucDevice_ph->{'rba_IoExtL9959_CurrentLevel'}->{'content'};
      $ecucDevice_h{'rba_IoExtL9959_FreeWheeling'} = $ecucDevice_ph->{'rba_IoExtL9959_FreeWheeling'}->{'content'};
      $ecucDevice_h{'rba_IoExtL9959_OLMode'}       = $ecucDevice_ph->{'rba_IoExtL9959_OLMode'}->{'content'};
      $ecucDevice_h{'rba_IoExtL9959_IdleState'}    = $idleState_s;
      $ecucDevice_h{'rba_IoExtL9959_SlewRate'}     = $slewRate_s;

      # -> replace the original signal data structure with the simplified structure prepared above
      $ecucDataSetsDevicesSubst_h{$nameDataSet_s}->{$nameDeviceSubst_s} = \%ecucDevice_h;
    }
  }
  if ( 254 < keys(%deviceId_h) )
  {
    conf_process::Exit( "ERROR ($nameAction_s): Toooooo many L9959 configured\n" . "Configured devices: " .
                        keys(%deviceId_h) . "\n" . "Allowed max number: 254 (0xFF DummyDevice ID)\n" );
  }

  # Create and return result hash
  my %result_h = (
                   'DataSetsDevices' => \%ecucDataSetsDevicesSubst_h,
                   'deviceIds_h'     => \%deviceId_h
  );
  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# ConnectDevicesAndSignal: Connects devices and signals
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the simplyfied device hash [IN]
# $_[2]: Reference to the simplyfied signal hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ConnectDevicesAndSignals
{

  # Store supplied information
  my $nameAction_s   = $_[0];
  my $ecucDevices_ph = $_[1];
  my $ecucSignals_ph = $_[2];

  foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
  {
    foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s} } ) ) )
    {
      my $foundDevice_s = 0;
      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
      {
        my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
        if ( $ecucSignal_ph->{'rba_IoExtL9959_Connector'} eq $nameDevice_s )
        {
          $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDevice_s}->{'rba_IoExtL9959_Signal'} =
            $nameSignal_s;
          $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDevice_s}->{'rba_IoExtL9959_ChannelClass'} =
            $ecucSignal_ph->{'rba_IoExtL9959_ChannelClass'};
          $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDevice_s}->{'rba_IoExtL9959_InitDirection'} =
            $ecucSignal_ph->{'rba_IoExtL9959_InitDirection'};
          $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDevice_s}->{'rba_IoExtL9959_InitDutyCycle'} =
            $ecucSignal_ph->{'rba_IoExtL9959_InitDutyCycle'};
          $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDevice_s}->{'rba_IoExtL9959_InitPeriod'} =
            $ecucSignal_ph->{'rba_IoExtL9959_InitPeriod'};
          $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDevice_s}
            ->{'rba_IoExtL9959_SwitchOffDiagTime'} = $ecucSignal_ph->{'rba_IoExtL9959_SwitchOffDiagTime'};
          $foundDevice_s = 1;
        }
      }
      if ( $foundDevice_s == 0 )
      {
        conf_process::Exit(
               "ERROR ($nameAction_s): No signal connceted to device \"$nameDevice_s\" in data set \"$nameDataSet_s\"");
      }
    }
  }
  my %ecucUnited_h = %{$ecucDevices_ph};

  # The migthy unification of devices and signals
  @ecucUnited_h{ keys %{$ecucSignals_ph} } = values %{$ecucDevices_ph};
  return %{$ecucDevices_ph};
}

#----------------------------------------------------------------------------------------------------------------------
# PrepareDioPwmData: Prepare Dio and Pwm port data sturcture to be pushed
#
# Parameters:
# $_[0]:
# $_[1]:
#----------------------------------------------------------------------------------------------------------------------
sub PrepareDioPwmData
{
  my $ecucSignal_ph = $_[0];
  my $nameSignal_s  = $_[1];
  my $ecucDevices_ph = $_[2];
  my $DataSet_s = $_[3];

  my $ecuc_ph = conf_process::Pop('rba_IoExtL9959');
  # Create initial log entry
  my $nameAction_s = 'PrepareDioPwmData';

  # Store L9959 DIS line state to HIGH - Device is OFF
  my $idleState_s = 'Active';

  # Get the ECUC values for this module
  my $numDevices_s     = keys( %{ $ecucDevices_ph->{'deviceIds_h'} } );
  my $found =0;

  # Device is configured
  if( ( 0 < $numDevices_s ) )
  {
      # loop over all config-sets
      foreach my $nameDataSet_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'} } ) ) )
      {
          # loop over all devices
          foreach my $nameDevice_s ( sort( keys( %{ $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s} } ) ) )
          {
              # Check only for the given dataset
              if ($DataSet_s eq $nameDataSet_s)
              {
                 if (( $ecucSignal_ph->{'rba_IoExtL9959_Connector'} eq $nameDevice_s ) && ($found == 0))
                 {
                    # Extract content of the DIS line state
                    $idleState_s = $ecucDevices_ph->{'DataSetsDevices'}->{$nameDataSet_s}->{$nameDevice_s}->
                                    {'rba_IoExtL9959_IdleState'};
                    # Compare the configured value
                    if ( $idleState_s eq "rba_IoSigDio_stIdle_e" )
                    {
                       $idleState_s = "Idle";
                    }
                    elsif ( $idleState_s eq "rba_IoSigDio_stActive_e" )
                    {
                       $idleState_s = "Active";
                    }
                    $found =1;
              }
              }
          }
      }
  }

  my $DirInitState_s = ( $ecucSignal_ph->{'rba_IoExtL9959_InitDirection'} eq 'Forward' ) ? 'Idle' : 'Active';

  my $DirConnector_s = uc( $ecucSignal_ph->{'rba_IoExtL9959_PortDir'} );
  $DirConnector_s =~ s/PORT/DIO/;
  my $DisConnector_s = uc( $ecucSignal_ph->{'rba_IoExtL9959_PortDis'} );
  $DisConnector_s =~ s/PORT/DIO/;
  my $PwmConnector_s = uc( $ecucSignal_ph->{'rba_IoExtL9959_PortPwm'} );
  $PwmConnector_s =~ s/PORT/PWM/;

  my %SignalDirData_h = (
                          'rba_IoMcuDio_SignalDio__KEY'      => { 'content' => "DIR_" . $nameSignal_s },
                          'rba_IoMcuDio_Connector'           => { 'content' => $DirConnector_s },
                          'rba_IoMcuDio_Direction'           => { 'content' => "Output" },
                          'rba_IoMcuDio_DirectionChangeable' => { 'content' => "false" },
                          'rba_IoMcuDio_InitState'           => { 'content' => $DirInitState_s }
  );

  my %SignalDisData_h = (
                          'rba_IoMcuDio_SignalDio__KEY'      => { 'content' => "DIS_" . $nameSignal_s },
                          'rba_IoMcuDio_Connector'           => { 'content' => $DisConnector_s },
                          'rba_IoMcuDio_Direction'           => { 'content' => "Output" },
                          'rba_IoMcuDio_DirectionChangeable' => { 'content' => "false" },
                          'rba_IoMcuDio_InitState'           => { 'content' => $idleState_s }
  );
  my %SignalPwmData_h = (
                      'rba_IoMcuPwm_SignalPwm__KEY' => { 'content' => $nameSignal_s },
                      'rba_IoMcuPwm_ChannelClass' => { 'content' => $ecucSignal_ph->{'rba_IoExtL9959_ChannelClass'} },
                      'rba_IoMcuPwm_Connector'      => { 'content' => $PwmConnector_s },
                      'rba_IoMcuPwm_IdleState'      => { 'content' => "PWM_LOW" },
                      'rba_IoMcuPwm_Polarity'       => { 'content' => "PWM_HIGH" },
                      'rba_IoMcuPwm_InitDutyCycle' => { 'content' => $ecucSignal_ph->{'rba_IoExtL9959_InitDutyCycle'} },
                      'rba_IoMcuPwm_InitPeriod'    => { 'content' => $ecucSignal_ph->{'rba_IoExtL9959_InitPeriod'} },
                      'rba_IoMcuPwm_MaxPeriod'     => { 'content' => $ecucSignal_ph->{'rba_IoExtL9959_MaxPeriod'} },
                      'rba_IoMcuPwm_MinPeriod'     => { 'content' => $ecucSignal_ph->{'rba_IoExtL9959_MinPeriod'} }
  );

  return ( \%SignalDirData_h, \%SignalDisData_h, \%SignalPwmData_h );
}

#----------------------------------------------------------------------------------------------------------------------
# PrepareSpiData: Prepare spi data sturcture to be pushed
#
# Parameters:
# $_[0]:
# $_[1]:
#----------------------------------------------------------------------------------------------------------------------
sub PrepareSpiData
{

  # Prepare template
  my $templateSpiCommand_ph = GetSpiData();

  my $nameConnector_s = $_[0];
  my $nameVariant_s   = $_[1];

  my @ecucSpiSeqData_a = ();
  my @ecucSpiJobData_a = ();
  my @ecucSpiChaData_a = ();

  # Parepare SPI push data
  # Extract connection of the signal

  # Create external device hash
  my %ecucSpiExternalDevice_h = (
                                  'SpiExternalDevice__KEY' => { 'content' => $nameConnector_s },
                                  'SpiDataShiftEdge'       => { 'content' => 'LEADING' },
                                  'SpiRbDevDelayInact'     => { 'content' => 300 },
                                  'SpiRbDevDelayLead'      => { 'content' => 300 },
                                  'SpiRbDevDelayTrail'     => { 'content' => 150 },
                                  'SpiShiftClockIdleLevel' => { 'content' => 'LOW' }
  );

  # push (collect all) external devices
  #  push(@ecucSpiExternalDevice_a, \%ecucSpiExternalDevice_h);

  # Loop over all spi commands
  foreach my $nameSpiCmd_s ( sort( keys( %{$templateSpiCommand_ph} ) ) )
  {

    # Prepare channel = job = seqeunce naming 1 to 1 to 1 to 1 connections for L9959
    # Channel  contains RxTx buffer       (L9959   1 to 1 multiple spi commands are possible )
    # Job      contains HW relevant infos (L9959   1 to 1 )
    # Sequence contains jobs              (L9959   1 to 1 )

    my $nameCha_s = $nameConnector_s . "_" . $nameSpiCmd_s . "_Ch";
    my $nameJob_s = $nameConnector_s . "_" . $nameSpiCmd_s . "_Job";
    my $nameSeq_s = $nameConnector_s . "_" . $nameSpiCmd_s . "_Seq";

    # Evaluate number of spi commands per channel
    my $numberEbLength_s = @{ $templateSpiCommand_ph->{$nameSpiCmd_s}{'TxData'} };

    my %ecucSpiChaData_h = (
                             'SpiChannel__KEY'  => { 'content' => $nameCha_s },
                             'SpiChannelType'   => { 'content' => 'EB' },
                             'SpiDataWidth'     => { 'content' => 16 },
                             'SpiDefaultData'   => { 'content' => 0xffff },
                             'SpiEbMaxLength'   => { 'content' => $numberEbLength_s },
                             'SpiTransferStart' => { 'content' => 'MSB' }
    );

    # Create channel list for job connection
    my %ecucSpiChannelList_h = (
      'SpiChannelList__KEY'  => { content => $nameJob_s . "_ChList" },
      'SpiChannelIndex'      => { content => 0 },
      'SpiChannelAssignment' => {
        'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver" . $nameVariant_s . "/" . $nameCha_s
      },

    );

    # Create job data
    my %ecucSpiJobData_h = (
                             'SpiJob__KEY'         => { 'content' => $nameJob_s },
                             'SpiJobPriority'      => { 'content' => $templateSpiCommand_ph->{$nameSpiCmd_s}{'Prio'} },
                             'SpiRbJobTrsmMod'     => { 'content' => "SINGLE" },
                             'SpiDeviceAssignment' => {
                                            'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver"
                                              . $nameVariant_s . "/"
                                              . $nameConnector_s
                             },
                             'SpiChannelList' => [ \%ecucSpiChannelList_h ]
    );

    # Prepare hash for job assignment list
    my %ecucSpiJobConnection_h =
      (   'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver"
        . $nameVariant_s . "/"
        . $nameJob_s );

    # Create job assignment list for sequence connection

    #Create sequence data
    my %eucSpiSeqData_h = (
                            'SpiSequence__KEY'         => { 'content' => $nameSeq_s },
                            'SpiInterruptibleSequence' => { 'content' => 'true' },
                            'SpiJobAssignment'         => [ \%ecucSpiJobConnection_h ]
    );

    # Add Spi call back functions
    if (    ( $nameSpiCmd_s eq "ReadDia" )
         || ( $nameSpiCmd_s eq "MonWrStatconBug" ) )
    {
      $eucSpiSeqData_h{'SpiSeqEndNotification'} = { 'content' => 'rba_IoExt' . $nameSeq_s . '_SpiCallBack' };
    }

    push( @ecucSpiSeqData_a, \%eucSpiSeqData_h );
    push( @ecucSpiJobData_a, \%ecucSpiJobData_h );
    push( @ecucSpiChaData_a, \%ecucSpiChaData_h );
  }
  return ( \%ecucSpiExternalDevice_h, \@ecucSpiSeqData_a, \@ecucSpiJobData_a, \@ecucSpiChaData_a );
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

  # Create a hash from the input array
  foreach my $ecucArrayInstance_ph ( @{$ecucArray_pa} )
  {
    if ( !exists( $ecucArrayInstance_ph->{$nameKeyItem_s} ) )
    {
      conf_process::Exit("ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not exist!");
    }
    my $ecucKeyItem_ph = $ecucArrayInstance_ph->{$nameKeyItem_s};
    if ( !exists( $ecucKeyItem_ph->{'content'} ) )
    {
      conf_process::Exit(
              "ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not have content data!");
    }
    my $ecucKey_s = $ecucKeyItem_ph->{'content'};
    if ( exists( $result_h{$ecucKey_s} ) )
    {
      conf_process::Exit(
                 "ERROR ($nameAction_s): The item \"$ecucKey_s\" is contained more than once inside \"$nameArray_s\"!");
    }
    $result_h{$ecucKey_s} = $ecucArrayInstance_ph;
  }
  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the individual ID from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
#
# Example:
# Input:   "IoExtL9959_ConfigSet_4cyl"
# Returns: "_4cyl"
#
# Input:   "IoExtL9959_ConfigSet"
# Returns: ""
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
  my $nameAction_s           = $_[0];
  my $postBuildDataSetName_s = $_[1];

  # Store supplied information
  my $nameVariant_s;

  if ($postBuildDataSetName_s =~ /^rba_IoExtL9959_ConfigSet$/)
  {
      $nameVariant_s = "";
  }
  elsif ($postBuildDataSetName_s =~ /^rba_IoExtL9959_ConfigSet(_.+)$/)
  {
      $nameVariant_s = $1;
  }
  else
  {
      conf_process::Exit("ERROR ($nameAction_s): \"$postBuildDataSetName_s\" ".
                           "is not a valid post-build configuration name!\n".
                           "Valid names are: rba_IoExtL9959_ConfigSet or rba_IoExtL9959_ConfigSet_<PostbuildName>.");
  }
  # Return the result
  return $nameVariant_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetSpiData: Converts a boolean parameter value (as stored in the arxml file) into the corresponding numeric value
#
# No parameters:
#----------------------------------------------------------------------------------------------------------------------

sub GetSpiData
{
  my %return_h = (

    #-----------------------------------------------------------------------------------------------
    # MonReadDia - Read device diagnosis for monitoring interfaces
    # Spi command RD_DIA1 0x1000
    #-----------------------------------------------------------------------------------------------
    MonReadDia => {
                    'TxLoc'  => 'ROM',
                    'TxData' => [ 0x1000, 0x0C00 ],
                    'Prio'   => 1
    },

    #-----------------------------------------------------------------------------------------------
    # MonWrStatcon - Write STATCON register for monitoring interfaces
    # Spi command WR_STATCON 0x2C00
    #-----------------------------------------------------------------------------------------------
    MonWrStatcon => {
                         'TxLoc'  => 'RAM',
                         'TxData' => [0x2C00],
                         'Prio'   => 1
    },

    #-----------------------------------------------------------------------------------------------
    # HW Bug MonWrStatcon - Write STATCON register for monitoring interfaces
    # 4x time spi command WR_STATCON 0x2C00
    # 1x time spi command RD_STATCON 0x0C00
    #-----------------------------------------------------------------------------------------------
    MonWrStatconBug => {
                            'TxLoc'  => 'RAM',
                            'TxData' => [0x2C00, 0x2C00, 0x2C00, 0x2C00, 0x0C00 ],
                            'Prio'   => 1
    },

    #-----------------------------------------------------------------------------------------------
    # ReadConfig - Read device configuration register
    # Spi command RD_CONF 0x0800
    #-----------------------------------------------------------------------------------------------
    ReadConf => {
                  'TxLoc'  => 'ROM',
                  'TxData' => [0x0800],
                  'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # ReadDia - Read device diagonsis
    # Spi command RD_DIA1    0x1000
    #             RD_DIA2    0x1800
    #             RD_STATCON 0x0C00
    #-----------------------------------------------------------------------------------------------
    ReadDia => {
                 'TxLoc'  => 'ROM',
                 'TxData' => [ 0x1000, 0x1800, 0x0C00 ],
                 'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # ReadId - Read device Identifier
    # Spi command RD_ID 0x0400
    #-----------------------------------------------------------------------------------------------
    ReadId => {
                'TxLoc'  => 'ROM',
                'TxData' => [0x0400],
                'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # ReadRev - Read device revision
    # Spi command RD_ID 0x0600
    #-----------------------------------------------------------------------------------------------
    ReadRev => {
                 'TxLoc'  => 'ROM',
                 'TxData' => [0x0600],
                 'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # WriteConfig - Write device configuration register
    # Spi command WR_CONFIG 0x2800
    #-----------------------------------------------------------------------------------------------
    WriteConf => {
                   'TxLoc'  => 'RAM',
                   'TxData' => [0x2800],
                   'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # HW Bug WriteConfig - Write device configuration register
    # 4 x time spi command WR_CONFIG 0x2800
    #-----------------------------------------------------------------------------------------------
    WriteConfBug => {
                   'TxLoc'  => 'RAM',
                   'TxData' => [0x2800, 0x2800, 0x2800, 0x2800 ],
                   'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # ToggleConfig - Toggle OLDA bit to reactivate OL diagnosis in active
    # Spi command WR_CONFIG 0x2800
    #             WR_CONFIG 0x2800
    #-----------------------------------------------------------------------------------------------
    TogConf => {
                 'TxLoc'  => 'RAM',
                 'TxData' => [ 0x2800, 0x2800 ],
                 'Prio'   => 1
    },

    #-----------------------------------------------------------------------------------------------
    # HW Bug ToggleConfig - Toggle OLDA bit to reactivate OL diagnosis in active
    # 4 x time spi command WR_CONFIG 0x2800
    # 4 x time spi command WR_CONFIG 0x2800
    #-----------------------------------------------------------------------------------------------
    TogConfBug => {
                    'TxLoc'  => 'RAM',
                    'TxData' => [ 0x2800, 0x2800, 0x2800, 0x2800, 0x2800, 0x2800, 0x2800, 0x2800 ],
                    'Prio'   => 1
    },

    #-----------------------------------------------------------------------------------------------
    # WriteDia - Write device diagnosis registers
    # Spi command WR_DIA1 0x3000
    #             WR_DIA2 0x3800
    #-----------------------------------------------------------------------------------------------
    WriteDia => {
                  'TxLoc'  => 'RAM',
                  'TxData' => [ 0x3000, 0x3800 ],
                  'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # HW BugWriteDia - Write device diagnosis registers
    # 4x time Spi command WR_DIA1 0x3000
    # 4x time Spi command WR_DIA2 0x3800
    #-----------------------------------------------------------------------------------------------
    WriteDiaBug => {
                     'TxLoc'  => 'RAM',
                     'TxData' => [ 0x3000, 0x3000, 0x3000, 0x3000, 0x3800, 0x3800, 0x3800, 0x3800 ],
                     'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # ReadSpecial - Read special registers
    # Spi command RD_SPECIAL 0x0E00
    #-----------------------------------------------------------------------------------------------
    ReadSpec => {
                  'TxLoc'  => 'ROM',
                  'TxData' => [ 0x0E00],
                  'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # WriteSpecial - Write SPECIAL registers
    # Spi command WR_SPECIAL 0x2E00
    #-----------------------------------------------------------------------------------------------
    WriteSpec => {
                  'TxLoc'  => 'RAM',
                  'TxData' => [ 0x2E00 ],
                  'Prio'   => 0
    },

    #-----------------------------------------------------------------------------------------------
    # HW BugWriteSpecial - Write SPECIAL registers
    # 4x time Spi command WR_SPECIAL 0x2E00
    #-----------------------------------------------------------------------------------------------
    WriteSpecBug => {
                     'TxLoc'  => 'RAM',
                     'TxData' => [ 0x2E00, 0x2E00, 0x2E00, 0x2E00],
                     'Prio'   => 0
    }
  );
  return \%return_h;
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

  return sprintf( "#define %-35s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate the name for a signal ID define
#
# Parameters:
# $_[0]: Name of the XML key                         (e.g. 'rba_IoExtNull_SignalPvmt')
# $_[1]: Short name of the signal                    (e.g. 'Cj950')
# $_[2]: ID of the post-build dataset                (e.g. '4Cyl')
#
# Example: rba_IoExtNull_SignalPvmt_Cj950_4Cyl
#----------------------------------------------------------------------------------------------------------------------
sub CreateSymbolicName
{
  my $nameXmlKey_s           = $_[0];
  my $signalShortName_s      = $_[1];
  my $namePostBuildDataSet_s = $_[2];

  return sprintf( "%s_%s_%s", $nameXmlKey_s, $signalShortName_s, $namePostBuildDataSet_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to create the name for a dio signal ID define
#
# Parameters:
# $_[0]: Dio Connector
#
#----------------------------------------------------------------------------------------------------------------------
sub CreateMcuDioId
{
  my $Connector_s = "rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_" . $_[0];
  return $Connector_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to create the name for a pwm signal ID define
#
# Parameters:
# $_[0]: Pwm Connector
#
#----------------------------------------------------------------------------------------------------------------------
sub CreateMcuPwmId
{
  my $Connector_s = "rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_" . $_[0];
  return $Connector_s;
}
#----------------------------------------------------------------------------------------------------------------------
# Subroutine to create the device number for tested flag calculation
#
# Parameters:
# $_[0]: Device number
#
#----------------------------------------------------------------------------------------------------------------------
sub CreateDevNumber
{
  my $Connector_s = "rba_IoExtLib_L9959__DEV";
  my $devNumber   = $_[0];
  return sprintf( "%s_%02d", $Connector_s, $devNumber);
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to create the name for a IoExtLib signal ID define
#
# Parameters:
# $_[0]: Pwm Connector
#
#----------------------------------------------------------------------------------------------------------------------
sub CreateIoExtLibSigId
{
  my $Connector_s = "rba_IoExtLib_Sig_L9959__" . $_[0];
  return $Connector_s;
}
#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
  1;
}
