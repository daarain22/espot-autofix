#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.  
# The reproduction, distribution and utilization of this document as well as the communication of its contents to 
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.  
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$ 
# $Namespace_:\Comp\Memlf$ 
# $Class_____:PM$ 
# $Name______:MemIf_EcucProc$ 
# $Variant___:AR40.4.1.0$ 
# $Revision__:0$ 
#**********************************************************************************************************************
#</BASDKey>

package MemIf_EcucProc;
use strict;
use conf_process;
use Data::Dumper;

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
	
	require $dirScripts_s . "MemIf_Check.pm";
	require $dirScripts_s . "MemIf_Helper.pm";

	# Create initial log entry
	my $nameAction_s = 'MemIf_Generate';
	my $name_H_TemplateFile_s 	= 'MemIf_Cfg.ht';		# name of template file
	my $name_C_TemplateFile_s 	= 'MemIf_Cfg.ct';		# name of template file
	my $name_Report_TemplateFile_s = 'MemIf_Report.rt';	# name of template file

    conf_process::Log("Starting action \"$nameAction_s\".");

	# Get the ECUC values for this module
	my $ecuc_ph = conf_process::Pop('MemIf');
	
	# Check configuration and generate a hash, which contains only valid data
	my %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);

	# Up to now oly Fee could be used, later this information should be provided from NvM
	#$ecucGeneral_h{MemIfMediumType} = 'FEE';
	
	# Up to now only header is required
	GenerateCfgH($nameAction_s,  $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, $name_H_TemplateFile_s);
	GenerateReport($nameAction_s,$dirScripts_s, $dirReport_s,  \%ecucGeneral_h, $name_Report_TemplateFile_s);		

	# Create final log entry
    conf_process::Log("$nameAction_s finished successfull");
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
# $_[3]: Reference to (already prepared) MemIfGeneral configuration [IN]
# $_[4]: Name of tempate file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirSource_s      = $_[1];
	my $dirDestination_s = $_[2];
	my $ecuc_ph          = $_[3];
	my $nameTemplateFile_s = $_[4];
	
	my $nameGenFile_s	   = "MemIf_Report.txt";

	# Load the template file	
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
	my $contentsGenFile_s = ''; 
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);
	
    # Replace all place holder in the template file which belongs to VersionInformation
	{
		my %GetVersionInformation_hs = MemIf_Helper->GetVersionInformation();
	    foreach my $param (sort keys %GetVersionInformation_hs){
			my $key   = $param;
			my $value = $GetVersionInformation_hs{$param};
			$contentsGenFile_s =~ s/<\/$key\/>/$value/ig;    	
	    }
	}	

	# Replace all place holder in the template file, with the checked values from the generated hash
	{
		my %GeneralValues_hs = MemIf_Helper->GetMemIfGeneralValues();
		foreach my $general (sort keys %{$ecuc_ph}){
			my $key = $GeneralValues_hs{$general};
			my $value = $ecuc_ph->{$general};
			$contentsGenFile_s =~ s/<\/$key\/>/$value/ig;
		}		
	}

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
# $_[3]: Reference to configuration data hash
# $_[4]: Name of template file
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
	# Store supplied information
	my $nameAction_s     = $_[0];
	my $dirSource_s      = $_[1];
	my $dirDestination_s = $_[2];
	my $ecucGeneral_ph   = $_[3];
	my $nameTemplateFile_s = $_[4];
	
	my $nameGenFile_s 	   = 'MemIf_Cfg.h';	# name of required, generated AUTOSAR configuration file
	my $macros_s           = '';
    my $defines_s          = '';	
	my $externals 	       = ''; 	
	my $value_s;
	my $minDevices;
    
	# Load the template file	
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
	my $contentsGenFile_s = ''; 
	open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
	{
		local $/;
		$contentsGenFile_s = <TEMPLATE>;
	}
	close(TEMPLATE);
    
    # Replace all place holder in the template file which belongs to VersionInformation
    if (uc($ecucGeneral_ph->{MemIfRbFeeUsed} eq "TRUE"))
    {
        $contentsGenFile_s =~ s/<\/MEMIF_FEE_INCLUDES\/>/#include "Fee.h"/;
    }
    else
    {
        $contentsGenFile_s =~ s/<\/MEMIF_FEE_INCLUDES\/>/ /;
    }
	{
		my %GetVersionInformation_hs = MemIf_Helper->GetVersionInformation();
	    foreach my $param (sort keys %GetVersionInformation_hs){
			my $key   = $param;
			my $value = $GetVersionInformation_hs{$param};
			$contentsGenFile_s =~ s/<\/$key\/>/$value/ig;    	
	    }
	}
 	$defines_s .= "/* Switch for version info api */\n";
	if (uc($ecucGeneral_ph->{MemIfVersionInfoApi}) eq "TRUE") {
		$value_s = "STD_ON";
	}
	else {
		$value_s = "STD_OFF";		
	}
	$defines_s .= "#define MEMIF_VERSION_INFO_API      REPLACE_VALUE\n";
    $defines_s =~ s/REPLACE_VALUE/$value_s/;
             
 	$defines_s .= "\n/* Switch for dev error detect */\n";
	if (uc($ecucGeneral_ph->{MemIfDevErrorDetect}) eq "TRUE") {
		$value_s = "STD_ON";
	}
	else {
		$value_s = "STD_OFF";		
	}
	$defines_s .= "#define MEMIF_DEV_ERROR_DETECT      REPLACE_VALUE\n";
    $defines_s =~ s/REPLACE_VALUE/$value_s/;

    # if only Fee is used, macros could be used for Fee
    if (uc($ecucGeneral_ph->{MemIfRbFeeUsed} eq "TRUE")) {
        $defines_s .= "#define MEMIF_FEE_USED      STD_ON\n";
    }
    else
    {
        $defines_s .= "#define MEMIF_FEE_USED      STD_OFF\n";
    }  
    $defines_s .= "#define MEMIF_NUM_OF_EA_DEVICES      ".($ecucGeneral_ph->{MemIfRbNumberOfEADevices})."\n";
        
    if (uc($ecucGeneral_ph->{MemIfRbFeeUsed} eq "TRUE") && ($ecucGeneral_ph->{MemIfRbNumberOfEADevices} == 0)) {
    	$macros_s = MemIf_Helper->GetFeeMacros();
        $minDevices = 0;
    }	
    # if only EA is used, macros could be used for EA
    if (uc($ecucGeneral_ph->{MemIfRbFeeUsed} eq "FALSE") && ($ecucGeneral_ph->{MemIfRbNumberOfEADevices} >= 1)) {
      	$macros_s = MemIf_Helper->GetEAMacros();
        $minDevices = 1;
    }	
    # if FEE and EA is used, no macros could be used
    if (uc($ecucGeneral_ph->{MemIfRbFeeUsed} eq "TRUE") && ($ecucGeneral_ph->{MemIfRbNumberOfEADevices} >= 1)) {
        $macros_s = MemIf_Helper->GetExternDeclarations();
        $defines_s .= "#define MEMIF_FEE_AND_EA_USED      STD_ON\n";
        $minDevices = 0;
    }	
    else {
        $defines_s .= "#define MEMIF_FEE_AND_EA_USED      STD_OFF\n";
    }

    # 
    $defines_s .= "#define MEMIF_MIN_NUM_DEVICES            ". $minDevices."\n";
    # Maximum number of devices is pushed from NvM
    $defines_s .= "#define MEMIF_MAX_NUM_DEVICES            ". $ecucGeneral_ph->{MemIfNumberOfDevices}."\n";
    
    $contentsGenFile_s =~ s/<\/MEMIF_REPLACE_DEFINES\/>/$defines_s/;
    $contentsGenFile_s =~ s/<\/MEMIF_REPLACE_MACROS\/>/$macros_s/;

	# Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
	conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: name of action
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
	# Store supplied information and declare result hash
	my $nameAction_s  = $_[0];
	my $ecuc_ph       = $_[1];
	my %result_h;
    
	# Get the ECUC values
	if (!defined($ecuc_ph)){
		conf_process::Log("Maybe ERROR ($nameAction_s): No MemIf ECU configuration values found!");
	}else{
		# Get MemIfGeneral information from ECUC values
		my $ecucMemIfGeneral_ph = $ecuc_ph->{'MemIfGeneral'};
		if (!defined($ecucMemIfGeneral_ph)) {
			conf_process::Log("Maybe ERROR ($nameAction_s): No MemIfGeneral configuration values found!");
		}
		else {
			{
				my $config_tag_name = 'MemIfDevErrorDetect';
				my $multiplicity = 1;
                my $default = 'false';
				MemIf_Check->Get_EcucBooleanParamDef($ecucMemIfGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, $default);
			}	
			{
				my $config_tag_name = 'MemIfVersionInfoApi';
				my $multiplicity = 1;
                my $default = 'false';
				MemIf_Check->Get_EcucBooleanParamDef($ecucMemIfGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, $default);
			}	
			{
				my $config_tag_name = 'MemIfNumberOfDevices';
				my $multiplicity = 1;
				MemIf_Check->Get_EcucIntegerParamDef($ecucMemIfGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, 0, 255, $multiplicity);
			}	
			{
				my $config_tag_name = 'MemIfRbFeeUsed';
				my $multiplicity = 0;
                my $default = 'true';
				MemIf_Check->Get_EcucBooleanParamDef($ecucMemIfGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, $multiplicity, $default);
			}	
			{
				my $config_tag_name = 'MemIfRbNumberOfEADevices';
				my $multiplicity = 0;
				MemIf_Check->Get_EcucIntegerParamDef($ecucMemIfGeneral_ph, $nameAction_s, $config_tag_name, \%result_h, 0, 255, $multiplicity);
			}	
		}
	}
	# Return result
	return %result_h;
}

sub numerisch {$a <=> $b};

#---------------------------------------------------------------------------------------------------
#anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

####################################################################################################
# END OF FILE ######################################################################################
####################################################################################################


