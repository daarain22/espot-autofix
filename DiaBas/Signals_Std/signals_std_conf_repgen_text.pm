package signals_std_conf_repgen_text;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;

my  $settings = {};
my  $functions  = {
                    P       =>  \&GetPara,
                    LIST    =>  \&GetList,
                    TABLE   =>  \&GetTable,
                    CHAPTER =>  \&GetItem,
                  };
sub StoreSettings
{
  $settings = $_[1];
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
    $retVal = join ".", @{$nesting};
    return $retVal;
  }
  else
  {
    return "";
  }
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
    return "  " x ($#{$nesting}) . ${@{$nesting}}[-1];
  }
  else
  {
    return "";
  }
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
  return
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

##########################################################################################
# GetFooter
#   Returns the footer with contact information
##########################################################################################
sub GetFooter
{
  my  ($self, $report) =  @_;
  my  $retString = "";

  #Add the contact
  $retString   =  "\n\n\n" .
                  conf_report_gen_srv::Underline("Support contact:").
                  "Name:   " . $report->{admindata}->{support}->{name} . "\n".
                  "Phone:  " . $report->{admindata}->{support}->{phone} . "\n".
                  "e-mail: " . $report->{admindata}->{support}->{mail} . "\n";
  return $retString;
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
  my  ($self, $chapter, $nesting, $toc)  = @_;
  my  $retString            = "";
  my  $loop;
  my  $gotChapter           = 0;
  my  $caption;
  my  $name                 = "";
  #Extract the chapter's name for debugging
  $name = $chapter->{name} if(defined($chapter->{name}));
  #Debug("Creating chapter: \"" . $name , "\"");

  #Check if the nesting array was previously defined
  $nesting  = [0] if(!defined($nesting));
print STDOUT Dumper($chapter) . "\n";
  if(defined($chapter->{conf_report_gen::GetLanguageSymbol('caption')}) and
             $chapter->{conf_report_gen::GetLanguageSymbol('caption')} ne "")
  {

    #Increment the last chapter index
    ${@{$nesting}}[-1]++;

    #Everything is fine - go ahead
    $caption      = GetChapNum($nesting) . " " . $chapter->{conf_report_gen::GetLanguageSymbol('caption')};
    $retString    = conf_report_gen_srv::Underline($caption) . "\n";
    push @{$toc}, " " x (scalar(@{$nesting}) -1 ). $caption;

    #Debug("Creating chapter: \"" . $chapter->{conf_report_gen::GetLanguageSymbol('caption')} . "\"");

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
          $retString = Join($retString, GetChapter($self, $loop, $nesting, $toc), $settings->{linespacing}{chapter});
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
              $retString = conf_report_gen_srv::Join($retString, &{$functions->{$loop->{type}}}($loop), $settings->{linespacing}{lc($loop->{type})});
            }
            else
            {
              #There's no element known of that type
              conf_report_gen_srv::Error("Unknown element found - type: " . $loop->{type});
            }
          }
          else
          {
            conf_report_gen_srv::Warning("Trying to create an element after a chapter - this is not allowed");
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
    conf_report_gen_srv::Error("Chapter \"" . $name . "\" couldn't be created -> caption is missing!!");
    $retString = "";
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
  #Debug("Creating list element: \"" . $name , "\"");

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
  #Debug("Set type of list to: " . $list->{subtype});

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
      #Debug("Found nested list");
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
      conf_report_gen_srv::Warning("Not supported element found in list: " . $loop->{type});
    }
  }
  #Delete the last nesting element after the list is finished
  pop @{$nesting};

  return  $retVal;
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

  #Debug("Creating list item");
  $indentation = GetIndentation($nesting) if(defined($nesting));

  if(defined($number) and $number == 0)
  {
      $indentation = " " x (length($indentation) - length(conf_report_gen::GetDefaultBullet()) - 1) . conf_report_gen::GetDefaultBullet();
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
  #Debug("Creating a paragraph: \"" . $name . "\"");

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
  if(defined($para->{conf_report_gen::GetLanguageSymbol('text')}))
  {
    #Fetch the content as array of broken lines
    conf_report_gen_srv::WrapIt($para->{conf_report_gen::GetLanguageSymbol('text')}, \$retVal, conf_report_gen::GetTextWidth(),
              $indentSample, $indentSampleSeq);
    return  $retVal;
  }
  else
  {
    conf_report_gen_srv::Error("Actual language (". conf_report_gen::GetDefaultLanguage() . ") isn't supported by element");
    return "";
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
  #Debug("Creating table: \"" . $name . "\"");

  #Check if cellspacing is defined
  $cellspacing = $table->{cellspacing} if(defined($table->{cellspacing}));

  #Check if the colwidths attribute was given
  if(defined($table->{colwidths}))
  {
    #Debug("Checking column widths");
    @colWidths  = @{$table->{colwidths}};
    $table->{numcol} = scalar @colWidths;
    #Check the column width array
    $colWidthError = CheckColWidth(\@colWidths);

    #If an error occured, the std. width will be used...
    if($colWidthError != 0)
    {
      conf_report_gen_srv::Warning("Correcting column width to default values (100% / number of columns for each column)");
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
          conf_report_gen_srv::Warning("Warning in table: " . $name);
          conf_report_gen_srv::Warning("  In row: " . $rowCount);
          conf_report_gen_srv::Warning("  Cell " . $loop . " is larger than configured...");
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

  #Debug("Creating table row");
  #Check settings
  $align        = $tr->{align}        if(defined($tr->{align}));
  $cellspacing  = $tr->{cellspacing}  if(defined($tr->{cellspacing}));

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
    conf_report_gen_srv::Error("Table cells are missing! Empty cells are added");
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
  my  ($td, $width, $border, $colName)  = @_;
  my  $lines                          = [];
  my  $loop;
  my  @temp                           = ();
  my  $tempLine                       = "";
  my  $borderChar                     = "";
  my  $spacing                        = "";
  my  $header                         = 0;
  my  $textWidth                      = 0;
  #Debug("Creating a table cell");

  #Check settings
  $borderChar = "|" if(!defined($border) and $border == 1);
  $spacing    = " " if(defined($td->{cellspacing}) and $td->{cellspacing} == 1);

  #Check if given element supports the actual language
  if(defined($td->{conf_report_gen::GetLanguageSymbol('text')}))
  {
    #Actual language is supported, wrap the content
    $textWidth = WrapIt($td->{conf_report_gen::GetLanguageSymbol('text')}, \@temp,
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
  return {
            -lines      =>  $lines,
            -header     =>  $header,
            -textwidth  =>  $textWidth,
            -numrow     =>  scalar(@{$lines}),
         };
}

1;
