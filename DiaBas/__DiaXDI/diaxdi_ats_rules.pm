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

package diaxdi_ats_rules;

#-- pragmas and packages
use strict;
use warnings;
use Data::Dumper;

our $VERSION = 1.15;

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
    $self->{CURRENT_ERROR_AP}   = undef;
    $self->{CURRENT_WARN_AP}    = undef;
    $self->{CURRENT_INFO_AP}    = undef;

    $self->{INTERVENTION_TYPE}  = undef;
    $self->{CALIBRATION_LABELS} = undef;
    $self->{VISIBILITY}         = undef;
    $self->{ATS_SPECIFICATION}  = undef;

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
        \&sDIAXDI_ATS_ELEMENT_NAME,
        \&sDIAXDI_ATS_SYS_CONST_GEN,
        \&sDIAXDI_ATS_FEA_SETTING,               #help rule
        \&sDIAXDI_ATS_SPECIFICATION,             #help rule
        \&sDIAXDI_ATS_STANDBY_DEFAULT_VALUE,
        \&sDIAXDI_ATS_DATA_TYPE,
        \&sDIAXDI_ATS_CLASS,
        \&sDIAXDI_ATS_STD_LIMIT_TYPE,
        \&sDIAXDI_ATS_CALLBACK_FUNC,
        \&sDIAXDI_ATS_INTERNAL_LOWER_LIMIT,
        \&sDIAXDI_ATS_INTERNAL_UPPER_LIMIT,
        \&sDIAXDI_ATS_PHYS_LOWER_LIMIT,
        \&sDIAXDI_ATS_PHYS_UPPER_LIMIT,
        \&sDIAXDI_ATS_CONV_FACTOR,
        \&sDIAXDI_ATS_CONV_OFFSET,
        \&sDIAXDI_ATS_CONV_NORM,
        \&sDIAXDI_ATS_COMPU_METHOD,
		\&sDIAXDI_ATS_TSTCOMBRKN,
        \&sDIAXDI_ATS_OFF_VALUE,
        \&sDIAXDI_ATS_ON_VALUES,
        \&sDIAXDI_ATS_ON_VALUE,
        \&sDIAXDI_ATS_ABSTRACT_EN,
		\&sDIAXDI_ATS_SPC_TMR,
		\&sDIAXDI_ATS_SPCTMR_TMRBEHVR,
		\&sDIAXDI_ATS_SPCTMR_THD_TIME,
		\&sDIAXDI_ATS_SPCTMR_HEALING,
		\&sDIAXDI_ATS_SPCTMR_HEALING_TIME

	
	
	
#---------------------------------------------------------------------------------------------------
# functionality of DIAXDI_ATS_VISIBILITY is yet not implementated,
# in case of implementation the folling check rule must be activated
#        \&sDIAXDI_ATS_VISIBILITY,
#---------------------------------------------------------------------------------------------------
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

sub sDIAXDI_ATS_VISIBILITY
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_VISIBILITY')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        if($value eq 'Activated' or $value eq 'Deactivated')
        {
            if(!defined $hash_hp->{DIAXDI_ATS_CONVERSION}->{DIAXDI_ATS_CONV_FACTOR})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_CONV_FACTOR is missing', 'sDIAXDI_ATS_VISIBILITY');
                $rule_applied = 2;
            }
            if(!defined $hash_hp->{DIAXDI_ATS_CONVERSION}->{DIAXDI_ATS_CONV_OFFSET})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_CONV_OFFSET is missing', 'sDIAXDI_ATS_VISIBILITY');
                $rule_applied = 2;
            }
            if(!defined $hash_hp->{DIAXDI_ATS_CONVERSION}->{DIAXDI_ATS_CONV_NORM})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_CONV_NORM is missing', 'sDIAXDI_ATS_VISIBILITY');
                $rule_applied = 2;
            }
            if(!defined $hash_hp->{DIAXDI_ATS_CONVERSION}->{DIAXDI_ATS_COMPU_METHOD})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_COMPU_METHOD is missing', 'sDIAXDI_ATS_VISIBILITY');
                $rule_applied = 2;
            }
        }

    }

    return $rule_applied;

}
sub sDIAXDI_ATS_ABSTRACT_EN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_ABSTRACT_EN')
    {
        $out_hp->{DESC} = $hash_hp->{$key};

        $rule_applied = 1;
    }

    return $rule_applied;

}
sub sDIAXDI_ATS_FEA_SETTING
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_FEA_SETTING')
    {
        $rule_applied = 1;
        if(defined $hash_hp->{DIAXDI_ATS_INTERVENTION_TYPE})
        {
            $self->{INTERVENTION_TYPE} = $hash_hp->{DIAXDI_ATS_INTERVENTION_TYPE}->{content};
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_INTERVENTION_TYPE is missing', 'sDIAXDI_ATS_FEA_SETTING');
            $rule_applied = 2;
            return $rule_applied;
        }
        if(defined $hash_hp->{DIAXDI_ATS_FEA_SETTING}->{DIAXDI_ATS_CALIBRATION_LABELS})
        {
            $self->{CALIBRATION_LABELS} = $hash_hp->{DIAXDI_ATS_FEA_SETTING}->{DIAXDI_ATS_CALIBRATION_LABELS}->{content};
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_CALIBRATION_LABELS is missing', 'sDIAXDI_ATS_FEA_SETTING');
            $rule_applied = 2;
            return $rule_applied;
        }

        if(!defined $hash_hp->{DIAXDI_ATS_SPECIFICATION})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_SPECIFICATION is missing', 'sDIAXDI_ATS_FEA_SETTING');
            $rule_applied = 2;
            return $rule_applied;
        }

        if(
            $self->{CALIBRATION_LABELS} eq '1' or
            $self->{CALIBRATION_LABELS} =~ /[yY][eE][sS]/ or
            $self->{CALIBRATION_LABELS} =~ /[tT][rR][uU][eE]/
        )
        {
            if(!defined $hash_hp->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_PHYS_LOWER_LIMIT})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_PHYS_LOWER_LIMIT is missing', 'sDIAXDI_ATS_FEA_SETTING');
            }
            if(!defined $hash_hp->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_PHYS_UPPER_LIMIT})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_PHYS_UPPER_LIMIT is missing', 'sDIAXDI_ATS_FEA_SETTING');
            }

        }
        elsif(
                $self->{CALIBRATION_LABELS} eq '0' or
                $self->{CALIBRATION_LABELS} =~ /[nN][oO]/ or
                $self->{CALIBRATION_LABELS} =~ /[fF][aA][lL][sS][eE]/
        )
        {
            if(!defined $hash_hp->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_INTERNAL_LOWER_LIMIT})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_INTERNAL_LOWER_LIMIT is missing', 'sDIAXDI_ATS_FEA_SETTING');
            }
            if(!defined $hash_hp->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_INTERNAL_UPPER_LIMIT})
            {
                $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_INTERNAL_UPPER_LIMIT is missing', 'sDIAXDI_ATS_FEA_SETTING');
            }
        }
    }

    return $rule_applied;

}
sub sDIAXDI_ATS_SPECIFICATION
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_SPECIFICATION')
    {
        $rule_applied = 1;

        $self->{ATS_SPECIFICATION}  = $hash_hp->{$key};

        if(defined $hash_hp->{DIAXDI_ATS_INTERVENTION_TYPE})
        {
            $self->{INTERVENTION_TYPE} = $hash_hp->{DIAXDI_ATS_INTERVENTION_TYPE}->{content};
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_INTERVENTION_TYPE is missing', 'sDIAXDI_ATS_SPECIFICATION');
            $rule_applied = 2;
            return $rule_applied;
        }

        if(defined $hash_hp->{DIAXDI_ATS_FEA_SETTING} and defined $hash_hp->{DIAXDI_ATS_FEA_SETTING}->{DIAXDI_ATS_CALIBRATION_LABELS})
        {
            $self->{CALIBRATION_LABELS} = $hash_hp->{DIAXDI_ATS_FEA_SETTING}->{DIAXDI_ATS_CALIBRATION_LABELS}->{content};
        }

        if(defined $hash_hp->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_VISIBILITY})
        {
            $self->{VISIBILITY} = $hash_hp->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_VISIBILITY}->{content};
            if($self->{VISIBILITY} ne 'Activated' and
               $self->{VISIBILITY} ne 'Deactivated' and
               $self->{VISIBILITY} ne 'Internal'
            )
            {
                $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_ATS_VISIBILITY has wrong value', 'sDIAXDI_ATS_SPECIFICATION');
                $rule_applied = 2;
                return $rule_applied;
            }
        }
        if($self->{INTERVENTION_TYPE} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_INTERVENTION_TYPE is missing its contents', 'sDIAXDI_ATS_SPECIFICATION');
            $rule_applied = 2;
            return $rule_applied;
        }

        if($self->{INTERVENTION_TYPE} eq 'Actuator' and !defined $hash_hp->{DIAXDI_ATS_SPECIFICATION}->{DIAXDI_ATS_CLASS})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_CLASS is missing', 'sDIAXDI_ATS_SPECIFICATION');
            $rule_applied = 2;
            return $rule_applied;
        }


    }

    return $rule_applied;

}

sub sDIAXDI_ATS_ON_VALUE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_ON_VALUE')
    {
        $rule_applied = 1;

        if($self->{INTERVENTION_TYPE} ne 'Actuator' or $self->{ATS_SPECIFICATION}->{DIAXDI_ATS_CLASS}->{content} ne 'digital')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self, "DIAXDI_ATS_ON_VALUE exists, although type isnt \"Actuator\" and/or class isnt \"digital\"", 'sDIAXDI_ATS_ON_VALUE');
            $rule_applied = 2;
        }

        my $aref = $hash_hp->{DIAXDI_ATS_ON_VALUE};

        for(my $i = 0; $i <= $#{$aref}; $i++)
        {
          if(${$aref}[$i]->{content} =~ /[^0-9\-\.]/)
          {
                $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'ATS_ON_VALUE is not a number', 'sDIAXDI_ATS_ON_VALUE');
                $rule_applied = 2;
          }
            $out_hp->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUES}->{ATS_ON_VALUE}[$i] = ${$aref}[$i];
        }
        #exit;

    }

    return $rule_applied;
}
sub sDIAXDI_ATS_ON_VALUES
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_ON_VALUES')
    {
        $out_hp->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUES} = {};

        $rule_applied = 1;
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_OFF_VALUE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_OFF_VALUE')
    {

        $rule_applied = 1;
        $out_hp->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_OFF_VALUE is not a number', 'sDIAXDI_ATS_OFF_VALUE');
            $rule_applied = 2;
        }

        if($self->{INTERVENTION_TYPE} ne 'Actuator' or $hash_hp->{DIAXDI_ATS_CLASS}->{content} ne 'digital')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self, "DIAXDI_ATS_OFF_VALUE exists, although type isnt \"Actuator\" and/or class isnt \"digital\"", 'sDIAXDI_ATS_OFF_VALUE');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}
sub sDIAXDI_ATS_COMPU_METHOD
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_COMPU_METHOD')
    {
        $out_hp->{ATS_COMPU_METHOD} = $hash_hp->{$key};

        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_COMPU_METHOD content is missing', 'sDIAXDI_ATS_COMPU_METHOD');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ATS_TSTCOMBRKN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_TSTCOMBRKN')
    {
        $out_hp->{ATS_TSTCOMBRKN} = $hash_hp->{$key};

        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_TSTCOMBRKN content is missing', 'sDIAXDI_ATS_TSTCOMBRKN');
            $rule_applied = 2;
        }
		
		if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_TSTCOMBRKN is not a number', 'sDIAXDI_ATS_TSTCOMBRKN');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}



sub sDIAXDI_ATS_CONV_NORM
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_CONV_NORM')
    {
        my $VT = $self->GetVT($key);
        $out_hp->{ATS_CONV_NORM}->{$VT} = $hash_hp->{$key};

        $rule_applied = 1;
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_CONV_NORM content is missing', 'sDIAXDI_ATS_CONV_NORM');
            $rule_applied = 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_CONV_NORM is not a number', 'sDIAXDI_ATS_CONV_NORM');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_CONV_OFFSET
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_CONV_OFFSET')
    {
        $rule_applied = 1;
        my $VT = $self->GetVT($key);
        $out_hp->{ATS_CONV_OFFSET}->{$VT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_CONV_OFFSET content is missing', 'sDIAXDI_ATS_CONV_OFFSET');
            $rule_applied = 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_CONV_OFFSET is not a number', 'sDIAXDI_ATS_CONV_OFFSET');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_CONV_FACTOR
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_CONV_FACTOR')
    {
        $rule_applied = 1;
        my $VT = $self->GetVT($key);
        $out_hp->{ATS_CONV_FACTOR}->{$VT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_CONV_FACTOR content is missing', 'sDIAXDI_ATS_CONV_FACTOR');
            $rule_applied = 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_CONV_FACTOR is not a number', 'sDIAXDI_ATS_CONV_FACTOR');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_PHYS_UPPER_LIMIT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_PHYS_UPPER_LIMIT')
    {
      $rule_applied = 1;
        my $VT = $self->GetVT($key);
        $out_hp->{ATS_UPPER_LIMIT}->{$VT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
          $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_PHYS_UPPER_LIMIT content is missing', 'sDIAXDI_ATS_PHYS_UPPER_LIMIT');
            return 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_PHYS_UPPER_LIMIT is not a number', 'sDIAXDI_ATS_PHYS_UPPER_LIMIT');
            return 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_PHYS_LOWER_LIMIT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_PHYS_LOWER_LIMIT')
    {
        $rule_applied = 1;
        my $VT = $self->GetVT($key);
        $out_hp->{ATS_LOWER_LIMIT}->{$VT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_PHYS_LOWER_LIMIT content is missing', 'sDIAXDI_ATS_PHYS_LOWER_LIMIT');
            return 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_PHYS_LOWER_LIMIT is not a number', 'sDIAXDI_ATS_PHYS_LOWER_LIMIT');
            return 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ATS_INTERNAL_UPPER_LIMIT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_INTERNAL_UPPER_LIMIT')
    {
      $rule_applied = 1;
        my $VT = $self->GetVT($key);
        $out_hp->{ATS_UPPER_LIMIT}->{$VT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_INTERNAL_UPPER_LIMIT content is missing', 'sDIAXDI_ATS_INTERNAL_UPPER_LIMIT');
            return 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_INTERNAL_UPPER_LIMIT is not a number', 'sDIAXDI_ATS_INTERNAL_UPPER_LIMIT');
            return 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_INTERNAL_LOWER_LIMIT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_INTERNAL_LOWER_LIMIT')
    {
      $rule_applied = 1;
        my $VT = $self->GetVT($key);
        $out_hp->{ATS_LOWER_LIMIT}->{$VT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
          $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_INTERNAL_LOWER_LIMIT content is missing', 'sDIAXDI_ATS_INTERNAL_LOWER_LIMIT');
            return 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_INTERNAL_LOWER_LIMIT is not a number', 'sDIAXDI_ATS_INTERNAL_LOWER_LIMIT');
            return 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_CALLBACK_FUNC
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_CALLBACK_FUNC')
    {
        $out_hp->{ATS_CALLBACK_FUNC} = $hash_hp->{$key};

        $rule_applied = 1;
    }

    return $rule_applied;
}

sub sDIAXDI_ATS_STD_LIMIT_TYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_STD_LIMIT_TYPE')
    {
        $rule_applied = 1;
        if(!defined $hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}->{DIAXDI_ATS_STD_LIMIT_ENGINESPEED})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_STD_LIMIT_ENGINESPEED is missing', 'sDIAXDI_ATS_STD_LIMIT_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }
        if(!defined $hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}->{DIAXDI_ATS_STD_LIMIT_VEHICLESPEED})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_STD_LIMIT_VEHICLESPEED is missing', 'sDIAXDI_ATS_STD_LIMIT_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }
        if(!defined $hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}->{DIAXDI_ATS_STD_LIMIT_INTERVENTIONTIME})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_STD_LIMIT_INTERVENTIONTIME is missing', 'sDIAXDI_ATS_STD_LIMIT_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }

        my $bit0 = $hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}->{DIAXDI_ATS_STD_LIMIT_ENGINESPEED}->{content};
        my $bit1 = $hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}->{DIAXDI_ATS_STD_LIMIT_VEHICLESPEED}->{content};
        my $bit2 = $hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}->{DIAXDI_ATS_STD_LIMIT_INTERVENTIONTIME}->{content};

        my $bit3 = $self->{LIB}->getContent($hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}, 'DIAXDI_ATS_STD_LIMIT_BRK');
        my $bit4 = $self->{LIB}->getContent($hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}, 'DIAXDI_ATS_STD_LIMIT_ACC');
        my $bit5 = $self->{LIB}->getContent($hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}, 'DIAXDI_ATS_STD_LIMIT_ZEROSPEED');
		my $bit6 = $self->{LIB}->getContent($hash_hp->{DIAXDI_ATS_STD_LIMIT_TYPE}, 'DIAXDI_ATS_STD_LIMIT_T15_OFF');

        if(!defined $bit3) { $bit3 = 0; }
        if(!defined $bit4) { $bit4 = 0; }
        if(!defined $bit5) { $bit5 = 0; }
		if(!defined $bit6) { $bit6 = 0; }

        if($bit0 eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_STD_LIMIT_ENGINESPEED is missing its value', 'sDIAXDI_ATS_STD_LIMIT_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($bit1 eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_STD_LIMIT_VEHICLESPEED is missing its value', 'sDIAXDI_ATS_STD_LIMIT_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($bit2 eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_STD_LIMIT_INTERVENTIONTIME is missing its value', 'sDIAXDI_ATS_STD_LIMIT_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }

        my $type =  $bit6 * 0x40 +
		            $bit5 * 0x20 +
                    $bit4 * 0x10 +
                    $bit3 * 0x08 +
                    $bit2 * 0x04 +
                    $bit1 * 0x02 +
                    $bit0 * 0x01;

        my $VT = $self->GetVT($key);

        if(!defined $VT)
        {
          $rule_applied = 2;
            return $rule_applied;
        }
        $out_hp->{ATS_LIMIT_TYPE_MASK}->{$VT}->{content} =  sprintf("0x%x", $type);

    }

    return $rule_applied
}

sub getContent
{

}
sub sDIAXDI_ATS_CLASS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_CLASS')
    {
        $rule_applied = 1;

        $out_hp->{ATS_CLASS} = $hash_hp->{$key};

        if($self->{INTERVENTION_TYPE} ne 'Actuator')
        {

            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_ATS_INTERVENTION_TYPE ne Actuator', 'sDIAXDI_ATS_CLASS');
            $rule_applied = 2;
        }

        if($hash_hp->{$key}->{content} ne 'digital' and
           $hash_hp->{$key}->{content} ne 'analogue'
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_ATS_CLASS ne (digital or analogue)', 'sDIAXDI_ATS_CLASS');
            $rule_applied = 2;
        }

        if(defined $hash_hp->{DIAXDI_ATS_OFF_VALUE} and
            ($hash_hp->{$key}->{content} ne 'digital' or $self->{INTERVENTION_TYPE} ne 'Actuator')
          )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self, 'DIAXDI_ATS_OFF_VALUE is available, although element isnt digital actuator', 'sDIAXDI_ATS_CLASS');
            $rule_applied = 2;
        }
        if(defined $hash_hp->{DIAXDI_ATS_ON_VALUES} and
            ($hash_hp->{$key}->{content} ne 'digital' or $self->{INTERVENTION_TYPE} ne 'Actuator')
          )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPPCOMB", $self, 'DIAXDI_ATS_ON_VALUES is available, although element isnt digital actuator', 'sDIAXDI_ATS_CLASS');
            $rule_applied = 2;
        }

        if(defined $hash_hp->{DIAXDI_ATS_ON_VALUES} and !defined $hash_hp->{DIAXDI_ATS_ON_VALUES}->{DIAXDI_ATS_ON_VALUE})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_ON_VALUE is missing withing DIAXDI_ATS_ON_VALUES', 'sDIAXDI_ATS_CLASS');
            $rule_applied = 2;
        }

    }

    return $rule_applied;
}
sub sDIAXDI_ATS_DATA_TYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_DATA_TYPE')
    {
        $rule_applied = 1;
        $out_hp->{ATS_DATA_TYPE} = $hash_hp->{$key};

        if($self->{INTERVENTION_TYPE} ne 'Actuator')
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, 'DIAXDI_ATS_DATA_TYPE ne Actuator', 'sDIAXDI_ATS_DATA_TYPE');
            $rule_applied = 2;
        }

        if($hash_hp->{$key}->{content} ne 'SINT16' and
           $hash_hp->{$key}->{content} ne 'UINT16'
        )
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, 'DIAXDI_ATS_DATA_TYPE ne (SINT16 or UINT16)', 'sDIAXDI_ATS_DATA_TYPE');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_STANDBY_DEFAULT_VALUE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_STANDBY_DEFAULT_VALUE')
    {
        $rule_applied = 1;

        if((
            $hash_hp->{DIAXDI_ATS_CALIBRATION_LABELS}->{content} eq 'No' or
            $hash_hp->{DIAXDI_ATS_CALIBRATION_LABELS}->{content} eq 'FALSE' or
            $hash_hp->{DIAXDI_ATS_CALIBRATION_LABELS}->{content} == 0
           )
            and $self->{INTERVENTION_TYPE} eq 'Actuator'

        )
        {
            $out_hp->{ATS_STANDBY_DEFAULT_VALUE}->{V} = $hash_hp->{$key};
        }
        elsif((
                $hash_hp->{DIAXDI_ATS_CALIBRATION_LABELS}->{content} eq 'Yes' or
                $hash_hp->{DIAXDI_ATS_CALIBRATION_LABELS}->{content} eq 'TRUE' or
                $hash_hp->{DIAXDI_ATS_CALIBRATION_LABELS}->{content} == 1
              )
              and  $self->{INTERVENTION_TYPE} eq 'Actuator'
        )
        {
            $out_hp->{ATS_STANDBY_DEFAULT_VALUE}->{VT} = $hash_hp->{$key};
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, 'DIAXDI_ATS_CALIBRATION_LABELS has wrong value', 'sDIAXDI_ATS_STANDBY_DEFAULT_VALUE');
            $rule_applied = 2;
        }
    }



    return $rule_applied;
}

sub sDIAXDI_ATS_SYS_CONST_GEN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_SYS_CONST_GEN')
    {
        $out_hp->{ATS_SYS_CONST_GEN} = $hash_hp->{$key};

        $rule_applied = 1;

        if($hash_hp->{DIAXDI_ATS_CALIBRATION_LABELS}->{content} =~ /[nN][oO]/ or
           $hash_hp->{DIAXDI_ATS_CALIBRATION_LABELS}->{content} =~ /[fF][aA][lL][sS][eE]/)
        {
            $self->{LIB}->PushInfo("DIAXDI_ELM_UNSUPPCOMB", $self, 'not needed because no calibration labels will be created', 'sDIAXDI_ATS_SYS_CONST_GEN');
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ATS_ELEMENT_NAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_ELEMENT_NAME')
    {
        $rule_applied = 1;

        if($hash_hp->{DIAXDI_ATS_INTERVENTION_TYPE}->{content} eq 'Actuator')
        {
            $out_hp->{ATS_ELEMENT_NAME} = $hash_hp->{$key};
        }
        elsif($hash_hp->{DIAXDI_ATS_INTERVENTION_TYPE}->{content} eq 'Sensor')
        {
            $out_hp->{ATS_SENSOR_ELEMENT_NAME} = $hash_hp->{$key};
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, 'Intervention Type value <' . $hash_hp->{DIAXDI_ATS_INTERVENTION_TYPE}->{content} . '> of ATS element <' . $hash_hp->{$key}->{content} . '> not supported', 'sDIAXDI_ATS_ELEMENT_NAME');
            $rule_applied = 2;
        }

        #if($out_hp->{ATS_ELEMENT_NAME}->{content} eq q{})
        #{
        #    $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'ATS_ELEMENT_NAME no value available', 'sDIAXDI_ATS_ELEMENT_NAME');
        #    $rule_applied = 2;
        #}

        #ANSI norm
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_ELEMENT_NAME does not comply to ANSI standard', 'sDIAXDI_ATS_ELEMENT_NAME');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_SPC_TMR
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_SPC_TMR')
    {
        $rule_applied = 1;
        $out_hp->{ATS_SPC_TMR} = $hash_hp->{$key};

   
        if(($hash_hp->{$key}->{content} ne 'ENABLE') && ($hash_hp->{$key}->{content} ne 'DISABLE'))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_SPC_TMR  has invalid content in Specific timer', 'sDIAXDI_ATS_SPC_TMR');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_ATS_SPCTMR_TMRBEHVR

{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_SPCTMR_TMRBEHVR')
    {
        $rule_applied = 1;
        $out_hp->{ATS_SPCTMR_TMRBEHVR} = $hash_hp->{$key};

   
        if(($hash_hp->{$key}->{content} ne '0') && ($hash_hp->{$key}->{content} ne '1'))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_SPCTMR_TMRBEHVR  has invalid timer behaviour', 'sDIAXDI_ATS_SPCTMR_TMRBEHVR');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_SPCTMR_THD_TIME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_SPCTMR_THD_TIME')
    {
        $rule_applied = 1;
        my $VT = $self->GetVT($key);
        $out_hp->{ATS_SPCTMR_THD_TIME}->{$VT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_SPCTMR_THD_TIME content is missing', 'sDIAXDI_ATS_SPCTMR_THD_TIME');
            $rule_applied = 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_SPCTMR_THD_TIME is not a number', 'sDIAXDI_ATS_SPCTMR_THD_TIME');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}


sub sDIAXDI_ATS_SPCTMR_HEALING

{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_SPCTMR_HEALING')
    {
        $rule_applied = 1;
        $out_hp->{ATS_SPCTMR_HEALING} = $hash_hp->{$key};

   
        if(($hash_hp->{$key}->{content} ne 'ENABLE') && ($hash_hp->{$key}->{content} ne 'DISABLE'))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_SPCTMR_HEALING  has invalid content in Healing timer', 'DIAXDI_ATS_SPCTMR_HEALING');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}
sub sDIAXDI_ATS_SPCTMR_HEALING_TIME

{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_ATS_SPCTMR_HEALING_TIME')
    {
        $rule_applied = 1;
        my $VT = $self->GetVT($key);
        $out_hp->{ATS_SPCTMR_HEALING_TIME}->{$VT} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_ATS_SPCTMR_HEALING_TIME content is missing', 'sDIAXDI_ATS_SPCTMR_HEALING_TIME');
            $rule_applied = 2;
        }
        if($hash_hp->{$key}->{content} =~ /[^0-9\-\.]/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_ATS_SPCTMR_HEALING_TIME is not a number', 'sDIAXDI_ATS_SPCTMR_HEALING_TIME');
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

sub GetVT
{
    my $self    = shift;
    my $element = shift;

    my $VT = undef;
    if($self->{CALIBRATION_LABELS} == 1 or $self->{CALIBRATION_LABELS} eq 'Yes' or $self->{CALIBRATION_LABELS} eq 'TRUE')
    {
        $VT = 'VT';
    }
    elsif($self->{CALIBRATION_LABELS} == 0 or $self->{CALIBRATION_LABELS} eq 'No' or $self->{CALIBRATION_LABELS} eq 'FALSE')
    {
        $VT = 'V';
    }
    else
    {
        $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "CALIBRATION_LABELS = \"$self->{CALIBRATION_LABELS}\" =! (0, No, FALSE, 1, Yes, TRUE)", 'GetVT');
    }

    return $VT;
}
sub SetCurrentElement
{
    my $self    = shift;
    my $hash_hp = shift;

    if(!defined $hash_hp->{DIAXDI_ATS_ELEMENT_NAME} or
        $hash_hp->{DIAXDI_ATS_ELEMENT_NAME}->{content} eq q{})
    {
        $self->{CURRENT_ELEMENT} = q{};
    }
    else
    {
        $self->{CURRENT_ELEMENT} =  $hash_hp->{DIAXDI_ATS_ELEMENT_NAME}->{content};
    }

    return $self->{CURRENT_ELEMENT};
}

sub WhoAmI
{
    my $self = shift;
    return 'ATS';
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation

