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

package sswts_process;
require Exporter;
use conf_process;


my %hashNodeSSwtS = ();                              # Hash which contains the complete parsing data

# Variable to handle the template files
my $sswts_template_confh  = "sswts_template_conf.ht";     # File name of header template
my $sswts_template_confc  = "sswts_template_conf.ct";     # File name of source template
my $sswts_template_msr    = "sswts_template_msrsw.xt";    # Path of template file msr

# Variable to handle auto generated files
my $hfile;                          # File handler for sswts_auto_conf.h
my $cfile;                          # File handler for sswts_auto_conf.c
my $pavastfile;                     # File handler for sswts_auto_pavast.xml
my $pacoinfile;                     # File handler for sswts_auto_pacoin.xml

# Variable to handle report file
my  $Report;

# Local variables inherited by the main program.
# Target directory to store the generated files
my $gen_csources_target;
my $gen_headers_target;
my $gen_pavastvariant_target;
my $gen_report_target;
my $gen_dumps_target;
my $gen_pacoin_target;
my $gen_pavala_target;

# Handler to filelists which will be updated with files from SSwtS module
my $flist_gen_csources;
my $flist_gen_headers;
my $flist_gen_pavastvariant;
my $flist_gen_pacoin;
my $flist_gen_pavala;
my $self_store_dir;       # storage location of the the perl module itself.

# Files to generate
my @hashGenerateFiles;

# Array containing the generated files
my %gen_files = (
                   "csources" => [
                                    "sswts_auto_conf.c",
                                 ],
                   "headers"  => [
                                    "sswts_auto_conf.h",
                                 ],
                   "pavastvariant"  =>  [
                                    "sswts_auto_pavast.xml",
                                 ],
                   "pacoin"  =>  [
                                    "sswts_auto_pacoin.xml"
                                 ],
                   "report"  =>  [
                                    "sswts_report.txt"
                                 ],
                   "pavala"  =>  [ "sswts_auto_en_pavala.xml",
                                   "sswts_auto_de_pavala.xml",
                                   "sswts_auto_fr_pavala.xml",
                                   "sswts_auto_it_pavala.xml" ]
                );



#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------

sub WhoAmI
{
    return "SSWTS";
}

#---------------------------------------------------------------------------------------------------
# Register
#
# Get the target paths of the different file types which are created in this module;
# Append the corresponding filelists with files created;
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

    # Indicate the start of SSwtS configuration script
    conf_process::Log("# start " . WhoAmI() . " configuration script!\n");

    ################################################################################################
    # The generation of the 'old' pavast files and the usage of the 'old' pavast list
    # is not allowed with interface version == 1.
    ################################################################################################
    if ((conf_process::GetInterfaceVersion() == 1) && (exists $gen_files{"pavast"}))
    {
        conf_process::Exit("This package requires interface version >= 2. " .
                           "Please check version of CORE_ENV")
    }

    $self_store_dir  = $_[2];
    require $self_store_dir . "sswts_generator.pm";

    # Target of different generated files
    $gen_csources_target      = $$target_path_arr[0];
    $gen_headers_target       = $$target_path_arr[1];
    $gen_pavastvariant_target = $$target_path_arr[14];
    $gen_report_target        = $$target_path_arr[6];
    $gen_dumps_target         = $$target_path_arr[7];
    $gen_pacoin_target        = $$target_path_arr[8];
    $gen_pavala_target        = $$target_path_arr[15];

    if ($genfilelists)
    {
        $flist_gen_csources      = $$flist_arr[0];
        $flist_gen_headers       = $$flist_arr[1];
        $flist_gen_pavastvariant = $$flist_arr[10];
        $flist_gen_pacoin        = $$flist_arr[4];
        $flist_gen_pavala        = $$flist_arr[11];

        # Append the path to the generated  .c file and finally append the file list
        @additional_files = @{$gen_files{"csources"}};

        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_csources_target$1/;
        }
        push @{$flist_gen_csources}, @additional_files;

        # Append the path to the generated  .h file and finally append the file list
        @additional_files = @{$gen_files{"headers"}};

        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_headers_target$1/;
        }
        push @{$flist_gen_headers}, @additional_files;

        # Append the path to the generated  pavast file and finally append the file list
        @additional_files = @{$gen_files{"pavastvariant"}};

        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavastvariant_target$1/;
        }
        push @{$flist_gen_pavastvariant}, @additional_files;

        # Append the path to the generated  pacoin file and finally append the file list
        @additional_files = @{$gen_files{"pacoin"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pacoin_target$1/;
        }
        push @{$flist_gen_pacoin}, @additional_files;

        @additional_files = @{$gen_files{"pavala"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavala_target$1/;
        }
        push @{$flist_gen_pavala}, @additional_files;
    }

    # Push intentions must be specified here

    if (conf_process::IsModuleExistent("EEP"))
    {
       conf_process::PushIntention( WhoAmI(), "EEP");
    }
}


#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------

sub SetGlobals
{
}


#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------

sub Forward
{
    conf_process::Log("# begin forward phase for " . WhoAmI() . "\n");

    # Compute data you want to 'Push' and apply all 'Push' operations here.
    $hashNodeSSwtS{SSWTS} = conf_process::Pop("SSWTS");

    conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_sswts", WhoAmI());

    &processDefinitions
    (
      \%hashNodeSSwtS,                      # Hash containing all definitions after analyse call
      \$gen_headers_target,                 # Path for generated header files
      \$gen_csources_target,                # Path for generated source files
      \$gen_report_target,                  # Path for generated report files
      \$self_store_dir,                     # Path of template files
      \$sswts_template_confh,               # Template file for sswts_auto_conf.h
      \$sswts_template_confc,               # Template file for sswts_conf.c
      \$gen_pavastvariant_target,           # Path for generated pavast file
      \$gen_pacoin_target,                  # Path for generated pacoin file
      \$gen_pavala_target                   # Path for generated pavala xml file
    );
}

#---------------------------------------------------------------------------------------------------
# Subroutine to ensure a minimum of 2 digits.
#---------------------------------------------------------------------------------------------------

sub TwoDigits{ return "0" x (2 - length($_[0])) . $_[0]; }

####################################################################################################
# Process data
####################################################################################################


sub processDefinitions
{
    local $/;

    # Parameter passing:
    my $PtHash          =  $_[0];                  # Hash containing all definitions after analyse call
    my $PtIncDir        =  $_[1];                  # Directory for generated header files
    my $PtSrcDir        =  $_[2];                  # Directory for generated source files
    my $PtReportDir     =  $_[3];                  # Directory where report is stored
    my $PtSelfDir       =  $_[4];                  # Directory where this pm module itself is stored
    my $PtConfH         =  $_[5];                  # Template file for sswts_auto_conf.h
    my $PtConfC         =  $_[6];                  # Template file for sswts_auto_conf.c
    my $PtPavastVariant =  $_[7];                  # Directory for generated pavast files
    my $PtPacoin        =  $_[8];                  # Directory for generated pacoin files
    my $PtPavalaDir     =  $_[9];                  # Path for generated pavala xml file

#   Locals
    my $strSSwtsId="";
    my $SID;
    my $SSwtSDesc;
    my $SSwtSSize;
    my $SSwtSInitValue;
    my $SSwtslastdummy1 = "";
    my $SSwtslastdummy2 = "";
    my $name;
    my $name2;
    my $row = 1;
    my $column = 1;
    my $desc = "";
    my $elem_name = "";
    my $replacelist = "";
    my $firstinitlist_push;
    my $dataType_raw = "bit8";
    my $byte_num = 0;
    my $var_byte = 0;
    my $replace_list;
    my $replace_list_last1;
    my $replace_list_last2;
    my $hashEEPblock_prop = ();
    my $hashEEP_elem = ();
    my $TotalnumOfElements = 0;
    my $numOfConfiguredElements = 0;
    my $numOfDummyElements = 0;
    my $numOfgaps = 0;
    my $report_dummy_detail = "";
    my $report_configured_detail = "";
    my $report_gaps_detail = "";
    my $report_eep_block = "";
    my $report_eep_element = "";
    my $MAX_SIZE = 8;
    my $remaining_bit = $MAX_SIZE;
    my $Id ;
    my $default_value = "";
    my $SSwtS_parRaw;
    my $SSwtS_parStruct;
    my $count = 0;
    my $tmpmaster = 0;
    my $ElementNotFound = 0;
    my $firstelement = 1;
    my $replaceId;
    my $mem_name;
    my $firstinit_block;
    my $callbackfunc;
    my $callbackfunc_report;
    my $blockinram;
    my $checksum;
    my $n;
    my $a;
    my $x;
    my $Pos;
    my $IDPosCount;
    my $tmpSIDCmp;
    my @SSwtSElementRaw;
    my @SSwtSElement;
    my @SSwtSElementpavast;
    my @ElementOrder;
    my @IDPos;
    my @array;
    my @arrvar_bytes;
    my %hashEEPblock_cont = ();

    $Report->{msr_template} = eval(ReadTemplate("$$PtSelfDir/$sswts_template_msr"));

    conf_process::Log("# begin data-generation phase for " . WhoAmI() . "\n");

####################################################################################################
# Initialize hashes with configuration template files
#
# Initialize file handles for .h- and .c-files
####################################################################################################

    open(HFile, "< $$PtSelfDir/$sswts_template_confh")
         or conf_process::Exit("template file $$PtSelfDir/$sswts_template_confh not existing");
    {
        local $/;
        $hfile =<HFile>;
    }
    close(HFile);

    open(CFile, "< $$PtSelfDir/$sswts_template_confc")
         or conf_process::Exit("template file $$PtSelfDir/$sswts_template_confc not existing");
    {
        local $/;
        $cfile = <CFile>;
    }
    close(CFile);


####################################################################################################
# Initialize hashes of SSwtS configuration
####################################################################################################

    conf_process::Log("# begin initializing ");

    if(defined $$PtHash{SSWTS}->{SSWTS_ELEMENT})
    {
        # Collection of all configured SID's into a list
        @SSwtSElementRaw = @{$$PtHash{SSWTS}->{SSWTS_ELEMENT}};
    }

    if(defined  $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_ORD})
    {
        # Array of element order
        @ElementOrder = @{$$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_ORD}};
    }

###########################################################
#         Read Eep properties for SSwtSDat block          #
###########################################################

    # SSwtSDat block properties defined
    if(defined  $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP})
    {
        # Memory name defined for the block
        if(defined  $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{MEM_NAME})
        {
            $mem_name = $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{MEM_NAME}->{content};
            $mem_name =~ s/\s+//g;
            if($mem_name eq "")
            {
                $mem_name = "Emulation";
            }
        }
        # Use default value as Emulation
        else
        {
            $mem_name = "Emulation";
        }

        # First init values defined
        if(defined  $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{FIRSTINIT_VALUES})
        {
            $firstinit_block = $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{FIRSTINIT_VALUES}->{content};
            $firstinit_block =~ s/\s+//g;
            if($firstinit_block eq "")
            {
                $firstinit_block = "FIRSTINITVALUES";
            }
        }
        # Use default value as FIRSTINITVALUES
        else
        {
            $firstinit_block = "FIRSTINITVALUES";
        }

        # Call back function defined
        if(defined  $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{CALLBACK_FKT})
        {
            $callbackfunc = $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{CALLBACK_FKT}->{content};
            $callbackfunc =~ s/\s+//g;

        }

        # Block in RAM defined
        if(defined  $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{BLOCK_IN_RAM})
        {
            $blockinram = $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{BLOCK_IN_RAM}->{content};
            $blockinram =~ s/\s+//g;
            if($blockinram eq "")
            {
                $blockinram = "YES";
            }

        }
        # Default value is YES
        else
        {
            $blockinram = "YES";
        }

        # Checksum configured
        if(defined  $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{CHECKSUM})
        {
            $checksum = $$PtHash{SSWTS}->{SSWTS_MASTER}->{SSWTS_EEP_PROP}->{CHECKSUM}->{content};
            $checksum =~ s/\s+//g;
            if($checksum eq "")
            {
                $checksum = "NO";
            }
        }
        # Default value is NO
        else
        {
            $checksum = "NO";
        }

    }
    # SSwtSDat block properties not defined. Use default values
    else
    {
        $mem_name = "Emulation";
        $firstinit_block = "FIRSTINITVALUES";
        $blockinram = "YES";
        $checksum = "NO";
    }

    conf_process::Log("...done initializing. \n");

    # Update the list used for pavast file generation
    @SSwtSElementpavast = @SSwtSElementRaw;

    # Total number of SID's in list
    $TotalnumOfElements = @SSwtSElementRaw;


################################################################################################
# Check for
# 1. SSWTS_ID in master config
# 2. double definitions of SID's in master configuration
################################################################################################

    $count = 0;
    foreach $name (@ElementOrder)
    {

        $SID = $name ->{SSWTS_ID}->{content};
        if(defined $SID)
        {
            $SID =~ s/\s+//g;
        }
        

###########################################################
#      More than one occurence of SID in master config    #
###########################################################

        foreach $name2 (@ElementOrder)
        {
            $tmpSIDCmp = $name2->{SSWTS_ID}->{content};

            #Pattern correction only if ID's are defined
            if((defined $tmpSIDCmp) && (defined $SID))       
            {
                $tmpSIDCmp =~ s/\s+//g;
                       
                #A match is found only if SID is present
                if($SID eq $tmpSIDCmp)
                {
                    $count++;
                }
            }          
        }

        # Match is found more than once
        if(($count > 1) && ($SID !~ /SSWTS_GAP_/))
        {
            #Indicate an error message
            conf_process::Exit(WhoAmI().":$SID is specified more than once in the master configuration ");
        }

        $count = 0;
    }

################################################################################################
# Check for
# 1. double definitions of SID's in decentralised definition
# 2. SSWTS_ID in decentralised definitions
# 3. SSWTS_SIZE_IN_BITS in decentralised definitions
# 4. SSWTS_APPL in decentralised definitions
################################################################################################

    $count = 0;

    foreach $name (@SSwtSElementRaw)
    {

###########################################################
#                 Check for SSWTS_ID                      #
###########################################################

        # Check if the tag SSWTS_ID is present
        if(defined $name ->{SSWTS_ID})
        {
            # Remove the leading or trailing space
            $SID = $name ->{SSWTS_ID}->{content};
            $SID =~ s/\s+//g;

            # No SID defined
            if($SID eq "")
            {
                # Indicate an error message
                conf_process::Exit(WhoAmI().": SSWTS_ID is not specified in one of the switch definitions");
            }
        }
        # Tag SSWTS_ID is not present
        else
        {
            # Indicate an error message
            conf_process::Exit(WhoAmI().": SSWTS_ID is not specified in one of the switch definitions");
        }

###########################################################
#              Check for SSWTS_SIZE_IN_BITS               #
###########################################################

        # Check if the tag SSWTS_SIZE_IN_BITS is present
        if(defined $name ->{SSWTS_SIZE_IN_BITS})
        {
            # Remove the leading or trailing space
            $SSwtSSize = $name ->{SSWTS_SIZE_IN_BITS}->{content};
            $SSwtSSize =~ s/\s+//g;

            # No size defined
            if($SSwtSSize eq "")
            {
                # Indicate an error message
                conf_process::Exit(WhoAmI().": SSWTS_SIZE_IN_BITS is not specified for the switch $SID");
            }
            else
            {
                # The size of variant data to be a number
                if(($SSwtSSize =~ /\D/))
                {
                    # Indicate an error message
                    conf_process::Exit(WhoAmI()." - $SID : SSWTS_SIZE_IN_BITS can only be an integer value");
                }
                # Only numericals entered
                else
                {
                    # Check if the size is between 1 and 8
                    if(($SSwtSSize < 1) || ($SSwtSSize > 8))
                    {
                        # Indicate an error message
                        conf_process::Exit(WhoAmI().": SSWTS_SIZE_IN_BITS for $SID is either less than 1 or greater than 8");
                    }
                }
            }
        }
        # Tag SSWTS_SIZE_IN_BITS is not present
        else
        {
            # Indicate an error message
            conf_process::Exit(WhoAmI().": SSWTS_SIZE_IN_BITS is not specified for the switch $SID");
        }

###########################################################
#                 Check for SSWTS_APPL                    #
###########################################################

        # Check if the tag SSWTS_APPL is present
        if(defined $name ->{SSWTS_APPL})
        {
            # Remove the leading or trailing space from the parameter structure
            $SSwtS_parRaw = $name->{SSWTS_APPL}->{content};
            $SSwtS_parRaw =~ s/\s+//g;

            # No parameter structure defined
            if($SSwtS_parRaw eq "")
            {
                # Indicate an error message
                conf_process::Exit(WhoAmI().": Application data SSWTS_APPL not specified for the switch $SID");
            }
        }
        # Tag SSWTS_APPL is not present
        else
        {
            # Indicate an error message
            conf_process::Exit(WhoAmI().": Application data SSWTS_APPL not specified for the switch $SID");
        }

########################################################################
#      More than one occurence of SID in decentralised definitions     #
########################################################################

        foreach $name2 (@SSwtSElementRaw)
        {
            $tmpSIDCmp = $name2->{SSWTS_ID}->{content};
            $tmpSIDCmp =~ s/\s+//g;

            #A match is found only if SID is present
            if($SID eq $tmpSIDCmp)
            {
                $count++;
            }
        }

        # Match is found more than once
        if($count > 1)
        {
            #Indicate an error message
            conf_process::Exit(WhoAmI().":$SID is defined more than once in the switch definitions");
        }

        $count = 0;
    }

################################################################################################
# processing of configured SID's
################################################################################################

    # Compare the element order of master config with the collected elements
    foreach $name (@ElementOrder)
    {
        # Collect the name of SID
        $tmpmaster = $name->{SSWTS_ID}->{content};
        if (defined $tmpmaster)
        {
            $tmpmaster =~ s/\s+//g;
        
            # Process the elements only when the master id is not empty
            # Processing of gaps
            if($tmpmaster =~ /SSWTS_GAP_/)
            {
                # Number of gaps
                $numOfgaps = $numOfgaps + 1;

                # Retrieve the size
                $SSwtSSize = $tmpmaster;
                $SSwtSSize =~ s/SSWTS_GAP_//g;

    ###########################################################
    #              Check for size of GAPS                     #
    ###########################################################

                # No size defined
                if($SSwtSSize eq "")
                {
                    # Indicate an error message
                    conf_process::Exit(WhoAmI().": Size is not specified for the GAP $tmpmaster in master configuration");
                }
                else
                {
                    # The size of variant data to be a number
                    if(($SSwtSSize =~ /\D/))
                    {
                        # Indicate an error message
                        conf_process::Exit(WhoAmI().": Size for the GAP $tmpmaster can only be an integer value");
                    }
                    # Only numericals entered
                    else
                    {
                        # Check if the size is between 1 and 8
                        if(($SSwtSSize < 1) || ($SSwtSSize > 8))
                        {
                            # Indicate an error message
                            conf_process::Exit(WhoAmI().": Size for the GAP $tmpmaster is either less than 1 or greater than 8");
                        }
                    }
                }

    ###########################################################
    #              Check for SSWTS_FIRSTINIT_VAL              #
    ###########################################################

                # Check if the tag SSWTS_FIRSTINIT_VAL is present
                if(defined $name ->{SSWTS_FIRSTINIT_VAL})
                {
                    # Remove the leading or trailing space
                    $SSwtSInitValue = $name ->{SSWTS_FIRSTINIT_VAL}->{content};
                    $SSwtSInitValue =~ s/\s+//g;

                    # If no value is specified, specify a default value of 0
                    if($SSwtSInitValue eq "")
                    {
                        $SSwtSInitValue = 0;
                    }
                    else
                    {
                        if(($SSwtSInitValue =~ /\D/))
                        {
                            conf_process::Exit(WhoAmI()." - $tmpmaster : SSWTS_FIRSTINIT_VAL can only be an integer value");

                        }

                        # Check if the variant data size can hold the init value specified
                        if($SSwtSInitValue > (2 ** $SSwtSSize)-1)
                        {
                            conf_process::Exit(WhoAmI()." - $tmpmaster : Bit Size $SSwtSSize cannot hold init value $SSwtSInitValue !");
                        }
                    }
                }
                # Tag SSWTS_FIRSTINIT_VAL is not present, provide a default value of 0
                else
                {
                        $SSwtSInitValue = 0;
                }


                # The remaining number of bits is less than the SID
                if($remaining_bit < $SSwtSSize)
                {
                    # Update the current variant byte into an array and re-initialise the remaining bits
                    $byte_num = unshift(@arrvar_bytes, $var_byte);
                    $remaining_bit = $MAX_SIZE;
                    $var_byte = 0;
                }

                # Manipulation of bits and bytes
                $bit_num = (8-$remaining_bit);
                $var_byte = $var_byte | ($SSwtSInitValue << $bit_num);
                $remaining_bit = $remaining_bit - $SSwtSSize;

                # Update the details of GAPS for the report
                $report_gaps_detail .= "Details of GAP$numOfgaps\n".
                                       "Byte Number        : $byte_num\n".
                                       "Start bit position : $bit_num\n".
                                       "Size in bits       : $SSwtSSize\n".
                                       "Initial value      : $SSwtSInitValue\n\n";

            }
            else
            {
                $ElementNotFound = 1;
                $count = 0;

                #Compare the element in the master config with collected elements
                foreach $name2 (@SSwtSElementRaw)
                {
                    # Remove the leading or trailing space
                    $SID = $name2 ->{SSWTS_ID}->{content};
                    $SID =~ s/\s+//g;


                    #Element in master config matches with collected elements
                    if($tmpmaster eq $SID)
                    {

                        # Number of configured SID's
                        $numOfConfiguredElements = $numOfConfiguredElements + 1;

                        $ElementNotFound = 0;

                        #Store the matched element and the index in separate arrays
                        push(@SSwtSElement, $name2);
                        push(@IDPos, $count);

                        # Remove the leading or trailing space
                        $SSwtSSize = $name2 ->{SSWTS_SIZE_IN_BITS}->{content};
                        $SSwtSSize =~ s/\s+//g;

                        ###########################################################
                        #              Check for SSWTS_FIRSTINIT_VAL              #
                        ###########################################################

                        # Check if the tag SSWTS_FIRSTINIT_VAL is present
                        if(defined $name ->{SSWTS_FIRSTINIT_VAL})
                        {
                            # Remove the leading or trailing space
                            $SSwtSInitValue = $name ->{SSWTS_FIRSTINIT_VAL}->{content};
                            $SSwtSInitValue =~ s/\s+//g;

                            # If no value is specified, specify a default value of 0
                            if($SSwtSInitValue eq "")
                            {
                                $SSwtSInitValue = 0;
                            }
                            else
                            {
                                if(($SSwtSInitValue =~ /\D/))
                                {
                                    conf_process::Exit(WhoAmI()." - $SID : SSWTS_FIRSTINIT_VAL can only be an integer value");

                                }

                                # Check if the variant data size can hold the init value specified
                                if($SSwtSInitValue > (2 ** $SSwtSSize)-1)
                                {
                                    conf_process::Exit(WhoAmI()." - $SID : Bit Size $SSwtSSize cannot hold init value $SSwtSInitValue !");
                                }
                            }
                        }
                        # Tag SSWTS_FIRSTINIT_VAL is not present, provide a default value of 0
                        else
                        {
                            $SSwtSInitValue = 0;
                        }

                        # The remaining number of bits is less than the next SID
                        if($remaining_bit < $SSwtSSize)
                        {
                            # Update the current variant byte into an array and re-initialise the remaining bits
                            $byte_num = unshift(@arrvar_bytes, $var_byte);
                            $remaining_bit = $MAX_SIZE;
                            $var_byte = 0;
                        }

                        # Manipulation of bits and bytes
                        $bit_num = (8-$remaining_bit);
                        $var_byte = $var_byte | ($SSwtSInitValue << $bit_num);
                        $remaining_bit = $remaining_bit - $SSwtSSize;

                        # Collect the description for SID's
                        $SSwtSDesc = $name2 ->{SSWTS_DESC}->{content};

                        # Remove the leading or trailing space from the application value
                        $SSwtS_parRaw = $name2->{SSWTS_APPL}->{content};
                        $SSwtS_parRaw =~ s/\s+//g;
                        $SSwtS_parStruct =  "SSwtS_Val.".$SSwtS_parRaw;

                        # Update the header file with the configured switch id
                        $Id = "$SID,  /* $SSwtSDesc */\n    SSWTS_N_SID";
                        $hfile =~ s/SSWTS_N_SID/$Id/g;

                        # Update the position of the variant data in the source file
                        $replace_list = "{$byte_num,$bit_num,$SSwtSSize}, /* $SSwtSDesc */ \n\t POSITION_DETAILS";
                        $cfile =~ s/POSITION_DETAILS/$replace_list/g;

                        #Used to remove the ',' from the last position details structure
                        $replace_list_last1 = "{$byte_num,$bit_num,$SSwtSSize},";
                        $replace_list_last2 = "{$byte_num,$bit_num,$SSwtSSize} ";

                        # Update the details for the report
                        $report_configured_detail .= "Configured switch Id         : $SID\n".
                                                     "Description                  : $SSwtSDesc\n".
                                                     "Application label for switch : $SSwtS_parStruct\n".
                                                     "##--Eep details of $SID--##\n".
                                                     "Byte Number                  : $byte_num\n".
                                                     "Start bit position           : $bit_num\n".
                                                     "Size in bits                 : $SSwtSSize\n".
                                                     "Initial value                : $SSwtSInitValue\n\n";

                    }

                    $count++;
                }

                #Element in master config does not match with any of the collected elements
                if($ElementNotFound == 1)
                {
                    #Indicate an error message
                    conf_process::Exit(WhoAmI().":$tmpmaster is found in master configuration but its definition does not exist");
                }
            }
        }
    }

##################################################
# Sort the matched index in descending order
##################################################

    #Total no. of matched elements
    $IDPosCount = @IDPos;

    #Sort the indices in descending order
    for($n=0;$n<$IDPosCount-1;$n++)
    {
        for($a=($n+1);$a<$IDPosCount;$a++)
        {
            if($IDPos[$n] < $IDPos[$a])
            {
                $x = $IDPos[$n];
                $IDPos[$n] = $IDPos[$a];
                $IDPos[$a] = $x;
            }
        }
    }

##############################################################
# Remove the matched elements from array for pavast generation
##############################################################

    foreach $Pos (@IDPos)
    {
        splice(@SSwtSElementpavast, $Pos, 1);
    }

    #Append the array containing matched elements with the array in which they are deleted
    push(@SSwtSElement, @SSwtSElementpavast);

################################################################################################
#  Update the header file for dummy switch Id's
################################################################################################

    foreach $name2 (@SSwtSElementRaw)
    {
        # Remove the leading or trailing space
        $SID = $name2 ->{SSWTS_ID}->{content};
        $SID =~ s/\s+//g;

        if($hfile !~ /$SID/)
        {
            # Collect the description for SID's
            $SSwtSDesc = $name2 ->{SSWTS_DESC}->{content};

            # Remove the leading or trailing space from the parameter structure
            $SSwtS_parRaw = $name2->{SSWTS_APPL}->{content};
            $SSwtS_parRaw =~ s/\s+//g;
            $SSwtS_parStruct =  "SSwtS_Val.".$SSwtS_parRaw;

            # Check for first dummy element
            if($firstelement == 0)
            {
                $Id = "$SID,  /* $SSwtSDesc */\n    SSWTS_DUMMY";
                $replaceId = $SID;
            }
            else
            {
                $firstelement = 0;
                $Id = "$SID = SSWTS_NUM_ID_E,  /* $SSwtSDesc */\n    SSWTS_DUMMY";
                $replaceId = "$SID = SSWTS_NUM_ID_E";
            }

            # Update the header file
            $hfile =~ s/SSWTS_DUMMY\b/$Id/g;

            # Used to remove the "," from the last dummy element
            $SSwtslastdummy1 = "$replaceId,";
            $SSwtslastdummy2 = "$replaceId";

            # Total number of dummy SID's configured used for report file
            $numOfDummyElements = $numOfDummyElements + 1;

            # Update the variable containing the dummy SID details
            $report_dummy_detail .= "Dummy switch Id             : $SID\n".
                                    "Application label for switch: $SSwtS_parStruct\n".
                                    "Description                 : $SSwtSDesc\n\n";

        }
    }


################################################################################################
# Final modification of header and source file - Normal case
################################################################################################

    # Remove SSWTS_N_SID and SSWTS_DUMMY from the header file
    $hfile =~ s/SSWTS_N_SID/$strSSwtsId/g;
    $hfile =~ s/SSWTS_DUMMY\b/$strSSwtsId/g;

    # Remove ',' from the last parameter of the enumerator list
    $hfile =~ s/$SSwtslastdummy1/$SSwtslastdummy2/g;

################################################################################################
# Final modification of header and source file - Special cases
################################################################################################

    # No configured SID's - enter default value for the position structure
    if($numOfConfiguredElements == 0)
    {
        $cfile =~ s/POSITION_DETAILS/$default_value/g;
    }
    # Atleast one configured SID
    else
    {
        # To remove the ',' from the last position details structure
        $cfile =~ s/$replace_list_last1/$replace_list_last2/g;

        # Remove POSITION_DETAILS from the source file
        $cfile =~ s/POSITION_DETAILS/$strSSwtsId/g;
    }

    # Atleast one configured or gap switches
    if(($numOfConfiguredElements != 0)||($numOfgaps != 0))
    {

        # Update the last variant byte into the array
        $byte_num = unshift(@arrvar_bytes, $var_byte);

        #Update the report for zero gaps
        if($numOfgaps == 0)
        {
            $report_gaps_detail = "None\n";
        }

        #Update the report for zero configured switches
        if($numOfConfiguredElements == 0)
        {
            $report_configured_detail = "None\n";
        }

        #Use the generated EEP block
        $hfile =~ s/BLK_CONF/EEP_SSWTSDAT/g;

    }
    # Zero configured and gap switches
    else
    {
        #Dummy EEP block
        $hfile =~ s/BLK_CONF/0,0,0/g;

        #Update report file
        $report_configured_detail = "None\n";
        $report_gaps_detail = "None\n";
        $report_eep_block = "No Eep block created as there are no configured switches or GAPS !\n";
        $report_eep_element = "None\n";
    }

    # No dummy SID's
    if($numOfDummyElements == 0)
    {
        # Remove ',' from the last parameter of the enumerator list
        $hfile =~ s/SSWTS_NUM_ID_E,/SSWTS_NUM_ID_E/g;

        # No dummy switches for the report
        $report_dummy_detail = "None\n";
    }

################################################################################################
#               EEP Configuration
################################################################################################

    # Eep block is created only if there is atleast one configured or gap switch
    if(($numOfConfiguredElements != 0)||($numOfgaps != 0))
    {

################################################################################################
# Init of hashEEPblock_cont, which is used for building the SSwtS part of the EEP Hash (PUSH)
################################################################################################

        $hashEEPblock_cont{"EEP_BLOCK_ELEMENT"} = [];

        my $EEP_PushElement =   {
                                    'EEP_BLOCK_NAME'    =>  {
                                                                'content' => 'SSwtSDat',
                                                            },
                                    'EEP_BLOCK_ELEMENT' =>  [],
                                };

################################################################################################
# Prepare Element Information for PUSH
################################################################################################

        for($byte_count = 0; $byte_count < $byte_num; $byte_count++)
        {
            # Eep element name and the value
            $elem_name = "VarDat_$byte_count";
            $firstinitlist_push = pop @arrvar_bytes;
            $desc = "Variant byte $byte_count";

            # Report about Eep block
            $elem_name_report = $elem_name."_b8";

            $report_eep_element       .= "EEP Element name  : $elem_name_report\n".
                                         "Data type         : $dataType_raw\n".
                                         "Stored value      : $firstinitlist_push\n\n";


########   Prepare Element Information for PUSH  ###################################################
            $hashEEP_elem = {};
            $hashEEP_elem   =   {
                                 'EEP_ARRAY_COLUMN' => {
                                                         'content' => $column
                                                       },
                                 'EEP_REPLACE_LIST' => {
                                                         'content' => $replacelist
                                                       },
                                 'EEP_ELEMENT_NAME' => {
                                                         'content' => $elem_name
                                                       },
                                 'EEP_FIRSTINIT_LIST' => {
                                                         'content' => $firstinitlist_push
                                                         },
                                 'EEP_ELEMENT_DESC' => {
                                                         'content' => $desc
                                                       },
                                 'EEP_ARRAY_ROW' =>    {
                                                         'content' => $row
                                                       },
                                 'EEP_DATA_TYPE' =>    {
                                                         'content' => $dataType_raw
                                                       },

                                 };
            push @{$EEP_PushElement->{EEP_BLOCK_ELEMENT}}, $hashEEP_elem;

        }

################################################################################################
# Pushing to EEP_BLOCK_PROPERTIES
################################################################################################

        $hashEEPblock_prop = {};
        $hashEEPblock_prop = {

                              'EEP_BLOCK_NAME'       => {
                                                            'content' => 'SSwtSDat'
                                                        },
                              'EEP_BLOCK_DESC'       => {
                                                            'content' => 'Block to store switches'
                                                        },
                              'EEP_MEM_NAME'         => {
                                                            'content' => $mem_name
                                                        },
                              'EEP_SECURITY_LEVEL'   => {
                                                            'content' => '2'
                                                        },
                              'EEP_READ_PERMISSION'  => {
                                                            'content' => 'YES'
                                                        },
                              'EEP_WRITE_PERMISSION' => {
                                                            'content' => 'YES'
                                                        },
                              'EEP_ENCRYPTION_FUNC' =>  {
                                                            'content' => ''
                                                        },
                              'EEP_RAM'             =>  {
                                                            'EEP_BLOCK_IN_RAM'     => {
                                                                                        'content' => $blockinram
                                                                                      },
                                                            'EEP_WRITEBACK_MOMENT' => {
                                                                                        'content' => 'BEGPD'
                                                                                      },
                                                            'EEP_CHECKSUM'         => {
                                                                                        'content' => $checksum
                                                                                      },
                                                            'EEP_PREDRIVE_SAVING'  => {
                                                                                        'content' => 'NO'
                                                                                      }
                                                        },
                              'EEP_INITS'            => {
                                                            'EEP_RESTAURATION_VALUES' => {
                                                                                            'content' => 'DEFAULTVALUES'
                                                                                         },
                                                            'EEP_RESTAURATION'        => {
                                                                                            'content' => 'YES'
                                                                                         },
                                                            'EEP_CALLBACK_FUNC'       => {
                                                                                            'content' => $callbackfunc
                                                                                         },
                                                            'EEP_HISTORY'             => {
                                                                                            'content' => 'YES'
                                                                                         },
                                                            'EEP_FIRSTINIT_VALUES'    => {
                                                                                            'content' => $firstinit_block
                                                                                          }
                                                        }
                             };


        pop @array ;
        push @array, $hashEEPblock_prop ;
        conf_process::Push( WhoAmI(), ["EEP", "EEP_BLOCK_PROPERTIES" ], \@array );

################################################################################################
# Push elements of SSwtSDat to Eep
################################################################################################

        if (conf_process::IsModuleExistent("EEP"))
        {
            conf_process::Push( WhoAmI(), ["EEP", "EEP_BLOCK_CONTENTS" ], [$EEP_PushElement] );
        }

####################################################################################################
# Properties of block SSwtSDat for the report sswts_report.txt
####################################################################################################

        #Update the callback function for the report
        if($callbackfunc eq "")
        {
            $callbackfunc_report = "--";
        }
        else
        {
            $callbackfunc_report = $callbackfunc;
        }


        $report_eep_block         .= "EEP_BLOCK_NAME          : SSwtSDat\n".
                                     "EEP_BLOCK_DESC          : Block to store switches\n".
                                     "EEP_MEM_NAME            : $mem_name\n".
                                     "EEP_SECURITY_LEVEL      : 2\n".
                                     "EEP_READ_PERMISSION     : YES\n".
                                     "EEP_WRITE_PERMISSION    : YES\n".
                                     "EEP_ENCRYPTION_FUNC     : --\n\n".
                                     "EEP_RAM\n".
                                     "EEP_BLOCK_IN_RAM        : $blockinram\n".
                                     "EEP_WRITEBACK_MOMENT    : BEGPD\n".
                                     "EEP_CHECKSUM            : $checksum\n".
                                     "EEP_PREDRIVE_SAVING     : NO\n\n".
                                     "EEP_INITS\n".
                                     "EEP_RESTAURATION_VALUES : DEFAULTVALUES\n".
                                     "EEP_RESTAURATION        : YES\n".
                                     "EEP_CALLBACK_FUNC       : $callbackfunc_report\n".
                                     "EEP_HISTORY             : YES\n".
                                     "EEP_FIRSTINIT_VALUES    : $firstinit_block\n";


    }


####################################################################################################
# Calculation of time for the report sswts_report.txt
####################################################################################################

    my @Time_Date = localtime(time());
    my $date = "";
    my $time = "";
    $date =  ($Time_Date[5]+1900). "-".
                  TwoDigits($Time_Date[4]+1). "-".
                  TwoDigits($Time_Date[3]);

    $time .= TwoDigits($Time_Date[2]). ":".
             TwoDigits($Time_Date[1]). ":".
             TwoDigits($Time_Date[0]);

####################################################################################################
# Pavast and Pacoin File generation
####################################################################################################

    sswts_generator::CreateFileContent($Report, @SSwtSElement);


####################################################################################################
# Generation of report sswts_report.txt
####################################################################################################

    my $report  = "###########################################################################\n".
                  "#                 SSwtS - Software switch service REPORT                  #\n".
                  "#              (configuration run at $time, $date)                #\n".
                  "###########################################################################\n\n".
                  "Total number of switches                        : ". $TotalnumOfElements. "\n".
                  "Total number of dummy switches                  : ". $numOfDummyElements."\n".
                  "Total number of configured switches (non dummy) : ". $numOfConfiguredElements."\n".
                  "Total number of GAPS                            : ". $numOfgaps."\n\n".
                  "###########################################"."\n".
                  "#              Dummy switches             #"."\n".
                  "###########################################"."\n\n".
                  $report_dummy_detail."\n".
                  "#######################################################"."\n".
                  "#  Configured switches stored in 'SSwtSDat' Eep block #"."\n".
                  "#######################################################"."\n\n".
                  $report_configured_detail."\n".
                  "###########################################"."\n".
                  "#       GAPS in 'SSwtSDat' EEP block      #"."\n".
                  "###########################################"."\n\n".
                  $report_gaps_detail."\n".
                  "###########################################"."\n".
                  "#     Elements of 'SSwtSDat' EEP block    #"."\n".
                  "###########################################"."\n\n".
                  $report_eep_element."\n".
                  "###########################################"."\n".
                  "#    Properties of 'SSwtSDat' EEP block   #"."\n".
                  "###########################################"."\n\n".
                  $report_eep_block."\n";

####################################################################################################
# Prepare for creation of required files
####################################################################################################

    @hashGenerateFiles =
    (
        {
            FILENAME => $$PtIncDir . $gen_files{"headers"}[0],
            CONTENT => "$hfile",
        },

        {
            FILENAME => $$PtSrcDir . $gen_files{"csources"}[0],
            CONTENT => "$cfile",
        },

        {
            FILENAME => $$PtPavastVariant . $gen_files{"pavastvariant"}[0],
            CONTENT => $Report->{pavast},
        },

        {
            FILENAME => $$PtSrcDir . $gen_files{"pacoin"}[0],
            CONTENT => $Report->{pacoin},
        },
        {
            FILENAME => $$PtReportDir . $gen_files{"report"}[0],
            CONTENT => $report,
        },
        {
            FILENAME => $$PtPavalaDir . $gen_files{"pavala"}[0],
            CONTENT => sswts_generator::GetPavalaFile("EN"),
        },
        {
            FILENAME => $$PtPavalaDir . $gen_files{"pavala"}[1],
            CONTENT => sswts_generator::GetPavalaFile("DE"),
        },
        {
            FILENAME => $$PtPavalaDir . $gen_files{"pavala"}[2],
            CONTENT => sswts_generator::GetPavalaFile("FR"),
        },
        {
            FILENAME => $$PtPavalaDir . $gen_files{"pavala"}[3],
            CONTENT => sswts_generator::GetPavalaFile("IT"),
        }
    );

} # End of processDefinition

####################################################################################################
# Generate required files
####################################################################################################

sub Generate
{
    my $name;
    conf_process::Log("# begin generate phase for " . WhoAmI() . "\n");

    # Create all required files
    foreach $name (@hashGenerateFiles)
    {
        conf_process::GenerateFile($name->{FILENAME},
                                   $name->{CONTENT});
    }
}

####################################################################################################
# ReadTemplate
#     Reads the template file and returns it's content
# $_[0] Name and path of template file
####################################################################################################

sub ReadTemplate
{
    my  $FileName = $_[0];      #Name and path of template file
    my  $ret;                   #Content of file

    open(FILE, "< $FileName")
       or conf_process::Exit( "\nERROR (" . WhoAmI() . ")\nTemplate file $FileName not existing");
    {
        local $/;
        $ret = <FILE>;
    }
    close(FILE);
    return $ret;
}
