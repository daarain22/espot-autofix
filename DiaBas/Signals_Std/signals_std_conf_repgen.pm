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
####################################################################################################
# Conf Report Generator - generates a report file based on a report in form of a hash
#   The report can be created in the following formats:
#   - Text
#   - HTML
#   - MSR Report
####################################################################################################
package signals_std_conf_repgen;

use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# Global variables
####################################################################################################
#Hash for mapping the language switch to the appropriate hash keys in the elements
my  $NAME       =   "Conf Report Generator";
my  $SHORTNAME  =   "CRG";
my  $VERSION    =   "0.3.0";
my  $DATE       =   "2011-06-20";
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
  formattype_sub      =>  "",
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
                              text        =>  "",
                              html        =>  "",
                              msr         =>  "",
                            };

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


    # print STDOUT Dumper($report->{settings}) . "\n";

  #Init the report
  $report->{toc} = [];
  #Copy all settings from the report
  foreach my $loopSettings (keys %{$settings})
  {
   # print STDOUT  "Checking setting: " . $loopSettings . "\n";
    if(defined($report->{settings}{$loopSettings}) and $report->{settings}{$loopSettings} ne "")
    {
      if(CheckSetting($loopSettings, $report->{settings}{$loopSettings}) == 1)
      {
        $settings->{$loopSettings} = $report->{settings}{$loopSettings};
      }
      else
      {
        print STDOUT  "The value of setting \"" . $loopSettings .
                      "\" is not valid and therefore the default value \"" .
                      $settings->{$loopSettings} . "\" being used.\n";
      }
    }
  }

  my  $package = "signals_std_conf_repgen_" . GetFormatType();


 # print STDOUT ("Format package is: " . $package . "\n");

  $package->StoreSettings($settings);

  #Check if we are in debug mode
  #SetDebug(1) if(defined($report->{debug}) and defined($IsDebug->{$report->{debug}}));

  #Debug("Creating report content...");
  #Debug("  Adding RB Header");
  if(GetFormatType() eq "text")
  {
    $retString =  $package->GetRBHead() .
                  signals_std_conf_repgen_srv::Underline(
                            $report->{admindata}->{compname} .
                            " (Version: " . $report->{admindata}->{version} . ") " .
                            " configuration report, run \@ " . signals_std_conf_repgen_srv::GetDate(3)
                          ) . "\n" .
                  signals_std_conf_repgen_srv::Underline("Table of contents") . "##INDEX##\n\n\n";
  }
  elsif(GetFormatType() eq "html")
  {
    $retString = "<html><body>"
  }
  elsif(GetFormatType() eq "msr")
  {
    # print STDOUT Dumper($settings) . "\n";
    $retString = '<?xml version="1.0" encoding="iso-8859-1"?>' . "\n";
    if($settings->{formattype_sub} eq "msr_report")
    {
      $retString  .=  '<!DOCTYPE MSRREP PUBLIC "-//MSR//DTD MSR REPORT DTD:V2.2.2:XML:MSRREP.DTD//EN" "msrrep_v222.xml.dtd">' . "\n" .
                      '<MSRREP PUBID="-//MSR//DTD MSR REPORT DTD:V2.2.2:XML:MSRREP.DTD//EN" F-PUBID="-//MSR//DTD MSR REPORT DTD:V2.2.2:XML:MSRREP.DTD//EN">' . "\n".
                      $package->GetRBHead($report) . "\n  <REPORT-BODY>\n";

    }
    else
    {

      $retString .= '<!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN" "msrsw_v222_rb17.xml.dtd">' . "\n".
                    '  <MSRSW>' . "\n".
                    '    <CATEGORY>Fs</CATEGORY>' . "\n".
                    "    <SW-SYSTEMS>\n".
                    "      <SW-SYSTEM>\n".
                    "        <LONG-NAME>EDC/ME(D)</LONG-NAME>\n".
                    "        <SHORT-NAME>MEDC17</SHORT-NAME>\n".
                    "        <SW-COMPONENT-SPEC>\n".
                    "          <SW-COMPONENTS>\n".
                    "            <SW-FEATURE>\n".
                    "              <LONG-NAME>" . $report->{admindata}{compname} . "</LONG-NAME>\n".
                    "              <SHORT-NAME>" . $report->{admindata}{compname} . "</SHORT-NAME>\n".
                    "              <CATEGORY>FCT</CATEGORY>\n".
                    "              <SW-FEATURE-VARIANT>\n".
                    "                <SHORT-NAME>" . $report->{admindata}{compname} . "</SHORT-NAME>\n".
                    "              </SW-FEATURE-VARIANT>\n".
                    "              <SW-FEATURE-DEF>\n";
    }
  }

  #Debug("  Adding content");
  foreach $loop (@{$report->{contents}})
  {
    $retString  =  signals_std_conf_repgen_srv::Join($retString, $package->GetChapter($loop, $nesting, $report->{toc}), $settings->{linespacing}{chapter});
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
    $retString .= "</body></html>"
  }
  elsif(GetFormatType() eq "msr")
  {
    #Different handling for report/fs
    if($settings->{formattype_sub} eq "msr_report")
    {
      $retString  .=  "  </REPORT-BODY>\n</MSRREP>\n";
    }
    elsif($settings->{formattype_sub} eq "msr_fs")
    {
      $retString .= "              </SW-FEATURE-DEF>\n".
                    "            </SW-FEATURE>\n".
                    "          </SW-COMPONENTS>\n".
                    "        </SW-COMPONENT-SPEC>\n".
                    "      </SW-SYSTEM>\n".
                    "    </SW-SYSTEMS>\n".
                    "  </MSRSW>\n";
    }
  }



  #Debug("Adding support contact");
  if(defined($report->{admindata}))
  {
    $retString .= $package->GetFooter($report);
  }
  #Debug("...done");
  return $retString;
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


sub CheckSetting
{
  my  ($setting, $value)  = @_;

  if($setting eq "formattype")
  {
    if(defined($allowedFormatTypes->{$value}))
    {
      return 1;
    }
    else
    {
      return 0;
    }
  }
  return 1;
}



####################################################################################################
# Anonymous function
####################################################################################################
{
  1;
}
