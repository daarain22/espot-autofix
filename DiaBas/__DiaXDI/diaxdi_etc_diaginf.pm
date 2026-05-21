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

package diaxdi_etc_diaginf;

#-- pragmas and packages
use strict;
use warnings;
use Data::Dumper;
our $VERSION = '1.15';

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
            'ETC' => {
                'ETC_TEST' => [
                    {
                    }
                ]
            }
    };

    my $input_hp = $hash_hp->{DIAXDI_FUNCTION_TESTS_ETC}->{DIAXDI_ETC};

    if(!defined $input_hp)
    {
        return undef; 
    }

    $self->{OUT_ROOT_AP} = $OUT_hp->{ETC}->{ETC_TEST};

    $self->{LIB}->ScanRecursive($self, $input_hp);

    $self->{ERRORS} = $self->{RULES}->GetErrors();

    $self->CheckMandatory($input_hp);
    
    return $OUT_hp; 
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

        if($i > $self->{LIB}->{NUMBER}) {next;}    #debug only
        
        $self->{IN_ROOT_HP}->{FileRef}  = $diaxdi_a[$i]->{FileRef};
        
        if(!defined $diaxdi_a[$i]->{DIAXDI_ETC_NAME} or $diaxdi_a[$i]->{DIAXDI_ETC_NAME}->{content} eq q{})
        {
            $self->{CURRENT_ELEMENT} = "etc element #$i";
        }
        else
        {
            $self->{CURRENT_ELEMENT} = $diaxdi_a[$i]->{DIAXDI_ETC_NAME}->{content};
        }

        if(defined $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}})
        {
            $self->{CURRENT_ERROR_AP} = $self->{ERRORS}->{errors}->{$self->{CURRENT_ELEMENT}}->{error};
        }
        else
        {
            $self->{CURRENT_ERROR_AP} = [];
        }

        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_ETC_NAME', 'CheckMandatory');
        $self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_ETC_ABSTRACT_EN', 'CheckMandatory');
        #$self->{LIB}->IsMissing($self, $diaxdi_a[$i], 'DIAXDI_ETC_SPECIFICATION', 'CheckMandatory');
        if(defined $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS})
        {
            $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS}, 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE', 'CheckMandatory');
            
            my $buffer_size = $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE}->{content};
            my $spec_arg_ref = $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT};
            if($buffer_size eq '0' and defined $spec_arg_ref)
            {
                $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT exists although buffer size is 0', 'CheckMandatory');
            	next;
            }
            if(defined $spec_arg_ref)
            {
                my @spec_arg = @$spec_arg_ref;
                for(my $i = 0; $i <= $#spec_arg; $i++)
                {
                    $self->{LIB}->IsMissing($self, $spec_arg[$i], 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW', 'CheckMandatory');
                    $self->{LIB}->IsMissing($self, $spec_arg[$i], 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER', 'CheckMandatory');
                    # $self->{LIB}->IsMissing($self, $spec_arg[$i], 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF', 'CheckMandatory');
                }
            }
        }

        if(defined $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES})
        {
            $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES}, 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE', 'CheckMandatory');

            if(!defined $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL})
            {
                next;
            }
            my $aref =  $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL};
            my @spec_retval = @$aref;
            for(my $i = 0; $i <= $#spec_retval; $i++)
            {                                                          
                $self->{LIB}->IsMissing($self, $spec_retval[$i], 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_ABSTRACT_EN', 'CheckMandatory');
                $self->{LIB}->IsMissing($self, $spec_retval[$i], 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX', 'CheckMandatory');
                $self->{LIB}->IsMissing($self, $spec_retval[$i], 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_LOW', 'CheckMandatory');
                $self->{LIB}->IsMissing($self, $spec_retval[$i], 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_UPPER', 'CheckMandatory');
              #  $self->{LIB}->IsMissing($self, $spec_retval[$i], 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF', 'CheckMandatory');
            }
        }

        if(defined $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_LOCKING_LIST})
        {
            $self->{LIB}->IsMissing($self, $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_LOCKING_LIST}, 'DIAXDI_ETC_SPECIFICATION_LOCKING_LIST_TEST_SHORTNAME', 'CheckMandatory');
        }
        
        if(defined $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS})
        {
            my $aref = $diaxdi_a[$i]->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS}->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON};
            my @abort_reason = @$aref;
            for(my $i = 0; $i <= $#abort_reason; $i++)
            {

                $self->{LIB}->IsMissing($self, $abort_reason[$i], 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_SHORTNAME', 'CheckMandatory');
                $self->{LIB}->IsMissing($self, $abort_reason[$i], 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ABSTRACT_EN', 'CheckMandatory');   
                
                if(defined $abort_reason[$i]->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT} and
                           $abort_reason[$i]->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT}->{content} eq '1')
                {
                    $self->{LIB}->IsMissing($self, $abort_reason[$i], 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS', 'CheckMandatory');
                }
            }
            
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

