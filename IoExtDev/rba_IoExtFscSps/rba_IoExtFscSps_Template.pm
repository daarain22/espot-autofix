#!/usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtFscSps_Template;

use conf_process;
use strict;
use warnings;
use Data::Dumper;
use rba_IoExtFscSps_Device;
use rba_IoExtFscSps_Library qw(exitError getObj);

########################################################################################################################
# CONTENT of the CLASS
#
# METHODS:
#
#   new       - constructor
#   toTxt     - process template
#   code      - add c-code line
#   uC        - add microcode line
#   uT        - add microcode comment line
#   uL        - add raw line
#
########################################################################################################################

########################################################################################################################
#
# Constructor
#
# Initialises a Template object and reads the template data
#
# \param   [src_filename]  Filename of the raw template
#
########################################################################################################################
sub new
{
    my $proto_s = shift(@_);
    my $class_s = ref($proto_s) || $proto_s;
    my %PARA_h  = @_;

    my $self_ph = {};
    bless($self_ph, $class_s);
    #-------------------------------------------------------------------------------------------

    unless(exists($PARA_h{src_filename})) { exitError("rba_IoExtFscSps_Template::new parameter 'src_filename' must be given"); }

    $self_ph->{src_filename} = $PARA_h{src_filename};
    $self_ph->{tmpl}         = conf_process::GetFileContent('rba_IoExtFscSps', $self_ph->{src_filename});

    if (exists($PARA_h{stg_objs}))
    {
        push ( @{$self_ph->{Objs}} , @{$PARA_h{stg_objs}} );
    }

    if (exists($PARA_h{dev_obj}))
    {
        $self_ph->{dev} = $PARA_h{dev_obj};
    }

    if (exists($PARA_h{Db}))
    {
        $self_ph->{Db} = $PARA_h{Db} ;
    }

    return($self_ph);
}

########################################################################################################################
#
# toTxt
#
# Process a template. Before the call of this function all variables in the template must be set.
# The function parses the whole template file. Any textual information which is not enclosed in a [%   %] block is
# simply taken 1:1. [%   %] will be the argument to an eval(). With this mechanism it is possible to write
# embedded perl for microcode and C file generation.
#
# \param   [0]  Self object
#
########################################################################################################################
sub toTxt
{
    my $self_ph = $_[0];
    $self_ph->{CODE} = ""; # This is the result of the template processing

    # Parse the whole text file char by char and look for a [%
    while($self_ph->{tmpl} =~ m~((\[\%)|.)~gs)
    {
        my $read_s = $1;
        if($read_s eq '[%') # Check if a [% was found
        {
            $self_ph->{tmpl} =~ m~(.*?)\n?( *)\%\]~gs; # Extract all text in a [% %] block
            my $evalString_s   = $1;
            $self_ph->{INDENT} = $2 || "";             # Keep indent to provide a nice formatting
            if($evalString_s)
            {
                my $execString_s = $evalString_s . "\nreturn(1);"; # Make sure eval returns a true value if successful
                my $success_s = eval($execString_s);
                if($@)
                {
                    exitError("Eval string: '$evalString_s'\nErrors: $@");
                }
                if(!$success_s)
                {
                    exitError("Eval not succesful in eval string: '$evalString_s'");
                }
            }
        }
        else
        {
            $self_ph->{CODE} .= $read_s; # We found a char outside a [%   %] block, simply add the char to the result
        }
    }

    return($self_ph->{CODE});
}

########################################################################################################################
#
# code
#
# Generate a line of C code with an optional comment
#
# \param   [0]  Self object
#          [1]  C code
#          [2]  Optional comment
#
########################################################################################################################
sub code
{
    my $self_ph   = $_[0];
    my $code_s    = $_[1];
    my $comment_s = "";
    if(defined($_[2])) { $comment_s = $_[2]; }

    # If there are already parsed blanks do not add INDENT at the beginning
    unless($self_ph->{CODE} =~ m~ $~) { $code_s = $self_ph->{INDENT} . $code_s; }

    my $string_s = "";
    if($comment_s ne "") { $string_s = sprintf("%-60s// %s", $code_s, $comment_s); } # Comment specified, add comment
    else                 { $string_s = $code_s;                                    } # No comment specified

    $string_s =~ s~ +$~~; # Remove trailing blanks
    $self_ph->{CODE} .= $string_s . "\n";
}

########################################################################################################################
#
# uC
#
# Generate a line of microcode. This function is elementary to write microcode templates.
# The number of arguments for this function is variable since not all microcode commands have
# the same number of arguments.
#
# \param   [0]  Self object
#          [1]  Label of the microcode line (often "" => no label for this line)
#          [2]  Command
#          [3]  Argument 1
#          [4]  Argument 2
#          [5]  Argument 3
#
########################################################################################################################
sub uC
{
    my $self_ph  = $_[0];
    my $string_s = $_[1];   # String is in form qq('Label' Command This That)

    if(not($string_s))
    {
        $self_ph->{CODE} .= "\n";
        return();
    }

    my @args_a = split(" ", $string_s);

    if($args_a[0] eq "''")
    {
        $args_a[0] = "";
    }

    my @allowedLengths_a = (30, 10, 30, 20, 20, 20, 20, 20); # Lengths of the text fields - this defines the style of microcode

    if($self_ph->{CODE} =~ m~\: *$~)
    {
        shift(@args_a);             # If we are called directly behind a label (:-char) remove the first argument
        shift(@allowedLengths_a);   # other the formatting would not be correct anymore
    }
    else
    {
        $self_ph->{CODE} =~ s~ *$~~; # Remove leading blanks - might be there from parsing before a [% in an empty line
        if($args_a[0] ne "")
        {
            $args_a[0] .= ':'; # Add colon for labels
        }
    }

    my $format_s = "";
    for(my $a = 0; $a < @args_a; $a++)
    {
        if($allowedLengths_a[$a] < length($args_a[$a]))
        {
            $allowedLengths_a[$a] = length($args_a[$a]) + 1;
        }
        $format_s .= '%-' . $allowedLengths_a[$a] . 's';
    }

    $self_ph->{CODE} .= sprintf($format_s, @args_a);
    $self_ph->{CODE} =~ s~ *$~;\n~; # Remove possible trailing blanks and add a semicolon + newline

    return();
}

########################################################################################################################
#
# uT
#
# Generate a formated comment line to the microcode
#
# \param   [0]  Self object
#          [1]  Comment
#
########################################################################################################################
sub uT
{
    my $self_ph  = $_[0];
    my $string_s = $_[1];

    if($string_s)
    {
        $self_ph->{CODE} .= "\n" . " " x 30 . "* ". $string_s;
    }
    $self_ph->{CODE} .= "\n";
}

########################################################################################################################
#
# uL
#
# add a raw line to the microcode without any format
#
# \param   [0]  Self object
#          [1]  code
#
########################################################################################################################
sub uL
{
  my $self_ph = $_[0];
  my $arg_s   = $_[1];

  $self_ph->{CODE} .= $arg_s. "\n";
}

########################################################################################################################
#
# simple Methods
#
########################################################################################################################
sub dumpMe       { print Dumper($_[0]); }
sub getIsActive  { my $db_obj = $_[0]->getDb;
                   return ( $db_obj->getMaxNumStages );
                 }
sub getNumCfg    { return (scalar ( @{$_[0]->{Db}->{CfgSets}} )            ); }
sub getCfgs      { return(          @{$_[0]->{Db}->{CfgSets}}              ); }
sub getDb        { return(            $_[0]->{Db}                          ); }
sub getDev       { return(            $_[0]->{dev}                         ); }

########################################################################################################################
{
  1;
}
