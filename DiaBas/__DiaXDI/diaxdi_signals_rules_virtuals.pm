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

package diaxdi_signals_rules_virtuals;

#-- pragmas and packages
use strict;
use warnings;
our $VERSION = 1.08;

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
        \&sDIAXDI_SIGNALS_VIRTUAL_SIGNAME,
        \&sDIAXDI_SIGNALS_VIRTUAL_ABSTRACT_EN,
        \&sDIAXDI_SIGNALS_VIRTUAL_CALLBACKFCT,
        \&sDIAXDI_SIGNALS_VIRTUAL_BITLENGTH,
        \&sDIAXDI_SIGNALS_VIRTUAL_GETPARAM,
		\&sDIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED,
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

sub sDIAXDI_SIGNALS_VIRTUAL_GETPARAM
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_VIRTUAL_GETPARAM')
    {
        $rule_applied = 1;

        $out_hp->{SIGNALS_VIRTUAL_PARAM} = $hash_hp->{$key};
        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'sDIAXDI_SIGNALS_VIRTUAL_GETPARAM content is missing', 'sDIAXDI_SIGNALS_VIRTUAL_GETPARAM');
            return 2;
        }

        my $len = $hash_hp->{$key}->{content};

        if($len < (-2147483648) or $len > 2147483647)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_VIRTUAL_GETPARAM value \"$len\" violates the allowed data range of -2147483648..2147483647", 'sDIAXDI_SIGNALS_VIRTUAL_GETPARAM');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_VIRTUAL_BITLENGTH
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_VIRTUAL_BITLENGTH')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_VIRTUAL_BITLENGTH} = $hash_hp->{$key};

        my $len = $hash_hp->{$key}->{content};
        if($len < 0 or $len > 31)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGVAL", $self, "DIAXDI_SIGNALS_VIRTUAL_BITLENGTH value \"$len\" violates the allowed range of 0..31 bits", 'sDIAXDI_SIGNALS_VIRTUAL_BITLENGTH');
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_VIRTUAL_CALLBACKFCT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_VIRTUAL_CALLBACKFCT')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_VIRTUAL_FCTNAME} = $hash_hp->{$key};
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_VIRTUAL_ABSTRACT_EN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_VIRTUAL_ABSTRACT_EN')
    {
        $rule_applied = 1;
        $out_hp->{DESC} = $hash_hp->{$key};
    }

    return $rule_applied;
}
sub sDIAXDI_SIGNALS_VIRTUAL_SIGNAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

    if($key eq 'DIAXDI_SIGNALS_VIRTUAL_SIGNAME')
    {
        $rule_applied = 1;
        $out_hp->{SIGNALS_SIGNAME} = $hash_hp->{$key};

        if($hash_hp->{$key}->{content} eq q{})
        {
            #$self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_VIRTUAL_SIGNAME: without short name', "sDIAXDI_SIGNALS_VIRTUAL_SIGNAME");
            $rule_applied = 2;
            return $rule_applied;
        }
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_SIGNALS_VIRTUAL_SIGNAME: does not comply to ANSI norm', "sDIAXDI_SIGNALS_VIRTUAL_SIGNAME");
            $rule_applied = 2;
        }
    }

    return $rule_applied;
}

sub sDIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
    if($key eq 'DIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED')
    {
        $rule_applied = 1;

        if($hash_hp->{DIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED}->{content} eq '0'
            or $hash_hp->{DIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED}->{content} =~ /[nN][oO]/
            or $hash_hp->{DIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED}->{content} =~ /[fF][aA][lL][sS][eE]/)
        {
            $out_hp->{SIGNALS_VIRTUAL_FCT_ADVANCED}->{content} = 'FALSE';
        }
        elsif($hash_hp->{DIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED}->{content} eq '1'
            or $hash_hp->{DIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED}->{content} =~ /[yY][eE][sS]/
            or $hash_hp->{DIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED}->{content} =~ /[tT][rR][uU][eE]/)
        {
            $out_hp->{SIGNALS_VIRTUAL_FCT_ADVANCED}->{content} = 'TRUE';
        }
        else
        {
            $self->{LIB}->PushError("DIAXDI_ELM_UNSUPP", $self, "DIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED value \"$hash_hp->{DIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED}->{content}\" not supported", 'sDIAXDI_SIGNALS_VIRTUAL_FCT_ADVANCED');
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

    if(!defined $hash_hp->{DIAXDI_SIGNALS_VIRTUAL_SIGNAME} or
       $hash_hp->{DIAXDI_SIGNALS_VIRTUAL_SIGNAME}->{content} eq q{})
    {
        $self->{CURRENT_ELEMENT} = q{};
    }
    else
    {
        $self->{CURRENT_ELEMENT} =  $hash_hp->{DIAXDI_SIGNALS_VIRTUAL_SIGNAME}->{content};
    }

    return $self->{CURRENT_ELEMENT};
}

sub WhoAmI
{
    my $self = shift;

    return 'virtuals';
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation

