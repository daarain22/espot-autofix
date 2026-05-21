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

package diaxdi_signals_rules_compu;

#-- pragmas and packages
use strict;
use warnings;
use Data::Dumper;
our $VERSION = 1.10;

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
    $self->{SIGNALS}            = undef;

    bless ($self, $class);
    return $self;
}

#-- functions and procedures
#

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
        \&sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_DESC,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_B,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_C,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_E,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_F,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_NAME,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_DESC,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_APPLICABLE,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_TYPE,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_BIN,
        \&sDIAXDI_SIGNALS_BITFIELD_STARTPOS,
        \&sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR,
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

sub sDIAXDI_SIGNALS_BITFIELD_LENGTH
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_BITFIELD_LENGTH')
    {
        $rule_applied = 1;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_BITFIELD_LENGTH content is missing', 'sDIAXDI_SIGNALS_BITFIELD_LENGTH');
            return 2;
        }

        $out_hp->{SIGNALS_COMPUMETHOD_BIN}->{SIGNALS_BITFIELD_LENGTH} = $hash_hp->{$key};

        my $value = $hash_hp->{$key}->{content};

        if($value =~ /[^0-9]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_SIGNALS_BITFIELD_LENGTH value \"$value\" is not a number", 'sDIAXDI_SIGNALS_BITFIELD_LENGTH');
            return 2;
        }

        if($value < 1 or $value > 32)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_BITFIELD_LENGTH value \"$value\" exceeds its allowed limits of 1..32", 'sDIAXDI_SIGNALS_BITFIELD_LENGTH');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_BITFIELD_STARTPOS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_BITFIELD_STARTPOS')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_BIN}->{SIGNALS_BITFIELD_STARTPOS} = $hash_hp->{$key};

        my $value = $hash_hp->{$key}->{content};
        if($value =~ /[^0-9]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "sDIAXDI_SIGNALS_BITFIELD_STARTPOS value \"$value\" is not a number", 'sDIAXDI_SIGNALS_BITFIELD_STARTPOS');
            return 2;
        }

        if($value < 0 or $value > 31)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_BITFIELD_STARTPOS value \"$value\" exceeds its allowed limits of 0..31", 'sDIAXDI_SIGNALS_BITFIELD_STARTPOS');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_BIN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_BIN')
    {
        $rule_applied = 1;

        $self->{LIB}->IsMissing($self, $hash_hp->{$key}, 'DIAXDI_SIGNALS_BITFIELD_STARTPOS', 'sDIAXDI_SIGNALS_COMPUMETHOD_BIN');
        $self->{LIB}->IsMissing($self, $hash_hp->{$key}, 'DIAXDI_SIGNALS_BITFIELD_LENGTH', 'sDIAXDI_SIGNALS_COMPUMETHOD_BIN');
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET} = $hash_hp->{$key};
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET content is missing', 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = $hash_hp->{$key}->{content};
        if($value =~ /[^0-9\.\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET value \"$value\" is not a number", 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET');
            return 2;
        }

        if($value < (-32768) or $value > 32767)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET value \"$value\"exceeds its allowed limits of -32768..32767", 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM} = $hash_hp->{$key};
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM content is missing', 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = $hash_hp->{$key}->{content};
        if($value =~ /[^0-9\.\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM value \"$value\" is not a number", 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM');
            return 2;
        }

        if($value < 0 or $value > 20)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM value \"$value\" exceeds its allowed limits of 0..20", 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR} = $hash_hp->{$key};
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR content is missing', 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = $hash_hp->{$key}->{content};

        if($value =~ /[^0-9\.\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR value \"$value\" is not a number", 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR');
            return 2;
        }

        if($value < (-2147483648) or $value > 2147483647)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR value \"$value\" exceeds its allowed limits of -2147483648..2147483647", 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_LIN_INT2EXT} = {};
        $self->{LIB}->IsMissing($self, $hash_hp->{$key}, 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR', 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT');
        $self->{LIB}->IsMissing($self, $hash_hp->{$key}, 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM', 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT');
        $self->{LIB}->IsMissing($self, $hash_hp->{$key}, 'DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET', 'sDIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT');
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_TYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_TYPE')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq 'Linear' and !defined $hash_hp->{DIAXDI_SIGNALS_COMPUMETHOD_LIN_INT2EXT})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "sDIAXDI_SIGNALS_COMPUMETHOD_TYPE is configured to be of type \"Linear\" but the definition for a linear conversion is missing", 'sDIAXDI_SIGNALS_COMPUMETHOD_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }
        elsif($hash_hp->{$key}->{content} eq 'Binary' and !defined $hash_hp->{DIAXDI_SIGNALS_COMPUMETHOD_BIN})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "sDIAXDI_SIGNALS_COMPUMETHOD_TYPE is configured to be of type \"Binary\" but the definition for a binary conversion is missing", 'sDIAXDI_SIGNALS_COMPUMETHOD_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }

        unless($hash_hp->{$key}->{content} eq 'Linear' or $hash_hp->{$key}->{content} eq 'Binary')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "sDIAXDI_SIGNALS_COMPUMETHOD_TYPE is not (Linear or Binary)", 'sDIAXDI_SIGNALS_COMPUMETHOD_TYPE');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_APPLICABLE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_APPLICABLE')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};

        if($value eq '0' or
           $value =~ /[nN][oO]/ or
           $value =~ /[fF][aA][lL][sS][eE]/
        )
        {
            $out_hp->{SIGNALS_COMPUMETHOD_APPLICABLE}->{content} = 'NO';
        }
        elsif($value eq '1' or
           $value =~ /[yY][eE][sS]/ or
           $value =~ /[tT][rR][uU][eE]/
        )
        {
            $out_hp->{SIGNALS_COMPUMETHOD_APPLICABLE}->{content} = 'YES';
        }
        else
        {
            $out_hp->{SIGNALS_COMPUMETHOD_APPLICABLE}->{content} = 'NO';
        }

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_DESC
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_DESC')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_DESC} = $hash_hp->{$key};
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_NAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_NAME')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_NAME} = $hash_hp->{$key};
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_NAME content is missing', 'sDIAXDI_SIGNALS_COMPUMETHOD_NAME');
            $rule_applied = 2;
            return $rule_applied;
        }
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_NAME does not comply to ANSI norm', 'sDIAXDI_SIGNALS_COMPUMETHOD_NAME');
            $rule_applied = 2;
        }

        unless(defined $hash_hp->{DIAXDI_SIGNALS_COMPUMETHOD_APPLICABLE})
        {
          $out_hp->{SIGNALS_COMPUMETHOD_NAME}->{content} = 'NO';
            $self->{LIB}->PushInfo("DIAXDI_ELM_NOVALUEDEF", $self, "DIAXDI_SIGNALS_COMPUMETHOD_APPLICABLE Default value \"NO\" was set for the calibration type of compu method", 'sDIAXDI_SIGNALS_COMPUMETHOD_NAME');
            $rule_applied = 1;
        }

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_F
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_F')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_LIN_PHYS2INT}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F} = $hash_hp->{$key};
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_F content is missing', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_F');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\.\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_F is having invalid content', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_F');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_E
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_E')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_LIN_PHYS2INT}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E} = $hash_hp->{$key};
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_E content is missing', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_E');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\.\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_E is having invalid content', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_E');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_C
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_C')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_LIN_PHYS2INT}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_C} = $hash_hp->{$key};
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_C content is missing', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_C');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\.\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_C is having invalid content', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_C');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_B
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_B')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_LIN_PHYS2INT}->{SIGNALS_CONVPARAM_NUMERATOR}->{SIGNALS_VALUE_B} = $hash_hp->{$key};
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_B content is missing', 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_B');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\.\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_B is having invalid content', 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_B');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_DESC
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_DESC')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_DESC} = $hash_hp->{$key};
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_COMPUMETHOD_NAME} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
            #$self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME content is missing', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME');
            $rule_applied = 2;
            return $rule_applied;
        }
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME does not comply to ANSI norm', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME');
            $rule_applied = 2;
        }

        $self->{LIB}->IsMissing($self, $hash_hp, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_B', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME');
        $self->{LIB}->IsMissing($self, $hash_hp, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_C', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME');
        $self->{LIB}->IsMissing($self, $hash_hp, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_E', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME');
        $self->{LIB}->IsMissing($self, $hash_hp, 'DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_F', 'sDIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME');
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

sub SetErrors
{
    my $self        = shift;
    my $errors_hp   = shift;

  $self->{ERRORS} = $errors_hp;
    return;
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

    $self->{CURRENT_ELEMENT} = q{};

    my @tags = qw{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME DIAXDI_SIGNALS_COMPUMETHOD_NAME};
    for my $tag (@tags)
    {
        #print $tag, ".\n";
        if(defined $hash_hp->{$tag})
        {
            $self->{CURRENT_ELEMENT} = $hash_hp->{$tag}->{content};
        }
    }
    #print "-------------------------", $self->{CURRENT_ELEMENT}, "\n";
    return $self->{CURRENT_ELEMENT};
}

sub WhoAmI
{
    my $self = shift;

    return 'compu';
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation
