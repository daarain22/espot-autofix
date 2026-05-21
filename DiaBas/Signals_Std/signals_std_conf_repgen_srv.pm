package signals_std_conf_repgen_srv;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;
use Text::Wrap;




my  $DEBUG      = 0;
my  $NAME       = "Conf Report Generator";
my  $SHORTNAME  = "CRG";
my  $VERSION    = "0.3.0";
my  $DATE       = "2011-06-20";

sub SetDebug
{
  $DEBUG = $_[0];
}

sub GetDebug
{
  return $DEBUG;
}
sub ConvertColWidthsText
{
  my  ($ptColWidth, $textWidth) = @_;
  my  $loop;
  my  $sum = 0;
  for($loop = 0; $loop <  scalar(@{$ptColWidth}) - 1; $loop++)
  {
    @$ptColWidth[$loop] = int((($textWidth * @$ptColWidth[$loop]) / 100) + 0.5);
    $sum += @$ptColWidth[$loop];
  }
  #Convert the last one manually, as here's the chance to correct rounding errors
  @$ptColWidth[$loop] = $textWidth - $sum;
  $sum += @$ptColWidth[$loop];
}


##########################################################################################
# CheckColWidth
#   Checks if the column width array is fine
# $_[0] Pointer to colwidth array
#   Returns 0 if it's fine, else 1
##########################################################################################
sub CheckColWidth
{
  my  ($colWidths)  = @_;
  my  $colWidthSum    = 0;
  my  $colWidthError  = 0;

  #Check if the values given by the user are fine...
  #I.e. they all must be given in percent and the total sum must not exceed 100%
  foreach my $loop (@{$colWidths})
  {
    if($loop !~ /%/)
    {
      #One of the values isn't given as percentage -> error
      $colWidthError = 1;
      last;
    }
    else
    {
      #Remove "%"
      $loop =~ s/%//;
      #Summarize the percents to check whether they exceed 100%
      $colWidthSum += $loop;
      if($colWidthSum > 100)
      {
        Warning("Sum of column widths exceeds 100%");
        #100% exceeded -> error
        $colWidthError = 1;
        last;
      }
    }
  }
  #Final check - is the sum less than 100%??
  if($colWidthSum < 100)
  {
    Warning("Sum of column widths is less than 100%");
    $colWidthError = 1;
  }
  return $colWidthError;
}

####################################################################################################
# CountNumCol
# Checks the total number of columns in a table
# $_[0] Pointer to a table hash
# Returns the total number of columns in a table
####################################################################################################
sub CountNumCol
{
  my  ($table)  = @_;
  my  $numCol   = -1;
  my  $temp;
  my  $loopTR;
  my  $loopTD;
  my  $rowCount = 0;
  my  $delete   = -1;

  foreach $loopTR (@{$table->{contents}})
  {
    if(defined($loopTR->{type}) and $loopTR->{type} eq "TR")
    {
      $temp = 0;
      foreach $loopTD (@{$loopTR->{contents}})
      {
        if(defined($loopTD->{type}))
        {
          if($loopTD->{type} eq "TD")
          {
            $temp++
          }
          else
          {
            #Delete header rows that are not at the beginning of the table
            if($loopTD->{type} eq "TH" and $rowCount > 0)
            {
              $delete = $rowCount;
              last;
            }
            else
            {
              $temp++
            }
          }
        }
      }
      #Check if one TR was marked to be deleted
      if($delete != -1)
      {
        splice @{$table->{contents}}, $rowCount, 1;
        $delete = -1;
      }

      if($numCol == -1)
      {
        $numCol = $temp;
      }
      else
      {
        if($temp > $numCol)
        {
          Warning("Number of columns differ!!");
          $numCol = $temp;
        }
      }
    }
    $rowCount++;
  }
  return $numCol
}

##########################################################################################
# CopyArray
#   Copies an array from a source to a destination address;
# $_[0] Pointer to source array
# $_[1] Pointer to destination array
# Returns 0 if the copy action was successful, else 1
##########################################################################################
sub CopyArray
{
  my  ($ptSrc, $ptDest) = @_;

  if(ref($ptSrc) eq "ARRAY" and ref($ptDest) eq "ARRAY")
  {
    #First, empty the destination array
    splice @{$ptDest}, 0, scalar(@{$ptDest});
    foreach  (@{$ptSrc})
    {
      push @{$ptDest}, $_;
    }
    return 0;
  }
  else
  {
    return 1;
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
sub TwoDigits{ return "0" x (2 - length($_[0])) . $_[0]; }

####################################################################################################
# WrapIt
#   Breaks text into several rows if it's length exceed a given amount
# $_[0] Unwrapped content
# $_[1] Pointer to where the wrapped string will be copied
# $_[2] Length of text
# $_[3] First indent sample
# $_[4] Subsequent indent sample
# $_[5] Wraptype
#   Returns an array of lines
####################################################################################################
sub WrapIt
{
  my  ($string, $ptRetVal, $width, $indentSample, $indentSampleSeq, $wrapType) = @_;
  my  $retVal     = 0;
  my  $tempString = "";

  #Check all optional parameters
  $indentSample     = conf_report_gen::GetDefaultIndentSample() if(!defined($indentSample) or $indentSample eq "");
  $indentSampleSeq  = conf_report_gen::GetDefaultIndentSample() if(!defined($indentSampleSeq) or $indentSampleSeq eq "");
  $wrapType         = conf_report_gen::GetDefaultWrapType()     if(!defined($wrapType) or $wrapType eq "");

  #Correct the width
  $width = $width - length($indentSample) - length($indentSampleSeq);

  #Set Text::Wrap setting
  $Text::Wrap::columns  = $width;
  $Text::Wrap::huge     = $wrapType;

  #Fetch the wrapped string
  if($string =~ /^ +$/ and (length($string) < $width))
  {
    #String is empty except some spaces, no need to wrapt
    $tempString = $string;
  }
  else
  {
    $tempString = wrap($indentSample, $indentSampleSeq, $string);
  }
  #Check if the line widths still matches
  {
    my  @temp = split(/\s/, $tempString);
    $retVal = $width;
    foreach my $line (@temp)
    {
      $retVal = length($line) if(length($line) > $retVal);
    }
  }
  if(ref($ptRetVal) eq "ARRAY")
  {
    #Reference is of type array, split the string into an array of lines
    @{$ptRetVal} = split(/\n/, $tempString);
  }
  elsif(ref($ptRetVal) eq "SCALAR")
  {
    #Reference is of type scalar -> return the string
    $$ptRetVal = $tempString;
  }
  else
  {
    #Any other type, return an error message
    $retVal = -1;
  }
  return $retVal;
}

####################################################################################################
# AdjLen
#   Adds characters to adjust the length of a string. The characters can be added at the end
#   or the beginning or to both sides of the string
# $_[0] String that shall be extended
# $_[1] Length that the string shalle be extended to
# $_[2] Character that will be filled in
# $_[3] Direction:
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
# $_[0] String to be aligned
# $_[1] Length
# $_[2] Alignment method:
#       "left"
#       "center"
#       "right"
# Returns the aligned string
####################################################################################################
sub Align
{
  my  ($string, $length, $align, $display)  = @_;
  my  $retVal = "";
  my  $fill   = $length - length($string);
  my  $fillStr = " ";

  $align    = 'left'  unless(defined($align) and $align =~ /(left)|(center)|(right)/);
  $display  = "float" unless(defined($display) and $display =~ /(block)|(float)/);

  if($align eq "center")
  {
    $retVal = $fillStr x ($fill / 2) . $string;
    if($display eq "block")
    {
      $retVal .= $fillStr x ($fill / 2);
    }
  }
  elsif($align eq "right")
  {
    $retVal = $fillStr x ($fill) . $string;
  }
  else
  {
    #left align
    if($display eq "block")
    {
      #Add spaces
      $retVal = $string . $fillStr x ($fill);
    }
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
  my  ($org)  = $_[0];

  $org =~ /[^\s]/;
  return $org . "\n" . " " x (length($`) ) . "-" x (length($') + 1) . "\n";
}

####################################################################################################
# Debug
# Displays Debuging messages (only if in debug mode)
# $_[0] Debuging message
# Returns nothing
####################################################################################################
sub Debug
{
  my  ($Debug) = @_;
  if($DEBUG != 0)
  {
    Out($SHORTNAME . " Debug: " . $Debug . "\n");
  }
}

####################################################################################################
# Warning
# Displays warning messages
# $_[0] Warning message
# Returns nothing
####################################################################################################
sub Warning
{
  my  ($Warning) = @_;
  Out($NAME . " Warning: " . $Warning . "\n");
}

####################################################################################################
# Error
# Displays error messages and exists
# $_[0] Error message
# Returns nothing
####################################################################################################
sub Error
{
  my  ($Error) = @_;
  #Out($NAME . " Error: " . $Error . "\n");
  conf_process::Log($NAME . " Error: " . $Error . "\n");
#  exit(0);
}

####################################################################################################
# Out
# Displays a message
# $_[0] message
#
# Returne nothing
####################################################################################################
sub Out
{
  my  ($Message)  = @_;
  print STDOUT  $Message;
}

####################################################################################################
# Join
#   Joins two string with a maximum number of newlines between them
# $_[0] String1
# $_[1] String2
# $_[2] Number of newlines
# Returns the joined string
####################################################################################################
sub Join
{
  my  ($str1, $str2, $spacing) = @_;
  my  $post = "\n" x $spacing->{post};
  my  $pre  = "\n" x $spacing->{pre};

  #Remove trailing newlines of string 1
  $str1 =~ s/\n*$/\n/;
  #Remove leading newlines of string 1
  $str2 =~ s/^\n*//;
  #Remove trailing newlines of string 1
  $str2 =~ s/\n*$/\n/;
  #Build the new string with the correct number of newlines before and after the new element
  return $str1 . $pre . $str2 . $post;
}

####################################################################################################
# TheAnswer
# Don't forget the fun factor!!
#
# Don't forget the fun factor!!
####################################################################################################
sub TheAnswer
{
my $answer=<<EOTA;



                                                     `   `  `  `  `  `  `
                                                                                                 `
                                                    `   `  `  `  ` ..........`      `    `    `
                                                               .??????????????+..
                                                         `  .????????????????????+.
                                                    `   ` .z???????????+???????????+   `   `  `
                                                         .S?????z!       .??????????+            `
                                                     `  .k?????!           1??;??;??;`
                                                       .pk???;:             1????????.        `
                                                    `  dp3????`              `++????z+   `
                                                       Xp?????,    `  `      +.???;?k?!          `
                                                       Xp?????+.       `    ????????k?`     `
                                                    `  XS1c?;??+.          . ??;????0+
                                                       ?Udk&&ea&aaaaJ???=??; .????;???,       `  `
                                                        jyv????7TNkK`      ?  ???????+`` `
                                                    `    1???????.,.       ..J???????.:
                                                          ?+????????+......,????;??:.M:       `
                                                              i??;????????????????gMMM:          `
                                                    `   `      ?1?????????????;1gMMMMNN#3+.`
                                                          `       `??1???jz1ggMMMMMHWMM` ??:
                                                     `   `             .JMt?WMMM9YC?MM#  .?z!    `
       DON'T PANIC!!!                             dMMNNmJMNm++++.....gcwM@,????+!`  dMMe. !1?+
                                                    .MMMMMM#???????O6d6zHC???+!     .dMMs   ??+.
                                                    .MMMMMMC?????????1?z3?u++J..,.  `+.?hJ711?+?1.
                                                    .MMMMM5????????????+iMMMMMMMMN,..`??I?i+???z3`
                                                         !??++????++`.= v7TT=77""""8+?+?+!?+????`
                                                                       .???+     .????13.  +????:
                                                     `                  J??+     .?!?+??.  `??;?:
                                                         `             .???+      +! .z.   .??dC
                                                    `      `            ????.    .+1gM#    +??3`
                                                        `    `     `   j.???. ..?1gMMMMN, `???!
                                                               `       .wl.?????1MMM5MMMMNJ??!
                                                    `    `  `     `     `1WQxz??dMD` MNMMMMMf
                                                                    `  .&x.?VTWSC+. .MMMMNM#`
                                                     `  `    `  `       ,?76+??+ jJ,?WBMMT"`
                                                          `        `  ugJ.?????` ?!??TTUI.
                                                    `         `      ..J?+z???+ .J...J?!?`       `
                                                        `   `   `  .?!1???????..!!?????Co.
                                                                 .aa.JgJJggggRH: .`??????:
                                                    `    `   `    1???????1???zWgJ.JJggWV`    `
                                                        `      `               ???TT=??`         `
                                                     `     `
                                                              `
                                                    `   `       `  `  `                       `

EOTA

print STDOUT $answer;
}


1;
