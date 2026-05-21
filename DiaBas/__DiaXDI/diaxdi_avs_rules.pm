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

package diaxdi_avs_rules;

#-- pragmas and packages
use strict;
use warnings;

our $VERSION = 1.24;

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
    $self->{AVS_SPEC_HP}        = undef;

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
        \&sDIAXDI_AVS_ELEMENT_NAME,
        \&sDIAXDI_AVS_CODING,
        \&sDIAXDI_AVS_SPEC,
        \&sDIAXDI_AVS_ACCESS,
        \&sDIAXDI_AVS_SET_FKT,
        \&sDIAXDI_AVS_GET_FKT,
        \&sDIAXDI_AVS_ACCESS_TYPE,
        \&sDIAXDI_AVS_NON_VOLATILE,
        \&sDIAXDI_AVS_FIRSTINIT_VALUES,
        \&sDIAXDI_AVS_WRITEBACK_POSTDRIVE,
        \&sDIAXDI_AVS_CALLBACK_FKT,
        \&sDIAXDI_AVS_STORE_FKT,
        \&sDIAXDI_AVS_DATA_TYPE,
        \&sDIAXDI_AVS_ARRAY_COLUMN,
        \&sDIAXDI_AVS_ARRAY_ROW,
        \&sDIAXDI_AVS_NUM_CTLBYTES,
        \&sDIAXDI_AVS_DATA_SPEC,         #help func
        \&sDIAXDI_AVS_REPLACE_LIST,
            \&sDIAXDI_AVS_INIT_LABEL,
            \&sDIAXDI_AVS_INIT_TYPE,
        \&sDIAXDI_AVS_FIRSTINIT_LIST,
        \&sDIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE,
        \&sDIAXDI_AVS_ABSTRACT_EN,
        \&sDIAXDI_AVS_STORAGE_PROPERTIES,    #help func
		\&sDIAXDI_AVS_CALLBACK_GETSTATUS_FKT,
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

sub sDIAXDI_AVS_SPEC
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_SPEC')
    {
        $self->{AVS_SPEC_HP} = $hash_hp->{DIAXDI_AVS_SPEC};

        $rule_applied = 1;
    }

    return $rule_applied;
}
sub sDIAXDI_AVS_STORAGE_PROPERTIES
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_STORAGE_PROPERTIES')
    {
        $self->{AVS_SPEC_HP} = $hash_hp;

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_AVS_ABSTRACT_EN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_ABSTRACT_EN')
    {
        $out_hp->{DESC} = $hash_hp->{$key};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE')
    {
        $rule_applied = 1;

        if(!defined $hash_hp->{DIAXDI_AVS_NON_VOLATILE})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_NON_VOLATILE is missing', 'sDIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE');
            $rule_applied = 2;
            return $rule_applied;
        }

        if(   $hash_hp->{DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE}->{content} eq '0'
              or $hash_hp->{DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE}->{content} =~ /[fF][aA][lL][sS][eE]/
              or $hash_hp->{DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE}->{content} =~ /[nN][oO]/)
        {
            $out_hp->{AVS_RESERVE_SPACE_FOR_VOLATILE}->{content} = 'FALSE';

            unless($self->{LIB}->IsAvailable($self->{AVS_SPEC_HP}, 'DIAXDI_AVS_ACCESS') and
               $self->{LIB}->IsAvailable($self->{AVS_SPEC_HP}->{DIAXDI_AVS_ACCESS}, 'DIAXDI_AVS_ACCESS_TYPE')
            )
            {
                $rule_applied = 2;  # element isn available, error, break
                return $rule_applied;
            }

            if(
                (
                    $hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content} =~ /[fF][aA][lL][sS][eE]/ or
                    $hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content} eq '0' or
                    $hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content} =~ /[nN][oO]/
                )   and
                (
                    $self->{AVS_SPEC_HP}->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content} ne '1' and
                    $self->{AVS_SPEC_HP}->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content} ne 'NORMAL'
                )
            )
            {
                $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self, 'DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE inhibits EEPRAM space allocation (but Direct+Volatile configuration requires EEPRAM space allocation)', 'sDIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE');
                $rule_applied = 2;
            }
        }
        elsif(  $hash_hp->{DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE}->{content} eq '1'
                or $hash_hp->{DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE}->{content} =~ /[tT][rR][uU][eE]/
                or $hash_hp->{DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE}->{content} =~ /[yY][eE][sS]/)
        {
            $out_hp->{AVS_RESERVE_SPACE_FOR_VOLATILE}->{content} = 'TRUE';

            if($hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content} =~ /[tT][rR][uU][eE]/ or
               $hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content} eq '1' or
               $hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content} =~ /[yY][eE][sS]/
            )
            {
                $self->{LIB}->PushInfo("DIAXDI_ELM_UNSUPPCOMB", $self, 'DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE allocate EEPRAM space (But Non-Volatile configuration does not require EEPRAM space allocation)', 'sDIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE');
                $rule_applied = 1;
            }
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, 'DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE value not supported', 'sDIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE');
            $rule_applied = 2;
        }

    }

    return $rule_applied;

}

sub sDIAXDI_AVS_FIRSTINIT_LIST
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_FIRSTINIT_LIST')
    {
        $rule_applied = 1;

        my $non_volatile = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_NON_VOLATILE}->{content};

        my $fi_values;
        if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_EEP}->{DIAXDI_AVS_FIRSTINIT_VALUES})
        {
           $fi_values = undef;
        }
        else
        {
            $fi_values   = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_EEP}->{DIAXDI_AVS_FIRSTINIT_VALUES}->{content};
        }

        if( (
                $non_volatile eq '1' or
                $non_volatile =~ /[yY][eE][sS]/ or
                $non_volatile =~ /[tT][rR][uU][eE]/
            )
            and
            (
                $fi_values eq '2' or
                $fi_values eq 'FIRSTINITVALUES'
            )
        )
        {
            $out_hp->{AVS_FIRSTINIT_LIST} = $hash_hp->{$key};
        }
        else
        {
            $out_hp->{AVS_FIRSTINIT_LIST}->{content} = '{0}';
        }

        if($hash_hp->{$key}->{content} =~ /[^0-9\{\}\,\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_ FIRSTINIT_LIST contains unsupported characters', 'DIAXDI_AVS_FIRSTINIT_LIST');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_AVS_REPLACE_LIST
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_REPLACE_LIST')
    {
        $rule_applied = 1;

        my $non_volatile = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_NON_VOLATILE}->{content};
        if( $non_volatile eq '1' or
            $non_volatile =~ /[yY][eE][sS]/ or
            $non_volatile =~ /[tT][rR][uU][eE]/)
        {
            $out_hp->{AVS_REPLACE_LIST} = $hash_hp->{$key};
        }
        else
        {
            my $num_column = 0;
            $num_column = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_ARRAY_COLUMN}->{content};
            if( $num_column eq "1")
            {
                $out_hp->{AVS_REPLACE_LIST}->{content} = '0';
            }
            else
            {
                $out_hp->{AVS_REPLACE_LIST}->{content} = '0,';
            }
        }

        if($hash_hp->{$key}->{content} =~ /[^0-9\{\}\,\-]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_REPLACE_LIST contains unsupported characters', 'sDIAXDI_AVS_REPLACE_LIST');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_AVS_INIT_LABEL
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_INIT_LABEL')
    {
        $rule_applied = 1;

        $out_hp->{AVS_INIT_LABEL} = $hash_hp->{$key};

        my $non_volatile = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_NON_VOLATILE}->{content};
        unless( $non_volatile eq '1' or
            $non_volatile =~ /[yY][eE][sS]/ or
            $non_volatile =~ /[tT][rR][uU][eE]/)
        {
            $self->{LIB}->PushInfo("DIAXDI_ELM_UNSUPPCOMB", $self, 'DIAXDI_AVS_INIT_LABEL is only effective with Non-Volatile Storage', 'sDIAXDI_AVS_INIT_LABEL');
        }

        if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_INIT_TYPE})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_INIT_TYPE is required if DIAXDI_AVS_INIT_LABEL has been configured', 'sDIAXDI_AVS_INIT_LABEL');
            return 2;
        }

        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_AVS_INIT_LABEL \"$hash_hp->{$key}->{content}\" contains unsupported characters", 'sDIAXDI_AVS_INIT_LABEL');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_AVS_INIT_TYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_INIT_TYPE')
    {
        $rule_applied = 1;

        $out_hp->{AVS_INIT_TYPE} = $hash_hp->{$key};

        my $non_volatile = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_NON_VOLATILE}->{content};
        unless( $non_volatile eq '1' or
            $non_volatile =~ /[yY][eE][sS]/ or
            $non_volatile =~ /[tT][rR][uU][eE]/)
        {
            $self->{LIB}->PushInfo("DIAXDI_ELM_UNSUPPCOMB", $self, 'DIAXDI_AVS_INIT_TYPE is only effective with Non-Volatile Storage', 'sDIAXDI_AVS_INIT_LABEL');
        }

        if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_INIT_LABEL})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_INIT_LABEL is required if DIAXDI_AVS_INIT_TYPE has been configured', 'sDIAXDI_AVS_INIT_LABEL');
            return 2;
        }

        unless($hash_hp->{$key}->{content} eq 'uint8' or
            $hash_hp->{$key}->{content} eq 'uint16' or
            $hash_hp->{$key}->{content} eq 'uint32' or
            $hash_hp->{$key}->{content} eq 'sint8' or
            $hash_hp->{$key}->{content} eq 'sint16' or
            $hash_hp->{$key}->{content} eq 'sint32')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_INIT_TYPE value not supported', 'sDIAXDI_AVS_INIT_TYPE');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}

# help function.
# it marks the start of iteration in DIAXDI_AVS_DATA_SPEC hash
# and saves the outer hash in the class instance
sub sDIAXDI_AVS_DATA_SPEC
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_DATA_SPEC')
    {
        $self->{AVS_SPEC_HP} = $hash_hp;

        $rule_applied = 1;
    }
    return $rule_applied;

}


sub sDIAXDI_AVS_NUM_CTLBYTES
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_NUM_CTLBYTES')
    {
        $rule_applied = 1;
        $out_hp->{AVS_NUM_CTLBYTES} = $hash_hp->{$key};

        unless(defined($self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_NON_VOLATILE}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_NUM_CTLBYTES undefined value', "sDIAXDI_AVS_NUM_CTLBYTES");
            $rule_applied = 2;
            return $rule_applied;
        }

        my $non_volatile = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_NON_VOLATILE}->{content};

        if(($non_volatile eq "0") || ($non_volatile =~ /[fF][aA][lL][sS][eE]/) || ($non_volatile =~ /[nN][oO]/)
           && ($hash_hp->{$key}->{content} > 0))
        {
            $self->{LIB}->PushInfo("DIAXDI_ELM_UNSUPPCOMB", $self, 'DIAXDI_AVS_NUM_CTLBYTES: NUM_CTLBYTES only supported with NON_VOLATILE. NUM_CTLBYTES will be set  0', 'sDIAXDI_AVS_NUM_CTLBYTES');
            $hash_hp->{$key}->{content} = 0;
        }

        $rule_applied = 1;
    }
    return $rule_applied;
}


sub sDIAXDI_AVS_ARRAY_ROW
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_ARRAY_ROW')
    {
        $rule_applied = 1;

        my $access_type = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content};
        if($access_type ne '3' and $access_type ne 'FLAG')
        {
            $out_hp->{AVS_ARRAY_ROW} = $hash_hp->{$key};
        }
        else
        {
            $out_hp->{AVS_ARRAY_ROW}->{content} = '1';
        }

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_ARRAY_ROW content is missing', 'sDIAXDI_AVS_ARRAY_ROW');
            $rule_applied = 2;
        }

        if($hash_hp->{$key}->{content} =~ /[^0-9]/)
        {
            #$self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_ARRAY_ROW value (string) not supported', 'sDIAXDI_AVS_ARRAY_ROW');
            #$rule_applied = 2;
            #return $rule_applied;
        }

        if($hash_hp->{$key}->{content} < 1)
        {
            #$self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_ARRAY_ROW value (<1) not supported', 'sDIAXDI_AVS_ARRAY_ROW');
            #$rule_applied = 2;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_AVS_ARRAY_COLUMN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_ARRAY_COLUMN')
    {
        $rule_applied = 1;

        my $access_type = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content};
        if($access_type ne '3' and $access_type ne 'FLAG')
        {
            $out_hp->{AVS_ARRAY_COLUMN} = $hash_hp->{$key};
        }
        else
        {
            $out_hp->{AVS_ARRAY_COLUMN}->{content} = '1';
        }

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_ARRAY_COLUMN content is missing', 'sDIAXDI_AVS_ARRAY_COLUMN');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($hash_hp->{$key}->{content} =~ /[^0-9]/)
        {
            #$self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_ARRAY_COLUMN value (string) not supported', 'sDIAXDI_AVS_ARRAY_COLUMN');
            #$rule_applied = 2;
            #return $rule_applied;
        }

        if($hash_hp->{$key}->{content} < 1)
        {
            #$self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_ARRAY_COLUMN value (<1) not supported', 'sDIAXDI_AVS_ARRAY_COLUMN');
            #$rule_applied = 2;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_AVS_DATA_TYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_DATA_TYPE')
    {
        $rule_applied = 1;

        my $access_type = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content};
        if($access_type ne '3' and $access_type ne 'FLAG')
        {
            $out_hp->{AVS_DATA_TYPE} = $hash_hp->{$key};
        }
        else
        {
            $out_hp->{AVS_DATA_TYPE}->{content} = 'UINT8';
        }

        $out_hp->{AVS_DATA_TYPE} = $hash_hp->{$key};

        if($out_hp->{AVS_DATA_TYPE}->{content} ne 'BIT8'    and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'BIT16'   and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'BIT32'   and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'UINT'    and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'UINT8'   and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'UINT16'  and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'UINT32'  and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'UINT64'  and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'SINT'    and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'SINT8'   and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'SINT16'  and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'SINT32'  and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'SINT64'  and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'REAL'    and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'REAL32'  and
           $out_hp->{AVS_DATA_TYPE}->{content} ne 'REAL64'
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_DATA_TYPE value not supported', 'sDIAXDI_AVS_DATA_TYPE');
            $rule_applied = 2;
        }

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_DATA_TYPE content is missing', 'sDIAXDI_AVS_DATA_TYPE');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_AVS_CALLBACK_FKT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_CALLBACK_FKT')
    {
        $rule_applied = 1;

        $out_hp->{AVS_CALLBACK_FKT} = $hash_hp->{$key};

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_AVS_CALLBACK_FKT content \"$hash_hp->{$key}->{content}\" does not comply with ANSII standard", 'sDIAXDI_AVS_CALLBACK_FKT');
            $rule_applied = 2;
        }

        #if($hash_hp->{DIAXDI_AVS_FIRSTINIT_VALUES}->{content} ne '3')
        #{
        #    $self->{LIB}->PushInfo("DIAXDI_ELM_UNSUPP", $self, 'DIAXDI_AVS_CALLBACK_FKT function is only effective with first initialisitation by replacement values', 'sDIAXDI_AVS_CALLBACK_FKT');
        #}
        #if($self->{CURRENT_ELEMENT} eq 'AdjVal18_Callback_notNeeded'){exit;}
    }

    return $rule_applied;
}

sub sDIAXDI_AVS_STORE_FKT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_STORE_FKT')
    {
        $rule_applied = 1;

        $out_hp->{AVS_STORE_FKT} = $hash_hp->{$key};

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_AVS_STORE_FKT content does not comply with ANSII standard', 'sDIAXDI_AVS_STORE_FKT');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_AVS_WRITEBACK_POSTDRIVE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
    if($key eq 'DIAXDI_AVS_WRITEBACK_POSTDRIVE')
    {
        $rule_applied = 1;

        if($hash_hp->{DIAXDI_AVS_WRITEBACK_POSTDRIVE}->{content} eq '0'
            or $hash_hp->{DIAXDI_AVS_WRITEBACK_POSTDRIVE}->{content} =~ /[nN][oO]/
            or $hash_hp->{DIAXDI_AVS_WRITEBACK_POSTDRIVE}->{content} =~ /[fF][aA][lL][sS][eE]/)
        {
            $out_hp->{AVS_WRITEBACK_POSTDRIVE}->{content} = 'FALSE';
        }
        elsif($hash_hp->{DIAXDI_AVS_WRITEBACK_POSTDRIVE}->{content} eq '1'
            or $hash_hp->{DIAXDI_AVS_WRITEBACK_POSTDRIVE}->{content} =~ /[yY][eE][sS]/
            or $hash_hp->{DIAXDI_AVS_WRITEBACK_POSTDRIVE}->{content} =~ /[tT][rR][uU][eE]/)
        {
            $out_hp->{AVS_WRITEBACK_POSTDRIVE}->{content} = 'TRUE';
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, "DIAXDI_AVS_WRITEBACK_POSTDRIVE value \"$hash_hp->{DIAXDI_AVS_WRITEBACK_POSTDRIVE}->{content}\" not supported", 'sDIAXDI_AVS_WRITEBACK_POSTDRIVE');
            $rule_applied = 2;
        }

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_WRITEBACK_POSTDRIVE content is missing', 'sDIAXDI_AVS_WRITEBACK_POSTDRIVE');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_AVS_FIRSTINIT_VALUES
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_FIRSTINIT_VALUES')
    {
        $rule_applied = 1;

        if($hash_hp->{$key}->{content} eq '0' or
           $hash_hp->{$key}->{content} eq 'NONE')
        {
            $out_hp->{AVS_FIRSTINIT_VALUES}->{content} = 'NONE';
        }
        elsif($hash_hp->{$key}->{content} eq '1' or
              $hash_hp->{$key}->{content} eq 'DEFAULTVALUES')
        {
            $out_hp->{AVS_FIRSTINIT_VALUES}->{content} = 'DEFAULTVALUES';
        }
        elsif($hash_hp->{$key}->{content} eq '2' or
              $hash_hp->{$key}->{content} eq 'FIRSTINITVALUES')
        {
            $out_hp->{AVS_FIRSTINIT_VALUES}->{content} = 'FIRSTINITVALUES';
        }
        elsif($hash_hp->{$key}->{content} eq '3' or
              $hash_hp->{$key}->{content} eq 'REPLACEVALUES')
        {
            $out_hp->{AVS_FIRSTINIT_VALUES}->{content} = 'REPLACEVALUES';
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, "DIAXDI_AVS_FIRSTINIT_VALUES value \"$hash_hp->{$key}->{content}\" not supported", 'sDIAXDI_AVS_FIRSTINIT_VALUES');
            return 2;
        }

        #if($self->{ELEMENT_NUMBER} == 11){exit}

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_FIRSTINIT_VALUES content is missing', 'sDIAXDI_AVS_FIRSTINIT_VALUES');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}

sub sDIAXDI_AVS_NON_VOLATILE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_NON_VOLATILE')
    {
        $rule_applied = 1;

            #Take over content using following mapping:
            #0 or FALSE or NO  -> FALSE
            #1 or TRUE or YES   -> TRUE
        if(    $hash_hp->{$key}->{content} eq '0'
            or $hash_hp->{$key}->{content} =~ /[nN][oO]/
            or $hash_hp->{$key}->{content} =~ /[fF][aA][lL][sS][eE]/)
        {
            $out_hp->{AVS_NON_VOLATILE}->{content} = 'FALSE';

            unless(defined $hash_hp->{DIAXDI_AVS_EEP}->{DIAXDI_AVS_WRITEBACK_POSTDRIVE})
            {
                $out_hp->{AVS_WRITEBACK_POSTDRIVE}->{content} = 'FALSE';
            }
            unless(defined $hash_hp->{DIAXDI_AVS_EEP}->{DIAXDI_AVS_FIRSTINIT_VALUES})
            {
                $out_hp->{AVS_FIRSTINIT_VALUES}->{content} = 'DEFAULTVALUES';
            }

        }
        elsif($hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content} eq '1'
            or $hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content} =~ /[yY][eE][sS]/
            or $hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content} =~ /[tT][rR][uU][eE]/)
        {
            $out_hp->{AVS_NON_VOLATILE}->{content} = 'TRUE';

            #check if firstinit_values exists
            # and writeback
            unless(defined $hash_hp->{DIAXDI_AVS_EEP}->{DIAXDI_AVS_FIRSTINIT_VALUES})
            {
                $self->{LIB}->PushInfo("DIAXDI_ELM_NOVALUEDEF", $self, 'no FIRSTINIT_VALUES, default value DEFAULTVALUES taken', 'sDIAXDI_AVS_NON_VOLATILE');
                $out_hp->{AVS_FIRSTINIT_VALUES}->{content} = 'DEFAULTVALUES';
            }
            unless(defined $hash_hp->{DIAXDI_AVS_EEP}->{DIAXDI_AVS_WRITEBACK_POSTDRIVE})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_WRITEBACK_POSTDRIVE is missing', 'sDIAXDI_AVS_NON_VOLATILE');
                $rule_applied = 2;
                return $rule_applied;
            }
            unless(defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_REPLACE_LIST})
            {
                my $num_column = 0;
                $num_column = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_ARRAY_COLUMN}->{content};
                if( $num_column eq "1")
                {
                    $out_hp->{AVS_REPLACE_LIST}->{content} = '0';
                }
                else
                {
                    $out_hp->{AVS_REPLACE_LIST}->{content} = '0,';
                }
            }

            my $access_type = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content};
            if($access_type eq '3' or $access_type =~ /[fF][lL][aA][gG]/)
            {
                $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_ACCESS_TYPE == Flag allows only volatile storage', 'sDIAXDI_AVS_NON_VOLATILE');
            }
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, "DIAXDI_AVS_NON_VOLATILE value \"$hash_hp->{DIAXDI_AVS_NON_VOLATILE}->{content}\" not supported", 'sDIAXDI_AVS_NON_VOLATILE');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_NON_VOLATILE content is missing', 'sDIAXDI_AVS_NON_VOLATILE');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($out_hp->{AVS_NON_VOLATILE}->{content} eq 'TRUE')
        {

            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_FIRSTINIT_LIST})
            {
                if(defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_EEP}->{DIAXDI_AVS_FIRSTINIT_VALUES} and
                    (
                        $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_EEP}->{DIAXDI_AVS_FIRSTINIT_VALUES}->{content} eq 'FIRSTINITVALUES' or
                        $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_EEP}->{DIAXDI_AVS_FIRSTINIT_VALUES}->{content} eq '2')
                    )
                {
                    $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_FIRSTINIT_LIST is missing', 'sDIAXDI_AVS_NON_VOLATILE');
                    $rule_applied = 2;
                    return $rule_applied;
                }
                else
                {
                    $out_hp->{AVS_FIRSTINIT_LIST}->{content} = '{0}';
                }
            }

        }
        else
        {
            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_REPLACE_LIST})
            {
                my $num_column = 0;
                $num_column = $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_ARRAY_COLUMN}->{content};
                if( $num_column eq "1")
                {
                    $out_hp->{AVS_REPLACE_LIST}->{content} = '0';
                }
                else
                {
                    $out_hp->{AVS_REPLACE_LIST}->{content} = '0,';
                }
            }

            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_FIRSTINIT_LIST})
            {
                $out_hp->{AVS_FIRSTINIT_LIST}->{content} = '{0}';
            }
        }

    }


    return $rule_applied;
}

sub sDIAXDI_AVS_ACCESS_TYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_ACCESS_TYPE')
    {
        $rule_applied = 1;

            #Take over content using following mapping:
            #1 or NORMAL -> NORMAL
            #2 or DIRECT   -> DIRECT
            #3 or FLAG      -> FLAG
        if($hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq '1' or
           $hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq 'NORMAL')
        {
            $out_hp->{AVS_ACCESS_TYPE}->{content} = 'NORMAL';

            unless($self->{LIB}->IsAvailable($hash_hp, 'DIAXDI_AVS_SET_FKT'))
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_SET_FKT is missing', 'sDIAXDI_AVS_ACCESS_TYPE');
                $rule_applied = 2;
                return $rule_applied;
            }
            unless($self->{LIB}->IsAvailable($hash_hp, 'DIAXDI_AVS_GET_FKT'))
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_GET_FKT is missing', 'sDIAXDI_AVS_ACCESS_TYPE');
                $rule_applied = 2;
                return $rule_applied;
            }

        }
        elsif($hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq '2' or
              $hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq 'DIRECT')
        {
            $out_hp->{AVS_ACCESS_TYPE}->{content} = 'DIRECT';
        }
        elsif($hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq '3' or
              $hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq 'FLAG')
        {
            $out_hp->{AVS_ACCESS_TYPE}->{content} = 'FLAG';
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, 'DIAXDI_AVS_ACCESS_TYPE value not supported', 'sDIAXDI_AVS_ACCESS_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_ACCESS_TYPE content is missing', 'sDIAXDI_AVS_ACCESS_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($out_hp->{AVS_ACCESS_TYPE}->{content} ne 'FLAG')
        {
            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_DATA_TYPE})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_DATA_TYPE is missing', 'sDIAXDI_AVS_ACCESS_TYPE');
                $rule_applied = 2;
                return $rule_applied;
            }
            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_ARRAY_COLUMN})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_ARRAY_COLUMN is missing', 'sDIAXDI_AVS_ACCESS_TYPE');
                $rule_applied = 2;
                return $rule_applied;
            }
            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_ARRAY_ROW})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_ARRAY_ROW is missing', 'sDIAXDI_AVS_ACCESS_TYPE');
                $rule_applied = 2;
                return $rule_applied;

            }
            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_NON_VOLATILE})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_NON_VOLATILE is missing', 'sDIAXDI_AVS_ACCESS_TYPE');
                $rule_applied = 2;
                return $rule_applied;
            }
        }
        else
        {
            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_DATA_TYPE})
            {
                $out_hp->{AVS_DATA_TYPE}->{content} = 'UINT8';
            }
            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_ARRAY_COLUMN})
            {
                $out_hp->{AVS_ARRAY_COLUMN}->{content} = '1';
            }
            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_DATA_SPEC}->{DIAXDI_AVS_ARRAY_ROW})
            {
                $out_hp->{AVS_ARRAY_ROW}->{content} = '1';
            }
            if(!defined $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_NON_VOLATILE})
            {
                $out_hp->{AVS_NON_VOLATILE}->{content} = 'FALSE';
                $self->{AVS_SPEC_HP}->{DIAXDI_AVS_STORAGE_PROPERTIES}->{DIAXDI_AVS_NON_VOLATILE}->{content} = '0';
                #$self->{LIB}->PushInfo("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_ACCESS_TYPE == Flag allows only volatile storage. Volatile storage is used', 'sDIAXDI_AVS_ACCESS_TYPE');
            }
        }

    }
    return $rule_applied;
}


sub sDIAXDI_AVS_GET_FKT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_GET_FKT')
    {
        $rule_applied = 1;

        if($self->{LIB}->IsAvailable($hash_hp, 'DIAXDI_AVS_ACCESS_TYPE')
            and ($hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq '1'
            or $hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq 'NORMAL')
        )
        {
            $out_hp->{AVS_GET_FKT} = $hash_hp->{$key};
        }

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_GET_FKT content is missing', 'sDIAXDI_AVS_GET_FKT');
            $rule_applied = 2;
        }

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_AVS_GET_FKT content does not comply with ANSII standard', 'sDIAXDI_AVS_GET_FKT');
            $rule_applied = 2;
        }

    }
    return $rule_applied;
}

sub sDIAXDI_AVS_SET_FKT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
    if($key eq 'DIAXDI_AVS_SET_FKT')
    {
        $rule_applied = 1;

        if($self->{LIB}->IsAvailable($hash_hp, 'DIAXDI_AVS_ACCESS_TYPE')
            and ($hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq '1'
            or $hash_hp->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq 'NORMAL')
        )
        {
            $out_hp->{AVS_SET_FKT} = $hash_hp->{$key};
        }

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_SET_FKT content is missing', 'sDIAXDI_AVS_SET_FKT');

            $rule_applied = 2;
        }

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_AVS_SET_FKT content does not comply with ANSII standard', 'sDIAXDI_AVS_SET_FKT');
            $rule_applied = 2;
        }

    }
    return $rule_applied;
}
sub sDIAXDI_AVS_ACCESS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
    if($key eq 'DIAXDI_AVS_ACCESS')
    {
        $rule_applied = 1;
        if(!defined $hash_hp->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_ACCESS_TYPE is missing', 'sDIAXDI_AVS_ACCESS');
            $rule_applied = 2;
            return $rule_applied;
        }


        if($hash_hp->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq '1' or
           $hash_hp->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq 'NORMAL')
        {
            $out_hp->{AVS_ACCESS_TYPE}->{content} = 'NORMAL';
        }
        elsif($hash_hp->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq '2' or
              $hash_hp->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq 'DIRECT')
        {
            $out_hp->{AVS_ACCESS_TYPE}->{content} = 'DIRECT';
        }
        elsif($hash_hp->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq '3' or
              $hash_hp->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq 'FLAG')
        {
            $out_hp->{AVS_ACCESS_TYPE}->{content} = 'FLAG';
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, 'DIAXDI_AVS_ACCESS_TYPE value not supported', 'sDIAXDI_AVS_ACCESS');
            $rule_applied = 2;
        }

        if($hash_hp->{DIAXDI_AVS_ACCESS}->{DIAXDI_AVS_ACCESS_TYPE}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_ACCESS_TYPE content is missing', 'sDIAXDI_AVS_ACCESS');
            $rule_applied = 2;
        }




    }
    return $rule_applied;
}

sub sDIAXDI_AVS_CODING
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_CODING')
    {
        $out_hp->{AVS_CODING} = $hash_hp->{$key};
        $rule_applied = 1;

        if(length($hash_hp->{$key}->{content}) > 64)
        {
            $self->{LIB}->PushInfo("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_AVS_CODING string too long and hence truncated', 'sDIAXDI_AVS_CODING');

            $hash_hp->{$key}->{content} = substr $hash_hp->{$key}->{content}, 0, 64;

            $out_hp->{AVS_CODING} = $hash_hp->{$key};
        }
    }

    return $rule_applied;
}

sub sDIAXDI_AVS_ELEMENT_NAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_ELEMENT_NAME')
    {
        $rule_applied = 1;

        $out_hp->{AVS_ELEMENT_NAME} = $hash_hp->{$key};

        unless(defined $hash_hp->{DIAXDI_AVS_ELEMENT_NAME}->{content})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_ELEMENT_NAME content is missing', 'sDIAXDI_AVS_ELEMENT_NAME');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($hash_hp->{$key}->{content} eq '')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_AVS_ELEMENT_NAME content is missing', 'sDIAXDI_AVS_ELEMENT_NAME');
            $rule_applied = 2;
        }
        #if($self->{ELEMENT_NUMBER} == 0) {exit;}

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_AVS_ELEMENT_NAME content does not comply with ANSII standard', 'sDIAXDI_AVS_ELEMENT_NAME');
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

sub SetCurrentElement
{
    my $self    = shift;
    my $hash_hp = shift;

    if(!defined $hash_hp->{DIAXDI_AVS_ELEMENT_NAME} or
        $hash_hp->{DIAXDI_AVS_ELEMENT_NAME}->{content} eq q{})
    {
        $self->{CURRENT_ELEMENT} = 'undef';
    }
    else
    {
        $self->{CURRENT_ELEMENT} =  $hash_hp->{DIAXDI_AVS_ELEMENT_NAME}->{content};
    }
    return $self->{CURRENT_ELEMENT};
}

sub sDIAXDI_AVS_CALLBACK_GETSTATUS_FKT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_AVS_CALLBACK_GETSTATUS_FKT')
    {
        $rule_applied = 1;

        $out_hp->{AVS_CALLBACK_GETSTATUS_FKT} = $hash_hp->{$key};

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, "DIAXDI_AVS_CALLBACK_GETSTATUS_FKT content \"$hash_hp->{$key}->{content}\" does not comply with ANSII standard", 'sDIAXDI_AVS_CALLBACK_GETSTATUS_FKT');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub WhoAmI
{
    return "AVS";
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation
