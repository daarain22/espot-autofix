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
package signals_report_gen;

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
# AddChapter2Index
# Adds the title and ID of a chapter to the index
# $_[0] Report object
# $_[1] Chapter name
# $_[2] Chapter ID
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
# $_[0] Report object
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
# $_[0] Report object
# $_[1] Chapter ID
# $_[2] Command for selecting the return value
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
#                 header    =>  [col1, col2, ..., coln]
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
    if(scalar(@{$loop}) == 1 and $loop->[0] eq "<hr>")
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
  $self->AddChapter2Index($ptChap->{title}, $ptChap->{id}, $idx);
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
      $ptNest->[-1]++;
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
    elsif(uc($loop->{type}) eq "LIST")
    {
      $string .= $self->GetList($loop);
    }
    $string .= "\n";
  }
  #Add a final newline to separate the chapters...
  $string .= "\n\n";
  return $string;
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


  $self->{report} = Underline($self->{module} . " configuration report"). "\n";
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


{
  1;
}
