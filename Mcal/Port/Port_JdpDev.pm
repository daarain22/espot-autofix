#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************

package Port_JdpDev;
use strict;
use warnings;
use conf_process;
use Data::Dumper;
$Data::Dumper::Indent = 3;
$Data::Dumper::Sortkeys = 1;

my $debug_s;

my %direction_h =
(
    'PORT_PIN_DIRECTION_IN'         => 'Input',
    'PORT_PIN_DIRECTION_IN_DEFAULT' => 'Input',
    'PORT_PIN_DIRECTION_OUT'        => 'Output',
);

# Port Pin Mode hash
# (NOTE: Intended difference between device families)
# (Note: This section must be in sync with all other JDP_MODE sections)
#        (Needs to be synchronous to Port Pin Mode defines in Port_JdpUc1.h)
my %portPinMode_h =
(
    'PORT_PIN_MODE_OUTPUT_DIO'    =>  0,
    'PORT_PIN_MODE_OUTPUT_ALT1'   =>  1,
    'PORT_PIN_MODE_OUTPUT_ALT2'   =>  2,
    'PORT_PIN_MODE_OUTPUT_ALT3'   =>  3,
    'PORT_PIN_MODE_OUTPUT_ALT4'   =>  4,
    'PORT_PIN_MODE_OUTPUT_ALT5'   =>  5,
    'PORT_PIN_MODE_OUTPUT_ALT6'   =>  6,
    'PORT_PIN_MODE_OUTPUT_ALT7'   =>  7,
    'PORT_PIN_MODE_OUTPUT_ALT8'   =>  8,
    'PORT_PIN_MODE_OUTPUT_ALT9'   =>  9,
    'PORT_PIN_MODE_OUTPUT_ALT10'  => 10,
    'PORT_PIN_MODE_OUTPUT_ALT11'  => 11,
    'PORT_PIN_MODE_OUTPUT_ALT12'  => 12,
    'PORT_PIN_MODE_OUTPUT_ALT13'  => 13,
    'PORT_PIN_MODE_OUTPUT_ALT14'  => 14,
    'PORT_PIN_MODE_OUTPUT_ALT15'  => 15,

    # 'PORT_PIN_MODE_LOOKUP_OUTPUT' => 15,

    'PORT_PIN_MODE_OUTPUT_ADC'    => 16,
    'PORT_PIN_MODE_OUTPUT_ASC'    => 17,
    'PORT_PIN_MODE_OUTPUT_CAN'    => 18,
    'PORT_PIN_MODE_OUTPUT_DIGRF'  => 19,
    'PORT_PIN_MODE_OUTPUT_DSADC'  => 20,
    'PORT_PIN_MODE_OUTPUT_EMM'    => 21,    # Only for JDP
    'PORT_PIN_MODE_OUTPUT_ERAY'   => 22,
    'PORT_PIN_MODE_OUTPUT_ETH'    => 23,
    'PORT_PIN_MODE_OUTPUT_EXTCLK' => 24,
    'PORT_PIN_MODE_OUTPUT_GTM'    => 25,
    'PORT_PIN_MODE_OUTPUT_I2C'    => 26,
    'PORT_PIN_MODE_OUTPUT_MSC'    => 27,
    'PORT_PIN_MODE_OUTPUT_PSI'    => 28,
    'PORT_PIN_MODE_OUTPUT_SCU'    => 29,
    'PORT_PIN_MODE_OUTPUT_SENT'   => 30,
    'PORT_PIN_MODE_OUTPUT_SPI'    => 31,

    # 'PORT_PIN_MODE_MAX_OUTPUT' => 31,

    'PORT_PIN_MODE_INPUT_ADC'     => 32,
    'PORT_PIN_MODE_INPUT_ASC'     => 33,    # Has also to be used for LIN pins
    'PORT_PIN_MODE_INPUT_CAN'     => 34,
    'PORT_PIN_MODE_INPUT_DIGRF'   => 35,
    'PORT_PIN_MODE_INPUT_DIO'     => 36,
    'PORT_PIN_MODE_INPUT_DSADC'   => 37,
    'PORT_PIN_MODE_INPUT_ERAY'    => 38,
    'PORT_PIN_MODE_INPUT_ETH'     => 39,
    'PORT_PIN_MODE_INPUT_GTM'     => 40,
    'PORT_PIN_MODE_INPUT_I2C'     => 41,
    'PORT_PIN_MODE_INPUT_MSC'     => 42,
    'PORT_PIN_MODE_INPUT_PSI'     => 43,
    'PORT_PIN_MODE_INPUT_SCU'     => 44,
    'PORT_PIN_MODE_INPUT_SENT'    => 45,
    'PORT_PIN_MODE_INPUT_SPI'     => 46,
);

# EIRQ Interrupt Request sources for MPC57x
# Mapping of EIRQ to Interrupt Requests
my %EIRQrequestOutput_h =
(
    'EIRQ0'  => '0',
    'EIRQ1'  => '0',
    'EIRQ2'  => '0',
    'EIRQ4'  => '0',
    'EIRQ5'  => '0',

    'EIRQ8'  => '1',
    'EIRQ9'  => '1',
    'EIRQ10' => '1',
    'EIRQ11' => '1',
);

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # Filter path names and make them relative
    my $fname_s = __FILE__;
    conf_process::MakePathRelative($fname_s);
    $fname_s =~ s|\/\/|\/|g;
    return $fname_s;
}

#---------------------------------------------------------------------------------------------------
#
# GetPortBaseAddress
#
#---------------------------------------------------------------------------------------------------
sub GetPortBaseAddress
{
    my $portName_s = shift;
    my $machineBaseAddress_Ph = shift;

    # Lookup Port base address
    my $MSCR_s = $machineBaseAddress_Ph->{$portName_s};
    return $MSCR_s;
}

#---------------------------------------------------------------------------------------------------
#
# GetMscrAddress
#
#---------------------------------------------------------------------------------------------------
sub GetMscrAddress
{
    my $portName_s = shift;
    my $portPin_s = shift;
    my $machineBaseAddress_Ph = shift;

    # Lookup Port base address and add pin number
    my $MSCR_s = $machineBaseAddress_Ph->{$portName_s} + $portPin_s;
    # Apply correction in case of machine type specific deviations (from logic MSCR numbering scheme)
    if ( defined($machineBaseAddress_Ph->{'Deviations'}) && defined($machineBaseAddress_Ph->{'Deviations'}{$portName_s . $portPin_s}) )
    {
        $MSCR_s = $machineBaseAddress_Ph->{'Deviations'}{$portName_s . $portPin_s};
    }
    return $MSCR_s;
}

#---------------------------------------------------------------------------------------------------
#
# Validate
#
#---------------------------------------------------------------------------------------------------
## @fn void Validate($machineSubType_Ps, $signal_Pa, $signal_ignore_Pa, $intSig_Pa, $pbDataSetInfo_Ph, $machineDesc_Ph, \@portPinData_a)
# This routine calculates the SFR register values
#
# @param [IN] Reference to Machine subtype string
# @param [IN] Reference to Signal array
# @param [IN] Reference to Ignored Signal array
# @param [IN] Reference to Port internal signal array
# @param [IN] Reference to Ignored Port internal signal array
# @param [IN] Reference to PostBuild Data Set Info hash
# @param [IN] Reference to Machine Register value hash
# @param [IN] Reference to PortPin data table
sub Validate
{
    my $machineSubType_Ps = shift;          # Machine Subtype string
    my $signal_Pa = shift;                  # Signal array
    my $signal_ignore_Pa = shift;           # Ignored signal array
    my $intSig_Pa = shift;                  # Port internal signal array (e.g. for multiplexer & pre-ini)
    my $intSig_ignore_Pa = shift;           # Ignored Port internal signal array
    my $pbDataSetInfo_Ph = shift;           # PostBuild Data Set hash
    my $machineDesc_Ph = shift;             # Machine Description hash
    my $machineBaseAddress_Ph = shift;      # Machine Port Base Address hash
    my $machineExtIntReq_Ph = shift;        # Machine External Interrupt Request Connection hash
    my $portPinData_Pa = shift;             # Table storing PortPin data needed for runtime API's

    my $pbSignal_Ph;                        # Used to store all hashes of one PB configuration of $signal_Pa
    my $pbIntSig_Ph;                        # Used to store all hashes of one PB configuration of $intSig_Pa
    my $pin_Ph;                             # Pointer to current Pin hash
    my $pb_idx;                             # PB index
    my $direction_s;                        # Pin direction
    my $mode_s;                             # Pin mode
    my $machine_Ph;                         # Pointer to current Pin in Machine description hash
    my $signal_ignore_s;                    # Ignore signal flag
    my $internalSignal_s;                   # Internal signal flag

    my %pinHw_h;                            # Hash of used (Input) Pin resources
    my %machinePins_h;                      # Lookup table HwConnector to PadNr
    my %intReq_h;                           # Hash of used External Request Unit resources
    my %MuxSigReqDblChk_h;                  # Hash to check if MSCR of SIUL Multiplexer Request is unique
                                            # (only one config per MSCR number)

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];  # Parent % Self function name

    # Anonymous sort function, sorting by HwConnector (Port & Pin)
    my $sortByPortPin = sub {
        return ($pbSignal_Ph->{$a}{'PortPinHwConnector'} cmp $pbSignal_Ph->{$b}{'PortPinHwConnector'}) ||
               ($pbSignal_Ph->{$a}{'PortPinShortName'} cmp $pbSignal_Ph->{$b}{'PortPinShortName'});
    };

    # Build "HwConnector to PadNr" lookup hash
    foreach my $padNr (keys %$machineDesc_Ph)
    {
        $machinePins_h{$machineDesc_Ph->{$padNr}{'HwConnector'}} = $padNr;
    }

    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    Port_EcucProc::DebugPrint("BEGIN at", $debug_s, "L2 T0");

    # Loop over all PB configurations
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        #---------------------------------------------------------------------------------------------------------------
        # Process signal requests

        # Get all signals in this PB configuration
        $pbSignal_Ph = \%{$signal_Pa->[$pb_idx]};

        # Empty (Input) pin resource hash
        %pinHw_h = ();

        # Empty interrupt request hash
        %intReq_h = ();

        # Empty SIUL Multiplexer Request hash
        %MuxSigReqDblChk_h = ();

        # Empty ignored Port container hash
        my %portContainer_ignore_h;

        # Loop over all signals (sorted by Port and Pin)
        foreach my $sigName_s (sort $sortByPortPin (keys %$pbSignal_Ph))
        {
            $signal_ignore_s = 0;
            $internalSignal_s = 0;

            # Pointer to Pin Info Hash
            $pin_Ph = $pbSignal_Ph->{$sigName_s};

            #-----------------------------------------------------------------------------------------------------------
            # Parse Container ShortName

            # PortPin Container HwConnector naming convention check
            # (NOTE: Intended difference between device families)
            if ( $pin_Ph->{'PortContainerShortName'} !~ m/^Port_([A-Z])$/ )
            {
                # Skip Port Pins in already ignored containers
                if (defined $portContainer_ignore_h{$pin_Ph->{'PortContainerShortName'}})
                {
                    delete($pbSignal_Ph->{$sigName_s});
                    next;
                }
                # Update Problem array
                my $problemLevel_s = 'ERROR Port #E30';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Illegal Port container ShortName detected!\n" .
                        "#\n" .
                        "#   It must follow the following convention:\n" .
                        # (NOTE: Intended difference between device families)
                        "#      \"Port_X\"    where \"X\" is a character between A and Z\n" .
                        "#\n" .
                        "#   Change container ShortName \"$pin_Ph->{'PortContainerShortName'}\" in\n" .
                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                        "#\n" .
                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                        "#\n",
                    'PbCfgIdx' => $pb_idx,
                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                    'PortPinHwConnector' => "N/A       ",
                    'PortPinShortName' => "N/A"
                );
                push(@Port_EcucProc::problem_a, \%problem_h);
                # Add this Port container to hash of ignored containers
                $portContainer_ignore_h{$pin_Ph->{'PortContainerShortName'}} = 1;

                # Skip this Port pin
                # Add signal to ignored signal hash
                $signal_ignore_Pa->[$pb_idx]{$sigName_s} = $signal_Pa->[$pb_idx]{$sigName_s};
                # Remove signal from signal hash
                delete($pbSignal_Ph->{$sigName_s});
                next;
            }

            #-----------------------------------------------------------------------------------------------------------
            # Parse HW Connector tag

            # PortPin Container HwConnector naming convention check
            # (NOTE: Intended difference between device families)
            if ($pin_Ph->{'PortPinHwConnector'} =~ m/^(?:PORT|NULL)_([A-Z])_(\d{2})$/)
            {
                #-------------------------------------------------------------------------------------------------------
                # Validate HwConnector against PortContainer ShortName

                # Check if HwPort of this PortPin is same as the Port mentioned in the PortContainer ShortName
                # (NOTE: Intended difference between device families)
                $pin_Ph->{'PortContainerShortName'} =~ m/^Port_([A-Z])$/;
                my $PortContainer_Port_s = $1;

                if ($PortContainer_Port_s ne $pin_Ph->{'PortPinHwPortName'})
                {
                    # Update Problem array
                    $signal_ignore_s = 1;
                    my $problemLevel_s = 'ERROR Port #E32';
                    my %problem_h =
                    (
                        'Level' => $problemLevel_s,
                        'Message' => "#\n" .
                            "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                            "#\n" .
                            "#   Illegal HwConnector tag in this PortContainer!\n" .
                            "#\n" .
                            # (NOTE: Intended difference between device families)
                            "#   PortContainer \"$pin_Ph->{'PortContainerShortName'}\" can only contain Pin's connected to this Port (\"PORT_" . $PortContainer_Port_s . "_yy\")!\n" .
                            "#\n" .
                            "#   Remove PortPin container \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                            "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                            "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                            "#\n" .
                            "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                            "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                            "#\n",
                        'PbCfgIdx' => $pb_idx,
                        'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                        'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                        'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                    );
                    push(@Port_EcucProc::problem_a, \%problem_h);
                }

                if (!$signal_ignore_s)
                {
                    #-------------------------------------------------------------------------------------------------------
                    # Validate Port Pin HW availability

                    # if (!defined($machinePins_h{$pin_Ph->{'PortPinHwConnector'}}))
                    # ToDo: Check is only done for HW port availability at the moment
                    if (!exists($machineBaseAddress_Ph->{$pin_Ph->{'PortPinHwPortName'}}))
                    {
                        # PortPinHwConnector not available
                        $signal_ignore_s = 1;
                        # Update Problem array
                        my $problemLevel_s = 'ERROR Port #E33';
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                "#\n" .
                                "#   Port Pin not available on this hardware!\n" .
                                "#     $pin_Ph->{'PortPinHwConnector'} not existent on $$machineSubType_Ps\n" .
                                "#\n" .
                                "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                "#\n" .
                                "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                "#\n",
                            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                        );
                        push(@Port_EcucProc::problem_a, \%problem_h);
                    }
                    else
                    {
                        # # Pointer to BGA Pin in Machine description hash
                        # $machine_Ph = $machineDesc_Ph->{$machinePins_h{$pin_Ph->{'PortPinHwConnector'}}};

                        #---------------------------------------------------------------------------------------------------
                        # Store PortPinHwPortBaseReg

                        # (NOTE: Intended difference between device families)
                        # Store MSCRx register of first pin in Port_X
                        # (Used as Port Base Address for address calculations)
                        my $portPinAddress_s = GetMscrAddress($pin_Ph->{'PortPinHwPortName'}, $pin_Ph->{'PortPinHwPin'}, $machineBaseAddress_Ph);
                        my $calculatedBaseAddress_s = $portPinAddress_s - $pin_Ph->{'PortPinHwPin'};
                        my $portBaseAddress_s = GetPortBaseAddress($pin_Ph->{'PortPinHwPortName'}, $machineBaseAddress_Ph);
                        $pin_Ph->{'PortPinHwPortBaseReg'} = sprintf("SIUL2_PD.MSCR[%u]", $calculatedBaseAddress_s);
                        # Check for Dev4 MSCR deviations
                        # (Note: Does this pin in reality belong to another Port Base Register e.g. X_02 belongs to Port 'X MSCR deviation'
                        #        Only compare the port numbers of these MSCR numbers by a division by 16)
                        if ( int($calculatedBaseAddress_s / 16) != int($portBaseAddress_s / 16) )
                        {
                            $pin_Ph->{'PortPinHwPortName'} .= " MSCR deviation";
                            # Use new virtual HwPort number
                            $pin_Ph->{'PortPinHwPort'} =  128 + int($portPinAddress_s / 16);
                        }

                        #---------------------------------------------------------------------------------------------------
                        # Store PadType

                        # (NOTE: Intended difference between device families)
                        # Not neccessary for JDP as all pads are of same type

                        # #-------------------------------------------------------------------------------------------------
                        # # Validate PortPinDirection

                        # # A first plausibility check of PortPinDirection takes place in PortProcess::GetConfig()
                        $direction_s = $direction_h{$pin_Ph->{'PortPinDirection'}};

                        #---------------------------------------------------------------------------------------------------
                        # Validate PortPinInitialMode and lookup PortPinModeFunction for an Output mode

                        # Extract PortPinIntialMode string from hash
                        my @initialMode_a = keys %{$pin_Ph->{'PortPinInitialMode'}};
                        my $initialMode_s = "@initialMode_a";

                        # Remove potential "DEFAULT" suffix
                        my $tmpInitialMode_s = $initialMode_s;
                        $tmpInitialMode_s =~ s/_DEFAULT//;
                        # Call this Raw InitialMode
                        my $rawInitialMode_s = $tmpInitialMode_s;

                        # Handle PORT_PIN_MODE_INPUT_DIO and PORT_PIN_MODE_OUTPUT_DIO
                        if ($tmpInitialMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_DIO$/)
                        {
                            # Store Multiplexer Value in PortPin Hash
                            $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'MSCR'} = GetMscrAddress($pin_Ph->{'PortPinHwPortName'}, $pin_Ph->{'PortPinHwPin'}, $machineBaseAddress_Ph);
                            $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'SSS'} = 0;
                        }

                        # Handle PORT_PIN_MODE_INPUT_ADC and PORT_PIN_MODE_INPUT_DSADC
                        if ($tmpInitialMode_s =~ m/^PORT_PIN_MODE_INPUT_(ADC|DSADC)$/)
                        {
                            # Store Multiplexer Value in PortPin Hash
                            $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'MSCR'} = GetMscrAddress($pin_Ph->{'PortPinHwPortName'}, $pin_Ph->{'PortPinHwPin'}, $machineBaseAddress_Ph);
                            $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'SSS'} = 0;
                        }

                        # Handle type 3 workaround mode names:
                        #   PORT_PIN_MODE_OUTPUT_{Module}_MSCR{x}_SSS{y} and
                        #   PORT_PIN_MODE_INPUT_{Module}_MSCR{x}_SSS{y}
                        # Remove suffixes MSCRxxx_SSSyyy
                        if ($rawInitialMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_([A-Z0-9]+)_MSCR(\d+)_SSS(\d+)/)
                        {
                            my $direction_s = $1;
                            my $mode_s = $2;
                            my $mscr_s = int $3;
                            my $mscr_sss_s = int $4;
                            # New InitialMode name
                            $tmpInitialMode_s = "PORT_PIN_MODE_${direction_s}_${mode_s}";

                            # Store Multiplexer Value in PortPin Hash
                            $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'MSCR'} = $mscr_s;
                            $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'SSS'} = $mscr_sss_s;
                        }
                        # Handle type 2 workaround mode names:
                        #   PORT_PIN_MODE_OUTPUT_MSCR{x}_SSS{y} and
                        #   PORT_PIN_MODE_INPUT_MSCR{x}_SSS{y}
                        elsif ($rawInitialMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_MSCR(\d+)_SSS(\d+)/)
                        {
                            my $direction_s = $1;
                            my $mscr_s = int $2;
                            my $mscr_sss_s = int $3;
                            if (!$signal_ignore_s)
                            {
                                # Store Multiplexer Value in PortPin Hash
                                $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'MSCR'} = $mscr_s;
                                $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'SSS'} = $mscr_sss_s;
                                if ($rawInitialMode_s =~ m/^PORT_PIN_MODE_OUTPUT_/)
                                {
                                    # New InitialMode name with PORT_PIN_MODE_OUTPUT_ALTx syntax (will be later translated by GetValidModeList())
                                    $tmpInitialMode_s = "PORT_PIN_MODE_OUTPUT_ALT${mscr_sss_s}";
                                    $tmpInitialMode_s = "PORT_PIN_MODE_OUTPUT_DIO" if ($mscr_sss_s == 0);
                                }
                            }
                        }
                        # Handle type 1 workaround mode names with OUTPUT_ALTx suffixes
                        elsif ($rawInitialMode_s =~ m/^PORT_PIN_MODE_OUTPUT_ALT(\d+)$/)
                        {
                            my $mscr_sss_s = int $1;
                            #Store Multiplexer Value in PortPin Hash
                            $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'MSCR'} = GetMscrAddress($pin_Ph->{'PortPinHwPortName'}, $pin_Ph->{'PortPinHwPin'}, $machineBaseAddress_Ph);
                            $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'SSS'} = $mscr_sss_s;
                        }

                        # Rename mode in case workaround modes were used
                        if ($initialMode_s ne $tmpInitialMode_s)
                        {
                            $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s} = $pin_Ph->{'PortPinInitialMode'}{$initialMode_s};
                            delete($pin_Ph->{'PortPinInitialMode'}{$initialMode_s});
                            # Remember renaming
                            $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'RENAMED'} = "$initialMode_s";
                        }

                        # Build list of valid modes for both directions
                        $tmpInitialMode_s =~ /^PORT_PIN_MODE_(INPUT|OUTPUT)/;
                        my $direction_s = ucfirst lc $1;
                        my %modeValid_h;

                        #---------------------------------------------------------------------------------------------------
                        # Check whether PortPinInitialMode tag is missing

                        if ($initialMode_s =~ /^PORT_PIN_MODE_(INPUT|OUTPUT)_([A-Z0-9]+)_DEFAULT$/)
                        {
                            # Update Problem array
                            my $problemLevel_s = 'WARN Port #W20';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   Missing PortPinInitialMode tag in pin configuration!\n" .
                                    "#   Trying to use Default of $initialMode_s!\n" .
                                    "#\n" .
                                    # "#   Available $direction_s modes are:\n" .
                                    # ${$modeValid_h{$direction_s}} .
                                    # "#\n" .
                                    "#   Add PortPinInitialMode to configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                    "#\n" .
                                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                    "#\n",
                                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                            );
                            push(@Port_EcucProc::problem_a, \%problem_h);
                        }

                        # Check InitalMode MSCR against MSCR of HW Pin
                        $pin_Ph->{'PortPinHwPortBaseReg'} =~ m/^(.*)\[(\d+)\]$/;
                        my $pinMscr_s = $2 + $pin_Ph->{'PortPinHwPin'};
                        my $initialModeMscr_s = $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'MSCR'};
                        if ( ($initialModeMscr_s < 512) && ($initialModeMscr_s != $pinMscr_s) )
                        {
                            # New InitalMode Default value
                            my $defaultInitialMode_s = $initialMode_s;
                            $defaultInitialMode_s =~ s/$initialModeMscr_s/$pinMscr_s/;
                            # New MSCR setting
                            $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'MSCR'} = $pinMscr_s;
                            # Update Problem array
                            my $problemLevel_s = 'ERROR Port #E55';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   PortPinInitalMode with wrong MSCR number found!\n" .
                                    "#     $initialMode_s\n" .
                                    "#\n" .
                                    "#   This signals HwConnector is configured via MSCR$pinMscr_s\n" .
                                    "#   Trying to use Default of $defaultInitialMode_s\n" .
                                    "#\n" .
                                    "#   Improve configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                    "#\n" .
                                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                    "#\n",
                                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                            );
                            push(@Port_EcucProc::problem_a, \%problem_h);
                        }

                        # Check if the configured Mode is a depreceated direct Multiplexer setting (ALTx)
                        if ($tmpInitialMode_s =~ m/_ALT(\d+)$/)
                        {
                            # Direct multiplexer setting ALTx is depreceated
                            my $modeString_s = $rawInitialMode_s;
                            # Inform user about translation of ALTx setting
                            $modeString_s = "$rawInitialMode_s (--> $tmpInitialMode_s)" if ($rawInitialMode_s ne $tmpInitialMode_s);

                            # Update Problem array
                            my $problemLevel_s = 'WARN Port #W21';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    # "#   PortPinInitialMode with direct multiplexer setting \"ALTx\" is depreceated!\n" .
                                    # "#     $modeString_s\n" .
                                    # "#\n" .
                                    # "#   Available $direction_s modes are:\n" .
                                    # ${$modeValid_h{$direction_s}} .
                                    # "#\n" .
                                    # $hint_s .
                                    # "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                    "#   Usage of depreceated workaround mode in PortPinInitialMode!\n" .
                                    "#     $initialMode_s\n" .
                                    "#\n" .
                                    "#   For full API support use the following modes:\n" .
                                    "#     PORT_PIN_MODE_INPUT_DIO, PORT_PIN_MODE_INPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                    "#     PORT_PIN_MODE_OUTPUT_DIO, PORT_PIN_MODE_OUTPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                    "#\n" .
                                    "#   Improve configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                    "#\n" .
                                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                    "#\n",
                                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                            );
                            push(@Port_EcucProc::problem_a, \%problem_h);
                        }

                        # Check for valid mode names
                        if ( defined($portPinMode_h{$tmpInitialMode_s}) &&
                             defined($pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'MSCR'}) &&
                             defined($pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'SSS'}) )
                        {
                            # Accept only modes which are defined in %portPinMode_h
                            # and have associated MSCR and SSS values
                        }
                        # ToDo: Remove later
                        elsif ($rawInitialMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_MSCR(\d+)_SSS(\d+)/)
                        {
                            # Depreceated PortPinInitialMode using type 2 workaround mode names
                            # Update Problem array
                            my $problemLevel_s = 'WARN Port #W22';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   Usage of old depreceated workaround mode in PortPinInitialMode!\n" .
                                    "#     $initialMode_s\n" .
                                    "#\n" .
                                    "#   For full API support use the following modes:\n" .
                                    "#     PORT_PIN_MODE_INPUT_DIO, PORT_PIN_MODE_INPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                    "#     PORT_PIN_MODE_OUTPUT_DIO, PORT_PIN_MODE_OUTPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                    "#\n" .
                                    "#   Improve configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                    "#\n" .
                                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                    "#\n",
                                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                            );
                            push(@Port_EcucProc::problem_a, \%problem_h);
                        }
                        else
                        {
                            # Unsupported PortPinInitialMode
                            $signal_ignore_s = 1;
                            # Update Problem array
                            # (Note: This section should be in sync with all other JDP_MODE sections)
                            my $problemLevel_s = "ERROR Port #E50";
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   PortPinInitialMode not supported!\n" .
                                    "#     $initialMode_s\n" .
                                    "#\n" .
                                    "#   Currently available modes are:\n" .
                                    "#     PORT_PIN_MODE_INPUT_DIO, PORT_PIN_MODE_INPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                    "#     PORT_PIN_MODE_OUTPUT_DIO, PORT_PIN_MODE_OUTPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                    "#     where Mode is one of:\n" .
                                    "#     ADC, ASC, CAN, DIGRF, DSADC, EMM, ERAY, ETH,\n" .
                                    "#     EXTCLK, GTM, I2C, MSC, PSI, SCU, SENT, SPI\n" .
                                    "#     (depreceated modes: PORT_PIN_MODE_OUTPUT_ALT{1-15})\n" .
                                    "#\n" .
                                    "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                    "#\n" .
                                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                    "#\n",
                                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                            );
                            push(@Port_EcucProc::problem_a, \%problem_h);
                        }

                        #---------------------------------------------------------------------------------------------------
                        # Validate PortPinModes and lookup PortPinModeFunction for Output modes

                        my %validModes_h;
                        # Get list of all Input and Output modes configured for this signal
                        my @mode_a;
                        push(@mode_a, keys %{$pin_Ph->{'PortPinModes'}{'Input'}}) if (defined($pin_Ph->{'PortPinModes'}{'Input'}));
                        push(@mode_a, keys %{$pin_Ph->{'PortPinModes'}{'Output'}}) if (defined($pin_Ph->{'PortPinModes'}{'Output'}));

                        # Loop over all configured modes
                        foreach my $currentMode_s (@mode_a)
                        {
                            # Get mode direction
                            $currentMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)/;
                            my $tmpDir_s = ucfirst lc $1;

                            # Remove potential "DEFAULT" suffix
                            my $tmpCurrentMode_s = $currentMode_s;
                            $tmpCurrentMode_s =~ s/_DEFAULT//;
                            # Call this Raw CurrentMode
                            my $rawCurrentMode_s = $tmpCurrentMode_s;

                            # Handle PORT_PIN_MODE_INPUT_DIO and PORT_PIN_MODE_OUTPUT_DIO
                            if ($tmpCurrentMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_DIO$/)
                            {
                                # Store Multiplexer Value in PortPin Hash
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s}{'MSCR'} = GetMscrAddress($pin_Ph->{'PortPinHwPortName'}, $pin_Ph->{'PortPinHwPin'}, $machineBaseAddress_Ph);
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s}{'SSS'} = 0;
                            }

                            # Handle PORT_PIN_MODE_INPUT_ADC and PORT_PIN_MODE_INPUT_DSADC
                            if ($tmpCurrentMode_s =~ m/^PORT_PIN_MODE_INPUT_(ADC|DSADC)$/)
                            {
                                # Store Multiplexer Value in PortPin Hash
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s}{'MSCR'} = GetMscrAddress($pin_Ph->{'PortPinHwPortName'}, $pin_Ph->{'PortPinHwPin'}, $machineBaseAddress_Ph);
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s}{'SSS'} = 0;
                            }

                            # Handle type 3 workaround mode names:
                            #   PORT_PIN_MODE_OUTPUT_{Module}_MSCR{x}_SSS{y} and
                            #   PORT_PIN_MODE_INPUT_{Module}_MSCR{x}_SSS{y}
                            # Remove suffixes MSCRxxx_SSSyyy
                            if ($rawCurrentMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_([A-Z0-9]+)_MSCR(\d+)_SSS(\d+)/)
                            {
                                my $direction_s = $1;
                                my $mode_s = $2;
                                my $mscr_s = int $3;
                                my $mscr_sss_s = int $4;
                                # New Mode name
                                $tmpCurrentMode_s = "PORT_PIN_MODE_${direction_s}_${mode_s}";

                                # Store Multiplexer Value in PortPin Hash
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s}{'MSCR'} = $mscr_s;
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s}{'SSS'} = $mscr_sss_s;
                            }
                            # Handle type 2 workaround mode names:
                            #   PORT_PIN_MODE_OUTPUT_MSCR{x}_SSS{y} and
                            #   PORT_PIN_MODE_INPUT_MSCR{x}_SSS{y}
                            elsif ($rawCurrentMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_MSCR(\d+)_SSS(\d+)/)
                            {
                                my $direction_s = $1;
                                my $mscr_s = int $2;
                                my $mscr_sss_s = int $3;
                                # New Mode name
                                if ( ($direction_s =~ m/OUTPUT/) && ($mscr_sss_s != 0) )
                                {
                                    # New Mode name with PORT_PIN_MODE_OUTPUT_ALTx syntax (will be later translated by GetValidModeList())
                                    $tmpCurrentMode_s = "PORT_PIN_MODE_OUTPUT_ALT${mscr_sss_s}";
                                }
                                else
                                {
                                    $tmpCurrentMode_s = "PORT_PIN_MODE_${direction_s}_DIO";
                                }

                                # Store Multiplexer Value in PortPin Hash
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s}{'MSCR'} = $mscr_s;
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s}{'SSS'} = $mscr_sss_s;
                            }
                            # Handle type 1 workaround mode names with OUTPUT_ALTx suffixes
                            elsif ($rawCurrentMode_s =~ m/^PORT_PIN_MODE_OUTPUT_ALT(\d+)$/)
                            {
                                my $mscr_sss_s = int $1;
                                #Store Multiplexer Value in PortPin Hash
                                $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'MSCR'} = GetMscrAddress($pin_Ph->{'PortPinHwPortName'}, $pin_Ph->{'PortPinHwPin'}, $machineBaseAddress_Ph);
                                $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'SSS'} = $mscr_sss_s;
                            }

                            # Rename mode in case workaround mode is used
                            if ( $tmpCurrentMode_s ne $currentMode_s )
                            {
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$tmpCurrentMode_s} = $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s};
                                delete($pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s});
                                # Remember renaming
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$tmpCurrentMode_s}{'RENAMED'} = "$currentMode_s";
                            }


                            # Add valid PortPinMode to hash
                            $validModes_h{$tmpCurrentMode_s}{'Direction'} = $tmpDir_s;

                            # Check mode MSCR against MSCR of HW Pin
                            my $modeMscr_s = $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$tmpCurrentMode_s}{'MSCR'};
                            if ( ($modeMscr_s < 512) && ($modeMscr_s != $pinMscr_s) )
                            {
                                # New Mode Default value
                                my $defaultMode_s = $currentMode_s;
                                $defaultMode_s =~ s/$modeMscr_s/$pinMscr_s/;
                                # New MSCR setting
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$tmpCurrentMode_s}{'MSCR'} = $pinMscr_s;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E56';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   PortPinMode with wrong MSCR number found!\n" .
                                        "#     $currentMode_s\n" .
                                        "#\n" .
                                        "#   This signals HwConnector is configured via MSCR$pinMscr_s\n" .
                                        "#   Trying to use Default of $defaultMode_s\n" .
                                        "#\n" .
                                        "#   Improve configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }

                            # Check if the configured Mode is a depreceated direct Multiplexer setting (ALTx)
                            # (NOTE: Intended difference between device families)
                            if ($rawCurrentMode_s =~ m/_ALT(\d+)$/)
                            {
                                # Direct Multiplexer setting ALTx is depreceated
                                my $modeString_s = $rawCurrentMode_s;
                                # Inform user about translation of ALTx setting
                                $modeString_s = "$rawCurrentMode_s (--> $tmpCurrentMode_s)"  if ($rawCurrentMode_s ne $tmpCurrentMode_s);
                                # # Extra hint to use PortPinRbModeFunction
                                # my $hint_s = "";
                                # $hint_s = "#   Use tag PortPinRbModeFunction to select function of ambiguous Modes!\n" .
                                          # "#\n" if ( ${$modeValid_h{$tmpDir_s}} =~ /,/m);
                                # Update Problem array
                                my $problemLevel_s = 'WARN Port #W22';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Usage of depreceated workaround mode in PortPinMode!\n" .
                                        "#     $rawCurrentMode_s\n" .
                                        "#\n" .
                                        "#   For full API support use the following modes:\n" .
                                        "#     PORT_PIN_MODE_INPUT_DIO, PORT_PIN_MODE_INPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                        "#     PORT_PIN_MODE_OUTPUT_DIO, PORT_PIN_MODE_OUTPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                        "#\n" .
                                        "#   Improve configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }

                            # Check for valid mode names
                            if ( defined($portPinMode_h{$tmpCurrentMode_s}) &&
                                 defined($pin_Ph->{'PortPinModes'}{ucfirst lc $tmpDir_s}{$tmpCurrentMode_s}{'MSCR'}) &&
                                 defined($pin_Ph->{'PortPinModes'}{ucfirst lc $tmpDir_s}{$tmpCurrentMode_s}{'SSS'}) )
                            {
                                # Accept only modes which are defined in %portPinMode_h
                                # and have associated MSCR and SSS values
                            }
                            elsif ($rawCurrentMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_MSCR(\d+)_SSS(\d+)/)
                            {
                                # Depreceated old workaround PortPinMode using type 2 workaround mode names
                                # Update Problem array
                                my $problemLevel_s = 'WARN Port #W31';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Usage of old depreceated workaround mode in PortPinMode!\n" .
                                        "#     $rawCurrentMode_s\n" .
                                        "#\n" .
                                        "#   For full API support use the following modes of this Test SW:\n" .
                                        "#     PORT_PIN_MODE_INPUT_DIO, PORT_PIN_MODE_INPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                        "#     PORT_PIN_MODE_OUTPUT_DIO, PORT_PIN_MODE_OUTPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                        "#\n" .
                                        "#   Improve configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                            else
                            {
                                # Unsupported PortPinMode
                                $signal_ignore_s = 1;
                                # Update Problem array
                                # (Note: This section should be in sync with all other JDP_MODE sections)
                                my $problemLevel_s = "ERROR Port #E37";
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   PortPinMode not supported!\n" .
                                        "#     $rawCurrentMode_s\n" .
                                        "#\n" .
                                        "#   Currently available modes are:\n" .
                                        "#     PORT_PIN_MODE_INPUT_DIO, PORT_PIN_MODE_INPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                        "#     PORT_PIN_MODE_OUTPUT_DIO, PORT_PIN_MODE_OUTPUT_{Mode}_MSCR{x}_SSS{y}\n" .
                                        "#     where Mode is one of:\n" .
                                        "#     ADC, ASC, CAN, DIGRF, DSADC, EMM, ERAY, ETH,\n" .
                                        "#     EXTCLK, GTM, I2C, MSC, PSI, SCU, SENT, SPI\n" .
                                        "#     (depreceated modes: PORT_PIN_MODE_OUTPUT_ALT{1-15})\n" .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                        }

                        #---------------------------------------------------------------------------------------------------
                        # Check whether there is no valid PortPinMode

                        my $initialModeMissing_s = 0;
                        my $multipleModesMissing_s = 0;
                        my $validModeList_s;
                        # Build list of valid PortPinModes in configuration
                        $validModeList_s = "#     " . join("\n#     ", keys %validModes_h) . "\n";
                        if (scalar keys %validModes_h == 0)
                        {
                            $validModeList_s = "#     <no PortPinMode configured>\n";
                            $initialModeMissing_s = 1;
                            # Check whether mode and direction are changeable
                            if ( $pin_Ph->{'PortPinModeChangeable'} ||
                                 $pin_Ph->{'PortPinDirectionChangeable'} )
                            {
                                $multipleModesMissing_s = 1;
                            }
                        }
                        # Valid PortPinMode's are existing
                        else
                        {
                            #-----------------------------------------------------------------------------------------------
                            # Check whether PortPinMode hash contains PortPinInitialMode

                            if ( !grep($tmpInitialMode_s, keys %validModes_h) )
                            {
                                $initialModeMissing_s = 1;
                            }

                            #-----------------------------------------------------------------------------------------------
                            # Check at least two valid modes are configured for mode or direction changeable signals

                            if ( scalar keys %validModes_h <= 1 &&
                                 ( $pin_Ph->{'PortPinDirectionChangeable'} ||
                                   $pin_Ph->{'PortPinModeChangeable'} ) )
                            {
                                $multipleModesMissing_s = 1;
                            }

                            #-----------------------------------------------------------------------------------------------
                            # Evaluating mode functions for valid modes

                            my $directionInput_found_s = 0;
                            my $directionOutput_found_s = 0;
                            foreach my $tmpMode_s (keys %validModes_h)
                            {
                                # Evaluating Multiplexer settings for Output modes
                                if ($validModes_h{$tmpMode_s}{'Direction'} eq "Output")
                                {
                                    $directionOutput_found_s++;
                                }
                                else
                                {
                                    $directionInput_found_s++;
                                }
                            }

                            #-----------------------------------------------------------------------------------------------
                            # Check whether modes are correct for PortPinDirectionChangeable signal

                            if ( $pin_Ph->{'PortPinDirectionChangeable'} &&
                                 !( $directionInput_found_s && $directionOutput_found_s ) )
                            {
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E38';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   PortPinMode must contain an input and an output mode for direction changeable signals!\n" .
                                        "#\n" .
                                        "#   Configured modes:\n" .
                                        $validModeList_s .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }

                            #-----------------------------------------------------------------------------------------------
                            # Check whether modes are correct for PortPinModeChangeable
                            # (but not PortPinDirectionChangeable signal)

                            if ( $pin_Ph->{'PortPinModeChangeable'} &&
                                 !$pin_Ph->{'PortPinDirectionChangeable'} &&
                                 (
                                   ( ($direction_s eq "Input") && ($directionInput_found_s < 2) ) ||
                                   ( ($direction_s eq "Output") && ($directionOutput_found_s < 2) )
                                 ) )
                            {
                                # PortPinMode must contain at least two valid entries for this direction
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E39';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   PortPinMode must contain at least two $direction_s mode entries for this mode changeable signal!\n" .
                                        "#\n" .
                                        "#   Configured modes:\n" .
                                        $validModeList_s .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                            if (scalar keys %validModes_h > 7)
                            {
                                # Too many configured modes - this implementation supports up to 7 modes
                                # Update Problem array
                                my $problemLevel_s = 'WARN Port #W23';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Too many PortPinMode's configured!\n" .
                                        "#   This implementation supports up to 7 modes.\n" .
                                        "#\n" .
                                        "#   Configured modes:\n" .
                                        $validModeList_s .
                                        "#\n" .
                                        "#   Reduce configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                        }

                        #---------------------------------------------------------------------------------------------------
                        # Display error: PortPinMode configuration must contain at least two modes
                        # for mode or direction changeable signals

                        if ( !$signal_ignore_s && $multipleModesMissing_s )
                        {
                            $signal_ignore_s = 1;
                            # Update Problem array
                            my $problemLevel_s = 'ERROR Port #E40';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   PortPinMode must contain at least two valid entries for mode or direction changeable signals!\n" .
                                    "#\n" .
                                    "#   Configured modes:\n" .
                                    $validModeList_s .
                                    "#\n" .
                                    "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                    "#\n" .
                                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                    "#\n",
                                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                            );
                            push(@Port_EcucProc::problem_a, \%problem_h);
                        }

                        #---------------------------------------------------------------------------------------------------
                        # Display warning: PortPinMode configuration does not contain PortPinInitialMode

                        if ( !$signal_ignore_s && $initialModeMissing_s )
                        {
                            # PortPinMode configuration does not contain PortPinInitialMode
                            my $modeString_s = $rawInitialMode_s;
                            $modeString_s = "$rawInitialMode_s (--> $tmpInitialMode_s)" if ($rawInitialMode_s ne $tmpInitialMode_s);
                            # Update Problem array
                            my $problemLevel_s = 'WARN Port #W24';
                            my %problem_h;
                            %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   PortPinMode configuration does not contain PortPinInitialMode!\n" .
                                    "#     $modeString_s\n" .
                                    "#\n" .
                                    "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                    "#\n" .
                                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                    "#\n",
                                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                            );
                            push(@Port_EcucProc::problem_a, \%problem_h);
                        }

                        #---------------------------------------------------------------------------------------------------
                        # Validate PortPinCallbackISRDefinition

                        if ( defined($pin_Ph->{'PortPinCallbackISRDefinition'}) && ($pin_Ph->{'PortPinCallbackISRDefinition'} ne "") )
                        {
                            if (!defined $machineExtIntReq_Ph->{$pin_Ph->{'PortPinHwConnector'}})
                            {
                                # HW pin does not support callback ISR
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E41';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   HW pin does not support callback ISR!\n" .
                                        "#\n" .
                                        "#   Supported pins are:\n" .
                                        "#     " . join(",\n#     ", sort keys %{$machineExtIntReq_Ph}) . "\n" .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                            elsif (defined $intReq_h{$pin_Ph->{'PortPinHwConnector'}})
                            {
                                # Only one callback supported per HW pin
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E42';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Only one callback supported per HW pin!\n" .
                                        "#\n" .
                                        "#   Callback already configured for $intReq_h{$pin_Ph->{'PortPinHwConnector'}}\n" .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                            elsif (scalar keys %intReq_h >= 4)
                            {
                                # HW does only support up to 4 callbacks
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E43';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   HW does only support up to 4 callbacks!\n" .
                                        "#\n" .
                                        "#   Currently configured callbacks:\n" .
                                        "#     " . join(",\n#     ", sort keys %intReq_h) . "\n" .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                            else
                            {
                                $intReq_h{$pin_Ph->{'PortPinHwConnector'}} = $pin_Ph->{'PortPinShortName'};
                            }
                        }

                        #-----------------------------------------------------------------------------------------------
                        # Validate PortPinRbCharacteristicInput

                        for ($pin_Ph->{'PortPinCharacteristicInput'})
                        {
                            if    (/^(PORT_PIN_CHARACTERISTIC_INPUT_PULLUP|PORT_PIN_CHARACTERISTIC_INPUT_PULLUP_DEFAULT)$/) {}
                            elsif (/^PORT_PIN_CHARACTERISTIC_INPUT_PULLDOWN$/) {}
                            elsif (/^PORT_PIN_CHARACTERISTIC_INPUT_NOPULL$/)   {}
                            else
                            {
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E44';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Unsupported PortPinRbCharacteristicInput!\n" .
                                        "#     $pin_Ph->{'PortPinCharacteristicInput'}\n" .
                                        "#\n" .
                                        "#   Supported input characteristics are:\n" .
                                        "#     PORT_PIN_CHARACTERISTIC_INPUT_PULLUP\n" .
                                        "#     PORT_PIN_CHARACTERISTIC_INPUT_PULLDOWN\n" .
                                        "#     PORT_PIN_CHARACTERISTIC_INPUT_NOPULL\n" .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                        }

                        #-----------------------------------------------------------------------------------------------
                        # Validate PortPinRbCharacteristicOutput

                        for ($pin_Ph->{'PortPinCharacteristicOutput'})
                        {
                            if    (/^(PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL|PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL_DEFAULT)$/) {}
                            elsif (/^PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN$/) {}
                            else
                            {
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E45';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Unsupported PortPinRbCharacteristicOutput!\n" .
                                        "#     $pin_Ph->{'PortPinCharacteristicInput'}\n" .
                                        "#\n" .
                                        "#   Supported output characteristics are:\n" .
                                        "#     PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL\n" .
                                        "#     PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN\n" .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                        }

                        #-----------------------------------------------------------------------------------------------
                        # Validate PortPinLevelValue

                        for ($pin_Ph->{'PortPinLevelValue'})
                        {
                            if    (/^(PORT_PIN_LEVEL_LOW|PORT_PIN_LEVEL_LOW_DEFAULT)$/) {}
                            elsif (/^PORT_PIN_LEVEL_HIGH$/) {}
                            else
                            {
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E46';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Unsupported PortPinLevelValue!\n" .
                                        "#     $pin_Ph->{'PortPinLevelValue'}\n" .
                                        "#\n" .
                                        "#   Supported directions are:\n" .
                                        "#     PORT_PIN_LEVEL_LOW\n" .
                                        "#     PORT_PIN_LEVEL_HIGH\n" .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                        }

                        #-----------------------------------------------------------------------------------------------
                        # Validate PortPinStrength

                        for ($pin_Ph->{'PortPinStrength'})
                        {
                            if    (/^(PORT_PIN_STRENGTH_WEAK|PORT_PIN_STRENGTH_WEAK_DEFAULT)$/) {}
                            elsif (/^PORT_PIN_STRENGTH_MEDIUM$/)  {}
                            elsif (/^PORT_PIN_STRENGTH_STRONG$/)  {}
                            elsif (/^PORT_PIN_STRENGTH_MAXIMUM$/) {}
                            else
                            {
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E47';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Unsupported PortPinStrength!\n" .
                                        "#     $pin_Ph->{'PortPinStrength'}\n" .
                                        "#\n" .
                                        "#   Supported driver strength settings are:\n" .
                                        "#     PORT_PIN_STRENGTH_WEAK\n" .
                                        "#     PORT_PIN_STRENGTH_MEDIUM\n" .
                                        "#     PORT_PIN_STRENGTH_STRONG\n" .
                                        "#     PORT_PIN_STRENGTH_MAXIMUM\n" .
                                        "#\n" .
                                        "#   Correct configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n",
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                        }

                        #-----------------------------------------------------------------------------------------------
                        # Special handling for ADC Input signals
                        if ($tmpInitialMode_s =~ /PORT_PIN_MODE_INPUT_ADC|PORT_PIN_MODE_INPUT_DSADC/)
                        {
                            if ($pin_Ph->{'PortPinCharacteristicInput'} =~ /PORT_PIN_CHARACTERISTIC_INPUT_PULLUP_DEFAULT/)
                            {
                                # For ADC / DSADC Input default characteristic to NoPull (Floating)
                                # (because Pullup would influence measuring)
                                $pin_Ph->{'PortPinCharacteristicInput'} = "PORT_PIN_CHARACTERISTIC_INPUT_NOPULL_DEFAULT";
                                # Update Problem array
                                my $problemLevel_s = 'INFO Port #I11';
                                my $message_s = "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Notification that ADC Input signal \"$pin_Ph->{'PortPinShortName'}\" is using a default Input Characteristic of NoPull (Floating)\n" .
                                        "#   in order to avoid influences on analog signal!\n" .
                                        "#\n" .
                                        "#   This info can be suppressed by an explicit configuration of the Input Characteristic!\n" .
                                        "#\n" .
                                        "#   ADC Input configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n";
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => $message_s,
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                        }

                        #-----------------------------------------------------------------------------------------------
                        # Special handling for I2C Output signals
                        if ($tmpInitialMode_s eq "PORT_PIN_MODE_OUTPUT_I2C")
                        {
                            if ($pin_Ph->{'PortPinCharacteristicOutput'} =~ /PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL_DEFAULT/)
                            {
                                # For I2C Output default characteristic to Open Drain
                                # (because Push Pull setting will damage I2C hardware over time)
                                $pin_Ph->{'PortPinCharacteristicOutput'} = "PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN_I2C_DEFAULT";
                                # Update Problem array
                                my $problemLevel_s = 'INFO Port #I06';
                                my $message_s = "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   Notification that I2C Output signal \"$pin_Ph->{'PortPinShortName'}\" is using a default Output Characteristic of Open Drain\n" .
                                        "#   in order to protect HW from damage!\n" .
                                        "#\n" .
                                        "#   This info can be suppressed by explicitely configure Open Drain!\n" .
                                        "#\n" .
                                        "#   I2C Output configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n";
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => $message_s,
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                            elsif ($pin_Ph->{'PortPinCharacteristicOutput'} !~ /PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN/)
                            {
                                # Wrongly configured I2C Output
                                # (because Push Pull setting will damage I2C hardware over time)
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E48';
                                my $message_s = "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   I2C Output signal \"$pin_Ph->{'PortPinShortName'}\" must use Output Characteristic of Open Drain\n" .
                                        "#   in order to protect HW from damage!\n" .
                                        "#\n" .
                                        "#   Current Output Characteristic configuration:\n" .
                                        "#     $pin_Ph->{'PortPinCharacteristicOutput'}\n" .
                                        "#\n" .
                                        "#   Correct I2C Output configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                        "#\n" .
                                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                        "#\n";
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => $message_s,
                                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                );
                                push(@Port_EcucProc::problem_a, \%problem_h);
                            }
                        }

                        if ($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_IN/)
                        {
                            #
                            # Determine whether multiple configured Input signals have equal input characteristic settings
                            #
                            if (defined($pinHw_h{'Input'}{$pin_Ph->{'PortPinHwConnector'}}))
                            {

                                # Compare current signal with the one already in the hardware resource hash
                                my $sig1_Ph = $pinHw_h{'Input'}{$pin_Ph->{'PortPinHwConnector'}};
                                my $sig1_CharacteristicInput_s = $sig1_Ph->{'PortPinCharacteristicInput'};
                                $sig1_CharacteristicInput_s =~ s/_DEFAULT//;
                                my $sig2_CharacteristicInput_s = $pin_Ph->{'PortPinCharacteristicInput'};
                                $sig2_CharacteristicInput_s =~ s/_DEFAULT//;
                                my @sig1_InitialMode_a = keys %{$sig1_Ph->{'PortPinInitialMode'}};
                                my $sig1_InitialMode_s = "@sig1_InitialMode_a";
                                $sig1_InitialMode_s =~ s/_DEFAULT//;
                                my @sig2_InitialMode_a = keys %{$pin_Ph->{'PortPinInitialMode'}};
                                my $sig2_InitialMode_s = "@sig2_InitialMode_a";
                                $sig2_InitialMode_s =~ s/_DEFAULT//;
                                if ($sig1_CharacteristicInput_s eq $sig2_CharacteristicInput_s)
                                {
                                    # No problem: Input pin characteristics configuration identical
                                }
                                elsif ( ($sig1_Ph->{'PortPinCharacteristicInput'} =~ /_DEFAULT/) && ($pin_Ph->{'PortPinCharacteristicInput'} !~ /_DEFAULT/) )
                                {
                                    # Override default with other signals setting
                                    $sig1_Ph->{'PortPinCharacteristicInput'} = $sig2_CharacteristicInput_s . "_DEFAULT";
                                }
                                elsif ( ($pin_Ph->{'PortPinCharacteristicInput'} =~ /_DEFAULT/) && ($sig1_Ph->{'PortPinCharacteristicInput'} !~ /_DEFAULT/) )
                                {
                                    # Override default with other signals setting
                                    $pin_Ph->{'PortPinCharacteristicInput'} = $sig1_CharacteristicInput_s . "_DEFAULT";
                                }
                                elsif ( ($pin_Ph->{'PortPinCharacteristicInput'} =~ /NOPULL_DEFAULT/) && ($sig1_Ph->{'PortPinCharacteristicInput'} =~ /_DEFAULT/) )
                                {
                                    # Override default with NOPULL_DEFAULT
                                    # (Note: This can happen only with 3 or more signals on the same pin)
                                    $sig1_Ph->{'PortPinCharacteristicInput'} = $sig2_CharacteristicInput_s . "_DEFAULT";
                                }
                                elsif ( ($sig1_Ph->{'PortPinCharacteristicInput'} =~ /NOPULL_DEFAULT/) && ($pin_Ph->{'PortPinCharacteristicInput'} =~ /_DEFAULT/) )
                                {
                                    # Override default with NOPULL_DEFAULT
                                    # (Note: This can happen only with 3 or more signals on the same pin)
                                    $pin_Ph->{'PortPinCharacteristicInput'} = $sig1_CharacteristicInput_s . "_DEFAULT";
                                }
                                else
                                {
                                    # Two Inputs configured for one HW Pin, but with incompatible characteristic settings:
                                    # Update Problem array
                                    $signal_ignore_s = 1;
                                    my $problemLevel_s = 'ERROR Port #E51';
                                    my %problem_h =
                                    (
                                        'Level' => $problemLevel_s,
                                        'Message' => "#\n" .
                                            "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                            "#\n" .
                                            "#   Incompatible characteristics configuration of Input signals found!\n" .
                                            "#\n" .
                                            "#     PortPinCharacteristicInput of \"$pin_Ph->{'PortPinShortName'}\" [$sig2_InitialMode_s]: $pin_Ph->{'PortPinCharacteristicInput'}\n" .
                                            "#     conflicts with\n" .
                                            "#     PortPinCharacteristicInput of \"$sig1_Ph->{'PortPinShortName'}\" [$sig1_InitialMode_s]: $sig1_Ph->{'PortPinCharacteristicInput'}\n" .
                                            "#\n" .
                                            "#   Change either configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                            "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                            "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                            "#\n" .
                                            "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                            "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                            "#\n" .
                                            "#   or change configuration of PortPin \"$sig1_Ph->{'PortPinShortName'}\" ($sig1_Ph->{'PortPinHwConnector'}) in\n" .
                                            "#      --> PortConfigSet       \"$sig1_Ph->{'PbCfgShortName'}\"\n" .
                                            "#          +--> PortContainer  \"$sig1_Ph->{'PortContainerShortName'}\"\n" .
                                            "#\n" .
                                            "#   configuration file: $sig1_Ph->{'PortPin_FileRef'}\n" .
                                            "#   module description: $sig1_Ph->{'PortPin_Module'}\n" .
                                            "#\n",
                                        'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                        'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                        'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                        'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                    );
                                    push(@Port_EcucProc::problem_a, \%problem_h);
                                } #end foreach
                            } #end if

                            #
                            # Determine whether multiple configured Input signals have equal input Level settings
                            #
                            if (defined($pinHw_h{'Input'}{$pin_Ph->{'PortPinHwConnector'}}))
                            {
                                # Compare current signal with the one already in the hardware resource hash
                                my $sig1_Ph = $pinHw_h{'Input'}{$pin_Ph->{'PortPinHwConnector'}};

                                # Evaluate Input Pin Level from hardware resource hash
                                my $sig1_InputLevel_s = "INPUT_DEFAULT";
                                my @sig1_InputLevel_a;
                                for (keys %{$sig1_Ph->{'PortPinFeatures'}})
                                {
                                    # Evaluate Pad Input Level features
                                    if (/PORT_PIN_FEATURE_INPUT_(AUTOMOTIVE|TTL|LVDS|CMOS)/)
                                    {
                                        push(@sig1_InputLevel_a, "INPUT_" . $1);
                                    }
                                }
                                $sig1_InputLevel_s = join(", ", @sig1_InputLevel_a) if (scalar(@sig1_InputLevel_a) > 0);

                                # Evaluate Input Pin Level from current pin
                                my $sig2_InputLevel_s = "INPUT_DEFAULT";
                                my @sig2_InputLevel_a;
                                for (keys %{$pin_Ph->{'PortPinFeatures'}})
                                {
                                    # Evaluate Pad Input Level features
                                    if (/PORT_PIN_FEATURE_INPUT_(AUTOMOTIVE|TTL|LVDS|CMOS)/)
                                    {
                                        push(@sig2_InputLevel_a, "INPUT_" . $1);
                                    }
                                }
                                $sig2_InputLevel_s = join(", ", @sig2_InputLevel_a) if (scalar(@sig2_InputLevel_a) > 0);

                                if ($sig1_InputLevel_s eq $sig2_InputLevel_s)
                                {
                                    # No problem: Input pin level configuration identical
                                }
                                elsif ( ($sig1_InputLevel_s =~ /_DEFAULT/) && ($sig2_InputLevel_s !~ /_DEFAULT/) )
                                {
                                    # Override default with other signals setting
                                    foreach my $inputLevel_s (@sig2_InputLevel_a)
                                    {
                                        $sig1_Ph->{'PortPinFeatures'}{"PORT_PIN_FEATURE_$inputLevel_s"} = 1;
                                    }
                                }
                                elsif ( ($sig2_InputLevel_s =~ /_DEFAULT/) && ($sig1_InputLevel_s !~ /_DEFAULT/) )
                                {
                                    # Override default with other signals setting
                                    foreach my $inputLevel_s (@sig1_InputLevel_a)
                                    {
                                        $pin_Ph->{'PortPinFeatures'}{"PORT_PIN_FEATURE_$inputLevel_s"} = 1;
                                    }
                                }
                                else
                                {
                                    # Two Inputs configured for one HW Pin, but with incompatible Input level settings:
                                    # Update Problem array
                                    $signal_ignore_s = 1;
                                    my $problemLevel_s = 'ERROR Port #E52';
                                    my %problem_h =
                                    (
                                        'Level' => $problemLevel_s,
                                        'Message' => "#\n" .
                                            "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                            "#\n" .
                                            "#   Incompatible Input level configuration of Input signals found!\n" .
                                            "#\n" .
                                            "#     Input Level of \"$pin_Ph->{'PortPinShortName'}\": $sig2_InputLevel_s\n" .
                                            "#     conflicts with\n" .
                                            "#     Input Level of \"$sig1_Ph->{'PortPinShortName'}\": $sig1_InputLevel_s\n" .
                                            "#\n" .
                                            "#   Change either configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                            "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                            "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                            "#\n" .
                                            "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                            "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                            "#\n" .
                                            "#   or change configuration of PortPin \"$sig1_Ph->{'PortPinShortName'}\" ($sig1_Ph->{'PortPinHwConnector'}) in\n" .
                                            "#      --> PortConfigSet       \"$sig1_Ph->{'PbCfgShortName'}\"\n" .
                                            "#          +--> PortContainer  \"$sig1_Ph->{'PortContainerShortName'}\"\n" .
                                            "#\n" .
                                            "#   configuration file: $sig1_Ph->{'PortPin_FileRef'}\n" .
                                            "#   module description: $sig1_Ph->{'PortPin_Module'}\n" .
                                            "#\n",
                                        'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                        'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                        'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                        'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                    );
                                    push(@Port_EcucProc::problem_a, \%problem_h);
                                } #end foreach
                            } #end if

                            #
                            # Determine whether multiple configured Input signals have equal input Hysteresis (HYS) settings
                            #
                            if (defined($pinHw_h{'Input'}{$pin_Ph->{'PortPinHwConnector'}}))
                            {
                                # Compare current signal with the one already in the hardware resource hash
                                my $sig1_Ph = $pinHw_h{'Input'}{$pin_Ph->{'PortPinHwConnector'}};
                                my $sig1_InputHys_s = "disabled";
                                $sig1_InputHys_s = "enabled" if (defined $sig1_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_HYS'});
                                my $sig2_InputHys_s = "disabled";
                                $sig2_InputHys_s = "enabled" if (defined $pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_HYS'});
                                if ($sig1_InputHys_s eq $sig2_InputHys_s)
                                {
                                    # No problem: Input pin hysteresis configuration identical
                                }
                                else
                                {
                                    # Two Inputs configured for one HW Pin, but with incompatible Input hysteresis settings:
                                    # Update Problem array
                                    $signal_ignore_s = 1;
                                    my $problemLevel_s = 'ERROR Port #E53';
                                    my %problem_h =
                                    (
                                        'Level' => $problemLevel_s,
                                        'Message' => "#\n" .
                                            "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                            "#\n" .
                                            "#   Incompatible Input hysteresis configuration of Input signals found!\n" .
                                            "#\n" .
                                            "#     Input Hysteresis of \"$pin_Ph->{'PortPinShortName'}\": $sig2_InputHys_s\n" .
                                            "#     conflicts with\n" .
                                            "#     Input Hysteresis of \"$sig1_Ph->{'PortPinShortName'}\": $sig1_InputHys_s\n" .
                                            "#\n" .
                                            "#   Change either configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                            "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                            "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                            "#\n" .
                                            "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                            "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                            "#\n" .
                                            "#   or change configuration of PortPin \"$sig1_Ph->{'PortPinShortName'}\" ($sig1_Ph->{'PortPinHwConnector'}) in\n" .
                                            "#      --> PortConfigSet       \"$sig1_Ph->{'PbCfgShortName'}\"\n" .
                                            "#          +--> PortContainer  \"$sig1_Ph->{'PortContainerShortName'}\"\n" .
                                            "#\n" .
                                            "#   configuration file: $sig1_Ph->{'PortPin_FileRef'}\n" .
                                            "#   module description: $sig1_Ph->{'PortPin_Module'}\n" .
                                            "#\n",
                                        'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                        'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                        'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                        'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                    );
                                    push(@Port_EcucProc::problem_a, \%problem_h);
                                } #end foreach
                            } #end if

                            #
                            # Determine whether multiple configured Input signals have equal input Invertation (INV) settings
                            #
                            if (defined($pinHw_h{'Input'}{$pin_Ph->{'PortPinHwConnector'}}))
                            {
                                # Compare current signal with the one already in the hardware resource hash
                                my $sig1_Ph = $pinHw_h{'Input'}{$pin_Ph->{'PortPinHwConnector'}};
                                my $sig1_InputInv_s = "disabled";
                                $sig1_InputInv_s = "enabled" if (defined $sig1_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_INV'});
                                my $sig2_InputInv_s = "disabled";
                                $sig2_InputInv_s = "enabled" if (defined $pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_INV'});
                                if ($sig1_InputInv_s eq $sig2_InputInv_s)
                                {
                                    # No problem: Input pin invertation configuration identical
                                }
                                else
                                {
                                    # Two Inputs configured for one HW Pin, but with incompatible Input invertation settings:
                                    # Update Problem array
                                    $signal_ignore_s = 1;
                                    my $problemLevel_s = 'ERROR Port #E54';
                                    my %problem_h =
                                    (
                                        'Level' => $problemLevel_s,
                                        'Message' => "#\n" .
                                            "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                            "#\n" .
                                            "#   Incompatible Input invertation configuration of Input signals found!\n" .
                                            "#\n" .
                                            "#     Input Level invertation of \"$pin_Ph->{'PortPinShortName'}\": $sig2_InputInv_s\n" .
                                            "#     conflicts with\n" .
                                            "#     Input Level invertation of \"$sig1_Ph->{'PortPinShortName'}\": $sig1_InputInv_s\n" .
                                            "#\n" .
                                            "#   Change either configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                                            "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                                            "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                                            "#\n" .
                                            "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                                            "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                                            "#\n" .
                                            "#   or change configuration of PortPin \"$sig1_Ph->{'PortPinShortName'}\" ($sig1_Ph->{'PortPinHwConnector'}) in\n" .
                                            "#      --> PortConfigSet       \"$sig1_Ph->{'PbCfgShortName'}\"\n" .
                                            "#          +--> PortContainer  \"$sig1_Ph->{'PortContainerShortName'}\"\n" .
                                            "#\n" .
                                            "#   configuration file: $sig1_Ph->{'PortPin_FileRef'}\n" .
                                            "#   module description: $sig1_Ph->{'PortPin_Module'}\n" .
                                            "#\n",
                                        'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                                        'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                                        'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                                        'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                                    );
                                    push(@Port_EcucProc::problem_a, \%problem_h);
                                } #end foreach
                            } #end if

                            # Add reference to pin hash to hardware info hash
                            # (Note: A reference is used because pin hash could be moved from $signal_Pa to $signal_ignore_Pa)
                            $pinHw_h{'Input'}{$pin_Ph->{'PortPinHwConnector'}} = $pin_Ph;
                        }
                    }
                }
            }
            else
            {
                # Update Problem array
                $signal_ignore_s = 1;
                my $problemLevel_s = 'ERROR Port #E31';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Illegal HwConnector tag!\n" .
                        "#\n" .
                        # (NOTE: Intended difference between device families)
                        "#   $pin_Ph->{'PortPinHwConnector'} does not follow the convention \"PORT_X_yy\"\n" .
                        "#   where \"X\" is a character between A and Z\n" .
                        "#   and \"yy\" are at least 2 digits (i.e. use leading zeroes)\n" .
                        "#\n" .
                        "#   Correct HwConnector in configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                        "#\n" .
                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                        "#\n",
                    'PbCfgIdx' => $pb_idx,
                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                );
                push(@Port_EcucProc::problem_a, \%problem_h);
            }

            if ($signal_ignore_s)
            {
                # Add signal to ignored signal hash
                $signal_ignore_Pa->[$pb_idx]{$pin_Ph->{'PortPinShortName'}} = $signal_Pa->[$pb_idx]{$pin_Ph->{'PortPinShortName'}};
                # Remove signal from signal hash
                delete($signal_Pa->[$pb_idx]{$pin_Ph->{'PortPinShortName'}});
            }
        }

        #---------------------------------------------------------------------------------------------------------------
        # Process internal requests (SIUL multiplexer)

        # Get all signals in this PB configuration
        $pbIntSig_Ph = \%{$intSig_Pa->[$pb_idx]};

        # Loop over all multiplexer signal requests
        foreach my $sigName_s (sort (keys %$pbIntSig_Ph))
        {
            #Port_EcucProc::DebugPrint("$pbIntSig_Ph->{$sigName_s}{'PortMuxSignalDesc'}", "Multiplexer: $pbIntSig_Ph -> {$sigName_s}{'PortMuxSource'}_$pbIntSig_Ph->{$sigName_s}{'PortMuxFunction'}->$sigName_s", "L3 T0");
            # Lookup PortMuxSource and PortMuxFunction and store MSCR and SSS values
            # ToDo: Implement Multiplexer Lookup
            my $numMSCR = $pbIntSig_Ph->{$sigName_s}{'PortMuxSource'};
            $numMSCR =~ m/MSCR(\d+)/;
            $numMSCR = int($1);
            $pbIntSig_Ph->{$sigName_s}{'PortMuxHwPort'} = int($numMSCR / 16);
            $pbIntSig_Ph->{$sigName_s}{'PortMuxHwPortReg'} = $numMSCR;
            my $numSSS = $pbIntSig_Ph->{$sigName_s}{'PortMuxFunction'};
            $numSSS =~ m/SSS(\d+)/;
            $numSSS = int($1);
            $pbIntSig_Ph->{$sigName_s}{'PortMuxHwPortFunction'} = $numSSS;

            # check if there is already a config for the current MSCR register if so -> error
            if (exists $MuxSigReqDblChk_h{$numMSCR})
            {
                # Update Problem array
                my $problemLevel_s = 'ERROR Port #E19';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   More than one multiplexer signal requests per MSCR register!\n" .
                        "#\n" .
                        "#   MSCR_$numMSCR is configured more than once in one postbuild config\n" .
                        "#\n" .
                        "#   Post Build Config:   $pbIntSig_Ph->{$sigName_s}{PbCfgShortName}\n" .
                        "#\n" .
                        "#   First occurrence:\n".
                        "#    PortRbMuxContainer: ${$MuxSigReqDblChk_h{$numMSCR}}->{PortIntReqShortName}\n" .
                        "#    PortRbMuxSource:    ${$MuxSigReqDblChk_h{$numMSCR}}->{PortMuxSource}\n" .
                        "#\n" .
                        "#   Second occurrence:\n".
                        "#    PortRbMuxContainer: $pbIntSig_Ph->{$sigName_s}{PortIntReqShortName}\n" .
                        "#    PortRbMuxSource:    $pbIntSig_Ph->{$sigName_s}{PortMuxSource}\n" .
                        "#\n",
                    'PbCfgIdx' => $pb_idx,
                    'PortContainerShortName' => "Port Multiplexer Containers",
                    'PortPinHwConnector' => ${$MuxSigReqDblChk_h{$numMSCR}}->{PortIntReqShortName},
                    'PortPinShortName' =>  "MSCR_$numMSCR"
                );
                push(@Port_EcucProc::problem_a, \%problem_h);
            }

            # Store current MSCR register for double configuration check
            $MuxSigReqDblChk_h{$numMSCR} = \$pbIntSig_Ph->{$sigName_s};
        }
    }

    Port_EcucProc::DebugPrint("---", "\n", "L2 T0");
}

#---------------------------------------------------------------------------------------------------
#
# Calculate
#
#---------------------------------------------------------------------------------------------------
## @fn array Calculate($machineSubType_Ps, $signal_Pa, $intSig_Pa, $pbDataSetInfo_Ph, $machineReg_Ph, \@portPinData_a);
# This routine calculates the SFR register values
#
# @param [IN] Reference to Machine subtype string
# @param [IN] Reference to Signal array
# @param [IN] Reference to Port internal signal array
# @param [IN] Reference to PostBuild Data Set Info hash
# @param [IN] Reference to Machine Register value hash
# @param [IN] Reference to PortPin data table
# @return Reference to Port SFR Register Value Table
sub Calculate
{
    my $machineSubType_Ps = shift;          # Machine subtype string
    my $signal_Pa = shift;                  # Signal array
    my $intSig_Pa = shift;                  # List of port internal signals (e.g. for JDP multiplexer & pre-ini)
    my $pbDataSetInfo_Ph = shift;           # PostBuild Data Set hash
    my $machineReg_Ph = shift;              # Machine Register value hash
    my $machineBaseAddress_Ph = shift;      # Machine Port Base Address hash (currently needed only for JDP)
    my $machineExtIntReq_Ph = shift;        # Machine External Interrupt Request Connection hash
    my $portPinData_Pa = shift;             # Table storing PortPin data needed for runtime API's

    my %pinUsage_h;                         # Hash of used Signals per Pin resource
    my $bootCtrlForward_Ph = {};            # BootCtrl Forward hash

    my @regTable_a = ();                    # Register value table

    my $pbSignal_Ph;                        # Used to store all hashes of one PB configuration of $signal_Pa
    # (NOTE: Intended difference between device families)
    my $pbIntSig_Ph;                        # Used to store all hashes of one PB configuration of $intSig_Pa
    my $sigName_s;                          # Used to store ShortName of PortPin Container
    my $pin_Ph;                             # Pointer into pin info hash
    my ($pb_idx, $port_s, $pin_s);          # index of PB conf., port & pin
    my $reg_s;                              # SFR Register

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];  # Parent % Self function name

    # Anonymous sort function, sorting by HwConnector (Port & Pin)
    my $sortByPortPin = sub {
        return ($pbSignal_Ph->{$a}{'PortPinHwConnector'} cmp $pbSignal_Ph->{$b}{'PortPinHwConnector'}) ||
               ($pbSignal_Ph->{$a}{'PortPinShortName'} cmp $pbSignal_Ph->{$b}{'PortPinShortName'});
    };

    # Anonymous sort function, sorting by HW Register ID
    my $sortByRegister = sub {
        my $regTypeA_s = $a;
        my $regTypeB_s = $b;
        # Use type of register if full name is not in hash
        if (!exists($machineReg_Ph->{$a}))
        {
            $a =~ m/([A-Z]+)/;
            $regTypeA_s = $1;
        }
        if (!exists($machineReg_Ph->{$b}))
        {
            $b =~ m/([A-Z]+)/;
            $regTypeB_s = $1;
        }
        return ($machineReg_Ph->{$regTypeA_s}{ID} <=> $machineReg_Ph->{$regTypeB_s}{ID}) || $a cmp $b;
    };

    $debug_s = __FILE__ . " line " . __LINE__ . ".";
    Port_EcucProc::DebugPrint("BEGIN at", $debug_s, "L2 T0");

    # Loop over all PB configurations
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        # Get all signals in this PB configuration
        $pbSignal_Ph = \%{$signal_Pa->[$pb_idx]};
        # Loop over all signals
        foreach my $sigName_s (keys %$pbSignal_Ph)
        {
            if ($pbSignal_Ph->{$sigName_s}{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_IN/)
            {
                push(@{$pinUsage_h{$pbSignal_Ph->{$sigName_s}{'PortPinHwConnector'}}{$pb_idx}{'Input'}}, $pbSignal_Ph->{$sigName_s});
            }
            else
            {
                push(@{$pinUsage_h{$pbSignal_Ph->{$sigName_s}{'PortPinHwConnector'}}{$pb_idx}{'Output'}}, $pbSignal_Ph->{$sigName_s});
            }
        }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Process signal requests

    # Loop over all PB configurations
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        # Loop over all used pins
        foreach my $hwConnector (sort keys %pinUsage_h)
        {
            if (defined $pinUsage_h{$hwConnector}{$pb_idx})
            {
                # Evaluate which out of possibly multiple signals using this HW resource
                # is selected for initialisation
                # (NOTE: Intended difference between device families)
                ($pin_Ph,
                 my $passiveSig_Ph) = Port_EcucProc::GetInitSignal(\%{$pinUsage_h{$hwConnector}{$pb_idx}});
                Port_EcucProc::DebugPrint("[$pb_idx] $pin_Ph->{'PortPinShortName'}", $pin_Ph->{'PortPinHwConnector'}, "L5 T0");
                # Store Init Signal in pin usage hash
                $pinUsage_h{$hwConnector}{$pb_idx}{'Init'} = $pin_Ph;
                # Start calculation of SFR register values
                # 1. calculation of passive signals
                foreach my $passiveSig_s (sort keys %$passiveSig_Ph)
                {
                    Port_EcucProc::DebugPrint("[$pb_idx] $passiveSig_Ph->{$passiveSig_s}{'PortPinShortName'}", $passiveSig_Ph->{$passiveSig_s}{'PortPinHwConnector'}, "L5 T0");
                    # On IFX all Inputs are hardwired together
                    # On JDP every Input needs to be enabled by a multiplexer setting
                    # (Note: This call must be in sync with all other JDP_SFR_REGVAL sections)
                    CalculateRegVal($machineSubType_Ps,
                                    \@regTable_a,
                                    $machineReg_Ph,
                                    $machineBaseAddress_Ph,
                                    $machineExtIntReq_Ph,
                                    $portPinData_Pa,
                                    $pb_idx,
                                    $passiveSig_Ph->{$passiveSig_s},
                                    $bootCtrlForward_Ph,
                                    "PassiveSignal");
                }
                # 2. calculation of init signal
                # (Note: This call must be in sync with all other JDP_SFR_REGVAL sections)
                CalculateRegVal($machineSubType_Ps,
                                \@regTable_a,
                                $machineReg_Ph,
                                $machineBaseAddress_Ph,
                                $machineExtIntReq_Ph,
                                $portPinData_Pa,
                                $pb_idx,
                                $pin_Ph,
                                $bootCtrlForward_Ph,
                                "ActiveSignal");
            }
        }
    }

    # @regTable_a now containes all neccessary information to calculate the final register value of all MSCR registers
    # (MSCR0 - MSCR511). The registers to be calculated are marked with _RAW.
    # The input multiplexer MSCR >= 512 are already calculated in CalculateRegVal since there is only one
    # source for the register information.
    # MSCR < 512 for ex. an input and an output pin on the same pin affects the same MSCR register

    # Loop over all postbuild configs
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        # Loop over all port numbers
        foreach my $PortNum_s (keys(%{$regTable_a[$pb_idx]}))
        {
            # Loop over all used MSCR registers of the current port -> this means loop over all pins of the current port
            foreach my $RegisterName_s (keys(%{$regTable_a[$pb_idx]{$PortNum_s}}))
            {
                # check if current register ends with _RAW since only this kind of registers needs to be calculated
                if ($RegisterName_s =~ /^MSCR\d+.*_RAW$/)
                {
                    my $RegisterInfo_ph = $regTable_a[$pb_idx]{$PortNum_s}{$RegisterName_s};

                    my $MSCRNumber_s    = $RegisterName_s;
                    my $FinalMscrRegVal_s;

                    # Remove _RAW to have the final register name
                    $RegisterName_s =~ s/_RAW//;

                    # Extract MSCR number
                    if ($MSCRNumber_s =~ m/MSCR(\d+)/)
                    {
                        $MSCRNumber_s = int($1);
                    }

                    # Calculate final register value
                    $FinalMscrRegVal_s = CalcFinalRegVal($RegisterInfo_ph, $MSCRNumber_s);

                    # Store final register value
                    $regTable_a[$pb_idx]{$PortNum_s}{$RegisterName_s} = $FinalMscrRegVal_s;

                    # If the register is relevant for BootCtrl
                    # feature tag PORT_PIN_FEATURE_BOOTCTRL_FORWARD is set
                    # add info to $bootCtrlForward_Ph
                    if (defined($RegisterInfo_ph->{BootCtrlForward}))
                    {
                        my $regRawName_s       = sprintf("MSCR%04u", $MSCRNumber_s);
                        my $PortPinShortName_s = $RegisterInfo_ph->{BootCtrlForward}{PortPinShortName};
                        my $PinRef_ph          = $RegisterInfo_ph->{BootCtrlForward}{PinRef};

                        $bootCtrlForward_Ph->{$PortPinShortName_s}{$pb_idx}{$regRawName_s}{'PinRef'} = $PinRef_ph;
                        $bootCtrlForward_Ph->{$PortPinShortName_s}{$pb_idx}{$regRawName_s}{'Mask'}   = 0xFFFFFFFF;
                        $bootCtrlForward_Ph->{$PortPinShortName_s}{$pb_idx}{$regRawName_s}{'Value'}  = $FinalMscrRegVal_s;
                    }

                    # Delete the current _RAW key from hash -> not needed anymore
                    delete($regTable_a[$pb_idx]{$PortNum_s}{$RegisterName_s . "_RAW"});
                }
                else
                {
                    next;
                }
            }
        }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Process internal requests (SIUL multiplexer)

    # Loop over all PB configurations
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        # Get all signals in this PB configuration
        $pbIntSig_Ph = \%{$intSig_Pa->[$pb_idx]};
        # Loop over all multiplexer signal requests
        foreach my $sigName_s (sort (keys %$pbIntSig_Ph))
        {
            Port_EcucProc::DebugPrint("[$pb_idx] $pbIntSig_Ph->{$sigName_s}{'PortMuxSignalDesc'}", "Multiplexer: $pbIntSig_Ph->{$sigName_s}{'PortMuxSource'}_$pbIntSig_Ph->{$sigName_s}{'PortMuxFunction'}->$sigName_s", "L5 T0");
            CalculateMultiplexerRegVal(\@regTable_a, $pb_idx, $pbIntSig_Ph->{$sigName_s});
        }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Remove Registers which are equal to their RESETVALUE
    # and generate Debug Printout of regTable (Hex and binary output)
    foreach $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        Port_EcucProc::DebugPrint("regTable_a for \$pb_idx=", $pb_idx, "L3 T0");

        foreach $port_s (sort { $a <=> $b } keys %{$regTable_a[$pb_idx]})
        {
            Port_EcucProc::DebugPrint("regTable_a for \$port_s=", $port_s, "L3 T0");
            foreach $reg_s (sort $sortByRegister keys %{$regTable_a[$pb_idx]{$port_s}})
            {
                my $valReg_s = $regTable_a[$pb_idx]{$port_s}{$reg_s};
                $reg_s =~ m/([A-Z]+)/;
                my $regType_s = $1;

                if ($regType_s =~ /EIRQ|PES/)
                {
                    # Don't do check for RESETVALUE for virtual EIRQ or PES registers
                    Port_EcucProc::DebugPrint(sprintf("%-41s","\$regTable_a[$pb_idx]{$port_s}{$reg_s}"),
                                              sprintf("%-49s (Internal virtual $regType_s register)",
                                                      $valReg_s
                                             ), "L5 T0");
                    next;
                }
                elsif ( ($regType_s =~ /MPGPDO/) && ($valReg_s == $machineReg_Ph->{$regType_s}{'RESETVALUE'}) )
                {
                    # SFR Register value equal to exceptional Reset value - No need to initialise
                    Port_EcucProc::DebugPrint(sprintf("%-41s","\$regTable_a[$pb_idx]{$port_s}{$reg_s}"),
                                              sprintf("0x%08X  %08b %08b %08b %08b b (equal Reset value -> no init)",
                                                      $valReg_s,
                                                      (($valReg_s << 0) >> 24) & 0x000000FF,
                                                      (($valReg_s << 8) >> 24) & 0x000000FF,
                                                      (($valReg_s << 16) >> 24) & 0x000000FF,
                                                      (($valReg_s << 24) >> 24) & 0x000000FF,
                                             ), "L3 T0");
                    # Delete Value
                    delete($regTable_a[$pb_idx]{$port_s}{$reg_s});
                    next;
                }
                elsif ($valReg_s == $machineReg_Ph->{$regType_s}{'RESETVALUE'})
                {
                    # SFR Register value equal to exceptional Reset value - No need to initialise
                    Port_EcucProc::DebugPrint(sprintf("%-41s","\$regTable_a[$pb_idx]{$port_s}{$reg_s}"),
                                              # sprintf("0x%08X  %08b %08b %08b %08b b (equal Reset value -> no init)",
                                              sprintf("0x%08X  %08b %08b %08b %08b b (equal Reset value)",
                                                      $valReg_s,
                                                      (($valReg_s << 0) >> 24) & 0x000000FF,
                                                      (($valReg_s << 8) >> 24) & 0x000000FF,
                                                      (($valReg_s << 16) >> 24) & 0x000000FF,
                                                      (($valReg_s << 24) >> 24) & 0x000000FF,
                                             ), "L3 T0");
                    # Delete Value
                    #delete($regTable_a[$pb_idx]{$port_s}{$reg_s});
                    next;
                }
                Port_EcucProc::DebugPrint(sprintf("%-41s","\$regTable_a[$pb_idx]{$port_s}{$reg_s}"),
                                          sprintf("0x%08X  %08b %08b %08b %08b b",
                                                  $valReg_s,
                                                  (($valReg_s << 0) >> 24) & 0x000000FF,
                                                  (($valReg_s << 8) >> 24) & 0x000000FF,
                                                  (($valReg_s << 16) >> 24) & 0x000000FF,
                                                  (($valReg_s << 24) >> 24) & 0x000000FF,
                                         ), "L3 T0");
            }
        }
    }

    Port_EcucProc::DebugPrint("---", "\n", "L2 T0");

    return (\@regTable_a, \%pinUsage_h, $bootCtrlForward_Ph);
}

#---------------------------------------------------------------------------------------------------
#
# GetRegInitStructure
#
#---------------------------------------------------------------------------------------------------
## @fn string GetRegInitStructure(@paramArray)
# This routine creates the machine type specific initialisation structure
#
# @param [IN] Reference to Machine subtype string
# @param [IN] Reference to Signal array
# @param [IN] Reference to PostBuild Data Set hash
# @param [IN] Reference to PB dependant hash storing Port Used Information
# @param [IN] Reference to PB invariant hash storing Port related Information
# @param [IN] Reference to PB dependant hash storing number of used Ports per PB configuration
# @param [IN] Reference to PB invariant variable storing maximum used port number
# @param [IN] Reference to Register value table
# @param [IN] Reference to Machine register information hash
# @return Reference to Port Register Init Structure
sub GetRegInitStructure
{
    my $machineSubType_Ps = shift;          # Machine subtype string
    my $signal_Pa = shift;                  # Signal array
    my $pbDataSetInfo_Ph = shift;           # PostBuild Data Set hash
    my $portInitCfg_Ph = shift;             # Hash storing Port Used Information
    my $portAddress_Ph = shift;             # Hash storing more Port Information
    my $pbNumPorts_Ph = shift;              # Hash storing number of used Ports per PB configuration
    my $maxPort_Ps = shift;                 # Variable storing maximum port number
    my $regTable_Pa = shift;                # Register value table
    my $machineReg_Ph = shift;              # Machine register information hash
    my $machineBaseAddress_Ph = shift;      # Machine Port Base Address hash

    my $pbRegInitCfg_s = <<EOT;
#define PORT_START_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"
/* MR12 RULE 1.1, 9.2 VIOLATION: compound literals are needed her by design. Error 9.2 is a QAC false positive  */
const Port_Prv_RegInitCfg_tst* const * const Port_Prv_Pb_RegInitCfg_cpcpcst = (const Port_Prv_RegInitCfg_tst* const [])
{
EOT

    my %PES_h;
    my $genC_PEStable_s = "";
    my $genH_PEStable_s = "";
    my %EIRQ_h;
    my %EIRQheaderCache_h;
    my $genC_EIRQfunction_s = "";
    my $genH_EIRQfunction_s = "";
    my $port_s;

    # Anonymous sort function, sorting by HW Register ID
    my $sortByRegister = sub {
        my $regTypeA_s = $a;
        my $regTypeB_s = $b;
        # Use type of register if full name is not in hash
        if (!exists($machineReg_Ph->{$regTypeA_s}))
        {
            $a =~ m/([A-Z]+)/;
            $regTypeA_s = $1;
        }
        if (!exists($machineReg_Ph->{$regTypeB_s}))
        {
            $b =~ m/([A-Z]+)/;
            $regTypeB_s = $1;
        }
        return ($machineReg_Ph->{$regTypeA_s}{ID} <=> $machineReg_Ph->{$regTypeB_s}{ID}) || $a cmp $b;
    };

    #-------------------------------------------------------------------------------------------------------------------
    # Create Virtual Ports for EIRQ configuration, for PES, for Input Multiplexer registers,
    # and because of Dev4 MSCR deviations

    # Loop over all PB configurations
    foreach my $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        # Loop over all used ports from the lowest to highest
        foreach $port_s (sort { $a <=> $b } (keys %{$regTable_Pa->[$pb_idx]}))
        {
            # Loop over all calculated SFR registers
            foreach my $reg_s ( sort({ $a cmp $b } keys %{$regTable_Pa->[$pb_idx]{$port_s}}) )
            {
                # (NOTE: Intended difference between device families)
                # Extract parts from key in Register table
                $reg_s =~ m/^([A-Z]+)(\d+).*?(\(.*\))|      # Match either strings like "MSCR0113 (PORT_H_01)" or
                            ^([A-Z]+)(\d+)|                 # "MSCR0533" or
                            ^([A-Z]+).*?(\(.*\))/x;         # "PES (PORT_H_15)"
                # Save Type A parts
                my $regType = $1;
                my $regNum = $2;
                my $regInfo = $3;
                # Save Type B parts
                if (!defined $regType)
                {
                    $regType = $4;
                    $regNum = $5;
                    $regInfo = "";
                }
                # Save Type C parts
                if (!defined $regType)
                {
                    $regType = $6;
                    $regNum = 0;
                    $regInfo = $7;
                }

                # (NOTE: Intended difference between device families)
                if ($regType =~ /^MPGPDO/)
                {
                    # Handle MSCR address deviations of Dev4
                    my $regName_s = sprintf("%-8s    (PORT_%s)", "MPGPDO$port_s", $portAddress_Ph->{$port_s}{'Name'});
                    if (!defined($regTable_Pa->[$pb_idx]{$port_s}{$regName_s}))
                    {
                        # Init with Reset value
                        $regTable_Pa->[$pb_idx]{$port_s}{$regName_s} = $machineReg_Ph->{'MPGPDO'}{'RESETVALUE'};
                    }

                    if ($regName_s ne $reg_s)
                    {
                        # Combine MPGPDOx registers (e.g. 'MPGPDO20 (PORT_W)' bitwise OR with 'MPGPDO20 (PORT_X)')
                        $regTable_Pa->[$pb_idx]{$port_s}{$regName_s} |= $regTable_Pa->[$pb_idx]{$port_s}{$reg_s};
                        # Delete this MPGPDO register name
                        delete($regTable_Pa->[$pb_idx]{$port_s}{$reg_s});
                    }
                }
                elsif ($regType =~ /^MSCR/)
                {
                    my $virtualPort = int($regNum / 16);
                    # Insert new virtual Port for signal requests using Input Multiplexer MSCR register (512-1203)
                    # (Hint: Multiplexer signal requests are already located in the right port number)

                    if ($regNum >= 512)
                    {
                        my $baseMSCR = $regNum - ($regNum % 16);
                        # Remember each used Port in PB invariant help hash %portAddress_h
                        $portAddress_Ph->{$virtualPort}{'Idx'} = 1;
                        $portAddress_Ph->{$virtualPort}{'Name'} = "MSCR" . $baseMSCR . "-MSCR" . ($baseMSCR + 15);
                        $portAddress_Ph->{$virtualPort}{'BaseAddress'} = "SIUL2_PD.MSCR[$baseMSCR]";
                        $portInitCfg_Ph->{$pb_idx}{$virtualPort} = 1;
                    }
                }
                elsif ($regType =~ /^PES/)
                {
                    # Eval information from virtual PES register
                    $reg_s =~ m/PES \((\w+)\)/;
                    my $PESpin = $1;
                    # Keep record of PES pins per PB configuration
                    if (!defined $PES_h{$pb_idx}{"Num"})
                    {
                        $PES_h{$pb_idx}{"Num"} = 1;
                    }
                    else
                    {
                        $PES_h{$pb_idx}{"Num"}++;
                    }
                    # Add pin to PES hash
                    my $numPES = $PES_h{$pb_idx}{"Num"};
                    $PES_h{$pb_idx}{$numPES}{'Pin'} = $PESpin;
                    $PES_h{$pb_idx}{$numPES}{'PinId'} = $regTable_Pa->[$pb_idx]{$port_s}{$reg_s};
                    # Delete virtual PES register
                    delete($regTable_Pa->[$pb_idx]{$port_s}{$reg_s});
                }
                elsif ($regType =~ /^EIRQ/)
                {
                    # Eval information from virtual EIRQ register
                    $regTable_Pa->[$pb_idx]{$port_s}{$reg_s} =~ m!^([A-Za-z0-9_]+)\/  (?# Module name)
                                                                   ([A-Za-z0-9_]+)\/  (?# Callback function)
                                                                   (RISE|FALL|EDGE)$  (?# Trigger mode)
                                                                !x;
                    my $EIRQmodule_s = $1;
                    my $EIRQfunction_s = $2;
                    my $EIRQtrigger_s = $3;
                    # (NOTE: Intended difference between device families)
                    $reg_s =~ m/(\w+) \((\w+)\)/;
                    my $EIRQnum = $1;
                    my $EIRQpin = $2;
                    # Delete virtual EIRQ register
                    delete($regTable_Pa->[$pb_idx]{$port_s}{$reg_s});

                    # Add callback function pointer to EIRQ hash
                    # (NOTE: Intended difference between device families)
                    my $int_s = $EIRQrequestOutput_h{$EIRQnum};     # Get Interrupt Request number for EIRQx
                    $EIRQ_h{$pb_idx}{$int_s}{$EIRQnum}{'Callback'} = "${EIRQmodule_s}_${EIRQfunction_s}";
                    $EIRQ_h{$pb_idx}{$int_s}{$EIRQnum}{'Pin'} = "$EIRQpin";
                    $EIRQ_h{$pb_idx}{$int_s}{$EIRQnum}{'Trigger'} = "$EIRQtrigger_s";

                    # Add module header for callback function
                    if (!defined $EIRQheaderCache_h{"$EIRQmodule_s"})
                    {
                        $EIRQheaderCache_h{"$EIRQmodule_s"} = 1;
                        $genC_EIRQfunction_s .= "#include \"${EIRQmodule_s}.h\"\n";
                    }

                    # Remember virtual Port for EIRQ configuration in PB invariant help hash %portAddress_h
                    if (!defined($portAddress_Ph->{256}))
                    {
                        # Update maximum Port number
                        $$maxPort_Ps = 256 if (256 > $$maxPort_Ps);
                        $portAddress_Ph->{256}{'Idx'} = 1;
                        $portAddress_Ph->{256}{'Name'} = "SIUL EIRQ configuration";
                        # SIUL2 Base Address
                        $portAddress_Ph->{256}{'BaseAddress'} = "SIUL2_PD";
                    }
                    # Remember virtual Port for EIRQ configuration in PB dependant help hash %portInitCfg_h
                    $portInitCfg_Ph->{$pb_idx}{256} = 1;
                }
            }
        }
        # Close inner array
    }
    # Close outer array

    #-------------------------------------------------------------------------------------------------------------------
    # Create Register Init structure

    # Loop over all PB configurations
    foreach my $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        $pbRegInitCfg_s .= "    // Register init configuration for PostBuild variant $pbDataSetInfo_Ph->{$pb_idx}\n"
                         . "    (const Port_Prv_RegInitCfg_tst []) {\n";

        # Because of newly inserted virtual Ports for the MSCR Input multiplexer registers do:
        # 1. Recalculate number of configured/used ports for this PostBuild configuration
        $pbNumPorts_Ph->{$pb_idx} = keys %{$portInitCfg_Ph->{$pb_idx}};
        # 2. Recalculate Base Adress index
        my $port_idx = 0;
        foreach $port_s (sort {$a <=> $b} keys %{$portAddress_Ph})
        {
            # Write Port Index into Address helper hash
            $portAddress_Ph->{$port_s}{'Idx'} = $port_idx++;
        }

        # Loop over all used ports from the lowest to highest
        foreach $port_s (sort { $a <=> $b } (keys %{$portInitCfg_Ph->{$pb_idx}}))
        {
            my $regArray_s = "";
            my $regBitmap_s = 0;
            my $address_s;
            # Loop over all calculated SFR registers
            foreach my $reg_s ( sort($sortByRegister keys %{$regTable_Pa->[$pb_idx]{$port_s}}) )
            {
                # (NOTE: Intended difference between device families)
                my $valReg_s = $regTable_Pa->[$pb_idx]{$port_s}{$reg_s};
                # Extract parts from key in Register table
                $reg_s =~ m/^([A-Z]+)(\d+).*?(\(.*\))|      # Match either strings like "MSCR0113 (PORT_H_01)" or
                            ^([A-Z]+)(\d+)|                 # "MSCR0533" or
                            ^([A-Z]+).*?(\(.*\))/x;         # "PES (PORT_H_15)"
                # Save Type A parts
                my $regType = $1;
                my $regNum = $2;
                my $regInfo = $3;
                # Save Type B parts
                if (!defined $regType)
                {
                    $regType = $4;
                    $regNum = $5;
                    $regInfo = "";
                }
                # Save Type C parts
                if (!defined $regType)
                {
                    $regType = $6;
                    $regNum = 0;
                    $regInfo = $7;
                }
                $regInfo =~ s/ MSCR deviation//;
                # Fill bitmap
                if ($regType =~ /MPGPDO/)
                {
                    # Set Bit 0 (MPGPDOx register is always positioned at position 0)
                    $regBitmap_s |= 0x1;
                    $regInfo = " " . $regInfo;
                }
                elsif ($machineReg_Ph->{$regType}{ID} > 16)
                {
                    # Registers used for External Interrupt Requests
                    # Use Bit position defined in machineReg hash
                    $regBitmap_s |= 1 << $machineReg_Ph->{$regType}{ID};
                    $regInfo = " " . $regInfo;
                }
                else
                {
                    # Calculate MSCRx position relative to port base address
                    my $regOffset;
                    if ( ($regNum < 512) && ($portAddress_Ph->{$port_s}{'Name'} !~ m/deviation$/) )     # Don't handle Dev4 MSCR deviations here
                    {
                        my $portBaseAddress_s = GetPortBaseAddress($portAddress_Ph->{$port_s}{'Name'}, $machineBaseAddress_Ph);
                        $regOffset = $regNum - $portBaseAddress_s;
                    }
                    elsif ( ($regNum < 512) && ($regInfo =~ m/PORT_(\w)_(\d+)/) )
                    {
                        # Handle MSCR address deviations of Dev4
                        # Simply use pin number as offset for Bitmap
                        $regOffset = $2;
                    }
                    else    # $regNum >= 512 & Handle Dev4 MSCR deviations here
                    {
                        $regOffset = $regNum % 16;
                    }
                    # Set MSCRx Bit (MSCR registers are positioned after the MPGPDO register position => x + 1)
                    $regBitmap_s |= 1 << ($regOffset + 1);
                }

                $regArray_s .= sprintf("                0x%08Xu,  // %-20s  %08b %08b %08b %08b b\n",
                                       $valReg_s,                              # SFR value
                                       sprintf("%s%-4u %s", $regType, $regNum, $regInfo),   # // SFR register
                                       (($valReg_s << 0) >> 24) & 0x000000FF,  # // value 1st 8 bits
                                       (($valReg_s << 8) >> 24) & 0x000000FF,  # // value 2nd 8 bits
                                       (($valReg_s << 16) >> 24) & 0x000000FF, # // value 3rd 8 bits
                                       (($valReg_s << 24) >> 24) & 0x000000FF  # // value 4th 8 bits
                                      );
            }
            $regArray_s =~ s/,( +\/\/.*){0,1}$/ $1/;    # ISO-C: Delete last comma but retain comment
            if ($portAddress_Ph->{$port_s}{'Name'} =~ /^MSCR/)
            {
                $address_s = "Base Address index of Input Multiplexer " . $portAddress_Ph->{$port_s}{'Name'};
            }
            elsif ($portAddress_Ph->{$port_s}{'Name'} =~ /^EIRQ/)
            {
                $address_s = "Base Address index of External Interrupt Request configuration";
            }
            elsif ($portAddress_Ph->{$port_s}{'Name'} =~ /^[A-Z]$|^[A-Z] MSCR deviation/)     # e.g. "X"
            {
                $address_s = "Base Address index of PORT_" . $portAddress_Ph->{$port_s}{'Name'};
            }
            else                                                        # Handle Dev4 MSCR deviations
            {                                                           # (e.g. "PORT_X MSCR deviation")
                $address_s = "Base Address index of " . $portAddress_Ph->{$port_s}{'Name'};
            }
            $pbRegInitCfg_s .= sprintf("        {\n" .
                                       "            %-5s    // $address_s\n" .
                                       "            0x%05X, // Bitmap of used registers %08b %08b %08b %08b b\n" .
                                       "            (const uint32[]) {     // SFR register value array:\n",
                                       sprintf("%d,", $portAddress_Ph->{$port_s}{'Idx'}),
                                       $regBitmap_s,
                                       (($regBitmap_s << 0) >> 24) & 0x000000FF,   # // value 1st 8 bits
                                       (($regBitmap_s << 8) >> 24) & 0x000000FF,   # // value 2nd 8 bits
                                       (($regBitmap_s << 16) >> 24) & 0x000000FF,  # // value 3rd 8 bits
                                       (($regBitmap_s << 24) >> 24) & 0x000000FF); # // value 4th 8 bits
            $regArray_s = "                /* Port is correctly initialised using reset values */\n" if ($regArray_s eq "");
            $pbRegInitCfg_s .= $regArray_s;
            $pbRegInitCfg_s .= sprintf("            }\n" .
                                       "        },\n");
        }
        # Close inner array
        $pbRegInitCfg_s =~ s/,$//;      # ISO-C: Delete last comma
        $pbRegInitCfg_s .= "    },\n";
    }
    # Close outer array
    $pbRegInitCfg_s =~ s/,$//;          # ISO-C: Delete last comma
    $pbRegInitCfg_s .= "};\n\n";
    $pbRegInitCfg_s .= <<EOT;
#define PORT_STOP_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

EOT
    #-------------------------------------------------------------------------------------------------------------------
    # Create table of pins for Port Emergency Stop feature

    my $numPESmax = 0;
    my $numPES;
    # Evaluate maximum number of PES pins used over all PB configurations
    # Loop over all PB configurations
    foreach my $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        $numPES = $PES_h{$pb_idx}{"Num"};
        $numPES = 0 if (!defined $PES_h{$pb_idx}{"Num"});
        $numPESmax = $numPES if ($numPES > $numPESmax)
    }

    # Define for PORT_NUM_PES_PINS
    my @header = ("key", "val");            # Header names defining columns of define table
    my @data;                               # Array buffer containing data for defines
    @data = (["PORT_NUM_PES_PINS", $numPESmax]);
    $genH_PEStable_s .= conf_process::GetCDefine("Define for PORT_NUM_PES_PINS",
                                                      \@header,
                                                      \@data);

    if($numPESmax > 0)
    {
        $genC_PEStable_s .= "const Port_PinType Port_Prv_PESpins_au16[Port_Cfg_NrPbCfg_e][$numPESmax] =\n{\n";
        # Loop over all PB configurations
        foreach my $pb_idx (sort(keys %$pbDataSetInfo_Ph))
        {
            $genC_PEStable_s .= "    // Port Emergency Stop pin table of PostBuild variant $pbDataSetInfo_Ph->{$pb_idx}\n" .
                                    "    {\n";
            #foreach my $pin_s (keys %PES_h{$pb_idx})
            for my $numPES (1..$numPESmax)
            {
                if (!defined $PES_h{$pb_idx}{$numPES})
                {
                    $genC_PEStable_s .= "        PORT_PIN_MAX_ID + 1,\n";
                }
                else
                {
                    $genC_PEStable_s .= "        $PES_h{$pb_idx}{$numPES}{'PinId'},  // " .
                                        sprintf("(0x%X) Id for Pin %s\n", $PES_h{$pb_idx}{$numPES}{'PinId'}, $PES_h{$pb_idx}{$numPES}{'Pin'});
                }
            }
            $genC_PEStable_s .= "    },\n";
        }
        $genC_PEStable_s =~ s/,$//;     # ISO-C: Delete last comma
        $genC_PEStable_s .= "};\n\n";

        $genH_PEStable_s .= "/* Port Emergency Stop pin table Extern Declaration */\n";

        $genH_PEStable_s .= "extern const Port_PinType Port_Prv_PESpins_au16[Port_Cfg_NrPbCfg_e][$numPESmax];\n"
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Create Pointer table for Callback Functions of External Interrupt Requests

    $genC_EIRQfunction_s .= <<EOT;

#define PORT_START_SEC_FAST_CONST_32
#include "Port_Cfg_MemMap.h"

EOT

    # (NOTE: Intended difference between device families)
    $genC_EIRQfunction_s .= "static void (* const Port_Prv_EIRQcallback_aacpfct[Port_Cfg_NrPbCfg_e][12])(void) =\n{\n";
    # Loop over all PB configurations
    foreach my $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        $genC_EIRQfunction_s .= "    // External Interrupt Request table for Callbacks of PostBuild variant $pbDataSetInfo_Ph->{$pb_idx}\n" .
                                "    {\n";
        for my $numEIRQ (0..11)
        {
            # Load Callback Function, Pin & Trigger (from either Interrupt 0 or 1 storage)
            my $callbackFuncPtr_s = $EIRQ_h{$pb_idx}{0}{"EIRQ$numEIRQ"}{'Callback'};
            $callbackFuncPtr_s    = $EIRQ_h{$pb_idx}{1}{"EIRQ$numEIRQ"}{'Callback'} if (!defined $callbackFuncPtr_s);
            my $callbackPin_s     = $EIRQ_h{$pb_idx}{0}{"EIRQ$numEIRQ"}{'Pin'};
            $callbackPin_s        = $EIRQ_h{$pb_idx}{1}{"EIRQ$numEIRQ"}{'Pin'} if (!defined $callbackPin_s);
            my $callbackTrigger_s = $EIRQ_h{$pb_idx}{0}{"EIRQ$numEIRQ"}{'Trigger'};
            $callbackTrigger_s    = $EIRQ_h{$pb_idx}{1}{"EIRQ$numEIRQ"}{'Trigger'} if (!defined $callbackTrigger_s);
            if (!defined $callbackFuncPtr_s)
            {
                $genC_EIRQfunction_s .= "        NULL_PTR,\n";
            }
            else
            {
                $genC_EIRQfunction_s .= "        &$callbackFuncPtr_s,  // EIRQ$numEIRQ: Callback for $callbackPin_s on $callbackTrigger_s\n";
            }
        }
        $genC_EIRQfunction_s =~ s/,$//; # ISO-C: Delete last comma
        $genC_EIRQfunction_s .= "    },\n";
    }
    $genC_EIRQfunction_s =~ s/,$//;     # ISO-C: Delete last comma
    $genC_EIRQfunction_s .= "};\n\n";

    $genC_EIRQfunction_s .= <<EOT;

#define PORT_STOP_SEC_FAST_CONST_32
#include "Port_Cfg_MemMap.h"

EOT

    #-------------------------------------------------------------------------------------------------------------------
    # Create ISR wrapper functions for Callback Functions of External Interrupt Requests

    # (NOTE: Intended difference between device families)
    $genH_EIRQfunction_s .= <<EOT;
/* EIRQ wrapper function Extern Declaration */
#define PORT_START_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"

extern void Port_Prv_EIRQ0_Isr(void);
extern void Port_Prv_EIRQ1_Isr(void);

#define PORT_STOP_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"

EOT

    $genC_EIRQfunction_s .= <<"ISR_CODE";
#define PORT_START_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"

/* ISR wrapper for EIRQ0 */
void Port_Prv_EIRQ0_Isr(void)
{
    uint8_least  idxEIF_qu8;
    uint16_least maskEIF_qu16;
    /* Loop over EIF0-EIF5 bits in SIUL2_DISR0 (DMA/Interrupt Status Flag Register0) register */
    for (idxEIF_qu8 = 0uL; idxEIF_qu8 <= 5uL; idxEIF_qu8++)
    {
        maskEIF_qu16 = (1uL << idxEIF_qu8);
        // Check for pending IRQ (EIFx bit is set in SIUL2_DISR0)
        if ((SIUL2_PD.DISR0 & maskEIF_qu16) != 0uL)
        {
            // Acknowledge IRQ (Set EIFx bit in SIUL2_DISR0)
            SIUL2_PD.DISR0 = maskEIF_qu16;
            // Start callback function
            if (Port_Prv_EIRQcallback_aacpfct[Port_Prv_PbCfg_en][idxEIF_qu8] != NULL_PTR)
            {
                (void)(*Port_Prv_EIRQcallback_aacpfct[Port_Prv_PbCfg_en][idxEIF_qu8])();
            }
        }
    }
}

/* ISR wrapper for EIRQ1 */
void Port_Prv_EIRQ1_Isr(void)
{
    uint8_least  idxEIF_qu8;
    uint16_least maskEIF_qu16;
    /* Loop over EIF8-EIF11 bits in SIUL2_DISR0 (DMA/Interrupt Status Flag Register0) register */
    for (idxEIF_qu8 = 8uL; idxEIF_qu8 <= 11uL; idxEIF_qu8++)
    {
        maskEIF_qu16 = 1uL << idxEIF_qu8;
        // Check for pending IRQ (EIFx bit is set in SIUL2_DISR0)
        if ((SIUL2_PD.DISR0 & maskEIF_qu16) != 0uL)
        {
            // Acknowledge IRQ (Set EIFx bit in SIUL2_DISR0)
            SIUL2_PD.DISR0 = maskEIF_qu16;
            // Start callback function
            if (Port_Prv_EIRQcallback_aacpfct[Port_Prv_PbCfg_en][idxEIF_qu8] != NULL_PTR)
            {
                (void)(*Port_Prv_EIRQcallback_aacpfct[Port_Prv_PbCfg_en][idxEIF_qu8])();
            }
        }
    }
}

#define PORT_STOP_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"
ISR_CODE

    my $genC_FeatureCode_s = $genC_PEStable_s . $genC_EIRQfunction_s;
    my $genH_FeatureCode_s = $genH_PEStable_s . $genH_EIRQfunction_s;
    return (\$pbRegInitCfg_s, \$genC_FeatureCode_s, \$genH_FeatureCode_s);
}

sub WarnDriverStrength
{
    my $PBCfg_s             = shift;
    my $Connector_s         = shift;
    my $SignalName_s        = shift;
    my $DriverStrengthOrg_s = shift;
    my $DriverStrengthNew_s = shift;

    print "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n";
    print "X Warning $SignalName_s (${Connector_s}) in postbuild config ${PBCfg_s}.\n";
    print "X Driver strength $DriverStrengthOrg_s is changed to $DriverStrengthNew_s\n";
    print "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n";
}

# Calculate SFR register values needed to initialise given signal
# (NOTE: Intended difference between device families)
sub CalculateRegVal
{
    my $machineSubType_Ps = shift;          # Machine subtype string
    my $regTable_Pa = shift;                # Register value table
    my $machineReg_Ph = shift;              # Machine Register value hash
    my $machineBaseAddress_Ph = shift;      # Machine Port Base Address hash
    my $machineExtIntReq_Ph = shift;        # Machine External Interrupt Request Connection hash
    my $portPinData_Pa = shift;             # Table storing PortPin data needed for runtime API's
    my $pb_idx = shift;                     # index of PB conf.
    my $pin_Ph = shift;                     # Pointer into pin info hash
    my $bootCtrlForward_Ph = shift;         # BootCtrl Forward hash
    my $SigStatus = shift;                  # Is it an active or passive signal this is needed for UpdateRegisterInfo

    my $port_s = $pin_Ph->{'PortPinHwPort'};
    my $pin_s  = $pin_Ph->{'PortPinHwPin'};

    my $OERC = undef;                       # Output Edge Rate Control (Driver strength)
                                            #   000 Weak
                                            #   001 Medium
                                            #   010 Strong
                                            #   011 Very strong [Maximum]
    my $ODC = undef;                        # Output Drive Control
                                            #   000 Output buffer disabled
                                            #   001 Open-drain
                                            #   010 Push-pull
                                            #   011 Open-source
                                            #   100 Microsecond Channel LVDS
                                            #   101 DigRF LVDS)
    my $SMC = undef;                        # Safe Mode Control
                                            # [low active / 1 means feature is disabled /
                                            #  Reset value is 0 for Analog Input Pins and 1 for all other pins]
    my $APC = undef;                        # Analog Pad Control
    my $ILS = undef;                        # Input Level Selection
                                            #   00 Automotive
                                            #   01 TTL
                                            #   10 LVDS
                                            #   11 CMOS
    my $IBE = 1;                            # Input Buffer Enable
                                            # This is set to 1 be able to see a conflict if an none ADC signal
                                            # is configured on the same port pin with an ADC signal. The old
                                            # implementaion would not realize this and the none ADC signal would not work anymore
    my $HYS = undef;                        # Input Hysteresis
    my $WPDE = undef;                       # Weak Pulldown Enable
    my $WPUE = undef;                       # Weak Pullup Enable
    my $INVout_s = undef;                   # Invert Out
    my $SSS = undef;                        # Source Signal Select (Multiplexer) [0 = GPIO]
    my $SSSin_s = undef;
    my $INVin_s = 0;                        # Invert In -> Set default value (do not invert) since this is only used for
                                            # MSCR512- MSCR1023 (Input Multiplexer) where only one config can exist
                                            # No overwrite problem handling like for $OERC
    my $regName_s = "";
    my $regNameIn_s = "";
    my $numMSCRout;
    my $numMSCRin = -1;
    my $valMSCRin;
    my $numMSCRinit = -1;
    my $valMSCRinit;
    my $sssMSCRinit;
    my $numMPGPDO_s;
    my $valMPGPDO_s;

    my ($reg_s, $valReg_s);                 # SFR Register and Register value
    my $valCharacteristic;                  # Store Input & Output Characteristic config bits
    my $valCharacteristicInput;
    my $valCharacteristicOutput;
    my $bitPos_s;

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];  # Parent % Self function name

    # Evaluate Port mode function stored in PortPinInitialMode hash
    # The mode is derived from PortPinInitialMode and machineDesc hash

    # Validate $SigStatus parameter
    if(($SigStatus ne "ActiveSignal") && ($SigStatus ne "PassiveSignal"))
    {
        conf_process::Exit("Port: CalculateRegVal invalid Parameter for \$SigStatus: $SigStatus");
    }

    # Extract PortPinIntialMode string from hash
    my @initialMode_a = keys %{$pin_Ph->{'PortPinInitialMode'}};
    my $initialMode_s = "@initialMode_a";
    if ( defined $pin_Ph->{'PortPinInitialMode'}{$initialMode_s} &&
         defined $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'MSCR'} &&
         defined $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'SSS'} )
    {
        $numMSCRinit = $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'MSCR'};
        $sssMSCRinit = $pin_Ph->{'PortPinInitialMode'}{$initialMode_s}{'SSS'};
    }
    else
    {
        print("ERROR Port #U26: Unexpected case for PortPinInitialMode @ " . Dumper($pin_Ph));
    }

    #
    # SIUL2 Masked Parallel GPIO Pad Data Out Register (SIUL2_MPGPDO0-SIUL2_MPGPDO31)
    #

    # Set Initialisation Level Value for Output Pins and Direction changeable pins
    if (($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_OUT/) || ($pin_Ph->{'PortPinDirectionChangeable'}))
    {
        # Determine MPGPDOx register responsible for current port
        # (Note: Parallel registers for Port access are not affected by the Dev4 MSCR numbering scheme deviations)
        $pin_Ph->{'PortPinHwPortBaseReg'} =~ m/\[(\d+)\]/;          # Matches the MSCR number in e.g. 'SIUL2_PD.MSCR[128]'
        my $regNumBase_s = $1;
        my $regNum_s = $regNumBase_s + $pin_s;
        # Get pin offset for MPGPDO access
        # (e.g. R_01 is pin 1 but has offset 2 because MPGPDO15 starts with pin 240 and R_01 is pin 242)
        my $pinNum_s = $regNum_s % 16;
        # Get MPGPDOx register number
        $numMPGPDO_s = int($regNum_s / 16);
        my $portMPGPDO_s = $port_s;
        # Because of the Dev4 MSCR deviations another MPGPDOx register might be neccessary for initialization
        # (e.g. for T_15 it is MPGPDO18 instead of MPGPDO17)
        $portMPGPDO_s = $numMPGPDO_s if ($portMPGPDO_s != $numMPGPDO_s);
        $regName_s = sprintf("%-8s    (PORT_%s)", "MPGPDO$numMPGPDO_s", substr($pin_Ph->{'PortPinHwPortName'},0,1));

        if (!defined($regTable_Pa->[$pb_idx]{$portMPGPDO_s}{$regName_s}))
        {
            # Init with Reset value
            $regTable_Pa->[$pb_idx]{$portMPGPDO_s}{$regName_s} = $machineReg_Ph->{'MPGPDO'}{'RESETVALUE'};
        }

        for ($pin_Ph->{'PortPinLevelValue'})
        {
            if    (/PORT_PIN_LEVEL_HIGH/) { $valMPGPDO_s = 1 << (31-$pinNum_s) | 1 << (31-($pinNum_s+16)); }
            elsif (/PORT_PIN_LEVEL_LOW/)  { $valMPGPDO_s = 0; }
            else
            {
                print("ERROR Port #U21: Unexpected value for PortPinLevelValue @ " . Dumper($pin_Ph));
            }
        }

        # Modify MPGPDO register
        $regTable_Pa->[$pb_idx]{$portMPGPDO_s}{$regName_s} |= $valMPGPDO_s;
    }

    #
    # Multiplexed Signal Configuration Registers (SIUL2_MSCR0 - SIUL2_MSCR511)
    #

    # Determine MSCRx register responsible for current pin
    $numMSCRout = GetMscrAddress($pin_Ph->{'PortPinHwPortName'}, $pin_s, $machineBaseAddress_Ph);
    $regName_s = sprintf("MSCR%04u (PORT_%s_%02u)", $numMSCRout, substr($pin_Ph->{'PortPinHwPortName'},0,1), $pin_Ph->{'PortPinHwPin'});

    # Start workaround for CSCRM00636246
    ####################################

    if(($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_IN/) || ($pin_Ph->{'PortPinDirectionChangeable'}))
    {
        if( defined $pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_ETH'}     ||
            defined $pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_ERAY'}    ||
            defined $pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_DSADC'}   ||
            defined $pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_ADC'}
        )
        {
            # disable hysteresis
            $HYS = 0;
        }
        else
        {
            # enable hysteresis
            $HYS = 1;
        }
    }

    # End workaround for CSCRM00636246
    ##################################

    # Evaluate Pin Features
    # This is always evaluated here for input and output. A BiDir configuration contains an input and an output
    # signal with the same signal name. So when switched to input all the possible input features
    # for the input signal needs to be present.
    foreach my $FeatureTag_s (keys %{$pin_Ph->{'PortPinFeatures'}})
    {
        # Evaluate Pad Input Level features
        if    ($FeatureTag_s =~ /PORT_PIN_FEATURE_INPUT_AUTOMOTIVE/)    { $ILS = 0x00; }
        elsif ($FeatureTag_s =~ /PORT_PIN_FEATURE_INPUT_TTL/)           { $ILS = 0x01; }
        elsif ($FeatureTag_s =~ /PORT_PIN_FEATURE_INPUT_LVDS/)          { $ILS = 0x02; }
        elsif ($FeatureTag_s =~ /PORT_PIN_FEATURE_INPUT_CMOS/)          { $ILS = 0x03; }
        # Evaluate Input Hysteresis feature
        elsif ($FeatureTag_s =~ /PORT_PIN_FEATURE_INPUT_HYS/)           { $HYS = 1;    }
        # Evaluate Input Invertation feature
        elsif ($FeatureTag_s =~ /PORT_PIN_FEATURE_INPUT_INV/)           { $INVin_s = 1;  }
        # Evaluate Output Invertation feature
        elsif ($FeatureTag_s =~ /PORT_PIN_FEATURE_OUTPUT_INV/)          { $INVout_s = 1; }
    }

    # Always Evaluate Input Characteristic configuration because of
    # For input only : It is always important
    # For BiDir      : It is always important
    # For output only: It can be important for ex. if OPENDRAIN and PULLUP is configured
    #
    # But here it needs to be ensured that the output config is choosen and keeps active
    # and is not overwritten by a later initialized input signal on the same pin
    # with different pull configuration
    # -> UpdateRegisterInfo which is called later takes care of this
    {
        my $CharInput_s =  $pin_Ph->{'PortPinCharacteristicInput'};

        if    ($CharInput_s =~ /^PORT_PIN_CHARACTERISTIC_INPUT_NOPULL(_DEFAULT)?$/)   { $WPDE = 0; $WPUE = 0; }
        elsif ($CharInput_s =~ /^PORT_PIN_CHARACTERISTIC_INPUT_PULLUP(_DEFAULT)?$/)   { $WPDE = 0; $WPUE = 1; }
        elsif ($CharInput_s =~ /^PORT_PIN_CHARACTERISTIC_INPUT_PULLDOWN(_DEFAULT)?$/) { $WPDE = 1; $WPUE = 0; }
        else
        {
            print("ERROR Port #U24: Unexpected value for PortPinCharacteristicInput @ " . Dumper($pin_Ph));
        }
    }

    # $valCharacteristicInput is used for the characteristic byte. See end of the sub.
    $valCharacteristicInput = $WPDE | ($WPUE << 1);

    # Disable the output buffer if the ActiveSignal is an input signal
    # -> If output buffer is enabled the inout signal is not usable
    if (($SigStatus eq "ActiveSignal") && ($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_IN/) )
    {
        $ODC = 0x00;
    }

    if ($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_OUT/)
    {
        # Set Output Multiplexer to mode defined in PortPinInitialMode
        $SSS = $sssMSCRinit;

        # Evaluate Output Characteristic configuration
        for ($pin_Ph->{'PortPinCharacteristicOutput'})
        {
            if    (/PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN/) { $ODC = 0x01; }
            elsif (/PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL/)  { $ODC = 0x02; }
            else
            {
                print("ERROR Port #U25: Unexpected value for PortPinCharacteristicOutput @ " . Dumper($pin_Ph));
            }
        }

        # ToDo: Maybe this can be removed later. MSC mode could automatically trigger LVDS, DIGRF mode could automatically trigger DIGRF here
        if ( ( defined($pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_MSC'}) ||
               defined($pin_Ph->{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_MSC'}) )
             &&
             ( defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_LVDS'}) ||
               defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_OUTPUT_LVDS'}) ) )
        {
            $ODC = 0x04;
        }
        elsif ( ( defined($pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_DIGRF'}) ||
                  defined($pin_Ph->{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_DIGRF'}) )
                &&
                ( defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_LVDS'}) ||
                  defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_OUTPUT_LVDS'}) ) )
        {
            $ODC = 0x05;
        }
        $valCharacteristicOutput = $ODC;
    }

    # Calculate driver strength for output signals and also for direction changeable signals. Otherwise a
    # PORT_PIN_DIRECTION_IN signal with PortPinDirectionChangeable would not have the correct driver strength.
    if (($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_OUT/) || ($pin_Ph->{'PortPinDirectionChangeable'}))
    {
        if ($$machineSubType_Ps =~ /^MCU_RB_JDP_UC1_DEV3_LQFP$/)
        {
            # ToDo: Remove the following workaround for port output impedance ASAP!
            # according to an Email from Eugen Becker the following port pins have a different driver strength setting
            # see Errata e3790
            #
            #   Mapping Case    OERC                Affected Ports
            #                   VS  S     M     W
            #   1               -   01    00    -   PM[6:8]
            #   2               -   10/00 11    01  PA[0,3,10:13,15], PB[8:9,11], PC[2,4:7,9], PD[0:5,8,14], PE[5,7:9], PF[4:5, 8:12,14], PG[15], PH[0:1,3:8,14]
            #   3               -   -     01    00  PA[1:2,4], PB[10], PC[0,1,3,8,12], PD[9:10,12:13,15], PE[0:4,6,10:11], PF[0:3,6,7,15], PG[0,13:14], PH[2,9:13,15], PI[8:13], PJ[0:15], PK[12:15], PL[0:15], PM[0:3,9:10]
            #   4               -   00/11 01/10 -   PA[5:9,14], PC[10:11,13:15], PD[6:7], PE[12], PF[13], PI[14:15], PM[4:5]

            my %getPinsForWorkAround_ch =
            (
                A => { 0 => "2", 1 => "3", 2 => "3", 3 => "2", 4 => "3", 5 => "4", 6 => "4", 7 => "4", 8 => "4", 9 => "4", 10 => "2", 11 => "2", 12 => "2", 13 => "2", 14 => "4", 15 => "2", },
                B => {                                                                                 8 => "2", 9 => "2", 10 => "3", 11 => "2",                                             },
                C => { 0 => "3", 1 => "3", 2 => "2", 3 => "3", 4 => "2", 5 => "2", 6 => "2", 7 => "2", 8 => "3", 9 => "2", 10 => "4", 11 => "4", 12 => "3", 13 => "4", 14 => "4", 15 => "4", },
                D => { 0 => "2", 1 => "2", 2 => "2", 3 => "2", 4 => "2", 5 => "2", 6 => "4", 7 => "4", 8 => "2", 9 => "3", 10 => "3",            12 => "3", 13 => "3", 14 => "2", 15 => "3", },
                E => { 0 => "3", 1 => "3", 2 => "3", 3 => "3", 4 => "3", 5 => "2", 6 => "3", 7 => "2", 8 => "2", 9 => "2", 10 => "3", 11 => "3", 12 => "4",                                  },
                F => { 0 => "3", 1 => "3", 2 => "3", 3 => "3", 4 => "2", 5 => "2", 6 => "3", 7 => "3", 8 => "2", 9 => "2", 10 => "2", 11 => "2", 12 => "2", 13 => "4", 14 => "2", 15 => "3", },
                G => { 0 => "3",                                                                                                                            13 => "3", 14 => "3", 15 => "2", },
                H => { 0 => "2", 1 => "2", 2 => "3", 3 => "2", 4 => "2", 5 => "2", 6 => "2", 7 => "2", 8 => "2", 9 => "3", 10 => "3", 11 => "3", 12 => "3", 13 => "3", 14 => "2", 15 => "3", },
                I => {                                                                                 8 => "3", 9 => "3", 10 => "3", 11 => "3", 12 => "3", 13 => "3", 14 => "4", 15 => "4", },
                J => { 0 => "3", 1 => "3", 2 => "3", 3 => "3", 4 => "3", 5 => "3", 6 => "3", 7 => "3", 8 => "3", 9 => "3", 10 => "3", 11 => "3", 12 => "3", 13 => "3", 14 => "3", 15 => "3", },
                K => {                                                                                                                           12 => "3", 13 => "3", 14 => "3", 15 => "3", },
                L => { 0 => "3", 1 => "3", 2 => "3", 3 => "3", 4 => "3", 5 => "3", 6 => "3", 7 => "3", 8 => "3", 9 => "3", 10 => "3", 11 => "3", 12 => "3", 13 => "3", 14 => "3", 15 => "3", },
                M => { 0 => "3", 1 => "3", 2 => "3", 3 => "3", 4 => "4", 5 => "4", 6 => "1", 7 => "1", 8 => "1", 9 => "3", 10 => "3",                                                        },
            );

            if (exists($getPinsForWorkAround_ch{$pin_Ph->{'PortPinHwPortName'}}{$pin_Ph->{'PortPinHwPin'}}))
            {
                my $MappingCase_s = $getPinsForWorkAround_ch{$pin_Ph->{'PortPinHwPortName'}}{$pin_Ph->{'PortPinHwPin'}};

                if ($MappingCase_s eq "1")
                {
                    # Evaluate PortPinStrength configuration
                    if($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_WEAK/)
                    {
                        $OERC = 0x0; # Not supported is mapped to MEDIUM
                        # Suppress warning when driver strength was not explicitely configured
                        if($pin_Ph->{'PortPinStrength'} !~ /PORT_PIN_STRENGTH_WEAK_DEFAULT/)
                        {
                            WarnDriverStrength($pin_Ph->{'PbCfgShortName'}, $pin_Ph->{'PortPinHwConnector'}, $pin_Ph->{'PortPinShortName'}, $pin_Ph->{'PortPinStrength'}, "PORT_PIN_STRENGTH_MEDIUM" );
                        }
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_MEDIUM/)
                    {
                        $OERC = 0x0;
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_STRONG/)
                    {
                        $OERC = 0x1;
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_MAXIMUM/)
                    {
                        $OERC = 0x1; # Not supported is mapped to STRONG
                        WarnDriverStrength($pin_Ph->{'PbCfgShortName'}, $pin_Ph->{'PortPinHwConnector'}, $pin_Ph->{'PortPinShortName'}, $pin_Ph->{'PortPinStrength'}, "PORT_PIN_STRENGTH_STRONG" );
                    }
                    else
                    {
                        print("ERROR Port #U27: Unexpected value for PortPinStrength @ " . Dumper($pin_Ph));
                    }
                }
                elsif ($MappingCase_s eq "2")
                {
                    # Evaluate PortPinStrength configuration
                    if($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_WEAK/)
                    {
                        $OERC = 0x1;
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_MEDIUM/)
                    {
                        $OERC = 0x3;
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_STRONG/)
                    {
                        $OERC = 0x0;
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_MAXIMUM/)
                    {
                        $OERC = 0x0; # Not supported is mapped to STRONG
                        WarnDriverStrength($pin_Ph->{'PbCfgShortName'}, $pin_Ph->{'PortPinHwConnector'}, $pin_Ph->{'PortPinShortName'}, $pin_Ph->{'PortPinStrength'}, "PORT_PIN_STRENGTH_STRONG" );
                    }
                    else
                    {
                        print("ERROR Port #U27: Unexpected value for PortPinStrength @ " . Dumper($pin_Ph));
                    }
                }
                elsif ($MappingCase_s eq "3")
                {
                    # Evaluate PortPinStrength configuration
                    if($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_WEAK/)
                    {
                        $OERC = 0x0;
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_MEDIUM/)
                    {
                        $OERC = 0x1;
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_STRONG/)
                    {
                        $OERC = 0x1; # Not supported is mapped to MEDIUM
                        WarnDriverStrength($pin_Ph->{'PbCfgShortName'}, $pin_Ph->{'PortPinHwConnector'}, $pin_Ph->{'PortPinShortName'}, $pin_Ph->{'PortPinStrength'}, "PORT_PIN_STRENGTH_MEDIUM" );
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_MAXIMUM/)
                    {
                        $OERC = 0x1; # Not supported is mapped to MEDIUM
                        WarnDriverStrength($pin_Ph->{'PbCfgShortName'}, $pin_Ph->{'PortPinHwConnector'}, $pin_Ph->{'PortPinShortName'}, $pin_Ph->{'PortPinStrength'}, "PORT_PIN_STRENGTH_MEDIUM" );
                    }
                    else
                    {
                        print("ERROR Port #U27: Unexpected value for PortPinStrength @ " . Dumper($pin_Ph));
                    }
                }
                elsif ($MappingCase_s eq "4")
                {
                    # Evaluate PortPinStrength configuration
                    if($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_WEAK/)
                    {
                        $OERC = 0x1; # Not supported is mapped to MEDIUM
                        # Suppress warning when driver strength was not explicitely configured
                        if($pin_Ph->{'PortPinStrength'} !~ /PORT_PIN_STRENGTH_WEAK_DEFAULT/)
                        {
                            WarnDriverStrength($pin_Ph->{'PbCfgShortName'}, $pin_Ph->{'PortPinHwConnector'}, $pin_Ph->{'PortPinShortName'}, $pin_Ph->{'PortPinStrength'}, "PORT_PIN_STRENGTH_MEDIUM" );
                        }
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_MEDIUM/)
                    {
                        $OERC = 0x1;
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_STRONG/)
                    {
                        $OERC = 0x0;
                    }
                    elsif($pin_Ph->{'PortPinStrength'} =~ /PORT_PIN_STRENGTH_MAXIMUM/)
                    {
                        $OERC = 0x0; # Not supported is mapped to STRONG
                        WarnDriverStrength($pin_Ph->{'PbCfgShortName'}, $pin_Ph->{'PortPinHwConnector'}, $pin_Ph->{'PortPinShortName'}, $pin_Ph->{'PortPinStrength'}, "PORT_PIN_STRENGTH_STRONG" );
                    }
                    else
                    {
                        print("ERROR Port #U27: Unexpected value for PortPinStrength @ " . Dumper($pin_Ph));
                    }
                }
            }
            else
            {
                # PortPin can't be used as an output
                print "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n";
                print "X Warning " . $pin_Ph->{'PortPinShortName'} . " " . $pin_Ph->{'PortPinHwConnector'} . " in postbuild config " . $pin_Ph->{'PbCfgShortName'} . " can't be used as an Output\n";
                print "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n";
            }
        }
        else
        {
            # Evaluate PortPinStrength configuration
            for ($pin_Ph->{'PortPinStrength'})
            {
                if    (/PORT_PIN_STRENGTH_WEAK/)    { $OERC = 0x00; }
                elsif (/PORT_PIN_STRENGTH_MEDIUM/)  { $OERC = 0x01; }
                elsif (/PORT_PIN_STRENGTH_STRONG/)  { $OERC = 0x02; }
                elsif (/PORT_PIN_STRENGTH_MAXIMUM/) { $OERC = 0x03; }
            }
        }
    }

    # If Direction Output or Direction changeable
    if ( ($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_OUT/) ||
         ($pin_Ph->{'PortPinDirectionChangeable'}) )
    {
        # Evaluate PortEmergencyStop feature for Output Pins
        if (defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_OUTPUT_PORT_EMERGENCY_STOP'}))
        {
            $SMC = 0;
            # Create virtual PES register
            # (-> generate c-table with used PES pins)
            $regTable_Pa->[$pb_idx]{$port_s}{"PES ($pin_Ph->{'PortPinHwConnector'})"} = $pin_Ph->{'PortPinId'};
        }
    }

    # If InitialMode or an alternative Mode is PORT_PIN_MODE_INPUT_ADC or PORT_PIN_MODE_INPUT_DSADC
    if ( ($initialMode_s =~ /PORT_PIN_MODE_INPUT_ADC/ ) ||
         ($initialMode_s =~ /PORT_PIN_MODE_INPUT_DSADC/ ) ||
         (defined $pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_ADC'}) ||
         (defined $pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_DSADC'}) )
    {
        $APC = 1;

        # Errata 8023: ADC pins with IBE=1 configuration potentially allows the pin voltage
        # level to drift and may cause extra current on the High Voltage Power Supply for
        # Input/Output pins. The magnitude of the current depends on the voltage level of
        # the pin. No extra current will exist if the pin voltage is meeting the Voltage
        # Input Hi level (VIH) and the Voltage Input Low level (VIL) specifications for
        # all automotive/CMOS/TTL levels

        # Disable Input Buffer because of errata
        $IBE = 0;
    }

    # check if feature tag PORT_PIN_FEATURE_NO_INIT is set
    # --> if yes skip calculation of the following bitfields
    if(!exists $pin_Ph->{PortPinFeatures}{PORT_PIN_FEATURE_NO_INIT})
    {

        # Update resiter info with the information which is currently available. The register content is calculated
        # after the call to CalculateRegVal since only then we have all needed information together
        UpdateRegisterInfo("OERC",   $OERC,     $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("ODC",    $ODC,      $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("SMC",    $SMC,      $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("APC",    $APC,      $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("ILS",    $ILS,      $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("IBE",    $IBE,      $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("HYS",    $HYS,      $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("WPDE",   $WPDE,     $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("WPUE",   $WPUE,     $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("INVout", $INVout_s, $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
        UpdateRegisterInfo("SSS",    $SSS,      $regTable_Pa, $pb_idx, $port_s, $regName_s, $pin_Ph, $SigStatus);
    }

    # Gather BootCtrl Forward information
    # If tag PORT_PIN_FEATURE_BOOTCTRL_FORWARD is set, set marker for current MSCR register to be able to
    # store the register value of the current MSCR to $bootCtrlForward_Ph later when the calculation is complete
    # (outside of this sub)
    if (defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BOOTCTRL_FORWARD'}))
    {
        $regTable_Pa->[$pb_idx]{$port_s}{$regName_s . "_RAW"}{BootCtrlForward}{PortPinShortName} = $pin_Ph->{'PortPinShortName'};
        $regTable_Pa->[$pb_idx]{$port_s}{$regName_s . "_RAW"}{BootCtrlForward}{PinRef}           = $pin_Ph;
    }

    #---------------------------------------------------------------------------------------------------------------
    # Evaluate Callback ISR feature
    if (defined $pin_Ph->{'PortPinCallbackISRDefinition'})
    {
        my $valEIRQenable_s;
        my $valEIRQrise_s = 0;
        my $valEIRQfall_s = 0;
        my $numEIF_s;

        my $regNameEIRQ_s = $machineExtIntReq_Ph->{$pin_Ph->{'PortPinHwConnector'}};
        # Create virtual EIRQ register
        $regTable_Pa->[$pb_idx]{$port_s}{"$regNameEIRQ_s ($pin_Ph->{'PortPinHwConnector'})"} = $pin_Ph->{'PortPinCallbackISRDefinition'};
        $regNameEIRQ_s =~ m/(\d+)$/;
        $numEIF_s = $1;

        # Use Virtual Port 256 which is higher than every other used Port
        # (including those used for "Handle Dev4 MSCR deviations")
        if (!defined($regTable_Pa->[$pb_idx]{256}{DIRER0}))
        {
            # Init with Reset value
            $regTable_Pa->[$pb_idx]{256}{DIRER0} = $machineReg_Ph->{'DIRER'}{'RESETVALUE'};
            $regTable_Pa->[$pb_idx]{256}{IREER0} = $machineReg_Ph->{'IREER'}{'RESETVALUE'};
            $regTable_Pa->[$pb_idx]{256}{IFEER0} = $machineReg_Ph->{'IFEER'}{'RESETVALUE'};
        }

        # Update EIRQ registers:
        #   DMA/Interrupt Request Enable Register 0 (SIUL2_DIRER0)
        #   DMA/Interrupt Request Select Register 0 (SIUL2_DIRSR0) (Not needed, Interrupt is default)
        #   Interrupt Rising-Edge Event Enable Register 0 (SIUL2_IREER0)
        #   Interrupt Falling-Edge Event Enable Register 0 (SIUL2_IFEER0)
        $valEIRQenable_s = 1 << $numEIF_s;
        $regTable_Pa->[$pb_idx]{256}{DIRER0} |= $valEIRQenable_s;
        for ($pin_Ph->{'PortPinCallbackISRDefinition'})
        {
            if (/\/(RISE|EDGE)$/) { $valEIRQrise_s = 1 << $numEIF_s };
            if (/\/(FALL|EDGE)$/) { $valEIRQfall_s = 1 << $numEIF_s };
        }
        $regTable_Pa->[$pb_idx]{256}{IREER0} |= $valEIRQrise_s;
        $regTable_Pa->[$pb_idx]{256}{IFEER0} |= $valEIRQfall_s;
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Also Evaluate Output characteristic for Input signals which are either PortPinDirectionChangeable or Bidir Port Pin's

    if ( ( $pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_IN/ ) &&
         ( $pin_Ph->{'PortPinDirectionChangeable'} ||
           defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_INPUT'}) ||
           defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_OUTPUT'})
         ) )
    {
        # Evaluate Output Characteristic configuration
        for ($pin_Ph->{'PortPinCharacteristicOutput'})
        {
            if    (/PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN/) { $ODC = 0x01; }
            elsif (/PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL/)  { $ODC = 0x02; }
            else
            {
                print("ERROR Port #U25: Unexpected value for PortPinCharacteristicOutput @ " . Dumper($pin_Ph));
            }
        }

        # ToDo: Maybe this can be removed later. MSC mode could automatically trigger LVDS, DIGRF mode could automatically trigger DIGRF here
        if ( ( defined($pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_MSC'}) ||
               defined($pin_Ph->{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_MSC'}) )
             &&
             ( defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_LVDS'}) ||
               defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_OUTPUT_LVDS'}) ) )
        {
            $ODC = 0x04;
        }
        elsif ( ( defined($pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_DIGRF'}) ||
                  defined($pin_Ph->{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_DIGRF'}) )
                &&
                ( defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_LVDS'}) ||
                  defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_OUTPUT_LVDS'}) ) )
        {
            $ODC = 0x05;
        }
        $valCharacteristicOutput = $ODC;
    }

    #
    # Multiplexed Signal Configuration Registers for Multiplexed Input Selection (SIUL2_MSCR512 - SIUL2_MSCR1023)
    #

    # Determine MSCRx register responsible for current pin
    # $numMSCRinit = MSCR number of initial mode configuration
    # $numMSCRout  = MSCR number of the register which is responsible for the hardware pin (output) < 512
    if ($numMSCRinit != $numMSCRout)
    {
        $numMSCRin = $numMSCRinit;
        $SSSin_s = $sssMSCRinit;
    }
    $regNameIn_s = sprintf("MSCR%04u", $numMSCRin);

    # In case of an Alternate Input Function $numMSCRin will be set (current config is config for input multiplexer)
    if ($numMSCRin != -1)
    {
        $valMSCRin = ($INVin_s << 31-16) | ($SSSin_s << 31-31);

        my $virtualPort = int($numMSCRin / 16);
        # Insert new virtual Port for signal requests using Input Multiplexer MSCR register (512-1203)

        # Generate error if value already exists and is different from current one.
        # For an input multiplexer there is only one configuration which makes sense.
        if ((defined $regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s}) &&
            ($regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s} ne $valMSCRin))
        {
            Port_EcucProc::DebugPrint("\$regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s} =", sprintf("0x%04X [INV=$INVin_s|SSS=%02d] overwrite by $pin_Ph->{'PortPinShortName'} ($initialMode_s)", $valMSCRin, $SSSin_s), "L2 T0");
            # Update Problem array
            my $problemLevel_s = 'Error Port #E20';
            my $message_s = "#\n" .
                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   Notification that parts of the configuration have been overwritten by \"$pin_Ph->{'PortPinShortName'}\" ($initialMode_s)\n" .
                    "#\n" .
                    "#   For details scan Port_Log.txt for \'overwrite\'!\n" .
                    "#\n" .
                    "#   Configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                    "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                    "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                    "#\n" .
                    "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                    "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                    "#\n";
            my %problem_h =
            (
                'Level' => $problemLevel_s,
                'Message' => $message_s,
                'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
            );
            push(@Port_EcucProc::problem_a, \%problem_h);
        }
        else
        {
            Port_EcucProc::DebugPrint("\$regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s} =", sprintf("0x%04X [INV=$INVin_s|SSS=%02d] $pin_Ph->{'PortPinShortName'} ($initialMode_s)", $valMSCRin, $SSSin_s), "L2 T0");

            # Store SFR value in table
            $regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s} = $valMSCRin;
        }

        # Gather BootCtrl Forward information
        if (defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BOOTCTRL_FORWARD'}))
        {
            # Address is filled in later after GenerateConfigData() run
            $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pb_idx}{$regNameIn_s}{'PinRef'} = $pin_Ph;
            $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pb_idx}{$regNameIn_s}{'Mask'}   = 0xFFFFFFFF;
            $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pb_idx}{$regNameIn_s}{'Value'}  = $valMSCRin;
        }
    }

    foreach my $tmpMode_s (keys %{$pin_Ph->{'PortPinModes'}{'Input'}})
    {
        # Determine MSCRx register responsible for current pin mode
        $numMSCRin = $pin_Ph->{'PortPinModes'}{'Input'}{$tmpMode_s}{'MSCR'};
        if ( ($numMSCRin != $numMSCRout) && ($tmpMode_s ne $initialMode_s) )
        {
            $SSSin_s = $pin_Ph->{'PortPinModes'}{'Input'}{$tmpMode_s}{'SSS'};
            $regNameIn_s = sprintf("MSCR%04u", $numMSCRin);

            $valMSCRin = ($INVin_s << 31-16) | ($SSSin_s << 31-31);

            my $virtualPort = int($numMSCRin / 16);
            # Insert new virtual Port for signal requests using Input Multiplexer MSCR register (512-1203)

            # Generate error if value already exists and is different from current one.
            # For an input multiplexer there is only one configuration which makes sense.
            if ((defined $regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s}) &&
                ($regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s} ne $valMSCRin))
            {
                Port_EcucProc::DebugPrint("\$regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s} =", sprintf("0x%04X [INV=$INVin_s|SSS=%02d] overwrite by $pin_Ph->{'PortPinShortName'} ($initialMode_s)", $valMSCRin, $SSSin_s), "L2 T0");
                # Update Problem array
                my $problemLevel_s = 'Error Port #E20';
                my $message_s = "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Notification that parts of the configuration have been overwritten by \"$pin_Ph->{'PortPinShortName'}\" ($initialMode_s)\n" .
                        "#\n" .
                        "#   For details scan Port_Log.txt for \'overwrite\'!\n" .
                        "#\n" .
                        "#   Configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
                        "#      --> PortConfigSet       \"$pin_Ph->{'PbCfgShortName'}\"\n" .
                        "#          +--> PortContainer  \"$pin_Ph->{'PortContainerShortName'}\"\n" .
                        "#\n" .
                        "#   configuration file: $pin_Ph->{'PortContainer_FileRef'}\n" .
                        "#   module description: $pin_Ph->{'PortContainer_Module'}\n" .
                        "#\n";
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => $message_s,
                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                );
                push(@Port_EcucProc::problem_a, \%problem_h);
            }
            else
            {
                Port_EcucProc::DebugPrint("\$regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s} =", sprintf("0x%04X [INV=$INVin_s|SSS=%02d] $pin_Ph->{'PortPinShortName'} ($tmpMode_s)", $valMSCRin, $SSSin_s), "L2 T0");

                # Store SFR value in table
                $regTable_Pa->[$pb_idx]{$virtualPort}{$regNameIn_s} = $valMSCRin;
            }
        }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # For mode and direction changeable PortPin's store supported Output Modes in $portPinData_Pa Array
    # (NOTE: Intended difference between device families)

    if ( $pin_Ph->{'PortPinModeChangeable'} ||
         $pin_Ph->{'PortPinDirectionChangeable'} )
    {
        # Note: Will be later sorted and stored by sequence defined in %portPinMode_h
        foreach my $tmpMode_s (keys %{$pin_Ph->{'PortPinModes'}{'Output'}})
        {
            # ToDo: This exist check can be removed when JDP validation is implemented
            # (because then modes like PORT_PIN_MODE_OUTPUT_GTM_MSCR127_SSS8 which are not in the %portPinMode_h are
            #  exchanged with known ones like PORT_PIN_MODE_OUTPUT_GTM)
            if (exists($portPinMode_h{$tmpMode_s}))
            {
                $portPinData_Pa->[$pb_idx][$pin_Ph->{'PortPinId'}]{'OUTPUT_MODE'}{$portPinMode_h{$tmpMode_s}} = $pin_Ph->{'PortPinModes'}{'Output'}{$tmpMode_s}{'SSS'};
            }
        }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # For IFX: In order to support direction switches store Characteristic for PortPinDirectionChangeable and Bidir Port Pin's
    # For JDP it is not necessary, because both Output & Input characteristics can be initialised at the same time.
    # Here it is only used to allow switching between different characteristics for signals on the same pin
    # (NOTE: Intended difference between device families)

    if ( $pin_Ph->{'PortPinDirectionChangeable'} ||
         defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_INPUT'}) ||
         defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_OUTPUT'}) )
    {
        # For direction changeable PortPin's store Input & Output Characteristic in $portPinData_Pa Array
        # this information is PortPin container specific (stored for each pin shortname)
        # DirectionChangeable Signals            : Only one PortPin shortname
        # Output and Input signal on the same pin: More than one PortPin shortname
        #
        # $valCharacteristicInput                : PullUp, PullDown config
        # $valCharacteristicOutput               : OpenDrain, PushPull config
        $valCharacteristic = $valCharacteristicInput | ($valCharacteristicOutput << 4);
        $portPinData_Pa->[$pb_idx][$pin_Ph->{'PortPinId'}]{'CHAR'} = $valCharacteristic;
    }
}

# Calculate SFR register values for SIUL multiplexer
sub CalculateMultiplexerRegVal
{
    my $regTable_Pa = shift;    # Register value table
    my $pb_idx      = shift;    # index of PB conf.
    my $mux_Ph      = shift;    # Pointer into multiplexer info hash

    my $port_s      = $mux_Ph->{'PortMuxHwPort'};
    my $numMSCRinit = $mux_Ph->{'PortMuxHwPortReg'};
    my $sssMSCRinit = $mux_Ph->{'PortMuxHwPortFunction'};

    my $regName_s   = sprintf("MSCR%04u", $numMSCRinit);


    #---------------------------------------------------------------------------------------------------------------
    # Handle MSCR registers for Multiplexed Input Selection (SIUL2_MSCR512 - SIUL2_MSCR1023) of multiplexer requests

    $regTable_Pa->[$pb_idx]{$port_s}{$regName_s} = $sssMSCRinit << 31-31;
}

# Calculates the final MSCR register value based on the information generated by UpdateRegisterInfo
sub CalcFinalRegVal
{
    my $RegisterInfo_ph  = shift;
    my $MSCRNumber_s     = shift; # will be used in future to select the correct reset value

    # ToDo use correct register init value, since there is a difference between
    # Normal GPIO   -> 0x00090000; # IBE, WPUE
    # ADC only pins -> 0x000C0000; # IBE, HYS
    # the choosen reset value of 0x00890000 is taken to be as close as possible to the previous solution
    # at the end it needs to be discussed how to handle the SMC bit, since it seems to be different reset values
    # for different jdp devices / cuts
    # -> Maybe SMC should be always writen with 1 -> Safe Mode Control not active
    #    as long as the feature tag PORT_PIN_FEATURE_OUTPUT_PORT_EMERGENCY_STOP is not set

    # SMC, IBE, WPUE are set
    my $MSCRResetValue_s = 0x00890000;

    if (defined $RegisterInfo_ph->{OERC})
    {
        $MSCRResetValue_s &= 0x8FFFFFFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{OERC} << (31-3);
    }
    if (defined $RegisterInfo_ph->{ODC})
    {
        $MSCRResetValue_s &= 0xF8FFFFFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{ODC} << (31-7);
    }
    if (defined $RegisterInfo_ph->{SMC})
    {
        $MSCRResetValue_s &= 0xFF7FFFFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{SMC} << (31-8);
    }
    if (defined $RegisterInfo_ph->{APC})
    {
        $MSCRResetValue_s &= 0xFFBFFFFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{APC} << (31-9);
    }
    if (defined $RegisterInfo_ph->{ILS})
    {
        $MSCRResetValue_s &= 0xFFCFFFFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{ILS} << (31-11);
    }
    if (defined $RegisterInfo_ph->{IBE})
    {
        $MSCRResetValue_s &= 0xFFF7FFFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{IBE} << (31-12);
    }
    if (defined $RegisterInfo_ph->{HYS})
    {
        $MSCRResetValue_s &= 0xFFFBFFFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{HYS} << (31-13);
    }
    if (defined $RegisterInfo_ph->{WPDE})
    {
        $MSCRResetValue_s &= 0xFFFDFFFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{WPDE} << (31-14);
    }
    if (defined $RegisterInfo_ph->{WPUE})
    {
        $MSCRResetValue_s &= 0xFFFEFFFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{WPUE} << (31-15);
    }
    if (defined $RegisterInfo_ph->{INVout})
    {
        $MSCRResetValue_s &= 0xFFFF7FFF;
        $MSCRResetValue_s |= $RegisterInfo_ph->{INVout} << (31-16);
    }
    if (defined $RegisterInfo_ph->{SSS})
    {
        $MSCRResetValue_s &= 0xFFFFFF00;
        $MSCRResetValue_s |= $RegisterInfo_ph->{SSS} << (31-31);
    }

    return $MSCRResetValue_s;
}

# Updates the passed $BitFieldName_s with $BitFieldVal_s if it is defined and stores it under
# $Result_pa->[$pb_idx]{$port_s}{$regName_s . "_RAW"}{$BitFieldName_s} = $BitFieldVal_s
# Special care is taken for WPDE WPUE and ODC see comments in code
sub UpdateRegisterInfo
{
    my $BitFieldName_s      = shift;
    my $BitFieldVal_s       = shift;
    my $Result_pa           = shift;
    my $pb_idx_s            = shift;
    my $port_s              = shift;
    my $regName_s           = shift;
    my $pin_Ph              = shift;
    my $SigStatus_s         = shift;

    if (defined $BitFieldVal_s)
    {
        if(!defined $Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{$BitFieldName_s})
        {
            # the bitfield does not exist -> so store new setting
            $Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{$BitFieldName_s} = $BitFieldVal_s;

            # store references to original configuration for possible later warning generation
            push(@{$Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{"SrcInfo"}{$BitFieldName_s}}, $pin_Ph);
        }
        elsif($Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{$BitFieldName_s} eq $BitFieldVal_s)
        {
            # New config is equal to existing one -> can be ignored but
            # store references to configuration for possible later warning generation
            push(@{$Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{"SrcInfo"}{$BitFieldName_s}}, $pin_Ph);
        }
        else
        {
            # the bitfield has already a different configuration

            # for WPDE, WPUE and ODC we need to take special care since this bitield can be different
            # if an input and an output signal is on the same pin.
            # The ActiveSignal signal is choosen for initialisation
            if (($BitFieldName_s eq "WPDE") || ($BitFieldName_s eq "WPUE") || ($BitFieldName_s eq "ODC"))
            {
                if($SigStatus_s eq "ActiveSignal")
                {
                    $Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{$BitFieldName_s} = $BitFieldVal_s;
                }

                # Generate warning because of different bitfield values.
                # If it is an ODC bitfield of an active signal do not generate a warning,
                # since this is an intended behaviour for ex.
                # an input signal FOO and an output/direction changeable signal BAR whit feature tag BiDirIn
                if(!(($BitFieldName_s eq "ODC") && ($SigStatus_s eq "ActiveSignal")))
                {
                    # At this point, there must be a previous config present which has already configured WPDE and WPUE
                    # maybe because of a default config PORT_PIN_CHARACTERISTIC_INPUT_PULLUP_DEFAULT.
                    # generate info for this now
                    foreach my $SrcInfo_ph (@{$Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{"SrcInfo"}{$BitFieldName_s}})
                    {
                        my $problemLevel_s = 'WARN Port #W28';
                        my $message_s = "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . "\n" .
                                "#\n" .
                                "#   Different PortPinCharacteristicInput configuration for an input and output signal on the same pin\n" .
                                "#   To remove the warning:\n" .
                                "#   Make PortPinCharacteristicInput equal for all input and output signals\n" .
                                "#\n" .
                                "#   The configured PortPinCharacteristicInput for \"$SrcInfo_ph->{'PortPinShortName'}\"\n" .
                                "#   will be ignored and the configuration of the output signal which is configured for\n" .
                                "#   PortContainer: $SrcInfo_ph->{PortContainerShortName}\n" .
                                "#   Pin          : $SrcInfo_ph->{PortPinHwPin}\n" .
                                "#   will be used.\n" .
                                "#\n" .
                                "#   Configuration of PortPin \"$SrcInfo_ph->{'PortPinShortName'}\" ($SrcInfo_ph->{'PortPinHwConnector'}) in\n" .
                                "#      --> PortConfigSet       \"$SrcInfo_ph->{'PbCfgShortName'}\"\n" .
                                "#          +--> PortContainer  \"$SrcInfo_ph->{'PortContainerShortName'}\"\n" .
                                "#\n" .
                                "#   configuration file: $SrcInfo_ph->{'PortContainer_FileRef'}\n" .
                                "#   module description: $SrcInfo_ph->{'PortContainer_Module'}\n" .
                                "#\n";
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => $message_s,
                            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                        );
                        push(@Port_EcucProc::problem_a, \%problem_h);
                    }
                }
            }
            elsif ($BitFieldName_s eq "HYS")
            {
                if($BitFieldVal_s eq 0)
                {
                    # If the new one is 0 --> disable HYS.
                    # This should overwrite the current config since for ex. a FlexRay pin and a normal input on the
                    # same pin is only usefull if the FelxRay works but FelxRay requires HYS = 0

                    # Overwrite the existing with the new one which is 0 (disable)
                    $Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{$BitFieldName_s} = $BitFieldVal_s;

                    foreach my $SrcInfo_ph (@{$Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{"SrcInfo"}{$BitFieldName_s}})
                    {
                        my $problemLevel_s = 'INFO Port #I04';
                        my $message_s = "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . "\n" .
                                "#\n" .
                                "#   HYS bit in MSCR register was overwritten.\n" .
                                "#\n" .
                                "#   Previous value: HYS = 1 (Input Hysteresis-Enabled)\n" .
                                "#   New value     : HYS = 0 (Input Hysteresis-Disabled)\n" .
                                "#\n" .
                                "#   Port Pin:\n" .
                                "#   PostBuild Config : $pin_Ph->{PbCfgShortName}\n" .
                                "#   PortContainer    : $pin_Ph->{PortContainerShortName}\n" .
                                "#   Pin              : $pin_Ph->{PortPinHwPin}\n" .
                                "#\n" .
                                "#   Previous config:\n" .
                                "#   PortContainer: $SrcInfo_ph->{PortPinShortName}\n" .
                                "#\n" .
                                "#   Current config:\n" .
                                "#   PortContainer: $pin_Ph->{'PortPinShortName'}\n" .
                                "#\n";
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => $message_s,
                            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                        );
                        push(@Port_EcucProc::problem_a, \%problem_h);
                    }
                }
                elsif($BitFieldVal_s eq 1)
                {
                    # since the old one is 0 (disabled) and the new one is 1 (enabled) we ignore it here.
                    # Reason is the same as above

                    foreach my $SrcInfo_ph (@{$Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{"SrcInfo"}{$BitFieldName_s}})
                    {
                        my $problemLevel_s = 'INFO Port #I05';
                        my $message_s = "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . "\n" .
                                "#\n" .
                                "#   HYS bit in MSCR register was ignored.\n" .
                                "#\n" .
                                "#   Previous value     : HYS = 0 (Input Hysteresis-Disabled)\n" .
                                "#   New value          : HYS = 1 (Input Hysteresis-Enabled)\n" .
                                "#\n" .
                                "#   Port Pin:\n" .
                                "#   PostBuild Config : $pin_Ph->{PbCfgShortName}\n" .
                                "#   PortContainer    : $pin_Ph->{PortContainerShortName}\n" .
                                "#   Pin              : $pin_Ph->{PortPinHwPin}\n" .
                                "#\n" .
                                "#   Previous config:\n" .
                                "#   PortContainer: $SrcInfo_ph->{PortPinShortName}\n" .
                                "#\n" .
                                "#   Current config:\n" .
                                "#   PortContainer: $pin_Ph->{'PortPinShortName'}\n" .
                                "#\n";
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => $message_s,
                            'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                            'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                            'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                            'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                        );
                        push(@Port_EcucProc::problem_a, \%problem_h);
                    }
                }
            }
            elsif ($BitFieldName_s eq "IBE")
            {
                # An ADC signal and a none ADC signal is configured to the same port pin. This leads to a conflict
                # of the IBE bit. ADC signals require IBE = 0 (see erratum 8023), while the default for all non ADC
                # signals was IBE=1. If IBE would now be set to 0 because an ADC signal also exists on this pin the
                # possibly existing use case to have an none ADC in paralell to an ADC would no longer work. Since nobody
                # knows if this use case exists at the time this erratum fixed was made, it is allowed and a
                # info message is generated.

                # Set IBE to 1 to enable the ADC AND none ADC function on that pin.
                $Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{$BitFieldName_s} = 1;

                # Generate Info for Errata 8023
                {
                    my @OtherSignalShortnames_a;

                    # Collect info of all other signals which are already configured on this port pin
                    foreach my $SrcInfo_ph (@{$Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{"SrcInfo"}{$BitFieldName_s}})
                    {
                        push(@OtherSignalShortnames_a, $SrcInfo_ph->{"PortPinShortName"});
                    }

                    my $problemLevel_s = 'INFO Port #I07';
                    my $message_s = "#\n" .
                            "# $problemLevel_s in configuration script of " . WhoAmI() . "\n" .
                            "#\n" .
                            "#   IBE (InputBufferEnabled) is set for an ADC port pin with an \n" .
                            "#   additional non ADC configuration (for ex. another Dio signal)\n" .
                            "#   This makes the port pin vulnerable for Errata 8023 (details see below)\n" .
                            "#\n" .
                            "#   Port Pin:\n" .
                            "#   PostBuild Config      : $pin_Ph->{PbCfgShortName}\n" .
                            "#   PortContainer         : $pin_Ph->{PortContainerShortName}\n" .
                            "#   PinShortname          : $pin_Ph->{PortPinShortName}\n" .
                            "#   Other PinShortname(s) : " . join(", ", @OtherSignalShortnames_a) . "\n" .
                            "#\n" .
                            "#   Errata 8023: ADC pins with IBE=1 configuration potentially allows the pin voltage\n" .
                            "#   level to drift and may cause extra current on the High Voltage Power Supply for\n" .
                            "#   Input/Output pins. The magnitude of the current depends on the voltage level of\n" .
                            "#   the pin. No extra current will exist if the pin voltage is meeting the Voltage\n" .
                            "#   Input Hi level (VIH) and the Voltage Input Low level (VIL) specifications for\n" .
                            "#   all automotive/CMOS/TTL levels.\n" .
                            "#\n".
                            "#   The only way to remove this Info is to remove the additional non ADC function\n" .
                            "#   from the pin.\n".
                            "#\n";
                    my %problem_h =
                    (
                        'Level' => $problemLevel_s,
                        'Message' => $message_s,
                        'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                        'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                        'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                        'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                    );
                    push(@Port_EcucProc::problem_a, \%problem_h);
                }
            }
            elsif($Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{$BitFieldName_s} ne $BitFieldVal_s)
            {
                # Existing bitfield content differs from new one
                # Should not occure but generate a warning here to inform the user
                my $PortPinShortName_s = "";

                # collect all involved signals for warning message
                foreach my $SrcInfo_ph (@{$Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{"SrcInfo"}{$BitFieldName_s}})
                {
                    $PortPinShortName_s .= "$SrcInfo_ph->{'PortPinShortName'}, ";
                }

                my $problemLevel_s = 'WARN Port #W11';
                my $message_s = "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . "\n" .
                        "#\n" .
                        "#   Parts of the configuration has been overwritten (BitField $BitFieldName_s in MSCR register)\n" .
                        "#   Check the following signals in:\n" .
                        "#\n" .
                        "#   Postbuild config   : $pin_Ph->{'PbCfgShortName'}\n" .
                        "#   Port Container     : $pin_Ph->{'PortContainerShortName'}\n" .
                        "#\n".
                        "#   The $BitFieldName_s bit of the following signal(s) are overwritten:\n" .
                        "#   PortPin ShortNames : $PortPinShortName_s\n" .
                        "#\n" .
                        "#   By signal -> $pin_Ph->{'PortPinShortName'}\n" .
                        "#   with $BitFieldName_s = $BitFieldVal_s\n" .
                        "#\n";
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => $message_s,
                    'PbCfgIdx' => $pin_Ph->{'PbCfgIdx'},
                    'PortContainerShortName' => $pin_Ph->{'PortContainerShortName'},
                    'PortPinHwConnector' => $pin_Ph->{'PortPinHwConnector'},
                    'PortPinShortName' => $pin_Ph->{'PortPinShortName'}
                );
                push(@Port_EcucProc::problem_a, \%problem_h);

                # to be closer to the behaviour of the the previous port software version we overwrite it here
                $Result_pa->[$pb_idx_s]{$port_s}{$regName_s . "_RAW"}{$BitFieldName_s} = $BitFieldVal_s;
            }
        }
    }
}

####################################################################################################
# The file must return true as the last statement to indicate successful execution to require
####################################################################################################
1;
