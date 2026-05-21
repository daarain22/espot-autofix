:#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#

####################################################################################################
# Service library for Epm configuration scripts
#
####################################################################################################

package epmsrv;
require Exporter;

use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# CheckPBVarId
#   Checks whether the given config__key for a pbs dataset is valid
# parameters:	0:	pbsvar config__key
#	Returns whether the config__key is valid
#	0:	Invalid
#	1:	Valid
####################################################################################################
sub CheckPBVarId
{
	shift @_ if(ref($_[0]) eq __PACKAGE__);
	my $pbVarId = $_[0];
	if(defined($pbVarId ) and $pbVarId =~ /^Epm_Config_.*$/)
	{
		return 1;
	}
	else
	{
		return 0;
	}

}


####################################################################################################
# GetPBVarId
#   Returns the pure PBVar identifier from the conf-item
####################################################################################################
sub GetPBVarId
{
	shift @_ if(ref($_[0]) eq __PACKAGE__);
	my $pbVarId = $_[0];
	$pbVarId =~ s/Epm_Config_//;
	return $pbVarId;
}

####################################################################################################
# GetMaxStringLengthOfArray
#	For a given array of strings, this function returns the length (as a number of characters)
#	of the longest string
#	$_[0]	Array to be checked
#   Returns the length of the longest string in the array
####################################################################################################
sub GetMaxStringLengthOfArray
{
  my  (@ar) = @_;
  my  $retVal = 0;
  foreach my $loop (@ar)
  {
    $retVal = length($loop) if(length($loop) > $retVal);
  }
  return $retVal;
}

####################################################################################################
# Replace
#   Search replace with an additional option to keep the search text after being replaced.
#   This function is usefull when replacing a keyword in a template file but keeping the keyword
#   in the template for proceeding doing so.
# parameters: 0: Pointer to the text where text shall be replaced
#                      1: Text to search for
#                      2: Text to replace the search text
#                      3: Boolean option to decide whether the keyword shall be appended after replacement
#       0:  Replace keyword and done
#       1:  Replace keyword abd append afterwards
####################################################################################################
sub Replace
{
  my  ($ptsText, $sSearch, $sRepl, $bCont)  = @_;
  $sRepl .= "\n" . $sSearch if(defined($bCont) and $bCont > 0);
  $$ptsText =~ s/$sSearch/$sRepl/;
}

sub RemovePlaceholder
{
  my  ($ptsText, $sSearch)  = @_;
  $$ptsText =~ s/$sSearch//;
}


####################################################################################################
# MakeArray
#   Receives a pointer to an object and makes it an array.
# parameters: 0: Pointer to object
####################################################################################################
sub MakeArray
{
  shift if(ref($_[0]) eq "epmsrv");
  return ($_[0]) if(ref($_[0]) ne "ARRAY");
  return @{$_[0]};
}

####################################################################################################
# GetTypedefName
# Returns the correct name for a user defined datatype based on the required syntax:
#
# parameters: 0: "Base name" of the datatype
# Returns the typedef name
####################################################################################################
sub GetTypedefName
{
  my  ($caller, $name) = @_;
  if(defined($name) and $name ne "")
  {
    return $caller ."_" . $name . "_" . "t";
  }
  return undef;
}



####################################################################################################
# CheckANSI
# Checks a given string for ANSI conformity
#
# parameters: 0: String
#                      1: Pointer to result string (if result is not 1)
#                      2: Type of check:
#       NAME  : A simply check is executed if no special characters are involved
#       DEFINE: It's also checked whether "[" and "]" are in the string.
# Returns whether the string suits ANSI or not:
#   0 : Is not ANSI conform
#   1 : Is ANSI conform
####################################################################################################
sub CheckANSI
{
  my  ($str, $ptMess, $type)  = @_;

  if($str =~ /[öäüß?\/\\\"\(\)\{\}#\+\*\-\~\s]/)
  {
    $$ptMess = "One of the following characters was found in the string:\n".
              "ö ä ü ß ? \/ \\ \" \( \) \{ \} # \+ \* \- \~ \n tab or space";
    return 0;
  }
  if(uc($type) eq "DEFINE")
  {
    #Additionally check for "[" and "]"
    if($str =~ /[\[\]]/)
    {
      $$ptMess = "A string that is meant to be a #define contains \"[\" or \"[\".\n".
                "This is not allowed\n";
      return 0;
    }
  }
  #Everything is fine, clear the message string and return a positive answer.
  $$ptMess = "";
  return 1;
}


####################################################################################################
# Swap
# Swaps 2 values
# parameters: 0: Pointer to value 1
#                      1: Pointer to value 2
# Returns nothing
####################################################################################################
sub Swap
{
  my  ($ptVal1, $ptVal2)  = @_;
  my  $temp = $$ptVal1;
  $$ptVal1  = $$ptVal2;
  $$ptVal2  = $temp;
}

####################################################################################################
# IsDefined
# Checks whether a configuration element and it's content is defined.
# parameters: 0: Pointer to root element in the hash
#                      1: Pointer to array containing the keys
#                      2: Pointer to the variable carrying the content of the key
#                      3: Type of content:
#       0 : String
#       1 : Value
# Returns 1 if the element and it's content is defined, else 0
####################################################################################################
sub IsDefined
{
  my  ($root, $list, $ptRes, $type)  = @_;
  my  $loop;
  my  $default  = 0;
  my  $retVal   = 0;

  #Check if the list of keys is actually a list
  if(ref($list) ne "ARRAY")
  {
    return 0;
  }

  #Check for the tpye of result
  if(!defined($type) or $type == 0)
  {
    $default = "";
  }
  else
  {
    $default = -1;
  }
  foreach $loop (@{$list})
  {
    if(defined($root->{$loop}))
    {
      $root = $root->{$loop};
    }
    else
    {
      return $default;
    }
  }
  #Copy the content of the key to the result pointer
  if(ref($root) eq "SCALAR" or ref($root) eq "")
  {
    $$ptRes =  $root;
  }
  else
  {
    $$ptRes =  $default;
  }
  #Return a positive result
  return 1;
}

####################################################################################################
# ReadTemplate
#     Reads the template file and returns it's content
# parameters: 0: Name and path of template file
####################################################################################################
sub ReadTemplate
{
  my  ($whoAmI, $FileName) = @_;      #Name and path of template file
  return conf_process::GetFileContent($whoAmI, $FileName);
}

####################################################################################################
# Clean
#   Removes trailing and leading spaces and newlines
# parameters: 0: String to be cleaned
#   Returns the "cleaned" string
####################################################################################################
sub Clean
{
  my  ($val)  = @_;

  if(defined($val))
  {
    $val  =~ s/^\s*//;
    $val  =~ s/\s*$//;
  }
  else
  {
    $val = "";
  }
  return $val;
}

####################################################################################################
# GetDate
#   Returns the actual date and time, depending on parameter
# parameters: 0: Option parameter:
#         1: Return Date
#         2: Return Time
#         3: Return Date + Time
####################################################################################################
sub GetDate
{
  #Handle call by instance
  shift if($_[0] eq "epmsrv" or ref($_[0]) eq "epmsrv");

  my ($opt) =  @_;
  my @Date = localtime(time());
  my $TimeStamp;

  $opt = 1if(!defined($opt) or $opt < 1 or $opt > 3);

  if(($opt & 1) eq 1)
  {
    $TimeStamp =
                  ($Date[5]+1900). "-".
                  TwoDigits($Date[4]+1). "-".
                  TwoDigits($Date[3]);
  }
  if((($opt >> 1) & 1) eq 1)
  {
    $TimeStamp .= " " .
                  TwoDigits($Date[2]). ":".
                  TwoDigits($Date[1]). ":".
                  TwoDigits($Date[0]);
  }
  return $TimeStamp;
}

####################################################################################################
# TwoDigits
#   Expands a date or time to two digits, if it's single digit.
# parameters: 0: Date or time
####################################################################################################
sub TwoDigits
{
  return "0" x (2 - length($_[0])) . $_[0];
}

####################################################################################################
# WriteBit
# Returns a given value as binary code, limited to the given length
# parameters: 0: Value
#                      1: Length in Bits
# Returns a given value as binary code, limited to the given length
####################################################################################################
sub WriteBit
{
  my  ($var, $length) = @_;
  my  $loop;
  my  $retString = "";

  for ($loop = $length; $loop > 0; $loop--)
  {
    if($var & (1 << $loop-1))
    {
      $retString .= "1";
    }
    else
    {
      $retString .= "0";
    }
  }
  return $retString;
}

####################################################################################################
# CheckFilter
# Compares a passed string vs. a given filter string.
# parameters: 0: String
#                      1: Pointer to filter. This may be:
#       - Pointer to a string
#       - Pointer to hash which shall look like this:
#       {
#         filter      =>  "any regexp positive filter", #This string must be present in the content
#         negfilter   =>  "any regexp negative filter", #This string must not be present in the cnt
#       }
# Returns:
#   0:  No match
#   1:  Matches either positive filter AND/OR NOT the negative filter
#   2:  Incorrect filter type
####################################################################################################
sub CheckFilter
{
  my  ($cnt, $filter)   = @_;
  my  $retVal           = 1;
  my  $filterStr        = "";
  #First, check if it's a filter hash containing positive and negative filter or only a filter expr.
  if(defined($filter) and ref($filter) eq "HASH")
  {
    #Hash containing
    #Check the must filter
    if(defined($filter->{filter}))
    {
      $filterStr = $filter->{filter};
      if($cnt =~ /$filterStr/)
      {
        #Positive test was successfull
        $retVal = 1;
      }
      else
      {
        $retVal = 0;
      }
    }
    #Check the negative filter
    if(defined($filter->{negfilter}) and $retVal == 1)
    {
      $filterStr = $filter->{negfilter};
      if($cnt !~ /$filterStr/)
      {
        #Positive test was successfull
        $retVal = 1;
      }
      else
      {
        $retVal = 0;
      }
    }
  }
  elsif(defined($filter) and ref($filter) eq "SCALAR")
  {
    if($cnt =~ /$$filter/)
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
    $retVal = 2;
  }
  return $retVal;
}

####################################################################################################
# ReconvertPredefinedEntities
#
# This routine reconverts characters to their correponding predefined XML entities, e.g.
# '&' is converted to '&amp;'
# parameters: 0: Pointer to variable to be converted
# Returns nothing
####################################################################################################
sub ReconvertPredefinedEntities
{
  # formal parameters
  my  $textToConvert = $_[0];

  $$textToConvert =~ s{&}{&amp;}g;
  $$textToConvert =~ s{<}{&lt;}g;
  $$textToConvert =~ s{>}{&gt;}g;
  $$textToConvert =~ s{'}{&apos;}g;
  $$textToConvert =~ s{"}{&quot;}g;
}


####################################################################################################
# Mathematical service library for Epm configuration scripts
#
####################################################################################################

package epmsrv_math;
require Exporter;

use strict;
use warnings;

####################################################################################################
# Round
# Rounds a given value mathematically correct
# parameters: 0: Value
# Returns the rounded value
####################################################################################################
sub Round
{
  my  ($val)  = @_;
  #Check if the given value is numeric and can be rounded - else, the value will be returned
  #unchanged
  if(IsNumeric($val) and ($val != 0))
  {
    #The division at the front stores the sign information of the value which will be added
    #later after the absolute value is rounded to ensure the correct rounding of negative values
    $val = ($val / abs($val)) * int(abs($val) + 0.5);
  }
  return $val;
}

####################################################################################################
# Delta
# Returns the difference between two values
# parameters: 0: Value 1
#                      1: Value 2
# Returns the difference between two values
####################################################################################################
sub Delta
{
  my  ($val1, $val2)  = @_;
  if($val1 < $val2)
  {
    return $val2 - $val1;
  }
  else
  {
    return $val1 - $val2;
  }
}

####################################################################################################
# Max
#   Returns the greater one of two values
# parameters: 0: Value 1
#                      1: Value 2
####################################################################################################
sub Max
{
  if($_[0] > $_[1])
  {
    return $_[0];
  }
  else
  {
    return $_[1];
  }
}

####################################################################################################
# Min
#   Returns the smaller one of two values
# parameters: 0: Value 1
#                      1: Value 2
####################################################################################################
sub Min
{
  if($_[0] < $_[1])
  {
    return $_[0];
  }
  else
  {
    return $_[1];
  }
}

####################################################################################################
# Limit
# Limits a given value within a min and max value.
# The boundaries are included in the limitation
# parameters: 0: Lower boundary
#                      1: Value to be limit
#                      2: Upper boundary
# Returns the limited value.
####################################################################################################
sub Limit
{
  my  ($min, $val, $max)  = @_;
  if($val < $min)
  {
    return $min;
  }
  if($val > $max)
  {
    return $max;
  }
  return $val;
}

####################################################################################################
# InRange
# Tests whether a value is in a given range
#
# parameters: 0: Value
#                      1: Lower boundary
#                      2: Upper boundary
#                      3: Boundary selector:
#       0 - Include boundaries (Default)
#       1 - Exclude boundaries
# Returns:
#   -1  : Value is below range
#    0  : Value is in range
#   +1  : Value is above range
####################################################################################################
sub InRange
{
  my  ($val, $min, $max, $sel)  = @_;
  my  $lt;
  my  $gt;
  #Default handling
  $sel = 0 if(!defined($sel));

  if($sel == 1)
  {
    #Exclude boundaries
    $lt = $val . " <= " . $min;
    $gt = $val . " >= " . $max;
  }
  else
  {
    #Include boundaries
    $lt = $val . " < " . $min;
    $gt = $val . " > " . $max;
  }

  if(eval($lt))
  {
    return -1;
  }
  if(eval($gt))
  {
    return 1;
  }

  return 0;
}

####################################################################################################
# Hex2Dez
# Checks wether the given parameter is a hexadecimal value and converts it to decimal in case it is.
# parameters: 0: Value
# Returns the decimal representation of the value
####################################################################################################
sub Hex2Dez
{
  my  ($temp) = @_;
  if($temp =~ /0x/i)
  {
    #Value seems to be hexadecimal and needs to be converted
    $temp = hex("$temp");
  }
  return $temp;
}

####################################################################################################
# Dez2Hex
# Checks wether the given parameter is a hexadecimal value and converts it to decimal in case it is.
# parameters: 0: Value
# Returns the decimal representation of the value
####################################################################################################
sub Dez2Hex
{
  return "0x". uc(sprintf("%02x", $_[0]));
}

####################################################################################################
# IsNumeric
#   Returns whether a passed parameter is numeric or not
# parameters: 0: Parameter to be checked
#   Returns whether a passed parameter is numeric or not
#     0:  Parameter is not numeric
#     1:  Parameter is numeric
####################################################################################################
sub IsNumeric
{
  my  ($val)  = @_;
  if($val =~ /^[+-]?(\d)+(,|\.)?(\d)*(e[\-\+](\d)+)?$/)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# IsFloat
#   Returns whether a passed parameter is numeric or not
# parameters: 0: Parameter to be checked
#   Returns whether a passed parameter is numeric or not
#     0:  Parameter is not numeric
#     1:  Parameter is numeric
####################################################################################################
sub IsFloat
{
  my  ($val)  = @_;

  if($val =~ /,/)
  {
    return 0;
  }
  if($val =~ /^[+-]?(\d+)(\.)(\d*)$/)
  {
    if(defined($2))
    {
      if($3 eq "")
      {
        return 0;
      }
      else
      {
        return 1;
      }
    }
    else
    {
      return 0;
    }
  }
  elsif($val =~ /^[+-]?\d+$/)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}


package epmsrv_basecheck;
use strict;
use warnings;
use Data::Dumper;



####################################################################################################
# DoBaseCheck
#   The base check checks the ConfData hash against the rules in the ConfRules file and executes
#   simple checks like range check for values, regular expression checks of strings for single
#   CONF-ITEMs
# parameters: 0: Pointer to ConfData hash
#                      1: Pointer to rules hash
#                      2: Pointer to error array
####################################################################################################
sub DoBaseCheck
{
  my  ($ptConf, $ptRules, $ptErr) = @_;
  #Relying on the fact that only one CONF_TARGET is defined!
  my  @keys = keys(%$ptRules);
  my  $key = $keys[0];
  my  $confTarget = $ptRules->{$key};
  my  $bErr = 0;

  if(!defined($ptConf->{$key}))
  {
    if($confTarget->{REQUIRED})
    {
      $ptErr->AddError
      (
        {
          SHORTNAME =>  $key,
          LONGNAME  =>  $confTarget->{LONGNAME},
          VALUE     =>  "",
          MESSAGE   =>  "CONF-ITEM <" . $confTarget->{LONGNAME} . "> is required but missing",
          FILEREF   =>  "No file reference, as CONF-ITEM is missing",
        }
       );
    }
    return 0;
  }
  else
  {
    foreach my $child (@{$confTarget->{CHILDREN}})
    {
      ParseConfItem($ptConf->{$key}{$child->{SHORTNAME}}, $child, $ptErr);
    }
  }
  return 1;
}

sub ParseConfItem
{
  my  ($ptConf, $ptRule, $ptErr)  = @_;
  my  $retVal = 0;
  my  $errTmp = [];
  my  $errStrTmp  = "";

  if(!defined($ptConf))
  {
    #No CONF-ITEM at all, check for required status
    if($ptRule->{REQUIRED} == 1)
    {
      $ptErr->AddError(
                {
                  SHORTNAME =>  $ptRule->{SHORTNAME},
                  LONGNAME  =>  $ptRule->{LONGNAME},
                  VALUE     =>  "",
                  MESSAGE   =>  "CONF-ITEM is required but missing",
                  FILEREF   =>  "",
                });
    }
    else
    {
      $retVal = 1;
    }
  }
  else
  {
    #CONF-ITEM exists, check content
    if($ptRule->{CATEGORY} eq "KEYED_GROUP")
    {
      ##############################################################################################
      # Keyed group element - special treatment as multiple instances need to be detected
      ##############################################################################################
      my  $lstChildren = {};
      my  $key = $ptRule->{KEYITEM};
      my  $cnt = 0;

      #Temporarily change category to properly check the children
      $ptRule->{CATEGORY} = "GROUP";

      #1) Check the key conf-item in all children for uniqueness
      #2) Check all children for correctness
      foreach my  $child (@{$ptConf})
      {
        if(defined($child->{$key}{content}))
        {
          my  $errTmp = epmsrv_error->New();
          push @$ptErr, @{$errTmp->errors} if(!ParseConfItem($child, $ptRule, $errTmp));

          if(defined($lstChildren->{$child->{$key}{content}}))
          {
            push @{$lstChildren->{$child->{$key}{content}}}, $child->{FileRef};
            $ptErr->AddError(
                      {
                        SHORTNAME =>  $ptRule->{SHORTNAME},
                        LONGNAME  =>  $ptRule->{LONGNAME},
                        VALUE     =>  "",
                        MESSAGE   =>  "Multiple occurences of instances of " . $ptRule->{SHORTNAME}.
                                      " having the same value: " . $child->{$key}{content} .
                                      " for the key: " . $key,
                        FILEREF   =>  join("\n  ", @{$lstChildren->{$child->{$key}{content}}}),
                      });
            $retVal = 0;
          }
          else
          {
            $lstChildren->{$child->{$key}{content}} = [$child->{FileRef}];
          }
        }
        else
        {
            $ptErr->AddError(
                      {
                        SHORTNAME =>  $ptRule->{SHORTNAME},
                        LONGNAME  =>  $ptRule->{LONGNAME},
                        VALUE     =>  "",
                        MESSAGE   =>  "Element #" . $cnt . " is missing it's key item: " . $key,
                        FILEREF   =>  $child->{FileRef},
                      });
          $retVal = 0;
        }
        $cnt++;
      }
      #Restore category
      $ptRule->{CATEGORY} = "KEYED_GROUP";
    }
    elsif($ptRule->{CATEGORY} =~ /GROUP/)
    {
      $retVal = 1;
      ##############################################################################################
      # Group, check all children of the group element
      ##############################################################################################
      my  $lstErrTmp = epmsrv_error->New();  #Temporary array for fetching error messages from children
      #Temporary error hash for reporting of group element
      my  $errTmp =
      {
        SHORTNAME =>  $ptRule->{SHORTNAME},
        LONGNAME  =>  $ptRule->{LONGNAME},
        VALUE     =>  "",
        MESSAGE   =>  "At least one child element was invalid, check error messages " .
                      "below for details\n",
        FILEREF   =>  $ptConf->{FileRef},
        SUBERROR  =>  [],
      };
      foreach my $childElm (@{$ptRule->{CHILDREN}})
      {
        $retVal = 0 if(!ParseConfItem($ptConf->{$childElm->{SHORTNAME}}, $childElm, $lstErrTmp));
      }

      if($retVal == 0)
      {
        #At least one element was invalid, add error report for group element
        foreach  (@{$lstErrTmp->{errors}})
        {
          push @{$errTmp->{SUBERROR}}, $_;
        }
        $ptErr->AddError($errTmp);
      }
    }
    else
    {
      if($ptRule->{CATEGORY} !~ /ARRAY/)
      {
        ############################################################################################
        #Singulary value, call the check method only once
        ############################################################################################
        $retVal = epmsrv_basetypes::IsValid($ptRule->{CATEGORY}, $ptConf,
                                            $ptRule->{CHECKRULE}, \$errStrTmp);

        if(!$retVal)
        {
          $ptErr->AddError
          (
            {
              SHORTNAME =>  $ptRule->{SHORTNAME},
              LONGNAME  =>  $ptRule->{LONGNAME},
              VALUE     =>  $ptConf->{content},
              MESSAGE   =>  $errStrTmp,
              FILEREF   =>  $ptConf->{FileRef},
            }
          );
        }
      }
      else
      {
        ############################################################################################
        #List element, call the check method for each element
        ############################################################################################
        #Set return value to 1, as soon as one error gets detected, it'll be set to 0
        $retVal = 1;

        #Array treatment, remove "ARRAY_" prefix from category, so that recursive call works now
        #on correct category
        $ptRule->{CATEGORY} =~ s/(ARRAY_)(.*)/$2/;
        #Loop all elements
        foreach my $elm (@{$ptConf})
        {
          my  @errTmp = ();
          if(!ParseConfItem($elm, $ptRule, \@errTmp))
          {
            push @$ptErr, @errTmp;
            $retVal = 0;
          }
        }
        #Restore initial category
        $ptRule->{CATEGORY} = $1 . $ptRule->{CATEGORY};
      }
    }
  }
  return $retVal;
}


package epmsrv_basetypes;
use strict;
use warnings;
use Data::Dumper;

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
# parameters: 0: Name of rule:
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
    DEFINED   =>  \&BaseCheck,
    VALUE     =>  \&VNUM_IsValid,
    TEXT      =>  \&VTEXT_IsValid,
    SELECTION =>  \&VSEL_IsValid,
    SWITCH    =>  \&VSEL_IsValid,
    BOOL      =>  \&VB_IsValid,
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
    my  $cnt = epmsrv::Clean($self->{content});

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
    $self->{content}  = epmsrv::Clean($self->{content});
  }
  return $retVal;
}



sub VSEL_IsValid
{
  my  ($self, $rule, $ptErr)  = @_;
  my  $retVal = 0;

  if(!VTEXT_IsValid(@_))
  {
    #Add list of all possible elements to be chosen for this CONF-ITEM
    $$ptErr .=  "\nPlease choose only values from provided selection list:\n- ".
                join("\n- ", keys(%{$rule->{ENUMS}}));
  }
  else
  {
    $retVal = 1;
  }


  return $retVal;
}

####################################################################################################
# VTEXT_IsValid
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
# parameters: 0: Pointer to VT object
#   Returns:
#     0 If the element contains brackets or special characters, or trailing numbers
#     1 IF the element is valid
####################################################################################################
sub VTEXT_IsValid
{
  my  ($self, $rule, $ptErr)  = @_;
  my  $retVal           = 0;

  return 0 if(!BaseCheck($self, $ptErr));

  my  $cnt      = epmsrv::Clean($self->{content});
  #Content is valid, check if a filter exists..
  if(defined($rule->{REGEXP}))
  {
    my $filter = $rule->{REGEXP};

    if($cnt !~ /^$filter$/)
    {
      $$ptErr = "Element does not suit filter: \"" . $rule->{ERRTEXT} . "\"";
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

  return $retVal;
}

####################################################################################################
# VNUM_IsValid
#   Returns whether the content of a numerical element is valid.
#   Checks that are executed:
#   - Basecheck
#   - Check if the content is numeric
#   - Check if the content if within the specified range. (If specified)
#   - Check if the content matches a given value. (If specified)
# parameters: 0: Pointer to VI object
#                      1: Pointer to a hash containing a compare value or a range:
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
sub VNUM_IsValid
{
  my  ($self, $rule, $ptErr) = @_;
  my  $val    = 0;
  my  $retVal = 0;

  return 0 if(!BaseCheck($self, $ptErr));

  #For float values: replace "," by "." just in case that a number in german format was given
  $self->{content} =~ s/,/\./;
  my  $cnt  = epmsrv_math::Hex2Dez(epmsrv::Clean($self->{content}));

  my  $limits = undef;
  if(defined($rule->{LIMITS}))
  {
    $limits =
    {
      limlow  =>  $rule->{LIMITS}{LOWERLIMIT},
      limhigh =>  $rule->{LIMITS}{UPPERLIMIT}
    };
  }

  if(!epmsrv_math::IsNumeric($cnt) and
     !epmsrv_math::IsFloat($cnt))
  {
    $$ptErr = "Element is not a number";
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
    if(defined($limits))
    {
      #A check is requested...
      if(defined($limits->{limlow}) and defined($limits->{limhigh}))
      {
        if(epmsrv_math::InRange($val, $limits->{limlow}, $limits->{limhigh}, 0) == 0)
        {
          $retVal = 1;
        }
        else
        {
          $$ptErr = "Element is not in the requested range: [" . $limits->{limlow} . "..." .
                    $limits->{limhigh} . "]";
          $retVal = 0;
        }
      }
    }
  }

  #Content is valid - clean it, so the calling function will have the correct content
  if($retVal == 1)
  {
    $self->{content}  = epmsrv_math::Hex2Dez(epmsrv::Clean($self->{content}));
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

sub BaseCheck
{
  my($ptConf, $ptErr) = @_;

  if(!defined($ptConf) or !defined($ptConf->{content}))
  {
    $$ptErr = "Element is missing";
    return 0;
  }
  if($ptConf->{content} eq "")
  {
    $$ptErr = "Element is empty";
    return 0;
  }
  return 1;
}

#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#   __   __   ___  ___
#  /_ / /  / /__  /   /__/
# /__/ /__/ __ / /__ /  /
#
# C O R E
#
#
####################################################################################################

####################################################################################################
# Package epmsrv_codegen
# Handles everything that is code generation relevant
#   Version:  1.0
#   Date:     2012-11-28
#   Author:   DGS-EC/ESD3 Heinzelmann
#
####################################################################################################
package epmsrv_codegen;
use Data::Dumper;

my  %DEFAULTS =
(
  linewidth =>  100,
  indent    =>  4,
);


sub New
{
  my  ($ref)  = @_;
  my  $class = ref($ref) || $ref;
  my  $self = \%DEFAULTS;

  bless $self, $class;
  return $self;
}



#Access function to fetch the allowed code line length
sub CodeGen_LineWidth{return $_[0]->{linewidth};}
#Access function to fetch the indention width
sub CodeGen_Indent{return $_[0]->{indent};}

####################################################################################################
# SetCodeGenProperties
#   Stores the code generation properties.
# parameters: 0: Pointer to object which wants to store the properties
#                      1: Hash containing the properties
#       Supported keys:
#           - linewidth:  allowed code line width
#           - indent:     indentinon width
#       In case invalid values (undefined or 0) are passed, the standard settings are used
# Returns nothing
####################################################################################################
sub SetCodeGenProperties
{
  my  ($self, %data) = @_;

  #Store all passed properties
  foreach my $key (keys(%DEFAULTS))
  {
    if(defined($data{$key}) and $data{$key} > 0)
    {
      $self->{$key}  = $data{$key};
    }
    else
    {
      $self->{$key}  = $DEFAULTS{$key};
    }
  }
}

####################################################################################################
# GetCommentLine
####################################################################################################
sub GetCommentLine
{
  my  ($self, $text, $indent)  = @_;

  my  $retVal = " " x $indent . "/* " . $text .
                " " x ($self->{linewidth} - $indent - 5 - length($text)) . "*/\n";
  return $retVal;
}

####################################################################################################
# GetComment
####################################################################################################
sub GetComment
{
  my  ($self, $text, $indent)  = @_;

  my  $retVal = " " x $indent . "/" . "*" x ($self->{linewidth} - $indent - 2) . "/\n";
  foreach my $line (split("\n", $text))
  {
    $retVal .= " " x $indent . "/* " . $line . " " x ($self->{linewidth} - $indent - 5 - length($line)) . "*/\n";
  }
  $retVal .= " " x $indent . "/" . "*" x ($self->{linewidth} - $indent - 2) . "/\n";
  return $retVal;
}

sub AddIncludes
{
  my  ($self, $ptIncludes)  = @_;
  my  $retVal = $self->GetComment("Includes", 0);
  foreach my $incl (@$ptIncludes)
  {
    $retVal .= "#include \"" . $incl . "\"\n";
  }
  return $retVal . "\n\n";
}

sub InclProt_GetHeader
{
  my  ($self, $filename)  = @_;
  my  $retVal = "#ifndef " . $self->ConvertFileName2Define($filename) . "\n" .
                "#define " . $self->ConvertFileName2Define($filename) . "\n\n";
  return $retVal;
}

sub InclProt_GetFooter
{
  my  ($self, $filename)  = @_;
  return "#endif //" . $self->ConvertFileName2Define($filename) . "\n";
}

sub ConvertFileName2Define
{
  my  ($self, $filename)  = @_;
  $filename =~ s/\./_/;
  return "_" . uc($filename);
}

sub CreateHeaderFile
{
  my  ($self, $content, $filename)  =  @_;
  return $self->InclProt_GetHeader($filename) . $content . $self->InclProt_GetFooter($filename);
}

package epmsrv_confruleconv;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;
use XML::Simple;

my  $short  =  1;

sub Convert
{
  my  ($self, $in) = @_;
  my  $maxInd = 20;
  die("File " . $in . " does not exist\n") if(!-e($in));
  my  $xml    = XMLin($in);
  my  $root   = MakeArray($xml->{'SW-SYSTEMS'}{'SW-SYSTEM'}{'CONF-SPEC'}{'CONF-RULES'}{'CONF-RULE'});
  my  $ctrl = {};
  ParseCR($root, $ctrl);

  return $ctrl;
}

sub ParseCR
{
  my  ($node, $ptParent, $ind) = @_;
  my  $ret = "";
  my  $ptCurr;
  $ind = 0 if(!defined($ind));
  foreach my $cr (@{$node})
  {
    my  $req  = 0;
    my  $sn   = $cr->{'SHORT-NAME'};
    $req  = 1 if(defined($cr->{'CONF-SOURCES'}{'CONF-SOURCES-REQUIRED'}));

    #Create current element
    $ptCurr =
    {
      SHORTNAME     =>  $sn,
      CATEGORY      =>  uc($cr->{CATEGORY}),
      DESC          =>  "",
      DOC           =>  "",
      REQUIRED      =>  $req,
      LONGNAME      =>  $cr->{'LONG-NAME'},
      CHILDREN      =>  [],
      CHECKRULE     =>  {}
    };

    if($ptCurr->{CATEGORY} eq "CONF_TARGET")
    {
      $ptParent->{$ptCurr->{SHORTNAME}} = $ptCurr;
    }
    else
    {
      push @{$ptParent}, $ptCurr;
    }

    if(!$short)
    {
      #Fetch documentation
      if(defined($cr->{'DESC'}))
      {
        $ptCurr->{DESC} = $cr->{'DESC'};
      }
      if(defined($cr->{'CONF-RULE-DOC'}))
      {
        foreach my $par (@{$cr->{'CONF-RULE-DOC'}{P}})
        {
          $ptCurr->{DOC} .= $par . "\n";
        }
      }
    }

    my  $constr = $cr->{'CONF-VALUE-PROPS'}{'CONF-VALUE-CONSTRS'}{'CONF-VALUE-CONSTR'};

    my  $category = $ptCurr->{CATEGORY};
    my  $ArKey;
    if($category =~ /(ARRAY|KEYED)_(.*)/)
    {
      $ArKey = $1;
    }
    $category =~ s/(ARRAY|KEYED)_(.*)/$2/;

    if($category eq "GROUP")
    {
      if(defined($ArKey) and $ArKey eq "KEYED")
      {
        #Keyed group, add key item
        $ptCurr->{KEYITEM} = $cr->{'CONF-KEY-SPEC'}{'CONF-KEY-ITEM'}{'CONF-RULE-REF'};
      }
    }
    else
    {
      #Add checkrules
      if($category eq "SELECTION")
      {
        if(defined($constr->{'DCI-ENUM'}))
        {
          $ptCurr->{CHECKRULE}{REGEXP} = "";
          $ptCurr->{CHECKRULE}{ERRTEXT} = "";
          foreach my $enum (@{MakeArray($constr->{'DCI-ENUM'}{'DCI-ENUM-ENTRY'})})
          {
            $ptCurr->{CHECKRULE}{REGEXP} .= $enum->{VT} . "|";
            $ptCurr->{CHECKRULE}{ENUMS}{$enum->{VT}} = $enum->{DESC};
          }
          $ptCurr->{CHECKRULE}{REGEXP} =~ s/\|$//;
        }
      }
      elsif($category eq "VALUE")
      {
        #Check if a range is defined for the value
        if(
            defined($constr->{'LOWER-LIMIT'}) and
            defined($constr->{'UPPER-LIMIT'})
          )
        {
          $ptCurr->{CHECKRULE}{LIMITS}{LOWERLIMIT} = $constr->{'LOWER-LIMIT'};
          $ptCurr->{CHECKRULE}{LIMITS}{UPPERLIMIT} = $constr->{'UPPER-LIMIT'};
        }
      }
      elsif($category eq "TEXT")
      {
        if(defined($constr->{'XSD-PATTERN'}))
        {
          $ptCurr->{CHECKRULE}{REGEXP} = $constr->{'XSD-PATTERN'};
          $ptCurr->{CHECKRULE}{ERRTEXT} = "ConfRule defined expression: " . $constr->{'XSD-PATTERN'};
        }
        else
        {
          if(defined($constr->{'MAX-TEXT-LENGTH'}) or defined($constr->{'MIN-TEXT-LENGTH'}))
          {
            my  $min = 0;
            my  $max;
            $ptCurr->{CHECKRULE}{ERRTEXT} = "";

            if(defined($constr->{'MIN-TEXT-LENGTH'}))
            {
              $min = $constr->{'MIN-TEXT-LENGTH'};
              $ptCurr->{CHECKRULE}{ERRTEXT} = "Minimum length: " . $min . " characters";
            }
            else
            {
              $min = 0;
            }
            if(defined($constr->{'MAX-TEXT-LENGTH'}))
            {
              $max = "," . $constr->{'MAX-TEXT-LENGTH'};
              $ptCurr->{CHECKRULE}{ERRTEXT} .= ", " if($min > 0);
              $ptCurr->{CHECKRULE}{ERRTEXT} .= "Maximum length: " . $constr->{'MAX-TEXT-LENGTH'} . " characters";
            }
            else
            {
              $max = ",";
            }
            $ptCurr->{CHECKRULE}{REGEXP} = "^.{" . $min . $max . "}\$";
          }
        }
      }
      elsif($category eq "SWITCH")
      {
        if(defined($constr->{'DCI-ENUM'}))
        {
          $ptCurr->{CHECKRULE}{REGEXP} = "";
          $ptCurr->{CHECKRULE}{ERRTEXT} = "";
          foreach my $enum (@{MakeArray($constr->{'DCI-ENUM'}{'DCI-ENUM-ENTRY'})})
          {
            $ptCurr->{CHECKRULE}{REGEXP} .= $enum->{VT} . "|";
            $ptCurr->{CHECKRULE}{ENUMS}{$enum->{VT}} = $enum->{DESC};
          }
          $ptCurr->{CHECKRULE}{REGEXP} =~ s/\|$//;
        }
        else
        {
          #Switch without additional constraints, use std. constraints
          $ptCurr->{CHECKRULE} =
          {
            REGEXP    =>  "0|1",
            ENUMS     =>
            {
              0   =>  "FALSE",
              1   =>  "TRUE",
            }
          };
        }
      }
    }

    if(defined($cr->{'CONF-RULES'}))
    {
      $ret .= ParseCR(MakeArray($cr->{'CONF-RULES'}{'CONF-RULE'}), $ptCurr->{CHILDREN}, $ind+1);
    }

  }
  return $ret;

}



sub MakeArray
{
  if(ref($_[0]) eq "ARRAY")
  {
    return $_[0];
  }
  else
  {
    return [$_[0]];
  }
}


package epmsrv_error;
use strict;
use warnings;
use Data::Dumper;

sub New
{
  my  ($ref)  = @_;
  my  $class = ref($ref) || $ref;
  my $self =
  {
    errors  =>  [],
  };

  bless $self, $class;
  return $self;
}

sub HasErrors
{
  my  ($self) = @_;
  if(scalar(@{$self->{errors}}) > 0)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

sub AddError
{
  my  ($self, $err) = @_;
  push @{$self->{errors}}, $err;
  if(defined($err->{ABORTIMM}) and $err->{ABORTIMM} == 1)
  {
    conf_process::Exit($self->ReportError());
  }

}

#ToDo: Einrückung stimmt am ersten Element noch nicht
sub GetErrorString
{
  my ($ptErr, $ptDisplay, $indent) = @_;

  my $retVal = "";
  $retVal = "Configuration error in postbuild selectable variant: " . $ptErr->{PBVAR} . "\n" if(defined($ptErr->{PBVAR}) and $ptErr->{PBVAR} ne "");

  $retVal .=  "Faulty configuration item:\n";
  $retVal .= "  " . $ptErr->{LONGNAME} . ")\n" if(defined($ptErr->{LONGNAME}) and $ptErr->{LONGNAME} ne "");
  $retVal .=  "  Short name of conf-item: <" . $ptErr->{SHORTNAME} . ">\n\n";
  $retVal .=    "In file:\n  ". $ptDisplay  ->{FILEREF} . "\n\n" if(defined($ptDisplay->{FILEREF}));
  $retVal .=    "Error message:\n" . $ptErr->{MESSAGE} . "\n";
  $retVal .=    "Given value: " . $ptErr->{VALUE} . "\n" if($ptErr->{VALUE} ne "");

  $indent = 0 if(!defined($indent));
  my $replace = " " x $indent;
  $retVal =~ s/\n/\n$replace/g;

  if(defined($ptErr->{SUBERROR}))
  {
    foreach my $sub (@{$ptErr->{SUBERROR}})
    {
      $retVal .= GetErrorString($sub, {}, $indent + 2);
    }
  }
  if($indent == 0)
  {
    $retVal = "-" x 100 . "\n" . $retVal . "-" x 100 . "\n";
  }

  return  " " x $indent . $retVal . "\n"

}

sub ReportError
{
  my  ($self, $confTarget)  = @_;
  my  $ret = "";
  $confTarget = "unknown CONF-TARGET" unless(defined($confTarget));
  if(scalar(@{$self->{errors}}) > 0)
  {
    $ret .=  "#" x 100 . "\n";
    # $ret .=  "CONF-TARGET " . $confTarget  . " is not valid for the following ".
   #               "reason";

    $ret .=  ":\n";
    foreach my $err (@{$self->{errors}})
    {
      $ret .=  GetErrorString($err, {FILEREF => $err->{FILEREF}}) . "\n";
    }
    $ret .=  "#" x 100 . "\n";
  }
  return $ret;
}


#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#   __   __   ___  ___
#  /_ / /  / /__  /   /__/
# /__/ /__/ __ / /__ /  /
#
# C O R E
#
####################################################################################################
#
package epmsrv_reportgen;

use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# New
#   Creates a new report object
#
#   Return the created object
####################################################################################################
sub New
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                  tocdepth    =>  2,
                  module      =>  undef,
                  report      =>  "",
                  index       =>  [],
                  counter     =>  1,
                  cols        =>  [40, 60],
                  indexcount  =>  0,
                  @_
               };
    return bless $self, $class;
}

####################################################################################################
#
# Adds the title and ID of a chapter to the index
# parameters: 0: Report object
#                      1: Chapter name
#                      2: Chapter ID
# Returns nothing
####################################################################################################
sub AddChapter2Index
{
  my  ($self, $title, $id, $idx)  = @_;
  $self->{indexcount} = $self->{indexcount} + 1;
  push @{$self->{index}}, {
                            TITLE =>  $title,
                            ID    =>  $id,
                            NUMBER=>  $idx, #self->{indexcount},
                          };
}

####################################################################################################
# GetIDs
# Returns all chapter IDs in an array
# parameters: 0: Report object
#
# Returns all chapter IDs in an array
####################################################################################################
sub GetIDs
{
  my  ($self) = @_;
  my  @retAr  = ();
  foreach my $chapter (@{$self->{index}})
  {
    push @retAr, $chapter->{ID};
  }
  return @retAr;
}


####################################################################################################
# GetChapterByID
# Returns the number of a chapter by it's ID
# parameters: 0: Report object
#                      1: Chapter ID
#                      2: Command for selecting the return value
#       0 - only the chapter number is returned
#       1 - only chapter number and chapter title is returned
# Returns the number of a chapter by it's ID. Returns -1 if the ID is not known
####################################################################################################
sub GetChapterByID
{
  my  ($self, $id, $cmd)  = @_;
  my  $loop;
  foreach $loop (@{$self->{index}})
  {
    if($loop->{ID} eq $id)
    {
      if($cmd == 0)
      {
        return $loop->{NUMBER};
      }
      elsif($cmd == 1)
      {
        return $loop->{NUMBER} . ", " . $loop->{TITLE};
      }
    }
  }
  return -1;
}


####################################################################################################
# GetList
# Returns a list as a string
#   A list looks like this:
#   $list = {
#             content  =>  [
#                             element1,
#                             element2,
#                             ...
#                             elementn,
#                           ],
#             listtype  =>  "NUMBERED|UNNUMBERED",
#             bullet    =>  "a character",
#             startnum  =>  number to start with counting
#             title     =>  A title for this list
#           };
# If you choose NUMBERED as list type, you don't need to give a bullet.
# parameters: 0: Report object
#                      1: Pointer to list hash
# Returns a list as a string
####################################################################################################
sub GetList
{
  my  ($self, $list)  = @_;
  my  $retVal         = "";
  my  $count;
  my  $loop;
  my  $loop1;
  my  $number;
  my  $bullet;
  my  $temp;
  my  $max = length(scalar(@{$list->{content}}));
  my  $nobreak  = 1;
  my  $width    = 100;

  #Set width of list
  if(defined($list->{width})){ $width = $list->{width}; }
  #Set nobreak option
  if(defined($list->{nobreak})){ $nobreak = $list->{nobreak}; }
  #Set title of list
  if(defined($list->{title})){  $retVal = Underline($list->{title}); }
  #Get type of list
  if(defined($list->{listtype})){ $number = uc($list->{listtype}) eq "NUMBERED";}
  else{ $number = 0; }

  #Start counter if type NUMBERED is used
  if($number)
  {
    #Check if a starting number is given
    if(defined($list->{startnum}))
    {
      $count = $list->{startnum};
    }
    else
    {
      $count = 1;
    }
  }
  else
  {
    #UNNUMBERED is used - set the bullet
    if(defined($list->{bullet}))
    {
      $bullet = $list->{bullet};
    }
    else
    {
      $bullet = "*";
    }
  }
  #Add all list items to the llist
  foreach $loop (@{$list->{content}})
  {
    if($number)
    {
      $retVal .= " " . $count;
    }
    else
    {
      $retVal .= " " . $bullet;
    }
    if($nobreak)
    {
      if($number)
      {
        $retVal .= " " x (length($max) - length($count) + 2) . $loop . "\n";
      }
      else
      {
        $retVal .= " " x (length($max) - length($bullet) + 2) . $loop . "\n";
      }
    }
    else
    {
      $temp = LineBreak($loop, $width, 0);
      for($loop1 = 0; $loop1 <= $#{@{$temp}}; $loop1++)
      {
        if($loop1 == 0)
        {
          if($number)
          {
            $retVal .= " " x (length($max) - length($count) + 2) . $$temp[$loop1] . "\n";
          }
          else
          {
            $retVal .= " " x (length($max) - length($bullet) + 2) . $$temp[$loop1] . "\n";
          }
        }
        else
        {
          $retVal .= " " x (length($max) + 3) . $$temp[$loop1] . "\n";
        }
      }
    }
    $count ++;
  }
  $retVal .= "\n";
  return $retVal;
}



####################################################################################################
# GetPara
# Returns a paragraph as a string
#     A paragraph looks like this:
#     $para   = {
#                 content   =>  "Some content",
#                 linebreak =>  1|0,
#                 width     =>  width,
#               };
# linebreak and width are optional. If no linebreak is given, width is not necessary, also.
# The paragraph will be written as it comes in this case.
# parameters: 0: Report object
#                      1: Pointer to paragraph hash
# Returns a paragraph as a string
####################################################################################################
sub GetPara
{
  my  ($self, $para)  = @_;
  my  $retVal         = "";
  my  $temp;
  my  $loop;

  if(defined($para->{linebreak}) and $para->{linebreak} == 1)
  {
    #Linebreak option is given
    $temp = LineBreak($para->{content}, $para->{width}, 1);
    foreach $loop (@{$temp})
    {
      $retVal .= $loop . "\n";
    }
  }
  else
  {
    $retVal = $para->{content};
  }
  $retVal .= "\n";
  return $retVal;
}

####################################################################################################
# GetVerba
# Returns a verbatim paragraph as a string
#     A paragraph looks like this:
#     $para   = {
#                 content   =>  "Some content",
#               };
#
# parameters:
#	0: Report object
# 	1: Pointer to paragraph hash
# Returns a paragraph as a string
####################################################################################################
sub GetVerba
{
  my  ($self, $verba)  = @_;
  return $verba->{content};
}

####################################################################################################
# GetTable
# Returns a table as a string
# A table looks like this:
#   $table  =   {
#                 title     =>  "Some title text",
#                 colwidths =>  [col1, col2, ..., coln],
#                 content      =>  [
#                                 [col1, col2, ..., coln],] #Row 1
#                                 [col1, col2, ..., coln],] #Row 2
#                                  ...
#                                 [col1, col2, ..., coln],] #Row n
#                               ],
#                 border    =>  1|0,
#                 header    =>  [col1, col2, ..., coln]
#               }
# parameters: 0: Report object
#                      1: Pointer to table object
# Returns a table as a string
####################################################################################################
sub GetTable
{
  my  ($self, $table) = @_;
  my  $retVal         = "";
  my  $border         = $table->{border};
  my  $totalwidth     = 0;
  my  $loop;
  my  $loop1;
  my  $loop2;
  my  @row            = ();
  my  $max            = 0;
  my  $sep;
  my  $temp;
  my  @align          = ();

  #Check for the separator
  if(!defined($table->{separator}))
  {
    $sep = "|";
  }
  else
  {
    $sep = $table->{separator};
  }

  #Check for the alignment values
  if(!defined($table->{align}))
  {
    @align = split /,/, ("left," x scalar @{$table->{colwidths}});
  }
  else
  {
    @align = @{$table->{align}};
  }
  #If no nobreak option was given, set it to "0" for all colums
  if(!defined($table->{nobreak}))
  {
    foreach $loop (@{$table->{colwidths}})
    {
      push @{$table->{nobreak}}, 0;
    }
  }
  #Calculate the total width of the table
  foreach $loop (@{$table->{colwidths}})
  {
    $totalwidth = $totalwidth + $loop;
  }
  $totalwidth = $totalwidth + scalar(@{$table->{colwidths}}) + 1;

  if(defined($table->{title}))
  {
    $table->{title} = substr($table->{title}, 0, $totalwidth - 1);
    $temp = (($totalwidth - 0) - length($table->{title})) / 2;
    $retVal .= " " x ($temp) . $table->{title} . " " x ($temp);
    $retVal .= "\n";
  }

  if(!defined($table->{header}))
  {
    $retVal .= "-" x ($totalwidth) . "\n";
  }
  else
  {
    if($border){ $retVal .= "=" x ($totalwidth) . "\n";}
    if($border)
    {
      $retVal .= "|";
    }
    for ($loop1 = 0; $loop1 <= $#{$table->{colwidths}}; $loop1++)
    {
      $retVal .= Align(@{$table->{header}}[$loop1], @{$table->{colwidths}}[$loop1], $align[$loop1]).
                 "|";
    }
    $retVal =~ s/\|$//;
    if($border)
    {
      $retVal .= "|";
    }
    $retVal .= "\n" . "=" x ($totalwidth) . "\n";
  }

  foreach $loop (@{$table->{content}})
  {
    #Special treatment for a horicontal line, identified by only one cell in that row, containing
    #<hr>
    if(scalar(@{$loop}) == 1 and ${$loop}[0] eq "<hr>")
    {
      $retVal .= "-" x $totalwidth . "\n";
    }
    else
    {
      for ($loop1 = 0; $loop1 <= $#{$table->{colwidths}}; $loop1++)
      {
        $row[$loop1] = LineBreak(@{$loop}[$loop1], @{$table->{colwidths}}[$loop1], @{$table->{nobreak}}[$loop1]);
      }
      #Calculate longest row...
      $max = 0;
      foreach $loop1 (@row)
      {
        if($max < scalar @{$loop1})
        {
          $max = scalar @{$loop1};
        }
      }
      for ($loop1 = 0; $loop1 < $max; $loop1++)
      {
        if($border)
        {
          $retVal .= "|";
        }
        for ($loop2 = 0; $loop2 <= $#{$table->{colwidths}}; $loop2++)
        {
          if(defined($row[$loop2][$loop1]))
          {

  #          $retVal .= $row[$loop2][$loop1] . " " x ((@{$table->{colwidths}}[$loop2]) - length($row[$loop2][$loop1]));
            $retVal .= Align($row[$loop2][$loop1], @{$table->{colwidths}}[$loop2], $align[$loop2]);
          }
          else
          {
            $retVal .= " " x(@{$table->{colwidths}}[$loop2]);
          }
          if($loop2 < $#{$table->{colwidths}})
          {
            if($border)
            {
              $retVal .= "|";
            }
            else
            {
              if($loop1 == 0)
              {
                $retVal .= $sep;
              }
              else
              {
                $retVal .= " ";
              }
            }
          }
        }
        if($border)
        {
          $retVal .= "|";
        }
        $retVal .= "\n";
      }
      if($border)
      {
        $retVal .= "-" x ($totalwidth) . "\n";
      }
    }
  }
  $retVal .= "\n";
  return $retVal;
}


####################################################################################################
# AddChapters
#   Adds an array of chapters to the report
# parameters: 0: Report object
#                      1: Pointer to array of chapters
#   Returns nothing
####################################################################################################
sub AddChapters
{
  my  ($self, $ptChapters)  = @_;
  my  $loop;
  foreach $loop (@{$ptChapters})
  {
    $self->AddChapter($loop);
  }
}


####################################################################################################
# AddChapter
#   Adds a chapter to the report string.
#   A chapter look like this:
#   $chapter  = {
#                 title   =>  "Titlestring",
#                 cols    =>  [width1, width2],
#                 desc    =>  [desc1, desc2, desc3, ...],
#                 content =>  [cont1, cont2, cont3, ...],
#               };
# parameters: 0: Report object
#                      1: Pointer to chapter hash
#   Returns 0 if everything went fine, else 1
####################################################################################################
sub AddChapter
{
  my  ($self, $ptChap)  = @_;
  push @{$self->{chapters}}, $self->GetChapter($ptChap);
  #Add the chapter title to the index
  $self->{counter}++;
  return 0;
}

sub GetChapter
{
  my  ($self, $ptChap, $ptNest)  = @_;
  my  $string = "";
  my  $loop;
  my  $col1;
  my  $col2;
  my  $Content_ar;
  my  $subIdx = 1;
  my  $subChap  = 0;
  $ptNest = [$self->{counter}] if(!defined($ptNest));
  my  $idx = join(".", @{$ptNest});



  if(!defined($ptChap->{title}) or !defined($ptChap->{content}))
  {
    return 1;
  }
  #Register chapter at TOC
  $self->AddChapter2Index($ptChap->{title}, $ptChap->{id}, $idx) unless(scalar(@$ptNest) > $self->{tocdepth});
  #Build chapter content, start with the title
  $string = Underline($idx . ") " . $ptChap->{title});
  #Add the content of the chapter

  foreach $loop (@{$ptChap->{content}})
  {
    if(uc($loop->{type}) eq "CHAPTER")
    {
      #Check if this is the first subchapter, if yes, build the sub index
      if($subChap == 0)
      {
        push @{$ptNest}, 0;
        $subChap = 1;
      }
      #Increment the sub index, call the generation of the subchapter
      ${$ptNest}[-1]++;
      $string .= $self->GetChapter($loop, $ptNest);
    }
    if(uc($loop->{type}) eq "TABLE")
    {
      $string .= $self->GetTable($loop);
    }
    elsif(uc($loop->{type}) eq "PARA")
    {
      $string .= $self->GetPara($loop);
    }
    elsif(uc($loop->{type}) eq "VERBA")
    {
      $string .= $self->GetVerba($loop);
    }
    elsif(uc($loop->{type}) eq "LIST")
    {
      $string .= $self->GetList($loop);
    }
    $string .= "\n";
  }
  #Add a final newline to separate the chapters...
  $string .= "\n\n";
  #In case sub chaptes have been created, the number of levels on the index counter needs to be
  #decremented again as now a new chapter will begin
  pop @$ptNest unless($subChap == 0);

  return $string;
}



####################################################################################################
# GetReport
#   Returns the report string
# parameters: 0: Report object
#   Returns the report string
####################################################################################################
sub GetReport
{
  my  ($self) = @_;
  my  $menu   = "";
  my  $loop;
  my  $counter  = 1;


  $self->{report} = Underline($self->{module} . " configuration report, run \@ " . $self->{date}) .
                    "\n";
  foreach $loop (@{$self->{index}})
  {
    my  $title = $loop->{TITLE};
    #hmn2fe
    #Removal of finding number - possibly temporary, only. Don't know if the findings number shall
    #remain
    $title =~ s/\(([0-9]).*\)$//;
    #hmn2fe
    my  @lst =  split(/\./, $loop->{NUMBER});
    my  $indent = scalar(@lst) - 1;
    $self->{report} .=  "  " . " " x $indent . $loop->{NUMBER} . ") " . $title . "\n";
  }
  $self->{report} .=  "\n\n";
  #Add all chapters
  foreach $loop (@{$self->{chapters}})
  {
    $self->{report} .= $loop;
  }

  #Replace all references
  foreach my $id ($self->GetIDs())
  {
    my  $ref0 = $self->GetChapterByID($id, 0);
    my  $ref1 = $self->GetChapterByID($id, 1);
    $self->{report} =~ s/####ref:$id####/$ref0/g;
    $self->{report} =~ s/####ref_title:$id####/$ref1/g;
  }
  return $self->{report};
}

####################################################################################################
# LineBreak
#   Breaks text into several rows if it's length exceed a given amount
# parameters: 0: Content
#                      1: Length of text
#                      2: NoBreak option - if "0", then too long lines won't be broken at all
#   LineBreak
####################################################################################################
sub LineBreak
{
  my  ($string, $length, $nobreak)  = @_;
  my  $loop;
  my  $newcontent = "";
  my  @output = ();
  my  @content;
  my  $row    = 0;
  my  $temp;
  if(defined($string) and $string ne"")
  {
    #Split all content into an array - separator is a blank
    @content = split / /, $string;

    #init first row
    $output[$row] = "";

    #loop through the content
    foreach $loop (@content)
    {
      #If the word itself is longer than a column, than put it into a separate line
      if(length($loop) > $length)
      {
        if($nobreak)
        {
          #Length of the line is longer than allowed, but nobreak is actived, so add the whole line
          #nevertheless
          $output[$row] = $loop;
          next;
        }
        else
        {
          #Line is too long, break it into small pieces
          while(length($loop) > 0)
          {
            $row++;
            if(length($loop) >= $length)
            {
              $output[$row] = substr($loop, 0, $length);
              $loop = substr($loop, $length, length($loop) - $length);
            }
            else
            {
              $output[$row] = $loop;
              $loop = "";
            }
          }
        }
      }
      else
      {
        #If the line plus the word exceeds the width, than start a new line
        if(length($output[$row]) + length($loop) >= $length)
        {
          $row++;
          $output[$row] = "";
        }
        #Add word to line.
        $output[$row] .= $loop . " " ;
      }
    }
    #Join the array into one string again then split it again. This is done to separate all
    #newlines into single lines in the array
    $temp = join "\n", @output;
    @output = split /\n/, $temp;
    return \@output;
  }
  else
  {
    return [];
  }
}

####################################################################################################
# AdjLen
#   Adds characters to adjust the length of a string. The characters can be added at the end
#   or the beginning or to both sides of the string
# parameters: 0: String that shall be extended
#                      1: Length that the string shalle be extended to
#                      2: Character that will be filled in
#                      3: Direction:
#                   -1: Extension before the string
#                    0: Extension at both ends of the string
#                   +1: Extension after the string
####################################################################################################
sub AdjLen
{
  my  ($string, $length, $char, $dir) = @_;
  my  $temp;
  my  $retval;

  if(length($string) >= $length)
  {
    $retval = $string;
  }
  else
  {
    if($dir == -1)
    {
      #Extend before the string
      $retval = $char x ($length - length($string)) . $string;
    }
    elsif($dir == +1)
    {
      #Extend after the string
      $retval = $string . $char x ($length - length($string));
    }
    else
    {
      #Extend at both ends
      $temp = ($length - length($string)) / 2;
      $retval = $char x $temp . $string . $char x($length - length($string) - $temp);
    }
  }
  return $retval;
}

####################################################################################################
# Align
# Aligns a given string
# parameters: 0: String to be aligned
#                      1: Length
#                      2: Alignment method:
#       "left"
#       "center"
#       "right"
# Returns the aligned string
####################################################################################################
sub Align
{
  my  ($string, $length, $align)  = @_;
  my  $retVal = "";
  my  $fill   = $length - length($string);

  if(!defined($align))
  {
    $align = 'left';
  }

  if($align eq "center")
  {
    $retVal = " " x ($fill / 2) . $string . " " x ($fill / 2);
  }
  elsif($align eq "right")
  {
    $retVal = " " x ($fill) . $string;
  }
  else
  {
    #Do nothing
    $retVal = $string . " "x ($fill);
  }
  if(length($retVal) < $length)
  {
    $retVal .= " " x ($length - length($retVal));
  }
  return $retVal;
}

####################################################################################################
# Underline
#   Creates line underneath an string.
####################################################################################################
sub Underline
{
  my  $org    = $_[0];
  $org =~ /[^\s]/;
  return $org . "\n" . " " x (length($`) ) . "-" x (length($') + 1) . "\n";
}

####################################################################################################
# anonymous function
####################################################################################################
{
  1;
}
