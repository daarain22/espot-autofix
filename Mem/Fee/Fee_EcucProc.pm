#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$
# $Namespace_:\Comp\Fee$
# $Class_____:PM$
# $Name______:Fee_EcucProc$
# $Variant___:AR40.6.0.0$
# $Revision__:2$
#**********************************************************************************************************************
#</BASDKey>

package Fee_EcucProc;
use strict;
use conf_process;
use Data::Dumper;


####################################################################################################
# Global variables
####################################################################################################
my $feeTestMode = 'FALSE';							# Activate/Deactivate test mode
my $cpu_type = "DEFAULT";   						# CPU type
my $Fee_SizeOfBiggestBlock = 0;						# Size of the biggest block inside the layout
my $Fee_TotalFlashSize = 0;							# Size of the complete flash which is used by the emulation
my $Mcu_Rb_Hsm_SwbActive = "FALSE";					# Indicates what kind of SWB is currently running
my $ecuc_ph;										# Global Fee hash
my $Fee_PageBufSize_Global = 1024;					# Global page buffer size used by the Fee
my $FeeRbRobustness = "TRUE";                      # Activation of the robustness feature
my $FeeRbNoFallback = "FALSE";						# Activation of the NoFallback feature
my $DumperDir_s;									# Dumper report path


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
	my $dirSources_s = $_[1][0];
	my $dirHeaders_s = $_[1][1];
	my $dirReport_s  = $_[1][1];
	my $dirScripts_s = $_[2];

	require $dirScripts_s . "Fee_Transtemplate.pm";
	require $dirScripts_s . "Fee_Check.pm";

	# Create initial log entry
	my $nameAction_s = 'Fee_Generate';
	my $name_H_TemplateFile_s 	= 'Fee_Cfg.ht';			# name of template file
	my $name_C_TemplateFile_s 	= 'Fee_Cfg.ct';			# name of template file
	my $name_TXT_TemplateFile_s = 'Fee_Report.rt';		# name of template file
	my $name_XML_TemplateFile_s = 'Fee_XmlReport.rt';	# name of template file
	$DumperDir_s = $dirReport_s  = $_[1][1];

    conf_process::Log("Starting action \"$nameAction_s\".");

	# Get the ECUC values for this module
	$ecuc_ph = conf_process::Pop('Fee');

	if($feeTestMode eq 'TRUE')
	{
		my $dumper = Data::Dumper->new([$ecuc_ph], ['*CONFHash']);
        $dumper->Sortkeys(1);
        $dumper->Indent(3);
        my $dump = $dumper->Dump;
        my $dumpFile_s = $DumperDir_s."Dumper_Fee_ParsedData.txt";
		open (CONFIG,">$dumpFile_s");
        print CONFIG $dump;
		close (CONFIG);
	}

	# Check configuration and generate a hash, which contains only valid data
	my %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);

	# Get the machine type and set the script internal cpu type
    GetAndSetMachineType(\%ecucGeneral_h);

    # Get the machine type and check its support
    CheckMachineTypeSupport();

	# Check configuration and generate a hash, which contains only valid data
	my %ecucFeeBlockDescriptor_h = GetFeeBlockDescriptor($nameAction_s, $ecuc_ph);

	if($feeTestMode eq 'TRUE')
	{
		my $dumper = Data::Dumper->new([\%ecucGeneral_h], ['*CONFHash']);
        $dumper->Sortkeys(1);
        $dumper->Indent(3);
        my $dump = $dumper->Dump;
		my $dumpFile_s = $DumperDir_s."Dumper_Fee_ecucGeneral_h.txt";
		open (CONFIG,">$dumpFile_s");
        print CONFIG $dump;
		close (CONFIG);
	}

	# Check the block config
	Fee_Check_Proc->CheckBlkConfig(\%ecucFeeBlockDescriptor_h,\%ecucGeneral_h);

	# Invoke the actual generator methods
	if((scalar keys %ecucGeneral_h == 0) || (scalar keys %ecucFeeBlockDescriptor_h == 0))
	{
		# no valid configuration was found --> generate empty output files
		$name_H_TemplateFile_s 	 = 'Fee_Cfg_NoConfig.ht';	# name of template file
		$name_C_TemplateFile_s 	 = 'NONE';					# name of template file
		$name_TXT_TemplateFile_s = 'Fee_Report_NoConfig.rt';# name of template file
		$name_XML_TemplateFile_s = 'Fee_Report_NoConfig.rt';# name of template file

		# Print warning because there is no block config or general config available
		conf_process::Log(
			"#\n" .
			"# Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
			"#\n" .
			"#   No FeeGeneral or FeeBlockConfig available! " .
			"#\n" .
			"#\n");
	}

	if($name_C_TemplateFile_s ne "NONE")
	{
		# the C File should be generated only if a configuration was found
		GenerateCfgC($nameAction_s,  $dirScripts_s, $dirSources_s, \%ecucGeneral_h, \%ecucFeeBlockDescriptor_h, $name_C_TemplateFile_s);
	}

	GenerateCfgH($nameAction_s,  $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucFeeBlockDescriptor_h, $name_H_TemplateFile_s);
	GenerateReport($nameAction_s,$dirScripts_s, $dirReport_s,  \%ecucGeneral_h, \%ecucFeeBlockDescriptor_h, $name_TXT_TemplateFile_s);
	GenerateXmlReport($nameAction_s, $dirScripts_s, $dirReport_s,  \%ecucFeeBlockDescriptor_h, $name_XML_TemplateFile_s);

	if($feeTestMode eq 'TRUE')
	{
		print "\n Fee_SizeOfBiggestBlock: $Fee_SizeOfBiggestBlock\n";
	}

	# Create final log entry
    conf_process::Log("$nameAction_s finished.");
}


#----------------------------------------------------------------------------------------------------------------------
# Forward: Function pushs information about the flash areas used for the emulation to the Fls.
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
	# Store supplied information
	my $dirSources_s = $_[1][0];
	my $dirHeaders_s = $_[1][1];
	my $dirReport_s  = $_[1][1];
	my $dirScripts_s = $_[2];

	# Include preprocessing routines for this action
    require $dirScripts_s . "Fee_Transtemplate.pm";

	my $nameAction_s = 'Fee_Forward';	# Create initial log entry
    conf_process::Log("Starting action \"$nameAction_s\".");

	# Push the Fls config for the emulation
	PushToFls($cpu_type);

	# Log the finish
	conf_process::Log("\"$nameAction_s\" phase finished.");
}


#**********************************************************************************************************************
# Generator methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report with Fee configuration
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeGeneral configuration [IN]
# $_[4]: Reference to (already prepared) FeeBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirSource_s      = $_[1];
	my $dirDestination_s = $_[2];
	my $ecucGeneral_ph    = $_[3];
	my $ecucFeeBlockDescriptor_ph = $_[4];
	my $nameTemplateFile_s = $_[5];

	my $nameGenFile_s	   = "Fee_Report.txt";

	# Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

	my $contentsGenFile_s = '';
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);

	# Get the flash configuration of the used uC and replace the keywords in the template file
	my @FlashProp = Fee_Translation_And_Templates->GetFlashProp($cpu_type);
    my $max_page_len = 0;

    # Loop over all configured sectors and get the maximum page size
    foreach my $sector (@FlashProp)
    {
        # Get the maximum page length out of the config
        if ($sector->{PAGE_SIZE_BYTE} > $max_page_len)
        {
            $max_page_len = $sector->{PAGE_SIZE_BYTE};
        }
    }

	# Replace all place holders in the template file with the checked values from the generated hash
	{
		my %GeneralTranslation_hs = Fee_Translation_And_Templates->GetFeeGeneralTranslationHash();
		foreach my $general (sort keys %{$ecucGeneral_ph}){
			my $key = $GeneralTranslation_hs{$general};
			my $value = $$ecucGeneral_ph{$general};

			# Special handling for the virtual page size because an automatic detection is possible here
			# (can be implemented more efficient because this is doubled here)
			if ($general eq 'FeeVirtualPageSize')
			{
                # Ignore the user config and rely on the information of the Fee_Transtemplate.pm
                $value = $max_page_len;

				# Restrict the minimum size of the virtual page size to 8 bytes because of
                # possible complexity reductions in the code
                # Hint: the page size in the Fee will be set to the virtual page size
                if($value < 8)
                {
                    $value = 8;
                }
			}

            # Special handling for the machine type since the configuration value may have been overwritten internally
            if ($general eq 'FeeRbMachineType')
            {
                $value = "$cpu_type";
            }

			$contentsGenFile_s =~ s/<\/$key\/>/$value/ig;
		}
	}

	# Replace all place holders in the template file with the published information
	{
		my %PublishedInfo_hs = Fee_Translation_And_Templates->GetPublishedInformation();
		foreach my $info (sort keys %PublishedInfo_hs){
			my $key = $info;
			my $value = $PublishedInfo_hs{$info};
			$contentsGenFile_s =~ s/<\/$key\/>/$value/ig;
		}
	}

    # Replace all place holders in the template file which belong to the VersionInformation
	{
		my %GetVersionInformation_hs = Fee_Translation_And_Templates->GetVersionInformation();
	    foreach my $param (sort keys %GetVersionInformation_hs){
			my $key   = $param;
			my $value = $GetVersionInformation_hs{$param};
			$contentsGenFile_s =~ s/<\/$key\/>/$value/ig;
	    }
	}

	# Generate flash hw configuration entry into report. This is necessary for Fee tools
	{
		my @FlashProp = Fee_Translation_And_Templates->GetFlashProp($cpu_type);
	    my $cntSec = 0;
	    my $FlashPropXml;
	    foreach my $sector (@FlashProp){
	    	$FlashPropXml .= Fee_Translation_And_Templates->GetFeeFlashSectorXMLTemplate();
			foreach my $key (keys(%{$sector})){
				my $value = $sector->{$key};
				$FlashPropXml =~ s/<\/$key\/>/$value/ig;
			}
	    }
	    $contentsGenFile_s =~ s/<\/FLASH_PROP\/>/$FlashPropXml/ig;
	}

	my %FeeBlockDescriptorTranslation_hs = Fee_Translation_And_Templates->GetFeeBlockDescriptorTranslationHash();
	my $BlockTemplate    = '';
	my $BlockXmlTemplate = '';

	foreach my $block (sort keys %{$ecucFeeBlockDescriptor_ph}){
		$BlockTemplate .= Fee_Translation_And_Templates->GetFeeBlockDescriptorTemplate();
		$BlockXmlTemplate .= Fee_Translation_And_Templates->GetFeeBlockDescriptorXMLTemplate();
		foreach my $element (sort keys %{$$ecucFeeBlockDescriptor_ph{$block}})
		{
			my $key   = $FeeBlockDescriptorTranslation_hs{$element};
			my $value = $$ecucFeeBlockDescriptor_ph{$block}{$element};

			# Overwrite hex setting only for the Fee_Report.txt
			if($key eq 'FEE_RB_PERSISTENT_ID')
			{
				$value = sprintf ("0x%04X", $value);
			}

			# Overwrite binary setting only for the Fee_Report.txt
			if($key eq 'FEE_RB_STATUS_FLAGS')
			{
				$value = sprintf ("%B", $value);
			}

			$BlockTemplate 	  =~ s/<\/$key\/>/$value/ig;
			$BlockXmlTemplate =~ s/<\/$key\/>/$value/ig;
		}
	}
	$contentsGenFile_s =~ s/<\/FEE_BLOCK_PROPERTY\/>/$BlockTemplate/ig;
	$contentsGenFile_s =~ s/<\/FEE_BLOCKDESCRIPTOR\/>/$BlockXmlTemplate/ig;


	# Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report with Fee configuration in xml format (needed by the PAV)
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeGeneral configuration [IN]
# $_[4]: Reference to (already prepared) FeeBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateXmlReport
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirSource_s      = $_[1];
	my $dirDestination_s = $_[2];
	my $ecucFeeBlockDescriptor_ph = $_[3];
	my $nameTemplateFile_s = $_[4];

	my $nameGenFile_s	   = "Fee_Export.xml";

	# Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

	my $contentsGenFile_s = '';
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);

	my %FeeBlockDescriptorTranslation_hs = Fee_Translation_And_Templates->GetFeeBlockDescriptorTranslationHash();
	my $BlockXmlTemplate = '';

	foreach my $block (sort keys %{$ecucFeeBlockDescriptor_ph}){
		$BlockXmlTemplate .= Fee_Translation_And_Templates->GetFeeBlockDescriptorXMLTemplate();
		foreach my $element (sort keys %{$$ecucFeeBlockDescriptor_ph{$block}})
		{
			my $key   = $FeeBlockDescriptorTranslation_hs{$element};
			my $value = $$ecucFeeBlockDescriptor_ph{$block}{$element};

			# Overwrite hex setting only for the Fee_Report.txt
			if($key eq 'FEE_RB_PERSISTENT_ID')
			{
				$value = sprintf ("0x%04X", $value);
			}

			# Overwrite binary setting only for the Fee_Report.txt
			if($key eq 'FEE_RB_STATUS_FLAGS')
			{
				$value = sprintf ("%B", $value);
			}

			# Add keys and values to the xml template
			$BlockXmlTemplate =~ s/<\/$key\/>/$value/ig;
		}
	}

	# Replace place holders
	$contentsGenFile_s =~ s/<\/FEE_BLOCKDESCRIPTOR\/>/$BlockXmlTemplate/ig;


	# Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeGeneral	 configuration [IN]
# $_[4]: Reference to (already prepared) FeeBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirSource_s      = $_[1];
	my $dirDestination_s = $_[2];
	my $ecucGeneral_ph    = $_[3];
	my $ecucFeeBlockDescriptor_ph = $_[4];
	my $nameTemplateFile_s = $_[5];	# name of template file
	my $nameGenFile_s 	   = 'Fee_Cfg.c';	# name of required, generated AUTOSAR configuration file
	my $includes_s	= "";
	my $linkedFunctions_s = "";
	my $autoGeneratedFunctions_s = "";

	# Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

	my $contentsGenFile_s = '';
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);

	# Generate the flash properties table
	{
		my @FlashProp = Fee_Translation_And_Templates->GetFlashProp($cpu_type);
		my $flash_prop;
		my $cnt = 0;
	    foreach my $sector (@FlashProp){
			$flash_prop .= "\t{ FEE_PHYS_SEC_START${cnt}, FEE_PHYS_SEC_END${cnt}, FEE_LOG_SEC_START${cnt}, FEE_LOG_SEC_END${cnt} }, /* sector ${cnt} */\n";
			$cnt++;
    	}
    	$contentsGenFile_s =~ s/<\/FLASH_PROP\/>/$flash_prop/i;
	}

	# Generate linked functions of the Fee
	{
		# Init linked functions
		$linkedFunctions_s = "CONST (Fee_LinkedFunctions_tst, FEE_CONST) Fee_LinkedFunctions_cst = \n{\n";

		# Differ between the machine types
		# HW BUGFIX for JDP DEV 4 Cut 1.0 or CC-AS Bootblock workaround for TI F021 flash devices
		if(($cpu_type eq 'MCU_RB_TI_CORONA')  ||
		   ($cpu_type eq 'MCU_RB_TI_CAPELLA') ||
		   ($cpu_type eq 'MCU_RB_TI_GLADIATOR') ||
		   ($cpu_type eq 'MCU_RB_TI_CARINA') ||
		   ($cpu_type eq 'MCU_RB_TI_CORONA_ON_GLADIATOR') ||
		   ($cpu_type eq 'MCU_RB_JDP_UC1_DEV4'))
		{
			# Use the device specific init function
			$linkedFunctions_s .= "    &Fee_ResetUsedSectors\n" .
			                      "};";
      		$autoGeneratedFunctions_s .= Fee_Translation_And_Templates->GetAutoGeneratedFunctions($cpu_type, 'Fee_ResetUsedSectors');

			# Add the JDP DEV 4 Cut 1.0 specific includes
			if($cpu_type eq 'MCU_RB_JDP_UC1_DEV4')
			{
				$includes_s .= "#include \"rba_Reg.h\" \n".
	                           "#include RBA_REG_SIUL2_H";
			}
		}
		else
		{
			# No device specific workarounds necessary
			$linkedFunctions_s .= "    NULL_PTR\n" .
			                      "};";
		}

		# Replace place holder
		$contentsGenFile_s =~ s/<\/FEE_INCLUDES\/>/$includes_s/i;
		$contentsGenFile_s =~ s/<\/FEE_LINKED_FUNCTIONS\/>/$linkedFunctions_s/i;
		$contentsGenFile_s =~ s/<\/FEE_AUTO_GENERATED_FUNCTIONS\/>/$autoGeneratedFunctions_s/i;

		# END HW BUGFIX for JDP DEV 4 Cut 1.0
	}

	# Replace all place holders in the template file with the checked values from the generated hash
	my %FeeGeneralTranslation_hs = Fee_Translation_And_Templates->GetFeeGeneralTranslationHash();
	foreach my $general (sort keys %{$ecucGeneral_ph})
	{
		my $key = $FeeGeneralTranslation_hs{$general};
		my $value = $$ecucGeneral_ph{$general};
		$contentsGenFile_s =~ s/<\/$key\/>/$value/i;
	}

    # Generate the content for the block properties configuration table
    my $fee_blk_prop = sprintf "\t         /* %-22s,  %-10s,  %-10s,  %-20s,  %-20s*/\n",
                                              "FeeRbBlockPersistentId",
														"StatusFlags",
                                                              "BlkLength",
                                                                      "FeeRbCallbackEnd",
                                                                              "FeeRbCallbackError";
	my $ctBlk = 0;
	my $CallbackEnd;
	my $CallbackError;

    foreach my $hashBlock (sort numerisch keys %{$ecucFeeBlockDescriptor_ph})
	{
        # Add "&" in front of pointers to functions
        if($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackEnd} ne "NULL_PTR")
        {
            $CallbackEnd = "&" . "$$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackEnd}";
        }
        else
        {
            $CallbackEnd = $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackEnd};
        }

        if($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackError} ne "NULL_PTR")
        {
            $CallbackError = "&" . "$$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackError}";
        }
        else
        {
            $CallbackError = $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackError};
        }

        $fee_blk_prop .= sprintf "\t /* %3d */{         0x%04X         ,   0x%04X   ,   0x%04X   ,%-22s,%-22s } /* %-40s */,\n",
                                        $ctBlk,
                                                        $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbBlockPersistentId},
                                                                           $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbStatusFlags},
                                                                                        $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeBlockSize},
                                                                                                  $CallbackEnd,
                                                                                                        $CallbackError,
                                                                                                                   $$ecucFeeBlockDescriptor_ph{$hashBlock}->{ShortName};
        $ctBlk++;
	}

	$contentsGenFile_s =~ s/<\/BLOCK_PROPERTIES\/>/$fee_blk_prop/i;

	# Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeGeneral configuration [IN]
# $_[4]: Reference to (already prepared) FeeBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirSource_s      = $_[1];
	my $dirDestination_s = $_[2];
	my $ecucGeneral_ph   = $_[3];
	my $ecucFeeBlockDescriptor_ph = $_[4];
	my $nameTemplateFile_s = $_[5];

	my $nameGenFile_s 	   = 'Fee_Cfg.h';	# Name of required, generated AUTOSAR configuration file

	my $externals 	       = '';

	my $dflash_config = "/* DFLASH configuration for uC $cpu_type */\n";
	my $definesBlockId_s = "/* Defines for all configured blocks which should be used by the upperlaying modules (NvM, ...) to access their blocks via the Fee APIs */\n";
    my $cntBlk = 0;
    my $allowedLayoutSize = 0;
    my $freeSpaceInFlash  = 0;

    my $partialAbActive ='FALSE';          # Default for partial afterburner
    my $generalAbActive ='FALSE';          # Default for general afterburner
    my $generalAbCacheSize = 0;            # Cache size for unknown blocks for general afterburner
    my $generalAbNumOfUnknownBlks = 0;     # Number of unknown blocks that will be scanned during cache build up.
    my $safetyCheckActive = 'FALSE';       # Default for safety checks
    my $eraseSuspensionActive = 'FALSE';   # Default for erase suspension only for Ti devices
    my $SectorMarkerSize = 8;              # Fix sector marker size
    my $FEE_NUM_MARKER_IN_HEADER = 12;     # Fix amount of markers in the header section

	# Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

	my $contentsGenFile_s = '';
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);

	# Get number of blocks from the configuration and replace the keywords in the template file
	my $numBlocks = scalar(keys %{$ecucFeeBlockDescriptor_ph});

	# Restrict the number of blocks due to the used data type (uint16 with FFFF as start value)
	if($numBlocks >= 65535)
	{
		conf_process::Exit(
			"#\n" .
			"# ERROR in the configuration script of " . WhoAmI() . ":" .
			"#\n" .
			"#   The maxmimum amount of blocks is restricted to 65535!\n" .
			"#   Currently the configured amount is $numBlocks.\n" .
			"#   Please adapt the configuration\n" .
			"#\n");
	}

	$contentsGenFile_s =~ s/<\/FEE_NUM_BLOCKS\/>/$numBlocks/i;

	# Get the flash configuration of the used uC and replace the keywords in the template file
	my @FlashProp = Fee_Translation_And_Templates->GetFlashProp($cpu_type);
    my $cntSec = 0;
    my $max_page_len = 0;
    my $max_sec_size = 0;
    my $min_sec_size = 4294967295;
    my $last_erase_pattern = "not_defined";
	my $cache_init_pattern;
	my $cache_inv_pattern;
    # Loop over all configured sectors
    foreach my $sector (@FlashProp)
    {
		my $end_address = sprintf "0x%04x",(hex($sector->{STRTADR})+($sector->{PAGE_SIZE_BYTE}*$sector->{NUM_PAGES})-1);

        $dflash_config .= "/* ******************************************* Configuration of sector $cntSec ******************************************** */\n";
        $dflash_config .= "#define FEE_PHYS_SEC_START${cntSec}  $sector->{STRTADR}\n";
        $dflash_config .= "#define FEE_PHYS_SEC_END${cntSec}    $end_address\n";
        $dflash_config .= "#define FEE_LOG_SEC_START${cntSec}   (FEE_PHYS_SEC_START${cntSec}+FEE_SEC_HEADER_SIZE)\n";
        $dflash_config .= "#define FEE_LOG_SEC_END${cntSec}     FEE_PHYS_SEC_END${cntSec}\n\n";

		$cache_init_pattern = $sector->{CACHE_INIT};
		$cache_inv_pattern  = $sector->{CACHE_TMP_INV};
        my $sector_size = $sector->{PAGE_SIZE_BYTE}*$sector->{NUM_PAGES};

        # Get the maximum sector size out of the config
        if ($sector_size>=$max_sec_size)
        {
            $max_sec_size = $sector_size;
        }

        # Get the minimum sector size out of the config
        if($sector_size < $min_sec_size)
        {
        	$min_sec_size = $sector_size;
        }

        # Get the maximum page length out of the config
        if ($sector->{PAGE_SIZE_BYTE} > $max_page_len)
        {
            $max_page_len = $sector->{PAGE_SIZE_BYTE};
        }

		# Get the erase pattern out of the config
        if ($last_erase_pattern =~ m/not_defined/i)
        {
            $last_erase_pattern = $sector->{ERASE_PATTERN};
        }
        else
        {
            if (hex($last_erase_pattern) != hex($sector->{ERASE_PATTERN})){
                print "Unterschiedliches Löschpattern!\n";
            }
        }

        # Add the current sector size to the total flash size
        $Fee_TotalFlashSize += $sector->{LOG_SEC_SIZE_BYTE};

        # Increment the bank counter
        $cntSec++;
    }

    # The number of banks is restricted to the size uint8 in the C-Code
    if($cntSec > 256)
    {
    	conf_process::Exit(
			"#\n" .
			"# ERROR in the configuration script of " . WhoAmI() . ":" .
			"#\n" .
			"#   The maxmimum amount of sectors is restricted to 255!\n" .
			"#   Currently the configured amount is $cntSec.\n" .
			"#   Please adapt the configuration\n" .
			"#\n");
    }

    $dflash_config .= "#define FEE_NUM_FLASH_BANKS_AVAILABLE  $cntSec      /* Number of sectors which are available by the HW */\n";
    $contentsGenFile_s =~ s/<\/FEE_DFLASH_CONFIGURATION\/>/$dflash_config/i;
    $contentsGenFile_s =~ s/<\/FEE_ERASE_PATTERN\/>/$last_erase_pattern/i;
	$contentsGenFile_s =~ s/<\/FEE_CACHE_INIT_VALUE\/>/$cache_init_pattern/i;
    $contentsGenFile_s =~ s/<\/FEE_CACHE_TMP_INVALID_VALUE\/>/$cache_inv_pattern/i;


    # Workaround: Generate FEE_PRV_USE_ROM_TABLE only for R1x Devices
    my $UseRomTable = "";

    if (($cpu_type eq 'MCU_RB_V850R1X_256K') || ($cpu_type eq 'MCU_RB_V850R1X_256K_REDUCED') ||
        ($cpu_type eq 'MCU_RB_V850R1X_512K') || ($cpu_type eq 'MCU_RB_V850R1X_512K_REDUCED') ||
        ($cpu_type eq 'MCU_RB_V850R1X_1M')   || ($cpu_type eq 'MCU_RB_V850R1X_1M_REDUCED'))
    {
        $UseRomTable = sprintf("%-60s %s", "\n#define FEE_PRV_USE_ROM_TABLE", "/* BlockProperties are stored in ROM */\n");
    }
    $contentsGenFile_s =~ s/<\/FEE_PRV_USE_ROM_TABLE\/>/$UseRomTable/i;


    # Replace all place holdesr in the template file which belong to the VersionInformation
    my %GetVersionInformation_hs = Fee_Translation_And_Templates->GetVersionInformation();
    foreach my $param (sort keys %GetVersionInformation_hs)
    {
      my $key   = $param;
      my $value = $GetVersionInformation_hs{$param};
      $contentsGenFile_s =~ s/<\/$key\/>/$value/ig;
    }

    # Replace all place holders in the template file which belong to the FeePublishedInformation
    # Attention: the complete FeePublishedInformation configuration from the user is being ignored!
	my %PublishedInfo_hs = Fee_Translation_And_Templates->GetPublishedInformation();
    foreach my $param (sort keys %PublishedInfo_hs)
    {
		my $key   = $param;
		my $value = $PublishedInfo_hs{$param};
		$contentsGenFile_s =~ s/<\/$key\/>/$value/i;
    }

	# Replace all place holders in the template file with the checked values from the generated hash
	my %FeeGeneralTranslation_hs = Fee_Translation_And_Templates->GetFeeGeneralTranslationHash();

	# Loop over all general configurations
	foreach my $general (sort keys %{$ecucGeneral_ph})
	{
		my $key 	= $FeeGeneralTranslation_hs{$general};
		my $value 	= $$ecucGeneral_ph{$general};

		if ($general eq 'FeeVirtualPageSize')
		{
            # Set the maximum page size to 8 bytes in case the real page size is less than 8
            # This is done because of possible complexity reductions in the code
            # Hint: the page size in the Fee will be set to the virtual page size
            if($max_page_len < 8)
            {
                $max_page_len = 8;
            }

            # Verify the page size against the max. physical size (FEE076)
            if(($value != $max_page_len) && ($value != 0))
            {
                # Error but abortion not necessary, the maximum size has to be taken
                conf_process::Log(
                    "#\n" .
                    "# Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   The configured virtual page size ($value Bytes) is overwritten.\n" .
                    "#   The maximum out of all configured sectors (max. phyiscal page size)\n" .
                    "#   with a minimum of 8 Bytes is used.\n" .
                    "#   Used page size: $max_page_len Bytes !\n" .
                    "#\n" .
                    "#\n");
            }

            # Take the max. out of the config
            $value = $max_page_len;

			$contentsGenFile_s =~ s/<\/$key\/>/$value/i;
		}

		# Check for an activated "partial afterburner"
		if (($general eq 'FeeRbActSurvivalEval') &&
		    ($value eq 'TRUE'))
		{
			$partialAbActive = 'TRUE';
		}

		# Check for activated "general afterbuner"
		if (($general eq 'FeeRbActUnknownBlockReorg') &&
			($value eq 'TRUE'))
		{
			$generalAbActive = 'TRUE';
		}

		# Check for cache size for unknown block sector reorgnisation optimisation
        if ($general eq 'FeeRbActUnknownBlockReorgCacheSize')
        {
                # Extract the value.
                $generalAbCacheSize = $value;
        }

		# Check for an activated Fee safety check
		if (($general eq 'FeeRbActSafetyChecks') &&
		    ($value eq 'TRUE'))
		{
			$safetyCheckActive = 'TRUE';
		}

		# Check for an activated erase suspension only for Ti device
		if (($general eq 'FeeRbActEraseSuspension') &&
		    ($value eq 'TRUE'))
		{
		    if(($cpu_type eq 'MCU_RB_TI_CORONA')  ||
			   ($cpu_type eq 'MCU_RB_TI_CAPELLA') ||
			   ($cpu_type eq 'MCU_RB_TI_GLADIATOR') ||
			   ($cpu_type eq 'MCU_RB_TI_CARINA') ||
			   ($cpu_type eq 'MCU_RB_TI_CORONA_ON_GLADIATOR'))
			{
				$eraseSuspensionActive = 'TRUE';
			}
			else
			{
				conf_process::Exit(
									"#\n" .
									"# ERROR in the configuration script of " . WhoAmI() . ":" .
									"#\n" .
									"#   The erase suspension feature is only supported by Ti devices. \n" .
									"#   Currently it's configured for cpu type $cpu_type.\n" .
									"#   Please check the cpu type or don't activate it. \n" .
									"#\n");
			}
		}

		$contentsGenFile_s =~ s/<\/$key\/>/$value/i;
	}


	# Get the controller setting possibilities
	my $FeeControllerSettings_ph = Fee_Translation_And_Templates->GetFlsAndControllerConfig();


    # Replace the placeholder for the fast mode alignment setting
    my $FeeFastModeAlignment_s = $$FeeControllerSettings_ph{$cpu_type}{'FeeFastModeAlignment'};
    $contentsGenFile_s =~ s/<\/FEE_FASTMODE_ALIGNMENT\/>/$FeeFastModeAlignment_s/i;

  	# Check if the NoFallback Feature is possible for the current controller
  	if(($FeeRbNoFallback eq 'TRUE') && ($$FeeControllerSettings_ph{$cpu_type}{'FeeNoFallbackPossib'} eq 'FALSE'))
  	{
  		conf_process::Exit(
			"#\n" .
			"# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
			"#\n" .
			"#   The current setting of the feature FeeRbNoFallback is not allowed for this controller, \n" .
			"#   please change your configuration of the respective block(s). At least one block has enabled \n" .
			"#   this feature. \n" .
			"#   - Controller:        $cpu_type \n" .
			"#   - FeeRbNoFallback:   $FeeRbNoFallback \n" .
			"# \n" .
			"#\n");
  	}
  	else
  	{
  		# Replace the placeholder for the NoFallback feature
  		$contentsGenFile_s =~ s/<\/FEE_NO_FALLBACK_ACTIVE\/>/$FeeRbNoFallback/i;
  	}

  	# Replace the placeholder for the fast initialization
  	my $FeeCacheInitSetting_s  = $$FeeControllerSettings_ph{$cpu_type}{'FeeFastCacheInitActive'};
  	$contentsGenFile_s =~ s/<\/FEE_FAST_CACHE_INIT_ACTIVE\/>/$FeeCacheInitSetting_s/i;

  	# Replace the placeholder for the header recheck
  	my $FeeHeaderRecheckSetting_s  = $$FeeControllerSettings_ph{$cpu_type}{'FeeHeaderRecheckActive'};
  	$contentsGenFile_s =~ s/<\/FEE_HEADER_RECHECK_ACTIVE\/>/$FeeHeaderRecheckSetting_s/i;

    # Replace the placeholder for robust programming activation
    my $FeeRobustProgSetting_s  = $$FeeControllerSettings_ph{$cpu_type}{'FeeRobustProgActive'};
    $contentsGenFile_s =~ s/<\/FEE_ROBUST_PROG_ACTIVE\/>/$FeeRobustProgSetting_s/i;

  	# Replace the placeholder for the robustness feature
  	$contentsGenFile_s =~ s/<\/FEE_ROB_FEATURE_ACTIVE\/>/$FeeRbRobustness/i;

    # Calculate the number of pages used for the header
    my $FEE_BLK_HEADER_SIZE = $PublishedInfo_hs{'FEE_BLOCK_OVERHEAD'};;
    my $numHeaderPages = sprintf "%d",($FEE_BLK_HEADER_SIZE/$max_page_len);

    if ($FEE_BLK_HEADER_SIZE%$max_page_len)
    {
        $numHeaderPages++;
    }

	$contentsGenFile_s =~ s/<\/FEE_PAGES_USED_BY_BLK_HEADER\/>/$numHeaderPages/i;
    my $bytes_after_header = ($max_page_len*$numHeaderPages)-$FEE_BLK_HEADER_SIZE;
    $contentsGenFile_s =~ s/<\/FEE_FREE_BYTES_AFTER_HEADER\/>/$bytes_after_header/i;

    # Calculate sector header size and print marker and sector header size depending on the page size
    # At least 12 markers must be available in the sector header section
    my $SectorHeaderSize;

    if($max_page_len >= $SectorMarkerSize)
    {
        $SectorHeaderSize =  $FEE_NUM_MARKER_IN_HEADER * $max_page_len;
    }
    else
    {
        $SectorHeaderSize =  $FEE_NUM_MARKER_IN_HEADER * $SectorMarkerSize;
    }

    $contentsGenFile_s =~ s/<\/FEE_SEC_HEADER_SIZE\/>/$SectorHeaderSize/i;

    my $LayoutSize = 0;
    my $FEE_BLOCK_OVERHEAD = $PublishedInfo_hs{'FEE_BLOCK_OVERHEAD'};
    my $MaxBlockSizeFlash = 0;
    my %foundExternals = ();

    # Note: sorting of blocks must be identical as in generated block configuration in Fee_BlockProperties_st (Fee_Cfg.c)
    foreach my $hashBlock (sort numerisch keys %{$ecucFeeBlockDescriptor_ph})
    {
        my $TotalBlockSizeFlash  = $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeBlockSize} + $FEE_BLOCK_OVERHEAD;
        while ($TotalBlockSizeFlash % $max_page_len)
        {
            $TotalBlockSizeFlash++;
        }

        # Store size of greatest block, necessary to calculate if a sector change has to be started
        if ($TotalBlockSizeFlash >= $MaxBlockSizeFlash)
        {
            $MaxBlockSizeFlash = $TotalBlockSizeFlash;
        }

        $LayoutSize += $TotalBlockSizeFlash * $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbSecLevel};

        # Add Callback for this block
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackEnd} ne "NULL_PTR")
        {
			$foundExternals{$$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackEnd}} = "extern void $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackEnd} (void);	/* FEE098 */";
        }

        # Add Callback for this block
        if ($$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackError} ne "NULL_PTR")
        {
			$foundExternals{$$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackError}} = "extern void $$ecucFeeBlockDescriptor_ph{$hashBlock}->{FeeRbCallbackError} (void); /* FEE099 */";
        }

        # Note: the order of the blocks and the resulting value for the #defines must be identical to the order of the blocks in Fee_BlockProperties_st !!!
        $definesBlockId_s .= sprintf "#define FeeConf_FeeBlockConfiguration_%-60s%s\n", $$ecucFeeBlockDescriptor_ph{$hashBlock}->{ShortName}, $cntBlk;
        $cntBlk++;
    }

    # Calculate the free space which is left in the flash and the allowed layout size
    $freeSpaceInFlash = $Fee_TotalFlashSize - $LayoutSize;
    $allowedLayoutSize = $Fee_TotalFlashSize * 0.75;

    # Check if the LAYOUT SIZE is compatible with the flash size.
    # Assumption:
	# The layout must be smaller than 75% of the sector size and
    # the biggest block must be smaller than the available free space and
    # the layout size must be smaller than the smalles sector in case only 2 sectors are available
    if($safetyCheckActive eq 'TRUE' &&
      (($LayoutSize >= $allowedLayoutSize) ||
       ($MaxBlockSizeFlash > $freeSpaceInFlash) ||
       ($MaxBlockSizeFlash > $min_sec_size)))
    {
    	conf_process::Exit(
			"#\n" .
			"# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
			"#\n" .
			"#   The layout size is outside the allowed range for an efficient EEPROM emulation \n" .
			"#   or the available free space or sector size is smaller than the biggest configured block: \n" .
			"#   - Layout size:       $LayoutSize \n" .
			"#   - Allowed size:      $allowedLayoutSize \n" .
			"#   - Biggest block:     $MaxBlockSizeFlash \n" .
			"#   - Smallest sector:   $min_sec_size \n" .
			"#   - Avail. free space: $freeSpaceInFlash \n" .
			"# \n" .
			"#   Please reduce your layout or change the block configuration! \n" .
			"#\n");
    }

    if($LayoutSize >= $Fee_TotalFlashSize)
    {
    	conf_process::Exit(
			"#\n" .
			"# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
			"#\n" .
			"#   The layout size is equal to or larger than the available flash size \n" .
			"#   or the available free space is smaller than the biggest configured block: \n" .
			"#   - Layout size:                $LayoutSize \n" .
			"#   - Configured flash size:      $Fee_TotalFlashSize \n" .
			"# \n" .
			"#   Please reduce your layout! \n" .
			"#\n");
    }

    if (($min_sec_size < $LayoutSize) &&
        ($cntSec == 2))
    {
        # The sector reorganization cannot handle an active USED sector as the oldest logical sector!
        conf_process::Exit(
			"#\n" .
			"# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
			"#\n" .
			"#   The layout size is outside of the allowed range for an efficient EEPROM emulation with 2 sectors only \n" .
			"#   because the layout size is bigger than the sector size: \n" .
			"#   - Layout size:       $LayoutSize \n" .
			"#   - Min. sector size:  $min_sec_size \n" .
			"# \n" .
			"#   Please reduce your layout or change the block configuration! \n" .
			"#\n");
    }

	foreach my $extern (keys %foundExternals)
	{
		$externals .= $foundExternals{$extern}."\n";
	}

	# Differ between the machine types
	# HW BUGFIX for JDP DEV 4 Cut 1.0 and Ram Fix for CC-AS
	if(($cpu_type eq 'MCU_RB_TI_CORONA')  ||
	   ($cpu_type eq 'MCU_RB_TI_CAPELLA') ||
	   ($cpu_type eq 'MCU_RB_TI_GLADIATOR') ||
	   ($cpu_type eq 'MCU_RB_TI_CARINA') ||
	   ($cpu_type eq 'MCU_RB_TI_CORONA_ON_GLADIATOR') ||
	   ($cpu_type eq 'MCU_RB_JDP_UC1_DEV4'))
	{
		# Use the JDP DEV4 specific init function
		$externals .= "\nextern void Fee_ResetUsedSectors(void);\n";
	}
	# END HW BUGFIX for JDP DEV 4 Cut 1.0 and Ram Fix

    $contentsGenFile_s =~ s/<\/FEE_BLOCK_ACCESS_DEFINES\/>/$definesBlockId_s/i;

	# Schwellenberechnung:
	# Es gibt 2 Fälle, die unterschieden werden müssen:
	# 1. Layout ist kleiner als ein Sektor
	# 2. Layout ist groesser als ein Sektor
	#
	# Fall1: Falls das Layout kleiner als ein Sektor ist, muss die HSR auf die Sektorgrenze gesetzt werden.
	#        Somit ist sichergestellt, dass im Falle von Fehlern bei der Reorg, der letzte Sektor geloescht werden kann,
	#        ohne Daten zu verlieren.
	#        --> Schwelle wird auf Sektorgroesse+1 festgelegt
	#
	# Fall2: Das Layout ist groesser als ein Sektor. In diesem Fall muss die HSR auf die Sektorgrenze + den groessten
	#        Block gelegt werden. Fuer den Fall, dass der groesste Block als erstes umgezogen wird und es beim Beschreiben des
	#        letzten Sektors zu einem Problem kommt, so fehlt jetzt der Platz aus dem alten Sektor. Aus diesem Grund muss fuer
	#        diesen Fall die Schwelle weiter verschoben werden.
	#        --> Schwelle wird auf Sektorgroesse+1+2*groessterBlock festgelegt
	#
	# Die beiden Fälle beschreiben die Harte-Reor-Schwelle, da bei Fehler Daten verlorgen gehen koennen. Die Soft-Reorg-Schwelle
	# hat Komfort-Charakter und leitet sich direkt aus der harten Schwelle ab.
	# Die SSR betraegt 1,5*harte Reorg Schwelle
 	# */
	my $FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR;
	my $Formula_SSR;

	my $FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR;
	my $Formula_HSR;

	if ($LayoutSize < $min_sec_size)
	{
		# Fall1: Layout ist kleiner als ein Sektor
		$FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = $min_sec_size + 1;
		$Formula_HSR = "/* FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = Min sector size + 1 = $min_sec_size byte + 1";
	}
	else
	{
		# Fall2: Layout ist groesser als ein Sektor
		$FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = $min_sec_size + 1 + 2*$MaxBlockSizeFlash;
		$Formula_HSR = "/* FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = Min sector size + 1 + 2*MaxBlockSizeFlash = $min_sec_size byte + 1 + 2*$MaxBlockSizeFlash byte";
	}

	$FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR = $FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR * 1.5;

	$Formula_SSR  = $Formula_HSR;
	$Formula_SSR .= ") * 1,5";

	# Schwellen auf Pagegrenzen setzen
	while ($FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR % $max_page_len)
	{
		$FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR++;
	}

	while ($FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR % $max_page_len)
	{
		$FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR++;
	}

    # Ensure the max. size of the thresholds:
    # 1st check: The thresholds must be smaller than the available free space in the flash or
    if(($FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR > ($freeSpaceInFlash)) ||
       ($FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR > ($freeSpaceInFlash)))
    {
		conf_process::Exit(
		"#\n" .
		"# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
		"#\n" .
		"#   The layout size is outside of the allowed range for an efficient EEPROM emulation: \n" .
		"#   - Layout size:       $LayoutSize \n" .
		"#   - Avail. free space: $freeSpaceInFlash \n" .
		"# \n" .
		"#   Please reduce your layout or change the block configuration! \n" .
		"#\n");
    }

	# Check for an activation of the afterburners and adapt the thresholds if necessary (2nd check)
    # ---------------------------------------------------------------------------------------------
    # Check for an activated GENERAL afterburner
    if($generalAbActive eq 'TRUE')
    {
    	# Check if a resetting is necessary
    	if(($FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR < ($Fee_TotalFlashSize * 1/3)) &&
		   ($cntSec > 2))
    	{
	    	# Use the flash size as a reference for the thresholds ("CB case")
	    	$FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR = sprintf "%d",($Fee_TotalFlashSize * 1/3);
	        $Formula_SSR = "/* FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR = (Fee_TotalFlashSize) * 1/3 = $Fee_TotalFlashSize * 1/3";

	        $FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = sprintf "%d",($Fee_TotalFlashSize * 1/5);
	        $Formula_HSR = "/* FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = (Fee_TotalFlashSize) * 1/5 = $Fee_TotalFlashSize * 1/5";
    	}
    }
    else
    {
    	# Check for an activated PARTIAL afterburner
    	if(($partialAbActive eq 'TRUE') &&
    	   ($cntSec > 2))
    	{
    		# Add an additional safety overhead to the tresholds
	    	$FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR = sprintf "%d", ($FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR * 1.2);
	        $Formula_SSR .= " * 1,2";

	        $FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = sprintf "%d", ($FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR * 1.2);
        	$Formula_HSR .= " * 1,2";
    	}
    	else
    	{
    		# Add no additional safety overhead to the thresholds
    		$Formula_SSR .= " * 1,0";
    		$Formula_HSR .= " * 1,0";
    	}
    }

	# Finish formulas
    $Formula_SSR .= " */";
    $Formula_HSR .= " */";

    # Check for a two bank emulation
    if ($cntSec == 2)
    {
        # It is not allowed to write into the same sector that is used for reading the data!!!
        $FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR = $FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR;
    }

    $FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR = sprintf "%7.0d", $FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR;
	$FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = sprintf "%7.0d", $FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR;

	$FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR .= "  $Formula_SSR";
	$FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR .= "  $Formula_HSR";

    # Determine the cache entries for the unkown block
    # Each unknown block requires 6 bytes entry in the cache, 4 bytes for address and 2 bytes for index
    $generalAbNumOfUnknownBlks = ($generalAbCacheSize - ($generalAbCacheSize % 6))/6;
    $contentsGenFile_s =~ s/<\/FEE_RB_ACT_UNKNOWN_BLOCK_CACHE_SIZE\/>/$generalAbCacheSize/i;
    $contentsGenFile_s =~ s/<\/FEE_RB_ACT_UNKNOWN_BLK_CACHE_ARRAY_SIZE\/>/$generalAbNumOfUnknownBlks/i;

	# Get number of retries from configuration and replace keyword in template file
	# Hint: Up to now the retry amount is fix
	my $retry = 3;
	$contentsGenFile_s =~ s/<\/FEE_MAX_RD_WR_COMP_RETRIES\/>/$retry/i;

	# Get buffer sizes depending on the machine type
	if($cpu_type eq 'MCU_RB_JDP_UC1_DEV1')
	{
		# Reset the buffer size for the smallest device
		$Fee_PageBufSize_Global = 256;
	}
	$contentsGenFile_s =~ s/<\/FEE_LL_PAGEBUFFSIZE\/>/$Fee_PageBufSize_Global/i;

	my $isTiDevices_s = 'FALSE';

	if(($cpu_type eq 'MCU_RB_TI_CORONA')  ||
	   ($cpu_type eq 'MCU_RB_TI_CAPELLA') ||
	   ($cpu_type eq 'MCU_RB_TI_GLADIATOR') ||
	   ($cpu_type eq 'MCU_RB_TI_CARINA') ||
	   ($cpu_type eq 'MCU_RB_TI_CORONA_ON_GLADIATOR'))
    {
   		$isTiDevices_s = 'TRUE';
    }

	$contentsGenFile_s =~ s/<\/FEE_CPU_TYPE_TI_DEVICE\/>/$isTiDevices_s/i;
	$contentsGenFile_s =~ s/<\/FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR\/>/$FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR/i;
	$contentsGenFile_s =~ s/<\/FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR\/>/$FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR/i;

	$contentsGenFile_s =~ s/<\/EXTERNALS\/>/$externals/i;

	# Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************
#----------------------------------------------------------------------------------------------------------------------
# GetFeeBlockDescriptor: Checks the validity of the general configuration data and stores it in a more efficient
#						 structure
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetFeeBlockDescriptor
{
	# Store supplied information and declare result hash
	my $nameAction_s = $_[0];
	my $ecuc_ph      = $_[1];
	my %result_h;
	my @RbDataFilterTypeValues = ("DYNAMIC", "STATIC", "PERMANENT", "SUPER_PERMANENT");
	my $min = 1;
	my $max = 1;
	my $multiplicity = 0;
	my $config_tag_name = '';
	my $FeeRbRobustnessTmp;
	my $FeeRbNoFallbackTmp;

	# Get GetFeeBlockDescriptor information from ECUC values
	my $ecucFeeBlockDescriptor_ph = $ecuc_ph->{'FeeBlockConfiguration'};

	if(!defined($ecucFeeBlockDescriptor_ph))
	{
		conf_process::Log("Maybe ERROR ($nameAction_s): No FeeBlockDescriptor section found in ECU configuration parameters!");
	}
	else
	{
		# A valid "FeeBlockConfiguration" section was found in the global perl hash
		# --> verify content
		my $BlkCnt = 0;

		# Loop over all configured blocks
		foreach my $currBlk (@{$ecucFeeBlockDescriptor_ph})
		{
			# FeeBlockNumber
			# This tag is being ignored completely (Lower Mult. = 0), the tag
			# FeeRbBlockPersistentId has to be configured instead. The FeeBlockNumber will be calculated
			# by the Fee automatically. This can be used as a parameter in the user
			# interfaces in order to identify the relevant block!!!

			my $FeeRbBlockPersistentId;
			# FeeRbBlockPersistentId (Bosch AddOn, must be evaluated first)
			# -------------------------------------------------------------
			{
                $config_tag_name = 'FeeRbBlockPersistentId';
				$min = 1;										# 0: 		Ram init value
				$max = 65534;									# 0xFFFF: 	SW init value necessary for logic decisions
				$multiplicity = 0;
				my %tmp;

				Fee_Check_Proc->Get_EcucIntegerParamDef($currBlk, $nameAction_s, $config_tag_name, \%tmp, $min, $max, $multiplicity);
				$FeeRbBlockPersistentId = $tmp{$config_tag_name};
				$result_h{$FeeRbBlockPersistentId}{$config_tag_name} = $FeeRbBlockPersistentId;
			}

			# The FeeRbBlockPersistentId has to be definitely
			if(!exists($result_h{$FeeRbBlockPersistentId}{ShortName}))
			{
				# Store block name without any check
				$result_h{$FeeRbBlockPersistentId}{ShortName} = ${$currBlk}{FeeBlockConfiguration__KEY}{content};
			}
			else
			{
				conf_process::Exit(
					"#\n" .
					"# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
					"#\n" .
					"#   The FeeRbBlockPersistentId $FeeRbBlockPersistentId is configured more than once!\n" .
					"#   Please change the block configuration!\n" .
					"#\n" .
					"#   Configuration key 1 (short name): ${$currBlk}{FeeBlockConfiguration__KEY}{content}\n" .
					"#   Configuration key 2 (short name): $result_h{$FeeRbBlockPersistentId}{ShortName}\n" .
					"#\n");
			}

			# FeeRbRobustness (Bosch AddOn, must run right before length check)
            # ---------------------------
            {
                $config_tag_name = 'FeeRbRobustness';
                $multiplicity = 0;

                Fee_Check_Proc->Get_EcucBooleanParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $multiplicity, 'FALSE');
                $FeeRbRobustnessTmp = $result_h{$FeeRbBlockPersistentId}{$config_tag_name};

                # Check if the robustness feature needs to get activated
                if($FeeRbRobustnessTmp eq 'TRUE')
                {
                  # Activate the robustness feature in general
                  $FeeRbRobustness = 'TRUE';
                }
            }

            # FeeRbNoFallback (Bosch AddOn, must run right before length check)
            # ---------------------------------
            {
                $config_tag_name = 'FeeRbNoFallback';
                $multiplicity = 0;
                Fee_Check_Proc->Get_EcucBooleanParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $multiplicity, 'FALSE');

                $FeeRbNoFallbackTmp = $result_h{$FeeRbBlockPersistentId}{$config_tag_name};

                # Check if the robustness feature needs to get activated
                if($FeeRbNoFallbackTmp eq 'TRUE')
                {
                  # Activate the robustness feature in general
                  $FeeRbNoFallback = 'TRUE';
                }
            }

			# FEE148_Conf: FeeBlockSize (EcucIntegerParamDef)
			# -----------------------------------------------
			{
				$config_tag_name = 'FeeBlockSize';
				$min = 1;
				$max = 65535;
				$multiplicity = 1;

				# Check if the block size is defined and if the robustness feature is active for this block
                if ((defined(${$currBlk}{$config_tag_name}{content})) && ($FeeRbRobustnessTmp eq 'TRUE'))
				{
				    # Add 4 bytes to the configured block length
				    ${$currBlk}{$config_tag_name}{content} += 4;
				}

				# Check if the minimum block size is regarded for No History blocks
				# (Attention: this is necessary for the P1x-C devices only because the available 64 Byte erase
				#             feature is used for this)
				if(($FeeRbNoFallbackTmp eq 'TRUE') &&
				   (($cpu_type eq 'MCU_RB_RH850P1XC_DEV3') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV3_REDUCED') ||
				    ($cpu_type eq 'MCU_RB_RH850P1XC_DEV4') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV4_REDUCED') ||
				    ($cpu_type eq 'MCU_RB_RH850P1XC_DEV5') || ($cpu_type eq 'MCU_RB_RH850P1XC_DEV5_REDUCED')))
				{
				    # Reset minimum
				    $min = 58;
				}

				Fee_Check_Proc->Get_EcucIntegerParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $min, $max, $multiplicity);

				my $block_size_temp = $result_h{$FeeRbBlockPersistentId}{$config_tag_name};

				# If necessary, save the size of the biggest block in the layout
				if($block_size_temp > $Fee_SizeOfBiggestBlock)
				{
					$Fee_SizeOfBiggestBlock = $block_size_temp;
				}
			}

			# FEE151_Conf: FeeImmediateData (EcucBooleanParamDef)
			# ---------------------------------------------------
			{
				$config_tag_name = 'FeeImmediateData';
				$multiplicity = 1;
				Fee_Check_Proc->Get_EcucBooleanParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $multiplicity, 'FALSE');
			}

			# FEE110_Conf: FeeNumberOfWriteCycles (EcucIntegerParamDef)
			# ---------------------------------------------------------
			{
				$config_tag_name = 'FeeNumberOfWriteCycles';
				$min = 0;
				$max = 4294967295;
				$multiplicity = 1;
				Fee_Check_Proc->Get_EcucIntegerParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $min, $max, $multiplicity);
			}

			# FeeRbDeviceIndex (Bosch AddOn )
			# This tag is currently not relevant (the NvM does not need and use it)
			# ---------------------------------------
			{
				$config_tag_name = 'FeeRbDeviceIndex';
				$min = 0;
				$max = 0;
				$multiplicity = 0;
				Fee_Check_Proc->Get_EcucIntegerParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $min, $max, $multiplicity);
			}

			# FeeRbSecLevel (Bosch AddOn)
			# ---------------------------
			{
				$config_tag_name = 'FeeRbSecLevel';
				$min = 1;
				$max = 2;
				$multiplicity = 1;
				Fee_Check_Proc->Get_EcucIntegerParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $min, $max, $multiplicity);
			}

			# FeeRbDataFilterType (Bosch AddOn)
			# ---------------------------------
			{
				$config_tag_name = 'FeeRbDataFilterType';
				$multiplicity = 0;
				Fee_Check_Proc->Get_EcucEnumerationParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, \@RbDataFilterTypeValues, $multiplicity);
			}

			# FeeRbSurvival (Bosch AddOn)
			# ---------------------------
			{
				$config_tag_name = 'FeeRbSurvival';
				$multiplicity = 0;
				Fee_Check_Proc->Get_EcucBooleanParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $multiplicity, 'FALSE');
			}

			# FeeRbOrigin (Bosch AddOn)
			# -------------------------
			{
				$config_tag_name = 'FeeRbOrigin';
				$multiplicity = 1;
				Fee_Check_Proc->Get_EcucStringParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $multiplicity);
			}

			# FeeRbCallbackEnd (Bosch AddOn)
			# ------------------------------
			{
				$config_tag_name = 'FeeRbCallbackEnd';
				$multiplicity = 0;
				Fee_Check_Proc->Get_EcucStringParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $multiplicity);
			}

			# FeeRbCallbackError (Bosch AddOn)
			# --------------------------------
			{
				$config_tag_name = 'FeeRbCallbackError';
				$multiplicity = 0;
				Fee_Check_Proc->Get_EcucStringParamDef($currBlk, $nameAction_s, $config_tag_name, \%{$result_h{$FeeRbBlockPersistentId}}, $multiplicity);
			}

			$BlkCnt++;
		}
	}

	# Return result
	return %result_h;
}


#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
	# Store supplied information and declare result hash
	my $nameAction_s = $_[0];
	my $ecuc_ph      = $_[1];
	my %result_h;

	# Get the ECUC values
	if(!defined($ecuc_ph))
	{
		conf_process::Log("Maybe ERROR ($nameAction_s): No Fee-ECU configuration values found!");
	}
	else
	{
		# Get FeeGeneral information from ECUC values
		my $ecucFeeGeneral_ph = $ecuc_ph->{'FeeGeneral'};

		if (!defined($ecucFeeGeneral_ph))
		{
			conf_process::Log("Maybe ERROR ($nameAction_s): No FeeGeneral configuration values found!");
		}
		else
		{
			# A valid "FeeGeneral" section was found in the global perl hash
			# --> verify content

			# FEE111_Conf: FeeDevErrorDetect (EcucBooleanParamDef)
			# ----------------------------------------------------
			{
				my $config_tag_name = 'FeeDevErrorDetect';
				my $multiplicity = 1;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'FALSE');
			}

			# FEE152_Conf: FeeIndex (EcucIntegerParamDef)
			# -------------------------------------------
			{
				my $config_tag_name = 'FeeIndex';
				my $min = 0;
				my $max = 254;
				my $multiplicity = 1;
				Fee_Check_Proc->Get_EcucIntegerParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $min, $max, $multiplicity);
			}

			# FEE112_Conf: FeeNvmJobEndNotification (EcucFunctionNameDef)
			#  This tag has currently no effect. Job end and job error notifications must be configured block wise if necessary
			# -----------------------------------------------------------
			{
				my $config_tag_name = 'FeeNvmJobEndNotification';
				my $multiplicity = 0;
				Fee_Check_Proc->Get_EcucFunctionNameDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity);
			}

			# FEE113_Conf: FeeNvmJobErrorNotification (EcucFunctionNameDef)
			#  This tag has currently no effect. Job end and job error notifications must be configured block wise if necessary
			# -------------------------------------------------------------
			{
				my $config_tag_name = 'FeeNvmJobErrorNotification';
				my $multiplicity = 0;
				Fee_Check_Proc->Get_EcucFunctionNameDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity);
			}

			# FEE111_Conf: FeePollingMode (EcucBooleanParamDef)
			# -------------------------------------------------
			{
				my $config_tag_name = 'FeePollingMode';
				my $multiplicity = 1;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'FALSE');
			}

			# FEE119_Conf: FeeSetModeSupported (EcucBooleanParamDef)
			# ------------------------------------------------------
			{
				my $config_tag_name = 'FeeSetModeSupported';
				my $multiplicity = 1;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'FALSE');
			}

			# FEE115_Conf: FeeVersionInfoApi (EcucBooleanParamDef)
			# ----------------------------------------------------
			{
				my $config_tag_name = 'FeeVersionInfoApi';
				my $multiplicity = 1;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'FALSE');
			}

			# FEE116_Conf: FeeVirtualPageSize (EcucIntegerParamDef)
			# -----------------------------------------------------
			{
				my $config_tag_name = 'FeeVirtualPageSize';
				my $min = 0;
				my $max = 65535;
				my $multiplicity = 1;
				Fee_Check_Proc->Get_EcucIntegerParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $min, $max, $multiplicity);
			}

			# Add-On: FeeRbMachineType (EcucTextualParamDef)
			# ----------------------------------------------
			{
				my $config_tag_name = 'FeeRbMachineType';
				my $multiplicity = 0;
				Fee_Check_Proc->Get_EcucMachineTypeParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity);
			}

			# Add-On: FeeRbAddonsCCAS (EcucBooleanParamDef)
			# ---------------------------------------------
			{
				my $config_tag_name = 'FeeRbAddonsCCAS';
				my $multiplicity = 0;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'FALSE');
			}

            # Add-On: FeeRbMaintainRedundantBlocks (EcucBooleanParamDef)
            # --------------------------------------------
            {
                my $config_tag_name = 'FeeRbMaintainRedundantBlocks';
                my $multiplicity = 0;
                Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'TRUE');
            }

			# Add-On: FeeRbReadForce (EcucBooleanParamDef)
			# --------------------------------------------
			{
				my $config_tag_name = 'FeeRbReadForce';
				my $multiplicity = 0;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'FALSE');
			}

			# Add-On: FeeRbActSurvivalEval (EcucBooleanParamDef)
			# --------------------------------------------------
			{
				my $config_tag_name = 'FeeRbActSurvivalEval';
				my $multiplicity = 0;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'FALSE');
			}

			# Add-On: FeeRbActUnknownBlockReorg (EcucBooleanParamDef)
			# -------------------------------------------------------
			{
				my $config_tag_name = 'FeeRbActUnknownBlockReorg';
				my $multiplicity = 0;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'FALSE');
			}

            # Add-On: FeeRbActUnknownBlockReorgCacheSize (EcucBooleanParamDef)
            # -------------------------------------------------------
            {
                my $config_tag_name = 'FeeRbActUnknownBlockReorgCacheSize';
                my $config_tag_name1 = 'FeeRbActUnknownBlockReorg';
                my $multiplicity = 0;
                my $min = 0;
                # At max there could be 65535 different blocks (Fee index is 16bit long), so the max cache that be used is when all these blocks are unknown i.e., 65535*6 =393210bytes
                # Also, the max possible value depends on the RAM size of the controller.
                my $max = 393210;

                # Abort build if the general afterburner feature is not activated but the cache is allocated.
                # The build abort check has to be done here itself, since later it will be more difficult to know if,
                # the tag FeeRbActUnknownBlockReorgCacheSize was configured or not (the defalut value for the cache size is 1800).
                if (($result_h{$config_tag_name1} eq 'FALSE') &&
                    (defined($ecucFeeGeneral_ph->{$config_tag_name}->{content})) &&
                    ($ecucFeeGeneral_ph->{$config_tag_name}->{content} != 0))
                {
                    # Error abort build
                    conf_process::Exit(
                        "#\n" .
                        "# Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   The cache size for the unknown block reorganisation is configured but the feature afterburner (FeeRbActUnknownBlockReorg) is not configured.\n" .
                        "#   Check if the afterburner feature is required and if yes only then configure the cache for unknown block.\n" .
                        "#\n" .
                        "#\n");
                }

                Fee_Check_Proc->Get_EcucIntegerParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $min, $max, $multiplicity);

                # Incase the value is not defined change the defalut value to 1800 (for 300 unknown blocks)
                # Default value cannot be set in the Get_EcucIntegerParamDef(), as value less then 1800 is also possible.
                # Function Get_EcucIntegerParamDef() aborts build when the value is configured value is less then min value i.e., 1800.
                if (($result_h{$config_tag_name1} eq 'TRUE') && !defined($ecucFeeGeneral_ph->{$config_tag_name}->{content}))
                {
                     $result_h{$config_tag_name} = 1800;
                }

				# If the value is less then 5 then set the size to 0, this is to avoid problems due to generation of cache of size 0 (build doesnt abort when array of size 0 is defined).
                # Also, if the value is <=6 or <11, cache of size 1 is generated. This is not good configuration and takes same time without cache. In this case as well change the size to 0.
                # The check is done here itself as changing here avoids changes in functions where .h and .txt files are generated.
                if (($result_h{$config_tag_name} > 0) && ($result_h{$config_tag_name} < 12 ))
                {
                    $result_h{$config_tag_name} = 0;
                    # Put this information in the log file
                    conf_process::Log(
                        "#\n" .
                        "# Attention in the configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                        "#\n" .
                        "#   The cache size for the unknown block reorganisation is configured less then 11, for such size the optimisation is not effective.\n" .
                        "#  Hence, sector reorganisation for unkknown blocks is done without cache.\n" .
                        "#\n" .
                        "#\n");
                }

            }

			# Add-On: FeeRbActSafetyChecks (EcucBooleanParamDef)
			# --------------------------------------------------
			{
				my $config_tag_name = 'FeeRbActSafetyChecks';
				my $multiplicity = 0;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'TRUE');
			}

			# Add-On: FeeRbActEraseSuspension (EcucBooleanParamDef)
			# --------------------------------------------------
			{
				my $config_tag_name = 'FeeRbActEraseSuspension';
				my $multiplicity = 0;
				Fee_Check_Proc->Get_EcucBooleanParamDef($ecucFeeGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, 'FALSE');
			}
		}
	}

	# Return result
	return %result_h;
}


####################################################################################################
# numerisch
####################################################################################################
sub numerisch
{
	$a <=> $b
};


####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "FEE";
}


####################################################################################################
# GetAndSetMachineType: Function for getting and setting the script internal Cpu type
#
# Parameters:
# $_[0]: Reference to the checked general configuration hash [IN]
#
# \retval  none
####################################################################################################
sub GetAndSetMachineType
{
	my $ecucGeneral_ph      = $_[0];

	# Get Machine type information pushed from MCU if exists
	my %xCpuType_h = GetCpuTypeFromMcu();

	# Check if the machine type information has to be taken out of the configuration or not
	if($xCpuType_h{Type} ne 'UNDEFINED')
	{
		# DGS run: MCU module is present

		# Extract the Cpu (parent) type information only from the hash pushed from MCU
		$cpu_type      = $xCpuType_h{Type};

		# Extract the HSM active information only from the hash pushed from MCU
		$Mcu_Rb_Hsm_SwbActive = $xCpuType_h{McuRbHsmSwbActive};

		# Check if the current SWB is running for the ARM Core
		if($Mcu_Rb_Hsm_SwbActive eq 'TRUE')
		{
			# Reset the internal machine type for accessing the correct flash properties table
			$cpu_type = Fee_Translation_And_Templates->GetInternalCpuTypeForHSM($cpu_type);
		}

		if($feeTestMode eq 'TRUE')
		{
			print "\n Mcu existiert.\n";
			print "\n  CPU Type: $cpu_type\n";
			print "\n  McuRbHsmSwbActive: $Mcu_Rb_Hsm_SwbActive\n";
		}
	}
	else
	{
		# Non-DGS run: If no MCU module is present, read the machine type information from the user configuration

		# Collect the Cpu information from the user configuration if not pushed by MCU
		my $feeRbMachineType_s = $$ecucGeneral_ph{'FeeRbMachineType'};

		if($feeTestMode eq 'TRUE')
		{
			print "\n Mcu existiert nicht.\n";
			print "\n  CPU Type vor Auslesen der User Config: $cpu_type\n";
		}

		# Check if the machine type is configured
		if($feeRbMachineType_s ne 'UNDEFINED')
		{
			# Set the machine type for all subsequent actions
			$cpu_type = $feeRbMachineType_s;
		}
		else
		{
			# The machine type cannot be identified because the MCU module is not present
			# and the user did not configure any machine type manually
			conf_process::Exit(
				"#\n" .
				"# ERROR in configuration script of " . WhoAmI() . "\n" .
				"#\n" .
				"#   The Machine Type cannot be identified because no\n" .
				"#   MCU module is available and the configuration\n" .
				"#   FeeRbMachineType is not configured!\n" .
				"#\n" .
				"#\n");
		}

		if($feeTestMode eq 'TRUE')
		{
			print "  CPU Type nach Auslesen der User Config: $cpu_type\n";
		}
	}
}


####################################################################################################
# GetCpuTypeFromMcu:  Routine for filling the hash with controller type information pushed from MCU module.
#			          Only needed for IFX and JDP devices.
# Parameters:
# \retval  Mcu hash
####################################################################################################
sub GetCpuTypeFromMcu
{
  my $xMcu_ph;
  my %xCpuType_h;

  $xMcu_ph = conf_process::Pop("Mcu");

  # Check if the hash is available (only if the module MCU is available)
  if(defined($xMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content}))
  {
	  # Read MCU information and fill hash
	  $xCpuType_h{Family}     	     = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};       # MCU: Family
      $xCpuType_h{Device}            = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineDev}{content};       # MCU: Machine Device
	  $xCpuType_h{Type}       	     = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineType}{content};      # MCU: Parent CPU
	  $xCpuType_h{SubType}    	     = $xMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};   # MCU: Supported Devices
	  $xCpuType_h{McuRbHsmSwbActive} = $xMcu_ph->{McuRbCpuInformation}{McuRbHsmSwbActive}{content};     # MCU: if pushed always no
  }
  else
  {
  	  # Set all types except HsmActive to UNDEFINED
	  $xCpuType_h{Family}     	  = "UNDEFINED";
	  $xCpuType_h{Device}         = 'UNDEFINED';
	  $xCpuType_h{Type}       	  = "UNDEFINED";
	  $xCpuType_h{SubType}    	  = "UNDEFINED";

  	  # Check if at least the HsmActive info is available (DGS run for HSM)
  	  if(defined($xMcu_ph->{McuRbCpuInformation}{McuRbHsmSwbActive}{content}))
  	  {
  	  	# Set the HsmActive config
  	  	$xCpuType_h{McuRbHsmSwbActive} = $xMcu_ph->{McuRbCpuInformation}{McuRbHsmSwbActive}{content};
  	  }
  	  else
  	  {
  	  	# Set the Hsm active config to UNDEFINED (CC-AS run)
  	  	$xCpuType_h{McuRbHsmSwbActive} = "UNDEFINED";
  	  }
  }

  # Return complete hash
  return %xCpuType_h;
}


####################################################################################################
# CheckMachineTypeSupport: Function for checking the configuration and machine type compatability.
#
# Parameters: none
# \retval  none
####################################################################################################
sub CheckMachineTypeSupport
{
	my $currMachineType = 'DEFAULT';
	my $ControllerSupported_s = 'FALSE';

	# Get the complete Fls config hash for all controllers (%FlsConfig_h = %{$FlsConfig})
	my $FlsConfig_ph = Fee_Translation_And_Templates->GetFlsAndControllerConfig();

	# Get Hash from pointer
	my %FlsConfig_h = %{$FlsConfig_ph};

	# Loop over all hash keys
	for $currMachineType (keys %FlsConfig_h)
	{
		if($currMachineType eq $cpu_type)
		{
			# Set tag
			$ControllerSupported_s = 'TRUE';
		}
	}

	# Check if the controller was found
	if($ControllerSupported_s eq 'FALSE')
	{
		# Exit
		conf_process::Exit(
						"#\n" .
						"# ERROR in configuration script of " . WhoAmI() . "\n" .
						"#\n" .
						"#   The Machine Type $cpu_type is not supported! \n" .
						"#\n" .
						"#\n");
	}
}


#----------------------------------------------------------------------------------------------------------------------
# PushToFls: Pushes the necessary Fee configuration data to the Fls
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: uC [IN]
#----------------------------------------------------------------------------------------------------------------------
sub PushToFls
{
	my (undef, $controller) = @_;

	my $FlsNumSec_s			= 0;		# Amount of flash sectors with the same size
	my $FlsPushIdx_s 		= 0;		# Number of necessary pushs
	my $loopCnt_s 			= 0;		# Loop counter
	my @FlsSectorKeys_h		= ();		# Array for the sector keys
	my @FlsTotalSize_h		= ();		# Array for the total sizes
	my @FlsNumSectors_h		= ();		# Array for number of sectors
	my @FlsPageSize_h		= ();		# Array for page sizes
	my @FlsSectorSize_h		= ();		# Array for sector sizes
	my @FlsErasePattern_h	= ();		# Array for the erase pattern
	my @FlsStartAddress_h	= ();		# Array for the start addresses
	my @FlsRbDeviceType_h	= ();		# Array for the device types

	# Get the complete Fls config hash for all controllers (%FlsConfig_h = %{$FlsConfig})
	my $FlsConfig_ph = Fee_Translation_And_Templates->GetFlsAndControllerConfig();

	# Get the flash properties for the current controller
	my @FlashProp = Fee_Translation_And_Templates->GetFlashProp($cpu_type);

	# Loop over all sectors to calculate the total size and execute some checks
	foreach my $sector (@FlashProp)
	{
		# Extract the necessary information out of the first sector descriptor
		if($FlsNumSec_s == 0)
		{
			$FlsNumSectors_h[0] 		= 0;
			$FlsStartAddress_h[0]		= $sector->{STRTADR};
			$FlsSectorKeys_h[0]			= $sector->{SEC_KEY};
			$FlsTotalSize_h[0] 			= 0;
		}

		# Check if the sector key is different (indicator for additional push)
		if($FlsSectorKeys_h[$FlsPushIdx_s] ne $sector->{SEC_KEY})
		{
			# Generate values for various pushs
			$FlsPushIdx_s++;

			# Init number of sectors
			$FlsNumSectors_h[$FlsPushIdx_s] = 1;

			# Set start value for the total size
			$FlsTotalSize_h[$FlsPushIdx_s] = $sector->{LOG_SEC_SIZE_BYTE};

			# Get the new start address of the FIRST sector
			$FlsStartAddress_h[$FlsPushIdx_s] = $sector->{STRTADR};

			# Get the logical sector size (it might be necessary to differ also between the
			# physical sector sizes in case only some of the sectors need a special handling,
			# see below)
			$FlsSectorSize_h[$FlsPushIdx_s]	= $sector->{LOG_SEC_SIZE_BYTE};
		}
		else
		{
			# Increment the number of sectors with the same size and increment the total size accordingly

			# Check if the LLD Fls for the current flash needs a specific information about
			# the physical sectorization. This is indicated by the additional element
			# "PHY_SEC_SIZE_BYTE" inside the table for the supported machine types
			if(defined($sector->{PHY_SEC_SIZE_BYTE}))
			{
				# Pay attention to the physical settings and not only to the logical setting
				$FlsSectorSize_h[$FlsPushIdx_s]	= $sector->{PHY_SEC_SIZE_BYTE};
				$FlsNumSectors_h[$FlsPushIdx_s]	+= (($sector->{LOG_SEC_SIZE_BYTE}) / ($sector->{PHY_SEC_SIZE_BYTE}));
			}
			else
			{
				# The logical sectorization is enough, get the info as usual
				$FlsSectorSize_h[$FlsPushIdx_s]	= $sector->{LOG_SEC_SIZE_BYTE};
				$FlsNumSectors_h[$FlsPushIdx_s] += 1;
			}

			# Increment the total size
			$FlsTotalSize_h[$FlsPushIdx_s] += $sector->{LOG_SEC_SIZE_BYTE};
		}

		# Collect the values for the current sector (will be same in case the key does not differ)
		$FlsSectorKeys_h[$FlsPushIdx_s]		= $sector->{SEC_KEY};
		$FlsPageSize_h[$FlsPushIdx_s]		= $sector->{PAGE_SIZE_BYTE};
		$FlsErasePattern_h[$FlsPushIdx_s] 	= $sector->{ERASE_PATTERN};
		$FlsRbDeviceType_h[$FlsPushIdx_s] 	= $sector->{DEV_TYPE};

		# Increment number of sectors
		$FlsNumSec_s++;
    }

	if($feeTestMode eq 'TRUE')
	{
		my $dumper = Data::Dumper->new([$FlsConfig_ph], ['*CONFHash']);
        $dumper->Sortkeys(1);
        $dumper->Indent(3);
        my $dump = $dumper->Dump;
	    my $dumpFile_s = $DumperDir_s."Dumper_Fee_FlsConfig.txt";
		open (CONFIG,">$dumpFile_s");
        print CONFIG $dump;
		close (CONFIG);
	}

	# Push the Fls config
	for($loopCnt_s = 0; $loopCnt_s<=$FlsPushIdx_s; $loopCnt_s++)
	{
		# Push the Fls config
		conf_process::Push(
			    	"Fee",
			    	["Fls"],
		    		{
						# General config key
						'Fls__KEY'  => {'content' => $FlsSectorKeys_h[$loopCnt_s]},

						# Public container
						'FlsPublishedInformation' => {
			    			'FlsPublishedInformation__KEY' 	=> {'content' => "FlsPublishedInformation"},
			    			'FlsErasedValue'				=> {'content' => $FlsErasePattern_h[$loopCnt_s]},
		    				#'FlsSpecifiedEraseCycles'		=> {'content' => $FlsEraseCycles_h[$loopCnt_s]} # Not necessary for the FLS anymore
			    			#'FlsAcLocationErase' 				currently not supported by the Fls
			    			#'FlsAcLocationWrite' 				currently not supported by the Fls
			    			#'FlsAcSizeErase' 					currently not supported by the Fls
			    			#'FlsAcSizeWrite' 					currently not supported by the Fls
			    			#'FlsEraseTime' 					currently not supported by the Fls
			    			#'FlsExpectedHwId' 					currently not supported by the Fls
			    			#'FlsAcSizeErase' 					currently not supported by the Fls
						},

						# FlsGeneral container
						'FlsGeneral' => {
							'FlsGeneral__KEY' 				=> {'content' => "FlsGeneral"},
							#'FlsBaseAddress'				=> {'content' => $FlsBaseAdr_h[$loopCnt_s]},	# Not necessary because info will be taken out of
																											# the Fls device table automatically
							'FlsCancelApi'					=> {'content' => $$FlsConfig_ph{'FEE_DEFAULT_SETTINGS'}{FlsCancelApi}},
							'FlsCompareApi'					=> {'content' => $$FlsConfig_ph{'FEE_DEFAULT_SETTINGS'}{FlsCompareApi}},
							'FlsDriverIndex'				=> {'content' => $$FlsConfig_ph{'FEE_DEFAULT_SETTINGS'}{FlsDriverIndex}},
							'FlsGetJobResultApi'			=> {'content' => $$FlsConfig_ph{'FEE_DEFAULT_SETTINGS'}{FlsGetJobResultApi}},
							'FlsRbBlankCheckApi'			=> {'content' => $$FlsConfig_ph{'FEE_DEFAULT_SETTINGS'}{FlsRbBlankCheckApi}},
							'FlsRbMachineType'				=> {'content' => $cpu_type},
							'FlsSetModeApi'					=> {'content' => $$FlsConfig_ph{'FEE_DEFAULT_SETTINGS'}{FlsSetModeApi}},
							'FlsTotalSize'					=> {'content' => $FlsTotalSize_h[$loopCnt_s]},
							#'FlsDevErrorDetect'			=> 'FALSE',	  		# Not needed by the Fee, can be set by the integrator
							#'FlsGetStatusApi'				=> 'FALSE',	  		# Not needed by the Fee, can be set by the integrator
							#'FlsRbDeactivateDeviceApi'		=> 'FALSE',	  		# Not needed by the Fee, can be set by the integrator
							#'FlsRbSuspendApi'				=> 'FALSE',			# Not needed by the Fee, can be set by the integrator
							#'FlsVersionInfoApi'			=> 'FALSE',	  		# Not needed by the Fee, can be set by the integrator
							#'FlsAcLoadOnJobStart' 				currently not supported by the Fls
							#'FlsUseInterrupts' 				currently not supported by the Fls
						},

						# FlsConfigSet container
						'FlsConfigSet' => [{
							'FlsConfigSet__KEY' 			=> {'content' => "FlsConfigSet"},
							'FlsDefaultMode'				=> {'content' => $$FlsConfig_ph{'FEE_DEFAULT_SETTINGS'}{FlsDefaultMode}},
							'FlsJobEndNotification'			=> {'content' => $$FlsConfig_ph{'FEE_DEFAULT_SETTINGS'}{FlsJobEndNotification}},
							'FlsJobErrorNotification'		=> {'content' => $$FlsConfig_ph{'FEE_DEFAULT_SETTINGS'}{FlsJobErrorNotification}},
							'FlsMaxReadFastMode'			=> {'content' => $$FlsConfig_ph{$cpu_type}{FlsMaxReadFastMode}},
							'FlsMaxReadNormalMode'			=> {'content' => $$FlsConfig_ph{$cpu_type}{FlsMaxReadNormalMode}},
							'FlsMaxWriteFastMode'			=> {'content' => $$FlsConfig_ph{$cpu_type}{FlsMaxWriteFastMode}},
							'FlsMaxWriteNormalMode'			=> {'content' => $$FlsConfig_ph{$cpu_type}{FlsMaxWriteNormalMode}},
							'FlsRbDeviceType'				=> {'content' => $FlsRbDeviceType_h[$loopCnt_s]},
						   #'FlsRbHclk'						=> {'content' => $$FlsConfig_ph{$cpu_type}{FlsRbHclk}},
							'FlsSectorList'					=> {
								'FlsSector'	=> [{
									'FlsSector__KEY'		=> {'content' => $FlsSectorKeys_h[$loopCnt_s]},
									'FlsNumberOfSectors'	=> {'content' => $FlsNumSectors_h[$loopCnt_s]},
									'FlsPageSize'			=> {'content' => $FlsPageSize_h[$loopCnt_s]},
									'FlsSectorSize'			=> {'content' => $FlsSectorSize_h[$loopCnt_s]},
									'FlsSectorStartaddress'	=> {'content' => $FlsStartAddress_h[$loopCnt_s]}
								}],
								'FlsSectorList__KEY'		=> {'content' => "FlsSectorList"}
							}
							#'FlsDemEventParameterRefs'		# currently not supported by the Fls
						}]
		    		},
					'/AUTOSAR_Fls/EcucModuleDefs'
				);
	}
}


#---------------------------------------------------------------------------------------------------
# Anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}


####################################################################################################
# END OF FILE ######################################################################################
####################################################################################################


