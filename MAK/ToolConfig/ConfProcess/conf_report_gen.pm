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
package conf_report_gen;

use strict;
use warnings;
use Data::Dumper;
use Text::Wrap;
use conf_process;

####################################################################################################
# Global variables
####################################################################################################
#Hash for mapping the language switch to the appropriate hash keys in the elements
my  $NAME       =   "Conf Report Generator";
my  $SHORTNAME  =   "CRG";
my  $VERSION    =   "0.2.6";
my  $DATE       =   "2006-09-08";
my  $languages  =   {
                      text    =>  {
                                    en  =>  'text_en',
                                    de  =>  'text_de',
                                    fr  =>  'text_fr',
                                    it  =>  'text_it',
                                  },
                      caption =>  {
                                    en  =>  'caption_en',
                                    de  =>  'caption_de',
                                    fr  =>  'caption_fr',
                                    it  =>  'caption_it',
                                  },
                    };
#Generalsettings
my  $settings =
{
  textwidth           =>  100,              #Width of report in characters
  language            =>  'en',             #Actual language
  indentSample        =>  "",               #default indent sample
  indentSampleSpacer  =>  " ",              #Spacer that is used after an indent sample
  bullet              =>  "*",              #Bullet
  borderDefault       =>  1,
  alignDefault        =>  "left",
  wrapttype           =>  "overflow",
  formattype          =>  "text",
  linespacing         =>  {
                            chapter =>  {
                                          pre   =>  2,
                                          post  =>  1,
                                        },
                            para    =>  {
                                          pre   =>  1,
                                          post  =>  1,
                                        },
                            table   =>  {
                                          pre   =>  1,
                                          post  =>  1,
                                        },
                            list    =>  {
                                          pre   =>  1,
                                          post  =>  1,
                                        },
                          },
};

#All allowed format types
my  $allowedFormatTypes  =  {
                              text  =>  "",
                              html  =>  "",
                            };

my  $DEBUG              = 0;
my  $IsDebug            = {
                            "Yes, please"     =>  "",
                            "Yes"             =>  "",
                            "Y"               =>  "",
                            "1"               =>  "",
                            "42"              =>  "",
                            "Go for it"       =>  "",
                            "No risk, no fun" =>  "",
                            "Yes, m'am"       =>  "",
                            "For sure"        =>  "",
                          };
my  $functions  = {
                    P       =>  \&GetPara,
                    LIST    =>  \&GetList,
                    TABLE   =>  \&GetTable,
                    CHAPTER =>  \&GetItem,
                  };
####################################################################################################
# GetLanguageSymbol
# Returns the hash key that selects the actual supported language
# $_[0] XML element for which the hash key shall be returned
#       Supported at the moment:
#       - text
#       - caption
# Returns the hash key that selects the actual supported language
####################################################################################################
sub GetLanguageSymbol
{
  my  ($element)  = @_;
  if(defined($languages->{$element}))
  {
    return $languages->{$element}->{$settings->{language}};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# GetChapter
# Returns a chapter as a string
# $_[0] Pointer to chapter hash
# $_[1] Pointer to nesting array
# Returns a chapter as a string
####################################################################################################
sub GetChapter
{
  my  ($chapter, $nesting, $toc)  = @_;
  my  $retString            = "";
  my  $loop;
  my  $gotChapter           = 0;
  my  $caption;
  my  $name                 = "";

  #Extract the chapter's name for debugging
  $name = $chapter->{name} if(defined($chapter->{name}));
  Debug("Creating chapter: \"" . $name , "\"");

  #Check if the nesting array was previously defined
  $nesting  = [0] if(!defined($nesting));

  if(GetFormatType() eq "text")
  {
    if(defined($chapter->{GetLanguageSymbol('caption')}) and
               $chapter->{GetLanguageSymbol('caption')} ne "")
    {

      #Increment the last chapter index
      ${@{$nesting}}[-1]++;

      #Everything is fine - go ahead
      $caption      = GetChapNum($nesting) . " " . $chapter->{GetLanguageSymbol('caption')};
      $retString    = Underline($caption) . "\n";
      push @{$toc}, " " x (scalar(@{$nesting}) -1 ). $caption;

      Debug("Creating chapter: \"" . $chapter->{GetLanguageSymbol('caption')} . "\"");

      foreach $loop (@{$chapter->{contents}})
      {
        if(defined($loop->{type}))
        {
          #First, check if the element is a chapter
          if($loop->{type} eq "CHAPTER")
          {
            if($gotChapter == 0)
            {
              #Add another chapter index
              push @{$nesting}, 0;
            }
            #Chall the chapter
            $retString = Join($retString, GetChapter($loop, $nesting, $toc), $settings->{linespacing}{chapter});
            #Remember that we had one chapter already
            $gotChapter = 1;
          }
          else
          {
            #Element is no chapter, check all other elements but regard, that one preceded chapter
            #eliminates the chance of having other elements
            if($gotChapter == 0)
            {
              if(defined($functions->{$loop->{type}}))
              {
                #Call the function that creates an element
                $retString = Join($retString, &{$functions->{$loop->{type}}}($loop), $settings->{linespacing}{lc($loop->{type})});
              }
              else
              {
                #There's no element known of that type
                Error("Unknown element found - type: " . $loop->{type});
              }
            }
            else
            {
              Warning("Trying to create an element after a chapter - this is not allowed");
            }
          }
        }
      }
      #Delete the last nesting element after the chapter is finished
      if($gotChapter == 1)
      {
        pop @{$nesting};
      }
    }
    else
    {
      Error("Chapter \"" . $name . "\" couldn't be created -> caption is missing!!");
      $retString = "";
    }
  }

  return  $retString;
}



####################################################################################################
# GetList
# Returns a list as a string
#   A list looks like this:
#   $list = {
#             type      =>  'LIST',
#             content   =>  [
#                             element1,
#                             element2,
#                             ...
#                             elementn,
#                           ],
#             subtype   =>  "NUMBER|UNNUMBER",
#           };
# If you choose NUMBERED as list type, you don't need to give a bullet.
# $_[0] Pointer to list hash
# $_[1] Pointer to array containing the nesting structure
# Returns a list as a string
####################################################################################################
sub GetList
{
  my  ($list, $nesting, $myIndex) = @_;
  my  $retVal     = "";
  my  $count;
  my  $loop;
  my  $loop1;
  my  $number = 0;
  my  $temp;
  my  $max;
  my  $nobreak  = 1;
  my  $width    = 100;
  my  $name     = "";

  #Extract the list's name for debugging
  $name = $list->{name} if(defined($list->{name}));
  Debug("Creating list element: \"" . $name , "\"");

  #Check type of list
  if(defined($list->{subtype}) and $list->{subtype} eq "NUMBER" or $list->{subtype} eq "UNNUMBER")
  {
    if($list->{subtype} eq "NUMBER")
    {
      $number = 1;
    }
  }
  else
  {
    $list->{subtype} = "UNNUMBER";
  }
  Debug("Set type of list to: " . $list->{subtype});

  #Check if the nesting array exists - if not, it's the first call of this subroutine
  if(!defined($nesting) or (scalar @{$nesting} == 0))
  {
    if($number == 0)
    {
      $nesting  = [-1];
    }
    else
    {
      $nesting  = [1];
    }
  }

  #Add all list items to the list
  foreach $loop (@{$list->{contents}})
  {
    #Sub element is an item, fetch the content
    if($loop->{type} eq "ITEM")
    {
      $retVal .= GetItem($loop, $nesting, $number);
      if($number != 0)
      {
        ${@{$nesting}}[-1]++;
      }
    }
    #Sub element is another list, fetch the content
    elsif($loop->{type} eq "LIST")
    {
      Debug("Found nested list");
      if($loop->{subtype} eq "NUMBER")
      {
        push @{$nesting}, 1;
      }
      else
      {
        push @{$nesting}, -1;
      }
      $retVal .= GetList($loop, $nesting,);
    }
    #Nothing that is allowed...
    else
    {
      Warning("Not supported element found in list: " . $loop->{type});
    }
  }
  #Delete the last nesting element after the list is finished
  pop @{$nesting};
  return  $retVal;
}

####################################################################################################
# GetIndentation
# Returns the indentation of a list item, this is based on the number of nested elements
# $_[0] Pointer to nesting array
# Returns the indentation of a list item, this is based on the number of nested elements
####################################################################################################
sub GetIndentation
{
  my  ($nesting)  = @_;

  if(defined($nesting))
  {
    if(GetFormatType() eq "text")
    {
      return "  " x ($#{@{$nesting}}) . ${@{$nesting}}[-1];
    }
  }
  else
  {
    return "";
  }
}

####################################################################################################
# GetChapNum
# $_[0] Pointer to nesting array
####################################################################################################
sub GetChapNum
{
  my  ($nesting)  = @_;
  my  $retVal     = "";

  if(defined($nesting))
  {
    if(GetFormatType() eq "text")
    {
      $retVal = join ".", @{$nesting};
      return $retVal;
    }
  }
  else
  {
    return "";
  }
}

####################################################################################################
# GetItem
# Returns a list item
# $_[0] Pointer to item hash
# $_[1] Pointer to nesting array
# Returns a list item
####################################################################################################
sub GetItem
{
  my  ($item, $nesting, $number)  = @_;
  my  $retString                  = "";
  my  @temp                       = ();
  my  $indentation                = "";
  my  $loop;
  my  $count                      = 0;

  Debug("Creating list item");
  $indentation = GetIndentation($nesting) if(defined($nesting));

  if(GetFormatType() eq "text")
  {
    if(defined($number) and $number == 0)
    {
        $indentation = " " x (length($indentation) - length(GetDefaultBullet()) - 1) . GetDefaultBullet();
    }

    foreach $loop (@{$item->{contents}})
    {
      if($count == 1)
      {
        $indentation = " " x (length($indentation));
      }
      #Set the indentation of the paragraph. Existing settings are overwritten, as the list sets
      #the indentation not the user
      if($number == 1)
      {
        $loop->{indentsample}     = $indentation . ". ";
        $loop->{indentsampleseq}  = " " x (length($indentation) + 2);
      }
      else
      {
        $loop->{indentsample}     = $indentation . " ";
        $loop->{indentsampleseq}  = " " x (length($indentation) + 1);
      }

      $retString  .=  GetPara($loop, $indentation) . "\n";
      $count++;
    }
  }
  return $retString;
}

####################################################################################################
# GetPara
# Returns a paragraph as a string
#     A paragraph looks like this:
#     $para   = {
#                 type    =>  "P",
#                 text_xx =>  "Some content",
#               };
# $_[0] Pointer to paragraph hash
# $_[1] Indent sample
# Returns a paragraph as a string
####################################################################################################
sub GetPara
{
  my  ($para)           = @_;
  my  $retVal           = "";
  my  $name             = "";
  my  $indentSample     = "";
  my  $indentSampleSeq  = "";

  #Extract the para's name for debugging
  $name = $para->{name} if(defined($para->{name}));
  Debug("Creating a paragraph: \"" . $name . "\"");

  if(GetFormatType() eq "text")
  {
    #Check if an indent sample is given
    if(defined($para->{indentsample}))
    {
      $indentSample = $para->{indentsample};
      if(defined($para->{indentsampleseq}))
      {
        $indentSampleSeq = $para->{indentsampleseq};
      }
      else
      {
        $indentSampleSeq = "";
      }
    }
    else
    {
      $indentSample = "";
    }

    #Is the actual language supported by this paragraph?
    if(defined($para->{GetLanguageSymbol('text')}))
    {
      #Fetch the content as array of broken lines
      WrapIt($para->{GetLanguageSymbol('text')}, \$retVal, GetTextWidth(),
                $indentSample, $indentSampleSeq);
      return  $retVal;
    }
    else
    {
      Error("Actual language (". GetDefaultLanguage() . ") isn't supported by element");
      return ""
    }
  }
  else
  {
    return "";
  }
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
# GetTable
# Returns a table as a string
# A table looks like this:
#   $table  =   {
#                 type        =>  'TABLE',
#                 border      =>  0|1,                --> optional, 1 is default
#                 align       =>  left|center|right,  --> optional, left is default
#                 colwidths   =>  [w1, w2, w3],       --> optional, default is wX = textwidth / numCols
#                 contents    =>  [],
#               }
# $_[0] Pointer to table object
# Returns a table as a string
####################################################################################################
sub GetTable
{
  my  ($table)        = @_;
  my  $retVal         = "";
  my  $border         = GetDefaultBorder();
  my  $align          = GetDefaultAlign();
  my  $totalwidth     = 0;
  my  $max            = 0;
  my  $tr;
  my  $td;
  my  $para;
  my  @row            = ();
  my  @colWidths      = ();
  my  $numCol;
  my  $loop;
  my  $colWidthError  = 0;
  my  $colWidthSum    = 0;
  my  @content        = ();
  my  @headers        = ();
  my  $name           = "";
  my  $cellspacing    = 0;
  my  $rowCnt         = 0;
  my  $trRet          = {};
  my  $maxColWidths   = [];

  #Extract the table's name for debugging
  $name = $table->{name} if(defined($table->{name}));
  Debug("Creating table: \"" . $name . "\"");

  #Check if cellspacing is defined
  $cellspacing = $table->{cellspacing} if(defined($table->{cellspacing}));

  #Check if the colwidths attribute was given
  if(defined($table->{colwidths}))
  {
    Debug("Checking column widths");
    @colWidths  = @{$table->{colwidths}};
    $table->{numcol} = scalar @colWidths;
    #Check the column width array
    $colWidthError = CheckColWidth(\@colWidths);

    #If an error occured, the std. width will be used...
    if($colWidthError != 0)
    {
      Warning("Correcting column width to default values (100% / number of columns for each column)");
      #An error occured - use std. width of 100%/number of colums
      @colWidths  = split /,/,  ((int((GetTextWidth() - $numCol) / $numCol) . ",") x $numCol);
    }
  }
  else
  {
    #Create a list of widths for each column as none are given by the user
    $numCol = CountNumCol($table);
    @colWidths  = split /,/,  ((int((GetTextWidth() - $numCol) / $numCol) . ",") x $numCol);
  }

  #Check settings
  $border = $table->{border}  if(defined($table->{border}) and $table->{border} =~ /0|1/);
  $align  = $table->{align}   if(defined($table->{align}));

  if(GetFormatType() eq "text")
  {
    #After checking the colwidths for correctness, convert them to character based values
    ConvertColWidthsText(\@colWidths, GetTextWidth() - $border);
    ################################################################################################
    # First run - will not create anything but checks if it's possible to create the table
    # with the given column widths
    ################################################################################################
    my  $loop;
    my  $rowCount = 0;
    my  $init     = 0;

    foreach $tr (@{$table->{contents}})
    {
      $rowCount++;
      #Copy the cellspacing information to the TR unless it's defined there already
      $tr->{cellspacing}  = $cellspacing  unless(defined($tr->{cellspacing}));
      $tr->{align}        = $align        unless(defined($tr->{align}));
      $tr->{border}       = $border       unless(defined($tr->{border}));

      #Fetch the TR
      $trRet = GetTR($tr, $border, $align, \@colWidths);
      for($loop = 0; $loop < scalar(@{$trRet->{-colwidths}}); $loop++)
      {
        if(${@{$trRet->{-colwidths}}}[$loop] > $colWidths[$loop])
        {
          my  $old = $colWidths[$loop];
          Warning("Warning in table: " . $name);
          Warning("  In row: " . $rowCount);
          Warning("  Cell " . $loop . " is larger than configured...");
          $colWidths[$loop] = ${@{$trRet->{-colwidths}}}[$loop] + 2 * ($tr->{cellspacing}) + 1;
        }
      }
      $init = 1;
    }
    ################################################################################################
    # Second run - actually create some content...
    ################################################################################################
    foreach $tr (@{$table->{contents}})
    {
      #Copy the cellspacing information to the TR unless it's defined there already
      $tr->{cellspacing}  = $cellspacing  unless(defined($tr->{cellspacing}));
      $tr->{align}        = $align        unless(defined($tr->{align}));
      $tr->{border}       = $border       unless(defined($tr->{border}));

      #Fetch the TR
      $trRet = GetTR($tr, $border, $align, \@colWidths);
      #Check if it was the first row
      if($rowCnt == 0)
      {
        #Create the first border line of the table
        if($border and $trRet->{-header})
        {
          $retVal = GetHR({-colwidths => \@colWidths, -type => "header"});
        }
        elsif($border)
        {
          $retVal = GetHR({-colwidths => \@colWidths});
        }
      }
      if(!$border)
      {
        #Remove trailing spaces as no borders are used
        $trRet->{-row} =~ s/ +$//g;
      }

      #Add the actual row
      $retVal .= $trRet->{-row};

      #Add a line after the row if borders are used or the orw was a header row
      if($border and $trRet->{-header})
      {
          $retVal .= GetHR({-colwidths => \@colWidths, -type => "header"});
      }
      elsif($border)
      {
        $retVal .= GetHR({-colwidths => \@colWidths});
      }
      #Increment the row counter
      $rowCnt++;
    }
  }
  return  $retVal;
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


####################################################################################################
# GetTR
# Returns one row of a table
# $_[0] Pointer to TR hash
# $_[1] Border info: 0 - no border, 1 - border
# $_[2] Allignment
# $_[3] Pointer to array containing the widhts of each column
# Returns one row of a table
####################################################################################################
sub GetTR
{
  my  ($tr, $border, $align, $colWidths)  = @_;
  my  $retVal                 = "";
  my  $tdLoop;
  my  $colCount               = 0;
  my  $numRowMax              = 0;
  my  $loopRow;
  my  $loopCol;
  my  $index                  = 0;
  my  @numRowAr               = ();
  my  @td                     = ();
  my  $borderStr              = "";
  my  $numRow                 = 0;
  my  $rowCount               = 0;
  my  $header;
  my  $cellspacing            = 0;
  my  $endStr                 = "";
  my  $tdRet                  = {};
  my  $realColWidths          = [];

  Debug("Creating table row");
  #Check settings
  $align        = $tr->{align}        if(defined($tr->{align}));
  $cellspacing  = $tr->{cellspacing}  if(defined($tr->{cellspacing}));

  if(GetFormatType() eq "text")
  {
    #Check if border is activated
    $borderStr = "|" if($border == 1);

    #First run for checking if TDs are missing, loop all TDs and check if the same number of TDs
    #exists as set in colWidths

    $colCount = 0;
    foreach $tdLoop (@{$tr->{contents}})
    {
      $colCount++ if(defined($tdLoop->{type}) and $tdLoop->{type} =~ /(TD)|(TH)/);
    }

    if($colCount < scalar(@{$colWidths}))
    {
      Error("Table cells are missing! Empty cells are added");
      #Add empty TDs in case some are missing
      for(my $cnt = 0; $cnt < (scalar(@{$colWidths}) - $colCount); $cnt++)
      {
        push @{$tr->{contents}},  {
                                    type    =>  "TD",
                                    text_en =>  "",
                                  };
      }
    }
    #Reset the column counter for later usage
    $colCount = 0;
    #Loop and fetch all TDs
    foreach $tdLoop (@{$tr->{contents}})
    {
      if(defined($tdLoop->{type}) and $tdLoop->{type} =~ /(TD)|(TH)/)
      {
        #Copy TR settings to TD unless they are already defined
        $tdLoop->{cellspacing} = $cellspacing unless(defined($tdLoop->{cellspacing}));
        $tdLoop->{align}       = $align unless(defined($tdLoop->{align}));

        #Call the TD function
        $tdRet = GetTD( $tdLoop,
                        (${@{$colWidths}}[$colCount] - length($borderStr) - length($endStr)),
                        $border
                      );
        $header = 1 if(defined($tdRet->{-header}) and $tdRet->{-header} != 0);

        #Fetch the pointer to the line array
        $td[$colCount] = $tdRet->{-lines};
        #Sample the colwidth
        push @{$realColWidths}, $tdRet->{-textwidth};
        #Check if the new cell has more lines than the maximum before
        if($tdRet->{-numrow} > $numRowMax)
        {
          $numRowMax = $tdRet->{-numrow};
        }
        $numRowAr[$colCount] = scalar(@{$tdRet->{-lines}});
        $colCount++;
      }
    }
    $colCount --;

    for ($loopRow = 0; $loopRow <= $numRowMax - 1; $loopRow++)
    {
      for ($loopCol = 0; $loopCol <= $colCount; $loopCol++)
      {
        if($loopRow < $numRowAr[$loopCol])
        {
          $retVal .= $borderStr . $td[$loopCol][$loopRow];;
        }
        else
        {
          $retVal .= $borderStr . " " x (${@{$colWidths}}[$loopCol] - length($borderStr));
        }
      }

      #Add the closing border
      $retVal .= "|" if($border);
      #Add the final newline
      $retVal .= "\n";
    }
  }

  return  {
            -row        =>  $retVal,
            -colwidths  =>  $realColWidths,
            -header     =>  $header,
          };
}

####################################################################################################
# GetTD
# Returns one table cell
# $_[0] Hash containing the cell
# $_[1] Pointer to number of rows
# $_[2] Alignment
# $_[3] Width of the cell
# $_[4] Border attribute
# Returns the pointer to a hash that consists of the following content:
#   $retVal = {
#               -lines     =>  [],   #Lines of text
#               -header    =>  0|1,  #information whether the cell was a normal data or header cell
#               -textwidth =>  0,    #Width of the cell in characters
#             }
####################################################################################################
sub GetTD
{
  my  ($td, $width, $border)  = @_;
  my  $lines                          = [];
  my  $loop;
  my  @temp                           = ();
  my  $tempLine                       = "";
  my  $borderChar                     = "";
  my  $spacing                        = "";
  my  $header                         = 0;
  my  $textWidth                      = 0;
  Debug("Creating a table cell");

  if(GetFormatType() eq "text")
  {
    #Check settings
    $borderChar = "|" if(!defined($border) and $border == 1);
    $spacing    = " " if(defined($td->{cellspacing}) and $td->{cellspacing} == 1);

    #Check if given element supports the actual language
    if(defined($td->{GetLanguageSymbol('text')}))
    {
      #Actual language is supported, wrap the content
      $textWidth = WrapIt($td->{GetLanguageSymbol('text')}, \@temp,
                          ($width - length($borderChar) - 2 * length($spacing)), "", "");

      #Align the text
      foreach $loop (@temp)
      {
        $tempLine = Align($loop, ($width - length($borderChar) - 2 * length($spacing)),
                          $td->{align}, "block");
        #Push the text plus cellspacing
        push @{$lines}, $spacing . $tempLine . $spacing;
      }
    }
    $header = 1 if($td->{type} eq "TH");
  }
  return {
            -lines      =>  $lines,
            -header     =>  $header,
            -textwidth  =>  $textWidth,
            -numrow     =>  scalar(@{$lines}),
         };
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


####################################################################################################
# GetReport
#   Returns the report string
# $_[0] Report hash
#   Returns the report string
####################################################################################################
sub GetReport
{
  my  ($report)     = @_;
  my  $menu         = "";
  my  $retString    = "";
  my  $loop;
  my  $nesting      = [0];
  my  $gotChapter   = 0;
  my  $toc          = "";

  #Init the report
  $report->{toc} = [];
  #Copy all settings from the report
  foreach my $loopSettings (keys %{$settings})
  {
    if(defined($report->{settings}{$loopSettings}) and $report->{settings}{$loopSettings} ne "")
    {
      $settings->{$loopSettings} = $report->{settings}{$loopSettings};
    }
  }
  #Check if we are in debug mode
  if(defined($report->{debug}) and defined($IsDebug->{$report->{debug}}))
  {
    $DEBUG = 1;
  }
  else
  {
    $DEBUG = 0;
  }

  Debug("Creating report content...");
  Debug("  Adding RB Header");
  if(GetFormatType() eq "text")
  {
    $retString =  GetRBHead() .
                  Underline(
                            $report->{admindata}->{compname} .
                            " (Version: " . $report->{admindata}->{version} . ") " .
                            " configuration report, run \@ " . GetDate(3)
                          ) . "\n" .
                  Underline("Table of contents") . "##INDEX##\n\n\n";
  }
  elsif(GetFormatType() eq "html")
  {
    $retString = "<html><body>"
  }

  Debug("  Adding content");
  foreach $loop (@{$report->{contents}})
  {
    $retString  =  Join($retString, GetChapter($loop, $nesting, $report->{toc}), $settings->{linespacing}{chapter});
  }

  #Build the table of contents
  $toc = join "\n", @{$report->{toc}};

  if(GetFormatType() eq "text")
  {
    #replace the index placeholder with the actual index which will be finished only right now
    $retString =~ s/##INDEX##/$toc/;
  }
  elsif(GetFormatType() eq "html")
  {
    $retString = "</body></html>"
  }
  Debug("Adding support contact");
  if(defined($report->{admindata}))
  {
    $retString .= GetFooter($report);
  }
  Debug("...done");
  if(defined($report->{42}) or $DEBUG == 1)
  {
    TheAnswer();
    print STDOUT  "This debug information was provided by the friendly \"" . $NAME . "\" (V" .
                  $VERSION . ", " . $DATE . ")\n";
  }
  return $retString;
}
##########################################################################################
# GetFooter
#   Returns the footer with contact information
##########################################################################################
sub GetFooter
{
  my  ($report) =  @_;
  my  $retString = "";
  #Add the contact
  if(GetFormatType() eq "text")
  {
    $retString   =  "\n\n\n" .
                    Underline("Support contact:").
                    "Name:   " . $report->{admindata}->{support}->{name} . "\n".
                    "Phone:  " . $report->{admindata}->{support}->{phone} . "\n".
                    "e-mail: " . $report->{admindata}->{support}->{mail} . "\n";
  }
  elsif(GetFormatType() eq "html")
  {
    $retString  = "<table width=\"100%\" border=\"0\">" .
                  "<tr><th colspan=\"2\">Support contact:</th></tr>" .
                  "<tr><td>Name:</td><td>" . $report->{admindata}->{support}->{name} . "</td></tr>" .
                  "<tr><td>Phone:</td><td>" . $report->{admindata}->{support}->{phone} . "</td></tr>" .
                  "<tr><td>e-mail:</td><td>" . $report->{admindata}->{support}->{mail} . "</td></tr>";

  }
  return $retString;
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
  $indentSample     = GetDefaultIndentSample() if(!defined($indentSample) or $indentSample eq "");
  $indentSampleSeq  = GetDefaultIndentSample() if(!defined($indentSampleSeq) or $indentSampleSeq eq "");
  $wrapType         = GetDefaultWrapType()     if(!defined($wrapType) or $wrapType eq "");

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
# Returns a horizontal line
# $_[0] Hash with the following elements:
#     -type:      [optional], if content is "header", the line will consist of "=" rather tan "-"
#     -width:     Width of the line
#     -colwidth:  Can be used instead of -width. Content is a pointer to an array containing the
#                 width of each column.
# Returns a horizontal line
####################################################################################################
sub GetHR
{
  my  ($params)   = @_,
  my  $lineChar   = "-";
  my  $retStr     = "";

  #Check if the row type is header, i.e. "=" instead of "-"
  $lineChar = "=" if(defined($params->{-type}) and $params->{-type} eq "header");

  #Check if it's a matter of drawing a simple row or a complex one
  if(defined($params->{-width}))
  {
    #simple type
    $retStr =  "+" . $lineChar x ($params->{-width} - 2) . "+" . "\n";
  }
  elsif(defined($params->{-colwidths}))
  {
    #Complex type, row is interrupted by "+" for column separation
    foreach my $loop (@{$params->{-colwidths}})
    {
      $retStr .= "+" . $lineChar x ($loop - 1);
    }
    $retStr .= "+\n";
  }
  else
  {
    $retStr = "\n";
  }
  return $retStr;

}
####################################################################################################
# GetRBHead
# Returns the Robert Bosch header
# $_[0] Report object
# Returns the Robert Bosch header
####################################################################################################
sub GetRBHead
{
  my  ($self) = @_;
  my  $rbHead = "";

  if(GetFormatType() eq "text")
  {
    $rbHead =
    "####################################################################################################\n".
    "#\n".
    "# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART\n".
    "#\n".
    "####################################################################################################\n".
    "#\n".
    "#    __   __   ___  __\n".
    "#   /_ / /  / /__  /    /__/\n".
    "#  /__/ /__/ __ / /__  /  /\n".
    "#\n".
    "#  C O R E\n".
    "#\n".
    "####################################################################################################\n";
  }
  elsif(GetFormatType() eq "html")
  {
    $rbHead = "<table width=\"100%\" border=\"1\" cellspacing=\"2\" cellpadding=\"2\">" .
              "  <tr>\n".
              "    <th>(C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART</th>\n".
              "  </tr>\n".
              "  <tr>\n".
              "    <th>BOSCH Core</th>\n".
              "  </tr>\n".
              "</table>\n";
  }
  return $rbHead;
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
# GetFormatType
# Returns the type of format that the report shall be created in
#
# Returns the type of format that the report shall be created in
####################################################################################################
sub GetFormatType
{
  return $settings->{formattype};
}

sub GetTextWidth
{
  return $settings->{textwidth};
}


sub GetDefaultIndentSample
{
  return $settings->{indentSample};
}

sub GetDefaultBullet
{
  return $settings->{bullet};
}

sub GetDefaultBorder
{
  return $settings->{borderDefault};
}

sub GetDefaultAlign
{
  return $settings->{alignDefault};
}

sub GetDefaultWrapType
{
  return $settings->{wrapttype};
}

sub GetDefaultFormatType
{
  return $settings->{formattype};
}

sub GetDefaultLanguage()
{
  return $settings->{language};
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

####################################################################################################
# Anonymous function
####################################################################################################
{
  1;
}
