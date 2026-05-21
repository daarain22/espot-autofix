
####################################################################################################
# Script used to generate configuration files for INJVLVPS_CONCJ module:
# - injvlvps_concj_auto_conf.h
####################################################################################################
package injvlvps_concj_process;
require Exporter;

use conf_process;

use strict;

my $INJVLVPS_CONCJ_CONFIG_SCRIPT_VERSION='injvlvps_concj_process.pm@@\main\basis\b_CORE\4';
#
# Local variables inerited by the main program.
#
my $gen_headers_target;
my $flist_gen_headers;
my $self_store_dir;       # storage location of the the perl module itself.

####################################################################################################
# Global variables
####################################################################################################
my @hashGenerateFiles;                             # Array for filenames and contents to generate
my @arrOfSpi;
my @arrOfOSRequirements;

my $hfile;                      # String to be filled with data for injvlvps_concj_auto_conf.h

my $injvlvps_concj_template_conf_h = "injvlvps_concj_template_conf.ht";

####################################################################################################
# Default configuration values
####################################################################################################

my %gen_files = ( "headers"  => [ "injvlvps_concj_auto_conf.h" ] );

####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "INJVLVPS_CONCJ";
}

sub Register
{

    my $target_path_arr = $_[1];
       $self_store_dir  = $_[2];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file;

    $gen_headers_target   = $$target_path_arr[1];   # ($_[1])->[1]
    if ($genfilelists)
    {
        $flist_gen_headers  = $$flist_arr[1];       # ($_[4])->[1]

        @additional_files = @{$gen_files{"headers"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_headers_target$1/;
        }
        push @{$flist_gen_headers}, @additional_files;
    }
}

####################################################################################################
# Set Globals
####################################################################################################
sub SetGlobals
{
    # Nothing to do here
}


####################################################################################################
# Forward method
####################################################################################################
#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------

sub Forward
{
    my %hashNodeINJVLVPS_CONCJ;

	my $InjVlvPs_ConCJData_s;
	my $temp;
	
	
    ################################################################################################
    # Initialize hashes with configuration template files
    ################################################################################################
    open(HFile, "< $self_store_dir/$injvlvps_concj_template_conf_h")
         or conf_process::Exit(
                "\nERROR (INJVLVPS_CONCJ)\n" .
                "Template file $self_store_dir/$injvlvps_concj_template_conf_h not existing"
            );
    {
        local $/;
        $hfile = <HFile>;
    }
    close(HFile);

    ################################################################################################
    # Evaluate the XML-File
    ################################################################################################

    # **********************************************************************************************
    # check if INJVLVPS_CONCJ-node exists, otherwise there is maybe no XML-File
    # **********************************************************************************************
    $hashNodeINJVLVPS_CONCJ{INJVLVPS_CONCJ} = conf_process::Pop("INJVLVPS_CONCJ");
       
    # ******************************************************************************************
    # Enable DCDC-Converter during initialization
    # ******************************************************************************************
	$InjVlvPs_ConCJData_s   = "";
	
	if(exists $hashNodeINJVLVPS_CONCJ{INJVLVPS_CONCJ}{INJVLVPS_CONCJ_ENDC_INI})
	{
		$InjVlvPs_ConCJData_s  = "#define INJVLVPS_CONCJ_ENDC_INI\t";
		$InjVlvPs_ConCJData_s .=  $hashNodeINJVLVPS_CONCJ{INJVLVPS_CONCJ}{INJVLVPS_CONCJ_ENDC_INI}{content};
		$InjVlvPs_ConCJData_s .=  "u";
	}
	
    # **********************************************************************************************
    # create injvlvps_concj_auto_conf.h 
    # **********************************************************************************************
	$temp="</INJVLVPS_CONCJ_PERL/>";	
    $hfile =~ s/$temp/$InjVlvPs_ConCJData_s/;	

    @hashGenerateFiles = (
        {
            FILE => $gen_headers_target . $gen_files{"headers"}[0],
            CONTENT => "$hfile",
        }
    );

}

####################################################################################################
# Handle generation process of specified array of files.
#
# Function is used to handle gneration process of files which have to be generated for this module.
#
# \param   none
# \return  void
# \retval  none
####################################################################################################
sub Generate
{
    my $name;

    # Loop through all files which have to be generated
    foreach $name (@hashGenerateFiles)
    {
       conf_process::GenerateFile($name->{FILE}, $name->{CONTENT});
    }
}

####################################################################################################
# C h e c k  I f  V a l u e  I s  A  N u m b e r
# This function checks if the parameter which is transfered is a number
# Otherwise a error message is prompted
#
# $Number: parameter which is transfered (Tabs and spaces are removed)
# $ErrorMessage: Error Message, if transfered parameter is no number
####################################################################################################
sub CheckIfValueIsANumber()
{
    my $Number;
    my $ErrorMessage;
    my $return;

    $return = 0;

    ($Number, $ErrorMessage)=@_;
    $Number =~ s/\s//g;    #replaces all blanks, Tabs that are between the XML-Tags
	
    if ($Number =~ m/\b([+-]?\d+)\b/)
    {
        if (abs($Number) ne $1)
        {   #Maybe content of the tag are several words
            conf_process::Exit(
                        "\nERROR (INJVLVPS_CONCJ)\n" .
                        "\"$Number\" $ErrorMessage"
                    );
        }
        else
        {
            $return=$Number;
        }
    }
    else
    {
        conf_process::Exit(
                    "\nERROR (INJVLVPS_CONCJ)\n" .
                    "\"$Number\" $ErrorMessage"
                );
    }
    return ($return);
}

#sub numerisch {$a <=> $b};

####################################################################################################
# Anonymous function
####################################################################################################
{
  1;
}
