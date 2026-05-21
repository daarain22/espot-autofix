#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#

####################################################################################################
#
#   sub GetDeviceClock
#   sub GetSequencerClock
#
#   sub mVBoost2Dac8Val    ( outdated mVBoost2DacVal )
#   sub mABoost2Dac4Val
#
#   sub mA2Dac8Val         ( outdated Ampere2Dac8Val )
#   sub Dac8Val2mA         ( outdated Dac8Val2Ampere )
#   sub DacTolr_mA
#
#   sub DacTolr_mV
#
#   sub ns2Ticks           ( outdated  us2TimerTicks )
#   sub ns2TicksPreScaler  ( outdated  us2TimerTicksPreScaler )
#   sub TicksPrescaler2ns  ( outdated  TimerTicks2usPreScaler )
#   sub TicksTolr_ns
#
#   sub SelectVariant
#   sub CountCodeLines
#   sub GetCodeSize
#
#####################################################################################################
package rba_IoExtFscSrv_Library;
require Exporter;

use strict;

# -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -   -
####################################################################################################

#---------------------------------------------------------------------------------------------------
#
# GetDeviceClock
#
# \return  device clock (typically fix 24Mhz)
# \retval  frequence in Mhz
#
#---------------------------------------------------------------------------------------------------
sub GetDeviceClock
{
    return (24);   # fix to 24 Mhz
}

#---------------------------------------------------------------------------------------------------
#
# GetSequencerClock
#
# \return  sequencer clock (typically fix 6Mhz )
# \retval  frequence in Mhz
#
#---------------------------------------------------------------------------------------------------
sub GetSequencerClock
{
    return (GetDeviceClock() / 4); # fix to 6Mhz
}
#---------------------------------------------------------------------------------------------------
#
# mVBoost2Dac8Val ( outdated mVBoost2DacVal)
#
# Calculate Milli-Volts Boost voltage to DAC value
# ----------------------------------------------------------------------------------------------
#                                              VBoost                    mVBoost
# VBoost = DAC_Val * 312.5mV  ==>  DAC_Val = ----------  ==>  DAC_Val = ------------
#                                             312.5mV                    312.5 V
# ----------------------------------------------------------------------------------------------
#
# \param   [0]  Required voltage (mV)
#
# \return  8bit DAC value
# \retval  8bit DAC value
#
#---------------------------------------------------------------------------------------------------
sub mVBoost2DacVal
{
    # outdated please use subfunction directly
    return(mVBoost2Dac8Val($_[0]));
}
sub mVBoost2Dac8Val
{
    my $mVBoost_s  = $_[0];

    # ----------------------------------------------------------------------------------------------
    my $DAC_Val_s  = ($mVBoost_s) / 312.5;
    # ----------------------------------------------------------------------------------------------
    my $integerPlaces_s = int( $DAC_Val_s );
    my $decimalPlaces_s = $DAC_Val_s - int( $DAC_Val_s );

    # round up
    if ($decimalPlaces_s > 0.5)
    {
        $integerPlaces_s += 1;
    }

    return( $integerPlaces_s );
}

#------------------------------------------------------------------------------
# mABoost2Dac4Val
#
# Calculate milli-amperes to  4 bit DAC value (dac4neg register)
#
#----------------------------------------------------------------------------------------------
#         (DAC_Value * 156.25mV - 250mV)                         I * 2 * Shunt + 250mV
#    I = --------------------------------    <=>   DAC_Value =  -------------------------
#                   2 * Shunt                                          156,25mv
#----------------------------------------------------------------------------------------------
#
# \param   [0]  current mA
# \param   [1]  impedance of Shunt in mOhm
#
# \return  4bit DAC value
# \retval  4bit DAC value
#
#---------------------------------------------------------------------------------------------------
sub mABoost2Dac4Val
{
    my $A_s     = $_[0]/1000;   # convert to Ampere
    my $Ohm_s   = $_[1]/1000;   # convert to Ohm

    # ----------------------------------------------------------------------------------------------
    my $dacVal_s = (($A_s * $Ohm_s * 2 ) + 0.250) / 0.15625;
    # ----------------------------------------------------------------------------------------------

    my $integerPlaces_s = int( $dacVal_s );
    my $decimalPlaces_s = $dacVal_s - int( $dacVal_s );

    # round up
    if ($decimalPlaces_s > 0.5)
    {
        $integerPlaces_s += 1;
    }

    # Limit to 4bits
    if ($integerPlaces_s > 15 )
    {
        $integerPlaces_s = 15;
    }

    return( $integerPlaces_s );
}

#---------------------------------------------------------------------------------------------------
# mA2Dac8Val  ( outdated Ampere2Dac8Val )
#
# Calculate current to 8bit DAC value (formular based on device specification eMGS625 V3.0)
#
# ----------------------------------------------------------------------------------------------
#            ( I(mA) * Shunt(mOhm) * Gain(10^-3)/1000) ) + 250000uV   <===            ( I(A) * Shunt(Ohm) * Gain ) + 250mV
# Dac8val =  -------------------------------------------------------  <=== Dac8val =  ------------------------------------
#                         9766uV                                      <===                         9.766mV
# ----------------------------------------------------------------------------------------------
#
# \param   [0]  current in milliAmpere                     e.g. 12550
# \param   [1]  impedance of Shunt in milliOhm             e.g. 10
# \param   [2]  gain of differential amplifier in 10^-3    e.g. 5790
#
# \return  8bit DAC value                                  e.g. 0x64
# \retval  8bit DAC value
#
#---------------------------------------------------------------------------------------------------
sub Ampere2Dac8Val
{
    my $Ampere_s = $_[0];   # Ampere
    my $Ohm_s    = $_[1];   # Ohm
    my $gain_s   = $_[2];   # gain

    # outdated please use subfunction directly
    return  ( mA2Dac8Val( $Ampere_s*1000 , $Ohm_s*1000 , $gain_s*1000 ) );
}
sub mA2Dac8Val
{
    my $milliAmpere_s = $_[0];   # milliAmpere
    my $milliOhm_s    = $_[1];   # milliOhm
    my $milliGain_s   = $_[2];   # milliGain

    # ----------------------------------------------------------------------------------------------
    my $dacVal_s = (($milliAmpere_s * $milliOhm_s * ($milliGain_s / 1000) ) + 250000) / 9766;
    # print "mA2Dac8Val:(".$milliAmpere_s."*".$milliOhm_s."*(".$milliGain_s."/1000) ) + 250000 / 9766 = ".$dacVal_s."\n";
    # ----------------------------------------------------------------------------------------------

    my $Dac8Val_s       = int( $dacVal_s );
    my $decimalPlaces_s = $dacVal_s - int( $dacVal_s );

    # round up
    if ($decimalPlaces_s > 0.5) #
    {
        $Dac8Val_s += 1;
    }

    # Limit to 8bits
    if ($Dac8Val_s > 255 )
    {
        $Dac8Val_s = 255;
    }

    return( $Dac8Val_s );
}

#---------------------------------------------------------------------------------------------------
#
# Dac8Val2mA
#
# Calculate  8bit DAC value to amperes (formular based on device specification eMGS625 V3.0)
#
# ----------------------------------------------------------------------------------------------
#          (DAC_Value * 9.766mV - 250mV)                         I * Gain * Shunt + 250mV
#     I = -------------------------------    <=>   DAC_Value =  -------------------------
#                 Gain * Shunt                                          9.766mV
# ----------------------------------------------------------------------------------------------
#
# \param   [0]  8bit DAC value                           e.g. 0x64
# \param   [1]  impedance of Shunt in milliOhm           e.g. 10
# \param   [2]  gain of differential amplifier in 10^-3  e.g. 5790
#
# \return  current in Ampere
# \retval  current in Ampere
#
#---------------------------------------------------------------------------------------------------
sub Dac8Val2Ampere
{
    my $dacVal_s = $_[0];
    my $Ohm_s    = $_[1];    # Ohm
    my $gain_s   = $_[2];    # Gain

    # outdated please use subfunction directly
    return  ( Dac8Val2mA( $dacVal_s , $Ohm_s*1000 , $gain_s*1000 ) / 1000 );
}
sub Dac8Val2mA
{
    my $dac8Val_s   = $_[0];   # 8 bit register value
    my $milliOhm_s  = $_[1];   # milliOhm
    my $milliGain_s = $_[2];   # milliGain

    # ----------------------------------------------------------------------------------------------
    my $milliAmpere_s = ( ($dac8Val_s * 9766) - 250000 ) / ( $milliOhm_s * ($milliGain_s/1000) );
    #print "Dac8Val2mA:(".$dac8Val_s."* 9766) - 250000 ) / ( ".$milliOhm_s."*(".$milliGain_s."/1000) ) = ".$milliAmpere_s."\n";
    # ----------------------------------------------------------------------------------------------

    return( $milliAmpere_s );
}

#---------------------------------------------------------------------------------------------------
#
# DacTolr_mA
#
# Tolerance in mA for parameters using the conversion routine FscSrv_MilliAmpere2Dac8Val.
# The maximum deviation is more than the half resolution of the DAC as the conversion routine
# doesn't round exactly => use the full resolution to be on the save side
#
# \param   [0]  Resistance of shunt in Ohm
# \param   [1]  gain of differential amplifier
#
# \return  current tolerance
# \retval  tolerance in mA
#
#---------------------------------------------------------------------------------------------------
sub DacTolr_mA
{
    my $rShunt_s = $_[0];
    my $gain_s   = $_[1];

    # DAC resolution (9.766mV) / (resistance shunt * gain)
    return( int( 9.766 / ($rShunt_s * $gain_s )) );
}

#---------------------------------------------------------------------------------------------------
#
# DacTolr_mV
#
# Tolerance in mV for parameters using the conversion routine FscSrv_MilliVolt2Dac4Val.
# The maximum deviation is more than the half resolution of the DAC as the conversion routine
# doesn't round exactly => use the full resolution to be on the save side
#
# \return  voltage tolerance
# \retval  tolerance in mV
#
#---------------------------------------------------------------------------------------------------
sub DacTolr_mV
{

    # DAC resolution (312,5mV)
    return( 313 );
}

#---------------------------------------------------------------------------------------------------
# ns2Ticks
# us2TimerTicks
#
# Calculates the number of timer ticks from time
#
# \param   [0]  time in microseconds
#
# \return  timer ticks
# \retval  timer ticks
#
#---------------------------------------------------------------------------------------------------
sub ns2Ticks
{
    my $nanoseconds_s = $_[0];

    return ( int ( us2TimerTicks ( $nanoseconds_s / 1000 ) ) );
}
sub us2TimerTicks
{
    my $microseconds_s = $_[0];
    my $timerticks_s   = $microseconds_s * GetSequencerClock();

    if( ($timerticks_s - int($timerticks_s)) > 0.5 )
    {
        $timerticks_s = int($timerticks_s) + 1;
    }
    else
    {
        $timerticks_s = int($timerticks_s);
    }

    return ($timerticks_s);
}

#---------------------------------------------------------------------------------------------------
#
# ns2TicksPreScaler
# us2TimerTicksPreScaler (outdated)
#
# Calculates the number of timer ticks from time
#
#
# \param   [0]  time in microseconds
# \param   [1]  the incredible prescaler
#
# \return  timer ticks
# \retval  timer ticks
#
#---------------------------------------------------------------------------------------------------
sub ns2TicksPreScaler
{
    my $nanoseconds_s = $_[0];
    my $prescaler_s   = $_[1];

    return ( int ( us2TimerTicksPreScaler ( $nanoseconds_s / 1000 , $prescaler_s ) ) );
}
sub us2TimerTicksPreScaler
{
    my $microseconds_s = $_[0];
    my $prescaler_s    = $_[1];
    my $timerticks_s   = ($microseconds_s * GetSequencerClock() ) / $prescaler_s;

    if ( ($timerticks_s - int($timerticks_s)) > 0.5 )
    {
        $timerticks_s = int($timerticks_s) + 1;
    }
    else
    {
        $timerticks_s = int($timerticks_s);
    }

    return ($timerticks_s);
}

#---------------------------------------------------------------------------------------------------
#
# TicksPrescaler2ns
# TimerTicks2usPreScaler
#
# Calculates the number of timer ticks from time
#
#
# \param   [0]  timer ticks
# \param   [1]  the incredible prescaler
#
# \return  time in microseconds
# \retval  time in microseconds
#
#---------------------------------------------------------------------------------------------------
sub TicksPrescaler2ns
{
    my $timerticks_s   = $_[0];
    my $prescaler_s    = $_[1];

    return ( ($timerticks_s * $prescaler_s * 1000) / GetSequencerClock() );
}
sub TimerTicks2usPreScaler
{
    my $timerticks_s   = $_[0];
    my $prescaler_s    = $_[1];

    return ( ($timerticks_s * $prescaler_s) / GetSequencerClock() );
}

#---------------------------------------------------------------------------------------------------
#
# TicksTolr_ns
#
# Tolerance in ns for timing parameters using the conversion routine FscSrv_NanoSeconds2TimerVal.
# The maximum deviation is one timer tick as the conversion routine doesn't round.
#
# \param   [0]  prescaler
#
# \return  time tolerance
# \retval  tolerance in ns
#
#---------------------------------------------------------------------------------------------------
sub TicksTolr_ns
{
    my $prescaler_s = $_[0];
    # device clock prescaler * 1000 * prescaler / device clock + 1
    return ( int((1000 * $prescaler_s) / GetSequencerClock() + 1) );
}

#---------------------------------------------------------------------------------------------------
#
# SelectVariant
#
# Hide disabled variant code
#
#
# \param   [0] (in)  address of source file
# \param   [1] (out) address of destination file
# \param   [2] (in)  address of variant hash
# \param   [3] (in)  additional info to be display in case of error
#
# \return  -
# \retval  -
#
#---------------------------------------------------------------------------------------------------
sub SelectVariant
{
    my $source_ps   = $_[0];    # address of source array of lines  ("source file")
    my $target_ps   = $_[1];    # address of target array ("destination file")
    my $variants_ph = $_[2];    # address of variant hash (hold setup of all varainats)
    my $errortext_s = $_[3];    # additional info to be display in case of error

    my @working_a   = "";
    my @temp_a      = "";
    my %variants_h;
    my $line;
    my $stCodeVisible_s;
    my $handledVariant_s;
    my $iteration_s;
    #-----------------------------------------------------------------------------------------------------------
    # Convert string into array of lines
    @working_a         =  split /\n/, $$source_ps;
    # Restore \n
    foreach $line (@working_a)
    {
        push @temp_a, $line."\n";
    }
    @working_a = @temp_a;

    %variants_h        =  %{$variants_ph};
    #-----------------------------------------------------------------------------------------------------------
    # now go through the source code until all variants have been processed
    $stCodeVisible_s = 1;
    do
    {
        $iteration_s      = 0;
        $handledVariant_s = "";
        @temp_a           = "";
        # parse through every line of the remaining code
        foreach $line (@working_a)
        {
            # check if I find an "#begin variant" line
            if ( $line =~ m/#variant\s*begin\s*(\S*)/ )
            {
                my $currentVariant_s = $1;

                # mark that I have to stay in the loop at least one more time
                $iteration_s = 1;
                # process this variant only if no other variant is active yet
                if ($handledVariant_s eq "")
                {
                    if ($variants_h{$currentVariant_s} eq "ENABLE")
                    {
                        # this variant is enabled => do not hide the code!
                        $stCodeVisible_s  = 1;
                        $handledVariant_s = $currentVariant_s;
                        push @temp_a, "*                                                                                                     *\n";
                        push @temp_a, "* x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x *\n";
                        push @temp_a, "* x variant begin $handledVariant_s\n";
                    }
                    elsif ($variants_h{$currentVariant_s} eq "DISABLE")
                    {
                        # this variant is disabled => hide this code!
                        $stCodeVisible_s  = 0;
                        $handledVariant_s = $currentVariant_s;
                    }
                    else
                    {
                        # error: variant has not been defined!
                        conf_process::Exit("# ERROR (rba_IoExtFscSrv_Library.pm - SelectVariant)                     \n". ### error
                                           "#          Variant ".$currentVariant_s." is neither enabled nor disabled \n". ### error
                                           "# ---------------------------------------------------------------------- \n". ### error
                                           $errortext_s."\n".                                                             ### error
                                           "# ---------------------------------------------------------------------- \n"  ### error
                                          );                                                                              ### error
                    }
                    $line ='';
                }
            }
            #---------------------------------------------------------------------------------------------------
            # check if I can find an "#end variant" line
            elsif ( $line =~ m/#variant\s*end\s*(\S*)/ )
            {
                my $currentVariant_s = $1;

                # check if this is the variant which I am currently processing
                if ($handledVariant_s eq $currentVariant_s)
                {
                    # close the active variant
                    if ($stCodeVisible_s == 1)
                    {
                        # the active variant is enabled => put commend
                        push @temp_a, "* x variant end   $handledVariant_s\n";
                        push @temp_a, "* x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x *\n";
                        push @temp_a, "*                                                                                                     *\n";
                        $handledVariant_s = "";
                    }
                    else
                    {
                        # the active variant is disabled => make the following code visible again
                        $stCodeVisible_s  = 1;
                        $handledVariant_s = "";
                    }
                    $line ='';
                }
            }
            #---------------------------------------------------------------------------------------------------
            # check if I can find an "#else variant" line
            elsif ( $line =~ m/#variant\s*else\s*(\S*)/ )
            {
                my $currentVariant_s = $1;

                # check if this is the variant which I am currently processing
                if ($handledVariant_s eq $currentVariant_s)
                {
                    if ($stCodeVisible_s == 1)
                    {
                        # the active variant is enabled => visible code ends here
                        push @temp_a, "* x variant end   ".$handledVariant_s." \n";
                        push @temp_a, "* x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x *\n";
                        push @temp_a, "*                                                                                                     *\n";
                        $stCodeVisible_s = 0;
                    }
                    else
                    {
                        # the active variant is disabled => the else branch gets visible
                        push @temp_a, "*                                                                                                     *\n";
                        push @temp_a, "* x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x x *\n";
                        push @temp_a, "* x variant else  ".$handledVariant_s."\n";
                        $stCodeVisible_s = 1;
                    }
                    $line ='';
                }
            }
            #---------------------------------------------------------------------------------------------------
            # now we know if this line of code is allowed in the destination file or not
            if ($stCodeVisible_s == 1)
            {
                # copy this line of code into the temporary file content
                push @temp_a, $line ;
            }
        }
        #-------------------------------------------------------------------------------------------------------
        # now all lines of code are through => no variant must still be active!
        if ( $handledVariant_s ne "" )
        {
            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Library.pm - SelectVariant)                     \n". ### error
                               "           Variant ".$handledVariant_s." is not closed                   \n". ### error
                               "# ---------------------------------------------------------------------- \n". ### error
                               $errortext_s."\n".                                                             ### error
                               "# ---------------------------------------------------------------------- \n"  ### error
                              );                                                                              ### error
        }
        #-------------------------------------------------------------------------------------------------------
        # copy this step of processing into the destination file content
        @working_a = @temp_a;
    } while ($iteration_s);

    # Clear destination string
    $$target_ps = "";
    # Convert array of lines into string
    foreach $line (@working_a)
    {
        $$target_ps .= $line;
    }
}

#---------------------------------------------------------------------------------------------------
# CountCodeLines - count the lines of microcode in between a begin and end preprocessor directives
#                  the result can be adjusted by add and sub preprocessor directives
#
# Info             error in case begin-end is not complete
#                  error in case begin or end is found more then once
#                  adjustment can bring the count into negative value ( no check is done )
#                  label ignored in case only adjust directives found ( no error)
#                  label can overlap other label
#
# example                         codeline
#                                 codeline
#                  #count begin <MyLabelname>
#                                 codeline
#                  #count add1 <MyLabelname>
#                                 codeline
#                  #count sub2 <MyLabelname>
#                                 codeline
#                  #count end <MyLabelname>
#                                 codeline
#                  #count add2 <MyLabelname>
#                                 codeline
#                                 codeline
#
# \param   [0]  (in) pointer to source string      (    with #count labels )
# \param   [1]  (out)pointer to destination string ( without #count labels )
# \param   [2]  (out)pointer to result hash
# \param   [3]  (int)additional info to be display in case of error
#
# \return  -
# \retval  -
#
#---------------------------------------------------------------------------------------------------
sub CountCodeLines
{
    my $srcFile_ps  = $_[0];    # pointer to source string ("source file")
    my $dstFile_ps  = $_[1];    # pointer to target string ("destination file")
    my $results_ph  = $_[2];    # pointer to result hash ( count values for several labels of the code)
    my $errortext_s = $_[3];    # additional info to be display in case of error

    my %allLabels_h;
    my @useLabels_a;

    #-----------------------------------------------------------------------------------------------
    # Convert source file string into array of lines, without \n at the EOL
    #-----------------------------------------------------------------------------------------------
    my @srcCode_a = split /\n/, $$srcFile_ps;

    #-----------------------------------------------------------------------------------------------
    # Get all the count labels and store them
    #-----------------------------------------------------------------------------------------------
    my $cntLine_s = 0;
    foreach my $line_s (@srcCode_a)
    {
        # check if there is a BEGIN or END label - which can be availbale on timeh
        if ($line_s =~ m/#count\s+(begin|end)\s+(\S*)/)
        {
            my $labelType_s = $1;
            my $labelName_s = $2;

            if (exists $allLabels_h{$labelName_s}{$labelType_s})
            {
                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Library.pm - CountCodeLines)                      \n". ### error
                                   "#        Count mark exists more then once                                  \n". ### error
                                   "# labelname       ".$labelName_s."                                         \n". ### error
                                   "# found at line   [".$cntLine_s."] ".$line_s."                             \n". ### error
                                   "# already at line [".$allLabels_h{$labelName_s}{$labelType_s}."] ".@srcCode_a[$allLabels_h{$labelName_s}{$labelType_s}]."\n".
                                   "# ----------------------------------------------------------------------   \n". ### error
                                   $errortext_s.                                                                    ### error
                                   "# ----------------------------------------------------------------------   \n". ### error
                                   $$srcFile_ps                                                                     ### error
                                  );                                                                                ### error
            }
            $allLabels_h{$labelName_s}{$labelType_s} = $cntLine_s;
        }
        # check if there is a ADD or SUB label - which can be available several times
        elsif ($line_s =~ m/#count\s+(add|sub)(\d+)\s+(\S*)/)
        {
            my $labelType_s = $1;
            my $labelVal_s  = $2;
            my $labelName_s = $3;

            if (exists $allLabels_h{$labelName_s}{$labelType_s})
            {
                $allLabels_h{$labelName_s}{$labelType_s} += $labelVal_s;
            }
            else
            {
                $allLabels_h{$labelName_s}{$labelType_s} = $labelVal_s;
            }
        }
        # count line which can not be processed
        elsif ($line_s =~ m/#count\s*/)
        {
            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Library.pm - CountCodeLines)                    \n". ### error
                               "#        wrong '#count  syntax                                           \n". ### error
                               "#       ".$line_s."                                                      \n". ### error
                               "# ---------------------------------------------------------------------- \n". ### error
                               "# Valid syntax  #count begin      <labelname>                            \n". ### error
                               "#               #count end        <labelname>                            \n". ### error
                               "#               #count add<value> <labelname>                            \n". ### error
                               "#               #count sub<value> <labelname>                            \n". ### error
                               "# ---------------------------------------------------------------------- \n". ### error
                               $errortext_s.                                                                  ### error
                               "# ---------------------------------------------------------------------- \n". ### error
                               $$srcFile_ps                                                                   ### error
                              );                                                                              ### error
        }

        $cntLine_s++;
    }

    #-----------------------------------------------------------------------------------------------
    # Check the count labels against integrity
    # labels ignored which have only add-sub without begin-end
    #-----------------------------------------------------------------------------------------------
    foreach my $currentLabel_s ( sort (keys(%allLabels_h) ) )
    {
        if (   ( exists $allLabels_h{$currentLabel_s}{begin} )
            && ( exists $allLabels_h{$currentLabel_s}{end}   )
           )
        {
            if ( $allLabels_h{$currentLabel_s}{begin} <= $allLabels_h{$currentLabel_s}{end} )
            {
                # label usable begin-end available and in sequence
                push @useLabels_a , $currentLabel_s ;
            }
            else
            {
                conf_process::Exit("# ERROR (rba_IoExtFscSrv_Library.pm - CountCodeLines)                \n". ### error
                                   "#        >#count end< befor >#count begin<                           \n". ### error
                                   "#        for label ".$currentLabel_s."                               \n". ### error
                                   "# ------------------------------------------------------------------ \n". ### error
                                   $errortext_s.                                                              ### error
                                   "# ------------------------------------------------------------------ \n". ### error
                                   $$srcFile_ps                                                               ### error
                                  );                                                                          ### error
            }
        }
        elsif ( exists $allLabels_h{$currentLabel_s}{end} )
        {
            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Library.pm - CountCodeLines)                    \n". ### error
                               "#        missing >#count begin< for ".$currentLabel_s."                  \n". ### error
                               "# ---------------------------------------------------------------------- \n". ### error
                               $errortext_s.                                                                  ### error
                               "# ---------------------------------------------------------------------- \n". ### error
                               $$srcFile_ps                                                                   ### error
                              );                                                                              ### error
        }
        elsif ( exists $allLabels_h{$currentLabel_s}{begin} )
        {
            conf_process::Exit("# ERROR (rba_IoExtFscSrv_Library.pm - CountCodeLines)                    \n". ### error
                               "#        missing >#count end< for ".$currentLabel_s."                    \n". ### error
                               "# ---------------------------------------------------------------------- \n". ### error
                               $errortext_s.                                                                  ### error
                               "# ---------------------------------------------------------------------- \n". ### error
                               $$srcFile_ps                                                                   ### error
                              );                                                                              ### error
        }
    }

    #-----------------------------------------------------------------------------------------------
    # now copy the code to be counted into an array and call the
    # microcode service for counting
    #-----------------------------------------------------------------------------------------------
    foreach my $currentLabel_s ( sort @useLabels_a )
    {
        # copy the lines in between the begin-end label into a string and add the missing "\n"
        my $codeSnippet_s = '';
        for (my $i  = $allLabels_h{$currentLabel_s}{begin};
                $i <= $allLabels_h{$currentLabel_s}{end};
                $i++
            )
        {
            $codeSnippet_s .= $srcCode_a[$i] . "\n";
        }

        # call the microcode service
        my $cntVal = GetCodeSize(\$codeSnippet_s);

        # adjust value by the optional add/sub
        if (exists $allLabels_h{$currentLabel_s}{add})
        {
            $cntVal += $allLabels_h{$currentLabel_s}{add};
        }
        if (exists $allLabels_h{$currentLabel_s}{sub})
        {
            $cntVal -= $allLabels_h{$currentLabel_s}{sub};
        }

        $results_ph->{$currentLabel_s} = $cntVal;
    }

    #-----------------------------------------------------------------------------------------------
    # create destination file without the count lines
    #-----------------------------------------------------------------------------------------------
    $$dstFile_ps = ""; # clear destination before setup the destination file
                       # this is needed if the caller use same pointer for source file and destination file
    foreach my $line_s (@srcCode_a)
    {
        # remove all count lines of the code by copy only all other lines to destination file
        if ( $line_s !~ m/#count/ )
        {
            $$dstFile_ps .= $line_s . "\n";
        }
    }
}

#--------------------------------------------------------------------------------------------------
# GetCodeSize - Calculates the number of instructions in a microcode
#               1) copy file to temporary location
#               2) remove all line which hold no code
#               3) count lines of code (each line represent on code word)
#
# Info          The compiler cannot be used for evaluation of the code size.
#               Because the compiler can only return the code size if the syntax is ok
#
# \param   [0]  (in) pointer to source string
#
# \return  number of instructions
# \retval  number of instructions
#
#---------------------------------------------------------------------------------------------------
sub GetCodeSize
{
    my $srcFile_ps  = $_[0];    # pointer to source string ("source file")

    if ($$srcFile_ps eq "")
    {
        return(0);
    }      # fast return (with code size 0) if given file is empty

    #-----------------------------------------------------------------------------------------------
    my @working_a;
    my @temp_a;
    my $ctInst_s = 0;

    #-----------------------------------------------------------------------------------------------
    # Convert source file string into array of lines
    #-----------------------------------------------------------------------------------------------
    @working_a =  split /\n/, $$srcFile_ps;
    # Restore \n
    foreach my $line_s (@working_a)
    {
        push @temp_a, $line_s."\n";
    }
    @working_a = @temp_a;

    #-----------------------------------------------------------------------------------------------
    # 0. Remove comment part inside a line -
    #    be carefull comments can start and end and code can be behind the comment
    @temp_a = "";
    foreach my $line_s (@working_a)
    {
        $line_s =~ s/\*[^\*]*\*//;
        push @temp_a, $line_s;
    }
    @working_a = @temp_a;
    #-----------------------------------------------------------------------------------------------
    # 1. Remove all lines of only comment ("*..." or " *...")
    @temp_a = "";
    foreach my $line_s (@working_a)
    {
        # eventl. Whitespaces, dann "*", dann eventl. irgendwas
        if ( !($line_s =~ m/^\s*\*/) )            { push @temp_a, $line_s; }
    }
    @working_a = @temp_a;
    #-----------------------------------------------------------------------------------------------
    # 2. Remove all #defines and #variants
    @temp_a = "";
    foreach my $line_s (@working_a)
    {
        # eventl. Whitespaces, dann "#", dann eventl. irgendwas
        if ( !($line_s =~ m/^\s{0,}\#.{0,}$/) )   { push @temp_a, $line_s; }
    }
    @working_a = @temp_a;
    #-----------------------------------------------------------------------------------------------
    # 3. Remove all lines with no ";"
    @temp_a = "";
    foreach my $line_s (@working_a)
    {
        if ( $line_s =~ m/^.{0,};.{0,}$/ )        { push @temp_a, $line_s;}
    }
    @working_a = @temp_a;
    #-----------------------------------------------------------------------------------------------
    # 4. Remove all empty lines
    @temp_a = "";
    foreach my $line_s (@working_a)
    {
        if ( ! ($line_s =~ m/^\s{0,}$/) )         { push @temp_a, $line_s;}
    }
    @working_a = @temp_a;
    #-----------------------------------------------------------------------------------------------
    # 5. Count all lines with a ";"
    foreach my $line_s (@working_a)
    {
        if ( $line_s =~ m/^.{0,};.{0,}$/ )        { $ctInst_s++; }
    }
    #-----------------------------------------------------------------------------------------------
    return( $ctInst_s );
}
