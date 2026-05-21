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

package diaxdi_signals_rules_implement;

#-- pragmas and packages
use strict;
use warnings;
our $VERSION = 1.17;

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

    $self->{PAVAST_HP}          = undef;
    $self->{DIRECT_AP}          = undef;
    $self->{OBD_RELEVANCE}      = undef;
    $self->{MESSAGE_DEFINITION} = undef;
    $self->{SIGNALS_CONV_AP}    = undef;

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
        \&sDIAXDI_SIGNALS_SIGNAME,
        \&sDIAXDI_SIGNALS_SPECIFICATION,
        \&sDIAXDI_SIGNALS_CM_TYPE,
        \&sDIAXDI_SIGNALS_CM_PAVAST_COEFF_B,
        \&sDIAXDI_SIGNALS_CM_PAVAST_COEFF_C,
        \&sDIAXDI_SIGNALS_CM_PAVAST_COEFF_E,
        \&sDIAXDI_SIGNALS_CM_PAVAST_COEFF_F,
        \&sDIAXDI_SIGNALS_CM_REF,
        \&sDIAXDI_SIGNALS_PHYS_RANGE,
        \&sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW,
        \&sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH,
        \&sDIAXDI_SIGNALS_TESTER_SIGNALNUMBER,
        \&sDIAXDI_SIGNALS_OBD_RELEVANCE,
        \&sDIAXDI_SIGNALS_PID,
        \&sDIAXDI_SIGNALS_PID_DATABYTE,
        \&sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE,
        \&sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_BIT,
        \&sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_DESC,
		\&sDIAXDI_SIGNALS_SIGPROT,
        \&sDIAXDI_SIGNALS_CONV,
        \&sDIAXDI_SIGNALS_CONVTYPE,
        \&sDIAXDI_SIGNALS_SIGNALLENGTH,
        \&sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE,
        \&sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX,
        \&sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN,
		\&sDIAXDI_SIGNALS_SUPPORTSIGNEDVALUES,
        \&sDIAXDI_SIGNALS_CONVMETHOD,
        \&sDIAXDI_SIGNALS_CONVTYPE_PHYS,
        \&sDIAXDI_SIGNALS_CONVTYPE_PHYS_USAGE,
        \&sDIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE,
        \&sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR,
        \&sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR,
        \&sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM,
        \&sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET,
        \&sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_BINARY,
        \&sDIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS,
        \&sDIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH,
        \&sDIAXDI_SIGNALS_CONVTYPE_REF,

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

sub sDIAXDI_SIGNALS_CONVTYPE_REF
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE_REF')
    {
        $rule_applied = 1;

        if(!defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_REFNAME})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_CONVTYPE_REFNAME is missing', 'sDIAXDI_SIGNALS_CONVTYPE_REF');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_REFNAME}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_CONVTYPE_REF content is missing', 'sDIAXDI_SIGNALS_CONVTYPE_REF');
            $rule_applied = 2;
            return $rule_applied;
        }

        my $value = $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_REFNAME}->{content};

        my $not_found = 1;
        for my $method (@{$self->{DIRECT_AP}})
        {
            if($method->{DIAXDI_SIGNALS_COMPUMETHOD_NAME}->{content} eq $value)
            {
                $not_found = 0;
            }
        }
        if($not_found)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_REFMISS", $self, "DIAXDI_SIGNALS_CONVTYPE_REF \"$value\" does not exist in the list of direct compumethods", 'sDIAXDI_SIGNALS_CONVTYPE_REF');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_COMPUMETHOD_REF}->{content} = $value;
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH')
    {
        $rule_applied = 1;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH content is missing", 'sDIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = $hash_hp->{$key}->{content};

        if($value =~ /[^0-9]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH value \"$value\" is not a number", 'sDIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH');
            return 2;
        }

        if($value < 1 or $value > 32)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH value \"$value\" violates the allowed data range of 1..32", 'sDIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_LENGTH}->{content} = $value;
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS')
    {
        $rule_applied = 1;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS content is missing", 'sDIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = $hash_hp->{$key}->{content};
        if($value =~ /[^0-9]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS value \"$value\" is not a number", 'sDIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS');
            return 2;
        }

        if($value < 0 or $value > 31)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS value \"$value\" violates the allowed data range of 0..31", 'sDIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_CONVERSION_BIN}->{SIGNALS_BITFIELD_STARTPOS}->{content} = $value;
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_BINARY
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_BINARY')
    {
        $rule_applied = 1;

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_CONVERSION_BIN} = {};
        if(!defined $hash_hp->{$key}->{DIAXDI_SIGNALS_TESTER_CM_BINARY_STARTPOS} or
           !defined $hash_hp->{$key}->{DIAXDI_SIGNALS_TESTER_CM_BINARY_BITFIELDLENGTH})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_BINARY startpos or bit field length is missing", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_BINARY');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET')
    {
        $rule_applied = 1;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET content is missing", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = $hash_hp->{$key}->{content};
        if($value =~ /[^0-9\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET value \"$value\" is not a number", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET');
            return 2;
        }

        if($value < (-23768) or $value > 32676)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET value \"$value\" exceeds it's allowed limits of -32768..32767", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content} = $value;

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM')
    {
        $rule_applied = 1;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM normalization factor content is missing", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = $hash_hp->{$key}->{content};
        if($value =~ /[^0-9\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM value \"$value\" is not a number", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM');
            return 2;
        }

        if($value < 0 or $value > 20)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM value \"$value\" exceeds it's allowed limits of 0..20", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM');
            $rule_applied = 2;
            return $rule_applied;
        }
        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM}->{content} = $value;

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR')
    {
        $rule_applied = 1;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR scale factor content is missing", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = $hash_hp->{$key}->{content};
        if($value =~ /[^0-9\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR value \"$value\" is not a number", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR');
            return 2;
        }

        if($value < (-2147483648) or $value > 2147483647)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR value \"$value\" exceeds it's allowed limits of -2147483648..2147483647", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content} = $value;
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR')
    {
        $rule_applied = 1;

        $self->{LIB}->IsMissing($self, $hash_hp->{$key}, 'DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_FACTOR', 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR');
        $self->{LIB}->IsMissing($self, $hash_hp->{$key}, 'DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_NORM', 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR');
        $self->{LIB}->IsMissing($self, $hash_hp->{$key}, 'DIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR_OFFSET', 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_CONVERSION_LINEAR');
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE')
    {
        $rule_applied = 1;
        if(!defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_INTERNAL_RANGE_LIMIT_LOW} or
           !defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_INTERNAL_RANGE_LIMIT_HIGH})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE internal limits no available", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_INTERNAL_RANGE_LIMIT_LOW}->{content} eq q{} or
           $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_INTERNAL_RANGE_LIMIT_HIGH}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE internal limits are missing", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE');
            $rule_applied = 2;
            return $rule_applied;
        }

        #print "\n";
        my $int_low = $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_INTERNAL_RANGE_LIMIT_LOW}->{content};
        my $int_high = $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_INTERNAL_RANGE_LIMIT_HIGH}->{content};
        #print "int_low = $int_low\n";
        #print "int_high = $int_high\n";

        if(!defined $self->{SIGNALS_CONV_AP}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE external limits no available", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($self->{SIGNALS_CONV_AP}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content} eq q{} or
           $self->{SIGNALS_CONV_AP}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE external limits are missing", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE');
            $rule_applied = 2;
            return $rule_applied;
        }

        my $ext_low = $self->{SIGNALS_CONV_AP}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content};
        my $ext_high = $self->{SIGNALS_CONV_AP}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}->{content};
        #print "ext_low = $ext_low\n";
        #print "ext_high = $ext_high\n";

        my $factor = ($ext_high - $ext_low) / ($int_high - $int_low);
        #print "factor = $factor\n";

        my $offset = ($ext_low*$int_high - $ext_high*$int_low) / ($int_high - $int_low);
        #print "offset = $offset\n";

        #print "\n---\n";
        my ($new_factor, $norm) = $self->GetFactorAndNorm($factor);

        #print "new factor = $new_factor with norm = $norm\n";
        if($new_factor < (-2147483648) or $new_factor > 2147483647)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE factor \"$new_factor\" exceeded limits -2147483648..2147483647", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($offset < (-32768) or $offset > 32767)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE offset \"$offset\" exceeded limits -32768..32767", 'sDIAXDI_SIGNALS_CONVTYPE_DIRECT_INTERNAL_RANGE');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_FACTOR}->{content} = $new_factor;
        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_NORM}->{content} = $norm;
        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_COMPUMETHOD_LIN_INT2EXT}->{SIGNALS_COMPUMETHOD_LIN_INT2EXT_OFFSET}->{content} = $offset;
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONVTYPE_PHYS_USAGE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE_PHYS_USAGE')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_PHYS_USAGE content is missing", 'sDIAXDI_SIGNALS_CONVTYPE_PHYS_USAGE');
            $rule_applied = 2;
            return $rule_applied;
        }

        my $value = $hash_hp->{$key}->{content};
        if( (
                $value eq '1' or
                $value =~ /[yY][eE][sS]/ or
                $value =~ /[tT][rR][uU][eE]/
            )
            or
            (
                $self->{OBD_RELEVANCE} eq '1' or
                $self->{OBD_RELEVANCE} =~ /[yY][eE][sS]/ or
                $self->{OBD_RELEVANCE} =~ /[tT][rR][uU][eE]/
            )
        )
        {
            my $b = undef;
            my $c = undef;
            my $e = undef;
            my $f = undef;
            my $type = $self->{MESSAGE_DEFINITION}->{DIAXDI_SIGNALS_CM_TYPE}->{content};
            if($type eq 'ref')
            {
                my $sig_name = $self->{MESSAGE_DEFINITION}->{DIAXDI_SIGNALS_CM_REF}->{content};
                for my $pavast_hp (@{$self->{PAVAST_HP}})
                {
                  my $pavast_name = $pavast_hp->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME}->{content};
                  if(!defined $pavast_name or !defined $sig_name)
                  {
                    next;
                  }
                    if($sig_name eq $pavast_name)
                    {
                        $b = $pavast_hp->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_B}->{content};
                        $c = $pavast_hp->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_C}->{content};
                        $e = $pavast_hp->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_E}->{content};
                        $f = $pavast_hp->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_COEFF_F}->{content};
                    }
                }

            }
            elsif($type eq 'conf')
            {
                $b = $self->{MESSAGE_DEFINITION}->{DIAXDI_SIGNALS_CM_PAVAST_COEFF_B}->{content};
                $c = $self->{MESSAGE_DEFINITION}->{DIAXDI_SIGNALS_CM_PAVAST_COEFF_C}->{content};
                $e = $self->{MESSAGE_DEFINITION}->{DIAXDI_SIGNALS_CM_PAVAST_COEFF_E}->{content};
                $f = $self->{MESSAGE_DEFINITION}->{DIAXDI_SIGNALS_CM_PAVAST_COEFF_F}->{content};
            }
            else
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE_PHYS_USAGE signals type is undefined", 'sDIAXDI_SIGNALS_CONVTYPE_PHYS_USAGE');
                $rule_applied = 2;
            }

            $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}  ->{SIGNALS_VALUE_B}->{content} = $b;
            $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_NUMERATOR}  ->{SIGNALS_VALUE_C}->{content} = $c;
            $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_E}->{content} = $e;
            $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_CONVERSION_LIN}->{SIGNALS_CONVPARAM_DENUMERATOR}->{SIGNALS_VALUE_F}->{content} = $f;
            #exit;
        }

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONVTYPE_PHYS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE_PHYS')
    {
        $rule_applied = 1;
        if(defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_PHYS} and
            (
                $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_PHYS}->{content} eq '1' or
                $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_PHYS}->{content} =~ /[yY][eE][sS]/ or
                $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_PHYS}->{content} =~ /[tT][rR][uU][eE]/
            )
        )
        {
            $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_CONVERSION_LIN} = {};
        }
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_CONVMETHOD
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVMETHOD')
    {
        $rule_applied = 1;

        if( !defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_PHYS} and
            !defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_DIRECT} and
            !defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONVTYPE_REF}
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVMETHOD is missing the definition of a conversion for type $hash_hp->{DIAXDI_SIGNALS_CONVTYPE}->{content}", 'sDIAXDI_SIGNALS_CONVMETHOD');
            $rule_applied = 2;
            return $rule_applied;
        }
        #exit;
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN')
    {
        $rule_applied = 1;
        
        if(!defined $hash_hp->{$key}->{content})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN content is missing ", 'sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN');
            $rule_applied = 2;
            return $rule_applied;
        }
	    

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN} = $hash_hp->{$key};
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX')
    {
        $rule_applied = 1;

        if(!defined $hash_hp->{$key}->{content})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX content is missing ", 'sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_EXTERNAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX} = $hash_hp->{$key};
    }

    return $rule_applied;
}


sub sDIAXDI_SIGNALS_SUPPORTSIGNEDVALUES
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES')
    {
	     $rule_applied = 1;
		 
          if(defined($hash_hp->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}))
		  {
		     if(($hash_hp->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content} >= 0 ))
		     {

		        if($hash_hp->{$key}->{content} eq 'YES')
			    {
			        $self->{LIB}->PushWarn("DIAXDI_ELM_UNSUPPCOMB", $self, "SIGNALS limits the values being reported to the tester to half of possible range 
					(e.g. +127 for uint8), if DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES == YES && DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN >= 0", 'sDIAXDI_SIGNALS_SUPPORTSIGNEDVALUES');
	               
			    }
		     }
		  }
		  $out_hp->{SIGNALS_SUPPORTSIGNEDVALUES} = $hash_hp->{$key};
		  
		    return $rule_applied; 
		  
	}

    return $rule_applied;
}


sub sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE')
    {
        $rule_applied = 1;

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_EXTERNAL_REPRESENTATION} = {};

        if( (
                !defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX} or
                $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}->{content} eq q{}
            )
            and
            (defined $hash_hp->{DIAXDI_SIGNALS_SIGNALLENGTH} and
             defined $hash_hp->{DIAXDI_SIGNALS_SIGNALLENGTH}->{content} and
             $hash_hp->{DIAXDI_SIGNALS_SIGNALLENGTH}->{content} ne q{}
            )
        )
        {
            my $value =  (2**($hash_hp->{DIAXDI_SIGNALS_SIGNALLENGTH}->{content})-1);
            $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}->{contents} = $value;
        }
        if(!defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN} or
                    $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content} eq q{})
        {
            $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{contents} = 0;
        }
	     if((defined($hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}) and ($hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}->{content} ne q{}) )
		 and (defined($hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}) and ($hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content} ne q{})))
		 {
		   if($hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}->{content} < $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content} )
           {
	          my $temp = $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}->{content} ;
		      $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}->{content} = $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content};
		      $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content} = $temp ;
		      $self->{LIB}->PushWarn("DIAXDI_ELM_UNSUPPCOMB", $self, "DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX is less than DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN. Hence they are swapped ", 'sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE');
	       }
	     }
	   if(defined($hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}) or  $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content} ne q{}  )
	   {
	    
		 if($hash_hp->{$key}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content} < 0 )
		 {
		    if(!defined($hash_hp->{$key}->{DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES}->{content}))
	        {
			  
			    $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "External range is negative and DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES which is mandatory is missing .
				Please correct the configuration and proceed. ", 'sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE'); 
            }
			if(defined($hash_hp->{$key}->{DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES}->{content}) and $hash_hp->{$key}->{DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES}->{content} eq 'NO')
	        {
			  
			    $self->{LIB}->PushWarn("DIAXDI_ELM_UNSUPPCOMB", $self, "DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES is NO and External range is negative .
				Tester will not return the negative range in this case.Please check if it is intended ", 'sDIAXDI_SIGNALS_CONV_EXTERNAL_RANGE'); 
            }
		  }
		
        }
	}

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_SIGNALLENGTH
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_SIGNALLENGTH')
    {
        $rule_applied = 1;

        if(!defined $hash_hp->{$key}->{content})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_SIGNALLENGTH content is missing', 'sDIAXDI_SIGNALS_SIGNALLENGTH');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_SIGNALLENGTH content is missing", 'sDIAXDI_SIGNALS_SIGNALLENGTH');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_OUTPUT_LENGTH} = $hash_hp->{$key};

        my $value = $hash_hp->{$key}->{content};

        if($value < 0 or $value > 32)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_SIGNALLENGTH value \"$value\" violates allowed range of 0..32 bits", 'sDIAXDI_SIGNALS_SIGNALLENGTH');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONVTYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONVTYPE')
    {
        $rule_applied = 1;

        $out_hp->{SIGNALS_STANDARDISATION}[$self->{PAIRS}->{DIAXDI_SIGNALS_CONV}]->{SIGNALS_STANDARDISATION_TYPE} = $hash_hp->{$key};

        my $value = $hash_hp->{$key}->{content};

        if($value ne 'CAN' and $value ne 'DIA')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CONVTYPE value \"$value\" isn allowed (not CAN or DIA)", 'sDIAXDI_SIGNALS_CONVTYPE');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CONV
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CONV')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_STANDARDISATION} = [];

        my @arr = @{$hash_hp->{$key}};
        my $size = @arr;

        if($size < 1 or $size > 2)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CONV methods = \"$size\", but \"1\" or \"2\" are allowed", 'sDIAXDI_SIGNALS_CONV');
            $rule_applied = 2;
            return $rule_applied;
        }
        #print "\n";

        #case: $size == 1
        if($size == 1)
        {
            if(!defined $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE})
            {
                $self->{LIB}->PushInfo("DIAXDI_ELM_MISS", $self, "DIAXDI_SIGNALS_CONVTYPE missed, value \"DIA\" assigned.", 'sDIAXDI_SIGNALS_CONV');
                $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content} = 'DIA';
            }
            $self->SignalLength(0, $hash_hp);
        }
        #case: $size == 2
        elsif($size == 2)
        {
            #print "->2\n";
            #print $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content}, ".\n";
            #print $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE}->{content}, ".\n";
            if(
                (
                    !defined $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE} or
                    !defined $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content} or
                     $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content} eq q{}
                )
                and
                (
                    !defined $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE} or
                    !defined $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE}->{content} or
                     $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE}->{content} eq q{}
                )
            )
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, "both tags DIAXDI_SIGNALS_CONVTYPE absent", 'sDIAXDI_SIGNALS_CONV');
                $rule_applied = 2;
                return $rule_applied;
            }
            elsif(
                (
                    !defined $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE} or
                    !defined $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content} or
                     $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content} eq q{}
                )
                and
                (
                    defined $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE} and
                    defined $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE}->{content} and
                    $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE}->{content} ne q{}
                )
            )
            {
                my $type = $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE}->{content};
                my $other_type;
                if($type eq 'DIA') {$other_type = 'CAN';}
                else {$other_type = 'DIA';}
                $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content} = $other_type;
                $self->{LIB}->PushInfo("DIAXDI_ELM_MISS", $self, "first conv was missing the definition of conversion type. \"$other_type\" was assigned automatically", 'sDIAXDI_SIGNALS_CONV');
            }
            elsif(
                (
                    !defined $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE} or
                    !defined $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE}->{content} or
                     $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE}->{content} eq q{}
                )
                and
                (
                    defined $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE} and
                    defined $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content} and
                    $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content} ne q{}
                )
            )
            {
                my $type = $hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONVTYPE}->{content};
                my $other_type;
                if($type eq 'DIA') {$other_type = 'CAN';}
                else {$other_type = 'DIA';}
                $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONVTYPE}->{content} = $other_type;
                $self->{LIB}->PushInfo("DIAXDI_ELM_MISS", $self, "second conv was missing the definition of conversion type. \"$other_type\" was assigned automatically", 'sDIAXDI_SIGNALS_CONV');
            }

            $self->SignalLength(0, $hash_hp);
            $self->SignalLength(1, $hash_hp);
			if((defined($hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES})) or (defined($hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES})))
			{
			    
			    if($hash_hp->{$key}[0]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES}->{content} ne $hash_hp->{$key}[1]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_SUPPORTSIGNEDVALUES}->{content} )
				{
				    $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB ", $self , "Support signed values for DIA and CAN are not matching" , 'sDIAXDI_SIGNALS_CONV');
			    }
			}
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "wrong number of DIAXDI_SIGNALS_CONVTYPE", 'sDIAXDI_SIGNALS_CONV');
        }
        #exit;

    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_DESC
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_DESC')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_DESC content is missing', 'sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_DESC');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_PID_BITSAMPLE_BITDESC} = $hash_hp->{$key};
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_BIT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_BIT')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{} and
            (
                !defined $hash_hp->{DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE} or
                $hash_hp->{DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE}->{content} eq q{} or
                $hash_hp->{DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE}->{content} ne '0' or
                $hash_hp->{DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE}->{content} !~ /[nN][oO]/ or
                $hash_hp->{DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE}->{content} !~ /[fF][aA][lL][sS][eE]/
            )
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_BIT was configured to be part of a bitsampled PID but is missing the Bit position information', 'sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_BIT');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = uc $hash_hp->{$key}->{content};

        if($value < 0 or $value > 7)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_BIT value \"$value\" is invalid, allowed range is 0..7", 'sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_BIT');
            $rule_applied = 2;
            return $rule_applied;
        }

        $out_hp->{SIGNALS_PID_BITSAMPLE_BITPOS}->{content} = $value;
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE content is missing', 'sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE');
            $rule_applied = 2;
            return $rule_applied;
        }
        if( (
            $hash_hp->{$key}->{content} eq '1' or
            $hash_hp->{$key}->{content} =~ /[yY][eE][sS]/ or
            $hash_hp->{$key}->{content} =~ /[tT][rR][uU][eE]/
            )
            and
            (
                !defined $hash_hp->{DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_BIT}
                #or
                #!defined $hash_hp->{DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE_DESC}
            )
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE bitpos or desc is missing', 'sDIAXDI_SIGNALS_PID_DATABYTE_BITSAMPLE');
            $rule_applied = 2;
            return $rule_applied;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_PID_DATABYTE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_PID_DATABYTE')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_PID_DATABYTE is missing the databyte information of the PID configuration. This is necessary, therefore the Signal cannot be used', 'sDIAXDI_SIGNALS_PID_DATABYTE');
            $rule_applied = 2;
            return $rule_applied;
        }
        my $value = uc $hash_hp->{$key}->{content};
        #If it is a overlong databyte , Push entire databyte
		if($value =~ /^[A-Z][1-4]((,[A-Z][1-4])*)$/)
		{
				$out_hp->{SIGNALS_PID_DATABYTE}->{content} = $value ;
		}
		#If it is a normal databyte , Push only First byte.
		elsif($value =~ /^[A-Z]((,[A-Z])*)$/)
		{
			    my @values = split "\,", $value;
				$out_hp->{SIGNALS_PID_DATABYTE}->{content} = $values[0];
		}
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_PID_DATABYTE value \"$value\" is not allowed", 'sDIAXDI_SIGNALS_PID_DATABYTE');
            $rule_applied = 2;
            return $rule_applied;
        }

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_PID
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_PID')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_PID} = $hash_hp->{$key};
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_SIGPROT
{
	my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_SIGPROT')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_SIGPROT} = $hash_hp->{$key};
    }
	
    return $rule_applied;

}

sub sDIAXDI_SIGNALS_OBD_RELEVANCE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_OBD_RELEVANCE')
    {
        $rule_applied = 1;
        if( $hash_hp->{$key}->{content} eq q{} or
           ($hash_hp->{$key}->{content} ne '0' and
            $hash_hp->{$key}->{content} !~ /[nN][oO]/ and
            $hash_hp->{$key}->{content} !~ /[fF][aA][lL][sS][eE]/ and
            $hash_hp->{$key}->{content} ne '1' and
            $hash_hp->{$key}->{content} !~ /[yY][eE][sS]/ and
            $hash_hp->{$key}->{content} !~ /[tT][rR][uU][eE]/
           )
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_SIGNALS_OBD_RELEVANCE has invalid value', 'sDIAXDI_SIGNALS_OBD_RELEVANCE');
            $rule_applied = 2;
            return $rule_applied;
        }
        $self->{OBD_RELEVANCE} = $hash_hp->{$key}->{content};
        if(
            $hash_hp->{$key}->{content} ne '0' and
            $hash_hp->{$key}->{content} !~ /[nN][oO]/ and
            $hash_hp->{$key}->{content} !~ /[fF][aA][lL][sS][eE]/
        )
        {
            $self->{LIB}->IsMissing($self, $hash_hp->{DIAXDI_SIGNALS_OBD_SPECIFICATION}, 'DIAXDI_SIGNALS_PID', 'sDIAXDI_SIGNALS_OBD_RELEVANCE');
        }

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_TESTER_SIGNALNUMBER
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_TESTER_SIGNALNUMBER')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_SIGNUM_EXT} = $hash_hp->{$key};
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH')
    {
        $rule_applied = 1;
        if(!defined $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_ADAPT_UNIT})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CONVTYPE_PHYS_ADAPT_UNIT not defined", 'DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH content is missing', 'sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH is having an invalid value \"$hash_hp->{$key}->{content}\" for the physical limit", 'DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH');
            $rule_applied = 2;
            return $rule_applied;
        }

        my $unit = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_ADAPT_UNIT}->{content};
        if($unit eq '0' or
           $unit =~ /[nN][oO]/ or
           $unit =~ /[fF][aA][lL][sS][eE]/
        )
        {
            $out_hp->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX} = $hash_hp->{$key};
        }
        elsif($unit eq '1' or
              $unit =~ /[yY][eE][sS]/ or
              $unit =~ /[tT][rR][uU][eE]/
        )
        {
            if($self->checkUNITADAPT($hash_hp) == 2)
            {
                $rule_applied = 2;
                return $rule_applied;
            }

            my $b = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_B}->{content};
            my $c = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_C}->{content};
            my $e = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_E}->{content};
            my $f = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_F}->{content};
            my $high = $hash_hp->{$key}->{content};

            my $value = ($b * $high + $c) / ($e * $high + $f);
            if($value =~ /[^0-9\-\.]/)
            {
                $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH is having an invalid value for the physical limit', 'sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH');
                $rule_applied = 2;
            }
            $out_hp->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MAX}->{content} = $value;
        }
        #exit;
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW')
    {
        $rule_applied = 1;
        if(!defined $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_ADAPT_UNIT})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_CONVTYPE_PHYS_ADAPT_UNIT not defined', 'sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW content is missing', 'sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW is having an invalid value \"$hash_hp->{$key}->{content}\" for the physical limit", 'sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW');
            $rule_applied = 2;
            return $rule_applied;
        }

        my $unit = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_ADAPT_UNIT}->{content};
        if($unit eq '0' or
           $unit =~ /[nN][oO]/ or
           $unit =~ /[fF][aA][lL][sS][eE]/
        )
        {
            $out_hp->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN} = $hash_hp->{$key};
        }
        elsif($unit eq '1' or
              $unit =~ /[yY][eE][sS]/ or
              $unit =~ /[tT][rR][uU][eE]/
        )
        {
            if($self->checkUNITADAPT($hash_hp) == 2)
            {
                $rule_applied = 2;
                return $rule_applied;
            }
            my $b = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_B}->{content};
            my $c = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_C}->{content};
            my $e = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_E}->{content};
            my $f = $hash_hp->{DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_F}->{content};
            my $low = $hash_hp->{$key}->{content};

            if(($e * $low + $f) == 0)
            {
                $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'The adaption conversion for physical units caused an overflow due to the denominator for the conversion formula being zero', 'sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW');
                return 2;
            }
            my $value = ($b * $low + $c) / ($e * $low + $f);
            if($value =~ /[^0-9\-\.]/)
            {
                $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW is having an invalid value for the physical limit', 'sDIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW');
                $rule_applied = 2;
            }
            $out_hp->{SIGNALS_PHYSICAL_REPRESENTATION}->{SIGNALS_LIMVAL_MIN}->{content} = $value;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_PHYS_RANGE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_PHYS_RANGE')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_PHYSICAL_REPRESENTATION} = {}
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CM_REF
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CM_REF')
    {
        $rule_applied = 1;
        my $pavast_method = $hash_hp->{$key}->{content};
        #print $pavast_method, "\n";
        if(!defined $self->{PAVAST_HP})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'no PAVAST_HP available', 'sDIAXDI_SIGNALS_CM_REF');
            $rule_applied = 2;
            return $rule_applied;
        }
        #print "\n";
        for my $pavast_sig_hp (@{$self->{PAVAST_HP}})
        {
            if(!defined $pavast_sig_hp->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME}->{content})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'one of pavast methods has DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME with no content', 'sDIAXDI_SIGNALS_CM_REF');
                $rule_applied = 2;
                return  $rule_applied;
            }

            if($pavast_method eq $pavast_sig_hp->{DIAXDI_SIGNALS_COMPUMETHOD_PAVAST_NAME}->{content})
            {
                return $rule_applied;
            }

        }
        $self->{LIB}->PushError("DIAXDI_ELM_REFMISS", $self, "DIAXDI_SIGNALS_CM_REF pavast method \"$pavast_method\" cant be found within PaVaSt methods", 'sDIAXDI_SIGNALS_CM_REF');
        $rule_applied = 2;
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CM_PAVAST_COEFF_B
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CM_PAVAST_COEFF_B')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_CM_PAVAST_COEFF_B content is missing', 'sDIAXDI_SIGNALS_CM_PAVAST_COEFF_B');
            $rule_applied = 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CM_PAVAST_COEFF_B  is having invalid content \"$hash_hp->{$key}->{content}\" for coefficient for the PaVaSt compumethod", 'sDIAXDI_SIGNALS_CM_PAVAST_COEFF_B');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CM_PAVAST_COEFF_C
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CM_PAVAST_COEFF_C')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_CM_PAVAST_COEFF_C content is missing', 'sDIAXDI_SIGNALS_CM_PAVAST_COEFF_C');
            $rule_applied = 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CM_PAVAST_COEFF_C value \"$hash_hp->{$key}->{content}\" not allowed", 'sDIAXDI_SIGNALS_CM_PAVAST_COEFF_C');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CM_PAVAST_COEFF_E
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CM_PAVAST_COEFF_E')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_CM_PAVAST_COEFF_E content is missing', 'sDIAXDI_SIGNALS_CM_PAVAST_COEFF_E');
            $rule_applied = 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CM_PAVAST_COEFF_E value \"$hash_hp->{$key}->{content}\" not allowed", 'sDIAXDI_SIGNALS_CM_PAVAST_COEFF_E');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CM_PAVAST_COEFF_F
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CM_PAVAST_COEFF_F')
    {
        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_CM_PAVAST_COEFF_F content is missing', 'sDIAXDI_SIGNALS_CM_PAVAST_COEFF_F');
            $rule_applied = 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\.\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CM_PAVAST_COEFF_F value \"$hash_hp->{$key}->{content}\" not allowed", 'sDIAXDI_SIGNALS_CM_PAVAST_COEFF_F');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_CM_TYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_CM_TYPE')
    {
        $rule_applied = 1;

        my $value = $hash_hp->{$key}->{content};
        if($value eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_CM_TYPE content is missing', 'sDIAXDI_SIGNALS_CM_TYPE');
            $rule_applied = 2;
        }
        elsif($value eq 'conf')
        {
            if(!defined $hash_hp->{DIAXDI_SIGNALS_CM_PAVAST_COEFF_B} or
               !defined $hash_hp->{DIAXDI_SIGNALS_CM_PAVAST_COEFF_C} or
               !defined $hash_hp->{DIAXDI_SIGNALS_CM_PAVAST_COEFF_E} or
               !defined $hash_hp->{DIAXDI_SIGNALS_CM_PAVAST_COEFF_F}
            )
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'not all PaVaSt coefficients available', 'sDIAXDI_SIGNALS_CM_TYPE');
                $rule_applied = 2;
            }
        }
        elsif($value eq 'ref')
        {
            if(!defined $hash_hp->{DIAXDI_SIGNALS_CM_REF})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'no DIAXDI_SIGNALS_CM_REF available', 'sDIAXDI_SIGNALS_CM_TYPE');
                $rule_applied = 2;
            }
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_CM_TYPE value \"$value\" not allowed", 'sDIAXDI_SIGNALS_CM_TYPE');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_SPECIFICATION
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_SPECIFICATION')
    {
        $self->{OBD_RELEVANCE} = undef;
        if(!defined $hash_hp->{$key}->{DIAXDI_SIGNALS_MESSAGE_DEFINITION})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_MESSAGE_DEFINITION is missing', 'sDIAXDI_SIGNALS_SPECIFICATION');
            $rule_applied = 2;
            return $rule_applied;
        }
        $self->{MESSAGE_DEFINITION} = $hash_hp->{$key}->{DIAXDI_SIGNALS_MESSAGE_DEFINITION};

        if(!defined $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_CONV is missing', 'sDIAXDI_SIGNALS_SPECIFICATION');
            $rule_applied = 2;
            return $rule_applied;
        }
        $self->{SIGNALS_CONV_AP} = $hash_hp->{$key}->{DIAXDI_SIGNALS_CONV};

    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_SIGNAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_SIGNAME')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_SIGNAME}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            #$self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_SIGNAME content is missing', 'sDIAXDI_SIGNALS_SIGNAME');
            $rule_applied = 2;
            return $rule_applied;
        }
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_SIGNALS_SIGNAME does not comply to ANSI norm', 'sDIAXDI_SIGNALS_SIGNAME');
            $rule_applied = 2;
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

    if(!defined $hash_hp->{DIAXDI_SIGNALS_SIGNAME} or
       $hash_hp->{DIAXDI_SIGNALS_SIGNAME}->{content} eq q{})
    {
        $self->{CURRENT_ELEMENT} = q{};
    }
    else
    {
        $self->{CURRENT_ELEMENT} =  $hash_hp->{DIAXDI_SIGNALS_SIGNAME}->{content};
    }

    return $self->{CURRENT_ELEMENT};
}

sub SetCompumethodsHRef
{
    my $self    = shift;

    $self->{PAVAST_HP} =  shift;
    $self->{DIRECT_AP} =  shift;

    return;
}
sub checkUNITADAPT
{
    my $self    = shift;
    my $hash_hp = shift;
    my $error = 0;

    my @tags = qw{
        DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_LOW
        DIAXDI_SIGNALS_PHYS_RANGE_LIMIT_HIGH
        DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_B
        DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_C
        DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_E
        DIAXDI_SIGNALS_CONVTYPE_PHYS_CM_UNITADAPT_COEFF_F
    };
    for my $tag (@tags){
        if(
            !defined $hash_hp->{$tag} or
            $hash_hp->{$tag}->{content} eq q{} or
            $hash_hp->{$tag}->{content} =~ /[^0-9\-\.]/
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "\"$tag\" is having an invalid value coefficient in the adaption conversion for physical units", 'checkUNITADAPT');
            $error = 2;
        }
    }

    return $error;
}

sub GetFactorAndNorm
{
    my $self    = shift;
    my $factor  = shift;
    my $norm = 0;

    #$factor = 1.333;
    #print "factor = $factor\n";
    my $str = "$factor";
    if($str !~ /[.]/)
    {
        return ($factor, $norm);
    }

    my %deltas;
    for($norm = 12; $norm <= 15; $norm++)
    {
        my $nf = $factor*(2**$norm);
        #print $nf, "\n";
        $str = "$nf";
        $str =~ s/\./x/g;
        my ($base_l) = split("x", $str);
        my $base_h = $base_l + 1;
        #print "  base = $base_l .. $base_h \n";

        my $dl = $nf - $base_l;
        my $dh = $base_h - $nf;
        #print " dl=$dl .. dh=$dh -> ";
        my $base = ($dh < $dl) ? $base_h : $base_l;
        my $d = ($dh < $dl) ? $dh : $dl;

        #print "  base=$base\n";
        $deltas{$d} = $base . "=" . $norm;
    }
    my @keyz = sort keys %deltas;

    return split "=", $deltas{$keyz[0]};
}

sub WhoAmI
{
    my $self = shift;

    return 'implement';
}
sub SignalLength
{
    my $self    = shift;
    my $index   = shift;
    my $hash_hp = shift;

    for(my $k = 0; $k <= $index; $k++)
    {
        my $siglen = undef;
        if(!defined $hash_hp->{DIAXDI_SIGNALS_CONV}[$k]->{DIAXDI_SIGNALS_SIGNALLENGTH} and
            defined $hash_hp->{DIAXDI_SIGNALS_OBD_SPECIFICATION}->{DIAXDI_SIGNALS_PID_DATABYTE}
        )
        {
            my $bytes = $hash_hp->{DIAXDI_SIGNALS_OBD_SPECIFICATION}->{DIAXDI_SIGNALS_PID_DATABYTE}->{content};
            my @arr = split ",", $bytes;
            my $size = @arr;
            $hash_hp->{DIAXDI_SIGNALS_CONV}[$k]->{DIAXDI_SIGNALS_SIGNALLENGTH}->{content} = 8*$size;
            #print $hash_hp->{DIAXDI_SIGNALS_CONV}[$k]->{DIAXDI_SIGNALS_SIGNALLENGTH}->{content};
        }
        $siglen = $hash_hp->{DIAXDI_SIGNALS_CONV}[$k]->{DIAXDI_SIGNALS_SIGNALLENGTH}->{content};
        if(!defined $hash_hp->{DIAXDI_SIGNALS_CONV}[$k]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE})
        {
            $hash_hp->{DIAXDI_SIGNALS_CONV}[$k]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MIN}->{content} = 0;
            $hash_hp->{DIAXDI_SIGNALS_CONV}[$k]->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE}->{DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE_MAX}->{content} = (2**$siglen)-1;

            $self->{LIB}->PushInfo("DIAXDI_ELM_NOVALUEDEF", $self, "DIAXDI_SIGNALS_CONV_EXTERNAL_RANGE #$k was set automatically.", 'SignalLength');
        }
    }
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation
