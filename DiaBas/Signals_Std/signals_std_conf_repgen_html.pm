package signals_std_conf_repgen_html;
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
# GetRBHead
# Returns the Robert Bosch header
# $_[0] Report object
# Returns the Robert Bosch header
####################################################################################################
sub GetRBHead
{
  my  ($self) = @_;
  return "<table width=\"100%\" border=\"1\" cellspacing=\"2\" cellpadding=\"2\">" .
          "  <tr>\n".
          "    <th>(C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART</th>\n".
          "  </tr>\n".
          "  <tr>\n".
          "    <th>BOSCH Core</th>\n".
          "  </tr>\n".
          "</table>\n";
}

##########################################################################################
# GetFooter
#   Returns the footer with contact information
##########################################################################################
sub GetFooter
{
  my  ($report) =  @_;
  my  $retString = "";
  $retString  = "<table width=\"100%\" border=\"0\">" .
                "<tr><th colspan=\"2\">Support contact:</th></tr>" .
                "<tr><td>Name:</td><td>" . $report->{admindata}->{support}->{name} . "</td></tr>" .
                "<tr><td>Phone:</td><td>" . $report->{admindata}->{support}->{phone} . "</td></tr>" .
                "<tr><td>e-mail:</td><td>" . $report->{admindata}->{support}->{mail} . "</td></tr>";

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
  my  ($chapter, $nesting, $toc)  = @_;
  my  $retString            = "";
  my  $loop;
  my  $gotChapter           = 0;
  my  $caption;
  my  $name                 = "";

  #Extract the chapter's name for debugging
  $name = $chapter->{name} if(defined($chapter->{name}));
  #conf_report_gen_srv::Debug("Creating chapter: \"" . $name , "\"");

  #Check if the nesting array was previously defined
  $nesting  = [0] if(!defined($nesting));

  if(defined($chapter->{GetLanguageSymbol('caption')}) and
             $chapter->{GetLanguageSymbol('caption')} ne "")
  {
    $retString  = "<CHAPTER><LONG-NAME>" . $chapter->{GetLanguageSymbol('caption')} .
                  "</LONG-NAME>";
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


    $retString .= "</CHAPTER>\n";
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
  my  $type     = "";
  #Extract the list's name for debugging
  $name = $list->{name} if(defined($list->{name}));
  #conf_report_gen_srv::Debug("Creating list element: \"" . $name , "\"");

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
  #conf_report_gen_srv::Debug("Set type of list to: " . $list->{subtype});


  if($list->{subtype} eq "NUMBER")
  {
    $type = "ol";
  }
  else
  {
    $type = "ul";
  }
  $retVal = "<$type>\n";
  foreach $loop (@{$list->{contents}})
  {
    #Sub element is an item, fetch the content
    if($loop->{type} eq "ITEM")
    {
      $retVal .= GetItem($loop, $nesting, $number);
    }
    #Sub element is another list, fetch the content
    elsif($loop->{type} eq "LIST")
    {
      #conf_report_gen_srv::Debug("Found nested list");
      $retVal .= "<li>" . GetList($loop, $nesting,) . "</li>";
    }
    #Nothing that is allowed...
    else
    {
      Warning("Not supported element found in list: " . $loop->{type});
    }
  }
  $retVal .= "</$type>\n";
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

  #conf_report_gen_srv::Debug("Creating list item");
  $indentation = GetIndentation($nesting) if(defined($nesting));

  foreach $loop (@{$item->{contents}})
  {
    $retString  .=  "<li>" . GetPara($loop, "") . "</li>\n";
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
  #conf_report_gen_srv::Debug("Creating a paragraph: \"" . $name . "\"");

  #Is the actual language supported by this paragraph?
  if(defined($para->{GetLanguageSymbol('text')}))
  {
    #Fetch the content as array of broken lines
    $retVal = "<P>" . $para->{GetLanguageSymbol('text')} . "</P>\n";
    return  $retVal;
  }
  else
  {
    Error("Actual language (". GetDefaultLanguage() . ") isn't supported by element");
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
  #conf_report_gen_srv::Debug("Creating table: \"" . $name . "\"");

  #Check if cellspacing is defined
  $cellspacing = $table->{cellspacing} if(defined($table->{cellspacing}));

  #Check if the colwidths attribute was given
  if(defined($table->{colwidths}))
  {
    #conf_report_gen_srv::Debug("Checking column widths");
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

  #conf_report_gen_srv::Debug("Creating table row");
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
  elsif(GetFormatType() eq "text")
  {
    #hmn2fe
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
  #conf_report_gen_srv::Debug("Creating a table cell");

  $colName = "col0" if(!defined($colName));
  $lines =  "<td>" . $td->{GetLanguageSymbol('text')} .
            "</td>\n";
  return {
            -lines      =>  $lines,
            -header     =>  $header,
            -textwidth  =>  $textWidth,
            -numrow     =>  scalar(@{$lines}),
         };
}

1;
