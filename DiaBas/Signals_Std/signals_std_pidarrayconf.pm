####################################################################################################
# Package for storing a PID array length configuration by project
####################################################################################################
package signals_std_pidarrayconf;

####################################################################################################
# StorePIDArrayConfRequest
#   Stores the information what kind of PID array length configuration is present in the project for
#   later usage
# $_[0] Object class or reference
# $_[1] Type of configuration: ABSOLUTE | RELATIVE
# $_[2] Value Length (either absolute value or delta which shall be added on the calculated value)
# $_[3] File reference
# Returns nothing
####################################################################################################
sub New
{
  my  ($invocant, $data)  = @_;
  my  $class    = ref($invocant) || $invocant;
  my  $self =
  {
    REQUEST =>  1,
    TYPE    =>  $data->{type},
    VALUE   =>  $data->{value},
    FILEREF =>  $data->{fileRef},
    WARN    =>  [],
  };
  bless $self, $class;
  return $self;
}


####################################################################################################
# SetValid
# Stores if the request is valid
# $_[0] CTRL object
####################################################################################################
sub SetValid
{
  my  ($self, $valid) = @_;
  $self->{REQUEST}  = $valid;
}

####################################################################################################
# SetType
# Stores the type of request
# $_[0] CTRL object
# $_[1] Type
####################################################################################################
sub SetType
{
  my  ($self, $type) = @_;
  $self->{TYPE} = $type;
}
####################################################################################################
# SetValue
# Stores the value of request
# $_[0] CTRL object
# $_[1] Value
####################################################################################################
sub SetValue
{
  my  ($self, $value) = @_;
  $self->{VALUE} = $value;
}

####################################################################################################
# SetFileRef
# Stores the file reference of request
# $_[0] CTRL object
# $_[1] File reference
####################################################################################################
sub SetFileRef
{
  my  ($self, $fileRef) = @_;
  $self->{FILEREF} = $fileRef;
}


####################################################################################################
# IsValid
# Returns the type of request
# $_[0] CTRL object
####################################################################################################
sub IsRequestValid
{
  my  ($self) = @_;
  return $self->{REQUEST};
}

####################################################################################################
# GetType
# Returns the type of request
# $_[0] CTRL object
#
# Returns:
#   ABSOLUTE or RELATIVE
####################################################################################################
sub GetType
{
  my  ($self) = @_;
  return $self->{TYPE};
}
####################################################################################################
# GetValue
# Returns the value of request
# $_[0] CTRL object
#
# Returns: Absolute or relative size (depending on request type) of PID array
####################################################################################################
sub GetValue
{
  my  ($self) = @_;
  return $self->{VALUE};
}

####################################################################################################
# GetFileRef
# Returns the file reference of request
# $_[0] CTRL object
#
# Returns: File reference
####################################################################################################
sub GetFileRef
{
  my  ($self) = @_;
  return $self->{FILEREF};
}

####################################################################################################
# Warn
#   Stores a warning regarding the PID array length configuration
# $_[0] CTRL object
# $_[1] Warning message
# Returns nothing
####################################################################################################
sub Warn
{
  my  ($self, $mess)  = @_;
  push @{$self->{WARN}}, $mess;
}

####################################################################################################
# GetWarnings
#   Returns a warning regarding the PID array length configuration
# $_[0] CTRL object
# $_[1] Warning message
# Returns nothing
####################################################################################################
sub GetWarnings
{
  my  ($self)  = @_;
  if(defined($self->{WARN}))
  {
    return $self->{WARN};
  }
  else
  {
    return [];
  }
}



1;
