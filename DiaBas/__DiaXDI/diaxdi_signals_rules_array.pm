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



package diaxdi_signals_rules_array;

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
        \&sDIAXDI_SIGNALS_MESSAGE_NAME,
		\&sDIAXDI_SIGNALS_ARRAY_LENGTH,
		\&sDIAXDI_SIGNALS_TYPE,
        \&sDIAXDI_SIGNALS_ARR_DATATYPE,
		\&sDIAXDI_SIGNALS_ARRAY_SIGNAME,
        \&sDIAXDI_SIGNALS_ARRAY_ABSTRACT_EN,
		\&sDIAXDI_SIGNALS_SIGNUM_EXT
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
sub sDIAXDI_SIGNALS_MESSAGE_NAME
{
    my $self    = shift;
    my $key     = shift; # key will have the XDI tag name
    my $hash_hp = shift; # input hash which have bitcombiner configuration.
    my $out_hp  = shift; # temperory output hash . This hash will update the final OUT_hp hash 
    my $rule_applied = 0;
	
	if($key eq 'DIAXDI_SIGNALS_MESSAGE_NAME')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_MESSAGE_NAME}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_MESSAGE_NAME content is missing', 'sDIAXDI_SIGNALS_MESSAGE_NAME');
            $rule_applied = 2;
            return $rule_applied;
        }
        
		
    }
	return $rule_applied;
}

sub sDIAXDI_SIGNALS_ARRAY_LENGTH
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;
    my $rule_applied = 0;
	
	if($key eq 'DIAXDI_SIGNALS_ARRAY_LENGTH')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_ARRAY_LENGTH}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_ARRAY_LENGTH content is missing', 'sDIAXDI_SIGNALS_ARRAY_LENGTH');
            $rule_applied = 2;
            return $rule_applied;
        }
        if($hash_hp->{$key}->{content} !~/\d/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, ' is not a number', 's');
            $rule_applied = 2;
			return $rule_applied;
        }
		
    }
	return $rule_applied;
}

sub sDIAXDI_SIGNALS_TYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;
	my $rule_applied = 0;
	
	if($key eq 'DIAXDI_SIGNALS_TYPE')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_TYPE}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_TYPE content is missing', 'sDIAXDI_SIGNALS_TYPE');
            $rule_applied = 2;
            return $rule_applied;
        }
        
    }
	return $rule_applied;
}

sub sDIAXDI_SIGNALS_ARR_DATATYPE
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;
    my $rule_applied = 0;
	
	if($key eq 'DIAXDI_SIGNALS_ARR_DATATYPE')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_ARR_DATATYPE}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_ARR_DATATYPE content is missing', 'sDIAXDI_SIGNALS_ARR_DATATYPE');
            $rule_applied = 2;
            return $rule_applied;
        }
		
    }
	return $rule_applied;
}

sub sDIAXDI_SIGNALS_ARRAY_SIGNAME
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;
    my $rule_applied = 0;
	
	if($key eq 'DIAXDI_SIGNALS_ARRAY_SIGNAME')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_SIGNAME}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_ARRAY_SIGNAME content is missing', 'sDIAXDI_SIGNALS_ARRAY_SIGNAME');
            $rule_applied = 2;
            return $rule_applied;
        }
       
		
    }
	return $rule_applied;
}

sub sDIAXDI_SIGNALS_ARRAY_ABSTRACT_EN
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
	if($key eq 'DIAXDI_SIGNALS_ARRAY_ABSTRACT_EN')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{Desc} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} eq q{})
        {
            $self->{LIB}->PushError("DIAXDI_ELM_MISS", $self, 'DIAXDI_SIGNALS_ARRAY_ABSTRACT_EN content is missing', 'sDIAXDI_SIGNALS_ARRAY_ABSTRACT_EN');
            $rule_applied = 2;
            return $rule_applied;
        }
		
    }
	return $rule_applied;
}
sub sDIAXDI_SIGNALS_SIGNUM_EXT
{
    my $self    = shift;
    my $key     = shift;
    my $hash_hp = shift;
    my $out_hp  = shift;

    my $rule_applied = 0;
	if($key eq 'DIAXDI_SIGNALS_SIGNUM_EXT')
    {
        $rule_applied = 1;
        my $value = $hash_hp->{$key}->{content};
        $out_hp->{SIGNALS_SIGNUM_EXT}->{content} = $hash_hp->{$key}->{content} ;

        if($hash_hp->{$key}->{content} !~/\d/)
        {
            $self->{LIB}->PushError("DIAXDI_ELM_WRNGFRMT", $self, ' is not a number', 's');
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
	
    if(!defined $hash_hp->{DIAXDI_SIGNALS_ARRAY_SIGNAME}->{content} or
       $hash_hp->{DIAXDI_SIGNALS_ARRAY_SIGNAME}->{content} eq q{})
    {
         $self->{CURRENT_ELEMENT} = q{};
    }
     else
    {
        $self->{CURRENT_ELEMENT} =  $hash_hp->{DIAXDI_SIGNALS_ARRAY_SIGNAME}->{content};
     }

    return $self->{CURRENT_ELEMENT};

    return $self->{CURRENT_ELEMENT};
}

sub WhoAmI
{
    my $self = shift;

    return 'Array';
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

__END__

# POD Documentation

