package signals_conf_basetypes;
####################################################################################################
# MapBoolean
#   Maps any boolean value to an integer value 0/1
# $_[0] Boolean value
#   Returns the integer value 0/1 that belongs to yes/no/true/false..
####################################################################################################
sub MapBoolean
{
  my  ($value)  = @_;
  my  $mapBool2Val =  {
                        FALSE =>  0,
                        TRUE  =>  1,
                        NO    =>  0,
                        YES   =>  1,
                        0     =>  0,
                        1     =>  1,
                      };
  return $mapBool2Val->{uc($value)};
}


####################################################################################################
# IsValid
# Checks a given content value in a hash for validity.
# Executed checks:
#   All sub functions XX_IsValid check for existance of the content. This is done everywhere, so
#   will not be mentioned in the function description below. It'll simply be called "basecheck"
#   All function will clean the content from leading and trailing whitespaces, if the content is
#   valid. If the content is invalid, no changes will be done.
# $_[0] Name of rule:
#       V ,VT ,VI ,VB ,VL ,VF ,VC
# Returns whether the content is valid:
#   0:  Invalid
#   1:  Valid
####################################################################################################
sub IsValid
{
  my  $rule = shift;    #Pop rule from parameter list
  my  $basetypes =
  {
    V   => \&V_IsValid,
    VT  => \&VT_IsValid,
    VI  => \&VI_IsValid,
    VB  => \&VB_IsValid,
    VL  => \&VL_IsValid,
    VF  => \&VF_IsValid,
    VC  => \&VC_IsValid,
  };

  if(defined($basetypes->{$rule}))
  {
    #Call the rule according check function and pass all arguments except the rule
    return &{$basetypes->{$rule}}(@_);
  }
  else
  {
    #Invalid rule was passed...
    return 0;
  }
}

####################################################################################################
# V_IsValid
#   Returns whether the content of an V element is valid.
#   Checks that are executed:
#   - Basecheck
#
#   That means, that all content is allowed.
# $_[0] Pointer to V object
#   Returns:
#     0 If the element contains brackets or special characters, or trailing numbers
#     1 IF the element is valid
####################################################################################################
sub V_IsValid
{
  my  ($self, $filter) = @_;
  if(defined($self->{content}) and $self->{content} ne "")
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# VT_IsValid
#   Returns whether the content of an VT element is valid.
#   Checks that are executed:
#   - Basecheck
#   - Data dictionary check. Not allowed are:
#     - parenthesises
#     - square brackets
#     - curly braces
#     - special characters
#     - mathematical operators
#     - leading numbers
#
# $_[0] Pointer to VT object
#   Returns:
#     0 If the element contains brackets or special characters, or trailing numbers
#     1 IF the element is valid
####################################################################################################
sub VT_IsValid
{
  my  ($self, $filter)  = @_;
  my  $retVal           = 0;
  if(defined($self->{content}) and $self->{content} ne "")
  {
    my  $chars    = GetDataDictionary();
    my  $cnt      = signals_common::Clean($self->{content});
    my  $filter1  = $chars->{Klammern} . "|" .
                    $chars->{Sonderzeichen2} . "|" .
                    $chars->{MathOperatoren};
    my  $filter2  = $chars->{Zahlen};

    if($cnt =~ /^[^+-]$filter1/ or $cnt =~ /^$filter2/)
    {
      $retVal = 0;
    }
    else
    {
      #Content is valid, check if a filter exists..
      if(defined($filter))
      {
        if($cnt !~ /$filter/)
        {
          $retVal = 0;
        }
        else
        {
          $retVal = 1;
        }
      }
      else
      {
        $retVal = 1;
      }
    }
  }
  else
  {
    $retVal = 0;
  }
  return $retVal;
}

####################################################################################################
# VI_IsValid
#   Returns whether the content of an VT element is valid.
#   Checks that are executed:
#   - Basecheck
#   - Check if the content is numeric
#   - Check if the content if within the specified range. (If specified)
#   - Check if the content matches a given value. (If specified)
# $_[0] Pointer to VI object
# $_[1] Pointer to a hash containing a compare value or a range:
#       Option compare value:
#       {
#         cmpval  =>  Any compare value
#       }
#       Option range check:
#       {
#         limlow  =>  lower limit,
#         limhigh =>  upperlim,
#       }
#       The range check will be executed like this: limlow <= value <= limhigh
#
#
#       This parameter is optional, if not passed, no check will be executed except that the
#       content is a real value
#
#   Returns:
#     0  If the element is no value or the value is out of the demanded range
#     1  IF the element is valid
####################################################################################################
sub VI_IsValid
{
  my  ($self, $demand) = @_;
  my  $val    = 0;
  my  $retVal = 0;

  if(defined($self->{content}))
  {
    my  $chars        = GetDataDictionary();
    my  $cnt          = signals_common::Hex2Dez(signals_common::Clean($self->{content}));

    if(!signals_common::IsNumeric($cnt))
    {
      $retVal = 0;
    }
    else
    {
      #Decimal value
      $val = $cnt;
      $retVal = 1;
    }
    #Valid value - execute range check
    if($retVal == 1)
    {
      if(defined($demand))
      {
        #A check is requested...
        if(defined($demand->{cmpval}))
        {
          #Compare check
          if($val == $demand->{cmpval})
          {
            $retVal = 1;
          }
        }
        elsif(defined($demand->{limlow}) and defined($demand->{limhigh}))
        {
          if(signals_common::InRange($val, $demand->{limlow}, $demand->{limhigh}, 0) == 0)
          {
            $retVal = 1;
          }
          else
          {
            $retVal = 0;
          }
        }
      }
    }
  }
  #Content is valid - clean it, so the calling function will have the correct content
  if($retVal == 1)
  {
    $self->{content}  = signals_common::Hex2Dez(signals_common::Clean($self->{content}));
  }
  return $retVal;
}


####################################################################################################
# VB_IsValid
# Checks whether the content of a VB element is valid
#   Checks that are executed:
#   - Basecheck
#   - Check if the content is one of the allowed boolean values:
#     - TRUE
#     - FALSE
#     - YES
#     - NO
#     - 0
#     - 1
#
# $_[0] Pointer to VB object
# Returns:
#   1:  Element is valid
#   0:  Element is not valid
####################################################################################################
sub VB_IsValid
{
  my  ($self) = @_;
  my  $retVal = 0;
  if(defined($self->{content}))
  {
    #Content is present...
    my  $cnt = signals_common::Clean($self->{content});

    if(defined(MapBoolean($cnt)))
    {
      #Content is valid
      $retVal = 1;
    }
    else
    {
      #Invalid content
      $retVal = 0;
    }
  }
  else
  {
    #Invalid content
    $retVal = 0;
  }
  if($retVal == 1)
  {
    #Content valid - clean it
    $self->{content}  = signals_common::Clean($self->{content});
  }
  return $retVal;
}


####################################################################################################
# VL_IsValid
#   Returns whether the content of an VT element is valid.
#   Checks that are executed:
#   - Basecheck
#   - Check if the content complies to the allowed logical values, which are:
#     - AND
#     - OR
# $_[0] Pointer to VT object
#   Returns:
#     0 If the element contains not allowed content
#     1 IF the element is valid
####################################################################################################
sub VL_IsValid
{
  my  ($self, $filter)  = @_;
  my  $retVal           = 0;
  if(defined($self->{content}) and $self->{content} ne "")
  {
    my  $cnt      = signals_common::Clean($self->{content});
    my  $allowed  = {
                      AND   =>  "",
                      OR    =>  "",
                    };

    if(defined($allowed->{$cnt}))
    {
      $retVal = 1;
    }
    else
    {
      $retVal = 0;
    }
  }
  else
  {
    $retVal = 0;
  }
  if($retVal == 1)
  {
    $self->{content} = signals_common::Clean($self->{content});
  }
  return $retVal;
}


####################################################################################################
# VF_IsValid
#   Returns whether the content of an VT element is valid.
#   Checks that are executed:
#   - Basecheck
#   - Check if the value is a number and a valid float value
#   - Check if the content if within the specified range. (If specified)
#   - Check if the content matches a given value. (If specified)
#
# $_[0] Pointer to VF object
# $_[1] Pointer to a hash containing a compare value or a range:
#       Option compare value:
#       {
#         cmpval  =>  Any compare value
#       }
#       Option range check:
#       {
#         limlow  =>  lower limit,
#         limhigh =>  upperlim,
#       }
#       The range check will be executed like this: limlow <= value <= limhigh
#
#
#       This parameter is optional, if not passed, no check will be executed except that the
#       content is a real value
#
#   Returns:
#     1 If the element is valid
#     0 If the element is invalid
####################################################################################################
sub VF_IsValid
{
  my  ($self, $demand) = @_;
  my  $val    = 0;
  my  $retVal = 0;

  if(defined($self->{content}))
  {
    #Convert a comma to a dot...
    $self->{content} =~ s/,/\./;
    my  $cnt      = $self->{content};

    if(!signals_common::IsFloat($cnt))
    {
      $retVal = 0;
    }
    else
    {
      if($cnt =~ /,/)
      {
        $retVal = 0;
      }
      else
      {
        #Decimal value
        $val = $cnt;
        $retVal = 1;
      }
    }
    #Valid value - execute range check
    if($retVal == 1)
    {
      if(defined($demand))
      {
        #A check is requested...
        if(defined($demand->{cmpval}))
        {
          #Compare check
          if($val == $demand->{cmpval})
          {
            $retVal = 1;
          }
        }
        elsif(defined($demand->{limlow}) and defined($demand->{limhigh}))
        {
          if(signals_common::InRange($val, $demand->{limlow}, $demand->{limhigh}, 0) == 0)
          {
            $retVal = 1;
          }
          else
          {
            $retVal = 0;
          }
        }
      }
    }
  }
  return $retVal;
}

####################################################################################################
# VC_IsValid
#   Returns whether the content of an VT element is valid.
#   Checks that are executed:
#   - Basecheck
#   - Check if the content complies to C-Code rules. That means, that it must not contain:
#     - No special characters
#     - No leading numbers
#
# $_[0] Pointer to VC object
# $_[1] Pointer to filter hash. Content of the hash:
#       {
#         filter      =>  "any regexp positive filter", #This string must be present in the content
#         negfilter   =>  "any regexp negative filter", #This string must not be present in the cnt
#       }
#   Returns:
#     0 If the element contains not allowed content
#     1 IF the element is valid
####################################################################################################
sub VC_IsValid
{
  my  ($self, $filter) = @_;
  my  $retVal   = 0;

  if(defined($self->{content}) and $self->{content} ne "")
  {
    my  $cnt      = signals_common::Clean($self->{content});
    my  $chars    = GetDataDictionary();
    my  $filtervc = "^" . $chars->{Buchstaben} . "+(" . $chars->{Zahlen} .
                    "|" . $chars->{Sonderzeichen1} . ")*\$";
    my  $filterUser = "";

    if($cnt =~ /$filtervc/)
    {
      #Base check was successful, now see if a user defined check is passed
      if(signals_common::CheckFilter($cnt, $filter) != 0)
      {
        $retVal = 1;
      }
      else
      {
        $retVal = 0;
      }
    }
    else
    {
      $retVal = 0;
    }
  }
  else
  {
    $retVal = 0;
  }
  if($retVal == 1)
  {
    #Content is valid, clean it...
    $self->{content}  = signals_common::Hex2Dez(signals_common::Clean($self->{content}));
  }
  return $retVal;
}


####################################################################################################
# GetDataDictionary
# Returns the pointer to a hash that contains the data dictionary for checking contents.
#
# Returns the pointer to a hash that contains the data dictionary for checking contents.
####################################################################################################
sub GetDataDictionary
{
  return  {
            Kleinbuchstaben =>  '[a-z]',
            Grossbuchstaben =>  '[A-Z]',
            Buchstaben      =>  '[a-zA-Z]',
            Zahlen          =>  '[0-9]',
            Sonderzeichen1  =>  '[_]',
            Sonderzeichen2  =>  '[\'\"\?\-,;\.: ]',
            MathOperatoren  =>  '[\+\-\*\/]',
            Klammern        =>  '[\(\)\[\]\{\}]',
          };
}



{
  1;
}
