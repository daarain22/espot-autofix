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


package diaxdi_signals_rules_bitcombiner;

#-- pragmas and packages
use strict;
use warnings;
our $VERSION = 1.08;

##################################################
## the object constructor                       ##
##################################################
sub new 
{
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
#--------------------------------------------------------------------------------
sub Apply
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;


    my @rules = (
        \&standards,
        \&sDIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME,
		\&sDIAXDI_SIGNALS_BITCOMBINER_SIGNUM_EXT,
		\&sDIAXDI_SIGNALS_BITCOMBINER_ABSTRACT_EN,
        \&sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST,
		\&sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME,
        \&sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS,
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
####################################################
#rules go below

sub sDIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME
{
    my $self    = shift;
    my $key     = shift; # key will have the XDI tag name
    my $hash_hp = shift; # input hash which have bitcombiner configuration.
    my $out_hp  = shift; # temperory output hash . This hash will update the final OUT_hp hash 

    my $rule_applied = 0;
	if($key eq 'DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_BITCOMBINER_SIGNAL_NAME}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME content is missing', 'sDIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME');
            $rule_applied = 2;
            return $rule_applied;
        }
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME does not comply to ANSI norm', 'sDIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME');
            $rule_applied = 2;
        }
    }
	return $rule_applied;
}

sub sDIAXDI_SIGNALS_BITCOMBINER_SIGNUM_EXT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
	if($key eq 'DIAXDI_SIGNALS_BITCOMBINER_SIGNUM_EXT')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_BITCOMBINER_SIGNUM_EXT}->{content} = $hash_hp->{$key}->{content} ;
        unless($hash_hp->{$key}->{content} !~ /\d/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_SIGNALS_BITCOMBINER_SIGNUM_EXT is not a number', 'sDIAXDI_SIGNALS_BITCOMBINER_SIGNUM_EXT');
            $rule_applied = 2;
        }
    }
	return $rule_applied;
}


sub sDIAXDI_SIGNALS_BITCOMBINER_ABSTRACT_EN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
	if($key eq 'DIAXDI_SIGNALS_BITCOMBINER_ABSTRACT_EN')
	{
	   $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{'SIGNALS_BITCOMBINER_SIGNAL_DESC'}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_BITCOMBINER_ABSTRACT_EN content is missing', 'sDIAXDI_SIGNALS_BITCOMBINER_ABSTRACT_EN');
            $rule_applied = 2;
            return $rule_applied;
        }
	}
	return $rule_applied;
}


sub sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
	if($key eq 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST')
    {
        
        if(!defined $hash_hp->{$key}->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL is missing', 'sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST');
            $rule_applied = 2;
            return $rule_applied;
        }
        $self->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL} = $hash_hp->{$key}->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL};
	}
	return $rule_applied;
}

sub sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;

	if($key eq 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_BITCOMBINER_SIGNALLIST}->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL}[$self->{PAIRS}->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL}]->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME content is missing', 'sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME');
            $rule_applied = 2;
            return $rule_applied;
        }
        unless($self->{LIB}->IsANSI($hash_hp->{$key}->{content}))
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME does not comply to ANSI norm', 'sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_NAME');
            $rule_applied = 2;
        }
    }
	return $rule_applied;
}

sub sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
	if($key eq 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_BITCOMBINER_SIGNALLIST}->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL}[$self->{PAIRS}->{DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL}]->{SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS content is missing', 'sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{content} !~/\d/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, 'DIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS is not a number', 'sDIAXDI_SIGNALS_BITCOMBINER_SIGNALLIST_SIGNAL_DESTBITPOS');
            $rule_applied = 2;
			return $rule_applied;
        }
		
    }
	return $rule_applied;
}




#--------------------------------------------------------------------------------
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

     if(!defined $hash_hp->{DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME}->{content} or
       $hash_hp->{DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME}->{content} eq q{})
    {
         $self->{CURRENT_ELEMENT} = q{};
    }
     else
    {
        $self->{CURRENT_ELEMENT} =  $hash_hp->{DIAXDI_SIGNALS_BITCOMBINER_SIGNAL_NAME}->{content};
     }

    return $self->{CURRENT_ELEMENT};
}

sub WhoAmI
{
    my $self = shift;

    return 'bitcombiner';
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation

