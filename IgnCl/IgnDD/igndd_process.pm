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

package igndd_process;
require Exporter;

use conf_process;

use strict;
use warnings;



####################################################################################################
# Local variables inerited by the main program.
####################################################################################################

my $gen_headers_target;
#my $gen_report_target;
my $flist_gen_headers;
my $self_store_dir;       # storage location of the the perl module itself.


####################################################################################################
# Global variables
####################################################################################################

my @hashGenerateFiles;                             # Array for filenames and contents to generate

my $hfile;                                         # String to be filled with data for igndd_conf.h

my $Igndd_template_confh = "Igndd_conf.ht";



####################################################################################################
# Files to generate
####################################################################################################

my %gen_files = ( "headers"  => [ "igndd_auto_conf.h"]);
#
#
# If you don't create for example pavastfiles in this module you don't need to access to the
# hash key 'pavast'
#




#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return "IGNDD";
}




#---------------------------------------------------------------------------------------------------
# Register
#
# Get the target paths of the different file types which can be created in this module;
# Append the files which will be created in this file in the corresponding filelists;
# List all push intentions here.
#---------------------------------------------------------------------------------------------------
sub Register
{
    #   $_[0] is self;
    my $target_path_arr = $_[1];
	   $self_store_dir  = $_[2];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file    ;

#    conf_process::Log("# start " . WhoAmI() . " configuration script!\n");

    $self_store_dir  = $_[2];


    $gen_headers_target   = $$target_path_arr[1];


    if ($genfilelists)
    {
        $flist_gen_headers  = $$flist_arr[1];

        @additional_files = @{$gen_files{"headers"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_headers_target$1/;
        }
        push @{$flist_gen_headers}, @additional_files;


    }

}



#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{

   my %hashNodeIGNDD;
   my $EnableTester;
   my $EnableDwellTimeArray;
   my $temp;


    ################################################################################################
    # Initialize hashes with configuration template files
    ################################################################################################
    open(HFile, "< $self_store_dir/$Igndd_template_confh")
         or conf_process::Exit(
                "\nERROR (igndd)\n" .
                "Template file $self_store_dir/$Igndd_template_confh not existing"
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
    # check if IGNDD-node exists, otherwise there is maybe no XML-File
    # **********************************************************************************************
    $hashNodeIGNDD{IGNDD} = conf_process::Pop("IGNDD");

    # **********************************************************************************************
    # calculate IGNDD_ENABLE_TESTER_FUNC
    # **********************************************************************************************
    # read whether the Tester Function is Enabled or Disabled from XML-File
    if(exists $hashNodeIGNDD{IGNDD}{IGNDD_ENABLE_TESTER_FUNC})
    {
        $EnableTester =  $hashNodeIGNDD{IGNDD}{IGNDD_ENABLE_TESTER_FUNC}{content};
    }
    else
    {
        conf_process::Exit(
                    "\nERROR (IGNDD)\n" .
                    "XML-Tag IGNDD_ENABLE_TESTER_FUNC is missing!"
                );
    }

    $EnableTester = CheckIfValueIsANumber($EnableTester, "is not a number!");
	if(($EnableTester != 0) && ($EnableTester != 1))
	{
		        conf_process::Exit(
                    "\nERROR (IGNDD)\n" .
                    "IGNDD_CONF_ENABLE_TEST_FUNC must be 0 or 1!"
                );
	}

	$temp="</IGNDD_ENABLE_TESTER_FUNC/>";
    $hfile =~ s/$temp/$EnableTester/;

    # **********************************************************************************************
    # calculate IGNDD_CONF_ENABLE_DWELL_ARRAY
    # **********************************************************************************************
    # read whether the Dwell time array is enabled or disabled from XML-File
    if(exists $hashNodeIGNDD{IGNDD}{IGNDD_ENABLE_DWELL_ARRAY})
    {
        $EnableDwellTimeArray =  $hashNodeIGNDD{IGNDD}{IGNDD_ENABLE_DWELL_ARRAY}{content};
    }
    else
    {
        conf_process::Exit(
                    "\nERROR (IGNDD)\n" .
                    "XML-Tag IGNDD_ENABLE_DWELL_ARRAY is missing!"
                );
    }

    $EnableDwellTimeArray = CheckIfValueIsANumber($EnableDwellTimeArray, "is not a number!");
    if(($EnableDwellTimeArray != 0) && ($EnableDwellTimeArray != 1))
    {
                conf_process::Exit(
                    "\nERROR (IGNDD)\n" .
                    "IGNDD_ENABLE_DWELL_ARRAY must be 0 or 1!"
                );
    }

    $temp="</IGNDD_ENABLE_DWELL_ARRAY/>";
    $hfile =~ s/$temp/$EnableDwellTimeArray/;

	# **********************************************************************************************
    # create igndd_auto_conf .h files
    # **********************************************************************************************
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
# Function is used to handle generation process of files which have to be generated for this module.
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
    if (($Number * 1) eq $Number)
    {

            $return=$Number;

    }
    else
    {
        conf_process::Exit(
                    "\nERROR (IGNDD)\n" .
                    "\"$Number\" $ErrorMessage"
                );
    }
    return ($return);
}


####################################################################################################
#
#  Sets global data. This is also the place for loading the configuration rules.
#
####################################################################################################

sub SetGlobals
{
    # Create a log entry
    conf_process::Log( "# begin setting global data for " . WhoAmI() . "\n");


    # No global data to set from this script.
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

