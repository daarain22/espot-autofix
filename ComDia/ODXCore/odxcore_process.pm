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

#---------------------   I m p o r t a n t   I n f o r m a t i o n   ! ! ! ! !   -------------------

# It is only allowed to use the provided methodes of conf_process.pm!
# You can find a description of the availables methodes under ...



#--------------------------------------   S E C T I O N   1   --------------------------------------

# Package name
# ------------
package odxcore_process;

require Exporter;

use conf_process;

use strict;



#--------------------------------------   S E C T I O N   2   --------------------------------------

# Local variables
# ---------------

# Local variables inerited by the main program.
# This variables contains the path of the to generated files.


#local variable for path of log files
#------------------------------------
#my $logfiles_target;

#local variable for path of report files
#---------------------------------------
my $gen_report_target;

#local variable for path of dump files
#-------------------------------------
my $gen_dumps_target;


#local variable for path of export files
#---------------------------------------
my $gen_exports_target;

my @hashGenerateFiles;


#--------------------------------------   S E C T I O N   3   --------------------------------------

# Variables for conf process
# --------------------------

#For export files
#----------------
my $flist_gen_exports;

#storage location of the the perl module itself
#----------------------------------------------
my $self_store_dir;



#--------------------------------------   S E C T I O N   4   --------------------------------------

# Files to generate
# -----------------

#
# >>> Delete this comment when you use this template <<<
#
# change "xyz_auto_conf.c" to "modulename_auto_conf.c"
# For example: "xyz_auto_conf.c" => "ats_auto_conf.c"
#
# Please use only the variables you really need.

# If you don't create for example pavastfiles you don't need to access to the variable
# $gen_pavast_target and $flist_gen_pavast
#


my %gen_files = (
#                   "csources" => [
#                                    "xyz_auto_conf.c",
#                                 ],
#                   "headers"  => [
#                                    "xyz_auto_conf.h",
#                                 ],
#                   "asmsources" => [
#                                    "xyz_auto_conf.asm",
#                                 ],
#                   "pavast"  =>  [ "xyz_auto_pavast1.xml",
#                                    "xyz_auto_pavast2.xml",
#                                 ],
#                   "pacoin"  =>  [ "xyz_auto_pacoin.xml"
#                                 ],
#                   "hexfiles" => [ "xyz_auto_conf.hex"
#                                 ],
                   "exports"  => [ "odxcore_export.xml"
                                 ],
#                   "msg"     =>  [ "xyz_auto_msg.xml"
#                                 ],
                );

my $expfile;



#--------------------------------------   S E C T I O N   5   --------------------------------------

# Function WhoAmI
# ---------------

#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return "IDINFORMATION";
}

#--------------------------------------   S E C T I O N   6   --------------------------------------

# Function Register
# -----------------

#
# >>> Delete this comment when you use this template <<<
#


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
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file    ;

    conf_process::Log("# start " . WhoAmI() . " configuration script!\n");

    $self_store_dir  = $_[2];



#--------------------------------------   S E C T I O N   7   --------------------------------------

# File lists
# ----------

#
# >>> Delete this comment when you use this template <<<
#
# Please use only the variables you really need.
# Locking for consistency to   S E C T I O N   2  !!!

# If you don't create for example pavastfiles you don't need to access to the variable
# $gen_pavast_target
#

#    $gen_csources_target  = $$target_path_arr[0];
#    $gen_headers_target   = $$target_path_arr[1];
#    $gen_asmsources_target = $$target_path_arr[2];
#    $gen_docu_target      = $$target_path_arr[3];
#    $gen_pavast_target    = $$target_path_arr[4];
#    $logfiles_target      = $$target_path_arr[5];
    $gen_report_target    = $$target_path_arr[6];
    $gen_dumps_target     = $$target_path_arr[7];
#    $gen_pacoin_target    = $$target_path_arr[8];
#    $gen_hexfiles_target  = $$target_path_arr[9];
    $gen_exports_target   = $$target_path_arr[10];
#    $gen_msg_target       = $$target_path_arr[11];



#--------------------------------------   S E C T I O N   8   --------------------------------------

# File lists
# ----------

#
# >>> Delete this comment when you use this template <<<
#
# Please use only the variables you really need.
# Locking for consistency to   S E C T I O N   3  !!!

# If you don't create for example pavastfiles in this module you don't need to access to the
# filelist variable $flist_gen_pavast
#


    if ($genfilelists)
    {

#        $flist_gen_csources = $$flist_arr[0];
#        $flist_gen_headers  = $$flist_arr[1];
#        $flist_gen_asmsources = $$flist_arr[2];
#        $flist_gen_pavast   = $$flist_arr[3];
#        $flist_gen_pacoin   = $$flist_arr[4];
#        $flist_gen_hexfiles = $$flist_arr[5];
        $flist_gen_exports  = $$flist_arr[6];
#        $flist_gen_msg      = $$flist_arr[7];



#--------------------------------------   S E C T I O N   9   --------------------------------------

# Here you append the files you will generate to the corresponding filelists.
# ---------------------------------------------------------------------------

#
# >>> Delete this comment when you use this template <<<
#
# For example if you want to push to the PORT section, you have to register here:
#     conf_process::PushIntention( WhoAmI(), "PORT");
# To push to the section 'GLOBDATA' or to the section equal to WhoAMI() you don' t
# need a PushIntention
#

#        @additional_files = @{$gen_files{"csources"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_csources_target$1/;
#        }
#        push @{$flist_gen_csources}, @additional_files;

#        @additional_files = @{$gen_files{"headers"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_headers_target$1/;
#        }
#        push @{$flist_gen_headers}, @additional_files;

#        @additional_files = @{$gen_files{"asmsources"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_asmsources_target$1/;
#        }
#        push @{$flist_gen_asmsources}, @additional_files;

#        @additional_files = @{$gen_files{"pavast"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_pavast_target$1/;
#        }
#        push @{$flist_gen_pavast}, @additional_files;

#        @additional_files = @{$gen_files{"pacoin"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_pacoin_target$1/;
#        }
#        push @{$flist_gen_pacoin}, @additional_files;

#        @additional_files = @{$gen_files{"hexfiles"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_hexfiles_target$1/;
#        }
#        push @{$flist_gen_hexfiles}, @additional_files;

        @additional_files = @{$gen_files{"exports"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_exports_target$1/;
        }
        push @{$flist_gen_exports}, @additional_files;

#        @additional_files = @{$gen_files{"msg"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_msg_target$1/;
#        }
#        push @{$flist_gen_msg}, @additional_files;

    }

    #
    # Push intentions must be specified here
    #


}



#--------------------------------------   S E C T I O N   1 0   ------------------------------------

# Function SetGlobals
# -------------------

#
# >>> Delete this comment when you use this template <<<
#
# Here you can compute and 'Push' global data.
# Do nothing if nothing global has to be pushed, but this routine must be defined.
# The Log comment is until now optionally, because until now only one perl module pushes to
# the "GLOBDATA" part.
#


#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------
sub SetGlobals
{
    conf_process::Log("# begin set globals phase for " . WhoAmI() . "\n");
}



#--------------------------------------   S E C T I O N   1 1   ------------------------------------

# Function Forward
# ----------------

#
# >>> Delete this comment when you use this template <<<
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#


#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{
    conf_process::Log("# begin forward phase for " . WhoAmI() . "\n");
#---------------------------------------------------------------------------------------------------
# STEP 1:
# - Define a hash, in which you store your module hash
# - Define variables to store the filenames of your template-files
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# STEP 2:
# - Get the part of the hash concerning your module by using the function "Pop" of conf_process
# - For developing purposes you can have a look at your hash by creating a dump file
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# STEP 3:
# - Hand over all variables needed to create some files to the function processDefinitions in this
#   module (this function is not part of the template, so it has to be created)
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# STEP 4:
# - Store the values passed over by the call of processDefinition (see comments behind "$_[x]")
# - Define variables to store the string for the file-generation
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# STEP 5:
# - Define variables to store the configured values
# - Put all the elements, which are currently stored in a hash, to an array
# - Loop through all elements, which have been configured
# - Read out configured values (in this example just one value (AVS_ELEMENT_NAME) is read out)
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# STEP 6:
# - Put all the elements, which are currently stored in a hash, to an array
# - Loop through all elements, which have been configured
# - Read out configured values (in this example just one value (AVS_ELEMENT_NAME) is read out)
#---------------------------------------------------------------------------------------------------

}




#--------------------------------------   S E C T I O N   1 2   ------------------------------------

# Function Generate
# -----------------

#
# >>> Delete this comment when you use this template <<<
#
# Compute data you want to write to the output files and generate the output files here.
# Please use the method conf_process::GenerateFile($filename, $filecontent) to generate the
# output files;
#


#---------------------------------------------------------------------------------------------------
# addCfgExpElement
#
# Extract one element from the ID-definition-hash and add it to $expfile, the global variable where
# the output file (comdia_export.xml) is constructed.
#
# Output: via $expfile (global variable)
#---------------------------------------------------------------------------------------------------
sub addCfgExpElement
{
    my $PtHash       =  $_[0];                  # Reference to a Hash containing possibly a definition
    my $tagName      =  $_[1];                  # The tag name to use
    my $indent       =  $_[2];                  # the indententation string to use (normally some blanks)

    if ( exists $PtHash->{$tagName}->{content})
    {
        my $value = $PtHash->{$tagName}->{content};

        # substitute XML special characters by their entity references
        $value =~ s/&/&amp;/g;
        $value =~ s/>/&gt;/g;
        $value =~ s/</&lt;/g;

        $expfile .= $indent . "<CFGEXP_$tagName>" . $value . "</CFGEXP_$tagName>" . "\n";
    }
}

####################################################################################################
# Process data
####################################################################################################

sub processDefinitions
{
    # Parameter passing:
    my $PtHash       =  $_[0];                  # Hash containing all definitions after analyse call
    my $PtSelfDir    =  $_[1];                  # Directory where this pm module itself is stored
    my $PtReportDir  =  $_[2];                  # Include path for generated files
    my $PtExportDir  =  $_[3];                  # Include path for config exporter files


    my $idInformationReport;

    $expfile  = "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"no\"?>\n";
    $expfile .= "<!DOCTYPE CONF PUBLIC \"-//Robert Bosch GmbH//DTD CONF V 1.0//EN\" \"medc17_auto_export.dtd\">\n";
    $expfile .= "<CONF>\n";
    $expfile .= "  <CFGEXP>\n";

    if ( exists $$PtHash{IDINFORMATION}->{ID_DEFINITION} )
    {
        $expfile .= "    <CFGEXP_IDINFORMATION>\n";

        my @idDefinitions = @{$$PtHash{IDINFORMATION}->{ID_DEFINITION}};

        #conf_process::CreateDumpFileLocalHash("$gen_dumps_target/parse.txt_idinformation_IDDEFINITIONHASH",@idDefinitions);

        for my $idDef_ref (@idDefinitions)
        {
            $idInformationReport .= "ID_DEFINITION: " . sprintf("0x%04X", $idDef_ref->{"ID_NUMBER"}->{content}) . "\n";

            $expfile .= "      <CFGEXP_ID_DEFINITION>\n";
            addCfgExpElement($idDef_ref, "ID_DESCRIPTION",    "        ");
            addCfgExpElement($idDef_ref, "ID_NUMBER",         "        ");
            addCfgExpElement($idDef_ref, "ID_SECURITY_LEVEL", "        ");

            if (exists $idDef_ref->{PART_DESCRIPTION})
            {
                for my $part_ref (@{ $idDef_ref->{PART_DESCRIPTION} })
                {
                    $expfile .= "        <CFGEXP_PART_DESCRIPTION>\n";
                    addCfgExpElement($part_ref, "ID_DESCRIPTION",           "            ");
                    addCfgExpElement($part_ref, "BITLENGTH",                "            ");
                    addCfgExpElement($part_ref, "BITPOS",                   "            ");
                    addCfgExpElement($part_ref, "BIT_DEFAULT_REPLACEMENT",  "            ");
                    addCfgExpElement($part_ref, "BIT_DESCRIPTION",          "            ");
                    addCfgExpElement($part_ref, "BIT_IMPLEMENTATIONPOLICY", "            ");
                    addCfgExpElement($part_ref, "BIT_NAME",                 "            ");
                    addCfgExpElement($part_ref, "BYTEPOS",                  "            ");
                    addCfgExpElement($part_ref, "DEFAULT_REPLACEMENT",      "            ");
                    addCfgExpElement($part_ref, "LONGNAME",                 "            ");
                    addCfgExpElement($part_ref, "PID",                      "            ");
                    addCfgExpElement($part_ref, "SHORTNAME",                "            ");
                    addCfgExpElement($part_ref, "SIGNAL_NAME",              "            ");
                    addCfgExpElement($part_ref, "UNIT",                     "            ");
                    addCfgExpElement($part_ref, "ARELEMENT",                   "            ");
                    addCfgExpElement($part_ref, "FIXEDLENGTH",                 "            ");
                    addCfgExpElement($part_ref, "WRITEFUNCTION",               "            ");
                    addCfgExpElement($part_ref, "READFUNCTION",                "            ");
                    addCfgExpElement($part_ref, "READDATALENGTHFUNCTION",      "            ");
                    addCfgExpElement($part_ref, "CONDITIONCHECKREADFUNCTION",  "            ");
                    addCfgExpElement($part_ref, "SHORTTERMADJUSTMENTFUNCTION", "            ");
                    addCfgExpElement($part_ref, "RETURNCONTROLTOECUFUNCTION",  "            ");
                    addCfgExpElement($part_ref, "RESETTODEFAULTFUNCTION",      "            ");
                    addCfgExpElement($part_ref, "FREEZECURRENTSTATEFUNCTION",  "            ");
                    addCfgExpElement($part_ref, "DESCRIPTION",                 "            ");
                    $expfile .= "        </CFGEXP_PART_DESCRIPTION>\n";
                }
            }
            $expfile .= "      </CFGEXP_ID_DEFINITION>\n";
        }
        $expfile .= "    </CFGEXP_IDINFORMATION>\n";
        $expfile .= "  </CFGEXP>\n";
        $expfile .= "</CONF>\n";
    }


####################################################################################################

    @hashGenerateFiles = (
        {
            FILENAME => $$PtReportDir . "/idinformation_report.txt",
            CONTENT => "ID Information Report\n".
                       "---------------------\n".
                       $idInformationReport,
        },
        {
            FILENAME => $$PtExportDir . $gen_files{"exports"}[0],
            CONTENT => $expfile,
        }
    );
}


#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{
    conf_process::Log( "# begin generate phase for " . WhoAmI() . "\n");

    ####################################################################################################
    # Take UACC relevant data part of all parsed data
    ####################################################################################################
    my %hashNodeIDInformation;
    $hashNodeIDInformation{IDINFORMATION} = conf_process::Pop("IDINFORMATION");

    processDefinitions(
        \%hashNodeIDInformation,                     # Hash containing all definitions after analyse call
        \$self_store_dir,                            # Path of template files
        \$gen_report_target,                         # Path for generation of report file.
        \$gen_exports_target,
    );


    # For test purposes write the generated hash as text to a file
    conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_idinformation", WhoAmI());

    conf_process::Log("# begin writing configuration files");

    # loop through all files which have to be generated
    for my $name (@hashGenerateFiles)
    {
        conf_process::GenerateFile($name->{FILENAME},
                                   $name->{CONTENT});

    }
    conf_process::Log(" ...done.\n");
}

#--------------------------------------   S E C T I O N   1 3   ------------------------------------


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
