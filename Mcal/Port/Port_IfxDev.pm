#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************

package Port_IfxDev;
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
# (Note: This section must be in sync with all other IFX_MODE sections)
#        (Needs to be synchronous to Port Pin Mode defines in Port_IfxUc1.h)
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

    # 'PORT_PIN_MODE_LOOKUP_OUTPUT' =>  7,

    'PORT_PIN_MODE_OUTPUT_ADC'    =>  8,
    'PORT_PIN_MODE_OUTPUT_ASC'    =>  9,
    'PORT_PIN_MODE_OUTPUT_CAN'    => 10,
    'PORT_PIN_MODE_OUTPUT_DIGRF'  => 11,
    'PORT_PIN_MODE_OUTPUT_DSADC'  => 12,
    # 'PORT_PIN_MODE_OUTPUT_EMM'            # Only for JDP
    'PORT_PIN_MODE_OUTPUT_ERAY'   => 13,
    'PORT_PIN_MODE_OUTPUT_ETH'    => 14,
    'PORT_PIN_MODE_OUTPUT_EXTCLK' => 15,
    'PORT_PIN_MODE_OUTPUT_GTM'    => 16,
    'PORT_PIN_MODE_OUTPUT_I2C'    => 17,
    'PORT_PIN_MODE_OUTPUT_MSC'    => 18,
    'PORT_PIN_MODE_OUTPUT_PSI'    => 19,
    'PORT_PIN_MODE_OUTPUT_SCU'    => 20,
    'PORT_PIN_MODE_OUTPUT_SENT'   => 21,
    'PORT_PIN_MODE_OUTPUT_SPI'    => 22,

    # 'PORT_PIN_MODE_MAX_OUTPUT' => 22,

    'PORT_PIN_MODE_INPUT_ADC'     => 23,
    'PORT_PIN_MODE_INPUT_ASC'     => 24,    # Has also to be used for LIN pins
    'PORT_PIN_MODE_INPUT_CAN'     => 25,
    'PORT_PIN_MODE_INPUT_DIGRF'   => 26,
    'PORT_PIN_MODE_INPUT_DIO'     => 27,
    'PORT_PIN_MODE_INPUT_DSADC'   => 28,
    'PORT_PIN_MODE_INPUT_ERAY'    => 29,
    'PORT_PIN_MODE_INPUT_ETH'     => 30,
    'PORT_PIN_MODE_INPUT_GTM'     => 31,
    'PORT_PIN_MODE_INPUT_I2C'     => 32,
    'PORT_PIN_MODE_INPUT_MSC'     => 33,
    'PORT_PIN_MODE_INPUT_PSI'     => 34,
    'PORT_PIN_MODE_INPUT_SCU'     => 35,
    'PORT_PIN_MODE_INPUT_SENT'    => 36,
    'PORT_PIN_MODE_INPUT_SPI'     => 37,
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
    my $intSig_Pa = shift;                  # Port internal signal array (e.g. for pre-ini)
    my $intSig_ignore_Pa = shift;           # Ignored Port internal signal array
    my $pbDataSetInfo_Ph = shift;           # PostBuild Data Set hash
    my $machineDesc_Ph = shift;             # Machine Description hash
    my $machineBaseAddress_Ph = shift;      # Machine Port Base Address hash
    my $machineExtIntReq_Ph = shift;        # Machine External Interrupt Request Connection hash
    my $portPinData_Pa = shift;             # Table storing PortPin data needed for runtime API's

    my $pbSignal_Ph;                        # Used to store all hashes of one PB configuration of $signal_Pa
    my $pin_Ph;                             # Pointer to current Pin hash
    my $pb_idx;                             # PB index
    my $direction_s;                        # Pin direction
    my $mode_s;                             # Pin mode
    my $machine_Ph;                         # Pointer to current Pin in Machine description hash
    my $signal_ignore_s;                    # Ignore signal flag

    my %pinHw_h;                            # Hash of used (Input) Pin resources
    my %machinePins_h;                      # Lookup table HwConnector to PadNr
    my %intReq_h;                           # Hash of used External Request Unit resources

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

        # Empty ignored Port container hash
        my %portContainer_ignore_h;

        # Loop over all signals (sorted by Port and Pin)
        foreach my $sigName_s (sort $sortByPortPin (keys %$pbSignal_Ph))
        {
            $signal_ignore_s = 0;

            # Pointer to Pin Info Hash
            $pin_Ph = $pbSignal_Ph->{$sigName_s};

            #-----------------------------------------------------------------------------------------------------------
            # Parse Container ShortName

            # PortPin Container HwConnector naming convention check
            # (NOTE: Intended difference between device families)
            if ( $pin_Ph->{'PortContainerShortName'} !~ m/^Port_(\d{2})$/ )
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
                        "#      \"Port_xx\"   where \"xx\" are at least 2 digits (i.e. use leading zeroes)\n" .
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
            if ($pin_Ph->{'PortPinHwConnector'} =~ m/^(?:PORT|NULL)_\d{2}_\d{2}$/)
            {
                #-------------------------------------------------------------------------------------------------------
                # Validate HwConnector against PortContainer ShortName

                # Check if HwPort of this PortPin is same as the Port mentioned in the PortContainer ShortName
                # (NOTE: Intended difference between device families)
                $pin_Ph->{'PortContainerShortName'} =~ m/^Port_(.+)$/;
                my $PortContainer_Port_s = $1;
                # Convert to Integer for IFX ports
                $PortContainer_Port_s = int($PortContainer_Port_s);
                my $PinContainer_Port_s = $pin_Ph->{'PortPinHwPort'};

                if ($PortContainer_Port_s != $PinContainer_Port_s )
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
                            "#   PortContainer \"$pin_Ph->{'PortContainerShortName'}\" can only contain Pin's connected to this Port (\"PORT_" . sprintf("%02u", $PortContainer_Port_s) . "_yy\")!\n" .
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

                    if (!defined($machinePins_h{$pin_Ph->{'PortPinHwConnector'}}))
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
                    elsif (defined($machineDesc_Ph->{$machinePins_h{$pin_Ph->{'PortPinHwConnector'}}}{'Blacklist'}))
                    {
                        # Pin is blacklisted
                        # (Do not use for DGS projects as pin is not available for JDP & IFX)
                        # ToDo: Maybe at a later time introduce a NO_BLACKLIST feature tag, which can be used to overrule the blacklisting
                        $signal_ignore_s = 1;
                        # Update Problem array
                        my $problemLevel_s = 'ERROR Port #E34';
                        my %problem_h =
                        (
                            'Level' => $problemLevel_s,
                            'Message' => "#\n" .
                                "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                "#\n" .
                                "#   Port Pin is blacklisted. Usage prohibited!\n" .
                                "#     $pin_Ph->{'PortPinHwConnector'} not usable on DGS boards ($machineDesc_Ph->{$machinePins_h{$pin_Ph->{'PortPinHwConnector'}}}{'Blacklist'})\n" .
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
                        # Pointer to BGA Pin in Machine description hash
                        $machine_Ph = $machineDesc_Ph->{$machinePins_h{$pin_Ph->{'PortPinHwConnector'}}};

                        #---------------------------------------------------------------------------------------------------
                        # Store PortPinHwPortBaseReg

                        # (NOTE: Intended difference between device families)
                        # Store Px register for Port_X
                        # (Used as Port Base Address for address calculations)
                        $pin_Ph->{'PortPinHwPortBaseReg'} = sprintf("P%02u", $pin_Ph->{'PortPinHwPort'});

                        #---------------------------------------------------------------------------------------------------
                        # Store PadType

                        # (NOTE: Intended difference between device families)
                        # Used to set driver strength according to PadType
                        $pin_Ph->{'PadType'} = $machine_Ph->{'PadType'};

                        #---------------------------------------------------------------------------------------------------
                        # Validate PortPinDirection

                        # A first plausibility check of PortPinDirection takes place in PortProcess::GetConfig()
                        $direction_s = $direction_h{$pin_Ph->{'PortPinDirection'}};
                        if ( !defined($machine_Ph->{$direction_s})
                              ||
                             (scalar keys %{$machine_Ph->{$direction_s}} == 0) )
                        {
                            # Unsupported PortPinDirection
                            $signal_ignore_s = 1;
                            # Update Problem array
                            my $problemLevel_s = 'ERROR Port #E35';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   PortPinDirection not available on this hardware pin!\n" .
                                    "#     $pin_Ph->{'PortPinDirection'}\n" .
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
                        # Validate PortPinInitialMode and lookup PortPinModeFunction for an Output mode

                        # Extract PortPinIntialMode string from hash
                        my @initialMode_a = keys %{$pin_Ph->{'PortPinInitialMode'}};
                        my $initialMode_s = "@initialMode_a";

                        # Remove potential "DEFAULT" suffix
                        my $tmpInitialMode_s = $initialMode_s;
                        $tmpInitialMode_s =~ s/_DEFAULT//;
                        # Call this Raw InitialMode
                        my $rawInitialMode_s = $tmpInitialMode_s;

                        # Build list of valid modes for both directions
                        $tmpInitialMode_s =~ /^PORT_PIN_MODE_(INPUT|OUTPUT)/;
                        my $direction_s = ucfirst lc $1;
                        my %modeValid_h;
                        # Get list of valid input modes
                        $modeValid_h{'Input'}  = Port_EcucProc::GetValidModeList($machine_Ph, "Input");
                        # Get list of valid output modes and translate ALTx setting of PortPinInitialMode if available
                        $modeValid_h{'Output'} = Port_EcucProc::GetValidModeList($machine_Ph, "Output", \$tmpInitialMode_s);

                        # Get short mode string (ALTx settings are now translated)
                        $tmpInitialMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_([A-Z0-9]+)/;
                        $mode_s = $2;

                        # Rename mode in case workaround modes were used
                        if ($initialMode_s ne $tmpInitialMode_s)
                        {
                            $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s} = $pin_Ph->{'PortPinInitialMode'}{$initialMode_s};
                            delete($pin_Ph->{'PortPinInitialMode'}{$initialMode_s});
                            # Remember renaming
                            $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s}{'RENAMED'} = "$initialMode_s";
                        }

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
                                    "#   Available $direction_s modes are:\n" .
                                    ${$modeValid_h{$direction_s}} .
                                    "#\n" .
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

                        #---------------------------------------------------------------------------------------------------
                        # Check whether PortPinInitialMode is available on this hardware pin

                        if ( !$signal_ignore_s && !exists($machine_Ph->{$direction_s}{$mode_s}) )
                        {
                            # Unsupported PortPinInitialMode
                            $signal_ignore_s = 1;
                            my $modeString_s = $rawInitialMode_s;
                            # Inform user about translation of ALTx setting
                            $modeString_s = "$rawInitialMode_s (--> $tmpInitialMode_s)"  if ($initialMode_s =~ m/_ALT(\d+)$/);
                            # Update Problem array
                            my $problemLevel_s = 'ERROR Port #E36';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   PortPinInitialMode not available on this hardware pin!\n" .
                                    "#     $modeString_s\n" .
                                    "#\n" .
                                    "#   Available $direction_s modes are:\n" .
                                    ${$modeValid_h{$direction_s}} .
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
                        # Configured Mode is valid
                        elsif (!$signal_ignore_s)
                        {
                            if ($direction_s eq "Output")
                            {
                                my @validMode_a = keys %{$machine_Ph->{$direction_s}{$mode_s}};
                                if (scalar keys %{$machine_Ph->{$direction_s}{$mode_s}} == 1)
                                {
                                    # Extract single valid Mode function string from hash key
                                    my $validMode_s = "@validMode_a";
                                    # Store Multiplexer Value in PortPin Hash
                                    $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s} = $machine_Ph->{$direction_s}{$mode_s}{$validMode_s};
                                }
                                else
                                {
                                    if ($initialMode_s =~ m/_ALT(\d+)$/)
                                    {
                                        # Store Multiplexer Value in PortPin Hash
                                        $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s} = $1;
                                    }
                                    else
                                    {
                                        # Rate the different possibilities by matching the Mode Function Name with the PortPinShortName
                                        my $maxRatedFunction_s = Port_EcucProc::GetBestMatchingMuxFunctionName($pin_Ph, \@validMode_a);
                                        # Store Multiplexer Value in PortPin Hash
                                        $pin_Ph->{'PortPinInitialMode'}{$tmpInitialMode_s} = $machine_Ph->{$direction_s}{$mode_s}{$maxRatedFunction_s};
                                    }
                                }
                            }
                        }

                        # Check if the configured Mode is a depreceated direct Multiplexer setting (ALTx)
                        if ($initialMode_s =~ m/_ALT(\d+)$/)
                        {
                            # Direct multiplexer setting ALTx is depreceated
                            my $modeString_s = $rawInitialMode_s;
                            # Inform user about translation of ALTx setting
                            $modeString_s = "$rawInitialMode_s (--> $tmpInitialMode_s)" if ($rawInitialMode_s ne $tmpInitialMode_s);
                            # Extra hint to use PortPinRbModeFunction
                            my $hint_s = "";
                            $hint_s = "#   Either PortPinShortName should reflect desired pin mode function\n" .
                                      "#   Or use tag PortPinRbModeFunction to savely select a function out of these ambiguous Modes!\n" .
                                      "#\n" if ( ${$modeValid_h{$direction_s}} =~ /,/m);
                            # Update Problem array
                            my $problemLevel_s = 'WARN Port #W21';
                            my %problem_h =
                            (
                                'Level' => $problemLevel_s,
                                'Message' => "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   PortPinInitialMode with direct multiplexer setting \"ALTx\" is depreceated!\n" .
                                    "#     $modeString_s\n" .
                                    "#\n" .
                                    "#   Available $direction_s modes are:\n" .
                                    ${$modeValid_h{$direction_s}} .
                                    "#\n" .
                                    $hint_s .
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

                            # Build list of valid modes for direction
                            # (Do potential translation of workaround mode names (ALTx) into real mode names)
                            my $modeDirValidList_Ps = Port_EcucProc::GetValidModeList($machine_Ph, $tmpDir_s, \$tmpCurrentMode_s);

                            # Get short mode string (ALTx settings are now translated)
                            $tmpCurrentMode_s =~ m/^PORT_PIN_MODE_(INPUT|OUTPUT)_([A-Z0-9]+)/;
                            my $tmpMode_s = $2;

                            # Rename mode in case workaround mode is used
                            if ( $tmpCurrentMode_s ne $currentMode_s )
                            {
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$tmpCurrentMode_s} = $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s};
                                delete($pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s});
                                # Remember renaming
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$tmpCurrentMode_s}{'RENAMED'} = "$currentMode_s";
                            }

                            # First test if there are any valid modes for this direction
                            my $cntMachineModes_s = scalar keys %{$machine_Ph->{$tmpDir_s}};
                            if ($cntMachineModes_s == 0)
                            {
                                # Unsupported PortPinMode
                                $signal_ignore_s = 1;
                                my $otherDir_s = "Input";
                                $otherDir_s = "Output" if ($tmpDir_s eq "Input");
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E37';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   PortPinMode not available on this hardware pin!\n" .
                                        "#     $rawCurrentMode_s\n" .
                                        "#\n" .
                                        "#   No $tmpDir_s modes available. Valid $otherDir_s modes are:\n" .
                                        ${$modeValid_h{$otherDir_s}} .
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
                            # Second test if the configured Mode is invalid
                            elsif (!defined($machine_Ph->{$tmpDir_s}{$tmpMode_s}))
                            {
                                # Unsupported PortPinMode
                                $signal_ignore_s = 1;
                                # Update Problem array
                                my $problemLevel_s = 'ERROR Port #E38';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   PortPinMode not available on this hardware pin!\n" .
                                        "#     $rawCurrentMode_s\n" .
                                        "#\n" .
                                        "#   Available $tmpDir_s modes are:\n" .
                                        ${$modeValid_h{$tmpDir_s}} .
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
                            elsif (!$signal_ignore_s)
                            {
                                # Add valid PortPinMode to hash
                                $validModes_h{$tmpCurrentMode_s}{'Direction'} = $tmpDir_s;
                                $validModes_h{$tmpCurrentMode_s}{'Mode'} = $tmpMode_s;
                                $validModes_h{$tmpCurrentMode_s}{'RawMode'} = $rawCurrentMode_s;
                            }

                            # Check if the configured Mode is a depreceated direct Multiplexer setting (ALTx)
                            # (NOTE: Intended difference between device families)
                            if ($rawCurrentMode_s =~ m/_ALT(\d+)$/)
                            {
                                # Direct Multiplexer setting ALTx is depreceated
                                my $modeString_s = $rawCurrentMode_s;
                                # Inform user about translation of ALTx setting
                                $modeString_s = "$rawCurrentMode_s (--> $tmpCurrentMode_s)"  if ($rawCurrentMode_s ne $tmpCurrentMode_s);
                                # Extra hint to use PortPinRbModeFunction
                                my $hint_s = "";
                                $hint_s = "#   Either PortPinShortName should reflect desired pin mode function\n" .
                                          "#   Or use tag PortPinRbModeFunction to savely select a function out of these ambiguous Modes!\n" .
                                          "#\n" if ( ${$modeValid_h{$tmpDir_s}} =~ /,/m);
                                # Update Problem array
                                my $problemLevel_s = 'WARN Port #W22';
                                my %problem_h =
                                (
                                    'Level' => $problemLevel_s,
                                    'Message' => "#\n" .
                                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                        "#\n" .
                                        "#   PortPinMode with direct Multiplexer setting \"ALTx\" is depreceated!\n" .
                                        "#     $modeString_s\n" .
                                        "#\n" .
                                        "#   Available $tmpDir_s modes are:\n" .
                                        ${$modeValid_h{$tmpDir_s}} .
                                        "#\n" .
                                        $hint_s .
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

                            # Remove invalid modes
                            # if ( ($cntMachineModes_s == 0) ||
                                 # ( $cntMachineModes_s && !defined($machine_Ph->{$tmpDir_s}{$tmpMode_s}) ) )
                            # Rename modes
                            if ( !$signal_ignore_s && ($currentMode_s ne $tmpCurrentMode_s) )
                            {
                                $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$tmpCurrentMode_s} = $pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s};
                                delete($pin_Ph->{'PortPinModes'}{$tmpDir_s}{$currentMode_s});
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
                                    my @validMode_a = keys %{$machine_Ph->{'Output'}{$validModes_h{$tmpMode_s}{'Mode'}}};
                                    if (scalar @validMode_a == 1)
                                    {
                                        # Extract single valid Mode function string from hash key
                                        my $validMode_s = "@validMode_a";
                                        # Store Multiplexer Value in PortPin Hash
                                        $pin_Ph->{'PortPinModes'}{'Output'}{$tmpMode_s} = $machine_Ph->{'Output'}{$validModes_h{$tmpMode_s}{'Mode'}}{$validMode_s};
                                    }
                                    else
                                    {
                                        if ($validModes_h{$tmpMode_s}{'RawMode'} =~ m/_ALT(\d+)$/)
                                        {
                                            # Store Multiplexer Value in PortPin Hash
                                            $pin_Ph->{'PortPinModes'}{'Output'}{$tmpMode_s} = $1;
                                        }
                                        else
                                        {
                                            # Rate the different possibilities by matching the Mode Function Name with the PortPinShortName
                                            my $maxRatedFunction_s = Port_EcucProc::GetBestMatchingMuxFunctionName($pin_Ph, \@validMode_a);
                                            # Store Multiplexer Value in PortPin Hash
                                            $pin_Ph->{'PortPinModes'}{'Output'}{$tmpMode_s} = $machine_Ph->{'Output'}{$validModes_h{$tmpMode_s}{'Mode'}}{$maxRatedFunction_s};
                                        }
                                    }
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
                                        "#   Available modes are:\n" .
                                        ${$modeValid_h{'Input'}} .
                                        ${$modeValid_h{'Output'}} .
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
                                        "#   Available $direction_s modes are:\n" .
                                        ${$modeValid_h{$direction_s}} .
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
                                    "#   Available modes are:\n" .
                                    ${$modeValid_h{'Input'}} .
                                    ${$modeValid_h{'Output'}} .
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

                        #-----------------------------------------------------------------------------------------------
                        # Check HW availability of requested LVDS feature
                        if ( ( defined($pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_MSC'}) ||
                               defined($pin_Ph->{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_MSC'}) )
                             &&
                             ( defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_LVDS'}) ||
                               defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_OUTPUT_LVDS'}) )
                             &&
                             $pin_Ph->{'PadType'} !~ /LVDS_|LVDSM_/
                           )
                        {
                            # PadType of this Port pin cannot be used for MSC LVDS purposes
                            $signal_ignore_s = 1;
                            # Update Problem array
                            my $problemLevel_s = 'ERROR Port #E49';
                            my $message_s = "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   HW Port pin \"$pin_Ph->{'PortPinHwConnector'}\" cannot be used for MSC LVDS signals!\n" .
                                    "#\n" .
                                    "#   Use other pin for Signal \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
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

                        #-----------------------------------------------------------------------------------------------
                        # Check HW availability of requested DIGRF feature
                        if ( ( defined($pin_Ph->{'PortPinModes'}{'Input'}{'PORT_PIN_MODE_INPUT_DIGRF'}) ||
                               defined($pin_Ph->{'PortPinModes'}{'Output'}{'PORT_PIN_MODE_OUTPUT_DIGRF'}) )
                             &&
                             ( defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_LVDS'}) ||
                               defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_OUTPUT_LVDS'}) )
                             &&
                             $pin_Ph->{'PadType'} !~ /LVDSH_/
                               )
                        {
                            # PadType of this Port pin cannot be used for DIGRF LVDS purposes
                            $signal_ignore_s = 1;
                            # Update Problem array
                            my $problemLevel_s = 'ERROR Port #E50';
                            my $message_s = "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   HW Port pin \"$pin_Ph->{'PortPinHwConnector'}\" cannot be used for DIGRF LVDS signals!\n" .
                                    "#\n" .
                                    "#   Use other pin for Signal \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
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

                        #-----------------------------------------------------------------------------------------------
                        # Check if PORT_PIN_FEATURE_NO_INIT is configured and abort -> since this is only supportet for JDP.
                        # There it is needed for a rba_Emm workaround.
                        if (defined $pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_NO_INIT'})
                        {
                            $signal_ignore_s = 1;
                            # Update Problem array
                            my $problemLevel_s = 'ERROR Port #E60';
                            my $message_s = "#\n" .
                                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                                    "#\n" .
                                    "#   Feature tag PORT_PIN_FEATURE_NO_INIT is not supported for IFX\n" .
                                    "#\n" .
                                    "#   Remove feature tag from\n" .
                                    "#\n" .
                                    "#   PostBuild config: $pin_Ph->{'PbCfgShortName'}\n" .
                                    "#   Signal name     : $pin_Ph->{'PortPinShortName'}\n" .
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
                        "#   $pin_Ph->{'PortPinHwConnector'} does not follow the convention \"PORT_xx_yy\"\n" .
                        "#   where \"xx\" and \"yy\" are at least 2 digits (i.e. use leading zeroes)\n" .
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
                CalculateRegVal(\@regTable_a,
                                $machineReg_Ph,
                                $machineExtIntReq_Ph,
                                $portPinData_Pa,
                                $pb_idx,
                                $pin_Ph,
                                $bootCtrlForward_Ph);
            }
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
                if ($reg_s =~ /EIRQ|PES/)
                {
                    # Don't do check for RESETVALUE for virtual EIRQ or PES registers
                    next;
                }
                elsif ($valReg_s == $machineReg_Ph->{$reg_s}{'RESETVALUE'})
                {
                    # SFR Register value equal to Reset value (No need to initialise)
                    # Delete Value
                    delete($regTable_a[$pb_idx]{$port_s}{$reg_s});
                    next;
                }
                Port_EcucProc::DebugPrint(sprintf("%-27s","\$regTable_a[$pb_idx]{$port_s}{$reg_s}"),
                                          sprintf("%-6s \t0x%08X  %08b %08b %08b %08b b",
                                                  $reg_s,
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
/* MR12 RULE 1.1, 1.2, 9.2 VIOLATION: compound literals are needed her by design. Language extension will be changed if a compiler dose not support this language extension (the error 9.2 is a tool QAC error)*/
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
    # Create Virtual Ports for EIRQ configuration and for PES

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
                if ($reg_s =~ /^PES/)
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
                elsif ($reg_s =~ /^EIRQ/)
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
                    $reg_s =~ m/EIRQ_(\w+) \((\w+)\)/;
                    my $EIRQnum = $1;
                    my $EIRQpin = $2;
                    # Delete virtual EIRQ register
                    delete($regTable_Pa->[$pb_idx]{$port_s}{$reg_s});

                    # Add callback function pointer to EIRQ hash
                    # (NOTE: Intended difference between device families)
                    #my $int_s = $EIRQrequestOutput_h{$EIRQnum};     # Get Interrupt Request number for EIRQx
                    my $int_s = 0;     # Interrupt Request number for IFX implementation is always 0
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
                    if (!defined($portAddress_Ph->{1024}))
                    {
                        # Update maximum Port number
                        $$maxPort_Ps = 1024 if (1024 > $$maxPort_Ps);
                        $portAddress_Ph->{1024}{'Idx'} = 1;
                        $portAddress_Ph->{1024}{'Name'} = "SCU EIRQ configuration";
                        # SCU Base Address
                        $portAddress_Ph->{1024}{'BaseAddress'} = "SCU";  # Currently maps to 0xF0036008 therefore -0x8 is needed for offsets
                    }
                    # Remember virtual Port for EIRQ configuration in PB dependant help hash %portInitCfg_h
                    $portInitCfg_Ph->{$pb_idx}{1024} = 1;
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
                my $regName = $reg_s;
                # Fill bitmap
                # Always use Bit position defined in machineReg hash
                $regBitmap_s |= 1 << $machineReg_Ph->{$regName}{ID};
                $regArray_s .= sprintf("                0x%08XuL,           // %-20s  %08b %08b %08b %08b b\n",
                                       $valReg_s,                              # SFR value
                                       $regName,                             # // SFR register
                                       (($valReg_s << 0) >> 24) & 0x000000FF,  # // value 1st 8 bits
                                       (($valReg_s << 8) >> 24) & 0x000000FF,  # // value 2nd 8 bits
                                       (($valReg_s << 16) >> 24) & 0x000000FF, # // value 3rd 8 bits
                                       (($valReg_s << 24) >> 24) & 0x000000FF  # // value 4th 8 bits
                                      );
            }
            $regArray_s =~ s/,( +\/\/.*){0,1}$/ $1/;    # ISO-C: Delete last comma but retain comment
            if ($portAddress_Ph->{$port_s}{'Name'} =~ /EIRQ/)
            {
                $address_s = "Base Address index of External Interrupt Request configuration";
            }
            else # elsif ($portAddress_Ph->{$port_s}{'Name'} =~ /^[A-Z]$/)
            {
                $address_s = "Base Address index of PORT_" . $portAddress_Ph->{$port_s}{'Name'};
            }
            $pbRegInitCfg_s .= sprintf("        {\n" .
                                       "            %-5s    // $address_s\n" .
                                       "            0x%04X,  // Bitmap of used registers %08b %08b\n" .
                                       "            (const uint32[]) {     // SFR register value array:\n",
                                       sprintf("%d,", $portAddress_Ph->{$port_s}{'Idx'}),
                                       $regBitmap_s,
                                       (($regBitmap_s << 0) >> 8) & 0x00FF,   # // value 1st 8 bits
                                       (($regBitmap_s << 8) >> 8) & 0x00FF);   # // value 2nd 8 bits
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
    $pbRegInitCfg_s .= <<EOT;
};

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
    @data = (["PORT_NUM_PES_PINS", $numPESmax ."u"]);
    $genH_PEStable_s .= conf_process::GetCDefine("Define for PORT_NUM_PES_PINS",
                                                      \@header,
                                                      \@data);

    # Only generate PES Postbuild table and external decleration if at least one PES config exists
    if($numPESmax > 0)
    {
        $genC_PEStable_s .= <<EOT;
#define PORT_START_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

const Port_PinType Port_Prv_PESpins_au16[Port_Cfg_NrPbCfg_e][$numPESmax] =
{
EOT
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
        $genC_PEStable_s .= <<EOT;
};

#define PORT_STOP_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

EOT

        $genH_PEStable_s .= "/* Port Emergency Stop pin table Extern Declaration */\n";

        # generate external decleration
        $genH_PEStable_s .= <<EOT;
#define PORT_START_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

extern const Port_PinType Port_Prv_PESpins_au16[Port_Cfg_NrPbCfg_e][$numPESmax];

#define PORT_STOP_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"
EOT
    }

    #-------------------------------------------------------------------------------------------------------------------
    # Create Pointer table for Callback Functions of External Interrupt Requests

    $genC_EIRQfunction_s .= <<EOT;

#define PORT_START_SEC_FAST_CONST_32
#include "Port_Cfg_MemMap.h"

EOT

    # (NOTE: Intended difference between device families)
    $genC_EIRQfunction_s .= "static void (* const Port_Prv_EIRQcallback_aacpfct[Port_Cfg_NrPbCfg_e][8])(void) =\n{\n";
    # Loop over all PB configurations
    foreach my $pb_idx (sort(keys %$pbDataSetInfo_Ph))
    {
        $genC_EIRQfunction_s .= "    // External Interrupt Request table for Callbacks of PostBuild variant $pbDataSetInfo_Ph->{$pb_idx}\n" .
                                "    {\n";
        for my $numEIRQ (0..7)
        {
            # Load Callback Function, Pin & Trigger
            my $callbackFuncPtr_s = $EIRQ_h{$pb_idx}{0}{"ERS$numEIRQ"}{'Callback'};
            my $callbackPin_s     = $EIRQ_h{$pb_idx}{0}{"ERS$numEIRQ"}{'Pin'};
            my $callbackTrigger_s = $EIRQ_h{$pb_idx}{0}{"ERS$numEIRQ"}{'Trigger'};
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
    $genC_EIRQfunction_s .= <<EOT;
};

#define PORT_STOP_SEC_FAST_CONST_32
#include "Port_Cfg_MemMap.h"

EOT
    #-------------------------------------------------------------------------------------------------------------------
    # Create ISR wrapper function for Callback Functions of External Interrupt Requests

    # (NOTE: Intended difference between device families)

    $genH_EIRQfunction_s .= <<ISR_HEADER;

#define  PORT_START_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"

/* EIRQ wrapper function Extern Declaration */
extern void Port_Prv_EIRQ_Isr(void);

#define  PORT_STOP_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"

ISR_HEADER

    $genC_EIRQfunction_s .= <<"ISR_CODE";
#define  PORT_START_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"

/* ISR wrapper for SCUERU0-3 */
void Port_Prv_EIRQ_Isr(void)
{
    uint8_least  idxINTF_qu8;
    uint32       maskINTF_u32;
    /* Loop over INTF0-7 bits in EIFR register (External Input Flag Register) */
    for (idxINTF_qu8 = 0uL; idxINTF_qu8 <= 7uL; idxINTF_qu8++)
    {
        maskINTF_u32 = 1uL << idxINTF_qu8;
        // Check for pending IRQ (INTFx bit is set in EIFR)
        if ((SCU.EIFR & maskINTF_u32) != 0uL)
        {
            // Acknowledge IRQ (Set FCx bit in FMR (Flag Modification Register))
            maskINTF_u32 = maskINTF_u32 << 16uL;  // Shift mask by 16 bits to Clear Flag position
            Mcu_Rb_ResetEndInit();
            SCU.FMR = maskINTF_u32;
            Mcu_Rb_SetEndInit();
            // Start callback function
            if (Port_Prv_EIRQcallback_aacpfct[Port_Prv_PbCfg_en][idxINTF_qu8] != NULL_PTR)
            {
                (void)(*Port_Prv_EIRQcallback_aacpfct[Port_Prv_PbCfg_en][idxINTF_qu8])();
            }
        }
    }
}

#define  PORT_STOP_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"
ISR_CODE

    my $genC_FeatureCode_s = $genC_PEStable_s . $genC_EIRQfunction_s;
    my $genH_FeatureCode_s = $genH_PEStable_s . $genH_EIRQfunction_s;
    return (\$pbRegInitCfg_s, \$genC_FeatureCode_s, \$genH_FeatureCode_s);
}

# Calculate SFR register values needed to initialise given signal
# (NOTE: Intended difference between device families)
sub CalculateRegVal
{
    my $regTable_Pa = shift;                # Register value table
    my $machineReg_Ph = shift;              # Machine Register value hash
    my $machineExtIntReq_Ph = shift;        # Machine External Interrupt Request Connection hash
    my $portPinData_Pa = shift;             # Table storing PortPin data needed for runtime API's
    my $pb_idx = shift;                     # index of PB conf.
    my $pin_Ph = shift;                     # Pointer into pin info hash
    my $bootCtrlForward_Ph = shift;         # BootCtrl Forward hash

    my $port_s = $pin_Ph->{'PortPinHwPort'};
    my $pin_s  = $pin_Ph->{'PortPinHwPin'};

    my ($numPDR, $maskPDR, $valPDR);        # PDR Register num, value and mask
    my ($numIOCR, $maskIOCR, $valIOCR);     # IOCR Register num, value and mask
    my ($maskESR, $valESR);                 # ESR Register value and mask
    my ($maskOMSR, $valOMSR);               # OMSR Register values and masks
    my ($maskPDISC, $valPDISC);             # PDISC Register value and mask
                                            # (Select between ADC and SENT (only for Port_40))

    my ($reg_s, $valReg_s);                 # SFR Register and Register value

    my $valCharacteristic;                  # Store Input & Output Characteristic config bits
    # MSB                           LSB
    # +---+---+---+---+---+---+---+---+
    # | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
    # +---+---+---+---+---+---+---+---+
    # |           |       |   | PullUp / PullDown / NoPull
    # |           |       | Not used
    # |           |  Push Pull / Open Drain
    # | SpeedGrade (this is needed because IFX uses the PDR registert for hysteresis and driver strength depending on the direction)

    my $valCharacteristicInput = 0;
    my $valCharacteristicOutput = 0;
    my $bitPos_s;

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];  # Parent % Self function name

    # Evaluate Port mode function stored in PortPinInitialMode hash
    # The mode is derived from PortPinInitialMode and machineDesc hash

    # Extract PortPinIntialMode string from hash
    my @initialMode_a = keys %{$pin_Ph->{'PortPinInitialMode'}};
    my $initialMode_s = "@initialMode_a";

    #
    # OMSR register
    #

    # Set Initialisation Level Value for Output Pins
    if ($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_OUT/ )
    {
        if (!defined($regTable_Pa->[$pb_idx]{$port_s}{OMSR}))
        {
            # Init with Reset value
            $regTable_Pa->[$pb_idx]{$port_s}{OMSR} = $machineReg_Ph->{OMSR}{'RESETVALUE'};
        }

        for ($pin_Ph->{'PortPinLevelValue'})
        {
            if    (/PORT_PIN_LEVEL_HIGH/) { $valOMSR = 0x1; }
            elsif (/PORT_PIN_LEVEL_LOW/)  { $valOMSR = 0x0; }
            else
            {
                print("ERROR Port #U21: Unexpected value for PortPinLevelValue @ " . Dumper($pin_Ph));
            }
        }


        # Modify OMSR register
        $maskOMSR = ~(1 << ($pin_s));
        $regTable_Pa->[$pb_idx]{$port_s}{OMSR} &= $maskOMSR;
        $regTable_Pa->[$pb_idx]{$port_s}{OMSR} |= $valOMSR << $pin_s;
    }

    #
    # ESR register
    #

    # Set En-/Disable value in Port Emergency Stop Register for Output Pins
    if ($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_OUT/ )
    {
        if (!defined($regTable_Pa->[$pb_idx]{$port_s}{ESR}))
        {
            # Init with Reset value
            $regTable_Pa->[$pb_idx]{$port_s}{ESR} = $machineReg_Ph->{ESR}{'RESETVALUE'};
        }

        $valESR = 0x0;
        foreach (keys %{$pin_Ph->{'PortPinFeatures'}})
        {
            if    (/PORT_PIN_FEATURE_OUTPUT_PORT_EMERGENCY_STOP/)
            {
                $valESR = 0x1;
                # Create virtual PES register
                # (-> generate c-table with used PES pins)
                $regTable_Pa->[$pb_idx]{$port_s}{"PES ($pin_Ph->{'PortPinHwConnector'})"} = $pin_Ph->{'PortPinId'};
            }
        }

        # Modify ESR register
        $maskESR = ~(1 << ($pin_s));
        $regTable_Pa->[$pb_idx]{$port_s}{ESR} &= $maskESR;
        $regTable_Pa->[$pb_idx]{$port_s}{ESR} |= $valESR << $pin_s;
    }

    #
    # IOCRx register
    #

    # Reset value
    $valIOCR = 0x0;

    # Determine IOCRx register responsible for current pin
    for ($pin_s)
    {
        if    ($_ ~~ [0..3])   { $numIOCR = 0; }
        elsif ($_ ~~ [4..7])   { $numIOCR = 4; }
        elsif ($_ ~~ [8..11])  { $numIOCR = 8; }
        elsif ($_ ~~ [12..15]) { $numIOCR = 12; }
        else
        {
            print("ERROR Port #U23: Unexpected value for pin number @ " . Dumper($pin_Ph));
        }
    }

    if (!defined($regTable_Pa->[$pb_idx]{$port_s}{"IOCR$numIOCR"}))
    {
        # Init with Reset value
        $regTable_Pa->[$pb_idx]{$port_s}{"IOCR$numIOCR"} = $machineReg_Ph->{"IOCR$numIOCR"}{'RESETVALUE'};
    }

    # Set mask to unmask corresponding pin in IOCRx register
    for ($pin_s % 4)
    {
        if    ($_ == 0) { $maskIOCR = 0xFFFFFF07; }
        elsif ($_ == 1) { $maskIOCR = 0xFFFF07FF; }
        elsif ($_ == 2) { $maskIOCR = 0xFF07FFFF; }
        elsif ($_ == 3) { $maskIOCR = 0x07FFFFFF; }
    }

    # Evaluate Characteristic Input & Output configuration
    for ($pin_Ph->{'PortPinCharacteristicInput'})
    {
        if    (/PORT_PIN_CHARACTERISTIC_INPUT_PULLUP/)   { $valCharacteristicInput |= 0x02; }
        elsif (/PORT_PIN_CHARACTERISTIC_INPUT_PULLDOWN/) { $valCharacteristicInput |= 0x01; }
        elsif (/PORT_PIN_CHARACTERISTIC_INPUT_NOPULL/)   { $valCharacteristicInput |= 0x00; }
        else
        {
            print("ERROR Port #U24: Unexpected value for PortPinCharacteristicInput @ " . Dumper($pin_Ph));
        }
    }
    $valCharacteristic |= $valCharacteristicInput;
    for ($pin_Ph->{'PortPinCharacteristicOutput'})
    {
        if    (/PORT_PIN_CHARACTERISTIC_OUTPUT_PUSHPULL/)  { $valCharacteristicOutput |= 0x10; }
        elsif (/PORT_PIN_CHARACTERISTIC_OUTPUT_OPENDRAIN/) { $valCharacteristicOutput |= 0x18; }
        else
        {
            print("ERROR Port #U25: Unexpected value for PortPinCharacteristicOutput @ " . Dumper($pin_Ph));
        }
    }
    $valCharacteristic |= $valCharacteristicOutput;

    # Set characteristic value for Input Pins
    if ($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_IN/ )
    {
        $valIOCR |= $valCharacteristicInput;
    }
    # Set characteristic value for Output Pins
    elsif ($pin_Ph->{'PortPinDirection'} =~ /PORT_PIN_DIRECTION_OUT/ )
    {
        $valIOCR |= $valCharacteristicOutput;

        # Evaluate Port mode function stored in PortPinInitialMode hash
        # The mode is derived from PortPinInitialMode and machineDesc hash

        if ( defined $pin_Ph->{'PortPinInitialMode'}{$initialMode_s} &&
            $pin_Ph->{'PortPinInitialMode'}{$initialMode_s} =~ /^\d+$/ )
        {
            $valIOCR |= $pin_Ph->{'PortPinInitialMode'}{$initialMode_s};
        }
        else
        {
            print("ERROR Port #U26: Unexpected case for PortPinInitialMode @ " . Dumper($pin_Ph));
        }
    }
    else
    {
        # No else path due to earlier Validate() run
    }

    # Modify IOCRx register
    $bitPos_s = (3 + (8 * ($pin_s - $numIOCR)));
    my $sigName_s = $pin_Ph->{'PortPinShortName'};  # For debugging only: Used to store ShortName of PortPin Container
    Port_EcucProc::DebugPrint("$pin_Ph->{'PortPinHwConnector'} \"$sigName_s\"", sprintf("IOCR$numIOCR=0x%08X (old)", $$regTable_Pa[$pb_idx]{$port_s}{"IOCR$numIOCR"}), "L5 T0");
    $regTable_Pa->[$pb_idx]{$port_s}{"IOCR$numIOCR"} &= $maskIOCR;
    Port_EcucProc::DebugPrint("$pin_Ph->{'PortPinHwConnector'} \"$sigName_s\"", sprintf("IOCR$numIOCR=0x%08X (masked)", $$regTable_Pa[$pb_idx]{$port_s}{"IOCR$numIOCR"}), "L5 T0");
    $regTable_Pa->[$pb_idx]{$port_s}{"IOCR$numIOCR"} |= $valIOCR << $bitPos_s;
    Port_EcucProc::DebugPrint("$pin_Ph->{'PortPinHwConnector'} \"$sigName_s\"", sprintf("IOCR$numIOCR=0x%08X (new)", $$regTable_Pa[$pb_idx]{$port_s}{"IOCR$numIOCR"}), "L5 T0");

    # Gather BootCtrl Forward information
    if (defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BOOTCTRL_FORWARD'}))
    {
        #print "DEBUG 0: $pin_Ph->{'PortPinShortName'}   $pin_Ph->{'PortPinHwPortBaseReg'}.IOCR$numIOCR\n";
        # Address is filled in later after GenerateConfigData() run
        $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pb_idx}{"IOCR$numIOCR"}{'PinRef'} = $pin_Ph;
        $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pb_idx}{"IOCR$numIOCR"}{'Mask'}   = $maskIOCR;
        $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pb_idx}{"IOCR$numIOCR"}{'Value'}  = $valIOCR << $bitPos_s;
    }

    #
    # PDRx register
    #

    # CDG-SMT/ESA and DGS-EC/EHM decision for driver strength name mappings:
    # (Note: IFX uses two different names for the same electrical behavior depended if it is a MP or MP+ pin
    #        [MP: STRONG sharp = MP+: STRONG medium]. In the CUBAS SW we both call them STRONG.)
    #
    # IFX                   JDP                          Common name for the port configuration
    # LP    WEAK            WEAK          800 Ohm        WEAK
    #       MEDIUM          MEDIUM        200 Ohm        MEDIUM
    # MP    WEAK            WEAK          800 Ohm        WEAK
    #       MEDIUM          MEDIUM        200 Ohm        MEDIUM
    #       STRONG MEDIUM   -
    #       STRONG SHARP    STRONG         50 Ohm        STRONG
    # MP+   WEAK            WEAK          800 Ohm        WEAK
    #       MEDIUM          MEDIUM        200 Ohm        MEDIUM
    #       STRONG MEDIUM   STRONG         50 Ohm        STRONG
    #       STRONG SHARP    VERY STRONG    40 Ohm        MAXIMUM
    # MPR   WEAK            WEAK          800 Ohm        WEAK
    #       MEDIUM          MEDIUM        200 Ohm        MEDIUM
    #       STRONG MEDIUM   STRONG         50 Ohm        STRONG
    #       STRONG SHARP    VERY STRONG    40 Ohm        MAXIMUM
    # A2    WEAK            WEAK          800 Ohm        WEAK
    #       MEDIUM          MEDIUM        200 Ohm        MEDIUM
    #       STRONG MEDIUM   STRONG         50 Ohm        STRONG
    #       STRONG SHARP    VERY STRONG    40 Ohm        MAXIMUM
    # F     WEAK            WEAK          800 Ohm        WEAK
    #       MEDIUM          MEDIUM        200 Ohm        MEDIUM

    # Determine PDRx register responsible for current pin
    for ($pin_s)
    {
        if    ($_ ~~ [0..7])  { $numPDR = 0; }
        elsif ($_ ~~ [8..15]) { $numPDR = 1; }
        else                  {  } # default: same case like -> "ERROR Port #U23: Unexpected value"
    }

    if (!defined($regTable_Pa->[$pb_idx]{$port_s}{"PDR$numPDR"}))
    {
        # Init with Reset value
        $regTable_Pa->[$pb_idx]{$port_s}{"PDR$numPDR"} = $machineReg_Ph->{"PDR$numPDR"}{'RESETVALUE'};
    }

    # Set mask to unmask corresponding pin in PDRx register
    for ($pin_s % 8)
    {
        if    ($_ == 0) { $maskPDR = 0xFFFFFFF0; }
        elsif ($_ == 1) { $maskPDR = 0xFFFFFF0F; }
        elsif ($_ == 2) { $maskPDR = 0xFFFFF0FF; }
        elsif ($_ == 3) { $maskPDR = 0xFFFF0FFF; }
        elsif ($_ == 4) { $maskPDR = 0xFFF0FFFF; }
        elsif ($_ == 5) { $maskPDR = 0xFF0FFFFF; }
        elsif ($_ == 6) { $maskPDR = 0xF0FFFFFF; }
        elsif ($_ == 7) { $maskPDR = 0x0FFFFFFF; }
    }

    # Evaluate Driver Strength value, which depends on Pin Pad Type: A2, LP, MP, MP+, MPR, F, S
    if ($pin_Ph->{'PadType'} =~ /MP\+|MPR|A2/)
    {
        for ($pin_Ph->{'PortPinStrength'})
        {
            if    (/PORT_PIN_STRENGTH_WEAK/)     { $valPDR = 0x03; }
            elsif (/PORT_PIN_STRENGTH_MEDIUM/)   { $valPDR = 0x02; }
            elsif (/PORT_PIN_STRENGTH_STRONG/)   { $valPDR = 0x01; }
            elsif (/PORT_PIN_STRENGTH_MAXIMUM/)  { $valPDR = 0x00; }
        }
    }
    elsif ($pin_Ph->{'PadType'} =~ /MP/)
    {
        for ($pin_Ph->{'PortPinStrength'})
        {
            if    (/PORT_PIN_STRENGTH_WEAK/)     { $valPDR = 0x03; }
            elsif (/PORT_PIN_STRENGTH_MEDIUM/)   { $valPDR = 0x02; }
            elsif (/PORT_PIN_STRENGTH_STRONG/)   { $valPDR = 0x00; }
            elsif (/PORT_PIN_STRENGTH_MAXIMUM/)
            {
                # Driver strength not supported for this Pad Class
                # Use STRONG as Workaround
                $valPDR = 0x00;
                # Update Problem array
                my $problemLevel_s = 'WARN Port #W26';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Driver strength not supported for this Pad Class!\n" .
                        "#\n" .
                        "#   A setting of $pin_Ph->{'PortPinStrength'} is not possible for Pad Class MP.\n" .
                        "#   Now using PORT_PIN_STRENGTH_STRONG.\n" .
                        "#\n" .
                        "#   Correct output strength configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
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
    }
    elsif ($pin_Ph->{'PadType'} =~ /LP/)
    {
        for ($pin_Ph->{'PortPinStrength'})
        {
            if    (/PORT_PIN_STRENGTH_WEAK/)     { $valPDR = 0x01; }
            elsif (/PORT_PIN_STRENGTH_MEDIUM/)   { $valPDR = 0x00; }
            elsif (/PORT_PIN_STRENGTH_STRONG|PORT_PIN_STRENGTH_MAXIMUM/)
            {
                # Driver strength not supported for this Pad Class
                # Use MEDIUM as Workaround
                $valPDR = 0x00;
                # Update Problem array
                my $problemLevel_s = 'WARN Port #W26';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Driver strength not supported for this Pad Class!\n" .
                        "#\n" .
                        "#   A setting of $pin_Ph->{'PortPinStrength'} is not possible for Pad Class LP.\n" .
                        "#   Now using PORT_PIN_STRENGTH_MEDIUM.\n" .
                        "#\n" .
                        "#   Correct output strength configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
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
    }
    elsif ($pin_Ph->{'PadType'} =~ /F/)
    {
        for ($pin_Ph->{'PortPinStrength'})
        {
            if    (/PORT_PIN_STRENGTH_WEAK/)     { $valPDR = 0x03; }
            elsif (/PORT_PIN_STRENGTH_MEDIUM/)   { $valPDR = 0x02; }
            elsif (/PORT_PIN_STRENGTH_STRONG|PORT_PIN_STRENGTH_MAXIMUM/)
            {
                # Driver strength not supported for this Pad Class
                # Use MEDIUM as Workaround
                $valPDR = 0x02;
                # Update Problem array
                my $problemLevel_s = 'WARN Port #W26';
                my %problem_h =
                (
                    'Level' => $problemLevel_s,
                    'Message' => "#\n" .
                        "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   Driver strength not supported for this Pad Class!\n" .
                        "#\n" .
                        "#   A setting of $pin_Ph->{'PortPinStrength'} is not possible for Pad Class F.\n" .
                        "#   Now using PORT_PIN_STRENGTH_MEDIUM.\n" .
                        "#\n" .
                        "#   Correct output strength configuration of PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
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
    }
    # check if Pad Type is a S pad (match S but not LVDS) it should be also the last check in the elsif structure
    # since S is a very short search string it could accidentally match a new introduced pad type
    elsif ($pin_Ph->{'PadType'} =~ /(?<!LVD)S/)
    {
        # check if resetvalue of PDR register is still 0x33333333
        # if this is not the case the below code needs to be adjusted
        if(    ($machineReg_Ph->{PDR0}{'RESETVALUE'} != 0x33333333)
            || ($machineReg_Ph->{PDR1}{'RESETVALUE'} != 0x33333333))
        {
            conf_process::Exit("PDRx init value has changed -> Take care of it !!!");
        }

        # Since S pads are input only pads we need to initialize $valPDR here to the default value
        # (so no init neccessary for this register in Port_Init) of the PDR register.
        # Input level is later or'ed in this variable
        $valPDR = 0x3;
    }
    else
    {
        # Nothing to do here since it can't be reached -> Checked at the end of Port_EcucProc.pm->Initialize()
    }

    # Evaluate LVDS feature tags
    if ( defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_LVDS'}) ||
         defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_OUTPUT_LVDS'}) )
    {
        # LVDS is Bit 2 in PDR register
        # (NOTE: Needs to be checked for each new MCU_RB_MACHINE_SUBTYPE)
        for ($pin_s % 2)
        {
            if    ($_ == 0) { $valPDR = 0x04; }     # Set only Bit 2 in PDx of lower pin of the LVDS pin pair
            elsif ($_ == 1) { }                     # Clear Bit 2 in PDx of higher pin of the LVDS pin pair
                                                    # Nothing to do here because bit is cleared in reset value
        }
        if ($valCharacteristicInput != 0x00)
        {
            # IFX Spec Requirement for LVDS: pull-up or pull-down must be switched off via IOCRx
            # Update Problem array
            my $problemLevel_s = 'WARN Port #W27';
            my %problem_h =
            (
                'Level' => $problemLevel_s,
                'Message' => "#\n" .
                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   LVDS requires No-Pull/Floating configuration!\n" .
                    "#\n" .
                    "#   Configure an Input characteristic of 'NoPull' at PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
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
            # Ignore current pull-up / pull-down configuration
            $valCharacteristicInput = 0x00;
        }
    }

    # Evaluate DIGRF feature tags
    if ( defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_INPUT_DIGRF'}) ||
         defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_OUTPUT_DIGRF'}) )
    {
        # LVDS/DIGRF is Bit 2 in PDR register
        # (NOTE: Needs to be checked for each new MCU_RB_MACHINE_SUBTYPE)
        $valPDR = 0x04;                             # Set Bit 2 in PDx of the LVDS pin pair
        if ($valCharacteristicInput != 0x00)
        {
            # IFX Spec Requirement for LVDS/DIGRF: pull-up or pull-down must be switched off via IOCRx
            # Update Problem array
            my $problemLevel_s = 'WARN Port #W27';
            my %problem_h =
            (
                'Level' => $problemLevel_s,
                'Message' => "#\n" .
                    "# $problemLevel_s in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   LVDS/DIGRF requires No-Pull/Floating configuration!\n" .
                    "#\n" .
                    "#   Configure an Input characteristic of 'NoPull' at PortPin \"$pin_Ph->{'PortPinShortName'}\" ($pin_Ph->{'PortPinHwConnector'}) in\n" .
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
            # Ignore current pull-up / pull-down configuration
            $valCharacteristicInput = 0x00;
        }
    }

    # valPDR now containes the correct speed grade configuration for PDx.2 PDx.1 PDx.0
    # the input level which is calculated below is not needed in the characteristic data, since it is not changed
    # by the Port_SetPinDirection API
    $valCharacteristic |= $valPDR << 5;

    # Evaluate Pad Level feature tags
    foreach (keys %{$pin_Ph->{'PortPinFeatures'}})
    {
        # PL Pad Level Selection is Bit 4 in PDR register
        if    (/PORT_PIN_FEATURE_INPUT_CMOS/)       { }   # Nothing to do because CMOS level is the default (reset value) for 3.3V pads
        elsif (/PORT_PIN_FEATURE_INPUT_AUTOMOTIVE/) { }   # Nothing to do because Automotive level is the default (reset value) for 5V pads
        elsif (/PORT_PIN_FEATURE_INPUT_TTL/)        { $valPDR |= 0x08; }
    }

    $bitPos_s = 4 * ($pin_s - ($numPDR*8));
    # Modify PDRx register
    $regTable_Pa->[$pb_idx]{$port_s}{"PDR$numPDR"} &= $maskPDR;
    $regTable_Pa->[$pb_idx]{$port_s}{"PDR$numPDR"} |= $valPDR << $bitPos_s;

    # Gather BootCtrl Forward information
    if (defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BOOTCTRL_FORWARD'}))
    {
        #print "DEBUG 1: $pin_Ph->{'PortPinShortName'}   $pin_Ph->{'PortPinHwPortBaseReg'}.PDR$numPDR\n";
        # Address is filled in later after GenerateConfigData() run
        $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pb_idx}{"PDR$numPDR"}{'PinRef'} = $pin_Ph;
        $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pb_idx}{"PDR$numPDR"}{'Mask'}   = $maskPDR;
        $bootCtrlForward_Ph->{$pin_Ph->{'PortPinShortName'}}{$pb_idx}{"PDR$numPDR"}{'Value'}  = $valPDR << $bitPos_s;
    }

    #
    # PORT40_PDISC register
    #

    # PDISC register is available for Port 40 only
    if ($port_s == 40)
    {
        if (!defined($regTable_Pa->[$pb_idx]{$port_s}{PDISC}))
        {
            # Init with Reset value
            $regTable_Pa->[$pb_idx]{$port_s}{PDISC} = $machineReg_Ph->{PDISC}{'RESETVALUE'};
        }

        for ($initialMode_s)
        {
            if    (/ADC/)  { $valPDISC = 0x1; }
            else           { $valPDISC = 0x0; }
        }

        # Modify PDISC register
        $maskPDISC = ~(1 << ($pin_s));
        $regTable_Pa->[$pb_idx]{$port_s}{PDISC} &= $maskPDISC;
        $regTable_Pa->[$pb_idx]{$port_s}{PDISC} |= $valPDISC << $pin_s;
    }

    #---------------------------------------------------------------------------------------------------------------
    # Evaluate Callback ISR feature
    if (defined $pin_Ph->{'PortPinCallbackISRDefinition'})
    {
        my $nameERS_s;
        my $inputChannel_s;
        my $numEICR_s;
        my $numERS_s;
        my $oddERS_s;
        my $valEICR_s;
        my $valIGCR_s;

        while ( ($nameERS_s, $inputChannel_s) = each %{$machineExtIntReq_Ph->{$pin_Ph->{'PortPinHwConnector'}}} )
        {
            #print "DEBUG 0: $nameERS_s [$inputChannel_s]\n";
            # Create virtual EIRQ register
            $regTable_Pa->[$pb_idx]{$port_s}{"EIRQ_$nameERS_s ($pin_Ph->{'PortPinHwConnector'})"} = $pin_Ph->{'PortPinCallbackISRDefinition'};
            $nameERS_s =~ m/(\d+)$/;
            $numERS_s = $1;

            # Determine EICRx(/IGCRx) Register
            $numEICR_s = int($numERS_s / 2);
            $oddERS_s = $numERS_s % 2;
            #print "DEBUG 1: EIRQ_$nameERS_s ($pin_Ph->{'PortPinHwConnector'}) => $numEICR_s ($oddERS_s)\n";

            if (!defined($regTable_Pa->[$pb_idx]{1024}{"EICR$numEICR_s"}))
            {
                # Init with Reset value
                $regTable_Pa->[$pb_idx]{1024}{"EICR$numEICR_s"} = $machineReg_Ph->{"EICR$numEICR_s"}{'RESETVALUE'};
            }

            if (!defined($regTable_Pa->[$pb_idx]{1024}{"IGCR0"}))
            {
                # Init with Reset value
                $regTable_Pa->[$pb_idx]{1024}{"IGCR0"} = $machineReg_Ph->{"IGCR0"}{'RESETVALUE'};
            }

            # Update EIRQ registers:
            #   Interrupt Gating Register 0-3 (IGCRx)
            #   External Input Channel Register 0-3 (EICRx)
            #   External Input Flag Register (EIFR)         [only used in ISR]
            #   Flag Modification Register (FMR)            [only used in ISR]

            #
            # EICRx register
            #

            # Set EXIS bitfield (External Input Selection)
            $valEICR_s = $inputChannel_s << 4;
            # Set EIEN (External Input Enable)
            $valEICR_s |= 1 << 11;
            for ($pin_Ph->{'PortPinCallbackISRDefinition'})
            {
                if (/\/(RISE|EDGE)$/) { $valEICR_s |= 1 << 9 };
                if (/\/(FALL|EDGE)$/) { $valEICR_s |= 1 << 8 };
            }
            # Set INP bitfield (Input Node Pointer)
            $valEICR_s |= 0x0 << 12;        # Always use OGU0 => lower 16 bits of IGCR0
            # Shift odd ERS numbers by 16 bit into upper part of EICRx register
            $valEICR_s = ($valEICR_s << 16) if ($oddERS_s);
            # Store EICRx value
            $regTable_Pa->[$pb_idx]{1024}{"EICR$numEICR_s"} |= $valEICR_s;

            #
            # IGCRx register
            #

            # Note: This implementation will only use IGCR0 and therefore only the SCUERU0 interrupt source.
            #       (It would be possible to use SCUERU0-3 for the four possible EIRQ requests.
            #        This would require )

            # Set IPEN bitfield (Flag Pattern Enable)
            $valIGCR_s = 1 << $numERS_s;
            # Set IGP bitfield (Interrupt Gating Pattern)
            $valIGCR_s |= 0x01 << 14;    # Interrupt is event triggered not pattern triggered
            # Store IGCRx value
            $regTable_Pa->[$pb_idx]{1024}{"IGCR0"} |= $valIGCR_s;
        }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # For mode and direction changeable PortPin's store supported Output Modes in $portPinData_Pa Array

    if ( $pin_Ph->{'PortPinModeChangeable'} ||
         $pin_Ph->{'PortPinDirectionChangeable'} )
    {
        # Note: Will be later sorted and stored by sequence defined in %portPinMode_h
        foreach my $tmpMode_s (keys %{$pin_Ph->{'PortPinModes'}{'Output'}})
        {
            $portPinData_Pa->[$pb_idx][$pin_Ph->{'PortPinId'}]{'OUTPUT_MODE'}{$portPinMode_h{$tmpMode_s}} = $pin_Ph->{'PortPinModes'}{'Output'}{$tmpMode_s};
        }
    }

    #-------------------------------------------------------------------------------------------------------------------
    # In order to support direction switches store Characteristic for PortPinDirectionChangeable and Bidir Port Pin's

    if ( $pin_Ph->{'PortPinDirectionChangeable'} ||
         defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_INPUT'}) ||
         defined($pin_Ph->{'PortPinFeatures'}{'PORT_PIN_FEATURE_BIDIR_INIT_OUTPUT'}) )
    {
        # For direction changeable PortPin's store Input & Output Characteristic in $portPinData_Pa Array
        $portPinData_Pa->[$pb_idx][$pin_Ph->{'PortPinId'}]{'CHAR'} = $valCharacteristic;
    }
}

####################################################################################################
# The file must return true as the last statement to indicate successful execution to require
####################################################################################################
1;
