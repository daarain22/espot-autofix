#<RBHead>
#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************
#</RBHead>

package rba_MemLay_Safeguard_EcucProc;
use strict;
use conf_process;
use warnings;
use Data::Dumper;

#**********************************************************************************************************************
# Actions
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Generate: Generates all output files of this module
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------

sub Generate
{
	# Store supplied information
	my $dirGenLinkerFiles_s = $_[1][1]; # TODO Modify this to the path of the actual group.inv file to be generated, once this path is specified
	my $dirScripts_s   		= $_[2];
	my $dirReports_s        = $_[1][6];

	# Create initial log entry
	my $nameAction_s = '< rba_MemLay_Safeguard_Generate > ';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC hash for rba_MemLay_Sfgd
    my $rba_MemLay_Sfgd_ph = conf_process::Pop('rba_MemLay');

    # Print rba_MemLay_Sfgd configured hash
    #print Dumper($rba_MemLay_Sfgd_ph);

    # Get the ECUC hash for rba_MemLay_SafeGuard
    my $rba_MemLay_SafeGuard_ph;
    if (exists($rba_MemLay_Sfgd_ph->{'rba_MemLay_SfgdConfig'}))
    #if((defined($rba_MemLay_Sfgd_ph->{'rba_MemLay_SfgdConfig'})) && ({$rba_MemLay_Sfgd_ph}->{'rba_MemLay_SfgdConfig'}))
    {
        $rba_MemLay_SafeGuard_ph = $rba_MemLay_Sfgd_ph->{'rba_MemLay_SfgdConfig'}{'rba_MemLay_SafeGuard'};
    }

    # Read the ecuc values, validate them and save them in a hash
    my %ecucSfgdEcucValues_h;
    if ((defined($rba_MemLay_SafeGuard_ph)) && (%{$rba_MemLay_SafeGuard_ph}))
    {
        %ecucSfgdEcucValues_h = GetSfgdEcucValues($nameAction_s, $rba_MemLay_SafeGuard_ph);
    }

	# Invoke the actual generator methods
	GenerateCfgSfgdGroupInv($nameAction_s, $dirGenLinkerFiles_s, \%ecucSfgdEcucValues_h);
	GenerateReport($nameAction_s, $dirScripts_s, $dirReports_s, \%ecucSfgdEcucValues_h);

	# Push information (linkerLabel) about generated section to RamInit <- TODO this needs to be moved to a separate forward action
    if (%ecucSfgdEcucValues_h)
    {
        PushSectionRamInit(\%ecucSfgdEcucValues_h);
    }

	# Create final log entry
	conf_process::Log("Action \"$nameAction_s\" finished.");
    conf_process::Log("");
}

#**********************************************************************************************************************
# Generator methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgSfgdGroupInv: Generates the pre-compile time group.inv file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to  Sfgd validated configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgSfgdGroupInv
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirDestination_s = $_[1];
	my $ecucSfgd_ph      = $_[2];

	# Extend the action name with routine for better error reporting
	my $nameActionWithRoutineName_s = "$nameAction_s" . '< GenerateCfgSfgdGroupInv > ';

	# Generate a string holding the input data to the file rba_MemLay_Sfgd_Group_Cfg.inv
	my $GroupInv_s = '';

	if ((defined($ecucSfgd_ph)) && (%{$ecucSfgd_ph}))
	{
		$GroupInv_s = CreateGroupInvString($nameActionWithRoutineName_s, $ecucSfgd_ph->{'SfgdApps'});
	}

	# Write the filled out string to the output file
	my $nameGenFile_s = 'rba_MemLay_Sfgd_Group_Cfg.h'; # TODO: The extension must be changed to ".inv" once this class is made available in the bamf file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $GroupInv_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates a text report file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to  Sfgd validated configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucSfgd_ph      = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_MemLay_Sfgd_Report.rt';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_MemLay_Sfgd', $dirSource_s . $nameTemplateFile_s);

    # Create an sfgd report string
    # -----------------------------
    my $SfgdReport_s = '';

    my $AppTpl_s = << 'APPLICATION_TEMPLATE';
_______________________________________________________________________________
* Application name:    </APPNAME/>
_______________________________________________________________________________
-------------------------------------------------------------------------------
 Configured values of this application
-------------------------------------------------------------------------------
* rba_MemLay_Sfgd_Bss      :    </rba_MemLay_Sfgd_Bss/>
* rba_MemLay_Sfgd_Core     :    </rba_MemLay_Sfgd_Core/>
* rba_MemLay_Sfgd_Data     :    </rba_MemLay_Sfgd_Data/>
* rba_MemLay_Sfgd_Sbss     :    </rba_MemLay_Sfgd_Sbss/>
* rba_MemLay_Sfgd_Sdata    :    </rba_MemLay_Sfgd_Sdata/>
-------------------------------------------------------------------------------
 Generated linker labels for this application
-------------------------------------------------------------------------------
* Bss linker labels:
                      __VAR_</APPNAME/>_START
                      __FAR_</APPNAME/>_START
                      __VAR_</APPNAME/>_END
* Data linker labels:
                      __INITVAR_</APPNAME/>_START
                      __INITVAR_</APPNAME/>_END
                      __FAR_</APPNAME/>_END
* Sbss linker labels:
                      __SVAR_</APPNAME/>_START
                      __REL_</APPNAME/>_START
                      __SVAR_</APPNAME/>_END
* Sdata linker labels:
                      __INITSVAR_</APPNAME/>_START
                      __INITSVAR_</APPNAME/>_END
                      __REL_</APPNAME/>_END
APPLICATION_TEMPLATE

    if ((defined($ecucSfgd_ph)) && (%{$ecucSfgd_ph}))
    {
        foreach my $nameApp_s (sort(keys(%{$ecucSfgd_ph->{'SfgdApps'}})))
        {
            # Generate a report for this application
            my $AppReport_s = $AppTpl_s;
            $AppReport_s =~ s/<\/APPNAME\/>/$nameApp_s/g;

            my $linkerLabels_s = '';
            foreach my $AppParam_s (sort(keys(%{$ecucSfgd_ph->{'SfgdApps'}{$nameApp_s}})))
            {
                # Fill </rba_MemLay_Sfgd_Core/>
                if($AppParam_s eq 'rba_MemLay_Sfgd_Core')
                {
                    my $value_s = $ecucSfgd_ph->{'SfgdApps'}{$nameApp_s}{$AppParam_s};
                    $AppReport_s =~ s/<\/$AppParam_s\/>/$value_s/;
                }
                else
                {
                    # Fill the section names: </rba_MemLay_Sfgd_Bss/>, </rba_MemLay_Sfgd_Data/>, ...
                    my $values_pa = $ecucSfgd_ph->{'SfgdApps'}{$nameApp_s}{$AppParam_s};
                    my $values_s = join(' , ', @{$values_pa});
                    $AppReport_s =~ s/<\/$AppParam_s\/>/$values_s/;
                }
            }
            # Fill </LINKER_LABELS/> for this application
            $AppReport_s =~ s/<\/LINKER_LABELS\/>/$linkerLabels_s/;

            # Add this newly created application report to the Sfgd report string
            $SfgdReport_s .= $AppReport_s;
        }
    }

    # Add the created Sfgd report string to the string obtained from the report template
    $contentsGenFile_s =~ s/<\/APPLICATIONS_PARAMETERS\/>/$SfgdReport_s/;

    # Write the filled out template to the output file
    my $nameGenFile_s = "rba_MemLay_Sfgd_Report.txt";
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#**********************************************************************************************************************
# Pre-processing methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GetSfgdEcucValues: Checks the validity of the Sfgd configuration data and stores it in a hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the Sfgd configuration hash [IN]
# Return value:
# 		 Validated Sfgd ecuc values result hash (Note: It could be undefined) [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetSfgdEcucValues
{
	# Store supplied information
	my $nameAction_s  	= $_[0];
	my $rba_Sfgd_Cfg_ph = $_[1];

	# Get a reference to the array of the configured applications
	my $ecuc_SfgdApplications_pa = $rba_Sfgd_Cfg_ph->{'rba_MemLay_Sfgd_App'};

	# Loop over all configured applications and fill the %result_h with the configured safeguard ecuc values
	my %result_h;

	# The result_h hash has the following structure:
	# ----------------------------------------------------------------------------------------------------
	# %result_h = { %SfgdApps	=> { %AppName0 => { rba_MemLay_Sfgd_Core  => CoreNameX,
	#										    	rba_MemLay_Sfgd_Bss	  => [BssName0	, BssName1, ...],
	#										    	rba_MemLay_Sfgd_Sbss  => [SbssName0	, SbssName1, ...],
	#												rba_MemLay_Sfgd_Data  => [DataName0	, DataName1, ...],
	#												rba_MemLay_Sfgd_Sdata => [SdataName0, SdataName1, ...],
	#										  	  },
	#						 	 	 %AppName1 => { rba_MemLay_Sfgd_Core  => CoreNameY,
	#								 	 			rba_MemLay_Sfgd_Bss	  => [BssName0  , BssName1, ...],
	#											  	...
	#									    	  },
	#						 	 	 ...
	#						 	 	 ...
	#						       },
	# 			  	%SfgdCores	=> { CoreName0 => [AppName0, AppName1, AppName2, ...],
	#			  			   		 CoreName1 => [AppNameX, AppNameY, AppNameZ, ...],
	#			  			   	  	 ...
	#			  			      	 ...
	#						 	   }
	#			  }
	# -----------------------------------------------------------------------------------------------------

	# Extract the applications ecuc values (incl. default handling and validation)
    # **************************************************************************
	foreach my $ecucSfgdApp_ph (@{$ecuc_SfgdApplications_pa})
	{
		# Extend the action name with applicatiopn information for better error reporting
		my $ApplicationName_s = ${$ecucSfgdApp_ph}{'rba_MemLay_Sfgd_App__KEY'}{'content'};
		$ApplicationName_s =~ tr/a-z/A-Z/;
		my $nameActionWithApplication_s = $nameAction_s . "< Application: $ApplicationName_s > ";

        # Extract the core Id for this configured application and save it in the application hash referenced by $result_h{'SfgdApps'}{$ApplicationName_s}
        # -------------------------------------------------------------
		# Extend the action name with core information for better error reporting
		my $nameActionWithApplicationWithCoreId_s = "$nameActionWithApplication_s" . '< rba_MemLay_Sfgd_Core > ';
		GetEcucValueCoreId($nameActionWithApplicationWithCoreId_s, $ecucSfgdApp_ph->{'rba_MemLay_Sfgd_Core'}, \%{$result_h{'SfgdApps'}{$ApplicationName_s}});

		# Get the core Id for this application
		my $core_s = $result_h{'SfgdApps'}{$ApplicationName_s}{'rba_MemLay_Sfgd_Core'};

		# Create %SfgdCores and store the configured applications for each core
		my $cores_pa = \@{$result_h{'SfgdCores'}{$core_s}};
		push(@{$cores_pa}, $ApplicationName_s);

		# Check that no more than 4 apps are configued per core
		if($#{$cores_pa} > 3)
		{
			conf_process::Exit("ERROR $nameActionWithApplication_s : The number of applications configured for the core $core_s shall not exceed 4!");
		}

		# Extract the Bss section names for this configured application and save it in the application hash referenced by $result_h{'SfgdApps'}{$ApplicationName_s}
		# -------------------------------------------------------------
		# Extend the action name with section information for better error reporting
		my $nameActionWithApplicationWithBss_s = "$nameActionWithApplication_s" . '< rba_MemLayBss > ';
		# Extract the Bss section names
		GetEcucValueSectionNames($nameActionWithApplicationWithBss_s,	$ecucSfgdApp_ph, 'rba_MemLay_Sfgd_Bss', \%{$result_h{'SfgdApps'}{$ApplicationName_s}});

		# Extract the Data section names for this configured application and save it in the application hash referenced by $result_h{'SfgdApps'}{$ApplicationName_s}
		# -------------------------------------------------------------
		# Extend the action name with section information for better error reporting
		my $nameActionWithApplicationWithData_s = "$nameActionWithApplication_s" . '< rba_MemLay_Sfgd_Data > ';
		# Extract the Data section names
		GetEcucValueSectionNames($nameActionWithApplicationWithData_s,	$ecucSfgdApp_ph, 'rba_MemLay_Sfgd_Data', \%{$result_h{'SfgdApps'}{$ApplicationName_s}});

		# Extract the Sbss section names for this configured application and save it in the application hash referenced by $result_h{'SfgdApps'}{$ApplicationName_s}
		# -------------------------------------------------------------
		# Extend the action name with section information for better error reporting
		my $nameActionWithApplicationWithSbss_s = "$nameActionWithApplication_s" . '< rba_MemLay_Sfgd_Sbss > ';
		# Extract the Sbss section names
		GetEcucValueSectionNames($nameActionWithApplicationWithSbss_s,	$ecucSfgdApp_ph, 'rba_MemLay_Sfgd_Sbss', \%{$result_h{'SfgdApps'}{$ApplicationName_s}});

		# Extract the Sdata section names for this configured application and save it in the application hash referenced by $result_h{'SfgdApps'}{$ApplicationName_s}
		# -------------------------------------------------------------
		# Extend the action name with section information for better error reporting
		my $nameActionWithApplicationWithSdata_s = "$nameActionWithApplication_s" . '< rba_MemLay_Sfgd_Sdata > ';
		# Extract the Sdata section names
		GetEcucValueSectionNames($nameActionWithApplicationWithSdata_s,	$ecucSfgdApp_ph, 'rba_MemLay_Sfgd_Sdata', \%{$result_h{'SfgdApps'}{$ApplicationName_s}});
	}

	return  %result_h;
}

#**********************************************************************************************************************
# Generation helping methods
#**********************************************************************************************************************
#----------------------------------------------------------------------------------------------------------------------
# CreateGroupInvString: Generate a string holding the input data to the file rba_MemLay_Sfgd_Group_Cfg.inv
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the SfgdApps validated configuration hash [IN]
# Return value:
# 		 Linker string to be written in group.inv [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub CreateGroupInvString
{
	# Store supplied information
	my $nameAction_s  = $_[0];
	my $ecucApps_ph	  = $_[1];

	my $BssDataPattern_s	.= "\n"
	  					 	. ".bss.</APPNAME/> (NOLOAD) :\n"
	  					 	. "{\n"
	  					 	. "    . = ALIGN(8);\n"
	  					 	. "    __VAR_</APPNAME/>_START = . ;\n"
	  					 	. "    __FAR_</APPNAME/>_START = . ;\n"
	  					 	. "    RBA_MEMLAY_ALL_SUBSECTIONS(.bss.</APPNAME/>)\n"
	  					 	. "</BSS_SECTION_NAME/>"
	  					 	. "    . = ALIGN(8);\n"
	  					 	. "    __VAR_</APPNAME/>_END = . - 1 ;\n"
	  					 	. "} > RAM</CORE/>\n"
	  					 	. "__VAR_</APPNAME/>_SIZE = SIZEOF(.bss.</APPNAME/>);\n"
	  					 	. "\n"
	  					 	. ".data.</APPNAME/> :\n"
	  					 	. "{\n"
	  					 	. "    . = ALIGN(8);\n"
	  					 	. "    __INITVAR_</APPNAME/>_START = . ;\n"
	  					 	. "    RBA_MEMLAY_ALL_SUBSECTIONS(.data.</APPNAME/>)\n"
	  					 	. "</DATA_SECTION_NAME/>"
	  					 	. "    . = ALIGN(8);\n"
	  					 	. "    __INITVAR_</APPNAME/>_END = . - 1 ;\n"
	  					 	. "    __FAR_</APPNAME/>_END = . - 1 ;\n"
	  					 	. "} > RAM</CORE/> AT> MEMLAY_LOADDATA_AREA\n"
	  					 	. "__INITVAR_</APPNAME/>_SIZE = SIZEOF(.data.</APPNAME/>);\n"
	  					 	. ".data.</APPNAME/>_load LOADADDR(.data.</APPNAME/>) :\n"
	  					 	. "{\n"
	  					 	. "    __INIT</APPNAME/>_DATA_FLASH_START = .;\n"
	  					 	. "    . += __INITVAR_</APPNAME/>_SIZE;\n"
	  					 	. "} \n"
	  					 	. "\n";

	my $SbssSdataPattern_s 	.= "\n"
	  					 	. "    . = ALIGN(8);\n"
	  					 	. "    __SVAR_</APPNAME/>_START = . ;\n"
	  					 	. "    __REL_</APPNAME/>_START = . ;\n"
	  					 	. "    RBA_MEMLAY_ALL_SUBSECTIONS(.sbss.</APPNAME/>)\n"
	  					 	. "</SBSS_SECTION_NAME/>"
	  					 	. "    . = ALIGN(8);\n"
	  					 	. "    __SVAR_</APPNAME/>_END = . - 1 ;\n"
	  					 	. "    __INITSVAR_</APPNAME/>_START = . ;\n"
	  					 	. "    RBA_MEMLAY_ALL_SUBSECTIONS(.sdata.</APPNAME/>)\n"
	  					 	. "    </SDATA_SECTION_NAME/>"
	  					 	. "    . = ALIGN(8);\n"
	  					 	. "    __INITSVAR_</APPNAME/>_END = . - 1 ;\n"
	  					 	. "    __REL_</APPNAME/>_END = . - 1 ;\n";

	my $FlashPattern_s      .= "\n"
	  					 	. "    __INIT</APPNAME/>_SDATA_FLASH_START  = </CALC_ADDRESS/>;\n"
	  					 	. "    __INIT</APPNAME/>_SDATA_FLASH_END  = </CALC_ADDRESS/> + __SVAR_</APPNAME/>_SIZE + __INITSVAR_</APPNAME/>_SIZE - 1;\n";

	my $SizeCalPattern_s 	.= "\n"
	  					 	. "    __SVAR_</APPNAME/>_SIZE = __SVAR_</APPNAME/>_END -__SVAR_</APPNAME/>_START + 1 ;\n"
	  					 	. "    __INITSVAR_</APPNAME/>_SIZE = __INITSVAR_</APPNAME/>_END -__INITSVAR_</APPNAME/>_START + 1 ;\n"
	  					 	. "    __INITSVARALL_</APPNAME/>_SIZE = __INITSVAR_</APPNAME/>_SIZE + __SVAR_</APPNAME/>_SIZE ;\n";

	# Declare the output linker string
	my $LinkerString_s = '';

	# Build the linker string from the configured ecuc values
	if((defined($ecucApps_ph)) && (%{$ecucApps_ph}))
	{
		# Declare a hash to hold the absolute and relative sections for each core
		my %joinedSections_h;
		# ---------------------------------------------------------
		# %joinedSections_h = { core_i => { abs => 'BssApp_x
		#									  		DataApp_x
		#									  		BssApp_y
		#									  		DataApp_y
		#									  		...',
		# 						      		rel => 'SbssApp_m
		#								 	  		SdataApp_m
		#									  		SbssApp_n
		#									  		SataApp_n
		#									  		...',
		#                                   off => 'start_flash_address_of_initvalues_for_next_app_s',
		#                                   fls => 'flash_linker_management_init_values_per_core_for_all_apps',         # linker code: this uses the offset: off
        #                                   size => 'sdata_&sbss_size_calc_per_core_for_all_apps',                      # linker code
		# 						    	  },
		# 				  		core_j => { abs => '______';
		# 						      		rel => '______';
		# 						    	  },
		# 				  		...,
		# 				  		...
		# 			  		  }
		# ---------------------------------------------------------

        my $SizeOff = "";
		# Fill the absolute and relative sections of each core in %joinedSections_h
		foreach my $app_item_s (sort(keys %{$ecucApps_ph}))
		{
			# Replace </APPNAME/> in absolute and relative sections
			my $AppBssData_s   = $BssDataPattern_s;
			my $AppSbssSdata_s = $SbssSdataPattern_s;
			my $FlashInit      = $FlashPattern_s;
			my $CopyString_s   = $SizeCalPattern_s;
			$AppBssData_s    =~ s/<\/APPNAME\/>/$app_item_s/g;
			$AppSbssSdata_s  =~ s/<\/APPNAME\/>/$app_item_s/g;
			$FlashInit       =~ s/<\/APPNAME\/>/$app_item_s/g;
			$CopyString_s    =~ s/<\/APPNAME\/>/$app_item_s/g;

			# Replace </CORE/> in absolute and relative sections
			my $core_s = $ecucApps_ph->{$app_item_s}{'rba_MemLay_Sfgd_Core'};
			$AppBssData_s   =~ s/<\/CORE\/>/$core_s/g;
			$AppSbssSdata_s =~ s/<\/CORE\/>/$core_s/g;

			if (exists($joinedSections_h{$core_s}{'off'}))
			{
			    $SizeOff = $joinedSections_h{$core_s}{'off'};
			}
			else
			{
			    $SizeOff = " . ";
			}

            # Calculate flash START and END addresses for this app
			$FlashInit =~ s/<\/CALC_ADDRESS\/>/$SizeOff/g;

			# Assign the start address in flash of the init-values for the next app
			$joinedSections_h{$core_s}{'off'} = "__INIT".$app_item_s."_SDATA_FLASH_END + 1 ";

            # Replace </BSS_SECTION_NAME/> in the absolute section
            my $bssString_s ="";
            foreach my $item (@{$ecucApps_ph->{$app_item_s}{'rba_MemLay_Sfgd_Bss'}})
            {
            	$bssString_s .= "    " . "$item" . "\n";
            }
			$AppBssData_s =~ s/<\/BSS_SECTION_NAME\/>/$bssString_s/g;

			# Replace </DATA_SECTION_NAME/> in the absolute section
            my $dataString_s="";
            foreach my $item (@{$ecucApps_ph->{$app_item_s}{'rba_MemLay_Sfgd_Data'}})
            {
            	$dataString_s .= "    " . "$item" . "\n";
            }
			$AppBssData_s =~ s/<\/DATA_SECTION_NAME\/>/$dataString_s/g;

            # Replace </SBSS_SECTION_NAME/> in the relative section
            my $sbssString_s="";
            foreach my $item (@{$ecucApps_ph->{$app_item_s}{'rba_MemLay_Sfgd_Sbss'}})
            {
            	$sbssString_s .= "    " . "$item" . "\n";
            }
			$AppSbssSdata_s =~ s/<\/SBSS_SECTION_NAME\/>/$sbssString_s/g;

			# Replace </SDATA_SECTION_NAME/> in the relative section
            my $sdataString_s="";
            foreach my $item (@{$ecucApps_ph->{$app_item_s}{'rba_MemLay_Sfgd_Sdata'}})
            {
            	$sdataString_s .= "    " . "$item" . "\n";
            }
			$AppSbssSdata_s =~ s/<\/SDATA_SECTION_NAME\/>/$sdataString_s/g;

			# Join absolute sections of the core n°i and relative sections of the core n°j
			$joinedSections_h{$core_s}{'abs'}  .=  $AppBssData_s;
			$joinedSections_h{$core_s}{'rel'}  .=  $AppSbssSdata_s;
			$joinedSections_h{$core_s}{'fls'}  .=  $FlashInit;
			$joinedSections_h{$core_s}{'size'} .=  $CopyString_s;
		}

		# Join all absolute section in one string and all relative section in one string
		my $abs_s = "#ifdef RBA_MEMLAY_SFGD_FAR\n";
		my $rel_s = "\n";

        # Generate for each core the absolute START address for all apps located on this core
		my @sortedCoreNames_a = sort(keys(%joinedSections_h));
		foreach $_ (@sortedCoreNames_a)
		{
			$abs_s .= ".abs_core".$_."start :\n";
			$abs_s .= "{\n";
			$abs_s .= ". = ALIGN(32);\n";
			$abs_s .= "__FAR_CORE".$_."_START = . ;\n";
			$abs_s .= "} > RAM".$_."\n\n";
		}

		my $FlashString="";
		my $SizeString_s ="";

		foreach my $item (@sortedCoreNames_a)
		{
		    # Create the string holding the the flash and RAM managt for the absolute related part
			$abs_s .= $joinedSections_h{$item}{'abs'};

			# Create the string holding the RAM mangt for the relative related part
			$rel_s .= "#ifdef RBA_MEMLAY_SFGD_REL".$item." \n";
			$rel_s .= ". = ALIGN(32);\n";
			$rel_s .= "__REL_CORE".$item."_START = . ;";
			$rel_s .= $joinedSections_h{$item}{'rel'};
			$rel_s .= ". = ALIGN(32);\n";
			$rel_s .= "__REL_CORE".$item."_END = . -1 ; \n";
			$rel_s .= "#endif\n";

			# Create the string holding the Flash mangt for the relative related part
			$FlashString .= "#ifdef RBA_MEMLAY_SFGD_FLASH".$item;
			$FlashString .= $joinedSections_h{$item}{'fls'};
			$FlashString .= "#endif \n";

			# Create the string holding the Size mangt for the relative related part
            $SizeString_s .= "#ifdef RBA_MEMLAY_SFGD_SIZE".$item;
			$SizeString_s .= $joinedSections_h{$item}{'size'};
			$SizeString_s .= "#endif \n";
		}

        # Generate for each core the absolute END address for all apps located on this core
		foreach $_ (@sortedCoreNames_a)
		{
			$abs_s .= ".abs_core".$_."end :\n";
			$abs_s .= "{\n";
			$abs_s .= ". = ALIGN(32);\n";
			$abs_s .= "__FAR_CORE".$_."_END = . -1 ;\n";
			$abs_s .= "} > RAM".$_."\n\n";
		}
		$abs_s .= "#endif\n";
		# join all sections in one string
		$LinkerString_s = "$abs_s" . "$rel_s" . "$SizeString_s" . "$FlashString";
	}

	return $LinkerString_s;
}

#**********************************************************************************************************************
# Pushing methods
#**********************************************************************************************************************
#----------------------------------------------------------------------------------------------------------------------
# PushSectionRamInit:
#
# Parameters:
# $_[0]: Reference to the Sfgd validated configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PushSectionRamInit
{
	# Store supplied information
	my $SfgdResult_ph = $_[0];


    if(defined($SfgdResult_ph->{SfgdApps}))
	{
	    # Get the applications' names
		my @sortedAppNames_a = sort(keys %{$SfgdResult_ph->{SfgdApps}});

        # linker labels where generated for each application
		foreach my $app_item_s(@sortedAppNames_a)
        {
            # Pattern for Push string will be filled with application name
            my $PushPattern_s = {
                rba_MemLay__KEY => {content => "rba_MemLay"},
   	            rba_MemLayConfig =>
	            {
	                rba_MemLayConfig__KEY     => {content => "rba_MemLayConfig"},
	                z1RamInit  =>
	                {
	                    z1RamInit__KEY       => {content => $app_item_s,     },
	                    RamCopy_Func          =>
	                    [
	                        {
	                             RamCopy_Func__KEY => {content => "INITVAR_".$app_item_s     },
	                             z2_RamStart       => {content => "__INITVAR_".$app_item_s."_START"    },
	                             z3_RamSize        => {content => "__INITVAR_".$app_item_s."_SIZE"    },
	                             z6_CopyStart      => {content => "__INIT".$app_item_s."_DATA_FLASH_START"    }
	                         },
	                         {
	                             RamCopy_Func__KEY => {content => "INITSVAR_".$app_item_s   },
	                             z2_RamStart       => {content => "__SVAR_".$app_item_s."_START"    },
	                             z3_RamSize        => {content => "__INITSVARALL_".$app_item_s."_SIZE"    },
	                             z6_CopyStart      => {content => "__INIT".$app_item_s."_SDATA_FLASH_START"    }
	                         },
	                     ],
	                     RamSet_Func          =>
	                     [
	                         {
	                             RamSet_Func__KEY => {content => "VAR_".$app_item_s     },
	                             z2_RamStart       => {content => "__VAR_".$app_item_s."_START"    },
	                             z3_RamSize        => {content => "__VAR_".$app_item_s."_SIZE"    },
	                             z5_SetValue      => {content => "0"    }
	                         },

	                     ]
	                 },
	             },
            };

            # execute Push
            conf_process::Push(
                "rba_MemLay_Safeguard",
                ["rba_MemLay"],
                $PushPattern_s,
                '/RB/RBA/rba_MemLay/EcucModuleDefs'
            );
        }
    }
    return;
}

#**********************************************************************************************************************
# Validation methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueCoreId: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the ECUC hash containing the value to be extracted [IN]
# $_[2]: Reference to the result hash [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetEcucValueCoreId
{
	# Store supplied information
	my $nameAction_s    = $_[0];
	my $ecucCore_ph     = $_[1];
	my $ecucResult_ph   = $_[2];

	my $ecucValue_s;
	if (!defined($ecucCore_ph->{'content'}))
	{
		conf_process::Exit("ERROR in $nameAction_s : No rba_MemLay_Sfgd_Core configuration value found!");
	}
	else
	{
		$ecucValue_s = $ecucCore_ph->{'content'};
	}

	# Validate the parameter value
	if ($ecucValue_s !~ /(0x[0-9a-fA-F]+)|(0[1-7][0-7]*)|(0b[0-1]+)|([+\-]?[0-9]+)/)
	{
		# Value is not a valid integer number (pattern derived from AUTOSAR_TPS_GenericStructureTemplate, primitive type "Numerical")
		conf_process::Exit("ERROR in $nameAction_s : $ecucValue_s is not a valid integer value (found in rba_MemLay_Sfgd_Core)!");
	}
	elsif ($ecucValue_s =~ /^0/)
	{
		# Value is given in hexadecimal, octal, or binary notation -> convert it to decimal
		$ecucValue_s = oct($ecucValue_s);
	}

	# Check that the core number matches the allowed range of core Ids for the configured machine type
	my $mcu_ph = conf_process::Pop('Mcu');

	# Get the machine type from Mcu
	my $MachineType_s = $mcu_ph->{'McuRbCpuInformation'}{'McuRbMachineType'}{'content'};

	if(!defined($MachineType_s))
	{
		conf_process::Exit("ERROR in $nameAction_s : The number of cores could not be checked because the machine type couldn't be retrieved from Mcu!");
	}
	else
	{
		# Check the machine type
		# TODO Check the new machine types when they become available
		if(($MachineType_s !~ /DEV1/) && ($MachineType_s !~ /DEV2/) && ($MachineType_s !~ /DEV3/) && ($MachineType_s !~ /DEV4/))
		{
			conf_process::Exit("ERROR : The machine type $MachineType_s is either incorrect or not yet taken into consideration in rba_MemLay!");
		}
		else
		{
			if (($MachineType_s =~ /DEV1/) && ($ecucValue_s != 0))
			{
				conf_process::Exit("ERROR $nameAction_s : The configured core number can only be 0 for the configured machine type $MachineType_s!");
			}
			elsif (($MachineType_s =~ /DEV2/) && ($ecucValue_s != 0) && ($ecucValue_s != 1))
			{
				conf_process::Exit("ERROR $nameAction_s : The configured core number can only be 0 or 1 for the configured machine type $MachineType_s!");
			}
			elsif (($MachineType_s =~ /DEV3|DEV4/) && ($ecucValue_s != 0) && ($ecucValue_s != 1) && ($ecucValue_s != 2))
			{
				conf_process::Exit("ERROR $nameAction_s : The configured core number can only be 0, 1 or 2 for the configured machine type $MachineType_s!");
			}

			# TODO Check the core Id for new machine types when they become available, or use the number of cores when they are made globally available by mcu in McuRbCpuInformation
		}

		# Store value in the result hash
		$ecucResult_ph->{'rba_MemLay_Sfgd_Core'} = $ecucValue_s;
	}
}

#----------------------------------------------------------------------------------------------------------------------
# GetEcucValueSectionNames: Check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Reference to the ECUC hash containing the values to be extracted [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: Reference to the result hash [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetEcucValueSectionNames
{
	# Store supplied information
	my $nameAction_s    = $_[0];
	my $ecucApp_ph     	= $_[1];
	my $nameEcucParam_s = $_[2];
	my $ecucResult_ph   = $_[3];

	# Get a reference to the array of section names for this section
	my $section_pa = $ecucApp_ph->{$nameEcucParam_s};

	if ((defined($section_pa)) && (@{$section_pa}))
	{
		# Define an array to hold the section names
		my @result_a;

		foreach my $elem (@{$section_pa})
		{
			my $ecucValue_s = $elem->{'content'};

			# Validate the parameter value
			if (length($ecucValue_s) == 0)
			{
				conf_process::Exit("ERROR in $nameAction_s : Empty $nameEcucParam_s configuration value found!");
			}

			# Fill the array with the names configured for this section
			push(@result_a, $ecucValue_s);
		}

		# Store array values in the result hash
		@{$ecucResult_ph->{$nameEcucParam_s}} = @result_a;
	}
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
