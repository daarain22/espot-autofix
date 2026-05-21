package signals_std_log;

####################################################################################################
# New
# Creates a new warning element
# $_[0] Class reference
# $_[1] Pointer to hash containing the warning info. Needs to fit this structure:
#       {
#         message =>  "blafasel",
#         fileref =>  "path and filename",
#         elmtype =>  "Type of element that caused the warning, i.e. SIGNALS_ECU_VARIABLE",
#         elmname =>  "Name of the element that caused the warning",
#       }
# Returns the new warning element
####################################################################################################
sub New
{
  my  $invocant = shift;
  my  $class    = ref($invocant) || $invocant;
  my  $data     = shift;
  my  @reqKeys  = qw(message fileref elmtype elmname type);
  foreach my $key (@reqKeys)
  {
    if(!defined($data->{$key}))
    {
      $data->{$key} = "";
    }
  }
  if(!defined($data->{type}))
  {
    #Set default type
    $data->{type} = "warning";
  }
  bless $data, $class;
  return $data;
}

#Access functions
sub GetMessage {return $_[0]->{message};}
sub GetType    {return $_[0]->{type};}
sub GetFileRef {return $_[0]->{fileref};}
sub GetElmType {return $_[0]->{elmtype};}
sub GetElmName {return $_[0]->{elmname};}

1;
