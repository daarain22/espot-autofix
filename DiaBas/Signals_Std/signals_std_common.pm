####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#    __   __   ___  __
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################
#
package signals_common;
require Exporter;

use Storable;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# Global variables
####################################################################################################
my  $debug  = 0;

####################################################################################################
# Round
# Rounds a given value mathematically correct
# $_[0] Value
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
# Warn
# Creates a warning in the conf_process.log file
# $_[0] Warning string;
# Returns nothing
####################################################################################################
sub Warn
{
  my  ($text) = @_;
  conf_process::Log(">> " . signals_std_process::WhoAmI() . " warning: " . $text . "\n");
}


####################################################################################################
# CheckANSI
# Checks a given string for ANSI conformity
#
# $_[0] String
# $_[1] Pointer to result string (if result is not 1)
# $_[2] Type of check:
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
# Delta
# Returns the difference between two values
# $_[0] Value 1
# $_[1] Value 2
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
# Swap
# Swaps 2 values
# $_[0] Pointer to value 1
# $_[1] Pointer to value 2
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
# $_[0] Pointer to root element in the hash
# $_[1] Pointer to array containing the keys
# $_[2] Pointer to the variable carrying the content of the key
# $_[3] Type of content:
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
# Max
#   Returns the greater one of two values
# $_[0] Value 1
# $_[1] Value 2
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
# $_[0] Value 1
# $_[1] Value 2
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
# $_[0] Lower boundary
# $_[1] Value to be limit
# $_[2] Upper boundary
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
# $_[0] Value
# $_[1] Lower boundary
# $_[2] Upper boundary
# $_[3] Boundary selector:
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
# ReadTemplate
#     Reads the template file and returns it's content
# $_[0] Name and path of template file
####################################################################################################
sub ReadTemplate
{
  my  ($FileName) = @_;      #Name and path of template file
  return conf_process::GetFileContent(WhoAmI(), $FileName);
}

####################################################################################################
# Hex2Dez
# Checks wether the given parameter is a hexadecimal value and converts it to decimal in case it is.
# $_[0] Value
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
# $_[0] Value
# Returns the decimal representation of the value
####################################################################################################
sub Dez2Hex
{
  return "0x". uc(sprintf("%02x", $_[0]));
}

####################################################################################################
# Dez2Bin
# Converts a decimal into 32 bit binary value.
# $_[0] Value
# Returns the decimal representation of the value
####################################################################################################
sub Dez2Bin
{
    my $str = unpack("B32", pack("N", shift));
    return $str;
}

####################################################################################################
# Clean
#   Removes trailing and leading spaces and newlines
# $_[0] String to be cleaned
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
# SetDebug
# Switches the debug mode on or off
# $_[0] Debug mode: 1 for on, 0 or off
# Returns nothing
####################################################################################################
sub SetDebug
{
  $debug = $_[0];
}

####################################################################################################
# Debug
# Writes debug information into the conf_process.log file
# $_[0]   Debug information
# Returns nothing
####################################################################################################
sub Debug
{
  my  ($str)  = @_;
  if($debug == 1)
  {
    conf_process::Log("# " . drive_process::WhoAmI() . " debug: " . $str);
  }
}

####################################################################################################
# GetDate
#   Returns the actual date and time, depending on parameter
# $_[0] Option parameter:
#         1: Return Date
#         2: Return Time
#         3: Return Date + Time
####################################################################################################
sub GetDate
{
  my ($opt) =  @_;
  my @Date = localtime(time());
  my $TimeStamp;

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
# $_[0] Date or time
####################################################################################################
sub TwoDigits
{
  return "0" x (2 - length($_[0])) . $_[0];
}

####################################################################################################
# WriteBit
# Returns a given value as binary code, limited to the given length
# $_[0] Value
# $_[1] Length in Bits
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
# $_[0] String
# $_[1] Pointer to filter. This may be:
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
# IsNumeric
#   Returns whether a passed parameter is numeric or not
# $_[0] Parameter to be checked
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
# $_[0] Parameter to be checked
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

####################################################################################################
# ReconvertPredefinedEntities
#
# This routine reconverts characters to their correponding predefined XML entities, e.g.
# '&' is converted to '&amp;'
# $_[0] Pointer to variable to be converted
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
# Limit_Value
# 
# This function checks if the number passed is within the range of the datatype it is used to store 
# in the C files. If the value is out of range then the value is limited. If a "real" number is 
# passed and the datatype is in integer, then the value is truncated. No range checks are needed 
# if the datatype is real as it can hold all values.
# $_[0] Variable to be checked. This value will be updated if the value is Out of
#       Range
# $_[1] FACTOR/OFFSET/NORM with dayatypes of SINT32/SINT16/UINT8 respectively
# $_[2] comment that will be appended as a warning if any limiting or offset is returned.
# $_[3] an string that can be added to the beginning of the $comment parameter. 
#
# Returns the limited value or the original value if wothin limtis and any associated warnings.
####################################################################################################
sub Limit_Value
{
    my $value = $_[0];
    my $type = $_[1];
    my $comment = $_[2];
    my $append = $_[3]; # String to be appened in the beginning with. Can be used to indicate the Normalisation type 
    my $dataType;
    my $flag = 0; # Flag to check if the limiting is done on the values passed here. If the value is set to 1 or -1, the value is limited.
                         # A value of 2 here indicates that the factor value ($type) is changed from 0 to 1.
    
    if ($type eq "FACTOR")
    {
        $dataType = "sint32";
    }
    elsif ($type eq "OFFSET")
    {
        $dataType = "sint16";
    }
    elsif ($type eq "NORM")
    {
        $dataType = "uint8";
    }
    else
    {
        $dataType = "NULL";
    }

    if($dataType ne "real32")
    {
        #Only integer values to be truncated
        if ($value != int($value))
        {
            $$comment .= $append."The $type value is truncated for this Compu-Method as this value cannot be stored onto an integer data-type. \n";
        }
        # This operation is done outside the "if" condition because 1.0 == 1 returns true, and 1.0 should not be printed in the auto_conf.c file as it leads to a warning.
        $value = int($value); 
    }
    
    if (($type eq "FACTOR") && ($value == 0))
    {
        # The value of the factor cannot be 0!
        $value = 1;
        $flag = 2;
    }
    # The rest of the operations need not be done if the type of factor is already set to 1 above
    elsif ($dataType eq "uint32")
    {
        if ($value > signals_constants->SIG_MAXUINT32)
        {
            $value = signals_constants->SIG_MAXUINT32;
            $flag = 1;
        }
        elsif ($value < signals_constants->SIG_MINUINT32)
        {
            $value = signals_constants->SIG_MINUINT32;
            $flag = -1;
        }
        else
        {
            # Nothing to do here
        }
    }
    elsif ($dataType eq "sint32")
    {
        if ($value > signals_constants->SIG_MAXSINT32)
        {
            $value = signals_constants->SIG_MAXSINT32;
            $flag = 1;
        }
        elsif ($value < signals_constants->SIG_MINSINT32)
        {
            $value = signals_constants->SIG_MINSINT32;
            $flag = -1;
        }
        else
        {
            # Nothing to do here
        }
    }
    elsif ($dataType eq "uint16")
    {
        if ($value > signals_constants->SIG_MAXUINT16)
        {
            $value = signals_constants->SIG_MAXUINT16;
            $flag = 1;
        }
        elsif ($value < signals_constants->SIG_MINUINT16)
        {
            $value = signals_constants->SIG_MINUINT16;
            $flag = -1;
        }
        else
        {
            # Nothing to do here
        }
    }
    elsif ($dataType eq "sint16")
    {
        if ($value > signals_constants->SIG_MAXSINT16)
        {
            $value = signals_constants->SIG_MAXSINT16;
            $flag = 1;
        }
        elsif ($value < signals_constants->SIG_MINSINT16)
        {
            $value = signals_constants->SIG_MINSINT16;
            $flag = -1;
        }
        else
        {
            # Nothing to do here
        }
    }
    elsif ($dataType eq "uint8")
    {
        if ($value > signals_constants->SIG_MAXUINT8)
        {
            $value = signals_constants->SIG_MAXUINT8;
            $flag = 1;
        }
        elsif ($value < signals_constants->SIG_MINUINT8)
        {
            $value = signals_constants->SIG_MINUINT8;
            $flag = -1;
        }
        else
        {
            # Nothing to do here
        }
    }
    elsif ($dataType eq "sint8")
    {
        if ($value > signals_constants->SIG_MAXSINT8)
        {
            $value = signals_constants->SIG_MAXSINT8;
            $flag = 1;
        }
        elsif ($value < signals_constants->SIG_MINSINT8)
        {
            $value = signals_constants->SIG_MINSINT8;
            $flag = -1;
        }
        else
        {
            # Nothing to do here
        }
    }
    else
    {
        # Nothing to do here as no range checks for real values are done
    }
    
    if ($flag == 2)
    {
        $$comment .= $append."The $type value is changed to $value from 0 as a value of 0 for the $type is not supported.\n";
    }
    elsif ($flag != 0)
    {
        $$comment .= $append."The $type value is limited to $value as it could not be stored in the data-type $dataType.\n";
    }
    return $value;
}

####################################################################################################
# anonymous function
####################################################################################################
{
  1;
}
