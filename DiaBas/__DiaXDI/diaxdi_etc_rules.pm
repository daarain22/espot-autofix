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

package diaxdi_etc_rules;

#-- pragmas and packages
use strict;
use warnings;
use Data::Dumper;
our $VERSION = '1.22';

#-- define globals
my $ABORTREASONS_REASON_ap;

#-- functions and procedures
#
##################################################
## the object constructor                       ##
##################################################
sub new {
    my $class = shift;
    my $self  = {};

    #all variables needs to be stored, are going into $self hash
    $self->{ERRORS}             = {
                                    'warnings'  => {},
                                    'errors'    => {}
                                  };

    $self->{LIB}                = shift;

    $self->{ELEMENT_NUMBER}     = -1;
    $self->{CURRENT_ELEMENT}    = undef;
    $self->{CURRENT_ERROR_AP}   = undef;
    $self->{CURRENT_WARN_AP}    = undef;
    $self->{CURRENT_INFO_AP}    = undef;

    $self->{PAIRS}              = undef;
    $self->{IN_ROOT_HP}         = undef;

    bless ($self, $class);
    return $self;
}

#---------------------------------------------------------------------------------------------------
# Apply
#
# Apply all available rules for the supplied key. This routine is to be used outside the package.
# The array @rules contains all currently implemented rules.
#
# Returns 0 if rule not applied, 1 if applied, 2 if applied and error found.
#---------------------------------------------------------------------------------------------------
sub Apply
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my @rules = (
        \&standards,
        \&sDIAXDI_ETC_NAME,
        \&sDIAXDI_ETC_ABSTRACT_EN,
        \&sDIAXDI_ETC_SPECIFICATION,
        \&sDIAXDI_ETC_TSTCOMBRKN,
        \&sDIAXDI_ETC_SPECIFICATION_USE_CASE,
        \&sDIAXDI_ETC_SPECIFICATION_START_PER_MSG,
        \&sDIAXDI_ETC_SPECIFICATION_ABORT_MSG,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_ABSTRACT_EN,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_MANDATORY,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_CAL_PAR,
        \&sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE,
        \&sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE,
        #\&sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC,
        \&sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL,
        \&sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_ABSTRACT_EN,
        \&sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX,
        \&sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_LOW,
        \&sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_UPPER,
        \&sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF,
        \&sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM,
        \&sDIAXDI_ETC_SPECIFICATION_FUNCTIONS,
        \&sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_START,
        \&sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_STOP,
        \&sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_STATUS,
        \&sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_GETABORT,
        \&sDIAXDI_ETC_SPECIFICATION_LOCKING_LIST,
        \&sDIAXDI_ETC_SPECIFICATION_LOCKING_LIST_TEST_SHORTNAME,
        \&sDIAXDI_ETC_SPECIFICATION_ABORTREASONS,
        \&sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON,
        \&sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_SHORTNAME,
        \&sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ABSTRACT_EN,
        \&sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS
    );

    # result == 0   no rule applied
    # result == 1   rule applied, no error
    # result == 2   rule applied, error
    my $result;
    foreach my $rule (@rules)
    {
        if($result = $self->$rule($key, $hash_hp, $out_hp))
        {
            return $result;    #rule for this key is found and applied
        }
    }

    return $result;    #no rule exists for this key
}

#################################################################
# rules go below

sub sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS')
    {
        $rule_applied = 1;

        my $isbit = undef;
        if(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT})
        {
            $isbit = $hash_hp->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT}->{content};
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT is missing', 'sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS');
            return 2;
        }

        #$pairs_hp->{'BITPOS1/0'} is
        #inited thru DIAXDI_ETC_SPECIFICATION_ABORTREASONS
        if($isbit eq '1' or $isbit =~ /[Yy][Ee][Ss]/ or $isbit =~ /[Tt][Rr][Uu][Ee]/)
        {
            $self->{PAIRS}->{'BITPOS1'}++;

            $out_hp->{ETC_STANDARD_TEST}->{ETC_STANDARD_TEST_ABORTREASONS}
                   ->{ETC_STANDARD_TEST_ABORTREASONS_BIT_CODED}
                   ->{ETC_STANDARD_TEST_ABORTREASON_BIT}[$self->{PAIRS}->{'BITPOS1'}]
                   ->{ETC_STANDARD_TEST_ABORTREASON_BIT_POS} = $hash_hp->{$key};

            #Error
            #Message: "Engine test " . <DIAXDI_ETC_NAME> . " misses the bitposition of a bitcoded abortreason"
            if($hash_hp->{$key}->{content} eq '')
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS: ' . "Engine test <". $self->{in_root_hp}->{DIAXDI_ETC_NAME}->{content}. "> misses the bitposition of a bitcoded abortreason #". $self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON},'sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS');
                $rule_applied = 2;
            }

        }
        elsif($isbit eq '0' or $isbit =~ /[Nn][Oo]/ or $isbit =~ /[Ff][Aa][Ll][Ss][Ee]/)
        {
            $self->{PAIRS}->{'BITPOS0'}++;
        }
        else
        {
          $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self,'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT contains wrong value','sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS');
          return 2;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ABSTRACT_EN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ABSTRACT_EN')
    {
        $rule_applied = 1;

        my @array = @$ABORTREASONS_REASON_ap;
        my $href = $array[$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON}];

        my $isbit = undef;
        if(defined $href->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT})
        {
          $isbit = $href->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT}->{content};
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT is missing', 'sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ABSTRACT_EN');
            return 2;
        }

        #$self->{pairs}->{'ABSTRACT_EN1/0'} is
        #inited thru DIAXDI_ETC_SPECIFICATION_ABORTREASONS
        if($isbit == 1)
        {
            $self->{PAIRS}->{'ABSTRACT_EN1'}++;

            $out_hp->{ETC_STANDARD_TEST}->{ETC_STANDARD_TEST_ABORTREASONS}
                   ->{ETC_STANDARD_TEST_ABORTREASONS_BIT_CODED}
                   ->{ETC_STANDARD_TEST_ABORTREASON_BIT}[$self->{PAIRS}->{'ABSTRACT_EN1'}]
                   ->{ETC_STANDARD_TEST_ABORTREASON_BIT_DESC} = $hash_hp->{$key};

        }
        elsif($isbit == 0)
        {
            $self->{PAIRS}->{'ABSTRACT_EN0'}++;

            $out_hp->{ETC_STANDARD_TEST}->{ETC_STANDARD_TEST_ABORTREASONS}
                   ->{ETC_STANDARD_TEST_ABORTREASONS_VALUE_CODED}
                   ->{ETC_STANDARD_TEST_ABORTREASON_VALUE}[$self->{PAIRS}->{'ABSTRACT_EN0'}]
                   ->{ETC_STANDARD_TEST_ABORTREASON_VALUE_DESC} = $hash_hp->{$key};
        }
        else
        {
        }

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ABSTRACT_EN: misses the description (abstract english) of an abortreason #'. $self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON}, 'sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ABSTRACT_EN');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_SHORTNAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_SHORTNAME')
    {
        $rule_applied = 1;

        my $isbit = undef;
        if(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT})
        {
            $isbit = $hash_hp->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT}->{content};
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT is missing', 'sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_SHORTNAME');
            return 2;
        }

        #$self->{PAIRS}->{'SHORTNAME1/0'} is
        #inited thru DIAXDI_ETC_SPECIFICATION_ABORTREASONS
        if($isbit eq '0')
        {
            $self->{PAIRS}->{'SHORTNAME0'}++;

            $out_hp->{ETC_STANDARD_TEST}->{ETC_STANDARD_TEST_ABORTREASONS}
                   ->{ETC_STANDARD_TEST_ABORTREASONS_VALUE_CODED}
                   ->{ETC_STANDARD_TEST_ABORTREASON_VALUE}[$self->{PAIRS}->{'SHORTNAME0'}]
                   ->{ETC_STANDARD_TEST_ABORTREASON_VALUE_NAME} = $hash_hp->{$key};
        }
        if($isbit eq '1')
        {
            $self->{PAIRS}->{'SHORTNAME1'}++;
        }
        else
        {
        }

    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON')
    {
        $ABORTREASONS_REASON_ap = $hash_hp->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON};

        $rule_applied = 1;

        foreach my $abort (@{$ABORTREASONS_REASON_ap})
        {
            if($abort->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT}->{content} eq '1' and
                !defined $abort->{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS})
          {
              $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS is missing', 'sDIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON');
          }
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ABORTREASONS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS')
    {
        $out_hp->{ETC_STANDARD_TEST}->{ETC_STANDARD_TEST_ABORTREASONS} = {
            'ETC_STANDARD_TEST_ABORTREASONS_BIT_CODED'  => {
                'ETC_STANDARD_TEST_ABORTREASON_BIT'     => []
            },
            'ETC_STANDARD_TEST_ABORTREASONS_VALUE_CODED'=> {
                'ETC_STANDARD_TEST_ABORTREASON_VALUE'   => []
            }
        };

        #this rule knows how many underrules exists.
        #each of them gets this pair
        $self->{PAIRS}->{'SHORTNAME0'} = -1;  #lets count the value isBit == 0
        $self->{PAIRS}->{'SHORTNAME1'} = -1;  #and same for the value isBit == 1
        $self->{PAIRS}->{'ABSTRACT_EN0'} = -1;  #lets count the value isBit == 0
        $self->{PAIRS}->{'ABSTRACT_EN1'} = -1;  #and same for the value isBit == 1
        $self->{PAIRS}->{'BITPOS0'} = -1;  #lets count the value isBit == 0
        $self->{PAIRS}->{'BITPOS1'} = -1;  #and same for the value isBit == 1


        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_LOCKING_LIST_TEST_SHORTNAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_LOCKING_LIST_TEST_SHORTNAME')
    {
        $out_hp->{ETC_STANDARD_TEST}->{ETC_TEST_LOCKING_LIST}->{ETC_TEST_LOCK} = $hash_hp->{$key};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_LOCKING_LIST
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_LOCKING_LIST')
    {
        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_GETABORT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_GETABORT')
    {
        $rule_applied = 1;
        $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_GETABORTREASON_FCT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq '')
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_GETABORTREASON_FCT}->{content} = 'NULL';
        }

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_GETABORT does not comply to ANSI standard', 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_GETABORT');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_STATUS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STATUS')
    {
        $rule_applied = 1;
        $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_GETSTATUS_FCT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq '')
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_GETSTATUS_FCT}->{content} = 'NULL';
        }

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STATUS does not comply to ANSI standard', 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STATUS');
            $rule_applied = 2;

        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_STOP
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STOP')
    {
        $rule_applied = 1;
        $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_STOP_FCT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq '')
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_STOP_FCT}->{content} = 'NULL';
        }

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STOP does not comply to ANSI standard', 'sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_STOP');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_START
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_START')
    {
        $rule_applied = 1;
        $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_START_FCT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq '')
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_START_FCT}->{content} = 'NULL';
        }

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_START does not comply to ANSI standard', 'sDIAXDI_ETC_SPECIFICATION_FUNCTIONS_START');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_FUNCTIONS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS')
    {
        $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS} = {};

        $rule_applied = 1;

        if(!defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_FUNCTIONS}->{DIAXDI_ETC_SPECIFICATION_FUNCTIONS_START})
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_START_FCT}->{content} = 'NULL';
        }
        if(!defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_FUNCTIONS}->{DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STOP})
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_STOP_FCT}->{content} = 'NULL';
        }
        if(!defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_FUNCTIONS}->{DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STATUS})
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_GETSTATUS_FCT}->{content} = 'NULL';
        }
        if(!defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_FUNCTIONS}->{DIAXDI_ETC_SPECIFICATION_FUNCTIONS_GETABORT})
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_FUNCTIONS}->{ETC_GETABORTREASON_FCT}->{content} = 'NULL';
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM')
    {
        unless($self->{LIB}->IsNumber($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM is not a number', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM');
            return 2;
        }

        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->
        {ETC_RETURNVALUE}[$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL}]->
        {ETC_RETURNVALUE_LOOP_NUM}->{content} = $hash_hp->{$key}->{content};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF')
    {
        $rule_applied = 1;
        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->
        {ETC_RETURNVALUE}[$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL}]->
        {ETC_RETURNVALUE_MESSAGENAME} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF has no variable reference for return value at position #'. $self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL}, 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF');
            $rule_applied = 2;
        }

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF does not comply to ANSI standard','sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_UPPER
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_UPPER')
    {
        unless($self->{LIB}->IsNumber($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_UPPER is not a number', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_UPPER');
            return 2;
        }

        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->
        {ETC_RETURNVALUE}[$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL}]->
        {ETC_RETURNVALUE_LIMITS}->{ETC_LIMIT_HIGH} = $hash_hp->{$key};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_LOW
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_LOW')
    {
        unless($self->{LIB}->IsNumber($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_LOW is not a number', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_LOW');
            return 2;
        }

        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->
        {ETC_RETURNVALUE}[$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL}]->
        {ETC_RETURNVALUE_LIMITS}->{ETC_LIMIT_LOW} = $hash_hp->{$key};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX')
    {
        $rule_applied = 1;
        unless($self->{LIB}->IsNumber($hash_hp->{$key}->{content}))
        {
          $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX is not a number', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX');
          return 2;
        }
        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->
        {ETC_RETURNVALUE}[$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL}]->
        {ETC_RETURNVALUE_ID} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX is missing the index for a return value #'. $self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL},'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_ABSTRACT_EN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_ABSTRACT_EN')
    {
        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->
        {ETC_RETURNVALUE}[$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL}]->
        {ETC_RETURNVALUE_DESC} = $hash_hp->{$key};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL')
    {
        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES}->{ETC_RETURNVALUE} = [];

        $rule_applied = 1;
    }

    return $rule_applied;
}
sub sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC')
    {
        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETURNVALUES} = {};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE')
    {
        $rule_applied = 1;
      #ETC_RETVAL_BUFFER_SIZE part
      my $value = $hash_hp->{$key}->{content};

        if($value =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE is not a number', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE');
            return 2;
        }

        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETVAL_BUFFER_SIZE}->{content} = $value;

        #Wenn leer, wird Null als Inhalt angenommen
        if($value eq '')
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_RETVAL_BUFFER_SIZE}->{content} = 0;
            $value = 0;
        }

        #Wenn DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE > 0, muss mindestens 1
        #DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL vorkommen.
        #if(!defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC})
        #{
        #    $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC is missing', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE');
        #    $rule_applied = 2;
        #    return $rule_applied;
        #}
        #if(!defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC}->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL})
        #{
        #    $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL is missing', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE');
        #    $rule_applied = 2;
        #    return $rule_applied;
        #}

        if($value > 0 and !defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE is non zero but DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL is missing', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE');
            return 2;
        }

		my $array_size = 0;
		if (defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL})
		{
		 $array_size = scalar(@{$hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL}});
		}
        if($value > 0
            and
            (
                !defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL} or
                $array_size == 0
            )
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE is missing the definition of return values, although a return value buffer was reserved', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE');
            $rule_applied = 2;
        }   #Vice versa:
            #DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE == 0, darf kein
            #DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL vorkommen.
		
        elsif($value ==0 and (defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL} or $array_size > 0))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE has no return value buffer size, but return values were defined', 'sDIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE');
            $rule_applied = 2;

        }

      #ETC_RETVAL_NUM part
        #Berechnung: ETC_RETVAL_NUM = DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE /
        #Anzahl der gefundenen ..._RETVAL_DATASET_NUMs
        #Hinweis: Die ..._RETVAL_DATASET_NUM sollten von 0 ... n durchnummeriert sein.
        #Prinzipiell sollte es ausreichen, nach dem höchsten n zu suchen
      	my $Anzahl = 1;
		if ($value != 0)
		{
			if(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL})
			{
			
				for my $num (@{$hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL}})
				{
				  unless($self->{LIB}->IsNumber($num->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM}->{content}))
				  {
					next;
				  }
					if($num->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM}->{content} > $Anzahl)
					{
						$Anzahl = $num->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM}->{content};
					}
				}
			}
		}
		
		        $out_hp->{ETC_STANDARD_TEST}->{ETC_RETVAL_NUM}->{content} = ($value)/$Anzahl;

    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE')
    {
        $rule_applied = 1;

        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}
        [$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT}]
        ->{ETC_ARGUMENT_MESSAGE} = $hash_hp->{$key};

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE: uses a variable reference for start argument at position #'. $self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT} .', which does not comply to ANSI standard','sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_CAL_PAR
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_CAL_PAR')
    {
        $rule_applied = 1;

        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}
        [$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT}]
        ->{ETC_ARGUMENT_LABEL} = $hash_hp->{$key};

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_CAL_PAR: uses a variable reference for start argument at position #'. $self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT} .', which does not comply to ANSI standard','sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_CAL_PAR');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF')
    {
        $rule_applied = 1;

        if(!defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX} or
           $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX not available','sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF');
            return 2;
        }
        my $idx = $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX}->{content};
        my $message = undef;
        my $param   = undef;
        if(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE} and
           $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE}->{content} ne q{})
        {
            $message = $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE}->{content};
        }
        if(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_CAL_PAR} and
           $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_CAL_PAR}->{content} ne q{})
        {
            $param = $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_CAL_PAR}->{content};
        }

        if(!$message and !$param)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "no variable reference to message OR calibration parameter defined for start argument at position \"$idx\"",'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF');
            return 2;
        }
        elsif($message and $param)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "both variable reference to message AND calibration parameter defined for start argument at position \"$idx\"",'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF');
            return 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_MANDATORY
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_MANDATORY')
    {
        my $value = $hash_hp->{$key}->{content};
        #0/no/false => NO
        #1/yes/true => YES
        #Groß-/Kleinschreibung des Inputs ignorieren (no,No,NO ist möglich)
        if($value eq '1' or $value =~ /[yY][eE][sS]/ or $value =~ /[tT][rR][uU][eE]/)
        {
            $value = 'YES';
        }
        elsif($value eq '0' or $value =~ /[nN][oO]/ or $value =~ /[fF][aA][lL][sS][eE]/)
        {
            $value = 'NO';
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_MANDATORY contains forbidden value', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_MANDATORY');
            return 2;
        }

        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}
        [$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT}]
        ->{ETC_ARGUMENT_REQUIRED}->{content} = $value;

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER')
    {
      $rule_applied = 1;

      my $value = $hash_hp->{$key};
        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}
        [$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT}]
        ->{ETC_ARGUMENT_LIMITS}->{ETC_LIMIT_HIGH} = $value;

        if($value->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER must contain a number', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER');
            return 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW')
    {
        $rule_applied = 1;

      my $value = $hash_hp->{$key};
        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}
        [$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT}]
        ->{ETC_ARGUMENT_LIMITS}->{ETC_LIMIT_LOW} = $value;

        if($value->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW must contain a number', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW');
            return 2;
        }


    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_ABSTRACT_EN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_ABSTRACT_EN')
    {
        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}[$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT}]->{ETC_ARGUMENT_NAME} = $hash_hp->{$key};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX')
    {
        $rule_applied = 1;

        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}[$self->{PAIRS}->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT}]->{ETC_ARGUMENT_ID} = $hash_hp->{$key};

        #Verhalten, wenn leer oder fehlt
        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX: is missing the index for a start argument', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX');
            $rule_applied = 2;
        }

        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,"DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX \"$hash_hp->{$key}->{content}\" must contain a number", 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT')
    {
        $rule_applied = 1;
        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT} = [];  #there are substructures, each covered by own rule

        #Verhalten, wenn leer oder fehlt

        my @array = @{$hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT}};
        my $array_size = @array;

        if(!defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT} or
            $array_size == 0
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT: has an empty specification of start arguments', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT');
            return 2;
        }
        for(my $i = 0; $i < $array_size; $i++)
        {
            if(!defined $array[$i]->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_ABSTRACT_EN})
            {
                $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}[$i]->{ETC_ARGUMENT_NAME}->{content} = q{};
            }
            if(!defined $array[$i]->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_MANDATORY})
            {
                $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS}->{ETC_ARGUMENT}[$i]->{ETC_ARGUMENT_REQUIRED}->{content} = 'NO';
            }

            if(defined $array[$i]->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW} and
               defined $array[$i]->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER})
            {
                my $upper = $array[$i]->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER}->{content};
                my $lower = $array[$i]->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW}->{content};

                if($upper =~ /[^0-9\-\.]/)
                {
                  $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER is not a number', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT');
                    return 2;
                }
                if($lower =~ /[^0-9\-\.]/)
                {
                    $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW is not a number', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT');
                    return 2;
                }
                if($upper < $lower)
                {
                    $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER is lower than DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT');
                    return 2;
                }
            }
        }

    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC')
    {
        $rule_applied = 1;

        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARGUMENTS} = {};  #there are substructures, each covered by own rule

        #Verhalten, wenn leer oder fehlt
        my %hash = %{$hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC}};
        my $hash_size = %hash;
        if(!defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC} or
            $hash_size eq 0
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC: is missing the specification of start arguments', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE')
    {
        $rule_applied = 1;

        $out_hp->{ETC_STANDARD_TEST}->{ETC_ARG_NUM} = $hash_hp->{$key};

        #Verhalten, wenn leer oder fehlt
        #Wenn leer, wird Null als Inhalt angenommen
        if($hash_hp->{$key}->{content} !~ /^[0-9]*[0-9]$/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE is empty or not available', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE');
            $rule_applied = 2;
            $out_hp->{ETC_STANDARD_TEST}->{ETC_ARG_NUM}->{content} = '0';
        }

        #Wenn DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE > 0, muss mindestens 1
        #DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT vorkommen.
    	
		if($out_hp->{ETC_STANDARD_TEST}->{ETC_ARG_NUM}->{content} > 0)
		{
			if(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT})
      
			{
				my $array_ref = $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT};
				my $array_size = @$array_ref;
				if($array_size == 0)
				{
					$self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE is missing the definition of arguments, although an argument buffer was reserved', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE');
					$rule_applied = 2;
				}
			} 
			else
			{
				$self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE buffer size reserved but arguments spec missing', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE');
				$rule_applied = 2;
			}
		}
			#Vice versa:
            #DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE == 0, darf kein
            #DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT vorkommen.
        elsif($out_hp->{ETC_STANDARD_TEST}->{ETC_ARG_NUM}->{content} eq '0' and
             defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT}
			 )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE has no buffer size reserved for start arguments, but start arguments were defined', 'sDIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE');
            $rule_applied = 2;
        }
        
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION')
    {
        $rule_applied = 1;
        
        unless(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION}->{DIAXDI_ETC_SPECIFICATION_USE_CASE})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_USE_CASE is missing', 'sDIAXDI_ETC_SPECIFICATION');
            $rule_applied = 2;
            return $rule_applied;
        }
	
       
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_USE_CASE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ETC_SPECIFICATION_USE_CASE')
    {
        $rule_applied = 1;

        my $value = $hash_hp->{DIAXDI_ETC_SPECIFICATION_USE_CASE}->{content};

        if($value eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_SPECIFICATION_USE_CASE content is missing', 'sDIAXDI_ETC_SPECIFICATION_USE_CASE');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($value ne 'Normal' and $value ne 'Full' and $value ne 'Legacy')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self,'DIAXDI_ETC_SPECIFICATION_USE_CASE contains forbidden value', 'sDIAXDI_ETC_SPECIFICATION_USE_CASE');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($value eq 'Normal' or $value eq 'Full')
        {
            if(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_FUNCTIONS})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self,'DIAXDI_ETC_SPECIFICATION_USE_CASE is Normal but DIAXDI_ETC_SPECIFICATION_FUNCTIONS exists', 'sDIAXDI_ETC_SPECIFICATION_USE_CASE');
                $rule_applied = 2;
            }
        }

        if($value eq 'Normal')
        {
            if(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_ARGUMENTS})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self,'DIAXDI_ETC_SPECIFICATION_USE_CASE is Normal but DIAXDI_ETC_SPECIFICATION_ARGUMENTS exists', 'sDIAXDI_ETC_SPECIFICATION_USE_CASE');
                $rule_applied = 2;
            }
            if(defined $hash_hp->{DIAXDI_ETC_SPECIFICATION_RETURNVALUES})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self,'DIAXDI_ETC_SPECIFICATION_USE_CASE is Normal but DIAXDI_ETC_SPECIFICATION_RETURNVALUES exists', 'sDIAXDI_ETC_SPECIFICATION_USE_CASE');
                $rule_applied = 2;
            }
        }
		
        if($rule_applied == 1)
        {
            $out_hp->{ETC_STANDARD_TEST}->{ETC_USE_CASE}->{content} = $value;  
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_ABORT_MSG
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key =~ /DIAXDI_ETC_SPECIFICATION_ABORT_MSG/)
    {
        $out_hp->{ETC_DESC} = $hash_hp->{$key};
        $rule_applied = 1;

        if( $hash_hp->{$key}->{content} ne '1' and
            $hash_hp->{$key}->{content} ne '0' and
            $hash_hp->{$key}->{content} !~ /[yY][eE][sS]/ and
            $hash_hp->{$key}->{content} !~ /[tT][rR][uU][eE]/ and
            $hash_hp->{$key}->{content} !~ /[nN][oO]/ and
            $hash_hp->{$key}->{content} !~ /[fF][aA][lL][sS][eE]/
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self,'DIAXDI_ETC_SPECIFICATION_ABORT_MSG contains forbidden value', 'sDIAXDI_ETC_SPECIFICATION_ABORT_MSG');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_SPECIFICATION_START_PER_MSG
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key =~ /DIAXDI_ETC_SPECIFICATION_START_PER_MSG/)
    {
        $out_hp->{ETC_DESC} = $hash_hp->{$key};
        $rule_applied = 1;

        if( $hash_hp->{$key}->{content} ne '1' and
            $hash_hp->{$key}->{content} ne '0' and
            $hash_hp->{$key}->{content} !~ /[yY][eE][sS]/ and
            $hash_hp->{$key}->{content} !~ /[tT][rR][uU][eE]/ and
            $hash_hp->{$key}->{content} !~ /[nN][oO]/ and
            $hash_hp->{$key}->{content} !~ /[fF][aA][lL][sS][eE]/
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self,'DIAXDI_ETC_SPECIFICATION_START_PER_MSG contains forbidden value', 'sDIAXDI_ETC_SPECIFICATION_START_PER_MSG');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_ABSTRACT_EN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key =~ /DIAXDI_ETC_ABSTRACT_EN/)
    {
        $out_hp->{ETC_DESC} = $hash_hp->{$key};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ETC_TSTCOMBRKN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key =~ /DIAXDI_ETC_TSTCOMBRKN/)
    {
        $rule_applied = 1;

        $out_hp->{ETC_STANDARD_TEST}->{ETC_TSTCOMBRKN} = $hash_hp->{$key};
    }

    return $rule_applied;
}


sub sDIAXDI_ETC_NAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key =~ /DIAXDI_ETC_NAME/)
    {
        $rule_applied = 1;

        $out_hp->{ETC_NAME} = $hash_hp->{$key};

        #Verhalten, wenn leer oder fehlt
        #Error
        #Message: "Engine test without short name in file: " . FileFef
        if($out_hp->{ETC_NAME}->{content} eq '')
        {
            #$self->{LIB}->PushError("DIAXDI_ELM_MISS", $self,'DIAXDI_ETC_NAME content is missing', 'sDIAXDI_ETC_NAME');
            $rule_applied = 2;
            return $rule_applied;
        }

        #Inhaltsprüfung
        #Name ANSI Norm entsprechen (#define wird daraus erzeugt):
        #- Keine Sonderzeichen (Erlaubt: "_")
        #- Keine Umlaute
        #- Keine Leerzeichen
        #- Darf nicht mit Zahl beginnen
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self,'DIAXDI_ETC_NAME does not comply to ANSI norm', 'sDIAXDI_ETC_NAME');
            $rule_applied = 2;
            return $rule_applied;
        }
    }

    return $rule_applied;
}

sub standards
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    my @keywords = qw{Module FileRef};
    foreach my $keyword (@keywords)
    {
        if($key eq $keyword)
        {
            $out_hp->{$keyword} = $hash_hp->{$key};
            $rule_applied = 1;
        }
    }

    return $rule_applied;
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

sub UpdatePairs
{
    my $self    = shift;
    my $key     = shift;
    my $count   = shift;

    $self->{PAIRS}->{$key} = $count;
}

sub SetCurrentElement
{
    my $self    = shift;
    my $hash_hp = shift;

    if(!defined $hash_hp->{DIAXDI_ETC_NAME} or $hash_hp->{DIAXDI_ETC_NAME}->{content} eq q{})
    {
        $self->{CURRENT_ELEMENT} =  q{};
    }
    else
    {
        $self->{CURRENT_ELEMENT} =  $hash_hp->{DIAXDI_ETC_NAME}->{content};
    }
    return $self->{CURRENT_ELEMENT};
}
sub WhoAmI
{
    my $self    = shift;
    return 'ETC';
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation

