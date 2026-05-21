#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#

package rba_IoExtSmp480_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to forward configuration data
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{

  # Create initial log entry
  my $nameAction_s = 'rba_IoExtSmp480_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoExtSmp480');

  # Check if configuration is available
  if ( defined $ecuc_ph )
  {
    # Get the ECUC values for this module
    ( my $configSet_ph,
      my $configPreCompile_ph ) = GetConfigSet( $nameAction_s, $ecuc_ph );

    # Check if configuration hash has members
    if ( defined $configSet_ph )
    {
      # Forward data
      ForwardToSpi( $nameAction_s, $configSet_ph );

      ForwardToKeepAlive( $nameAction_s, $configSet_ph );

      conf_process::Log("Forwarding data finished.");
    }
    else
    {
      conf_process::Log("There is no data that needs forwarding.");
    }
  }
  else
  {
    conf_process::Log("Found empty module configuration -> suppressing forwarding");
  }

  # Create final log entry
  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToSpi: Forwards configuration data to the Spi module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToSpi
{
  my $nameAction_s  = $_[0];
  my $configSet_ph     = $_[1];

  # Check if configuration is available
  if ( defined $configSet_ph )
  {
    # Loop over all post-build configurations
    foreach my $nameConfigSet_s ( sort( keys( %{$configSet_ph} ) ) )
    {
      # Get the post-build configuration's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameConfigSet_s );

      # Extract the hash containing the signals
      my $devices_ph = $configSet_ph->{$nameConfigSet_s}{'Devices'};

      # Check if any devices where found in this post-build configuration
      if ( keys( %{$devices_ph} ) > 0 )
      {
        # Prepare SPI forwarding data
        ( my $ecucSpiExternalDevices_pa,
          my $SpiSeqData_pa,
          my $SpiJobData_pa,
          my $SpiChaData_pa ) = PrepareSpiData( $nameAction_s, $devices_ph, $postBuildCfgID_s );

        my %ecucSpiPushData_h = (
          'Spi__KEY'  => { 'content' => 'Spi' },
          'SpiDriver' => {
            'SpiDriver__KEY'    => { 'content' => 'SpiDriver' . $postBuildCfgID_s },
            'SpiSequence'       => [ @{$SpiSeqData_pa} ],
            'SpiJob'            => [ @{$SpiJobData_pa} ],
            'SpiChannel'        => [ @{$SpiChaData_pa} ],
            'SpiExternalDevice' => [ @{$ecucSpiExternalDevices_pa} ],
          }
        );
        conf_process::Push(
          'rba_IoExtSmp480',
          ['Spi'],
          [ \%ecucSpiPushData_h ],
          '/AUTOSAR_Spi/EcucModuleDefs' );

        conf_process::Log("Forwarded SPI configuration for in ConfigSet \"$nameConfigSet_s\"");
      }
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToKeepAlive: Forwards configuration data to rba_IoExtLib for KeepAlive-Feature
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToKeepAlive
{
  my $nameAction_s  = $_[0];
  my $configSet_ph  = $_[1];

  # Check if configuration is available
  if ( defined $configSet_ph )
  {
    # Loop over all post-build configurations
    foreach my $nameConfigSet_s ( sort( keys( %{$configSet_ph} ) ) )
    {
      # Get the post-build configuration's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameConfigSet_s );

      # Extract the hash containing the signals
      my $devices_ph = $configSet_ph->{$nameConfigSet_s}{'Devices'};

      # Check if any devices where found in this post-build configuration
      if ( keys( %{$devices_ph} ) > 0 )
      {
        # Push of keep alive info
        my @pushKeepAliveDeviceList_a  = ();
        foreach my $dev_s ( sort( keys( %{ $devices_ph } ) ) )
        {
          push( @pushKeepAliveDeviceList_a,
                {(
                          FileRef => 'rba_IoExtSmp480_EcucProc.pm',
                          Module  => 'rba_IoExtSmp480',
                          content => CreateMacroNameForDevice( $dev_s ),
                )}
          );
        }

        conf_process::Push(
          'rba_IoExtSmp480',
          ["rba_IoExtLib"],
          {
            'rba_IoExtLib__KEY'      => { 'content' => 'rba_IoExtLib' },
            'rba_IoExtLib_ConfigSet' =>
            [
              {
                'rba_IoExtLib_ConfigSet__KEY' => { 'content' => 'rba_IoExtLib_ConfigSet' . $postBuildCfgID_s },
                'rba_IoExtLib_KeepAlive' =>
                [
                  { 'FileRef'                     => 'rba_IoExtSmp480_EcucProc.pm',
                    'Module'                      => 'rba_IoExtSmp480',
                    'rba_IoExtLib_KeepAlive__KEY' => { 'content' => 'Smp480'},
                    'rba_IoExtLib_IncludeHeader'  => { 'content' => 'rba_IoExtSmp480.h'},
                    'rba_IoExtLib_DevNum'         => \@pushKeepAliveDeviceList_a,
                    'rba_IoExtLib_DrvFunc'        => { 'content' => 'rba_IoExtSmp480_KeepAliveErrorRun'},
                    'rba_IoExtLib_IniFunc'        => { 'content' => 'rba_IoExtSmp480_KeepAliveErrorIni'}
                  }
                ]
              }
            ],
          },
          '/RB/RBA/rba_IoExtLib/EcucModuleDefs'
        );

        conf_process::Log("Forwarded KeepAlive configuration for in ConfigSet \"$nameConfigSet_s\"");
      }
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Called by the configuration framework to allow ECUC processors to forward configuration data
#
# Parameters:
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[1][0]: Path to C source files
# $_[1][1]: Path to C header files
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardDevInfo
{
  # Store supplied information
  my $dirSources_s = $_[1][0];
  my $dirHeaders_s = $_[1][1];
  my $dirScripts_s = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoExtSmp480_ForwardDevInfo';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoExtSmp480');

  # Check if there are configuration values available
  if ( defined $ecuc_ph )
  {
    conf_process::Push(
      'rba_IoExtSmp480',
      ['rba_IoSigObs'],
      {
        'rba_IoSigObs__KEY'   => { 'content' => 'rba_IoSigObs' },
        'rba_IoSigObs_Device' => {
          'rba_IoSigObs_Device__KEY'    => { 'content' => 'SMP480' },
          'rba_IoSigObs_DeviceCompName' => { 'content' => 'rba_IoExtSmp480' },
          'rba_IoSigObs_DeviceDescName' => { 'content' => 'rba_IoExtSmp480_Interface_cst' },
          'rba_IoSigObs_DeviceHeader'   => { 'content' => 'rba_IoExtSmp480.h' },
        },
      },
      '/RB/RBA/rba_IoSigObs/EcucModuleDefs',
    );

    conf_process::Log("Registered rba_IoExtSmp480 as on-board sensor device in rba_IoSigObs.");
  }
  else
  {
    conf_process::Log("Found empty module configuration -> suppressing forwarding");
  }

  conf_process::Log("");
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
  #....................................................................................................................
  # Store supplied information
  my $dirSources_s = $_[1][0];
  my $dirHeaders_s = $_[1][1];
  my $dirScripts_s = $_[2];

  #....................................................................................................................
  # Create initial log entry
  my $nameAction_s = 'rba_IoExtSmp480_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  #....................................................................................................................
  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoExtSmp480');

  #....................................................................................................................
  # get list with unique config-sets
  my $ecucUniqueList_ph = conf_process::GetPbDataSetUniqueList( $ecuc_ph->{rba_IoExtSmp480_ConfigSet} );
  my $ecucReduced_ph    = ShrinkHash($ecuc_ph, "rba_IoExtSmp480_ConfigSet", $ecucUniqueList_ph );

  #....................................................................................................................
  # dump input hash and unique list of data config sets
  my $hashStr_s    = "# ". "-" x 100 ."\n" ;
  $hashStr_s      .= "\$configHash_h{\'" . 'rba_IoExtSmp480' ."\'} =\n";
  my $dump_s      .= Dumper( $ecuc_ph );
  $dump_s          =~ s/\$VAR\d+.* =.* \{/{/;
  $dump_s          =~ s/[ ]*\}\;/\}\;/;
  $hashStr_s      .= $dump_s;
  $hashStr_s      .= "\n\n";

  my $uniqueList_s = "# ". "-" x 100 ."\n" ;
  $uniqueList_s   .= Dumper( $ecucUniqueList_ph );
  $uniqueList_s    =~ s/\$VAR\d+/\$ecucUniqueList_ph/;

  my $hashStrReduced_s    = "# ". "-" x 100 ."\n" ;
  $hashStrReduced_s      .= "\$reducedConfigHash_h{\'" . 'rba_IoExtSmp480' ."\'} =\n";
  my $dumpReduced_s      .= Dumper( $ecucReduced_ph );
  $dumpReduced_s          =~ s/\$VAR\d+.* =.* \{/{/;
  $dumpReduced_s          =~ s/[ ]*\}\;/\}\;/;
  $hashStrReduced_s      .= $dumpReduced_s;
  $hashStrReduced_s      .= "\n\n";

  conf_process::GenerateFile( $dirSources_s."rba_IoExtSmp480_InputHash.txt",
                              $hashStr_s.$uniqueList_s.$hashStrReduced_s );

  #....................................................................................................................
  # Check if there are configuration values available
  my $config_ph;
  if ( defined $ecucReduced_ph )
  {
    # Get the ECUC values for this module
      $config_ph->{'General'} = GetGeneral( $nameAction_s, $ecucReduced_ph );
    ( $config_ph->{'ConfigSet'},
      $config_ph->{'ConfigPreCompile'} ) = GetConfigSet( $nameAction_s, $ecucReduced_ph );
  }

  #....................................................................................................................
  # Invoke the actual generator methods
  GenerateCfgH( $nameAction_s, $dirScripts_s, $dirSources_s, $config_ph );
  GenerateCfgPrvH( $nameAction_s, $dirScripts_s, $dirSources_s, $config_ph );
  GenerateCfgC( $nameAction_s, $dirScripts_s, $dirSources_s, $config_ph );
  GeneratePBcfgH( $nameAction_s, $dirScripts_s, $dirSources_s, $config_ph, $ecucUniqueList_ph );
  GeneratePBcfgC( $nameAction_s, $dirScripts_s, $dirSources_s, $config_ph );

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
  my $nameAction_s         = $_[0];
  my $dirSource_s          = $_[1];
  my $dirDestination_s     = $_[2];
  my $config_ph            = $_[3];
  my $nameTemplateFile_s   = 'rba_IoExtSmp480_Cfg.ht';
  my $nameGenFile_s        = 'rba_IoExtSmp480_Cfg.h';
  my $contentsGenFile_s    = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtSmp480', $dirSource_s . $nameTemplateFile_s );

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # Replace the content of the template with code for a deactivated module
    # 1) Insert the general configuration into template
    my $generalDefines_s = CreateDefine( "RBA_IOEXTSMP480_CFG_MODULE_ACTIVE", 'STD_OFF' );
    $contentsGenFile_s   =~ s/<\/RBA_IOEXTSMP480_GENERAL_CONFIG\/>\n/$generalDefines_s/;

    # 2) Insert the device configuration into template
    my $deviceDefines_s  = '/* no device defines, because component is deactivated */'."\n";
    $contentsGenFile_s   =~ s/<\/RBA_IOEXTSMP480_DEVICE_CONFIG\/>\n/$deviceDefines_s/;

    # 3) Insert the signal configuration into template
    my $signalDefines_s  = '/* no signal defines, because component is deactivated */'."\n";
    $contentsGenFile_s   =~ s/<\/RBA_IOEXTSMP480_SIGNAL_CONFIG\/>\n/$signalDefines_s/;
  }
  else # There is configuration data
  {
    my $generalDefines_s = '';
    my $general_ph       = $config_ph->{'General'};

    # Fill out the RBA_IOEXTSMP480_GENERAL_CONFIG setting
    $generalDefines_s .= CreateDefine( "RBA_IOEXTSMP480_CFG_MODULE_ACTIVE",
                                       'STD_ON' );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT",
                                      (($general_ph->{'rba_IoExtSmp480_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF' ));
    $generalDefines_s .= CreateDefine( "RBA_IOEXTSMP480_CFG_VERSION_INFO_API",
                                      (($general_ph->{'rba_IoExtSmp480_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF' ));

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_GENERAL_CONFIG\/>\n/$generalDefines_s/;

    # Fill out the RBA_IOEXTSMP480_DEVICE_CONFIG setting
    my $deviceDefines_s      = '';
    my $numberOfDevices_s    = 0;
    my $deviceIdxsPreComp_ph = $config_ph->{'ConfigPreCompile'}->{'DeviceIndexesPreCompile'};

    # Check if any devices where found in the post-build configuration
    # Note: An empty list of devices happens when no signals have been found in the configuration.
    #       In that case the forwarding action will not push any configuration to the SPI MCAL!
    if ( keys( %{$deviceIdxsPreComp_ph} ) > 0 )
    {
      # Calculate number of devices (found in all post-build variants)
      $numberOfDevices_s = keys( %{$deviceIdxsPreComp_ph} );

      # Create device index defines
      $deviceDefines_s = "\n" . "// Device indexes\n";

      # Loop over all devices (sorted by there pre-compile device ID)
      foreach my $nameDevice_s ( sort { $deviceIdxsPreComp_ph->{$a}
                                        cmp
                                        $deviceIdxsPreComp_ph->{$b} } keys( %{$deviceIdxsPreComp_ph} ) )
      {
        # Create the define that represents the device
        $deviceDefines_s .= CreateDefine( CreateMacroNameForDevice( $nameDevice_s ), $deviceIdxsPreComp_ph->{$nameDevice_s});
      }
    }
    # Create the define that represents the dummy device
    # Note: The dummy device consumes no ressources! It is just a device ID used for dummy signals in the configuration.
    $deviceDefines_s .= CreateDefine( "RBA_IOEXTSMP480_CFG_SMP480_DUMMY", '255' );
    $deviceDefines_s .= "\n";
    # Create the define for the number of devices (found in all post-build variants)
    # Note: This number covers only real devices. The dummy device must be excluded because there is no configuration
    #       stored in the ROM for the dummy device (it is virtual in every aspect).
    $deviceDefines_s .= CreateDefine( "RBA_IOEXTSMP480_CFG_NUM_DEVICES", $numberOfDevices_s );

    # Insert the device configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_DEVICE_CONFIG\/>\n/$deviceDefines_s/;

    # Fill out the RBA_IOEXTSMP480_SIGNAL_CONFIG setting
    my $signalDefines_s   = '';
    my $numberOfSignals_s = 0;
    my $signalIDs_ph      = $config_ph->{'ConfigPreCompile'}->{'SignalIds'};

    # Calculate number of signals (based on the number of signal IDs)
    $numberOfSignals_s = keys( %{$signalIDs_ph} );

    if ( $numberOfSignals_s > 0 )
    {
      # Create signal IDs for signals
      $signalDefines_s = "\n" . "// Signal IDs\n";

      # Loop over all known signals (sorted by their signal IDs)
      foreach my $nameSignal_s ( sort { $signalIDs_ph->{$a} cmp $signalIDs_ph->{$b} } keys( %{$signalIDs_ph} ) )
      {
        # Create the define that represents the signal's ID
        $signalDefines_s .= CreateDefine( 'rba_IoExtSmp480Conf_rba_IoExtSmp480_SignalObs_' . $nameSignal_s,
                                           sprintf( "0x%02X", $signalIDs_ph->{$nameSignal_s} ) );
      }
      $signalDefines_s .= "\n";
    }
    $signalDefines_s .= CreateDefine( "RBA_IOEXTSMP480_CFG_NUM_SIGNALS", $numberOfSignals_s );

    # Insert the signal configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_SIGNAL_CONFIG\/>\n/$signalDefines_s/;
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgPrvH: Generates the private pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgPrvH
{

  # Store supplied information
  my $nameAction_s          = $_[0];
  my $dirSource_s           = $_[1];
  my $dirDestination_s      = $_[2];
  my $config_ph             = $_[3];
  my $nameTemplateFile_s    = 'rba_IoExtSmp480_Cfg_Prv.ht';
  my $nameGenFile_s         = 'rba_IoExtSmp480_Cfg_Prv.h';
  my $contentsGenFile_s     = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtSmp480', $dirSource_s . $nameTemplateFile_s );

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # generate an empty C-Header
    $contentsGenFile_s = GetEmptyCHeaderTemplate();
    my $includeGuard_s = "RBA_IOEXTSMP480_CFG_PRV_H";
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_HEADER_DEFINE\/>/$includeGuard_s/g;
  }
  else # There is configuration data
  {
    my $configPreCompile_ph = $config_ph->{'ConfigPreCompile'};

    if ( defined $configPreCompile_ph )
    {
      # Fill out the RBA_IOEXTSMP480_CFG_SPI setting
      my $spiSequences_ph       = PrepareSpiSequences();
      my $codeSpiTxBuffersRom_s = "// SPI Tx buffers in ROM\n";
      my $codeSpiTxBuffersRam_s = "// SPI Tx buffers in RAM\n";
      my $codeSpiRxBuffers_s    = "// SPI Rx buffer (always in RAM)\n";
      my $codeSpiChannels_s     = "// Arrays of SPI channels used in all post-build data sets\n";
      my $codeSpiSequences_s    = "// Arrays of SPI sequences used in all post-build data sets\n";

      my $deviceIdxsPreComp_ph  = $configPreCompile_ph->{'DeviceIndexesPreCompile'};

      # Check if any devices where found in the post-build configuration
      # Note: An empty list of devices happens when no signals have been found in the configuration.
      #       In that case the forwarding action will not push any configuration to the SPI MCAL!
      #       Since it would be very confusing if dummy device configuration was generated the generation will be
      #       skipped all together.
      if ( keys( %{$deviceIdxsPreComp_ph} ) > 0 )
      {
        # Loop over all SPI sequences (in alphabetic order of the sequence short names)
        foreach my $nameSpiSequence_s ( sort( keys( %{$spiSequences_ph} ) ) )
        {
          # Loop over all SPI jobs in this sequence (in alphabetic order of the job short names)
          foreach my $spiJob_ph ( sort { $a->{'ShortName'}
                                         cmp
                                         $b->{'ShortName'} } ( @{ $spiSequences_ph->{$nameSpiSequence_s}{'Job list'} }))
          {
            # Loop over all SPI channels in this job (in alphabetic order of the channel short names)
            foreach my $spiChannel_ph ( sort { $a->{'ShortName'}
                                               cmp
                                               $b->{'ShortName'} } ( @{ $spiJob_ph->{'Channel list'} } ) )
            {
              my $nameSpiChannel_s = $spiChannel_ph->{'ShortName'};

              # Get the number of SPI commands per SPI channel
              my $numberLength_s = @{ $spiChannel_ph->{'TxData'} };

              # Generate SPI Tx buffer declarations
              if ( $spiChannel_ph->{'TxLoc'} eq 'ROM' )
              {
                # Generate Tx ROM buffer declaration
                $codeSpiTxBuffersRom_s .= "RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_d"
                                        . $nameSpiChannel_s
                                        . "Tx_acst[" . $numberLength_s . "]);\n";
              }
              else
              {
                # Generate Tx RAM buffer declaration
                foreach my $nameDevice_s ( sort( keys( %{$deviceIdxsPreComp_ph} ) ) )
                {
                  $codeSpiTxBuffersRam_s .= "RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExt"
                                          . $nameDevice_s . "_d"
                                          . $nameSpiChannel_s
                                          . "Tx_ast[" . $numberLength_s . "]);\n";
                }
              }

              # Generate SPI Rx buffer declarations
              foreach my $nameDevice_s ( sort( keys( %{$deviceIdxsPreComp_ph} ) ) )
              {
                $codeSpiRxBuffers_s .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExt"
                                     . $nameDevice_s . "_d"
                                     . $nameSpiChannel_s
                                     . "Rx_ast[" . $numberLength_s . "]);\n";
              }

              # Generate SPI channel array declaration
              if ( $spiChannel_ph->{'TxLoc'} eq 'ROM' )
              {
                $codeSpiChannels_s .= "extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_"
                                    . $nameSpiChannel_s
                                    . "_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];\n";
              }
              else
              {
                $codeSpiChannels_s .= "extern const rba_IoExtSmp480_RamSpiCha_tst rba_IoExtSmp480_"
                                    . $nameSpiChannel_s
                                    . "_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];\n";
              }
            }
          }

          # Generate SPI sequence structure declaration
          $codeSpiSequences_s .= "extern const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_"
                               . $nameSpiSequence_s
                               . "_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];\n";
        }
        $codeSpiTxBuffersRom_s .= "\n";
        $codeSpiTxBuffersRam_s .= "\n";
        $codeSpiRxBuffers_s    .= "\n";
        $codeSpiChannels_s     .= "\n";
        $codeSpiSequences_s    .= "\n";
      }

      # Insert generated declarations into template
      $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_TX_BUFFER_ROM\/>\n/$codeSpiTxBuffersRom_s/;
      $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_TX_BUFFER_RAM\/>\n/$codeSpiTxBuffersRam_s/;
      $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_RX_BUFFER\/>\n/$codeSpiRxBuffers_s/;
      $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_CHANNELS\/>\n/$codeSpiChannels_s/;
      $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_SEQUENCES\/>\n/$codeSpiSequences_s/;
    }
  }
  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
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
  my $nameAction_s          = $_[0];
  my $dirSource_s           = $_[1];
  my $dirDestination_s      = $_[2];
  my $config_ph             = $_[3];
  my $nameTemplateFile_s    = 'rba_IoExtSmp480_Cfg.ct';
  my $nameGenFile_s         = 'rba_IoExtSmp480_Cfg.c';
  my $contentsGenFile_s     = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtSmp480', $dirSource_s . $nameTemplateFile_s );

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # Make sure the generated file is empty
    $contentsGenFile_s = "\n";
  }
  else # There is configuration data
  {
    # Fill out the RBA_IOEXTSMP480_CFG_SPI setting
    my $spiSequences_ph       = PrepareSpiSequences();
    my $codeSpiTxBuffersRom_s = "// SPI Tx buffers in ROM\n";
    my $codeSpiTxBuffersRam_s = "// SPI Tx buffers in RAM\n";
    my $codeSpiRxBuffers_s    = "// SPI Rx buffer (always in RAM)\n";
    my $codeSpiChannels_s     = "// Arrays of SPI channels used in all post-build data sets\n";
    my $codeSpiSequences_s    = "// Arrays of SPI sequences used in all post-build data sets\n";
    my $codeSpiSetupEB_s      = "// Function for setting up the external buffer pointers for every channel\n";

    my $deviceIdxsPreComp_ph  = $config_ph->{'ConfigPreCompile'}->{'DeviceIndexesPreCompile'};

    # Check if any devices where found in the post-build configuration
    # Note: An empty list of devices happens when no signals have been found in the configuration.
    #       In that case the forwarding action will not push any configuration to the SPI MCAL!
    #       Since it would be very confusing if dummy device configuration was generated the generation will be
    #       skipped all together.
    if ( keys( %{$deviceIdxsPreComp_ph} ) > 0 )
    {
      $codeSpiSetupEB_s = "boolean rba_IoExtSmp480_IniSetupEB(uint8 idxDevPreComp_u8)\n"
                        . "{\n"
                        . "    Std_ReturnType retVal_u8 = E_OK;\n";

      # Loop over all SPI sequences (in alphabetic order of the sequence short names)
      foreach my $nameSpiSequence_s ( sort( keys( %{$spiSequences_ph} ) ) )
      {
        # Loop over all SPI jobs in this sequence (in alphabetic order of the job short names)
        foreach my $spiJob_ph ( sort { $a->{'ShortName'}
                                       cmp
                                       $b->{'ShortName'} } ( @{ $spiSequences_ph->{$nameSpiSequence_s}{'Job list'} } ) )
        {
          # Loop over all SPI channels in this job (in alphabetic order of the channel short names)
          foreach my $spiChannel_ph ( sort { $a->{'ShortName'}
                                             cmp
                                             $b->{'ShortName'} } ( @{ $spiJob_ph->{'Channel list'} } ) )
          {
            my $nameSpiChannel_s = $spiChannel_ph->{'ShortName'};

            # Get the number of SPI commands per SPI channel
            my $numberLength_s = @{ $spiChannel_ph->{'TxData'} };

            # Generate SPI Tx buffer
            if ( $spiChannel_ph->{'TxLoc'} eq 'ROM' )
            {
              # Generate Tx ROM buffer array
              $codeSpiTxBuffersRom_s .= "RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_d"
                                        . $nameSpiChannel_s
                                        . "Tx_acst[" . $numberLength_s . "]) = \n"
                                        . "{\n";
              foreach my $SpiTxCmd_s ( @{ $spiChannel_ph->{'TxData'} } )
              {
                $codeSpiTxBuffersRom_s .= "    " . sprintf( "0x%04X", $SpiTxCmd_s ) . ",\n";
              }
              $codeSpiTxBuffersRom_s =~ s/,$//;    # Delete last comma
              $codeSpiTxBuffersRom_s .= "};\n";
            }
            else
            {
              # Generate Tx RAM buffer array for each device
              foreach my $nameDevice_s ( sort( keys( %{$deviceIdxsPreComp_ph} ) ) )
              {
                $codeSpiTxBuffersRam_s .= "RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExt"
                                          . $nameDevice_s . "_d"
                                          . $nameSpiChannel_s
                                          . "Tx_ast[" . $numberLength_s . "]) = \n"
                                          . "{\n";
                foreach my $SpiTxCmd_s ( @{ $spiChannel_ph->{'TxData'} } )
                {
                  $codeSpiTxBuffersRam_s .= "    " . sprintf( "0x%04X", $SpiTxCmd_s ) . ",\n";
                }
                $codeSpiTxBuffersRam_s =~ s/,$//;    # Delete last comma
                $codeSpiTxBuffersRam_s .= "};\n";
              }
            }

            # Generate SPI Rx buffer
            foreach my $nameDevice_s ( sort( keys( %{$deviceIdxsPreComp_ph} ) ) )
            {
              $codeSpiRxBuffers_s .= "RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExt"
                                   . $nameDevice_s . "_d"
                                   . $nameSpiChannel_s
                                   . "Rx_ast[" . $numberLength_s . "]);\n";
            }

            # Generate SPI channel array
            my $nameSpiChannelArray_s = "rba_IoExtSmp480_" . $nameSpiChannel_s . "_acst";

            if ( $spiChannel_ph->{'TxLoc'} eq 'ROM' )
            {
              $codeSpiChannels_s .= "const rba_IoExtSmp480_RomSpiCha_tst "
                                  . $nameSpiChannelArray_s
                                  . "[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =\n";
            }
            else
            {
              $codeSpiChannels_s .= "const rba_IoExtSmp480_RamSpiCha_tst "
                                  . $nameSpiChannelArray_s
                                  . "[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =\n";
            }

            $codeSpiChannels_s .= "{\n";

            foreach my $nameDevice_s ( sort( keys( %{$deviceIdxsPreComp_ph} ) ) )
            {
              # Fill in the channel ID
              $codeSpiChannels_s .= "    {// Channel " . $nameSpiChannel_s . " for " . $nameDevice_s . "\n"
                                  . "        SpiConf_SpiChannel_" . $nameDevice_s . "_" . $nameSpiChannel_s . ",\n";
              # Fill in the pointers to the Rx and Tx buffer for every device
              if ( $spiChannel_ph->{'TxLoc'} eq 'ROM' )
              {
                $codeSpiChannels_s .= "       &rba_IoExtSmp480_d" . $nameSpiChannel_s . "Tx_acst[0],\n";
              }
              else
              {
                $codeSpiChannels_s .= "       &rba_IoExt" . $nameDevice_s . "_d" . $nameSpiChannel_s . "Tx_ast[0],\n";
              }
              $codeSpiChannels_s .= "       &rba_IoExt" . $nameDevice_s . "_d" . $nameSpiChannel_s . "Rx_ast[0],\n";
              # Add the number of 16 bit words (length of this channel)
              $codeSpiChannels_s .= "        " . $numberLength_s . "\n"
                                  . "    },\n";
            }

            # Finish SPI channel array
            $codeSpiChannels_s =~ s/,$//;    # Delete last comma
            $codeSpiChannels_s .= "};\n";

            $codeSpiSetupEB_s .= "    if (E_OK == retVal_u8)\n";
            if ( $spiChannel_ph->{'TxLoc'} eq 'ROM' )
            {
              # Generate function call for seting up the external buffer pointers for this SPI channel
              $codeSpiSetupEB_s .= "    {\n"
                 .  "        retVal_u8 = Spi_SetupEB(".$nameSpiChannelArray_s."[idxDevPreComp_u8].idxChannel_cu16,\n"
                 .  "                                ".$nameSpiChannelArray_s."[idxDevPreComp_u8].dataTx_cpcu16,\n"
                 .  "                                ".$nameSpiChannelArray_s."[idxDevPreComp_u8].dataRx_cpu16,\n"
                 .  "                                ".$nameSpiChannelArray_s."[idxDevPreComp_u8].nrData_u16);\n"
                 .  "    }\n";
            }
            else
            {
              # Generate function call for seting up the external buffer pointers for this SPI channel
              $codeSpiSetupEB_s .= "    {\n"
                 .  "        retVal_u8 = Spi_SetupEB(".$nameSpiChannelArray_s."[idxDevPreComp_u8].idxChannel_cu16,\n"
                 .  "                                ".$nameSpiChannelArray_s."[idxDevPreComp_u8].dataTx_cpu16,\n"
                 .  "                                ".$nameSpiChannelArray_s."[idxDevPreComp_u8].dataRx_cpu16,\n"
                 .  "                                ".$nameSpiChannelArray_s."[idxDevPreComp_u8].nrData_u16);\n"
                 .  "    }\n";
            }
          }
        }

        # Generate SPI sequence structure declaration
        $codeSpiSequences_s .= "const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_"
                             . $nameSpiSequence_s
                             . "_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =\n"
                             . "{\n";
        foreach my $nameDevice_s ( sort( keys( %{$deviceIdxsPreComp_ph} ) ) )
        {
          $codeSpiSequences_s .= "    {// Sequence " . $nameSpiSequence_s . " for " . $nameDevice_s . "\n"
                               . "        SpiConf_SpiSequence_" . $nameDevice_s . "_" . $nameSpiSequence_s . "\n"
                               . "    },\n";
        }
        $codeSpiSequences_s =~ s/,$//;    # Delete last comma
        $codeSpiSequences_s .= "};\n";
      }
      $codeSpiTxBuffersRom_s .= "\n";
      $codeSpiTxBuffersRam_s .= "\n";
      $codeSpiRxBuffers_s    .= "\n";
      $codeSpiChannels_s     .= "\n";
      $codeSpiSequences_s    .= "\n";
      $codeSpiSetupEB_s      .= "    return ((retVal_u8 == E_OK) ? FALSE : TRUE);\n"
                             .  "}\n";
    }

    # Insert generated declarations into template
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_TX_BUFFER_ROM\/>\n/$codeSpiTxBuffersRom_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_TX_BUFFER_RAM\/>\n/$codeSpiTxBuffersRam_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_RX_BUFFER\/>\n/$codeSpiRxBuffers_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_CHANNELS\/>\n/$codeSpiChannels_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_SEQUENCES\/>\n/$codeSpiSequences_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SPI_SETUP_EB\/>\n/$codeSpiSetupEB_s/;
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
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
  my $uniqueList_ph      = $_[4];

  my $nameTemplateFile_s = 'rba_IoExtSmp480_PBcfg.ht';
  my $nameGenFile_s      = 'rba_IoExtSmp480_PBcfg.h';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtSmp480', $dirSource_s . $nameTemplateFile_s );

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # generate an empty C-Header
    $contentsGenFile_s = GetEmptyCHeaderTemplate();
    my $includeGuard_s = "RBA_IOEXTSMP480_PBCFG_H";
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_HEADER_DEFINE\/>/$includeGuard_s/g;
  }
  else # There is configuration data
  {
    my $configSet_ph             = $config_ph->{'ConfigSet'};
    my $codeDataSets_s           = '';
    my $numbOfConfigSetsDefine_s = '';
    my $configSetIndexes_s       = '';
    my $configSetIndexMapping_s  = '';
    my $configSetIndexArV421_s   = '';

    my $postBuildCfgID_s = '';
    my $numbOfConfigSets_s = 0;
    # Fill out the RBA_IOEXTSMP480_CFG_DATA_SETS setting
    foreach my $nameConfigSet_s ( sort( keys( %{$configSet_ph} ) ) )
    {
      # Get the post-build dataset's ID
      $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameConfigSet_s );

      # Check if any signals where found in the configuration
      if ( keys( %{ $config_ph->{'ConfigPreCompile'}->{'SignalIds'} } ) > 0 )
      {
        # Create the extern declaration for the signal configuration of this post-build dataset
        $codeDataSets_s .= "extern const rba_IoExtSmp480_SignalConfig_tst rba_IoExtSmp480_ConfigSet" . $postBuildCfgID_s
                         . "_SignalDescs_acst[];\n";
      }

      # Check if any devices where found in this post-build configuration
      # Note: An empty list of devices happens when no signals have been found in the post-build configuration.
      if ( keys( %{ $configSet_ph->{$nameConfigSet_s}{'Devices'} } ) > 0 )
      {
        # Create the extern declaration for the device configuration of this post-build dataset
        $codeDataSets_s .= "extern const rba_IoExtSmp480_DeviceConfig_tst rba_IoExtSmp480_ConfigSet" . $postBuildCfgID_s
                         . "_DeviceDescs_acst[];\n";
      }

      # Create the extern declaration for this post-build dataset
      my $configSetVarName_s   = "rba_IoExtSmp480_ConfigSet" . $postBuildCfgID_s;
      $configSetIndexArV421_s .= CreateDefine( "rba_IoExtSmp480_Config".$postBuildCfgID_s , $configSetVarName_s );
      $configSetIndexes_s     .= "extern const rba_IoExtSmp480_ConfigType " . $configSetVarName_s . ";\n";

      # create C-defines for duplicate config-sets for mapping  a n d  C-Defines for naming according AUTOSAR V 4.2.1
      if(exists $uniqueList_ph ->{$nameConfigSet_s})
      {
        foreach my $currSubSet_s (@{$uniqueList_ph ->{$nameConfigSet_s}})
        {
          $configSetIndexMapping_s  .= CreateDefine( ${currSubSet_s}, $configSetVarName_s  );
          my $postBuildCfgIDSubSet_s = GetPostBuildConfigSetID( $nameAction_s, ${currSubSet_s} );
          $configSetIndexArV421_s   .= CreateDefine( "rba_IoExtSmp480_Config".$postBuildCfgIDSubSet_s , $configSetVarName_s );
       }
      }

      $codeDataSets_s .= "\n";
      $numbOfConfigSets_s++;
    }

    $numbOfConfigSetsDefine_s .= CreateDefine( "RBA_IOEXTSMP480_NUM_CONFIGSETS", $numbOfConfigSets_s );

    if( $numbOfConfigSets_s > 0 )
    {
      $codeDataSets_s .= "extern const rba_IoExtSmp480_PbConfig_tst rba_IoExtSmp480_PbConfigTable_ast[];\n";
    }
    else
    {
      $configSetIndexes_s     .= "// no config sets\n";
      $configSetIndexArV421_s .= "// no config sets\n";
    }

    if( ( length( $configSetIndexMapping_s ) == 0 ) && ( $numbOfConfigSets_s == 1 ) )
    {
      # special handling if only one config set is present
      my $configSetVarName_s  = "rba_IoExtSmp480_ConfigSet" . $postBuildCfgID_s;
      $configSetIndexArV421_s = CreateDefine( "rba_IoExtSmp480_Config" , $configSetVarName_s );
    }

    if( length( $configSetIndexMapping_s ) == 0 )
    {
      $configSetIndexMapping_s  = "// --> no duplicate config-sets\n";
    }

    # Insert generated declarations into template
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_NUMB_DATA_SETS\/>\n/$numbOfConfigSetsDefine_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_INDEX_MAP_FOR_DUPLICATE_CFGS\/>\n/$configSetIndexMapping_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_INDEX_AUTOSAR_V_4_2_1\/>\n/$configSetIndexArV421_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_DATA_SETS\/>\n/$codeDataSets_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SET_INDEXES\/>\n/$configSetIndexes_s/;
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s.$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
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
  my $nameAction_s         = $_[0];
  my $dirSource_s          = $_[1];
  my $dirDestination_s     = $_[2];
  my $config_ph            = $_[3];

  my $nameTemplateFile_s   = 'rba_IoExtSmp480_PBcfg.ct';
  my $nameGenFile_s        = 'rba_IoExtSmp480_PBcfg.c';
  my $contentsGenFile_s    = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtSmp480', $dirSource_s . $nameTemplateFile_s );

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # Make sure the generated file is empty
    $contentsGenFile_s = "\n";
  }
  else # There is configuration data
  {
    my $configSet_ph         = $config_ph->{'ConfigSet'};
    my $deviceIdxsPreComp_ph = $config_ph->{'ConfigPreCompile'}->{'DeviceIndexesPreCompile'};
    my $signalIDs_ph         = $config_ph->{'ConfigPreCompile'}->{'SignalIds'};
    my $nameSignalArray_s    = '';
    my $nameDeviceArray_s    = 'NULL_PTR';
    my $codeSignalLists_s    = '';
    my $codeDeviceLists_s    = '';
    my $codePBcfg_s          = '';
    my $configSetIndexes_s   = '';

    my $numbOfConfigSets_s = 0;
    # Fill out the sections RBA_IOEXTSMP480_CFG_SIGNAL_LISTS,
    #                       RBA_IOEXTSMP480_CFG_DEVICE_LISTS
    #                       RBA_IOEXTSMP480_CFG_DATA_SETS
    foreach my $nameConfigSet_s ( sort( keys( %{$configSet_ph} ) ) )
    {
      if( $numbOfConfigSets_s == 0 )
      {
        $codePBcfg_s .= "// Array with all configured post build data sets\n"
                      . "const rba_IoExtSmp480_PbConfig_tst rba_IoExtSmp480_PbConfigTable_ast[RBA_IOEXTSMP480_NUM_CONFIGSETS] =\n"
                      . "{\n";
      }
      else
      {
        $codePBcfg_s .= ",\n";
      }

      # Get the post-build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameConfigSet_s );

      # Extract the hash containing the signals
      my $signals_ph = $configSet_ph->{$nameConfigSet_s}{'rba_IoExtSmp480_Signals'};
      # Extract the hash containing the devices
      my $devices_ph = $configSet_ph->{$nameConfigSet_s}{'Devices'};

      # Check if any signals where found in the configuration
      if ( keys( %{$signalIDs_ph} ) == 0 )
      {
        # Replace the name of the signal array with the null pointer and skip the creation of the signal array
        # Note: - This special handling is needed because some compilers have issues with arrays of the size 0!
        #       - rba_IoExtSmp480 fills unused spots in the signal arrays of the different post-build configurations
        #         with dummy signal entries. Therefore the skipping the generation of the signal array
        #         is only necessary if there are no signals at all in the whole configuration!
        $nameSignalArray_s = "NULL_PTR";
      }
      else
      {
        # Build the name of the signal array
        $nameSignalArray_s = "rba_IoExtSmp480_ConfigSet" . $postBuildCfgID_s . "_SignalDescs_acst";

        # Build the C code for the signal array
        $codeSignalLists_s .= "// Array of descriptors for all signals used in data set \"$nameConfigSet_s\"\n"
                            . "const rba_IoExtSmp480_SignalConfig_tst "
                            . $nameSignalArray_s
                            . "[RBA_IOEXTSMP480_CFG_NUM_SIGNALS] =\n"
                            . "{\n";
        # Loop over all known signals (sorted by their signal IDs)
        foreach my $nameSignal_s ( sort { $signalIDs_ph->{$a} cmp $signalIDs_ph->{$b} } keys( %{$signalIDs_ph} ) )
        {
          # Look into the hash of signals for this post-build configuration
          # If the particular signal name can be found in that hash generate the code based on the signal configuration
          if (exists ($signals_ph->{$nameSignal_s}))
          {
            my $signalType_s  = $signals_ph->{$nameSignal_s}->{'rba_IoExtSmp480_PhysUnit'};
            my $nameDevice_s  = $signals_ph->{$nameSignal_s}->{'rba_IoExtSmp480_Connector'};
            my $deviceIdxPb_s = $devices_ph->{$nameDevice_s};

            $codeSignalLists_s .= "    {\n"
                                . "        // Signal " . $nameSignal_s . "\n"
                                . "        " . $signalType_s . ",\n"
                                . "        " . $deviceIdxPb_s . "\n"
                                . "    },\n";
          }
          else # No, just add a dummy signal to fill empty slots in the configuration structures
          {
            $codeSignalLists_s .= "    {\n"
                                . "        // Signal " . $nameSignal_s . "\n"
                                . "        rba_IoSigObs_Temp_e,\n"
                                . "        RBA_IOEXTSMP480_CFG_SMP480_DUMMY\n"
                                . "    },\n";
          }
        }
        $codeSignalLists_s .= "};\n"
                            . "\n";
      }

      # Calculate the number of devices in this post-build configuration
      my $numDevices_s = scalar keys( %{$devices_ph} );

      # Check if any SMP480 devices where found in this post-build configuration
      # Note: An empty list of devices happens when no signals have been found in the configuration.
      #       In that case the forwarding action will not push any configuration to the SPI MCAL!
      #       Since it would be very confusing if dummy device configuration was generated the generation will be
      #       skipped all together.
      if ( $numDevices_s == 0 )
      {
        # Replace the name of the device array with the null pointer and skip the creation of the device array
        # Note: This special handling is needed because some compilers have issues with arrays of the size 0!
        $nameDeviceArray_s = "NULL_PTR";
      }
      else
      {
        # Build the name of the device array
        $nameDeviceArray_s = "rba_IoExtSmp480_ConfigSet" . $postBuildCfgID_s . "_DeviceDescs_acst";

        # Build the C code for the device array
        $codeDeviceLists_s .= "// Array of descriptors for all devices used in data set \"$nameConfigSet_s\"\n"
                            . "const rba_IoExtSmp480_DeviceConfig_tst "
                            . $nameDeviceArray_s
                            . "[" . $numDevices_s . "] =\n"
                            . "{\n";

        # Loop over all devices in this post-build configuration
        foreach my $nameDevice_s ( sort( keys( %{$devices_ph} ) ) )
        {
          $codeDeviceLists_s .= "    {\n"
                              . "        // Device " . $nameDevice_s . "\n"
                              . "        RBA_IOEXTSMP480_CFG_" . $nameDevice_s . "\n"
                              . "    },\n";
        }
        $codeDeviceLists_s .= "};\n"
                            . "\n";
      }

      # Build the C code for the post-build config set
      $codePBcfg_s .= "    {\n"
                    . "        // Configuration for data set \"$nameConfigSet_s\"\n"
                    . "        " . $nameSignalArray_s . ",\n"
                    . "        " . $nameDeviceArray_s . ",\n"
                    . "        " . $numDevices_s
                    . "    \n"
                    . "    }";

      # Build index for the post-build config set
      my $postBuildCfgIdStr_s = ( $postBuildCfgID_s ne "" ) ? substr($postBuildCfgID_s, 1) : "";
      $configSetIndexes_s .= "// ".$postBuildCfgIdStr_s." post-build config set\n"
                           . "const rba_IoExtSmp480_ConfigType rba_IoExtSmp480_ConfigSet"
                           .              $postBuildCfgID_s." = ".$numbOfConfigSets_s.";\n";

      $numbOfConfigSets_s++;
    }

    if( $numbOfConfigSets_s > 0 )
    {
      $codePBcfg_s .= "\n"
                    . "};\n";
    }
    else
    {
      $configSetIndexes_s .= "// no config sets\n";
    }

    # Insert generated declarations into template
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SIGNAL_LISTS\/>\n/$codeSignalLists_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_DEVICE_LISTS\/>\n/$codeDeviceLists_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_DATA_SETS\/>\n/$codePBcfg_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTSMP480_CFG_SET_INDEXES\/>\n/$configSetIndexes_s/;
  }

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

  # Check if ECUC values are available
  if ( !defined($ecuc_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoExtSmp480_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoExtSmp480_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
  }
  $result_h{'rba_IoExtSmp480_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoExtSmp480_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
  }
  $result_h{'rba_IoExtSmp480_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );

  return \%result_h;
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
# GetConfigSet: Checks the validity of the configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
# Returns:
# - Hash containing all configured signals
# - Hash containing pre-compile information extracted from the post-build configurations
#   - the device indexes for arrays in the ROM
#   - the signal IDs for the signals
#   - the maximum number of devices found in one post-build configuration
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigSet
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h;
  my %resultPreCompile_h;

  # Get post-build configuration information from ECUC values
  my $ecucConfig_pa = $ecuc_ph->{'rba_IoExtSmp480_ConfigSet'};

  # Check if at least on post-build configuration is defined
  if ( !defined( $ecucConfig_pa ) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No post-build configuration found in ECU configuration parameters!");
  }

  my %deviceIdxsPreComp_h;
  my %signalIds_h;
  my $maxNumberOfDevicesPerConfigSet_s = 0;

  # Loop over all available post-build configurations (in alphabetic order of their short names)
  foreach my $ecucConfigSet_ph ( sort{ $a->{'rba_IoExtSmp480_ConfigSet__KEY'}{'content'}
                                       cmp
                                       $b->{'rba_IoExtSmp480_ConfigSet__KEY'}{'content'}
                                     } ( @{$ecucConfig_pa} ) )
  {
    my $ecucPbCfg_ShortName_s = $ecucConfigSet_ph->{'rba_IoExtSmp480_ConfigSet__KEY'}{'content'};

    # Setup an empty hash for the post-build indivdual device indexes
    my %deviceIdxsPb_h;

    my %signals_h;
    # Check if this post-build configuration contains any signals
    if ( defined( $ecucConfigSet_ph->{'rba_IoExtSmp480_SignalObs'} ) )
    {
      # Loop over all available signal configurations
      foreach my $ecucSignal_ph ( @{ $ecucConfigSet_ph->{'rba_IoExtSmp480_SignalObs'} } )
      {
        # Extract the mandatory parameters from the signal configuration
        my $ecucSignal_ShortName_s    = $ecucSignal_ph->{'rba_IoExtSmp480_SignalObs__KEY'}{'content'};
        my $ecucSignal_Connector_s    = $ecucSignal_ph->{'rba_IoExtSmp480_Connector'}{'content'};
        my $ecucSignal_PhysUnit_s     = $ecucSignal_ph->{'rba_IoExtSmp480_PhysUnit'}{'content'};
        my $ecucSignal_Quantization_s = $ecucSignal_ph->{'rba_IoExtSmp480_Quantization'}{'content'};

        # ToDo Handling of customer specific name parameter

        # Get the device name. This also verifies the syntax of the connector string.
        my $nameDevice_s = GetDeviceName( $nameAction_s, $ecucSignal_Connector_s );

        # Check the physical unit parameter and convert it into the corresponding enumeration literal.
        # This approach is more convenient as this parameter is later used for code generation.
        if ( $ecucSignal_PhysUnit_s eq "Temp" )
        {
          $ecucSignal_PhysUnit_s = 'rba_IoSigObs_Temp_e'
        }
        elsif ( $ecucSignal_PhysUnit_s eq "Pres" )
        {
          $ecucSignal_PhysUnit_s = 'rba_IoSigObs_Pres_e'
        }
        else
        {
          conf_process::Exit("ERROR ($nameAction_s): " .
                             "The physical unit \"$ecucSignal_PhysUnit_s\" of signal \"$ecucSignal_ShortName_s\" " .
                             "in post-build configuration \"$ecucPbCfg_ShortName_s\" is not supported by SMP480!");
        }

        # Add the signal plus its parameters to the signal hash
        $signals_h{$ecucSignal_ShortName_s} = {
          'rba_IoExtSmp480_Connector'    => $nameDevice_s,
          'rba_IoExtSmp480_PhysUnit'     => $ecucSignal_PhysUnit_s,
          'rba_IoExtSmp480_Quantization' => $ecucSignal_Quantization_s,
        };

        # Calculate the post-build individual device indexes.
        # Note: These indexes are only valid for one post-build configuration. Indexing the devices of one post-build
        #       configuration individually enables the use of RAM arrays just large enough to hold the data for
        #       the post-build configuration with the most devices in it.
        if ( !exists( $deviceIdxsPb_h{$nameDevice_s} ) )
        {
          # Add the device to the post-build individual hash of device indexes and assign the highest possible index.
          # Note: The device index is simply a zero-based consecutive number.
          $deviceIdxsPb_h{$nameDevice_s} = keys(%deviceIdxsPb_h);
        }
      }

      # Calculate the signal IDs
      # Note: These IDs are independent from the post-build configuration (pre-compile).
      foreach my $nameSignal_s ( sort( keys(%signals_h) ) )
      {
        # Note: If a signal is found in multiple post-build configurations it shall always have the same signal ID.
        #       The signal ID is simply a zero-based consecutive number.
        if ( !exists( $signalIds_h{$nameSignal_s} ) )
        {
          # Add the signal to the hash of signal IDs and assign the highest possible signal ID to it.
          $signalIds_h{$nameSignal_s} = keys(%signalIds_h);
        }
      }

      # Calculate the pre-compile device indexes
      # Note: These indexes are independent from the post-build configuration (pre-compile). They will mainly be used
      #       to access post-build independent device information in ROM structures.
      foreach my $nameDevice_s ( sort( keys(%deviceIdxsPb_h) ) )
      {
        # Note: If a device is found in multiple post-build configurations it shall always have the same device index.
        #       The device index is simply a zero-based consecutive number.
        if ( !exists( $deviceIdxsPreComp_h{$nameDevice_s} ) )
        {
          # Add the device to the hash of device indexes and assign the highest possible device index to it.
          $deviceIdxsPreComp_h{$nameDevice_s} = keys(%deviceIdxsPreComp_h);
        }
      }
    }

    # Determine the maximum number of devices in one post-build configuration
    # Get the number of devices in this post-build configuration
    my $numberOfDevices_s = scalar keys(%deviceIdxsPb_h);
    # Check if this post-build configuration contains more devices than any other
    if ( $numberOfDevices_s > $maxNumberOfDevicesPerConfigSet_s )
    {
      $maxNumberOfDevicesPerConfigSet_s = $numberOfDevices_s;
    }

    # Add signals to the result hash.
    $result_h{$ecucPbCfg_ShortName_s}{'rba_IoExtSmp480_Signals'} = \%signals_h;

    # Add the list of devices found in this post-build ConfigSet to the result hash.
    $result_h{$ecucPbCfg_ShortName_s}{'Devices'} = \%deviceIdxsPb_h;
  }

  # Store the post-build independent (pre-compile) information which was extracted from the post-build configurations
  $resultPreCompile_h{'DeviceIndexesPreCompile'}        = \%deviceIdxsPreComp_h;
  $resultPreCompile_h{'SignalIds'}                      = \%signalIds_h;
  $resultPreCompile_h{'MaxNumberOfDevicesPerConfigSet'} = $maxNumberOfDevicesPerConfigSet_s;

  return ( \%result_h, \%resultPreCompile_h );
}

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the individual ID from the post-build configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post-build dataset name [IN]
#
# Example:
# Input:   "IoSigDio_ConfigSet_4cyl"
# Returns: "4cyl"
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
  my $nameAction_s      = $_[0];
  my $nameConfigSet_s   = $_[1];
  my $nameConfigSetID_s = undef;

  if($nameConfigSet_s =~ /^rba_IoExtSmp480_ConfigSet$/)
  {
    $nameConfigSetID_s = '';
  }
  elsif($nameConfigSet_s =~ /^rba_IoExtSmp480_ConfigSet(_.+)$/)
  {
    $nameConfigSetID_s = $1;
  }
  else
  {
  conf_process::Exit("ERROR ($nameAction_s): \"$nameConfigSet_s\" is not a valid post-build configuration name!\n".
                     "       Valid names are: rba_IoExtSmp480_ConfigSet or rba_IoExtSmp480_ConfigSet_<PostbuildName>" );
  }

  return $nameConfigSetID_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceName: Extracts the device name (device type + device index number) from the 'Connector' tag of the signal
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Connector string from the ECU configuration [IN]
#
# Returns the hardware port number
# Example "SMP480_08" -> "SMP480_08"
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceName
{
  my $nameAction_s = $_[0];
  my $connector_s  = $_[1];

  $connector_s =~ /SMP480\_(\d{2})/;

  if ( !defined $1 )
  {
    conf_process::Exit("ERROR ($nameAction_s): " .
                       "Expected a connector string like \"SMP480_01\" but found \"$connector_s\"!" );
  }

  if ( sprintf( "%u", $1 ) < 1 )
  {
    conf_process::Exit("ERROR ($nameAction_s): " .
                       "The device index \"$1\" in connector string \"$connector_s\" is lower than 1!" );
  }

  return ( 'SMP480_' . $1 );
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
# Subroutine to generate MACRO-Name out of device name
#
# Parameters:
# $_[0]: device name
#----------------------------------------------------------------------------------------------------------------------
sub CreateMacroNameForDevice
{
  my $deviceName_s  = $_[0];

  return "RBA_IOEXTSMP480_CFG_".$deviceName_s;
}

#----------------------------------------------------------------------------------------------------------------------
# PrepareSpiData: Prepares the SPI data structures that will be forwarded to the SPI MCAL
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the hash of the devices in the SPI configuration [IN]
# $_[2]: Post-build ConfigSet ID of the container in SPI configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PrepareSpiData
{

  # Store supplied information and declare result hash
  my $nameAction_s     = $_[0];
  my $device_ph        = $_[1];
  my $postBuildCfgID_s = $_[2];

  my $spiSequences_ph = PrepareSpiSequences();

  my @ecucSpiExternalDevices_a = ();
  my @ecucSpiSeqData_a         = ();
  my @ecucSpiJobData_a         = ();
  my @ecucSpiChaData_a         = ();

  # Loop over all devices
  foreach my $nameDevice_s ( sort( keys( %{$device_ph} ) ) )
  {
    # Create external SPI device hash for this device
    my %ecucSpiExternalDevice_h = (
      'SpiExternalDevice__KEY' => { 'content' => $nameDevice_s },
      'SpiDataShiftEdge'       => { 'content' => 'LEADING' },
      'SpiRbDevDelayInact'     => { 'content' => 250 },
      'SpiRbDevDelayLead'      => { 'content' => 50 },
      'SpiRbDevDelayTrail'     => { 'content' => 125 },
      'SpiShiftClockIdleLevel' => { 'content' => 'LOW' }
    );
    push( @ecucSpiExternalDevices_a, \%ecucSpiExternalDevice_h );

    # Create external SPI device hash for the SMP480 dummy SPI device
    # Note: Every SMP480 needs to have a dummy device accompaning it. This dummy device will be used to transmit
    #       a dummy SPI frame after the reset frame on the same SPI bus but with an unused chip select.
    #       This dummy device only exists in the SPI configuration, not in the SMP480 configuration!
    my $nameDeviceDummy_s            = $nameDevice_s . '_Dummy';
    my %ecucSpiExternalDeviceDummy_h = (
      'SpiExternalDevice__KEY' => { 'content' => $nameDeviceDummy_s },
      'SpiBaudrate'            => { 'content' => 500 }, #0.5 MBaud --> 32 Bit-Frame takes at minimum 64us
      'SpiDataShiftEdge'       => { 'content' => 'LEADING' },
      'SpiRbDevDelayInact'     => { 'content' => 0 },
      'SpiRbDevDelayLead'      => { 'content' => 0 },
      'SpiRbDevDelayTrail'     => { 'content' => 0 },
      'SpiShiftClockIdleLevel' => { 'content' => 'LOW' }
    );
    push( @ecucSpiExternalDevices_a, \%ecucSpiExternalDeviceDummy_h );

    # Loop over all SPI sequences (in alphabetic order of the sequence short names)
    foreach my $nameSpiSequence_s ( sort( keys( %{$spiSequences_ph} ) ) )
    {
      my @ecucSpiJobAssignments_a = ();

      # Loop over all SPI jobs in this sequence (in the order they have in the array)
      foreach my $spiJob_ph ( @{ $spiSequences_ph->{$nameSpiSequence_s}{'Job list'} } )
      {
        # The name of this job shall also contain the name of the device
        my $nameSpiJob_s = $nameDevice_s . "_" . $spiJob_ph->{'ShortName'};

        my @ecucSpiChannelLists_a = ();
        my $idxChannel_s          = 0;

        # Loop over all SPI channels in this job (in the order they have in the array)
        foreach my $spiChannel_ph ( @{ $spiJob_ph->{'Channel list'} } )
        {
          # The name of this channel shall also contain the name of the device
          my $nameSpiChannel_s = $nameDevice_s . "_" . $spiChannel_ph->{'ShortName'};

          # Evaluate number of SPI commands per SPI channel
          my $numberEbLength_s = @{ $spiChannel_ph->{'TxData'} };

          # Create SPI channel data
          my %ecucSpiChannelData_h = (
            'SpiChannel__KEY'  => { 'content' => $nameSpiChannel_s },
            'SpiChannelType'   => { 'content' => 'EB' },
            'SpiDataWidth'     => { 'content' => 16 },
            'SpiDefaultData'   => { 'content' => 0xffff },
            'SpiEbMaxLength'   => { 'content' => $numberEbLength_s },
            'SpiTransferStart' => { 'content' => 'MSB' }
          );

          # Create SPI channel list for SPI job connection
          my %ecucSpiChannelList_h = (
            'SpiChannelList__KEY'  => { content => $nameSpiChannel_s . "_ChList" },
            'SpiChannelIndex'      => { content => $idxChannel_s },
            'SpiChannelAssignment' => { content => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver"
                                                  . $postBuildCfgID_s . "/"
                                                  . $nameSpiChannel_s
            },
          );

          $idxChannel_s++;

          push( @ecucSpiChannelLists_a, \%ecucSpiChannelList_h );
          push( @ecucSpiChaData_a,      \%ecucSpiChannelData_h );
        }

        # Prepare the device name for the SPI device assignment reference path
        my $nameSpiJobDevice_s = '';
        if ( $spiJob_ph->{'Use dummy device'} eq 'True' )
        {
          $nameSpiJobDevice_s .= $nameDeviceDummy_s;
        }
        else
        {
          $nameSpiJobDevice_s .= $nameDevice_s;
        }

        # Create SPI job data
        my %ecucSpiJobData_h = (
          'SpiJob__KEY'         => { 'content' => $nameSpiJob_s },
          'SpiJobPriority'      => { 'content' => $spiJob_ph->{'Priority'} },
          'SpiRbJobTrsmMod'     => { 'content' => $spiJob_ph->{'Transmission mode'} },
          'SpiDeviceAssignment' => { 'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver"
                                                 . $postBuildCfgID_s . "/"
                                                 . $nameSpiJobDevice_s
          },
          'SpiChannelList' => [@ecucSpiChannelLists_a]
        );

        # Prepare hash for SPI job assignment list
        my %ecucSpiJobAssignment_h = ( 'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/Spi/SpiDriver"
                                                   . $postBuildCfgID_s . "/"
                                                   . $nameSpiJob_s );

        push( @ecucSpiJobAssignments_a, \%ecucSpiJobAssignment_h );
        push( @ecucSpiJobData_a,        \%ecucSpiJobData_h );
      }

      # Create SPI sequence data
      my %eucSpiSeqData_h = (
        'SpiSequence__KEY'         => { 'content' => $nameDevice_s . "_" . $nameSpiSequence_s },
        'SpiInterruptibleSequence' => { 'content' => $spiSequences_ph->{$nameSpiSequence_s}{'Interruptable sequence'} },
      # 'SpiSeqEndNotification' is unnecessary for the SMP480
        'SpiJobAssignment'         => [@ecucSpiJobAssignments_a]
      );

      push( @ecucSpiSeqData_a, \%eucSpiSeqData_h );
    }
  }

  return ( \@ecucSpiExternalDevices_a, \@ecucSpiSeqData_a, \@ecucSpiJobData_a, \@ecucSpiChaData_a );
}

#----------------------------------------------------------------------------------------------------------------------
# PrepareSpiSequences: Creates a list of configuration data for all SPI commands
#
# Parameters: none
#
# Returns:
# - Hash containing configuration data for every SPI command
#----------------------------------------------------------------------------------------------------------------------
sub PrepareSpiSequences
{

  # Variables for every part of the SPI commands (see SMP480 datasheet for details)
  # Variables for the first 16 bit word of the 32 bit SPI command
  my $ExtChipAddr_s                = ( 0x2   << 14 ); # Extended Chip Address
  my $C2C0Bits_s                   = ( 0x5   << 11 ); # C2-C0 bits
  my $ReadFlag_s                   = ( 0x0   << 10 ); # Read Write Flag
  my $WriteFlag_s                  = ( 0x1   << 10 ); # Read Write Flag
  my $ReadDevIdAndRev_s            = ( 0x0   << 6 );  # A3-A0 bits encoding the register
  my $ReadStatusReg_s              = ( 0xF   << 6 );  # A3-A0 bits encoding the register
  my $WriteStatusReg_s             = ( 0xF   << 6 );  # A3-A0 bits encoding the register
  my $WriteIndex1Reg_s             = ( 0x3   << 6 );  # A3-A0 bits encoding the register
  my $WriteIndex1Val_s             = ( 0x5   << 6 );  # A3-A0 bits encoding the register
  my $DataLengthCode_s             = ( 0x0   << 4 );  # Data Length Code
  my $ZeroData1_s                  = ( 0x0   << 4 );  # Data bytes all zero (highest nibble only)
  my $WriteIndex1RegResetH_s       = ( 0x0   << 0 );  # Data bytes for SPI command WRITE_INDEX1_REG (highest nibble)
  my $WriteIndex1RegIntBufErrH_s   = ( 0x0   << 0 );  # Data bytes for SPI command WRITE_INDEX1_REG (highest nibble)
  my $WriteIndex1RegPressDataH_s   = ( 0x0   << 0 );  # Data bytes for SPI command WRITE_INDEX1_REG (highest nibble)
  my $WriteIndex1RegTempDataH_s    = ( 0x0   << 0 );  # Data bytes for SPI command WRITE_INDEX1_REG (highest nibble)
  my $WriteIndex1ValResetH_s       = ( 0xA   << 0 );  # Data bytes for SPI command WRITE_INDEX1_VAL (highest nibble)
  my $WriteIndex1ValIntBufErrH_s   = ( 0x0   << 0 );  # Data bytes for SPI command WRITE_INDEX1_VAL (highest nibble)
  # Variables for the second 16 bit word of the 32 bit SPI command
  my $ZeroData2_s                  = ( 0x0   << 4 );  # Data bytes all zero (lower 12 bits only)
  my $WriteIndex1RegResetL_s       = ( 0x02F << 4 );  # Data bytes for SPI command WRITE_INDEX1_REG (lower 12 bits)
  my $WriteIndex1RegIntBufErrL_s   = ( 0x010 << 4 );  # Data bytes for SPI command WRITE_INDEX1_REG (lower 12 bits)
  my $WriteIndex1RegPressDataL_s   = ( 0xE10 << 4 );  # Data bytes for SPI command WRITE_INDEX1_REG (lower 12 bits)
  my $WriteIndex1RegTempDataL_s    = ( 0xE11 << 4 );  # Data bytes for SPI command WRITE_INDEX1_REG (lower 12 bits)
  my $WriteIndex1ValResetL_s       = ( 0xD0A << 4 );  # Data bytes for SPI command WRITE_INDEX1_VAL (lower 12 bits)
  my $WriteIndex1ValIntBufErrL_s   = ( 0x088 << 4 );  # Data bytes for SPI command WRITE_INDEX1_VAL (lower 12 bits)
  my $ReadDevIdAndRevCrc_s         = ( 0xD   << 0 );  # CRC checksum for SPI command READ_DEVICE_ID_and_REV
  my $ReadPressDataCrc_s           = ( 0xD   << 0 );  # CRC checksum for SPI command WRITE_INDEX1_REG
  my $ReadTempDataCrc_s            = ( 0xE   << 0 );  # CRC checksum for SPI command WRITE_INDEX1_REG
  my $ReadStatusRegCrc_s           = ( 0xE   << 0 );  # CRC checksum for SPI command READ_STATUS_REG
  my $WriteStatusRegCrc_s          = ( 0x0   << 0 );  # CRC checksum for SPI command WRITE_STATUS_REG
  my $WriteIndex1RegResetCrc_s     = ( 0x5   << 0 );  # CRC checksum for SPI command WRITE_INDEX1_REG
  my $WriteIndex1RegIntBufErrCrc_s = ( 0x8   << 0 );  # CRC checksum for SPI command WRITE_INDEX1_REG
  my $WriteIndex1ValResetCrc_s     = ( 0xF   << 0 );  # CRC checksum for SPI command WRITE_INDEX1_VAL
  my $WriteIndex1ValIntBufErrCrc_s = ( 0x7   << 0 );  # CRC checksum for SPI command WRITE_INDEX1_VAL

  my %return_h = (

    #-----------------------------------------------------------------------------------------------
    # Read device identifier and revision number
    # SPI command READ_DEVICE_ID_and_REV
    #-----------------------------------------------------------------------------------------------
    ReadDevId => { # Sequence
      'Interruptable sequence' => "True",
      'Job list'               => [
        {
          'ShortName'         => 'ReadDevId_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            {
              'ShortName' => 'ReadDevId_cha',
              'TxLoc'     => 'RAM', # located in RAM for reusing the sequence for test-purposes
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $ReadFlag_s
                  | $ReadDevIdAndRev_s
                  | $DataLengthCode_s
                  | $ZeroData1_s
                ),
                ( $ZeroData2_s | $ReadDevIdAndRevCrc_s )
              ]
            }
          ]
        }
      ]
    },

    #-----------------------------------------------------------------------------------------------
    # Read sensor data (pressure and temperature)
    # SPI commands READ_PRESS_DATA and READ_TEMP_DATA
    #-----------------------------------------------------------------------------------------------
    ReadSensorData => { # Sequence
      'Interruptable sequence' => "False",    # This SPI sequence must not be interrupted! Retrieving the sensor values
                                              # via this four job sequence is a workaround by itself.
                                              # No one knows whether interruptions could lead to new problems.
      'Job list'               => [
        { # First job for retrieving pressure data
          'ShortName'         => 'ReadPresDataPre_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            {
              'ShortName' => 'ReadPresDataPre_cha',
              'TxLoc'     => 'ROM',
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $WriteFlag_s
                  | $WriteIndex1Reg_s
                  | $DataLengthCode_s
                  | $WriteIndex1RegPressDataH_s
                ),
                ( $WriteIndex1RegPressDataL_s | $ReadPressDataCrc_s )
              ]
            }
          ]
        },
        { # Second job for retrieving pressure data
          # A second job is necessary so that the chip select line is reset between the two jobs.
          # Otherwise the SMP480 would not recognize the second command (channel).
          'ShortName'         => 'ReadPresData_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            {
              'ShortName' => 'ReadPresData_cha',
              'TxLoc'     => 'ROM',
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $WriteFlag_s
                  | $WriteIndex1Reg_s
                  | $DataLengthCode_s
                  | $WriteIndex1RegPressDataH_s
                ),
                ( $WriteIndex1RegPressDataL_s | $ReadPressDataCrc_s )
              ]
            }
          ]
        },
        { # First job for retrieving temperature data
          'ShortName'         => 'ReadTempDataPre_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            {
              'ShortName' => 'ReadTempDataPre_cha',
              'TxLoc'     => 'ROM',
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $WriteFlag_s
                  | $WriteIndex1Reg_s
                  | $DataLengthCode_s
                  | $WriteIndex1RegTempDataH_s
                ),
                ( $WriteIndex1RegTempDataL_s | $ReadTempDataCrc_s )
              ]
            }
          ]
        },
        { # Second job for retrieving temperature data
          # A second job is necessary so that the chip select line is reset between the two jobs.
          # Otherwise the SMP480 would not recognize the second command (channel).
          'ShortName'         => 'ReadTempData_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            {
              'ShortName' => 'ReadTempData_cha',
              'TxLoc'     => 'ROM',
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $WriteFlag_s
                  | $WriteIndex1Reg_s
                  | $DataLengthCode_s
                  | $WriteIndex1RegTempDataH_s
                ),
                ( $WriteIndex1RegTempDataL_s | $ReadTempDataCrc_s )
              ]
            }
          ]
        }
      ]
    },

    #-----------------------------------------------------------------------------------------------
    # Read status register
    # SPI command READ_STATUS_REG
    #-----------------------------------------------------------------------------------------------
    ReadStatReg => { # Sequence
      'Interruptable sequence' => "True",
      'Job list'               => [
        {
          'ShortName'         => 'ReadStatReg_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            {
              'ShortName' => 'ReadStatReg_cha',
              'TxLoc'     => 'ROM',
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $ReadFlag_s
                  | $ReadStatusReg_s
                  | $DataLengthCode_s
                  | $ZeroData1_s
                ),
                ( $ZeroData2_s | $ReadStatusRegCrc_s )
              ]
            }
          ]
        }
      ]
    },

    #-----------------------------------------------------------------------------------------------
    # Write status register
    # SPI command WRITE_STATUS_REG
    #-----------------------------------------------------------------------------------------------
    WriteStatReg => { # Sequence
      'Interruptable sequence' => "True",
      'Job list'               => [
        {
          'ShortName'         => 'WriteStatReg_job',
          'Priority'          => 0,
          'Use dummy device'  => "False",
          'Transmission mode' => "CONTINUOUS",
          'Channel list'      => [
            {
              'ShortName' => 'WriteStatReg_cha',
              'TxLoc'     => 'ROM',
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $WriteFlag_s
                  | $WriteStatusReg_s
                  | $DataLengthCode_s
                  | $ZeroData1_s
                ),
                ( $ZeroData2_s | $WriteStatusRegCrc_s )
              ]
            }
          ]
        }
      ]
    },

    #-----------------------------------------------------------------------------------------------
    # Reset the SMP480
    # SPI commands WRITE_INDEX1_REG, WRITE_INDEX1_VAL and READ_DEVICE_ID_and_REV
    #-----------------------------------------------------------------------------------------------
    Reset => { # Sequence
      'Interruptable sequence' => "False",    # This SPI sequence must not be interrupted! Otherwise the dummy
                                              # job at the end of the reset sequence cannot ensure 'silence'
                                              # on the SPI...
      'Job list'               => [
        {
          'ShortName'         => 'Reset1_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            { # SPI command WRITE_INDEX1_REG that sets the memory address in register Index_1
              'ShortName' => 'ResetCmd1_cha',
              'TxLoc'     => 'ROM',
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $WriteFlag_s
                  | $WriteIndex1Reg_s
                  | $DataLengthCode_s
                  | $WriteIndex1RegResetH_s
                ),
                ( $WriteIndex1RegResetL_s | $WriteIndex1RegResetCrc_s )
              ]
            }
          ]
        },
        {
          'ShortName'         => 'Reset2_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            { # SPI command WRITE_INDEX1_VAL that sets the value of the memory address in register Index_1
              'ShortName' => 'ResetCmd2_cha',
              'TxLoc'     => 'ROM',
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $WriteFlag_s
                  | $WriteIndex1Val_s
                  | $DataLengthCode_s
                  | $WriteIndex1ValResetH_s
                ),
                ( $WriteIndex1ValResetL_s | $WriteIndex1ValResetCrc_s )
              ]
            }
          ]
        },
        { # Reset job for dummy SMP480 device
          # Note: This job only has to make sure that no SPI communication happens within the first 64 µs after
          #       the end of the second reset command in the previous job!
          #       It does simply query the device ID and revision number of the dummy SMP480 device.
          #       This dummy command is the unfortunate consequence of the required 64 µs of 'silence' on the
          #       SPI bus after a reset. Otherwise the freshly resetted SMP480 could go nuts.
          'ShortName'         => 'ResetDummy_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "True",
          'Channel list'      => [
            {
              'ShortName' => 'ResetCmd3_cha',
              'TxLoc'     => 'ROM',
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $ReadFlag_s
                  | $ReadDevIdAndRev_s
                  | $DataLengthCode_s
                  | $ZeroData1_s
                ),
                ( $ZeroData2_s | $ReadDevIdAndRevCrc_s )
              ]
            }
          ]
        }
      ]
    },
    #-----------------------------------------------------------------------------------------------
    # Suppress the display of the Internal Bus Error in the SMP480's status register and DIAG bits
    # SPI commands WRITE_INDEX1_REG and WRITE_INDEX1_VAL
    #-----------------------------------------------------------------------------------------------
    SupIntBusErr => { # Sequence
      'Interruptable sequence' => "False",    # This SPI sequence shall not be interrupted! Suppressing the display
                                              # of the Internal Bus Error via writing the internal values of the SMP480
                                              # is a workaround by itself. No one knows whether interruptions could
                                              # lead to new problems.
      'Job list'               => [
        {
          'ShortName'         => 'SupIntBusErr1_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            { # SPI command WRITE_INDEX1_REG that sets the memory address in register Index_1
              'ShortName' => 'SupIntBusErrCmd1_cha',
              'TxLoc'     => 'RAM', # located in RAM for reusing the sequence for test-purposes
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $WriteFlag_s
                  | $WriteIndex1Reg_s
                  | $DataLengthCode_s
                  | $WriteIndex1RegIntBufErrH_s
                ),
                ( $WriteIndex1RegIntBufErrL_s | $WriteIndex1RegIntBufErrCrc_s )
              ]
            }
          ]
        },
        {
          'ShortName'         => 'SupIntBusErr2_job',
          'Priority'          => 0,
          'Transmission mode' => "CONTINUOUS",
          'Use dummy device'  => "False",
          'Channel list'      => [
            { # SPI command WRITE_INDEX1_VAL that sets the value of the memory address in register Index_1
              'ShortName' => 'SupIntBusErrCmd2_cha',
              'TxLoc'     => 'RAM', # located in RAM for reusing the sequence for test-purposes
              'TxData'    => [
                (
                    $ExtChipAddr_s
                  | $C2C0Bits_s
                  | $WriteFlag_s
                  | $WriteIndex1Val_s
                  | $DataLengthCode_s
                  | $WriteIndex1ValIntBufErrH_s
                ),
                ( $WriteIndex1ValIntBufErrL_s | $WriteIndex1ValIntBufErrCrc_s )
              ]
            }
          ]
        }


      ]
    }
  );

  return \%return_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetEmptyCHeaderTemplate: returns a template of an empty C-Header-File
#
# Parameters: none
#
# Returns:
# - template of an empty C-Header-File
#----------------------------------------------------------------------------------------------------------------------
sub GetEmptyCHeaderTemplate
{
    #-----------------------------------------------------------------------------------------------------------------
    # template for empty C-Header-File
    my $templEmptyHeaderFile_s = <<TEMPLATE_EMPTY_H_FILE
/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */

#ifndef </RBA_IOEXTSMP480_HEADER_DEFINE/>
#define </RBA_IOEXTSMP480_HEADER_DEFINE/>

/* no C-Code inside this header, because COMP rba_IoExtSmp480 is not configured */

#endif

/*
 **********************************************************************************************************************
 * End of header file:
 **********************************************************************************************************************
 */

TEMPLATE_EMPTY_H_FILE
;

    return $templEmptyHeaderFile_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}
