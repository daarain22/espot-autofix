#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#   __   __   ___  ___
#  /_ / /  / /__  /    /__/
# /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################
#

package diaxdi_avs_diaginf;

#-- pragmas and packages
use strict;
use warnings;

our $VERSION = '1.10';

##################################################
## the object constructor                       ##
##################################################
sub new {
    my $class = shift;
    my $self  = {};

    #class variables
    #all variables needs to be stored, are going into $self hash
    #this variables are in the local sense "global variables"
    $self->{LIB}            = shift;
    $self->{RULES}          = shift;

    $self->{SPACE}          = undef;
    $self->{CURRENT_KEY}    = undef;
    $self->{OUT_ROOT_AP}    = undef;
    $self->{COUNT_ELEMENTS} = undef;
    $self->{ALL_INPUT_KEYS} = undef;

    $self->{ERRORS}             = undef;
    $self->{CURRENT_ERROR_AP}   = undef;
    $self->{IN_ROOT_HP}         = undef;
    $self->{CURRENT_ELEMENT}    = undef;

    bless ($self, $class);
    return $self;
}

#-- globals

#-- functions and procedures

#---------------------------------------------------------------------------------------------------
# Start
#
# This subroutine is to be used from outside the package. It does:
# - starts the iteration through supplied hash
# - creates output hash
# - checks for missing mandatory elements
#
# returns reference to output hash
#---------------------------------------------------------------------------------------------------
sub Start
{
    my $self    = shift;
    my $hash_hp = shift;
        
    #create output hash
    my $OUT_hp = {
        'AVS' => {
            'AVS_ELEMENT' => [
                {
                }
            ]
        }
    };
    
    my $input_hp = $hash_hp->{DIAXDI_AVS_ELEMENT};
    if(!defined $input_hp)
    {
        return undef; 
    }

    
    $self->{OUT_ROOT_AP} = $OUT_hp->{AVS}->{AVS_ELEMENT};

    $self->{LIB}->ScanRecursive($self, $input_hp);

    $self->{ERRORS} = $self->{RULES}->GetErrors();

    $self->CheckMandatory($input_hp);

    
    return $OUT_hp; 
}

#---------------------------------------------------------------------------------------------------
# GetErrors
#
# Reports all errors and warnings.
#
# returns @errors_a
#---------------------------------------------------------------------------------------------------
sub GetErrors
{
    my $self = shift;  
    
    return $self->{ERRORS};
}

#---------------------------------------------------------------------------------------------------
# CheckMandatory
# Scan through the input structure and check if certain mandatory elements or its content are missing.
# Report found errors. 
#---------------------------------------------------------------------------------------------------
sub CheckMandatory
{
    my $self    = shift;
    my $hash_ap = shift;

    my @diaxdi_a = @$hash_ap;
    my $size = @diaxdi_a;
    for(my $i = 0; $i < $size; $i++)
    {
        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_AVS_ELEMENT_NAME} or $diaxdi_a[$i]->{DIAXDI_AVS_ELEMENT_NAME}->{content} eq q{})
        {
            $self->{CURRENT_ELEMENT} = "avs element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_AVS_ELEMENT_NAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }

        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_AVS_ELEMENT_NAME', 'CheckMandatory');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_AVS_ABSTRACT_EN', 'CheckMandatory');
    }
    return;
}
 
#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation