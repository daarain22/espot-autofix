package signals_std_conf_implement;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# IsOBDRelevant
# Returns whether the implementation is OBD relevant
#
# Returns:
#   0:  No OBD relevance
#   1:  Is OBD relevant
####################################################################################################
sub IsOBDRelevant
{
  my  ($self) = @_;
  if(signals_conf_basetypes::IsValid
     ( "VI", $self->{SIGNALS_PID},
      {
        #Plus 1 in this case, as PID$0 is reserved
        limlow  => (signals_constants->SIGNALS_CONSTRAINT_MODE1PIDARRAY_LOWERLIMIT + 1),
        limhigh => (signals_constants->SIGNALS_CONSTRAINT_MODE1PIDARRAY_UPPERLIMIT),
      }
     )
    )
  {
    return 1;
  }
  else
  {
    return 0;
  }
}


####################################################################################################
# SearchConv
#   Searches for a standardisation with a given type name
# $_[0] Pointer to implementation
# $_[1] Standardisation type, allowed: "DIA" or "CAN"
# Returns the pointer to the standardisation if found, else undef
####################################################################################################
sub SearchConv
{
  my  ($self, $type) = @_;
  if(scalar($self->{SIGNALS_STANDARDISATION}) == 0)
  {
    return undef;
  }
  foreach my $conv (@{$self->{SIGNALS_STANDARDISATION}})
  {
    if($conv->{SIGNALS_STANDARDISATION_TYPE}{content} eq $type)
    {
      return $conv;
    }
  }
  return undef;
}

####################################################################################################
# GetConvType
#   Returns the conversion type found in a standardisation
# $_[0] Pointer to implementation
# $_[1] Standardisation type, allowed: "DIA" or "CAN"
# Returns the conversion type:
# - SIGNALS_CONVERSION_LIN
# - SIGNALS_CONVERSION_BIN
# - SIGNALS_COMPUMETHOD_LIN_INT2EXT
# - SIGNALS_COMPUMETHOD_REF
# - undef, if not found
####################################################################################################
sub GetConvType
{
  my  ($self, $type) = @_;
  my  $conv = $self->SearchConv($type);
  my  @listConv = qw(
                      SIGNALS_CONVERSION_LIN
                      SIGNALS_CONVERSION_BIN
                      SIGNALS_COMPUMETHOD_LIN_INT2EXT
                      SIGNALS_COMPUMETHOD_REF
                    );
  if(defined($conv))
  {
    foreach my $convName (@listConv)
    {
      if(defined($conv->{$convName}))
      {
        #Conversion found
        return $convName;
      }
    }
  }
  return undef;
}
{1;}
