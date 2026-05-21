package signals_std_conf_repgen_msr;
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
  my  ($self, $report) = @_;

  return <<EORBHEAD;
  <REPORT-HEAD>
   <REPORT-SUBJECT>
    <OVERALL-TITLE>ME(D)/EDC - 17</OVERALL-TITLE>
    <MAIN-TITLE>$report->{admindata}{compname}/$report->{admindata}{version}</MAIN-TITLE>
   </REPORT-SUBJECT>
   <COMPANIES>
    <COMPANY ROLE="MANUFACTURER">
      <LONG-NAME>Robert Bosch GmbH</LONG-NAME>
      <SHORT-NAME>bosch</SHORT-NAME>
      <TEAM-MEMBERS>
       <TEAM-MEMBER>
        <LONG-NAME>$report->{admindata}{support}{name}</LONG-NAME>
        <SHORT-NAME></SHORT-NAME>
        <DEPARTMENT>$report->{admindata}{support}{department}</DEPARTMENT>
       </TEAM-MEMBER>
      </TEAM-MEMBERS>
    </COMPANY>
   </COMPANIES>
  </REPORT-HEAD>
  <ADMIN-DATA>
   <LANGUAGE>en</LANGUAGE>
   <FORMATTER-CTRLS>
    <FORMATTER-CTRL SI="LOGO">bosch-logo.eps</FORMATTER-CTRL>
    <FORMATTER-CTRL SI="GRAPHIC">bosch-logo.eps</FORMATTER-CTRL>
    <FORMATTER-CTRL SI="COMPANY">bosch</FORMATTER-CTRL>
    <FORMATTER-CTRL SI="XREFSEE">omit</FORMATTER-CTRL>
    <FORMATTER-CTRL SI="NormalizeXDoc">integrate</FORMATTER-CTRL>
   </FORMATTER-CTRLS>
  </ADMIN-DATA>
EORBHEAD
}

####################################################################################################
# GetFooter
#   Returns the footer with contact information
####################################################################################################
sub GetFooter
{
  #No footer needed as in case of MSR, all information is in the COMPANY-DOC-INFO
  return "";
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
 # my  $caption;                                  //It is commented to remove the warning.
  my  $name                 = "";

  #Extract the chapter's name for debugging
  $name = $chapter->{name} if(defined($chapter->{name}));
  #signals_std_conf_repgen_srv::Debug("Creating MSR chapter: \"" . $name , "\"");

  #Check if the nesting array was previously defined
  $nesting  = [0] if(!defined($nesting));

  if(defined($chapter->{signals_std_conf_repgen::GetLanguageSymbol('caption')}) and
             $chapter->{signals_std_conf_repgen::GetLanguageSymbol('caption')} ne "")
  {

    my  $id = "";
    my  $sn = "";
    $id = " ID=" . $chapter->{id} if(defined($chapter->{id}) and $chapter->{id} ne "");
    $sn = "<SHORT-NAME>" . $chapter->{id} . "</SHORT-NAME>" if(defined($chapter->{id}) and $chapter->{id} ne "");
    #Increment the last chapter index
    ${$nesting}[-1]++;

    #Everything is fine - go ahead
    $retString  = "<CHAPTER" . $id  . "><LONG-NAME>" .
                  $chapter->{signals_std_conf_repgen::GetLanguageSymbol('caption')} . "</LONG-NAME>" . $sn;

   # push @{$toc}, " " x (scalar(@{$nesting}) -1 ). $caption; \\ commented to remove the warning
     push @{$toc}, " " x (scalar(@{$nesting}) -1 );

    
    #signals_std_conf_repgen_srv::Debug("Creating chapter: \"" . $chapter->{signals_std_conf_repgen::GetLanguageSymbol('caption')} . "\"");

    foreach $loop (@{$chapter->{contents}})
    {
      if(defined($loop->{type}))
      {
        #First, check if the element is a chapter
        if($loop->{type} eq "CHAPTER")
        {
          #Chall the chapter
          $retString = signals_std_conf_repgen_srv::Join($retString, GetChapter($self, $loop, $nesting, $toc), $settings->{linespacing}{chapter});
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
              $retString = signals_std_conf_repgen_srv::Join($retString, &{$functions->{$loop->{type}}}($loop), $settings->{linespacing}{lc($loop->{type})});
            }
            else
            {
              #There's no element known of that type
              signals_std_conf_repgen_srv::Error("Unknown element found - type: " . $loop->{type});
            }
          }
          else
          {
            signals_std_conf_repgen_srv::Warning("Trying to create an element after a chapter - this is not allowed");
          }
        }
      }
    }
    $retString .= "</CHAPTER>\n";
    #Delete the last nesting element after the chapter is finished
    if($gotChapter == 1)
    {
      pop @{$nesting};
    }
  }
  else
  {
    signals_std_conf_repgen_srv::Error("Chapter \"" . $name . "\" couldn't be created -> caption is missing!!");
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
  my  $listTypes  = {
                      UNNUMBER  =>  "",
                      NUMBER    =>  "",
                    };
  #Extract the list's name for debugging
  $name = $list->{name} if(defined($list->{name}));
  #signals_std_conf_repgen_srv::Debug("Creating list element: \"" . $name , "\"");

  #Check type of list
  $list->{subtype} = "UNNUMBER" if(!defined($list->{subtype}) or !defined($listTypes->{$list->{subtype}}));


  $retVal = "<LIST TYPE=\"" . $list->{subtype} . "\">\n";
  foreach $loop (@{$list->{contents}})
  {
    #Sub element is an item, fetch the content
    if($loop->{type} eq "ITEM")
    {
      $retVal .= "\n" . GetItem($loop, $nesting, $number) . "\n";
    }
    #Sub element is another list, fetch the content
    elsif($loop->{type} eq "LIST")
    {
      #signals_std_conf_repgen_srv::Debug("Found nested list");
      $retVal .= "<ITEM>\n" . GetList($loop, $nesting,) . "</ITEM>\n";
    }
    #Nothing that is allowed...
    else
    {
      signals_std_conf_repgen_srv::Warning("Not supported element found in list: " . $loop->{type});
    }
  }
  $retVal .= "\n</LIST>\n";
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

  #signals_std_conf_repgen_srv::Debug("Creating list item");
  $indentation = GetIndentation($nesting) if(defined($nesting));

  foreach $loop (@{$item->{contents}})
  {
    $retString  .=  "<ITEM>" . GetPara($loop, "") . "</ITEM>\n";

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
  #signals_std_conf_repgen_srv::Debug("Creating a paragraph: \"" . $name . "\"");

  #Is the actual language supported by this paragraph?
  if(defined($para->{signals_std_conf_repgen::GetLanguageSymbol('text')}))
  {
    #Fetch the content as array of broken lines
    $retVal = "<P>" . $para->{signals_std_conf_repgen::GetLanguageSymbol('text')} . "</P>\n";
    return  $retVal;
  }
  else
  {
    signals_std_conf_repgen_srv::Error("Actual language (". signals_std_conf_repgen::GetDefaultLanguage() . ") isn't supported by element");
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
  my  $border         = signals_std_conf_repgen::GetDefaultBorder();
  my  $align          = signals_std_conf_repgen::GetDefaultAlign();
  my  $totalwidth     = 0;
  my  $max            = 0;
  my  $tr;
  my  $td;
  my  $para;
  my  @row            = ();
  my  @colWidths      = ();
  my  $numCol         = 0;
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
  my  $id             = "";
  my  $sn             = "";
  my  $tCaption       = "";
  my  $tHeader        = "<THEAD>";
  my  $tBody          = "<TBODY>";



  #Extract the table's name for debugging
  $name = $table->{name} if(defined($table->{name}));
  $sn = "<SHORT-NAME>" . $name . "</SHORT-NAME>\n" if($name ne "");
  if(defined($table->{signals_std_conf_repgen::GetLanguageSymbol('caption')}))
  {
    $tCaption = "<TABLE-CAPTION><LONG-NAME>" .
                $table->{signals_std_conf_repgen::GetLanguageSymbol('caption')} .
                "</LONG-NAME>" . $sn . "</TABLE-CAPTION>\n" ;
  }
  #signals_std_conf_repgen_srv::Debug("Creating table: \"" . $name . "\"");

  #Check if the colwidths attribute was given
  if(defined($table->{colwidths}))
  {
    #signals_std_conf_repgen_srv::Debug("Checking column widths");
    @colWidths  = @{$table->{colwidths}};
    $table->{numcol} = scalar @colWidths;
    $numCol = signals_std_conf_repgen_srv::CountNumCol($table);
    #Check  column width array
    $colWidthError = signals_std_conf_repgen_srv::CheckColWidth(\@colWidths);

    #If an error occured, the std. width will be used...
    if($colWidthError != 0)
    {
      signals_std_conf_repgen_srv::Warning("Correcting column width to default values (100% / number of columns for each column)");
      #An error occured - use std. width of 100%/number of colums
      @colWidths  = split /,/,  ((int((GetTextWidth() - $numCol) / $numCol) . ",") x $numCol);
    }
  }
  else
  {
    #Create a list of widths for each column as none are given by the user
    $numCol = signals_std_conf_repgen_srv::CountNumCol($table);
    @colWidths  = split /,/,  ((int((GetTextWidth() - $numCol) / $numCol) . ",") x $numCol);
    $table->{numcol} = $numCol;
  }

  #Check settings
  $border = $table->{border}  if(defined($table->{border}) and $table->{border} =~ /0|1/);
  $align  = $table->{align}   if(defined($table->{align}));

  #After checking the colwidths for correctness, convert them to character based values
# Commented by: hmn2fe @ 2011-06-21 14:48:33
#   ConvertColWidthsText(\@colWidths, signals_std_conf_repgen::GetTextWidth() - $border);

  $retVal = "<TABLE>" . $tCaption . "\n<TGROUP COLS=\"" . $numCol . "\">\n";
  for (my $i = 1; $i <= $numCol; $i++)
  {
    $retVal .=  '<COLSPEC COLNUM="' . $i . '" COLNAME="col' . $i . '" COLWIDTH="' .
                $colWidths[$i-1] . '*"/>' . "\n";
  }
  my  $rowCount = 0;
  foreach $tr (@{$table->{contents}})
  {
    #Copy the cellspacing information to the TR unless it's defined there already
    $tr->{cellspacing}  = $cellspacing  unless(defined($tr->{cellspacing}));
    $tr->{align}        = $align        unless(defined($tr->{align}));
    $tr->{border}       = $border       unless(defined($tr->{border}));

    #Fetch the TR
    my ($cnt, $isHeader) = GetTR($tr, $border, $align, \@colWidths);
    if($isHeader)
    {
      if($rowCount == 0)
      {
        $tHeader .= $cnt;
      }
      else
      {
        signals_std_conf_repgen_srv::Error("Only the first row in a table is allowed to be a header - ignoring row " .
              ($rowCount+1) . " in table \"" . $name . "\"\n");
      }
    }
    else
    {
      $tBody .= $cnt;
    }
    $rowCount++;
  }
  $tHeader .= "</THEAD>";
  $tBody .= "</TBODY>";
  $retVal .= $tHeader . "\n" . $tBody . "\n</TGROUP></TABLE>\n";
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
  my  $retVal     = "";
  my  $tdLoop;
  my  $colCount   = 0;
  my  $header     = 0;
  #signals_std_conf_repgen_srv::Debug("Creating table row");
  #Check settings
  $align        = $tr->{align}        if(defined($tr->{align}));
  #First run for checking if TDs are missing, loop all TDs and check if the same number of TDs
  #exists as set in colWidths
  $colCount = 0;
  foreach $tdLoop (@{$tr->{contents}})
  {
    $colCount++ if(defined($tdLoop->{type}) and $tdLoop->{type} =~ /(TD)|(TH)/);
    $header = 1 if(defined($tdLoop->{type}) and $tdLoop->{type} eq "TH");
  }

  if($colCount < scalar(@{$colWidths}))
  {
    signals_std_conf_repgen_srv::Error("Table cells are missing! Empty cells are added");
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
  $colCount = 1;
  $retVal = "<ROW>\n";
  #Loop and fetch all TDs
  foreach $tdLoop (@{$tr->{contents}})
  {
    if(defined($tdLoop->{type}) and $tdLoop->{type} =~ /(TD)|(TH)/)
    {
      #Copy TR settings to TD unless they are already defined
      $tdLoop->{align}       = $align unless(defined($tdLoop->{align}));
      #Call the TD function and store into the pointer to the line array
      $retVal .= GetTD($tdLoop, "col" . $colCount++);
    }
  }
  $retVal .= "</ROW>\n";

  return  ($retVal, $header);
}

####################################################################################################
# GetTD
# Returns one table cell
# $_[0] Hash containing the cell
# $_[1] Name of the column
# Returns the string for one table cell
####################################################################################################
sub GetTD
{
  my  ($td, $colName)  = @_;
  my  $align  =  "";
  #signals_std_conf_repgen_srv::Debug("Creating a table cell");
  $align = " ALIGN=\"" . uc($td->{align}) . "\"";
  return  "<ENTRY COLNAME=\"" . $colName . "\"" . $align . "><P>" .
          $td->{signals_std_conf_repgen::GetLanguageSymbol('text')} .
          "</P></ENTRY>\n";
}

1;
