#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************

use strict;
use warnings;
use Data::Dumper;

require XML::Simple;

my $xml = new XML::Simple;
my $pinDesc_ph;
my $AllPins_ph;
my $PinDetails_ph;
my $InputModes_ph;
my $OutputModes_ph;
my %OutPut_h;
my %PinStatistic_h;
my $OutPut_s;
my @MultipleOutputModesAvl_a;

if (!defined $ARGV[0])
{
    # Print Usage help
    print("\nParse IFX XML file and generate Perl hash.\n" .
          "Output file: PerlHashWriter.out\n" .
          "\nSYNTAX:\n" .
          "  perl PerlHashWriterIFX.pm <xml>\n\n");
    exit(1);
}
my $InputFile_s = $ARGV[0];

# read XML file
# since the number of sub elements under ifx:alternateIn and ifx:alternateOut
# can be 1 we force it to an array to be able to access it always the same way
$pinDesc_ph = $xml->XMLin($InputFile_s, forcearray => ['ifx:alternateIn', 'ifx:alternateOut']);

#Returns
#$VAR1 = {
#          'R1' => {
#                  'physicalPort' => 'P40_5'
#                },
#          'Y15' => {
#                   'physicalPort' => 'P33_11'
#
$AllPins_ph    = GetAllPins($pinDesc_ph);

#Returns (but only the relevant ones, all others are filtered out)
#$VAR1 = {
#          'P33_14' => {
#                      'HwConnector' => 'PORT_33_01',
#                      'Pin' => '1',
#                      'Output' => {
#                                    'CCU' => {
#                                               'CCU60_CC62' => '7'
#                                             },
#                                  },
#                      'PadType' => 'LP',
#                      'Port' => '33',
#                      'Input' => {
#                                   'GTM' => 'GTM_TIN143',
#                                 }
#                   },
($PinDetails_ph, $InputModes_ph, $OutputModes_ph) = GetPinDetails($pinDesc_ph, \%PinStatistic_h);

# Combine all available information form GetAllPins and GetPinDetails
foreach my $logicalPort_s (sort(keys(%{$AllPins_ph})))
{
    # logicalPort  -> Ball name for ex. A1
    # physicalPort -> For ex. P34_3 or AN1 ...

    my $physicalPort_s = $AllPins_ph->{$logicalPort_s}{physicalPort};

    #check if a detailed description is available for the current logicalPort
    if(exists($PinDetails_ph->{$physicalPort_s}))
    {
        $OutPut_h{$logicalPort_s}            = $PinDetails_ph->{$physicalPort_s};
        $OutPut_h{$logicalPort_s}->{HwPadNr} = $logicalPort_s;
    }
    else
    {
        $PinStatistic_h{Ignored}{$AllPins_ph->{$logicalPort_s}{physicalPort}}++;
    }
}

# Generate the final output hash
$OutPut_s .= "# Source file used to generate this data: $InputFile_s\n";
$OutPut_s .= "# $pinDesc_ph->{'spirit:vendorExtensions'}{'x:xmpmeta'}{'rdf:RDF'}{'rdf:Description'}{'dc:date'}\n";

$OutPut_s .= <<EOT;
my %machineDesc_h =
(
EOT

foreach my $PinName_s (sort {$OutPut_h{$a}{HwConnector} cmp $OutPut_h{$b}{HwConnector}} keys(%OutPut_h))
{
    my $element_s;


    $Data::Dumper::Pad = "    ";
    $Data::Dumper::Sortkeys = 1;
    $element_s = Dumper($OutPut_h{$PinName_s});
    $Data::Dumper::Sortkeys = 0;

    # assign the correct subhash name
    $element_s =~ s/\$VAR1 =/\'$PinName_s\' =>/;
    $element_s =~ s/;/,/;
    $OutPut_s .=  $element_s;

    # generate information for
    foreach my $OutputModule_s (keys(%{$OutPut_h{$PinName_s}{Output}}))
    {
        if(scalar(keys(%{$OutPut_h{$PinName_s}{Output}{$OutputModule_s}})) > 1)
        {
            push(@MultipleOutputModesAvl_a,
            "$OutputModule_s $OutPut_h{$PinName_s}{HwConnector} |" . join(", ", sort(keys(%{$OutPut_h{$PinName_s}{Output}{$OutputModule_s}}))));
        }
    }
}
$OutPut_s .= ");";;

open(my $fh, '>', "PerlHashWriter.out") or die "Could not open file 'PerlHashWriter.out' $!";
print $fh $OutPut_s;
close $fh;

# Generate final overview
print GenerateOverview($InputFile_s, $pinDesc_ph, $AllPins_ph, \%PinStatistic_h, $InputModes_ph, $OutputModes_ph, \@MultipleOutputModesAvl_a);

exit;

################################################################
sub GenerateOverview
{
    my $InputFile_s                 = $_[0];
    my $pinDesc_ph                  = $_[1];
    my $AllPins_ph                  = $_[2];
    my $PinStatistic_ph             = $_[3];
    my $InputModes_ph               = $_[4];
    my $OutputModes_ph              = $_[5];
    my $MultipleOutputModesAvl_pa   = $_[6];

    my $UsedPinCount_s    = 0;
    my $IgnoredPinCount_s = 0;
    my $PinCount_s        = scalar(keys(%{$AllPins_ph}));
    my $Sum_s;
    my $result_s;
    my $Details_s;

    foreach my $UsedPins_s (keys(%{$PinStatistic_ph->{Used}}))
    {
        $UsedPinCount_s = $UsedPinCount_s + $PinStatistic_ph->{Used}{$UsedPins_s};
    }

    foreach my $IgnoredPin_s (keys(%{$PinStatistic_ph->{Ignored}}))
    {
        $IgnoredPinCount_s = $IgnoredPinCount_s + $PinStatistic_ph->{Ignored}{$IgnoredPin_s};
    }

    $Sum_s = $UsedPinCount_s + $IgnoredPinCount_s;

    $Data::Dumper::Terse = 1;
    $Data::Dumper::Indent = 1;
    $Data::Dumper::Sortkeys = 1;
    $Details_s = Dumper($PinStatistic_ph);
    $Data::Dumper::Sortkeys = 0;
    $Data::Dumper::Indent = 2;
    $Data::Dumper::Terse = 0;

    $result_s = <<EOT;

####################################################################################
#                                     Summary                                      #
####################################################################################
Used input file              :          $InputFile_s
Number of Pins in input file :          $PinCount_s

Used Pins                    :          $UsedPinCount_s
Ignored Pins                 :          $IgnoredPinCount_s
------------------------------------------------------------------------------------
Sum (must match the number of pins)     $Sum_s

Details:
--------
$Details_s

Found Input/Output Modes (need to be cross check with Port_IFXDev.pm):
----------------------------------------------------------------------
EOT

    # Print all found input output modes
    foreach my $InputMode_s (sort(keys(%{$InputModes_ph})))
    {
        $result_s .= "PORT_PIN_MODE_INPUT_$InputMode_s\n";
    }

    $result_s .= "\n";

    foreach my $OutputMode_s (sort(keys(%{$OutputModes_ph})))
    {
        $result_s .= "PORT_PIN_MODE_OUTPUT_$OutputMode_s\n";
    }

    $result_s .= <<EOT;

Modules which have muliple output modes on the same pin:
--------------------------------------------------------
EOT

    $result_s .= join("\n", sort(@{$MultipleOutputModesAvl_pa}));

    return $result_s;
}

sub GetAlternateFunctions
{
    my $pinDesc_ph = $_[0];

    my %result_h;

    foreach my $PinDetail_ph (@{$pinDesc_ph->{'spirit:model'}{'spirit:ports'}{'spirit:port'}})
    {
        foreach my $InputMode_ph (@{$PinDetail_ph->{'spirit:vendorExtensions'}{'ifx:alternateIn'}})
        {
            my @desc = split(":", $InputMode_ph->{'spirit:description'});
            $result_h{$desc[0]} = 1;
        }
        foreach my $InputMode_ph (@{$PinDetail_ph->{'spirit:vendorExtensions'}{'ifx:alternateOut'}})
        {
            my @desc = split(":", $InputMode_ph->{'spirit:description'});
            $result_h{$desc[0]} = 1;
        }
    }

    return \%result_h;
}

sub GetPinDetails
{
    my $pinDesc_ph      = $_[0];
    my $PinStatistic_ph = $_[1];
    my %PinDetails_h;

    my %InputModes_h;
    my %OutputModes_h;

    # Loop over each pin which is mentioned under {'spirit:model'}{'spirit:ports'}{'spirit:port'}
    foreach my $PinDetail_ph (@{$pinDesc_ph->{'spirit:model'}{'spirit:ports'}{'spirit:port'}})
    {
        my $physicalPort_s = $PinDetail_ph->{'spirit:name'};

        if ($physicalPort_s =~ m/^P(\d\d)_(\d+)$/)
        {
            my %AltIn;
            my %AltOut;

            my $Port_s = $1;
            my $Pin_s  = $2;

            my $PadType_s = $PinDetail_ph->{'spirit:vendorExtensions'}{'ifx:padType'};

            $PinStatistic_ph->{Used}{Pwx_yz}++;

            # Add Dio functionality since it is not mentioned under ifx:alternateIn / ifx:alternateOut
            if ($PinDetail_ph->{'spirit:description'} eq 'General Purpose Input' ||
                $PinDetail_ph->{'spirit:description'} eq 'Output function not available')
            {
                $AltIn{DIO} = "DIO_IN";
            }
            elsif ($PinDetail_ph->{'spirit:description'} eq 'General Purpose I/O')
            {
                $AltIn{DIO} = "DIO_IN";
                $AltOut{DIO} = {DIO_OUT => 0};
            }
            else
            {
                print "Warning: Unexpected value for spirit:description: " . $PinDetail_ph->{'spirit:description'} . " in port $physicalPort_s\n";
            }

            # Collect all input modes for the current pin
            foreach my $InputMode_ph (@{$PinDetail_ph->{'spirit:vendorExtensions'}{'ifx:alternateIn'}})
            {
                # $desc[0] = alternatefunction name
                # $desc[1] = Optional description
                my @desc = split(":", $InputMode_ph->{'spirit:description'});

                my $AltFunc_ph = NormalizeAlternateFunctions($desc[0], $physicalPort_s);

                if (defined($AltFunc_ph))
                {
                    $InputModes_h{$AltFunc_ph->{Module}} = 1;

                    if(exists($AltIn{$AltFunc_ph->{Module}}))
                    {
                        $AltIn{$AltFunc_ph->{Module}} = $AltIn{$AltFunc_ph->{Module}} . "," . $AltFunc_ph->{AlternateFunctionName};
                    }
                    else
                    {
                        $AltIn{$AltFunc_ph->{Module}} = $AltFunc_ph->{AlternateFunctionName};
                    }
                }
            }

            # Collect all output modes for the current pin
            foreach my $OutputMode_ph (@{$PinDetail_ph->{'spirit:vendorExtensions'}{'ifx:alternateOut'}})
            {
                # $desc[0] = alternatefunction name
                # $desc[1] = Optional description
                my @desc = split(":", $OutputMode_ph->{'spirit:description'});

                my $AltFunc_ph = NormalizeAlternateFunctions($desc[0], $physicalPort_s);

                if (defined($AltFunc_ph))
                {
                    my $MuxNr_s = undef;

                    $OutputModes_h{$AltFunc_ph->{Module}} = 1;

                    if ($OutputMode_ph->{'mux'} =~ m/^O(\d)$/)
                    {
                        $MuxNr_s = $1;
                    }
                    elsif ($OutputMode_ph->{'mux'} =~ m/^HWOUT(\d)$/)
                    {
                        # ignore
                    }
                    else
                    {
                        print "Error: Can not extract muxer setting: " . $OutputMode_ph->{'mux'} . " \n";
                        exit;
                    }

                    if(defined $MuxNr_s)
                    {
                        $AltOut{$AltFunc_ph->{Module}}->{$AltFunc_ph->{AlternateFunctionName}} = $MuxNr_s;
                    }
                }
            }

            # PadType = D -> Analog Input Pads
            # PadType = S -> Sent interface input pads
            # -> No special handling of D and S in software, since they are all input pads
            if (defined $PadType_s && $PadType_s !~ m/^(-|D|S|LVDS_(N|P)|LVDSM_(N|P)|LVDSH_(N|P)|MP\+|MP|MPR|LP|A2)$/)
            {
                print "Warning: Unsupported PadType $PadType_s for pin " . $physicalPort_s . "\n";
            }

            # See DataSheet
            # This LVDS pad type is used for the high speed chip to chip communication interface of
            # the new TC297 / TC298 / TC299. It compose out of a LVDSH pad and a Class F pad.
            if( $PadType_s =~ /LVDSH_(N|P)/ )
            {
                $PadType_s = $PadType_s . ",F";
            }

            # See DataSheet
            # This LVDS pad type is used for the medium speed chip to chip communication interface
            # of the new TC297 / TC298 / TC299. It compose out of a LVDSM pad and a MP pad.
            if( $PadType_s =~ /LVDSM_(N|P)/ )
            {
                $PadType_s = $PadType_s . ",MP";
            }

            $PinDetails_h{$physicalPort_s} = {
                PadType     => $PadType_s,
                Input       => \%AltIn,
                Output      => \%AltOut,
                Pin         => $Pin_s,
                Port        => $Port_s,
                HwConnector => sprintf("PORT_%02s_%02s", $Port_s, $Pin_s),
            }

        }
        #######################################################
        # The following pins will be ignored by the port module
        # Since they do not have GPIO funtionality
        #######################################################
        # Ignored -> ADC/ADCDS only pins are handled by the ADC
        elsif ($physicalPort_s =~ m/^AN\d+$/)               {  }
        # Ignored -> Power Supply Pins
        elsif ($physicalPort_s =~ m/^(VDD.*|VSS.*)$/)       {  }
        # Ignored -> Analog reference pins
        elsif ($physicalPort_s =~ m/^(VAGND\d|VAREF\d+)$/)  {  }
        # Ignored -> JTAG pins
        elsif ($physicalPort_s =~ m/^(TCK|TMS|TRST.*)$/)    {  }
        # Ignored -> Oscilator input
        elsif ($physicalPort_s =~ m/^XTAL\d$/)              {  }
        # Ignored -> Not Connected
        elsif ($physicalPort_s =~ m/^NC(|_\d+)$/)              {  }
        # Ignored -> External Power Supply
        elsif ($physicalPort_s =~ m/^VEXT$/)                {  }
        # Ignored -> Digital Power Supply for Flex Port Pads
        elsif ($physicalPort_s =~ m/^(VFLEX|VFLEXE)$/)      {  }
        # Ignored -> Power Supply
        elsif ($physicalPort_s =~ m/^NCVDD.*$/)             {  }
        # Ignored -> Standby Power Supply (3.3V/5V)
        elsif ($physicalPort_s =~ m/^VEVRSB$/)              {  }
        # Ignored -> External Pass Device gate control for EVR13
        elsif ($physicalPort_s =~ m/^VGATE1P$/)             {  }
        # Ignored -> Power On Reset Input
        elsif ($physicalPort_s =~ m/^PORST_n$/)             {  }
        # Ignored -> External System Request
        elsif ($physicalPort_s =~ m/^ESR\d_.*$/)            {  }
        # Ignored -> External Pass Device gate
        elsif ($physicalPort_s =~ m/^VGATE3P$/)             {  }
        # Ignored -> Digital Power Supply for EBU
        elsif ($physicalPort_s =~ m/^VEBU$/)                {  }

        # Should not be reached
        else
        {
            # This is important to see that there is an unhandled physicalPort which you should look at
            $PinStatistic_h{Unknown}{Number}++;
            if(defined($PinStatistic_h{Unknown}{Name}))
            {
                $PinStatistic_ph->{Unknown}{Name} = $PinStatistic_ph->{Unknown}{Name} . ", $physicalPort_s";
            }
            else
            {
                $PinStatistic_ph->{Unknown}{Name} = $physicalPort_s;
            }

            print "Warning: $physicalPort_s is Unknow and will be ignored. Take care of it !!!\n"
        }
    }

    return (\%PinDetails_h, \%InputModes_h, \%OutputModes_h);
}


sub GetAllPins
{
    my $pinDesc_ph = $_[0];
    my %Pin_h;

    my $PinMode_s = $pinDesc_ph->{'spirit:busInterfaces'}{'spirit:busInterface'}{'spirit:system'}{'spirit:group'};
    
    if (($PinMode_s ne 'pins') && ($PinMode_s ne 'balls'))
    {
        print "Error invalid <spirit:group> expected pins or balls, found $PinMode_s !\n";
        exit;
    }
    
    # Loop over all available pins
    foreach my $PortPin_ph (@{$pinDesc_ph->{'spirit:busInterfaces'}{'spirit:busInterface'}{'spirit:portMaps'}{'spirit:portMap'}})
    {
        my $PinName_s; 
        
        if($PinMode_s eq 'balls')
        {
            $PinName_s = $PortPin_ph->{'spirit:logicalPort'}{'spirit:name'};
        }
        else
        {
            if ( $PortPin_ph->{'spirit:logicalPort'}{'spirit:vector'}{'spirit:left'} eq $PortPin_ph->{'spirit:logicalPort'}{'spirit:vector'}{'spirit:right'}  )
            {     
                $PinName_s = $PortPin_ph->{'spirit:logicalPort'}{'spirit:vector'}{'spirit:left'};
            }
            else
            {
                print "Error spirit:left != spirit:right for\n"; 
                exit;
            }
            
        }
        
        # Check if each logicalPort is unique (exists only once) should not occur but who knows ;-)
        if (exists $Pin_h{$PinName_s})
        {
            print "logicalPort: " . $PinName_s . " already exists\n";
            exit;
        }

        $Pin_h{$PinName_s} = {
            physicalPort => $PortPin_ph->{'spirit:physicalPort'}{'spirit:name'},,
        };
    }

    return \%Pin_h;
}

sub NormalizeAlternateFunctions
{
    my $AlternateFunction = $_[0];
    my $Location_s        = $_[1];

    my %result_h;

    ### GTM
    if($AlternateFunction =~ m/^(GTM)_(TIN|TOUT)\d+/)
    {
        $result_h{Module}                   = $1;
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }
    elsif($AlternateFunction =~ m/^(GTM)_CLK(\d+)/)
    {
       $result_h{Module}                   = $1;
	   # Needs to be GTM_ECLKx because rba_Gtm is forwarding it this way
       $result_h{AlternateFunctionName}    = "GTM_ECLK" .$2;
    }

    # EVR HSM PMU SMU
    elsif($AlternateFunction =~ m/^(EVR|HSM|PMU|SMU)_.*/)
    {
        return undef;
    }

    ### ASC
    elsif($AlternateFunction =~ m/^ASCLIN(\d)_(.*)/)
    {
        $result_h{Module}                   = 'ASC';
        $result_h{AlternateFunctionName}    = "ASC$1_$2";
    }

    ### CAN
    elsif($AlternateFunction =~ m/^CAN\d_.*/)
    {
        $result_h{Module}                   = 'CAN';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }
    elsif($AlternateFunction =~ m/^TTCAN_(.*)/)
    {
        $result_h{Module}                   = 'CAN';
        $result_h{AlternateFunctionName}    = "CAN_$1";
    }
    elsif($AlternateFunction =~ m/^CANR\d_.*/)
    {
        $result_h{Module}                   = 'CAN';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### OCDS
    elsif($AlternateFunction =~ m/^OCDS_.*/)
    {
        return undef;
    }

    ### CIF
    elsif($AlternateFunction =~ m/^CIF_.*/)
    {
        return undef;
    }

    ### HSCT
    elsif($AlternateFunction =~ m/^HSCT_.*/)
    {
        $result_h{Module}                   = 'HSCT';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### SPI
    elsif($AlternateFunction =~ m/^Q(SPI)(\d_SLSO\d+)/)
    {
        $result_h{Module}                   = $1;
        $result_h{AlternateFunctionName}    = $1 . $2;
    }
    elsif($AlternateFunction =~ m/^Q(SPI)(\d_SCLK.*)/)
    {
        $result_h{Module}                   = $1;
        $result_h{AlternateFunctionName}    = $1 . $2;
    }
    elsif($AlternateFunction =~ m/^Q(SPI)(\d_MRST\w*)/)
    {
        $result_h{Module}                   = $1;
        $result_h{AlternateFunctionName}    = $1 . $2;
    }
    elsif($AlternateFunction =~ m/^Q(SPI)(\d_MTSR\w*)/)
    {
        $result_h{Module}                   = $1;
        $result_h{AlternateFunctionName}    = $1 . $2;
    }
    elsif($AlternateFunction =~ m/^Q(SPI)(\d_SLSI\w)/)
    {
        $result_h{Module}                   = $1;
        $result_h{AlternateFunctionName}    = $1 . $2;
    }
    elsif($AlternateFunction =~ m/^Q(SPI)(\d_HSICIN\w)/)
    {
        $result_h{Module}                   = $1;
        $result_h{AlternateFunctionName}    = $1 . $2;
    }

    ### SENT
    elsif($AlternateFunction =~ m/^(SENT)_SENT\d\w/)
    {
        $result_h{Module}                   = $1;
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }
    elsif($AlternateFunction =~ m/^(SENT)_SPC\d/)
    {
        $result_h{Module}                   = $1;
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### ADC
    elsif($AlternateFunction =~ m/^V(ADC_)G(\d+)_(\d+)/)
    {
        $result_h{Module}                   = 'ADC';
        $result_h{AlternateFunctionName}    = "ADC$2_CH$3";
    }
    elsif($AlternateFunction =~ m/^VADC_(EMUX\d\d)/)
    {
        $result_h{Module}                   = 'ADC';
        $result_h{AlternateFunctionName}    = "ADC_$1";
    }
    elsif($AlternateFunction =~ m/^VADC_G(\d)(BFL\d)/)
    {
        $result_h{Module}                   = 'ADC';
        $result_h{AlternateFunctionName}    = "ADC$1_$2";
    }

    ### MSC
    elsif($AlternateFunction =~ m/^MSC\d_\.*/)
    {
        $result_h{Module}                   = 'MSC';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### CCU
    elsif($AlternateFunction =~ m/^CCU6(0|1)_.*/)
    {
        $result_h{Module}                   = 'CCU';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### ETH
    elsif($AlternateFunction =~ m/^ETH_.*/)
    {
        $result_h{Module}                   = 'ETH';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### GPT
    elsif($AlternateFunction =~ m/^GPT120_.*/)
    {
        $result_h{Module}                   = 'GPT';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### I2C
    elsif($AlternateFunction =~ m/^I2C\d_.*/)
    {
        $result_h{Module}                   = 'I2C';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### ERAY
    elsif($AlternateFunction =~ m/^ERAY\d*_.*/)
    {
        $result_h{Module}                   = 'ERAY';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### PSI
    elsif($AlternateFunction =~ m/^PSI5(|S)_.*/)
    {
        $result_h{Module}                   = 'PSI';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### DSADC
    elsif($AlternateFunction =~ m/^DSADC_(\w+)(\d)(\w+)/)
    {
        $result_h{Module}                   = 'DSADC';
        $result_h{AlternateFunctionName}    = "DSADC$2_$1$3";
    }
    elsif($AlternateFunction =~ m/^DSADC_(\w+)(\d)/)
    {
        $result_h{Module}                   = 'DSADC';
        $result_h{AlternateFunctionName}    = "DSADC$2_$1";
    }
    elsif($AlternateFunction =~ m/^DSADC_(CGPWMN|CGPWMP|SGNA|SGNB)/)
    {
        $result_h{Module}                   = 'DSADC';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### SCU
    elsif($AlternateFunction =~ m/^SCU_.*/)
    {
        $result_h{Module}                   = 'SCU';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ### EBU
    elsif($AlternateFunction =~ m/^EBU_.*/)
    {
        $result_h{Module}                   = 'EBU';
        $result_h{AlternateFunctionName}    = $AlternateFunction;
    }

    ###
    else
    {
        print "Warning: Unmatched Alternate Function $AlternateFunction at $Location_s\n";
        return undef;
    }

    return \%result_h;
}
