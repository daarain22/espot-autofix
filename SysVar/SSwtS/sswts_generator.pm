#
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

package sswts_generator;

#- pragmas and packages
use strict;
use conf_msr_gen;
use Exporter;
use Data::Dumper;

####################################################################################################
# Global variables
####################################################################################################

#Hash with all arrays of all replacement strings for MSR generation
my  $PaVaStReplaces = {
                        'MSRSW'                     => ['DOCU_NAME', 'CATEGORY', 'REV_LABEL',
                                                        'DATE'],
                        'SW-CALPRM'                 => ['LONGNAME','CALPRM'],
                        'SW-CALPRM-STRUCT'          => ['SHORTNAME'],
                        'SW-CALPRM-REF'             => ['CALPRM-REF'],
                        'SW-CALPRM-REFS'            => ['CALPRM-REF'],
                        'SW-INSTANCE-TREE'          => ['REF-NAME', 'CATEGORY'],
                        'SW-INSTANCE-STRUCT'        => ['REF-NAME_INS'],
                        'SW-INSTANCE'               => ['REF-NAME_INS', 'VALUE'],
                        'SW-DATA-CONSTR'            => ['SHORT-NAME','LOWERLIM','UPPERLIM'],
                        'SW-DATA-CONSTR-REF' =>        ['DATA-CONSTR']
                      };

# Variables for PaVaLa generation
my $pavalafile;
my @pavalaData_a;
my $sswts_msr_gen;

# Create new instance of 'conf_msr_gen'
$sswts_msr_gen = conf_msr_gen->New(
                                sw_feature_long_name            => "Software Switch Service",
                                sw_feature_category             => "FCT",
                                sw_feature_interface_short_name => "SSwtS_SetSwt",
                                conf_msr_gen_interface_version  => 1
                               );

####################################################################################################
# CreateFileContent
#     Creates the content of auto_pavast.xml and auto_pacoin.xml files
# $_[0] Pointer to configuration hash
# $_[1] Pointer to report hash to create auto_pavast.xml and auto_pacoin.xml files
####################################################################################################

sub CreateFileContent()
{
    my ($Report, @PtCreateHash) = @_;

    #Create PaVast and PaCoIn
    Create_PaVaSt_PaCoIn($Report, @PtCreateHash);
}

####################################################################################################
# Create PaVaSt and PaCoIn
#     Creates the content of the PaVaSt and PaCoIn files.
# $_[0] Pointer to hash with all signals
# $_[1] Pointer to report hash which carries the PaVaSt and PaCoIn file content
####################################################################################################

sub Create_PaVaSt_PaCoIn
{
    my ($PtReport, @SSwtSStruct) = @_;

    my $replace;
    my $name;
    my $SSwtS_parRaw;
    my $SSwtS_parStruct;
    my $Initial_value;
    my $SID;
    my @ApplVal = (0,0,255);
    my $ApplValRaw;
    my $DflVal;
    my $LowLim;
    my $HiLim;
    my $DataCon;
    my $globaltype = "SSwtS_swtGlbTyp_C";
    my $TotalEleNum = @SSwtSStruct;

####################################################################################################
# Initialisation for Pavast file
####################################################################################################

    # Initialisation of pavast content
    $PtReport->{pavast} = "<!--MSRSW-->";

    # Add the MSRSW main component
    Add_MSR_Element($PtReport, "pavast", "MSRSW",
                   ["Software Switch Service","PaVaSt", "0.0.0", GetDate(1)]);

    # Add SW-SYSTEM
    $replace = $PtReport->{msr_template}->{'SW-SYSTEM'};
    $PtReport->{pavast} =~ s/<!--SW-SYSTEM-->/$replace/;

    # Add SW-DATA-DICTIONARY-SPEC
    $replace = $PtReport->{msr_template}->{'SW-DATA-DICTIONARY-SPEC'};
    $PtReport->{pavast} =~ s/<!--SW-DATA-DICTIONARY-SPEC-->/$replace/;

    # Add SW-COMPONENT-SPEC for export interface
    Add_MSR_Element($PtReport, "pavast", "SW-COMPONENT-SPEC", []);
    Add_MSR_Element($PtReport, "pavast", "SW-FEATURE", []);
    Add_MSR_Element($PtReport, "pavast", "SW-FEATURE-INTERFACE", []);

    # Global switch type
    Add_MSR_Element($PtReport, "pavast", "SW-CALPRM", ["Global switch type", $globaltype]);

    #Add infos about signal names to pavala array
    push @pavalaData_a, {
         'LONG-NAME'  => {
                          'EN' =>  "Global switch type : 1 = value from Eep, 2 = value from application",
                          'DE' =>  "Globaler Schaltertyp : 1 = Wert aus Eep, 2 = Wert aus Applikation",
                          'FR' =>  "Global switch type : 1 = value from Eep, 2 = value from application",
                          'IT' =>  "Global switch type : 1 = value from Eep, 2 = value from application",
                         },
         'SHORT-NAME'          =>  "$globaltype",
         'CATEGORY'            =>  'VALUE',
    };


    # Remove the second instance of SW-CALPRM
    $replace = "";
    $PtReport->{pavast} =~ s/<!--SW-CALPRM-->/$replace/;

    # Data constraint reference for global switch type
    Add_MSR_Element($PtReport, "pavast", "SW-DATA-CONSTR-REF", ["SSwtS_swtGlbTyp_C_W_CNS"]);

    # Switch values in a structure
    Add_MSR_Element($PtReport, "pavast", "SW-CALPRM-STRUCT", ["SSwtS_Val"]);

    #Add infos about signal names to pavala array
    push @pavalaData_a, {
         'LONG-NAME'  => {
                          'EN' =>  "Structure of values for software switches",
                          'DE' =>  "Struktur von Werten für Software Schalter",
                          'FR' =>  "Structure of values for software switches",
                          'IT' =>  "Structure of values for software switches",
                         },
         'SHORT-NAME'          =>  "SSwtS_Val",
         'CATEGORY'            =>  'STRUCTURE',
    };

    # Add the definition of data constraint in the PaVaSt file
    Add_MSR_Element($PtReport, "pavast", "SW-DATA-CONSTR", ["SSwtS_swtGlbTyp_C_W_CNS", "1", "2"]);

    # Feature owned elements
    Add_MSR_Element($PtReport, "pavast", "SW-CALPRM-REF", [$globaltype]);
    Add_MSR_Element($PtReport, "pavast", "SW-CALPRM-REF", ["SSwtS_Val"]);

    # Export interface
    Add_MSR_Element($PtReport, "pavast", "SW-CALPRM-REFS", [$globaltype]);
    Add_MSR_Element($PtReport, "pavast", "SW-CALPRM-REFS", ["SSwtS_Val"]);

####################################################################################################
# Initialisation for Pacoin file
####################################################################################################

    # Initialisation of pacoin content
    $PtReport->{pacoin} = "<!--MSRSW-->";

    # Add the MSRSW main component
    Add_MSR_Element($PtReport, "pacoin", "MSRSW",
                   ["Software Switch Service","PaCo", "0.0.0", GetDate(1)]);

    # Add SW-SYSTEM
    $replace = $PtReport->{msr_template}->{'SW-SYSTEM'};
    $PtReport->{pacoin} =~ s/<!--SW-SYSTEM-->/$replace/;

    $replace = "";
    $PtReport->{pacoin} =~ s/<!--SW-DATA-DICTIONARY-SPEC-->/$replace/;
    $PtReport->{pacoin} =~ s/<!--SW-COMPONENT-SPEC-->/$replace/;

    # Add SW-INSTANCE
    Add_MSR_Element($PtReport, "pacoin", "SW-INSTANCE-SPEC", []);
    Add_MSR_Element($PtReport, "pacoin", "SW-INSTANCE-TREE", []);

    # Add the element global switch type
    Add_MSR_Element($PtReport, "pacoin", "SW-INSTANCE", [$globaltype, "1"]);

    # Remove the second instance of SW-INSTANCE
    $replace = "";
    $PtReport->{pacoin} =~ s/<!--SW-INSTANCE-->/$replace/;

    # Add the element global switch type
    Add_MSR_Element($PtReport, "pacoin", "SW-INSTANCE-STRUCT", ["SSwtS_Val"]);

    # No elements, create dummy switch value
    if($TotalEleNum == 0)
    {
        #####################################
        # Generate contents of Pavast file  #
        #####################################

        # switch values
        Add_MSR_Element($PtReport, "pavast", "SW-CALPRM", ["Dummy switch value", "SSwtS_swtDummy_C"]);

        #Add infos about signal names to pavala array
        push @pavalaData_a, {
             'LONG-NAME'  => {
                              'EN' =>  "Dummy switch value",
                              'DE' =>  "Dummy Schalter Wert",
                              'FR' =>  "Dummy switch value",
                              'IT' =>  "Dummy switch value",
                             },
             'SHORT-NAME'          =>  "SSwtS_swtDummy_C",
             'CATEGORY'            =>  'VALUE',
        };

        # Remove the second instance of SW-CALPRM
        $replace = "";
        $PtReport->{pavast} =~ s/<!--SW-DATA-CONSTR-REF-->/$replace/;

        #####################################
        # Generate contents of Pacoin file  #
        #####################################

        # Add the element "value"
        Add_MSR_Element($PtReport, "pacoin", "SW-INSTANCE", ["SSwtS_swtDummy_C", "0"]);

    }

    # Generation of PaVaSt and PaCoIn files
    foreach $name(@SSwtSStruct)
    {

####################################################################################################
# Generate contents of Pavast file
####################################################################################################

        # Remove the leading or trailing space from the parameter structure
        $SSwtS_parRaw = $name->{SSWTS_APPL}->{content};
        $SSwtS_parRaw =~ s/\s+//g;

        #Add infos about signal names to pavala array
        push @pavalaData_a, {
             'LONG-NAME'  => {
                              'EN' =>  "Value of the switch $SSwtS_parRaw",
                              'DE' =>  "Wert des Schalters $SSwtS_parRaw",
                              'FR' =>  "Value of the switch $SSwtS_parRaw",
                              'IT' =>  "Value of the switch $SSwtS_parRaw",
                             },
             'SHORT-NAME'          =>  "$SSwtS_parRaw",
             'CATEGORY'            =>  'VALUE',
        };

        #Default value, lower limit and upper limit for application values
        if(defined $name->{SSWTS_APPL_VAL})
        {
            # Collect the contents and remove the spaces
            $ApplValRaw = $name->{SSWTS_APPL_VAL}->{content};
            $ApplValRaw =~ s/\s+//g;

            # Split the contents into an array of 3 elements
            @ApplVal = split(/,/,$ApplValRaw);

            # Default value is 0 if not specified
            if($ApplVal[0] eq "")
            {
                $DflVal = 0;
            }
            else
            {
                $DflVal = $ApplVal[0];
            }

            # Lower limit is 0 if not specified
            if($ApplVal[1] eq "")
            {
                $LowLim = 0;
            }
            else
            {
                $LowLim = $ApplVal[1];
            }

            # Upper limit is 255 if not specified
            if($ApplVal[2] eq "")
            {
                $HiLim = 255;
            }
            else
            {
                $HiLim = $ApplVal[2];
            }
        }
        # Application values not specified
        else
        {
            # Take default values
            $DflVal = 0;
            $LowLim = 0;
            $HiLim = 255;
        }


        # switch values
        Add_MSR_Element($PtReport, "pavast", "SW-CALPRM", ["Switch value", $SSwtS_parRaw]);

        # Data constraint for the application value
        $DataCon = $SSwtS_parRaw."_W_CNS";

        # Data constraint reference for global switch type
        Add_MSR_Element($PtReport, "pavast", "SW-DATA-CONSTR-REF", [$DataCon]);

        # Add the definition of data constraint in the PaVaSt file
        Add_MSR_Element($PtReport, "pavast", "SW-DATA-CONSTR", [$DataCon, $LowLim, $HiLim]);

####################################################################################################
# Generate contents of Pacoin file
####################################################################################################

        # Add the element "value"
        Add_MSR_Element($PtReport, "pacoin", "SW-INSTANCE", [$SSwtS_parRaw, $DflVal]);

    }# End of for loop


    # Start creating PaVaLa structures
    $sswts_msr_gen->AddPavalaElements(\@pavalaData_a);

    #Clear PaVaSt and PaCoIn of comments
    $PtReport->{pavast} =~ s/<!--.*-->//g;
    $PtReport->{pacoin} =~ s/<!--.*-->//g;

} # End of function Create_PaVaSt_PaCoIn

####################################################################################################
# Create_CalPrm
#   Returns the content of an MSR element - type is given via $_[1] - with the content filled
#   by the array of strings given by $_[2]. The order of this array must keep to the order of
#   the hash definition given in $PaVaStReplaces
# $_[0] Pointer to report array with MSR template
# $_[1] Type of MSR element
# $_[2] Array with the content that will be filled in into the MSR element
####################################################################################################

sub Create_MSR_Element
{
    my  $PtReport = $_[0];      #Pointer to report array with MSR template
    my  $element  = $_[1];      #Type of MSR element
    my  $content  = $_[2];      #Array with the content that will be filled in into the MSR element
    my  $index    = 0;          #Counter for the second array
    my  $search;                #Search string
    my  $replace;               #Replace string
    my  $retVal;                #Return value that contains the MSR element as a string

    if(exists($PtReport->{msr_template}->{$element}))
    {
        $retVal = $PtReport->{msr_template}->{$element};
        foreach $search (@{$PaVaStReplaces->{$element}})
        {
            $replace = $$content[$index++];
            $retVal =~ s/##$search##/$replace/;
        }
    }
    else
    {
        $retVal = "";
    }
    return $retVal;
}

####################################################################################################
# Add_MSR_element
#   Adds an MSR element to the pavast or pacoin key of the report hash
# $_[0] Pointer to report array with MSR template
# $_[1] Name of key - either "pavast" or "pacoin"
# $_[2] Type of MSR element
# $_[3] Array with the content that will be filled in into the MSR element
####################################################################################################

sub Add_MSR_Element
{
    my  $PtReport = $_[0];      #Pointer to report array with MSR template
    my  $fileType = $_[1];
    my  $element  = $_[2];      #Type of MSR element
    my  $content  = $_[3];      #Array with the content that will be filled in into the MSR element
    my  $index    = 0;          #Counter for the second array
    my  $search;                #Search string
    my  $replace;               #Replace string

    $search = "<!--" . $element . "-->";
    $replace = Create_MSR_Element($PtReport, $element, $content);
    $PtReport->{$fileType} =~ s/$search/$replace/;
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

####################################################################################################
# Returns complete contents of "sswts_auto_pavala.xml" as a string.
#
# \return  String
# \retval  $strPavalaFile_s       Contents of "sswts_auto_pavala.xml"
####################################################################################################
sub GetPavalaFile
{
    my  ($lang)  = @_;

    # Contents of "sswts_auto_pavala.xml"
    my $strPavalaFile_s = $sswts_msr_gen->GetPaVaLa("$lang");

    return $strPavalaFile_s;
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}

__END__
