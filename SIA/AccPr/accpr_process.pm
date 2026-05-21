#!/tools/clearcase/lib/perl5  -w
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
#
####################################################################################################

####################################################################################################
# Script for generating configuration files for MDG1 Access Protection (AccPr)
# - accpr_auto_conf.h
# - accpr_auto_conf.c
# - accpr_export.xml (limited as of now)
# - accpr_report.txt
#
# Author: RBIN/EEC/EEC2 - Pradeep
#         DGS-EC/EHS1 (parts taken from memlay_process.pm)
#         DGS-EC/ESC1 - Ahnert
####################################################################################################
package accpr_process;
require Exporter;

@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);

use Getopt::Long;
use conf_process;

use strict;
use Data::Dumper;


####################################################################################################
# Constant flags
####################################################################################################
use constant ACCPR_STAT_SECTIONS_MAX => 100;
use constant ACCPR_DYN_SECTIONS_MAX  => 200;

use constant ACCPR_READ_DEVECU_YES     => "YES";
use constant ACCPR_READ_DEVECU_RUNTIME => "RUNTIME";
use constant ACCPR_READ_DEVECU_NO      => "NO";


####################################################################################################
# Global variables
####################################################################################################

my %hashNodeACCPR = ();

my $accpr_template_confh = "accpr_template_conf.ht";
my $accpr_template_confc = "accpr_template_conf.ct";

my $hfile;		  # String to be filled with data for accpr_auto_conf.h
my $cfile;		  # String to be filled with data for accpr_auto_conf.c

my %gen_files = (
			"csources" => [ "accpr_auto_conf.c" ],
			"headers"  => [ "accpr_auto_conf.h" ],
			"exports"  => [ "accpr_export.xml" ],
    );

# Variables for Export file generation

my $expFileXcpAgis;
my $exptempfile;

# Variables initialized by method 'SetPaths'

my $gen_headers_target;
my $gen_csources_target;
my $gen_report_target;
my $gen_dumps_target;
my $gen_exports_target;

my $self_store_dir;

my $flist_gen_csources;
my $flist_gen_headers;
my $flist_gen_exports;

my @hashGenerateFiles;

# fhn2si: used within sub AccPrOutputCodeAndReport()
my $AccPrReportTxtString = "";
my $AccPrTableCodeString = "";
my $AccPrExternLinkerLabelsString = "";

####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "ACCPR";
}


####################################################################################################
# Register
####################################################################################################
sub Register
{
    #   $_[0] is self;
    my $target_path_arr = $_[1];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file    ;

    conf_process::Log("# start ". WhoAmI() . " configuration script!\n");

    $self_store_dir  = $_[2];

    $gen_csources_target   = $$target_path_arr[0];
    $gen_headers_target    = $$target_path_arr[1];
    $gen_report_target     = $$target_path_arr[6];
    $gen_dumps_target      = $$target_path_arr[7];
    $gen_exports_target    = $$target_path_arr[10];

    if ($genfilelists)
    {
        $flist_gen_csources 	= $$flist_arr[0];
        $flist_gen_headers  	= $$flist_arr[1];
        $flist_gen_exports      = $$flist_arr[6];

        @additional_files = @{$gen_files{"csources"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_csources_target$1/;
        }
        push @{$flist_gen_csources}, @additional_files;

    	@additional_files = @{$gen_files{"headers"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_headers_target$1/;
        }
        push @{$flist_gen_headers}, @additional_files;

        @additional_files = @{$gen_files{"exports"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_exports_target$1/;
        }
        push @{$flist_gen_exports}, @additional_files;
    }

}


####################################################################################################
# Forward method
####################################################################################################
sub Forward
{
    conf_process::Log("# begin generate phase for ". WhoAmI() . "\n");

    ####################################################################################################
    # Take ACCPR relevant data part of all parsed data
    ####################################################################################################
    $hashNodeACCPR{ACCPR} = conf_process::Pop("SIA_ACCPR");

    &processDefinitions(
        \%hashNodeACCPR,                              # Hash containing all definitions after analyse call
        \$gen_headers_target,                         # Include path for generated files
        \$gen_csources_target,                        # path for generated source files
        \$self_store_dir,                             # Path of template files
        \$accpr_template_confh,                       # Path of template file for accpr_conf.h
        \$accpr_template_confc,                       # Path of template file for accpr_d_conf.c
        \$gen_report_target,                          # path for generated report files
        \$gen_exports_target,                         # Path for generated export file
        );
}


####################################################################################################
# Set Globals
####################################################################################################
sub SetGlobals
{
}


####################################################################################################
# Process data
####################################################################################################

sub processDefinitions
{
    # Parameter passing:
    my $PtHash       =  $_[0];  # Hash containing all definitions after analyse call
    my $PtIncDir     =  $_[1];  # Directory for generated files
    my $PtSrcDir     =  $_[2];  # Directory for generated files
    my $PtSelfDir    =  $_[3];  # Directory where this pm module itself is stored
    my $PtConfH      =  $_[4];  # Directory for generated files
    my $PtConfC      =  $_[5];  # Directory for generated files
    my $PtReportDir  =  $_[6];  # Include path for generated
    my $PtExportDir  =  $_[7];  # Include path for config exporter files

    #my $name;


    ####################################################################################################
    # Initialize hashes with configuration template files
    ####################################################################################################

    open(HFile, "< $$PtSelfDir/$accpr_template_confh")
        or conf_process::Exit("template file $$PtSelfDir/$accpr_template_confh not existing");
    {
        local $/;
        $hfile =<HFile>;
    }
    close(HFile);

    open(CFile, "< $$PtSelfDir/$accpr_template_confc")
        or conf_process::Exit("template file $$PtSelfDir/$accpr_template_confc not existing");
    {
        local $/;
        $cfile =<CFile>;
    }
    close(CFile);

    ############################## STEP1 #####################################################


    ################################################################################################
    # Initialize hashes of  'TIMINGS','NEGCFG' levels
    ################################################################################################

    conf_process::Log("# Start ACCPR configuration script!\n");
    conf_process::Log("# Begin initializing \n");

    #--------------------------------------------------
    #---- Variables -----------------------------------
    #--------------------------------------------------

	my @BlocksFromMemlay = ();
	my $numBlocksFromMemlay = 0;

    my @ArrMEMLAYACCPRSections = ();
    my @ArrMEMLAYACCPRDYNSections = ();
    my $AccPrAutoGen;
    my $StaticSection;
    my $DynamicSection;
    my $MemlaySection;
    my @StaticArrayInput;
    my @StaticArraySorted;
	my @StaticArrayOptimized;
    my @DynamicArrayInput;
	my $NumStatSections = 0;
	my $NumDynSections = 0;
    my $MemlayNameFound;

	# used for array sorting
	my $ct_arr = 0;
	my $numarrsub_stat = 0;
	my $LocalConnectIds = ();

	# used for header file
    my $AccPrIncludeString = "";	# code with include statements of header files to be included
	my $AccPrReportTxtHdr = "";
	my $AccPrReportTxtFooter = "";


    #============================================
    #==== (0) Get configuration info ============
    #============================================


    #--------------------------------------------------
    #---- Get block info pushed by MemLay -------------
    #--------------------------------------------------

    if (exists $$PtHash{ACCPR}->{SIA_ACCPR_MEMLAYBLOCK})
    {
	    @BlocksFromMemlay = @{$$PtHash{ACCPR}->{SIA_ACCPR_MEMLAYBLOCK}};
    }

    #--------------------------------------------------
    #---- Get configured static sections  -------------
    #--------------------------------------------------

    if (exists $$PtHash{ACCPR}->{SIA_ACCPR_STAT})
    {
       @ArrMEMLAYACCPRSections = @{$$PtHash{ACCPR}->{SIA_ACCPR_STAT}};
    }

    #--------------------------------------------------
    #---- Get configured dynamic sections  ------------
    #--------------------------------------------------

    if (exists $$PtHash{ACCPR}->{SIA_ACCPR_DYN})
    {
       @ArrMEMLAYACCPRDYNSections = @{$$PtHash{ACCPR}->{SIA_ACCPR_DYN}};
    }

    #--------------------------------------------------
    #---- Check if auto generation is enabled ---------
    #--------------------------------------------------

    if (exists $$PtHash{ACCPR}->{SIA_ACCPR_AUTO_GEN})
    {
    	# TODO: Consider to insert check that can only be enabled/disabled by FCC AccPr
        $AccPrAutoGen = $$PtHash{ACCPR}->{SIA_ACCPR_AUTO_GEN}->{content};
        $AccPrAutoGen =~ s/\s*//g;      # replace leading whitespace
        $AccPrAutoGen =~ tr/a-z/A-Z/;   # change to upper case

        if (($AccPrAutoGen ne "YES") && ($AccPrAutoGen ne "NO"))
        {
            conf_process::Exit("AccPr Config Error: SIA_ACCPR_AUTO_GEN is configured to '" . $AccPrAutoGen . "' but must be either YES or NO\n");
        }
    }
    else
    {
		$AccPrAutoGen = "NO";
    }
    #print("\nAccPr Config Info: SIA_ACCPR_AUTO_GEN = " . $AccPrAutoGen . "\n");


    #============================================
    #==== (1) Handling of static sections =======
    #============================================


    #--------------------------------------------------------------------------------
    #---- Get memory block information from MemLay if auto generation is enabled ----
    #--------------------------------------------------------------------------------

    if ($AccPrAutoGen eq "YES")
    {
	    #------------------------------------
	    #---- Auto generation is ENABLED ----
	    #------------------------------------

	    $numBlocksFromMemlay = @BlocksFromMemlay;
	    #print ("\nAccPr Config Info: Number of blocks pushed from MemLay: " . $numBlocksFromMemlay . "\n");
	    if ($numBlocksFromMemlay ne 0)
	    {
	    	#---- There is at least one block pushed from MemLay ----

	    	#---- Gather information from all MemLay blocks and put in @StaticArrayInput ----
            foreach $MemlaySection(@BlocksFromMemlay)
            {
                my @Secperm;
                my $LocalIds = ();
                $LocalIds->{ACCPR_START} = hex($MemlaySection->{STARTADR}->{content});	# number format
                $LocalIds->{ACCPR_END}   = hex($MemlaySection->{ENDADR}->{content});	# number format
                $LocalIds->{ID}          = $MemlaySection->{ID}->{content};
                @Secperm = AccPrGetDefaultProtMasks($LocalIds->{ID}, $MemlaySection->{MEMTYPE}->{content}, $MemlaySection->{PROGTYPE}->{content});
                $LocalIds->{ACCPR_DEV_READ_LEVEL}  = sprintf("0x%04X", $Secperm[0]);	# to text format
                $LocalIds->{ACCPR_DEV_WRITE_LEVEL} = sprintf("0x%04X", $Secperm[1]);	# to text format
                $LocalIds->{ACCPR_SER_READ_LEVEL}  = sprintf("0x%04X", $Secperm[2]);	# to text format
                $LocalIds->{ACCPR_SER_WRITE_LEVEL} = sprintf("0x%04X", $Secperm[3]);	# to text format
                $LocalIds->{CALL_FCT} = "NULL";
				# Make sure configuration source is available later on in AccPrOutputCodeAndReport()
                $LocalIds->{FileRef} = "addresses_pushed_by_memlay";

                $NumStatSections++;		# number of array elements
                push @StaticArrayInput,{%{$LocalIds}};
            }

		    #-------------------------------------------------------------------------------------------------
		    #---- Check if default protection masks must be overwritten and external function must be set ----
		    #-------------------------------------------------------------------------------------------------

            if (scalar(@ArrMEMLAYACCPRSections) > 0)	# Check if there are any static sections configured in MSR
	    	{
				my $foundID;

				#---- For each configured static section  ----

				foreach $StaticSection(@ArrMEMLAYACCPRSections)      # array of configured blocks
				{
					if (exists $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content})
					{
						#---- Static section references a MemLay block, now auto-complete its addresses ----

						$foundID = 0;
						my $MemlaySectionRefName = $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content};
						$MemlaySectionRefName =~ s/\s*//g;      # replace leading whitespace
						$MemlaySectionRefName =~ tr/a-z/A-Z/;   # change to upper case
						$StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content} = $MemlaySectionRefName;

						foreach my $Input(@StaticArrayInput)	# search for memlay section with equal name
						{
							if (($Input->{ID}) eq $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content})      # memlay section with equal name found
							{

								#---- Static section: Check if default read protection mask for development ECU must be overwritten ----

								if (exists $StaticSection->{SIA_ACCPR_STAT_DEV_READ_LEVEL}->{content})
								{
									my $StatSectionDevRdStr = $StaticSection->{SIA_ACCPR_STAT_DEV_READ_LEVEL}->{content};
									if ($StatSectionDevRdStr =~ /^0[xX][\da-fA-F]+$/)
									{
										$Input->{ACCPR_DEV_READ_LEVEL} = hex($StaticSection->{SIA_ACCPR_STAT_DEV_READ_LEVEL}->{content});   # replace read level
										if ($Input->{ACCPR_DEV_READ_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
										{
											conf_process::Exit("AccPr Config Error: Read protection mask for development ECU is outside allowed range of 0x0000...0xFFFF: " . $Input->{ACCPR_DEV_READ_LEVEL} . " for referenced MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
										}
										# Change from number to text format for handling in AccPrOutputCodeAndReport()
										$Input->{ACCPR_DEV_READ_LEVEL} = sprintf("0x%04X", $Input->{ACCPR_DEV_READ_LEVEL});
									}
									else
									{
										# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
										$Input->{ACCPR_DEV_READ_LEVEL} = "(" . $StaticSection->{SIA_ACCPR_STAT_DEV_READ_LEVEL}->{content} . ")";
									}
								}
								else	# TODO: consider to remove this else branch, i.e. for non-existing tags the default mask will be used
								{
									conf_process::Exit("AccPr Config Error: No read protection mask for development ECU configured for referenced MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
								}

								#---- Static section: Check if default write protection mask for development ECU must be overwritten ----

								if (exists $StaticSection->{SIA_ACCPR_STAT_DEV_WRITE_LEVEL}->{content})
								{
									my $StatSectionDevWrStr = $StaticSection->{SIA_ACCPR_STAT_DEV_WRITE_LEVEL}->{content};
									if ($StatSectionDevWrStr =~ /^0[xX][\da-fA-F]+$/)
									{
										$Input->{ACCPR_DEV_WRITE_LEVEL} = hex($StaticSection->{SIA_ACCPR_STAT_DEV_WRITE_LEVEL}->{content});  # replace write level
										if ($Input->{ACCPR_DEV_WRITE_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
										{
											conf_process::Exit("AccPr Config Error: Write protection mask for development ECU is outside allowed range of 0x0000...0xFFFF: " . $Input->{ACCPR_DEV_WRITE_LEVEL} . " for referenced MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
										}
										# Change from number to text format for handling in AccPrOutputCodeAndReport()
										$Input->{ACCPR_DEV_WRITE_LEVEL} = sprintf("0x%04X", $Input->{ACCPR_DEV_WRITE_LEVEL});
									}
									else
									{
										# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
										$Input->{ACCPR_DEV_WRITE_LEVEL} = "(" . $StaticSection->{SIA_ACCPR_STAT_DEV_WRITE_LEVEL}->{content} . ")";
									}
								}
								else	# TODO: consider to remove this else branch, i.e. for non-existing tags the default mask will be used
								{
									conf_process::Exit("AccPr Config Error: No write protection mask for development ECU configured for referenced MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
								}

								#---- Static section: Check if default read protection mask for series ECU must be overwritten ----

								if (exists $StaticSection->{SIA_ACCPR_STAT_SER_READ_LEVEL}->{content})
								{
									my $StatSectionSerRdStr = $StaticSection->{SIA_ACCPR_STAT_SER_READ_LEVEL}->{content};
									if ($StatSectionSerRdStr =~ /^0[xX][\da-fA-F]+$/)
									{
										$Input->{ACCPR_SER_READ_LEVEL} = hex($StaticSection->{SIA_ACCPR_STAT_SER_READ_LEVEL}->{content});   # replace read level
										if ($Input->{ACCPR_SER_READ_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
										{
											conf_process::Exit("AccPr Config Error: Read protection mask for series ECU is outside allowed range of 0x0000...0xFFFF: " . $Input->{ACCPR_SER_READ_LEVEL} . " for referenced MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
										}
										# Change from number to text format for handling in AccPrOutputCodeAndReport()
										$Input->{ACCPR_SER_READ_LEVEL} = sprintf("0x%04X", $Input->{ACCPR_SER_READ_LEVEL});
									}
									else
									{
										# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
										$Input->{ACCPR_SER_READ_LEVEL} = "(" . $StaticSection->{SIA_ACCPR_STAT_SER_READ_LEVEL}->{content} . ")";
									}
								}
								else	# TODO: consider to remove this else branch, i.e. for non-existing tags the default mask will be used
								{
									conf_process::Exit("AccPr Config Error: No read protection mask for series ECU configured for referenced MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
								}

								#---- Static section: Check if default write protection mask for series ECU must be overwritten ----

								if (exists $StaticSection->{SIA_ACCPR_STAT_SER_WRITE_LEVEL}->{content})
								{
									my $StatSectionSerWrStr = $StaticSection->{SIA_ACCPR_STAT_SER_WRITE_LEVEL}->{content};
									if ($StatSectionSerWrStr =~ /^0[xX][\da-fA-F]+$/)
									{
										$Input->{ACCPR_SER_WRITE_LEVEL} = hex($StaticSection->{SIA_ACCPR_STAT_SER_WRITE_LEVEL}->{content});  # replace write level
										if ($Input->{ACCPR_SER_WRITE_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
										{
											conf_process::Exit("AccPr Config Error: Write protection mask for series ECU is outside allowed range of 0x0000...0xFFFF: " . $Input->{ACCPR_SER_WRITE_LEVEL} . " for referenced MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
										}
										# Change from number to text format for handling in AccPrOutputCodeAndReport()
										$Input->{ACCPR_SER_WRITE_LEVEL} = sprintf("0x%04X", $Input->{ACCPR_SER_WRITE_LEVEL});
									}
									else
									{
										# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
										$Input->{ACCPR_SER_WRITE_LEVEL} = "(" . $StaticSection->{SIA_ACCPR_STAT_SER_WRITE_LEVEL}->{content} . ")";
									}
								}
								else	# TODO: consider to remove this else branch, i.e. for non-existing tags the default mask will be used
								{
									conf_process::Exit("AccPr Config Error: No write protection mask for series ECU configured for referenced MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
								}

								#---- Static section: Check if external function must be overwritten ----

								if (exists $StaticSection->{SIA_ACCPR_STAT_EXT_FUNC}->{content})  #check if additional callback function is configured
								{
									$Input->{CALL_FCT} = $StaticSection->{SIA_ACCPR_STAT_EXT_FUNC}->{content};        # replace callback function
								}

								# Verify that no start or end address is configured because they are fix derived from MemLay

								if (exists $StaticSection->{SIA_ACCPR_STAT_START}->{content})	# if section name is configured no start addr. is allowed
								{
									conf_process::Exit("AccPr Config Error: It is not allowed to configure a start address in static section that references MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
								}
								if (exists $StaticSection->{SIA_ACCPR_STAT_END}->{content})	# if section name is configured no end addr. is allowed
								{
									conf_process::Exit("AccPr Config Error: It is not allowed to configure an end address in static section that references MemLay block '" . $Input->{ID} . "' (in " . $StaticSection->{FileRef} . ")\n");
								}

								# Make sure configuration source is available later on in AccPrOutputCodeAndReport()
				                $Input->{FileRef} = "addresses_pushed_by_memlay and config from " . $StaticSection->{FileRef};

                                $foundID = 1;
                            }

						}	# for each static section that was automatically derived from MemLay
						if ($foundID == 0) # no memlay section with equal name found
						{
							conf_process::Exit("AccPr Config Error: The referenced MemLay block '" . $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content} . "' is not known in pushed info from MemLay\n");
						}
					}
					else
					{
						conf_process::Exit("AccPr Config Error: Because auto generation is enabled each configured static section must reference a MemLay block (in " . $StaticSection->{FileRef} . ")\n");
					}
				}	# for each configured static section
			}
	    }
	    else
	    {
            conf_process::Exit("AccPr Config Error: SIA_ACCPR_AUTO_GEN is enabled (YES) but no info pushed by rba_MemLay, consider to update to newer version of rba_MemLay\n");
	    }
    }
    elsif (scalar(@ArrMEMLAYACCPRSections) > 0)
    {
	    #-------------------------------------------------------------------------------------
	    #---- Auto generation is DISABLED and there are static sections configured -----------
	    #-------------------------------------------------------------------------------------

        #---- For each configured static section  ----

        foreach $StaticSection(@ArrMEMLAYACCPRSections)
        {
			my $LocalIds = ();

			if (exists $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content})    # memlay section name is configured
			{
			    #---- Static section references a MemLay block, now auto-complete its addresses ----

				$MemlayNameFound = 0;
				my $MemlaySectionRefName = $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content};
                $MemlaySectionRefName =~ s/\s*//g;      # replace leading whitespace
                $MemlaySectionRefName =~ tr/a-z/A-Z/;   # change to upper case
                $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content} = $MemlaySectionRefName;
                foreach $MemlaySection(@BlocksFromMemlay)          # search for memlay section with equal name
                {
                    # if ($MemlaySection->{ID} eq $MemlaySectionRefName)   # memlay section with equal name found
                    if (($MemlaySection->{ID}->{content}) eq ($StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content}))   # memlay section with equal name found
                    {
                            $LocalIds->{ID}          = $MemlaySection->{ID}->{content};
                            $LocalIds->{ACCPR_START} = hex ($MemlaySection->{STARTADR}->{content});     # take start add. from memlay section
                            $LocalIds->{ACCPR_END}   = hex ($MemlaySection->{ENDADR}->{content});       # take end add. from memlay section
                            $MemlayNameFound = 1;
                    }
                }
                if (exists $StaticSection->{SIA_ACCPR_STAT_START}->{content})	# if section name is configured no start addr. is allowed
                {
                	conf_process::Exit("AccPr Config Error: It is not allowed to configure a start address for static section that references MemLay block '" . $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content} . "' (in " . $StaticSection->{FileRef} . ")\n");
                }
                if (exists $StaticSection->{SIA_ACCPR_STAT_END}->{content})	# if section name is configured no end addr. is allowed
                {
                	conf_process::Exit("AccPr Config Error: It is not allowed to configure an end address for static section that references MemLay block '" . $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content} . "' (in " . $StaticSection->{FileRef} . ")\n");
                }
                if ($MemlayNameFound == 0)	# no memlay section with equal name found
                {
                	#conf_process::Exit("AccPr Config Error: There is a static section that references MemLay block '" . $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content} . "' which is not known to MemLay (in " . $StaticSection->{FileRef} . ")\n");

					# Change in strategy: When auto generation is disabled and a referenced MemLay section is actually missing (i.e. there is no
					#                     MemLay block with such a name) then ignore the corresponding static section, create a log entry but do not
					#                     abort the BCT run. From security perspective this strategy is OK because it does not weaken the access
					#                     restrictions. In fact, a non-existing static section belongs to the unconfigured memory areas which are
					#                     completely access-protected be default.
                	conf_process::Log("AccPr Config Warning: There is a static section that references MemLay block '" . $StaticSection->{SIA_ACCPR_STAT_MEMLAY_REF}->{content} . "' which is not known to MemLay (in " . $StaticSection->{FileRef} . ")\n");
					next;	# abort processing of current static section, continue with next static section
                }
			}
			else          # no memlay section name is configured
			{
			    #---- Static section does not reference a MemLay block, proceed normally ----

            	$LocalIds->{ID} = "";

				#---- Static Section: Start address according to configuration ----

            	if (exists $StaticSection->{SIA_ACCPR_STAT_START}->{content})    # check is start addr. is configured
				{
                	# Get Start address of block
					my $StatSectionStartStr = $StaticSection->{SIA_ACCPR_STAT_START}->{content};
                	if ($StatSectionStartStr =~ /^0[xX][\da-fA-F]+$/)
                	{
                		$LocalIds->{ACCPR_START} = hex($StaticSection->{SIA_ACCPR_STAT_START}->{content});
                		if ($LocalIds->{ACCPR_START} > 0xFFFFFFFF)	# check for 32-bit limit
						{
							conf_process::Exit("AccPr Config Error: Start address of static section is beyond allowed 32-bit range: " . sprintf("0x%X", $LocalIds->{ACCPR_START}) . " (in " . $StaticSection->{FileRef} . ")\n");
						}
                	}
                	else
                	{
	                    conf_process::Exit("AccPr Config Error: Start address of static section does not have hexadecimal format: '" . $StatSectionStartStr . "' (in " . $StaticSection->{FileRef} . ")\n");
                	}
				}
				else                              # no start addr. is configured
				{
                    conf_process::Exit("AccPr Config Error: No start address configured for static section (in " . $StaticSection->{FileRef} . ")\n");
				}

				#---- Static Section: End address according to configuration ----

				if (exists $StaticSection->{SIA_ACCPR_STAT_END}->{content})      # check is end addr. is configured
				{
					# Get End address of block
					my $StatSectionEndStr = $StaticSection->{SIA_ACCPR_STAT_END}->{content};
                	if ($StatSectionEndStr =~ /^0[xX][\da-fA-F]+$/)
                	{
						$LocalIds->{ACCPR_END} = hex($StaticSection->{SIA_ACCPR_STAT_END}->{content});
                		if ($LocalIds->{ACCPR_END} > 0xFFFFFFFF)	# check for 32-bit limit
						{
							conf_process::Exit("AccPr Config Error: End address of static section is beyond allowed 32-bit range: " . sprintf("0x%X", $LocalIds->{ACCPR_END}) . " (in " . $StaticSection->{FileRef} . ")\n");
						}
                	}
                	else
                	{
	                    conf_process::Exit("AccPr Config Error: End address of static section does not have hexadecimal format: '" . $StatSectionEndStr . "' (in " . $StaticSection->{FileRef} . ")\n");
                	}
				}
				else                             # no end addr. is configured
				{
                    conf_process::Exit("AccPr Config Error: No end address configured for static section starting at " . sprintf("0x%08X", $LocalIds->{ACCPR_START}) . " (in " . $StaticSection->{FileRef} . ")\n");
				}
			}

			#---- Static Section: Read protection mask for development ECU according to configuration ----

			if (exists $StaticSection->{SIA_ACCPR_STAT_DEV_READ_LEVEL}->{content})
			{
				my $StatSectionDevRdStr = $StaticSection->{SIA_ACCPR_STAT_DEV_READ_LEVEL}->{content};
                if ($StatSectionDevRdStr =~ /^0[xX][\da-fA-F]+$/)
                {
					$LocalIds->{ACCPR_DEV_READ_LEVEL} = hex($StaticSection->{SIA_ACCPR_STAT_DEV_READ_LEVEL}->{content});  # Get to Read Permission Level
					if ($LocalIds->{ACCPR_DEV_READ_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
					{
	                    conf_process::Exit("AccPr Config Error: Read protection mask for development ECU is outside allowed range of 0x0000...0xFFFF: " . sprintf("0x%X", $LocalIds->{ACCPR_DEV_READ_LEVEL}) . " (in " . $StaticSection->{FileRef} . ")\n");
					}
					# Change from number to text format for handling in AccPrOutputCodeAndReport()
					$LocalIds->{ACCPR_DEV_READ_LEVEL} = sprintf("0x%04X", $LocalIds->{ACCPR_DEV_READ_LEVEL});
                }
               	else
               	{
					# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
					$LocalIds->{ACCPR_DEV_READ_LEVEL} = "(" . $StaticSection->{SIA_ACCPR_STAT_DEV_READ_LEVEL}->{content} . ")";
               	}
			}
			else
			{
				conf_process::Exit("AccPr Config Error: No read protection mask for development ECU configured for static section ranging from " . sprintf("0x%08X", $LocalIds->{ACCPR_START}) . " to " . sprintf("0x%08X", $LocalIds->{ACCPR_END}) . " (in " . $StaticSection->{FileRef} . ")\n");
			}

			#---- Static Section: Write protection mask for development ECU according to configuration ----

			if (exists $StaticSection->{SIA_ACCPR_STAT_DEV_WRITE_LEVEL}->{content})
			{
				my $StatSectionDevWrStr = $StaticSection->{SIA_ACCPR_STAT_DEV_WRITE_LEVEL}->{content};
                if ($StatSectionDevWrStr =~ /^0[xX][\da-fA-F]+$/)
                {
					$LocalIds->{ACCPR_DEV_WRITE_LEVEL} = hex($StaticSection->{SIA_ACCPR_STAT_DEV_WRITE_LEVEL}->{content});  # Get to Write Permission Level
					if ($LocalIds->{ACCPR_DEV_WRITE_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
					{
						conf_process::Exit("AccPr Config Error: Write protection mask for development ECU is outside allowed range of 0x0000...0xFFFF: " . sprintf("0x%X", $LocalIds->{ACCPR_DEV_WRITE_LEVEL}) . " (in " . $StaticSection->{FileRef} . ")\n");
					}
					# Change from number to text format for handling in AccPrOutputCodeAndReport()
					$LocalIds->{ACCPR_DEV_WRITE_LEVEL} = sprintf("0x%04X", $LocalIds->{ACCPR_DEV_WRITE_LEVEL});
                }
                else
                {
					# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
					$LocalIds->{ACCPR_DEV_WRITE_LEVEL} = "(" . $StaticSection->{SIA_ACCPR_STAT_DEV_WRITE_LEVEL}->{content} . ")";
                }
			}
			else
			{
				conf_process::Exit("AccPr Config Error: No write protection mask for development ECU configured for static section ranging from " . sprintf("0x%08X", $LocalIds->{ACCPR_START}) . " to " . sprintf("0x%08X", $LocalIds->{ACCPR_END}) . " (in " . $StaticSection->{FileRef} . ")\n");
			}

			#---- Static Section: Read protection mask for series ECU according to configuration ----

			if (exists $StaticSection->{SIA_ACCPR_STAT_SER_READ_LEVEL}->{content})
			{
				my $StatSectionSerRdStr = $StaticSection->{SIA_ACCPR_STAT_SER_READ_LEVEL}->{content};
                if ($StatSectionSerRdStr =~ /^0[xX][\da-fA-F]+$/)
                {
					$LocalIds->{ACCPR_SER_READ_LEVEL} = hex($StaticSection->{SIA_ACCPR_STAT_SER_READ_LEVEL}->{content});  # Get to Read Permission Level
					if ($LocalIds->{ACCPR_SER_READ_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
					{
						conf_process::Exit("AccPr Config Error: Read protection mask for series ECU is outside allowed range of 0x0000...0xFFFF: " . sprintf("0x%X", $LocalIds->{ACCPR_SER_READ_LEVEL}) . " (in " . $StaticSection->{FileRef} . ")\n");
					}
					# Change from number to text format for handling in AccPrOutputCodeAndReport()
					$LocalIds->{ACCPR_SER_READ_LEVEL} = sprintf("0x%04X", $LocalIds->{ACCPR_SER_READ_LEVEL});
                }
                else
                {
					# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
					$LocalIds->{ACCPR_SER_READ_LEVEL} = "(" . $StaticSection->{SIA_ACCPR_STAT_SER_READ_LEVEL}->{content} . ")";
                }
			}
			else
			{
				conf_process::Exit("AccPr Config Error: No read protection mask for series ECU configured for static section ranging from " . sprintf("0x%08X", $LocalIds->{ACCPR_START}) . " to " . sprintf("0x%08X", $LocalIds->{ACCPR_END}) . " (in " . $StaticSection->{FileRef} . ")\n");
			}

			#---- Static Section: Write protection mask for series ECU according to configuration ----

			if (exists $StaticSection->{SIA_ACCPR_STAT_SER_WRITE_LEVEL}->{content})
			{
				my $StatSectionSerWrStr = $StaticSection->{SIA_ACCPR_STAT_SER_WRITE_LEVEL}->{content};
                if ($StatSectionSerWrStr =~ /^0[xX][\da-fA-F]+$/)
				{
					$LocalIds->{ACCPR_SER_WRITE_LEVEL} = hex($StaticSection->{SIA_ACCPR_STAT_SER_WRITE_LEVEL}->{content});  # Get to Write Permission Level
					if ($LocalIds->{ACCPR_SER_WRITE_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
					{
						conf_process::Exit("AccPr Config Error: Write protection mask for series ECU is outside allowed range of 0x0000...0xFFFF: " . sprintf("0x%X", $LocalIds->{ACCPR_SER_WRITE_LEVEL}) . " (in " . $StaticSection->{FileRef} . ")\n");
					}
					# Change from number to text format for handling in AccPrOutputCodeAndReport()
					$LocalIds->{ACCPR_SER_WRITE_LEVEL} = sprintf("0x%04X", $LocalIds->{ACCPR_SER_WRITE_LEVEL});
				}
				else
				{
					# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
					$LocalIds->{ACCPR_SER_WRITE_LEVEL} = "(" . $StaticSection->{SIA_ACCPR_STAT_SER_WRITE_LEVEL}->{content} . ")";
				}
			}
			else
			{
				conf_process::Exit("AccPr Config Error: No write protection mask for series ECU configured for static section ranging from " . sprintf("0x%08X", $LocalIds->{ACCPR_START}) . " to " . sprintf("0x%08X", $LocalIds->{ACCPR_END}) . " (in " . $StaticSection->{FileRef} . ")\n");
			}

			#---- Static Section: External function according to configuration ----

			if (exists $StaticSection->{SIA_ACCPR_STAT_EXT_FUNC}->{content})   # check if Callback fct is configured
			{
				$LocalIds->{CALL_FCT} = $StaticSection->{SIA_ACCPR_STAT_EXT_FUNC}->{content};  # replace Callback fct
			}
			else
			{
				$LocalIds->{CALL_FCT} = "NULL";	# default Callback fct is NULL
			}

			# Make sure configuration source is available later on in AccPrOutputCodeAndReport()
			$LocalIds->{FileRef} = $StaticSection->{FileRef};

			$NumStatSections++;		# counter of blocks
			push @StaticArrayInput,{%{$LocalIds}};     # all blocks were stored in @StaticArrayInput

        }	# for each configured static section

    }	# if regular static sections configured
	else
	{
		conf_process::Exit("AccPr Config Error: At least one static section must be configured (when auto generation is disabled)\n");
	}

    #--------------------------------------------
    #---- Sort the array of static sections -----
    #--------------------------------------------

	@StaticArraySorted = sort {$a->{ACCPR_START} <=> $b->{ACCPR_START}} @StaticArrayInput;  # sort in ascending order

    #-------------------------------------------------------------------------
    #---- Optimize the array of static sections (merge adjacent sections) ----
    #-------------------------------------------------------------------------

	foreach (@StaticArraySorted)            # search for connected blocks with same permissions
	{
		my $subfnc = 0;
		if ($ct_arr == 0)	# first block
		{
			$subfnc = 1;
		}
		else	# second and following blocks
		{
			# check if connected areas with same read/write permission level and callback fct
			if(   (($LocalConnectIds->{ACCPR_END}+1) == $_->{ACCPR_START})
				&& ($LocalConnectIds->{ACCPR_DEV_READ_LEVEL}  eq $_->{ACCPR_DEV_READ_LEVEL})
				&& ($LocalConnectIds->{ACCPR_DEV_WRITE_LEVEL} eq $_->{ACCPR_DEV_WRITE_LEVEL})
				&& ($LocalConnectIds->{ACCPR_SER_READ_LEVEL}  eq $_->{ACCPR_SER_READ_LEVEL})
				&& ($LocalConnectIds->{ACCPR_SER_WRITE_LEVEL} eq $_->{ACCPR_SER_WRITE_LEVEL})
				&& ($LocalConnectIds->{CALL_FCT}              eq $_->{CALL_FCT}))
			{
				$LocalConnectIds->{ACCPR_END}=$_->{ACCPR_END};      # extend section with new end address
				$LocalConnectIds->{ID}.="  ".$_->{ID};         # append the section
				$LocalConnectIds->{FileRef} .= " and " . $_->{FileRef};	# Make sure configuration sources are available later on in AccPrOutputCodeAndReport
				$numarrsub_stat++;
				$subfnc = 0;
			}
			else       # conditions no the same
			{
				push @StaticArrayOptimized,{%{$LocalConnectIds}};    # store the block into array
				$subfnc = 1;
			}
		}
		$ct_arr++;                       # counter of checked blocks
		if ($subfnc == 1)      # store the actuall block infomations
		{
			$LocalConnectIds->{ID}                    = $_->{ID};
			$LocalConnectIds->{ACCPR_START}           = $_->{ACCPR_START};
			$LocalConnectIds->{ACCPR_END}             = $_->{ACCPR_END};
			$LocalConnectIds->{ACCPR_DEV_READ_LEVEL}  = $_->{ACCPR_DEV_READ_LEVEL};
			$LocalConnectIds->{ACCPR_DEV_WRITE_LEVEL} = $_->{ACCPR_DEV_WRITE_LEVEL};
			$LocalConnectIds->{ACCPR_SER_READ_LEVEL}  = $_->{ACCPR_SER_READ_LEVEL};
			$LocalConnectIds->{ACCPR_SER_WRITE_LEVEL} = $_->{ACCPR_SER_WRITE_LEVEL};
			$LocalConnectIds->{CALL_FCT}              = $_->{CALL_FCT};
			$LocalConnectIds->{FileRef} = $_->{FileRef};	# Make sure configuration source is available later on in AccPrOutputCodeAndReport
		}

		if ($ct_arr == $NumStatSections)        # store the final block into array
		{
			push @StaticArrayOptimized,{%{$LocalConnectIds}};
		}
	}	# for each entry in the array of sorted static sections


    #=============================================
    #==== (2) Handling of dynamic sections =======
    #=============================================


	#---- Check if there are dynamic sections configured ----

	if (scalar(@ArrMEMLAYACCPRDYNSections) > 0)
	{
		foreach $DynamicSection(@ArrMEMLAYACCPRDYNSections)
		{
			my $LocalIds = ();
			my $NameMatch1 = "";
			my $NameMatch2 = "";
			my $isDynHexStartAddr = 0;	# flag that enables the hex comparison if both start and end address are configured hexadecimal

			#---- Dynamic Section: Start address according to configuration ----

			if (exists $DynamicSection->{SIA_ACCPR_DYN_START}->{content})	# check if Start address of dyn. block is configured
			{
				my $DynSectionStartStr = $DynamicSection->{SIA_ACCPR_DYN_START}->{content};	# Get Start address of dyn. block
                if ($DynSectionStartStr =~ /VAR_STARTADDR/)
                {
                	#---- Handling for VAR_STARTADDR() is needed ----
					$DynSectionStartStr = $`;
					$NameMatch1 = $';			# Get the string after the pattern
					$NameMatch1 =~ s/\)/\ /;	# Remove the brackets before and after the pattern
					$NameMatch1 =~ s/\(/\ /;
					$NameMatch1  =~ s/\s+//g;	# Remove spaces

					$DynSectionStartStr = "(uint32)&" . $NameMatch1;
                }
                elsif ($DynSectionStartStr =~ /VAR_ENDADDR/)
                {
					# Wrong macro usage detected
					conf_process::Exit("AccPr Config Error: Usage of macro VAR_ENDADDR() not allowed within configuration tag SIA_ACCPR_DYN_START: '" . $DynSectionStartStr . "' (in " . $DynamicSection->{FileRef} . ")\n");
                }
				# Check if start address in hexadecimal format
                if ($DynSectionStartStr =~ /^0[xX][\da-fA-F]+$/)
                {
                	# Detected hexadecimal format
                	$LocalIds->{ACCPR_START} = hex($DynSectionStartStr);	# number format
                	if ($LocalIds->{ACCPR_START} > 0xFFFFFFFF)	# check for 32-bit limit
					{
						conf_process::Exit("AccPr Config Error: Start address of dynamic section is beyond allowed 32-bit range: " . sprintf("0x%X", $LocalIds->{ACCPR_START}) . " (in " . $DynamicSection->{FileRef} . ")\n");
					}
					$isDynHexStartAddr = 1;
					# Hint: Changing item from number to text must be done one step later after comparison below (see $LocalIds->{ACCPR_START} = sprintf("0x%08X", $LocalIds->{ACCPR_START});)
                }
                else
                {
                	# Detected non-hexadecimal start address of dynamic section
                	$LocalIds->{ACCPR_START} = $DynSectionStartStr;		# text format
                }
			}
			else	# no Start address of dyn. block is configured
			{
				conf_process::Exit("AccPr Config Error: No start address configured for dynamic section (in " . $DynamicSection->{FileRef} . ")\n");
			}

			#---- Dynamic Section: End address according to configuration ----

			if (exists $DynamicSection->{SIA_ACCPR_DYN_END}->{content})	# check if End address of dyn. block is configured
			{
				my $DynSectionEndStr = $DynamicSection->{SIA_ACCPR_DYN_END}->{content};	# Get End address of dyn. block
                if ($DynSectionEndStr =~ /VAR_ENDADDR/)
                {
                	#---- Handling for VAR_ENDADDR() is needed ----
					$NameMatch2 = $`;		# Get the string before pattern
					my $tempMatch  = $';	# Get the string after the pattern , Copy to temporary variable
					if ($tempMatch =~ /\((\w*)\)/g)
					{
						$DynSectionEndStr = $1;
					}
					$NameMatch1 = $';           # Get the string after the pattern
					$NameMatch1 =~ s/\s+//g;	# Remove spaces
					$DynSectionEndStr = $NameMatch2 . "(uint32)&" . $DynSectionEndStr . " + sizeof($DynSectionEndStr)-1" . $NameMatch1;
                }
                elsif ($DynSectionEndStr =~ /VAR_STARTADDR/)
                {
					# wrong macro usage detected
					conf_process::Exit("AccPr Config Error: Usage of macro VAR_STARTADDR() not allowed within configuration tag SIA_ACCPR_DYN_END: '" . $DynSectionEndStr . "' (in " . $DynamicSection->{FileRef} . ")\n");
                }
				# Check if end address in hexadecimal format
                if ($DynSectionEndStr =~ /^0[xX][\da-fA-F]+$/)
                {
                	# Detected hexadecimal format
                	$LocalIds->{ACCPR_END} = hex($DynSectionEndStr);	# number format
                	if ($LocalIds->{ACCPR_END} > 0xFFFFFFFF)	# check for 32-bit limit
					{
						conf_process::Exit("AccPr Config Error: End address of dynamic section is beyond allowed 32-bit range: " . sprintf("0x%X", $LocalIds->{ACCPR_END}) . " (in " . $DynamicSection->{FileRef} . ")\n");
					}
					if ($isDynHexStartAddr ne 0)
					{
						# Both start and end address are configured in hexadecimal format, now compare
						if ($LocalIds->{ACCPR_END} < $LocalIds->{ACCPR_START})
						{
							conf_process::Exit("AccPr Config Error: End address " . sprintf("0x%08X", $LocalIds->{ACCPR_END}) . " cannot be lower than start address for dynamic section starting at " . sprintf("0x%08X", $LocalIds->{ACCPR_START}) . " (in " . $DynamicSection->{FileRef} . ")\n");
						}
					}
					# Change from number to text format for handling in AccPrOutputCodeAndReport()
					$LocalIds->{ACCPR_END} = sprintf("0x%08Xu", $LocalIds->{ACCPR_END});
                }
                else
                {
                	# Detected non-hexadecimal end address of dynamic section
                	$LocalIds->{ACCPR_END} = $DynSectionEndStr;		# text format
                }
                # Change start address from number to text format, because comparison is either done or was not needed (e.g. because end address with linker label)
				if ($isDynHexStartAddr ne 0)
				{
					# Change from number to text format can now be done (*after* the comparison)
					$LocalIds->{ACCPR_START} = sprintf("0x%08Xu", $LocalIds->{ACCPR_START});
				}
			}
			else	# no End address of dyn. block is configured
			{
				conf_process::Exit("AccPr Config Error: No end address configured for dynamic section (in " . $DynamicSection->{FileRef} . ")\n");
			}

			#---- Dynamic Section: Read protection mask for development ECU according to configuration ----

			if (exists $DynamicSection->{SIA_ACCPR_DYN_DEV_READ_LEVEL}->{content})	# check if Dev Read Permission Level is configured
			{
				my $DynSectionDevRdStr = $DynamicSection->{SIA_ACCPR_DYN_DEV_READ_LEVEL}->{content};
                if ($DynSectionDevRdStr =~ /^0[xX][\da-fA-F]+$/)
                {
                	$LocalIds->{ACCPR_DEV_READ_LEVEL} = hex($DynamicSection->{SIA_ACCPR_DYN_DEV_READ_LEVEL}->{content});	# Get to Read Permission Level
					if ($LocalIds->{ACCPR_DEV_READ_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
					{
	                    conf_process::Exit("AccPr Config Error: Read protection mask for development ECU is outside allowed range of 0x0000...0xFFFF: " . sprintf("0x%X", $LocalIds->{ACCPR_DEV_READ_LEVEL}) . " (in " . $DynamicSection->{FileRef} . ")\n");
					}
					# Change from number to text format for handling in AccPrOutputCodeAndReport()
					$LocalIds->{ACCPR_DEV_READ_LEVEL} = sprintf("0x%04X", $LocalIds->{ACCPR_DEV_READ_LEVEL});
                }
                else
                {
                	# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
                	$LocalIds->{ACCPR_DEV_READ_LEVEL} = "(" . $DynamicSection->{SIA_ACCPR_DYN_DEV_READ_LEVEL}->{content} . ")";
                }
			}
			else	# no Dev Read Permission Level is configured
			{
				conf_process::Exit("AccPr Config Error: No read protection mask for development ECU configured for dynamic section ranging from '" . $LocalIds->{ACCPR_START} . "' to '" . $LocalIds->{ACCPR_END} . "' (in " . $DynamicSection->{FileRef} . ")\n");
			}

			#---- Dynamic Section: Write protection mask for development ECU according to configuration ----

			if (exists $DynamicSection->{SIA_ACCPR_DYN_DEV_WRITE_LEVEL}->{content})	# check if Dev Write Permission Level is configured
			{
				my $DynSectionDevWrStr = $DynamicSection->{SIA_ACCPR_DYN_DEV_WRITE_LEVEL}->{content};
                if ($DynSectionDevWrStr =~ /^0[xX][\da-fA-F]+$/)
                {
					$LocalIds->{ACCPR_DEV_WRITE_LEVEL} = hex($DynamicSection->{SIA_ACCPR_DYN_DEV_WRITE_LEVEL}->{content});	# Get to Write Permission Level
					if ($LocalIds->{ACCPR_DEV_WRITE_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
					{
	                    conf_process::Exit("AccPr Config Error: Write protection mask for development ECU is outside allowed range of 0x0000...0xFFFF: " . sprintf("0x%X", $LocalIds->{ACCPR_DEV_WRITE_LEVEL}) . " (in " . $DynamicSection->{FileRef} . ")\n");
					}
					# Change from number to text format for handling in AccPrOutputCodeAndReport()
					$LocalIds->{ACCPR_DEV_WRITE_LEVEL} = sprintf("0x%04X", $LocalIds->{ACCPR_DEV_WRITE_LEVEL});
                }
                else
                {
                	# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
                	$LocalIds->{ACCPR_DEV_WRITE_LEVEL} = "(" . $DynamicSection->{SIA_ACCPR_DYN_DEV_WRITE_LEVEL}->{content} . ")";
                }
			}
			else	# no Dev Write Permission Level is configured
			{
				conf_process::Exit("AccPr Config Error: No write protection mask for development ECU configured for dynamic section ranging from '" . $LocalIds->{ACCPR_START} . "' to '" . $LocalIds->{ACCPR_END} . "' (in " . $DynamicSection->{FileRef} . ")\n");
			}

			#---- Dynamic Section: Read protection mask for series ECU according to configuration ----

			if (exists $DynamicSection->{SIA_ACCPR_DYN_SER_READ_LEVEL}->{content})	# check if Ser Read Permission Level is configured
			{
				my $DynSectionSerRdStr = $DynamicSection->{SIA_ACCPR_DYN_SER_READ_LEVEL}->{content};
                if ($DynSectionSerRdStr =~ /^0[xX][\da-fA-F]+$/)
                {
					$LocalIds->{ACCPR_SER_READ_LEVEL} = hex($DynamicSection->{SIA_ACCPR_DYN_SER_READ_LEVEL}->{content});	# Get to Read Permission Level
					if ($LocalIds->{ACCPR_SER_READ_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
					{
	                    conf_process::Exit("AccPr Config Error: Read protection mask for series ECU is outside allowed range of 0x0000...0xFFFF: " . sprintf("0x%X", $LocalIds->{ACCPR_SER_READ_LEVEL}) . " (in " . $DynamicSection->{FileRef} . ")\n");
					}
					# Change from number to text format for handling in AccPrOutputCodeAndReport()
					$LocalIds->{ACCPR_SER_READ_LEVEL} = sprintf("0x%04X", $LocalIds->{ACCPR_SER_READ_LEVEL});
                }
                else
                {
                	# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
                	$LocalIds->{ACCPR_SER_READ_LEVEL} = "(" . $DynamicSection->{SIA_ACCPR_DYN_SER_READ_LEVEL}->{content} . ")";
                }
			}
			else	# no Ser Read Permission Level is configured
			{
				conf_process::Exit("AccPr Config Error: No read protection mask for series ECU configured for dynamic section ranging from '" . $LocalIds->{ACCPR_START} . "' to '" . $LocalIds->{ACCPR_END} . "' (in " . $DynamicSection->{FileRef} . ")\n");
			}

			#---- Dynamic Section: Write protection mask for series ECU according to configuration ----

			if (exists $DynamicSection->{SIA_ACCPR_DYN_SER_WRITE_LEVEL}->{content})	# check if Ser Write Permission Level is configured
			{
				my $DynSectionSerWrStr = $DynamicSection->{SIA_ACCPR_DYN_SER_WRITE_LEVEL}->{content};
                if ($DynSectionSerWrStr =~ /^0[xX][\da-fA-F]+$/)
				{
					$LocalIds->{ACCPR_SER_WRITE_LEVEL} = hex($DynamicSection->{SIA_ACCPR_DYN_SER_WRITE_LEVEL}->{content});	# Get to Write Permission Level
					if ($LocalIds->{ACCPR_SER_WRITE_LEVEL} > 0xFFFF)	# check Limit 0xFFFF
					{
	                    conf_process::Exit("AccPr Config Error: Write protection mask for series ECU is outside allowed range of 0x0000...0xFFFF: " . sprintf("0x%X", $LocalIds->{ACCPR_SER_WRITE_LEVEL}) . " (in " . $DynamicSection->{FileRef} . ")\n");
					}
					# Change from number to text format for handling in AccPrOutputCodeAndReport()
					$LocalIds->{ACCPR_SER_WRITE_LEVEL} = sprintf("0x%04X", $LocalIds->{ACCPR_SER_WRITE_LEVEL});
				}
				else
				{
                	# Legacy mode for protection mask, e.g. to accept: (ACCPR_SECLEVEL11_12|ACCPR_SECLEVELFREE_1|ACCPR_SECLEVELFREE_2)
                	$LocalIds->{ACCPR_SER_WRITE_LEVEL} = "(" . $DynamicSection->{SIA_ACCPR_DYN_SER_WRITE_LEVEL}->{content} . ")";
				}
			}
			else	# no Ser Write Permission Level is configured
			{
				conf_process::Exit("AccPr Config Error: No write protection mask for series ECU configured for dynamic section ranging from '" . $LocalIds->{ACCPR_START} . "' to '" . $LocalIds->{ACCPR_END} . "' (in " . $DynamicSection->{FileRef} . ")\n");
			}

			#---- Dynamic Section: External function according to configuration ----

			if (exists $DynamicSection->{SIA_ACCPR_DYN_EXT_FUNC}->{content})	# check if external function is configured
			{
				$LocalIds->{CALL_FCT} = $DynamicSection->{SIA_ACCPR_DYN_EXT_FUNC}->{content};	# set external function
			}
			else
			{
				$LocalIds->{CALL_FCT} = "NULL";	# default external function is NULL
			}

			# Make sure configuration source is available later on in AccPrOutputCodeAndReport()
			$LocalIds->{FileRef} = $DynamicSection->{FileRef};

			$NumDynSections++;
			push @DynamicArrayInput,{%{$LocalIds}};

		}	# for each configured dynamic section

	}	# if dynamic sections configured


    #=================================================
    #==== (3) Check which header files are needed ====
    #=================================================


    $AccPrIncludeString = "";
	if (exists $$PtHash{ACCPR}->{SIA_ACCPR_INCLUDES})
	{
		my @AccPrHashIncludes = @{$$PtHash{ACCPR}->{SIA_ACCPR_INCLUDES}};
		my $myInclGroup;
		foreach $myInclGroup (@AccPrHashIncludes)
		{
			if (exists $myInclGroup->{SIA_ACCPR_INCLUDE})
			{
				my @myInclSingleArrays = @{$myInclGroup->{SIA_ACCPR_INCLUDE}};
				my $AccPrHashInclude;
				foreach $AccPrHashInclude (@myInclSingleArrays)
				{
					if ($AccPrHashInclude->{content} ne "")
					{
						$AccPrIncludeString .= "#include \"" . $AccPrHashInclude->{content} . "\"\n";
					}
				}
			}
		}
	}


    #---- Check maximum numbers of sections -----

	if ($NumStatSections > 100)	# TODO: use constant, also better ($NumStatSections - $numarrsub_stat) used?
	{
		conf_process::Exit("AccPr Config Error: Maximum number of static sections is 100, currently there are " . $NumStatSections . " configured\n");
	}
	if ($NumDynSections > 200)	# TODO: use constant
	{
		conf_process::Exit("AccPr Config Error: Maximum number of dynamic sections is 200, currently there are " . $NumDynSections . " configured\n");
	}

    conf_process::Log("...Done initializing. \n");


    #=================================================
    #==== (4) Processing all info for output =========
    #=================================================

    conf_process::Log("# begin generate phase for ". WhoAmI() . "\n");

	#--------------------------------------------------
	#---- Prepare info for accpr_report.txt -----------
	#--------------------------------------------------

    $AccPrReportTxtHdr .= "The Details of Read and Write access Bits:\n";
    $AccPrReportTxtHdr .= "-----------------------------------------";
    $AccPrReportTxtHdr .= "\nThe 16 bits of read and write access\n(b15 b14 b13 ...b2 b1 b0)";
    $AccPrReportTxtHdr .= " stand for\n(S15 S14 S13 ...S2 S1 S0) 16 security levels\n";
    $AccPrReportTxtHdr .= "\nS0\t:ACCPR_SECLEVEL1_2\nS1\t:ACCPR_SECLEVEL3_4\n";
    $AccPrReportTxtHdr .= "S2\t:ACCPR_SECLEVEL5_6\nS3\t:ACCPR_SECLEVEL7_8\n";
    $AccPrReportTxtHdr .= "S4\t:ACCPR_SECLEVEL9_10\nS5\t:ACCPR_SECLEVEL11_12\nS6\t:ACCPR_SECLEVEL13_14\n";
    $AccPrReportTxtHdr .= "S7\t:ACCPR_SECLEVEL15_16\nS8\t:ACCPR_SECLEVELFREE_1\nS9\t:ACCPR_SECLEVELFREE_2\nS10\t:ACCPR_SECLEVELFREE_3\n";
    $AccPrReportTxtHdr .= "S11\t:ACCPR_SECLEVELFREE_4\nS12\t:ACCPR_SECLEVELFREE_5\nS13\t:";
    $AccPrReportTxtHdr .= "ACCPR_SECLEVELFREE_6\nS14\t:ACCPR_SECLEVELFREE_7\nS15";
    $AccPrReportTxtHdr .= "\t:ACCPR_SECLEVELFREE_8\n\n1: Access permitted\n0: Access Denied\n\n\n\n";
    $AccPrReportTxtHdr .= "The following two sections summarize the static and the dynamic table:\n";
    $AccPrReportTxtHdr .= "----------------------------------------------------------------------\n";

	$AccPrReportTxtFooter .= "\n";
	$AccPrReportTxtFooter .= "The following header files are included by configuration (project specific):\n";
    $AccPrReportTxtFooter .= "----------------------------------------------------------------------------\n";
    $AccPrReportTxtFooter .= $AccPrIncludeString . "\n\n";

	#-----------------------------------------------------------------
	#---- Output header files to be included in accpr_auto_conf.h ----
	#-----------------------------------------------------------------

    $hfile =~ s/<\/ACCPR_INCLUDE_H_FILES\/>/$AccPrIncludeString/g;

	#------------------------------------------------------------
	#---- Ouput C-code for static table to accpr_auto_conf.c ----
	#------------------------------------------------------------

	$AccPrReportTxtString = "";
	$AccPrTableCodeString = "";
	&AccPrOutputCodeAndReport("stat", @StaticArrayOptimized);	# generate string with static table for accpr_auto_conf
    $cfile =~ s/<\/ACCPR_STATIC_TABLE_CONF\/>/$AccPrTableCodeString/g;

	#-------------------------------------------------------------
	#---- Ouput C-code for dynamic table to accpr_auto_conf.c ----
	#-------------------------------------------------------------

	$AccPrTableCodeString = "";
	&AccPrOutputCodeAndReport("dyn",  @DynamicArrayInput);		# generate string with dynamic table for accpr_auto_conf
    $cfile =~ s/<\/ACCPR_DYNAMIC_TABLE_CONF\/>/$AccPrTableCodeString/g;

	#-------------------------------------------------------------------
	#---- Set output of necessary hash defines in accpr_auto_conf.h ----
	#-------------------------------------------------------------------

	my $AccPrHeaderDefinesString = "\n";
	$AccPrHeaderDefinesString .= "#define NUM_STAT_SECTIONS     " . ($NumStatSections - $numarrsub_stat) . "\n";
	$AccPrHeaderDefinesString .= "#define NUM_DYN_SECTIONS      " . $NumDynSections . "\n\n";
    $hfile =~ s/<\/ACCPR_HASH_DEFINES\/>/$AccPrHeaderDefinesString/g;

	#--------------------------------------------------------------
	#---- Output referenced linker labels to accpr_auto_conf.h ----
	#--------------------------------------------------------------

    $AccPrExternLinkerLabelsString .= "\n";
    $hfile =~ s/<\/ACCPR_USED_LINKER_LABELS\/>/$AccPrExternLinkerLabelsString/g;

    ################################################################################################
    # Start of ACCPR Export File generation
    ################################################################################################

	# Generate XML content for accpr_export.xml
	$expFileXcpAgis = AccPrGetExportFileContent(\@BlocksFromMemlay, \@StaticArrayOptimized);

    $exptempfile = "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"no\"?>\n";
    $exptempfile .= "<!DOCTYPE CONF PUBLIC \"-//Robert Bosch GmbH//DTD CONF V 1.0//EN\" \"medc17_auto_export.dtd\">\n";
    $exptempfile .= "<CONF>\n";
    $exptempfile .= "\t<CFGEXP>\n";
    $exptempfile .= "\t\t<CFGEXP_ACCPR>\n";
    $exptempfile .= "\t\t\t<CFGEXP_ACCPR_XCPAGIS>\n";
    $exptempfile .= $expFileXcpAgis;
    $exptempfile .= "\t\t\t</CFGEXP_ACCPR_XCPAGIS>\n";
    $exptempfile .= "\t\t</CFGEXP_ACCPR>\n";
    $exptempfile .= "\t</CFGEXP>\n";
    $exptempfile .= "</CONF>\n";

    ################################################################################################
    # Write configuration files
    ################################################################################################

    # Define file names and contents
    @hashGenerateFiles = (
        {
            FILENAME => $$PtIncDir . $gen_files{"headers"}[0],
            CONTENT => "$hfile",
        },
        {
            FILENAME => $$PtSrcDir . $gen_files{"csources"}[0],
            CONTENT => "$cfile",
        },
        {
            FILENAME => $$PtReportDir . "/accpr_report.txt",
            CONTENT => "MDG1 AccPr Report File\n" . "----------------------\n\n\n" . "$AccPrReportTxtHdr" . "$AccPrReportTxtString" . "$AccPrReportTxtFooter",
        },
        {
            FILENAME => $$PtExportDir . $gen_files{"exports"}[0],
            CONTENT => "$exptempfile",
        },
	);

}


####################################################################################################
# generate method
####################################################################################################
sub Generate
{
    my $name;
    local $/;

    # For test purposes write the generated hash as text to a file
    conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_accpr", "SIA_ACCPR");

    conf_process::Log("# begin writing configuration files");

    # loop through all files which have to be generated
    foreach $name (@hashGenerateFiles)
    {
        conf_process::GenerateFile($name->{FILENAME},
                                   $name->{CONTENT});

    }
    conf_process::Log(" ...done.\n");

}


####################################################################################################
# Function AccPrOutputCodeAndReport
#
# Outputs code an report text to global variables for later output to accpr_auto_conf and accpr_report.
#
# Note: adapted from memlay_process.pm
#
# \param   type of passed array, either "stat" for static sections or "dyn" for dynamic sections
# \param   array with valid sections
# \retval  none
####################################################################################################
sub AccPrOutputCodeAndReport
{
	my ($accpr_mode,@inarr) = @_;
	my $PrevStatSectionEndAddr = 0;
	my $loopcount = 0;

	#-----------------------------------------------------------------------
	#---- Prepare file header depending on static/dynamic section array ----
	#-----------------------------------------------------------------------

	if ($accpr_mode eq "stat")
	{
		#---- Output code for static table for accpr_auto_conf ----
		# Hint: The following two lines are not necessary anymore, because now already in accpr_template_conf.ct
		#$AccPrTableCodeString .= "AccPr_TableEntry_t const AccPr_StatTable[NUM_STAT_SECTIONS] =\n";
		#$AccPrTableCodeString .= "{\n";

		#---- Output text for static table header for accpr_report ----
		$AccPrReportTxtString .= "\n\n";
		$AccPrReportTxtString .= "-------------------------------------------\n";
		$AccPrReportTxtString .= "---- STATIC sections (complete list) ------\n";
		$AccPrReportTxtString .= "-------------------------------------------\n\n";
		$AccPrReportTxtString .= "Notes:\n\n";
		$AccPrReportTxtString .= "(1) For static sections only numerical start and end addresses are allowed.\n\n";
		$AccPrReportTxtString .= "(2) If a section name shows up (e.g. SYSRAM) then the corresponding\n";
		$AccPrReportTxtString .= "address information was pushed by MemLay. If there is more than one\n";
		$AccPrReportTxtString .= "section name listed (e.g. ASW0  ASW1) then the address range was merged\n";
		$AccPrReportTxtString .= "into one static section because protection masks and external function\n";
		$AccPrReportTxtString .= "are identical.\n\n";
	}
	elsif ($accpr_mode eq "dyn")
	{
		#---- Output code for dynamic table for accpr_auto_conf ----
		# Hint: The following two lines are not necessary anymore, because now already in accpr_template_conf.ct
		#$AccPrTableCodeString .= "AccPr_TableEntry_t const AccPr_DynTable[NUM_DYN_SECTIONS] =\n";
		#$AccPrTableCodeString .= "{\n";

		#---- Output text for dynamic table header for accpr_report ----
		$AccPrReportTxtString .= "\n\n";
		$AccPrReportTxtString .= "-------------------------------------------\n";
		$AccPrReportTxtString .= "---- DYNAMIC sections (complete list) -----\n";
		$AccPrReportTxtString .= "-------------------------------------------\n\n";
	}

	#------------------------------------------------------
	#---- Handle all sections in the passed array ---------
	#------------------------------------------------------

	foreach (@inarr)
	{
		# Set a comma between elements (of course only when it is not the first element)
		if ($loopcount ne 0)
		{
			$AccPrTableCodeString .= ",\n";
		}

		if ($accpr_mode eq "stat")
		{
			#----------------------------------------------
			#---- Handle generation of static table -------
			#----------------------------------------------

			# Note: At this point start and end address still have number format (instead of text) because of the following comparison and the overlap check

			#---- Check that end address is higher than or equal to start address ----
			if ($_->{ACCPR_END} < $_->{ACCPR_START})
			{
				conf_process::Exit("AccPr Config Error: End address " . sprintf("0x%08X", $_->{ACCPR_END}) . " cannot be lower than start address for static section starting at " . sprintf("0x%08X", $_->{ACCPR_START}) . " (in " . $_->{FileRef} . ")\n");
			}

			#---- Check that start address of current section is higher ----
			#---- then the end address of the previous static section ------
			if ($PrevStatSectionEndAddr ne 0)	# Makes only sense if it is not the first static section
			{
				if ($PrevStatSectionEndAddr >= $_->{ACCPR_START})
				{
					conf_process::Exit("AccPr Config Error: Static section starting at " . sprintf("0x%08X", $_->{ACCPR_START}) . " overlaps with static section that ends at " . sprintf("0x%08X", $PrevStatSectionEndAddr) . " (in " . $_->{FileRef} . ")\n");
				}
			}
			$PrevStatSectionEndAddr = $_->{ACCPR_END};

			#---- Output code for start and end address for accpr_auto_conf ----
			$AccPrTableCodeString .= "\t/* Section name(s): " . $_->{ID} . " */\n";
			$AccPrTableCodeString .= "\t{\n";
			$AccPrTableCodeString .= sprintf("\t\t0x%08X", $_->{ACCPR_START}) . "u,\t\t\t/* start address */\n";
			$AccPrTableCodeString .= sprintf("\t\t0x%08X", $_->{ACCPR_END})   . "u,\t\t\t/* end address */\n";
			#---- Output text for start and end address for accpr_report ----
			$AccPrReportTxtString .= "Section name(s)                            " . $_->{ID} . "\n";
			$AccPrReportTxtString .= "Start address:                             " . sprintf("0x%08X\n", $_->{ACCPR_START});
			$AccPrReportTxtString .= "End address:                               " . sprintf("0x%08X\n", $_->{ACCPR_END});
		}
		elsif ($accpr_mode eq "dyn")
		{
			#----------------------------------------------
			#---- Handle generation of dynamic table ------
			#----------------------------------------------

			# Note: At this point start and end address already have text format (because linker labels allowed etc.)

			$AccPrTableCodeString .= "\t{\n";
			my $LinkerLabelName = "";

			#---- Dynamic Section: Start address ----

			# Special treatment if linker label is used for start address
            if ($_->{ACCPR_START} =~ m/^__/)	# linker label is used
            {
                $LinkerLabelName = $_->{ACCPR_START};
                # Add an extern declaration to accpr_auto_conf if not already added
                if (!($AccPrExternLinkerLabelsString =~ m/$LinkerLabelName/))
                {
                	# Add extern declaration for linker label to accpr_auto_conf
					$AccPrExternLinkerLabelsString .= "RBA_MEMLAY_USE_LABEL (extern uint32, " . $_->{ACCPR_START} . "[]);\n";
                }
                # Add prefix to linker label that it will look like e.g. "(uint32)&__MY_LINKER_LABEL_START"
                $_->{ACCPR_START} = "(uint32)&" . $_->{ACCPR_START};
            }

			#---- Dynamic Section: End address ----

			# Special treatment if linker label is used for end address
            if ($_->{ACCPR_END} =~ m/^__/)	# linker label is used
            {
                $LinkerLabelName = $_->{ACCPR_END};
                # Add an extern declaration to accpr_auto_conf if not already added
                if (!($AccPrExternLinkerLabelsString =~ m/$LinkerLabelName/))
                {
                	# Add extern declaration for linker label to accpr_auto_conf
					$AccPrExternLinkerLabelsString .= "RBA_MEMLAY_USE_LABEL (extern uint32, " . $_->{ACCPR_END} . "[]);\n";
                }
                # Add prefix to linker label that it will look like e.g. "(uint32)&__MY_LINKER_LABEL_END"
                $_->{ACCPR_END} = "(uint32)&" . $_->{ACCPR_END};
            }

			#---- Output code for start and end address for accpr_auto_conf ----
			$AccPrTableCodeString .= "\t\t" . $_->{ACCPR_START} . ",\t\t\t/* start address */\n";
			$AccPrTableCodeString .= "\t\t" . $_->{ACCPR_END}   . ",\t\t\t/* end address */\n";
			#---- Output text for start and end address for accpr_report ----
			$AccPrReportTxtString .= "Start address:                             " . $_->{ACCPR_START} . "\n";
			$AccPrReportTxtString .= "End address:                               " . $_->{ACCPR_END}   . "\n";
		}

		#-------------------------------------------------------
		#---- Common part for both static and dynamic table ----
		#-------------------------------------------------------

		#---- Output code for protection masks for accpr_auto_conf ----
		$AccPrTableCodeString .= "\t\t" . $_->{ACCPR_DEV_READ_LEVEL}  . ",\t\t\t/* read protection mask for development ECU */\n";
		$AccPrTableCodeString .= "\t\t" . $_->{ACCPR_DEV_WRITE_LEVEL} . ",\t\t\t/* write protection mask for development ECU */\n";
		$AccPrTableCodeString .= "\t\t" . $_->{ACCPR_SER_READ_LEVEL}  . ",\t\t\t/* read protection mask for series ECU */\n";
		$AccPrTableCodeString .= "\t\t" . $_->{ACCPR_SER_WRITE_LEVEL} . ",\t\t\t/* write protection mask for series ECU */\n";

		#---- Output text for protection masks for accpr_report ----
		$AccPrReportTxtString .= "Read protection mask for development ECU:  " . $_->{ACCPR_DEV_READ_LEVEL}  . "\n";
		$AccPrReportTxtString .= "Write protection mask for development ECU: " . $_->{ACCPR_DEV_WRITE_LEVEL} . "\n";
		$AccPrReportTxtString .= "Read protection mask for series ECU:       " . $_->{ACCPR_SER_READ_LEVEL}  . "\n";
		$AccPrReportTxtString .= "Write protection mask for series ECU:      " . $_->{ACCPR_SER_WRITE_LEVEL} . "\n";

		#---- Output code for external function for accpr_auto_conf ----
		$AccPrTableCodeString .= "\t\t" . $_->{CALL_FCT} . "\t\t\t/* external function */\n";
		$AccPrTableCodeString .= "\t}";
		#---- Output text for external function for accpr_report ----
		$AccPrReportTxtString .= "External function:                         " . $_->{CALL_FCT} . "\n\n";

		$loopcount++;
	}

	#---- Output code for closure of table for accpr_auto_conf ----
	$AccPrTableCodeString .= "\n";
}


####################################################################################################
# Function AccPrGetExportFileContent
#
# This function inspects all MemLay blocks that are marked with program type "Code" or "Data" and
# checks if the corresponding AccPr static section allows read access in a development ECU.
#
# The result is returned as an XML-formatted string and will later be written to the export file.
# The information is needed by the AGI script (that generates the projects A2L file) to decide if
# INCA is able to calculate a checksum for the MemLay block or not (via XCP).
#
# \param   array reference of MemLay blocks
# \param   array reference of AccPr static sections
# \retval  XML-formatted string with export information
####################################################################################################
sub AccPrGetExportFileContent
{
	my @_MemLayBlocks_a   = @{$_[0]};
	my @_StaticSections_a = @{$_[1]};
	my $_resultStr = "";

	# For all MemLay blocks
	foreach my $_MemLayBlock (@_MemLayBlocks_a)
	{
		# Check if all needed MemLay information is available, should always be true
		if (	(exists $_MemLayBlock->{STARTADR}->{content})
			&&	(exists $_MemLayBlock->{ENDADR}->{content})
			&&	(exists $_MemLayBlock->{ID}->{content})
			&&	(exists $_MemLayBlock->{PROGTYPE}->{content})	)
		{
			# Check if current MemLay block has program type "Code" or "Data"
			if (	(uc($_MemLayBlock->{PROGTYPE}->{content}) eq "CODE")
				||	(uc($_MemLayBlock->{PROGTYPE}->{content}) eq "DATA")	)
			{
				# Initialize access marker
				my $_accessReadDevEcu = ACCPR_READ_DEVECU_NO;	# no access when no static section found below

				# Search the static section that completely covers current MemLay block and determine read access status
				foreach my $_StaticSection (@_StaticSections_a)
				{
					# Check if static section covers MemLay block completely
					if (	($_StaticSection->{ACCPR_START} <= hex($_MemLayBlock->{STARTADR}->{content}))
						&&	($_StaticSection->{ACCPR_END}   >= hex($_MemLayBlock->{ENDADR}->{content}))	)
					{
						# Static section covers MemLay block, now detect impact on MemLay block
						if ((hex($_StaticSection->{ACCPR_DEV_READ_LEVEL}) eq 0xFFFF) && ($_StaticSection->{CALL_FCT} eq "NULL"))
						{
							# (1) Full read access in development ECU and no external function configured
							$_accessReadDevEcu = ACCPR_READ_DEVECU_YES;
						}
						elsif ((hex($_StaticSection->{ACCPR_DEV_READ_LEVEL}) eq 0xFFFF) && ($_StaticSection->{CALL_FCT} ne "NULL"))
						{
							# (2) Full read access in development ECU but external function configured that decides during ECU runtime
							$_accessReadDevEcu = ACCPR_READ_DEVECU_RUNTIME;
						}
						else
						{
							# (3) No full read access in development ECU (i.e. protection mask lower than 0xFFFF; in most cases equal to 0x0000)
							$_accessReadDevEcu = ACCPR_READ_DEVECU_NO;
						}
						last;	# leave inner foreach loop
					}
				}

				# Set export information for current MemLay block
				$_resultStr .= "\t\t\t\t<CFGEXP_ACCPR_XCPAGI>\n";
				{
					# Export block name and program type
					$_resultStr .= "\t\t\t\t\t<CFGEXP_IBNAME>"   . $_MemLayBlock->{ID}->{content}       . "</CFGEXP_IBNAME>\n";
					$_resultStr .= "\t\t\t\t\t<CFGEXP_PROGTYPE>" . $_MemLayBlock->{PROGTYPE}->{content} . "</CFGEXP_PROGTYPE>\n";
					# Export information for read access in development ECU
					$_resultStr .= "\t\t\t\t\t<CFGEXP_READABLE_DEVECU>" . $_accessReadDevEcu . "</CFGEXP_READABLE_DEVECU>\n";
				}
				$_resultStr .= "\t\t\t\t</CFGEXP_ACCPR_XCPAGI>\n";
			}
		}
	}
	return $_resultStr;
}


####################################################################################################
# Function AccPrGetDefaultProtMasks
#
# Determines all four default protection masks based on MemLay block id, mem type and prog type.
#
# Note: adapted from memlay_process.pm
#
# \param   MemLay block id
# \param   MemLay block memory type
# \param   MemLay block prog type
# \retval  protection masks for read and write direction for both development and series ECU
####################################################################################################
sub AccPrGetDefaultProtMasks
{
    my $checkId       = $_[0];
    my $checkMemtype  = $_[1];
    my $checkProgtype = $_[2];
    my @per;

	# Check if the MemLay block name contains "HSM" or "ECUSECUSRV"
    if ($checkId =~ /HSM|ECUSECUSRV/)	# no read or write access, no matter which mem type
    {
        $per[0] = 0x0000;	# read protection mask for development ECU
        $per[1] = 0x0000;	# write protection mask for development ECU
        $per[2] = 0x0000;	# read protection mask for series ECU
        $per[3] = 0x0000;	# write protection mask for series ECU
    }
	# Check if the MemLay block memory type contains "Flash", i.e. is a block in PFlash
    elsif ($checkMemtype =~ /Flash/)	# no write access, read access only in development ECU
										# See below for special handling of Data blocks (e.g. DS0)
    {
        $per[0] = 0xFFFF;	# read protection mask for development ECU
        $per[1] = 0x0000;	# write protection mask for development ECU
        $per[2] = 0x0000;	# read protection mask for series ECU
        $per[3] = 0x0000;	# write protection mask for series ECU
    }
	# Check if the MemLay block memory type contains "Ram", i.e. is a RAM block
    elsif ($checkMemtype =~ /Ram/)	# no write access, only read access
    {
        $per[0] = 0xFFFF;	# read protection mask for development ECU
        $per[1] = 0x0000;	# write protection mask for development ECU
        $per[2] = 0xFFFF;	# read protection mask for series ECU
        $per[3] = 0x0000;	# write protection mask for series ECU
    }
	# For a block that is no RAM block and no block in PFlash (code should never be reached)
    else	# no read or write access for unknown blocks
    {
        $per[0] = 0x0000;	# read protection mask for development ECU
        $per[1] = 0x0000;	# write protection mask for development ECU
        $per[2] = 0x0000;	# read protection mask for series ECU
        $per[3] = 0x0000;	# write protection mask for series ECU
    }

	# Special handling for blocks with prog type "Data" (usually DS0)
	if ($checkProgtype =~ /Data/)
	{
		# Enable write access in development ECU to allow calibration via XCP
        $per[1] = 0xFFFF;	# write protection mask for development ECU
	}

    return @per;
}


# anonymous function
{
    1;
}
