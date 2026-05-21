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

package diaxdi_ats_diaginf;

#-- pragmas and packages
use strict;
use warnings;
use Data::Dumper;
our $VERSION = '1.11';

#-- globals


#-- functions and procedures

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
    my $self = shift;
    my $hash_hp = shift;
    
    #create output hash
    my $OUT_hp = {
            'ATS' => {
                'ATS_ELEMENT' => [
                    {
                    }
                ]
            }
    };

    my $input_hp = $hash_hp->{DIAXDI_ATS_INTERVENTION};

    if(!defined $input_hp)
    {
        return undef; 
    }
    
    $self->{OUT_ROOT_AP} = $OUT_hp->{ATS}->{ATS_ELEMENT};
    $self->{LIB}->ScanRecursive($self, $input_hp);
    $self->{ERRORS} = $self->{RULES}->GetErrors();
    $self->CheckMandatory($input_hp);

    $OUT_hp = $self->rearrangeSensors($OUT_hp);
    
    return $OUT_hp; 
}

#---------------------------------------------------------------------------------------------------
# rearrangeSensors
#
# Since each diaxdi_intervention can be either ats_element or member of ats_sensor_elements array,
# the out href has to be rearranged. all sensor elements will be removed from initial out href and
# ats_sensor_elements structure will be added to out href.
#
# return out href
#---------------------------------------------------------------------------------------------------
sub rearrangeSensors
{
    my $self = shift;
    my $out_hp = shift;
    
    my $sensors_hp = {
            'ATS_SENSOR_ELEMENT' => []
    };
    my $elements_hp = {
            'ATS' => {
                'ATS_ELEMENT' => []
            }
    };
    my $sensors_exist = 0;
    foreach my $ats (@{$out_hp->{ATS}->{ATS_ELEMENT}})
    {
        if(defined $ats->{ATS_ELEMENT_NAME})
        {
            #print $ats->{ATS_ELEMENT_NAME}->{content},"\n";
            push @{$elements_hp->{ATS}->{ATS_ELEMENT}}, $ats;
        }
        else
        {
            #print $ats->{ATS_SENSOR_ELEMENT_NAME}->{content},"\n";
            push @{$sensors_hp->{ATS_SENSOR_ELEMENT}}, $ats;
             $sensors_exist = 1;
        }
    }
    if($sensors_exist)
    {
        $elements_hp->{ATS}->{ATS_SENSOR_ELEMENTS} = $sensors_hp;
    }
    
    return $elements_hp;
    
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
        #if($i > $self->{LIB}->{NUMBER}) {next;}    #debug only

        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_ATS_ELEMENT_NAME} or $diaxdi_a[$i]->{DIAXDI_ATS_ELEMENT_NAME}->{content} eq q{})
        {
            $self->{CURRENT_ELEMENT} = "ats element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_ATS_ELEMENT_NAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }
        
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_ATS_ELEMENT_NAME', 'CheckMandatory');
        #$self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_ATS_ABSTRACT_EN', 'CheckMandatory');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_ATS_INTERVENTION_TYPE', 'CheckMandatory');
        #$self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_ATS_FEA_SETTING', 'CheckMandatory');
        
        #if(defined $diaxdi_a[$i]->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_LIMIT_TYPE})
        #{
        #    $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_LIMIT_TYPE}, 'DIAXDI_ATS_STD_LIMIT_TYPE', 'CheckMandatory');
        #}
        if(defined $diaxdi_a[$i]->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_LIMIT_TYPE}->{DIAXDI_ATS_CALLBACK_LIMIT_TYPE})
        {
            $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_LIMIT_TYPE}->{DIAXDI_ATS_CALLBACK_LIMIT_TYPE}, 'DIAXDI_ATS_CALLBACK_FUNC', 'CheckMandatory');
        }
    }
    return;
}

#---------------------------------------------------------------------------------------------------
# GetErrors
#
# Reports all errors and warnings.
#
# returns $href
#---------------------------------------------------------------------------------------------------
sub GetErrors
{
    my $self = shift;  
    
    return $self->{ERRORS};
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation