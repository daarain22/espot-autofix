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
package etc_report_gen;

use strict;
use warnings;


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
                  module  =>  undef,
                  report  =>  "",
                  index   =>  [],
                  counter =>  1,
                  cols    =>  [40, 60],
                  @_
               };
    return bless $self, $class;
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
#             type      =>  "NUMBERED|UNNUMBERED",
#             bullet    =>  "a character",
#             startnum  =>  number to start with counting
#           };
# If you choose NUMBERED as list type, you don't need to give a bullet.
# $_[0] Report object
# $_[1] Pointer to list hash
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
  if(defined($list->{title})){  $retVal = $list->{title} . "\n"; }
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
      for($loop1 = 0; $loop1 <= $#{$temp}; $loop1++)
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
# $_[0] Report object
# $_[1] Pointer to paragraph hash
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
#               }
# $_[0] Report object
# $_[1] Pointer to table object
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
  my  $sep            = $table->{separator};
  my  $temp;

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
  if($border){ $retVal = "-" x ($totalwidth) . "\n";}

  if(defined($table->{title}))
  {
    $table->{title} = substr($table->{title}, 0, $totalwidth - 1);
    $temp = (($totalwidth - 2) - length($table->{title})) / 2;
    if($border){ $retVal .= "|"; }
    $retVal .= " " x ($temp) . $table->{title} . " " x ($temp);
    if($border){ $retVal .= "|\n"; }else{$retVal .= "\n";}
    $retVal .= "-" x ($totalwidth) . "\n";
  }

  foreach $loop (@{$table->{content}})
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

          $retVal .= $row[$loop2][$loop1] . " " x ((@{$table->{colwidths}}[$loop2]) - length($row[$loop2][$loop1]));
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
  $retVal .= "\n";
  return $retVal;
}


####################################################################################################
# AddChapters
#   Adds an array of chapters to the report
# $_[0] Report object
# $_[1] Pointer to array of chapters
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
# $_[0] Report object
# $_[1] Pointer to chapter hash
#   Returns 0 if everything went fine, else 1
####################################################################################################
sub AddChapter
{
  my  ($self, $ptChap)  = @_;
  my  $string = "";
  my  $loop;
  my  $col1;
  my  $col2;
  my  $Content_ar;

  if(!defined($ptChap->{title}) or !defined($ptChap->{content}))
  {
    return 1;
  }

  $string = Underline($self->{counter}++ . ") " . $ptChap->{title});

  foreach $loop (@{$ptChap->{content}})
  {
    if(uc($loop->{type}) eq "TABLE")
    {
      $string .= $self->GetTable($loop);
    }
    elsif(uc($loop->{type}) eq "PARA")
    {
      $string .= $self->GetPara($loop);
    }
    elsif(uc($loop->{type}) eq "LIST")
    {
      $string .= $self->GetList($loop);
    }
    $string .= "\n";
  }
  #Add a final newline to separate the chapters...
  $string .= "\n\n";

  #Push the chapter to chapter array
  push @{$self->{chapters}}, $string;

  #Add the chapter title to the index
  push @{$self->{index}}, $ptChap->{title};
  return 0;
}

####################################################################################################
# GetReport
#   Returns the report string
# $_[0] Report object
#   Returns the report string
####################################################################################################
sub GetReport
{
  my  ($self) = @_;
  my  $menu   = "";
  my  $loop;
  my  $counter  = 1;

  $self->{report} = Underline($self->{module} . " configuration report, run \@ " . GetDate(3)) . "\n";
  foreach $loop (@{$self->{index}})
  {
    $self->{report} .=  "  " .$counter++ . ") " . $loop . "\n";
  }
  $self->{report} .=  "\n\n";
  foreach $loop (@{$self->{chapters}})
  {
    $self->{report} .= $loop;
  }
  return $self->{report};
}

####################################################################################################
# LineBreak
#   Breaks text into several rows if it's length exceed a given amount
# $_[0] Content
# $_[1] Length of text
# $_[2] NoBreak option - if "0", then too long lines won't be broken at all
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
    return \@output;
  }
  else
  {
    return [];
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
  my $opt  =  $_[0];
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
# Underline
#   Creates line underneath an string.
####################################################################################################
sub Underline
{
  my  $org    = $_[0];
  $org =~ /[^\s]/;
  return $org . "\n" . " " x (length($`) ) . "-" x (length($') + 1) . "\n";
}


{
  1;
}
