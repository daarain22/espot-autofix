#<RBHead>
#************************************************************************
#                                                                       *
#                      ROBERT BOSCH GMBH                                *
#                          STUTTGART                                    *
#                                                                       *
#          Alle Rechte vorbehalten - All rights reserved                *
#                                                                       *
#************************************************************************
#
#************************************************************************
#    Administrative Information (automatically filled in by eASEE)      *
#************************************************************************
#
# $Filename__:$
#
# $Author____:$
#
# $Function__:$
#
#************************************************************************
# $Domain____:$
# $User______:$
# $Date______:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
# $Type______:$
# $State_____:$
# $Generated_:$
#************************************************************************
#
# $UniqueName:$
# $Component_:$
#
#
#************************************************************************
#</RBHead>

package rba_Byp_Services;
use strict;
use warnings;
use conf_process;
use Clone qw(clone);
use Data::Dumper;

require Exporter;
our @ISA = qw(Exporter);

# These functions are exported automatically:
our @EXPORT = qw(
    debug
);

# These functions are exported on request
our @EXPORT_OK = qw(
    AddError
    AddWarning
    AnyToInt
    Dec2Hex
    GetTextFile
);

my $opt_debug = 0;



#----------------------------------------------------------------------------------------------------------------------
# AddError: Add Error-Entry to general hash
#
# Parameters:
# $_[0]: $Text     # Error-Message
# $_[1]: $Errors   # reference to errorHash
#
# return: $Errors  # reference to updated errorHash
#----------------------------------------------------------------------------------------------------------------------
sub AddError
{
    my ($Text_s, $Errors_ph) = @_;

    # copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyErrors_ph = clone($Errors_ph);

    $$MyErrors_ph{NumErrors} ++;
    push @{ $$MyErrors_ph{Messages} }, $Text_s;

    # Write debug information of error message to debugfile.
    # This is helpful for debugging, if BCT breaks, before report file is written
    debug ($Text_s,'AddError was called with this Message:');

    return $MyErrors_ph;
}

#----------------------------------------------------------------------------------------------------------------------
# AddWarning: Add Warning-Entry to general hash
#
# Parameters:
# $_[0]: $Text       # Warning-Message
# $_[1]: $Warnings   # reference to warning hash
#
# return: $Warnings  # reference to updated warning hash
#----------------------------------------------------------------------------------------------------------------------
sub AddWarning
{
    my ($Text_s, $Warnings_ph) = @_;

    # ToDo: can be removed later
    debug ($Text_s,'AddWarning was called with this Message:');

    # copy content of references to local hash to ensure, that no given parameters are overwritten accidently
    my $MyWarnings_ph = clone($Warnings_ph);

    $$MyWarnings_ph{NumWarnings} ++;
    push @{ $$MyWarnings_ph{Messages} }, $Text_s;

    return $MyWarnings_ph;
}

#---------------------------------------------------------------------------------------------------
# Some Service functions ....
#---------------------------------------------------------------------------------------------------

####################################################################################################
# Function for translating strings to numbers
#
# Tranlates decimal, binary, octal, and hex values in the standard Perl or C notation to Integer
#
# \param   String.
# \return  number
####################################################################################################
sub AnyToInt
{
    my ($val) = @_;

    #remove any spaces
    $val =~ s/\s*//g;

    if ($val =~ /^0/) {
        # oct/hex/bin translation
        $val = oct($val) ;
    }
    return int($val) ;
}

#---------------------------------------------------------------------------------------------------
# Function for converting dec to hex value.
#
# \param   value as dec
# \return  value as hex
# \retval  none
#---------------------------------------------------------------------------------------------------
sub Dec2Hex
{
    my ($Dec) = @_;

    my $Hex; # return value
    if ($Dec =~ /^0x/)
    {
        $Hex = $Dec;
    }
    else {
        $Hex = sprintf("0x%x", $Dec);
    }

    return $Hex;
}

########################################################################################################
# sub    : GetTextFile()
# purpose: Get string from Textfile
# parameter: Path to file that shall be opened
# return : none
#########################################################################################################
sub GetTextFile
{
    my ($Filename) = @_;
    my $Text; # return value

    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3]; # Get calling function for error handling

    open(TEMPLATE, '<', $Filename) or conf_process::Exit("ERROR ($nameAction_s): file \"$Filename\" not found.");
    {
        # Read entire file at once
        local $/;
        $Text = <TEMPLATE>;
    }
    close(TEMPLATE);

    return $Text;
}

#---------------------------------------------------------------------------------------------------
# debug
#
# Parameter: reference to Value, string
#
# This function writes the content of a Value, the date and a position information to $LogFile.
# It is called this way: debug(\%hash,  "DebugPosition_1");
#                        debug(\@array, "DebugPosition_2");
#                        debug(\$scalar,"DebugPosition_3");
#
# the Output is like this:
#  "DebugPosition_3                                    Date Time   "
#  "Content of value                                               "
#  " ....                                                          "
#---------------------------------------------------------------------------------------------------
sub debug
{
    my ( $Value, $Position ) = @_;
    my $LogFile            = 'C:\temp\Debug_rba_byp_process.pm.log';
    my $Position_MaxLength = 50;

    if ( $opt_debug == 1 )
    {

        $Data::Dumper::Indent = 2;

        ####### Calculate date and time: #############
        my ( $sec, $min, $hour, $mday, $mon, $year, $wday, $ydat, $isdst ) = localtime();
        $mon  = $mon + 1;
        $year = $year + 1900;
        if ( length($mon) == 1 )  { $mon  = "0$mon"; }
        if ( length($mday) == 1 ) { $mday = "0$mday"; }
        if ( length($hour) == 1 ) { $hour = "0$hour"; }
        if ( length($min) == 1 )  { $min  = "0$min"; }
        if ( length($sec) == 1 )  { $sec  = "0$sec"; }
        my $Xdate = $mday . "." . $mon . "." . $year;
        my $Xtime = $hour . ":" . $min . ":" . $sec;

        ####### Calculate caller string: #############
        my $idxCallStack = 1;
        my $CallingStack ='';
        while (defined (caller($idxCallStack)))
        {
            my $subroutine = (caller($idxCallStack))[3];
            my $line       = (caller($idxCallStack))[2];
            $idxCallStack ++;

            $CallingStack = "$subroutine, line:$line --> " . $CallingStack ;
        }
        $CallingStack =~ s/--> $//s;         # remove last '--> '

        $CallingStack = "Called from: " . $CallingStack;

        ####### Write debug-information to logfile: #############
        open( my $LOGFILE, '>>', $LogFile ) or warn "Can't open LogFile: $!\n";

        print $LOGFILE sprintf( "%-*s %s", $Position_MaxLength, $Position, $Xdate . " " . $Xtime );
        print $LOGFILE "\n" . $CallingStack;
        print $LOGFILE "\n" . Dumper($Value);

        close $LOGFILE or warn "Error closing $LogFile: $!";
    }
    return;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}


#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
